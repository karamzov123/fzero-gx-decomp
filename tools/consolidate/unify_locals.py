"""Retype the locals of private struct clones that are copied from one shared object to its owned struct (R5).

  unify_locals.py SYMBOL OWNED.h OWNED_NAME OUTDIR [FILE ...] [--write]

`T v; v = *(T *)&SYMBOL; v.unk_4 = x; *(f32 *)((u8 *)&v + 8) = y; ((f32 *)v.a)[3] = z; f((OWNED_NAME *)&v);` becomes
`OWNED_NAME v; v = SYMBOL; v.x = x; v.y = y; v.z = z; f(&v);` for every T a file casts SYMBOL to. The layout of T
(clayout.py) gives each access a byte offset and the owned struct the member there, so differing names do not matter.
A function with an access that falls on no member of the same width stays as it is and is reported. Every candidate
goes through tryfile.py, the whole file first and then function by function when it fails: only functions whose bytes
do not change in any region are converted. Clones nothing names any more are dropped. Results go to
OUTDIR/<path with / as _>, or over src/ with --write. The tree must be built and match before this runs.
"""
import re, sys, os, pathlib, subprocess
from concurrent.futures import ThreadPoolExecutor
sys.path.insert(0, str(pathlib.Path(__file__).parent))
from clayout import Layout, KNOWN
import unify_views as uv

N = r'(0[xX][0-9A-Fa-f]+|\d+)'
DONE, INT = '\x02', '\x01'                # marks on converted accesses: finished; an integer access of a GXColor
KNOWN.update(FontVertexCallback=(4, 4), FontColor=(4, 1))
S = r'(?:const )?(?:struct )?'


class Fail(Exception): pass


