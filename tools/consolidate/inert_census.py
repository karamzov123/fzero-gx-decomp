"""Find code that computes nothing the program uses, and measure whether it steers the compiler.

  uv run --no-project --with libclang python tools/consolidate/inert_census.py [--write] [--json OUT] [FILE ...]

Sites: locals that are never read (the declaration and every assignment to them), and dead stores reported by clang's
analyzer to locals that are read elsewhere. The sites are removed (side effects of the stored expression stay), halving
the set until each one that matters stands alone, and the file is compiled for all three regions with that region's build flags, in build/r2/<region> (made by
build/gate.sh; gate first, so those checkouts hold this tree's headers).

  inert    every object is identical without it: a leftover; --write deletes it
  steers   some object changes: a compiler-diff device unless the original plausibly had it; the word counts say by
           how much, per region and function

Dead code can be original (an unused result, an SDK local), so 'steers' is a review queue, not a verdict."""
import sys, json, re, shlex, subprocess, tempfile, pathlib, concurrent.futures as cf, multiprocessing as mp
sys.path[:0] = ['tools/consolidate', 'tools']
import devprobe as d, pragma_prune as pp, objsig
REG = ('GFZE01', 'GFZP01', 'GFZJ01')
ROOT = pathlib.Path.cwd()
def _region_root(v):
    r2 = ROOT / f'build/r2/{v}'
    if (r2 / 'build.ninja').exists():
        return r2
    if (ROOT / f'build/{v}/build.ninja').exists():
        return ROOT / f'build/{v}'
    if v == 'GFZE01' and (ROOT / 'build.ninja').exists():
        return ROOT
    return None


HOST = ['-std=c11', '-DBUILD_VERSION=0', '-DVERSION_GFZE01', '-Iinclude',
        '-Ibuild/r2/GFZE01/build/GFZE01/include' if (ROOT / 'build/r2/GFZE01/build/GFZE01/include').exists() else '-Ibuild/GFZE01/include',
        '-Ibuild/hostc', '-ffreestanding', '-w']


def profiles():
    """{region: {ninja input: (compiler, flags)}} from the region checkouts."""
    out = {}
    for v in REG:
        root = _region_root(v)
        if root is None:
            out[v] = {}
            continue
        txt = (root / 'build.ninja').read_text().replace('$\n', '')
        res = {}
        for st in re.split(r'\n(?=build )', txt):
            m = re.match(r'build (.*?):\s+(mwcc\w*)\s(.*?)(?:\||\n)', st)
            if not m: continue
            kv = dict(re.findall(r'\n\s+(\w+) = (.*)', st))
            for i in m.group(3).split():
                if i.endswith('.c'): res[i] = (kv.get('mw_version'), kv.get('cflags'))
        out[v] = res
    return out


class Unit:
    """One source file: compile a text for every region that builds it, and compare with the current text."""
    def __init__(self, path, units, prof):
        self.path = path
        us = [u for u in pp.units_of(path, units)]
        self.u = us[0] if us else None
        self.p = {}
        self.first = []  # flags before the unit's own, e.g. another include directory
        if self.u:
            for v in REG:
                k = f"build/{v}/gen/{self.u['source']}" if self.u.get('tu') else f"src/{self.u['source']}"
                if k in prof[v]: self.p[v] = prof[v][k]

    def compile(self, text, td, base=None):
        """{region: signature}; with base, stop at the first region that differs."""
        out = {}
        code = pp.gen(self.u, text)
        for v, (mv, fl) in self.p.items():
            cp = pathlib.Path(td) / f'{v}.c'; op = pathlib.Path(td) / f'{v}.o'
            cp.write_text(code, errors='surrogateescape')
            if op.exists(): op.unlink()
            r = subprocess.run(['build/tools/wibo', f'build/compilers/{mv}/mwcceppc.exe'] + self.first + shlex.split(fl) +
                               ['-c', str(cp), '-o', str(op)], capture_output=True, text=True, errors='replace',
                               cwd=_region_root(v) or ROOT)
            out[v] = objsig.sig(op) if r.returncode == 0 and op.exists() else None
            if base and (out[v] is None or objsig.canon(out[v])[0] != objsig.canon(base[v])[0]): break
        return out


