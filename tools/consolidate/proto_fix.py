# give every conflicting declaration the definition's prototype where the unit's code stays identical
import re,sys,json,subprocess,shlex,pathlib,collections,concurrent.futures as cf_
sys.path[:0]=['tools/consolidate','tools']
import io,contextlib
sys.argv=[sys.argv[0]]+sys.argv[1:]; argv=sys.argv; sys.argv=argv[:1]
with contextlib.redirect_stdout(io.StringIO()): import proto_census as P
sys.argv=argv
import devprobe as d,pragma_prune as pp,tryfile as tf
units=json.load(open('config/GFZE01/units.json')); nu=d.ninja_units()
W=str(pathlib.Path('build/tools').resolve().parent)+'/'
jobs=collections.defaultdict(list); OLD=collections.defaultdict(dict)
for k,s,f,line,x,dd in P.out:
    if f.endswith('.c'): jobs[f].append((k,s,line,dd)); OLD[f][s]=x
def obj(f,t,tag,mv,cf):
    p=pathlib.Path('build/v_pf_%s_%s.c'%(f.replace('/','_')[:-2],tag)); p.write_text(t); o=p.with_suffix('.o')
    r=subprocess.run([W+'tools/wibo',W+f'compilers/{mv}/mwcceppc.exe']+shlex.split(cf)+['-c',str(p),'-o',str(o)],capture_output=True,text=True)
    if r.returncode: return None,(r.stdout+r.stderr)
    return tf.funcs(o),''
def opaque(dd):
    n=dd.index('('); 
    def one(a,ret=False):
        a=a.strip()
        if '(' in a: return a
        if '*' in a and not re.match(r'(const )?(void|char|u8|s8|u16|s16|u32|s32|f32|int|Vec3|Rob|AvModel)\b',a):
            stars=a.count('*'); nm=re.search(r'(\w+)?$',a)[0]
            return ('const ' if a.startswith('const') else '')+'void '+'*'*stars+(nm if not ret else '')
        if '[' in a: return re.sub(r'^.*?(\w+)\[.*',r'void *\1',a)
        return a
    return one(dd[:n],True)+'('+', '.join(one(a) for a in P.split(dd[n+1:-1]))+')'
ENUM=set()
for h in P.files:
    x=open(h,errors='replace').read()
    ENUM|=set(re.findall(r'^\}\s*(\w+);',''.join(m[0] for m in re.finditer(r'typedef enum[^{;]*\{[^}]*\}\s*\w+;',x)).replace('}','\n}'),re.M))
def simple(dd): 
    r=opaque(dd)
    return re.sub(r'\b(%s)\b'%'|'.join(sorted(ENUM,key=len,reverse=True)),'u32',re.sub(r'\bstruct (?=void)','',r)) if ENUM else r
# GXBool is u8; a file may know the colour type under another name (all are four bytes passed by value)
COLORS=['GXColor','GXStateColor','FontColor','_GXColor']
def variants(dd,t):
    base=[dd,opaque(dd),simple(dd)]
    base+=[re.sub(r'\bGXBool\b','u8',x) for x in base]
    for x in list(base):
        m=re.search(r'\b(GXColor|GXStateColor|FontColor)\b(?! ?\*)',x)
        if m:
            own=re.findall(r'\{\s*u8 r\b[^{}]*\}\s*(\w+);',t)
            for c in list(dict.fromkeys(COLORS+['struct _GXColor']+own)):
                if c in ('GXColor','struct _GXColor') or c in own or re.search(r'\b%s\b'%c.split()[-1],t): base.append(re.sub(r'\b(?:GXColor|GXStateColor|FontColor)\b(?! ?\*)',c,x))
    return list(dict.fromkeys(base))
def reorder(t,s,old,dd):
    """call arguments in the definition's order when the caller's order differs only between register classes"""
    a=[P.cls(x) for x in P.split(old[old.index('(')+1:-1])]; b=[P.cls(x) for x in P.split(dd[dd.index('(')+1:-1])]
    g=lambda c:'f' if c in 'fd' else 'g'
    if len(a)!=len(b) or [g(x) for x in a]==[g(x) for x in b] or sorted(map(g,a))!=sorted(map(g,b)): return t
    pos={'f':[i for i,x in enumerate(a) if g(x)=='f'],'g':[i for i,x in enumerate(a) if g(x)=='g']}
    order=[pos[g(x)].pop(0) for x in b]
    for x,y in reversed(list(calls(t,s))):
        ar=P.split(t[x:y])
        if len(ar)==len(a): t=t[:x]+','.join((' ' if k else '')+ar[i].strip() for k,i in enumerate(order))+t[y:]
    return t
