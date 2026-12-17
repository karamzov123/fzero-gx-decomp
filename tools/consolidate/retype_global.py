"""Give a shared object one typed declaration and rewrite each file's private view of it into member access (R5).

  retype_global.py SYMBOL LAYOUT.json OUTDIR FILE... [--include HEADER]

SYMBOL is a pointer variable; LAYOUT.json describes the struct it points to:

  {"fields": [{"name": "mtxA", "offset": 0, "type": "f32", "dims": [3, 4]}, ...],
   "whole": {"rows": "->mtxA", "array": "->mtxA[0]", "calls": "->mtxA"},
   "whole_calls": ["GXLoadPosMtxImm", ...]}

For every FILE the private `extern ... SYMBOL ...;` line becomes `#include "HEADER"` (the header declares the typed
pointer), so line numbers and __LINE__ do not move. These spellings become member access:

  any old type     *(T *)(SYM + N)  *(T *)((u8 *)SYM + N)  *(T *)SYM  ((T *)SYM)[k]  ((T (*)[n])SYM)[r][c]
                   addresses: (u8 *)SYM + N   (u32)SYM + N   (SYM + N when the old type was u8 * or u32)
  old T *          SYM[k]   *(SYM + k)   *SYM
  old T (*)[n]     SYM[r][c]

N, k, r, c must be integer constants. An access whose type equals the field's element type becomes
`SYM->field[i][j]`; another type of the same size becomes `*(T *)&SYM->field[i][j]` (reported). The pointer used on
whole keeps its old meaning: "whole" gives the replacement per old kind ("rows", "array"), "calls" applies to
arguments of the functions in "whole_calls" (any cast in front of the argument is dropped), and old u8 * / u32
declarations keep a `(u8 *)` / `(u32)` cast. Everything left (private struct casts, non-constant indices) is
printed for hand work. Candidates go to OUTDIR/<path with / as _>; src/ is never changed. Check each with
tryfile.py.
"""
import json, re, sys, pathlib

SIZES = {'f32': 4, 's32': 4, 'u32': 4, 'int': 4, 's16': 2, 'u16': 2, 'u8': 1, 's8': 1, 'char': 1, 'f64': 8}
NUM = r'(0x[0-9A-Fa-f]+|\d+)'


def cells(layout):
    """byte offset -> (element type, member expression) for every element of every field."""
    out = {}
    for f in layout['fields']:
        dims = f.get('dims', [])
        es = SIZES[f['type']]
        n = 1
        for d in dims: n *= d
        for i in range(n):
            idx, rest = [], i
            for d in reversed(dims):
                idx.append(rest % d); rest //= d
            out[f['offset'] + i * es] = (f['type'], f['name'] + ''.join(f'[{x}]' for x in reversed(idx)))
    return out


def access(sym, cellmap, off, ty, report):
    c = cellmap.get(off)
    if c is None:
        report.append(f'no field at +0x{off:X} ({ty})'); return None
    ety, member = c
    if ety == ty:
        return f'{sym}->{member}'
    if SIZES.get(ty) != SIZES.get(ety):
        report.append(f'+0x{off:X}: {ty} access over {ety} {member}'); return None
    report.append(f'+0x{off:X}: {ty} view of {ety} {member}')
    return f'*({ty} *)&{sym}->{member}'


def address(sym, layout, off, report):
    for f in layout['fields']:
        if f['offset'] == off:
            return f'{sym}->{f["name"]}' if f.get('dims') else f'&{sym}->{f["name"]}'
    report.append(f'no field starts at +0x{off:X} (address)')
    return None


def old_kind(pre, post):
    base = pre.replace('const', '').strip()
    rows_t = re.fullmatch(r'(\w+)\s*\(\s*\*', pre)
    rows_n = re.fullmatch(r'\)\s*\[\s*' + NUM + r'\s*\]', post)
    elem = re.fullmatch(r'(\w+)\s*\*', base)
    if rows_t and rows_n:
        return ('rows', rows_t.group(1), int(rows_n.group(1), 0))
    if not post and re.fullmatch(r'(u8|char|s8|unsigned char)\s*\*', base):
        return ('bytes', 'u8*')
    if not post and re.fullmatch(r'void\s*\*', base):
        return ('bytes', 'void*')
    if not post and re.fullmatch(r'u32|s32|int', base):
        return ('bytes', 'u32')
    if not post and elem and elem.group(1) in SIZES:
        return ('array', elem.group(1))
    return None