def funcs(sg):
    t = sg['sections'].get('.text', b'')
    return {n: t[v:v + sz] for n, s, v, sz, _ in sg['defs'] if s == '.text' and sz}


def compare(a, b):
    """'' when equal in every region, else a short text of what changed."""
    out = []
    for v in b:
        if b[v] is None: return 'does not compile'
        if objsig.canon(a[v])[0] == objsig.canon(b[v])[0]: continue
        fa, fb = funcs(a[v]), funcs(b[v]); w = []
        for n in fa:
            if fa[n] == fb.get(n): continue
            x, y = fa[n], fb.get(n, b'')
            w.append(f'{n} ' + (f'size{len(y) - len(x):+d}' if len(x) != len(y) else
                                f'{sum(x[i:i + 4] != y[i:i + 4] for i in range(0, len(x), 4))} words'))
        out.append(f"{v[3:5]}: " + (', '.join(w[:3]) if w else 'data or relocations'))
    return '; '.join(out)


class Kept(Exception):
    """The stored expression is code retail runs and not a plain call: the named result stays."""


def sites(path):
    """[(line, name, kind, [(start, end, replacement)])] over the file's bytes."""
    import clang.cindex as ci
    K = ci.CursorKind
    src = pathlib.Path(path).read_bytes()
    tu = ci.Index.create().parse(path, args=HOST)
    an = subprocess.run(['clang', *HOST, '--analyze', '-Xclang', '-analyzer-checker=deadcode.DeadStores', '--analyzer-output',
                         'text', '-Xclang', '-Wno-everything', '-o', '/dev/null', path], capture_output=True, text=True).stderr
    dead = {(int(a), int(b)) for a, b in re.findall(rf'^{re.escape(path)}:(\d+):(\d+): warning: (?:Although|Value)', an, re.M)}
    out = []

    def off(c): return c.extent.start.offset, c.extent.end.offset
    def text(c): a, b = off(c); return src[a:b]
    def infile(c): return c.location.file and c.location.file.name == path
    def effects(c):
        for x in c.walk_preorder():
            if x.kind in (K.CALL_EXPR, K.COMPOUND_ASSIGNMENT_OPERATOR): return True
            if x.kind == K.BINARY_OPERATOR and is_assign(x): return True
            if x.kind == K.UNARY_OPERATOR and re.search(rb'\+\+|--', text(x)): return True
            if x.kind == K.UNEXPOSED_EXPR and b'asm' in text(x): return True
        return False
    def is_assign(c):
        k = list(c.get_children())
        if len(k) != 2: return False
        return bool(re.match(rb'\s*=[^=]', src[k[0].extent.end.offset:k[1].extent.start.offset].rstrip(b'( \t\n') + b' ')) \
            or src[k[0].extent.end.offset:k[1].extent.start.offset].strip() == b'='
    def strip(c):
        while c.kind in (K.PAREN_EXPR, K.UNEXPOSED_EXPR):
            k = list(c.get_children())
            if len(k) != 1: break
            c = k[0]
        return c

    for fn in tu.cursor.get_children():
        if fn.kind != K.FUNCTION_DECL or not fn.is_definition() or not infile(fn): continue
        vars_, reads, writes, parents = {}, {}, {}, {}
        body = [c for c in fn.get_children() if c.kind == K.COMPOUND_STMT]
        if not body: continue
        def walk(c, par):
            for x in c.get_children():
                parents[x.hash] = c
                if x.kind == K.VAR_DECL: vars_[x.hash] = (x, c)
                lhs = None
                if x.kind == K.BINARY_OPERATOR and is_assign(x):
                    k = list(x.get_children()); l = strip(k[0])
                    if l.kind == K.DECL_REF_EXPR and l.referenced is not None:
                        lhs = l; writes.setdefault(l.referenced.hash, []).append((x, k[1], c))
                        walk_skip.add(l.hash)
                if x.kind == K.DECL_REF_EXPR and x.referenced is not None and x.hash not in walk_skip:
                    reads.setdefault(x.referenced.hash, []).append(x)
                walk(x, c)
        walk_skip = set(); walk(body[0], None)

        def stmt_end(e):
            m = re.match(rb'\s*;', src[e:e + 40]); return e + m.end() if m else None
        def line_span(a, b):
            """Widen to the whole line when nothing else is on it (a trailing comment goes too)."""
            s = src.rfind(b'\n', 0, a) + 1; e = src.find(b'\n', b)
            if src[s:a].strip() == b'' and re.fullmatch(rb'\s*(/\*[^\n]*\*/|//[^\n]*)?\s*', src[b:e]): return s, e + 1
            return a, b
        def drop(w):
            """Edit that removes one assignment and keeps the stored expression's effects."""
            x, rhs, par = w; a, b = off(x); keep = effects(rhs)
            if par.kind in (K.COMPOUND_STMT, K.CASE_STMT, K.DEFAULT_STMT) and stmt_end(b):
                if keep:
                    if strip(rhs).kind != K.CALL_EXPR or re.match(rb'[A-Z0-9_]+\(', text(rhs)): raise Kept
                    return (a, b, text(rhs))
                if par.kind == K.COMPOUND_STMT: return (*line_span(a, stmt_end(b)), b'')
                return (a, b, b'')
            if par.kind == K.PAREN_EXPR:
                if strip(rhs).kind in (K.CALL_EXPR, K.DECL_REF_EXPR, K.MEMBER_REF_EXPR): return (*off(par), text(rhs))
                return (a, b, text(rhs))
            return (a, b, b'(' + text(rhs) + b')')

        by_decl = {}
        for h, (v, c) in vars_.items(): by_decl.setdefault(c.hash, []).append(v)
        for h, (v, par) in vars_.items():
            if v.storage_class == ci.StorageClass.STATIC or not infile(v): continue
            line = v.location.line
            if h not in reads:                                  # never read: remove the variable
                try: ed = [drop(w) for w in writes.get(h, [])]
                except Kept: continue
                a, b = off(par); sib = by_decl[par.hash]
                init = [k for k in v.get_children() if k.kind.is_expression()]
                has_init = b'=' in text(v)
                if has_init and init and effects(init[-1]):
                    if len(sib) != 1 or strip(init[-1]).kind != K.CALL_EXPR: continue
                    ed.append((a, b, text(init[-1]) + b';'))
                elif len(sib) == 1: ed.append((*line_span(a, b), b''))
                else:
                    i = [s.hash for s in sib].index(h); va, vb = off(v)
                    if i: ed.append((off(sib[i - 1])[1], vb, b''))
                    else:
                        nx = sib[1]
                        comma = src.find(b',', vb)
                        name = src.find(v.spelling.encode(), va)
                        end = comma + 1 + len(src[comma + 1:off(nx)[1]]) - len(src[comma + 1:off(nx)[1]].lstrip())
                        ed.append((src.find(b'*', va) if b'*' in src[va:name] else name, end, b''))
                out.append((line, f'{fn.spelling}:{v.spelling}', 'unread', ed))
            else:                                               # read somewhere, but this store is dead
                for w in writes.get(h, []):
                    x, rhs, p = w
                    rng = range(x.extent.start.line, x.extent.end.line + 1)
                    if any(l in rng and (l, c_) in dead and (l, c_) in {(x.extent.start.line, x.extent.start.column),
                            (rhs.extent.start.line, rhs.extent.start.column)} for l, c_ in dead):
                        try: out.append((x.extent.start.line, f'{fn.spelling}:{v.spelling}', 'dead store', [drop(w)]))
                        except Kept: pass
                init = [k for k in v.get_children() if k.kind.is_expression()]
                if init and b'=' in text(v) and (v.location.line, v.location.column) in dead and not effects(init[-1]):
                    e = off(v)[1]; s = src.find(b'=', src.find(v.spelling.encode(), off(v)[0]))
                    out.append((line, f'{fn.spelling}:{v.spelling}', 'dead store', [(src[:s].rstrip().__len__(), e, b'')]))
    return src, sorted(out, key=lambda s: s[0])


