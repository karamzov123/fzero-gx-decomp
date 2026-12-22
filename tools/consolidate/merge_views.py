"""Rewrite private struct views of an object that functions reach through a pointer into members of its owned struct (R5).

  merge_views.py FILE OUT --view PRIVATE=OWNED ... [--deref OWNED.member=OWNED2] [--handle FUNC.var=OWNED]
                 [--owned HEADER ...] [--version V]

unify_views.py starts from a global; this starts from the type of a parameter or local. For every `var->a->b[2]`
(or `var.a` of a local PRIVATE value) the private layout (clayout.py) gives the byte offset and the owned struct the member
there. OWNED structs come from the headers FILE includes, from --owned headers, or from FILE itself.
--deref says what a `void *` member points to. --handle types a variable of FUNC that is passed as an integer or
`void *` and read through offset macros: `S16_AT(var, 0x18)` and `FIELD(s16, var, 0x18)` become members.
A type that differs from the member's is reported ("s16 over u16"): signedness can decide the bytes. Reads of a byte or
halfword get a cast to the view's type; everything else is written as the member. The private structs are dropped. Check OUT with tryfile.py; FILE is never changed.
"""
import argparse, pathlib, re, sys
sys.path.insert(0, str(pathlib.Path(__file__).parent))
from clayout import Layout
from unify_views import bodies, bracket, norm

VERSIONS = {'GFZE01': 'USA', 'GFZP01': 'PAL', 'GFZJ01': 'JPN'}
AT = {'F32': 'f32', 'U32': 'u32', 'S32': 's32', 'S16': 's16', 'U16': 'u16', 'S8': 's8', 'U8': 'u8'}
SIZE = {'f32': 4, 'u32': 4, 's32': 4, 's16': 2, 'u16': 2, 's8': 1, 'u8': 1, 'f64': 8, 'u64': 8, 's64': 8, 'Vec3': 12}


def one_version(t, version):
    """blank the lines of other versions (only `#if VERSION == X` chains matter for a layout)"""
    want = VERSIONS[version]; out = []; st = []
    for l in t.split('\n'):
        k = l.strip()
        m = re.match(r'#(?:el)?if VERSION (==|!=) VERSION_(\w+)', k)
        if k.startswith('#if'):
            on = ((m[2] == want) == (m[1] == '==')) if m else True
            st.append([on, on]); out.append(''); continue
        if st and k.startswith('#el'):
            on = not st[-1][1] and (((m[2] == want) == (m[1] == '==')) if m else True)
            st[-1] = [on, on or st[-1][1]]; out.append(''); continue
        if st and k.startswith('#endif'): st.pop(); out.append(''); continue
        out.append(l if all(x[0] for x in st) else '')
    return '\n'.join(out)


def base(t): return re.sub(r'\b(const|volatile|struct)\b', '', t).replace('*', '').strip()


def flat(L, t):
    """fields of t with the members of anonymous structs and unions brought up"""
    out = []

    def go(fs, at):
        for o, sz, ty, fn, d, sub in fs:
            if sub is not None and not fn: go(sub, at + o)
            else: out.append((at + o, sz, ty.strip(), fn, d, sub))
    go(L.layout(t)[2], 0)
    return out


def functions(t):
    """bodies(), and K&R definitions, whose declarations stand between the header and the brace"""
    out = bodies(t)
    for k in re.finditer(r'^[A-Za-z_][^\n;={}#]*\)\n(?:[^\n{}()]*;\n)*\{\n', t, re.M):
        if any(a <= k.start() < b for a, b in out): continue
        e = t.find('\n}', k.end())
        if e > 0: out.append((k.start(), e + 2))
    return sorted(out)


def signed(pre, a, b, t, j):
    """pre with a cast when a view reads a narrow member (type b) with the other sign (type a)"""
    write = re.match(r'\s*(?:[-+*/|&^]|<<|>>)?=(?!=)|\s*(?:\+\+|--)', t[j:])
    narrow = {a, b} in ({'s8', 'u8'}, {'s16', 'u16'})
    return f'({a}){pre}' if narrow and not write else pre


