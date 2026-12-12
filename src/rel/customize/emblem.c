#include "types.h"
#include "version.h"
#include "game/pad.h"
#include "ppc_intrinsics.h"
#include "font.h"
#include "rel/customize/emblem_color.h"

/* the edit state of the emblem editor (lbl_3_bss_A17A0) */
typedef struct EmblemEditor {
    u32 flags;
    u32 unk_4;
    EmbColor color;
    s16 unk_C;
    s16 unk_E;
    s16 unk_10;
    s16 unk_12;
    s16 unk_14;
    s16 unk_16;
    s16 unk_18;
    s16 unk_1A;
    u8 unk_1C;
    u8 pad_1D[3];
    u32 unk_20;
    u8 pad_24[4];
    u8 unk_28;
    u8 pad_29[3];
} EmblemEditor;

/* one saved canvas of the undo ring (lbl_3_bss_A17D4) */
typedef struct EmblemEntry {
    u32 flags;
    u8 unk_4;
    u8 pad_5;
    u8 unk_6;
    u8 unk_7;
    union {
        EmbColor color;
        u32 rgba;
    };
    u32 unk_C;
    u32 unk_10;
    u32 unk_14;
} EmblemEntry;

/* controller records of 0x14 bytes */

extern u32 lbl_801A6410;
extern s32 lbl_801A66B4;
extern u16 lbl_1_bss_96A;
extern GamePad lbl_1_bss_9F8[4];
extern FontDrawPacket lbl_1_rodata_26F8;
extern u32 *lbl_1_bss_6EAD0[];

extern u32 fn_1_45D0(u32, u32, const char *, s32);
extern void fn_1_46B4(u32, u32, const char *, int);
extern u32 fn_1_3F8C(const char *, void (*)(void), u32, s32);
extern u32 fn_1_435C(u32);
extern void fn_1_426C(u32);
extern void fn_1_4A00(s32, u8, u32);
extern void fn_1_47F74(s32);
extern void fn_1_48140(int);
extern void fn_1_A176C(u32, u32);
extern void fn_1_A2D84(u32);
extern void fn_1_4CC0(void);
extern int fn_1_B7E98(int);
extern u8 fn_1_B8338(int);
extern s32 fn_1_B8EDC(u32);
extern void fn_1_1317C4(void);
extern s32 fn_1_1318B8(void);
extern s32 fn_1_1318D4(void);
extern void fn_1_133DBC(void *);
extern void fn_1_134AD4(void);
extern u32 fn_1_13ABA8(u32);
extern s32 fn_1_45730(void *, void *);
extern u32 fn_1_45B2C(void *);
extern void fn_1_458A0(void *, void *, u32, u32);
extern void fn_1_45850(void *);
extern s32 fn_1_F7BE4(u32);
extern u32 fn_1_50A90(void *, u32, u32, u32, u32);
extern void fn_1_496FC(f32, f32);
extern void fn_1_49410(void);
extern void fn_1_495C8(u8);
extern void fn_1_4955C(f32, f32);
extern void fn_1_49738(void (*)(void));
extern void fn_1_49748(f32);
extern void fn_1_4954C(f32);
extern void fn_1_495B0(u32);
extern void fn_1_49590(f32);
extern void fn_1_494DC(s16);
extern void fn_1_5233C(void);
extern void fn_8006CE1C(f32);
extern void fn_80008BEC(void *, int, u32);
extern void fn_80008BA8(void *, void *, u32);

extern void fn_3_1857C(void);
extern void fn_3_18614(void);
extern u32 fn_3_18960(s16);
extern void fn_3_19C50(void);
extern u8 fn_3_19C94(void);
extern u32 fn_3_19CE0(void);
extern void fn_3_19D50(void);
extern void fn_3_1552C(void);
extern void fn_3_1563C(void);
extern void fn_3_156D0(void);
extern u32 fn_3_15F44(s16);
extern void fn_3_17098(void);
extern void fn_3_170E0(void);
extern void fn_3_177AC(EmbColor);
extern u32 fn_3_17820(void);
extern void fn_3_17830(void);
extern u32 fn_3_17854(s16);
extern u32 fn_3_BF1C(void);
extern void fn_3_14778(u16, u16, u8, u32);

void fn_3_13508(void);
void fn_3_137AC(void);
void fn_3_139F0(void);
u32 fn_3_13D98(const char *path, u32 *out);
u32 fn_3_13EA4(const char *path, u32 *out);
void fn_3_14080(void);
void fn_3_142C4(void);
u8 fn_3_14600(void);

