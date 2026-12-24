"""for_loops.py FILE...: writes counted while loops as for loops.

`i = 0; while (i < n) { ...; i++; }` becomes `for (i = 0; i < n; i++) { ... }`; increments at the end of the body go into
the header (at most two). A loop that contains `continue` is left alone. Kept only where the object code is the same in
all three regions.
"""
import re
import sys

sys.path.insert(0, 'tools/consolidate')
from lab import Lab

R = ('GFZE01', 'GFZP01', 'GFZJ01')
INC = re.compile(r'^\s*((\w+)(?:\+\+|--| [+-]= [\w.]+));$')


def close(lines, i):
    """Index of the line that closes the brace opened at the end of line i."""
    d = 0
    for k in range(i, len(lines)):
        c = re.sub(r'"(\\.|[^"\\])*"|\'(\\.|[^\'\\])*\'|/\*.*?\*/|//.*', '', lines[k])
        d += c.count('{') - c.count('}')
        if d == 0 and k > i:
            return k
        if d < 0:
            return None
    return None


def loops(lines):
    """(line numbers to delete, {line: new text}) for every loop that can change."""
    for w, l in enumerate(lines):
        m = re.match(r'^(\s*)while ?\((.*)\) ?\{\s*$', l)
        if not m:
            continue
        e = close(lines, w)
        if e is None or lines[e].strip() != '}':
            continue
        body = lines[w + 1:e]
        if any(re.search(r'\bcontinue\b|^\s*#', x) for x in body):
            continue
        k = e - 1; inc = []
        while k > w and (INC.match(lines[k]) or not lines[k].strip()):
            if lines[k].strip():
                inc.append((k, INC.match(lines[k])))
            k -= 1
        inc.reverse()
        own = [x for x in inc if re.search(r'\b' + x[1][2] + r'\b', m[2])]
        if not own:
            continue
        v = own[0][1][2]; start = None
        for q in range(w - 1, max(-1, w - 5), -1):
            if not re.match(r'^\s*[\w.\->\[\]]+ = [^;{}]*;$', lines[q]):
                break
            if re.match(r'^\s*' + v + ' = ', lines[q]):
                start = q; break
        if start is None:
            continue
        if any(re.search(r'\b' + v + r'\b', lines[q]) for q in range(start + 1, w)):
            continue
        init = lines[start].strip()[:-1]
        for take in ([own[0]], inc[:2] if len(inc) <= 2 else None):
            if take is None or own[0] not in take:
                continue
            head = f"{m[1]}for ({init}; {m[2]}; {', '.join(x[1][1] for x in take)}) {{"
            if len(head) < 121:
                yield (start, w), [start] + [x[0] for x in take], {w: head}


def apply(lines, d, r):
    return '\n'.join(r.get(i, l) for i, l in enumerate(lines) if i not in d)


def run(path):
    L = Lab(path, R[:1]); full = Lab(path, R); t = L.text; n = 0; bad = set(); total = 0
    while True:
        lines = t.split('\n'); c = {}
        for key, d, r in loops(lines):
            k = (lines[key[1]], r[key[1]], '\n'.join(lines[key[1]:key[1] + 4]))
            if k not in bad:
                c[k] = apply(lines, d, r)
        if not c:
            break
        res = dict(L.run(c, quiet=True)); good = [k for k in c if res[k] == 'SAME' and full.try_(c[k]) == 'SAME']
        bad |= set(c) - set(good)
        if good:
            k = max(good, key=lambda k: len(k[1])); t = c[k]; n += 1
    if n:
        open(path, 'w').write(t)
    if n or bad:
        print(path, n, 'loops changed,', len({b[2] for b in bad}), 'left', flush=True)


if __name__ == '__main__':
    for p in sys.argv[1:]:
        try:
            run(p)
        except Exception as e:
            print(p, 'SKIPPED:', type(e).__name__, str(e)[:80], flush=True)
