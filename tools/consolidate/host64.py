"""Find and widen 32-bit integers that hold pointers, over the whole program.

  uv run --no-project --with libclang python tools/consolidate/host64.py [--apply] [--list] [--why] [--version GFZE01]
  python3 tools/consolidate/host64.py --census [--version GFZE01]

CodeWarrior's u32/s32 are the same types as uintptr_t/intptr_t, so widening a declaration cannot change retail
code, while a 64-bit host stops losing the high half of the address. Every source file is parsed with libclang;
values are followed from pointer-to-integer casts through assignments, arguments, returns, + and - to the
variables, parameters and function results ("carriers") that receive them. A function or global that is defined with a
pointer but declared with an integer in another file is a carrier in that file.

--apply retypes every declaration of a carrier in every file at once, turns the casts that feed it into uintptr_t
casts, and drops an integer cast made only to be cast back to a pointer (this last edit can move retail code: build).
Never hidden: a cast whose value still ends in a 32-bit struct field, an address-taken variable or an unknown callee
is left as it is, so GCC keeps reporting it. --list prints those destinations, ranked; --why prints how each
widened carrier is reached from an address. Run it once per region version: some declarations are region-only.
--census counts what is left with the host compilers: GCC's truncating casts and clang's implicit 64-to-32-bit
narrowing. Watch both: an edit that lowers the first by raising the second only moved the loss.
"""
import sys, re, collections, pathlib, multiprocessing, ctypes
import clang.cindex as ci
K = ci.CursorKind; T = ci.TypeKind
I32 = {T.INT, T.UINT}
SP = {'u32': 'uintptr_t', 's32': 'intptr_t', 'unsigned long': 'uintptr_t', 'long': 'intptr_t'}
VER = {'GFZE01': 0, 'GFZP01': 1, 'GFZJ01': 2}


def is_i32(t): return t.get_canonical().kind in I32
def is_ptr(t): return t.get_canonical().kind in (T.POINTER, T.CONSTANTARRAY, T.INCOMPLETEARRAY, T.FUNCTIONPROTO,
                                                 T.FUNCTIONNOPROTO)


def sploc(loc):
    f, l, c, o = ci.c_object_p(), ctypes.c_uint(), ctypes.c_uint(), ctypes.c_uint()
    ci.conf.lib.clang_getSpellingLocation(loc, ctypes.byref(f), ctypes.byref(l), ctypes.byref(c), ctypes.byref(o))
    return (ci.File(f).name, o.value) if f else (None, 0)


ci.conf.lib.clang_getSpellingLocation.argtypes = [ci.SourceLocation, ctypes.POINTER(ci.c_object_p)] + \
    [ctypes.POINTER(ctypes.c_uint)] * 3