/* help text: [row][language] */
/* string table: [row][language] */
static const char *lbl_3_data_345C[10][6] = {
#if VERSION == VERSION_PAL
    {"Move Cursor", "Cursor bewegen", "D\xE9placer le\ncurseur", "Mover el cursor", "Muovi cursore", "\x83J\x81[\x83\\\x83\x8B\x82\xCC\x88\xDA\x93\xAE"},
#else
    {"Move Cursor", "", "", "", "", "\x83J\x81[\x83\\\x83\x8B\x82\xCC\x88\xDA\x93\xAE"},
#endif
#if VERSION == VERSION_PAL
    {"Help", "Hilfe", "Aide", "Ayuda", "Aiuto", "\x90\xE0\x96\xBE\x95\xB6\x82\xCC\x95\\\x8E\xA6"},
#else
    {"Help", "", "", "", "", "\x90\xE0\x96\xBE\x95\xB6\x82\xCC\x95\\\x8E\xA6"},
#endif
#if VERSION == VERSION_PAL
    {"Move Cursor", "Cursor bewegen", "D\xE9placer le\ncurseur", "Mover el cursor", "Muovi cursore", "\x83J\x81[\x83\\\x83\x8B\x82\xCC\x88\xDA\x93\xAE"},
#else
    {"Move Cursor", "", "", "", "", "\x83J\x81[\x83\\\x83\x8B\x82\xCC\x88\xDA\x93\xAE"},
#endif
#if VERSION == VERSION_PAL
    {"Change Pen Size", "Stiftgr\xF6\xDF" "e \xE4ndern", "Changer la taille\ndu crayon", "Cambiar grosor", "Modifica dimensioni\npenna", "\x83y\x83\x93\x83T\x83" "C\x83Y\x82\xCC\x95\xCF\x8DX"},
#else
    {"Change Pen Size", "", "", "", "", "\x83y\x83\x93\x83T\x83" "C\x83Y\x82\xCC\x95\xCF\x8DX"},
#endif
#if VERSION == VERSION_PAL
    {"Display Grid", "Gitter anzeigen", "Afficher la grille", "Mostrar rejilla", "Mostra griglia", "\x83O\x83\x8A\x83" "b\x83h\x82\xCC\x95\\\x8E\xA6"},
#else
    {"Display Grid", "", "", "", "", "\x83O\x83\x8A\x83" "b\x83h\x82\xCC\x95\\\x8E\xA6"},
#endif
#if VERSION == VERSION_PAL
    {"Syringe", "D\xFCse", "Pipette", "Cuentagotas", "Spruzza", "\x83X\x83|\x83" "C\x83g"},
#else
    {"Syringe", "", "", "", "", "\x83X\x83|\x83" "C\x83g"},
#endif
#if VERSION == VERSION_PAL
    {"Select", "W\xE4hlen", "S\xE9lectionner", "Seleccionar", "Seleziona", "\x8C\x88\x92\xE8"},
#elif VERSION == VERSION_JPN
    {"Choose", "", "", "", "", "\x8C\x88\x92\xE8"},
#else
    {"Select", "", "", "", "", "\x8C\x88\x92\xE8"},
#endif
#if VERSION == VERSION_PAL
    {"Back", "Zur\xFC" "ck", "Retour", "Volver", "Indietro", "\x82\xE0\x82\xC7\x82\xE9"},
#else
    {"Back", "", "", "", "", "\x82\xE0\x82\xC7\x82\xE9"},
#endif
#if VERSION == VERSION_PAL
    {"Change Color", "Farbe \xE4ndern", "Changer la couleur", "Cambiar color", "Cambia colore", "\x90" "F\x82\xCC\x95\xCF\x8DX"},
#else
    {"Change Color", "", "", "", "", "\x90" "F\x82\xCC\x95\xCF\x8DX"},
#endif
#if VERSION == VERSION_PAL
    {"CONTROLS", "BELEGUNG", "COMMANDES", "CONTROLES", "COMANDI", "[EMBLEM EDITOR] MANUAL"},
#elif VERSION == VERSION_JPN
    {"[EMBLEM EDITOR] MANUAL", "", "", "", "", "[EMBLEM EDITOR] MANUAL"},
#else
    {"[EMBLEM EDITOR] HELP", "", "", "", "", "[EMBLEM EDITOR] MANUAL"},
#endif
};

