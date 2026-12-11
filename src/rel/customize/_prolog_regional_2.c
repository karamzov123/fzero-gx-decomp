/* Previously matched Japan/PAL units of customize.c, retained until that TU matches those releases as one unit. */
#include "types.h"
#include "ppc_intrinsics.h"
#include "rel/customize/globals.h"
extern u32 lbl_1_bss_6D82C;
extern u32 lbl_1_bss_6EAD0;

extern s16 lbl_1_bss_96A;
typedef struct {
    s32 unk_0;
    u8 unk_4;
} Obj_1_bss_970;
extern Obj_1_bss_970 lbl_1_bss_970;
#include "game/pad.h"
extern GamePad lbl_1_bss_9F8[4];
extern s32 lbl_3_bss_120;
typedef struct {
    u8 pad_0[0x20];
    s16 count;
    s16 values[10];
} CustomizeList;
typedef struct {
    CustomizeList lists[3];
    u8 pad_A2[0x22];
    s16 scroll;
    u8 pad_C6[0xA];
} Obj_3_bss_20_Prolog;
extern Obj_3_bss_20_Prolog lbl_3_bss_20;
extern u8 lbl_3_bss_20860[0x1100];
extern u8 lbl_3_bss_21960[10368];
extern u8 lbl_3_bss_2437C[44];
extern u32 lbl_3_bss_243A8;
extern u32 lbl_3_bss_243C0;
extern u32 lbl_3_bss_2C7C0[66624];
extern s16 lbl_3_bss_6D8C0[600];
extern u8 lbl_3_bss_6DE20[0xFD40];
extern u8 lbl_3_bss_7DB60[0x520];
extern s32 lbl_3_bss_7E080;
extern s32 lbl_3_bss_8;
extern s32 lbl_3_data_11D4;
extern s32 lbl_3_data_11D8;
extern char lbl_3_data_15CC[5];
extern s32 lbl_3_data_B8;
extern const char * lbl_3_data_E80[12];


extern u32 lbl_801A6410;
extern s32 lbl_801A66B4;
extern void fn_3_8F8(void);
extern void fn_3_BA0(void);
extern void fn_3_1308C(u32, u32, u32);
extern void fn_3_11F60(u32, u32);
extern void fn_1_A0680(void);
extern void fn_1_3CF0(u32, u32);
extern void fn_1_5124(u32, u32);
extern void fn_80074CF4(f32, f32, f32);
extern void OSReport(const char *format, ...);
extern void *memset(void *, int, u32);
extern u16 fn_1_A5DB0(void);
extern u16 fn_1_A5D88(void);
extern void fn_1_411A4(u32);
extern u32 fn_1_7BA08(u16, u16, u16);
extern void fn_1_7BA48(u32);
extern s32 fn_1_465D0(const char *, s32);
extern void fn_1_545B8(void);
extern void fn_1_7BAF8(void);
extern u32 lbl_801A66C8[];
extern void fn_3_11FA0(void);
extern void fn_3_130A8(void);
extern void fn_1_3C78(void);
extern void fn_1_41A8(void);
extern void fn_1_6400(void);
extern void fn_1_8D168(void *);
extern void fn_1_412A0(u32);
extern void fn_1_56298(f32, f32, f32, f32);
extern void fn_1_A0AA4(void);
extern s32 fn_1_46DC4(s32);
extern void fn_1_53C9C(void *color, char *text, f32 x, f32 y, f32 scale, f32 spacing, f32 alpha);
extern void fn_3_968C();
extern void fn_3_60C8(void);
extern u8 fn_1_F8C50(s32);
extern void fn_3_7A30(void);
extern void fzgx_pool_f32(f32);
extern void fzgx_pool_f64(f64);
extern void fzgx_pool_addr(void *);
extern void fn_3_2BFB4(void);
extern char lbl_3_data_15D8[];
extern void fn_3_3438(void);
extern u32 fn_1_B7F08(void);
extern s32 fn_1_F7954(void);
extern void fn_3_23524(void);
extern void fn_3_78C8(s32);
extern void fn_3_BA74(void);
extern s16 fn_1_F7B80(void);

/* fzgx:begin fn_3_0 noprologue */
#include "types.h"

typedef struct {
    u8 field_0;
    u8 pad[3];
    u32 field_4[1];
} Part;

typedef struct {
    Part parts[3];
    u8 pad_18[2];
    s16 indices[3];
} Bss20;

extern u16 lbl_3_bss_20[104];
extern u8 lbl_3_bss_140[];

