#!/usr/bin/env python3
"""Record the graphics commands of the host build and check them.  hostgx.py (no arguments)

Compiles the GX library and the game's drawing code (gxutil, avdisp, avmaterial, sprite, font, perfdraw) with
the host's gcc, AddressSanitizer and UndefinedBehaviorSanitizer, links them with hostgx.c, which records what goes
through GXPortWrite and decodes it, and prints per group "ok", "DIFF" (with the first differences) or "CRASH". A DIFF, a
CRASH or a sanitizer report makes the exit status 1. Known faults of the original are checks marked "retail:" in
hostgx.c. Needs a configured build (build/GFZE01/include); uses no retail data. It checks the commands, not a picture.
"""
import concurrent.futures as cf, pathlib, subprocess, sys

sys.path[:0] = ['tools/consolidate']
import hostrun

# The library builds registers with shifts into the sign bit, which every compiler in use defines: no shift reports.
FLAGS = ('-std=c11 -fno-common -O1 -g -fno-strict-aliasing -fsanitize=address,undefined -fno-sanitize=shift -DBUILD_VERSION=0 -DVERSION_GFZE01 '
         '-I. -Iinclude -Ibuild/GFZE01/include').split()
SOURCES = sorted(map(str, pathlib.Path('src/dol/gx').glob('*.c'))) + (
    [f'src/dol/av/{n}.c' for n in 'gxutil gxcache avdisp avmaterial avsupport avframe mathutil mathutil_vec'.split()] +
    ['src/dol/mtx/mtx44.c', 'src/rel/main_rel/sprite.c', 'src/rel/main_rel/font.c'])
KNOWN, ALLOWED = {}, []     # as in hostrun.py: groups that fail for an understood reason, accepted sanitizer reports
OUT = pathlib.Path('build/hostgx')


def compile_one(src):
    obj = OUT / (pathlib.Path(src).stem + '.o')
    # An undeclared function would take its float arguments as doubles: an error in hostgx.c.
    extra = ['-Werror=implicit-function-declaration'] if src.endswith('hostgx.c') else ['-w', '-ffreestanding']
    p = subprocess.run(['gcc', *FLAGS, *extra, '-c', src, '-o', str(obj)], capture_output=True, text=True)
    if p.returncode:
        raise SystemExit(f'{src}\n{chr(10).join(l for l in p.stderr.splitlines() if "error" in l)[:4000]}')
    return str(obj)


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    with cf.ThreadPoolExecutor(2) as pool:
        objs = list(pool.map(compile_one, ['tools/consolidate/hostgx.c', *SOURCES]))
    exe = OUT / 'hostgx'
    # What the files reference and nothing here calls (DVD, ARAM, the scene code) stays unresolved.
    p = subprocess.run(['gcc', *FLAGS, '-no-pie', '-Wl,--unresolved-symbols=ignore-all', *objs, '-lm', '-o', str(exe)], capture_output=True, text=True)
    if p.returncode:
        raise SystemExit(p.stderr[:4000])
    if hostrun.judge(hostrun.execute(exe), KNOWN, ALLOWED):
        raise SystemExit(1)


main()
