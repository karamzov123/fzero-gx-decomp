/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
/* get_line.c: the course "line" debug probe. get_line_update prints the player's lateral position on its
 * line entry and records it, once per position step, in a 512-sample buffer per lap (`il`);
 * get_line_sample_point rebuilds a point, its half-width and normal from a recorded sample. */
#include "types.h"
#include "dol/mathutil.h"
#include "dolphin/os/OSError.h"
#include "ppc_intrinsics.h"
#include "fpscr.h"
#include "dolphin/hw_regs.h"
#include "game/vec3.h"
#include "mathutil_mtxA_set_translate.h"
#include "mathutil_mtxA_translate_col.h"
#include "mathutil_mtxA_translate_y.h"
#include "mathutil_mtxA_y_axis_scaled.h"
#include "psvec.h"

/* one course line entry (0x80 bytes); coli_get_road_width measures it */
typedef struct LineEntry {
    u8 pad_0[0x30];
    f32 scale_x;
    f32 scale_y;
    u8 pad_38[0x4];
    f32 capsule_flat_width;
    f32 capsule_diameter;
    u8 pad_44[0x18];
    Vec3 normal;
    f32 road_flat_width;
    f32 hcylin;
    Vec3 pos;
    u32 m_search;
    u8 pad_80[0x80];
    f32 lap_distance;
    u8 pad_104[0x4];
    f32 rel_xpos;
} LineEntry;

typedef struct GetLineObj {
    u32 flags;
    u8 pad_4[0x498];
    LineEntry *line;
} GetLineObj;

typedef struct LineEntryGroup {
    u8 pad_0[0x1C];
    s32 count;
} LineEntryGroup;

extern f32 enemy_ctrl_line_step;
extern f32 enemy_ctrl_line_scale;

extern f32 coli_get_road_width(LineEntry *, f32 *);
extern u8 *enemy_ctrl_get_line_data(void);
extern u8 *coli_get_state(void);
extern void coli_calc_road_frames(s32 index, f32 t, void *curve_cache);
extern s32 coli_find_sect_at_distance(f32 *, s32, f32);
extern void debug_text_set_pos_in_cells(s32, s32);
extern void debug_text_printf(const char *, ...);
extern void debug_text_puts(const char *);
extern void mathutil_mtxA_rotate_z(s32);
s16 get_line_unread_minus_one = -1;

/* `il`, the sample buffer: 512 signed samples per lap row. Initialising the pointer emits it first;
 * the other objects follow in first-access order, as in retail .bss. */
u8 *get_line_samples = NULL;
u8 get_line_active;
u8 get_line_cleared_on_init_a;
u8 get_line_cleared_on_init_b;
u8 get_line_current_line;
f32 get_line_last_pos;
u16 get_line_sample_index;
s8 get_line_last_value;

/* MWCC auto-inlines this helper at both uses and also emits its own copy first, which creates the
 * int-to-double constant ahead of get_line_update's literals (retail .rodata 0x7A48); the link strips
 * the unreferenced copy (strip_allow.txt). */
static f32 get_line_pos(LineEntry *line) {
    return fpscr_floor(line->lap_distance * enemy_ctrl_line_scale);
}

static inline void get_line_init(GetLineObj *obj) {
    LineEntry *first;

    first = obj->line;
    if (get_line_samples != NULL) {
        OSPanic("get_line.c", 0x3b, "get_line.c: il is already used.");
    }
    get_line_samples = enemy_ctrl_get_line_data();
    get_line_cleared_on_init_a = 0;
    get_line_cleared_on_init_b = 0;
    get_line_current_line = 0;
    get_line_last_pos = get_line_pos(first);
    get_line_sample_index = 0;
    get_line_unread_minus_one = -1;
    get_line_active = 1;
}

void get_line_update(GetLineObj *obj) {
    f32 pos;
    f32 scale;
    s8 val;
    LineEntry *line;
    f32 width;

    if (!get_line_active) {
        get_line_init(obj);
    }
    if (obj->flags & 0x04000000) {
        return;
    }
    line = obj->line;
    width = coli_get_road_width(line, &scale);
    val = (f32)fpscr_floor(256.0 * (line->rel_xpos / width));
    debug_text_set_pos_in_cells(1, 0x1e);
    debug_text_printf("rel_xpos: %6.2f\n", line->rel_xpos);
    debug_text_printf("   scale: %6.2f\n", scale);
    debug_text_printf("   width: %6.2f\n", width);
    debug_text_printf("    OUT?: %s\n", (line->m_search & 1) ? "TRUE " : "FALSE");
    if ((line->m_search & 0x02200000) || 0.0f == scale) {
        debug_text_puts("\n\n");
    } else if (line->m_search & 0x01800000) {
        debug_text_printf("  hcylin: %6.2f\n\n", line->hcylin);
    } else if (line->m_search & 0x00400000) {
        debug_text_printf("   scl_x: %6.2f\n", line->capsule_flat_width);
        debug_text_printf("   scl_y: %6.2f\n", line->capsule_diameter);
    } else {
        OSPanic("get_line.c", 0x6f, "???\n");
    }
    debug_text_printf("     val: %4d\n", val);
    pos = get_line_pos(line);
    if (pos != get_line_last_pos) {
        get_line_last_pos = pos;
        get_line_sample_index = pos;
        get_line_samples[get_line_sample_index + (get_line_current_line << 9)] = val;
        get_line_last_value = val;
    }
}