extern void fn_80008BA8(void *, const void *, u32);
extern s16 fn_1_14F118(s16, s16);
extern s32 fn_1_F809C(s32);
extern s16 fn_1_14F090(s16, s16);
extern s16 fn_1_14F01C(s16);
extern u32 fn_1_151BE8(s16, s16);
extern s32 fn_1_8D690(s16);

static inline void helper(Bss20 *bss20) {
    s16 i;
    s16 *pIndex;
    s32 j;

    for (i = 0; i < 3; i++) {
        bss20->indices[i] = 0;
        bss20->parts[i].field_0 = fn_1_14F090(i, bss20->indices[i]);
        pIndex = &bss20->indices[i];
        while (fn_1_F809C(bss20->parts[i].field_0) == 0) {
            s32 val;

            if ((val = *pIndex + 1) > fn_1_14F01C(i) - 1) {
                val = 0;
            } else if (val < 0) {
                val = fn_1_14F01C(i) - 1;
            }
            *pIndex = val;
            bss20->parts[i].field_0 = fn_1_14F090(i, *pIndex);
        }
        for (j = 0; (s16)j < 1; j++) {
            bss20->parts[i].field_4[j] = fn_1_151BE8(bss20->parts[i].field_0, j);
        }
    }
    lbl_3_bss_20[103] = 6;
}

static inline void helper_b(Bss20 *bss20) {
    s16 i;
    s32 j;

    for (i = 0; i < 3; i++) {
        bss20->indices[i] = 0;
        bss20->parts[i].field_0 = fn_1_14F090(i, bss20->indices[i]);
        while (fn_1_F809C(bss20->parts[i].field_0) == 0) {
            s32 val;

            if ((val = bss20->indices[i] + 1) > fn_1_14F01C(i) - 1) {
                val = 0;
            } else if (val < 0) {
                val = fn_1_14F01C(i) - 1;
            }
            bss20->indices[i] = val;
            bss20->parts[i].field_0 = fn_1_14F090(i, bss20->indices[i]);
        }
        for (j = 0; (s16)j < 1; j++) {
            bss20->parts[i].field_4[j] = fn_1_151BE8(bss20->parts[i].field_0, j);
        }
    }
    lbl_3_bss_20[103] = 6;
}

static inline void helper_c(Bss20 *bss20) {
    s16 i;
    s32 j;

    for (i = 0; i < 3; i++) {
        bss20->indices[i] = 0;
        bss20->parts[i].field_0 = fn_1_14F090(i, bss20->indices[i]);
        while (fn_1_F809C(bss20->parts[i].field_0) == 0) {
            s32 val;

            if ((val = bss20->indices[i] + 1) > fn_1_14F01C(i) - 1) {
                val = 0;
            } else if (val < 0) {
                val = fn_1_14F01C(i) - 1;
            }
            bss20->indices[i] = val;
            bss20->parts[i].field_0 = fn_1_14F090(i, bss20->indices[i]);
        }
        for (j = 0; (s16)j < 1; j++) {
            bss20->parts[i].field_4[j] = fn_1_151BE8(bss20->parts[i].field_0, j);
        }
    }
    lbl_3_bss_20[103] = 6;
}

/* The index table at the head of the work buffer. */
#define BSS20 ((Bss20 *)lbl_3_bss_20)

void fn_3_0(s16 arg0, s32 arg1) {
    s32 offset;
    u8 *p;
    u32 flags;

    offset = arg0 * 0x81C0;
    p = (u8 *)&lbl_3_bss_140 + offset;
    flags = *(u32 *)p;

    if (flags & 0x80000000) {
        if (flags & 0x40000000) {
            s16 i;
            s32 flag = 0;

            fn_80008BA8(lbl_3_bss_20, p + 0x81A4, 0x18);
            for (i = 0; i < 3; i++) {
                BSS20->indices[i] = fn_1_14F118(BSS20->parts[i].field_0, i);
                if (BSS20->indices[i] == -1) {
                    flag = 1;
                }
                if (arg1 != 0 && fn_1_F809C(BSS20->parts[i].field_0) == 0) {
                    flag = 1;
                }
                if (flag == 1) {
                    helper(BSS20);
                    return;
                }
            }

            if (arg1 != 0 && fn_1_8D690(lbl_3_bss_140[offset + 0x81A0]) == 0) {
                lbl_3_bss_20[103] = 6;
            } else {
                lbl_3_bss_20[103] = lbl_3_bss_140[offset + 0x81A0];
            }
        } else {
            helper_b((Bss20 *)lbl_3_bss_20);
            lbl_3_bss_20[103] = lbl_3_bss_140[offset + 0x81A0];
        }
    } else {
        helper_c((Bss20 *)lbl_3_bss_20);
    }
}

/* fzgx:end fn_3_0 */