def byvalue(t,s,dd):
    """&colour becomes colour where the definition takes the struct by value"""
    pa=P.split(dd[dd.index('(')+1:-1])
    for x,y in reversed(list(calls(t,s))):
        ar=P.split(t[x:y])
        for k,a in enumerate(ar):
            if k<len(pa) and P.cls(pa[k]).startswith('S:'):
                ar[k]=re.sub(r'^(\s*)(?:\([^()]*\*\)\s*)?&\s*',r'\1',a)
        t=t[:x]+','.join(ar)+t[y:]
    return t
def fold(t,s):
    """tmp = colour; f(tmp): the compiler's own copy of a by-value argument written out by hand"""
    rx=re.compile(r'^([ \t]*)(?:\*\((?:\w+ )?\w+ \*\)&)?(\w+) = ((?:\*\(\w+ \*\)&?)?[\w.\[\]\->]+);\n(?:[ \t]*\n)?([ \t]*)('+s+r')\((?:\([^()]*\*\)\s*)?&?\2(?=[,)])',re.M); names=set()
    while 1:
        m=rx.search(t)
        if not m: break
        k=re.match(r'\*\(\w+ \*\)&(\w+)$',m[3]); names.add(m[2])
        t=t[:m.start()]+m[4]+m[5]+'('+(k[1] if k else m[3])+t[m.end():]
    out=[];pos=0
    for m in re.finditer(r'^[^\s#/}{][^;{}]*\([^;{}]*\)\s*\{\n.*?^\}',t,re.M|re.S):
        b=m[0]
        for v in names:
            if len(re.findall(r'\b%s\b'%v,b))==1: b=re.sub(r'^[ \t]*(?:struct )?\w+ %s;\n'%v,'',b,flags=re.M)
        out.append(t[pos:m.start()]+b); pos=m.end()
    return ''.join(out)+t[pos:]
def calls(t,s):
    for m in re.finditer(r'\b%s\('%s,t):
        d=1;i=m.end()
        while d and i<len(t):
            d+=(t[i]=='(')-(t[i]==')'); i+=1
        yield m.end(),i-1
def strip(t,s,dd):
    n=dd.index('('); pa=[P.cls(a) for a in P.split(dd[n+1:-1])]; ed=[]
    for a,b in calls(t,s):
        o=a
        for k,x in enumerate(P.split(t[a:b])):
            if k<len(pa):
                if pa[k]=='P': y=re.sub(r'^(\s*)\((?:u32|s32|int|uintptr_t|unsigned long|void \*)\)\s*(?=[&\w(])',r'\1',x)
                elif pa[k] in 'iU': y=re.sub(r'^(\s*)\((?:\w+ )?\w+ \*\)\s*(?:\(int\)\s*)?(?=[\w(-])',r'\1',x)
                else: y=x
                if y!=x: ed.append((o,o+len(x),y))
            o+=len(x)+1
    for a,b,y in reversed(ed): t=t[:a]+y+t[b:]
    if P.cls(dd[:n])=='P':
        t=re.sub(r'\((?:u32|s32|int|uintptr_t)\)\s*(?=%s\()'%s,'',t)
    return t
