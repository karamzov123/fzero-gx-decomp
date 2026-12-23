# conflicting prototypes: definition vs declarations in other files, classed by what breaks on a 64-bit host
import re,glob,collections,sys
PTR='P'
files=glob.glob('src/rel/**/*.c',recursive=True)+glob.glob('src/dol/**/*.c',recursive=True)+glob.glob('include/**/*.h',recursive=True)
rx=re.compile(r'^(?:extern\s+|static\s+|inline\s+)*((?:const\s+|struct\s+|unsigned\s+|volatile\s+)*\w+(?:\s+long|\s+int)?[\s\*]+)(\w+)\s*\(([^;{}]*)\)\s*([;{])',re.M)
INT={'int','s32','u32','long','unsigned','BOOL','uint','s16','u16','s8','u8','char','uintptr_t','size_t','bool'}
def cls(t,ret=False):
    t=re.sub(r'/\*.*?\*/','',t).strip()
    if t in('','void'): return 'v'
    t=re.sub(r'\bMSL_INLINE\s+','',t)
    if t.split()[0] in SCALAR and '*' not in t and '[' not in t: t=SCALAR[t.split()[0]]
    if '*' in t or '[' in t or '(' in t or re.search(r'\w+(Func|Callback|Handler|Fn)\b',t): return 'P'
    w=[x for x in t.split() if x not in('const','volatile','struct','register')]
    b=w[0]
    b=SCALAR.get(b,b)
    if b=='uintptr_t': return 'U'
    if b in('f32','float'): return 'f'
    if b in('f64','double'): return 'd'
    if b in('s64','u64','OSTime'): return 'L'
    if b in INT: return 'i'
    return 'S:'+b
# enum and scalar typedefs, and the names the files give a 4-byte colour or a va_list
SCALAR={}
for _f in files:
    _t=open(_f,errors='replace').read()
    for _m in re.finditer(r'typedef\s+enum\b[^{;]*\{[^}]*\}\s*(\w+)\s*;',_t): SCALAR[_m[1]]='int'
    for _m in re.finditer(r'^typedef\s+(?:unsigned |signed )?(\w+)\s+(\w+);',_t,re.M):
        if _m[1] in INT|{'f32','f64','float','double'}: SCALAR.setdefault(_m[2],_m[1])
SCALAR.update({x:'Colour' for x in ('GXColor','GXStateColor','FontColor','_GXColor','CamColor','ShadowColor','Color8','Color','CasColor')})
for _k in ('uintptr_t','intptr_t','size_t','u32','s32','f32','f64'): SCALAR.pop(_k,None)
SCALAR.update({'intptr_t':'uintptr_t','__va_list':'va_list','GXTexFmt':'int','GXTexWrapMode':'int'})
def split(a):
    d=0;o='';r=[]
    for c in a:
        if c in'([':d+=1
        if c in')]':d-=1
        if c==','and d==0:r.append(o);o=''
        else:o+=c
    r.append(o);return r
D=collections.defaultdict(list)
for f in files:
    t=re.sub(r'/\*.*?\*/',lambda m:'\n'*m[0].count('\n'),open(f,errors='replace').read(),flags=re.S)
    for m in rx.finditer(t):
        if m[1].strip() in('return','else','typedef'): continue
        D[m[2]].append((f,t.count('\n',0,m.start())+1,m[1].strip(),m[3],m[4]=='{',bool(re.match(r'static',m[0]))))
n=0;tot=collections.Counter();per=collections.Counter();out=[]
for s,l in D.items():
    d=[x for x in l if x[4] and not x[5]]
    if len(d)!=1: continue
    d=d[0]; dr=cls(d[2]); da=[cls(x) for x in split(d[3])]
    for x in l:
        if x is d or x[5]: continue
        r=cls(x[2]); a=[cls(y) for y in split(x[3])]
        k=None
        if 'P' in(r,dr) and r!=dr and 'v' not in (r,): k='ret-ptr'
        elif x[3].strip()=='' : continue
        elif len(a)!=len(da): k='argc'
        elif any(('P' in p) and p[0]!=p[1] for p in zip(a,da)): k='arg-ptr'
        elif any(p[0]!=p[1] and not set(p)<={'i','U'} for p in zip(a,da)) : k='arg-class'
        elif r!=dr and 'v' not in (r,) and not {r,dr}<={'i','U'}: k='ret-class'
        # pointer against uintptr_t keeps its value on every host: untidy, not unsafe
        if k in ('ret-ptr','arg-ptr') and all(p[0]==p[1] or set(p)<={'P','U'} or set(p)<={'i','U'} for p in list(zip(a,da))+[(r,dr)] if 'v' not in p): k='loose-'+k
        if k: tot[k]+=1; per[s]+=1; out.append((k,s,x[0],x[1],x[2]+'('+' '.join(x[3].split())+')',d[2]+'('+' '.join(d[3].split())+')'))
print(tot,len(per)); print(per.most_common(25))
if len(sys.argv)>1:
    for o in sorted(out): 
        if sys.argv[1] in('all',o[0],o[1]): print(*o[:4],'|',o[4],'| DEF',o[5])
