/* Previously matched Japan/PAL units of bg_win.c, retained until that TU matches those releases as one unit. */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/bg_win.h"

extern u32 lbl_1_bss_8FD60[2];
extern int fn_1_15BCDC(void *);
extern void fn_1_4060(void);

extern u32 lbl_1_bss_8FE80[8];

extern void *fn_1_435C(void *);
extern void fn_1_15E220(u8 *value);
extern void fn_1_3F8C(void *, void *, u8 *, s32);
extern u32 lbl_1_bss_8FEA0;
extern u8 lbl_1_bss_8FE7C;
extern u32 strlen(const char *str);
extern s32 fn_8006FC1C(const char *a, const char *b);
extern void fn_1_15E1E8(u8 *value);

/* fzgx:begin fn_1_15C4EC noprologue */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/bg_win.h"
#include "font.h"
#include "game/pad.h"






typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 unk_3;
    u16 unk_4;
    u16 unk_6;
} WinEntry;

struct fn_1_15E7F4_lbl_1_rodata_DD58 {
    u8 pad_0[8]; f64 unk_8;
    u8 pad_10[4]; f32 unk_14;
    u8 pad_18[4]; f32 unk_1C; f32 unk_20;
    u8 pad_24[12]; f32 unk_30;
    u8 pad_34[8]; f32 unk_3C;
    u8 pad_40[24]; f32 unk_58;
    u8 pad_5C[108]; f32 unk_C8; f32 unk_CC;
    u8 pad_D0[20]; f32 unk_E4;
    u8 pad_E8[20]; f32 unk_FC;
    u8 pad_100[8]; f64 unk_108;
    u32 unk_110; u32 unk_114; u32 unk_118; u32 unk_11C;
    u32 unk_120; u32 unk_124; u32 unk_128; u32 unk_12C;
    u32 unk_130; u32 unk_134; u32 unk_138; u32 unk_13C;
    u32 unk_140; u32 unk_144; u32 unk_148; u32 unk_14C;
    u32 unk_150; u32 unk_154; u32 unk_158; u32 unk_15C;
    f32 unk_160; f32 unk_164; f32 unk_168; f32 unk_16C;
};

typedef struct {
    u32 unk_0;
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24;
    f32 unk_28;
    f32 unk_2C;
    u32 unk_30;
    u32 unk_34[9];
} WinPacket;

typedef struct { u8 m, s; u16 ms; u8 pad[0x14]; u16 valid; } Time;

struct fn_1_15EC40_Arg0 {
    u8 unk_0;
    u8 pad_1[7];
    u8 unk_8;
    u8 unk_9;
    u8 pad_A[2];
    u32 unk_C;
};

