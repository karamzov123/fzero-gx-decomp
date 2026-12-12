#include "types.h"
#include "version.h"
#include "dolphin/gx.h"
#include "rel/sel/globals.h"
#include "rel/sel/name_entry.h"
#include "font.h"

extern void fn_1_48140(int value);
extern u8 fn_1_B7C00(void);
extern void fn_1_14BD94(void *);
#include "game/pad.h"
extern GamePad lbl_1_bss_9F8[4];
extern u8 lbl_1_bss_8B3A0[0x9f];
extern void fn_1_A2D84(void *);
extern void fn_1_14BCBC(void *, u8);
extern u8 lbl_1_bss_8E51D;
extern u8 lbl_1_data_2B0D4[];
extern u8 lbl_1_data_2B144[];
extern s16 fn_1_12EF24(s16, s16);
extern s32 fn_1_F89E4(u8);
extern void fn_1_14A1AC(u8);
extern void fn_1_14BC40(void);
extern void fn_1_1554D0(void);
extern void fn_1_1555B0(u8);
extern void fn_1_47F74(s32);
extern void fn_1_15555C(void);
extern void fn_1_14BD74(void);
extern s32 lbl_801A66B4;
extern void fn_1_49410(void);
extern void fn_1_4955C(f32, f32);
extern void fn_1_4954C(f32);
extern void fn_1_495C8(u8);
extern void fn_1_495B0(u32);
extern void fn_1_49590(f32);
extern void fn_1_4966C(f32, f32);
extern void fn_1_496FC(f32, f32);
extern void fn_1_4A0D8(const char *);
extern void fn_1_4AE0C(const char *, ...);
extern void fn_1_4AEB4(f32);
extern u32 fn_1_4AEC0(u32);
extern void fn_1_4D494(void);
extern void fn_1_4FD64(void);
extern void fn_1_50164(void *, f32, f32, f32, f32);
extern void fn_1_12EF80(u8, s16 *, s16 *);
extern void fn_1_FA1D8(s16, s16, void *);
extern int fn_1_B7E98(int);
extern void fn_1_F7954(void);
extern void fn_80008BA8(void *, const void *, u32);
extern void OSPanic(const char *, int, const char *, ...);
extern void fn_1_B7CE4(int, void *);
extern void fn_1_AA6D8(int, int, void *);
extern void fn_8003462C(u32, u32, u32);
extern void fn_800371F8(s32, void *);
extern void fn_8007245C(u32);
extern void fn_80072864(u32);
extern void fn_800728A8(s32, s32, s32, s32);
extern void fn_80072AB0(s32, s32, s32);
extern void fn_80072C24(s32, s32, s32, s32, s32);
extern void fn_80072CC4(s32, s32, s32, s32, s32);
extern void fn_80072D64(s32, s32, s32, s32, u8, s32);
extern void fn_80072E20(s32, s32, s32, s32, u8, s32);
extern void fn_800734A8(u32, s32, s32, s32);
extern void fn_80073678(u32);
extern void fn_80073C6C(s32);
extern void fn_80074660(u32);
extern void fn_80074788(u32);
extern void fn_800747D0(u32, u32, s32, s32, u32, s32, s32);
extern void fn_80074918(u8, s32, u8);

extern u8 lbl_1_bss_7F0C0[];
extern u32 lbl_1_bss_718C0;
extern u8 lbl_1_bss_718E0;
extern FontDrawPacket lbl_1_rodata_26F8;

typedef struct { u8 r, g, b, a; } Color;
extern Color fn_800081C8(Color, Color, f32);
extern void fn_1_49514(Color);
extern u32 fn_1_4D4C8(Color, f32, f32);
extern void fn_1_49528(Color);

#if VERSION == VERSION_JPN
static
#endif
void fn_10_261E4(s32 arg0, u8 arg1);
void fn_10_26424(void);
u8 fn_10_26434(void);
void fn_10_26554(void);

typedef struct {
    u8 pad[0x8c];
    s16 value;
} NameEntryState;

typedef struct {
    s16 v[14];
} SndTable;

static const char *sEraseQuestion[6] __attribute__((aligned(4))) = {
#if VERSION == VERSION_JPN
    "", "", "", "", "",
#else
    "OK to erase this course record?",
#if VERSION == VERSION_PAL
    "Streckenrekord l\xf6schen?",
    "Voulez-vous effacer le\ntemps de cette course?",
    "\xbfQuieres borrar el\nr\xe9" "cord de este circuito?",
    "Cancellare il record\ndella pista?",
#else
    "GER OK to erase this course record?",
    "FRE OK to erase this course record?",
    "SPA OK to erase this course record?",
    "ITA OK to erase this course record?",
#endif
#endif
    "\x82\xb1\x82\xcc\x83R\x81[\x83X\x82\xcc\x83\x8c\x83R\x81[\x83h\x82\xf0\n"
    "\x83N\x83\x8a\x83\x41\x82\xb5\x82\xc4\x82\xe0\x82\xe6\x82\xeb\x82\xb5\x82\xa2\x82\xc5\x82\xb7\x82\xa9?",
};

