#!/usr/bin/env python3
"""Run the parts of the host build that need no graphics, sound or console hardware, and check them.

  hostrun.py [--allow-skip] [AREA ...]      areas: math runtime lz arc aram thp audio video saves load collision course motion (default: all)

Builds hostrun.c once per area with the game files it exercises, with the host's gcc, AddressSanitizer and
UndefinedBehaviorSanitizer, and prints per group "ok", "DIFF" (with the first differences) or "CRASH". Exit status 1:
a DIFF, a CRASH or a sanitizer report that is neither in ALLOWED nor what KNOWN expects of that group, or a KNOWN group
that passes. The lz area reads a retail file from orig/ and compares with tools/avlz.py; the audio, video, saves and load
areas (hostrun_data.c) and the course and motion areas (hostrun_course.c, with files that hostconv.py converts at run
time) read the Japanese disc image, audio and video compare with ffmpeg; without those they are "NOT RUN", which gives exit status 3 unless --allow-skip is given.
Nothing from orig/ is written outside build/hostrun/. Needs a configured build (build/GFZE01/include). This is a probe
for faults of the host build, not a proof of the game.
"""
import concurrent.futures as cf, pathlib, re, shutil, subprocess, sys

sys.path[:0] = ['tools', 'tools/consolidate']
import avlz
import hostconv
import linecrypt

# Shifts into the sign bit are defined by every compiler in use, so they are not reported.
FLAGS = ('-std=c11 -fno-common -w -O1 -g -fno-strict-aliasing -fsanitize=address,undefined -fno-sanitize=shift-base -DBUILD_VERSION=0 -DVERSION_GFZE01 '
         '-Iinclude -Ibuild/GFZE01/include').split()
RUNTIME = 'float string mem mem_funcs ansi_fp strtoul strtold scanf mbstring ctype errno'.split()
AREAS = {
    'math': ['src/dol/av/mathutil.c', 'src/dol/av/mathutil_vec.c', 'src/dol/av/mathutil_quat.c', 'src/dol/mtx/mtx44.c',
             'src/rel/main_rel/spline.c'],
    'runtime': [f'src/dol/runtime/{n}.c' for n in RUNTIME] + ['src/dol/__mem.c', 'src/dol/locale.c', 'src/dol/printf.c'],
    'lz': ['src/rel/main_rel/som.c', 'src/rel/sample/_prolog.c'],
    'arc': ['src/dol/arc.c'],
    'aram': ['src/dol/ar/arq.c', 'src/dol/sasnd/sasnd_core.c'],
    'thp': ['src/dol/thp/THPBits.c'],
    'audio': [f'src/dol/adx/{n}.c' for n in 'adx_bsc adx_dcd adx_dcd5 adx_xpnd adx_sjd adx_bahx sj_mem sj_rbf sj_utl sj_crs'.split()] +
             [f'src/dol/ahx/{n}.c' for n in 'ahx_bits ahx_decode ahx_player ahx_synth ahx_synthobj ahx_table ahx_transform'.split()],
}
MPV = ('mpv_bdec mpv_cdec mpv_cmc mpv_dec mpv_deli mpv_emp mpv_err mpv_frm mpv_get mpv_hdec mpv_lib mpv_m2v mpv_mc mpv_mcy mpv_umc '
       'mpv_vlc cftyp422_ppc sfh_main mpvabdec dct_ac dct_fsri dct_ver uty_ppc memcpyd memsetd').split()