u32 lbl_3_bss_A1768 = 0;
u32 *lbl_3_bss_A176C = 0;
u32 *lbl_3_bss_A1770 = 0;
u32 *lbl_3_bss_A1774 = 0;
u8 lbl_3_bss_A1778;
u32 lbl_3_bss_A177C;
u32 lbl_3_bss_A1780;
u32 *lbl_3_bss_A1784;
u32 lbl_3_bss_A1788;
u32 lbl_3_bss_A178C[3];
s32 lbl_3_bss_A1798;
u32 lbl_3_bss_A179C;
EmblemEditor lbl_3_bss_A17A0;
s16 lbl_3_bss_A17CC;
u8 lbl_3_bss_A17D0[2];
s16 lbl_3_bss_A17D2;
EmblemEntry lbl_3_bss_A17D4[128];

u8 fn_3_1307C(void) {
    return lbl_3_bss_A1778;
}

void fn_3_1308C(u32 *arg0, u32 arg1, u32 arg2) {
    lbl_3_bss_A177C = arg1;
    lbl_3_bss_A1780 = arg2;
    lbl_3_bss_A176C = arg0;
    lbl_3_bss_A1784 = arg0;
}

void fn_3_130A8(void) {
    lbl_3_bss_A177C = 0;
    lbl_3_bss_A1780 = 0;
    lbl_3_bss_A1768 = 0;
    lbl_3_bss_A1784 = 0;
}

void fn_3_130C8(void) {
    s32 n;
    u8 i;

    fn_8006CE1C(0.0f);
    fn_1_435C(lbl_3_bss_A177C);
    lbl_3_bss_A1788 = fn_1_3F8C("emblem_maker_calc", fn_3_13508, 0, 5);
    fn_1_435C(lbl_3_bss_A1780);
    lbl_3_bss_A178C[1] = fn_1_3F8C("emblem_maker_disp", fn_3_137AC, 0, 5);
    lbl_3_bss_A1778 = 0;
    lbl_3_bss_A1798 = 0;
    lbl_3_bss_A179C = 0;
    fn_3_14778(0x40, 0x40, 0x10, 5);
    fn_3_1857C();
    fn_3_1552C();
    fn_3_17098();
    fn_3_14080();
    lbl_3_bss_A1784 = &lbl_3_bss_A17A0.unk_20;
    fn_1_47F74(0x86);
    fn_1_A176C(*lbl_1_bss_6EAD0[0], 8);
    lbl_3_bss_A17A0.unk_20 = fn_1_45D0(lbl_801A6410, 0x2000, "emblem.c", VERSION_SELECT(0x94, 0x94, 0x96));
    fn_80008BEC((void *)lbl_3_bss_A17A0.unk_20, 0, 0x2000);
    lbl_3_bss_A17A0.unk_C = 0;
    lbl_3_bss_A17A0.unk_E = 0;
    lbl_3_bss_A17A0.unk_10 = 0x20;
    lbl_3_bss_A17A0.unk_12 = 0x20;
    lbl_3_bss_A17A0.unk_4 = 0;
    lbl_3_bss_A17A0.flags = 0;
    lbl_3_bss_A17A0.unk_18 = 0;
    lbl_3_bss_A17A0.unk_16 = 0;
    lbl_3_bss_A17A0.unk_1A = 0;
    lbl_3_bss_A17A0.unk_14 = 0;
    lbl_3_bss_A17A0.unk_28 = 0;
    lbl_3_bss_A17CC = 0;
    lbl_3_bss_A176C = (u32 *)fn_1_45D0(lbl_801A6410, 0x3b8, "emblem.c", VERSION_SELECT(0xa6, 0xa6, 0xa8));
    n = (s16)fn_3_13D98("./emblem/sample.bin", lbl_3_bss_A176C);
    lbl_3_bss_A17CC = n + fn_3_13EA4("./emblem/chara.bin", lbl_3_bss_A176C + n);
    for (i = lbl_3_bss_A17CC; i < 0xee; i++) {
        lbl_3_bss_A176C[i] = 0;
    }
    lbl_3_bss_A17D0[0] = fn_1_B7E98(0) ? fn_1_B8338(0) : 0;
    if (fn_1_B7E98(1)) {
        lbl_3_bss_A17D0[1] = fn_1_B8338(1);
    } else {
        lbl_3_bss_A17D0[1] = 0;
    }
    fn_1_1317C4();
}

