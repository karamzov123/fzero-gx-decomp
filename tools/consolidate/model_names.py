#!/usr/bin/env python3
"""Print the model names a retail archive (.gma) stores, by index and region: the evidence for include/game/scene_models.h.

  model_names.py [REGEX]      disc paths to read, default ^init/

A model's index is its place in the file. An index whose name differs between regions is marked with *.
Reads the disc images in orig/ (needs numpy, like hostmodel.py).
"""
import pathlib, re, struct, sys
sys.path[:0] = [str(pathlib.Path(__file__).parent), str(pathlib.Path(__file__).parent.parent)]
import hostmodel


def names(data):
    count = struct.unpack_from('>I', data)[0]
    text = 8 + 8 * count                                 # the names follow the (model, name) offset table
    for i in range(count):
        model, name = struct.unpack_from('>iI', data, 8 + 8 * i)
        yield None if model == -1 else data[text + name:].split(b'\0', 1)[0].decode('ascii', 'replace')


def main():
    wanted, found = re.compile(sys.argv[1] if len(sys.argv) > 1 else '^init/'), {}
    images = sorted(pathlib.Path('orig').glob('*.iso'))
    for image in images:
        for path, data in hostmodel.disc_files(image):
            if '.gma' in path and wanted.search(path):
                data = hostmodel.unpacked(data) if path.endswith('.lz') else data
                found.setdefault(path, {})[image.name] = list(names(data))
    if not images:
        print('NOT RUN: no disc images in orig/')
    for path, regions in sorted(found.items()):
        print(path, ' '.join(regions))
        for i, row in enumerate(zip(*regions.values())):
            print(f'  {i:3}', row[0] if len(set(row)) == 1 else '* ' + ' '.join(map(str, row)))


main()
