/* Previously matched Japan/PAL units of emb_paste_editor.c, retained until that TU matches those releases as one unit. */
#include "types.h"
#include "ppc_intrinsics.h"
#include "rel/customize/globals.h"
#include "rel/customize/emb_paste_editor.h"


extern u8 lbl_3_bss_8F200[];
extern void fn_1_FC414(void *, int);
extern u8 lbl_3_bss_A1778[12];
extern s16 lbl_1_bss_96A;
extern void fn_1_4A00(int, int, u32);
extern void fn_1_FDFF4(void);
extern void fn_1_435C(u32);
extern void fn_1_426C(s16);
extern void fn_80008BA8(struct Sig_fn_8004E278_fn_8004E278_Arg0 *, u32, u32);
extern void fn_80008BEC(struct Sig_fn_8004E278_fn_8004E278_Arg0 *, int, u32);
extern u16 lbl_1_bss_9F8[];
extern u8 lbl_3_rodata_4C8[0xc];
extern u8 lbl_3_rodata_4D4[0xc];
extern u32 lbl_801A6410;
extern u32 lbl_801A66B4;
extern u8 lbl_3_data_3234[168];
extern u8 lbl_3_data_3360__fzgx_offset_0[];
extern u8 lbl_3_data_336C__fzgx_offset_0[];
extern u8 lbl_3_data_3370__fzgx_offset_0[];
extern u8 lbl_3_data_3380__fzgx_offset_0[];
extern u8 lbl_3_data_3388__fzgx_offset_0[];
extern u8 lbl_3_data_3398__fzgx_offset_0[];
extern u8 lbl_3_data_33A8__fzgx_offset_0[];
extern u8 lbl_3_data_33BC__fzgx_offset_0[];
extern u8 lbl_3_data_33CC__fzgx_offset_0[];
extern u8 lbl_3_data_33DC__fzgx_offset_0[];
extern u8 lbl_3_data_33E4__fzgx_offset_0[];
extern u8 lbl_3_data_33F0__fzgx_offset_0[];
extern u8 lbl_3_data_33F8__fzgx_offset_0[];
extern u8 lbl_3_data_3400__fzgx_offset_0[];
extern u8 lbl_3_data_3408__fzgx_offset_0[];
extern u8 lbl_3_data_3410__fzgx_offset_0[];
extern u8 lbl_3_data_3420__fzgx_offset_0[];
extern u8 lbl_3_data_342C__fzgx_offset_0[];
extern u8 lbl_3_data_3444__fzgx_offset_0[];

/* fzgx:begin fn_3_104C4 noprologue */
#include "types.h"
#include "ppc_intrinsics.h"
#include "rel/customize/globals.h"
#include "rel/customize/emb_paste_editor.h"
#include "psvec.h"
#include "rel/customize/emb_memcard.h"
#include "rel/main_rel/game.h"




typedef struct {
    u16 unk_0;
    u8 pad_2[0x6];
    u16 unk_8;
    u8 pad_A[0x6];
    u16 unk_10;
    u16 unk_12;
} PadInput;

struct Sig_fn_8004E278_fn_8004E278_Arg0 {
    u32 unk_0;
};

typedef struct {
    u8 pad_0[0x24];
    u32 unk_24;
    u8 pad_28[0x4];
    void *unk_2C;
} Entry_1_bss_77380;

struct fn_3_12FD4_Arg3 {
    f32 unk_0;
};

struct fn_3_12FD4_Arg4 {
    f32 unk_0;
};

typedef struct { f32 x, y, z; } Vec;

typedef struct {
    u8 pad_0[0x4];
    u32 unk_4;
    u8 pad_8[0x2058];
} fn_3_113AC_2_PasteEntry;

typedef struct {
    u8 pad_0[0x7];
    u8 unk_7;
    u8 pad_8[0x18];
    fn_3_113AC_2_PasteEntry unk_20[4];
    u8 pad_81A0[0x20];
} fn_3_113AC_PasteSlot;

typedef struct {
    f32 stick_x;
    f32 stick_y;
    f32 substick_x;
    f32 substick_y;
    f32 trigger_l;
    f32 trigger_r;
    u8 pad_18[0x8];
} AnalogPad;

typedef struct {
    u8 pad_000[0x328];
    s8 state;
    u8 pad_329[0x67];
    u32 flags;
    u8 pad_394[0xc];
    s16 *indices;
} Customize;

typedef struct { u32 x; u32 y; u32 z; } fn_3_12E4C_Vec3;

typedef struct LoadResult { u8 bytes[0x5C]; } LoadResult;

typedef struct {
    u32 x;
    u32 y;
    u32 z;
} Vec3u;

typedef struct {
    u8 pad_0[0x390];
    u32 flags;
    u8 pad_394[0xC];
    void *disp;
} Car;
extern Entry_1_bss_77380 lbl_1_bss_77380[2][128];
extern u8 lbl_3_bss_9F664;
extern u8 lbl_3_bss_9F664__fzgx_offset_1[43];
extern u32 lbl_801A6410;
extern void fn_1_B9BE0(void);
extern u8 fn_1_B7C00(void);
extern int fn_1_B7E98(int index);
extern void fn_1_B9CCC(s32 index, u32 flags);
extern u8 fn_1_B7CD4(void);
extern s32 fn_1_45D0();
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern void fn_1_B9C0C(void);
extern void fn_1_FE004(void);
extern u32 lbl_3_rodata_288[60];
extern void fn_1_A2D84(u32 arg0);
extern void fn_80008BEC(void *dest, int value, u32 size);
extern void fn_1_FC414(void *arg0, void *arg1);
extern void fn_3_11994();

