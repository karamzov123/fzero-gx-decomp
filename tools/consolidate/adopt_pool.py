#!/usr/bin/env python3
"""Let one-unit TUs own the private sections their pool map binds to retail data (GFZE01).

  adopt_pool.py [--apply] [--module M] [TU...]

A TU that compiles as one unit emits its own literal pool, strings and (through layout scaffolding) .bss,
and units.json `pool` rebinds those private copies to import units after the compile. When every binding
of a section agrees on one retail base address, the compiled bytes and relocation targets equal the
import units' there, whole import units cover the range and nothing else needs their names, the section
is the TU's own: the import units and the bindings go and the range joins the TU's split.
`fzgx_obj_NAME` objects take their retail name. Run the three-region gate afterwards.
"""
import collections, json, pathlib, re, subprocess, sys
sys.path.insert(0, str(pathlib.Path(__file__).parent)); sys.path.insert(0, 'tools')
import devprobe as d, objsig
import rel_define as R
from fzgx.project import dump_units, read_units

UNITS, IMPORTS = 'config/GFZE01/units.json', 'state/dataimports/GFZE01.json'
ORDER = ['.init', '.text', '.ctors', '.dtors', '.rodata', '.data', '.bss', '.sdata', '.sbss', '.sdata2', '.sbss2']
SECS = ('.rodata', '.data', '.bss', '.sdata', '.sbss', '.sdata2', '.sbss2')


def splits_path(mod): return 'config/GFZE01/splits.txt' if mod == 'main' else f'config/GFZE01/{mod}/splits.txt'
def symbols_path(mod): return 'config/GFZE01/symbols.txt' if mod == 'main' else f'config/GFZE01/{mod}/symbols.txt'


def ranges(st):
    return {m[1]: {a: (int(b, 16), int(c, 16)) for a, b, c in re.findall(r'\t(\S+)\s+start:0x(\w+) end:0x(\w+)', m[2])}
            for m in re.finditer(r'^([^\s:][^:\n]*):\n((?:\t[^\n]*\n)*)', st, re.M)}


def load_syms(mod):
    out = {}
    for line in open(symbols_path(mod)):
        m = re.match(r'(\S+) = (\.\w+):0x(\w+);(?:.*?size:0x(\w+))?', line)
        if m:
            out[m[1]] = (m[2], int(m[3], 16), int(m[4] or '0', 16))
    return out


def pieces(src):
    """(preamble, [(name, block text)]) of a data-import unit, or None."""
    text = pathlib.Path('src', src).read_text()
    found = []
    for m in R.BLOCK.finditer(text):
        x = R.DEF.match(m[1])
        if not x:
            return None
        found.append((m.start(), x['name'], m[0]))
    rest = R.BLOCK.sub('', text)
    bss = [(text.index(m[0]), m['name'], m[0] + '\n') for m in R.BSSDEF.finditer(rest)]
    found = sorted(found + bss)
    pre = R.BSSDEF.sub('', rest)
    return pre.rstrip() + '\n', [(n, b) for _, n, b in found]


def size(b): return len(b) if isinstance(b, bytes) else b