AREAS['video'] = [f'src/rel/movie_module/{n}.c' for n in MPV] + [f'src/dol/adx/{n}.c' for n in ('sj_mem', 'sj_utl', 'sj_crs')]
AREAS['saves'] = [f'src/rel/main_rel/{n}.c' for n in ('replay', 'ghost', 'ranking')] + ['src/rel/replay/replay_mode.c']
AREAS['load'] = ['src/rel/main_rel/load.c', 'src/rel/main_rel/som.c', 'src/dol/av/avfile.c']
AREAS['collision'] = [f'src/rel/main_rel/{n}.c' for n in ('coli', 'coli_b', 'phys', 'frustum')] + ['src/dol/av/avcopy.c', *AREAS['math'][:3]]
AREAS['course'] = [f'src/rel/main_rel/{n}.c' for n in ('stcoli', 'coli', 'enemy_ctrl', 'background_b', 'background_c', 'som')] + AREAS['math'][:3]
AREAS['motion'] = [f'src/rel/main_rel/{n}.c' for n in ('motasglist', 'motasglist_b', 'game_b')] + AREAS['math'][:3]
HARNESS = dict.fromkeys(('audio', 'video', 'saves', 'load', 'collision'), 'hostrun_data.c') | dict.fromkeys(('course', 'motion'), 'hostrun_course.c')
ALLOWED = [     # sanitizer reports of groups that pass: a listed fault of the original, and a row pointer that only reaches words
    r"src/rel/main_rel/replay\.c:\d+:\d+: runtime error: index \d out of bounds for type 'u8 \[4\]'",
    r"src/dol/ahx/ahx_decode\.c:\d+:\d+: runtime error: member access within misaligned address \w+ for type 'struct AhxDecoder'",
]
KNOWN = {       # what each line a known group prints has to match
    'math: quaternion between opposite vectors': 'rotates a vector onto its opposite: ',
    'spline: cubic spline with two keys': r'heap-buffer-overflow at spline_init src/rel/main_rel/spline\.c',
    'arc: the same archive in disc byte order': r'OSPanic arc\.c:\d+ .*bad archive format',
    'saves: ghost position of zero': r'0\.0 packs to \w+, more than its 21 bits',
}
OUT = pathlib.Path('build/hostrun')
DISC = next(iter(sorted(pathlib.Path('orig').glob('GFZJ01*.iso'))), pathlib.Path('orig/GFZJ01.iso'))      # the Japanese disc image, for the areas that need game files
LZ_FILE = pathlib.Path('orig/GFZE01/files/enemy_line/line__.bin')


def sh(*cmd):
    p = subprocess.run(cmd, capture_output=True, text=True, errors='replace')
    if p.returncode:
        raise SystemExit(f'{" ".join(cmd)}\n{p.stderr[:3000]}')
    return p.stdout


def disc_file(name):
    out = OUT / 'disc' / name.replace('/', '_')
    if not out.exists():
        out.parent.mkdir(exist_ok=True)
        sh('build/tools/dtk', 'vfs', 'cp', f'{DISC}:files/{name}', str(out))
    return out


def ffmpeg(out, *args):
    sh('ffmpeg', '-v', 'error', '-y', *map(str, args), str(out))
    return str(out)


def audio_args():
    adx = disc_file('snd/adx_bgm/missionclear.adx')
    ahx = disc_file('snd/ahx/zoda_9.ahx')
    # ffmpeg multiplies by the scale of a block, CRI's decoder by the scale plus one.
    data = bytearray(adx.read_bytes())
    for i in range(4 + int.from_bytes(data[2:4], 'big'), len(data) - 18, 18):
        if data[i] & 0x80:
            break
        data[i:i + 2] = (int.from_bytes(data[i:i + 2], 'big') + 1).to_bytes(2, 'big')
    scaled = OUT / 'scaled.adx'
    scaled.write_bytes(data)
    # An AHX frame is a layer II frame of 160 kbit/s that ends early. Filled up to its nominal 1044 bytes, any decoder takes it.
    data = ahx.read_bytes()
    frames = re.split(rb'(?=\xff\xf5\xe0\xc0)', data[4 + int.from_bytes(data[2:4], 'big'):])
    mp2 = OUT / 'ahx.mp2'
    mp2.write_bytes(b''.join(f.ljust(1044, b'\0') for f in frames if f[:4] == b'\xff\xf5\xe0\xc0'))
    return [str(adx), ffmpeg(OUT / 'adx.pcm', '-i', scaled, '-f', 's16le'),
            str(ahx), ffmpeg(OUT / 'ahx.pcm', '-f', 'mp3', '-i', mp2, '-f', 's16le')]