extern int fn_3_11930(void);
extern void lbl_8006D5A4(Vec *a, Vec *b, Vec *out, f32 t);
extern u32 camera_update_state(void *);
extern void fn_3_11A38(void);
extern void fzgx_touch(void *);
extern u32 lbl_801A66B4;
extern s32 fn_1_1310E0(void);
extern u32 fn_1_B7F08(void);
extern void fn_3_12D4(void);
extern void fn_1_130EE8(u32 arg0, u32 arg1);
extern void fn_1_130F98(void);
extern void fn_1_131004(void);
extern void fn_1_131050(u32 value, u32 state);
extern void fn_3_11974(void);
extern void fn_3_131C(s32 arg0, void *arg1);
extern void fn_3_14C4();
extern u8 lbl_3_data_1A44__fzgx_offset_0[];
extern u8 lbl_3_data_1A6C__fzgx_offset_0[];
extern u8 lbl_3_data_1A70__fzgx_offset_0[];
extern u8 lbl_3_data_1ACC__fzgx_offset_0[];
extern u8 lbl_3_data_1B24__fzgx_offset_0[];
extern u8 lbl_3_data_1BB4__fzgx_offset_0[];
extern u8 lbl_3_data_1C04__fzgx_offset_0[];
extern AnalogPad lbl_1_bss_BF0[];
extern void fn_3_12E4C(Customize *self, u8 index, fn_3_12E4C_Vec3 *first, fn_3_12E4C_Vec3 *second);
extern void lbl_8006D758(void);
extern void mathutil_mtxA_rotate_y(s16);
extern void mathutil_mtxA_rotate_x(s16);
extern void fn_80072558(void);
extern void lbl_8006E1B0(void *, void *);
extern void fn_8006E250(void *, void *);
extern u32 lbl_3_bss_7ED58[18];
extern u32 lbl_3_data_1A18;
extern void fn_1_C1394(u32 *arg0);
extern void fn_1_46B4(u32 arg0, u32 arg1, const char *arg2, int arg3);
extern void lbl_8006DCA4(void);
extern void lbl_8006E1D8(struct fn_3_12E4C_Vec3 *, f32, f32, f32);
extern void fn_1_7BCCC(struct fn_3_12E4C_Vec3 *);
extern u32 fn_1_7BD6C(s32 mask);
extern void fn_80074CF4(f32 arg0, f32 arg1, f32 arg2);
extern void fn_3_E6F8(void);
extern int fn_1_FD324(void *arg0);
extern void fn_1_FDC00(void);
extern void fn_1_FD27C(void);
extern void fn_1_4A00(s32 enabled, u8 mode, void *value);
extern void fn_1_A176C(void *h, s32 track);
extern u32 fn_1_435C(u32 value);
extern s32 fn_1_3F8C(char *name, void *func, void *arg, u32 priority);
extern s32 fn_1_80CC4(s32 id, s32 mode, s32 suffix, void *arg3);
extern void fn_1_14D8DC(u8 *arg0, u8 *arg1, s16 arg2);
extern void *fn_1_7F254(void *arg0, s16 arg1);
extern int fn_1_45730(void *arg0, LoadResult *result);
extern u32 fn_1_45B2C(LoadResult *);
extern void fn_1_458A0(LoadResult *, void *, u32, u32);
extern void fn_1_45850(LoadResult *);
extern s32 fn_1_F7BE4(s16 arg0);
extern u8 fn_3_10260__fzgx_offset_0[];
extern u8 fn_3_104C4__fzgx_offset_0[];
extern u8 fn_3_106FC__fzgx_offset_0[];
extern u8 fn_3_10B68__fzgx_offset_0[];
extern u8 fn_3_10CB8__fzgx_offset_0[];
extern u8 fn_3_113AC__fzgx_offset_0[];
extern u8 fn_3_1180C__fzgx_offset_0[];
extern u8 fn_3_118BC__fzgx_offset_0[];
extern u8 fn_3_F984__fzgx_offset_0[];
extern u8 fn_3_FD30__fzgx_offset_0[];
extern u8 lbl_3_data_1C64__fzgx_offset_0[];
extern u8 lbl_3_data_1C70__fzgx_offset_0[];
extern u8 lbl_3_data_1C98__fzgx_offset_0[];
extern u8 lbl_3_data_1CA8__fzgx_offset_0[];
extern u8 lbl_3_data_1CD4__fzgx_offset_0[];
extern u8 lbl_3_data_1CE4__fzgx_offset_0[];
extern u8 lbl_3_data_1D10__fzgx_offset_0[];
extern u8 lbl_3_data_1D24__fzgx_offset_0[];
extern u8 lbl_3_data_1D5C__fzgx_offset_0[];
extern u8 lbl_3_data_1D74__fzgx_offset_0[];
extern u8 lbl_3_data_1DAC__fzgx_offset_0[];
extern u8 lbl_3_data_1DC4__fzgx_offset_0[];
extern u8 lbl_3_data_1DFC__fzgx_offset_0[];
extern u8 lbl_3_data_1E14__fzgx_offset_0[];
extern u8 lbl_3_data_1E50__fzgx_offset_0[];
extern u8 lbl_3_data_1E68__fzgx_offset_0[];
extern u8 lbl_3_data_1EA4__fzgx_offset_0[];
extern u8 lbl_3_data_1EA8__fzgx_offset_0[];
extern u8 lbl_3_data_1EB0__fzgx_offset_0[];
extern u8 lbl_3_data_1EB4__fzgx_offset_0[];
extern u8 lbl_3_data_2DCC__fzgx_offset_0[];
extern u8 lbl_3_data_2DE0__fzgx_offset_0[];
extern u8 lbl_3_data_2DFC__fzgx_offset_0[];
extern u8 lbl_3_data_2E24__fzgx_offset_0[];
extern u8 lbl_3_data_2E54__fzgx_offset_0[];
extern u8 lbl_3_data_2E64__fzgx_offset_0[];
extern u8 lbl_3_data_2E80__fzgx_offset_0[];
extern u8 lbl_3_data_2E90__fzgx_offset_0[];
extern u8 lbl_3_data_2EAC__fzgx_offset_0[];
extern u8 lbl_3_data_2EC0__fzgx_offset_0[];
extern u8 lbl_3_data_2EE0__fzgx_offset_0[];
extern u8 lbl_3_data_2EF4__fzgx_offset_0[];
extern u8 lbl_3_data_2F04__fzgx_offset_0[];
extern u8 lbl_3_data_2F20__fzgx_offset_0[];
extern u8 lbl_3_data_2F3C__fzgx_offset_0[];
extern u8 lbl_3_data_2F50__fzgx_offset_0[];
extern u8 lbl_3_data_2F64__fzgx_offset_0[];
extern u8 lbl_3_data_3068__fzgx_offset_0[];
extern u8 lbl_3_data_307C__fzgx_offset_0[];
extern u8 lbl_3_data_309C__fzgx_offset_0[];
extern u8 lbl_3_data_30AC__fzgx_offset_0[];
extern u8 lbl_3_data_30C8__fzgx_offset_0[];
extern u8 lbl_3_data_30D4__fzgx_offset_0[];
extern u8 lbl_3_data_30E0__fzgx_offset_0[];
extern u8 lbl_3_data_30EC__fzgx_offset_0[];
extern u8 lbl_3_data_30FC__fzgx_offset_0[];
extern u8 lbl_3_data_3120__fzgx_offset_0[];
extern u8 lbl_3_data_315C__fzgx_offset_0[];
extern u8 lbl_3_data_3168__fzgx_offset_0[];
extern u8 lbl_3_data_3174__fzgx_offset_0[];
extern u8 lbl_3_data_3180__fzgx_offset_0[];
extern u8 lbl_3_data_32F4__fzgx_offset_0[];
extern u8 lbl_3_data_3320__fzgx_offset_0[];
extern u8 lbl_3_rodata_4C8[0xc];
extern u8 lbl_3_rodata_4D4[0xc];
extern void fn_1_14DC68(void *, s16);
extern void fn_1_7F3AC();
extern void fn_1_80F1C(s32 arg0, void *arg1);
extern void fn_1_426C(u32 arg0);
extern void fn_1_FDFF4(void);
extern void fn_3_13508(void);
extern void fn_3_137AC(void);
extern void fn_3_14778(u16 width, u16 height, u8 arg2, u32 format);
extern void fn_3_1857C(void);
extern void fn_3_1552C(void);
extern void fn_3_17098(void);
extern void fn_3_14080(void);
extern u32 fn_3_13D98(const char *path, u32 *out);
extern u32 fn_3_13EA4(const char *path, u32 *output);
extern void fn_8006CE1C(f32 alpha);
extern void fn_1_47F74(s32 index);
extern s32 fn_1_B8338(s32 chan);
extern void fn_1_1317C4(void);
extern u8 lbl_3_bss_8F200[];
extern u8 lbl_3_bss_A1778[12];
extern s16 lbl_1_bss_96A;
extern u8 lbl_3_data_3360__fzgx_offset_0[];
extern u8 lbl_3_data_336C__fzgx_offset_0[];
extern u8 lbl_3_data_3370__fzgx_offset_0[];
extern u8 lbl_3_data_3380__fzgx_offset_0[];
extern u8 lbl_3_data_3388__fzgx_offset_0[];
extern u8 lbl_3_data_3398__fzgx_offset_0[];
extern u8 lbl_3_data_33A8__fzgx_offset_0[];
extern u8 lbl_3_data_33BC__fzgx_offset_0[];
extern u8 lbl_3_data_33CC__fzgx_offset_0[];
extern u8 lbl_3_data_33DC__fzgx_offset_0[];
extern u8 lbl_3_data_33E4__fzgx_offset_0[];
extern u8 lbl_3_data_33F0__fzgx_offset_0[];
extern u8 lbl_3_data_33F8__fzgx_offset_0[];
extern u8 lbl_3_data_3400__fzgx_offset_0[];
extern u8 lbl_3_data_3408__fzgx_offset_0[];
extern u8 lbl_3_data_3410__fzgx_offset_0[];
extern u8 lbl_3_data_3420__fzgx_offset_0[];
extern u8 lbl_3_data_342C__fzgx_offset_0[];
extern u8 lbl_3_data_3444__fzgx_offset_0[];

