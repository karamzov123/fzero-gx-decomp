"""Replace prototypes written by hand in C files with the header that declares the function.

  use_headers.py [--apply] [--jobs N] [FILE...]     # default: every C file

A prototype goes when the file can include the header and every region's object stays the same and the host compiler accepts
the file. What stays is evidence: the caller was compiled with another prototype (PLATFORM_BOUNDARY.md) or passes another type.
Without --apply it only counts.
"""
import collections, concurrent.futures as cf, os, pathlib, re, subprocess, sys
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


def one(a):
    p, names, own = a
    from lab import Lab
    import ptr_casts
    try: L = Lab(p, R, True)
    except Exception as e: return p, len(names), [], 'baseline ' + repr(e)[:80]
    t = L.text; keep = []

    def ok(ns):
        x = rewrite(t, ns, own)
        return L.try_(x) == 'SAME' and not ptr_casts.host(p, x)

    def grow(g):
        if not g: return
        if ok(keep + g): keep.extend(g)
        elif len(g) > 1:
            h = len(g) // 2; grow(g[:h]); grow(g[h:])
    groups = collections.defaultdict(list)  # one header at a time: including it settles all of its functions
    for n in names: groups[own[n]].append(n)
    bad = []
    for h, g in groups.items():
        if ok(keep + g): keep.extend(g)
        else: bad.append((h, g))
    for h, g in list(bad):  # a header may need another one of the file's
        if ok(keep + g): keep.extend(g); bad.remove((h, g))
    if bad and all(ok(keep + g) is False for h, g in bad) and len(bad) > 1:
        for i in range(len(bad)):
            for j in range(i):
                g = [n for n in bad[i][1] + bad[j][1] if n not in keep]
                if g and ok(keep + g): keep.extend(g)
    for h, g in bad:
        if len(g) > 1 and not set(g) & set(keep): grow(g)
    if keep: open(p, 'w').write(rewrite(t, keep, own))
    return p, len(names), keep, ' '.join(os.path.basename(h) for h, g in bad if not set(g) <= set(keep))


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
            tot += len(keep)
            if len(keep) < n or why: print(p[4:], f'{len(keep)}/{n}', why, flush=True)
    print('replaced', tot)


if __name__ == '__main__': main()