/* fzgx:begin fn_3_844 noprologue */
#include "types.h"

extern void fn_3_2B774(void);
extern void fn_3_BD30(void);
extern void fn_1_4A00(u32, u32, u32);
extern void fn_1_A2D84(u32);

extern s16 lbl_1_bss_962;
#include "game/pad.h"
extern GamePad lbl_1_bss_9F8[4];
extern s32 lbl_1_bss_970;
extern s16 lbl_1_bss_968;
extern u32 lbl_1_bss_6EAB4;
extern u32 lbl_3_bss_20850;

void fn_3_844(void) {
    fn_3_2B774();
    fn_3_BD30();

    if (lbl_1_bss_962 == 0x5c) {
        if ((lbl_1_bss_9F8[0].pressed.buttons >> 9) & 1) {
            fn_1_4A00(0, 0xf, lbl_3_bss_20850);
            lbl_1_bss_970 = 0x10;
            fn_1_A2D84(0xA9010200);
            lbl_1_bss_6EAB4 |= 0x24;
        }

        if (lbl_1_bss_970 > 0) {
            if (--lbl_1_bss_970 == 0) {
                lbl_1_bss_968 = 1;
            }
        }
    }
}
/* fzgx:end fn_3_844 */

/* fzgx:begin fn_3_8F8 */
extern u32 lbl_3_bss_2084C;

extern u32 fn_1_435C(u32);
extern void fn_1_407C(void);
extern void fn_1_3CC4(void);
extern void camera_update(void);

void fn_3_8F8(void) {
    fn_1_435C(lbl_3_bss_2084C);
    fn_1_407C();
    fn_1_3CC4();
    camera_update();
    fn_1_435C(lbl_3_bss_20850);
    fn_1_407C();
}
/* fzgx:end fn_3_8F8 */

/* fzgx:begin fn_3_3F20 noprologue */
#include "types.h"

#include "rel/customize/globals.h"
#include "game/pad.h"

extern s32 lbl_3_bss_120;
extern u16 lbl_1_bss_96A;
#include "game/pad.h"
extern GamePad lbl_1_bss_9F8[4];
extern u32 lbl_3_bss_243A8[6];
extern u32 lbl_801A66A8;
extern s32 fn_1_4C10(void);
extern void fn_1_4A00(s32, s32, u32);
extern void fn_1_A2D84(u32);

static inline s16 fn_3_3F20_Move(s16 idx) {
    s16 d = 0;

    if (PAD_BIT(lbl_1_bss_9F8[idx].repeat.buttons, 0) || PAD_BIT(lbl_1_bss_9F8[idx].repeat.analog, 0)) {
        d--;
        fn_1_A2D84(0xA9010000);
        lbl_801A66A8 = 0;
    }
    if (PAD_BIT(lbl_1_bss_9F8[idx].repeat.buttons, 1) || PAD_BIT(lbl_1_bss_9F8[idx].repeat.analog, 1)) {
        d++;
        fn_1_A2D84(0xA9010000);
        lbl_801A66A8 = 0;
    }
    return d;
}

static inline void fn_3_3F20_Select(void) {
    s16 err;
    s16 d;
    s16 idx;
    s32 val;
    Obj_3_bss_F0 *pObj;

    err = 0;
    idx = lbl_3_bss_F0.unk_6;
    d = fn_3_3F20_Move(idx);
    pObj = &lbl_3_bss_F0;
    val = pObj->unk_4 + d;
    pObj->unk_4 = val > 2 ? 0 : val < 0 ? 2 : val;
    if (PAD_BIT(lbl_1_bss_9F8[idx].pressed.buttons, 8)) {
        err = 1;
        fn_1_A2D84(0xA9010100);
    } else if (PAD_BIT(lbl_1_bss_9F8[idx].pressed.buttons, 9)) {
        fn_1_A2D84(0xA9010200);
        err = -1;
    }
    if (err) {
        fn_1_4A00(0, 15, lbl_3_bss_20850);
        lbl_3_bss_243A8[0] = 0;
    }
    if (err == -1) {
        lbl_3_bss_120 = 0x5e;
    } else if (err == 1) {
        switch (pObj->unk_4) {
        case 0:
            lbl_3_bss_120 = 0x5e;
            break;
        case 1:
            lbl_3_bss_120 = 0x64;
            break;
        case 2:
            lbl_3_bss_120 = 0x6e;
            break;
        default:
            lbl_3_bss_120 = 0x5e;
            break;
        }
    }
}