static inline void finish(Obj_3_bss_7EDD8 *q, u32 state) {
 q->unk_10 = q->unk_C;
 q->unk_C = state;
 lbl_3_bss_7EDD8.unk_18 = 0;
}
void fn_3_104C4(void) {
 u32 index;
 u8 *slot;
 u32 state;
 if (PAD_BIT(lbl_1_bss_9F8[lbl_3_bss_7EDD8.unk_14].repeat.analog, 0) || PAD_BIT(lbl_1_bss_9F8[lbl_3_bss_7EDD8.unk_14].repeat.buttons, 0)) {
  if ((s32)lbl_3_bss_7EDD8.unk_18 == 0) fn_1_A2D84(0xA9010000);
  lbl_3_bss_7EDD8.unk_18 = 1;
 }
 if (PAD_BIT(lbl_1_bss_9F8[lbl_3_bss_7EDD8.unk_14].repeat.analog, 1) || PAD_BIT(lbl_1_bss_9F8[lbl_3_bss_7EDD8.unk_14].repeat.buttons, 1)) {
  if ((s32)lbl_3_bss_7EDD8.unk_18 == 1) fn_1_A2D84(0xA9010000);
  lbl_3_bss_7EDD8.unk_18 = 0;
 }
 if (PAD_BIT(lbl_1_bss_9F8[lbl_3_bss_7EDD8.unk_14].pressed.buttons, 9) || (PAD_BIT(lbl_1_bss_9F8[lbl_3_bss_7EDD8.unk_14].pressed.buttons, 8) && (s32)lbl_3_bss_7EDD8.unk_18 == 0)) {
  if (PAD_BIT(lbl_1_bss_9F8[lbl_3_bss_7EDD8.unk_14].pressed.buttons, 8))
   fn_1_A2D84(0xA9010100);
  else fn_1_A2D84(0xA9010200);
  lbl_3_bss_7EDD8.unk_18 = 0;
  lbl_3_bss_7EDD8.unk_C = 0x40000000;
 }
 if (PAD_BIT(lbl_1_bss_9F8[lbl_3_bss_7EDD8.unk_14].pressed.buttons, 8) && (s32)lbl_3_bss_7EDD8.unk_18 != 0) {
  fn_1_A2D84(0xA9010100);
  slot = (u8 *)&lbl_3_bss_7EE40;
  index = lbl_3_bss_7EDD8.unk_15;
  slot += index * 0x2060;
  if (((Obj_3_bss_7EE40_Elem20 *)(slot + 0x20))->unk_4 & 0x80000000)
   *((u32 *)&lbl_3_bss_7EDD8.unk_2C + index) = 1;
  fn_80008BEC((u8 *)&lbl_3_bss_7EE40 + lbl_3_bss_7EDD8.unk_15 * 0x2060 + 0x20, 0, 0x2060);
  fn_80008BEC((u8 *)&lbl_3_bss_87040 + lbl_3_bss_7EDD8.unk_15 * 0x2060 + 0x20, 0, 0x2060);
  finish(&lbl_3_bss_7EDD8, 0x40000000);
 }
}
/* fzgx:end fn_3_104C4 */

/* fzgx:begin fn_3_10B68 noprologue */
#include "game/pad.h"

struct fn_3_10B68_lbl_3_bss_7EDD8 {
    u8 pad_0[0x14];
    u8 unk_14;
    u8 unk_15;
    u8 pad_16[0x2];
    u32 unk_18;
    u8 pad_1C[0x10];
    u32 unk_2C[4];
};

extern struct fn_3_10B68_lbl_3_bss_7EDD8 lbl_3_bss_7EDD8;
extern GamePad lbl_1_bss_9F8[4];
extern void fn_1_A2D84(u32);

void fn_3_10B68(void) {
    if (PAD_BIT(lbl_1_bss_9F8[lbl_3_bss_7EDD8.unk_14].repeat.analog, 0)) {
        lbl_3_bss_7EDD8.unk_18 = 1;
        fn_1_A2D84(0xA9010000);
    }
    if (PAD_BIT(lbl_1_bss_9F8[lbl_3_bss_7EDD8.unk_14].repeat.analog, 1)) {
        lbl_3_bss_7EDD8.unk_18 = 0;
        fn_1_A2D84(0xA9010000);
    }
    if (PAD_BIT(lbl_1_bss_9F8[lbl_3_bss_7EDD8.unk_14].pressed.buttons, 9) || (PAD_BIT(lbl_1_bss_9F8[lbl_3_bss_7EDD8.unk_14].pressed.buttons, 8) && (s32)lbl_3_bss_7EDD8.unk_18 == 0)) {
        if (PAD_BIT(lbl_1_bss_9F8[lbl_3_bss_7EDD8.unk_14].pressed.buttons, 8)) {
            fn_1_A2D84(0xA9010100);
        } else {
            fn_1_A2D84(0xA9010200);
        }
        lbl_3_bss_7EDD8.unk_2C[lbl_3_bss_7EDD8.unk_15] = 0;
    } else if (PAD_BIT(lbl_1_bss_9F8[lbl_3_bss_7EDD8.unk_14].pressed.buttons, 8) && (s32)lbl_3_bss_7EDD8.unk_18 != 0) {
        fn_1_A2D84(0xA9010100);
    }
}
/* fzgx:end fn_3_10B68 */

/* fzgx:begin fn_3_1180C noprologue */
#include "types.h"
#include "ppc_intrinsics.h"
#include "rel/customize/globals.h"
#include "rel/customize/emb_paste_editor.h"
#include "psvec.h"
#include "rel/customize/emb_memcard.h"
#include "rel/main_rel/game.h"




typedef struct {
    u16 unk_0;
    u8 pad_2[0x6];
    u16 unk_8;
    u8 pad_A[0x6];
    u16 unk_10;
    u16 unk_12;
} PadInput;

struct Sig_fn_8004E278_fn_8004E278_Arg0 {
    u32 unk_0;
};

typedef struct {
    u8 pad_0[0x24];
    u32 unk_24;
    u8 pad_28[0x4];
    void *unk_2C;
} Entry_1_bss_77380;

struct fn_3_12FD4_Arg3 {
    f32 unk_0;
};

struct fn_3_12FD4_Arg4 {
    f32 unk_0;
};

typedef struct { f32 x, y, z; } Vec;

typedef struct {
    u8 pad_0[0x4];
    u32 unk_4;
    u8 pad_8[0x2058];
} fn_3_113AC_2_PasteEntry;

typedef struct {
    u8 pad_0[0x7];
    u8 unk_7;
    u8 pad_8[0x18];
    fn_3_113AC_2_PasteEntry unk_20[4];
    u8 pad_81A0[0x20];
} fn_3_113AC_PasteSlot;

typedef struct {
    f32 stick_x;
    f32 stick_y;
    f32 substick_x;
    f32 substick_y;
    f32 trigger_l;
    f32 trigger_r;
    u8 pad_18[0x8];
} AnalogPad;

typedef struct {
    u8 pad_000[0x328];
    s8 state;
    u8 pad_329[0x67];
    u32 flags;
    u8 pad_394[0xc];
    s16 *indices;
} Customize;

typedef struct { u32 x; u32 y; u32 z; } fn_3_12E4C_Vec3;

typedef struct LoadResult { u8 bytes[0x5C]; } LoadResult;

typedef struct {
    u32 x;
    u32 y;
    u32 z;
} Vec3u;