static const char *sEraseYes[6] = {
#if VERSION == VERSION_JPN
    "", "", "", "", "",
#else
    "YES",
#if VERSION == VERSION_PAL
    "JA",
    "OUI",
    "S\xcd",
    "S\xcd",
#else
    "GER YES",
    "FRE YES",
    "SPA YES",
    "ITA YES",
#endif
#endif
    "\x82\xcd\x82\xa2",
};

static const char *sEraseNo[6] = {
#if VERSION == VERSION_JPN
    "", "", "", "", "",
#else
    "NO",
#if VERSION == VERSION_PAL
    "NEIN",
    "NON",
    "NO",
    "NO",
#else
    "GER NO",
    "FRE NO",
    "SPA NO",
    "ITA NO",
#endif
#endif
    "\x82\xa2\x82\xa2\x82\xa6",
};

u8 lbl_10_bss_55CE0 __attribute__((aligned(32)));
u8 lbl_10_bss_55CE1;
u8 lbl_10_bss_55CE2 __attribute__((aligned(2)));

void fn_10_25E1C(void) {
    NameEntryState *state = (NameEntryState *)&lbl_1_bss_8B3A0;
    s32 i;
    s16 result;

    for (i = 0; i < 6; i++) {
        result = fn_1_12EF24(state->value, i);
        if (state->value == 5) {
            if (i == 5) {
                if (fn_1_F89E4(0) == 0) {
                    goto set_neg; // shared tail: retail merges both -1 arms
                }
            }
            if (i != 5) {
                if (fn_1_F89E4(i + 1) == 0) {
                    goto set_neg; // shared tail: retail merges both -1 arms
                }
            }
            goto after_neg; // skip the merged -1 arm
        set_neg:
            result = -1;
        after_neg:;
        }
        if (result != -1) {
            break;
        }
    }

    if (result != -1) {
        lbl_10_bss_55CE0 = result;
    } else {
        lbl_10_bss_55CE0 = fn_1_12EF24(state->value, 0);
    }

    fn_1_14A1AC(lbl_1_bss_8E51D);
    fn_1_14BC40();
    fn_1_1554D0();
    fn_1_1555B0(lbl_10_bss_55CE0);
    fn_1_47F74(0x91);
    fn_1_47F74(0x97);
    fn_1_47F74(0x99);

    for (i = 0; i < 6; i++) {
        result = fn_1_12EF24(state->value, i);
        if (result != -1) {
            u8 key = lbl_1_data_2B0D4[result];
            SndTable table = {{0xB5, 0xB6, 0xAD, 0xB3, 0xB8, 0xB2, 0xB1, 0xAE, 0xB4, 0xB9, 0xB0, 0xAF, 0xB7, -1}};
            s16 index = lbl_1_data_2B144[key] - 1;

            if ((((u32)index > 13) ? 0 : (index >= 0)) && table.v[index] != -1) {
                fn_1_47F74(table.v[index]);
            }
        }
    }
    lbl_10_bss_55CE1 = 0;
}

u8 fn_10_26000(void) {
    u8 result;
    u16 flags;

    if (fn_1_B7C00()) {
        return 0;
    }

    if (lbl_10_bss_55CE1 != 0) {
        result = fn_10_26434();
        if (result == 1) {
            fn_10_26554();
            fn_1_14BD94(&lbl_10_bss_55CE0);
        }
        if (result != 0) {
            lbl_10_bss_55CE1 = 0;
        }
        return result;
    }

    flags = lbl_1_bss_9F8[0].pressed.buttons;
    if (((flags >> 11) & 1) != 0) {
        // fzgx-allow: A1 target hardware address
        fn_1_A2D84((void *)0xA9011100); // fzgx-allow: A2 target hardware address
        fn_10_26424();
        lbl_10_bss_55CE1 = 1;
    }
    fn_1_14BCBC(&lbl_10_bss_55CE0, lbl_1_bss_8B3A0[0x9e]);
    return 0;
}

void fn_10_260D4(void) {
    NameEntryState *state = (NameEntryState *)&lbl_1_bss_8B3A0;
    s32 i;

    for (i = 5; i >= 0; i--) {
        s16 result = fn_1_12EF24(state->value, i);
        if (result != -1) {
            u8 key = lbl_1_data_2B0D4[result];
            SndTable table = {{0xB5, 0xB6, 0xAD, 0xB3, 0xB8, 0xB2, 0xB1, 0xAE, 0xB4, 0xB9, 0xB0, 0xAF, 0xB7, -1}};
            s16 index = lbl_1_data_2B144[key] - 1;

            if ((((u32)index > 13) ? 0 : (index >= 0)) && table.v[index] != -1) {
                fn_1_48140(table.v[index]);
            }
        }
    }
    fn_1_48140(0x99);
    fn_1_48140(0x97);
    fn_1_48140(0x91);
    fn_1_15555C();
    fn_1_14BD74();
}

