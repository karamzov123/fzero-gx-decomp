"""Rewrite every private struct view of one global object into members of its owned struct (R5).

  unify_views.py SYMBOL OWNED.h OWNED_NAME OUTDIR [FILE ...] [--alias PRIVATE=OWNED ...]

A collapsed file often reaches one object through dozens of private structs: ((T *)&SYM)->m, (*(T *)&SYM).m,
((Elem *)&SYM)[i].m, T *p = (T *)&SYM; p->m, or its own extern type. The layout of each T (clayout.py) gives every
access a byte offset plus variable strides, and the owned struct gives the member at that offset. An access whose
type differs from the member's at the same size becomes *(type *)&member and is reported; anything that does not
fall on one member is left alone and reported. The private extern becomes #include "OWNED.h" and the structs nothing names any more are dropped;
SYMBOL's own file (a definition) gets the owned type. --alias renames a
private clone that already has the layout and member names of an owned struct and drops its typedef. Candidates go to OUTDIR/<path with / as _>: check each with
tryfile.py; src/ is never changed.
"""
import re, sys, pathlib, subprocess
sys.path.insert(0, str(pathlib.Path(__file__).parent))
from clayout import Layout, KNOWN

NORM = {'float': 'f32', 'int': 's32', 'unsigned int': 'u32', 'short': 's16', 'unsigned short': 'u16', 'char': 's8',
        'unsigned char': 'u8', 'signed char': 's8', 'long': 's32', 'unsigned long': 'u32', 'BOOL': 's32'}
ALIAS = {}  # --alias PRIVATE=OWNED


def norm(t):
    t = NORM.get(t.strip(), t.strip())
    return re.sub(r'\w+', lambda k: ALIAS.get(k[0], k[0]), t) if ALIAS else t


def bracket(s, i):
    """s[i] == '[': (inner text, index after the matching ])"""
    d, j = 0, i
    while True:
        d += {'[': 1, ']': -1}.get(s[j], 0); j += 1
        if d == 0: return s[i + 1:j - 1], j


def const(x):
    try: return int(x.strip().rstrip('uU'), 0)
    except ValueError: return None


class Type:
    """element type name (or None for a pointer/scalar leaf), used while walking a path"""
    def __init__(self, L): self.L = L

    def walk(self, tname, s, i, off=0, var=()):
        """follow `m[..].n[..]` from s[i]; -> (offset, strides, leaf type, leaf size, dims left, end) or None"""
        sub = None
        while True:
            m = re.compile(r'\s*(\w+)').match(s, i)
            if not m: return None
            try: fields = sub or self.L.layout(tname)[2]
            except KeyError: return None
            f = next((x for x in fields if x[3] == m.group(1)), None)
            if not f: return None
            o, size, ty, _, dims, sub = f
            off += o; i = m.end(); dims = list(dims); n = 1
            for d in dims: n *= d
            el = size // n; step = size
            while dims and i < len(s) and s[i] == '[':
                x, i = bracket(s, i); step //= dims.pop(0); c = const(x)
                if c is None: var += ((step, x),)
                else: off += c * step
            t = ty.strip()
            if i < len(s) and s[i] == '.' and not dims and '*' not in t:
                tname = re.sub(r'^struct\s+', '', t); i += 1; continue
            return off, var, norm(t), el, dims, i


def member(O, oname, off, var, want, dims):
    """the owned member at off with the given strides: (path, type, dims left) or None"""
    var = list(var); path = ''; name = oname
    while True:
        f = next((x for x in O.layout(name)[2] if x[0] <= off < x[0] + x[1]), None)
        if not f or f[3].startswith('pad'): return None
        o, size, ty, fn, fd, _ = f
        path += ('.' if path else '') + fn; off -= o; fd = list(fd); step = size
        while fd:
            if not off and not var and len(fd) == len(dims): break      # the access names an array too
            step //= fd.pop(0); c, off = off // step, off % step
            v = next((v for v in var if v[0] == step), None)
            if v:
                var.remove(v); path += f'[{v[1]}]' if not c else f'[({v[1]}) + {c}]'
            else: path += f'[{c}]'
        t = ty.strip()
        if '*' in t or t in KNOWN or (not off and not var and t == want): 
            return (path, norm(t), fd) if not off and not var else None
        name = t


