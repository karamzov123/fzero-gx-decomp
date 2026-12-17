"""Retype a pointer parameter or local to an owned struct and rewrite its byte-offset views into member access (R5).

  retype_base.py HEADER STRUCT OUTDIR FILE FUNCTION:VAR [FUNCTION:VAR ...] [--missing]

HEADER defines STRUCT (its layout comes from clayout.py, nested structs, Vec3/Quat members and arrays included).
In each FUNCTION, VAR's declaration (a parameter, or a local `T *VAR;` / `u32 VAR;`) becomes `STRUCT *VAR`, and
the prototypes of FUNCTION in FILE follow for a parameter. Rewritten:

  *(T *)((u8 *)VAR + N)   *(T *)(VAR + N)   *(T *)((u32)VAR + N)   *(T *)VAR     -> VAR->member
  other uses of VAR (arithmetic, calls, comparisons)                             -> (OLDTYPE)VAR

An access whose type is the member's element type becomes `VAR->member`; another type of the same size over a
member becomes `*(T *)&VAR->member` and is reported; an access where STRUCT has padding is left as it was
and listed under `missing` (offset, type): add those members to HEADER and run again. --missing prints only the
union of missing members over all functions. Call sites of FUNCTION in FILE pass `(STRUCT *)` instead of a
byte-pointer cast. An address MWCC used to CSE differently can change code: `(u8 *)VAR + N` written twice is
hoisted where `VAR + N` on a u8 * was not; pass the member itself (`VAR->mtx`) when one starts there. The candidate goes to OUTDIR/<path with / as _>; src/ is never
changed. Check it with tryfile.py.
"""
import re, sys, pathlib, collections
sys.path.insert(0, str(pathlib.Path(__file__).parent))
from clayout import Layout, KNOWN
from name_bundle import functions

VECS = {'Vec': ('f32', 'xyz'), 'Vec3': ('f32', 'xyz'), 'VecF': ('f32', 'xyz'), 'S16Vec': ('s16', 'xyz'),
        'S16Vec3': ('s16', 'xyz'), 'Quaternion': ('f32', 'xyzw'), 'Quat': ('f32', 'xyzw'), 'Vec2': ('f32', 'xy')}
MATS = {'Mtx': ('f32', [3, 4]), 'Mtx34': ('f32', [3, 4]), 'Mtx44': ('f32', [4, 4])}
NORM = {'float': 'f32', 'int': 's32', 'unsigned int': 'u32', 'short': 's16', 'unsigned short': 'u16',
        'unsigned char': 'u8', 'signed char': 's8', 'double': 'f64', 'BOOL': 's32', 'long': 's32',
        'unsigned long': 'u32', 'unsigned': 'u32'}


def norm(t):
    t = re.sub(r'\b(const|volatile)\b', '', t).strip()
    t = re.sub(r'\s+', ' ', t)
    t = re.sub(r'\s*\*', '*', t)
    return NORM.get(t, t)


def cellmap(L, name):
    """offset -> list of (element type, size, member path), outermost first."""
    cells = collections.defaultdict(list)

    def elems(base_off, t, s, path, dims):
        if dims: cells[base_off].append((norm(t) + '[]', s, path))
        n = 1
        for d in dims: n *= d
        es = s // n if n else s
        for i in range(n):
            idx, rest = [], i
            for d in reversed(dims): idx.append(rest % d); rest //= d
            p = path + ''.join(f'[{x}]' for x in reversed(idx))
            one(base_off + i * es, t, es, p)

    def one(off, t, s, path):
        tt = norm(re.sub(r'^(struct|union)\s+', '', t.strip()))
        cells[off].append((tt, s, path))
        if tt in VECS:
            et, comps = VECS[tt]; es = KNOWN[et][0]
            for k, c in enumerate(comps): cells[off + k * es].append((et, es, f'{path}.{c}'))
        elif tt in MATS:
            et, dims = MATS[tt]; elems(off, et, KNOWN[et][0] * dims[0] * dims[1], path, dims)
        elif tt.endswith('*'):
            pass
        elif tt in L.structs or tt in L.aliases:
            try: _, _, fields = L.layout(tt)
            except KeyError:
                return
            for o, fs, ft, fn, fd, sub in fields:
                if fn.startswith('pad'): continue
                elems(off + o, ft, fs, f'{path}.{fn}', fd)

    _, _, fields = L.layout(name)
    for o, s, t, f, d, sub in fields:
        if f.startswith('pad'): continue
        elems(o, t, s, f, d)
    return cells


SIZE = {'f32': 4, 's32': 4, 'u32': 4, 's16': 2, 'u16': 2, 'u8': 1, 's8': 1, 'char': 1, 'f64': 8, 'u64': 8, 's64': 8}