class TU:
    def __init__(s, path, ver):
        s.path = path; s.edges = []; s.casts = []; s.decls = []; s.taken = set(); s.masks = []; s.text = {}; s.site = {}; s.marked = set(); s.defs = set()
        args = ['-std=c11', f'-DBUILD_VERSION={VER[ver]}', f'-DVERSION_{ver}', '-Iinclude', f'-Ibuild/{ver}/include',
                '-Wno-everything']
        tu = ci.Index.create().parse(path, args=args)
        s.fn = None
        for c in tu.cursor.get_children(): s.walk(c, None)

    def src(s, f):
        if f not in s.text: s.text[f] = pathlib.Path(f).read_bytes()
        return s.text[f]

    def key(s, c):
        """Carrier id of a declaration cursor: externals by name, everything else by place."""
        if c.kind == K.PARM_DECL:
            fn = c.semantic_parent
            if fn is not None and fn.kind == K.FUNCTION_DECL:
                for i, a in enumerate(fn.get_arguments()):
                    if a == c: return ('P', s.fkey(fn), i)
            return None
        if c.kind == K.VAR_DECL:
            if c.linkage == ci.LinkageKind.EXTERNAL: return ('G', c.spelling)
            f, o = sploc(c.location); return ('L', f, o, c.spelling)
        if c.kind == K.FIELD_DECL:
            f, o = sploc(c.location); return ('F', f, o, c.semantic_parent.spelling + '.' + c.spelling)
        if c.kind == K.FUNCTION_DECL: return ('R', s.fkey(c))
        return None

    def fkey(s, fn):
        return fn.spelling if fn.linkage == ci.LinkageKind.EXTERNAL else s.path + ':' + fn.spelling

    def strip(s, e):
        while e.kind in (K.UNEXPOSED_EXPR, K.PAREN_EXPR):
            ch = list(e.get_children())
            if len(ch) != 1: break
            e = ch[0]
        return e

    def sub(s, e): return [c for c in e.get_children() if c.kind.is_expression()]

    def leaves(s, e):
        """Additive 32-bit leaves of an integer expression: carrier keys, 'PTR' for a cast address, None for others."""
        e = s.strip(e)
        if e.kind in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR):
            r = e.referenced
            return [s.key(r) if r is not None and is_i32(e.type) else None]
        if e.kind == K.CALL_EXPR:
            r = e.referenced
            return [s.key(r) if r is not None and r.kind == K.FUNCTION_DECL and is_i32(e.type) else None]
        if e.kind == K.ARRAY_SUBSCRIPT_EXPR:
            b = s.strip(s.sub(e)[0]); r = b.referenced if b.kind in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR) else None
            return [s.key(r) if r is not None and is_i32(e.type) else None]
        if e.kind == K.CSTYLE_CAST_EXPR:
            c = s.sub(e)
            if not c or not is_i32(e.type) and e.type.get_canonical().kind not in (T.ULONG, T.LONG): return []
            x = s.strip(c[-1])
            if not is_ptr(x.type): return s.leaves(x)
            y = s.sub(x) if x.kind == K.CSTYLE_CAST_EXPR else []
            while y and s.strip(y[-1]).kind == K.CSTYLE_CAST_EXPR and is_ptr(s.strip(y[-1]).type): y = s.sub(s.strip(y[-1]))
            return s.leaves(y[-1]) if y and is_i32(s.strip(y[-1]).type) else ['PTR']
        if e.kind == K.BINARY_OPERATOR:
            op, (a, b) = s.op(e), s.sub(e)
            if op == '-':
                x, y = tuple(s.leaves(a)), tuple(s.leaves(b))
                return list(x) if not any(y) else [('SUB', x, y)]
            if op == '+': return s.leaves(a) + s.leaves(b)
            if op == '&':
                m = s.strip(b)
                return [] if m.kind == K.INTEGER_LITERAL and s.lit(m) < 0x10000000 else s.leaves(a)
            if op == '=': return s.leaves(a)
            if op == ',': return s.leaves(b)
            return []
        if e.kind == K.CONDITIONAL_OPERATOR:
            c = s.sub(e); return s.leaves(c[1]) + s.leaves(c[2])
        return []

    def lit(s, m):
        f, o = sploc(m.extent.start); x = re.match(rb'0[xX][0-9a-fA-F]+|\d+', s.src(f)[o:o + 20]) if f else None
        return int(x[0], 0) if x and not re.fullmatch(rb'0\d+', x[0]) else 0

    def op(s, e):
        try: return e.binary_operator.name and OPS.get(e.binary_operator.name, '')
        except Exception: return ''

    def flow(s, e, dst):
        lv = tuple(s.leaves(e))
        if not any(lv):                             # a plain number, unless it is a literal 0 or -1
            x = s.strip(e); f, o = sploc(x.extent.start)
            if not (f and re.match(rb'(0(x0+)?|-1|NULL)\W', s.src(f)[o:o + 12])): lv = ('NUM',)
        s.edges.append((lv, dst))
        if 'PTR' in lv: s.site.setdefault(dst, '%s:%d' % (e.location.file, e.location.line))

    def lhs(s, e):
        e = s.strip(e)
        if e.kind in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR): return s.key(e.referenced) if e.referenced else None
        if e.kind == K.ARRAY_SUBSCRIPT_EXPR: return s.lhs(s.sub(e)[0])
        return None

    def decl(s, c, k):
        """Record where the 32-bit type word of a declaration is written."""
        f, o = sploc(c.extent.start); nf, no = sploc(c.location)
        if f != nf or f is None or not (f.startswith('src/') or f.startswith('include/')): return
        s.decls.append((k, f, o, no))

    def walk(s, c, ctx):
        k = c.kind
        if k == K.FUNCTION_DECL:
            if is_i32(c.result_type): s.decl(c, ('R', s.fkey(c)))
            for i, a in enumerate(c.get_arguments()):
                if is_i32(a.type): s.decl(a, ('P', s.fkey(c), i))
            if c.is_definition():
                if is_ptr(c.result_type): s.defs.add(('R', s.fkey(c)))
                s.defs |= {('P', s.fkey(c), i) for i, a in enumerate(c.get_arguments()) if is_ptr(a.type)}
            old, s.fn = s.fn, c
            for x in c.get_children():
                if x.kind == K.COMPOUND_STMT: s.walk(x, None)
            s.fn = old; return
        if k in (K.VAR_DECL, K.FIELD_DECL):
            t = c.type
            while t.kind in (T.CONSTANTARRAY, T.INCOMPLETEARRAY): t = t.element_type
            key = s.key(c)
            if is_i32(t) and key: s.decl(c, key)
            if key and key[0] == 'G' and is_ptr(c.type) and c.type.kind == T.POINTER and c.is_definition(): s.defs.add(key)
            ex = [x for x in c.get_children() if x.kind.is_expression()]
            if k == K.VAR_DECL and ex:
                if is_i32(c.type): s.flow(ex[-1], key); s.walk(ex[-1], key); return
            for x in c.get_children(): s.walk(x, key if is_i32(t) and k == K.VAR_DECL else None)
            return
        if k in (K.UNEXPOSED_EXPR, K.PAREN_EXPR):
            for x in c.get_children(): s.walk(x, ctx)
            return
        if k == K.RETURN_STMT:
            key = ('R', s.fkey(s.fn)) if s.fn is not None and is_i32(s.fn.result_type) else None
            for x in s.sub(c): (key and s.flow(x, key)); s.walk(x, key)
            return
        if k == K.CALL_EXPR:
            r = c.referenced; args = list(c.get_arguments())
            ps = list(r.get_arguments()) if r is not None and r.kind == K.FUNCTION_DECL else []
            for x in s.sub(c)[:1]:
                if s.strip(x).kind != K.DECL_REF_EXPR: s.walk(x, None)
            for i, a in enumerate(args):
                key = ('P', s.fkey(r), i) if i < len(ps) and is_i32(ps[i].type) else 'SINK'
                if i < len(ps) and is_ptr(ps[i].type): key = None
                if key and key != 'SINK': s.flow(a, key)
                s.walk(a, key)
            return
        if k in (K.BINARY_OPERATOR, K.COMPOUND_ASSIGNMENT_OPERATOR):
            op = s.op(c); a, b = s.sub(c)
            if op == '=':
                key = s.lhs(a) if is_i32(a.type) else None
                s.walk(a, None)
                if is_i32(a.type):
                    if key: s.flow(b, key)
                    s.walk(b, key or 'SINK')
                else: s.walk(b, None if is_ptr(a.type) else 'SINK')
                return
            if op == '-' and any(l for l in s.leaves(a)) and any(l for l in s.leaves(b)):
                s.walk(a, ('DIFF', ctx)); s.walk(b, ('DIFF', ctx)); return
            if op in ('&', '&='):
                m = s.strip(b)
                if m.kind == K.INTEGER_LITERAL or m.kind == K.UNARY_OPERATOR:
                    f, o = sploc(m.extent.start); s.masks.append((tuple(s.leaves(a)), f, o))
                s.walk(a, ctx); s.walk(b, None); return
            if op in ('+', '-', ','): s.walk(a, ctx if op != ',' else None); s.walk(b, ctx); return
            if op in CMP:                           # `(u32)p == 0xFFFFFFFF` accepts both widths of the marker
                big = any(s.strip(x).kind == K.INTEGER_LITERAL and s.lit(s.strip(x)) >= 0xFFFF for x in (a, b))
                for x in (a, b):
                    if big: s.marked |= {l for l in s.leaves(x) if l and l != 'PTR' and l[0] != 'SUB'}
                    s.walk(x, 'MARKER' if big else None)
                return
            for x in (a, b): s.walk(x, 'SINK')
            return
        if k == K.CONDITIONAL_OPERATOR:
            a, b, d = s.sub(c); s.walk(a, None); s.walk(b, ctx); s.walk(d, ctx); return
        if k == K.UNARY_OPERATOR:
            f, o = sploc(c.extent.start); ch = s.sub(c)
            if f and s.src(f)[o:o + 1] == b'&' and ch:
                key = s.lhs(ch[0]) if is_i32(ch[0].type) else None
                if key: s.taken.add(key)
            for x in ch: s.walk(x, None)
            return
        if k in (K.DECL_REF_EXPR, K.MEMBER_REF_EXPR) and c.referenced is not None:
            r = c.referenced                        # a function or a whole array used as a value keeps its type
            if r.kind == K.FUNCTION_DECL:
                s.taken.add(('R', s.fkey(r)))
                s.taken |= {('P', s.fkey(r), i) for i, _ in enumerate(r.get_arguments())}
            elif r.type.kind in (T.CONSTANTARRAY, T.INCOMPLETEARRAY) and s.key(r): s.taken.add(s.key(r))
        if k == K.ARRAY_SUBSCRIPT_EXPR:
            a, b = s.sub(c)
            if s.strip(a).kind != K.DECL_REF_EXPR: s.walk(a, None)
            s.walk(b, 'SINK'); return
        if k == K.CSTYLE_CAST_EXPR:
            ch = s.sub(c)
            if ch:
                x = ch[-1]; inner = s.strip(x); f, o = sploc(c.extent.start)
                if is_i32(c.type):
                    lv = ('PTR',) if is_ptr(inner.type) else tuple(s.leaves(x))
                    if inner.type.get_canonical().kind not in (T.FLOAT, T.DOUBLE):
                        s.casts.append((f, o, lv, ctx))
                    if inner.kind != K.DECL_REF_EXPR: s.walk(x, None if is_ptr(inner.type) else ctx)
                    return
                if is_ptr(c.type) and is_i32(inner.type):
                    s.edges.append((tuple(s.leaves(x)), 'DEMAND'))
                    s.walk(x, 'BACK' if inner.kind == K.CSTYLE_CAST_EXPR else None); return
                if inner.kind == K.DECL_REF_EXPR and inner.referenced is not None \
                        and inner.referenced.kind == K.FUNCTION_DECL: return  # an explicit cast needs no type match
            for x in ch: s.walk(x, 'SINK' if not is_ptr(c.type) else None)
            return
        for x in c.get_children(): s.walk(x, None if k.is_statement() or k.is_declaration() else ctx and 'SINK')


