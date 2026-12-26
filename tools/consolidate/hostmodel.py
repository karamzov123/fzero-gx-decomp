#!/usr/bin/env python3
"""Load the retail models and textures with the game's own code on this 64-bit little-endian host, and check the result.

  hostmodel.py [REGEX]      only disc paths that match REGEX; default all, about a minute (the first run unpacks: two)

Reads every .gma and .tpl file (.lz too) of the disc images in orig/, converts it with hostmodel_convert.py, loads it with
mdlload.c, load.c, som.c, avload.c and avdisp.c under AddressSanitizer and UndefinedBehaviorSanitizer (hostmodel.c), walks
it with the game's drawing code, and compares every field with a second reading of the original big-endian file, made here
without the converter. Checks of the files against themselves: vertices fill the bounding spheres, images fill the
space between their offsets, and mip levels look like the ones above them halved.
Everything read or made stays in build/hostmodel/. Without disc images it is "NOT RUN", exit status 3 unless --allow-skip is given.
"""
import collections, concurrent.futures as cf, hashlib, pathlib, re, struct, subprocess, sys, zlib

import numpy as np

sys.path[:0] = ['tools', 'tools/consolidate']
import avlz
import hostmodel_convert as convert

OUT = pathlib.Path('build/hostmodel')
FLAGS = ('-std=c11 -fno-common -w -O1 -g -fno-strict-aliasing -fsanitize=address,undefined -DBUILD_VERSION=0 -DVERSION_GFZE01 '
         '-Iinclude -Ibuild/GFZE01/include').split()
GAME = ('src/dol/av/avload.c src/dol/av/avdisp.c src/dol/av/avsupport.c src/dol/av/avfile.c src/dol/av/gxutil.c src/dol/av/gxcache.c '
        'src/dol/av/mathutil.c src/dol/gx/GXTexture.c src/rel/main_rel/mdlload.c src/rel/main_rel/load.c src/rel/main_rel/som.c').split()
REPLACED = ('av_disp_call_display_list gxutil_load_pos_nrm_mtx gxutil_set_vtx_desc_direct gxutil_set_vtx_attr_fmt GXInitTexObj '
            'GXInitTexObjLOD').split()
TILES = {0: (8, 8, 32), 1: (8, 4, 32), 2: (8, 4, 32), 3: (4, 4, 32), 4: (4, 4, 32), 5: (4, 4, 32), 6: (4, 4, 64), 14: (8, 8, 32)}
FLOAT_SIZES = [1] * 9 + [12, 12, 4, 4] + [8] * 8        # bytes of each vertex attribute in format 0
SHORT_SIZES = [1] * 9 + [6, 6, 4, 4] + [4] * 8          # and in format 1
MISSING_LEVEL = 'the game asks for a mip level that the file does not hold'
KNOWN = {MISSING_LEVEL: 'av_load_init_tex_obj, docs/PLATFORM_BOUNDARY.md'}      # faults of the original
problems = collections.Counter()
examples = {}
seen = collections.Counter()


def problem(kind, where):
    problems[kind] += 1
    examples.setdefault(kind, where)


def sh(*cmd):
    p = subprocess.run(cmd, capture_output=True, text=True, errors='replace')
    if p.returncode:
        raise SystemExit(f'{" ".join(cmd)}\n{p.stderr[:3000]}')


def build():
    objects = []
    for src in ['tools/consolidate/hostmodel.c', *GAME]:
        objects.append(str(OUT / (pathlib.Path(src).stem + '.o')))
        sh('gcc', *FLAGS, '-ffreestanding', '-fno-inline', '-c', src, '-o', objects[-1])
        if src in GAME:
            sh('objcopy', *(f'--weaken-symbol={n}' for n in REPLACED), objects[-1])
    sh('gcc', *FLAGS, '-no-pie', '-Wl,--unresolved-symbols=ignore-all', *objects, '-lm', '-o', str(OUT / 'hostmodel'))


