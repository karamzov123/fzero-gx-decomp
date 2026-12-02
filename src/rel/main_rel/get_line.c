/* get_line.c: the course "line" debug probe. fn_1_106EB0 prints the player's lateral position on its
 * line entry and records it, once per position step, in a 512-sample buffer per lap (`il`);
 * fn_1_1071E8 rebuilds a point, its half-width and normal from a recorded sample. */
#include "types.h"
#include "ppc_intrinsics.h"
#include "fpscr.h"
#include "dolphin/hw_regs.h"
#include "psvec.h"

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

/* one course line entry (0x80 bytes); fn_1_20258 measures it */
typedef struct LineEntry {
    u8 pad_0[0x30];
    f32 unk_30;
    f32 unk_34;
    u8 pad_38[0x4];
    f32 scl_x;
    f32 scl_y;
    u8 pad_44[0x18];
    Vec3 normal;
    f32 unk_68;
    f32 hcylin;
    Vec3 pos;
    u32 flags;
    u8 pad_80[0x80];
    f32 unk_100;
    u8 pad_104[0x4];
    f32 rel_xpos;
} LineEntry;

typedef struct GetLineObj {
    u32 flags;
    u8 pad_4[0x498];
    LineEntry *line;
} GetLineObj;

extern f32 lbl_1_bss_7AC88[2];
extern f32 lbl_1_bss_7AC9C;

extern void OSPanic(const char *, int, const char *, ...);
extern f32 fn_1_20258(LineEntry *, f32 *);
extern u8 *fn_1_C6F70(void);
extern u8 *fn_1_14F04(void);
extern u32 fn_1_17920(u32, void *, f32);
extern u32 fn_1_214C4(void *, u32, f32);
extern void fn_1_A8EB0(s32, s32);
extern void fn_1_A8DD4(const char *, ...);
extern void fn_1_A8E78(const char *);
extern void lbl_8006DBAC(void *);
extern void lbl_8006DC6C(void *);
extern void lbl_8006E15C(f32, f32, f32);
extern void lbl_8006E0B4(f32, f32, f32);
extern void mathutil_mtxA_rotate_z(s32);
extern f32 lbl_8006D668(u32 *);

s16 lbl_1_data_3F428 = -1;

/* `il`, the sample buffer: 512 signed samples per lap row. Initialising the pointer emits it first;
 * the other objects follow in first-access order, as in retail .bss. */
u8 *lbl_1_bss_86EC0 = NULL;
u8 lbl_1_bss_86EC4;
u8 lbl_1_bss_86EC5;
u8 lbl_1_bss_86EC6;
u8 lbl_1_bss_86EC7;
f32 lbl_1_bss_86EC8;
u16 lbl_1_bss_86ECC;
s8 lbl_1_bss_86ECE;

/* MWCC auto-inlines this helper at both uses and also emits its own copy first, which creates the
 * int-to-double constant ahead of fn_1_106EB0's literals (retail .rodata 0x7A48); the link strips
 * the unreferenced copy (strip_allow.txt). */
static f32 get_line_pos(LineEntry *line) {
    return fpscr_floor(line->unk_100 * lbl_1_bss_7AC9C);
}

static inline void get_line_init(GetLineObj *obj) {
    LineEntry *first;

    first = obj->line;
    if (lbl_1_bss_86EC0 != NULL) {
        OSPanic("get_line.c", 0x3b, "get_line.c: il is already used.");
    }
    lbl_1_bss_86EC0 = fn_1_C6F70();
    lbl_1_bss_86EC5 = 0;
    lbl_1_bss_86EC6 = 0;
    lbl_1_bss_86EC7 = 0;
    lbl_1_bss_86EC8 = get_line_pos(first);
    lbl_1_bss_86ECC = 0;
    lbl_1_data_3F428 = -1;
    lbl_1_bss_86EC4 = 1;
}