def apply(src, edits):
    es = sorted(set(edits), key=lambda e: e[0], reverse=True)
    for i in range(len(es) - 1):
        if es[i + 1][1] > es[i][0]: return None               # overlapping
    for a, b, r in es: src = src[:a] + r + src[b:]
    return src


def dec(b): return b.decode('utf-8', 'surrogateescape')


def scan(arg):
    """Sites of one file and the objects of its current text."""
    path, units, prof = arg
    try: src, ss = sites(path)
    except Exception as e: return path, None, [(0, '?', 'parse', repr(e))], None
    if not ss: return path, None, [], None
    U = Unit(path, units, prof)
    if not U.p: return path, None, [(s[0], s[1], s[2], 'no unit') for s in ss], None
    with tempfile.TemporaryDirectory() as td: base = U.compile(dec(src), td)
    if None in base.values(): return path, None, [(0, '?', 'base', 'does not compile')], None
    return path, (src, U, base), ss, None


def one(src, U, base, edits):
    t = apply(src, edits)
    if t is None: return 'overlap'
    with tempfile.TemporaryDirectory() as td: return compare(base, U.compile(dec(t), td, base))


def bisect(arg):
    """Largest set of sites (halving, so one compile settles a file with only leftovers) that can go together."""
    path, (src, U, base), ss, write = arg
    kept, res = [], []
    def go(part):
        ed = [e for s in part for e in s[3]]
        r = one(src, U, base, kept + ed)
        if not r or len(part) == 1:
            if not r: kept.extend(ed)
            res.extend((path, s[0], s[1], s[2], r) for s in part); return
        m = len(part) // 2; go(part[:m]); go(part[m:])
    go(ss)
    if write and kept: pathlib.Path(path).write_bytes(apply(src, kept))
    return res


