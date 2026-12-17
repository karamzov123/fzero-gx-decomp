"""Census of shared objects declared with different types in different files (R5/R7 interface debt).

  decl_census.py [--top N] [--symbol NAME] [--module-prefix fn_1_]

Scans `extern` object declarations in src/ (functions are skipped: a declarator with a parameter list).
For every symbol declared in more than one file, counts the distinct normalized type spellings. A symbol with
several spellings (`u32`, `void *`, `f32 (*)[4]`, private structs) has no single typed interface yet: a port
needs one declaration in a shared header. Pointers declared as integers are listed separately.
"""
import re, sys, pathlib, collections

DECL = re.compile(r'^\s*extern\s+([^;(){}=]*?(?:\(\s*\*\s*)?)\b((?:lbl|fn)_[0-9A-Fa-f_]+|[A-Za-z_]\w*)\b(\s*\))?\s*((?:\[[^\]]*\])*)\s*;',
                  re.M)


def norm(s):
    return re.sub(r'\s+', ' ', s).strip()


def scan():
    by = collections.defaultdict(lambda: collections.defaultdict(set))
    for p in pathlib.Path('src').rglob('*.c'):
        t = p.read_text(errors='replace')
        for m in DECL.finditer(t):
            pre, name, close, arr = m.groups()
            if not name.startswith(('lbl_',)) and not re.match(r'[a-z]', name): continue
            ty = norm(f"{pre}{'X' if True else ''}{close or ''}{arr}")
            ty = re.sub(r'\bextern\b|\bstatic\b', '', ty).strip()
            by[name][ty].add(str(p))
    return by


def main(argv):
    top = int(argv[argv.index('--top') + 1]) if '--top' in argv else 30
    sym = argv[argv.index('--symbol') + 1] if '--symbol' in argv else None
    by = scan()
    multi = {s: v for s, v in by.items() if sum(len(f) for f in v.values()) > 1}
    conflicting = {s: v for s, v in multi.items() if len(v) > 1}
    intptr = {s for s, v in conflicting.items()
              if any(re.match(r'(u32|s32|int)\s*X$', t) for t in v) and any('*' in t for t in v)}
    print(f'{len(by)} declared objects; {len(multi)} declared in 2+ files; {len(conflicting)} with 2+ type spellings; '
          f'{len(intptr)} declared both as an integer and as a pointer')
    rows = sorted(conflicting.items(), key=lambda kv: (-len(kv[1]), -sum(len(f) for f in kv[1].values())))
    if sym: rows = [r for r in rows if r[0] == sym]
    for s, v in rows[:top]:
        print(f'{len(v):3d} spellings  {sum(len(f) for f in v.values()):3d} files  {s}')
        if sym or '--types' in argv:
            for t, fs in sorted(v.items(), key=lambda kv: -len(kv[1])):
                print(f'      {len(fs):3d}  {t}')


if __name__ == '__main__':
    main(sys.argv[1:])