/* The erase-confirmation dialog as a function of its own. Nothing in the retail module calls it (the link
 * strips it, strip_allow.txt) and fn_10_266AC draws the same dialog in line, but its literals are the ones at
 * .rodata 0x1DA8..0x1DE8 in this order, ahead of fn_10_261E4's, ending with the signed int-to-float constant
 * that only the int `y` conversion needs (fn_10_266AC passes the constant 220.0f instead). */
static void record_draw_dialog_box(const char *str, s32 y) {
    FontDrawPacket packet;

    packet = lbl_1_rodata_26F8;
    packet.image = 2;
    packet.x = 320.0f;
    packet.y = 240.0f;
    packet.z = 0.1f;
    packet.flags = 10;
    fn_1_50164(&packet, 400.0f, 200.0f, 13.0f, 26.0f);
    fn_1_4AEC0(1);
    fn_1_4AEB4(1.5f);
    fn_1_49410();
    fn_1_4955C(0.75f, 0.75f);
    fn_1_4954C(0.09f);
#if VERSION != VERSION_JPN
    fn_1_495B0(0x80000000);
    fn_1_49590(0.5f);
#endif
    fn_1_495C8(9);
    fn_1_496FC(320.0f, y);
    fn_1_4966C(-1.0f, 8.0f);
    fn_1_4A0D8(str);
    fn_1_4AEC0(0);
    fn_1_4AEB4(0.0f);
}

/* GFZJ01 draws the dialog without the centring calls, which makes this helper small enough for the
 * compiler to inline into fn_10_266AC; its out-of-line copy is then stripped by the link (strip_allow.txt). */
#if VERSION == VERSION_JPN
static
#endif
void fn_10_261E4(s32 arg0, u8 arg1) {
    Color col = fn_800081C8((Color){0xA0, 0x50, 0x50, 0x00}, (Color){0xA0, 0xA0, 0xA0, 0x00}, 1.0f);

    fn_1_49410();
    fn_1_4955C(0.75f, 0.75f);
    fn_1_4954C(0.09f);
    fn_1_495C8(9);
#if VERSION != VERSION_JPN
    fn_1_495B0(0x80000000);
    fn_1_49590(0.5f);
#endif
    fn_1_496FC(288.0f, arg0);
    fn_1_495C8(10);
    if (!arg1) {
        fn_1_4D494();
        fn_1_49514((Color){0xFF, 0xFF, 0xFF, 0x00});
        fn_1_4AE0C("%s", sEraseYes[lbl_801A66B4]);
        fn_1_4D4C8(col, 0.09f, 10.0f);
    } else {
        fn_1_49514((Color){0x70, 0x70, 0x70, 0x00});
        fn_1_49528((Color){0x00, 0x00, 0x00, 0x00});
        fn_1_4AE0C("%s", sEraseYes[lbl_801A66B4]);
    }
    fn_1_496FC(352.0f, arg0);
    fn_1_495C8(8);
    if (!arg1) {
        fn_1_49514((Color){0x70, 0x70, 0x70, 0x00});
        fn_1_49528((Color){0x00, 0x00, 0x00, 0x00});
        fn_1_4AE0C("%s", sEraseNo[lbl_801A66B4]);
    } else {
        fn_1_4D494();
        fn_1_49514((Color){0xFF, 0xFF, 0xFF, 0x00});
        fn_1_4AE0C("%s", sEraseNo[lbl_801A66B4]);
        fn_1_4D4C8(col, 0.09f, 10.0f);
    }
}

void fn_10_26424(void) {
    lbl_10_bss_55CE2 = 1;
}

u8 fn_10_26434(void) {
    if ((lbl_1_bss_9F8[0].repeat.buttons & 1) ||
        (lbl_1_bss_9F8[0].repeat.analog & 1)) {
        if (lbl_10_bss_55CE2 == 1) {
            lbl_10_bss_55CE2 = 0;
            fn_1_A2D84((void *)0xA9011300); // fzgx-allow: A2 sound ID
        }
    }

    if ((((lbl_1_bss_9F8[0].repeat.buttons >> 1) & 1)) ||
        (((lbl_1_bss_9F8[0].repeat.analog >> 1) & 1))) {
        if (lbl_10_bss_55CE2 == 0) {
            lbl_10_bss_55CE2 = 1;
            fn_1_A2D84((void *)0xA9011300); // fzgx-allow: A2 sound ID
        }
    }

    if (((lbl_1_bss_9F8[0].pressed.buttons >> 8) & 1)) {
        fn_1_A2D84((void *)0xA9011100); // fzgx-allow: A2 sound ID
        if (lbl_10_bss_55CE2 == 0) {
            return 1;
        }
        if (lbl_10_bss_55CE2 == 1) {
            return 2;
        }
    }

    if (((lbl_1_bss_9F8[0].pressed.buttons >> 9) & 1)) {
        fn_1_A2D84((void *)0xA9011000); // fzgx-allow: A2 sound ID
        return 2;
    }

    return 0;
}

