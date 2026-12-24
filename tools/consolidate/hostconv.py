"""Turns big-endian 32-bit game files into what the same C code expects on a 64-bit little-endian host (hostrun.py).

A layout names each record type and lists its fields in file order:
  4f h B 12x      numbers as in the struct module; x is padding, which is written as 0xFF so that a read of it shows up
  n=i             a named number, for the counts below
  *Key[n]         the offset of n records, 0 for none; 14*Grid[w*h] is an array of 14 such offsets
  *Zone[END]      records up to the one that END, a function in the layout, recognises
  *-              an offset nothing reads: written as 0
  3Curve          records in place
Offsets become 64 bits wide, every field moves to its natural alignment, and the records move to make room. Every read is
checked against the file size; records of two types that overlap are an error.
"""
import re, struct

SIZE = {'b': 1, 'B': 1, 'x': 1, 'c': 1, 'h': 2, 'H': 2, 'i': 4, 'I': 4, 'f': 4}


class Layout:
    def __init__(self, specs, ends):
        self.specs, self.ends, self.types = specs, ends, {}

    def fields(self, name):
        """[(code, target, count expression, field name, index)], one entry for each number or offset"""
        out = []
        for word in self.specs.get(name, name).split():
            label, times, star, code, count = re.fullmatch(r'(?:(\w+)=)?(\d*)(\*?)(\w+|-)(?:\[(.*)\])?', word).groups()
            times = int(times or 1)
            if star:
                out += [('*', code, count, label, i) for i in range(times)]
            elif code in SIZE:
                out += [(code, None, None, label, i) for i in range(times)]
            else:
                inner = self.fields(code)
                align = ('|', 8 if any(f[0] == '*' for f in inner) else 4, None, None, 0)
                for i in range(times):       # records in place keep their own names
                    out += [align] + [(c, t, n and re.sub(r'\b([a-z]\w*)', rf'\g<1>{i}', n), l and f'{l}{i}', k)
                                      for c, t, n, l, k in inner] + [align]
        return out

    def type(self, name):
        """(fields, struct format of the file, struct format of the host)"""
        if name not in self.types:
            fields, host, at, widest = self.fields(name), '<', 0, 1
            for code, target, *_ in fields:
                size = {'*': 8, '|': target}.get(code) or SIZE[code]
                gap = -at % size
                host += 'x' * gap + {'*': 'Q', 'x': 'B', '|': ''}.get(code, code)
                at, widest = at + gap + size * (code != '|'), max(widest, size)
            host += 'x' * (-at % widest)
            fields = [f for f in fields if f[0] != '|']
            self.types[name] = fields, struct.Struct('>' + ''.join({'*': 'I', 'x': 'B'}.get(f[0], f[0]) for f in fields)), struct.Struct(host)
        return self.types[name]


