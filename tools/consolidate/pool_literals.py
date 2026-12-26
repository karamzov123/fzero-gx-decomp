"""Replace reads of a TU's own literal-pool symbols with the literals they hold, before a collapse.

A per-function unit reads the TU's pooled floats through retail names (`lbl_1_rodata_580`,
`lbl_1_rodata_4F4[2]`); a whole TU must spell them as literals so MWCC lays the pool out itself
(see docs/history/TU_COLLAPSE.md, live_camera.c).  For each `extern [const] f32|f64|float|double NAME;`
(or `NAME[N]`) whose symbol lies in the TU's pool, every plain read `NAME` / `NAME[k]` (k an
integer constant) becomes the retail value: an f32 as the shortest decimal that rounds to the
same bits plus `f`, an f64 as the shortest round-trip double.  Declarations left without uses are
dropped.  Address-of, stores, variable indices and reads through other types are left alone and
reported; so are NaN/infinity values.  The retail read form does not tell a literal from a named
object (GC/1.3.2 loads both by their own address).

The pool is the `.rodata` span from the lowest to the highest retail symbol the TU's units bind
in their `pool` maps (`--range LO-HI` to give it, hex offsets).  Whether a symbol was a literal
or a named `const` object is only decided by the whole-TU compile: check the draft with tu_fndiff.py
(code, relocation names ignored) and rodata_cmp.py (pool layout against the retail split object), and
restore a named object where they disagree.  Per-function units are no test: their pool primers put
the unit's literals into one anonymous section, which MWCC then addresses off a hoisted base.

Usage: pool_literals.py FILE [--tu rel/MODULE/TU.c] [--range LO-HI] [--apply]
(--tu names the TU when FILE is a draft outside src/)"""
import json, math, pathlib, re, struct, sys
sys.path.insert(0, 'tools')
from fzgx.project import Project

FLOATS = {'f32': 'f', 'float': 'f', 'f64': 'd', 'double': 'd'}
DECL = re.compile(r'^[ \t]*extern[ \t]+(?:const[ \t]+)?(f32|f64|float|double)[ \t]+(lbl_\d+_rodata_[0-9A-F]+)[ \t]*(?:\[[ \t]*(\d*)[ \t]*\])?[ \t]*;[ \t]*\n', re.M)


def f32_literal(bits):
    v = struct.unpack('>f', bits)[0]
    s = repr(v)
    for d in range(1, 10):
        s = f'{v:.{d}g}'
        if struct.pack('>f', float(s)) == bits:
            break
    return fix(s) + 'f'


def f64_literal(bits):
    return fix(repr(struct.unpack('>d', bits)[0]))


def fix(s):
    if 'e' in s:
        m, e = s.split('e')
        return (m if '.' in m else m + '.0') + 'e' + str(int(e))
    return s if '.' in s else s + '.0'


def pool_range(units, tu, p, module):
    lo, hi = None, None
    syms = p.symbols(module)
    for u in units:
        if u.get('tu') != tu and u['source'] != tu:
            continue
        for v in (u.get('pool') or {}).values():
            s = syms.get(v.split('+')[0])
            if s and s.section == '.rodata':
                lo = s.addr if lo is None else min(lo, s.addr)
                hi = s.end if hi is None else max(hi, s.end)
    return lo, hi


def main():
    args = sys.argv[1:]
    apply = '--apply' in args
    path = pathlib.Path(next(a for a in args if a.endswith('.c')))
    text = path.read_text()
    rel = args[args.index('--tu') + 1] if '--tu' in args else (str(path.relative_to('src')) if path.parts[0] == 'src' else None)
    units = json.load(open('config/GFZE01/units.json'))
    p = Project()
    module = next((u['module'] for u in units if rel and (u.get('tu') == rel or u['source'] == rel)), None)
    if module is None:
        m = re.search(r'lbl_(\d+)_rodata_', text)
        if not m:
            sys.exit('no lbl_N_rodata_ symbol in the file')
        module = next(u['module'] for u in units if any(s.startswith(f'fn_{m[1]}_') for s in u['symbols']))
    if '--range' in args:
        lo, hi = (int(x, 16) for x in args[args.index('--range') + 1].split('-'))
    else:
        lo, hi = pool_range(units, rel, p, module)
        if lo is None or hi is None:
            sys.exit('no pool map binds .rodata for this TU: give --range LO-HI')
    raw = p._raw_section(module, '.rodata')
    if raw is None:
        sys.exit(f'no retail .rodata for {module}')
    base = p._section_base(module, '.rodata')
    syms = p.symbols(module)
    decls = {}
    for m in DECL.finditer(text):
        kind, name, n = m.groups()
        s = syms.get(name)
        if s and s.section == '.rodata' and lo <= s.addr < hi:
            decls[name] = (FLOATS[kind], n is not None, s.addr)
    done = skipped = 0
    report = {}
    for name, (k, is_array, addr) in decls.items():
        width = 4 if k == 'f' else 8

        def value(i):
            off = addr - base + i * width
            bits = raw[off:off + width]
            v = struct.unpack('>f' if k == 'f' else '>d', bits)[0]
            if math.isnan(v) or math.isinf(v):
                return None
            return f32_literal(bits) if k == 'f' else f64_literal(bits)

        pat = re.compile(r'(?<![\w.>])(&\s*)?\b' + name + r'\b(\s*\[\s*(\d+|0x[0-9A-Fa-f]+)\s*\])?(?!\s*\[)(\s*(?:[-+*/|&^]?=(?!=)|\+\+|--))?')

        def sub(m):
            nonlocal done, skipped
            line_start = text.rfind('\n', 0, m.start()) + 1
            if text[line_start:m.start()].lstrip().startswith('extern'):
                return m.group(0)
            if m.group(1) or m.group(4) or (is_array and not m.group(2)) or (not is_array and m.group(2)):
                skipped += 1
                report.setdefault(name, 'address/store/index')
                return m.group(0)
            lit = value(int(m.group(3), 0) if m.group(2) else 0)
            if lit is None:
                skipped += 1
                report.setdefault(name, 'nan/inf')
                return m.group(0)
            done += 1
            before = text[:m.start()].rstrip()[-1:]
            return (f'({lit})' if lit.startswith('-') and before in '-+' else lit)

        text = pat.sub(sub, text)
    # drop declarations nothing reads any more
    dropped = 0
    for name in decls:
        if not re.search(r'\b' + name + r'\b', DECL.sub(lambda m: '' if m.group(2) == name else m.group(0), text)):
            text, n = re.subn(r'^[ \t]*extern[^;\n]*\b' + name + r'\b[^;\n]*;[ \t]*\n', '', text, flags=re.M)
            dropped += n
    print(f'{path}: pool .rodata 0x{lo:X}..0x{hi:X}, {len(decls)} float symbols, {done} reads -> literals, '
          f'{skipped} left, {dropped} declarations dropped')
    for name, why in sorted(report.items()):
        print(f'  left {name}: {why}')
    if apply:
        path.write_text(text)


if __name__ == '__main__':
    main()