def video_args():
    movie = disc_file('movie/ending/AGS.sfd')
    stream = OUT / 'movie.m1v'
    ffmpeg(stream, '-i', movie, '-map', '0:v', '-frames:v', 60, '-c', 'copy', '-f', 'mpeg1video')
    stream.write_bytes(stream.read_bytes() + b'\0\0\1\xb7')     # the end code, as in a whole movie
    return [str(stream), ffmpeg(OUT / 'movie.yuv', '-f', 'mpegvideo', '-i', stream, '-fps_mode', 'passthrough', '-f', 'rawvideo')]


def saves_args():
    return [str(disc_file(f'staff_ghost/ghost{n}.dat')) for n in (1, 15, 32, 36)]


def load_args():
    packed = disc_file('chara/arc/arrow_sel_500.arc.lz')
    reference = OUT / 'load_reference.bin'
    reference.write_bytes(avlz.decompress(packed.read_bytes()))
    return [str(packed), str(reference)]


def disc_folder(name):
    out = OUT / 'disc' / f'{name}_all'
    if not out.exists() or not any(out.iterdir()):      # empty after a run that was stopped
        out.mkdir(parents=True, exist_ok=True)
        sh('build/tools/dtk', 'vfs', 'cp', '--no-decompress', f'{DISC}:files/{name}', str(out))
    return out


def course_args():
    args = []
    for path in sorted(disc_folder('stage').rglob('COLI_COURSE*.lz')):
        name, original = path.name, avlz.decompress(path.read_bytes())
        for label, data in ((f'course{name[11:13]}', original), (name, hostconv.pack(hostconv.convert(original, hostconv.COURSE, 'File')[0]))):
            (OUT / label).write_bytes(data)
            args += [label, str(OUT / label)]
    for path in disc_folder('enemy_line').rglob('line[0-9]*.bin'):
        args += [path.name, str(path)]
    return args


def motion_args():
    args, readers = [], {'.skl': hostconv.skeleton, '.mta': hostconv.motions, '.mal': hostconv.motion_list}
    out = OUT / 'motion_files'
    out.mkdir(exist_ok=True)
    for path in sorted(disc_folder('motion').rglob('*.m*')) + sorted(disc_folder('motion').rglob('*.skl')):
        data = path.read_bytes()
        (out / path.name).write_bytes(readers[path.suffix](data))
        args += [path.name, str(out / path.name), '=' + path.name, str(path)]
    return args


def build(area):
    objs = []
    for src in AREAS[area]:
        obj = OUT / f'{area}__{pathlib.Path(src).stem}.o'
        sh('gcc', *FLAGS, '-ffreestanding', '-c', src, '-o', str(obj))
        objs.append(str(obj))
    if area == 'runtime':    # the game's runtime gets a g_ prefix, so that the host's stays usable as the reference
        names = {f[-1] for o in objs for f in (l.split() for l in sh('nm', '--defined-only', '-g', o).splitlines()) if f}
        renames = OUT / 'renames.txt'
        renames.write_text(''.join(f'{n} g_{n}\n' for n in sorted(names) if not n.startswith(('__asan', '__odr', '__ubsan'))))
        for o in objs:
            sh('objcopy', f'--redefine-syms={renames}', o)
    harness = OUT / f'{area}__hostrun.o'
    sh('gcc', *FLAGS, f'-DHOSTRUN_{area.upper()}', '-c',
       f'tools/consolidate/{HARNESS.get(area, "hostrun.c")}', '-o', str(harness))
    exe = OUT / area
    # What the files reference and nothing here calls (graphics, DVD, OS) stays unresolved.
    sh('gcc', *FLAGS, '-no-pie', '-Wl,--unresolved-symbols=ignore-all', str(harness), *objs, '-lm', '-o', str(exe))
    return exe


