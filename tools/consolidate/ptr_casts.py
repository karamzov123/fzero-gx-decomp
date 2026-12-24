"""ptr_casts.py FILE...: removes every pointer cast the compiler does not need.

Tries all of a file's pointer casts at once and halves the set where that fails, so the cost follows the
casts that must stay. `(T *)(&x)` also loses its brackets. A removal stays only when the file compiles to
the same object in all three regions, and without host C11 errors. Casts of whole functions, of integers and in macros are skipped.
"""
import os
import re
import subprocess
import sys
import tempfile

sys.path.insert(0, 'tools/consolidate')
from lab import Lab

R = ('GFZE01', 'GFZP01', 'GFZJ01')
CAST = re.compile(r'(?<![\w)\]])\((?:const )?(?:struct )?(?!intptr_t|uintptr_t)[A-Za-z_]\w*(?: const)? ?\*+\)\s*(?=[&A-Za-z_("])')


def spots(t):
    """[(start, end, replacement)] of removable casts, macros and comments left out."""
    out, macro, pos = [], False, 0
    notes = [m.span() for m in re.finditer(r'(?s)/\*.*?\*/|//[^\n]*', t)]
    for l in t.split('\n'):
        skip = macro or l.lstrip().startswith('#')
        macro = skip and l.endswith('\\')
        if not skip:
            for m in CAST.finditer(l):
                after = l[m.end():]
                if re.match(r'(?:\w+\s*)?\((?:u?intptr_t|u32|s32|void)\b', after) or re.match(r'0\b', after):
                    continue
                b = re.match(r'\((&?[\w.\[\]>-]+)\)', after)
                if b and not l[:m.start()].rstrip().endswith('*'):
                    out.append((pos + m.start(), pos + m.end() + b.end(), b[1]))
                else:
                    out.append((pos + m.start(), pos + m.end(), ''))
        pos += len(l) + 1
    return [s for s in out if not any(a <= s[0] < b for a, b in notes)]


def cut(t, s):
    for a, b, n in sorted(s, reverse=True):
        t = t[:a] + n + t[b:]
    return t


def host(path, t):
    """Number of errors a C11 host compiler reports; casts of its #ifndef __MWERKS__ branches count too."""
    with tempfile.NamedTemporaryFile('w', suffix='.c', dir=os.path.dirname(path)) as f:
        f.write(t); f.flush()
        r = subprocess.run(['gcc', '-std=c11', '-fsyntax-only', '-DBUILD_VERSION=0', '-DVERSION_GFZE01', '-Iinclude',
                            '-Ibuild/r2/GFZE01/build/GFZE01/include', '-Ibuild/hostc', f.name], capture_output=True, text=True)
    return r.stderr.count(' error:')


def run(path):
    one, full = Lab(path, R[:1]), Lab(path, R)
    t = one.text; todo = spots(t); keep = []; tries = 0

    def grow(group):
        nonlocal keep, tries
        if not group:
            return
        tries += 1
        if one.try_(cut(t, keep + group)) == 'SAME':
            keep = keep + group
        elif len(group) > 1:
            h = len(group) // 2
            grow(group[:h]); grow(group[h:])

    for i in range(0, len(todo), 32):
        grow(todo[i:i + 32])
    if keep and full.try_(cut(t, keep)) != 'SAME':
        good = []
        for i in range(0, len(keep), 16):
            g = keep[i:i + 16]
            if full.try_(cut(t, good + g)) == 'SAME':
                good += g
            else:
                for c in g:
                    if full.try_(cut(t, good + [c])) == 'SAME':
                        good.append(c)
        keep = good
    if keep and host(path, cut(t, keep)):
        good = []
        for i in range(0, len(keep), 8):
            g = keep[i:i + 8]
            good += g if not host(path, cut(t, good + g)) else [c for c in g if not host(path, cut(t, good + [c]))]
        while good and host(path, cut(t, good)):
            good.pop()
        keep = good if good and full.try_(cut(t, good)) == 'SAME' else []
    if keep:
        x = re.sub(r'(?<![\w)\]])\((\w+)\)(?=->|\.\w|\[)', r'\1', cut(t, keep))  # (obj)->field
        open(path, 'w').write(x if full.try_(x) == 'SAME' and not host(path, x) else cut(t, keep))
    print(path, len(todo), 'casts,', len(keep), 'removed in', tries, 'tries', flush=True)


if __name__ == '__main__':
    for p in sys.argv[1:]:
        try:
            run(p)
        except Exception as e:
            print(p, 'SKIPPED:', type(e).__name__, str(e)[:80], flush=True)
