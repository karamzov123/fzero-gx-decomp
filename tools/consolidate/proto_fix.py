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
jobs=collections.defaultdict(list)
for k,s,f,line,x,dd in P.out:
    if f.endswith('.c'): jobs[f].append((k,s,line,dd))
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
                else: y=x
                if y!=x: ed.append((o,o+len(x),y))
            o+=len(x)+1
    for a,b,y in reversed(ed): t=t[:a]+y+t[b:]
    if P.cls(dd[:n])=='P':
        t=re.sub(r'\((?:u32|s32|int|uintptr_t)\)\s*(?=%s\()'%s,'',t)
    return t
def run(f):
    us=[u for u in pp.units_of(f,units) if not u.get('data')]
    if len(us)!=1 or 'src/'+us[0]['source'] not in nu: return f,[],[('skip',len(us))]
    mv,cf=nu['src/'+us[0]['source']]; t=open(f).read(); ref,e=obj(f,t,'b',mv,cf)
    if ref is None: return f,[],[('base',e[-200:])]
    ok=[];bad=[]
    seen=set()
    for k,s,line,dd in jobs[f]:
        if s in seen: continue
        seen.add(s)
        rx=re.compile(r'^(extern\s+)?[A-Za-z_][\w \t\*]*?\b%s[ \t]*\((?:[^;{}]*)\)[ \t]*;'%s,re.M)
        ms=[m for m in rx.finditer(t) if not re.match(r'\s*(return|else)\b',m[0])]
        if not ms: bad.append((s,'nomatch'));continue
        why=''
        for c,st in [(c,st) for c in dict.fromkeys((dd,opaque(dd),simple(dd))) for st in (0,1)]:
            c2=re.sub(r'\b%s?\('%'zzz','(',c); i=c.index('('); 
            # dd is 'ret(args)': put the name in
            new=lambda m:(m[1] or '')+c[:i].rstrip()+('' if c[:i].rstrip().endswith('*') else ' ')+s+c[i:]+';'
            t2=rx.sub(new,strip(t,s,dd) if st else t); o,e=obj(f,t2,'x',mv,cf)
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