void get_line_clear(void) {
    if (get_line_active != 0) {
        get_line_active = 0;
        get_line_samples = 0;
    }
}

#define SAMPLE(i) (*(s8 *)(get_line_samples + (i) + (get_line_current_line << 9)))
#define SAMPLE_AT(i) (*(s8 *)(get_line_samples + ((i) + (get_line_current_line << 9))))
u32 get_line_sample_point(u8 *state,u32 sample_index,void *out_pos,void *out_up,void *out_half_height) {
 LineEntryGroup *group = (LineEntryGroup *)state;
 f32 ratio,sect_ratio;
 s32 record_count,probe_index;
 LineEntry *probe;
 f32 road_width;
 f32 pos,sign,width,half;
 f32 (*m)[4]=(void*)LC_BASE;
 u32 sect;
 sect=coli_find_sect_at_distance(&sect_ratio,0,sample_index*enemy_ctrl_line_step);
 coli_calc_road_frames(sect, sect_ratio, 0);
 record_count=group->count;
 if(record_count==1) probe_index=0;
 else probe_index=get_line_current_line%(record_count-1)+1;
 probe=(void*)(state+(probe_index<<7)+1024);
 road_width=coli_get_road_width(probe,&ratio);
 if(SAMPLE_AT(sample_index)==-128) {
  while(sample_index!=0 && SAMPLE_AT(sample_index)==-128) --sample_index;
 }
 if(0.0==ratio) {
  mathutil_mtxA_set_3x3(probe);
  mathutil_mtxA_set_translate(&probe->pos);
 } else mathutil_mtxA_from_mtx(probe);
 if(probe->m_search&1) ratio=-ratio;
 if(probe->m_search&0x02200000) {
  mathutil_mtxA_translate_x(road_width*(SAMPLE(sample_index)/256.0));
  half=0.0f;
 } else if(probe->m_search&0x01800000) {
  if(1.0!=ratio) mathutil_mtxA_scale_xyz(1.0f,ratio,1.0f);
  mathutil_mtxA_rotate_z(32768.0*(probe->hcylin*(SAMPLE(sample_index)/128.0)));
  mathutil_mtxA_translate_y(0.5*-probe->road_flat_width);
  half=0.5*probe->road_flat_width;
 } else {
  width=0.5*(probe->capsule_flat_width/road_width);
  pos=SAMPLE(sample_index)/256.0;
  sign=pos>0.0f?1.0:-1.0;
  if(1.0!=ratio) mathutil_mtxA_scale_xyz(1.0f,ratio,1.0f);
  if(PPC_FABS(pos)<width) {
   mathutil_mtxA_translate_xyz(pos*road_width,(0.5*-probe->capsule_diameter),0.0f);
  } else if(PPC_FABS(pos)>0.5-width) {
   mathutil_mtxA_translate_xyz((road_width*(0.5*sign-pos)),(0.5*probe->capsule_diameter),0.0f);
  } else {
   pos=(pos-sign*width)/(0.5-2.0*width);
   mathutil_mtxA_translate_x(0.5*(sign*probe->capsule_flat_width));
   mathutil_mtxA_rotate_z(32768.0f*pos);
   mathutil_mtxA_translate_y(0.5*-probe->capsule_diameter);
  }
  half=0.5*probe->capsule_diameter;
 }
 if(out_half_height) *(f32*)out_half_height=half;
 if(out_up) {
  if((probe->m_search&0x01400000) || ((probe->m_search&0x00800001)==0x00800001 && PPC_FABS(ratio)>0.5)) {
   if(probe->m_search&1) mathutil_mtxA_y_axis_scaled(out_up,-1.0f);
   else mathutil_mtxA_y_axis_scaled(out_up,1.0f);
  } else *(Vec3*)out_up=probe->normal;
 }
 psvec_set(out_pos,m[2][3],m[1][3],m[0][3]);
 return probe->m_search;
}

u32 get_line_get_cur_frame(void *out_pos, void *out_up, u32 *out_forward, void *out_half_height) {
    u8 *coli_state;
    struct { u32 a[3]; } prev_pos;
    u32 next_pos[3];
    s32 next_index;
    s32 prev_index;
    coli_state = coli_get_state();
    prev_index = get_line_sample_index - 1;
    prev_index = prev_index < 0 ? 511 : prev_index;
    get_line_sample_point(coli_state, prev_index, &prev_pos, 0, 0);
    next_index = get_line_sample_index + 1;
    get_line_sample_point(coli_state, next_index < 512 ? next_index : 0, next_pos, 0, 0);
    psvec_sub(next_pos, &prev_pos, out_forward);
    mathutil_vec_normalize_len(out_forward);
    return get_line_sample_point(coli_state, get_line_sample_index, out_pos, out_up, out_half_height);
}
