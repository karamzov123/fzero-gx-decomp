"""Expand macros that only rename one identifier (`#define cur DIG`), and drop empty include-guard blocks.

  expand_aliases.py FILE...     # rewrites FILE where every region's object stays the same

An alias lasts until its #undef, its next #define, or the end of the file. Aliases inside a VERSION or __MWERKS__ branch, the
`*_header_decl` ones (they hide a header's conflicting declaration, which needs a type fix) and NAN/INFINITY stay.
"""
import pathlib, re, sys
sys.path.insert(0, str(pathlib.Path(__file__).parent))
from lab import Lab
import ptr_casts

R = ('GFZE01', 'GFZP01', 'GFZJ01')


def code(t, f):
    """apply f outside comments, strings and the #undef/#define lines of other macros"""
    return re.sub(r'(/\*.*?\*/|//[^\n]*|"(?:\\.|[^"\\\n])*")|((?:(?!/\*|//|").)+)', lambda m: m[1] or f(m[2]), t, flags=re.S)


def step(t, skip):
    for m in re.finditer(r'^#define (\w+)[ \t]+([A-Za-z_]\w*)[ \t]*(?:/\*[^\n]*\*/)?[ \t]*\n', t, re.M):
        a, b = m[1], m[2]
        before = t[:m.start()]
        depth = len(re.findall(r'^#\s*if', before, re.M)) - len(re.findall(r'^#\s*endif', before, re.M))
        if (a, b, m.start()) in skip or b.endswith('_header_decl') or a in ('NAN', 'INFINITY') or depth: continue
        e = re.compile(r'^#(undef|define) ' + a + r'\b[^\n]*\n', re.M).search(t, m.end())
        end = e.start() if e else len(t)
        tail = t[e.end():] if e and e[1] == 'undef' else t[end:]
        body = code(t[m.end():end], lambda s: re.sub(r'(?<![\w.])(?<!->)' + a + r'\b', b, s))
        return (a, b, m.start()), t[:m.start()] + body + tail
    return None, None


def main():
    for p in sys.argv[1:]:
        L = Lab(p, R, True, rev='HEAD'); t = old = open(p).read(); skip = set(); n = []
        x = re.sub(r'#ifndef (\w+)\n\s*#define \1\n\s*#endif\n+', '', t)
        if x != t and L.try_(x) == 'SAME' and not ptr_casts.host(p, x): t = x; n.append('empty guards')
        while True:
            k, x = step(t, skip)
            if k is None: break
            r = L.try_(x)
            if r == 'SAME' and not ptr_casts.host(p, x): t = x; n.append(k[0]); skip = {s for s in skip if s[2] < k[2]}
            else: skip.add(k); print('  kept', p, k[:2], r[:80].replace('\n', ' '))
        if t != old: open(p, 'w').write(t)
        print(p, len(n), n[:12])


if __name__ == '__main__': main()