def convert_fn(fn, whole, sym, tags, L, O, oname):
    """fn with every local whose type is in tags retyped; raises Fail when an access has no owned member"""
    T = uv.Type(L)

    def member(off, ty):
        size = 4 if '*' in ty else KNOWN.get(ty, (0,))[0]
        for o, sz, t, n, dims, _ in O.layout(oname)[2]:
            if o <= off < o + sz:
                t = t.strip()
                if t == 'GXColor' and size == 1: return '', f'{n}.{"rgba"[off - o]}'
                if off == o and size == sz and not dims:
                    return (INT if t == 'GXColor' and ty in ('u32', 's32', 'int') else ''), n
        raise Fail(f'no member at +0x{off:X} for {ty}')

    for tag in tags:
        for v in dict.fromkeys(re.findall(r'(?<![\w(])' + S + tag + r'\s+(\w+)\s*(?=[;=])', fn)):
            V = r'(?<![\w.>' + DONE + r'])' + v + r'\b'; A = r'(?:\(&\s*' + V + r'\)|&\s*' + V + r')'

            signed = set()

            def put(off, ty):
                mark, n = member(off, uv.norm(ty))
                if uv.norm(ty) == 's32' and not mark and n == 'image': signed.add(n)
                return f'{mark}{DONE}{v}.{n}'

            def walk(s, i):
                w = T.walk(tag, s, i)
                if not w or w[1]: raise Fail(f'{v}: path not resolved near {s[i:i + 30]!r}')
                return w
            # the file's accessor macros: NAME(off) over &v, NAME(v, off) over a member array of v
            for m in re.finditer(r'^#define (\w+)\((\w+)\) \(\*\((\w+) \*\)\(\(u8 \*\)&' + v + r' \+ \(\2\)\)\)', whole, re.M):
                fn = re.sub(r'\b' + m[1] + r'\(' + N + r'\)', lambda k: f'*({m[3]} *)((u8 *)&{v} + {k[1]})', fn)
            for m in re.finditer(r'^#define (\w+)\((\w),(\w)\) \(\(\2\)\.(\w+)\[\(\3\)/(\d)\]\)', whole, re.M):
                fn = re.sub(r'\b' + m[1] + r'\(' + v + r',\s*' + N + r'\)', lambda k: f'{v}.{m[4]}[{int(k[2 - 1], 0) // int(m[5])}]', fn)
            fn = re.sub(r'\*\((\w+) \*\)\(\(u8 \*\)' + A + r' \+ ' + N + r'\)', lambda k: put(int(k[2], 0), k[1]), fn)

            def index(k):                                                # ((T *)v.a)[N], ((T *)&v)[N]
                base = walk(fn, k.start('p'))[0] if k['p'] else 0
                return put(base + int(k['n'], 0) * KNOWN[k['t']][0], k['t'])
            fn = re.sub(r'\(\((?P<t>\w+) ?\*\)(?:&' + V + r'|' + V + r'\.(?P<p>\w+))\)\[(?P<n>0[xX][0-9A-Fa-f]+|\d+)\]', index, fn)
            fn = re.sub(r'\(\*\(\(0\) \+ (' + V + r'\.\w+)\)\)', r'\1[0]', fn)
            fn = re.sub(r'\((' + V + r'\.\w+)\)\[', r'\1[', fn)
            out, pos = [], 0                                             # *(T *)&v.path: the cast gives the type
            for k in re.finditer(r'\*\((\w+) \*\)&' + V + r'\.', fn):
                w = walk(fn, k.end()); out += [fn[pos:k.start()], put(w[0], k[1])]; pos = w[5]
            fn = ''.join(out) + fn[pos:]
            # the address of the packet, or of its first member, behind any casts
            C = r'\(' + S + r'(?:' + oname + r'|' + tag + r'|void) ?\*\)\s*'
            P = r'&\s*' + V + r'(?P<p>\.\w+(?:\.\w+)?(?:\[0\])?)?(?![\w.\[])'

            def address(k):
                if k['p'] and walk(fn, k.start('p') + 1)[0]: return k[0]
                return f'&{DONE}{v}'
            for _ in range(4):
                fn = re.sub(C + r'\((?:\(u32\))?\(?' + P + r'\)?\)(?=[,)])|' + C.replace('(', '(', 1) + r'(?=\()', lambda k: address(k) if '&' in k[0] else k[0], fn)
                fn = re.sub(C + r'(?:&\s*' + V + r')(?![\w.\[])', f'&{DONE}{v}', fn)
                fn = re.sub(C + r'\((&' + DONE + v + r')\)', r'\1', fn)
                fn = re.sub(C + r'(&' + DONE + v + r')(?![\w.\[])', r'\1', fn)
            out, pos = [], 0                                             # v.path
            for k in re.finditer(V + r'\.', fn):
                if k.start() < pos: continue
                w = walk(fn, k.end())
                if w[4]: raise Fail(f'{v}: array used whole near {fn[k.start():k.start() + 30]!r}')
                out += [fn[pos:k.start()], put(w[0], w[2])]; pos = w[5]
            fn = ''.join(out) + fn[pos:]
            D = re.escape(DONE + v)
            for n in signed: fn = re.sub(r'(?<!\))(' + D + r'\.' + n + r')(?= (?:[=!]=|[<>]=?) )', r'(s32)\1', fn)   # signed in the clone
            fn = re.sub(r'\*\(&(' + D + r'\.\w+)\)', r'\1', fn)
            fn = re.sub(r'(^|[\s,+\-*/;(])\((' + INT + '?' + D + r'\.[\w.]+)\)', r'\1\2', fn)
            fn = re.sub(INT + '(' + D + r'\.\w+ = )\*\(\w+ \*\)', r'\1*(GXColor *)', fn)
            fn = re.sub(INT + '(' + D + r'\.\w+ = )\*(\w+);', r'\1*(GXColor *)\2;', fn)
            fn = re.sub(INT + '(' + D + r'\.\w+)', r'*(u32 *)&\1', fn)
            fn = re.sub('(' + D + r'\.vertex_callback = )\((?:u32|void \(\*\)\(void \*, void \*\))\)', r'\1(FontVertexCallback)', fn)
        fn = re.sub(r'(?<![\w(])' + S + tag + r'(\s+\w+\s*[;=])', oname + r'\1', fn)
    fn = re.sub(r'= \(*\*[^;=]*\*\)\s*\(*&' + sym + r'\)*;', f'= {sym};', fn)
    return fn.replace(DONE, '')


