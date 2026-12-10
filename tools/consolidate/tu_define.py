#!/usr/bin/env python3
"""Define a DOL TU's extern data in the TU itself (GFZE01), the source half of data ownership.

  tu_define.py UNIT SECTION LO HI [--apply]

Every object of LO..HI is defined in UNIT in address order. The TU's own `extern` declaration gives
the type (an open array is sized from symbols.txt; `T x[]` over one element becomes a scalar when
every use is `x[0]`). Objects the TU does not declare, and initializers, come from the data-import
unit. The edit is kept only if the compiled code is unchanged (bytes, and every relocation resolves to
the same address), the section lays every object at its retail address and initialized bytes equal
retail. With --literals the range is a literal pool: the TU's `extern const f32/f64` names become the
literals themselves (the compiled section must reproduce the pool, and code must be unchanged). `--apply` then runs tu_own_data.py; the three-region link gate remains the proof.
"""
import itertools, pathlib, re, struct, subprocess, sys, tempfile
sys.path.insert(0, str(pathlib.Path(__file__).parent)); sys.path.insert(0, 'tools')
import json
import devprobe as d, objsig
from tu_own_data import UNITS, retail
from fzgx.project import dump_units

BSS = ('.bss', '.sbss', '.sbss2')


def symbols():
    out = {}
    for line in open('config/GFZE01/symbols.txt'):
        m = re.match(r'(\S+) = (\.\w+):0x(\w+);(?:.*?size:0x(\w+))?', line)
        if m:
            out[m[1]] = (m[2], int(m[3], 16), int(m[4] or '0', 16))
    return out


class Probe:
    def __init__(self, unit):
        self.unit = unit
        self.mv, self.cf = d.ninja_units()['src/' + unit['source']]

    def __call__(self, text):
        with tempfile.TemporaryDirectory() as td:
            obj = d.compile_text(text, self.mv, self.cf, td)
            if obj is None:
                return None
            p = pathlib.Path(td, 'u.o'); p.write_bytes(obj)
            return objsig.sig(p)

    def error(self, text):
        import shlex
        with tempfile.TemporaryDirectory() as td:
            cp = pathlib.Path(td, 'u.c'); cp.write_text(text)
            r = subprocess.run(['build/tools/wibo', f'build/compilers/{self.mv}/mwcceppc.exe'] + shlex.split(self.cf) +
                               ['-c', str(cp), '-o', td + '/u.o'], capture_output=True, text=True)
            return (r.stdout + r.stderr)[-700:]


def code(sg, syms, sec, lo, unit_pool):
    """Text sections and their relocations, each target as an address where it is known."""
    defs = {n: (s, v) for n, s, v, *_ in sg['defs']}
    res = {}
    for s in sg['sections']:
        if not s.startswith('.text'):
            continue
        rel = []
        for o, t, n, a in sg['relocs'].get(s, []):
            base = re.fullmatch(r'\.\.\.(\w+)\.0', n)
            if n == sec or (base and '.' + base[1] == sec):
                key = lo + a if lo is not None else n
            elif n in defs and defs[n][0] == sec and lo is not None:
                key = lo + defs[n][1] + a
            elif n in syms and syms[n][0] == sec:
                key = syms[n][1] + a
            elif n in unit_pool and unit_pool[n].split('+')[0] in syms:
                tgt, _, plus = unit_pool[n].partition('+')
                key = syms[tgt][1] + int(plus or '0', 0) + a
            elif re.fullmatch(r'@\d+', n) and n in defs:
                key = (defs[n][0], sg['sections'].get(defs[n][0], b'')[defs[n][1]:defs[n][1] + 8]
                       if isinstance(sg['sections'].get(defs[n][0]), bytes) else defs[n][1], a)
            else:
                key = (n, a)
            rel.append((o, t, key))
        res[s] = (sg['sections'][s], rel)
    return res


