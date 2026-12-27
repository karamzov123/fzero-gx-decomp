"""Convert a retail model archive (.gma) or texture list (.tpl) to what the game code reads on a 64-bit little-endian host.

  model_archive(data) -> bytes      texture_list(data) -> bytes

The game turns the offsets of these files into pointers in place, so the file has to have the host's struct layout:
AvModel, AvTexture and AvMaterial hold pointers and get longer, and every offset behind them moves. What only the
graphics chip reads (display lists, texel data) keeps its bytes. Input is the unpacked file (.lz files: tools/avlz.py).
Every offset and size is checked against the file; a file that breaks the layout raises FormatError.

This is a reference for a port, used by hostmodel.py. It reads the user's own files and contains none of their data.
"""
import struct

MAGIC = 0x47434D46      # 'GCMF'
NO_MODEL = 0xFFFFFFFF
SKINNED = 0x08          # the CPU blends the vertices from the sources
EFFECTIVE = 0x18        # vertices and index lists the CPU reads, instead of display lists

# The host's structs (include/dol/av_model.h, av_material.h). Floats are moved as 32-bit words.
MODEL = struct.Struct('<II4I3HBBI4xQ8sQI12x')
LAYER = struct.Struct('<IHbBQBBHIQ8s')
MATERIAL = struct.Struct('<I12s6B3HI8s2I3III4xQQ2I8x')
assert (MODEL.size, LAYER.size, MATERIAL.size) == (80, 40, 104)


class FormatError(ValueError):
    pass


class Source:
    """Bounds-checked big-endian reads."""

    def __init__(self, data):
        self.data = data

    def take(self, offset, size, limit=None):
        end = len(self.data) if limit is None else min(limit, len(self.data))
        if offset < 0 or size < 0 or offset + size > end:
            raise FormatError(f'{size} bytes at {offset:#x} reach past {end:#x}')
        return self.data[offset:offset + size]

    def unpack(self, layout, offset, limit=None):
        return struct.unpack('>' + layout, self.take(offset, struct.calcsize('>' + layout), limit))

    def words(self, offset, count, limit=None):
        """COUNT 32-bit words in the host's order."""
        return struct.pack(f'<{count}I', *struct.unpack(f'>{count}I', self.take(offset, 4 * count, limit)))


def align(value):
    return (value + 31) & ~31


def pad(out):
    out.extend(bytes(align(len(out)) - len(out)))


def layer(src, at, limit):
    flags, index, bias, aniso, obj, strength, replaceable, number, blend, image, tail = src.unpack('IHbBIBBHII8s', at, limit)
    return LAYER.pack(flags, index, bias, aniso, obj, strength, replaceable, number, blend, image, tail)


def material(src, at, limit):
    """The host's record, with the display-list flags and the two list sizes."""
    fields = src.unpack('I12s6B3HI8s2I3III4xII2I8x', at, limit)
    return MATERIAL.pack(*fields), fields[5], fields[13:15]


def display_lists(src, at, count, limit):
    """COUNT materials, each followed by its display lists."""
    out = bytearray()
    for _ in range(count):
        record, lists, sizes = material(src, at, limit)
        out += record
        at += 0x60
        for bit in range(2):
            if lists >> bit & 1:
                out += src.take(at, sizes[bit], limit)
                at += sizes[bit]
        if lists & 0xC:     # two more lists with their own matrix numbers
            matrices, *sizes, tail = src.unpack('8s2I16s', at, limit)
            out += struct.pack('<8s2I16s', matrices, *sizes, tail)
            out += src.take(at + 32, sum(sizes), limit)
            at += 32 + sum(sizes)
        if len(out) % 8:
            raise FormatError('a display list leaves the next material unaligned')
    return out, at