class Merger:
    def __init__(self, text, headers, views, deref, handles, version):
        self.s, self.M, self.deref, self.handles = text, views, deref, handles
        self.VL = Layout(headers + one_version(text, version)); self.OL = self.VL; self.rep = []
        self.VN = '|'.join(sorted(views, key=len, reverse=True)) or r'(?!)'

    def member(self, ct, off, size):
        """(path, type, dims) of the owned member at off; the path starts with & when only its address fits"""
        fs = [f for f in flat(self.OL, ct) if f[0] <= off < f[0] + f[1] and not f[3].startswith('pad')]
        if not fs: return None
        ex = [f for f in fs if f[0] == off and f[1] == size]
        o, sz, ty, p, d, _ = (ex or fs)[0]; off -= o
        if ex and not d: return p, ty, d
        if d:
            n = 1
            for x in d: n *= x
            el = sz // n
            if off == 0 and size >= sz: return p, ty, d
            if size == el and off % el == 0 and len(d) == 1: return p + f'[{off // el}]', ty, []
            if size == el and off % el == 0: return p + f'[{off // el // d[1]}][{off // el % d[1]}]', ty, []
            if base(ty) in self.OL.structs and '*' not in ty and len(d) == 1:
                r = self.member(base(ty), off % el, size)
                return r and (p + f'[{off // el}].' + r[0], r[1], r[2])
            return None
        if base(ty) in self.OL.structs and '*' not in ty:
            r = self.member(base(ty), off, size)
            return r and (p + '.' + r[0], r[1], r[2])
        return None

    def follow(self, ct, member):
        """what the owned member points to: (struct, cast needed)"""
        f = next((x for x in flat(self.OL, ct) if x[3] == member), None)
        k = f'{ct}.{member}'
        if k in self.deref: return self.deref[k], True
        return (base(f[2]), False) if f and '*' in f[2] else (None, False)

    def walk(self, t, i, pre, vt, ct, line):
        """t[i:] names a member of vt, reached as pre: (new text, end) or None"""
        m = re.compile(r'\s*(\w+)').match(t, i)
        f = next((x for x in flat(self.VL, vt) if x[3] == m[1]), None)
        if not f: self.rep.append(f'{line}: {vt}.{m[1]} unknown'); return None
        o, size, ty, _, d, _ = f; j = m.end(); d = list(d); off = o; var = ''
        while d and t[j:j + 1] == '[':
            x, j2 = bracket(t, j); step = size // d[0]
            if re.fullmatch(r'\s*(0x[0-9A-Fa-f]+|\d+)[uU]?\s*', x): off += int(x.strip().rstrip('uU'), 0) * step
            else: var += f'[{self.sub(x)}]'
            size = step; d.pop(0); j = j2
        if var:
            g = next((x for x in flat(self.OL, ct) if x[0] == o and x[4]), None)
            r = g and (g[3] + var, g[2], [])
        elif t[j:j + 1] == '.' and base(ty) in self.VL.structs:            # a nested struct of the view
            q = re.compile(r'\.(\w+)').match(t, j)
            g = next((x for x in flat(self.VL, base(ty)) if x[3] == q[1]), None)
            r = g and self.member(ct, off + g[0], g[1])
            if r: ty, d, j = g[2], g[4], q.end()
        else: r = self.member(ct, off, size)
        if not r: self.rep.append(f'{line}: {vt}.{m[1]} +0x{off:X}/{size} {ty}{d}: no member'); return None
        p, cty, cd = r; out = pre + p
        to, cast = self.follow(ct, p)
        k = re.compile(r'\s*->\s*').match(t, j)
        if '*' in ty and k and base(ty) in self.M and to == self.M[base(ty)]:
            return self.walk(t, k.end(), (f'(({to} *){out})' if cast else out) + '->', base(ty), to, line) 
        a, b = norm(ty), norm(re.sub(r'\bconst ', '', cty))
        if a != b or bool(d) != bool(cd): self.rep.append(f'{line}: {ty}{d or ""} over {cty}{cd or ""} {p}')
        return signed(out, a, b, t, j) if not d and not cd and t[i - len(pre) - 1:i - len(pre)] != '&' else out, j

    def offset(self, ct, pre, ty, off, line, m):
        r = self.member(ct, off, SIZE.get(ty, 4))
        if not r or r[2]: self.rep.append(f'{line}: +0x{off:X} {ty}: no member of {ct}'); return None
        if norm(r[1]) != norm(ty): self.rep.append(f'{line}: {ty} over {r[1]} {r[0]}')
        amp = m.string[m.start() - 1:m.start()] == '&'
        return pre + r[0] if amp else signed(pre + r[0], norm(ty), norm(r[1]), m.string, m.end())

    def function(self, a, b):
        t = self.s[a:b]; vs = {}; hs = {}
        name = re.search(r'(\w+)\s*\(', t)[1]
        for m in re.finditer(r'\b(?:struct )?(' + self.VN + r') ?\*\s?(\w+)((?:\s*,\s*\*\w+)*)', t):
            vs[m[2]] = m[1]
            for z in re.findall(r'\*(\w+)', m[3]): vs[z] = m[1]
        val = {m[2]: m[1] for m in re.finditer(r'\b(?:struct )?(' + self.VN + r') (\w+);', t)}      # a view as a local value
        for (fn, v), o in self.handles.items():
            if fn == name: hs[v] = o
        line = lambda i: self.s.count('\n', 0, a + i) + 1
        if hs:
            H = '|'.join(hs); num = r'(0x[0-9A-Fa-f]+|\d+)'
            at = lambda m, ty, v, o: self.offset(hs[v], v + '->', ty, int(o, 0), line(m.start()), m) or m[0]
            t = re.sub(r'\b(F32|U32|S32|S16|U16|S8|U8)_AT\(\s*(' + H + r')\s*,\s*' + num + r'\)', lambda m: at(m, AT[m[1]], m[2], m[3]), t)
            t = re.sub(r'\bFIELD\(\s*(\w+)\s*,\s*(' + H + r')\s*,\s*' + num + r'\)', lambda m: at(m, m[1], m[2], m[3]), t)

            def addr(m):
                off = int(m[2], 0)
                f = next((x for x in flat(self.OL, hs[m[1]]) if x[0] == off), None)
                return f'{"" if f[4] else "&"}{m[1]}->{f[3]}' if f else m[0]
            t = re.sub(r'\((?:void|Vec3|u8) \*\)\(\s*(' + H + r')\s*\+\s*' + num + r'\s*\)', addr, t)
        pats = [r'(?<![\w.>])(' + '|'.join(map(re.escape, vs)) + r')\s*->\s*'] if vs else []
        if val: pats.append(r'(?<![\w.>])(' + '|'.join(map(re.escape, val)) + r')\.')
        pats.append(r'\(\((?:struct )?(' + self.VN + r') \*\)')
        R = re.compile('|'.join('(?:' + p + ')' for p in pats)); at_line = [0]

        def sub(t, top=False):
            out = []; pos = i = 0
            while True:
                m = R.search(t, i)
                if not m: break
                if top: at_line[0] = line(m.start())
                e = m.end()
                if m[0].startswith('(('):
                    vt = m.groups()[-1]; n = 1
                    while n: n += {'(': 1, ')': -1}.get(t[e], 0); e += 1
                    k = re.compile(r'\s*->\s*').match(t, e)
                    if not k: i = m.end(); continue
                    pre = f'(({self.M[vt]} *){t[m.end():e - 1]})->'; e = k.end()
                elif m[0].endswith('.'): v = m[0][:-1]; vt = val[v]; pre = m[0]
                else: v = m[1]; vt = vs[v]; pre = v + '->'
                q = self.walk(t, e, pre, vt, self.M[vt], at_line[0])
                if not q: i = m.end(); continue
                out += [t[pos:m.start()], q[0]]; pos = i = q[1]
            return ''.join(out) + t[pos:]
        self.sub = sub; t = sub(t, True)
        for v, o in hs.items(): t = re.sub(r'\b(?:[us]32 |uintptr_t |void ?\* ?)' + v + r'\b(?=\s*[,;)])', f'{o} *{v}', t, count=1)
        for v, o in [*hs.items(), *((v, self.M[x]) for v, x in vs.items())]:   # casts to what the variable now is
            alias = '|'.join([x for x in self.M if self.M[x] == o] + [o])
            t = re.sub(r'\((?:struct )?(?:' + alias + r') \*\)\s*(?:\(' + v + r'\)|' + v + r'\b(?!\s*(?:\)\s*->|\+|->|\[)))', v, t)
        return t

    def run(self):
        s = self.s; res = []; pos = 0
        for a, b in functions(s): res += [s[pos:a], self.function(a, b)]; pos = b
        t = ''.join(res) + s[pos:]
        for (fn, v), o in self.handles.items():                             # prototypes
            t = re.sub(r'^((?:extern )?\w+ \**' + fn + r'\([^;{]*?)(?:[us]32 |uintptr_t |void ?\* ?)' + v + r'\b(?=[^{]*?\);)', rf'\1{o} *{v}', t, flags=re.M)
        for n in self.M:                                                    # the views themselves
            t = re.sub(r'^typedef struct ' + n + ' ' + n + r';\n', '', t, flags=re.M)
            B = r'\{(?:[^{}]|\{(?:[^{}]|\{[^{}]*\})*\})*\}'
            t = re.sub(r'(?:^/\*[^\n]*\*/\n)?^[ \t]*typedef struct ?\w* ' + B + ' ?' + n + r';\n+', '', t, flags=re.M)
            t = re.sub(r'(?:^/\*[^\n]*\*/\n)?^[ \t]*struct ' + n + ' ' + B + r';\n+', '', t, flags=re.M)
        for n, o in self.M.items(): t = re.sub(r'\b(?:struct )?' + n + r'\b', o, t)
        return t


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('file'); ap.add_argument('out')
    for o in ('view', 'deref', 'handle', 'owned'): ap.add_argument('--' + o, nargs='+', default=[])
    ap.add_argument('--version', default='GFZE01', choices=VERSIONS)
    a = ap.parse_args(); pair = lambda l: dict(x.split('=') for x in l)
    s = pathlib.Path(a.file).read_text()
    inc = [pathlib.Path('include', h) for h in re.findall(r'^#include "([^"]+)"', s, re.M)] + [pathlib.Path(h) for h in a.owned]
    hdr = ''.join(one_version(p.read_text(errors='replace'), a.version) + '\n' for p in inc if p.exists())
    g = Merger(s, hdr, pair(a.view), pair(a.deref), {tuple(k.split('.')): v for k, v in pair(a.handle).items()}, a.version)
    t = g.run(); pathlib.Path(a.out).write_text(t)
    print(f'{len(g.rep)} notes, {s.count(chr(10))} -> {t.count(chr(10))} lines'); print('\n'.join(g.rep))


if __name__ == '__main__':
    main()