def data_definition(text, name):
    """(type and declarator, initializer) of an imported object."""
    m = re.search(rf'__declspec\(section "[^"]+"\)\s*(.*?\b{name}\b(?:\[[^\]]*\])*)\s*(?:__attribute__\(\(aligned\(\d+\)\)\))?\s*(=.*?)?;\n#pragma explicit_zero_data reset',
                  text, re.S)
    return (m[1], m[2]) if m else None


def choices(text, name, size, probe, src):
    """Candidate texts defining `name` at its extern declaration."""
    ex = re.search(rf'^extern ((?:[^;\n(]|\([^)\n]*\))*?)\b{name}\b((?:\[[^\]]*\])*)([^;\n]*);', text, re.M)
    imported = data_definition(src, name)
    init = (imported[1] if imported else None) or ''
    if init:
        init = ' ' + re.sub(r'\s+', ' ', init) if '\n' not in init else ' ' + init
    out = []
    if not ex:
        return None, (f'{imported[0]}{init};' if imported else f'u8 {name}[0x{size:X}];'), []
    typ, dims = ex[1], ex[2]
    attr = ex[3] if 'section' not in ex[3] else ''
    uses = [m.start() for m in re.finditer(rf'\b{name}\b', text)]
    if dims.startswith('[]'):
        inner = dims[2:]
        sg = probe(text.replace(ex[0], f'{typ}{name}[1]{inner};', 1))
        one = next((sz for n, s, v, sz, b in (sg or {'defs': ()})['defs'] if n == name), 0)
        n = size // one if one else 0
        if n == 1 and not inner and all(re.match(rf'{name}(\[0\]|\[\];)', text[u:]) for u in uses):
            out.append((f'{typ}{name}{attr}{init};', [(rf'\b{name}\[0\]', name)]))
        if n and n * one == size:
            out.append((f'{typ}{name}[{n}]{inner}{attr}{init};', []))
    else:
        out.append((f'{typ}{name}{dims}{attr}{init};', []))
    return ex, None, out


def number(raw, dbl):
    """The shortest C literal with these bits."""
    v = struct.unpack('>d' if dbl else '>f', raw)[0]
    if v != v or v in (float('inf'), float('-inf')):
        return None
    for prec in range(1, 18):
        s = repr(float(f'{v:.{prec}g}'))
        if struct.pack('>d' if dbl else '>f', float(s)) == raw:
            return s if dbl else s + 'f'


