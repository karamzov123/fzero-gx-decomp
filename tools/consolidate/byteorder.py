"""List the places where the source depends on the GameCube's byte order (requirement R5).

  uv run --no-project --with libclang python tools/consolidate/byteorder.py [--list] [--all] [--version GFZE01] [FILE ...]

Nothing else reports these: the retail build is big-endian, and a host compile accepts them. Every file is parsed with
libclang and five shapes are reported, each by the declared types and not by spelling:

  narrow   a scalar read or written through a pointer to a narrower scalar: `*(u8 *)&word` is the HIGH byte of the word
           here and the low byte on a little-endian machine
  wide     a scalar, or an array of scalars, accessed through a pointer to a wider scalar: `*(u32 *)&bytes[4]`
  union    a member access to a union whose scalar members have different widths (`union { f64 d; u32 w[2]; }`)
  blob     an initialized table whose address is turned into a pointer to scalars (or a struct of scalars) of another
           width: `u8 t[] = {0x3F, 0x80, 0, 0}` read as f32. The initializer has the GameCube's byte order in it
  bits     a member access to a bit-field of a union, or of a struct that is a member of one (allocation order)

Same-width views (`*(u32 *)&f`) are independent of byte order and are not counted. Accesses whose base is a plain
`void *` or an integer have no declared type to compare with, so they are not seen: a zero here is not a proof.
A load inside BE16()/BE32() (include/byte_order.h) is converted, so it is not listed.
SDK, runtime and debugger files are left out unless --all is given; a port replaces them.
"""
import sys, collections, multiprocessing, os, subprocess
import clang.cindex as ci
K = ci.CursorKind; T = ci.TypeKind
VER = {'GFZE01': 0, 'GFZP01': 1, 'GFZJ01': 2}
SCALAR = {T.BOOL, T.CHAR_U, T.CHAR_S, T.UCHAR, T.SCHAR, T.USHORT, T.SHORT, T.INT, T.UINT, T.LONG, T.ULONG, T.LONGLONG,
          T.ULONGLONG, T.FLOAT, T.DOUBLE, T.ENUM, T.POINTER}
WRAP = {K.PAREN_EXPR, K.UNEXPOSED_EXPR}


def canon(t): return t.get_canonical()


def scalar(t):
    """The scalar type at the bottom of arrays, or None."""
    t = canon(t)
    while t.kind in (T.CONSTANTARRAY, T.INCOMPLETEARRAY): t = canon(t.element_type)
    return t if t.kind in SCALAR else None


def strip(c):
    while c.kind in WRAP:
        ch = list(c.get_children())
        if len(ch) != 1: break
        c = ch[0]
    return c


def pointee(c):
    """Declared scalar type that the pointer expression `c` addresses, looking through casts."""
    c = strip(c)
    while c.kind == K.CSTYLE_CAST_EXPR:
        ch = [x for x in c.get_children() if x.kind.is_expression()]
        if not ch: return None
        inner = strip(ch[-1])
        if canon(inner.type).kind not in (T.POINTER, T.CONSTANTARRAY, T.INCOMPLETEARRAY): return None
        c = inner
    if c.kind == K.BINARY_OPERATOR:  # pointer +- integer
        for x in c.get_children():
            if canon(x.type).kind in (T.POINTER, T.CONSTANTARRAY, T.INCOMPLETEARRAY): return pointee(x)
        return None
    t = canon(c.type)
    if t.kind == T.POINTER: return scalar(t.get_pointee())
    if t.kind in (T.CONSTANTARRAY, T.INCOMPLETEARRAY): return scalar(t)
    return None


def leaves(t, seen=()):
    """Widths of the scalars in a type, with whether a bit-field is among them."""
    t = canon(t); s = scalar(t)
    if s: return {s.get_size()}, False
    while t.kind in (T.CONSTANTARRAY, T.INCOMPLETEARRAY): t = canon(t.element_type)
    w = set(); b = False
    if t.kind == T.RECORD and t.spelling not in seen:
        for f in t.get_fields():
            if f.is_bitfield(): b = True
            x, y = leaves(f.type, seen + (t.spelling,)); w |= x; b |= y
    return w, b


def mixed_union(t, memo={}):
    t = canon(t); k = t.spelling
    if k not in memo:
        d = t.get_declaration(); r = None
        if d.kind == K.UNION_DECL:
            fs = list(t.get_fields()); ws = [leaves(f.type) for f in fs]
            if any(b for _, b in ws): r = 'bits'
            elif len(fs) > 1 and len(set().union(*[w for w, _ in ws])) > 1: r = 'union'
        memo[k] = r
    return memo[k]


