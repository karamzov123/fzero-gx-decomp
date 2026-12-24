"""Replace private copies of a type by the shared one.

  share_types.py LIST [--jobs N]     each line of LIST: file.c  PrivateName  SharedName  header/that/declares/it.h

A copy goes when the file keeps its objects in all regions without it and still passes the C11 host check. A type that no header
declares yet must be put into one first. The file keeps everything else, also a private type of that name with other fields.
"""
import collections, concurrent.futures as cf, pathlib, re, sys
sys.path[:0] = [str(pathlib.Path(__file__).parent), 'tools']
import use_headers as H
from lab import Lab


def one(a):
    f, todo = a; out = []
    try: L = Lab(f, H.R, True)
    except AssertionError: return f, ['no baseline']
    cur = L.text
    for old, new, h in todo:
        x = H.undeclare(cur, old)
        if x is None: out.append(f'{old}: not found'); continue
        if old != new:
            if re.search(r'\b' + new + r'\b(?=\s*[({;,=])', x) and re.search(r'(?m)^\} ' + new + ';', x): out.append(f'{old}: the file has another {new}'); continue
            x = re.sub(r'\b(?:struct )?' + old + r'\b', new, x)
        if f'"{h}"' not in x: k = re.search(r'(?m)^#include ', x); k = k.start() if k else 0; x = x[:k] + f'#include "{h}"\n' + x[k:]
        for _ in range(8):  # the header may bring more of the file's private declarations
            es = H.errors(f, x)
            bad = {m[1] for e in es for m in [re.match(r"(?:conflicting types for|redefinition of|redeclaration of) ‘(?:struct |union |enum )?(\w+)’", e)] if m}
            y = x
            for n in bad: y = H.undeclare(y, n) or y
            if y == x: break
            x = y
        r = es[0] if es else L.try_(x)
        if r == 'SAME': cur = x; out.append(f'{old} -> {new}: done')
        else: out.append(f'{old} -> {new}: {r[:110]}')
    if cur != L.text: open(f, 'w').write(cur)
    return f, out


def main():
    jobs = int(sys.argv[sys.argv.index('--jobs') + 1]) if '--jobs' in sys.argv else 12; todo = collections.defaultdict(list)
    for l in open(sys.argv[1]):
        if l.split() and l[0] != '#': f, *r = l.split(); todo['src/' + f if not f.startswith('src/') else f].append(r)
    with cf.ProcessPoolExecutor(jobs) as e:
        for f, out in e.map(one, todo.items()):
            for o in out: print(f[4:], o, flush=True)


if __name__ == '__main__': main()