def disc_files(image):
    """Path and content of every model and texture file, from the disc's file table."""
    with open(image, 'rb') as disc:
        disc.seek(0x424)
        at, size = struct.unpack('>II', disc.read(8))
        disc.seek(at)
        table = disc.read(size)
        count, folders = struct.unpack_from('>I', table, 8)[0], []
        for i in range(1, count):
            while folders and i >= folders[-1][0]:
                folders.pop()
            name, at, size = struct.unpack_from('>III', table, 12 * i)
            text = table[12 * count + (name & 0xFFFFFF):].split(b'\0', 1)[0].decode('latin-1')
            if name >> 24:
                folders.append((size, text + '/'))
            elif re.search(r'\.(gma|tpl)(\.lz)?$', text):
                disc.seek(at)
                yield ''.join(f for _, f in folders) + text, disc.read(size)


def unpacked(packed):
    """tools/avlz.py is slow, so its results are kept."""
    kept = OUT / 'unpacked' / hashlib.sha1(packed).hexdigest()[:16]
    if not kept.exists():
        kept.parent.mkdir(exist_ok=True)
        kept.with_suffix('.part').write_bytes(avlz.decompress(packed))
        kept.with_suffix('.part').rename(kept)
    return kept.read_bytes()


def literal_lz(data):
    """An .lz file without back references: the converted file has to reach the game packed."""
    body = b''.join(b'\xff' + data[i:i + 8] for i in range(0, len(data), 8))
    return struct.pack('<II', len(body), len(data)) + body


# The second reading: what hostmodel.c has to print, straight from the big-endian file and the meaning of its fields.
def crc(data):
    return f'{zlib.crc32(data):08x}'


