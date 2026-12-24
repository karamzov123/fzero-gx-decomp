#!/usr/bin/env python3
"""Record the graphics commands of the host build and check them.  hostgx.py (no arguments)

Compiles the GX library and the game's drawing code (gxutil, avdisp, avmaterial, sprite, font, perfdraw) with
the host's gcc, AddressSanitizer and UndefinedBehaviorSanitizer, links them with hostgx.c, which records what goes
through GXPortWrite and decodes it, and prints per group "ok", "DIFF" (with the first differences) or "CRASH". A group
that fails for an understood reason says which after "known:"; any other DIFF or CRASH makes the exit status 1. Needs a
configured build (build/GFZE01/include); uses no retail data. It checks the command stream, not a picture.
"""
import concurrent.futures as cf, pathlib, re, subprocess

# The library builds registers with shifts into the sign bit, which every compiler in use defines: no shift reports.
FLAGS = ('-std=c11 -fno-common -O1 -g -fno-strict-aliasing -fsanitize=address,undefined -fno-sanitize=shift -DBUILD_VERSION=0 -DVERSION_GFZE01 '
         '-I. -Iinclude -Ibuild/GFZE01/include').split()
SOURCES = sorted(map(str, pathlib.Path('src/dol/gx').glob('*.c'))) + (
    [f'src/dol/av/{n}.c' for n in 'gxutil gxcache avdisp avmaterial avsupport avframe mathutil mathutil_vec'.split()] +
    ['src/dol/mtx/mtx44.c', 'src/rel/main_rel/sprite.c', 'src/rel/main_rel/font.c'])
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
    p = subprocess.run([str(exe)], capture_output=True, text=True, errors='replace',
                       env={'ASAN_OPTIONS': 'detect_leaks=0:exitcode=99', 'UBSAN_OPTIONS': 'print_stacktrace=0'})
    lines = p.stdout.splitlines()
    reports = [l[:200] for l in p.stderr.splitlines() if 'runtime error:' in l]
    for m in re.finditer(r'ERROR: (AddressSanitizer.*?)(?: on .*)?\n(.*?)(?=\n\n)', p.stderr, re.S):
        frame = next((l.split(' in ', 1)[-1] for l in m.group(2).splitlines() if ' src/' in l or 'hostgx.c' in l), '')
        reports.append(f'{m.group(1)[:120]} at {frame}')
    print('\n'.join(lines + ['    sanitizer: ' + r for r in dict.fromkeys(reports)]))
    ok, differ, crash = (sum(l.startswith(k) for l in lines) for k in ('ok ', 'DIFF ', 'CRASH '))
    known = sum(l.startswith('    known:') for l in lines)
    print(f'{ok} groups ok, {differ} differ, {crash} crash; {known} of those are known')
    if crash or differ != known or reports or p.returncode:
        raise SystemExit(1)


main()