void fn_1_106EB0(GetLineObj *obj) {
    f32 pos;
    f32 scale;
    s8 val;
    LineEntry *line;
    f32 width;

    if (!lbl_1_bss_86EC4) {
        get_line_init(obj);
    }
    if (obj->flags & 0x04000000) {
        return;
    }
    line = obj->line;
    width = fn_1_20258(line, &scale);
    val = (f32)fpscr_floor(256.0 * (line->rel_xpos / width));
    fn_1_A8EB0(1, 0x1e);
    fn_1_A8DD4("rel_xpos: %6.2f\n", line->rel_xpos);
    fn_1_A8DD4("   scale: %6.2f\n", scale);
    fn_1_A8DD4("   width: %6.2f\n", width);
    fn_1_A8DD4("    OUT?: %s\n", (line->flags & 1) ? "TRUE " : "FALSE");
    if ((line->flags & 0x02200000) || 0.0f == scale) {
        fn_1_A8E78("\n\n");
    } else if (line->flags & 0x01800000) {
        fn_1_A8DD4("  hcylin: %6.2f\n\n", line->hcylin);
    } else if (line->flags & 0x00400000) {
        fn_1_A8DD4("   scl_x: %6.2f\n", line->scl_x);
        fn_1_A8DD4("   scl_y: %6.2f\n", line->scl_y);
    } else {
        OSPanic("get_line.c", 0x6f, "???\n");
    }
    fn_1_A8DD4("     val: %4d\n", val);
    pos = get_line_pos(line);
    if (pos != lbl_1_bss_86EC8) {
        lbl_1_bss_86EC8 = pos;
        lbl_1_bss_86ECC = pos;
        lbl_1_bss_86EC0[lbl_1_bss_86ECC + (lbl_1_bss_86EC7 << 9)] = val;
        lbl_1_bss_86ECE = val;
    }
}

void fn_1_1071C0(void) {
    if (lbl_1_bss_86EC4 != 0) {
        lbl_1_bss_86EC4 = 0;
        lbl_1_bss_86EC0 = 0;
    }
}

#define normal_out(dst, factor) do { \
 f32 z,y,x,s; \
 Vec3 *out=dst; \
 f32 (*a)[4]=(void*)LC_BASE; \
 s=factor; \
 x=a[0][1]; y=a[1][1]; z=a[2][1]; \
 x*=s; y*=s; z*=s; \
 out->x=x; out->y=y; out->z=z; \
} while (0)
/* Translate the locked-cache matrix along one of its columns. */
#define TRANSLATE_COL(p, c, sc) \
 p##x=m[0][c]; p##y=m[1][c]; p##z=m[2][c]; \
 p##wz=m[2][3]; p##wy=m[1][3]; p##wx=m[0][3]; \
 p##s=sc; \
 p##z=p##z*p##s+p##wz; p##y=p##y*p##s+p##wy; p##x=p##x*p##s+p##wx; \
 m[0][3]=p##x; m[1][3]=p##y; m[2][3]=p##z
