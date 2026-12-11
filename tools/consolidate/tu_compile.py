"""Compile a block-format TU's matched blocks as one file under its first unit's profile; list the distinct errors
(-maxerrors 200).  The error count measures how far the file is from a whole-TU compile.

  tu_compile.py TU OUTDIR        (SRC=DRAFT.c compiles a draft instead of src/TU)
Line numbers refer to OUTDIR/m.c; tu_where.py maps them to blocks.
"""
import sys, json, subprocess, pathlib, shlex, re
sys.path.insert(0,'tools/consolidate'); sys.path.insert(0,'tools')
import devprobe as d
from fzgx import tufile
TU=sys.argv[1]
U=[u for u in json.load(open('config/GFZE01/units.json')) if u.get('tu')==TU and not u.get('data')]
own={s for u in U for s in u['symbols']}
nu=d.ninja_units(); mv,cf=nu[f'build/GFZE01/gen/{U[0]["source"]}']
import os
tf=tufile.parse(pathlib.Path(os.environ.get('SRC') or ('src/'+TU)).read_text())
S=pathlib.Path(sys.argv[2]); S.mkdir(exist_ok=True, parents=True)
(S/'m.c').write_text(tufile.units_gen_text(tf,[b.name for b in tf.blocks if b.name in own]))
cf=re.sub(r'-maxerrors \d+','-maxerrors 200',cf)
r=subprocess.run(['build/tools/wibo',f'build/compilers/{mv}/mwcceppc.exe']+shlex.split(cf)+['-c',str(S/'m.c'),'-o',str(S/'m.o')],capture_output=True,text=True)
errs=re.findall(r'#\s+(\d+): ([^\n]*)\n#\s+Error:[^\n]*\n#\s+([^\n]*)', r.stdout)
print(TU, len(U),'units', mv, 'rc',r.returncode, len(errs),'errors')
seen=set()
for ln,src,msg in errs:
    k=(msg, re.sub(r'\s+',' ',src)[:60])
    if k in seen: continue
    seen.add(k); print(f'  {ln}: {msg} :: {src.strip()[:110]}')
