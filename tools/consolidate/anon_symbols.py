#!/usr/bin/env python3
"""Give the compiler's own names to retail data that the source no longer names (every region).

  anon_symbols.py [--apply] [--renumber] SOURCE...      e.g. rel/main_rel/car.c

A table that a function copies into an initialised local array has no name in the original: MWCC calls it `@N`. When a
TU is rewritten that way, symbols.txt still has the name somebody gave the table, and objdiff cannot pair the two.
Aligns the .rodata objects of the retail split with those of the compiled TU by content (ours may have more: the link
strips them). A retail name that our object does not have and that lines up with an `@N` becomes that `@N`, scope:local.
--renumber also gives retail's own `@N` the numbers of our object (they change with the declarations ahead of them, and
objdiff pairs a stale number with another literal).
Build the regions first (build/gate.sh).
"""
import difflib
import pathlib
import re
import sys

sys.path.insert(0, str(pathlib.Path(__file__).parent))
import objsig

REGIONS = ('GFZE01', 'GFZP01', 'GFZJ01')


def objects(path):
    """[(name, content without trailing padding)] of the .rodata objects, in order"""
    s = objsig.sig(str(path)); data = s['sections'].get('.rodata', b'')
    relocs = {o for o, *_ in s['relocs'].get('.rodata', [])}
    return [(n, bytes(data[v:v + z]).rstrip(b'\0'), tuple(o - v for o in sorted(relocs) if v <= o < v + z), v)
            for v, n, z in sorted((v, n, z) for n, sec, v, z, _ in s['defs'] if sec == '.rodata' and z)]


def main():
    apply, renumber = '--apply' in sys.argv, '--renumber' in sys.argv
    for src in [a for a in sys.argv[1:] if not a.startswith('--')]:
        module = src.split('/')[1]
        for v in REGIONS:
            build = pathlib.Path('build/r2') / v / 'build' / v
            retail, ours = objects(build / module / 'obj' / (src[:-2] + '.o')), objects(build / 'src' / (src[:-2] + '.o'))
            splits = build / 'splits' / module / 'splits.txt'  # USA's own are in config
            splits = (splits if splits.exists() else pathlib.Path('config') / v / module / 'splits.txt').read_text()
            body = splits.split(f'\n{src}:\n', 1)[1].split('\n\n', 1)[0]
            start = next(int(l.split('start:0x')[1].split()[0], 16) for l in body.split('\n') if l.split()[:1] == ['.rodata'])
            named = {n for n, *_ in ours}; new = {}
            for a, b, size in difflib.SequenceMatcher(None, [x[1:3] for x in retail], [x[1:3] for x in ours], False).get_matching_blocks():
                for (old, *_, at), (name, *_) in zip(retail[a:a + size], ours[b:b + size]):
                    given = old not in named and not old.startswith(('@', 'lbl_', 'gap_'))
                    if old != name and (given or renumber and old.startswith('@')) and re.fullmatch(r'@\d+', name): new[old, start + at] = name
            path = pathlib.Path('config') / v / module / 'symbols.txt'; text = path.read_text()
            for (old, at), name in new.items():
                text = re.sub(r'(?m)^' + re.escape(old) + rf'( = \.rodata:0x{at:08X};.*)$',
                              lambda m: name + re.sub(r' scope:\w+', '', m[1]) + ' scope:local', text)
            left = [n for n, *_ in retail if n not in named and n not in {o for o, _ in new} and not n.startswith(('@', 'lbl_', 'gap_'))]
            print(v, src, len(new), 'renamed; retail names without an object:', left)
            if apply and new: path.write_text(text)


if __name__ == '__main__':
    main()