void fn_3_3F20(void) {
    u32 flags;
    s32 ready;

    if (lbl_3_bss_120 == -1) {
        fn_1_4C10();
    }
    flags = lbl_3_bss_F0.unk_24;
    if ((flags & (~((u32)-1 >> 1))) != 0 &&
        (flags & 1) == 0 &&
        (lbl_3_bss_F0.unk_0 & 2) == 0) {
        ready = 1;
    } else if (fn_1_4C10() != 0) {
        ready = 1;
    } else {
        ready = 0;
    }
    if (!ready) {
        if (lbl_3_bss_120 != -1) {
            s32 value = lbl_3_bss_120;
            lbl_3_bss_120 = -1;
            lbl_1_bss_96A = value;
        } else {
            fn_3_3F20_Select();
        }
    }
}
/* fzgx:end fn_3_3F20 */

/* fzgx:begin fn_3_41B0 */
extern u32 fn_1_435C(u32);
extern u32 fn_1_426C(u32);
extern void fn_1_48140(int);

void fn_3_41B0(void) {
    if (lbl_3_data_B8 != -1) {
        fn_1_435C(lbl_3_bss_20850);
        fn_1_426C(lbl_3_data_B8);
        lbl_3_data_B8 = -1;
    }
    fn_1_48140(0x85);
    fn_1_48140(0xa1);
}
/* fzgx:end fn_3_41B0 */

/* fzgx:begin fn_3_4218 */
extern void fn_3_5F28(void);
extern void fn_1_47F74(int);

void fn_3_4218(void) {
    fn_3_5F28();
    fn_1_47F74(0x4a);
    fn_1_47F74(0x54);
    fn_1_47F74(0x38);
    fn_1_47F74(0x3e);
    fn_1_47F74(0x37);
    fn_1_47F74(0x55);
    fn_1_47F74(0x30);
    fn_1_47F74(0x35);
    fn_1_47F74(0x3a);
    fn_1_47F74(0x40);
    fn_1_47F74(0x44);
    fn_1_47F74(0x50);
    fn_1_47F74(0x33);
    fn_1_47F74(0x2e);
    fn_1_47F74(0x31);
    fn_1_47F74(0x4f);
    fn_1_47F74(0x39);
    fn_1_47F74(0x3d);
    fn_1_47F74(0x4c);
    fn_1_47F74(0x3f);
    fn_1_47F74(0x48);
    fn_1_47F74(0x52);
    fn_1_47F74(0x45);
    fn_1_47F74(0x53);
    fn_1_47F74(0x3c);
    fn_1_47F74(0x56);
    fn_1_47F74(0x43);
    fn_1_47F74(0x42);
    fn_1_47F74(0x32);
    fn_1_47F74(0x2f);
    fn_1_47F74(0x34);
    fn_1_47F74(0x36);
    fn_1_47F74(0x4d);
    fn_1_47F74(0x46);
    fn_1_47F74(0x41);
    fn_1_47F74(0x51);
    fn_1_47F74(0x4e);
    fn_1_47F74(0x47);
    fn_1_47F74(0x3b);
    fn_1_47F74(0x4b);
    fn_1_47F74(0x49);
}
/* fzgx:end fn_3_4218 */

/* fzgx:begin fn_3_4538 noprologue */
#include "types.h"

#include "rel/customize/globals.h"
#include "game/pad.h"

extern s16 lbl_3_data_C4;
extern s16 fn_1_152CB4(s16, s32, s32, void *, s16, s16);
extern u32 fn_1_8D5F0(s32);
extern s32 fn_1_F7BE4(s32);
#include "game/pad.h"
extern GamePad lbl_1_bss_9F8[4];
extern u32 lbl_3_bss_2C584[98];
extern void fn_1_A2D84(u32);
extern s32 fn_1_152970(s16 *, s16 *, s16, u32, void *, s16, s16);
extern void fn_3_7A08(s16 *, s16 *, int);
extern void fn_3_BD00(u32, u32, u32, u32);
extern s16 lbl_3_bss_20[104];
extern u32 lbl_3_bss_243C0[8304];
extern s32 fn_3_837C(s16);

struct SaveRecord {
    u8 pad_0[5];
    u8 unk_5;
    u8 pad_6[0x819A];
    u8 machine;
    u8 pad_81A1[0x1F];
};

