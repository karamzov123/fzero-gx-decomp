"""Compile candidate texts of one file and compare them with the file as it was loaded.

Run from the repository root, after build/gate.sh made the region trees (build/r2).
    L = Lab('src/dol/lg/lg.c', ('GFZE01', 'GFZP01', 'GFZJ01'))
    L.try_(text)                 'SAME', or what differs per region
    L.run({key: text, ...})      the same for many texts, closest first (USA is enough for a search)
    show(L, text, 'function')    instruction diff against the loaded file
Headers come from the region trees (the last gated commit). After a header edit use Lab(..., headers=True): the
reference still has the old headers, the candidates see include/ of the working tree first.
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
    def __init__(s,path,regions=('GFZE01',),headers=False):
        s.path=path; s.text=open(path).read(); s.U=ic.Unit(path,U_,P_); s.all=dict(s.U.p)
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
        o=subprocess.run(['build/r2/GFZE01/build/binutils/powerpc-eabi-objdump','-d','--disassemble='+fn,f'{td}/{v}.o'],capture_output=True,text=True).stdout
        return [_re.sub(r'^\s*\w+:\t[0-9a-f ]+\t','',l) for l in o.split('\n')[7:] if l.strip()]
def show(L,text,fn,n=1):
    a,b=dis(L,L.text,fn),dis(L,text,fn); print('\n'.join(difflib.unified_diff(a,b,'retail','cand',n=n,lineterm='')) or 'IDENTICAL CODE')
