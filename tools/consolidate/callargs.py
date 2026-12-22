#!/usr/bin/env python3
"""List calls whose arguments do not agree with the function's definition in another file.

On PowerPC a wrapper written `void f(void) { g(); }` still passes f's register arguments on to g, so it matches
retail; on any other platform the arguments are lost. Each file is preprocessed for the host, then every call is
compared with the definition's parameter count.

  callargs.py [--version GFZE01] [--extra] [--void] [--summary]

  --extra    also list calls that pass more arguments than the definition takes
  --void     also list calls whose result is used although the function is defined void
  --summary  counts only
"""
import argparse, collections, concurrent.futures, pathlib, re, subprocess, sys

ROOT = pathlib.Path(__file__).resolve().parents[2]
BUILD = {'GFZE01': 0, 'GFZP01': 1, 'GFZJ01': 2}
KEYWORDS = {'if', 'while', 'for', 'switch', 'return', 'sizeof', 'else', 'do', 'case', 'defined', '__attribute__',
            '__typeof__', '__asm__', 'asm', '_Alignof', '_Static_assert', '__builtin_offsetof', '__declspec'}
IDENT = re.compile(r'[A-Za-z_]\w*')


def preprocess(path, version):
    r = subprocess.run(['gcc', '-E', '-std=c11', f'-DBUILD_VERSION={BUILD[version]}', f'-DVERSION_{version}', '-Iinclude',
                        f'-Ibuild/{version}/include', path], capture_output=True, text=True, cwd=ROOT)
    return r.stdout


def blank_strings(t):
    return re.sub(r'"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])+\'', lambda m: 'S' * len(m[0]), t)


def match_paren(t, i):
    d = 0
    for k in range(i, len(t)):
        c = t[k]
        if c in '([{': d += 1
        elif c in ')]}':
            d -= 1
            if not d: return k
    return -1


def split_args(s):
    out, d, cur = [], 0, ''
    for c in s:
        if c in '([{': d += 1
        elif c in ')]}': d -= 1
        if c == ',' and not d: out.append(cur); cur = ''
        else: cur += c
    if cur.strip() or out: out.append(cur)
    return [a.strip() for a in out]


def scan(path, version):
    """definitions {name: (count or -1 variadic, static, void)}, calls [(name, count, line, used)]"""
    raw = preprocess(path, version)
    line, own, src, text = 0, True, [], []
    for l in raw.split('\n'):
        m = re.match(r'# (\d+) "([^"]*)"', l)
        if m: line, own = int(m[1]), m[2] == path; continue
        text.append(blank_strings(l)); src.append(line if own else 0); line += 1
    t = '\n'.join(text)
    starts = [0]
    for l in text: starts.append(starts[-1] + len(l) + 1)
    import bisect
    where = lambda p: src[min(bisect.bisect_right(starts, p) - 1, len(src) - 1)]
    defs, calls, depth, i, last = {}, [], 0, 0, 0
    body_params = set()
    # function pointer variables: assigned somewhere, or declared as (*name)(...)
    variables = set(re.findall(r'\b([A-Za-z_]\w*)\s*=[^=]', t)) | set(re.findall(r'\(\*(\w+)\)\s*\(', t))
    for m in re.finditer(r'[{};]|[A-Za-z_]\w*(?=\s*\()', t):
        w = m[0]
        if w == '{': depth += 1; last = m.end(); continue
        if w == '}': depth -= 1; last = m.end(); continue
        if w == ';': last = m.end() if not depth else last; continue
        if w in KEYWORDS: continue
        o = t.index('(', m.end()); c = match_paren(t, o)
        if c < 0: continue
        args = split_args(t[o + 1:c])
        if depth == 0:
            rest = t[c + 1:c + 400].lstrip()
            head = t[last:m.start()]
            if head.strip() and '(' not in head and '=' not in head:
                body_params = set(IDENT.findall(t[o:c])) if rest.startswith('{') else body_params
                knr = re.match(r'(?:[A-Za-z_][\w \t\n*\[\],]*;\s*)+\{', rest) if not rest.startswith('{') else None
                if rest.startswith('{') or knr:
                    n = 0 if args in ([], ['void']) else -1 if args[-1] == '...' else len(args)
                    h = head.split()
                    defs[w] = (n, 'static' in h, 'void' in h and '*' not in head)
            continue
        if w in body_params or w in variables: continue
        before = t[max(0, m.start() - 40):m.start()].rstrip()
        if before.endswith(('.', '->')): continue
        prev = re.search(r'([A-Za-z_]\w*|\*)$', before)
        if prev and prev[1] not in ('return', 'else', 'do', 'case', '*'): continue  # a local declaration
        used = not re.search(r'[;{}:)]$|\belse$|\bdo$', before) if before else False
        calls.append((w, len(args), where(m.start()), used))
    return path, defs, calls


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--version', default='GFZE01', choices=BUILD)
    ap.add_argument('--extra', action='store_true'); ap.add_argument('--void', action='store_true')
    ap.add_argument('--summary', action='store_true')
    a = ap.parse_args()
    files = sorted(str(p.relative_to(ROOT)) for p in (ROOT / 'src').rglob('*.c'))
    with concurrent.futures.ProcessPoolExecutor() as ex:
        res = list(ex.map(scan, files, [a.version] * len(files), chunksize=8))
    glob = collections.defaultdict(list)
    for path, defs, _ in res:
        for n, (k, st, v) in defs.items():
            if not st: glob[n].append((path, k, v))
    count = collections.Counter()
    for path, defs, calls in res:
        for name, n, line, used in calls:
            if name in defs: k, _, v = defs[name]; home = path
            elif len(glob.get(name, ())) == 1: home, k, v = glob[name][0]
            else: continue
            kind = None
            if k >= 0 and n < k: kind = 'lost'
            elif k >= 0 and n > k and a.extra: kind = 'extra'
            elif v and used and a.void: kind = 'void'
            if not kind: continue
            count[kind] += 1
            if not a.summary: print(f'{kind} {path}:{line} {name} {n}/{k} <- {home}')
    print(' '.join(f'{k} {count[k]}' for k in ('lost', 'extra', 'void') if count[k] or k == 'lost'))


if __name__ == '__main__':
    sys.exit(main())
