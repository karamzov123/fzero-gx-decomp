#!/usr/bin/env python3
"""Define a one-unit REL TU's extern data in the TU itself (GFZE01).

  rel_define.py MODULE TU SECTION LO HI [--apply | --apply-only]

LO..HI is a run of complete data-import units, adjacent to the TU's own range of SECTION if it has one.
Each object is defined with the type of the TU's `extern` (local or header) or of the import, initialized
objects with the import's initializer, trying definition order, `static` and the compiler's literal
emission. The edit is kept only if the compiled code is unchanged (bytes and the address of every
relocation), every object lies at its retail address and initialized bytes and relocations equal the
import units'. Before that, in every region the TU builds for, the run must shift by the same delta as the
TU's object beside it (else it is a TU boundary the USA layout hides). Applying moves `split_next_for` hints
that named the old section end and configures all three regions; then build and gate as usual.

.bss layout on GC/1.3.2 (measured; docs/history/TU_COLLAPSE.md, movie_module batch): objects defined before the
code take first-reference order, `= 0` scalars first in definition order (`= {0}` arrays go to .data);
objects defined after the code take reverse definition order. The search tries both (`zero` and the
`tail` style, which keeps the TU's `extern` lines so codegen still sees their declared sizes). The `slot`
style inserts the block before each top-level definition ahead of the first function, since an object's
place among the TU's own definitions decides its offset. Objects the TU already defines must keep theirs.

--apply-only: the TU already defines the objects (written by hand); check that each lies at its
retail offset in SECTION, then do only the bookkeeping (splits, units.json, import records, donor files).
The split row keeps the `align:` of the range that now starts the TU's section (if START honours it).
"""
import itertools, json, pathlib, re, subprocess, sys
sys.path.insert(0, str(pathlib.Path(__file__).parent)); sys.path.insert(0, 'tools')
import devprobe as d, objsig
from fzgx.project import dump_units, read_units
import tempfile

UNITS, IMPORTS = 'config/GFZE01/units.json', 'state/dataimports/GFZE01.json'
REGIONS = ('GFZJ01', 'GFZP01')
ORDER = ['.text', '.ctors', '.dtors', '.rodata', '.data', '.bss']
BLOCK = re.compile(r'#pragma explicit_zero_data on\n__declspec\(section "[^"]+"\) (.*?)#pragma explicit_zero_data reset\n', re.S)
DEF = re.compile(r'(?P<decl>.*?\b(?P<name>\w+)(?P<dims>(?:\[[^\]]*\])*)) __attribute__\(\(aligned\((?P<align>\d+)\)\)\)(?: = (?P<init>.*))?;\s*$', re.S)
BSSDEF = re.compile(r'^(?:__declspec\(section "\.(?:data|bss)"\) )?(?!extern\b|typedef\b|static\b|#)(?P<decl>[A-Za-z_][^;=\n]*?\b(?P<name>\w+)(?:\[[^\]]*\])*)(?: __attribute__\(\(aligned\((?P<align>\d+)\)\)\))?;', re.M)
LIB = {}


def compile_text(text, mv, cf):
    with tempfile.TemporaryDirectory() as td:
        obj = d.compile_text(text, mv, cf, td)
        if obj is None:
            return None
        p = pathlib.Path(td, 'u.o'); p.write_bytes(obj)
        return objsig.sig(p)


def error(text, mv, cf):
    import shlex
    with tempfile.TemporaryDirectory() as td:
        pathlib.Path(td, 'u.c').write_text(text)
        r = subprocess.run(['build/tools/wibo', f'build/compilers/{mv}/mwcceppc.exe'] + shlex.split(cf) + ['-c', td + '/u.c', '-o', td + '/u.o'], capture_output=True, text=True)
    return ' '.join((r.stdout + r.stderr).split())[-260:]