void fn_3_1338C(void) {
    u8 i;
    u32 v;

    fn_1_435C(lbl_3_bss_A177C);
    fn_1_426C(lbl_3_bss_A1788);
    fn_1_435C(lbl_3_bss_A1780);
    fn_1_426C(lbl_3_bss_A178C[1]);
    fn_3_1563C();
    fn_3_19C50();
    fn_3_142C4();
    fn_1_46B4(lbl_801A6410, lbl_3_bss_A17A0.unk_20, "emblem.c", VERSION_SELECT(0xd1, 0xd1, 0xd3));
    for (i = 0; i < lbl_3_bss_A17CC; i++) {
        v = lbl_3_bss_A176C[i];
        if (v != 0) {
            fn_1_46B4(lbl_801A6410, v, "emblem.c", VERSION_SELECT(0xd6, 0xd6, 0xd8));
        }
    }
    fn_1_46B4(lbl_801A6410, (u32)lbl_3_bss_A176C, "emblem.c", VERSION_SELECT(0xd8, 0xd8, 0xda));
    fn_1_48140(0x86);
}

void fn_3_1349C(void) {
    fn_1_4CC0();
    if ((lbl_3_bss_A17A0.flags & 0x20000000) != 0) {
        if (lbl_3_bss_A17D2 > 0) {
            lbl_3_bss_A17D2--;
            if (lbl_3_bss_A17D2 == 0) {
                lbl_1_bss_96A = 0x5c;
                lbl_3_bss_A17A0.flags &= ~0x20000000;
            }
        }
    }
}

void fn_3_13508(void) {
    u32 flags;
    s32 v;
    u32 saved;

    if (fn_1_1318B8() != 0) return;
    if (lbl_3_bss_A17D0[0] != 0) return;
    if (lbl_3_bss_A17D0[1] != 0) return;

    if (lbl_3_bss_A17A0.flags & 0x40000000) {
        fn_1_4A00(1, 15, lbl_3_bss_A1780);
        lbl_3_bss_A17A0.flags &= ~0x40000000;
        lbl_3_bss_A17D2 = 15;
        lbl_3_bss_A17A0.flags |= 0x20000000;
        return;
    }

    if (fn_3_19C94() != 16 && fn_3_19C94() != 15 && fn_3_19C94() != 11) {
        flags = lbl_3_bss_A17A0.flags;
        /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
        if (!PPC_RLWNM(flags, 7, 31, 31)) {
            if ((lbl_1_bss_9F8[lbl_3_bss_A17A0.unk_28].pressed.buttons >> 11) & 1) {
                if (flags & 0x80000000) {
                    lbl_3_bss_A17A0.flags = flags & 0x7FFFFFFF;
                } else {
                    lbl_3_bss_A17A0.flags = flags | 0x80000000;
                }
            }
            if ((lbl_1_bss_9F8[lbl_3_bss_A17A0.unk_28].pressed.buttons >> 4) & 1) {
                fn_1_A2D84(0xA9150600);
                fn_3_19D50();
            }
        }
    }

    flags = lbl_3_bss_A17A0.flags;
    /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
    if (PPC_RLWNM(flags, 7, 31, 31)) {
        if ((lbl_1_bss_9F8[lbl_3_bss_A17A0.unk_28].pressed.buttons >> 9) & 1) {
            lbl_3_bss_A17A0.flags = flags & ~0x02000000;
        }
        return;
    }

    if (((lbl_1_bss_9F8[lbl_3_bss_A17A0.unk_28].pressed.buttons >> 12) & 1) &&
        fn_3_19C94() != 16 && fn_3_19C94() != 15 &&
        fn_3_19C94() != 17 && fn_3_19C94() != 12) {
        lbl_3_bss_A17A0.flags |= 0x02000000;
        return;
    }

    v = lbl_3_bss_A17A0.unk_14 + 1;
    lbl_3_bss_A17A0.unk_14 = (v < 0) ? 0 : (v > 120 ? 120 : v);
    if (lbl_3_bss_A17A0.flags & 0x60000000) return;

    saved = fn_3_19CE0();
    fn_3_18614();
    if (fn_3_19C94() == 16 || fn_3_19C94() == 15 || fn_3_19C94() == 12 ||
        fn_3_19C94() == 17 || fn_3_19C94() == 11) {
        return;
    }
    if ((u8)saved != 0 && (u8)fn_3_19CE0() == 0) {
        fn_3_170E0();
    } else {
        fn_3_156D0();
        fn_3_170E0();
    }
}

