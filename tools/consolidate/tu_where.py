"""Map line numbers of the m.c that tu_compile.py / tu_fndiff.py write back to blocks.

  tu_where.py DRAFT.c TU LINE...
"""
import sys,json,pathlib
sys.path.insert(0,'tools')
from fzgx import tufile
tf=tufile.parse(pathlib.Path(sys.argv[1]).read_text())
TU=sys.argv[2]
own={s for u in json.load(open('config/GFZE01/units.json')) if u.get('tu')==TU and not u.get('data') for s in u['symbols']}
spans=[]; ln=1
parts=[('PROLOGUE',tf.prologue)]+[(b.name,b.body) for b in tf.blocks if b.name in own]
for n,t in parts:
    c=t.count('\n')+1; spans.append((ln,ln+c-1,n)); ln+=c
for a in sys.argv[3:]:
    x=int(a)
    for s,e,n in spans:
        if s<=x<=e: print(a,n,'+%d'%(x-s+1)); break