s32 fn_3_4538(void) {
    Obj_3_bss_F0 *p_lbl_3_bss_F0;
    s32 v1;
    s32 result;
    s32 v7;
    s32 v9;
    s16 v2;
    s16 v0;
    s32 v4;
    s32 v3;
    s16 lo, hi, x, y;
    p_lbl_3_bss_F0 = (Obj_3_bss_F0 *)&lbl_3_bss_F0;
    v0 = lbl_3_data_C4;
    v1 = p_lbl_3_bss_F0->unk_6;
    v2 = p_lbl_3_bss_F0->unk_8;
    result = 0;
    v7 = 0;
    v9 = 0;
    v4 = 0;
    for (v3 = 0; (s16)v3 < 41; v3++) {
        if ((fn_1_8D5F0(v3) & 0x10000000) && fn_1_F7BE4(v3)) {
            v4 = 1;
            break;
        }
    }
    if (PAD_BIT(lbl_1_bss_9F8[v1].repeat.buttons, 3) || PAD_BIT(lbl_1_bss_9F8[v1].repeat.analog, 3)) v7 = -1;
    if (PAD_BIT(lbl_1_bss_9F8[v1].repeat.buttons, 2) || PAD_BIT(lbl_1_bss_9F8[v1].repeat.analog, 2)) v7++;
    if (PAD_BIT(lbl_1_bss_9F8[v1].repeat.buttons, 0) || PAD_BIT(lbl_1_bss_9F8[v1].repeat.analog, 0)) v9 = -1;
    if (PAD_BIT(lbl_1_bss_9F8[v1].repeat.buttons, 1) || PAD_BIT(lbl_1_bss_9F8[v1].repeat.analog, 1)) v9++;
    if ((s16)v9 != 0 || (s16)v7 != 0) {
        lbl_3_data_C4 = fn_1_152CB4(lbl_3_data_C4, v7, v9, lbl_3_bss_2C584, 7, 7);
        if (!v4) {
            if (((u16)(lbl_3_data_C4 - 24) <= 2 || lbl_3_data_C4 == 27) && (s16)v7 > 0 && v0 == lbl_3_data_C4)
                lbl_3_data_C4 = 30;
        } else {
            if (lbl_3_data_C4 == 34 && (s16)v7 > 0 && v0 == lbl_3_data_C4)
                lbl_3_data_C4 = 40;
        }
    }
    if (v0 != lbl_3_data_C4) fn_1_A2D84(0xA9010000);
    fn_1_152970(&x, &y, lbl_3_data_C4, 0, lbl_3_bss_2C584, 7, 7);
    fn_3_7A08(&lo, &hi, 3);
    if (x < lo || x > hi) {
        fn_3_BD00(v7, 0, (s16)(v7 * 10), 0x800000);
        lbl_3_bss_20[98] -= v7;
    }
    if (fn_1_F7BE4(lbl_3_data_C4)) {
        s16 selection = lbl_3_data_C4;
        s32 offset = v2 * 0x81C0;
        u8 *base = (u8 *)&lbl_3_bss_140 + 0x81A0;
        base[offset] = selection;
        ((Obj_3_bss_140_Elem0 *)((u8 *)&lbl_3_bss_140 + offset))->unk_5 = selection;
    } else {
        u8 selection = ((struct SaveRecord *)lbl_3_bss_243C0)->machine;
        s32 offset = v2 * 0x81C0;
        u8 *base = (u8 *)&lbl_3_bss_140 + 0x81A0;
        base[offset] = selection;
        ((Obj_3_bss_140_Elem0 *)((u8 *)&lbl_3_bss_140 + offset))->unk_5 = selection;
    }
    if (fn_1_F7BE4(lbl_3_data_C4) && fn_3_837C(p_lbl_3_bss_F0->unk_8) == 1) {
        if (PAD_BIT(lbl_1_bss_9F8[v1].pressed.buttons, 12) || PAD_BIT(lbl_1_bss_9F8[v1].pressed.buttons, 11)) {
            result = 12;
            fn_1_A2D84(0xA9010100);
        } else if (PAD_BIT(lbl_1_bss_9F8[v1].pressed.buttons, 8)) {
            result = 11;
            fn_1_A2D84(0xA9010100);
        }
    }
    if (PAD_BIT(lbl_1_bss_9F8[v1].pressed.buttons, 9)) {
        result = -1;
        fn_1_A2D84(0xA9010200);
    }
    return result;
}
/* fzgx:end fn_3_4538 */

/* fzgx:begin fn_3_4A84 */
extern void fn_1_48140(int);

