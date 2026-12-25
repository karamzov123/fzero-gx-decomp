"""Compile candidate texts of one file and compare them with the file as it was loaded.

Run from the repository root, after build/gate.sh made the region trees (build/r2).
    L = Lab('src/dol/lg/lg.c', ('GFZE01', 'GFZP01', 'GFZJ01'))
    L.try_(text)                 'SAME', or what differs per region
    L.run({key: text, ...})      the same for many texts, closest first (USA is enough for a search)
    show(L, text, 'function')    instruction diff against the loaded file
    order(L, text, 'function')   search the order of the local declarations
Headers come from the region trees (the last gated commit). After a header edit use Lab(..., headers=True): the
reference still has the old headers, the candidates see include/ of the working tree first. When the file on disk
already needs the new headers, rev='HEAD' (the gated commit) takes the reference text from git.
The reference is the loaded file, not retail: load only a file whose gate passed. Test every edit here in all three
regions, also one that looks harmless (`&array` against `array` changed the code size).
"""
import concurrent.futures as cf
import difflib
import json
import re as _re
import subprocess
import sys
import tempfile

sys.path[:0] = ['tools/consolidate', 'tools']
import inert_census as ic
U_=json.load(open('config/GFZE01/units.json')); P_=ic.profiles()
class Lab:
    def __init__(s,path,regions=('GFZE01',),headers=False,rev=None):
        s.path=path; s.text=subprocess.check_output(['git','show',f'{rev}:{path}'],text=True) if rev else open(path).read(); s.U=ic.Unit(path,U_,P_); s.all=dict(s.U.p)
        s.U.p={v:s.all[v] for v in regions if v in s.all}
        with tempfile.TemporaryDirectory() as td: s.base=s.U.compile(s.text,td)
        assert None not in s.base.values()
        if headers: s.U.first=['-i',str(ic.ROOT.resolve()/'include')]
    def try_(s,t):
        with tempfile.TemporaryDirectory() as td: return ic.compare(s.base,s.U.compile(t,td)) or 'SAME'
    def sub(s,*prs):
        t=s.text
        for a,b in prs:
            assert t.count(a)>=1,a
            t=t.replace(a,b)
        return t
    def run(s,V,n=18,top=25,quiet=False):
        with cf.ThreadPoolExecutor(n) as e: r=list(zip(V,e.map(s.try_,V.values())))
        def k(x):
            import re
            if x[1]=='SAME': return 0
            m=re.search(r'(\d+) words',x[1]); return int(m[1]) if m else 5000
        r.sort(key=k)
        if not quiet:
            for a,b in r[:top]: print(f'{b[:150]:60s} <- {a}')
        return r
def dis(L,text,fn,v='GFZE01'):
    with tempfile.TemporaryDirectory() as td:
        o=L.U.compile(text,td)
        if None in o.values(): return ['NOCOMPILE']
        objdump='build/r2/GFZE01/build/binutils/powerpc-eabi-objdump'
        if not __import__('os').path.exists(objdump): objdump='build/binutils/powerpc-eabi-objdump'
        o=subprocess.run([objdump,'-d','--disassemble='+fn,f'{td}/{v}.o'],capture_output=True,text=True).stdout
        return [_re.sub(r'^\s*\w+:\t[0-9a-f ]+\t','',l) for l in o.split('\n')[7:] if l.strip()]
def show(L,text,fn,n=1):
    first=L.U.first; L.U.first=[]; a=dis(L,L.text,fn); L.U.first=first  # the reference has the old headers
    b=dis(L,text,fn); print('\n'.join(difflib.unified_diff(a,b,'retail','cand',n=n,lineterm='')) or 'IDENTICAL CODE')
def words(r,fn):
    """Differing words when only fn differs, 0 for 'SAME', 9999 for anything else."""
    if r=='SAME': return 0
    m=_re.search(r'\b'+fn+r' (\d+) words',r); return int(m[1]) if m and ',' not in r else 9999
def order(L,text,fn,secs=60,seed=1,batch=160):
    """Search the order of fn's local declarations (the one free choice a correct rewrite leaves). Returns (words, text).

    A rewrite with the right instructions and wrong registers usually needs only this. Write the obvious typed code first
    (loops with element pointers, the file's own inline helpers), get the size right with show(), then call order().
    """
    import random,time
    import fold_temps as ft
    rng=random.Random(seed); x=text.split('\n')
    h=next(i for i,l in enumerate(x) if _re.match(r'\w.*\b'+fn+r'\(',l) and not l.rstrip().endswith(';'))
    a,b=next((p,q) for p,q in ft.functions(x) if q>=h)
    d=[]
    for i in range(a+1,b):
        if _re.match(r'\s*(?:(?:const|struct|register|volatile) )*\w+ [\w \*,\[\]()]+;$',x[i]) and not _re.match(r'\s*(return|goto|break)\b',x[i]): d.append(i)
        elif x[i].strip() and not x[i].strip().startswith('/*'): break
    best=(words(L.try_(text),fn),list(range(len(d)))); pool=[best]; seen=set(); end=time.time()+secs
    def build(o):
        y=list(x)
        for i,k in zip(d,o): y[i]=x[d[k]]
        return '\n'.join(y)
    while time.time()<end and pool[0][0] and len(d)>1:
        V={}
        for _ in range(batch*4):
            if len(V)>=batch: break
            o=list(pool[int(len(pool)*rng.random()**2)][1])
            if rng.random()<.15: rng.shuffle(o)
            for _ in range(rng.choice((1,1,2,3))): o.insert(rng.randrange(len(o)),o.pop(rng.randrange(len(o))))
            if tuple(o) not in seen: seen.add(tuple(o)); V[tuple(o)]=build(o)
        if not V: break
        pool+=[(words(r,fn),list(o)) for o,r in L.run(V,quiet=True)]
        pool.sort(key=lambda p:p[0]); pool=pool[:30]
    print(fn,'order search:',len(seen),'tried, best',pool[0][0],'words'); return pool[0][0],build(pool[0][1])