def key_of(n, a, sg, syms, pool, bases):
    """(section, address) of a relocation target, or its name."""
    defs = {x: (s, v) for x, s, v, *_ in sg['defs']}
    m = re.fullmatch(r'\.\.\.(\w+)\.0', n)
    sec = '.' + m[1] if m else n if n in bases else None
    if sec in bases and bases[sec] is not None:
        return sec, bases[sec] + a
    if n in pool and not re.match(r'^=', pool[n]):
        t, _, plus = pool[n].lstrip('=+').partition('+')
        if t in syms:
            return syms[t][0], syms[t][1] + int(plus or '0', 0) + a
    if n in defs and defs[n][0] in bases and bases[defs[n][0]] is not None:
        return defs[n][0], bases[defs[n][0]] + defs[n][1] + a
    if n in syms:
        return syms[n][0], syms[n][1] + a
    if n in defs:
        s, v = defs[n]; b = sg['sections'].get(s)
        if isinstance(b, bytes) and not s.startswith('.text'):
            return s, b[v:v + 16], a
    return n, a


def code(sg, syms, pool, bases):
    out = {}
    for s, b in sg['sections'].items():
        if s.startswith('.text'):
            out[s] = (b, [(o, t, key_of(n, a, sg, syms, pool, bases)) for o, t, n, a in sg['relocs'].get(s, [])])
    return out


def region_syms(ver, mod):
    p = pathlib.Path('config', ver, mod, 'symbols.txt')
    return {m[1]: (m[2], int(m[3], 16), int(m[4] or '0', 16)) for m in re.finditer(r'^(\S+) = (\.\w+):0x(\w+);(?:.*?size:0x(\w+))?', p.read_text(), re.M)} if p.exists() else {}


def regional(mod, target, sec, lo, hi, old, syms):
    """Why the run LO..HI cannot join TARGET's SECTION range OLD in a region the TU builds for, or None.

    The run must move by one delta in each region, and by the delta of the TU's own object beside it: a
    different shift (GFZP01 putting the run on a fresh 32-byte boundary) is a TU boundary the USA layout hides."""
    for ver in [v for v in REGIONS if v in (target.get('matching_for') or REGIONS)]:
        rs = region_syms(ver, mod)
        shift = lambda n: rs[n][1] - syms[n][1] if n in rs and rs[n][0] == sec else None
        run = sorted((syms[n][1], n) for n in syms if syms[n][0] == sec and lo <= syms[n][1] < hi and shift(n) is not None)
        deltas = {shift(n) for _, n in run}
        if len(deltas) > 1:
            return f'{ver}: the run does not move together ({", ".join(sorted(f"{x:+#x}" for x in deltas))})'
        if not old or not deltas:
            continue
        mine = sorted((syms[n][1], n) for n in syms if syms[n][0] == sec and old[0] <= syms[n][1] < old[1] and shift(n) is not None)
        if not mine:
            continue
        near = mine[-1][1] if old[1] == lo else mine[0][1]
        if old[1] == lo and sec in target.get('split_next_for', {}).get(ver, {}):
            # A hint may reflect a resized object. A known, unchanged final object
            # still exposes a regional gap (e.g. Japan's memcard.c before 7AC20).
            size = syms[near][2]
            if not size or syms[near][1] + size != lo or rs[near][2] != size:
                print(f'note: {ver} {sec} ends at a hint without a fixed-size neighbour; only the run is checked')
                continue
        if shift(near) != next(iter(deltas)):
            return (f'{ver}: the run moves by {next(iter(deltas)):+#x}, the TU\'s {near} by {shift(near):+#x}; '
                    'a TU boundary, or that object resizes in the region')
    return None