OPS = {'Assign': '=', 'Add': '+', 'Sub': '-', 'And': '&', 'Comma': ',', 'LT': '<', 'GT': '>', 'LE': '<', 'GE': '>',
       'EQ': '=', 'NE': '!', 'LAnd': '!', 'LOr': '!', 'AddAssign': '+=', 'SubAssign': '-=', 'AndAssign': '&='}
OPS['EQ'] = '=='
CMP = {'<', '>', '==', '!'}


def close(t, i):
    """Offset of the parenthesis closing the one at i (strings and character constants skipped)."""
    d = 0
    for m in re.compile(rb'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|[();]').finditer(t, i):
        c = m[0]
        if c == b';': return None
        d += (c == b'(') - (c == b')')
        if d == 0: return m.start()


def simple(x):
    """A name, string, member chain or one call: needs no parentheses after a cast."""
    x = x.strip()
    if x.startswith(b'(') and close(x, 0) == len(x) - 1: return simple(x[1:-1])
    if re.fullmatch(rb'"[^"]*"|\w+(?:(?:\.|->)\w+|\[[^][]*\])*', x): return True
    m = re.match(rb'\w+\(', x)
    return bool(m) and close(x, m.end() - 1) == len(x) - 1


def work(a):
    try:
        t = TU(*a); return t.path, t.edges, t.casts, t.decls, t.taken, t.masks, (t.site, t.marked, t.defs), None
    except Exception as e:
        import traceback
        return a[0], [], [], [], set(), [], ({}, set(), set()), traceback.format_exc()


