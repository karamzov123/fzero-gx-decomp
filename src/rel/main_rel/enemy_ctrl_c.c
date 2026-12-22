#include "types.h"
#include "dol/mathutil.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"

#include "rel/main_rel/enemy_ctrl.h"
#include "font.h"
#include "lc_mtx.h"

/* _prologue */
typedef signed short s16;

/* _prologue */

/* _prologue */
typedef unsigned short u16;

/* _prologue */

/* _prologue */
typedef unsigned char u8;

/* _prologue */
typedef float f32;

/* _prologue */
typedef double f64;


/* _prologue */
typedef struct Sprite {
    s32 used;
    u8 pad_4[2];
    s16 state;
    FontDrawPacket packet;
    u8 pad_60[0x18];
    void (*func)(void *);
    u32 unk_7C;
} Sprite;



/* _prologue */
typedef struct {
    u32 flags;
    f32 steer;
    f32 unk_8;
    f32 throttle;
    f32 unk_10;
    f32 unk_14;
    f32 target;
    f32 lateral;
    f32 prev_lateral;
    f32 unk_24;
    u8 state;
    u8 next_state;
    u8 rival;
    u8 zone;
    u8 state_timer;
    u8 unk_2D;
    u8 unk_2E;
    u8 timer;
    u8 blink;
    u8 lane;
    u8 pad_32[2];
    u8 unk_34;
    u8 spin_timer;
    u8 zone_type;
    u8 start_delay;
    u8 param;
    u8 cooldown;
    u8 unk_3A;
    u8 pad_3B;
    u32 unk_3C;
    u8 pad_40[4];
    f32 last_pos;
} CpuBlock;

/* _prologue */
typedef struct {
    u32 flags;
    s16 id;
    u8 pad_6[0x16];
    f32 unk_1C;
    u8 pad_20[0x5C];
    f32 pos[3];
    u8 pad_88[0x64];
    f32 mtx[3][4];
    u8 pad_11C[0x60];
    f32 unk_17C;
    u8 pad_180[4];
    f32 speed;
    u8 pad_188[2];
    u8 unk_18A;
    u8 pad_18B[0x31];
    f32 unk_1BC[3];
    u8 pad_1C8[0x2BC];
    CpuBlock *ai;
    u8 pad_488[0x620 - 0x488];
} Machine;

/* _prologue */
typedef struct {
    u8 pad_0[0x7C];
    u32 unk_7C;
    u8 pad_80[4];
    f32 unk_84;
    s32 unk_88;
    s32 unk_8C;
    u8 pad_90[0x68];
    f32 unk_F8;
    u8 pad_FC[4];
    f32 unk_100;
    u16 unk_104;
    u8 pad_106[2];
    f32 unk_108;
    u8 pad_10C[9];
    u8 unk_115;
    u8 pad_116[2];
    s32 unk_118;
} Progress;






/* _prologue */

/* _prologue */

/* _prologue */



/* _prologue */
typedef struct EnemyCtrlEntry {
    s16 x;
    s16 y;
    f32 scale;
    s16 ofs_x;
    s16 ofs_y;
} EnemyCtrlEntry;



/* _prologue */

/* _prologue */

/* _prologue */

/* _prologue */

/* _prologue */

/* _prologue */

/* _prologue */

/* _prologue */

/* _prologue */

/* _prologue */
typedef void (*fn_1_C742C_DrawFunc)(s32, s32, s32);









/* _prologue */
typedef struct EnemyCtrlFace {
    u32 unk_0;
    u32 unk_4;
    u8 pad_8[0x10];
    s32 unk_18;
    u8 pad_1C[0x1C];
    u32 unk_38;
    u32 unk_3C;
    u8 pad_40[0x20];
    u32 unk_60;
} EnemyCtrlFace;


/* _prologue */
typedef struct EnemyCtrl_CA218 {
    u32 value;
    u8 pad4[2];
    s16 state;
    u32 action;
} EnemyCtrl_CA218;







/* _prologue */
typedef struct fn_1_CD6C0_object {
    s32 flags;
    u16 pad4;
    s16 state;
    u8 pad8[0x2c];
    f32 value;
    u8 pad38[0x28];
    void *controller;
} fn_1_CD6C0_object;








/* _prologue */
typedef struct {
    u8 unk_0;
    u8 unk_1;
    u16 unk_2;
    u8 pad_4[0x14];
    u16 unk_18;
} fn_1_D0428_Record;


