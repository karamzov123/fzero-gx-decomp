"""Apply a measured TU-wide flag: strip `#pragma KIND` lines from each TU file and add the flag
to every unit of that TU in units.json.
Usage: apply_tuflag.py KIND FLAG1 FLAG2 src/rel/a.c [...]   e.g. fp_contract -fp_contract off ..."""
import sys, re, pathlib
sys.path.insert(0, 'tools')
from fzgx.project import read_units, dump_units
kind, f1, f2, files = sys.argv[1], sys.argv[2], sys.argv[3], sys.argv[4:]
up = pathlib.Path('config/GFZE01/units.json')
units = read_units(up)
for path in files:
    p = pathlib.Path(path); t = p.read_text()
    t2, n = re.subn(rf'^[ \t]*#pragma\s+{kind}\b.*\n', '', t, flags=re.M); p.write_text(t2)
    rel = str(p.relative_to('src')); cnt = 0
    for x in units:
        if x.get('tu') != rel: continue
        fl = x.get('extra_cflags') or []
        if f'{f1} {f2}' in fl or any(a == f1 and b == f2 for a, b in zip(fl, fl[1:])): continue
        x['extra_cflags'] = [f1, f2, *fl]; cnt += 1
    print(f'{path}: -{n} pragma lines, flag on {cnt} units')
up.write_text(dump_units(units))
