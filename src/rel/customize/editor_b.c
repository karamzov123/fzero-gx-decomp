/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
#include "types.h"
#include "version.h"
#include "game/pad.h"
#include "ppc_intrinsics.h"
#include "rel/customize/globals.h"
#include "font.h"


typedef struct {
    GXColor prev;
    GXColor cur;
    u32 unk_8;
    u8 unk_C;
    u8 unk_D;
    s16 unk_E;
    u16 unk_10[4]; /* red, green, blue and alpha of the custom colour */
    s16 unk_18;
    u8 pad_1A[0x2];
    f32 unk_1C;
    s16 unk_20;
    u8 pad_22[0x6];
} Obj_3_bss_A2410;

typedef struct StickInput {
    u8 pad_0[0x8];
    f32 unk_8;
    u8 pad_C[0x14];
} StickInput;

extern StickInput lbl_1_bss_BF0[];
extern GamePad lbl_1_bss_D58;
extern GamePad lbl_1_bss_9F8[4];
extern void fn_1_A2D84(u32);
extern const FontDrawPacket lbl_1_rodata_26F8;
extern u32 lbl_801A66A0;
#if VERSION == VERSION_PAL
extern s32 lbl_801A66B4; /* the language */
#endif
extern f32 lbl_8006D188(s32);
extern void fn_1_49410(void);
extern void fn_1_4954C(f32);
extern void fn_1_496FC(f32, f32);
extern void fn_1_495C8(u8);
extern void fn_1_4955C(f32, f32);
extern void fn_1_495B0(u32);
void fn_3_17100(void);
void fn_3_177AC(GXColor color);

/* editor palette (own data block of the retail TU) */
GXColor lbl_3_data_35C0[16] = {
    {0xED, 0x1C, 0x24, 0xFF}, {0xF7, 0x94, 0x1D, 0xFF}, {0xFF, 0xF2, 0x00, 0xFF}, {0x8D, 0xC6, 0x3F, 0xFF},
    {0x39, 0xB5, 0x4A, 0xFF}, {0x00, 0xAE, 0xEF, 0xFF}, {0x00, 0x54, 0xA6, 0xFF}, {0x66, 0x2D, 0x91, 0xFF},
    {0xEC, 0x00, 0x8C, 0xFF}, {0x9E, 0x0B, 0x0E, 0xFF}, {0x82, 0x7B, 0x00, 0xFF}, {0x00, 0x5E, 0x20, 0xFF},
    {0x00, 0x36, 0x63, 0xFF}, {0xFF, 0xFF, 0xFF, 0xFF}, {0x81, 0x81, 0x81, 0xFF}, {0x00, 0x00, 0x00, 0xFF},
};

Obj_3_bss_A2410 lbl_3_bss_A2410;

#define PALETTE lbl_3_data_35C0
#define EDITOR lbl_3_bss_A2410
#define PAD lbl_1_bss_9F8[EDITOR.unk_D]
#define STICK lbl_1_bss_BF0[EDITOR.unk_D]
#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))

void fn_3_17098(void) {
    lbl_3_bss_A2410.unk_8 = 0x40000000;
    lbl_3_bss_A2410.unk_C = 0;
    lbl_3_bss_A2410.cur = lbl_3_data_35C0[lbl_3_bss_A2410.unk_C];
    lbl_3_bss_A2410.unk_10[0] = 0;
    lbl_3_bss_A2410.unk_10[1] = 0;
    lbl_3_bss_A2410.unk_10[2] = 0;
    lbl_3_bss_A2410.unk_10[3] = 0xFF;
    lbl_3_bss_A2410.unk_20 = 0;
}

void fn_3_170E0(void) {
    fn_3_17100();
}