def retarget_hints(target, sec, old, end, syms):
    """Point TARGET's split_next_for SECTION hints at the symbol that now ends its range."""
    for ver, hints in target.get('split_next_for', {}).items():
        was = hints.get(sec)
        if was is None or syms.get(was, (None, None))[:2] != (sec, old[1]):
            continue
        rs = region_syms(ver, target['module'])
        now = sorted(n for n in syms if syms[n][:2] == (sec, end) and n in rs)
        if not now:
            raise SystemExit(f'{ver}: no {sec} symbol at {end:#x} for split_next_for (was {was})')
        hints[sec] = now[0]
        print(f'split_next_for {ver} {sec}: {was} -> {now[0]}')


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    mod, tu, sec, lo, hi = args[0], args[1], args[2], int(args[3], 16), int(args[4], 16)
    splits = f'config/GFZE01/{mod}/splits.txt'; st = open(splits).read()
    units = read_units(UNITS); imports = json.load(open(IMPORTS)); nu = d.ninja_units()
    syms = {}
    for line in open(f'config/GFZE01/{mod}/symbols.txt'):
        m = re.match(r'(\S+) = (\.\w+):0x(\w+);(?:.*?size:0x(\w+))?', line)
        if m:
            syms[m[1]] = (m[2], int(m[3], 16), int(m[4] or '0', 16))
    target = [u for u in units if u['module'] == mod and not u.get('data') and (u.get('tu') or u['source']) == tu]
    if len(target) != 1:
        raise SystemExit(f'{tu}: {len(target)} units')
    target = target[0]
    rng = lambda s: {a: (int(b, 16), int(c, 16)) for a, b, c in re.findall(r'\t(\S+)\s+start:0x(\w+) end:0x(\w+)', re.search(rf'^{re.escape(s)}:\n((?:\t.*\n)*)', st, re.M)[1])}
    aligns = lambda s: dict(re.findall(rf'\t(\S+)\s+start:0x\w+ end:0x\w+ align:(\d+)', re.search(rf'^{re.escape(s)}:\n((?:\t.*\n)*)', st, re.M)[1]))
    donors = [u for u in units if u['module'] == mod and u.get('data') and sec in rng(u['source']) and lo <= rng(u['source'])[sec][0] < hi]
    donors.sort(key=lambda u: rng(u['source'])[sec][0])
    cur = lo
    for u in donors:
        a, b = rng(u['source'])[sec]
        if a != cur:
            raise SystemExit(f'{u["source"]} starts at {a:#x}, not {cur:#x}')
        cur = b
    if cur != hi:
        raise SystemExit(f'donors end at {cur:#x}')
    own = rng(target['source'])
    old = own.get(sec)
    if old and not (old[1] == lo or old[0] == hi):
        raise SystemExit(f'not adjacent to own range {old[0]:#x}-{old[1]:#x}')
    start = min(lo, old[0]) if old else lo; end = max(hi, old[1]) if old else hi
    why = regional(mod, target, sec, lo, hi, old, syms)
    if why:
        print(f'FAIL {tu} {sec} {lo:X}-{hi:X}: {why}'); return 1
    key = next(k for k in (f'src/{target["source"]}', f'build/GFZE01/gen/{target["source"]}') if k in nu)
    mv, cf = nu[key]; pool = target.get('pool', {})
    path = pathlib.Path('src', tu); text = path.read_text()
    base0 = compile_text(text, mv, cf)
    first = target['source'] if old and old[0] == start else donors[0]['source']
    align = aligns(first).get(sec)
    if not align or start % int(align):
        align = '8' if start % 8 == 0 else '4'
    if '--apply-only' in sys.argv:
        got = {n: (s, v) for n, s, v, z, b in base0['defs']}
        names = [n for u in donors for n in u['symbols']]
        bad = [(n, got.get(n), hex(syms[n][1] - start)) for n in names if got.get(n) != (sec, syms[n][1] - start)]
        if bad:
            print(f'FAIL {tu} {sec} {lo:X}-{hi:X}: layout {bad[:3]}'); return 1
        print(f'OK   {tu} {sec} {lo:X}-{hi:X}: {len(names)} objects already defined at their offsets')
        return bookkeeping(mod, target, sec, start, end, align, donors, names, pool, st, splits, units, imports, old, syms)
    bases = {s: own[s][0] if s in own else None for s in ('.rodata', '.data', '.bss')}
    before = code(base0, syms, pool, bases)
    # import definitions, includes, expected bytes
    objs, incs, expect, want_rel = [], [], bytearray(hi - lo), {}
    for u in donors:
        t = pathlib.Path('src', u['source']).read_text()
        for m in BLOCK.finditer(t):
            x = DEF.match(m[1])
            if not x: raise SystemExit(f'{u["source"]}: cannot parse {m[1][:60]!r}')
            objs.append(dict(name=x['name'], decl=x['decl'], init=x['init'], align=int(x['align'])))
        for x in BSSDEF.finditer(BLOCK.sub('', t)):
            objs.append(dict(name=x['name'], decl=x['decl'], init=None, align=int(x['align'] or 4)))
        rest = BLOCK.sub('', t)
        incs += [l for l in rest.splitlines() if l.startswith('#include') and l not in incs]
        ext = [l for l in rest.splitlines() if l.startswith('extern')]
        for l in ext:
            LIB.setdefault(re.search(r'\b(\w+)(?:\[[^\]]*\]|\([^()]*\))*;', l)[1], l)
        sg = objsig.sig(pathlib.Path('build/GFZE01/src', u['source'][:-2] + '.o')); a = rng(u['source'])[sec][0]
        blob = sg['sections'].get(sec)
        if sec != '.bss':
            expect[a - lo:a - lo + len(blob)] = blob
            for o, t2, n, ad in sg['relocs'].get(sec, []):
                want_rel[a + o] = (t2, key_of(n, ad, sg, syms, {}, {sec: a, '.rodata': None, '.data': None, '.bss': None} | {sec: a}))
    objs.sort(key=lambda o: syms[o['name']][1])
    if sorted(o['name'] for o in objs) != sorted(n for u in donors for n in u['symbols']):
        raise SystemExit('definitions do not match the units: ' + str(set(n for u in donors for n in u['symbols']) ^ {o['name'] for o in objs}))
    heads = ''
    seen = set()

    def walk(t):
        out = ''
        for h in re.findall(r'^#include "([^"]+)"', t, re.M):
            p = pathlib.Path('include', h)
            if p.exists() and h not in seen:
                seen.add(h); x = p.read_text(); out += x + walk(x)
        return out
    heads = walk(text)
    per = []
    for o in objs:
        n = o['name']; size = syms[n][2]
        lines = [m for m in re.finditer(rf'^extern ([^;\n]*?)\b{n}\b((?:\[[^\]]*\])*)[^;\n]*;[^\n]*\n', text, re.M)]
        opts = []
        if lines:
            typ, dims = lines[0][1], lines[0][2]
            if dims.startswith('[]'):
                sg = compile_text(text.replace(lines[0][0], f'{typ}{n}[1]{dims[2:]};\n', 1), mv, cf)
                one = next((z for x, s, v, z, b in (sg or {'defs': ()})['defs'] if x == n), 0)
                if one and size % one == 0:
                    opts.append(f'{typ}{n}[{size // one}]{dims[2:]}')
            else:
                opts.append(f'{typ}{n}{dims}')
        h = re.search(rf'^extern ([^;\n]*?\b{n}\b(?:\[[^\]]*\])*);', heads, re.M)
        if h and not lines and '[]' not in h[1]:
            opts.append(h[1])
        if not h:
            opts.append(o['decl'])
        per.append((o, [m[0] for m in lines], list(dict.fromkeys(opts)), bool(h)))
    begin = text.find('/* fzgx:begin')
    reason, won = None, None
    prefixes = ['', 'static '] if sec == '.bss' else ['']
    zeros = [False, True] if sec == '.bss' else [False]
    names = [o['name'] for o in objs]
    first_fn = re.search(r'^(?:static |asm )?\w[\w \*]*\([^;{]*\)\s*\{', text, re.M)
    slots = [m.start() for m in re.finditer(r'^(?!extern\b|typedef\b|#|/|\s|\})[A-Za-z_][^;{(\n]*(?:=|;)', text[:first_fn.start() if first_fn else len(text)], re.M)]
    styles = ['place', 'group', 'reverse', 'tail'] + ([('slot', at, rev) for at in slots for rev in (False, True)] if sec == '.bss' else [])
    shift = old[0] - start if old else 0
    own_defs = {(n, v + shift) for n, s, v, z, b in base0['defs'] if s == sec and not n.startswith('...')}
    for style, zero, pre, pick in itertools.product(styles, zeros, prefixes, itertools.product(*[range(len(p[2])) for p in per])):
        new, defs = text, []
        for (o, lines, opts, hd), k in zip(per, pick):
            init = f' = {o["init"]}' if o['init'] is not None else ' = 0' if zero and '[' not in opts[k] else ''
            al = f' __attribute__((aligned({o["align"]})))' if o['align'] > 4 and syms[o['name']][1] % 8 == 0 and sec == '.bss' and False else ''
            defs.append((pre if not hd else '') + opts[k] + al + init + ';\n')
        used = ' '.join(o['init'] or '' for o in objs)
        fwd = ''
        for n in dict.fromkeys(re.findall(r'\b[A-Za-z_]\w*\b', re.sub(r'"(?:[^"\\]|\\.)*"', '', used))):
            if n in LIB and n not in names and not re.search(rf'\b{n}\b', text) and not re.search(rf'\b{n}\b', heads):
                fwd += LIB[n] + '\n'
        for o, lines, opts, hd in per:
            later = [p for p in per if p[0]['init'] and re.search(rf'\b{o["name"]}\b', p[0]['init']) and syms[p[0]['name']][1] < syms[o['name']][1]]
            if later and not lines and not hd:
                fwd += f'extern {o["decl"]};\n'
        tmpl = [i for i in incs if i not in text and pathlib.Path('include', re.search(r'"([^"]+)"', i)[1]).exists() and any(re.search(r'\b' + t + r'\b', ' '.join(p[2][k] for p, k in zip(per, pick))) and not re.search(r'\}\s*' + t + r'\s*;', heads + text)
                for t in re.findall(r'^\}\s*(\w+);', pathlib.Path('include', re.search(r'"([^"]+)"', i)[1]).read_text(), re.M))]
        if style == 'place' and all(p[1] for p in per):
            for (o, lines, opts, hd), dd in zip(per, defs):
                new = new.replace(lines[0], dd, 1)
                for l in lines[1:]:
                    new = new.replace(l, '', 1)
            first = min(new.index(x) for x in defs)
            new = new[:first] + ''.join(t + '\n' for t in tmpl) + fwd + new[first:]
        elif style == 'place':
            continue
        elif isinstance(style, tuple):
            # Insert the definitions before an existing top-level definition; the TU's extern lines stay.
            _, at, rev = style
            new = new[:at] + ''.join(t + '\n' for t in tmpl) + fwd + ''.join(defs[::-1] if rev else defs) + new[at:]
        elif style == 'tail':
            if pre or any(o['init'] for o in objs):
                continue
            b = new.find('/* fzgx:begin')
            if b < 0:
                m = re.search(r'^(?:static |asm )?\w[\w \*]*\([^;{]*\)\s*\{', new, re.M); b = m.start()
            new = new[:b] + ''.join(t + '\n' for t in tmpl) + fwd + new[b:]
            new = new.rstrip('\n') + '\n\n/* MWCC lays out .bss objects defined after the code in reverse definition order. */\n' + ''.join(defs[::-1])
        else:
            for o, lines, opts, hd in per:
                for l in lines:
                    new = new.replace(l, '')
            b = new.find('/* fzgx:begin')
            if b < 0:
                m = re.search(r'^(?:static |asm )?\w[\w \*]*\([^;{]*\)\s*\{', new, re.M); b = m.start()
            block = ''.join(defs if style == 'group' else defs[::-1])
            new = new[:b] + ''.join(t + '\n' for t in tmpl) + fwd + block + '\n' + new[b:]
        sg = compile_text(new, mv, cf)
        if sg is None:
            reason = reason or 'compile: ' + error(new, mv, cf); continue
        got = {n: (s, v, z) for n, s, v, z, b in sg['defs']}
        off = lambda n: syms[n][1] - start
        bad = [(n, got.get(n), hex(off(n))) for n in names if n not in got or got[n][0] != sec or got[n][1] != off(n)]
        bad += [(n, got.get(n), hex(v)) for n, v in own_defs if n not in got or got[n][:2] != (sec, v)]
        if bad:
            reason = reason or f'layout {bad[:3]}'; continue
        stray = [k for k, v in pool.items() if v.lstrip('=+').split('+')[0] in names and k in got and got[k][0] != sec]
        if stray:
            reason = reason or f'private copies {stray[:3]}'; continue
        b2 = dict(bases); b2[sec] = start
        after = code(sg, syms, pool, b2)
        if after != before:
            s = next(k for k in before if after.get(k) != before[k])
            reason = reason or 'code differs: ' + ('bytes' if after[s][0] != before[s][0] else str([(x, y) for x, y in zip(before[s][1], after[s][1]) if x != y][:2])); continue
        blob = sg['sections'][sec]
        n = len(blob) if isinstance(blob, bytes) else blob
        if n > end - start:
            reason = reason or f'{n:#x} bytes in a {end - start:#x} range'; continue
        if sec != '.bss':
            i0 = lo - start
            part = blob[i0:i0 + hi - lo]
            if part != bytes(expect[:len(part)]) or any(expect[len(part):]):
                q = next((q for q in range(len(part)) if part[q] != expect[q]), len(part))
                reason = reason or f'bytes differ at {lo + q:#x}'; continue
            rel = {start + o: (t2, key_of(nn, ad, sg, syms, pool, b2)) for o, t2, nn, ad in sg['relocs'].get(sec, []) if lo <= start + o < hi}
            if rel != want_rel:
                q = min(x for x in set(rel) | set(want_rel) if rel.get(x) != want_rel.get(x))
                reason = reason or f'reloc at {q:#x}: {rel.get(q)} {want_rel.get(q)}'; continue
            if old:
                i1 = old[0] - start; ob = base0['sections'].get(sec, b'')
                if blob[i1:i1 + len(ob)] != ob:
                    reason = reason or 'own bytes moved'; continue
        label = f'slot@{text.count(chr(10), 0, style[1]) + 1}{" reverse" if style[2] else ""}' if isinstance(style, tuple) else style
        won = (label + (' zero' if zero else ''), pre, defs); break
    if not won:
        print(f'FAIL {tu} {sec} {lo:X}-{hi:X}: {reason}'); return 1
    print(f'OK   {tu} {sec} {lo:X}-{hi:X} {len(objs)} objects {won[0]} {won[1]}| ' + ' '.join(x.split('=')[0].strip()[:60] for x in won[2][:4]))
    if '--apply' not in sys.argv:
        return 0
    path.write_text(new)
    return bookkeeping(mod, target, sec, start, end, align, donors, names, pool, st, splits, units, imports, old, syms)