def tsize(t):
    return 4 if t.endswith('*') else SIZE.get(t)


def view_re(var):
    v = re.escape(var)
    num = r'(0x[0-9A-Fa-f]+|\d+)'
    cast = r'(?:\(\s*(?:const\s+)?(?:u8|s8|char|unsigned char)\s*\*\s*\)|\(\s*(?:u32|s32|int)\s*\))'
    return re.compile(
        r'\*\s*\(\s*((?:const\s+|volatile\s+)*[A-Za-z_][\w ]*?\s*\*+)\s*\)\s*'
        r'(?:\(\s*(?:' + cast + r'\s*)?\(?' + v + r'\)?\s*\+\s*' + num + r'\s*\)|\(?\s*' + v + r'\s*\)?(?![\w\[\.]|\s*->|\s*\+))')


def find_decl(fntext, var):
    """(start, end, old type) of VAR's declaration in a function: parameter first, then a local."""
    head = fntext[:fntext.index('{')]
    m = re.search(r'[(,]\s*((?:const\s+)?(?:struct\s+)?[A-Za-z_]\w*(?:\s+\w+)?\s*\**)\s*\b' + re.escape(var) + r'\s*(?=[,)])', head)
    if m: return m.start(1), m.end(0), norm(m.group(1)), True
    m = re.search(r'^[ \t]*((?:struct\s+)?[A-Za-z_]\w*\s*\**)\s*\b' + re.escape(var) + r'\s*;', fntext, re.M)
    if m: return m.start(1), m.start(0) + m.group(0).rindex(var) + len(var), norm(m.group(1)), False
    return None


def rewrite_fn(fntext, var, struct, cells, report, missing):
    d = find_decl(fntext, var)
    if not d: report.append(f'{var}: declaration not found'); return fntext, None, None
    ds, de, old, is_param = d
    if old not in ('u8*', 's8*', 'char*', 'void*', 'u32', 's32', 'int') and not old.endswith('*'):
        report.append(f'{var}: old type {old} not handled'); return fntext, None, None
    oldc = old.replace('*', ' *')
    fntext = fntext[:ds] + f'{struct} *\0{var}' + fntext[de:]
    # rewritten accesses carry a \0 marker so the old-type pass below leaves them alone
    out = []
    pos = 0
    body_from = fntext.index('{')
    rx = view_re(var)
    for m in rx.finditer(fntext, body_from):
        ty = norm(m.group(1))[:-1]
        off = int(m.group(2), 0) if m.group(2) else 0
        size = tsize(ty)
        cand = cells.get(off, [])
        exact = [c for c in cand if c[0] == ty]
        same = [c for c in cand if c[1] == size and not c[0].startswith(('Vec', 'Quat', 'S16Vec')) and c[0] in SIZE or (c[0].endswith('*') and size == 4 and c[1] == 4)]
        if exact:
            rep = f'\0{var}->{exact[-1][2]}'
        elif same and ty in SIZE and same[-1][0] in SIZE and ty[0] in 'us' and same[-1][0][0] in 'us' \
                and re.match(r'\s*=\s*(-?\d+|0x[0-9A-Fa-f]+)\s*;', fntext[m.end():]):
            rep = f'\0{var}->{same[-1][2]}'
        elif same:
            rep = f'*({m.group(1).strip()})&\0{var}->{same[-1][2]}'
            report.append(f'+0x{off:X}: {ty} view of {same[-1][0]} {same[-1][2]}')
        else:
            missing[(off, ty)] += 1
            continue
        out.append(fntext[pos:m.start()]); out.append(rep); pos = m.end()
    out.append(fntext[pos:])
    t = ''.join(out)
    # other uses keep their old type
    t2 = t[:body_from]
    rest = t[body_from:]
    rest = re.sub(r'(?<![\w\0>.])(\(\s*[A-Za-z_][\w ]*\**\s*\)\s*)?\b' + re.escape(var) + r'\b(?!\s*->)',
                  lambda m: m.group(0) if m.group(1) else f'({oldc}){var}', rest)
    # addresses of members: `(OLD)VAR + N` written twice is CSE'd where `VAR + N` on a byte pointer was not, so
    # name the member that starts at N (an array decays, anything else takes &)
    def addr(m):
        off = int(m.group(1), 0)
        whole = [c for c in cells.get(off, []) if c[1] > 4 or c[0] in ('Vec3', 'Vec', 'Quat', 'Quaternion')]
        if not whole: return m.group(0)
        path = whole[0][2]
        arr = whole[0][0].endswith('[]')
        return f'({oldc}){"" if arr else "&"}\0{var}->{path}'
    rest = re.sub(r'\(' + re.escape(oldc) + r'\)' + re.escape(var) + r'\s*\+\s*(0x[0-9A-Fa-f]+|\d+)\b(?!\s*[\[*/])', addr, rest)
    t = (t2 + rest).replace('\0', '')
    # assignments to VAR
    if re.search(r'\(' + re.escape(oldc) + r'\)' + re.escape(var) + r'\s*=[^=]', t):
        t = re.sub(r'\(' + re.escape(oldc) + r'\)' + re.escape(var) + r'(\s*)=(?!=)\s*', f'{var}\\1= ({struct} *)', t)
        report.append(f'{var}: assigned in body (cast to {struct} *)')
    return t, old, is_param