def effective(src, skin, count, flags, limit):
    """Skin header, all materials, then vertices, sources and index lists, which the CPU reads."""
    vertices, source_at, vertex_at, list_at, _, *rest = src.unpack('8I', skin, limit)
    if flags & 1:
        raise FormatError('16-bit index lists: the game can draw them, but no retail file has any')
    materials = bytearray()
    entries = 0
    for i in range(count):
        record, _, sizes = material(src, skin + 32 + 0x60 * i, limit)
        materials += record
        entries += sum(sizes)
    out = bytearray(32) + materials
    pad(out)
    new_vertex_at = len(out)
    for i in range(vertices):       # position, normal, three texture coordinates; then single bytes: colour, sources
        at = skin + vertex_at + 64 * i
        out += src.words(at, 12, limit) + src.take(at + 48, 16, limit)
    new_source_at = len(out)
    if flags & SKINNED:
        at = skin + source_at
        used = sum(src.take(skin + vertex_at + 64 * i + 52, 1, limit)[0] for i in range(vertices))
        src.take(at, 32 * used, skin + list_at)
        for i in range((list_at - source_at) // 32):    # position, normal, matrix number, weight
            out += src.words(at + 32 * i, 6, limit) + struct.pack('<2HI', *src.unpack('2HI', at + 32 * i + 24, limit))
    pad(out)
    new_list_at = len(out)
    wide = src.words(skin + list_at, entries, limit)
    out += wide
    if not flags & SKINNED:
        new_source_at = new_list_at
    struct.pack_into('<8I', out, 0, vertices, new_source_at, new_vertex_at, new_list_at, new_list_at, *rest)
    check_strips(memoryview(wide).cast('I'), 64 * vertices)
    return out, skin + list_at + 4 * entries


def check_strips(words, vertex_bytes):
    at = 0
    while at < len(words):
        end = at + 1 + words[at]
        if end > len(words) or any(offset % 64 or offset >= vertex_bytes for offset in words[at + 1:end]):
            raise FormatError('an index list leaves the vertices')
        at = end


def model(src, at, limit):
    """One model as the host's bytes, and the offset where the file's ends."""
    magic, flags, *sphere, textures, opaque, translucent, matrices, unused, material_at, objects = src.unpack('II4I3HBBII', at, limit)
    if magic != MAGIC:
        raise FormatError(f'no model at {at:#x}')
    matrix_numbers, skinned_end, skinned_size = src.unpack('8sII', at + 0x28, limit)
    out = bytearray(MODEL.size)
    for i in range(textures):
        out += layer(src, at + 0x40 + 0x20 * i, at + material_at)
    out += src.words(at + 0x40 + 0x20 * textures, 12 * matrices, at + material_at)
    pad(out)
    MODEL.pack_into(out, 0, magic, flags, *sphere, textures, opaque, translucent, matrices, unused, len(out), objects,
                    matrix_numbers, skinned_end, skinned_size)
    count = opaque + translucent
    if flags & EFFECTIVE:
        body, end = effective(src, at + material_at, count, flags, limit)
    else:
        body, end = display_lists(src, at + material_at, count, limit)
    out += body
    pad(out)
    return bytes(out), end


def model_archive(data):
    src = Source(data)
    count, models_at = src.unpack('II', 0)
    entries = [src.unpack('II', 8 + 8 * i, models_at) for i in range(count)]
    names = src.take(8 + 8 * count, models_at - 8 - 8 * count, models_at)
    if any(names.find(b'\0', name) < 0 for offset, name in entries if offset != NO_MODEL):
        raise FormatError('a name does not end before the models')
    starts = sorted({offset for offset, _ in entries if offset != NO_MODEL})
    out = bytearray()
    moved = {NO_MODEL: 0xFFFFFFFFFFFFFFFF}      # (void *)-1
    for offset, following in zip(starts, starts[1:] + [len(data) - models_at]):
        moved[offset] = len(out)
        out += model(src, models_at + offset, models_at + following)[0]
    head = bytearray(8)
    for offset, name in entries:
        head += struct.pack('<QQ', moved[offset], name)
    head += names
    pad(head)
    struct.pack_into('<II', head, 0, count, len(head))
    return bytes(head + out)


TILES = {0: (8, 8, 32), 1: (8, 4, 32), 2: (8, 4, 32), 3: (4, 4, 32), 4: (4, 4, 32), 5: (4, 4, 32), 6: (4, 4, 64),
         8: (8, 8, 32), 9: (8, 4, 32), 10: (4, 4, 32), 14: (8, 8, 32)}     # texture format: width, height and bytes of a tile


def texture_size(flags, width, height, levels):
    """The bytes the game takes for a texture (av_disp_calc_tex_size)."""
    if flags & 0x1F not in TILES or not 0 < width <= 1024 or not 0 < height <= 1024:
        raise FormatError(f'texture of {width}x{height} in format {flags & 0x1F}')
    wide, high, size = TILES[flags & 0x1F]
    largest, side = 0, min(width, height)
    if not width & (width - 1) and not height & (height - 1):
        while side > 4:
            side, largest = side >> 1, largest + 1
    total = 0
    for level in range(max(1, min(levels, largest))):
        total += -(-max(1, width >> level) // wide) * -(-max(1, height >> level) // high) * size
    return total


def texture_list(data):
    """The layout has no pointers: only the table's byte order changes. A file that ends inside a texture gets zeros."""
    src = Source(data)
    count, = src.unpack('I', 0)
    out = bytearray(struct.pack('<I', count))
    end = len(data)
    for i in range(count):
        flags, image, *rest = src.unpack('2I4H', 4 + 16 * i)
        if not flags & 0x100:       # 0x100: no image, and the other fields mean nothing
            if image < 4 + 16 * count:
                raise FormatError(f'texture {i} lies in the table of textures')
            src.take(image, 1)
            end = max(end, image + texture_size(flags, *rest[:3]))
        out += struct.pack('<2I4H', flags, image, *rest)
    return bytes(out + data[len(out):]).ljust(end, b'\0')