void fn_3_17100(void) {
    s16 old;
    s16 step;

    if (EDITOR.unk_8 & 0x40000000) {
        if (((PAD.repeat.analog >> 7) & 1)) {
            if (EDITOR.unk_C - 4 < 0) {
                EDITOR.cur.r = EDITOR.unk_10[0];
                EDITOR.cur.g = EDITOR.unk_10[1];
                EDITOR.cur.b = EDITOR.unk_10[2];
                EDITOR.prev = PALETTE[EDITOR.unk_C];
                fn_1_A2D84(0xA9150600);
                EDITOR.unk_E = EDITOR.unk_C;
                EDITOR.unk_C = 2;
                EDITOR.unk_8 = 0x80000000;
                EDITOR.unk_1C = 0.0f;
            } else {
                EDITOR.unk_8 = 0x40000000;
                EDITOR.prev = PALETTE[EDITOR.unk_C];
                fn_1_A2D84(0xA9150600);
                EDITOR.unk_C -= 4;
                EDITOR.unk_1C = 0.0f;
                fn_3_177AC(PALETTE[EDITOR.unk_C]);
            }
        }
        if (((PAD.repeat.analog >> 6) & 1)) {
            if (EDITOR.unk_C + 4 < 16) {
                EDITOR.unk_8 = 0x40000000;
                EDITOR.prev = PALETTE[EDITOR.unk_C];
                fn_1_A2D84(0xA9150600);
                EDITOR.unk_C += 4;
                EDITOR.unk_1C = 0.0f;
            }
            fn_3_177AC(PALETTE[EDITOR.unk_C]);
        }
        if (((PAD.repeat.analog >> 4) & 1)) {
            if (EDITOR.unk_C % 4 != 0) {
                EDITOR.unk_8 = 0x40000000;
                EDITOR.prev = PALETTE[EDITOR.unk_C];
                fn_1_A2D84(0xA9150600);
                EDITOR.unk_1C = 0.0f;
                EDITOR.unk_C--;
            }
            fn_3_177AC(PALETTE[EDITOR.unk_C]);
        }
        if (((PAD.repeat.analog >> 5) & 1)) {
            if (EDITOR.unk_C % 4 != 3) {
                EDITOR.unk_8 = 0x40000000;
                EDITOR.prev = PALETTE[EDITOR.unk_C];
                fn_1_A2D84(0xA9150600);
                EDITOR.unk_1C = 0.0f;
                EDITOR.unk_C++;
            }
            fn_3_177AC(PALETTE[EDITOR.unk_C]);
        }
    } else {
        if (((PAD.repeat.analog >> 7) & 1)) {
            EDITOR.unk_20 = 0;
            if (EDITOR.unk_C - 1 >= 0) {
                EDITOR.unk_8 = 0x80000000;
                fn_1_A2D84(0xA9150600);
                EDITOR.unk_C--;
            }
            fn_3_177AC((GXColor){EDITOR.unk_10[0], EDITOR.unk_10[1], EDITOR.unk_10[2], 255});
        }
        if (((PAD.repeat.analog >> 6) & 1)) {
            EDITOR.unk_20 = 0;
            EDITOR.unk_C++;
            fn_1_A2D84(0xA9150600);
            if (EDITOR.unk_C >= 3) {
                EDITOR.unk_C = EDITOR.unk_E;
                EDITOR.unk_8 = 0x40000000;
                EDITOR.prev.r = EDITOR.unk_10[0];
                EDITOR.prev.g = EDITOR.unk_10[1];
                EDITOR.prev.b = EDITOR.unk_10[2];
                EDITOR.unk_1C = 0.0f;
                fn_3_177AC(PALETTE[EDITOR.unk_C]);
            } else {
                EDITOR.unk_8 = 0x80000000;
                fn_3_177AC((GXColor){EDITOR.unk_10[0], EDITOR.unk_10[1], EDITOR.unk_10[2], 255});
            }
        }
        /* PAD_BIT (game/pad.h) stands in here only: plain shifts leave 2 diff lines in this test */
        if (PAD_BIT(PAD.held.analog, 4) || PAD_BIT(PAD.held.analog, 5)) {
            old = EDITOR.unk_10[EDITOR.unk_C];
            fn_3_177AC((GXColor){EDITOR.unk_10[0], EDITOR.unk_10[1], EDITOR.unk_10[2], 255});
            if (EDITOR.unk_20 > 40) {
                step = STICK.unk_8 < 0.0f ? -8 : 8;
            } else if (EDITOR.unk_20 > 20) {
                step = STICK.unk_8 < 0.0f ? -4 : 4;
            } else {
                step = STICK.unk_8 < 0.0f ? -1 : 1;
            }
            if (EDITOR.unk_20 >= 20) {
                EDITOR.unk_10[EDITOR.unk_C] = CLAMP(EDITOR.unk_10[EDITOR.unk_C] + step, 0, 255);
            } else if (((lbl_1_bss_D58.repeat.analog >> 5) & 1) || ((lbl_1_bss_D58.repeat.analog >> 4) & 1)) {
                EDITOR.unk_10[EDITOR.unk_C] = CLAMP(EDITOR.unk_10[EDITOR.unk_C] + step, 0, 255);
            }
            if (PPC_FABS(STICK.unk_8) >= 0.8f) {
                EDITOR.unk_20++;
            } else {
                EDITOR.unk_20 = 0;
            }
            if (EDITOR.unk_10[EDITOR.unk_C] != 0 && EDITOR.unk_10[EDITOR.unk_C] != 255 && old != EDITOR.unk_10[EDITOR.unk_C]) {
                fn_1_A2D84(0xA9150700);
            }
        }
    }
}