def main():
    a = sys.argv[1:]; js = a[a.index('--json') + 1] if '--json' in a else None
    files = [x for x in a if x.endswith('.c')] or subprocess.run(['git', 'ls-files', 'src/*.c'], capture_output=True,
                                                                text=True).stdout.split()
    units = json.load(open('config/GFZE01/units.json')); prof = profiles(); all_ = []; sub = []
    with cf.ProcessPoolExecutor(20, mp_context=mp.get_context('fork')) as ex:
        for j in cf.as_completed([ex.submit(scan, (f, units, prof)) for f in files]):
            path, st, ss, _ = j.result()
            if st is None: all_ += [(path, *s) for s in ss]; continue
            fns = {}
            for s in ss: fns.setdefault(s[1].split(':')[0], []).append(s)
            # without --write each function is its own task; with it a file has one writer
            for g in ([ss] if '--write' in a else fns.values()):
                sub.append(ex.submit(bisect, (path, st, g, '--write' in a)))
        for j in cf.as_completed(sub): all_ += j.result()
    for path, ln, name, kind, r in sorted(all_):
        print(f"{'inert ' if not r else 'steers'} {path}:{ln} {name} [{kind}] {r}")
    n = sum(not r[4] for r in all_)
    print(f'{len(all_)} sites: {n} inert, {len(all_) - n} change an object')
    if js: json.dump(sorted(all_), open(js, 'w'), indent=1)


if __name__ == '__main__': main()
