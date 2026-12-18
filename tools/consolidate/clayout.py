"""Byte layout of the struct typedefs a C file defines, computed the way MWCC lays them out for PowerPC
(natural alignment, struct alignment = largest member alignment, size rounded up to it).

  clayout.py FILE [NAME...] [--min-size N] [--json]

Prints every typedef'd / tagged struct (or the NAMEs) with each member's offset, size and type. Types the file
does not define come from KNOWN (SDK vectors, matrices); anything else unknown is reported and the struct is
skipped. Used to merge private views of one object into a shared header (R5); check the result with an MWCC
size assertion, which is what decides.
"""
import ast, operator, re, sys, json, pathlib

_OPS = {ast.Add: operator.add, ast.Sub: operator.sub, ast.Mult: operator.mul, ast.FloorDiv: operator.floordiv,
        ast.Div: operator.floordiv, ast.LShift: operator.lshift, ast.RShift: operator.rshift}


def intexpr(s):
    """Value of an integer constant expression (an array dimension); anything but integer literals and
    + - * / << >> and unary minus raises ValueError. Never eval file text."""
    s = re.sub(r'(?<=[0-9A-Fa-fxX])[uUlL]+\b', '', s.strip())

    def ev(n):
        if isinstance(n, ast.Constant) and type(n.value) is int: return n.value
        if isinstance(n, ast.BinOp) and type(n.op) in _OPS: return _OPS[type(n.op)](ev(n.left), ev(n.right))
        if isinstance(n, ast.UnaryOp) and isinstance(n.op, ast.USub): return -ev(n.operand)
        raise ValueError(f'not an integer constant: {s}')
    return ev(ast.parse(s, mode='eval').body)

KNOWN = {  # name: (size, align)
    'u8': (1, 1), 's8': (1, 1), 'char': (1, 1), 'unsigned char': (1, 1), 'signed char': (1, 1), 'BOOL': (4, 4),
    'u16': (2, 2), 's16': (2, 2), 'short': (2, 2), 'unsigned short': (2, 2),
    'u32': (4, 4), 's32': (4, 4), 'int': (4, 4), 'unsigned int': (4, 4), 'long': (4, 4), 'unsigned long': (4, 4),
    'unsigned': (4, 4), 'f32': (4, 4), 'float': (4, 4), 'f64': (8, 8), 'double': (8, 8), 'u64': (8, 8), 's64': (8, 8),
    'vu8': (1, 1), 'vu16': (2, 2), 'vu32': (4, 4), 'vs32': (4, 4), 'vf32': (4, 4),
    'Vec': (12, 4), 'Vec3': (12, 4), 'VecF': (12, 4), 'S16Vec': (6, 2), 'S16Vec3': (6, 2), 'Quaternion': (16, 4),
    'Quat': (16, 4), 'Mtx': (48, 4), 'Mtx34': (48, 4), 'Mtx44': (64, 4), 'GXColor': (4, 1), 'Vec2': (8, 4),
}


def strip_comments(t):
    t = re.sub(r'/\*.*?\*/', lambda m: ' ' * len(m.group(0)), t, flags=re.S)
    return re.sub(r'//[^\n]*', '', t)


def find_structs(t):
    """name -> member text, for `typedef struct [tag] { ... } Name;` and `struct tag { ... };`."""
    out = {}
    for m in re.finditer(r'\b(typedef\s+)?(struct|union)\s*(\w*)\s*\{', t):
        i = m.end(); depth = 1
        while depth and i < len(t):
            depth += {'{': 1, '}': -1}.get(t[i], 0); i += 1
        body = t[m.end():i - 1]
        tail = re.match(r'\s*(\w+)?\s*;', t[i:])
        kind = m.group(2)
        names = []
        if m.group(3): names.append(m.group(3))
        if m.group(1) and tail and tail.group(1): names.append(tail.group(1))
        for n in names:
            out.setdefault(n, (kind, body))
    return out


def members(body):
    """Yield (type, name, dims, nested-body-or-None) for each declaration in a struct body (one level)."""
    i, n = 0, len(body)
    while i < n:
        m = re.compile(r'\s*(struct|union)\s*(\w*)\s*\{').match(body, i)
        if m:
            j = m.end(); depth = 1
            while depth: depth += {'{': 1, '}': -1}.get(body[j], 0); j += 1
            k = body.index(';', j)
            decl = body[j:k].strip()
            yield (m.group(1), decl, body[m.end():j - 1])
            i = k + 1; continue
        k = body.find(';', i)
        if k < 0: break
        decl = body[i:k].strip(); i = k + 1
        if decl: yield ('plain', decl, None)