typedef struct {
    u8 pad_0[0x390];
    u32 flags;
    u8 pad_394[0xC];
    void *disp;
} Car;
extern Entry_1_bss_77380 lbl_1_bss_77380[2][128];
extern u8 lbl_3_bss_9F664;
extern u8 lbl_3_bss_9F664__fzgx_offset_1[43];
extern u32 lbl_801A6410;
extern void fn_1_B9BE0(void);
extern u8 fn_1_B7C00(void);
extern int fn_1_B7E98(int index);
extern void fn_1_B9CCC(s32 index, u32 flags);
extern u8 fn_1_B7CD4(void);
extern s32 fn_1_45D0();
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern void fn_1_B9C0C(void);
extern void fn_1_FE004(void);
extern u32 lbl_3_rodata_288[60];
extern void fn_1_A2D84(u32 arg0);
extern void fn_80008BEC(void *dest, int value, u32 size);
extern void fn_1_FC414(void *arg0, void *arg1);
extern void fn_3_11994();

extern int fn_3_11930(void);
extern void lbl_8006D5A4(Vec *a, Vec *b, Vec *out, f32 t);
extern u32 camera_update_state(void *);
extern void fn_3_11A38(void);
extern void fzgx_touch(void *);
extern u32 lbl_801A66B4;
extern s32 fn_1_1310E0(void);
extern u32 fn_1_B7F08(void);
extern void fn_3_12D4(void);
extern void fn_1_130EE8(u32 arg0, u32 arg1);
extern void fn_1_130F98(void);
extern void fn_1_131004(void);
extern void fn_1_131050(u32 value, u32 state);
extern void fn_3_11974(void);
extern void fn_3_131C(s32 arg0, void *arg1);
extern void fn_3_14C4();
extern u8 lbl_3_data_1A44__fzgx_offset_0[];
extern u8 lbl_3_data_1A6C__fzgx_offset_0[];
extern u8 lbl_3_data_1A70__fzgx_offset_0[];
extern u8 lbl_3_data_1ACC__fzgx_offset_0[];
extern u8 lbl_3_data_1B24__fzgx_offset_0[];
extern u8 lbl_3_data_1BB4__fzgx_offset_0[];
extern u8 lbl_3_data_1C04__fzgx_offset_0[];
extern AnalogPad lbl_1_bss_BF0[];
extern void fn_3_12E4C(Customize *self, u8 index, fn_3_12E4C_Vec3 *first, fn_3_12E4C_Vec3 *second);
extern void lbl_8006D758(void);
extern void mathutil_mtxA_rotate_y(s16);
extern void mathutil_mtxA_rotate_x(s16);
extern void fn_80072558(void);
extern void lbl_8006E1B0(void *, void *);
extern void fn_8006E250(void *, void *);
extern u32 lbl_3_bss_7ED58[18];
extern u32 lbl_3_data_1A18;
extern void fn_1_C1394(u32 *arg0);
extern void fn_1_46B4(u32 arg0, u32 arg1, const char *arg2, int arg3);
extern void lbl_8006DCA4(void);
extern void lbl_8006E1D8(struct fn_3_12E4C_Vec3 *, f32, f32, f32);
extern void fn_1_7BCCC(struct fn_3_12E4C_Vec3 *);
extern u32 fn_1_7BD6C(s32 mask);
extern void fn_80074CF4(f32 arg0, f32 arg1, f32 arg2);
extern void fn_3_E6F8(void);
extern int fn_1_FD324(void *arg0);
extern void fn_1_FDC00(void);
extern void fn_1_FD27C(void);
extern void fn_1_4A00(s32 enabled, u8 mode, void *value);
extern void fn_1_A176C(void *h, s32 track);
extern u32 fn_1_435C(u32 value);
extern s32 fn_1_3F8C(char *name, void *func, void *arg, u32 priority);
extern s32 fn_1_80CC4(s32 id, s32 mode, s32 suffix, void *arg3);
extern void fn_1_14D8DC(u8 *arg0, u8 *arg1, s16 arg2);
extern void *fn_1_7F254(void *arg0, s16 arg1);
extern int fn_1_45730(void *arg0, LoadResult *result);
extern u32 fn_1_45B2C(LoadResult *);
extern void fn_1_458A0(LoadResult *, void *, u32, u32);
extern void fn_1_45850(LoadResult *);
extern s32 fn_1_F7BE4(s16 arg0);
extern u8 fn_3_10260__fzgx_offset_0[];
extern u8 fn_3_104C4__fzgx_offset_0[];
extern u8 fn_3_106FC__fzgx_offset_0[];
extern u8 fn_3_10B68__fzgx_offset_0[];
extern u8 fn_3_10CB8__fzgx_offset_0[];
extern u8 fn_3_113AC__fzgx_offset_0[];
extern u8 fn_3_1180C__fzgx_offset_0[];
extern u8 fn_3_118BC__fzgx_offset_0[];
extern u8 fn_3_F984__fzgx_offset_0[];
extern u8 fn_3_FD30__fzgx_offset_0[];
extern u8 lbl_3_data_1C64__fzgx_offset_0[];
extern u8 lbl_3_data_1C70__fzgx_offset_0[];
extern u8 lbl_3_data_1C98__fzgx_offset_0[];
extern u8 lbl_3_data_1CA8__fzgx_offset_0[];
extern u8 lbl_3_data_1CD4__fzgx_offset_0[];
extern u8 lbl_3_data_1CE4__fzgx_offset_0[];
extern u8 lbl_3_data_1D10__fzgx_offset_0[];
extern u8 lbl_3_data_1D24__fzgx_offset_0[];
extern u8 lbl_3_data_1D5C__fzgx_offset_0[];
extern u8 lbl_3_data_1D74__fzgx_offset_0[];
extern u8 lbl_3_data_1DAC__fzgx_offset_0[];
extern u8 lbl_3_data_1DC4__fzgx_offset_0[];
extern u8 lbl_3_data_1DFC__fzgx_offset_0[];
extern u8 lbl_3_data_1E14__fzgx_offset_0[];
extern u8 lbl_3_data_1E50__fzgx_offset_0[];
extern u8 lbl_3_data_1E68__fzgx_offset_0[];
extern u8 lbl_3_data_1EA4__fzgx_offset_0[];
extern u8 lbl_3_data_1EA8__fzgx_offset_0[];
extern u8 lbl_3_data_1EB0__fzgx_offset_0[];
extern u8 lbl_3_data_1EB4__fzgx_offset_0[];
extern u8 lbl_3_data_2DCC__fzgx_offset_0[];
extern u8 lbl_3_data_2DE0__fzgx_offset_0[];
extern u8 lbl_3_data_2DFC__fzgx_offset_0[];
extern u8 lbl_3_data_2E24__fzgx_offset_0[];
extern u8 lbl_3_data_2E54__fzgx_offset_0[];
extern u8 lbl_3_data_2E64__fzgx_offset_0[];
extern u8 lbl_3_data_2E80__fzgx_offset_0[];
extern u8 lbl_3_data_2E90__fzgx_offset_0[];
extern u8 lbl_3_data_2EAC__fzgx_offset_0[];
extern u8 lbl_3_data_2EC0__fzgx_offset_0[];
extern u8 lbl_3_data_2EE0__fzgx_offset_0[];
extern u8 lbl_3_data_2EF4__fzgx_offset_0[];
extern u8 lbl_3_data_2F04__fzgx_offset_0[];
extern u8 lbl_3_data_2F20__fzgx_offset_0[];
extern u8 lbl_3_data_2F3C__fzgx_offset_0[];
extern u8 lbl_3_data_2F50__fzgx_offset_0[];
extern u8 lbl_3_data_2F64__fzgx_offset_0[];
extern u8 lbl_3_data_3068__fzgx_offset_0[];
extern u8 lbl_3_data_307C__fzgx_offset_0[];
extern u8 lbl_3_data_309C__fzgx_offset_0[];
extern u8 lbl_3_data_30AC__fzgx_offset_0[];
extern u8 lbl_3_data_30C8__fzgx_offset_0[];
extern u8 lbl_3_data_30D4__fzgx_offset_0[];
extern u8 lbl_3_data_30E0__fzgx_offset_0[];
extern u8 lbl_3_data_30EC__fzgx_offset_0[];
extern u8 lbl_3_data_30FC__fzgx_offset_0[];
extern u8 lbl_3_data_3120__fzgx_offset_0[];
extern u8 lbl_3_data_315C__fzgx_offset_0[];
extern u8 lbl_3_data_3168__fzgx_offset_0[];
extern u8 lbl_3_data_3174__fzgx_offset_0[];
extern u8 lbl_3_data_3180__fzgx_offset_0[];
extern u8 lbl_3_data_32F4__fzgx_offset_0[];
extern u8 lbl_3_data_3320__fzgx_offset_0[];
extern u8 lbl_3_rodata_4C8[0xc];
extern u8 lbl_3_rodata_4D4[0xc];
extern void fn_1_14DC68(void *, s16);
extern void fn_1_7F3AC();
extern void fn_1_80F1C(s32 arg0, void *arg1);
extern void fn_1_426C(u32 arg0);
extern void fn_1_FDFF4(void);
extern void fn_3_13508(void);
extern void fn_3_137AC(void);
extern void fn_3_14778(u16 width, u16 height, u8 arg2, u32 format);
extern void fn_3_1857C(void);
extern void fn_3_1552C(void);
extern void fn_3_17098(void);
extern void fn_3_14080(void);
extern u32 fn_3_13D98(const char *path, u32 *out);
extern u32 fn_3_13EA4(const char *path, u32 *output);
extern void fn_8006CE1C(f32 alpha);
extern void fn_1_47F74(s32 index);
extern s32 fn_1_B8338(s32 chan);
extern void fn_1_1317C4(void);
extern u8 lbl_3_bss_8F200[];
extern u8 lbl_3_bss_A1778[12];
extern s16 lbl_1_bss_96A;
extern u8 lbl_3_data_3360__fzgx_offset_0[];
extern u8 lbl_3_data_336C__fzgx_offset_0[];
extern u8 lbl_3_data_3370__fzgx_offset_0[];
extern u8 lbl_3_data_3380__fzgx_offset_0[];
extern u8 lbl_3_data_3388__fzgx_offset_0[];
extern u8 lbl_3_data_3398__fzgx_offset_0[];
extern u8 lbl_3_data_33A8__fzgx_offset_0[];
extern u8 lbl_3_data_33BC__fzgx_offset_0[];
extern u8 lbl_3_data_33CC__fzgx_offset_0[];
extern u8 lbl_3_data_33DC__fzgx_offset_0[];
extern u8 lbl_3_data_33E4__fzgx_offset_0[];
extern u8 lbl_3_data_33F0__fzgx_offset_0[];
extern u8 lbl_3_data_33F8__fzgx_offset_0[];
extern u8 lbl_3_data_3400__fzgx_offset_0[];
extern u8 lbl_3_data_3408__fzgx_offset_0[];
extern u8 lbl_3_data_3410__fzgx_offset_0[];
extern u8 lbl_3_data_3420__fzgx_offset_0[];
extern u8 lbl_3_data_342C__fzgx_offset_0[];
extern u8 lbl_3_data_3444__fzgx_offset_0[];