typedef struct {
    u8 pad_0[0x54];
    f32 unk_54;
} fn_1_15C4EC_Arg;
extern void fn_80008BEC(void *dest, int value, u32 size);
extern u32 lbl_1_bss_8FD60[2];
extern s32 fn_1_15BCDC(u32 *commands);
extern u32 fn_1_4060(void);
extern u32 lbl_1_bss_8FE80[8];
extern void *fn_1_435C(void *manager);
extern void fn_1_15E220(u8 *value);
extern s32 fn_1_3F8C(char *name, void *func, void *arg, u32 priority);
extern u32 lbl_1_bss_8FEA0;
extern u8 lbl_1_bss_8FE7C;
extern size_t strlen(const char *str);
extern s32 fn_8006FC1C(const char *a, const char *b);
extern void fn_1_15E1E8(u8 *value);
extern u32 fn_1_5910(void);
extern void GXGetViewportv(f32* out);
extern void fn_1_15EFEC(s32);
extern void fn_1_15DFD4(int index, int flags);
extern u32 fn_1_485A8(s32 index);
extern void fn_1_49410(void);
extern void fn_1_49728(u8 value);
extern void fn_1_1420A4(void);
extern void fn_80074188(u32 left, u32 top, u32 width, u32 height);
extern FontDrawPacket lbl_1_rodata_26F8;
extern void *fn_1_86254(int index);
extern u16 fn_1_486C4(u32 value);
extern s32 fn_1_156218(u32 id, void *out0, void *out1, void *out2);
extern u32 fn_1_F1B94(void);
extern f32 fn_1_51B84(f32 value);
extern f32 fn_1_51BFC(f32 value);
extern f32 fn_1_519FC(f32 value);
extern f32 fn_1_51AC0(f32 value);
extern void fn_1_15C5A4(const FontDrawPacket *, FontVertex *);
extern void fn_1_12EF80(s16 value, s16 *row, s16 *column);
extern void fn_1_128E8C(u32, Time *);
extern s32 fn_1_3F864(void);
extern void fn_1_A2D84(u32 arg0);
extern void fn_1_15C4EC(const fn_1_15C4EC_Arg *arg0);
extern u32 fn_1_149FB4(s32 index);
extern void fn_1_A5244(u8 index);
extern void fn_1_51564(u16 first, u16 second, u16 third, u16 fourth, u16 fifth, u16 sixth);
extern void fn_1_5158C(FontDrawPacket *packet, u32 color, s16 x, s16 y);
extern f32 lbl_8006D21C(s32);
extern f32 lbl_8006D188(s32);
extern f32 lbl_1_rodata_DD6C[11];
extern f32 lbl_1_rodata_DE50[39];
extern void fn_1_496FC(f32 value1, f32 value2);
extern void fn_1_495FC(void);
extern void fn_1_495C8(u8 value);
extern void fn_1_15DD7C(int arg0);
extern void fn_1_15C6C0(s32 arg0, s32 arg1);
extern void fn_1_49614(void);
extern void fn_1_A4C9C(s32 index, u8 value);
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern void fn_1_15C0AC(void);
extern void fn_1_15BEBC(u16 mask, Obj_1_bss_8F8E0 *state);
extern u32 fn_1_15BE38(void);
extern u16 lbl_1_bss_8F980[16];
extern u16 lbl_1_bss_8F9A0[480];
extern f32 lbl_1_rodata_DD58;
extern f64 lbl_1_rodata_DD60;
extern u32 __cvt_fp2unsigned(f32);
extern u32 fn_1_58C4(void);
extern void fn_1_494DC(s16 index);
extern void fn_1_49514(u32 *);
extern void fn_1_4955C(f32 value1, f32 value2);
extern void fn_1_495A0(f32 value);
extern void fn_1_495B0(u32 value);
extern void OSReport(const char *msg, ...);
extern f32 lbl_8006D0B4(f32);
extern void fn_1_15E7F4(void *arg0, s32 arg1);
extern void fn_1_15EC40(struct fn_1_15EC40_Arg0 *arg0);

/* the packet is only read: through a const pointer the GC/2.5 scheduler hoists the +0x54 load above the
 * saved-LR store, as retail does */
void fn_1_15C4EC(const fn_1_15C4EC_Arg *arg0) {
    s32 index = arg0->unk_54;

    fn_80074188(lbl_1_bss_8FD68[index][0], lbl_1_bss_8FD68[index][1], lbl_1_bss_8FD68[index][2],
                lbl_1_bss_8FD68[index][3]);
}
/* fzgx:end fn_1_15C4EC */

/* fzgx:begin fn_1_15C5A4 noprologue */
/* WARNING: compiler-diff device, not original code: `__restrict` on the vertices (2003 game code would not
 * use restrict; replaces opt_common_subs/opt_dead_assignments off). Vertex callback of the FontDrawPacket
 * family (like fn_1_15C4EC): retail loads
 * packet->unk_54 once and keeps it across the stores to v[0].x; same qualifier as the sibling callback. */
void fn_1_15C5A4(const FontDrawPacket *packet, FontVertex *__restrict v) {
    s32 index = packet->unk_54 / lbl_1_rodata_DD58;

    fn_80074188(lbl_1_bss_8FD68[index][0], lbl_1_bss_8FD68[index][1], lbl_1_bss_8FD68[index][2],
                lbl_1_bss_8FD68[index][3]);
    v[0].x += packet->unk_54 - (f32)(index * 1000000);
    v[1].x += packet->unk_54 - (f32)(index * 1000000);
}
/* fzgx:end fn_1_15C5A4 */