void fn_3_177AC(GXColor color) {
    lbl_3_bss_A2410.cur = color;
    /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
    if (PPC_RLWNM(lbl_3_bss_A2410.unk_8, 3, 31, 31)) {
        GXColor prev = {0, 0, 0, 255};
        prev.r = lbl_3_bss_A2410.unk_10[0];
        prev.g = lbl_3_bss_A2410.unk_10[1];
        prev.b = lbl_3_bss_A2410.unk_10[2];
        lbl_3_bss_A2410.prev = prev;
        lbl_3_bss_A2410.unk_10[0] = color.r;
        lbl_3_bss_A2410.unk_10[1] = color.g;
        lbl_3_bss_A2410.unk_10[2] = color.b;
    }
}

GXColor fn_3_17820(void) {
    return lbl_3_bss_A2410.cur;
}

void fn_3_17830(void) {
    lbl_3_bss_A2410.unk_1C = 0.0f;
    lbl_3_bss_A2410.unk_8 |= 0x20000000u;
}

#if VERSION == VERSION_JPN
/* Sprite images from 0x8602 up are numbered one lower in the Japanese build. */
#define EDITOR_B_IMAGE(id) ((id) - 1)
#else
#define EDITOR_B_IMAGE(id) (id)
#endif

#if VERSION == VERSION_PAL
/* The letters of the green and blue sliders: PAL shows them in the menu's language. */
static inline u8 green_label(void) {
    if (lbl_801A66B4 == 2 || lbl_801A66B4 == 3 || lbl_801A66B4 == 4) {
        return 'V';
    }
    return 'G';
}

static inline u8 blue_label(void) {
    if (lbl_801A66B4 == 3) {
        return 'A';
    }
    return 'B';
}
#endif