/* _prologue */
typedef struct {
f32 x;
f32 y;
f32 z;
} Fn183D28Vec3;

/* _prologue */
typedef struct {
f32 value0;
f32 value1;
f32 value2;
} Sig_fn_8006F78C_Fn8006F78CData;

/* _prologue */
struct fn_1_D0E74_lbl_1_rodata_6080 {
    f64 unk_0;
};

/* _prologue */
struct Sig_fn_8003432C_fn_8003432C_Arg2 {
    u32 unk_0;
};

/* _prologue */
struct Sig_GXPeekZ_GXPeekZ_Arg2 {
    u32 unk_0;
};

/* _prologue */










/* enemy_ctrl_apply_ai_output */
typedef struct Fn1C6ED4Data {
    u32 flags;
    f32 value_4;
    f32 value_8;
    f32 value_c;
    f32 value_10;
    f32 value_14;
} Fn1C6ED4Data;

/* enemy_ctrl_apply_ai_output */
typedef struct Fn1C6ED4Enemy {
    u32 flags;
    u8 pad_4[0x1f0];
    f32 output_1f4;
    f32 output_1f8;
    f32 output_1fc;
    f32 output_200;
    f32 output_204;
    u8 pad_208[0x27c];
    Fn1C6ED4Data *data;
} Fn1C6ED4Enemy;



/* fn_1_C742C */
typedef signed char s8;
















/* fn_1_CB424 */
union Cb424_col {
	u32 w;
	struct {
		u8 r;
		u8 g;
		u8 b;
		u8 a;
	} c;
};















/* fn_1_D0E74 */
struct fn_1_D0E74_lbl_1_data_3D648 {
    u8 pad_0[0x4];
    u16 unk_4;
    u16 unk_6;
    u16 unk_8;
    u8 pad_A[0x16];
    u8 unk_20;
    u8 unk_21;
    u8 unk_22;
    u8 unk_23;
};

extern u32 GXPeekZ(u32, u32, struct Sig_GXPeekZ_GXPeekZ_Arg2 *);
extern void GXPokeAlphaRead(u32 arg0);
/* The result is an int for its callers: fn_1_CA2A4 and fn_1_CA690 use r3 as it is (no clrlwi), and face.c and
 * accessory.c declare u32 too. Retail's body (lbz, blr) fits both types. game.c still defines it as u8. */
extern u32 fn_1_3F7E0(void);
extern void fn_1_53830(u32, f32, u8, GXColor *, GXColor *);  /* fzgx-allow: S2 prototype matches the definition in font.c */
extern u16 fn_1_A5DB0(void);
extern void debug_draw_begin(void);
extern void debug_draw_rect_outline(s16 x, s16 y, s16 w, s16 h, GXColor color);
extern void debug_draw_rect_fill(s16 x, s16 y, s16 w, s16 h, GXColor color);
extern void debug_draw_end(void);
/* The result is signed for its caller: fn_1_C8294 tests it with cmpwi. face.c defines it as u32 (lwz, blr fits both). */
extern void GXPeekARGB(u16 x, u16 y, u32 *color);
void enemy_ctrl_cleanup(void);
void enemy_ctrl_reset_ai_wrapper(void *arg0);
void enemy_ctrl_update_ai(Machine *car);
void enemy_ctrl_apply_ai_output(Fn1C6ED4Enemy *self);
uintptr_t enemy_ctrl_get_line_data(void);
void enemy_ctrl_set_mode_flag(u8 value);
void fn_1_C6F8C(void);
void fn_1_C7224(void);
extern void fn_1_C742C(void);
extern s16 fn_1_C8294(const EnemyCtrlEntry *entries, u8 count, s32 flag);
void fn_1_C96A4(s32 arg0, s32 x, s32 y);
extern void fn_1_CA2A4(int);
void fn_1_CA440(s32 arg0, s32 arg1, s32 arg2);
extern void fn_1_CA690(int, int, int);
void fn_1_CAEBC(s32 arg0, s32 arg1, s32 arg2);
void fn_1_CB404(u8 value);
void fn_1_CC27C(s32 arg0, s32 arg1, s32 arg2);
void fn_1_CC8E4(s32 arg0, s32 arg1, s32 arg2);
void fn_1_CD36C(s32 arg0, s32 arg1, s32 arg2);
void fn_1_D0728(u32 arg0, u32 arg1);
void fn_1_D0790(void);
void fn_1_D07AC(u32 index, u32 value);
void fn_1_D07C4(u32 arg0, u32 arg1);
void fn_1_D07E0(f32 arg0, f32 arg1, f32 arg2);
void fn_1_D0D68(s32 arg0);
u32 fn_1_D0D88(void);
u16* fn_1_D0D98(void);
u8* fn_1_D0DA8(void);
u8* fn_1_D0DB8(void);
u8* fn_1_D0DC8(void);
u8* fn_1_D0DD8(void);
u8* fn_1_D0DE8(void);
u16* fn_1_D0DF8(void);
u8* fn_1_D0E08(void);
u16* fn_1_D0E18(void);
Obj_1_data_3D648* fn_1_D0E28(void);
u8* fn_1_D0E34(void);
u8* fn_1_D0E44(void);
u8* fn_1_D0E54(void);
u8* fn_1_D0E64(void);
void fn_1_D0E74(void);
void fn_1_D0F60(void);

