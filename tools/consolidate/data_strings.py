#!/usr/bin/env python3
"""Merge contiguous .data import units of a REL and write their string literals as literals (GFZE01).

  data_strings.py MODULE [--apply] [--only 0xLO]

The importer cut every retail string literal into its own object. `char *names[] = {"a", "b"}` makes MWCC
emit the strings, then the table, so a contiguous run of data-import units is one sequence of
definitions. A string becomes a literal when only tables of the same merged unit point at it and MWCC's
emission order (first use, equal strings shared) puts it at its retail address; every other object keeps
its name and place. A string that repeats an earlier literal of the unit starts a new unit: MWCC shares
equal strings, so retail had a file boundary there. A merged unit must reproduce the old units' bytes
and relocation targets. Run the three-region gate afterwards.
"""
import collections, json, pathlib, re, struct, subprocess, sys, tempfile
sys.path.insert(0, str(pathlib.Path(__file__).parent)); sys.path.insert(0, 'tools')
import devprobe as d, objsig
from fzgx.project import dump_units, read_units

UNITS, IMPORTS = 'config/GFZE01/units.json', 'state/dataimports/GFZE01.json'
NATIVE_STRING = r'char \w+\[\d*\] __attribute__\(\(aligned\(\d+\)\)\) = "[^"\\\n]+";\n'
BLOCK = re.compile(
    r'^#pragma explicit_zero_data on\n__declspec\(section "\.data"\) '
    r'(?P<forced>.*?)^#pragma explicit_zero_data reset\n'
    rf'|^(?P<native>{NATIVE_STRING})',
    re.M | re.S,
)
DEF = re.compile(r'(?P<decl>.*?\b(?P<name>\w+)(?P<dims>(?:\[[^\]]*\])*)) __attribute__\(\(aligned\((?P<align>\d+)\)\)\)(?: = (?P<init>.*))?;\s*$', re.S)
PTR = re.compile(r'(?:\(u8 \*\)&|(?<![\w&]))([A-Za-z_]\w*_\w+)\b(?!\s*[\w\[.+(])')
ESC = re.compile(r'\\(?:x[0-9A-Fa-f]{2}|[0-7]{1,3}|.)', re.S)


def literal_bytes(init):
    """Length of a C string initializer without its NUL, or None."""
    parts = re.findall(r'"((?:[^"\\]|\\.)*)"', init)
    if not parts or re.sub(r'"(?:[^"\\]|\\.)*"', '', init).strip():
        return None
    return sum(len(ESC.sub('x', p).encode('shift_jis', 'replace')) for p in parts)


class Obj:
    def __init__(self, unit, text, syms):
        m = DEF.match(text)
        if not m:
            raise ValueError(f'{unit}: cannot parse {text[:80]!r}')
        self.unit, self.text, self.name, self.align, self.init = unit, text, m['name'], int(m['align']), m['init']
        self.decl = m['decl']; self.addr, self.size = syms[self.name]
        n = literal_bytes(self.init) if self.init and re.match(r'(?:const )?char \w+\[\d*\]$', self.decl) else None
        self.string = n is not None and n + 1 == self.size and '\0' not in self.init
        self.ptrs = PTR.findall(self.init or '')
        self.retyped, self.fixed = None, False


def compile_unit(text, mv, cf):
    with tempfile.TemporaryDirectory() as td:
        obj = d.compile_text(text, mv, cf, td)
        if obj is None:
            return None
        p = pathlib.Path(td, 'u.o'); p.write_bytes(obj)
        return objsig.sig(p)


def resolved(sg, base, syms):
    defs = {n: v for n, s, v, *_ in sg['defs'] if s == '.data'}
    out = {}
    for o, t, n, a in sg['relocs'].get('.data', []):
        if n in defs:
            out[o] = (t, base + defs[n] + a)
        elif n.startswith('...data') or n == '.data':
            out[o] = (t, base + a)
        else:
            out[o] = (t, syms[n][0] + a if n in syms else (n, a))
    return out