def split_args(s):
    out, depth, cur = [], 0, ''
    for c in s:
        if c in '([{': depth += 1
        elif c in ')]}': depth -= 1
        if c == ',' and depth == 0: out.append(cur); cur = ''
        else: cur += c
    out.append(cur)
    return out


def fix_calls(text, fn, idx, struct):
    """Call sites pass the struct pointer: a leading (u8 *)/(u32)/(T *) cast on that argument becomes (STRUCT *)."""
    out, pos = [], 0
    for m in re.finditer(r'(?<![\w])' + re.escape(fn) + r'\s*\(', text):
        line = text[text.rfind('\n', 0, m.start()) + 1:m.start()]
        if re.match(r'^\s*(?:extern\s+|static\s+)*[A-Za-z_][\w \*]*$', line) and line.strip(): continue  # declaration
        j, depth = m.end(), 1
        while depth:
            depth += {'(': 1, ')': -1}.get(text[j], 0); j += 1
        args = split_args(text[m.end():j - 1])
        if idx >= len(args): continue
        a = args[idx]
        lead = re.match(r'(\s*)(\((?:const\s+)?(?:struct\s+)?\w+\s*\*?\s*\))?\s*(.*)$', a, re.S)
        cast = lead.group(2) or ''
        if re.match(r'\(\s*void\s*\*\s*\)', cast) or cast.replace(' ', '') == f'({struct}*)': continue
        args[idx] = f'{lead.group(1)}({struct} *){lead.group(3)}'
        out.append(text[pos:m.end()]); out.append(','.join(args)); pos = j - 1
    out.append(text[pos:])
    return ''.join(out)


def main(argv):
    hdr, struct, outdir, path = argv[:4]
    pairs = [a.split(':') for a in argv[4:] if ':' in a and not a.startswith('--')]
    L = Layout(pathlib.Path(hdr).read_text())
    cells = cellmap(L, struct)
    text = pathlib.Path(path).read_text()
    missing = collections.Counter()
    report = []
    for fn, var in pairs:
        fns = {n: (s, e) for n, s, e in functions(text)}
        if fn not in fns: report.append(f'{fn}: not found'); continue
        s, e = fns[fn]
        new, old, is_param = rewrite_fn(text[s:e], var, struct, cells, report, missing)
        if old is None: continue
        text = text[:s] + new + text[e:]
        if is_param:
            # prototypes: same parameter position, any spelling of the old type
            sig = re.search(r'\(([^)]*)\)', new[:new.index('{')]).group(1)
            idx = [p.strip() for p in sig.split(',')].index(next(p.strip() for p in sig.split(',') if re.search(r'\b' + re.escape(var) + r'\b', p)))
            def proto(m):
                ps = m.group(2).split(',')
                if idx < len(ps):
                    pm = re.match(r'(\s*)(.*?)(\s*\b\w+\s*)?$', ps[idx])
                    nm = re.search(r'(\w+)\s*$', ps[idx])
                    has_name = nm and nm.group(1) not in ('u8', 'u32', 'void', 's32', 'int', 'char') and not ps[idx].strip().endswith('*')
                    ps[idx] = ' ' + f'{struct} *' + (nm.group(1) if has_name else '') if idx else f'{struct} *' + (nm.group(1) if has_name else '')
                return m.group(1) + ','.join(ps) + m.group(3)
            text = re.sub(r'^((?:extern\s+|static\s+)*[A-Za-z_][\w \*]*?[\s\*]' + re.escape(fn) + r'\s*\()([^;{}]*)(\)\s*;)', proto, text, flags=re.M)
            text = fix_calls(text, fn, idx, struct)
    if '--missing' in argv:
        for (o, t), n in sorted(missing.items()): print(f'  +0x{o:03X} {t} ({n})')
        return
    for r in report: print('  ' + r)
    if missing: print('  missing: ' + ', '.join(f'+0x{o:X} {t}' for (o, t) in sorted(missing)))
    out = pathlib.Path(outdir) / path.replace('/', '_')
    out.write_text(text)
    print(out)


if __name__ == '__main__':
    main(sys.argv[1:])
