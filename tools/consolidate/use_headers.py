"""Replace prototypes written by hand in C files with the header that declares the function.

  use_headers.py [--apply] [--jobs N] [FILE...]     # default: every C file

A prototype goes when the file can include the header and every region's object stays the same and the host compiler accepts
the file. What stays is evidence: the caller was compiled with another prototype (PLATFORM_BOUNDARY.md) or passes another type.
Without --apply it only counts.
"""
import collections, concurrent.futures as cf, os, pathlib, re, subprocess, sys, tempfile
sys.path.insert(0, str(pathlib.Path(__file__).parent))

R = ('GFZE01', 'GFZP01', 'GFZJ01')
PROTO = r'(?m)^(?:extern )?(?:const |struct |unsigned |signed )*\w[\w ]*[ *]+NAME\([^;{}]*\);[ \t]*(?:/\*[^\n]*?\*/|//[^\n]*)?[ \t]*\n'


def strip(t): return re.sub(r'/\*.*?\*/|//[^\n]*', lambda m: re.sub(r'[^\n]', ' ', m[0]), t, flags=re.S)


def tables():
    fs = [f for f in subprocess.run(['git', 'ls-files', 'src', 'include'], capture_output=True, text=True).stdout.split()
          if f.endswith(('.c', '.h')) and os.path.exists(f)]
    defs, hdr = {}, collections.defaultdict(list)
    for f in fs:
        t = strip(open(f, errors='replace').read())
        if f.endswith('.c'):
            for m in re.finditer(r'(?m)^((?:static |inline |const |struct )*\w[\w ]*[ *]+)(\w+)\([^;{}]*\)\s*\{', t):
                if 'static' not in m[1]: defs.setdefault(m[2], f)
        else:
            t = re.sub(r'#ifn?def __MWERKS__.*?#endif', '', t, flags=re.S)  # a pair is evidence, see proto_pairs.py
            for m in re.finditer(r'(?m)^(?:extern )?(?:const |struct |unsigned |signed )*\w[\w ]*[ *]+(\w+)\([^;{}]*\);', t):
                if f not in hdr[m[1]]: hdr[m[1]].append(f)
    return [f for f in fs if f.endswith('.c')], defs, hdr


def owner(name, defs, hdr):
    """the header named after the defining file, else the first one"""
    stem = os.path.basename(defs.get(name, '')).rsplit('.', 1)[0]
    return min(hdr[name], key=lambda h: ('_types' in h, not os.path.basename(h)[:-2].replace('_api', '') == stem, not stem.startswith(os.path.basename(h)[:-2].replace('_api', '')), len(h)))


def rewrite(t, names, own):
    for n in names: t = re.sub(PROTO.replace('NAME', n), '', t)
    need = [h[len('include/'):] for h in dict.fromkeys(own[n] for n in names)]
    have = set(re.findall(r'#include "([^"]+)"', t))
    add = ''.join(f'#include "{h}"\n' for h in need if h not in have)
    k = re.search(r'(?m)^#include ', t)
    k = k.start() if k else (re.match(r'(?:/\*.*?\*/\s*)?', t, re.S).end())
    return t[:k] + add + t[k:]


def errors(path, t):
    """the C11 host compiler's error messages, without places"""
    with tempfile.NamedTemporaryFile('w', suffix='.c', dir=os.path.dirname(path)) as f:
        f.write(t); f.flush()
        r = subprocess.run(['gcc', '-std=c11', '-fsyntax-only', '-DBUILD_VERSION=0', '-DVERSION_GFZE01', '-Iinclude',
                            '-Ibuild/r2/GFZE01/build/GFZE01/include', '-Ibuild/hostc', f.name], capture_output=True, text=True)
    return [l.split(' error: ', 1)[1] for l in r.stderr.split('\n') if ' error: ' in l] + \
        [l.split(' note: ', 1)[1] for l in r.stderr.split('\n') if ' note: expected ' in l]


PAIR = re.compile(r"(?:expected|assignment to|initialization of) ‘(?:const )?(?:struct )?(\w+) \*+’[^‘]*‘(?:const )?(?:struct )?(\w+) \*+’")


def retype(t, es):
    """t with a private struct renamed to the header's struct that it is used as; a changed t or None"""
    for e in es:
        m = PAIR.search(e)
        for new, old in ((m[1], m[2]), (m[2], m[1])) if m else ():
            x = undeclare(t, old)
            if new in ('void', 'u8', 'char') or not x or not re.search(r'(?m)^typedef (?:struct|union)(?: \w+)? \{|^typedef struct \w+ \w+;', t): continue
            if re.search(r'\b' + old + r'\s*\(', x): continue
            return re.sub(r'\b' + old + r'\b', new, x)


