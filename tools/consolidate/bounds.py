#!/usr/bin/env python3
"""Find reads and writes past the end of an object that only the retail memory layout makes harmless.

  bounds.py [--all]      # --all also lists the known ones

The byte match cannot see these: retail has the wanted data, or nothing important, behind the object. Another compiler puts
something else there. Every C file is compiled for each region with the host's gcc and its array-bounds analysis; a finding that KNOWN does
not explain fails the check. It sees constant indices and loops with known limits, not lengths that come from a file (rob.c's
joint lists were such a case, docs/BACKLOG.md).
"""
import concurrent.futures as cf, os, pathlib, re, subprocess, sys

VERSIONS = {'GFZE01': 0, 'GFZP01': 1, 'GFZJ01': 2}
FLAGS = ('-std=gnu11 -O2 -fno-strict-aliasing -ffreestanding -c -Warray-bounds=2 -Wstringop-overflow=2 -Wstringop-overread '
         '-Waggressive-loop-optimizations -Iinclude -Ibuild/hostc').split()
KINDS = re.compile(r'\[-W(array-bounds|stringop-overflow|stringop-overread|aggressive-loop-optimizations)')
KNOWN = {  # file: why its findings are not a fault of the source
    'src/dol/adx/cri_cvfs.c': 'CRI copies a device name without a length check; a path has at most two letters before the colon',
    'src/dol/ahx/ahx_decode.c': 'the two channels of a table are neighbours in subband_tables',
    'src/dol/db/db.c': 'a fixed hardware address',
    'src/dol/dvd/dvdqueue.c': 'the SDK uses the head of a queue as a command block with only the two links',
    'src/rel/main_rel/bitmap.c': 'the address is formed before the index is checked, and not read when it is wrong',
    'src/rel/main_rel/effect.c': 'a pointer in front of the array that is always indexed back into it',
}


def check(job):
    version, path = job
    inc = [f'-DBUILD_VERSION={VERSIONS[version]}', f'-DVERSION_{version}', f'-Ibuild/{version}/include']
    p = subprocess.run(['gcc', *FLAGS, *inc, path, '-o', os.devnull], capture_output=True, text=True, errors='replace')
    if p.returncode:
        return [(path, f'{path}: does not compile ({version})')]
    return [(path, line) for line in p.stderr.splitlines() if 'warning:' in line and KINDS.search(line)]


def main():
    assets = pathlib.Path('build/hostc/assets')
    assets.mkdir(parents=True, exist_ok=True)
    if not (assets / 'boot_picture_image.inc').exists():
        (assets / 'boot_picture_image.inc').write_text('0\n')
    files = subprocess.run(['git', 'ls-files', 'src/*.c'], capture_output=True, text=True, check=True).stdout.split()
    with cf.ThreadPoolExecutor() as pool:
        found = sorted({x for r in pool.map(check, [(v, f) for v in VERSIONS for f in files]) for x in r})
    # a warning may point into an inlined helper of another file, so both names count
    known = [x for x in found if x[0] in KNOWN or x[1].split(':')[0] in KNOWN]
    new = [x for x in found if x not in known]
    for _, line in new + (known if '--all' in sys.argv else []):
        print(line)
    print(f'{len(files)} files, {len(new)} accesses out of bounds, {len(known)} known')
    raise SystemExit(bool(new))


main()