void fn_3_4A84(void) {
    fn_3_60C8();
    fn_1_48140(0x4a);
    fn_1_48140(0x54);
    fn_1_48140(0x38);
    fn_1_48140(0x3e);
    fn_1_48140(0x37);
    fn_1_48140(0x55);
    fn_1_48140(0x30);
    fn_1_48140(0x35);
    fn_1_48140(0x3a);
    fn_1_48140(0x40);
    fn_1_48140(0x44);
    fn_1_48140(0x50);
    fn_1_48140(0x33);
    fn_1_48140(0x2e);
    fn_1_48140(0x31);
    fn_1_48140(0x4f);
    fn_1_48140(0x39);
    fn_1_48140(0x3d);
    fn_1_48140(0x4c);
    fn_1_48140(0x3f);
    fn_1_48140(0x48);
    fn_1_48140(0x52);
    fn_1_48140(0x45);
    fn_1_48140(0x53);
    fn_1_48140(0x3c);
    fn_1_48140(0x56);
    fn_1_48140(0x43);
    fn_1_48140(0x42);
    fn_1_48140(0x32);
    fn_1_48140(0x2f);
    fn_1_48140(0x34);
    fn_1_48140(0x36);
    fn_1_48140(0x4d);
    fn_1_48140(0x46);
    fn_1_48140(0x41);
    fn_1_48140(0x51);
    fn_1_48140(0x4e);
    fn_1_48140(0x47);
    fn_1_48140(0x3b);
    fn_1_48140(0x4b);
    fn_1_48140(0x49);
}
/* fzgx:end fn_3_4A84 */

/* fzgx:begin fn_3_4BEC */

extern u32 fn_1_426C(u32);
extern u32 fn_1_435C(u32);
extern void fn_3_4A84(void);





void fn_3_4BEC(u32 arg0) {
    if ((lbl_3_bss_F0.unk_0 & 0x10000000) == 0) {
        fn_3_4A84();
        if (lbl_3_data_B8 != -1) {
            fn_1_435C(lbl_3_bss_20850);
            fn_1_426C(lbl_3_data_B8);
            lbl_3_data_B8 = -1;
        }
    }
}
/* fzgx:end fn_3_4BEC */

/* fzgx:begin fn_3_4C58 */
#include "rel/customize/globals.h"

typedef struct {
    u8 pad_0[0x390];
    u32 unk_390;
    u8 pad_394[0x3a0 - 0x394];
    void *unk_3a0;
    u32 unk_3a4;
    u8 pad_3a8[0x3ba - 0x3a8];
    u16 unk_3ba;
    u8 pad_3bc[0x440 - 0x3bc];
} fn_3_4C58_Entry;

typedef struct {
    u32 unk_0;
    u8 unk_4;
    u8 pad_5[7];
    u32 unk_c;
    u8 pad_10[0x10420 - 0x10];
    u32 unk_420;
    s32 (*unk_424)(void *);
    void (*unk_428)(void *, void *, f32);
    void (*unk_42c)(void *, void *);
    u8 pad_430[0x10440 - 0x10430];
} Dst;

typedef struct { u32 w[41]; } Copy164;
extern Copy164 lbl_3_rodata_F8;
extern void fn_3_5D84(s32);
extern void fn_80008BEC(void *, int, u32);
extern void fn_1_47F74(s32);
extern void *fn_1_7F254(void *, void *);
extern void fn_1_FD844(void *, void *);
extern s32 fn_1_FD324(void *);
extern void fn_1_FD27C(void *, void *);
extern void fn_1_FDC00(void *, void *, f32);
extern s32 lbl_3_bss_2C70C[45];









void fn_3_4C58(void) {
    s32 i;
    s32 j;
    for (i = 0; (s16)i < 4; i++) fn_3_5D84(i);
    fn_80008BEC(lbl_3_bss_2C70C, 0, 0xa4);

    for (j = 0; (s16)j < 4; j++) {
        Copy164 loc = lbl_3_rodata_F8;
        Obj_3_bss_140_Elem0 *m = &lbl_3_bss_140.unk_0[j];
        u32 flags = m->unk_0;
        if ((flags & 0x80000000) != 0 && (flags & 0x40000000) == 0) {
            if (lbl_3_bss_2C70C[m->unk_81A0] == 0) {
                fn_1_47F74(loc.w[m->unk_81A0]);
                lbl_3_bss_2C70C[m->unk_81A0] = 1;
            }
        }
    }

    fn_80008BEC(lbl_3_bss_2C7C0, 0, 0x41100);
    for (i = 0; (s16)i < 4; i++) {
        Obj_3_bss_140_Elem0 *m = &lbl_3_bss_140.unk_0[i];
        Dst *dst = (Dst *)lbl_3_bss_2C7C0 + i;
        fn_3_4C58_Entry *entry = (fn_3_4C58_Entry *)lbl_3_bss_20860 + i;
        u8 *src = &lbl_3_bss_21960[i * 0xa20];
        u8 v5 = m->unk_5;
        dst->unk_c = 0x80000000;
        if (m->unk_7 == 0) continue;
        if ((m->unk_0 & 0x80000000) == 0) continue;
        if ((m->unk_0 & 0x40000000) != 0) {
            m->unk_8 = 3;
            entry->unk_390 = 0x04000000;
            entry->unk_3a0 = src;
        } else {
            m->unk_5 = *((u8 *)m + 0x81a0);
            if (m->unk_5 == 40) m->unk_8 = 3;
            else if (m->unk_5 == 4) m->unk_8 = 2;
            else m->unk_8 = 1;
        }
        if (m->unk_7 != 0 && m->unk_7 <= 4) {
            if (entry->unk_3a4 == 0) entry->unk_3a4 = (u32)fn_1_7F254(m, (void *)2);
            entry->unk_3ba = 1;
            dst->unk_4 = 4;
            dst->unk_0 = (u32)entry;
            dst->unk_428 = fn_1_FDC00;
            dst->unk_42c = fn_1_FD27C;
            dst->unk_424 = fn_1_FD324;
            dst->unk_420 = 0; /* Ordered callback setup. */
            dst->unk_c = 0x20000000;
            fn_1_FD844(m, dst);
            if ((m->unk_0 & 0x40000000) != 0) {
                entry->unk_390 &= ~0x04000000;
                entry->unk_3a0 = 0;
            } else m->unk_5 = v5;
        }
    }
}
/* fzgx:end fn_3_4C58 */