void fn_3_137AC(void) {
    FontDrawPacket pkt;
    s32 c;
    s32 n;

    fn_1_133DBC((void *)1);
    fn_1_134AD4();

    /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
    if (PPC_RLWNM(lbl_3_bss_A17A0.flags, 7, 31, 31)) {
        fn_1_13ABA8(0x20000000);
    } else {
        if (fn_3_19C94() == 9) {
            if ((u8)fn_3_19CE0() == 0) {
                fn_1_13ABA8(VERSION_SELECT(0x2A200000, 0x25100000, 0x2A200000));
            } else {
                fn_1_13ABA8(VERSION_SELECT(0x28200000, 0x24100000, 0x28200000));
            }
        } else if (fn_3_19C94() == 10) {
            if ((u8)fn_3_19CE0() == 0) {
                fn_1_13ABA8(VERSION_SELECT(0x29200000, 0x24900000, 0x29200000));
            } else {
                fn_1_13ABA8(VERSION_SELECT(0x28200000, 0x24100000, 0x28200000));
            }
        } else if (fn_3_19C94() == 16 || fn_3_19C94() == 15
                   || fn_3_19C94() == 12 || fn_3_19C94() == 17) {
            fn_1_13ABA8(VERSION_SELECT(0x28000000, 0x24000000, 0x28000000));
        } else {
            fn_1_13ABA8(VERSION_SELECT(0x28200000, 0x24100000, 0x28200000));
        }
    }

    pkt = lbl_1_rodata_26F8;
    pkt.image = VERSION_SELECT(0x8606, 0x8606, 0x8605);
    pkt.x = 165.0f;
    pkt.y = 38.0f;
    pkt.z = 50.0f;
    pkt.flags = 10;
    fn_1_4F734(&pkt);

    if (fn_1_1318D4() != 0) {
        return;
    }

    if (lbl_3_bss_A17D0[0] != 0) {
        if (fn_1_B8EDC(0) != 0) {
            lbl_3_bss_A17D0[0] = 0;
        }
    } else if (lbl_3_bss_A17D0[1] != 0) {
        if (fn_1_B8EDC(1) != 0) {
            lbl_3_bss_A17D0[1] = 0;
        }
    } else {
        n = lbl_3_bss_A17A0.unk_14 - 15;
        if (n < 0) {
            c = 0;
        } else {
            c = 15;
            if (n <= 15) {
                c = n;
            }
        }
        fn_3_18960(c);
        fn_3_15F44(lbl_3_bss_A17A0.unk_14);
        fn_3_17854(lbl_3_bss_A17A0.unk_14);
        fn_3_BF1C();
        /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
        if (PPC_RLWNM(lbl_3_bss_A17A0.flags, 7, 31, 31)) {
            fn_3_139F0();
        }
    }
}