def image_size(kind, width, height, levels):
    across, down, tile = TILES[kind]
    total = 0
    for level in range(levels):
        total += -(-max(width >> level, 1) // across) * -(-max(height >> level, 1) // down) * tile
    return total


def halvings(width, height):
    """How often the shorter side halves until it is 4; None when a side is not a power of two."""
    if bin(width).count('1') > 1 or bin(height).count('1') > 1:
        return None
    return max(min(width, height).bit_length() - 3, 0)


def read_textures(data):
    return [struct.unpack_from('>IIHHH', data, 4 + 16 * i) for i in range(struct.unpack_from('>I', data)[0])]


def texture_text(data, name):
    textures, lines, total = read_textures(data), [], 0
    for flags, at, width, height, levels in textures:
        if flags & 0x100:
            lines.append('texture none')
            continue
        lines.append(f'texture {flags:x} {at:x} {width}x{height} {levels}')
        lod = min(halvings(width, height) or 0, levels)
        total += image_size(flags & 31, width, height, lod or 1)
    used = sorted({(t[1], t[4], t[0] & 31, t[2], t[3]) for t in textures if not t[0] & 0x100})
    for (at, levels, kind, width, height), following in zip(used, [u[0] for u in used[1:]] + [len(data)]):
        seen['images'] += 1
        # CMPR levels are stored in 4x4 blocks, so one smaller than a tile is short (the game does not use it). Some files
        # count one or two levels too many.
        if kind == 14:
            sizes = [max(-(-(width >> i) // 4) * -(-(height >> i) // 4) * 8, 32) for i in range(levels)]
        else:
            sizes = [image_size(kind, width >> i, height >> i, 1) for i in range(levels)]
        if following - at not in (sum(sizes), sum(sizes[:-1]), sum(sizes[:-2])):
            problem('an image does not fill the space up to the next one', name)
    return [f'textures {len(textures)} size={total}'] + lines


def layer_text(layer, textures, name):
    flags, index, bias, aniso, strength, replaceable, blend = layer
    head = f'layer {flags:x} {index} {bias} {aniso} {strength} {replaceable} {blend:x} '
    if flags & 0x200000 or textures is None:
        return [head + 'none']
    kind, at, width, height, levels = textures[index]
    if kind & 0x100:
        return ['invalid texture', head + 'none']
    lod, whole = flags >> 7 & 15, halvings(width, height)
    wrap = [(flags >> shift & 3) % 3 if whole is not None else 0 for shift in (2, 4)]
    lod = 0 if whole is None else min(whole, levels) if lod == 15 else min(lod, whole, levels)
    if kind & 31 in (0, 14) and lod:
        lod -= 1
    if lod >= levels:
        problem(MISSING_LEVEL, name)
    nearest = flags >> 11 & 1
    return [head + f'{at:x} {width}x{height} {kind & 31} wrap={wrap[0]},{wrap[1]} mip={int(lod > 0)} filter='
            f'{(5 if lod else 3) - nearest},{1 - nearest} lod={lod},{bias / 10:.2f} clamp=0 edge={flags >> 6 & 1} aniso={aniso}']


def strip_positions(data, at, size, attributes):
    """Positions in a display list of triangle strips; format 1 holds them as 16-bit numbers."""
    end, found = at + size, []
    while at < end:
        if data[at] == 0:
            at += 1
            continue
        if data[at] not in (0x98, 0x99):
            raise ValueError(f'command {data[at]:#x}')
        sizes, wide = (FLOAT_SIZES, 36) if data[at] == 0x98 else (SHORT_SIZES, 18)
        stride = sum(s for i, s in enumerate(sizes) if attributes >> i & 1) + (wide if attributes >> 25 & 1 else 0)
        before = sum(s for i, s in enumerate(sizes[:9]) if attributes >> i & 1)
        count, = struct.unpack_from('>H', data, at + 1)
        if at + 3 + count * stride > end:
            raise ValueError('a strip passes the end of its list')
        raw = np.frombuffer(data, 'u1', count * stride, at + 3).reshape(count, stride)
        scalar = '>f4' if wide == 36 else '>i2'
        found.append((data[at], raw[:, before:before + (12 if wide == 36 else 6)].copy().view(scalar).astype('f8')))
        at += 3 + count * stride
    return found


def strip_bytes(words, block, attributes, moved):
    """What drawing these strips of vertices in BLOCK sends: position and normal (not if the CPU has MOVED them), colour, coordinates."""
    spans = [(0, 24)] * (not moved) + [(48, 52)] * (attributes >> 11 & 1) + [(24 + 8 * i, 32 + 8 * i) for i in range(3) if attributes >> 13 + i & 1]
    out, at = b'', 0
    while at < len(words):
        end = at + 1 + words[at]
        out += struct.pack('>BH', 0x98, words[at]) + b''.join(block[v + a:v + b] for v in words[at + 1:end] for a, b in spans)
        at = end
    return out


def reach(points, sphere):
    """Distance of the farthest vertex from the center, in radii."""
    return np.sqrt(((points - sphere[:3]) ** 2).sum(1)).max() / sphere[3]


def model_text(data, model, textures, name):
    at = model
    u32 = lambda o: struct.unpack_from('>I', data, o)[0]
    flags, sphere = u32(at + 4), struct.unpack_from('>4f', data, at + 8)
    layers, opaque, translucent, matrices, spare = struct.unpack_from('>3HBB', data, at + 24)
    records = [struct.unpack_from('>IHbB4xBB2xI', data, at + 64 + 32 * i) for i in range(layers)]
    no_layers = textures is None and not all(r[0] & 0x200000 for r in records)
    after = at + 64 + 32 * layers
    if no_layers and matrices:
        problem('a model with matrices was loaded without its textures', name)
    kept = 0 if no_layers else layers
    lines = [f'model {flags:x} sphere={",".join(data[at + o:at + o + 4].hex() for o in (8, 12, 16, 20))} counts={kept},{opaque},{translucent},'
             f'{matrices},{spare} matrices={crc(data[at + 40:at + 48])},{crc(data[after:after + 48 * matrices])}']
    bound = [text for r in records[:kept] for text in layer_text(r, textures, name)]
    invalid = [text for text in bound if text == 'invalid texture']
    lines += [text for text in bound if text != 'invalid texture']
    base = at = at + u32(at + 32)
    seen['models'] += 1
    seen['layers'] += layers
    skinned, points, vertices, estimate = [], [], 0, 0
    if flags & 0x18:
        seen['models the CPU moves'] += 1
        vertices, source, vertex, strips = struct.unpack_from('>4I', data, base)
        block = data[base + vertex:base + vertex + 64 * vertices]
        influences = block[52::64] if flags & 8 else b''
        source = data[base + source:base + source + 32 * sum(influences)]
        points = np.frombuffer(block, '>f4').reshape(-1, 16)[:, :3].astype('f8')
        if flags & 8:
            table = np.frombuffer(source, '>f4').reshape(-1, 8).astype('f8')
            starts = np.concatenate([[0], np.cumsum(list(influences))[:-1]]).astype(int)
            points = np.add.reduceat(table[:, :3] * table[:, 7:], starts)
            number = np.frombuffer(source, '>u2').reshape(-1, 16)[:, 12, None, None]
            matrix = np.eye(3, 4) + np.arange(1, 13).reshape(3, 4) * number / 64        # as in hostmodel.c
            position = (matrix[:, :, :3] @ table[:, :3, None])[..., 0] + matrix[:, :, 3]
            normal = (matrix[:, :, :3] @ table[:, 3:6, None])[..., 0]
            skinned = np.hstack([np.add.reduceat(position * table[:, 7:], starts), np.add.reduceat(normal, starts)])
        drawn, strips, at = b'', base + strips, at + 32
    numbers = lambda o: [f'matrix {i + 1}={n}' for i, n in enumerate(data[o:o + 8]) if n != 255]
    if flags & 4:
        lines += numbers(model + 40)
    shorts = []
    for _ in range(opaque + translucent):
        value, attributes = u32(at), u32(at + 28)
        count, lists = data[at + 18], data[at + 19]
        sizes = struct.unpack_from('>2I', data, at + 40)
        if no_layers:
            count = 0
        value |= (0x100 if attributes & 0x800 else 0) | (0x80 if count == 0 else 0)
        seen['materials'] += 1
        if flags & 4:
            lines += numbers(at + 32)
        lines += [f'attributes {attributes:x}',
                  f'material {value:x} colors={crc(data[at + 4:at + 16])} lists={lists:x} textures={count}:'
                  f'{",".join(map(str, struct.unpack_from(">3H", data, at + 22)))} alpha={data[at + 17]} bytes={data[at + 16]:x},'
                  f'{struct.unpack_from(">H", data, at + 20)[0]:x} sizes={sizes[0]},{sizes[1]} center='
                  f'{",".join(data[at + o:at + o + 4].hex() for o in (48, 52, 56))} refraction={data[at + 60:at + 64].hex()} '
                  f'blend={u32(at + 64):x} matrices={crc(data[at + 32:at + 40])}']
        two_sided = value >> 1 & 1
        stride = sum(s for i, s in enumerate(FLOAT_SIZES[:17]) if attributes >> i & 1)
        at += 0x60
        if flags & 0x18:
            for size in (s for i, s in enumerate(sizes) if lists >> i & 1):
                words = struct.unpack_from(f'>{size}I', data, strips)
                drawn += strip_bytes(words, block, attributes, flags & 8)
                strips += 4 * size
            continue
        estimate += sum(s // stride for s in sizes)
        parts = [(sizes[i], 0 if two_sided else 2 - i) for i in range(2) if lists >> i & 1]
        if lists & 12:
            extra = at + sum(s for s, _ in parts)
            parts += [None, (u32(extra + 8), 2), (u32(extra + 12), 1)]
        for part in parts:
            if part is None:
                lines += numbers(at)
                at += 32
                continue
            size, cull = part
            lines.append(f'list cull={cull} size={size} {crc(data[at:at + size])}')
            for command, found in strip_positions(data, at, size, attributes):
                seen['strips'] += 1
                (shorts if command == 0x99 else points).append(found)
            at += size
    if not flags & 0x18 and not matrices:
        for found, scale in ((points, 1.0), (shorts, 1 / 8192)):        # the spheres are tight
            if found and sphere[3] > 0:
                seen['spheres'] += 1
                if not 0.99 < reach(np.concatenate(found) * scale, sphere) < 1.001:
                    problem('the vertices do not fill the bounding sphere', name)
    if flags & 0x18:
        lines.append(f'drawn {crc(drawn)}')
    if len(points) and flags & 0x18 and reach(points, sphere) > 1.001:
        problem('vertices outside the bounding sphere (moved by the CPU)', name)
    return lines, invalid, skinned, estimate


def archive_text(data, textures, common, swaps, name):
    count, models = struct.unpack_from('>II', data)
    lines, invalid, skinned, estimate, shared = [], [], [], 0, []
    for i in range(count):
        at, text = struct.unpack_from('>II', data, 8 + 8 * i)
        if at == 0xFFFFFFFF:
            lines.append('name Invalid Model')
            continue
        text += 8 + 8 * count
        lines.append('name ' + data[text:data.index(b'\0', text)].decode('latin-1'))
        body, bad, moved, vertices = model_text(data, models + at, textures, name)
        lines += body
        invalid += bad
        skinned.extend(moved)
        estimate += vertices
        for k in range(struct.unpack_from('>H', data, models + at + 24)[0] if common else 0):
            flags, index = struct.unpack_from('>IH', data, models + at + 64 + 32 * k)
            if flags & 0x200000:
                kind, image, width, height, _ = common[swaps.get(index, index)]
                shared.append(f'common {image:x} {width}x{height} {kind & 31}')
    seen['bad texture numbers'] += len(invalid)
    effective = any(line.startswith('drawn ') for line in lines)     # CountVertices takes the skin header for a material there
    return invalid + [f'archive {count} vertices={"-" if effective else estimate}'] + lines + shared, skinned


def compare(name, want, moved, got):
    """GOT is the game's text for one file."""
    vectors = [line.split()[1:] for line in got if line.startswith('skinned ')]
    got = [line for line in got if not line.startswith('skinned ')]
    if got != want:
        i = next((i for i, (a, b) in enumerate(zip(got, want)) if a != b), min(len(got), len(want)))
        problem('the game reads something else than the file says', f'{name}: line {i}: game {got[i:i + 1]}, file {want[i:i + 1]}')
    if len(vectors) != len(moved) or len(moved) and (np.abs(np.array(vectors, 'f8') - moved) > 1e-4 * np.maximum(1, np.abs(moved).max(0))).any():
        problem('skinned vertices differ', name)


def texture_for(name, files):
    """The texture file that goes with a model file: the same name, or the longest shorter one."""
    folder, _, stem = name.rpartition('/')
    stem = stem.split('.')[0]
    while stem:
        for end in ('.tpl', '.tpl.lz'):
            if f'{folder}/{stem}{end}' in files:
                return f'{folder}/{stem}{end}'
        stem = stem.rpartition('_')[0]


def texels(data, at, kind, width, height):
    """RGBA picture of one level, for the formats the files use."""
    across, down, tile = TILES[kind]
    columns, rows = -(-width // across), -(-height // down)
    raw = np.frombuffer(data, 'u1', columns * rows * tile, at)
    spread = lambda v, bits: (v.astype('u4') * 255 // ((1 << bits) - 1)).astype('u1')
    rgb565 = lambda v: np.stack([spread(v >> 11, 5), spread(v >> 5 & 63, 6), spread(v & 31, 5), np.full(v.shape, 255, 'u1')], -1)
    grey = lambda v, a: np.stack([v, v, v, a], -1)
    if kind == 0:
        flat = spread(np.stack([raw >> 4, raw & 15], -1), 4)
        flat = grey(flat, flat)
    elif kind == 1:
        flat = grey(raw, raw)
    elif kind == 2:
        flat = grey(spread(raw & 15, 4), spread(raw >> 4, 4))
    elif kind == 4:
        flat = rgb565(raw.view('>u2'))
    elif kind == 5:
        v = raw.view('>u2')
        solid = np.stack([spread(v >> 10 & 31, 5), spread(v >> 5 & 31, 5), spread(v & 31, 5), np.full(v.shape, 255, 'u1')], -1)
        clear = np.stack([spread(v >> 8 & 15, 4), spread(v >> 4 & 15, 4), spread(v & 15, 4), spread(v >> 12 & 7, 3)], -1)
        flat = np.where((v >> 15)[:, None] == 1, solid, clear)
    elif kind == 6:
        halves = raw.reshape(-1, 2, 16, 2)
        flat = np.stack([halves[:, 0, :, 1], halves[:, 1, :, 0], halves[:, 1, :, 1], halves[:, 0, :, 0]], -1)
    elif kind == 14:
        blocks = raw.reshape(-1, 8)
        ends = blocks[:, :4].copy().view('>u2')
        a, b = (rgb565(ends[:, i]).astype('i4') for i in (0, 1))
        four = (ends[:, 0] > ends[:, 1])[:, None]
        c = np.where(four, (2 * a + b) // 3, (a + b) // 2)
        d = np.where(four, (a + 2 * b) // 3, c * [1, 1, 1, 0])
        chosen = (blocks[:, 4:, None] >> np.array([6, 4, 2, 0]) & 3).reshape(-1, 16)
        picked = np.stack([a, b, c, d], 1)[np.arange(len(blocks))[:, None], chosen]
        flat = picked.reshape(-1, 2, 2, 4, 4, 4).transpose(0, 1, 3, 2, 4, 5)      # four 4x4 blocks make a tile
    picture = flat.reshape(rows, columns, down, across, 4).transpose(0, 2, 1, 3, 4).reshape(rows * down, columns * across, 4)
    return picture[:height, :width].astype('u1')


def check_pixels(name, original, converted, game_lines, sampled):
    """Decodes textures as the game's structs describe them; a wrong size, format or offset breaks the likeness of the levels."""
    entries = [re.fullmatch(r'texture (\w+) (\w+) (\d+)x(\d+) (\d+)', line) for line in game_lines if line.startswith('texture ')]
    for entry, (flags, at, width, height, levels) in zip(entries, read_textures(original)):
        kind = flags & 31
        if entry is None or sampled[kind] >= 40 or width * height < 1024 or levels < 2:
            continue
        sampled[kind] += 1
        g_flags, g_at, *g_size = int(entry[1], 16), int(entry[2], 16), *map(int, entry.groups()[2:])
        first = texels(original, at, kind, width, height)
        if not np.array_equal(first, texels(converted, g_at, g_flags & 31, *g_size[:2])):
            problem('a texture has other pixels after loading', name)
        second = texels(original, at + image_size(kind, width, height, 1), kind, width // 2, height // 2).astype('f8')
        half = first.astype('f8').reshape(height // 2, 2, width // 2, 2, 4).mean((1, 3))
        solid = np.minimum(half[..., 3], second[..., 3]) > 250
        if solid.mean() > 0.5:
            seen['levels compared'] += 1
            error, spread = np.abs(half - second)[solid].mean(), np.abs(half[solid] - half[solid].mean(0)).mean()
            if error > 12 and error > spread / 2:
                seen['of them painted differently'] += 1


def run_game(slot, jobs, swaps):
    """JOBS: (mode, model bytes, texture bytes, common texture bytes); returns the game's lines for each."""
    folder = OUT / f'work{slot}'
    folder.mkdir(exist_ok=True)
    lines = []
    for number, (mode, *contents) in enumerate(jobs):
        paths = []
        for kind, content in zip('mtc', contents):
            path = folder / f'{number}{kind}'
            paths.append('-' if content is None else str(path))
            if content is not None:
                path.write_bytes(literal_lz(content) if mode in (2, 3) and kind != 'c' else content)
        lines.append(' '.join([str(mode), *paths]))
    p = subprocess.run([str(OUT / 'hostmodel'), *(str(n) for pair in swaps for n in pair)], input='\n'.join(lines) + '\n',
                       capture_output=True, text=True, encoding='latin-1',
                       env={'ASAN_OPTIONS': 'detect_leaks=0:exitcode=99', 'UBSAN_OPTIONS': 'print_stacktrace=0'})
    parts = [part.splitlines()[1:] for part in re.split(r'^(?=== )', p.stdout, flags=re.M)[1:]]
    return parts, p.returncode, p.stderr


def main():
    args = [a for a in sys.argv[1:] if a != '--allow-skip']
    wanted = re.compile(args[0] if args else '')
    images = sorted(pathlib.Path('orig').glob('GFZ*.iso'))
    if not images:
        print('NOT RUN: needs a disc image, orig/GFZ*.iso')
        raise SystemExit(0 if '--allow-skip' in sys.argv[1:] else 3)
    OUT.mkdir(parents=True, exist_ok=True)
    build()
    table = re.search(r'AvTextureSwap remap\[58\] = \{(.*?\})\s*\};', pathlib.Path('src/rel/main_rel/car.c').read_text(errors='replace'), re.S)[1]
    swaps = [(int(a, 0), int(b, 0)) for a, b in re.findall(r'\{(\w+), (\w+)\}', table)]
    work, done = [], set()      # (label, job, expected text, expected skinned vertices, original textures)
    sampled = collections.Counter()
    with cf.ThreadPoolExecutor(2) as pool:
        for image in images:
            files = dict(disc_files(image))
            seen['files'] += len(files)
            packed = {n: d for n, d in files.items() if n.endswith('.lz')}
            with cf.ProcessPoolExecutor(2) as unpackers:
                plain = {**files, **dict(zip(packed, unpackers.map(unpacked, packed.values())))}
            for name in files:
                texture = texture_for(name, files) if '.gma' in name else name
                common = 'vehicle/carcmntex.tpl' if name.startswith('vehicle') and '.gma' in name else None
                key = hashlib.sha1(b'|'.join(files[n] for n in (name, texture, common) if n)).digest()
                if key in done or not wanted.search(name) or '.tpl' in name and re.sub('tpl', 'gma', name) in files:
                    continue
                done.add(key)
                work.append((image.stem + ' ' + name, name, texture, common, files, plain))
        batches = [work[i:i + 32] for i in range(0, len(work), 32)]
        for i in range(0, len(batches), 2):
            prepared = [prepare(batch, swaps) for batch in batches[i:i + 2]]
            for batch, results in zip(prepared, pool.map(run_game, range(2), [[c[1] for c in b] for b in prepared], [swaps] * 2)):
                finish(batch, *results, sampled)
    report()


def prepare(batch, swaps):
    cases = []
    for label, name, texture, common, files, plain in batch:
        try:
            model = convert.model_archive(plain[name]) if '.gma' in name else None
            textures = convert.texture_list(plain[texture]) if texture else None
            shared = convert.texture_list(plain[common]) if common else None
            want, moved = texture_text(plain[texture], label) if texture else [], []
            if model:
                more, moved = archive_text(plain[name], texture and read_textures(plain[texture]), common and read_textures(plain[common]),
                                           dict(swaps[:-1]), label)
                want += more
        except (convert.FormatError, struct.error, ValueError, IndexError) as error:
            problem('the file breaks the layout', f'{label}: {error}')
            continue
        for mode in (2, 3) if name.endswith('.lz') else (0, 1):
            cases.append((label, (mode, model, textures, shared), want, moved, texture and plain[texture]))
        for packed in {n for n in (name, texture) if n and n.endswith('.lz')}:
            text = f'unpacked {len(plain[packed])} {crc(plain[packed])}'
            cases.append((label, (4, files[packed], None, None), [text] * 2, [], None))
    return cases


def finish(cases, parts, status, errors, sampled):
    for line in errors.splitlines():
        if 'runtime error:' in line or 'ERROR: AddressSanitizer' in line:
            problem('sanitizer: ' + re.sub(r'0x[0-9a-f]+|==\d+==', '', line)[:160], cases[min(len(parts), len(cases)) - 1][0])
    if status or len(parts) != len(cases):
        problem(f'the program ended with status {status}', cases[min(len(parts), len(cases)) - 1][0])
    for (label, job, want, moved, original), got in zip(cases, parts):
        seen['loads'] += 1
        compare(label, want, moved, got)
        if job[0] in (0, 2) and original:
            check_pixels(label, original, job[2], got, sampled)


def report():
    if seen['of them painted differently'] * 10 > seen['levels compared']:
        problem('too many mip levels do not look like the ones above them', '')
    print(', '.join(f'{n} {what}' for what, n in seen.items()))
    for kind, n in problems.items():
        print(f'DIFF {n} x {kind}\n    first: {examples[kind][:300]}' + (f'\n    known: {KNOWN[kind]}' if kind in KNOWN else ''))
    unknown = len(problems.keys() - KNOWN.keys())
    print(f'{unknown} differ, {len(problems) - unknown} known')
    raise SystemExit(unknown > 0)


if __name__ == '__main__':
    main()
