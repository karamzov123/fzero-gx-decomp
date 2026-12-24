"""casts.py FILE...: strips redundant casts to void/char/u8/s8 pointers around names and string literals. An edit stays
only when the file's code and data are the same in all three regions. Run the gate afterwards: the host compile can
still need one of them."""
import re,sys,subprocess
from concurrent.futures import ThreadPoolExecutor
sys.path.insert(0, 'tools/consolidate')
from lab import *
R=('GFZE01','GFZP01','GFZJ01')
T=r'\((?:const )?(?:void|u8|s8|char|uintptr_t|u32) ?\*?\)'
P=r'\((?:const )?(?:void|u8|s8|char) \*\)'
lit=r'"(?:[^"\\\n]|\\.)*"'
def balance(t,i):
    d=0
    while True:
        c=t[i]
        if c=='"':
            i+=1
            while t[i]!='"': i+=2 if t[i]=='\\' else 1
        d+=(c=='(')-(c==')'); i+=1
        if d==0: return i
def spans(t):
    out=[]
    for m in re.finditer(P+r'(?=\()',t):
        s=m.start(); o=m.end(); e=balance(t,o); inner=t[s:e]
        x=inner
        while True:
            y=re.sub(r'^'+P,'',x).strip()
            if y.startswith('(') and not re.match(P,y) and balance(y,0)==len(y): y=y[1:-1].strip()
            if y==x: break
            x=y
        if re.fullmatch(lit+r'|\w+',x): out.append((s,e,x))
    # single casts on literals
    for m in re.finditer(P+r'('+lit+')',t): out.append((m.start(),m.end(),m[1]))
    out=[a for a in out if not re.match(r'\s*([-+\[]|->|\.)',t[a[1]:]) and not re.search(r'[-+]\s*$',t[:a[0]])]
    out.sort(); r=[]; last=-1
    for a in out:
        if a[0]>=last: r.append(a); last=a[1]
    return r
def run(p):
    L=Lab(p,R); t=L.text; sp=spans(t)
    if not sp: return
    def ap(sel):
        x=t
        for s,e,v in sorted(sel,reverse=True): x=x[:s]+v+x[e:]
        return x
    n=0
    def go(sel):
        nonlocal n
        n+=1
        if n>60: return []
        if L.try_(ap(ok+sel))=='SAME': return sel
        if len(sel)==1: return []
        h=len(sel)//2; a=go(sel[:h]); ok.extend(a); b=go(sel[h:])
        for z in a: ok.remove(z)
        return a+b
    ok=[]; g=go(sp); x=ap(g)
    if g and L.try_(x)=='SAME': open(p,'w').write(x)
    rest=[z for z in sp if z not in g]
    print(p.split('/')[-1],'left:',*[repr(t[z[0]:z[1]][:60]) for z in rest[:2]])
    print(p.split('/')[-1],len(sp),'->',len(g),'removed',n,'tries',flush=True)
if __name__=='__main__':
    for p in sys.argv[1:]: run(p)