/* fzgx:begin fn_1_15E1D0 noprologue */
#include "types.h"

struct fn_1_15E1D0_lbl_1_bss_8FDA8_0_E52 {
    u8 pad_0[0x30];
    f32 unk_30;
};
struct fn_1_15E1D0_lbl_1_bss_8FDA8 {
    struct fn_1_15E1D0_lbl_1_bss_8FDA8_0_E52 unk_0[1];
};

extern struct fn_1_15E1D0_lbl_1_bss_8FDA8 lbl_1_bss_8FDA8;

f32 fn_1_15E1D0(u32 arg0) {
    return lbl_1_bss_8FDA8.unk_0[arg0].unk_30;
}
/* fzgx:end fn_1_15E1D0 */

/* fzgx:begin fn_1_15E44C noprologue */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/bg_win.h"
#include "font.h"

extern u32 fn_1_435C(u32 value);
extern s32 fn_1_3F8C(const void *, void *, void *, u32);
extern void fn_1_15E1E8(u8 *value);

typedef struct {
    f32 header[4][4];
    Obj_1_bss_8FDA8 entries;
    u8 unk_114;
    u8 pad_115[3];
    s32 unk_118;
    u8 pad_11C[0x1c];
    u32 unk_138;
} WindowState;

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
u32 fzgx_obj_lbl_1_bss_8FD68[16];
Obj_1_bss_8FDA8 fzgx_obj_lbl_1_bss_8FDA8;
u8 lbl_1_bss_8FE7C;
u8 fzgx_pool_lbl_1_bss_8FD68_gap_8FE7D;
u16 fzgx_pool_lbl_1_bss_8FD68_gap_8FE7D_fill_8FE7E;
s32 lbl_1_bss_8FE80;
u32 fzgx_pool_lbl_1_bss_8FE80_fill_8FE84[7];
u32 lbl_1_bss_8FEA0;

#pragma section code_type ".fzgxpool"
static void fzgx_bss_layout(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink: MWCC emits .bss objects in first-access order */
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8FD68;
    s = *(u8 *)&fzgx_obj_lbl_1_bss_8FDA8;
    s = lbl_1_bss_8FE7C;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_8FD68_gap_8FE7D;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_8FD68_gap_8FE7D_fill_8FE7E;
    s = *(u8 *)&lbl_1_bss_8FE80;
    s = *(u8 *)&fzgx_pool_lbl_1_bss_8FE80_fill_8FE84;
    s = *(u8 *)&lbl_1_bss_8FEA0;
}
#pragma section code_type ".text"

void fn_1_15E44C(void) {
    
    u8 state = lbl_1_bss_3C30.unk_13F5;
    s32 index = *(s32 *)((u8 *)&lbl_1_bss_8FE80 + ((state - 1) % 4) * 4);
    u32 value = lbl_1_bss_8FEA0;
    void *result;

    if (lbl_1_bss_8FE7C) {
        s32 count = lbl_1_bss_3C30.unk_13F4;
        lbl_1_bss_8FE7C = 0;
        if (count - state < 4 && index != -1) {
            s32 offset = index * 0x34;
            Obj_1_bss_8FDA8 *entry = (Obj_1_bss_8FDA8 *)((u8 *)&fzgx_obj_lbl_1_bss_8FDA8 + offset);
            entry->unk_0 |= 0x10;
            result = (void *)fn_1_435C(value);
            fn_1_3F8C(lbl_1_data_4C980, (void *)fn_1_15E1E8, &entry->unk_9, 13);
            (&fzgx_obj_lbl_1_bss_8FDA8.unk_9)[offset] = 0x3c;
            fn_1_435C((u32)result);
        }
    }
}
/* fzgx:end fn_1_15E44C */