extern void fn_1_CB424();

Obj_1_data_3D648 lbl_1_data_3D648 = {
    0, 320, 240, 240, {0}, 25, 25, 6, 100, 100, {0}, 0xFF000000, 0, 0, 0, 0, {0}
};

u32 fn_1_D0D88(void) {
    return lbl_1_data_3D648.unk_0;
}

u16* fn_1_D0D98(void) {
    return &lbl_1_data_3D648.unk_4;
}

// Return the address of the object's 16-bit field at offset 0x6.

u8* fn_1_D0DA8(void) {
    return (u8*)&lbl_1_data_3D648.unk_6;
}

// Returns the byte address of the object's field at offset 0x8.

u8* fn_1_D0DB8(void) {
    return (u8*)&lbl_1_data_3D648.unk_8;
}

u8* fn_1_D0DC8(void) {
    return (u8*)&lbl_1_data_3D648 + 0xc;
}

// Return the address of the enemy-control value at offset 0x10.

u8* fn_1_D0DD8(void) {
    return (u8*)&lbl_1_data_3D648.unk_10;
}

// Return the address of the object's field at offset 0x12.

u8* fn_1_D0DE8(void) {
    return (u8*)&lbl_1_data_3D648.unk_12;
}

// Return the enemy-control field at offset 0x14.

u16* fn_1_D0DF8(void) {
    return &lbl_1_data_3D648.unk_14;
}

// Return the address of the enemy-control field at offset 0x16.

u8* fn_1_D0E08(void) {
    return (u8*)&lbl_1_data_3D648.unk_16;
}

// Return the address of the enemy-control field at offset 0x18.

u16* fn_1_D0E18(void) {
    return &lbl_1_data_3D648.unk_18;
}

// Return the enemy-control data block.

Obj_1_data_3D648* fn_1_D0E28(void) {
    return &lbl_1_data_3D648;
}

// Returns the status-byte array beginning at the shared enemy data block.

u8* fn_1_D0E34(void) {
    return &lbl_1_data_3D648.unk_20;
}

// Return the address of the enemy controller's status byte.

u8* fn_1_D0E44(void) {
    return &lbl_1_data_3D648.unk_21;
}

// Returns the address of this object's byte flag.

u8* fn_1_D0E54(void) {
    return &lbl_1_data_3D648.unk_22;
}

// Returns the address of the enemy-control byte at offset 0x23.

u8* fn_1_D0E64(void) {
    return &lbl_1_data_3D648.unk_23;
}

