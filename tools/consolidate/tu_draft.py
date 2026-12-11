"""Reconcile every block of a block-format TU, in order, against everything before it with declfix (no cast views);
write the result as a draft TU file for tu_compile.py / tu_fndiff.py.

  tu_draft.py TU OUT.c
"""
import sys, json, pathlib
sys.path.insert(0,'tools/consolidate'); sys.path.insert(0,'tools')
import devprobe as d, declfix
from fzgx import tufile
TU, OUT = sys.argv[1], sys.argv[2]
U=[u for u in json.load(open('config/GFZE01/units.json')) if u.get('tu')==TU and not u.get('data')]
own=[s for u in U for s in u['symbols']]
nu=d.ninja_units(); mv,cf=nu[f'build/GFZE01/gen/{U[0]["source"]}']
tf=tufile.parse(pathlib.Path('src',TU).read_text())
names=[b.name for b in tf.blocks if b.name in own]
prefix=tf.prologue
fails=[]
for n in names:
    b=tf.get(n)
    res=list(declfix.fix(prefix, b.body, mv, cf))
    if res:
        if res[0]!=b.body: print('fixed', n, flush=True)
        b.body=res[0]
    else:
        fails.append(n); print('FAIL', n, flush=True)
    prefix=prefix+'\n'+b.body
pathlib.Path(OUT).write_text(tf.render())
print('failed blocks:', fails)