void fn_3_139F0(void) {
    FontDrawPacket pkt;
    u8 i;

    pkt = lbl_1_rodata_26F8;
    pkt.image = 0xc;
    pkt.x = 320.0f;
    pkt.y = 240.0f;
    pkt.z = 10.0f;
    pkt.flags = 10;
    fn_1_50A90(&pkt, 7, 7, 0x250, 0x136);
    fn_1_496FC(320.0f, 90.0f);
    fn_1_49410();
    fn_1_495C8(1);
    fn_1_4955C(0.8f, 0.8f);
    pkt = lbl_1_rodata_26F8;
    pkt.image = VERSION_SELECT(0x8602, 0x8602, 0x863F);
    pkt.x = 148.0f;
    pkt.y = 148.0f;
    pkt.z = 9.0f;
    pkt.flags = 5;
    fn_1_4F734(&pkt);
    for (i = 0; i < 3; i++) {
        fn_1_49410();
        fn_1_495C8(0);
        fn_1_49738(fn_1_5233C);
        fn_1_49748(5.0f);
        fn_1_4955C(0.6666667f, 0.6666667f);
        fn_1_4954C(7.0f);
        fn_1_495B0(0x80000000);
        if (lbl_801A66B4 != 5) {
            fn_1_49590(0.5f);
#if VERSION == VERSION_PAL
            if (i == 0 || i == 2) {
                fn_1_4955C(0.55f, 0.55f);
            } else {
                fn_1_4955C(0.6f, 0.6f);
            }
#else
            fn_1_4955C(0.6f, 0.6f);
#endif
            fn_1_496FC(49.0f, 0x91 + i * 99 + i * 3);
        } else {
            fn_1_496FC(49.0f, i * 100 + 0x93);
        }
        fn_1_4AE0C("%s\n", lbl_3_data_345C[i][lbl_801A66B4]);
    }
    for (i = 3; i < 9; i++) {
        fn_1_49410();
        fn_1_495C8(0);
        fn_1_49738(fn_1_5233C);
        fn_1_49748(8.0f);
        fn_1_4955C(0.6666667f, 0.6666667f);
        fn_1_495B0(0x80000000);
        fn_1_4954C(7.0f);
        if (lbl_801A66B4 != 5) {
            fn_1_49590(0.5f);
            fn_1_4955C(0.6f, 0.6f);
            fn_1_496FC(458.0f, 0x91 + (i - 3) * 40 + (i - 3));
        } else {
            fn_1_496FC(458.0f, 0x8f + (i - 3) * 40 + (i - 3));
        }
        fn_1_4AE0C("%s\n", lbl_3_data_345C[i][lbl_801A66B4]);
    }
    fn_1_49410();
    fn_1_494DC(5);
    fn_1_495C8(1);
    fn_1_4954C(7.0f);
    fn_1_496FC(320.0f, 110.0f);
#if VERSION == VERSION_PAL
    fn_1_4A0D8(lbl_3_data_345C[9][lbl_801A66B4]);
#else
    fn_1_4AE0C("%s", lbl_3_data_345C[9][lbl_801A66B4]);
#endif
}

u32 fn_3_13D98(const char *path, u32 *out) {
    u8 header[0x60];
    u8 buffer[0x2000] __attribute__((aligned(32)));
    u8 i;
    u32 count;
    u32 size;

    if (fn_1_45730((void *)path, header) != 0) {
        size = fn_1_45B2C(header);
        count = size >> 13;
        if (count >= 0xc2) {
            count = 0xc2;
        }
        if (size != 0) {
            for (i = 0; i < count; i++) {
                lbl_3_bss_A176C[i] = fn_1_45D0(lbl_801A6410, 0x2000, "emblem.c", VERSION_SELECT(0x236, 0x23b, 0x238));
                fn_80008BEC((void *)lbl_3_bss_A176C[i], 0, 0x2000);
                fn_1_458A0(header, buffer, 0x2000, ((i << 13) + 0x1f) & ~0x1f);
                fn_80008BA8((void *)lbl_3_bss_A176C[i], buffer, 0x2000);
            }
            fn_1_45850(header);
        }
    }
    return count;
}

u32 fn_3_13EA4(const char *path, u32 *output) {
    u8 header[0x60];
    u8 buffer[0x2000] __attribute__((aligned(32)));
    u32 *out;
    u8 i;
    u32 count;
    u32 limit;
    u32 size;

    out = output;
    count = 0;
    if (fn_1_45730((void *)path, header) != 0) {
        size = fn_1_45B2C(header);
        limit = size >> 13;
        if (limit >= 0x2c) {
            limit = 0x2c;
        }
        if (size != 0) {
            for (i = 0; i < limit; i++) {
                if ((i == limit - 3 && fn_1_F7BE4(0x15) != 0) ||
                    (i == limit - 2 && fn_1_F7BE4(0x21) != 0) ||
                    (i == limit - 1 && fn_1_F7BE4(0x21) != 0) ||
                    (fn_1_F7BE4(i) != 0)) {
                    out[(u8)count] = fn_1_45D0(lbl_801A6410, 0x2000, "emblem.c", VERSION_SELECT(0x27b, 0x280, 0x26a));
                    fn_80008BEC((void *)out[(u8)count], 0, 0x2000);
                    fn_1_458A0(header, buffer, 0x2000, ((i << 13) + 0x1f) & ~0x1f);
                    fn_80008BA8((void *)out[(u8)count], buffer, 0x2000);
                    count++;
                }
            }
        }
        fn_1_45850(header);
    }
    return (u8)count;
}

void fn_3_14008(void) {
    lbl_3_bss_A17A0.flags |= 0x40000000;
}

u32 fn_3_1401C(void) {
    return lbl_3_bss_A17A0.unk_20;
}