void fn_10_26554(void) {
    s16 b;
    u8 work[0x100];
    s16 a;
    u8 *p;

    fn_1_12EF80(lbl_10_bss_55CE0, &b, &a);
    fn_1_FA1D8(b, a, lbl_1_bss_7F0C0 + (b * 6 + a) * 0x180 + 0xf8);
    if (fn_1_B7E98(0) != 0) {
        fn_1_F7954();
        p = (u8 *)lbl_1_bss_718C0 + 4;
        fn_80008BA8(p, lbl_1_bss_8B3A0 + 0x9f, 4);
        fn_80008BA8(p + 4, lbl_1_bss_8B3A0 + 0x8c, 6);
        fn_80008BA8(p + 0xa, lbl_1_bss_8B3A0 + 0xc, 0x80);
        if ((u32)((p + 0x8a) - (lbl_1_bss_718C0 + 4)) != 0x8a) {
            OSPanic("record.c", VERSION_SELECT(0x184, 0x184, 0x180), "OKASII by tokieda\n");
        }
        fn_1_B7CE4(1, work);
        {
            u8 data[0x24];
            memset(data, 0, 0x24);
            data[0] = 1;
            *(u32 *)(data + 4) = 4;
            *(void **)(data + 0xc) = &lbl_1_bss_718E0;
            *(void **)(data + 8) = work;
            fn_1_AA6D8(0, 0, data);
        }
    }
}

void fn_10_266AC(void) {
    FontDrawPacket packet;
    Color color;
    const char *str;

    if (fn_1_B7C00() != 0 || lbl_10_bss_55CE1 != 0) {
        fn_1_4FD64();
        fn_80074918(0, 7, 0);
        fn_80074788(1);
        fn_80074660(0);
        fn_80073678(1);
        fn_80073C6C(0);
        fn_800747D0(4, 0, 0, 0, 0, 2, 2);
        fn_80072AB0(0, 0, 0);
        fn_800734A8(0, 255, 255, 4);
        fn_80072C24(0, 15, 15, 15, 2);
        fn_80072D64(0, 0, 0, 0, 1, 0);
        fn_80072CC4(0, 7, 7, 7, 1);
        fn_80072E20(0, 0, 0, 0, 1, 0);
        fn_800728A8(1, 4, 5, 0);
        fn_80072864(2);
        fn_8007245C(512);
        color = (Color){0x00, 0x00, 0x00, 0xA0};
        fn_800371F8(1, &color);
        fn_8003462C(128, 7, 4);
        GXWGFifo.f32 = 0.0f;
        GXWGFifo.f32 = 0.0f;
        GXWGFifo.f32 = -1.0f;
        GXWGFifo.f32 = 640.0f;
        GXWGFifo.f32 = 0.0f;
        GXWGFifo.f32 = -1.0f;
        GXWGFifo.f32 = 640.0f;
        GXWGFifo.f32 = 480.0f;
        GXWGFifo.f32 = -1.0f;
        GXWGFifo.f32 = 0.0f;
        GXWGFifo.f32 = 480.0f;
        GXWGFifo.f32 = -1.0f;
    }
    if (lbl_10_bss_55CE1 != 0) {
        packet = lbl_1_rodata_26F8;
        packet.image = 2;
        packet.x = 320.0f;
        packet.y = 240.0f;
        packet.z = 0.1f;
        packet.flags = 10;
        fn_1_50164(&packet, 400.0f, 200.0f, 13.0f, 26.0f);
        str = sEraseQuestion[lbl_801A66B4];
        fn_1_4AEC0(1);
        fn_1_4AEB4(1.5f);
        fn_1_49410();
        fn_1_4955C(0.75f, 0.75f);
        fn_1_4954C(0.09f);
#if VERSION != VERSION_JPN
        fn_1_495B0(0x80000000);
        fn_1_49590(0.5f);
#endif
        fn_1_495C8(9);
        fn_1_496FC(320.0f, 220.0f);
        fn_1_4966C(-1.0f, 8.0f);
        fn_1_4A0D8(str);
        fn_1_4AEC0(0);
        fn_1_4AEB4(0.0f);
        fn_10_261E4(0x118, lbl_10_bss_55CE2);
    }
}