def convert(text, sym, layout, include):
    cellmap = cells(layout)
    report = []
    m = re.search(rf'^[ \t]*extern\s+([^;\n]*?)\b{sym}\b([^;\n]*);[^\n]*\n', text, re.M)
    if not m:
        return None, ['no extern declaration'], ''
    decl = m.group(0).strip()
    kind = old_kind(m.group(1).strip(), m.group(2).strip())
    if kind is None:
        return None, [f'unsupported old declaration: {decl}'], decl
    text = text[:m.start()] + f'#include "{include}"\n' + text[m.end():]
    # further (block-scope) copies of the declaration go away; their lines stay
    text = re.sub(rf'^[ \t]*extern\s+[^;\n]*?\b{sym}\b[^;\n]*;[^\n]*$', '', text, flags=re.M)
    S = re.escape(sym)
    T = r'(\w+)'

    def sub(pat, fn):
        nonlocal text
        text = re.sub(pat, lambda mm: fn(mm) or mm.group(0), text)

    # a macro view of the symbol over a region: drop both lines (keep the line count)
    sub(rf'(?m)^[ \t]*#\s*(?:define\s+{S}\b[^\n]*|undef\s+{S}\b[^\n]*)$', lambda mm: ' ')
    wcfg = layout.get('whole', {})
    calls = layout.get('whole_calls', [])
    u32wrap = lambda a: f'(u32){a}' if a else None
    # row-pointer casts and dereferenced byte views first, then addresses
    sub(rf'\(\s*\(\s*{T}\s*\(\s*\*\s*\)\s*\[\s*{NUM}\s*\]\s*\)\s*(?:\(\s*{S}\s*\)|{S})\s*\)\s*\[\s*{NUM}\s*\]\s*\[\s*{NUM}\s*\]',
        lambda mm: access(sym, cellmap, (int(mm.group(3), 0) * int(mm.group(2), 0) + int(mm.group(4), 0))
                          * SIZES[mm.group(1)], mm.group(1), report) if mm.group(1) in SIZES else None)
    sub(rf'\*\s*\(\s*{T}\s*\*\s*\)\s*\(\s*\(*\s*(?:\(\s*(?:u8|char|s8|u32)\s*\*?\s*\)\s*)?\(*\s*{S}\s*\)*\s*\+\s*{NUM}\s*\)',
        lambda mm: access(sym, cellmap, int(mm.group(2), 0), mm.group(1), report))
    sub(rf'\(\s*\(\s*{T}\s*\*\s*\)\s*(?:\(\s*{S}\s*\)|{S})\s*\)\s*\[\s*{NUM}\s*\]',
        lambda mm: access(sym, cellmap, int(mm.group(2), 0) * SIZES[mm.group(1)], mm.group(1), report)
        if mm.group(1) in SIZES else None)
    sub(rf'\*\s*\(\s*{T}\s*\*\s*\)\s*(?:\(\s*{S}\s*\)|{S})(?!\s*[+\[\w])',
        lambda mm: access(sym, cellmap, 0, mm.group(1), report))
    sub(rf'\(\s*(?:u8|char|s8)\s*\*\s*\)\s*(?:\(\s*{S}\s*\)|{S})\s*\+\s*{NUM}(?![\w\[])',
        lambda mm: address(sym, layout, int(mm.group(1), 0), report))
    sub(rf'\(\s*u32\s*\)\s*(?:\(\s*{S}\s*\)|{S})\s*\+\s*{NUM}(?![\w\[])',
        lambda mm: u32wrap(address(sym, layout, int(mm.group(1), 0), report)))
    if kind[0] == 'bytes' and kind[1] in ('u8*', 'u32'):
        sub(rf'(?<![\w>.)])\b{S}\s*\+\s*{NUM}(?![\w\[])',
            lambda mm: (u32wrap if kind[1] == 'u32' else (lambda a: a))(address(sym, layout, int(mm.group(1), 0), report)))
    if kind[0] == 'bytes' and kind[1] == 'u8*':
        sub(rf'(?<![\w>.])\b{S}\s*\[\s*{NUM}\s*\]', lambda mm: access(sym, cellmap, int(mm.group(1), 0), 'u8', report))
    if kind[0] == 'array':
        et = kind[1]
        sub(rf'(?<![\w>.])\b{S}\s*\[\s*{NUM}\s*\]', lambda mm: access(sym, cellmap, int(mm.group(1), 0) * SIZES[et], et, report))
        sub(rf'\*\s*\(\s*{S}\s*\+\s*{NUM}\s*\)', lambda mm: access(sym, cellmap, int(mm.group(1), 0) * SIZES[et], et, report))
        sub(rf'\*\s*{S}\b(?!\s*[\[(])', lambda mm: access(sym, cellmap, 0, et, report))
    elif kind[0] == 'rows':
        et, n = kind[1], kind[2]
        sub(rf'(?<![\w>.])\b{S}\s*\[\s*{NUM}\s*\]\s*\[\s*{NUM}\s*\]',
            lambda mm: access(sym, cellmap, (int(mm.group(1), 0) * n + int(mm.group(2), 0)) * SIZES[et], et, report))
    if calls:
        alt = '|'.join(map(re.escape, calls))
        sub(rf'\b((?:{alt})\s*\((?:[^(),]*,\s*)*?)(?:\(\s*(?:const\s+)?(?:void|u32|f32)\s*\*?\s*\)\s*)?(?<![\w>.]){S}\b(?!\s*(?:->|\[|\+))',
            lambda mm: f'{mm.group(1)}{sym}{wcfg.get("calls", "")}')
    # the pointer used on whole keeps its old meaning
    for ty, expr in layout.get('whole_casts', {}).items():
        sub(rf'\(\s*{ty}\s*\*\s*\)\s*(?:\(\s*{S}\s*\)|{S})(?!\s*(?:->|\[|\+))', lambda mm: f'{sym}{expr}')
    bare = rf'(?<![\w>.])(?<!\(u32\))(?<!\(u8 \*\))(?<!\*\))(?<!\*\) ){S}\b(?!\s*(?:->|\[|\+))'
    if kind[0] in ('rows', 'array') and kind[0] in wcfg:
        sub(bare, lambda mm: f'{sym}{wcfg[kind[0]]}')
    elif kind[0] == 'bytes' and kind[1] in ('u8*', 'u32'):
        cast = '(u32)' if kind[1] == 'u32' else '(u8 *)'
        sub(bare, lambda mm: f'{cast}{sym}')
    left = [l.strip() for l in text.split('\n')
            if re.search(rf'(?<!\(u32\))(?<!\(u8 \*\))\b{S}\b(?!\s*->)', l) and '#include' not in l]
    report += [f'left: {l[:150]}' for l in left]
    return text, report, decl


def main(argv):
    sym, layout, outdir = argv[0], json.load(open(argv[1])), pathlib.Path(argv[2])
    include = argv[argv.index('--include') + 1] if '--include' in argv else 'types.h'
    skip = {argv.index('--include'), argv.index('--include') + 1} if '--include' in argv else set()
    files = [a for i, a in enumerate(argv[3:], 3) if i not in skip]
    outdir.mkdir(parents=True, exist_ok=True)
    for f in files:
        text, report, decl = convert(pathlib.Path(f).read_text(), sym, layout, include)
        status = 'FAIL' if text is None else ('ok' if not report else f'{len(report)} to check')
        print(f'{f}: {status}   [{decl[:70]}]')
        for r in report[:12]: print('    ' + r)
        if len(report) > 12: print(f'    ... {len(report) - 12} more')
        if text is not None:
            (outdir / f.replace('/', '_')).write_text(text)


if __name__ == '__main__':
    main(sys.argv[1:])