def convert(data, layout, root):
    """(converted file, {type: number of records}, bytes of the file that no record covers)"""
    found, todo = {}, [(root, 0, 1)]

    def read(name, at):
        big = layout.type(name)[1]
        if at % min(4, big.size) or at + big.size > len(data):
            raise ValueError(f'{name} at {at:#x} is outside the file or not aligned')
        return big.unpack_from(data, at)

    while todo:
        name, at, count = todo.pop()
        fields, big, _ = layout.type(name)
        for at in range(at, at + count * big.size, big.size):
            if (at, name) in found:
                continue
            values = found[at, name] = read(name, at)
            named = {(f[3], f[4]): v for f, v in zip(fields, values) if f[3]}
            for (code, target, expression, _, index), start in zip(fields, values):
                if code != '*' or target == '-' or not start:
                    continue
                n = 0
                if expression in layout.ends:
                    while not layout.ends[expression](read(target, start + n * layout.type(target)[1].size)):
                        n += 1
                    n += 1
                elif expression.startswith('top:'):      # as many as the index lists of these grids use
                    lists = [read('*-', p + 4 * i)[0] for (label, _), p in named.items() if label == expression[4:] and p
                             for i in range(named['columns', 0] * named['rows', 0])]
                    for p in set(lists) - {0}:
                        while (value := read('h', p)[0]) >= 0:
                            n, p = max(n, value + 1), p + 2
                else:
                    n = 1
                    for factor in expression.split('*'):
                        n *= int(factor) if factor.isdigit() else named.get((factor, index), named.get((factor, 0)))
                if n < 0:
                    raise ValueError(f'{name} at {at:#x}: a count of {n}')
                todo.append((target, start, n))

    moved, out, end, last, counts = {}, 0, 0, '', {}
    covered = 0
    order = sorted(found)
    for at, name in order:
        _, big, host = layout.type(name)
        if at < end:
            raise ValueError(f'{name} at {at:#x} overlaps {last}')
        if at > end or name != last:
            out += -out % 8
        moved[at, name] = out
        out += host.size
        end, last = at + big.size, name
        covered += big.size
        counts[name] = counts.get(name, 0) + 1
    image = bytearray(out)
    for key in order:
        fields, _, host = layout.type(key[1])
        host.pack_into(image, moved[key], *(
            v if f[0] not in '*x' else 0xFF if f[0] == 'x' else 0 if f[1] == '-' or not v else moved.get((v, f[1]), 0)
            for f, v in zip(fields, found[key])))
    return bytes(image), counts, len(data) - covered


COURSE = Layout({
    'File': 'start=f f n=i *Segment[n] 4x *Zone[LAST_ZONE] cells=i *Cell[cells] *- *f[1] 4x *- 12x *- 4x *- '
            'objects=i 2i *Object[objects] 4x records=i *Instance[records] sets=i *ModelSet[sets] words=i *ModelRef[words] '
            'r70=i *Record70[r70] x B 2x *Curve[6] *b[1] ra0=i *RecordA0[ra0] *f[1] effects=i *Volume[effects] '
            'triggers=i *Volume[triggers] spawns=i *Spawn[spawns] gates=i *Gate[gates] stories=i *StoryObject[stories] '
            '*List[columns*rows] 4f columns=i rows=i',
    'Segment': 'n=i *Checkpoint[n] *TrackNode[1]',
    'Checkpoint': '2f f 3f 3f f 3f 3f 3f 2b 2x',
    'TrackNode': 'I *TrackCurves[1] *WallFrame[1] n=i *TrackNode[n] 9f I 2f 8x i',
    'TrackCurves': 'n=9i 9*Key[n]',
    'Key': 'i 4f',
    'Curve': 'n=i *Key[n]',
    'WallFrame': '13f',
    'Zone': '4f 2B 2x',
    'List': '*h[LAST_INDEX]',
    'Cell': '3f 3h H *Curve[6] 3f *Triangle[top:t] t=14*List[columns*rows] 4f columns=i rows=i *Quad[top:q] '
            'q=14*List[columns*rows] 4x *- 4x *- 4x *- 4x *- instances=i *Instance[instances] models=i *ModelRef[models] 4x *- 8x '
            '*CellExtra[1] 12x I 2f 4*f[2] 912x',
    'Triangle': '22f',
    'Quad': '28f',
    'CellExtra': '4f',
    'Instance': '*ModelSet[1] 3f 3h 2x 3f',
    'ModelRef': '*ModelSet[1]',
    'ModelSet': 'I n=i *ModelLod[n] *Mesh[1]',
    'ModelLod': 'I *c[NUL] *- f',
    'Mesh': 'I 4f t=i q=i *Triangle[t] *Quad[q]',
    'Object': '2I *ModelSet[1] 3f 3h H 3f f *ObjectAnim[1] *ObjectMotion[1] *ObjectSkeleton[1] *Matrix[1]',
    'Matrix': '12f',
    'ObjectAnim': '2f 4i I 11ObjectTrack',
    'ObjectTrack': '4i n=i *Key[n]',
    'ObjectMotion': '4*f[2] 3f 3h 2x 3f',
    'ObjectSkeleton': 'i *- n=i *MotionRange[n]',
    'MotionRange': '2i 2B x b 4i',
    'Volume': '3f 3h 2x 3f I',
    'Spawn': '3f 3h 2x 3f I',
    'Gate': '3f 3h 2x 2f 4x I',
    'StoryObject': '2x 2B 3f *Curve[6] 9f',
    'Record70': '*- 32x *- 4x *- 4x *- 4x *- 4x *- 4x *- 4x *- 4x *- 16x',
    'RecordA0': '12x *- 4x *- 4x *- 128x',
}, {'LAST_ZONE': lambda zone: not zone[1] > -1.0, 'LAST_INDEX': lambda i: i[0] < 0, 'NUL': lambda c: c[0] == b'\0'})