def simulate(objs, lits, base):
    """First (object, reason) whose address the emission order would miss, else None."""
    by = {o.name: o for o in objs}
    cur, seen = base, {}
    for o in objs:
        if o.name in lits:
            continue
        for p in o.ptrs:
            if p in lits and p not in seen.values():
                s = by[p]
                if s.init in seen:
                    return s, 'dup'
                cur = (cur + 3) & ~3
                if cur != s.addr:
                    return s, 'order'
                seen[s.init] = p; cur += s.size
        cur = (cur + o.align - 1) & ~(o.align - 1)
        if cur != o.addr:
            return o, 'place'
        cur += o.size
    return None


def choose(objs, external):
    """Literal set for one unit: every eligible string that lands at its retail address."""
    names = {o.name for o in objs}
    users = collections.defaultdict(set)
    for o in objs:
        for p in o.ptrs:
            users[p].add(o.name)
    lits = {o.name for o in objs if o.string and users[o.name] and not external(o.name, names)}
    while True:
        bad = simulate(objs, lits, objs[0].addr)
        if bad is None:
            return lits, None
        o, why = bad
        if why == 'dup':
            return lits, o
        if o.name in lits:
            lits.discard(o.name)
        else:       # a named object missed its place: the literals pulled before it are out of order
            prev = [x for x in objs if x.name in lits and x.addr < o.addr]
            late = [p for p in o.ptrs if p in lits]
            drop = next((p for p in late), None) or (prev[-1].name if prev else None)
            if drop is None:
                return None, o
            lits.discard(drop)


def emit(objs, lits, pre):
    by = {o.name: o for o in objs}
    body = []
    for o in objs:
        if o.name in lits:
            continue
        text = o.text if o.init is None else o.text[:o.text.index(' = ')] + PTR.sub(lambda m: ('(u8 *)' if m[0] != m[1] else '') + re.sub(r'\s*\n\s*', ' ', by[m[1]].init) if m[1] in lits else m[0], o.text[o.text.index(' = '):])
        if re.fullmatch(NATIVE_STRING, text):
            body.append(text)
        else:
            body.append('#pragma explicit_zero_data on\n__declspec(section ".data") ' + text + '#pragma explicit_zero_data reset\n')
    return pre(lits) + '\n' + '\n'.join(body)


def header(inc):
    p = pathlib.Path('include', re.search(r'"([^"]+)"', inc)[1])
    return p.read_text() if p.exists() else ''


def types_of(inc):
    return set(re.findall(r'^\}\s*(\w+);', header(inc), re.M)) | set(re.findall(r'^typedef [^{};]*\b(\w+);', header(inc), re.M)) | set(re.findall(r'^struct (\w+) \{', header(inc), re.M))


