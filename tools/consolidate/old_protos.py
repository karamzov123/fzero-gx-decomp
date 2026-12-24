"""Give `extern T f();` declarations the parameters of the definition (R6).

  old_protos.py [--apply] [FILE ...]

Without parameters neither compiler checks the arguments of a call, so a wrong one stays hidden. Each declaration is
replaced on its own by the definition's prototype and kept when the object is identical in the three regions and the host
C11 check reports no errors. What it prints as left needs a look: the calls contradict the definition.
"""
import pathlib, re, subprocess, sys
sys.path.insert(0, 'tools/consolidate')
from lab import Lab
from ptr_casts import host

R = ('GFZE01', 'GFZP01', 'GFZJ01')
DECL = re.compile(r'(?m)^([ \t]*)extern ([^()\n;]*?)\b(\w+)\(\);([^\n]*)$')

def definitions():
    out = {}
    for p in subprocess.run("git ls-files 'src/*.c'", shell=True, capture_output=True, text=True).stdout.split():
        t = open(p, errors='ignore').read()
        for m in re.finditer(r'(?m)^(?!extern|typedef|#|static|return|else)((?:\w+[ \t]+)*\w+[ \t]*\**[ \t]*)\b(\w+)\(([^;{}()]*(?:\([^()]*\)[^;{}()]*)*)\)[ \t]*\n?\{', t):
            out.setdefault(m[2], []).append((p, m[1].strip(), re.sub(r'\s+', ' ', re.sub(r'(?s)/\*.*?\*/|//[^\n]*', '', m[3])).strip()))
    return out

def main():
    a = sys.argv[1:]; apply = '--apply' in a; files = [x for x in a if not x.startswith('--')]
    D = definitions(); done = left = 0
    if not files:
        files = subprocess.run(['git', 'grep', '-lE', r'^[ \t]*extern [^()]*\(\);', '--', 'src/*.c'], capture_output=True, text=True).stdout.split()
    for p in files:
        L = Lab(p, R); t = L.text; pos = 0
        while m := DECL.search(t, pos):
            pos = m.end(); mod = p.split('/')[2]
            c = [d for d in D.get(m[3], []) if d[0].split('/')[2] == mod] or [d for d in D.get(m[3], []) if '/main_rel/' in d[0] or '/dol/' in d[0]]
            why = 'no single definition'
            if len(c) == 1:
                args = c[0][2] or 'void'
                sep = '' if m[2].rstrip().endswith('*') else ' '
                for ret in dict.fromkeys((c[0][1], m[2].strip())):
                    new = f"{m[1]}extern {ret}{'' if ret.endswith('*') else ' '}{m[3]}({args});{m[4]}"
                    x = t[:m.start()] + new + t[m.end():]
                    try: r = L.try_(x)
                    except Exception as e: r = repr(e)[:80]
                    why = r[:110]
                    if r == 'SAME':
                        k = host(p, x); why = f'host {k}'
                        if k == 0: t = x; pos = m.start() + len(new); why = ''; break
            if why and len(c) == 1 and 'compile' in why:  # the type is declared further down: move the declaration there
                need = [x for x in re.findall(r'\b[A-Z]\w+', c[0][2])]
                ends = [e.end() for x in need for e in re.finditer(r'(?m)^(?:\} ?' + x + r';|typedef [^;{}]*\b' + x + r';)[^\n]*\n', t)]
                bare = t[:m.start()] + t[m.end() + 1:]
                proto = f"extern {c[0][1]}{'' if c[0][1].endswith('*') else ' '}{m[3]}({c[0][2] or 'void'});\n"
                tries = [bare]
                if ends and max(ends) > m.start():
                    e = max(ends) - (m.end() + 1 - m.start()); tries.append(bare[:e] + proto + bare[e:])
                for x in tries:
                    r = L.try_(x)
                    if r == 'SAME' and host(p, x) == 0: t = x; pos = m.start(); why = ''; break
            if why: left += 1; print(p[4:], m[3], '|', why, '|', c[0][2][:70] if c else '')
            else: done += 1
        if apply and t != L.text: open(p, 'w').write(t)
    print(done, 'replaced,', left, 'left')

if __name__ == '__main__':
    main()