def pack(data):
    """An .lz file without references, which the game unpacks like any other."""
    packed = b''.join(b'\xff' + data[i:i + 8] for i in range(0, len(data), 8))
    return struct.pack('<II', len(packed), len(data)) + packed


def get(data, layout, at):
    if at + struct.calcsize(layout) > len(data):
        raise ValueError(f'{layout} at {at:#x} is outside the file')
    return struct.unpack_from(layout, data, at)


def swap(data, out, at, layout, count=1, move=0):
    """Turns `count` records at `at` around, into `out` at `at + move`; returns the end of the last one."""
    big = struct.Struct('>' + layout)
    for at in range(at, at + count * big.size, big.size):
        if at + big.size > len(data):
            raise ValueError(f'{layout} at {at:#x} is outside the file')
        struct.pack_into('<' + layout, out, at + move, *big.unpack_from(data, at))
    return at + big.size if count else at


def skeleton(data):
    """.skl: the joints one after the other, each with its name, padded to four bytes"""
    out = bytearray(data)
    if not data:
        return data
    at = swap(data, out, 0, '2H')
    for _ in range(get(data, '>H', 0)[0]):
        at = swap(data, out, at, '2H11f')
        at += (data.index(b'\0', at) - at + 4) // 4 * 4
    return bytes(out)


def motions(data):
    """.mta: offsets of the names and of each motion, which become 64 bits wide; a motion holds the tracks of its joints.
    A few motions are only a header, with fewer joints behind it than it says."""
    count = get(data, '>I', 0)[0]
    offsets = get(data, f'>{count + 1}I', 4)
    old, new = 8 + 4 * count, 16 + 8 * count
    out = bytearray(struct.pack(f'<IxxxxQ{count}Q', count, *(o + new - old for o in offsets)) + data[old:])
    for at in offsets[1:]:
        end = min((o for o in offsets if o > at), default=len(data))
        at = swap(data, out, at, '2H', 1, new - old)
        for _ in range(get(data, '>H', at - 2)[0]):
            if at >= end:
                break
            at = swap(data, out, at, '2H', 1, new - old)
            for _ in range((get(data, '>H', at - 4)[0] & 0x1FF).bit_count()):
                keys = get(data, '>H', at)[0]
                at = swap(data, out, swap(data, out, at, '2H', 1, new - old), '2H3f', keys, new - old)
    return bytes(out)


def motion_list(data):
    """.mal: its offsets stay offsets, so nothing moves"""
    out = bytearray(data)
    swap(data, out, 0, '4sH2B2I2H3I2BHI')
    (count, groups), slots = get(data, '>HB', 4), get(data, '>B', 0x21)[0]
    motions, ranges, key_count, keys = *get(data, '>2I', 8), *get(data, '>H2xI', 16)
    swap(data, out, motions, '2H2B5H2f3I', count)
    swap(data, out, ranges, '2BH', count * slots)
    swap(data, out, keys, '2Hh2BI2H', key_count)
    swap(data, out, get(data, '>I', 0x24)[0], '2HI', groups)
    return bytes(out)