def cast(t,s,old,dd,drop):
    """cast the arguments (and the result) whose class the definition's prototype changes; drop arguments it does not have"""
    t0=t; n,o=dd.index('('),old.index('('); pa=P.split(dd[n+1:-1]); oa=P.split(old[o+1:-1])
    if pa in ([''],['void']): pa=[]
    if '...' in dd or '__typeof__' in dd: return t
    a_,b_=P.cls(dd[:n]),P.cls(old[:o]); cs=[(x,y) for x,y in calls(t,s)]
    for x,y in reversed(cs):
        if re.search(r'^[^\n]*\bextern\b|^\w[^\n;=]*$',t[t.rfind('\n',0,x)+1:x]): continue     # a declaration
        ar=[z for z in P.split(t[x:y])]
        if drop: ar=ar[:len(pa)]
        for k,z in enumerate(ar):
            if k>=len(pa) or not z.strip(): continue
            c=P.cls(pa[k]); q=P.cls(oa[k]) if k<len(oa) else '?'
            lead=' ' if z.startswith(' ') else ''; z=z.strip()
            if c=='P' and (q!='P' or drop>1):
                z=re.sub(r'^\((?:u32|s32|int|uintptr_t|intptr_t)\)\s*','',z)
                ar[k]=lead+(z if re.match(r'^(&\w+|"|NULL$|0$)',z) and drop<2 else '(void *)'+(z if re.match(r'^[&\w.\->\[\]]+$',z) else '('+z+')'))
            elif c in 'iU' and q=='P':
                if 'ptr_t' not in pa[k]: return t0      # the definition truncates an address: fix the definition
                ar[k]=lead+'(uintptr_t)'+(z if re.match(r'^[&\w.\->\[\]]+$',z) else '('+z+')')
        e=y+1; b=t.rfind('\n',0,x)+1; i=x-len(s)-1
        r=','.join(ar)
        pre=''
        stmt=re.search(r'[;{})]\s*$',t[:i])
        if not stmt and a_=='P' and b_ in 'iU': pre='(uintptr_t)'
        elif not stmt and a_ in 'iU' and b_=='P': pre='(void *)'
        elif not stmt and a_=='P' and b_=='P' and drop>1: pre='(void *)'
        t=t[:i]+pre+t[i:x]+r+t[y:]
    return t
def run(f):
    us=[u for u in pp.units_of(f,units) if not u.get('data')]
    if len(us)!=1 or 'src/'+us[0]['source'] not in nu: return f,[],[('skip',len(us))]
    mv,cf=nu['src/'+us[0]['source']]; t=open(f).read(); ref,e=obj(f,t,'b',mv,cf)
    if ref is None: return f,[],[('base',e[-200:])]
    ok=[];bad=[]; olds=OLD[f]
    seen=set()
    for k,s,line,dd in jobs[f]:
        if s in seen: continue
        seen.add(s)
        rx=re.compile(r'^(extern\s+)?[A-Za-z_][\w \t\*]*?\b%s[ \t]*\((?:[^;{}]*)\)[ \t]*;'%s,re.M)
        ms=[m for m in rx.finditer(t) if not re.match(r'\s*(return|else)\b',m[0])]
        if not ms: bad.append((s,'nomatch'));continue
        why=''
        for c,st in [(c,st) for c in variants(dd,t) for st in (0,1,2,3,4,5,6)]:
            c2=re.sub(r'\b%s?\('%'zzz','(',c); i=c.index('('); 
            # dd is 'ret(args)': put the name in
            new=lambda m:(m[1] or '')+c[:i].rstrip()+('' if c[:i].rstrip().endswith('*') else ' ')+s+c[i:]+';'
            tt=strip(t,s,dd) if st else t
            if st>=4: tt=cast(t,s,olds[s],dd,st-4)
            elif st>=2:
                q=byvalue(reorder(tt,s,olds[s],dd),s,dd)
                if st==3:
                    if 'S:' not in ''.join(P.cls(a) for a in P.split(dd[dd.index('(')+1:-1])): continue
                    q=fold(q,s)
                if q==tt: continue
                tt=q
            t2=rx.sub(new,tt); o,e=obj(f,t2,'x',mv,cf)
            if o is None: 
                why='compile: '+' '.join(l.strip('# ') for l in e.splitlines() if 'rror' in l or 'cannot' in l or 'does not' in l or 'illegal' in l or "'" in l)[:200]; continue
            if o!=ref: why='code '+','.join(x for x in ref if ref[x]!=o.get(x))[:120]; continue
            t=t2; ok.append(s); break
        else: bad.append((k,s,why))
    if ok: open(f,'w').write(t)
    return f,ok,bad
if __name__=='__main__':
    fs=[f for f in jobs if len(argv)<2 or any(a in f for a in argv[1:])]
    fs.sort(key=lambda f:-len(jobs[f]))
    n=0;B=[]
    with cf_.ThreadPoolExecutor(12) as ex:
        for f,ok,bad in ex.map(run,fs): n+=len(ok); B+=[(f,)+tuple(b) for b in bad]
    json.dump(B,open('build/protofix_bad.json','w'),indent=0); print('fixed',n,'left',len(B)); print(collections.Counter((str(b[-1]).split(':')[0].split()[0] if b[-1] else 'x') for b in B))