void fn_3_1180C(void) {
    if (lbl_3_bss_7EDD8.unk_24 == 0xf) {
        fn_1_4A00(0, 0xf, (void *)lbl_3_bss_7EDD8.unk_4);
    } else if (lbl_3_bss_7EDD8.unk_24 == 0) {
        fn_1_FDFF4();
        if (lbl_3_data_1A40 != -1) {
            fn_1_435C(lbl_3_bss_7EDD8.unk_4);
            fn_1_426C(lbl_3_bss_7EDD8.unk_A);
            lbl_3_bss_7EDD8.unk_A = -1;
            lbl_1_bss_96A = lbl_3_data_1A40;
            lbl_3_data_1A40 = -1;
        } else {
            lbl_3_data_1A40 = 0x5f;
        }
    }
}
/* fzgx:end fn_3_1180C */

/* fzgx:begin fn_3_118BC noprologue */
#include "game/pad.h"

void fn_3_118BC(void) {
    u16 *p;

    fn_3_11A38();
    /* lbl_1_bss_9F8 is four 0x14-byte pad records; step over the button words (10 u16 per record). */
    p = &lbl_1_bss_9F8[0].pressed.buttons;
    if (PAD_BIT(p[lbl_3_bss_7EDD8.unk_14 * 10], 4) || PAD_BIT(p[lbl_3_bss_7EDD8.unk_14 * 10], 9)) {
        fn_1_A2D84(0xa9010200);
        lbl_3_bss_7EDD8.unk_C = lbl_3_bss_7EDD8.unk_10;
        lbl_3_bss_7EDD8.unk_10 = 0x1000000;
    }
}
/* fzgx:end fn_3_118BC */

/* fzgx:begin fn_3_11930 noprologue */
int fn_3_11930(void) {
    u8 i;

    for (i = 0; i < 4; i++) {
        if (lbl_3_bss_7EDD8.unk_2C[i] != 0) {
            return 1;
        }
    }
    return 0;
}
/* fzgx:end fn_3_11930 */

/* fzgx:begin fn_3_11974 noprologue */
void fn_3_11974(void) {
    lbl_3_bss_7EDD8.unk_2C[0] = 0;
    lbl_3_bss_7EDD8.unk_2C[1] = 0;
    lbl_3_bss_7EDD8.unk_2C[2] = 0;
    lbl_3_bss_7EDD8.unk_2C[3] = 0;
}
/* fzgx:end fn_3_11974 */

/* fzgx:begin fn_3_11994 noprologue */
void fn_3_11994(arg0, arg1, arg2, arg3, arg_sp0)
s16 arg0;
s16 arg1;
s32 arg2;
s32 arg3;
s32 arg_sp0;
{
    s32 temp_r5;
    u8 var_r30;
    void *temp_r4;

    var_r30 = 0;
    while (var_r30 < 4U) {
        if (arg0 != var_r30) {
            temp_r5 = var_r30 * 0x2060;
            temp_r4 = (void *)(arg2 + temp_r5);
            if (arg1 == (*(s16 *)(temp_r4))) {
                if ((*(s32 *)((u8 *)(temp_r4) + 4)) & 0x80000000) {
                    fn_80008BA8( (void *)((struct Sig_fn_8004E278_fn_8004E278_Arg0 *)(arg3 + temp_r5)), (void *)((u32)(temp_r4)), 0x2060U);
                }
            } else {
                fn_80008BEC( (void *)((struct Sig_fn_8004E278_fn_8004E278_Arg0 *)(arg3 + temp_r5)), 0, 0x2060U);
            }
        }
        var_r30 += 1;
            }
}
/* fzgx:end fn_3_11994 */

/* fzgx:begin fn_3_11F60 noprologue */
#include "types.h"
#include "ppc_intrinsics.h"
#include "rel/customize/globals.h"
#include "rel/customize/emb_paste_editor.h"
#include "psvec.h"
#include "rel/customize/emb_memcard.h"
#include "rel/main_rel/game.h"




typedef struct {
    u16 unk_0;
    u8 pad_2[0x6];
    u16 unk_8;
    u8 pad_A[0x6];
    u16 unk_10;
    u16 unk_12;
} PadInput;

struct Sig_fn_8004E278_fn_8004E278_Arg0 {
    u32 unk_0;
};

typedef struct {
    u8 pad_0[0x24];
    u32 unk_24;
    u8 pad_28[0x4];
    void *unk_2C;
} Entry_1_bss_77380;

struct fn_3_12FD4_Arg3 {
    f32 unk_0;
};

struct fn_3_12FD4_Arg4 {
    f32 unk_0;
};

typedef struct { f32 x, y, z; } Vec;

typedef struct {
    u8 pad_0[0x4];
    u32 unk_4;
    u8 pad_8[0x2058];
} fn_3_113AC_2_PasteEntry;

typedef struct {
    u8 pad_0[0x7];
    u8 unk_7;
    u8 pad_8[0x18];
    fn_3_113AC_2_PasteEntry unk_20[4];
    u8 pad_81A0[0x20];
} fn_3_113AC_PasteSlot;