void fn_3_17854(s16 time) {
    FontDrawPacket pkt;
    u8 step;
    u8 channel;
    u8 i;
    u8 j;

    if (EDITOR.unk_8 & 0x80000000) {
        EDITOR.unk_18 = CLAMP(EDITOR.unk_18 + 1, 0, 10);
    } else {
        EDITOR.unk_18 = CLAMP(EDITOR.unk_18 - 1, 0, 10);
    }
    EDITOR.unk_1C = CLAMP(EDITOR.unk_1C + 0.1f, 0.0f, 1.0f);

    pkt = lbl_1_rodata_26F8;
    pkt.image = EDITOR_B_IMAGE(0x8609);
    pkt.x = 456.0f;
    pkt.y = 86.0f;
    pkt.z = 75.0f;
    pkt.flags = 5;
    fn_1_4F734(&pkt);

    pkt = lbl_1_rodata_26F8;
    pkt.image = EDITOR_B_IMAGE(0x860B);
    pkt.x = 474.0f;
    pkt.y = 141.0f;
    pkt.z = 60.0f;
    pkt.color.r = 255;
    pkt.color.g = 242;
    pkt.color.b = 0;
    pkt.color.a = 255;
    pkt.alpha = CLAMP(EDITOR.unk_18 / 10.0f, 0.0f, 1.0f);
    pkt.flags = 5;
    fn_1_4F734(&pkt);

    pkt = lbl_1_rodata_26F8;
    pkt.image = EDITOR_B_IMAGE(0x860A);
    pkt.x = 474.0f;
    pkt.y = 294.0f;
    pkt.z = 60.0f;
    pkt.color.r = 255;
    pkt.color.g = 242;
    pkt.color.b = 0;
    pkt.color.a = 255;
    pkt.alpha = CLAMP(1.0f - EDITOR.unk_18 / 10.0f, 0.0f, 1.0f);
    pkt.flags = 5;
    fn_1_4F734(&pkt);

    pkt = lbl_1_rodata_26F8;
    pkt.image = EDITOR_B_IMAGE(0x8634);
    pkt.x = 564.0f;
    pkt.y = 91.0f;
    pkt.z = 40.0f;
    /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
    if (PPC_RLWNM(EDITOR.unk_8, 2, 31, 31) && !PPC_RLWNM(EDITOR.unk_8, 3, 31, 31)) {
        pkt.color.r = EDITOR.prev.r * (1.0f - EDITOR.unk_1C) + EDITOR.unk_1C * PALETTE[EDITOR.unk_C].r;
        pkt.color.g = EDITOR.prev.g * (1.0f - EDITOR.unk_1C) + EDITOR.unk_1C * PALETTE[EDITOR.unk_C].g;
        pkt.color.b = EDITOR.prev.b * (1.0f - EDITOR.unk_1C) + EDITOR.unk_1C * PALETTE[EDITOR.unk_C].b;
    } else if (EDITOR.unk_8 & 0xA0000000) {
        pkt.color.r = EDITOR.prev.r * (1.0f - EDITOR.unk_1C) + EDITOR.unk_10[0] * EDITOR.unk_1C;
        pkt.color.g = EDITOR.prev.g * (1.0f - EDITOR.unk_1C) + EDITOR.unk_10[1] * EDITOR.unk_1C;
        pkt.color.b = EDITOR.prev.b * (1.0f - EDITOR.unk_1C) + EDITOR.unk_10[2] * EDITOR.unk_1C;
        pkt.color.a = 255;
    }
    pkt.flags = 5;
    fn_1_4F734(&pkt);
    pkt.x = 587.0f;
    pkt.flags |= 0x80000;
    fn_1_4F734(&pkt);

    pkt = lbl_1_rodata_26F8;
    pkt.image = EDITOR_B_IMAGE(0x860D);
    pkt.x = 565.0f;
    pkt.y = 152.0f;
    pkt.z = 50.0f;
    pkt.color.r = EDITOR.unk_10[0];
    pkt.color.g = EDITOR.unk_10[1];
    pkt.color.b = EDITOR.unk_10[2];
    pkt.color.a = 255;
    pkt.flags = 5;
    fn_1_4F734(&pkt);
    pkt.x = 585.0f;
    pkt.flags |= 0x80000;
    fn_1_4F734(&pkt);

    pkt = lbl_1_rodata_26F8;
    pkt.image = 0x8600;
    for (i = 0; i < 3; i++) {
        pkt.x = EDITOR.unk_10[i] * 124 / 255 + 479;
        pkt.y = i * 40 + 203;
        pkt.z = 50.0f;
        pkt.flags = 5;
        fn_1_4F734(&pkt);
    }

    if (EDITOR.unk_8 & 0x40000000) {
        pkt = lbl_1_rodata_26F8;
        pkt.image = EDITOR_B_IMAGE(0x8635);
        pkt.x = 474 + (EDITOR.unk_C % 4) * 33 + (EDITOR.unk_C % 4) / 2;
        pkt.y = (EDITOR.unk_C / 4) * 24 + 297;
        pkt.z = 40.0f;
        pkt.alpha = 1.0f - lbl_8006D188(65535.0f * (lbl_801A66A0 % 60) / 120.0f) / 2.0f;
        pkt.flags = 5;
        fn_1_4F734(&pkt);
    }

    if ((EDITOR.unk_8 & 0x80000000) && EDITOR.unk_C < 3) {
        pkt = lbl_1_rodata_26F8;
        pkt.image = EDITOR_B_IMAGE(0x8636);
        pkt.x = 472.0f;
        pkt.y = EDITOR.unk_C * 40 + 186;
        pkt.z = 40.0f;
        pkt.alpha = 1.0f - lbl_8006D188(65535.0f * (lbl_801A66A0 % 60) / 120.0f) / 2.0f;
        pkt.flags = 5;
        fn_1_4F734(&pkt);
        pkt.x = 544.0f;
        pkt.y = EDITOR.unk_C * 40 + 186;
        pkt.flags |= 0x80000;
        fn_1_4F734(&pkt);
    }

    pkt = lbl_1_rodata_26F8;
    pkt.image = EDITOR_B_IMAGE(0x863A);
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            pkt.x = 482 + j * 33 + j / 2;
            pkt.y = i * 24 + 303;
            pkt.z = 40.0f;
            pkt.scale_x = 3.0f;
            pkt.scale_y = 1.5f;
            pkt.flags = 5;
            pkt.color = PALETTE[i * 4 + j];
            fn_1_4F734(&pkt);
        }
    }

    fn_1_49410();
    fn_1_4954C(30.0f);
    fn_1_496FC(484.0f, 174.0f);
    fn_1_495C8(0);
    fn_1_4955C(0.5f, 0.5f);
    fn_1_495B0(0x80000000);
    fn_1_4AE0C("R%3u", EDITOR.unk_10[0]);
    fn_1_49410();
    fn_1_4954C(30.0f);
    fn_1_496FC(484.0f, 215.0f);
    fn_1_4955C(0.5f, 0.5f);
    fn_1_495C8(0);
    fn_1_495B0(0x80000000);