def is_addr(leaf, held):
    if isinstance(leaf, tuple) and leaf[0] == 'SUB':
        return any(is_addr(x, held) for x in leaf[1]) and not any(leaf[2])
    return leaf == 'PTR' or leaf in held and (leaf[0] != 'F' or leaf in ROOMY)  # else the field already lost the high half


FROM = {}; SITE = {}; ROOMY = {}
# Never carriers: bit intrinsics, hardware registers (32-bit bus addresses by definition) and heap handles.
STOP = re.compile(r'ppc_intrinsics\.h|\bppc_\w+|\b__\w+Regs\b|PPCWGPipe|__OSCurrHeap|OSSetCurrentHeap|OSCreateHeap'
                  # lengths, file numbers and status codes that one mistyped caller or a reused scratch local feeds
                  r'|^R:fn_80006DE8$|^P:_*CARD\w+:|^R:DVDGetDriveStatus|^P:DVDReadAsyncPrio:4|^R:cvFsTell|^R:MIX|'
                  r'^R:LSC_Destroy|^P:rob_load_or_preload_models:|^R:MPVUMC_|^R:SIReset')


def addresses(edges):
    """closure(), with interfaces that mostly receive plain numbers voted out: a length field that is itself
    mistyped as a pointer must not turn every size parameter into an address."""
    veto = set()
    while True:
        addr, back = closure([(l, d) for l, d in edges if d not in veto])
        num, ptr = collections.Counter(), collections.Counter()
        for l, d in edges:
            if d in addr and d[0] in 'PRG':
                if 'NUM' in l: num[d] += 1
                elif any(is_addr(x, addr) for x in l): ptr[d] += 1
        new = {d for d in num if num[d] > ptr[d]}
        if not new: return addr, back, veto
        veto |= new