typedef struct {
    f32 stick_x;
    f32 stick_y;
    f32 substick_x;
    f32 substick_y;
    f32 trigger_l;
    f32 trigger_r;
    u8 pad_18[0x8];
} AnalogPad;

typedef struct {
    u8 pad_000[0x328];
    s8 state;
    u8 pad_329[0x67];
    u32 flags;
    u8 pad_394[0xc];
    s16 *indices;
} Customize;

typedef struct { u32 x; u32 y; u32 z; } fn_3_12E4C_Vec3;

typedef struct LoadResult { u8 bytes[0x5C]; } LoadResult;

typedef struct {
    u32 x;
    u32 y;
    u32 z;
} Vec3u;

typedef struct {
    u8 pad_0[0x390];
    u32 flags;
    u8 pad_394[0xC];
    void *disp;
} Car;
extern Entry_1_bss_77380 lbl_1_bss_77380[2][128];
extern u8 lbl_3_bss_9F664;
extern u8 lbl_3_bss_9F664__fzgx_offset_1[43];
extern u32 lbl_801A6410;
extern void fn_1_B9BE0(void);
extern u8 fn_1_B7C00(void);
extern int fn_1_B7E98(int index);
extern void fn_1_B9CCC(s32 index, u32 flags);
extern u8 fn_1_B7CD4(void);
extern s32 fn_1_45D0();
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern void fn_1_B9C0C(void);
extern void fn_1_FE004(void);
extern u32 lbl_3_rodata_288[60];
extern void fn_1_A2D84(u32 arg0);
extern void fn_80008BEC(void *dest, int value, u32 size);
extern void fn_1_FC414(void *arg0, void *arg1);
extern void fn_3_11994();

extern int fn_3_11930(void);
extern void lbl_8006D5A4(Vec *a, Vec *b, Vec *out, f32 t);
extern u32 camera_update_state(void *);
extern void fn_3_11A38(void);
extern void fzgx_touch(void *);
extern u32 lbl_801A66B4;
extern s32 fn_1_1310E0(void);
extern u32 fn_1_B7F08(void);
extern void fn_3_12D4(void);
extern void fn_1_130EE8(u32 arg0, u32 arg1);
extern void fn_1_130F98(void);
extern void fn_1_131004(void);
extern void fn_1_131050(u32 value, u32 state);
extern void fn_3_11974(void);
extern void fn_3_131C(s32 arg0, void *arg1);
extern void fn_3_14C4();
extern u8 lbl_3_data_1A44__fzgx_offset_0[];
extern u8 lbl_3_data_1A6C__fzgx_offset_0[];
extern u8 lbl_3_data_1A70__fzgx_offset_0[];
extern u8 lbl_3_data_1ACC__fzgx_offset_0[];
extern u8 lbl_3_data_1B24__fzgx_offset_0[];
extern u8 lbl_3_data_1BB4__fzgx_offset_0[];
extern u8 lbl_3_data_1C04__fzgx_offset_0[];
extern AnalogPad lbl_1_bss_BF0[];
extern void fn_3_12E4C(Customize *self, u8 index, fn_3_12E4C_Vec3 *first, fn_3_12E4C_Vec3 *second);
extern void lbl_8006D758(void);
extern void mathutil_mtxA_rotate_y(s16);
extern void mathutil_mtxA_rotate_x(s16);
extern void fn_80072558(void);
extern void lbl_8006E1B0(void *, void *);
extern void fn_8006E250(void *, void *);
extern u32 lbl_3_bss_7ED58[18];
extern u32 lbl_3_data_1A18;
extern void fn_1_C1394(u32 *arg0);
extern void fn_1_46B4(u32 arg0, u32 arg1, const char *arg2, int arg3);
extern void lbl_8006DCA4(void);
extern void lbl_8006E1D8(struct fn_3_12E4C_Vec3 *, f32, f32, f32);
extern void fn_1_7BCCC(struct fn_3_12E4C_Vec3 *);
extern u32 fn_1_7BD6C(s32 mask);
extern void fn_80074CF4(f32 arg0, f32 arg1, f32 arg2);
extern void fn_3_E6F8(void);
extern int fn_1_FD324(void *arg0);
extern void fn_1_FDC00(void);
extern void fn_1_FD27C(void);
extern void fn_1_4A00(s32 enabled, u8 mode, void *value);
extern void fn_1_A176C(void *h, s32 track);
extern u32 fn_1_435C(u32 value);
extern s32 fn_1_3F8C(char *name, void *func, void *arg, u32 priority);
extern s32 fn_1_80CC4(s32 id, s32 mode, s32 suffix, void *arg3);
extern void fn_1_14D8DC(u8 *arg0, u8 *arg1, s16 arg2);
extern void *fn_1_7F254(void *arg0, s16 arg1);
extern int fn_1_45730(void *arg0, LoadResult *result);
extern u32 fn_1_45B2C(LoadResult *);
extern void fn_1_458A0(LoadResult *, void *, u32, u32);
extern void fn_1_45850(LoadResult *);
extern s32 fn_1_F7BE4(s16 arg0);
extern u8 fn_3_10260__fzgx_offset_0[];
extern u8 fn_3_104C4__fzgx_offset_0[];
extern u8 fn_3_106FC__fzgx_offset_0[];
extern u8 fn_3_10B68__fzgx_offset_0[];
extern u8 fn_3_10CB8__fzgx_offset_0[];
extern u8 fn_3_113AC__fzgx_offset_0[];
extern u8 fn_3_1180C__fzgx_offset_0[];
extern u8 fn_3_118BC__fzgx_offset_0[];
extern u8 fn_3_F984__fzgx_offset_0[];
extern u8 fn_3_FD30__fzgx_offset_0[];
extern u8 lbl_3_data_1C64__fzgx_offset_0[];
extern u8 lbl_3_data_1C70__fzgx_offset_0[];
extern u8 lbl_3_data_1C98__fzgx_offset_0[];
extern u8 lbl_3_data_1CA8__fzgx_offset_0[];
extern u8 lbl_3_data_1CD4__fzgx_offset_0[];
extern u8 lbl_3_data_1CE4__fzgx_offset_0[];
extern u8 lbl_3_data_1D10__fzgx_offset_0[];
extern u8 lbl_3_data_1D24__fzgx_offset_0[];
extern u8 lbl_3_data_1D5C__fzgx_offset_0[];
extern u8 lbl_3_data_1D74__fzgx_offset_0[];
extern u8 lbl_3_data_1DAC__fzgx_offset_0[];
extern u8 lbl_3_data_1DC4__fzgx_offset_0[];
extern u8 lbl_3_data_1DFC__fzgx_offset_0[];
extern u8 lbl_3_data_1E14__fzgx_offset_0[];
extern u8 lbl_3_data_1E50__fzgx_offset_0[];
extern u8 lbl_3_data_1E68__fzgx_offset_0[];
extern u8 lbl_3_data_1EA4__fzgx_offset_0[];
extern u8 lbl_3_data_1EA8__fzgx_offset_0[];
extern u8 lbl_3_data_1EB0__fzgx_offset_0[];
extern u8 lbl_3_data_1EB4__fzgx_offset_0[];
extern u8 lbl_3_data_2DCC__fzgx_offset_0[];
extern u8 lbl_3_data_2DE0__fzgx_offset_0[];
extern u8 lbl_3_data_2DFC__fzgx_offset_0[];
extern u8 lbl_3_data_2E24__fzgx_offset_0[];
extern u8 lbl_3_data_2E54__fzgx_offset_0[];
extern u8 lbl_3_data_2E64__fzgx_offset_0[];
extern u8 lbl_3_data_2E80__fzgx_offset_0[];
extern u8 lbl_3_data_2E90__fzgx_offset_0[];
extern u8 lbl_3_data_2EAC__fzgx_offset_0[];
extern u8 lbl_3_data_2EC0__fzgx_offset_0[];
extern u8 lbl_3_data_2EE0__fzgx_offset_0[];
extern u8 lbl_3_data_2EF4__fzgx_offset_0[];
extern u8 lbl_3_data_2F04__fzgx_offset_0[];
extern u8 lbl_3_data_2F20__fzgx_offset_0[];
extern u8 lbl_3_data_2F3C__fzgx_offset_0[];
extern u8 lbl_3_data_2F50__fzgx_offset_0[];
extern u8 lbl_3_data_2F64__fzgx_offset_0[];
extern u8 lbl_3_data_3068__fzgx_offset_0[];
extern u8 lbl_3_data_307C__fzgx_offset_0[];
extern u8 lbl_3_data_309C__fzgx_offset_0[];
extern u8 lbl_3_data_30AC__fzgx_offset_0[];
extern u8 lbl_3_data_30C8__fzgx_offset_0[];
extern u8 lbl_3_data_30D4__fzgx_offset_0[];
extern u8 lbl_3_data_30E0__fzgx_offset_0[];
extern u8 lbl_3_data_30EC__fzgx_offset_0[];
extern u8 lbl_3_data_30FC__fzgx_offset_0[];
extern u8 lbl_3_data_3120__fzgx_offset_0[];
extern u8 lbl_3_data_315C__fzgx_offset_0[];
extern u8 lbl_3_data_3168__fzgx_offset_0[];
extern u8 lbl_3_data_3174__fzgx_offset_0[];
extern u8 lbl_3_data_3180__fzgx_offset_0[];
extern u8 lbl_3_data_32F4__fzgx_offset_0[];
extern u8 lbl_3_data_3320__fzgx_offset_0[];
extern u8 lbl_3_rodata_4C8[0xc];
extern u8 lbl_3_rodata_4D4[0xc];
extern void fn_1_14DC68(void *, s16);
extern void fn_1_7F3AC();
extern void fn_1_80F1C(s32 arg0, void *arg1);
extern void fn_1_426C(u32 arg0);
extern void fn_1_FDFF4(void);
extern void fn_3_13508(void);
extern void fn_3_137AC(void);
extern void fn_3_14778(u16 width, u16 height, u8 arg2, u32 format);
extern void fn_3_1857C(void);
extern void fn_3_1552C(void);
extern void fn_3_17098(void);
extern void fn_3_14080(void);
extern u32 fn_3_13D98(const char *path, u32 *out);
extern u32 fn_3_13EA4(const char *path, u32 *output);
extern void fn_8006CE1C(f32 alpha);
extern void fn_1_47F74(s32 index);
extern s32 fn_1_B8338(s32 chan);
extern void fn_1_1317C4(void);
extern u8 lbl_3_bss_8F200[];
extern u8 lbl_3_bss_A1778[12];
extern s16 lbl_1_bss_96A;
extern u8 lbl_3_data_3360__fzgx_offset_0[];
extern u8 lbl_3_data_336C__fzgx_offset_0[];
extern u8 lbl_3_data_3370__fzgx_offset_0[];
extern u8 lbl_3_data_3380__fzgx_offset_0[];
extern u8 lbl_3_data_3388__fzgx_offset_0[];
extern u8 lbl_3_data_3398__fzgx_offset_0[];
extern u8 lbl_3_data_33A8__fzgx_offset_0[];
extern u8 lbl_3_data_33BC__fzgx_offset_0[];
extern u8 lbl_3_data_33CC__fzgx_offset_0[];
extern u8 lbl_3_data_33DC__fzgx_offset_0[];
extern u8 lbl_3_data_33E4__fzgx_offset_0[];
extern u8 lbl_3_data_33F0__fzgx_offset_0[];
extern u8 lbl_3_data_33F8__fzgx_offset_0[];
extern u8 lbl_3_data_3400__fzgx_offset_0[];
extern u8 lbl_3_data_3408__fzgx_offset_0[];
extern u8 lbl_3_data_3410__fzgx_offset_0[];
extern u8 lbl_3_data_3420__fzgx_offset_0[];
extern u8 lbl_3_data_342C__fzgx_offset_0[];
extern u8 lbl_3_data_3444__fzgx_offset_0[];

