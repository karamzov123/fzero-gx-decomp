"""Compile a whole-TU draft as one unit (the TU's first unit's compiler and flags, XCF=extra flags) and diff each
function against the current per-unit objects (build/GFZE01/src/<unit>.o, i.e. the last build).
Relocation target names are ignored (only relocation kinds compare) unless --relocs.

  tu_fndiff.py TU DRAFT OUTDIR             differing-line count per function, then a total
  tu_fndiff.py TU DRAFT OUTDIR FN... [--relocs]   full diffs of these functions
TU is the units.json `tu` key, e.g. rel/main_rel/live_camera.c.  Diff against the objects of the tree the draft
replaces: after a merge, rebuild HEAD's units first.
"""
import sys, json, subprocess, pathlib, shlex, re, difflib
sys.path.insert(0, 'tools/consolidate'); sys.path.insert(0, 'tools')
import devprobe as d
from fzgx import tufile
TU, DRAFT, OUT = sys.argv[1:4]; args=sys.argv[4:]
relocs='--relocs' in args; args=[a for a in args if a!='--relocs']
S=pathlib.Path(OUT); S.mkdir(exist_ok=True,parents=True)
U=[u for u in json.load(open('config/GFZE01/units.json')) if u.get('tu')==TU and not u.get('data')]
nu=d.ninja_units(); mv,cf=nu[f'build/GFZE01/gen/{U[0]["source"]}']
import os
cf+=' '+os.environ.get('XCF','')
own={s for u in U for s in u['symbols']}
tf=tufile.parse(pathlib.Path(DRAFT).read_text())
(S/'m.c').write_text(tufile.units_gen_text(tf,[b.name for b in tf.blocks if b.name in own]))
cf=re.sub(r'-maxerrors \d+','-maxerrors 50',cf)
r=subprocess.run(['build/tools/wibo',f'build/compilers/{mv}/mwcceppc.exe']+shlex.split(cf)+['-c',str(S/'m.c'),'-o',str(S/'m.o')],capture_output=True,text=True)
if r.returncode: print(r.stdout[-3000:]); sys.exit(1)
cache={}
def dump(o):
    if o not in cache: cache[o]=subprocess.run(['build/binutils/powerpc-eabi-objdump','-dr','--no-show-raw-insn',o],capture_output=True,text=True).stdout
    return cache[o]
def dis(o,f):
    m=re.search(r'<'+re.escape(f)+r'>:\n(.*?)(?=\n\n|\Z)',dump(o),re.S)
    if not m: return None
    L=[]
    for l in m[1].splitlines():
        l=re.sub(r'^\s*[0-9a-f]+:\s*','',l).strip(); l=re.sub(r'\s+',' ',l)
        if 'R_PPC' in l:
            if L and relocs: L[-1]+='  ;'+l.split()[-1]
            elif L: L[-1]+='  ;'+l.split()[0]
            continue
        l=re.sub(r'\b[0-9a-f]+ <(\w+)\+0x[0-9a-f]+>',r'<\1+X>',l); l=re.sub(r'\b[0-9a-f]+ <',' <',l); L.append(l)
    return L
names=args or [s for u in U for s in u['symbols']]
bad=0
for f in names:
    u=next(u for u in U if f in u['symbols'])
    a=dis(f'build/GFZE01/src/{u["source"][:-2]}.o',f); b=dis(str(S/'m.o'),f)
    if a is None or b is None: print(f,'MISSING',a is None,b is None); bad+=1; continue
    df=[l for l in difflib.unified_diff(a,b,'old','new',n=2,lineterm='')]
    nd=sum(1 for l in df if l[:1] in '+-' and not l.startswith(('+++','---')))
    if args: print('=====',f,len(a),len(b)); print('\n'.join(df))
    elif nd: print(f'{f:14s} {len(a):5d} {len(b):5d} diff {nd}'); bad+=1
if not args: print('differing', bad, 'of', len(names))