def closure(edges):
    """Forward from real addresses; backward from casts to a pointer. The backward guess is never pushed forward,
    because `(void *)index` is also written for plain numbers."""
    addr = set(); ed = [(l, d) for l, d in set(edges) if d and not STOP.search(name(d))]
    while True:
        n = len(addr)
        for l, d in ed:
            if d != 'DEMAND' and d not in addr:
                for x in l:
                    if is_addr(x, addr): addr.add(d); FROM[d] = x; break
        if len(addr) == n: break
    back = set()
    while True:
        n = len(back)
        for l, d in ed:
            if (d == 'DEMAND' or d in back) and len(l) == 1 and l[0] and l[0][0] in 'LPRGF' and l[0] not in ('PTR', 'NUM') \
                    and l[0] not in addr: back.add(l[0])
        if len(back) == n: return addr, back


def name(k): return ':'.join(str(x) for x in k if not isinstance(x, int) or k[0] == 'P') if isinstance(k, tuple) else str(k)


def census(ver):
    import subprocess, tempfile
    from concurrent.futures import ThreadPoolExecutor
    files = sorted(str(p) for p in pathlib.Path('src').rglob('*.c')); hits = collections.defaultdict(set)
    with tempfile.TemporaryDirectory() as td:
        inc = pathlib.Path(td) / 'assets'; inc.mkdir(); (inc / 'boot_picture_image.inc').write_text('0')
        base = ['-std=c11', '-fsyntax-only', '-ffreestanding', f'-DBUILD_VERSION={VER[ver]}', f'-DVERSION_{ver}', '-Iinclude',
                f'-Ibuild/{ver}/include', f'-I{td}']
        runs = [['gcc', *base, '-Wint-to-pointer-cast', '-Wpointer-to-int-cast'],
                ['clang', *base, '-Wno-everything', '-Wno-error', '-Wno-int-conversion',
                 '-Wno-incompatible-pointer-types', '-Wshorten-64-to-32']]
        jobs = [r + files[i:i + 12] for r in runs for i in range(0, len(files), 12)]
        with ThreadPoolExecutor() as pool:
            for r in pool.map(lambda j: subprocess.run(j, capture_output=True, text=True, errors='replace').stderr, jobs):
                for m in re.finditer(r'^(\S+?):(\d+:\d+): (?:warning|(error)):.*?(?:\[-W(int-to-pointer-cast|'
                                     r'pointer-to-int-cast|shorten-64-to-32)\])?$', r, re.M):
                    if m[4] or m[3]: hits[m[4] or 'error'].add((m[1], m[2]))
    for k in ('error', 'int-to-pointer-cast', 'pointer-to-int-cast', 'shorten-64-to-32'): print(f'{len(hits[k]):5} {k}')
    top = collections.Counter(f for k in hits for f, _ in hits[k])
    for f, n in top.most_common(15): print(f'      {n:4} {f}')


