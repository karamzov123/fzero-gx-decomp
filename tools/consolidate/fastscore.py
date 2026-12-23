"""Rank many whole-file candidates by one function's differing words: one USA compile each, 14 at a time (about 7,000
candidates a minute). Import it from a scratch script that builds the candidates, usually with itertools.product over
small spelling axes (types, statement order, if/else or ?:, helper or not):

  from fastscore import score, show
  score('src/rel/main_rel/x.c', {'name': text, ...}, 'fn_1_1234', flags=lambda c: c.replace(...))
  show(path, text, fn)     # objdump diff against the current file

The current file must match retail; if it does not, pass base= a text that does, or the Path of a
matching object. Each row prints the word count, other functions that changed, and the name; 1000+n
means the size differs by n bytes. Check winners in all regions with tryfile.py."""
import sys, json, tempfile, pathlib, itertools, re, random, concurrent.futures as cf
sys.path[:0] = ['tools/consolidate', 'tools']
import devprobe as d,pragma_prune as pp,tryfile as tf
def unit(p):
    u=[u for u in pp.units_of(p,json.load(open('config/GFZE01/units.json'))) if not u.get('data')][0]
    k=f"build/GFZE01/gen/{u['source']}" if u.get('tu') else f"src/{u['source']}"
    return u,d.ninja_units()[k]
def words(a,b):
    if b is None: return 99999
    if len(a)==len(b): return sum(a[k:k+4]!=b[k:k+4] for k in range(0,len(a),4))
    return 1000+abs(len(a)-len(b))
def score(p,V,fn,flags=lambda s:s,mv=None,top=15,n=14,quiet=False,base=None):
    u,(mv0,c0)=unit(p); mv=mv or mv0
    def comp(t,m,c):
        with tempfile.TemporaryDirectory() as td:
            o=d.compile_text(pp.gen(u,t),m,c,td)
            if o is None: return None
            q=pathlib.Path(td)/'q.o'; q.write_bytes(o); return tf.funcs(q)
    base=tf.funcs(base) if isinstance(base,pathlib.Path) else comp(base or open(p).read(),mv0,c0)
    def one(kv):
        f=comp(kv[1],mv,flags(c0))
        if f is None: return kv[0],-1,[]
        w=words(base[fn],f.get(fn)); oth=[x for x in base if x!=fn and base[x]!=f.get(x)]
        return kv[0],w,oth
    with cf.ThreadPoolExecutor(n) as e: r=list(e.map(one,V.items()))
    bad=[x for x in r if x[1]<0]; ok=sorted((x for x in r if x[1]>=0),key=lambda x:(x[1]+len(x[2]),))
    if not quiet:
        print(len(V),'cands; compile fail',len(bad),bad[:2])
        for x in ok[:top]: print(x[1],x[2][:4],x[0])
    return ok
def show(p,t,fn,flags=lambda s:s,ctx=2):
    import difflib
    u,(mv,c)=unit(p)
    with tempfile.TemporaryDirectory() as td:
        qs=[]
        for k,(x,f) in enumerate(((open(p).read(),lambda s:s),(t,flags))):
            o=d.compile_text(pp.gen(u,x),mv,f(c),td); q=pathlib.Path(td)/f'{k}.o'; q.write_bytes(o); qs.append([l for l in tf.dis(q,fn) if 'R_PPC' not in l])
        print('\n'.join(difflib.unified_diff(*qs,'retail','cand',n=ctx,lineterm='')))