/* fzgx:begin fn_3_5E88 noprologue */
#include "types.h"

typedef struct {
    u8 pad[0x324];
    s32 value;
    u8 tail[0x118];
} CustomizeEntry;

extern CustomizeEntry lbl_3_bss_20860[4];
extern u8 lbl_3_bss_21960[10368];
extern u32 lbl_1_bss_6D82C;

extern void fn_1_80F1C(s32, CustomizeEntry *);
extern void fn_1_14DBCC(void *);
extern void fn_80071718(u32);

void fn_3_5E88(s16 arg0) {
    s32 index;

    index = arg0;
    if (lbl_3_bss_20860[index].value != -1) {
        fn_1_80F1C((s16)lbl_3_bss_20860[index].value, &lbl_3_bss_20860[index]);
        lbl_3_bss_20860[index].value = -1;
    }

    fn_1_14DBCC(lbl_3_bss_21960 + index * 0xa20);

    if (lbl_1_bss_6D82C != 0) {
        fn_80071718(lbl_1_bss_6D82C);
        lbl_1_bss_6D82C = 0;
    }
}
/* fzgx:end fn_3_5E88 */

/* fzgx:begin fn_3_6D2C */
extern s32 fn_1_4C10(void);
extern s16 fn_3_6AC4(void);

extern void fn_1_4A00(s32, u8, u32);

extern void fn_80008BEC(void *, int, u32);
extern void fn_1_FDFF4(void);
extern void fn_1_FC4E0(void *, s32);
extern u32 lbl_3_bss_7EBA4;
extern u32 lbl_3_bss_7EBA8;
extern u8 lbl_3_data_11DC[84];

extern void fn_1_7F3AC(u32);
extern void fn_1_46B4(u32, u32, u8 *, s32);
extern void fn_1_BC29C(u32 *arg0);
extern void fn_1_B9C0C(void);
extern char lbl_3_data_1A1C[17];
extern u8 fn_1_B7C00(void);
extern s32 fn_1_B7CD4(void);
extern s32 fn_1_B7C5C(void);
extern u32 lbl_3_bss_A179C;
extern u32 lbl_3_data_1A14;

void fn_3_6D2C(void) {
    u32 flags;
    s32 ready;

    if (lbl_3_bss_120 == -1) {
        fn_1_4C10();
    }

    flags = lbl_3_bss_F0.unk_24;
    if ((flags & (~((u32)-1 >> 1))) != 0 &&
        (flags & 1) == 0 &&
        (lbl_3_bss_F0.unk_0 & 2) == 0) {
        ready = 1;
    } else if (fn_1_4C10() != 0) {
        ready = 1;
    } else {
        ready = 0;
    }

    if (ready == 0) {
        if (lbl_3_bss_120 != -1) {
            s32 value = lbl_3_bss_120;
            lbl_3_bss_120 = -1;
            lbl_1_bss_96A = value;
        } else if (fn_3_6AC4() == (s16)-1) {
            fn_1_4A00(0, 15, lbl_3_bss_20850);
            lbl_3_bss_243A8 = 0;
            lbl_3_bss_120 = 110;
        }
    }
}
/* fzgx:end fn_3_6D2C */

/* fzgx:begin fn_3_6F90 */
extern u8 lbl_3_bss_7E240[1200];