def literals(source, sec, lo, hi, unit, syms, names, probe, path, text, pool):
    """Spell every float constant of the pool in place."""
    new, spelled = text, []
    for n in names:
        ex = re.search(rf'^extern ([^;\n]*?)\b{n}\b((?:\[[^\]]*\])*)[^;\n]*;[^\n]*\n', new, re.M)
        if not ex:
            if re.search(rf'\b{n}\b', new):
                return None, f'{n}: used without a one-line extern'
            continue
        kind = re.sub(r'\b(?:const|static|volatile)\b', '', ex[1]).strip()
        if kind not in ('f32', 'f64', 'float', 'double'):
            return None, f'{n}: {kind!r} is not a float'
        dbl = kind in ('f64', 'double'); lit = number(retail(syms[n][1], 8 if dbl else 4), dbl)
        if lit is None:
            return None, f'{n}: no literal'
        paren = f'({lit})' if lit.startswith('-') else lit
        new = new.replace(ex[0], '', 1)
        if ex[2]:
            new = re.sub(rf'\*{n}\b(?!\[)|\b{n}\[(?:0x)?0\]', paren, new)
        new = re.sub(rf'\b{n}\b', paren, new); spelled.append((n, lit))
    return new, spelled


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    source, sec, lo, hi = args[0], args[1], int(args[2], 16), int(args[3], 16)
    units = json.load(open(UNITS)); unit = next(u for u in units if u['source'] == source)
    syms = symbols(); probe = Probe(unit); pool = unit.get('pool', {})
    names = sorted((n for n, (s, a, z) in syms.items() if s == sec and lo <= a < hi), key=lambda n: syms[n][1])
    path = pathlib.Path('src', source); text = path.read_text()
    owner = {n: pathlib.Path('src', u['source']).read_text() for u in units if u.get('data') and u['module'] == 'main' for n in u['symbols']}
    first = probe(text)
    before = code(first, syms, sec, None, pool)
    # Objects the TU already defines in SEC (a range that extends the unit's existing split) stay as they are.
    defined = {n for n, s, *_ in first['defs'] if s == sec}
    if '--literals' in sys.argv:
        new, info = literals(source, sec, lo, hi, unit, syms, names, probe, path, text, pool)
        why = info if new is None else None
        sg = probe(new) if new else None
        if new and sg is None:
            why = 'compile: ' + probe.error(new)
        if sg:
            blob, want = sg['sections'].get(sec, b''), retail(lo, hi - lo)
            after = code(sg, syms, sec, lo, pool)
            if not blob or len(blob) > len(want) or any(want[len(blob):]) or blob != want[:len(blob)]:
                why = f'pool differs: {blob.hex(" ", 4)} / {want.hex(" ", 4)}'
            elif {k: v[0] for k, v in after.items()} != {k: v[0] for k, v in before.items()}:
                k = next(k for k in before if after.get(k, [b''])[0] != before[k][0])
                x, y = before[k][0], after[k][0]
                why = f'code differs: {sum(x[i:i + 4] != y[i:i + 4] for i in range(0, max(len(x), len(y)), 4))} words'
            elif after != before:
                k = next(k for k in before if after[k] != before[k])
                why = 'targets differ: ' + str([(x, y) for x, y in zip(before[k][1], after[k][1]) if x != y][:3])
        if why:
            print(f'FAIL {source} {sec} {lo:08X}-{hi:08X}: {why}'); return 1
        print(f'OK   {source} {sec} {lo:08X}-{hi:08X}', ' '.join(f'{n}={v}' for n, v in info))
        if '--apply' in sys.argv:
            path.write_text(new)
            return subprocess.run([sys.executable, 'tools/consolidate/tu_own_data.py', source, sec, f'{lo:X}', f'{hi:X}', '--apply']).returncode
        return 0
    edits = []
    for n in [n for n in names if n not in defined]:
        ex, fallback, out = choices(text, n, syms[n][2], probe, owner.get(n, ''))
        edits.append((n, ex, fallback, out))
        if ex and not out:
            raise SystemExit(f'{n}: no sized declaration for {ex[0]!r} (0x{syms[n][2]:X} bytes)')
    reason, won = None, None
    pos = {e[0]: k for k, e in enumerate(edits)}
    styles = ['place', 'group', 'reverse']
    if sec == '.sbss2':
        prefixes = [('const ', ''), ('const ', ' = {0}'), ('static const ', ' = {0}'), ('const ', ' = 0'), ('', '')]
    elif sec in BSS:
        prefixes = [('', ''), ('static ', ''), ('', ' = {0}'), ('', ' = 0')]
    else:
        prefixes = [('', ''), ('static ', ''), ('const ', ''), ('static const ', '')]
    flagsets = [None] + ([['-sdata', '0', '-sdata2', '0']] if sec in ('.bss', '.data', '.rodata') else [])
    base_cf = probe.cf
    for flags, style, (pre, post), pick in itertools.product(flagsets, styles, prefixes, itertools.product(*[range(max(1, len(o))) for _, _, _, o in edits])):
        if style != 'place' and len(edits) == 1:
            continue
        probe.cf = base_cf + (' ' + ' '.join(flags) if flags else '')
        new, subs, defs = text, [], []
        for (n, ex, fallback, out), i in zip(edits, pick):
            decl = out[i][0] if ex else fallback
            subs += out[i][1] if ex else []
            decl = (pre if not decl.startswith(pre.strip() or '\0') else '') + decl
            if pre.endswith('const ') and 'const const' in decl.replace('static ', ''):
                decl = decl.replace('const const', 'const')
            if post and '=' not in decl:
                decl = decl[:-1] + post + ';'
            defs.append(decl)
        have = [e for e in edits if e[1]]
        if not have:
            raise SystemExit(f'{names[0]}: nothing in the TU anchors its definition')
        if style == 'place':
            k = 0
            for (n, ex, fallback, out), decl in zip(edits, defs):
                if ex:
                    new = new.replace(ex[0], '\n'.join(defs[k:pos[n] + 1]), 1); k = pos[n] + 1
                    last = defs[pos[n]]
            if k < len(defs):
                new = new.replace(last, last + '\n' + '\n'.join(defs[k:]), 1)
        else:
            spot = max(have, key=lambda e: text.index(e[1][0]))[1][0]
            block = '\n'.join(defs if style == 'group' else defs[::-1])
            for e in have:
                new = new.replace(e[1][0] + '\n' if e[1][0] != spot else spot, '' if e[1][0] != spot else block, 1)
        for a, b in subs:
            new = re.sub(a, b, new)
        sg = probe(new)
        if sg is None:
            reason = reason or 'compile: ' + probe.error(new); continue
        got = {n: (s, v, z) for n, s, v, z, b in sg['defs']}
        bad = [(n, got.get(n), hex(syms[n][1] - lo), hex(syms[n][2])) for n in names if n not in got or got[n][0] != sec or got[n][1] != syms[n][1] - lo]
        if bad:
            reason = reason or f'layout {bad[:4]}'
            continue
        stray = [k for k, v in pool.items() if v.split('+')[0] in names and k in got and got[k][0] != sec]
        if stray:
            reason = reason or f'private copies outside {sec}: {stray[:3]}'; continue
        after = code(sg, syms, sec, lo, pool)
        if after != before:
            s = next(k for k in before if after.get(k) != before[k])
            reason = reason or 'code differs: ' + ('bytes' if after[s][0] != before[s][0] else str([(x, y) for x, y in zip(before[s][1], after[s][1]) if x != y][:2])); continue
        blob = sg['sections'][sec]
        if sec in BSS:
            if blob > hi - lo:
                reason = reason or f'0x{blob:X} bytes in a 0x{hi - lo:X} range'; continue
        else:
            rel = {o & ~3 for o, *_ in sg['relocs'].get(sec, [])}; want = retail(lo, hi - lo)
            if len(blob) > len(want) or any(want[len(blob):]) or any(i not in rel and blob[i:i + 4] != want[i:min(i + 4, len(blob))] for i in range(0, len(blob), 4)):
                reason = reason or 'initialized bytes differ from retail'; continue
        won = (flags, style, pre + post, defs)
        break
    if not won:
        print(f'FAIL {source} {sec} {lo:08X}-{hi:08X}: {reason}'); return 1
    print(f'OK   {source} {sec} {lo:08X}-{hi:08X} {len(names)} objects {won[:3]}')
    for decl in won[3]:
        print('      ', decl.split('=')[0][:110])
    if '--apply' in sys.argv:
        path.write_text(new)
        if won[0]:
            cf = unit['extra_cflags']
            for opt, val in zip(won[0][::2], won[0][1::2]):
                if opt in cf:
                    cf[cf.index(opt) + 1] = val
                else:
                    cf += [opt, val]
            pathlib.Path(UNITS).write_text(dump_units(units))
            if subprocess.run([sys.executable, 'configure.py', '--version', 'GFZE01'], capture_output=True).returncode:
                raise SystemExit('configure failed')
        return subprocess.run([sys.executable, 'tools/consolidate/tu_own_data.py', source, sec, f'{lo:X}', f'{hi:X}', '--apply']).returncode
    return 0


if __name__ == '__main__':
    sys.exit(main())