def bookkeeping(mod, target, sec, start, end, align, donors, names, pool, st, splits, units, imports, old, syms):
    """Retire the donor data units into TARGET's SECTION range start..end, then configure every region."""
    if old and old[1] != end:
        retarget_hints(target, sec, old, end, syms)
    gone = {u['source'] for u in donors}
    for u in donors:
        pathlib.Path('src', u['source']).unlink()
        st = re.sub(rf'^{re.escape(u["source"])}:\n(?:\t.*\n)*\n?', '', st, count=1, flags=re.M)
        for n in u['symbols']:
            imports.pop(f'{mod}:{n}', None)
    left = {k: v for k, v in pool.items() if v.lstrip('=+').split('+')[0] not in names}
    if left: target['pool'] = left
    else: target.pop('pool', None)
    m = re.search(rf'^{re.escape(target["source"])}:\n((?:\t.*\n)*)', st, re.M)
    rows = [l for l in m[1].splitlines(True) if l.split()[0] != sec] + [f'\t{sec:<11} start:0x{start:08X} end:0x{end:08X} align:{align}\n']
    rows.sort(key=lambda l: ORDER.index(l.split()[0]))
    st = st[:m.start(1)] + ''.join(rows) + st[m.end(1):]
    pathlib.Path(splits).write_text(st.rstrip('\n') + '\n')
    pathlib.Path(UNITS).write_text(dump_units([u for u in units if not (u['module'] == mod and u['source'] in gone and u.get('data'))]))
    pathlib.Path(IMPORTS).write_text(json.dumps(imports, indent=2, sort_keys=True) + '\n')
    print('applied')
    failed = 0
    for ver in REGIONS + ('GFZE01',):  # GFZE01 last: it is the configuration left in build.ninja
        r = subprocess.run([sys.executable, 'configure.py', '--version', ver], capture_output=True, text=True)
        if r.returncode:
            failed = 1
            print(f'configure {ver} failed: {(r.stdout + r.stderr).strip().splitlines()[-1]}')
    return failed


if __name__ == '__main__':
    sys.exit(main())