def undeclare(t, name):
    """t without its own prototype, typedef or struct of that name"""
    end = r'[ \t]*(?:/\*[^\n]*?\*/|//[^\n]*)?[ \t]*\n'
    kind = r'(?m)^typedef (?:struct|union|enum)(?: \w+)? \{'
    for p in (PROTO.replace('NAME', name), kind + r'[^\n]*\} ' + name + ';' + end,
              kind + r'[^\n]*\n(?:(?!\}|typedef )[^\n]*\n)*\} ' + name + ';' + end,
              r'(?m)^struct ' + name + r' \{[^\n]*\n(?:(?!\})[^\n]*\n)*\};' + end, r'(?m)^typedef [^;{}\n]*\b' + name + ';' + end,
              r'(?m)^typedef [^;{}\n]*\(\*' + name + r'\)\([^;\n]*\);' + end):
        x = re.sub(p, '', t)
        if x != t: return x


ALL_HEADERS = '\n'.join(re.sub(r'#ifdef __MWERKS__.*?#else', '', open(f, errors='replace').read(), flags=re.S) for f in sorted(pathlib.Path('include').rglob('*.h')))
EMPTY_PAIR = re.compile(r'(?m)^#if(?:def __MWERKS__|ndef __MWERKS__|n?def __GNUC__)[^\n]*\n(?:#else[^\n]*\n)?#endif[^\n]*\n')


def mwcc(path, t):
    """the game compiler's messages"""
    import inert_census as ic, lab, shlex
    u = ic.Unit(path, lab.U_, lab.P_); mv, fl = u.p['GFZE01']
    with tempfile.TemporaryDirectory() as td:
        c = pathlib.Path(td) / 'a.c'; c.write_text(t)
        r = subprocess.run(['build/tools/wibo', f'build/compilers/{mv}/mwcceppc.exe', '-i', str(ic.ROOT.resolve() / 'include'), *shlex.split(fl),
                            '-c', str(c), '-o', td + '/a.o'], capture_output=True, text=True, errors='replace', cwd=ic.ROOT / 'build/r2/GFZE01')
    return r.stdout + r.stderr


SCALAR = {'int': 's32', 'long': 's32', 'signed long': 's32', 'unsigned long': 'u32', 'unsigned int': 'u32', 'short': 's16', 'char': 's8', 'BOOL': 's32',
          'unsigned short': 'u16', 'unsigned char': 'u8', **{x: x for x in ('s8', 'u8', 's16', 'u16', 's32', 'u32', 'f32', 'f64')}, 'float': 'f32', 'double': 'f64'}


def signature(t, name):
    """(return type, parameter types) of the first prototype of name; None for what is not a scalar"""
    m = re.search(r'(?m)^[ \t]*(?:extern )?((?:const |struct |unsigned |signed )*\w[\w ]*?)([ *]+)' + name + r'\(([^;{}]*)\);', strip(t))
    if not m: return None
    def kind(s):
        s = re.sub(r'\bconst\b', '', s).strip()
        if '*' in s or '[' in s or '(' in s: return None
        return SCALAR.get(s) or SCALAR.get(' '.join(s.split()[:-1]))
    return kind(m[1] + ('*' if '*' in m[2] else '')), [kind(x) for x in m[3].split(',')]


def cast_calls(t, name, old, new, ret, args):
    """calls of name with the conversions that its old prototype implied written as casts"""
    out, p = '', 0
    for m in re.finditer(r'\b' + name + r'\(', t):
        if m.start() < p or re.search(r'(?m)^(?:extern )?[\w *]*$', t[t.rfind('\n', 0, m.start()) + 1:m.start()]) and t[t.rfind('\n', 0, m.start()) + 1] not in ' \t': continue
        e, d, parts, s = m.end(), 0, [], m.end()
        while d or t[e] != ')':
            if t[e] in '([{': d += 1
            elif t[e] in ')]}': d -= 1
            elif t[e] == ',' and not d: parts.append(t[s:e]); s = e + 1
            e += 1
        parts.append(t[s:e])
        if args and len(parts) == len(old[1]) == len(new[1]):
            for i, (a, b) in enumerate(zip(old[1], new[1])):
                v = parts[i].strip()
                if a and b and a != b and (args is True or i in args) and not (re.fullmatch(r'\d+|0[xX][0-9a-fA-F]+', v) and b[0] != 'f'):
                    parts[i] = parts[i].replace(v, f'({a})' + (v if re.fullmatch(r'[\w.>\[\]-]+|\([^()]*\)', v) else f'({v})'))
        r = f'({old[0]})' if ret and old[0] and new[0] and old[0] != new[0] else ''
        out += t[p:m.start()] + r + t[m.start():m.end()] + ','.join(parts) + ')'; p = e + 1
    return out + t[p:]


