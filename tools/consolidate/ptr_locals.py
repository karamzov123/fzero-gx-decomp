"""ptr_locals.py FILE...: gives integer locals that hold an address their pointer type.

`uintptr_t p; p = (uintptr_t)f(); g((T *)p);` becomes `T *p; p = f(); g(p);`. The candidate types are the ones the local
is cast to, then void *. A change stays only where the object code is the same in all three regions.
"""
import collections
import re
import subprocess
import sys

sys.path.insert(0, 'tools/consolidate')
from fold_temps import functions
from lab import Lab

R = ('GFZE01', 'GFZP01', 'GFZJ01')
INT = r'(?:uintptr_t|intptr_t|u32|s32|int)'


def variants(body, v, line):
    """Texts of the function body with v as a pointer, best type first."""
    casts = collections.Counter(re.sub(r'\bconst ', '', m) for m in
                                re.findall(r'\(((?:const )?(?:struct )?\w+ \*)\)\(?' + v + r'\b', body))
    casts.pop('uintptr_t *', None)
    types = [t for t, _ in casts.most_common()] + ['void *']
    for t in dict.fromkeys(types):
        b = body.replace(line, re.sub(INT + r' ' + v + r';', lambda m: f'{t}{v};', line), 1)
        # assignments lose their cast to integer, uses their cast to the pointer type
        b = re.sub(r'\b' + v + r' = \((?:uintptr_t|intptr_t|u32|s32|int)\)\s*', f'{v} = ', b)
        own = re.sub(r'\((?:const )?' + re.escape(t) + r'\)' + v + r'\b', v, b)
        bare = re.sub(r'\((?:const )?(?:struct )?\w+ \*\)' + v + r'\b(?!->|\[)', v, own)
        yield t, own
        if bare != own:
            yield t, bare
            const = re.sub(r'\b' + v + r' (==|!=) 0\b', v + r' \1 NULL', bare)
            yield t, const


def run(path):
    L = Lab(path, R[:1]); full = Lab(path, R); t = L.text; done = []
    names = []
    for a, b in functions(t.split('\n')):
        body = '\n'.join(t.split('\n')[a:b])
        for m in re.finditer(r'(?m)^\s*(' + INT + r') (\w+);$', body):
            v = m[2]
            if re.search(r'\*\)\(?' + v + r'\b', body):
                names.append((t.split('\n')[a - 1] + t.split('\n')[a], v, m[1]))
    for head, v, ty in names:
        lines = t.split('\n')
        s = next(((a, b) for a, b in functions(lines) if lines[a - 1] + lines[a] == head), None)
        if not s:
            continue
        body = '\n'.join(lines[s[0]:s[1]]); m = re.search(r'(?m)^\s*' + INT + ' ' + v + ';$', body)
        if not m:
            continue
        c = {}
        for i, (tt, x) in enumerate(variants(body, v, m[0])):
            c[i, tt] = '\n'.join(lines[:s[0]]) + '\n' + x + '\n' + '\n'.join(lines[s[1]:])
        res = dict(L.run(c, quiet=True)); ok = [k for k in c if res[k] == 'SAME' and full.try_(c[k]) == 'SAME']
        if ok:  # fewest casts, then the most specific type
            k = min(ok, key=lambda k: (len(c[k]) - (0 if k[1] == 'void *' else 1), k[0])); t = c[k]; done.append(f'{v}:{k[1]}')
    if done:
        open(path, 'w').write(t); print(path, len(done), 'of', len(names), ' '.join(done), flush=True)
    elif names:
        print(path, 0, 'of', len(names), ' '.join(n[1] for n in names)[:80], flush=True)


for p in sys.argv[1:]:
    try:
        run(p)
    except Exception as e:
        print(p, 'SKIPPED:', type(e).__name__, str(e)[:80], flush=True)