def tryfile(path, text, tmp):
    p = pathlib.Path(tmp); p.write_text(text)
    r = subprocess.run([sys.executable, 'tools/consolidate/tryfile.py', path, str(p)], capture_output=True, text=True)
    return r.stdout.strip().startswith('SAME'), (r.stdout + r.stderr).strip()


def finish(t, tags, O):
    """drop the clones nothing names any more, unions and their accessor macros included"""
    t = uv.drop_unused(t, set(tags) - set(O.structs))
    for k in reversed(list(re.finditer(r'^typedef (?:struct|union)(?: \w+)? \{(?:[^{}]|\{[^{}]*\})*\} (\w+);\n', t, re.M))):
        if k[1] in tags and len(re.findall(r'\b' + k[1] + r'\b', t)) == len(re.findall(r'\b' + k[1] + r'\b', k[0])): t = t[:k.start()] + t[k.end():]
    return t


def main(a):
    write = '--write' in a; a = [x for x in a if x != '--write']
    sym, hdr, oname, outdir = a[:4]
    O = Layout(pathlib.Path(hdr).read_text())
    files = a[4:] or sorted(str(p) for p in pathlib.Path('src').rglob('*.c') if sym in p.read_text(errors='replace'))
    pool = ThreadPoolExecutor(min(10, (os.cpu_count() or 4) // 2))

    def one(path):
        t = pathlib.Path(path).read_text(); log = []
        tags = sorted(set(re.findall(r'\(' + S + r'(\w+) ?\*\)\s*\(*&' + sym + r'\b', t)) - {oname, 'u32', 'u8', 'f32', 'void', 'char'})
        hdrs = ''.join(pathlib.Path('include', h).read_text() for h in re.findall(r'#include "((?:rel|game)/[^"]+)"', t) if pathlib.Path('include', h).exists())
        L = Layout(hdrs + t); done = []
        for s, e in uv.bodies(t):
            if sym not in t[s:e] and not any(re.search(r'\b' + x + r'\b', t[s:e]) for x in tags): continue
            name = re.search(r'(\w+)\s*\(', t[s:e])[1]
            try: g = convert_fn(t[s:e], t, sym, tags, L, O, oname)
            except (Fail, KeyError) as x: log.append(f'  {name}: left: {x}'); continue
            if g != t[s:e]: done.append((s, e, name, g))
        if not done: return path, None, log
        def build(sel):
            x = t
            for s, e, _, g in reversed(sel): x = x[:s] + g + x[e:]
            return finish(x, tags, O)
        stem = pathlib.Path(outdir) / path.replace('/', '_')
        ok, msg = tryfile(path, build(done), stem)
        if not ok:
            res = [tryfile(path, build([d]), f'{stem}.{i}.c') for i, d in enumerate(done)]
            for i, (d, (k, m)) in enumerate(zip(done, res)):
                pathlib.Path(f'{stem}.{i}.c').unlink()
                if not k: log.append(f'  {d[2]}: ' + '\n    '.join(m.splitlines()[:9]))
            done = [d for d, (k, _) in zip(done, res) if k]
            ok, msg = tryfile(path, build(done), stem) if done else (False, '')
            if done and not ok: log.append('  the separately identical functions differ together: ' + msg[:400])
        log.append(f'  converted {len(done) if ok else 0}')
        if not ok: stem.unlink(); return path, None, log
        if write: pathlib.Path(path).write_text(stem.read_text())
        return path, stem, log
    for path, stem, log in pool.map(one, files):
        print(path if stem else f'{path}: unchanged'); print('\n'.join(log))


if __name__ == '__main__':
    main(sys.argv[1:])
