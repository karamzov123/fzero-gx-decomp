"""Give every function that C files declare by hand a prototype in a header, taken from its definition.

  api_headers.py [--write] [--skip FILE]

A function that other files declare and no header has goes to the header of its source file: include/rel/<module>/<tu>_api.h, or
one header for each library. Existing files grow. Functions whose types only their own file knows are listed.
FILE names functions, headers and HEADER:TYPE-HEADER pairs to leave alone: a caller declares the function in another way, which is evidence.
Run use_headers.py --apply afterwards: it checks every caller. The definition's own file is checked by the gate.
"""
import collections, os, pathlib, re, sys
sys.path.insert(0, str(pathlib.Path(__file__).parent))
from use_headers import strip, tables

BASIC = set('void char short int long float double signed unsigned const struct volatile register '.split())


def types():
    """typedef name -> the smallest header that defines it"""
    out = {}
    for d, _, fs in os.walk('include'):
        for f in fs:
            p = os.path.join(d, f)
            if not f.endswith('.h') or 'fzgx' in p: continue
            t = strip(open(p, errors='replace').read())
            for m in re.finditer(r'(?m)^\}\s*(\w+)\s*(?:,[^;]*)?;|^typedef [^;{}]*?\b(\w+)(?:\[[^\]]*\])*;|^typedef [^;{}]*\(\*(\w+)\)\([^;]*\);', t):
                n = m[1] or m[2] or m[3]
                fwd = bool(re.match(r'typedef struct (\w+) \1;', m[0]))
                k = (fwd, len(t))
                if n not in out or k < out[n][0]: out[n] = (k, p[len('include/'):])
    return {n: v[1] for n, v in out.items()}


CRI = (('mpv', 'mpv_lib'), ('sfd', 'sfd_lib'), ('mwsfd', 'mwsfd'), ('mwstm', 'mwsfd'), ('mps', 'mps'), ('sfx', 'sfx'), ('cft', 'cft'), ('dct', 'dct'),
       ('ax_rna', 'rna'), ('rna', 'rna'), ('adx', 'adx_lib'), ('cri', 'adx_lib'), ('lsc', 'lsc'), ('sj', 'sj'))


def header(f, stem):
    """<tu>_api.h for game code; for libraries the header of the same name if there is one, else one header per library."""
    d = f.split('/')
    if d[1] == 'rel' and d[2] != 'movie_module': return f'include/rel/{d[2]}/{stem}_api.h'
    if d[1] == 'rel' or d[2] == 'adx': return f"include/sofdec/{next((h for k, h in CRI if stem.startswith(k)), stem)}.h"
    if len(d) == 3: return f'include/dol/{stem}.h'
    same = [str(p) for p in pathlib.Path('include/dolphin').rglob(stem + '.h')]
    if len(same) == 1: return same[0]
    if d[2] == 'card': return 'include/dolphin/card/CARDPriv.h'
    if d[2] in ('os', 'gx'): return f'include/dolphin/{d[2]}/{d[2].upper()}Internal.h'
    return f'include/dolphin/{d[2]}.h' if os.path.exists(f'include/dolphin/{d[2]}.h') else f'include/dol/{d[2]}.h'


def main():
    fs, defs, hdr = tables(); ty = types(); av = sys.argv
    no = set(open(av[av.index('--skip') + 1]).read().split()) if '--skip' in av else set()
    want = collections.Counter()
    for f in fs:
        for n in set(re.findall(r'(?m)^(?:extern )?(?:const |struct |unsigned |signed )*\w[\w ]*[ *]+(\w+)\([^;{}]*\);', strip(open(f, errors='replace').read()))):
            if n in defs and n not in hdr and n not in no and defs[n] != f: want[n] += 1
    by = collections.defaultdict(list); skip = collections.Counter()
    for n in want: by[defs[n]].append(n)
    made = 0
    for f, ns in sorted(by.items()):
        stem = os.path.basename(f)[:-2]; h = header(f, stem)
        t = re.sub(r'(?m)^asm ', '', strip(open(f, errors='replace').read())); protos = []; need = {'types.h'}
        for m in re.finditer(r'(?m)^((?:const |struct )*\w[\w ]*[ *]+)(\w+)\(([^;{}]*)\)\s*\{', t):
            if m[2] not in ns: continue
            if '#' in m[3]: skip['#if in parameters'] += 1; continue
            a = re.sub(r'\bregister ', '', re.sub(r'\s+', ' ', m[3]).strip())
            sig = f'{m[1]}{m[2]}({a});'
            words = set(re.findall(r'[A-Za-z_]\w*', m[1]))
            for p in re.split(r',(?![^()]*\))', a):
                w = re.findall(r'[A-Za-z_]\w*', p)
                words |= set(w[:-1] if len(w) > 1 and '(' not in p else w if '(' not in p else [x for x in w if x in ty or x[0].isupper()])
            words -= BASIC
            un = [w for w in words if w not in ty]
            if un or not a: skip['old-style' if not a else un[0]] += 1; continue
            if any(f'{h}:{ty[w]}' in no for w in words): skip['type header'] += 1; continue
            need |= {ty[w] for w in words}; protos.append((m[2], sig))
        protos = list(dict(protos).items())
        if not protos: continue
        if h in no: skip['header left alone'] += len(protos); continue
        need.discard(h[len('include/'):]); made += len(protos)
        body = ''.join(s + '\n' for _, s in protos)
        if '--write' not in sys.argv: continue
        os.makedirs(os.path.dirname(h), exist_ok=True); note = f'/* {f[4:]} */\n'; body = body if h.endswith('_api.h') and os.path.exists(h) else note + body; note = ''
        if os.path.exists(h):
            x = open(h).read(); inc = ''.join(f'#include "{i}"\n' for i in sorted(need) if f'"{i}"' not in x)
            k = x.find('#include') if '#include' in x else x.index('\n', x.index('#define')) + 1; e = x.rindex('#endif'); x = x[:k] + inc + x[k:e].rstrip() + '\n' + body + '\n' + x[e:]
        else:
            g = re.sub(r'\W', '_', h[len('include/'):]).upper()
            x = f'#ifndef {g}\n#define {g}\n\n' + ''.join(f'#include "{i}"\n' for i in sorted(need, key=lambda i: (i != 'types.h', i))) + f'\n{note}{body}\n#endif\n'
        open(h, 'w').write(x)
    print(len(want), 'functions without a header;', made, 'prototypes in', len(by), 'files; skipped', sum(skip.values()), skip.most_common(25))


if __name__ == '__main__': main()
