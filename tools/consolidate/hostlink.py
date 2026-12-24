#!/usr/bin/env python3
"""Compile the game for the host and link each module, as a port would (no retail files needed beyond a configured build).

  hostlink.py [--version GFZE01] [--types] [--undefined]

Every src/**/*.c is compiled as C11 with -flto by the host's gcc, then each module (the DOL and every REL) is linked
relocatably (`gcc -flto -r`), and the DOL with all RELs is compared for `-Wlto-type-mismatch`: a symbol two files
declare with different types, which one 64-bit or little-endian program cannot have. Undefined symbols after that are the
surface a port supplies (SDK hardware access, assembly). RELs share entry names (_prolog...), so whole-program output is
only a type check. Counts are printed; --types and --undefined list them. Objects go to build/hostlink/.
"""
import argparse, collections, concurrent.futures as cf, pathlib, re, subprocess

CFLAGS = '-std=c11 -ffreestanding -fno-common -w -O1 -flto -fno-strict-aliasing'.split()
VERSIONS = {'GFZE01': 0, 'GFZP01': 1, 'GFZJ01': 2}


def run(cmd):
    p = subprocess.run(cmd, capture_output=True, text=True, errors='replace')
    return p.returncode, p.stderr


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--version', default='GFZE01', choices=VERSIONS)
    ap.add_argument('--types', action='store_true'); ap.add_argument('--undefined', action='store_true')
    a = ap.parse_args()
    out = pathlib.Path('build/hostlink') / a.version; assets = pathlib.Path('build/hostc/assets')
    assets.mkdir(parents=True, exist_ok=True)
    inc = assets / 'boot_picture_image.inc'
    if not inc.exists(): inc.write_text('0\n')      # the font bitmap is extracted from the disc; any bytes compile
    flags = CFLAGS + [f'-DBUILD_VERSION={VERSIONS[a.version]}', f'-DVERSION_{a.version}', '-Iinclude',
                      f'-Ibuild/{a.version}/include', '-Ibuild/hostc']
    files = subprocess.run(['git', 'ls-files', 'src/*.c'], capture_output=True, text=True, check=True).stdout.split()
    files = [f for f in files if f != 'src/rel/empty.c']     # stands for the empty objects of a REL link
    objs = {f: out / (f[4:].replace('/', '__')[:-2] + '.o') for f in files}
    out.mkdir(parents=True, exist_ok=True)
    with cf.ThreadPoolExecutor() as pool:
        got = dict(zip(files, pool.map(lambda f: run(['gcc', *flags, '-c', f, '-o', str(objs[f])]), files)))
        bad = [f for f in files if got[f][0]]
        for f in bad: print(f'FAILED {f}\n{got[f][1][:400]}')
        mods = collections.defaultdict(list)
        for f in files:
            if f not in bad: mods[f.split('/')[2] if f.startswith('src/rel/') else 'dol'].append(str(objs[f]))
        link = lambda m: run(['gcc', '-nostdlib', '-r', '-flto=2', '-O1', '-Wno-lto-type-mismatch', *mods[m], '-o', str(out / f'{m}.module')])
        res = dict(zip(mods, pool.map(link, mods)))
    print(f'{len(files)} files, {len(bad)} do not compile')
    for m, (rc, err) in sorted(res.items()):
        if rc: print(f'LINK FAILED {m}: ' + '\n'.join([l for l in err.splitlines() if 'multiple definition' in l or 'error' in l][:8]))
    print(f'{len(res)} modules, {sum(1 for r in res.values() if r[0])} do not link')
    if bad or any(r[0] for r in res.values()): raise SystemExit(1)
    every = [o for m in mods.values() for o in m]
    _, err = run(['gcc', '-nostdlib', '-r', '-flto=auto', '-O1', '-Wlto-type-mismatch', '-Wl,-z,muldefs', *every, '-o', str(out / 'all.o')])
    types = sorted(set(re.findall(r"warning: (?:type of )?[‘'](\w+)[’'] (?:does not match original declaration|violates)", err)))
    print(f'{len(types)} symbols declared with different types in different files')
    if a.types: print('\n'.join('  ' + t for t in types))
    nm = lambda p, *o: {l.split()[-1] for l in subprocess.run(['nm', *o, str(p)], capture_output=True, text=True).stdout.splitlines() if l.strip()}
    defined = set().union(*(nm(out / f'{m}.module', '--defined-only') for m in mods))
    undef = sorted(set().union(*(nm(out / f'{m}.module', '-u') for m in mods)) - defined)
    print(f'{len(undef)} symbols no C file defines on the host')
    if a.undefined: print('\n'.join('  ' + u for u in undef))


main()
