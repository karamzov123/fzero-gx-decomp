#!/usr/bin/env python3
"""byteoffs.py [FILE...]: literal offsets added to a byte or void pointer in game code, by clang's AST.

`(u8 *)body + 0x244` reads another field as soon as a pointer before it is 8 bytes. Use the member, or offsetof where retail
forms the address in that order. What may stay is a walk over bytes with a fixed layout (text, pixels, files): KNOWN lists
the functions. Exit status 1 when there is any other. Prints FILE:LINE FUNCTION: SOURCE. Needs clang and the generated headers of a GFZE01 build; about 10 s."""
import concurrent.futures as cf, glob, json, re, subprocess, sys

# functions read on 2026-12-25 whose offsets walk text, pixels, tables or file records of a fixed layout
KNOWN = {
    'src/rel/main_rel/font.c': 'font_print',
    'src/rel/main_rel/bg_cas_c.c': 'emb_projection_init_textures',
    'src/rel/main_rel/som.c': 'som_decode_lzss_mem',
    'src/rel/main_rel/motasglist_b.c': 'skl_init skl_set_motion',
    'src/rel/main_rel/spline_d.c': 'game_progress_scramble game_progress_unscramble',
    'src/rel/main_rel/sel_static_disp_d.c': 'parts_get_car_name',
    'src/rel/main_rel/reset.c': 'reset_restart_system',
    'src/rel/main_rel/memcard.c': 'memcard_update_save_sector_mode memcard_scale_texture memcard_update_game_save memcard_apply_game_data memcard_store_race_settings',
    'src/rel/main_rel/_prolog_b.c': 'pad_update_repeat',
    'src/rel/main_rel/rob.c': 'rob_update_talk',
    'src/rel/main_rel/_prolog.c': 'main_load_car_data',
    'src/rel/main_rel/bitmap.c': 'bitmap_load_common',
    'src/rel/main_rel/driver_b.c': 'draw2d_points',
    'src/rel/option/name_entry.c': 'option_name_entry_line_task',
    'src/rel/sample/_prolog.c': 'sample_lz_decode_impl',
    'src/rel/title/name_entry.c': 'title_name_entry_line_task',
    'src/rel/title/operation.c': 'operation_menu_init',
    'src/rel/sel/record.c': 'record_erase_course',
    'src/rel/sel/name_entry.c': 'name_entry_line_task',
    'src/dol/sasnd/sasnd_voice.c': 'SndExecCommand',
    'src/dol/sasnd/sasnd_seq.c': 'SndExecSeqCommand SndRunSeqs',
    'src/dol/sasnd/sasnd_core.c': 'SndLoadBank',
    'src/dol/sasnd/sasnd_ctrl.c': 'SndLoadListSlots',
    'src/dol/sasnd/sasnd_track.c': 'SndLoadTrackRecord',
    'src/dol/av/avmaterial.c': 'av_material_init',
    'src/dol/av/mmu.c': 'mmu_alloc_pte mmu_find_pte',
    'src/dol/av/avdisp.c': 'av_disp_draw_effective_material',
    'src/dol/av/avcopy.c': 'av_copy_memcpy_lc av_copy_memset_lc av_copy_memcpy_words',
}


def run(f):
    r=subprocess.run(['clang','--target=x86_64-linux-gnu','-std=c11','-ffreestanding','-fsyntax-only','-w','-ferror-limit=0','-Iinclude','-Ibuild/GFZE01/include','-DVERSION=0','-DBUILD_VERSION=0','-Xclang','-ast-dump=json',f],capture_output=True).stdout
    try: root=json.loads(r)
    except Exception as e: return [(f,0,'?','PARSE '+str(e)[:40])]
    src=open(f,encoding='latin-1').read().split('\n'); out=set(); st={'line':0,'file':f}
    def lit(n):
        while n.get('kind') in('ImplicitCastExpr','ParenExpr','CStyleCastExpr') and n.get('inner'): n=n['inner'][-1]
        if n.get('kind')=='IntegerLiteral': return int(n['value'])
        if n.get('kind')=='BinaryOperator' and n['opcode'] in '*+':
            a,b=map(lit,n['inner'])
            if n['opcode']=='*': return a or b
            return a if a is not None else b
    def loc(l):
        if 'expansionLoc' in l: l=l['expansionLoc']; mac=True
        if 'file' in l: st['file']=l['file']
        if 'line' in l: st['line']=l['line']
    def walk(n):
        if not isinstance(n,dict): return
        if 'loc' in n: 
            for k in ('spellingLoc','expansionLoc'):
                if k in n['loc']: loc(n['loc'][k])
            loc(n['loc'])
        rg=n.get('range',{}).get('begin',{})
        for k in ('spellingLoc','expansionLoc'):
            if k in rg: loc(rg[k])
        loc(rg); ln,fl=st['line'],st['file']
        e=n.get('range',{}).get('end',{})
        for k in ('spellingLoc','expansionLoc'):
            if k in e: loc(e[k])
        loc(e)
        if n.get('kind')=='FunctionDecl' and fl==f: st['fn']=n.get('name','?')
        if fl==f and n.get('kind') in('BinaryOperator','CompoundAssignOperator') and n.get('opcode') in('+','-','+=','-='):
            t=n['type']; q=t.get('desugaredQualType',t['qualType'])
            if re.fullmatch(r'(const |volatile )*(unsigned char|signed char|char|void|u8|s8|BOOL8|Uint8|Sint8) \*( ?const)?',q):
                v=[lit(x) for x in n['inner']]
                v=[x for x in v if x is not None and x>=4]
                if v: out.add((f,ln,st.get('fn','?'),src[ln-1].strip()[:130]))
        for c in n.get('inner',[]): walk(c)
    sys.setrecursionlimit(100000); walk(root); return sorted(out)


if __name__ == '__main__':
    fs = sys.argv[1:] or [f for f in glob.glob('src/rel/**/*.c', recursive=True) if 'movie_module' not in f] + \
        [f for f in glob.glob('src/dol/**/*.c', recursive=True) if re.search(r'/(av|render|lg|sasnd|font|game|main)', f)]
    n = known = 0
    with cf.ProcessPoolExecutor(12) as ex:
        for o in ex.map(run, fs):
            for x in o:
                if x[2] in KNOWN.get(x[0], '').split():
                    known += 1
                    continue
                print('%s:%d %s: %s' % x)
                n += 1
    print('%d files, %d literal byte offsets, %d known' % (len(fs), n, known))
    sys.exit(n > 0)