void fn_3_11F60(u32 value0, u32 value1) {
    lbl_3_bss_7EDD8.unk_4 = value1;
    lbl_3_bss_7EDD8.unk_0 = value0;
    fn_1_FC414(lbl_3_bss_8F200, (void *)(int)(1));
}
/* fzgx:end fn_3_11F60 */

/* fzgx:begin fn_3_11FA0 noprologue */
void fn_3_11FA0(void) {
    lbl_3_bss_7EDD8.unk_0 = 0;
    lbl_3_bss_7EDD8.unk_4 = 0;
}
/* fzgx:end fn_3_11FA0 */

/* fzgx:begin fn_3_11FB4 noprologue */
void fn_3_11FB4(u8 value_47, u8 value_46, u32 value_7EDC0) {
    lbl_3_bss_7EDD8.unk_47 = value_47;
    lbl_3_bss_7EDC0.unk_0 = (Obj_3_bss_7EDC0_At0 *)value_7EDC0;
    lbl_3_bss_7EDD8.unk_46 = value_46;
}
/* fzgx:end fn_3_11FB4 */

/* fzgx:begin fn_3_11FD0 noprologue */
extern void GXInitLightPos(struct GXLightObj *, f32, f32, f32);
extern void GXInitLightDir(struct GXLightObj *, f32, f32, f32);
extern void GXInitLightSpot(struct GXLightObj *, f32, int);
extern void GXInitLightColor(struct GXLightObj *, u32 *);
extern void GXInitLightDistAttn(struct GXLightObj *, f32, f32, int);
extern void fn_1_7BB80(struct GXLightObj *, int);

u32 fn_3_11FD0(u32 index, u32 value) {
    return ((u32 *)(lbl_3_data_2F78 + (PPC_CNTLZW(value) * 24)))[index];
}
/* fzgx:end fn_3_11FD0 */

/* fzgx:begin fn_3_12910 */
#include "types.h"

struct fn_3_12910_tbl_ent {
    u8 pad_0[0x8];
    u32 unk_8;
};
struct fn_3_12910_glb {
    u8 pad_0[0xC];
    u32 unk_C;
    u32 unk_10;
    u8 pad_14[0xE];
    s16 unk_22;
    s16 unk_24;
};