def main():
    apply = '--apply' in sys.argv
    args = sys.argv[1:]
    only = args[args.index('--module') + 1] if '--module' in args else None
    tus = {a for a in args if a.endswith('.c')}
    units = read_units(UNITS); imports = json.load(open(IMPORTS)); nu = d.ninja_units()
    cnt = collections.Counter((u['module'], u.get('tu') or u['source']) for u in units if not u.get('data'))
    # Only objects build.ninja still produces: build/ keeps stale objects of renamed or retired units.
    ninja = pathlib.Path('build.ninja').read_text().replace('$\n', '')
    built = {o for outs in re.findall(r'^build ([^:\n]*):', ninja, re.M) for o in outs.split() if o.endswith('.o')}
    objs = [str(p) for p in pathlib.Path('build/GFZE01').rglob('*.o') if '/obj/' not in str(p) and str(p) in built]
    need = collections.defaultdict(set)
    for i in range(0, len(objs), 400):
        for line in subprocess.run(['build/binutils/powerpc-eabi-nm', '-u', '-A', *objs[i:i + 400]], capture_output=True, text=True).stdout.splitlines():
            f, _, n = line.partition(':'); need[n.split()[-1]].add(f)
    texts = {}; symtab = {}; fresh_sources = set()
    for u in list(units):
        if u.get('data') or u.get('asm') or not u.get('pool') or (only and u['module'] != only):
            continue
        mod, tu = u['module'], u.get('tu') or u['source']
        if cnt[mod, tu] != 1 or (tus and tu not in tus) or u.get('own'):
            continue
        k = next((k for k in (f'src/{u["source"]}', f'build/GFZE01/gen/{u["source"]}') if k in nu), None)
        if not k:
            continue
        st = texts.setdefault(mod, open(splits_path(mod)).read()); syms = symtab.setdefault(mod, load_syms(mod))
        rg = ranges(st); own = rg[u['source']]; path = pathlib.Path('src', tu); text = path.read_text()
        mv, cf = nu[k]; sg = R.compile_text(text, mv, cf)
        if sg is None:
            continue
        defs = {n: (s, v, z) for n, s, v, z, b in sg['defs']}
        pool = u['pool']
        for sec in SECS:
            n = size(sg['sections'].get(sec, 0) or 0)
            if not n or sec in own:
                continue
            tag = f'{mod} {tu} {sec} {n:#x}'
            bases = {}
            for p, v in pool.items():
                t, _, plus = v.lstrip('=+').partition('+')
                if t not in syms or syms[t][0] != sec:
                    continue
                at = syms[t][1] + int(plus or '0', 0)
                if p == f'...{sec[1:]}.0':
                    bases[p] = at
                elif p in defs and defs[p][0] == sec:
                    bases[p] = at - defs[p][1]
            if not bases:
                print('NOBASE', tag); continue
            if len(set(bases.values())) != 1:
                print('BASES ', tag, {hex(b) for b in bases.values()}); continue
            lo = next(iter(bases.values())); hi = lo + n
            donors, cuts, other = [], {}, []
            over = []
            for src, r in rg.items():
                if sec in r and r[sec][0] < hi and r[sec][1] > lo:
                    du = next((x for x in units if x['module'] == mod and x['source'] == src), None)
                    if du is None or not du.get('data'):
                        other.append(src)
                    else:
                        over.append((r[sec], du))
            over.sort(key=lambda x: x[0])
            if other or not over:
                print('RANGE ', tag, f'{lo:#x}-{hi:#x}', other); continue
            starts = sorted(syms[s][1] for _, x in over for s in x['symbols']) + [over[-1][0][1]]
            hi = min((a for a in starts if a >= hi), default=over[-1][0][1])
            why = None
            if over[0][0][0] > lo or any(a[0][1] != b[0][0] for a, b in zip(over, over[1:])):
                why = 'hole'
            for r, x in over:
                for s in x['symbols']:
                    a, z = syms[s][1], syms[s][2]
                    if a < lo < a + z or a < hi < a + z:
                        why = f'{s} {a:#x}+{z:#x} straddles'
            if hi % 8 and hi != over[-1][0][1] or lo % 8 and lo != over[0][0][0]:
                why = f'unaligned {lo:#x} {hi:#x}'
            for r, x in over:
                if r[0] < lo or r[1] > hi:
                    pc = pieces(x['source'])
                    if pc is None or sorted(q for q, _ in pc[1]) != sorted(x['symbols']):
                        why = f'{x["source"]} cannot be cut'
                    else:
                        cuts[x['source']] = pc
            if why:
                print('RANGE ', tag, f'{lo:#x}-{hi:#x}', why); continue
            donors = [x for _, x in over]
            if any(x['source'] in fresh_sources for x in donors):
                print('LATER ', tag); continue
            # bytes and relocations
            names = [s for x in donors for s in x['symbols'] if lo <= syms[s][1] < hi]
            why = None
            b2 = {s: own[s][0] if s in own else None for s in SECS}; b2[sec] = lo
            blob = sg['sections'][sec]
            if sec not in ('.bss', '.sbss', '.sbss2'):
                exp = bytearray(hi - lo); want = {}
                for x in donors:
                    o = objsig.sig(pathlib.Path('build/GFZE01/src', x['source'][:-2] + '.o')); a = rg[x['source']][sec][0]
                    bb = o['sections'].get(sec, b'')
                    for q in range(max(a, lo), min(a + len(bb), hi)):
                        exp[q - lo] = bb[q - a]
                    for off, t2, nn, ad in o['relocs'].get(sec, []):
                        if lo <= a + off < hi:
                            want[a + off] = (t2, R.key_of(nn, ad, o, syms, {}, {sec: a}))
                got = {lo + off: (t2, R.key_of(nn, ad, sg, syms, pool, b2)) for off, t2, nn, ad in sg['relocs'].get(sec, [])}
                if blob != bytes(exp[:len(blob)]) or any(exp[len(blob):]):
                    q = next((q for q in range(len(blob)) if blob[q] != exp[q]), len(blob)); why = f'bytes at {lo + q:#x}'
                elif got != want:
                    q = min(x for x in set(got) | set(want) if got.get(x) != want.get(x)); why = f'reloc at {q:#x} {got.get(q)} {want.get(q)}'
            if why:
                print('BYTES ', tag, f'{lo:#x}-{hi:#x}', why); continue
            mine = {f'build/GFZE01/src/{u["source"][:-2]}.o'} | {f'build/GFZE01/src/{x["source"][:-2]}.o' for x in donors if x['source'] not in cuts}
            # retail names
            new = text; ren = []
            for p, v in pool.items():
                if p.startswith('fzgx_obj_') and p in defs and defs[p][0] == sec and v == p[9:]:
                    cand = re.sub(rf'^extern [^;\n]*\b{v}\b[^;\n]*;[^\n]*\n', '', new, flags=re.M)
                    cand = re.sub(rf'\b{p}\b', v, cand)
                    s2 = R.compile_text(cand, mv, cf)
                    if s2 and s2['sections'] == sg['sections']:
                        new = cand; ren.append(v)
            s2 = R.compile_text(new, mv, cf) if ren else sg
            d2 = {n: s for n, s, v, z, b in s2['defs'] if b == 1}
            extents = {n: (lo + v, z) for n, s, v, z, b in s2['defs'] if b == 1 and s == sec}
            mismatched = [(n, extents[n], (syms[n][1], syms[n][2])) for n in names
                          if n in extents and (extents[n][0] != syms[n][1]
                                              or syms[n][2] and extents[n][1] != syms[n][2])]
            if mismatched:
                print('EXTENT', tag, mismatched); continue
            ext = [x for x in names if any(f not in mine for f in need.get(x, ())) and d2.get(x) != sec]
            if ext:
                print('EXTREF', tag, f'{lo:#x}-{hi:#x}', len(ext), ext[:4], [sorted(f for f in need[x] if f not in mine)[0].split('/')[-1] for x in ext[:4]]); continue
            used = {n for s in s2['sections'] if s.startswith('.text') or s == sec for _, _, n, _ in s2['relocs'].get(s, [])}
            undefd = [x for x in names if x in used and x not in d2 and x not in {n for n, *_ in s2['defs']}]
            if undefd:
                print('SELF  ', tag, undefd[:4]); continue
            prim = re.search(r'#pragma section code_type "\.fzgxpool"\n.*?#pragma section code_type "\.text"\n\n?', new, re.S)
            if prim:
                bare = new.replace(prim[0], '', 1); s3 = R.compile_text(bare, mv, cf)
                same = lambda a, b: {k: v for k, v in a['sections'].items() if k != '.fzgxpool'} == {k: v for k, v in b['sections'].items() if k != '.fzgxpool'}
                if s3 and same(s3, s2) and not re.search(r'fzgxpool', bare):
                    new, s2 = bare, s3
            # global definitions must sit at their retail addresses
            wrong = [x for x, s, v, z, b in s2['defs'] if s == sec and x in syms and syms[x][0] == sec and syms[x][1] != lo + v]
            if wrong:
                print('PLACE ', tag, wrong[:4]); continue
            print('OK    ', tag, f'{lo:#x}-{hi:#x} donors {len(donors)} cut {len(cuts)} renamed {len(ren)} mf {u.get("matching_for", "all")}')
            if not apply:
                continue
            if new != text:
                path.write_text(new); text = new; sg = s2; defs = {n: (s, v, z) for n, s, v, z, b in sg['defs']}
            gone = {x['source'] for x in donors}; fresh = []
            for x in donors:
                r = rg[x['source']][sec]
                pathlib.Path('src', x['source']).unlink()
                line = re.search(rf'^{re.escape(x["source"])}:\n(?:\t.*\n)*\n?', st, re.M)[0]
                repl = ''
                if x['source'] in cuts:
                    pre, blocks = cuts[x['source']]
                    for side in ('low', 'high'):
                        part = [(q, b) for q, b in blocks if (syms[q][1] < lo if side == 'low' else syms[q][1] >= hi)]
                        if not part:
                            continue
                        a, z = (r[0], lo) if side == 'low' else (hi, r[1])
                        first = min(part, key=lambda q: syms[q[0]][1])[0]
                        dest = str(pathlib.Path(x['source']).parent / f'{first}.c')
                        pathlib.Path('src', dest).write_text(pre + '\n' + '\n'.join(b for _, b in part))
                        nm = [s for s in x['symbols'] if s in {q for q, _ in part}]
                        fresh.append(dict(x, source=dest, symbols=nm))
                        repl += f'{dest}:\n\t{sec:<11} start:0x{a:08X} end:0x{z:08X} align:8\n\n'
                        for s in nm:
                            if f'{mod}:{s}' in imports:
                                imports[f'{mod}:{s}'].update(source=dest, unit_start=a, unit_size=z - a, section_size=z - a)
                st = st.replace(line, repl, 1)
                for s in x['symbols']:
                    if lo <= syms[s][1] < hi:
                        imports.pop(f'{mod}:{s}', None)
            at = next(i for i, x in enumerate(units) if x['module'] == mod and x['source'] in gone)
            units[at:at] = fresh; fresh_sources |= {x['source'] for x in fresh}
            units = [x for x in units if not (x['module'] == mod and x.get('data') and x['source'] in gone and x not in fresh)]
            pool = {p: v for p, v in pool.items() if v.lstrip('=+').split('+')[0] not in syms or syms[v.lstrip('=+').split('+')[0]][0] != sec
                    or not lo <= syms[v.lstrip('=+').split('+')[0]][1] < hi}
            if pool: u['pool'] = pool
            else: u.pop('pool', None)
            m = re.search(rf'^{re.escape(u["source"])}:\n((?:\t.*\n)*)', st, re.M)
            rows = m[1].splitlines(True) + [f'\t{sec:<11} start:0x{lo:08X} end:0x{hi:08X} align:{8 if lo % 8 == 0 else 4}\n']
            rows.sort(key=lambda l: ORDER.index(l.split()[0]))
            st = st[:m.start(1)] + ''.join(rows) + st[m.end(1):]
            texts[mod] = st; rg = ranges(st); own = rg[u['source']]
    if apply:
        for mod, st in texts.items():
            pathlib.Path(splits_path(mod)).write_text(st.rstrip('\n') + '\n')
        pathlib.Path(UNITS).write_text(dump_units(units))
        pathlib.Path(IMPORTS).write_text(json.dumps(imports, indent=2, sort_keys=True) + '\n')


if __name__ == '__main__':
    main()