#define SAMPLE(i) (*(s8 *)(lbl_1_bss_86EC0 + (i) + (lbl_1_bss_86EC7 << 9)))
#define SAMPLE_AT(i) (*(s8 *)(lbl_1_bss_86EC0 + ((i) + (lbl_1_bss_86EC7 << 9))))
#pragma opt_lifetimes off
#pragma opt_dead_assignments off
u32 fn_1_1071E8(u8 *arg0,u32 arg1,void *arg2,void *arg3,void *arg4) {
 f32 az,ay,ax,awz,awy,awx,as;
 f32 bz,by,bx,bwz,bwy,bwx,bs;
 f32 f;
 f32 cz,cy,cx,cwz,cwy,cwx,cs;
 f32 dz,dy,dx,dwy,dwz,dwx,ds;
 f32 loc_C,loc_8;
 s32 v1,v2;
 LineEntry *v4;
 f32 t2;
 f32 pos,sign,width,half;
 f32 (*m)[4]=(void*)LC_BASE;
 u32 t0;
 t0=fn_1_214C4(&loc_8,0,arg1*lbl_1_bss_7AC88[0]);
 fn_1_17920(t0,0,loc_8);
 v1=*(s32*)(arg0+28);
 if(v1==1) v2=0;
 else v2=lbl_1_bss_86EC7%(v1-1)+1;
 v4=(void*)(arg0+(v2<<7)+1024);
 t2=fn_1_20258(v4,&loc_C);
 if(SAMPLE_AT(arg1)==-128) {
  while(arg1!=0 && SAMPLE_AT(arg1)==-128) --arg1;
 }
 if(0.0==loc_C) {
  f32 z,y,x;
  lbl_8006DC6C(v4);
  x=*(volatile f32*)&v4->pos.x;  /* fzgx-allow: S2 volatile view keeps the verified load order */
  y=v4->pos.y; z=v4->pos.z;
  m[0][3]=x;m[1][3]=y;m[2][3]=z;
 } else lbl_8006DBAC(v4);
 if(v4->flags&1) loc_C=-loc_C;
 if(v4->flags&0x02200000) {
  TRANSLATE_COL(a, 0, (t2*(SAMPLE(arg1)/256.0)));
  half=0.0f;
 } else if(v4->flags&0x01800000) {
  if(1.0!=loc_C) lbl_8006E15C(1.0f,loc_C,1.0f);
  mathutil_mtxA_rotate_z((32768.0*(v4->hcylin*(SAMPLE(arg1)/128.0))));
  TRANSLATE_COL(b, 1, (0.5*-v4->unk_68));
  half=0.5*v4->unk_68;
 } else {
  width=0.5*(v4->scl_x/t2);
  pos=SAMPLE(arg1)/256.0;
  sign=pos>0.0f?1.0:-1.0;
  if(1.0!=loc_C) lbl_8006E15C(1.0f,loc_C,1.0f);
  if(PPC_FABS(pos)<width) {
   lbl_8006E0B4(pos*t2,(0.5*-v4->scl_y),0.0f);
  } else if(PPC_FABS(pos)>0.5-width) {
   lbl_8006E0B4((t2*((f64)(0.5*sign)-pos)),(0.5*v4->scl_y),0.0f);
  } else {
   f=(pos-(f32)(sign*width))/(0.5-(f64)(2.0*width));
   TRANSLATE_COL(c, 0, (0.5*(sign*v4->scl_x)));
   mathutil_mtxA_rotate_z((32768.0f*f));
   TRANSLATE_COL(d, 1, (0.5*-v4->scl_y));
  }
  half=0.5*v4->scl_y;
 }
 if(arg4) *(f32*)arg4=half;
 if(arg3) {
  if((v4->flags&0x01400000) || ((v4->flags&0x00800001)==0x00800001 && PPC_FABS(loc_C)>0.5)) {
   if(v4->flags&1) normal_out(arg3,-1.0f);
   else normal_out(arg3,1.0f);
  } else *(Vec3*)arg3=v4->normal;
 }
 psvec_set(arg2,m[2][3],m[1][3],m[0][3]);
 return v4->flags;
}
#pragma opt_dead_assignments reset
#pragma opt_lifetimes reset

void fn_1_10780C(void *arg0, void *arg1, u32 *arg2, void *arg3) {
    u8 *t0;
    struct { u32 a[3]; } loc_14;
    u32 loc_8[3];
    s32 v1;
    s32 v0;
    t0 = fn_1_14F04();
    v0 = lbl_1_bss_86ECC - 1;
    v0 = v0 < 0 ? 511 : v0;
    fn_1_1071E8(t0, v0, &loc_14, 0, 0);
    v1 = lbl_1_bss_86ECC + 1;
    fn_1_1071E8(t0, v1 < 512 ? v1 : 0, loc_8, 0, 0);
    psvec_sub(loc_8, &loc_14, arg2);
    lbl_8006D668(arg2);
    fn_1_1071E8(t0, lbl_1_bss_86ECC, arg0, arg1, arg3);
}