u32 fn_3_1402C(u8 index) {
    if (lbl_3_bss_A17CC <= index) {
        return 0;
    }
    return lbl_3_bss_A176C[index];
}

u32 fn_3_14064(void) {
    return lbl_3_bss_A17CC & 0xff;
}

EmblemEditor *fn_3_14074(void) {
    return &lbl_3_bss_A17A0;
}

void fn_3_14080(void) {
    u8 i;
    EmblemEntry *entry;

    i = 0;
    lbl_3_bss_A1770 = (u32 *)fn_1_45D0(lbl_801A6410, 0x200, "emblem.c", VERSION_SELECT(0x2d1, 0x2d6, 0x2c0));
    lbl_3_bss_A1774 = (u32 *)fn_1_45D0(lbl_801A6410, 0x200, "emblem.c", VERSION_SELECT(0x2d2, 0x2d7, 0x2c1));
    for (; i < 0x80; i++) {
        lbl_3_bss_A1770[i] = fn_1_45D0(lbl_801A6410, 0x2000, "emblem.c", VERSION_SELECT(0x2d6, 0x2db, 0x2c5));
        lbl_3_bss_A1774[i] = 0;
        fn_80008BEC((void *)lbl_3_bss_A1770[i], 0, 0x2000);
        entry = lbl_3_bss_A17D4;
        entry += i;
        fn_80008BEC(entry, 0, 0x18);
        entry->unk_14 = lbl_3_bss_A1770[i];
        entry->unk_6 = 0x1f;
        entry->unk_7 = 0x1f;
        entry->rgba = fn_3_17820();
        entry->unk_10 = 0;
    }
}

void fn_3_141A8(u32 flags) {
    if ((flags & ~0x3fffffffU) == 0) {
        return;
    }
    if (flags & 0x40000000U) {
        flags = 0; /* directions are exclusive: consume the mask */
        if (lbl_3_bss_A17A0.unk_1A + 1 == 0x80) {
            lbl_3_bss_A17A0.unk_1A = 0;
        } else {
            lbl_3_bss_A17A0.unk_1A += 1;
        }
    }
    if (flags & 0x80000000U) {
        if (lbl_3_bss_A17A0.unk_1A - 1 < 0) {
            lbl_3_bss_A17A0.unk_1A = 0x7f;
        } else {
            lbl_3_bss_A17A0.unk_1A -= 1;
        }
    }
    if (lbl_3_bss_A17D4[lbl_3_bss_A17A0.unk_1A].flags & 0x20000000U) {
        return;
    }
    fn_80008BA8((void *)lbl_3_bss_A17A0.unk_20, (void *)lbl_3_bss_A17D4[lbl_3_bss_A17A0.unk_1A].unk_14, 0x2000);
    lbl_3_bss_A17A0.unk_10 = lbl_3_bss_A17D4[lbl_3_bss_A17A0.unk_1A].unk_6;
    lbl_3_bss_A17A0.unk_12 = lbl_3_bss_A17D4[lbl_3_bss_A17A0.unk_1A].unk_7;
    fn_3_17830();
    fn_3_177AC(lbl_3_bss_A17D4[lbl_3_bss_A17A0.unk_1A].color);
}

void fn_3_142C4(void) {
    u8 i;

    for (i = 0; i < 0x80; i++) {
        if (lbl_3_bss_A1770[i] != 0) {
            fn_1_46B4(lbl_801A6410, lbl_3_bss_A1770[i], "emblem.c", VERSION_SELECT(0x321, 0x326, 0x310));
            lbl_3_bss_A1770[i] = 0;
        }

        if (lbl_3_bss_A1774[i] != 0) {
            fn_1_46B4(lbl_801A6410, lbl_3_bss_A1774[i], "emblem.c", VERSION_SELECT(0x326, 0x32b, 0x315));
            lbl_3_bss_A1774[i] = 0;
        }
    }

    if (lbl_3_bss_A1774 != 0) {
        fn_1_46B4(lbl_801A6410, (u32)lbl_3_bss_A1774, "emblem.c", VERSION_SELECT(0x32e, 0x333, 0x31d));
        lbl_3_bss_A1774 = 0;
    }

    if (lbl_3_bss_A1770 != 0) {
        fn_1_46B4(lbl_801A6410, (u32)lbl_3_bss_A1770, "emblem.c", VERSION_SELECT(0x334, 0x339, 0x323));
        lbl_3_bss_A1770 = 0;
    }
}

