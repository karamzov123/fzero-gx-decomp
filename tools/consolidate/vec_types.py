"""Replace a file's private x/y/z float structs with the shared Vec3 (R5).

  vec_types.py [FILE ...]

A private typedef whose only members are f32 x, y, z is another name for Vec3 (game/vec3.h). Each one is renamed on its own and kept
only when the object is identical in the three regions and the host C11 check has no errors. Casts between the two types
go with it. Run it before merge_views.py: a private vector member blocks a merge.
"""
import re, subprocess, sys
sys.path.insert(0, 'tools/consolidate')
from lab import Lab
from ptr_casts import host

R = ('GFZE01', 'GFZP01', 'GFZJ01')
XYZ = r'\{\s*(?:(?:f32|float) x, ?y, ?z;|(?:f32|float) x;[^\n;]*\s(?:f32|float) y;[^\n;]*\s(?:f32|float) z;)[^\n;]*\s*\}'


def rename(t, name, tag):
    t = re.sub(r'(?:^/\*[^\n]*\*/\n)?^typedef struct(?: \w+)? ' + XYZ + ' ' + name + r';[^\n]*\n', '', t, count=1, flags=re.M)
    if tag: t = re.sub(r'\bstruct ' + tag + r'\b', 'Vec3', t)
    t = re.sub(r'\b' + name + r'\b', 'Vec3', t)
    t = re.sub(r'^typedef Vec3 Vec3;\n', '', t, flags=re.M)
    t = re.sub(r'\(Vec3 \*\) ?(?=&\w+[,;)])', '', t)
    if 'game/vec3.h' not in t: t = t.replace('#include "', '#include "game/vec3.h"\n#include "', 1)
    return t


def main(files):
    files = files or subprocess.run(['git', 'ls-files', 'src/rel/*.c', 'src/dol/*.c'], capture_output=True, text=True).stdout.split()
    for p in files:
        t = open(p, errors='replace').read()
        names = [(m[2], m[1]) for m in re.finditer(r'^typedef struct(?: (\w+))? ' + XYZ + r' (\w+);', t, re.M) if m[2] != 'Vec3']
        if not names: continue
        try: L = Lab(p, R)
        except AssertionError: print(p, 'no baseline'); continue
        done = []; left = []
        for name, tag in names:
            x = rename(t, name, tag); r = L.try_(x)
            if r == 'SAME' and host(p, x) == 0: t = x; done.append(name)
            else: left.append(name + ': ' + r[:70])
        if done: open(p, 'w').write(t)
        print(p, len(done), 'replaced;', left)


if __name__ == '__main__': main(sys.argv[1:])
