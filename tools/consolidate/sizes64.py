"""sizes64.py: a literal size passed with (or allocated into) a pointer to an object whose size changes on a 64-bit target.

Needs clang and the generated headers of a GFZE01 build. Prints FILE:LINE CALL LITERAL TYPE SIZE32->SIZE64.
It cannot see objects behind void * or a private partial view."""
import subprocess,re,concurrent.futures as cf
def lays(f,tgt):
    base=['clang','--target='+tgt,'-std=c11','-ffreestanding','-fsyntax-only','-w','-ferror-limit=0','-Iinclude','-Ibuild/GFZE01/include','-DVERSION=0','-DBUILD_VERSION=0']
    r=subprocess.run(base+['-Xclang','-fdump-record-layouts-complete',f],capture_output=True).stdout.decode('utf-8','replace'); d={}
    for b in r.split('*** Dumping AST Record Layout')[1:]:
        n=re.search(r'0 \| (?:struct |union )?(.+)',b); z=re.search(r'\[sizeof=(\d+)',b)
        if n and z: d[n[1].strip()]=int(z[1])
    return d,base
MEM={'mem_util_set':2,'mem_util_copy':2,'memset':2,'memcpy':2,'memmove':2,'qsort':2}
def run(f):
    a,base=lays(f,'powerpc-unknown-eabi'); b,_=lays(f,'x86_64-linux-gnu')
    grow={k for k in a if b.get(k,a[k])!=a[k]}
    t=subprocess.run(base+['-Xclang','-ast-dump','-fno-color-diagnostics',f],capture_output=True).stdout.decode('utf-8','replace').split('\n')
    N=[]; line=0; fl=True; out=[]
    st=[]
    for s in t:
        m=re.match(r'([| `-]*)(\w+) 0x\w+ (.*)',s)
        if not m: continue
        d=len(m[1]); loc=re.search(r'<([^>]*)>',m[3])
        if loc:
            for q in re.finditer(r'([\w./<>-]+\.[ch])?:?(?:line:(\d+)|(?<=\.[ch]:)(\d+)):\d+',loc[1]):
                line=int(q[2] or q[3]); 
                if q[1]: fl=q[1].endswith(f)
            first=re.match(r'(?:.*?)(?:line:|\.[ch]:)(\d+)',loc[1].split(',')[0])
        n=dict(k=m[2],t=m[3],c=[],line=(int(first[1]) if loc and first else line),d=d)
        while st and st[-1]['d']>=d: st.pop()
        if st: st[-1]['c'].append(n)
        st.append(n); N.append(n)
    def strip(n):
        while n['k'] in('ImplicitCastExpr','ParenExpr','CStyleCastExpr') and n['c']: n=n['c'][-1]
        return n
    def ty(n):
        q=re.findall(r"'([^']*)'",re.sub(r'"[^"]*"','',n['t'])); return q[:2]
    def pointee(n):
        n=strip(n); r=[]
        for q in ty(n):
            q=re.sub(r'\b(struct|union|const|volatile) ','',q); m=re.match(r'(.+?) ?\*$',q) or re.match(r'(.+?) ?\[\d+\]$',q)
            if m: r.append(m[1].strip())
        return r
    def lit(n):
        n=strip(n)
        if n['k']=='IntegerLiteral': return int(n['t'].split()[-1])
        if n['k']=='BinaryOperator' and "'*'" in n['t']:
            if any(strip(c)['k']=='UnaryExprOrTypeTraitExpr' for c in n['c']): return None  # N * sizeof(T)
            for c in n['c']:
                v=lit(c)
                if v and v>4: return v
        return None
    def callee(n):
        m=re.search(r"Function 0x\w+ '(\w+)'",strip(n['c'][0])['t']) if n['c'] else None; return m and m[1]
    def hit(n,name,ps,v):
        for p in ps:
            if p.endswith('*') and v and v%4==0: out.append((f,n['line'],name,hex(v),p,4,8)); return
            if p in grow and v and v>=a[p] and v%a[p]==0: out.append((f,n['line'],name,hex(v),p,a[p],b[p])); return
    for n in N:
        if n['k']=='CallExpr':
            c=callee(n)
            if c in MEM and len(n['c'])>MEM[c]+1:
                v=lit(n['c'][MEM[c]+1]); ps=pointee(n['c'][1])+(pointee(n['c'][2]) if c in('mem_util_copy','memcpy','memmove') else [])
                hit(n,c,ps,v)
        L=None
        if n['k']=='BinaryOperator' and n['t'].endswith("'='") and len(n['c'])==2: L=(pointee(n['c'][0]),n['c'][1])
        if n['k']=='VarDecl' and n['c']: L=([re.sub(r'\b(struct|const) ','',q).rstrip('* ') for q in ty(n)],n['c'][-1])
        if L:
            r=strip(L[1])
            if r['k']=='CallExpr' and len(r['c'])>1:
                for x in r['c'][1:4]:
                    v=lit(x)
                    if v: hit(r,callee(r) or '?',L[0],v); break
    return sorted(set(out))
if __name__=='__main__':
    fs=sorted(set(x for x in subprocess.run(['git','ls-files','src'],capture_output=True,text=True).stdout.split() if x.endswith('.c')))
    with cf.ProcessPoolExecutor(8) as p:
        for o in p.map(run,fs,chunksize=4):
            for x in o: print('%s:%d %s %s %s %d->%d'%x)