#pragma opt_dead_assignments off
void fn_3_12910(void) {
    struct fn_3_12910_glb *p;
    struct fn_3_12910_tbl_ent *t;
    u32 f;
    u32 idx;

    t = (struct fn_3_12910_tbl_ent *)lbl_3_data_3234;
    p = (struct fn_3_12910_glb *)(*(u8 (*)[52])&lbl_3_bss_7EDD8);
    idx = PPC_CNTLZW(p->unk_C);
    ((void (*)(void))(*(u32 *)(lbl_3_data_3234 + idx * 12 + 8)))();

    f = p->unk_C;
    if (!(f & 0x80000000)) {
        if (f & 0x2000000) {
            s32 v = ((struct fn_3_12910_glb *)(*(u8 (*)[52])&lbl_3_bss_7EDD8))->unk_24 - 1;

            ((struct fn_3_12910_glb *)(*(u8 (*)[52])&lbl_3_bss_7EDD8))->unk_24 = (v < -15) ? -15 : ((v > 30) ? 30 : v);
        } else if (f & 0x1000000) {
            if (((struct fn_3_12910_glb *)(*(u8 (*)[52])&lbl_3_bss_7EDD8))->unk_10 & 0x2000000) {
                s32 v = ((struct fn_3_12910_glb *)(*(u8 (*)[52])&lbl_3_bss_7EDD8))->unk_24 + 1;

                ((struct fn_3_12910_glb *)(*(u8 (*)[52])&lbl_3_bss_7EDD8))->unk_24 = (v < -15) ? -15 : ((v > 0) ? 0 : v);
            } else {
                s32 v = ((struct fn_3_12910_glb *)(*(u8 (*)[52])&lbl_3_bss_7EDD8))->unk_24 - 1;

                ((struct fn_3_12910_glb *)(*(u8 (*)[52])&lbl_3_bss_7EDD8))->unk_24 = (v < 0) ? 0 : ((v > 30) ? 30 : v);
            }
        } else if (f & 0x400000) {
            s32 v = ((struct fn_3_12910_glb *)(*(u8 (*)[52])&lbl_3_bss_7EDD8))->unk_24 - 1;

            ((struct fn_3_12910_glb *)(*(u8 (*)[52])&lbl_3_bss_7EDD8))->unk_24 = (v < 0) ? 0 : ((v > 30) ? 30 : v);
        } else if (!(f & 0x800000)) {
            s32 v = ((struct fn_3_12910_glb *)(*(u8 (*)[52])&lbl_3_bss_7EDD8))->unk_24 + 1;

            ((struct fn_3_12910_glb *)(*(u8 (*)[52])&lbl_3_bss_7EDD8))->unk_24 = (v < -15) ? -15 : ((v > 30) ? 30 : v);
        }

        f = p->unk_C;
        if (f & 0x40000000) {
            s32 v = ((struct fn_3_12910_glb *)(*(u8 (*)[52])&lbl_3_bss_7EDD8))->unk_22 - 1;

            ((struct fn_3_12910_glb *)(*(u8 (*)[52])&lbl_3_bss_7EDD8))->unk_22 = (v < 0) ? 0 : ((v > 10) ? 10 : v);
        } else if (f & 0x20000000) {
            s32 v = ((struct fn_3_12910_glb *)(*(u8 (*)[52])&lbl_3_bss_7EDD8))->unk_22 + 1;

            ((struct fn_3_12910_glb *)(*(u8 (*)[52])&lbl_3_bss_7EDD8))->unk_22 = (v < 0) ? 0 : ((v > 10) ? 10 : v);
        }
    }
}
#pragma opt_dead_assignments reset
/* fzgx:end fn_3_12910 */

/* fzgx:begin fn_3_12E4C noprologue */
#include "types.h"
#include "rel/customize/globals.h"
#include "rel/customize/emb_memcard.h"


extern u32 lbl_3_bss_7ED58[18];
extern u32 lbl_801A6410;
extern u32 lbl_3_data_1A18;
extern u8 fn_1_B7C00(void);
extern void fn_1_C1394(u32 *arg0);
extern void fn_1_46B4(u32 arg0, u32 arg1, char *arg2, u32 arg3);
extern u32 lbl_3_rodata_288[60];
extern void lbl_8006DCA4(void);
extern void lbl_8006E1D8(struct Vec3 *, f32, f32, f32);
extern void fn_1_7BCCC(struct Vec3 *);
extern void GXInitLightPos(struct GXLightObj *, f32, f32, f32);
extern void GXInitLightDir(struct GXLightObj *, f32, f32, f32);
extern void GXInitLightSpot(struct GXLightObj *, f32, int);
extern void GXInitLightColor(struct GXLightObj *, u32 *);
extern void GXInitLightDistAttn(struct GXLightObj *, f32, f32, int);
extern void fn_1_7BB80(struct GXLightObj *, int);
extern void fn_1_7BD6C(int);
extern void fn_80074CF4(f32, f32, f32);

typedef struct { u32 x; u32 y; u32 z; } Words3;
typedef struct { u32 unused0; u32 unused1; Words3 first; Words3 second; } Data;
typedef struct { u8 pad_000[0x508]; Words3 first; Words3 second; } SpecialData;
typedef struct {
    u8 pad_000[0x328];
    s8 state;
    u8 pad_329[0x67];
    u32 flags;
    u8 pad_394[0xc];
    s16 *indices;
} Customize;

void fn_3_12E4C(Customize *self, u8 index, Words3 *first, Words3 *second) {
    Data *data;
    SpecialData *special;
    u8 state;

    if (self->flags & 0x04000000) {
        data = (Data *)(*(u8 (*)[2400])&lbl_3_data_246C);
        data = (Data *)((u8 *)data +
                        ((u8)((self->indices)[index * 0x1b0]) << 5));
        *first = data->first;
        *second = data->second;
        return;
    }

    state = self->state;
    if (state == 4) {
        if (index != 0) {
            data = (Data *)((u8 *)(*(u32 (*)[352])&lbl_3_data_1EEC) + 0x560);
            *first = data->first;
            *second = data->second;
            return;
        }
        data = (Data *)((u8 *)(*(u32 (*)[352])&lbl_3_data_1EEC) + (state << 5));
        *first = data->first;
        *second = data->second;
        return;
    }

    if (state == 0x28) {
        special = (SpecialData *)((u8 *)(*(u32 (*)[352])&lbl_3_data_1EEC) + (index << 5));
        *first = special->first;
        *second = special->second;
        return;
    }

    data = (Data *)((u8 *)(*(u32 (*)[352])&lbl_3_data_1EEC) + (state << 5));
    *first = data->first;
    *second = data->second;
}
/* fzgx:end fn_3_12E4C */

/* fzgx:begin fn_3_12FD4 noprologue */
#include "ppc_intrinsics.h"
#include "types.h"
#include "rel/customize/globals.h"
#include "rel/customize/emb_memcard.h"


extern u32 lbl_3_bss_7ED58[18];
extern u32 lbl_801A6410;
extern u32 lbl_3_data_1A18;
extern u8 fn_1_B7C00(void);
extern void fn_1_C1394(u32 *arg0);
extern void fn_1_46B4(u32 arg0, u32 arg1, char *arg2, u32 arg3);
extern u32 lbl_3_rodata_288[60];
extern void lbl_8006DCA4(void);
extern void lbl_8006E1D8(struct Vec3 *, f32, f32, f32);
extern void fn_1_7BCCC(struct Vec3 *);
extern void GXInitLightPos(struct GXLightObj *, f32, f32, f32);
extern void GXInitLightDir(struct GXLightObj *, f32, f32, f32);
extern void GXInitLightSpot(struct GXLightObj *, f32, int);
extern void GXInitLightColor(struct GXLightObj *, u32 *);
extern void GXInitLightDistAttn(struct GXLightObj *, f32, f32, int);
extern void fn_1_7BB80(struct GXLightObj *, int);
extern void fn_1_7BD6C(int);
extern void fn_80074CF4(f32, f32, f32);

struct fn_3_12FD4_Arg3 {
    f32 unk_0;
};
struct fn_3_12FD4_Arg4 {
    f32 unk_0;
};

struct fn_3_12FD4_Record {
    f32 x;
    f32 y;
    u8 pad[24];
};

void fn_3_12FD4(u32 arg0, u32 arg1, u32 arg2, struct fn_3_12FD4_Arg3 *arg3, struct fn_3_12FD4_Arg4 *arg4) {
    u32 v1;
    u32 v2;
    u32 v3;
    u32 v4;
    if (PPC_RLWNM(arg0, 6, 31, 31)) {
        v1 = ((arg2 & 0xFF) << 5);
        arg3->unk_0 = *(f32 *)((u8 *)&lbl_3_data_246C + v1);
        arg4->unk_0 = *(f32 *)((uintptr_t)&lbl_3_data_246C + v1 + 4);
        return;
    }
    v2 = (arg2 & 0xFF);
    v3 = arg2;
    if (v2 == 4) {
        v3 = 43;
    } else {
        if (v2 == 40) {
            v3 = ((arg1 + 40) & 0xFF);
        }
    }
    v4 = ((v3 & 0xFF) << 5);
    arg3->unk_0 = *(f32 *)((u8 *)&lbl_3_data_1EEC + v4);
    arg4->unk_0 = *(f32 *)((uintptr_t)&lbl_3_data_1EEC + v4 + 4);
    return;
}
/* fzgx:end fn_3_12FD4 */
