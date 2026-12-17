"""Naming evidence for the generated (`fn_`) functions of one collapsed source file.

  name_bundle.py src/rel/main_rel/sound.c [--max-lines N] [--only fn_1_A,fn_1_B]

For each `fn_*` function the file defines, in file order: its C body (cut at --max-lines, default 60), the
named and unnamed functions it calls, the functions anywhere in src/ that call it (with their file), and the
string literals it uses. Already-named neighbours are listed so new names follow the file's existing scheme.
Feed the result to a person or model; apply the answer with name_apply.py.
"""
import sys, re, json, pathlib, subprocess, collections

FN = re.compile(r'\bfn_[0-9A-Fa-f]+(?:_[0-9A-Fa-f]+)?\b')
IDENT = re.compile(r'\b[A-Za-z_]\w*\b')
KEYWORDS = set('if while for switch return sizeof do else case goto break continue'.split())


def functions(text):
    """(name, start, end) of every top-level function definition, by brace matching."""
    out = []
    i = 0; n = len(text)
    defn = re.compile(r'^[A-Za-z_][^;{}()#=]*?\b([A-Za-z_]\w*)\s*\(([^;{}]*?)\)\s*(?:\n[^{;]*?)?\{', re.M | re.S)
    pos = 0
    while True:
        m = defn.search(text, pos)
        if not m: break
        name = m.group(1)
        if name in KEYWORDS: pos = m.end(); continue
        depth = 0; j = m.end() - 1; in_s = None
        while j < n:
            c = text[j]
            if in_s:
                if c == '\\': j += 2; continue
                if c == in_s: in_s = None
            elif c in '"\'': in_s = c
            elif text.startswith('/*', j):
                j = text.find('*/', j) + 2; continue
            elif text.startswith('//', j):
                j = text.find('\n', j); continue
            elif c == '{': depth += 1
            elif c == '}':
                depth -= 1
                if depth == 0: break
            j += 1
        out.append((name, m.start(), j + 1))
        pos = j + 1
    return out


def callers_index():
    idx = collections.defaultdict(set)
    for p in pathlib.Path('src').rglob('*.c'):
        t = p.read_text(errors='replace')
        for name, s, e in functions(t):
            for callee in set(re.findall(r'\b([A-Za-z_]\w*)\s*\(', t[s:e])):
                if callee != name: idx[callee].add((name, str(p)))
    return idx


def main(argv):
    path = argv[0]
    maxl = int(argv[argv.index('--max-lines') + 1]) if '--max-lines' in argv else 60
    only = set(argv[argv.index('--only') + 1].split(',')) if '--only' in argv else None
    text = pathlib.Path(path).read_text()
    fns = functions(text)
    callers = callers_index()
    named = [n for n, _, _ in fns if not FN.fullmatch(n)]
    print(f'# {path}: {sum(1 for n, _, _ in fns if FN.fullmatch(n))} generated names of {len(fns)} functions')
    print('Named functions in this file:', ', '.join(named) or '(none)')
    print()
    for name, s, e in fns:
        if not FN.fullmatch(name) or (only and name not in only): continue
        body = text[s:e]
        lines = body.split('\n')
        calls = sorted(set(re.findall(r'\b([A-Za-z_]\w*)\s*\(', body)) - {name} - KEYWORDS)
        strings = re.findall(r'"((?:[^"\\]|\\.)*)"', body)
        cs = sorted(callers.get(name, ()))
        print(f'## {name}  ({len(lines)} lines)')
        print('callers:', ', '.join(f'{c}' + ('' if f == path else f' [{pathlib.Path(f).name}]') for c, f in cs) or '-')
        print('calls:', ', '.join(calls) or '-')
        if strings: print('strings:', ' | '.join(strings[:8]))
        print('```c')
        print('\n'.join(lines[:maxl]) + ('\n    /* ... */' if len(lines) > maxl else ''))
        print('```')


if __name__ == '__main__':
    main(sys.argv[1:])