def parse_decl(decl):
    decl = re.sub(r'\b(const|volatile)\b', '', decl).strip()
    out = []
    fp = re.match(r'([^()]*)\(\s*\*+\s*(\w+)\s*\)\s*\(.*\)$', decl, re.S)      # RET (*name)(T, T): one pointer
    if fp: return [(fp.group(1).strip() or 'int', fp.group(2), 1, [])]
    m = re.match(r'((?:struct\s+|union\s+|enum\s+)?(?:unsigned\s+|signed\s+)?\w+)\s*(.*)$', decl, re.S)
    if not m: return None
    base, rest = m.group(1).strip(), m.group(2)
    for part in rest.split(','):
        part = part.strip()
        fp = re.match(r'\(\s*\*+\s*(\w+)\s*\)', part)
        if fp:
            out.append((base, fp.group(1), 1, [])); continue
        mm = re.match(r'(\**)\s*(\w+)\s*((?:\[[^\]]*\]\s*)*)(?::\s*\d+)?$', part)
        if not mm: return None
        dims = [intexpr(d) for d in re.findall(r'\[([^\]]*)\]', mm.group(3))]
        out.append((base, mm.group(2), len(mm.group(1)), dims))
    return out


class Layout:
    def __init__(self, text):
        self.t = strip_comments(text)
        self.structs = find_structs(self.t)
        self.aliases = {}
        for m in re.finditer(r'\btypedef\s+((?:struct\s+|union\s+)?\w+(?:\s+\w+)?)\s*(\**)\s*(\w+)\s*((?:\[[^\]]*\])*)\s*;', self.t):
            self.aliases[m.group(3)] = (m.group(1).strip(), len(m.group(2)), m.group(4))
        self.cache = {}

    def size_of(self, ty):
        ty = re.sub(r'\b(const|volatile)\b', '', ty).strip()
        ty = re.sub(r'^(struct|union|enum)\s+', '', ty)
        if ty in KNOWN: return KNOWN[ty]
        if ty in self.structs: return self.layout(ty)[:2]
        if ty in self.aliases:
            base, ptr, dims = self.aliases[ty]
            if ptr: return (4, 4)
            s, a = self.size_of(base)
            for d in re.findall(r'\[([^\]]*)\]', dims): s *= intexpr(d)
            return (s, a)
        if re.search(r'\benum\b', ty) or ty.endswith('Enum'): return (4, 4)
        raise KeyError(ty)

    def layout(self, name, body=None, kind=None):
        key = name
        if body is None and key in self.cache: return self.cache[key]
        if body is None: kind, body = self.structs[name]
        off, align, fields = 0, 1, []
        for mk, decl, nested in members(body):
            if nested is not None:
                s, a, sub = self.layout('<anon>', nested, mk)
                for d in parse_decl('X ' + decl) or [('X', '', 0, [])]:
                    _, fname, _, dims = d
                    cnt = 1
                    for x in dims: cnt *= x
                    o = 0 if kind == 'union' else (off + a - 1) // a * a
                    fields.append((o, s * cnt, f'{mk} {{...}}', fname, dims, sub))
                    if kind != 'union': off = o + s * cnt
                    else: off = max(off, s * cnt)
                    align = max(align, a)
                continue
            ds = parse_decl(decl)
            if ds is None: raise KeyError('unparsed: ' + decl)
            for base, fname, ptr, dims in ds:
                s, a = (4, 4) if ptr else self.size_of(base)
                cnt = 1
                for x in dims: cnt *= x
                o = 0 if kind == 'union' else (off + a - 1) // a * a
                fields.append((o, s * cnt, base + ' ' + '*' * ptr, fname, dims, None))
                if kind == 'union': off = max(off, s * cnt)
                else: off = o + s * cnt
                align = max(align, a)
        size = (off + align - 1) // align * align
        res = (size, align, fields)
        if name != '<anon>': self.cache[key] = res
        return res


def main(argv):
    path = argv[0]
    names = [a for a in argv[1:] if not a.startswith('--') and not re.match(r'(0x)?[0-9A-Fa-f]+$', a)]
    minsize = int(argv[argv.index('--min-size') + 1], 0) if '--min-size' in argv else 0
    L = Layout(pathlib.Path(path).read_text(errors='replace'))
    out = {}
    for n in names or sorted(L.structs):
        try: size, align, fields = L.layout(n)
        except (KeyError, ValueError, SyntaxError, NameError) as e:
            if names: print(f'{n}: unknown {e}')
            continue
        if size < minsize: continue
        out[n] = {'size': size, 'fields': [[o, s, t, f, d] for o, s, t, f, d, _ in fields]}
        if '--json' not in argv:
            print(f'{n}: size 0x{size:X} align {align}')
            if names:
                for o, s, t, f, d, _ in fields: print(f'   +0x{o:03X} {s:5d}  {t} {f}{"".join(f"[{x}]" for x in d)}')
    if '--json' in argv: print(json.dumps(out, indent=1))


if __name__ == '__main__':
    main(sys.argv[1:])