extern void fn_80008BEC(void *, int, u32);
extern void fn_80008BA8(void *, const void *, u32);
extern s16 fn_1_14F014(void);

void fn_3_6F90(void) {
    s16 values[6];
    s16 i;
    s32 k;

    fn_80008BEC(values, 0, 6);
    for (i = 0; i < fn_1_14F014(); i++) {
        k = lbl_3_bss_6D8C0[i * 8 + 1];
        fn_80008BA8(lbl_3_bss_7E240 + k * 0x190 + values[k] * 0x10, &lbl_3_bss_6D8C0[i * 8], 0x10);
        values[k]++;
    }
}
/* fzgx:end fn_3_6F90 */

/* fzgx:begin fn_3_968C */

extern u32 fn_1_12A2B8(u32);
extern u32 fn_1_12A2D0(s32);
extern u32 fn_1_12A734(u32);
extern u32 fn_1_14DC68(const void *, u32);
extern u32 fn_3_7B94(void);

void fn_3_968C(u32 arg0) {
    u32 v0;
    u32 v1;
    u32 t0, t1;
    v0 = arg0;
    if (lbl_3_data_11D8 != -1) {
    v0 = 1;
    t0 = fn_1_12A2B8(v0);
    v0 = t0;
    v0 = lbl_3_data_11D8;
    t1 = fn_1_12A2D0(v0);
    v0 = t1;
    }
    fn_1_14DC68(&lbl_3_bss_6DE20, 25);
    fn_1_12A2B8(0);
    v1 = lbl_3_data_11D8;
    if ((s32)v1 != -1) {
    fn_1_12A734(v1);
    }
    lbl_3_data_11D8 = -1;
    fn_3_7B94();
}
/* fzgx:end fn_3_968C */

/* fzgx:begin fn_3_9710 */
extern u32 fn_1_12A734(u32);
extern u32 fn_1_426C(u32);
extern u32 fn_1_435C(u32);






extern u32 fn_1_12A2B8(u32);
extern u32 fn_1_12A2D0(s32);
extern void fn_1_151BDC(u32);
extern void fn_1_FE5C4(u8, u32, u32, u8);
extern void fn_3_BC60(void);

void fn_3_9710(u32 arg0, u32 arg1) {
    u32 v0;
    u32 v1;
    u32 t4, t6, t7;
    v1 = arg1;
    if ((lbl_3_bss_F0.unk_0 & 0x40000000) == 0) {
    if (lbl_3_data_11D8 != -1) {
    v0 = 1;
    fn_1_12A2B8(v0);
    v0 = lbl_3_data_11D8;
    fn_1_12A2D0(v0);
    }
    v1 = 25;
    fn_1_14DC68(&lbl_3_bss_6DE20, v1);
    v0 = 0;
    fn_1_12A2B8(v0);
    v0 = lbl_3_data_11D8;
    if ((s32)v0 != -1) {
    t4 = fn_1_12A734(v0);
    v0 = t4;
    }
    lbl_3_data_11D8 = -1;
    fn_3_7B94();
    if (lbl_3_data_B8 != -1) {
    v0 = lbl_3_bss_20850;
    t6 = fn_1_435C(v0);
    v0 = t6;
    v0 = lbl_3_data_B8;
    t7 = fn_1_426C(v0);
    v0 = t7;
    lbl_3_data_B8 = -1;
    }
    v0 = 0;
    fn_1_151BDC(v0);
    }
    fn_3_BC60();
    fn_1_FE5C4(0, 0, 0, 0);
}
/* fzgx:end fn_3_9710 */

/* fzgx:begin fn_3_AC4C */
#include "rel/customize/globals.h"

typedef struct {
    u8 pad[0x324];
    s32 value;
    u8 tail[0x118];
} fn_3_AC4C_CustomizeEntry;







extern void fn_1_80F1C(s32, fn_3_AC4C_CustomizeEntry *);
extern void fn_1_14DBCC(void *);
extern void fn_80071718(u32);

void fn_3_AC4C(void) {
    fn_3_AC4C_CustomizeEntry *entries = (fn_3_AC4C_CustomizeEntry *)lbl_3_bss_20860;
    s16 index = lbl_3_bss_F0.unk_8;

    if ((*((entries) + index)).value != -1) {
        fn_1_80F1C((s16)(*((entries) + index)).value, &entries[index]);
        (*((entries) + index)).value = -1;
    }

    fn_1_14DBCC(lbl_3_bss_21960 + index * 0xa20);

    if (lbl_1_bss_6D82C != 0) {
        fn_80071718(lbl_1_bss_6D82C);
        lbl_1_bss_6D82C = 0;
    }
}
/* fzgx:end fn_3_AC4C */
