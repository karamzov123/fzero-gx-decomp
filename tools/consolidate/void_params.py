"""void_params.py FILE...: a `void *` parameter or local that is always cast to one type gets that type.

Prototypes in the same file follow; callers in the file that passed another pointer type get the cast instead
(once, at the call). Kept only for identical objects in three regions and no new host C11 errors.
"""
import re
import sys

sys.path.insert(0, 'tools/consolidate')
from fold_temps import functions
from lab import Lab
from ptr_casts import R, host


def cands(t):
    lines = t.split('\n')
    for a, b in functions(lines):
        body = '\n'.join(lines[a:b + 1])
        for m in re.finditer(r'\b(?:const )?(?:void|u8|char) \*(\w+)(?=[,)]|;| = )', body):
            v = m[1]
            ty = {x[1].replace('const ', '') for x in re.finditer(r'\(((?:const )?(?:struct )?\w+) \*\)\s*\(?' + v + r'\b', body)}
            ty -= {'void', 'char'}
            if any(re.fullmatch(r'[usf]\d+|int|double|float|short|long', x) for x in ty):
                continue  # raw memory read in words, not an object of that type
            if len(ty) == 1:
                yield a, b, v, ty.pop(), m[0]


def variant(t, c):
    a, b, v, ty, decl = c
    lines = t.split('\n'); body = '\n'.join(lines[a:b + 1])
    new = body.replace(decl, f'{"const " if decl.startswith("const") else ""}{ty} *{v}', 1)
    pat = r'\((?:const )?' + re.escape(ty) + r' \*\)\s*'
    new = re.sub(r'\(' + pat + v + r'\)(?=->|\[)', v, new)
    new = re.sub(pat + v + r'\b(?!\s*[+-])', v, new)
    t2 = '\n'.join(lines[:a] + [new] + lines[b + 1:])
    head = body[:body.index('{')]
    fn = re.search(r'(\w+)\(', head)
    if fn and decl in head:
        k = head[:head.index(decl)].count(',')

        def fix(m):
            ps = m[2].split(',')
            if k < len(ps) and '*' in ps[k]:
                ps[k] = re.sub(r'(\s*)(const )?\w+ \*', lambda q: (q[1] or '') + (q[2] or '') + ty + ' *', ps[k], count=1)
            return m[1] + ','.join(ps) + ');'
        t2 = re.sub(r'(?m)^((?:static |extern |inline )*[A-Za-z_][\w ]*[ *]+' + fn[1] + r'\()([^;{}()]*)\);', fix, t2)
    return t2


def run(path):
    one, full = Lab(path, R[:1]), Lab(path, R)
    t = one.text; h = host(path, t); n = 0; seen = set()
    while True:
        c = next((c for c in cands(t) if (c[2], c[3], t.split('\n')[c[0]]) not in seen), None)
        if c is None:
            break
        seen.add((c[2], c[3], t.split('\n')[c[0]]))
        x = variant(t, c)
        if x != t and one.try_(x) == 'SAME' and full.try_(x) == 'SAME' and host(path, x) <= h:
            t = x; n += 1
    if n:
        open(path, 'w').write(t)
    if seen:
        print(path, n, 'of', len(seen), 'typed', flush=True)


if __name__ == '__main__':
    for p in sys.argv[1:]:
        try:
            run(p)
        except Exception as e:
            print(p, 'SKIPPED:', type(e).__name__, str(e)[:80], flush=True)