#if VERSION == VERSION_PAL
    fn_1_4AE0C("%c%3u", green_label(), EDITOR.unk_10[1]);
#else
    fn_1_4AE0C("G%3u", EDITOR.unk_10[1]);
#endif
    fn_1_49410();
    fn_1_4954C(30.0f);
    fn_1_496FC(484.0f, 255.0f);
    fn_1_495B0(0x80000000);
    fn_1_495C8(0);
    fn_1_4955C(0.5f, 0.5f);
#if VERSION == VERSION_PAL
    fn_1_4AE0C("%c%3u", blue_label(), EDITOR.unk_10[2]);
#else
    fn_1_4AE0C("B%3u", EDITOR.unk_10[2]);
#endif

    pkt.image = EDITOR_B_IMAGE(0x863A);
    pkt.z = 30.0f;
    pkt.scale_x = 0.5f;
    pkt.scale_y = 1.5f;
    pkt.flags = 5;
    for (channel = 0; channel < 3; channel++) {
        pkt.y = channel * 40 + 191;
        for (step = 0; step < 31; step++) {
            pkt.x = step * 4 + 482;
            switch (channel) {
            case 0:
                pkt.color.r = step << 3;
                pkt.color.g = EDITOR.unk_10[1];
                pkt.color.b = EDITOR.unk_10[2];
                break;
            case 1:
                pkt.color.r = EDITOR.unk_10[0];
                pkt.color.g = step << 3;
                pkt.color.b = EDITOR.unk_10[2];
                break;
            case 2:
                pkt.color.r = EDITOR.unk_10[0];
                pkt.color.g = EDITOR.unk_10[1];
                pkt.color.b = step << 3;
                break;
            }
            fn_1_4F734(&pkt);
        }
    }

    pkt = lbl_1_rodata_26F8;
    pkt.image = 0x8601;
    pkt.x = 594.0f;
    pkt.y = 92.0f;
    pkt.z = 30.0f;
    pkt.flags = 5;
    fn_1_4F734(&pkt);
}