def scan(a):
    path, ver = a; out = []
    args = ['-std=c11', f'-DBUILD_VERSION={VER[ver]}', f'-DVERSION_{ver}', '-Iinclude', f'-Ibuild/{ver}/include',
            '-m32', '-Wno-everything']  # -m32: pointers are 4 bytes wide, as in retail
    tu = ci.Index.create().parse(path, args=args)
    text = open(path, encoding='utf-8', errors='replace').read().split('\n')
    mixed = {}

    inits = set(); uses = []

    def table_use(c):
        """`c` converts the address of a named array to a pointer with other scalar widths under it."""
        if canon(c.type).kind != T.POINTER: return
        ch = [x for x in c.get_children() if x.kind.is_expression()]
        if len(ch) != 1: return
        s = strip(ch[0])
        while s.kind == K.UNARY_OPERATOR or s.kind == K.ARRAY_SUBSCRIPT_EXPR or s.kind == K.BINARY_OPERATOR:
            sub = [x for x in s.get_children() if x.kind.is_expression()]
            if not sub: return
            s = strip(sub[0])
        r = s.referenced if s.kind == K.DECL_REF_EXPR else None
        if r is None or r.kind != K.VAR_DECL or canon(r.type).kind not in (T.CONSTANTARRAY, T.INCOMPLETEARRAY): return
        d = scalar(r.type); w, _ = leaves(canon(c.type).get_pointee())
        if d and d.kind != T.POINTER and w and w != {1} and w != {d.get_size()}:
            l = c.location.line
            uses.append((r.spelling, (path, l, 'blob', f'{r.spelling}: {d.spelling} as {canon(c.type).get_pointee().spelling}',
                                      text[l - 1].strip()[:110])))

    def note(kind, c, what):
        l = c.location.line; out.append((path, l, kind, what, text[l - 1].strip()[:110]))

    def walk(c, fn):
        if c.kind == K.FUNCTION_DECL: fn = c.spelling
        if c.kind == K.CALL_EXPR and c.spelling.startswith('__builtin_bswap'): return  # BE16()/BE32() of byte_order.h
        base = None
        if c.kind == K.UNARY_OPERATOR:
            ch = list(c.get_children())
            if ch and canon(ch[0].type).kind == T.POINTER and canon(ch[0].type).get_pointee().get_canonical() == canon(c.type) \
                    and canon(c.type).kind in SCALAR: base = ch[0]
        elif c.kind == K.ARRAY_SUBSCRIPT_EXPR:
            ch = list(c.get_children())
            if ch: base = ch[0]
        if base is not None and strip(base).kind in (K.CSTYLE_CAST_EXPR, K.BINARY_OPERATOR):
            a, d = scalar(c.type), pointee(base)
            if a and d and a.get_size() > 0 and d.get_size() > 0 and a.get_size() != d.get_size():
                note('narrow' if a.get_size() < d.get_size() else 'wide', c, f'{d.spelling} as {a.spelling}')
        if c.kind in (K.CSTYLE_CAST_EXPR, K.UNEXPOSED_EXPR): table_use(c)
        if c.kind == K.VAR_DECL and any(x.kind == K.INIT_LIST_EXPR for x in c.get_children()): inits.add(c.spelling)
        if c.kind == K.MEMBER_REF_EXPR:
            ch = list(c.get_children())
            if ch:
                t = canon(ch[0].type)
                if t.kind == T.POINTER: t = canon(t.get_pointee())
                m = mixed_union(t)
                if m: note(m, c, f'{t.spelling.split("(")[0]}.{c.spelling}')
        for x in c.get_children(): walk(x, fn)
    for c in tu.cursor.get_children():
        if c.location.file and c.location.file.name == path: walk(c, None)
    return sorted(set(out)), inits, uses


SKIP = ('src/dol/os/', 'src/dol/gx/', 'src/dol/trk/', 'src/dol/runtime/', 'src/dol/msl/', 'src/dol/card/', 'src/dol/dvd/')


def main():
    import argparse
    p = argparse.ArgumentParser(); p.add_argument('files', nargs='*'); p.add_argument('--list', action='store_true')
    p.add_argument('--all', action='store_true'); p.add_argument('--version', default='GFZE01', choices=VER)
    a = p.parse_args()
    fs = a.files or subprocess.run(['git', 'ls-files', 'src/*.c'], capture_output=True, text=True, check=True).stdout.split()
    if not a.files and not a.all: fs = [f for f in fs if not f.startswith(SKIP)]
    with multiprocessing.Pool(min(16, os.cpu_count())) as pool: got = pool.map(scan, [(f, a.version) for f in fs], 4)
    rows = sum((g[0] for g in got), []); inits = set().union(*(g[1] for g in got))
    rows = sorted(set(rows) | {row for g in got for name, row in g[2] if name in inits})
    if a.list or a.files:
        for f, l, k, w, t in rows: print(f'{f}:{l}: {k}: {w}: {t}')
    n = collections.Counter(r[2] for r in rows)
    print(f'{len(fs)} files: ' + ', '.join(f'{k} {n[k]}' for k in ('narrow', 'wide', 'blob', 'union', 'bits')))
    if not a.list and not a.files:
        for (f, k), c in collections.Counter((r[0], r[2]) for r in rows).most_common(45): print(f'{c:5} {k:7} {f}')


if __name__ == '__main__': main()