def run(area):
    args = []
    if area == 'lz':
        if not LZ_FILE.exists():
            return f'NOT RUN lz: {LZ_FILE} is absent\n'
        reference = OUT / 'lz_reference.bin'
        packed = OUT / 'lz_packed.bin'
        packed.write_bytes(linecrypt.crypt(LZ_FILE.read_bytes(), 'INT'))
        reference.write_bytes(avlz.decompress(packed.read_bytes()))
        args = [str(packed), str(reference)]
    if area + '_args' in globals():
        if not DISC.exists() or area in ('audio', 'video') and not shutil.which('ffmpeg'):
            return f'NOT RUN {area}: needs {DISC}, and ffmpeg for audio and video\n'
        args = globals()[area + '_args']()
    return execute(build(area), *args)


def execute(program, *args):
    """What a program of hostrun.c's groups wrote, sanitizer reports in place; its own end counts as a group."""
    p = subprocess.run([str(program), *args], stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, errors='replace',
                       env={'ASAN_OPTIONS': 'detect_leaks=0:exitcode=99', 'UBSAN_OPTIONS': 'print_stacktrace=0'})
    return p.stdout + (f'CRASH {program.name}: the program itself ended with status {p.returncode}\n' if p.returncode else '')


def judge(text, known, allowed=()):
    """Prints the groups of execute()'s text and returns how many did not end as they should."""
    count = dict.fromkeys(('ok', 'DIFF', 'CRASH', 'known', 'unexpected'), 0)
    for body, state, name, reason in re.findall(r'(?ms)(.*?)^(ok|DIFF|CRASH) ([^\n]*)\n(?:    known: ([^\n]*)\n)?', text):
        reports = {re.sub(r':\d+:\d+: |0x[0-9a-f]+|-?\d+', '', l): l for l in body.splitlines()[::-1]     # the first of each kind in a file
                   if 'runtime error:' in l and not any(re.search(a, l) for a in allowed)}
        lines = [l.strip()[:200] for l in reports.values()]
        for error, trace in re.findall(r'(?s)ERROR: AddressSanitizer: (\S+)(.*?)(?=\n\n|$)', body):
            frame = re.search(r' in (\S+ (?:src/|\S*tools/)\S+)', trace)
            lines.append(f'{error} at {frame[1] if frame else "?"}')
        plain = [l.strip() for l in body.splitlines() if re.match(r'    [^ #]', l)]
        faults = lines + [l for l in plain if not l.startswith('note: ')]
        expected = known.get(re.sub(r' \(\d+ checks.*', '', name)) if reason else None
        print(''.join(f'    {l}\n' for l in plain + lines) + f'{state} {name}' + (f'\n    known: {reason}' if reason else ''))
        if reason:
            good = state != 'ok' and expected and faults and all(re.search(expected, l) for l in faults)
            problem = 'passes; take it out of the known groups' if state == 'ok' else 'does not fail in the way KNOWN expects'
        else:
            good, problem = state == 'ok' and not lines, 'a sanitizer report that is not allowed'
        if not good and (reason or state == 'ok'):
            print('    UNEXPECTED: ' + problem)
        count[state] += 1
        count['known'] += bool(reason)
        count['unexpected'] += not good
    print('{ok} groups ok, {DIFF} differ, {CRASH} crash; {known} are known, {unexpected} unexpected'.format(**count))
    return count['unexpected']


def main():
    allow_skip = '--allow-skip' in sys.argv[1:]
    areas = [a for a in sys.argv[1:] if a != '--allow-skip'] or list(AREAS)
    if not set(areas) <= set(AREAS):
        raise SystemExit(__doc__)
    OUT.mkdir(parents=True, exist_ok=True)
    with cf.ThreadPoolExecutor(3) as pool:
        results = list(pool.map(run, areas))
    print(''.join(r for r in results if r.startswith('NOT RUN')), end='')
    if judge(''.join(results), KNOWN, ALLOWED):
        raise SystemExit(1)
    skipped = sum(r.startswith('NOT RUN') for r in results)
    if skipped:
        print(f'{skipped} of {len(areas)} areas were NOT RUN')
        if not allow_skip:
            raise SystemExit(3)


if __name__ == '__main__':
    main()