void fn_1_D0E74(void) {
    GXPokeAlphaRead((2U));
    GXPeekARGB(((*(struct fn_1_D0E74_lbl_1_data_3D648 *)&lbl_1_data_3D648).unk_4), ((*(struct fn_1_D0E74_lbl_1_data_3D648 *)&lbl_1_data_3D648).unk_6), (u32 *)((struct Sig_fn_8003432C_fn_8003432C_Arg2 *)((struct Sig_fn_8003432C_fn_8003432C_Arg2 *) (((u8 *)(&(*(struct fn_1_D0E74_lbl_1_data_3D648 *)&lbl_1_data_3D648)) + 28)))));
    (*(struct fn_1_D0E74_lbl_1_data_3D648 *)&lbl_1_data_3D648).unk_20 = ((*(u32 *)((u8 *)(&(*(struct fn_1_D0E74_lbl_1_data_3D648 *)&lbl_1_data_3D648)) + 28)) >> 0x18U);
    (*(struct fn_1_D0E74_lbl_1_data_3D648 *)&lbl_1_data_3D648).unk_21 = ((*(u32 *)((u8 *)(&(*(struct fn_1_D0E74_lbl_1_data_3D648 *)&lbl_1_data_3D648)) + 28)) >> 0x10U);
    (*(struct fn_1_D0E74_lbl_1_data_3D648 *)&lbl_1_data_3D648).unk_22 = ((*(u32 *)((u8 *)(&(*(struct fn_1_D0E74_lbl_1_data_3D648 *)&lbl_1_data_3D648)) + 28)) >> 8U);
    (*(struct fn_1_D0E74_lbl_1_data_3D648 *)&lbl_1_data_3D648).unk_23 = (*(u32 *)((u8 *)(&(*(struct fn_1_D0E74_lbl_1_data_3D648 *)&lbl_1_data_3D648)) + 28));
    GXPeekZ(((*(struct fn_1_D0E74_lbl_1_data_3D648 *)&lbl_1_data_3D648).unk_4), ((*(struct fn_1_D0E74_lbl_1_data_3D648 *)&lbl_1_data_3D648).unk_6), (struct Sig_GXPeekZ_GXPeekZ_Arg2 *)((struct Sig_GXPeekZ_GXPeekZ_Arg2 *) (((u8 *)(&(*(struct fn_1_D0E74_lbl_1_data_3D648 *)&lbl_1_data_3D648)) + 12))));
    (*(struct fn_1_D0E74_lbl_1_data_3D648 *)&lbl_1_data_3D648).unk_8 = ((480.0f * (*(struct fn_1_D0E74_lbl_1_data_3D648 *)&lbl_1_data_3D648).unk_6) / fn_1_A5DB0());
}

/* Debug EFB magnifier: reads the (cols+1) x (rows+1) framebuffer pixels around (unk_4, unk_6)
 * with GXPeekARGB (GXPeekARGB) and draws each as a cell_w x cell_h square at (x0, y0), outlining
 * the centre cell and the sampled area in white. Off-screen pixels are skipped. */

void fn_1_D0F60(void) {
    s32 cell_w;
    s32 cell_h;
    s32 i;
    s32 j;
    s32 x0;
    s32 y0;
    s32 cols;
    s32 rows;
    s32 hw;
    s32 hh;
    s32 y;
    u32 argb;
    GXColor c;

    cols = lbl_1_data_3D648.unk_10;
    rows = lbl_1_data_3D648.unk_12;
    x0 = lbl_1_data_3D648.unk_16;
    y0 = lbl_1_data_3D648.unk_18;
    cell_w = lbl_1_data_3D648.unk_14;
    cell_h = lbl_1_data_3D648.unk_14;
    hw = cols / 2;
    hh = rows / 2;
    debug_draw_begin();
    for (i = -hw; i <= hw; i++) {
        for (j = -hh; j <= hh; j++) {
            if (((lbl_1_data_3D648.unk_4 + i) > 639.0f ? 0 : (lbl_1_data_3D648.unk_4 + i) >= 0)
                && ((y = lbl_1_data_3D648.unk_6 + j) > fn_1_A5DB0() - 1 ? 0 : y >= 0)) {
                GXPeekARGB(lbl_1_data_3D648.unk_4 + i, y, &argb);
                c.a = (argb & 0xFF000000) >> 24;
                c.r = (argb & 0xFF0000) >> 16;
                c.g = (argb & 0xFF00) >> 8;
                c.b = argb & 0xFF;
                debug_draw_rect_fill(x0 + i * cell_w + 1, y0 + j * cell_h + 1, cell_w - 1, cell_h - 1, c);
                if (i == 0 && j == 0) {
                    static const GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
                    debug_draw_rect_outline(x0 - 1, y0 - 1, cell_w + 2, cell_h + 2, white);
                }
            }
        }
    }
    {
        static const GXColor white = {0xFF, 0xFF, 0xFF, 0xFF};
        debug_draw_rect_outline(lbl_1_data_3D648.unk_4 - hw - 1,
                   480.0f * (lbl_1_data_3D648.unk_6 - hh - 1) / fn_1_A5DB0(),
                   cols + 2,
                   480.0f * (rows + 2) / fn_1_A5DB0(),
                   white);
    }
    debug_draw_end();
}

extern u32 fn_1_3F7E0(void);