def externs_of(inc):
    return set(re.findall(r'^extern [^;]*?\b(\w+)(?:\[[^\]]*\])*;', header(inc), re.M))


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--')]
    mod = args[0]; only = int(sys.argv[sys.argv.index('--only') + 1], 16) if '--only' in sys.argv else None
    splits = f'config/GFZE01/{mod}/splits.txt'; st = open(splits).read()
    syms = {}
    for line in open(f'config/GFZE01/{mod}/symbols.txt'):
        m = re.match(r'(\S+) = \.data:0x(\w+);(?:.*?size:0x(\w+))?', line)
        if m:
            syms[m[1]] = (int(m[2], 16), int(m[3] or '0', 16))
    units = read_units(UNITS); imports = json.load(open(IMPORTS)); nu = d.ninja_units()
    rng = {}
    for u in units:
        if u['module'] == mod and u.get('data'):
            b = re.search(rf'^{re.escape(u["source"])}:\n((?:\t.*\n)*)', st, re.M)[1]
            r = re.findall(r'\t(\.\w+)\s+start:0x(\w+) end:0x(\w+)', b)
            if len(r) == 1 and r[0][0] == '.data':
                rng[u['source']] = (int(r[0][1], 16), int(r[0][2], 16), u)
    # names that any other object needs
    data_objs = {'build/GFZE01/src/' + s[:-2] + '.o': s for s in rng}
    need = collections.defaultdict(set)
    files = [str(p) for p in pathlib.Path('build/GFZE01').rglob('*.o') if f'/{mod}/obj/' not in str(p)]
    for i in range(0, len(files), 400):
        cur = None
        out = subprocess.run(['build/binutils/powerpc-eabi-nm', '-u', '-A', *files[i:i + 400]], capture_output=True, text=True).stdout
        for line in out.splitlines():
            f, _, n = line.partition(':'); n = n.split()[-1]
            if n in syms:
                need[n].add(data_objs.get(f, f))
    # retail references from code, by name
    retail = sorted(str(p) for p in pathlib.Path(f'build/GFZE01/{mod}/obj').rglob('*.o') if '/data/' not in str(p))
    for i in range(0, len(retail), 400):
        out = subprocess.run(['build/binutils/powerpc-eabi-nm', '-u', '-A', *retail[i:i + 400]], capture_output=True, text=True).stdout
        for line in out.splitlines():
            n = line.split()[-1]
            if n in syms:
                need[n].add('retail')
    runs = []
    for src in sorted(rng, key=lambda s: rng[s][0]):
        a, b, u = rng[src]
        key = (u.get('matching_for'), u.get('mw_version'), tuple(u.get('extra_cflags') or ()))
        if runs and runs[-1][1] == a and runs[-1][2] == key:
            runs[-1][1] = b; runs[-1][3].append(src)
        else:
            runs.append([a, b, key, [src]])
    merged, removed, lit_count = [], set(), 0
    for lo, hi, key, srcs in runs:
        if len(srcs) < 2 or (only is not None and lo != only):
            continue
        objs, incs, externs, expect = [], [], {}, bytearray(hi - lo); reloc = {}
        try:
            for s in srcs:
                text = pathlib.Path('src', s).read_text()
                found = [Obj(s, m['forced'] or m['native'], syms) for m in BLOCK.finditer(text)]
                rest = BLOCK.sub('', text)
                for line in rest.splitlines():
                    if line.startswith('#include'):
                        if line not in incs: incs.append(line)
                    elif line.startswith('extern '):
                        n = re.search(r'\b(\w+)(?:\[[^\]]*\])*;', line) or re.search(r'\b(\w+)\([^()]*\);', line)
                        if not n: raise ValueError(f'{s}: {line}')
                        externs.setdefault(n[1], []).append(line)
                    elif line.strip() and not line.startswith('/*'):
                        raise ValueError(f'{s}: preamble {line!r}')
                objs += found
                sg = objsig.sig(pathlib.Path('build/GFZE01/src', s[:-2] + '.o'))
                a = rng[s][0]; blob = sg['sections']['.data']
                expect[a - lo:a - lo + len(blob)] = blob
                for o, v in resolved(sg, a, syms).items():
                    reloc[a - lo + o] = v
        except (ValueError, KeyError) as e:
            print(f'SKIP {lo:#x}-{hi:#x} {len(srcs)} units: {e}'); continue
        objs.sort(key=lambda o: o.addr)
        unit_of = {o.name: o.unit for o in objs}
        local = {o.name for o in objs}

        def external(n, names, srcs_of=None):
            inside = {unit_of[x] for x in names}
            for r in need[n]:
                if r not in inside:
                    return True
            return False

        def pre(defined):
            def text(lits):
                kept = [o for o in defined if o.name not in lits]
                types = {w for o in kept for w in re.findall(r'\b[A-Za-z_]\w*\b', o.decl)} | {'u8'}
                need_inc = [i for i in incs if i != '#include "types.h"' and types & types_of(i)]
                # one header per type name, the most specific first
                have, keep = set(), []
                for i in sorted(need_inc, key=lambda i: ('/data/' not in i, i)):
                    new = (types & types_of(i)) - have
                    if new:
                        keep.append(i); have |= types_of(i)
                out = ['/* Imported data, string literals restored by tools/consolidate/data_strings.py; provenance in state/dataimports/. */', '#include "types.h"'] + keep + ['']
                own, done = {o.name: o for o in kept}, set()
                for o in kept:
                    for n in re.findall(r'\b(?:lbl|fn)_\w+|\b\w+(?=\b)', o.init or ''):
                        if n in done or n in lits or (n not in own and n not in externs and not re.match(r'lbl_\d+_(?:data|bss|rodata)_', n)):
                            continue
                        if n in own:
                            if own[n].addr > o.addr and not any(n in externs_of(i) for i in keep):
                                out.append(f'extern {own[n].decl};'); done.add(n)
                        elif not any(n in externs_of(i) for i in keep):
                            done.add(n)
                            lines = externs.get(n) or [f'extern {"u8" if re.search(rf"&{n}" + chr(92) + "b", o.init) else "char"} {n}[];']
                            out.append(next((l for l in lines if '[]' not in l), lines[0]))
                return '\n'.join(out) + '\n'
            return text

        todo = [objs]
        i = 0
        while i < len(todo):
            part = todo[i]
            lits, dup = choose(part, external)
            if dup is not None or lits is None:
                # cut at the last 8-aligned object boundary at or before the repeated string that follows a non-string
                at = [k for k, o in enumerate(part) if k and o.addr <= dup.addr and o.addr % 8 == 0 and not part[k - 1].string]
                at = at or [k for k, o in enumerate(part) if k and o.addr <= dup.addr and o.addr % 8 == 0]
                if not at:
                    print(f'SKIP at {dup.name}: no boundary'); i += 1; continue
                todo[i:i + 1] = [part[:at[-1]], part[at[-1]:]]
                continue
            mv, cf = nu['src/' + srcs[0]]
            text = emit(part, lits, pre(part))
            sg = compile_unit(text, mv, cf)
            a = part[0].addr; z = todo[i + 1][0].addr if i + 1 < len(todo) else hi
            why = None
            if sg is None:
                import shlex
                with tempfile.TemporaryDirectory() as td:
                    pathlib.Path(td, 'u.c').write_text(text)
                    r = subprocess.run(['build/tools/wibo', f'build/compilers/{mv}/mwcceppc.exe'] + shlex.split(cf) + ['-c', td + '/u.c', '-o', td + '/u.o'], capture_output=True, text=True)
                why = 'compile ' + ' '.join((r.stdout + r.stderr).split())[-330:]
            else:
                blob = sg['sections'].get('.data', b'')
                got = resolved(sg, a, syms)
                want = {o - (a - lo): v for o, v in reloc.items() if a - lo <= o < z - lo}
                exp = bytes(expect[a - lo:z - lo])
                if len(blob) > z - a or blob != exp[:len(blob)] or any(exp[len(blob):]):
                    k = next((q for q in range(min(len(blob), len(exp))) if blob[q] != exp[q]), min(len(blob), len(exp)))
                    why = f'bytes at {a + k:#x}'
                elif got != want:
                    q = min(x for x in set(got) | set(want) if got.get(x) != want.get(x)); why = f'reloc at {a + q:#x}: {got.get(q)} {want.get(q)}'
                elif any(s in sg['sections'] and sg['sections'][s] for s in ('.rodata', '.bss', '.sdata', '.sdata2')):
                    why = 'stray section'
            named = [o.name for o in part if o.name not in lits]
            bad = re.search(r"identifier '(\w+)' redeclared|illegal initialization|illegal implicit conversion|'\}' expected", why or '')
            x = bad and bad[1] and next((o for o in part if o.name == bad[1]), None)
            if x is not None and not x.retyped and not x.fixed:
                # a shared header declares the object: define it with that type
                alt = None
                for inc in [l for l in text.splitlines() if l.startswith('#include') and '/data/' not in l]:
                    m = re.search(rf'^extern ([^;\n]*?\b{x.name}\b(?:\[[^\]]*\])*);', header(inc), re.M)
                    alt = alt or (m and m[1])
                if alt and '[]' not in alt and not (x.string and not alt.startswith(('char', 'const char'))):
                    x.retyped = x.decl, x.text
                    x.text = x.text.replace(x.decl, alt, 1); x.decl = alt
                    continue
            if why and why.startswith('compile'):
                back = [o for o in part if o.retyped]
                if x is None and back:      # the shared type does not take this initializer
                    for o in back:
                        (o.decl, o.text), o.retyped, o.fixed = o.retyped, None, True
                    continue
                if x is not None and len(part) > 1:
                    k = part.index(x)
                    cut = [q for q in range(1, len(part)) if part[q].addr % 8 == 0]
                    before = [q for q in cut if q <= k]; after = [q for q in cut if q > k]
                    here = ([before[-1]] if before else []) + ([after[0]] if after else [])
                    if here:
                        b = [0] + here + [len(part)]
                        todo[i:i + 1] = [part[p:q] for p, q in zip(b, b[1:])]
                        continue
            if why:
                print(f'FAIL {a:#x}-{z:#x} {len(part)} objects: {why}')
            else:
                old = {o.unit for o in part}
                print(f'OK   {a:#x}-{z:#x} units {len(old)} -> 1, literals {len(lits)}, named {len(named)}')
                merged.append((a, z, part, lits, text, sg))
            i += 1
        # a unit may only be replaced if every one of its objects merged into parts that verified
    if '--apply' not in sys.argv:
        return
    done = {o.name for _, _, part, *_ in merged for o in part}
    blocked = set()
    for s in rng:
        names = [n for n in rng[s][2]['symbols']]
        k = [n in done for n in names]
        if any(k) and not all(k):
            blocked.add(s)
    merged = [m for m in merged if not any(o.unit in blocked for o in m[2])]
    old_all = {o.unit for m in merged for o in m[2]}
    template = {src: u for src, (_, _, u) in rng.items()}
    at = min(i for i, u in enumerate(units) if u['module'] == mod and u['source'] in old_all)
    units = [u for u in units if not (u['module'] == mod and u['source'] in old_all)]
    for s in old_all:
        pathlib.Path('src', s).unlink()
        st = re.sub(rf'^{re.escape(s)}:\n(?:\t.*\n)*\n?', '', st, count=1, flags=re.M)
    if not st.endswith('\n\n'):
        st = st.rstrip('\n') + '\n\n'
    new_units = []
    for a, z, part, lits, text, sg in sorted(merged, key=lambda m: m[0]):
        named = [o.name for o in part if o.name not in lits]
        dest = f'rel/{mod}/data/{named[0]}.c'
        pathlib.Path('src', dest).write_text(text)
        head = dict(template[part[0].unit]); head['source'], head['symbols'] = dest, named
        new_units.append(head)
        st += f'{dest}:\n\t.data       start:0x{a:08X} end:0x{z:08X} align:8\n\n'
        for o in part:
            rec = imports.get(f'{mod}:{o.name}')
            if o.name in lits:
                imports.pop(f'{mod}:{o.name}', None)
                h = pathlib.Path(f'include/rel/{mod}/data/{o.name}.h')
                if h.exists(): h.unlink()
            elif rec:
                rec.update(source=dest, unit_start=a, unit_size=z - a, section_size=len(sg['sections']['.data']), literals=True)
    units[at:at] = new_units
    st = st.rstrip('\n') + '\n'
    pathlib.Path(UNITS).write_text(dump_units(units)); pathlib.Path(splits).write_text(st)
    pathlib.Path(IMPORTS).write_text(json.dumps(imports, indent=2, sort_keys=True) + '\n')
    print('applied', len(merged), 'units; literals', sum(len(m[3]) for m in merged))


if __name__ == '__main__':
    main()