TOKEN = re.compile(r'/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'|[{}]', re.S)


def bodies(t):
    """(start, end) of every function definition, signature included"""
    out = []
    for k in re.finditer(r'^[A-Za-z_][^;{}#=]*\)\s*\{', t, re.M):
        d = 1; e = -1
        for z in TOKEN.finditer(t, k.end()):
            d += {'{': 1, '}': -1}.get(z[0], 0)
            if not d: e = z.end(); break
            if z[0].startswith('/* fzgx:end'): break                        # unbalanced (#if halves): fall back
        if e < 0: e = t.find('\n}', k.end()) + 2
        if e > 2 and (not out or k.start() >= out[-1][1]): out.append((k.start(), e))
    return out


def convert(text, sym, O, oname, inc, hdrs, rep):
    Y = re.escape(sym); C = r'\((?:struct )?(\w+) ?\* ?\)\s*'
    L = Layout(hdrs + text); T = Type(L); t = text
    m = re.search(r'^[ \t]*extern\s+(?:volatile\s+)?(?:struct\s+)?(\w+)\s+' + Y + r'\s*(\[[^\]]*\])?\s*;', t, re.M)
    d = re.search(r'^(?:struct\s+)?(\w+)\s+' + Y + r'\s*;', t, re.M)
    h = re.search(r'^extern\s+(\w+)\s+' + Y + r'\s*;', hdrs, re.M)      # declared by a generated header
    decl = (m or d or h).group(1) if (m or d or h) else None; arr = bool(m and m.group(2))
    for a in sorted(ALIAS, key=len, reverse=True):                       # clones with the owned layout: rename
        t = re.sub(r'^typedef struct(?: \w+)? \{[^{}]*\} ' + a + r';$', lambda k: '\n' * k[0].count('\n'), t, flags=re.M)
        t = re.sub(r'\b(?:struct )?' + a + r'\b', ALIAS[a], t)
    if decl in ALIAS: decl = ALIAS[decl]
    # byte-array declarations: SYM + N, *(T *)(SYM + N), SYM[N]
    if arr and decl == 'u8':
        t = re.sub(r'\*\((\w+) \*\)\(' + Y + r' \+ (0x[0-9A-Fa-f]+|\d+)\)', lambda k: acc(O, oname, sym + '.', int(k[2], 0), (), k[1], [], rep) or k[0], t)
        t = re.sub(r'(?<![\w.])' + Y + r'\[(0x[0-9A-Fa-f]+|\d+)\]', lambda k: acc(O, oname, sym + '.', int(k[1], 0), (), 'u8', [], rep) or k[0], t)
        t = re.sub(r'(?<![\w.&])' + Y + r'(?=\s*[,)])', '&' + sym, t)
    # #define SYM (*(T *)&SYM) ... #undef SYM: the region reads SYM as T
    for k in reversed(list(re.finditer(r'^#define ' + Y + r' \(\*\((?:struct )?(\w+) \*\)&' + Y + r'\)[ \t]*$', t, re.M))):
        u = re.compile(r'^#undef ' + Y + r'[ \t]*$', re.M).search(t, k.end())
        e, f = (u.start(), u.end()) if u else (len(t), len(t))
        t = t[:k.start()] + re.sub(r'(?<![\w.>])' + Y + r'\.', f'(({k[1]} *)&{sym})->', t[k.end():e]) + t[f:]
    # other macros whose body is a view of the object: expand them
    for k in reversed(list(re.finditer(r'^#define (\w+)(\((\w+)\))? (\(\((?:struct )?\w+ \*\)&' + Y + r'\)(?:\[(\w+)\])?)[ \t]*$', t, re.M))):
        u = re.compile(r'^#undef ' + k[1] + r'[ \t]*$', re.M).search(t, k.end()); e, f = (u.start(), u.end()) if u else (len(t), len(t))
        body = t[k.end():e]
        if k[2]: body = re.sub(r'\b' + k[1] + r'\((\w+)\)', lambda z: k[4].replace(f'[{k[3]}]', f'[{z[1]}]'), body)
        else: body = re.sub(r'\b' + k[1] + r'\b', lambda z: k[4], body)
        if not re.search(r'\b' + k[1] + r'\b', body): t = t[:k.start()] + body + t[f:]
    # byte views: (*(u8 (*)[])&SYM.first) + N, SYM + N through (u8 *)
    first = r'(?:\.\w+)?'
    t = re.sub(r'\(\*\(u8 \(\*\)\[\]\)&' + Y + first + r'\)', f'((u8 *)&{sym})', t)
    B = r'\(\(u8 \*\)&' + Y + r'\)'; N = r'(0x[0-9A-Fa-f]+|\d+)'
    byte = lambda ty, n, k: acc(O, oname, sym + '.', int(n, 0), (), norm(ty), [], rep) or k[0]
    t = re.sub(r'\*\((\w+(?: \*)?) ?\*\)\(' + B + r' \+ ' + N + r'\)', lambda k: byte(k[1], k[2], k), t)
    t = re.sub(r'\*\((\w+) \*\)\(' + N + r' \+ ' + B + r'\)', lambda k: byte(k[1], k[2], k), t)
    t = re.sub(r'\*\(' + B + r' \+ ' + N + r'\)', lambda k: byte('u8', k[1], k), t)
    t = re.sub(r'\*\(\(u8 \*\)&' + Y + r' \+ ' + N + r'\)', lambda k: byte('u8', k[1], k), t)
    t = re.sub(r'\*\((\w+) \*\)' + B, lambda k: byte(k[1], '0', k), t)
    def addr(k):
        f = next((x for x in O.layout(oname)[2] if x[0] == int(k[1], 0)), None)
        return k[0] if not f else (sym + '.' if f[4] else '&' + sym + '.') + f[3]
    t = re.sub(r'\(u32\)\(\(u8 \*\)&' + Y + r' \+ ' + N + r'\)', addr, t)
    t = re.sub(r'\(\(u8 \*\)&' + Y + r' \+ ' + N + r'\)', addr, t)
    if arr and decl == 'u8': t = re.sub(r'(?<![\w.&])' + Y + r' \+ ' + N + r'(?=\s*[,)])', addr, t)
    # identity wrappers around the object's address
    for _ in range(8):
        t0 = t
        t = re.sub(r'&' + Y + r'\.unk_0\b(?=\s*\))(?<=\*\)&' + sym + r'\.unk_0)', '&' + sym, t)
        t = re.sub(r'&\s*\(\*\s*\(' + C + '&' + Y + r'\)\)', lambda k: f'({k[1]} *)&{sym}', t)
        t = re.sub(r'&\s*\(\*\s*' + C + '&' + Y + r'\)', lambda k: f'({k[1]} *)&{sym}', t)
        t = re.sub(C + r'\(' + C + r'&' + Y + r'\)', lambda k: f'({k[1]} *)&{sym}', t)
        t = re.sub(C + C + r'&' + Y + r'\b(?!\.)', lambda k: f'({k[1]} *)&{sym}', t)
        t = re.sub(r'\(\*\s*\(' + C + '&' + Y + r'\)\)\s*\.', lambda k: f'(({k[1]} *)&{sym})->', t)
        t = re.sub(r'\(\*\s*' + C + '&' + Y + r'\)\s*\.', lambda k: f'(({k[1]} *)&{sym})->', t)
        t = re.sub(r'\(\(' + C + '&' + Y + r'\)\)', lambda k: f'(({k[1]} *)&{sym})', t)
        if t == t0: break

    def sweep(t, pat, tn, base):
        out, pos = [], 0
        for k in pat.finditer(t):
            if k.start() < pos: continue
            ty = tn or k[1]; i = k.end(); off, var = 0, ()
            if not tn and t[i - 1] == '[':                                # ((Elem *)&SYM)[i].m
                x, i = bracket(t, i - 1)
                if t[i:i + 1] != '.': continue
                i += 1
                try: es = L.size_of(ty)[0]
                except KeyError: continue
                c = const(x); off = c * es if c is not None else 0; var = () if c is not None else ((es, x),)
            w = T.walk(ty, t, i, off, var)
            line = t.count('\n', 0, k.start()) + 1
            if not w: rep.append(f'{line}: {ty} path not resolved'); continue
            o, v, leaf, size, dims, end = w; v = tuple((s, sweep(x, pat, tn, base)) for s, x in v)
            r = acc(O, oname, base or sym + '.', o, v, leaf, dims, rep, line)
            z = re.match(r'\(\((\w+) \*\)(.*)\)$', r or '')
            if z and z[1] in L.structs and not dims and re.match(r'->|\[', t[end:]):
                f = next(x for x in O.layout(oname)[2] if x[0] == o); on = f[2].strip().rstrip('* ').strip()
                j, o2, v2, idx = end + 2, 0, (), '->'
                if t[end] == '[': x, j = bracket(t, end); idx = f'[{x}].'; j += 1
                w2 = T.walk(z[1], t, j) if on in O.structs else None
                r2 = member(O, on, w2[0], w2[1], w2[2], w2[4]) if w2 else None
                if r2 and r2[1] == w2[2] and len(r2[2]) == len(w2[4]): r, end = z[2] + idx + r2[0], w2[5]; rep.pop()
            if r: out += [t[pos:k.start()], r]; pos = end
        return ''.join(out) + t[pos:]
    if decl and not arr and decl != 'u8' and decl != oname and decl in L.structs:
        t = sweep(t, re.compile(r'(?<![\w.>])' + Y + r'\.'), decl, None)
    t = sweep(t, re.compile(r'\(' + C + '&' + Y + r'\)(?:->|\[)'), None, None)
    # variables and parameters typed as a view of the whole object: every cast target whose members all fit
    views = {k[1] for k in re.finditer(r'\(' + C[2:] + '&' + Y + r'\b(?!\.)', t)} | ({decl} if decl and decl != 'u8' else set())
    for v in sorted(views - {oname, 'u8', 's16', 'u16', 'void', 'char'}):
        try: size, _, fields = L.layout(v)
        except KeyError: continue
        ok = all(x[3].lstrip('_').startswith('pad') or member(O, oname, x[0], (), norm(x[2]) if '*' not in x[2] else x[2].strip(), x[4]) or x[4] or x[2].strip() in L.structs
                 for x in fields)
        slot = size == 0x20 and oname == 'RaceSelect'
        if not ok and not slot: rep.append(f'0: view {v} has members the owned struct does not'); continue
        for a, b in reversed(bodies(t)):
            fn = t[a:b]
            for q in sorted(set(re.findall(r'\b' + v + r' \*\s*(\w+)\s*(?=[;,)=])', fn))):
                src = set(re.findall(r'\b' + q + r' = ([^;]*);', fn))
                if slot and not (src and all('&' + sym in z for z in src)): continue
                n = len(rep); g = sweep(fn, re.compile(r'(?<![\w.>])' + q + r'(?:->|\[)'), v, q + '->')
                if len(rep) > n and re.search('not resolved|no member|array shape| over ', ' '.join(rep[n:])): continue
                if slot and re.search(r'\b' + q + r'(\+\+|--| \+= )|(\+\+|--)' + q + r'\b', fn): continue
                g = re.sub(r'\b(?:struct )?' + v + r' \*(\s*)' + q + r'\b', lambda z: oname + ' *' + z[1] + q, g)
                fn = re.sub(r'\b' + q + r' = \((?:struct )?' + v + r' \*\)&' + Y, f'{q} = &{sym}', g)
            t = t[:a] + fn + t[b:]
        # every variable of type v converted: the name goes away (prototypes, parameters, casts); not while an access
        # through v is unresolved, where a member of the same name may sit at another offset
        left = re.search(r'\(\((?:struct )?' + v + r' \*\)&' + Y + r'\)(?:->|\[)', t)
        if not slot and not left and not any(re.search(r'(?<![\w.>])' + q + r'->', t[a:b]) for a, b in bodies(t)
                                for q in re.findall(r'\b' + v + r' \*\s*(\w+)', t[a:b])):
            keep = []
            t = re.sub(r'^(?:typedef )?struct(?: \w+)? \{(?:[^{}]|\{[^{}]*\})*\}[ \w]*;', lambda k: keep.append(k[0]) or f'\0{len(keep) - 1}\0', t, flags=re.M)
            t = re.sub(r'\b(?:struct )?' + v + r' \*', oname + ' *', t)
            t = re.sub('\0(\\d+)\0', lambda k: keep[int(k[1])], t)
    # byte arithmetic over a table the owned struct points to
    for f in O.layout(oname)[2]:
        tn = f[2].strip().rstrip('* ').strip()
        if '*' not in f[2] or tn not in O.structs: continue
        es = O.layout(tn)[0]; E = r'\(\(u8 \*\)((?:' + Y + r'\.|\w+->)' + f[3] + r')\)'
        ix = r' \+ (\((?:s16|s32)\)\([^()]*\)|\([^()]*\)|\w+) \* (?:0x%X|0x%x|%d)' % (es, es, es)
        def fix(z, ty=None):
            i, o = (z[3], z[4]) if ty else (z[2], z[3])
            r = member(O, tn, int(o or '0', 0), (), ty or 'u8', [])
            return f'{z[2] if ty else z[1]}[{i}].{r[0]}' if r and r[1] == (ty or 'u8') and not r[2] else z[0]
        t = re.sub(r'\*\((\w+) \*\)\(' + E + ix + r'(?: \+ (0x[0-9A-Fa-f]+|\d+))?\)', lambda z: fix(z, z[1]), t)
        t = re.sub(r'\*\((\w+) \*\)\(' + E + r' \+ (0x[0-9A-Fa-f]+|\d+)\)',
                   lambda z: (lambda r: f'{z[2]}->{r[0]}' if r and r[1] == z[1] else z[0])(member(O, tn, int(z[3], 0), (), z[1], [])), t)
    t = re.sub(r'\(&(' + Y + r'\.\w+)\[0\]\)\[', r'\1[', t)
    t = re.sub(r'\(' + re.escape(oname) + r' \*\)&' + Y, '&' + sym, t)
    t = t.replace(f'(&{sym})->', sym + '.')
    t = re.sub(r'(\(\w+ \*\))\(\(\w+ \*\)(' + Y + r'\.\w+)\)', r'\1\2', t)
    if m:
        t = re.sub(r'^[ \t]*extern\s+[^;\n]*\b' + Y + r'\b[^;\n]*;[^\n]*\n', '', t, flags=re.M)
        k = re.search(r'^#include "[^"]+"[^\n]*\n', t, re.M); t = t[:k.end()] + inc + '\n' + t[k.end():]
    if d: t = re.sub(r'^(?:struct\s+)?\w+(\s+' + Y + r'\s*;)', oname + r'\1', t, flags=re.M)
    if decl and decl in L.structs and decl != oname: t = re.sub(r'\b(?:struct )?' + decl + r' \*(?=\s*\w+\s*[;,=)])', oname + ' *', t)
    for a in set(re.findall(r'^struct (\w+) \{', t, re.M)):                 # tag-only structs keep their keyword
        t = re.sub(r'(?<!struct )\b' + a + r'(?= \*)', 'struct ' + a, t)
    return drop_unused(t, set(L.structs) - set(O.structs))


def drop_unused(t, names):
    """remove the private struct definitions nothing names any more (only those the original text used for views)"""
    while True:
        hit = None
        for k in re.finditer(r'^(?:typedef )?struct(?: (\w+))? \{(?:[^{}]|\{[^{}]*\})*\}([ \w]*);[^\n]*\n', t, re.M):
            ids = [x for x in (k[1], k[2].strip()) if x]
            if ids and all(x in names for x in ids) and all(len(re.findall(r'\b' + x + r'\b', t)) == len(re.findall(r'\b' + x + r'\b', k[0])) for x in ids):
                hit = k; break
        if not hit: return t
        s, e = hit.start(), hit.end()
        c = re.search(r'(?:^[ \t]*/\*(?:(?!\*/).)*\*/[ \t]*\n|^[ \t]*//[^\n]*\n)\Z', t[:s], re.M | re.S)
        if c and 'fzgx:' not in c[0] and c[0].count('/*') <= 1: s = c.start()
        if t[:s].endswith('\n\n') and t[e:e + 1] == '\n': e += 1
        t = t[:s] + t[e:]


def acc(O, oname, base, off, var, leaf, dims, rep, line=0):
    r = member(O, oname, off, var, leaf, dims)
    if not r: rep.append(f'{line}: no member at +0x{off:X} {leaf} {list(var)}'); return None
    path, ty, left = r
    if len(left) != len(dims):
        rep.append(f'{line}: +0x{off:X} array shape {dims} over {path} {left}'); return None
    if re.sub(r'\s', '', ty) == re.sub(r'\s', '', leaf): return base + path
    size = lambda x: 4 if '*' in x else KNOWN.get(x, (0,))[0]
    if left or (size(ty) != size(leaf)): rep.append(f'{line}: +0x{off:X} {leaf} over {ty} {path}'); return None
    rep.append(f'{line}: +0x{off:X} {leaf} view of {ty} {path}')
    return f'(*({leaf} *)&{base}{path})' if '*' not in ty else f'(({leaf}){base}{path})'


def main(a):
    while '--alias' in a:
        i = a.index('--alias'); k, v = a[i + 1].split('='); ALIAS[k] = v; del a[i:i + 2]
    sym, hdr, oname, outdir = a[:4]
    O = Layout(pathlib.Path(hdr).read_text())
    files = a[4:] or sorted(str(p) for p in pathlib.Path('src').rglob('*.c') if re.search(r'\b' + sym + r'\b', p.read_text(errors='replace')))
    inc = '#include "' + (hdr.split('include/', 1)[1] if 'include/' in hdr else 'game/' + pathlib.Path(hdr).name) + '"'
    for path in files:
        s = pathlib.Path(path).read_text(errors='replace'); rep = []
        # the committed headers: the working copy may already declare SYMBOL with the owned type
        hs = ''.join(subprocess.run(['git', 'show', f'HEAD:include/{h}'], capture_output=True, text=True).stdout for h in re.findall(r'#include "(rel/[^"]+)"', s))
        t = convert(s, sym, O, oname, inc, hs, rep)
        left = len(re.findall(r'\((?:struct )?\w+ ?\*\)\s*\(?&' + sym + r'\b(?!\.)', t))
        print(f'{path}: {"changed" if t != s else "unchanged"}; casts of the whole object left {left}; notes {len(rep)}')
        for r in rep: print('    ' + r)
        if t != s: (pathlib.Path(outdir) / path.replace('/', '_')).write_text(t)


if __name__ == '__main__':
    main(sys.argv[1:])
