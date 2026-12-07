"""Drop top-level declarations of a block-format TU that repeat an earlier identical one (prologue,
included headers, earlier blocks), before compiling it whole.  Prototypes compare without parameter names.

  tu_dedup.py FILE            rewrites FILE in place (use on a draft copy)
  HOIST=a.h,b.h tu_dedup.py FILE   also adds these includes to the prologue first
"""
import sys, re, pathlib
sys.path.insert(0,'tools')
from fzgx import tufile
p=pathlib.Path(sys.argv[1]); tf=tufile.parse(p.read_text())
def norm(s):
    s=re.sub(r'/\*.*?\*/','',s,flags=re.S); s=re.sub(r'//[^\n]*','',s)
    s=re.sub(r'\s+',' ',s).strip()
    # drop parameter names in prototypes: "T name," -> "T,"
    if s.startswith('extern') and '(' in s:
        head,_,rest=s.partition('(')
        params=rest.rsplit(')',1)[0]
        ps=[re.sub(r'\s*\b[a-z_]\w*\s*$','',x.strip()) if re.search(r'[\w*]\s+[a-z_]\w*$',x.strip()) else x.strip() for x in params.split(',')]
        s=head+'('+','.join(ps)+')'
    s=re.sub(r'\s*([*,()\[\];{}])\s*',r'\1',s)
    return s
def items(text):
    """split top-level text into (start,end,kind) chunks: typedef/struct bodies and single-line externs"""
    out=[]; i=0; L=text.split('\n'); n=0; pos=[0]
    for l in L: pos.append(pos[-1]+len(l)+1)
    k=0
    while k<len(L):
        l=L[k]
        if re.match(r'^(typedef\s+)?(struct|union|enum)\b[^;]*\{\s*$', l) or re.match(r'^typedef\s+(struct|union)\s*\w*\s*\{',l):
            depth=0; j=k
            while j<len(L):
                depth+=L[j].count('{')-L[j].count('}')
                if depth<=0 and ';' in L[j] and j>=k: break
                j+=1
            out.append((pos[k],pos[j+1],'\n'.join(L[k:j+1]))); k=j+1; continue
        if re.match(r'^(extern\s+[^;{}]*;|typedef\s+[^;{}]*;)\s*$', l):
            out.append((pos[k],pos[k+1],l))
        k+=1
    return out
seen=set(); removed=0
import os
def hdrs(text, acc):
    for h in re.findall(r'#include\s+"([^"]+)"', text):
        f=pathlib.Path('include',h)
        if f.exists() and h not in acc:
            acc[h]=f.read_text(); hdrs(acc[h], acc)
    return acc
extra=os.environ.get('HOIST','').split(',') if os.environ.get('HOIST') else []
if extra:
    lines=tf.prologue.split('\n'); last=max(i for i,l in enumerate(lines) if l.startswith('#include'))
    for h in extra:
        if f'#include "{h}"' not in tf.prologue: lines.insert(last+1, f'#include "{h}"'); last+=1
    tf.prologue='\n'.join(lines)
H=hdrs(tf.prologue,{})
for t in H.values():
    for c in items(t): seen.add(norm(c[2]))
cut=[]
for s_,e,t in items(tf.prologue):
    nt=norm(t)
    if nt in seen: cut.append((s_,e))
    else: seen.add(nt)
for s_,e in reversed(cut): tf.prologue=tf.prologue[:s_]+tf.prologue[e:]
removed+=len(cut)
for b in tf.blocks:
    body=b.body; cut=[]
    depth=0
    for s,e,t in items(body):
        nt=norm(t)
        if nt in seen: cut.append((s,e))
        else: seen.add(nt)
    for s,e in reversed(cut): body=body[:s]+body[e:]
    body='\n'.join(l for l in body.split('\n') if not (l.startswith('#include') and l in tf.prologue))
    removed+=len(cut); b.body=body
p.write_text(tf.render()); print('removed',removed)