def main(argv):
    ver = argv[argv.index('--version') + 1] if '--version' in argv else 'GFZE01'
    if '--census' in argv: return census(ver)
    files = sorted(str(p) for p in pathlib.Path('src').rglob('*.c'))
    with multiprocessing.Pool() as pool: res = pool.map(work, [(f, ver) for f in files], chunksize=4)
    edges, casts, decls, taken, masks, marked = [], {}, collections.defaultdict(set), set(), set(), set()
    for p, e, c, d, t, m, st, err in res:
        if err: print('FAILED', p, err); continue
        edges += e; taken |= t; SITE.update(st[0]); marked |= st[1]; edges += [(('PTR',), k) for k in st[2]];  # defined as a pointer: any integer declaration is wrong
        masks |= set(m)
        for f, o, lv, ctx in c: casts.setdefault((f, o), []).append((lv, ctx))
        for k, f, o, no in d: decls[k].add((f, o, no))
    want = dict((l.split() + ['void *'])[:2] for l in open('state/host64_fields.txt') if l.strip() and l[0] != '#')
    ROOMY.update((k, want[k[3]]) for k in decls if k[0] == 'F' and k[3] in want)
    addr, _, veto = addresses(edges); held = addr & decls.keys(); text = {}

    def src(f):
        if f not in text: text[f] = pathlib.Path(f).read_bytes()
        return text[f]
    edits = collections.defaultdict(dict); why = collections.Counter(); blocked = set()
    word = re.compile(rb'(?:(?:extern|static|inline|const|volatile|register)\s+)*(u32|s32)\b')
    plan = {}
    for k in held:                                  # every declaration must be a plain u32/s32 word
        if k[0] == 'F' and k not in ROOMY or k in taken: blocked.add(k); continue
        spots = []
        for f, o, no in decls.get(k, ()):
            m = word.match(src(f), o)
            if not m: spots = None; break
            between = src(f)[m.end(1):no]
            if re.fullmatch(rb'\s*', between): spots.append((f, m.start(1), m.end(1), None)); continue
            if k[0] in 'LGF' and re.fullmatch(rb'[^;{}()]*,\s*', between): spots.append((f, m.start(1), m.end(1), no)); continue
            spots = None; break
        if not spots: blocked.add(k)
        else: plan[k] = spots
    ok = lambda ctx: (ctx is None or ctx == 'BACK' or ctx in plan or
                      isinstance(ctx, tuple) and ctx[0] == 'DIFF' and False)
    # declarations; a declarator inside `u32 a, b, c;` is split out in place
    groups = collections.defaultdict(list); at = collections.defaultdict(list)
    for k, spots in plan.items():
        for f, a, b, no in spots: groups[(f, a, b)].append(no); at[(f, a, b)].append(k)
    for (f, a, b), nos in groups.items():
        t = src(f); w = t[a:b].decode(); new = SP[w].encode()
        end = t.index(b';', a) if t.find(b';', a) >= 0 else len(t); seg = t[b:end]
        local_group = re.match(rb'\s*\w+\s*(?:\[[^\]]*\]\s*)?(?:=[^,;()]*)?,', seg) and not re.search(rb'[(){}]', seg)
        if not local_group:
            if any(k[0] == 'F' and ROOMY[k] == 'void *' and (f, a, b, None) in plan[k] for k in at[(f, a, b)]):
                new = b'void *'; b += len(t[b:b + 40]) - len(t[b:b + 40].lstrip(b' '))
            edits[f][(a, b)] = new; continue
        parts, pos = [], b
        for piece in seg.split(b','): parts.append((pos, piece)); pos += len(piece) + 1
        hold = [any(p <= (no if no is not None else p + len(x) - len(x.lstrip())) < p + len(x) + 1 for no in nos)
                for p, x in parts]
        cur = w.encode(); out = b''
        pre = re.search(rb'((?:\b(?:extern|static|const|volatile|register)\s+)*)$', t[max(0, a - 60):a]).group(1)
        for i, ((p, x), h) in enumerate(zip(parts, hold)):
            ty = new if h else w.encode()
            out += (ty + x) if i == 0 else (b',' + x if ty == cur else b'; ' + pre + ty + b' ' + x.lstrip())
            cur = ty
        edits[f][(a, end)] = out
    castre = re.compile(rb'\((u32|s32)\)\s*')
    for (f, o), uses in casts.items():
        if f is None or not (f.startswith('src/') or f.startswith('include/')): continue
        m = castre.match(src(f), o)
        if not m: continue
        if not any(any(is_addr(x, plan.keys()) for x in lv) for lv, _ in uses): continue
        if all((c == 'BACK' or c in plan and ROOMY.get(c) == 'void *') and 'PTR' in lv for lv, c in uses):
            a, b, t = o, m.end(), src(f)            # `(T *)((u32)(x))` becomes `(T *)x`
            e = close(t, a - 1) if t[a - 1:a] == b'(' else None
            if e and simple(t[b:e]):
                edits[f][(e, e + 1)] = b''; a -= 1
                while t[b:b + 1] == b'(' and close(t, b) == e - 1:
                    edits[f][(e - 1, e)] = b''; b += 1; e -= 1
            edits[f][(a, b)] = b''; continue
        if all(ok(c) for _, c in uses): edits[f][(m.start(1), m.end(1))] = SP[m[1].decode()].encode()
        else:
            for _, c in uses:
                if not ok(c): why[name(c)] += 1
    for lv, f, o in masks:                          # 0xFFFFFFE0 would clear the high half of a wide address
        if f and any(is_addr(x, plan.keys()) for x in lv):
            m = re.compile(rb'0x[fF]{5}[0-9a-fA-F]{3}[uU]?[lL]?\b').match(src(f), o)
            if m:
                v = 0xFFFFFFFF - int(re.sub(rb'[uUlL]', b'', m[0]), 16)
                edits[f][(m.start(), m.end())] = b'~(uintptr_t)0x%X' % v
    for k in sorted(marked & plan.keys(), key=name): print('CHECK compared with a 32-bit marker:', name(k))
    print(f'{len(held)} carriers: {len(plan)} can be widened, {len(blocked)} blocked '
          f'({sum(k[0] == "F" for k in blocked)} struct fields, {sum(k in taken for k in blocked)} address-taken); '
          f'{sum(map(len, edits.values()))} edits in {len(edits)} files')
    if '--why' in argv:
        for k in sorted(plan, key=name):
            c, x = [name(k)], k
            while x in FROM and len(c) < 9: x = FROM[x]; c.append(name(x) if x[0] != 'SUB' else 'SUB')
            print('WHY', ' <- '.join(c), SITE.get(next((q for q in SITE if name(q) == c[-2]), None), ''))
    if '--list' in argv:
        for k in sorted(veto, key=name): print('number', name(k))
        for k, n in why.most_common(60): print(f'{n:4} {k}')
        for k in sorted((b for b in blocked if b[0] == 'F'), key=name):
            q = k
            while q in FROM and FROM[q] in FROM: q = FROM[q]
            print('field', name(k)[2:], '<-', SITE.get(k) or name(FROM.get(k, '?')) + ' ' + SITE.get(q, ''))
        for k in sorted((b for b in blocked if b[0] != 'F'), key=name): print('blocked', name(k), k in taken, len(decls.get(k, ())))
    if '--apply' in argv:
        for f, es in edits.items():
            t = src(f); last = len(t) + 1
            for (a, b), new in sorted(es.items(), reverse=True):
                if b > last: print('overlap skipped', f, a); continue
                t = t[:a] + new + t[b:]; last = a
            pathlib.Path(f).write_bytes(t)


if __name__ == '__main__': main(sys.argv[1:])