u8 fn_3_1441C(void) {
    return lbl_3_bss_A17A0.unk_1A == lbl_3_bss_A17A0.unk_18;
}

u8 fn_3_1443C(void) {
    return lbl_3_bss_A17A0.unk_1A == lbl_3_bss_A17A0.unk_16;
}

void fn_3_1445C(void) {
    s32 next;
    EmblemEditor *state2;
    s32 flags;

    if ((lbl_3_bss_A17A0.flags & 0x04000000) == 0) {
        if (fn_3_14600() != 0)
            return;
    } else {
        lbl_3_bss_A17A0.flags &= ~0x04000000;
    }

    flags = lbl_3_bss_A17A0.flags;
    flags |= 0x10000000;
    lbl_3_bss_A17A0.flags = flags;
    flags = lbl_3_bss_A17A0.unk_1A;
    next = flags;
    next = next + 1;
    if (0x80 == next)
        lbl_3_bss_A17A0.unk_1A = 0;
    else
        lbl_3_bss_A17A0.unk_1A = next;

    if (lbl_3_bss_A17A0.unk_1A == lbl_3_bss_A17A0.unk_16) {
        flags = lbl_3_bss_A17A0.unk_16 + 1;
        next = flags;
        if (0x80 == next)
            lbl_3_bss_A17A0.unk_16 = 0;
        else
            lbl_3_bss_A17A0.unk_16 = next;
    }

    if (lbl_3_bss_A17A0.unk_1A != lbl_3_bss_A17A0.unk_16)
        lbl_3_bss_A17A0.unk_16 = lbl_3_bss_A17A0.unk_1A;

    state2 = &lbl_3_bss_A17A0;
    if (state2->unk_18 == state2->unk_16) {
        state2->unk_18 = state2->unk_18 + 1;
    }

    if (state2->unk_18 == 0x7f)
        lbl_3_bss_A17A0.unk_18 = 0;

    if (lbl_3_bss_A17D4[lbl_3_bss_A17A0.unk_1A].unk_C < 0x2000 &&
        lbl_3_bss_A17D4[lbl_3_bss_A17A0.unk_1A].unk_C != 0)
        lbl_3_bss_A17D4[lbl_3_bss_A17A0.unk_1A].flags = 0x20000000;

    lbl_3_bss_A17D4[lbl_3_bss_A17A0.unk_1A].unk_6 = lbl_3_bss_A17A0.unk_10;
    lbl_3_bss_A17D4[lbl_3_bss_A17A0.unk_1A].unk_7 = lbl_3_bss_A17A0.unk_12;
    lbl_3_bss_A17D4[lbl_3_bss_A17A0.unk_1A].rgba = fn_3_17820();
    lbl_3_bss_A17D4[lbl_3_bss_A17A0.unk_1A].unk_4 = fn_3_19C94();
    fn_80008BA8((void *)lbl_3_bss_A17D4[lbl_3_bss_A17A0.unk_1A].unk_14, (void *)lbl_3_bss_A17A0.unk_20, 0x2000);
}

u8 fn_3_14600(void) {
    u8 mode;

    mode = lbl_3_bss_A17A0.unk_1C;
    if (mode == 11 || mode == 16 || mode == 15) {
        return 0;
    }
    if (lbl_3_bss_A17A0.unk_10 == lbl_3_bss_A17D4[lbl_3_bss_A17A0.unk_1A].unk_6 &&
        lbl_3_bss_A17A0.unk_12 == lbl_3_bss_A17D4[lbl_3_bss_A17A0.unk_1A].unk_7 &&
        lbl_3_bss_A17A0.color.r == lbl_3_bss_A17D4[lbl_3_bss_A17A0.unk_1A].color.r &&
        lbl_3_bss_A17A0.color.g == lbl_3_bss_A17D4[lbl_3_bss_A17A0.unk_1A].color.g &&
        lbl_3_bss_A17A0.color.b == lbl_3_bss_A17D4[lbl_3_bss_A17A0.unk_1A].color.b &&
        lbl_3_bss_A17A0.color.a == lbl_3_bss_A17D4[lbl_3_bss_A17A0.unk_1A].color.a &&
        mode == lbl_3_bss_A17D4[lbl_3_bss_A17A0.unk_1A].unk_4) {
        return 1;
    }
    return 0;
}

// fn_3_146BC: empty in retail (single blr).
void fn_3_146BC(void) {
}