def with_casts(first, x, before, own_text):
    """x with casts in place of the prototypes it lost, if some mix of them gives the same objects"""
    lost = [n for n in dict.fromkeys(re.findall(r'(?m)^[ \t]*(?:extern )?(?:const |struct |unsigned |signed )*\w[\w ]*[ *]+(\w+)\([^;{}]*\);', strip(before)))
            if not re.search(PROTO.replace('NAME', n), x)]
    todo = [(n, a, b) for n in lost for a in [signature(before, n)] for b in [signature(own_text, n)] if a and b and a != b]
    score = lambda r: 999 if 'compile' in r else 0 if r == 'SAME' else 1 + r.count(',')
    best = score(first.try_(x))
    for n, a, b in todo:
        z, differ = x, [i for i, (u, v) in enumerate(zip(a[1], b[1])) if u and v and u != v]
        for ret, args in ((1, ()), *((0, (i,)) for i in differ), (0, True), (1, True)):  # the fewest casts first
            y = cast_calls(x, n, a, b, ret, args)
            if y == x: continue
            s = score(first.try_(y))
            if not s: return y
            if s < best: z, best = y, s
        x = z


def one(a):
    p, names, own = a
    from lab import Lab
    try: L, first = Lab(p, R, True), Lab(p, R[:1], True)
    except Exception as e: return p, len(names), 0, 'baseline ' + repr(e)[:80]
    cur = L.text; left = set(names); why = []

    def take(g):
        """remove the prototypes g and whatever else of the file's own declarations the headers then contradict"""
        nonlocal cur
        x = rewrite(cur, g, own)
        for _ in range(12):
            es = errors(p, x)
            if not es: break
            bad = {m[1] for e in es for m in [re.match(r"(?:conflicting types for|redefinition of|redeclaration of|static declaration of) ‘(?:struct |union |enum )?(\w+)’", e)] if m}
            y = x
            for n in bad: y = undeclare(y, n) or y
            if y == x: y = retype(x, es)
            if y is None: return es[0]
            x = y
        else: return 'too many conflicts'
        r = first.try_(x)
        for _ in range(12):  # MWCC sees prototypes the host does not (long is not int; the __MWERKS__ side of a pair)
            if 'does not compile' not in r: break
            m = re.search(r"identifier '(\w+)\(", mwcc(p, x).replace('\n#   ', ''))
            y = m and undeclare(x, m[1])
            if not y or y == x: break
            x = EMPTY_PAIR.sub('', y); e = errors(p, x)
            if e: return f'without the private {m[1]}: {e[0]}'
            r = first.try_(x)
        else: return 'too many conflicts'
        if r != 'SAME' and 'compile' not in r:
            y = with_casts(first, x, L.text, ALL_HEADERS)
            if y: x, r = y, 'SAME'
        if r == 'SAME': r = L.try_(x)
        if r != 'SAME': return 'object: ' + r[:60] + ' ' + ' '.join(l.strip('# ') for l in mwcc(p, x).split('\n')[4:8])[:160]
        cur = x; left.difference_update(g); open(p, 'w').write(cur)

    def grow(g):
        g = [n for n in g if n in left and re.search(PROTO.replace('NAME', n), cur)]
        if not g: return
        e = take(g)
        if e and e.startswith('object'): why.extend(f'{n}: {e}' for n in g)  # including the header is what changes the object, not the choice of functions
        elif e and len(g) > 1: h = len(g) // 2; grow(g[:h]); grow(g[h:])
        elif e: why.append(f'{g[0]}: {e}')
    groups = collections.defaultdict(list)  # one header at a time: including it settles all of its functions
    for n in names: groups[own[n]].append(n)
    for _ in range(2):  # a header may need another one of the file's
        why.clear(); n = len(left)
        for g in groups.values(): grow(g)
        if len(left) == n: break
    left = {n for n in left if re.search(PROTO.replace('NAME', n), cur)}
    if cur != L.text: open(p, 'w').write(cur)
    return p, len(names), len(names) - len(left), '\n    '.join([''] + why)


def main():
    av = sys.argv[1:]; jobs = int(av[av.index('--jobs') + 1]) if '--jobs' in av else 6
    if '--jobs' in av: del av[av.index('--jobs'):av.index('--jobs') + 2]
    fs, defs, hdr = tables(); want = [a for a in av if not a.startswith('--')] or fs
    work = []
    for p in want:
        t = strip(open(p, errors='replace').read())
        ns = [n for n in dict.fromkeys(re.findall(r'(?m)^(?:extern )?(?:const |struct |unsigned |signed )*\w[\w ]*[ *]+(\w+)\([^;{}]*\);', t)) if n in hdr and defs.get(n) != p]
        if ns: work.append((p, ns, {n: owner(n, defs, hdr) for n in ns}))
    print(sum(len(w[1]) for w in work), 'prototypes with a header in', len(work), 'files')
    if '--apply' not in sys.argv: return
    tot = 0
    with cf.ProcessPoolExecutor(jobs) as e:
        for p, n, keep, why in e.map(one, sorted(work, key=lambda w: -len(w[1]))):
            tot += keep
            if keep < n or why: print(p[4:], f'{keep}/{n}', why, flush=True)
    print('replaced', tot)


if __name__ == '__main__': main()
