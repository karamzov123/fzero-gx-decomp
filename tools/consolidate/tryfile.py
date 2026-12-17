"""Compile a whole candidate file in place of a collapsed source file, with that unit's exact build flags, for
every region the unit builds, and report the functions whose bytes differ from the current file's object.

  tryfile.py FILE CAND [--show FN]... [--write] [--vs-build]

FILE is the tracked source (e.g. src/dol/adx/adx_dcd5.c), CAND a rewritten copy. Prints SAME, or per function
`DIFF name words` (or the size change) and per region; --show prints an objdump diff of FN (USA object);
--write copies CAND over FILE when every region is byte-identical. The current file must match retail (build
first), so "SAME" means the candidate links byte-exact too; run ninja and lint before committing.
--vs-build compares against each region's built object (build/<region>/...o from the last matching build) instead
of compiling FILE: use it when a header change already broke the current file; SAME then means the semantic
object signatures (sections, relocations, symbols) agree.
"""
import sys, json, tempfile, pathlib, subprocess, difflib, re
sys.path.insert(0, str(pathlib.Path(__file__).parent)); sys.path.insert(0, 'tools')
import devprobe as d, pragma_prune as pp, objsig


def funcs(obj):
    sg = objsig.sig(obj); t = sg['sections'].get('.text', b'')
    return {n: t[v:v + sz] for n, s, v, sz, _ in sg['defs'] if s == '.text' and sz}


def dis(obj, fn):
    out = subprocess.run(['build/binutils/powerpc-eabi-objdump', '-dr', f'--disassemble={fn}', str(obj)],
                         capture_output=True, text=True).stdout
    if f'<{fn}>' not in out: return []
    body = out[out.index(f'<{fn}>'):]
    return [re.sub(r'^\s*[0-9a-f]+:\s+(?:[0-9a-f]{2} ){4}\s*', '', l) for l in body.splitlines()[1:] if l.strip()]


def main(argv):
    path, candp = argv[0], argv[1]
    show = [argv[i + 1] for i, a in enumerate(argv) if a == '--show']
    text = pathlib.Path(path).read_text(); cand = pathlib.Path(candp).read_text()
    units = json.load(open('config/GFZE01/units.json')); nu = d.ninja_units()
    us = [u for u in pp.units_of(path, units) if not u.get('data')]
    if not us: print('no unit for', path); return 2
    u = us[0]
    key = f"build/GFZE01/gen/{u['source']}" if u.get('tu') else f"src/{u['source']}"
    mv, cf = nu[key]
    regions = d.versions_of(u)
    with tempfile.TemporaryDirectory() as td:
        b = d.compile_all(pp.gen(u, cand), mv, cf, td, u)
        if '--vs-build' in argv:
            rel = key[len('build/GFZE01/'):] if key.startswith('build/') else key
            objs = [pathlib.Path(f'build/{v}') / pathlib.Path(rel).with_suffix('.o') for v in regions]
            objs = [o if o.exists() else pathlib.Path(str(o).replace('/gen/', '/src/', 1)) for o in objs]
            if not all(o.exists() for o in objs): print('NO BUILT OBJECT', [str(o) for o in objs if not o.exists()]); return 2
            a = [o.read_bytes() for o in objs]
            if None not in b:
                def canon(x):
                    q = pathlib.Path(td) / 'c.o'; q.write_bytes(x); return objsig.canon(objsig.sig(q))[0]
                b = [x if canon(x) != canon(y) else y for x, y in zip(b, a)]
        else:
            a = d.compile_all(pp.gen(u, text), mv, cf, td, u)
        if None in a: print('CURRENT FILE DOES NOT COMPILE'); return 2
        if None in b:
            cp = pathlib.Path(td) / 'u.c'; cp.write_text(pp.gen(u, cand))
            import shlex
            r = subprocess.run(['build/tools/wibo', f'build/compilers/{mv}/mwcceppc.exe'] + shlex.split(cf)
                               + ['-c', str(cp), '-o', str(pathlib.Path(td) / 'u.o')], capture_output=True, text=True)
            print('COMPILE FAIL'); print((r.stdout + r.stderr)[-2500:]); return 1
        if a == b:
            print('SAME')
            if '--write' in argv: pathlib.Path(path).write_text(cand); print('written')
            return 0
        total = 0
        for ri, reg in enumerate(regions):
            if a[ri] == b[ri]: continue
            pa = pathlib.Path(td) / f'a{ri}.o'; pb = pathlib.Path(td) / f'b{ri}.o'
            pa.write_bytes(a[ri]); pb.write_bytes(b[ri])
            fa, fb = funcs(pa), funcs(pb); n = 0
            for f in fa:
                if fa[f] != fb.get(f):
                    x, y = fa[f], fb.get(f, b'')
                    w = (sum(1 for k in range(0, len(x), 4) if x[k:k + 4] != y[k:k + 4]) if len(x) == len(y)
                         else f'size {len(x)}->{len(y)}')
                    print(f'{reg} DIFF {f} {w}'); n += 1
            for f in fb:
                if f not in fa: print(f'{reg} EXTRA {f}'); n += 1
            if not n:
                sa, sb = objsig.sig(pa)['sections'], objsig.sig(pb)['sections']
                diff = sorted(s for s in set(sa) | set(sb) if sa.get(s) != sb.get(s))
                print(f'{reg} code identical; sections differ: {", ".join(diff) or "(symbols/relocations only)"}')
                if not diff:
                    ca, _ = objsig.canon(objsig.sig(pa)); cb, _ = objsig.canon(objsig.sig(pb))
                    for s in sorted(set(ca['relocs']) | set(cb['relocs'])):
                        ra, rb = set(ca['relocs'].get(s, [])), set(cb['relocs'].get(s, []))
                        for r in sorted(ra - rb)[:4]: print(f'    {s} reloc only in current:   {r}')
                        for r in sorted(rb - ra)[:4]: print(f'    {s} reloc only in candidate: {r}')
                    for x in sorted(ca['defs'] - cb['defs'])[:4]: print(f'    symbol only in current:   {x}')
                    for x in sorted(cb['defs'] - ca['defs'])[:4]: print(f'    symbol only in candidate: {x}')
            total += 1
            if ri == 0:
                for fn in show:
                    for l in difflib.unified_diff(dis(pa, fn), dis(pb, fn), 'current', 'candidate', n=3, lineterm=''):
                        print(l)
        return 1


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
