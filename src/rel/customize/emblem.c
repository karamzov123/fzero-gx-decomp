#include "types.h"
#include "dolphin/os/OSAlloc.h"
#include "version.h"
#include "game/pad.h"
#include "ppc_intrinsics.h"
#include "rel/customize/emblem_editor.h"
#include "font.h"

/* one saved canvas of the undo ring (lbl_3_bss_A17D4) */
typedef struct EmblemEntry {
    u32 flags;
    u8 tool;
    u8 pad_5;
    u8 x;
    u8 y;
    GXColor color;
    u32 unk_C;
    u32 unk_10;
    u8 *canvas;
} EmblemEntry;

extern s32 lbl_801A66B4;
extern u16 lbl_1_bss_96A;
extern GamePad lbl_1_bss_9F8[4];
extern const FontDrawPacket lbl_1_rodata_26F8;
extern u32 *lbl_1_bss_6EAD0[];

extern void *fn_1_45D0(u32, s32, const char *, int);
extern void fn_1_46B4(u32, void *, const char *, int);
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
extern void fn_80008BA8(void *, const void *, u32);

extern void fn_3_1857C(void);
extern void fn_3_18614(void);
extern void fn_3_18960(s16);
extern void fn_3_19C50(void);
extern u8 fn_3_19C94(void);
extern u8 fn_3_19CE0(void);
extern void fn_3_19D50(void);
extern void fn_3_1552C(void);
extern void fn_3_1563C(void);
extern void fn_3_156D0(void);
extern void fn_3_15F44(s16);
extern void fn_3_17098(void);
extern void fn_3_170E0(void);
extern void fn_3_177AC(GXColor);
extern GXColor fn_3_17820(void);
extern void fn_3_17830(void);
extern void fn_3_17854(s16);
extern void fn_3_BF1C(void);
extern void fn_3_14778(u16, u16, u8, u32);

void emblem_maker_calc(void);
void emblem_maker_disp(void);
void fn_3_139F0(void);
u32 fn_3_13D98(const char *path, u8 **out);
u32 fn_3_13EA4(const char *path, u8 **out);
void fn_3_14080(void);
void fn_3_142C4(void);
u8 fn_3_14600(void);

/* help text: [row][language] */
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
u8 **lbl_3_bss_A176C = 0; /* the samples */
u8 **lbl_3_bss_A1770 = 0; /* the canvases of the undo ring */
u8 **lbl_3_bss_A1774 = 0;
u8 lbl_3_bss_A1778;
u32 lbl_3_bss_A177C;
u32 lbl_3_bss_A1780;
u8 **lbl_3_bss_A1784;
u32 lbl_3_bss_A1788;
u32 lbl_3_bss_A178C[3];
s32 lbl_3_bss_A1798;
s32 lbl_3_bss_A179C;
EmblemEditor lbl_3_bss_A17A0;
s16 lbl_3_bss_A17CC;
u8 lbl_3_bss_A17D0[2];
s16 lbl_3_bss_A17D2;
EmblemEntry lbl_3_bss_A17D4[128];

#define EDITOR lbl_3_bss_A17A0
/* the entry of the undo ring in use */
#define UNDO lbl_3_bss_A17D4[EDITOR.unk_1A]

u8 fn_3_1307C(void) {
    return lbl_3_bss_A1778;
}

void fn_3_1308C(u8 **arg0, u32 arg1, u32 arg2) {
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
    s16 n;
    u8 i;

    fn_8006CE1C(0.0f);
    fn_1_435C(lbl_3_bss_A177C);
    lbl_3_bss_A1788 = fn_1_3F8C("emblem_maker_calc", emblem_maker_calc, 0, 5);
    fn_1_435C(lbl_3_bss_A1780);
    lbl_3_bss_A178C[1] = fn_1_3F8C("emblem_maker_disp", emblem_maker_disp, 0, 5);
    lbl_3_bss_A1778 = 0;
    lbl_3_bss_A1798 = 0;
    lbl_3_bss_A179C = 0;
    fn_3_14778(0x40, 0x40, 0x10, 5);
    fn_3_1857C();
    fn_3_1552C();
    fn_3_17098();
    fn_3_14080();
    lbl_3_bss_A1784 = &EDITOR.canvas;
    fn_1_47F74(0x86);
    fn_1_A176C(*lbl_1_bss_6EAD0[0], 8);
    EDITOR.canvas = fn_1_45D0(__OSCurrHeap, 0x2000, "emblem.c", VERSION_SELECT(0x94, 0x94, 0x96));
    fn_80008BEC(EDITOR.canvas, 0, 0x2000);
    EDITOR.start_x = 0;
    EDITOR.start_y = 0;
    EDITOR.x = 0x20;
    EDITOR.y = 0x20;
    EDITOR.turn = 0;
    EDITOR.flags = 0;
    EDITOR.unk_18 = 0;
    EDITOR.unk_16 = 0;
    EDITOR.unk_1A = 0;
    EDITOR.unk_14 = 0;
    EDITOR.unk_28 = 0;
    lbl_3_bss_A17CC = 0;
    lbl_3_bss_A176C = fn_1_45D0(__OSCurrHeap, 0x3b8, "emblem.c", VERSION_SELECT(0xa6, 0xa6, 0xa8));
    n = fn_3_13D98("./emblem/sample.bin", lbl_3_bss_A176C);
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
    u8 *v;

    fn_1_435C(lbl_3_bss_A177C);
    fn_1_426C(lbl_3_bss_A1788);
    fn_1_435C(lbl_3_bss_A1780);
    fn_1_426C(lbl_3_bss_A178C[1]);
    fn_3_1563C();
    fn_3_19C50();
    fn_3_142C4();
    fn_1_46B4(__OSCurrHeap, EDITOR.canvas, "emblem.c", VERSION_SELECT(0xd1, 0xd1, 0xd3));
    for (i = 0; i < lbl_3_bss_A17CC; i++) {
        v = lbl_3_bss_A176C[i];
        if (v != 0) {
            fn_1_46B4(__OSCurrHeap, v, "emblem.c", VERSION_SELECT(0xd6, 0xd6, 0xd8));
        }
    }
    fn_1_46B4(__OSCurrHeap, lbl_3_bss_A176C, "emblem.c", VERSION_SELECT(0xd8, 0xd8, 0xda));
    fn_1_48140(0x86);
}

void fn_3_1349C(void) {
    fn_1_4CC0();
    if ((EDITOR.flags & 0x20000000) != 0) {
        if (lbl_3_bss_A17D2 > 0) {
            lbl_3_bss_A17D2--;
            if (lbl_3_bss_A17D2 == 0) {
                lbl_1_bss_96A = 0x5c;
                EDITOR.flags &= ~0x20000000;
            }
        }
    }
}

void emblem_maker_calc(void) {
    s32 v;
    u8 saved;

    if (fn_1_1318B8() != 0) return;
    if (lbl_3_bss_A17D0[0] != 0) return;
    if (lbl_3_bss_A17D0[1] != 0) return;

    if (EDITOR.flags & 0x40000000) {
        fn_1_4A00(1, 15, lbl_3_bss_A1780);
        EDITOR.flags &= ~0x40000000;
        lbl_3_bss_A17D2 = 15;
        EDITOR.flags |= 0x20000000;
        return;
    }

    if (fn_3_19C94() != 16 && fn_3_19C94() != 15 && fn_3_19C94() != 11) {
        /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
        if (!PPC_RLWNM(EDITOR.flags, 7, 31, 31)) {
            if ((lbl_1_bss_9F8[EDITOR.unk_28].pressed.buttons >> 11) & 1) {
                if (EDITOR.flags & 0x80000000) {
                    EDITOR.flags &= ~0x80000000;
                } else {
                    EDITOR.flags |= 0x80000000;
                }
            }
            if ((lbl_1_bss_9F8[EDITOR.unk_28].pressed.buttons >> 4) & 1) {
                fn_1_A2D84(0xA9150600);
                fn_3_19D50();
            }
        }
    }

    /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
    if (PPC_RLWNM(EDITOR.flags, 7, 31, 31)) {
        if ((lbl_1_bss_9F8[EDITOR.unk_28].pressed.buttons >> 9) & 1) {
            EDITOR.flags &= ~0x02000000;
        }
        return;
    }

    if (((lbl_1_bss_9F8[EDITOR.unk_28].pressed.buttons >> 12) & 1) &&
        fn_3_19C94() != 16 && fn_3_19C94() != 15 &&
        fn_3_19C94() != 17 && fn_3_19C94() != 12) {
        EDITOR.flags |= 0x02000000;
        return;
    }

    v = EDITOR.unk_14 + 1;
    EDITOR.unk_14 = (v < 0) ? 0 : (v > 120 ? 120 : v);
    if (EDITOR.flags & 0x60000000) return;

    saved = fn_3_19CE0();
    fn_3_18614();
    if (fn_3_19C94() == 16 || fn_3_19C94() == 15 || fn_3_19C94() == 12 ||
        fn_3_19C94() == 17 || fn_3_19C94() == 11) {
        return;
    }
    if (saved != 0 && fn_3_19CE0() == 0) {
        fn_3_170E0();
    } else {
        fn_3_156D0();
        fn_3_170E0();
    }
}

void emblem_maker_disp(void) {
    FontDrawPacket pkt;
    s32 c;
    s32 n;

    fn_1_133DBC((void *)1);
    fn_1_134AD4();

    /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
    if (PPC_RLWNM(EDITOR.flags, 7, 31, 31)) {
        fn_1_13ABA8(0x20000000);
    } else {
        if (fn_3_19C94() == 9) {
            if (fn_3_19CE0() == 0) {
                fn_1_13ABA8(VERSION_SELECT(0x2A200000, 0x25100000, 0x2A200000));
            } else {
                fn_1_13ABA8(VERSION_SELECT(0x28200000, 0x24100000, 0x28200000));
            }
        } else if (fn_3_19C94() == 10) {
            if (fn_3_19CE0() == 0) {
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
        n = EDITOR.unk_14 - 15;
        if (n < 0) {
            c = 0;
        } else {
            c = 15;
            if (n <= 15) {
                c = n;
            }
        }
        fn_3_18960(c);
        fn_3_15F44(EDITOR.unk_14);
        fn_3_17854(EDITOR.unk_14);
        fn_3_BF1C();
        /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
        if (PPC_RLWNM(EDITOR.flags, 7, 31, 31)) {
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

u32 fn_3_13D98(const char *path, u8 **out) {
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
                lbl_3_bss_A176C[i] = fn_1_45D0(__OSCurrHeap, 0x2000, "emblem.c", VERSION_SELECT(0x236, 0x23b, 0x238));
                fn_80008BEC(lbl_3_bss_A176C[i], 0, 0x2000);
                fn_1_458A0(header, buffer, 0x2000, ((i << 13) + 0x1f) & ~0x1f);
                fn_80008BA8(lbl_3_bss_A176C[i], buffer, 0x2000);
            }
            fn_1_45850(header);
        }
    }
    return count;
}

u32 fn_3_13EA4(const char *path, u8 **out) {
    u8 header[0x60];
    u8 buffer[0x2000] __attribute__((aligned(32)));
    u8 i;
    u8 count;
    u32 limit;
    u32 size;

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
                    out[count] = fn_1_45D0(__OSCurrHeap, 0x2000, "emblem.c", VERSION_SELECT(0x27b, 0x280, 0x26a));
                    fn_80008BEC(out[count], 0, 0x2000);
                    fn_1_458A0(header, buffer, 0x2000, ((i << 13) + 0x1f) & ~0x1f);
                    fn_80008BA8(out[count], buffer, 0x2000);
                    count++;
                }
            }
        }
        fn_1_45850(header);
    }
    return count;
}

void fn_3_14008(void) {
    EDITOR.flags |= 0x40000000;
}

u8 *fn_3_1401C(void) {
    return EDITOR.canvas;
}

u8 *fn_3_1402C(u8 index) {
    if (lbl_3_bss_A17CC <= index) {
        return 0;
    }
    return lbl_3_bss_A176C[index];
}

u8 fn_3_14064(void) {
    return lbl_3_bss_A17CC;
}

EmblemEditor *fn_3_14074(void) {
    return &EDITOR;
}

void fn_3_14080(void) {
    u8 i = 0;

    lbl_3_bss_A1770 = fn_1_45D0(__OSCurrHeap, 0x200, "emblem.c", VERSION_SELECT(0x2d1, 0x2d6, 0x2c0));
    lbl_3_bss_A1774 = fn_1_45D0(__OSCurrHeap, 0x200, "emblem.c", VERSION_SELECT(0x2d2, 0x2d7, 0x2c1));
    for (; i < 128; i++) {
        lbl_3_bss_A1770[i] = fn_1_45D0(__OSCurrHeap, 0x2000, "emblem.c", VERSION_SELECT(0x2d6, 0x2db, 0x2c5));
        lbl_3_bss_A1774[i] = 0;
        fn_80008BEC(lbl_3_bss_A1770[i], 0, 0x2000);
        fn_80008BEC(&lbl_3_bss_A17D4[i], 0, sizeof(lbl_3_bss_A17D4[i]));
        lbl_3_bss_A17D4[i].canvas = lbl_3_bss_A1770[i];
        lbl_3_bss_A17D4[i].x = 31;
        lbl_3_bss_A17D4[i].y = 31;
        lbl_3_bss_A17D4[i].color = fn_3_17820();
        lbl_3_bss_A17D4[i].unk_10 = 0;
    }
}

void fn_3_141A8(u32 flags) {
    if (!((flags & 0x80000000) | (flags & 0x40000000))) {
        return;
    }
    if (flags & 0x40000000) {
        flags = 0; /* retail clears the request before the second test */
        if (EDITOR.unk_1A + 1 == 128) {
            EDITOR.unk_1A = 0;
        } else {
            EDITOR.unk_1A++;
        }
    }
    if (flags & 0x80000000) {
        if (EDITOR.unk_1A - 1 < 0) {
            EDITOR.unk_1A = 127;
        } else {
            EDITOR.unk_1A--;
        }
    }
    if (UNDO.flags & 0x20000000) {
        return;
    }
    fn_80008BA8(EDITOR.canvas, UNDO.canvas, 0x2000);
    EDITOR.x = UNDO.x;
    EDITOR.y = UNDO.y;
    fn_3_17830();
    fn_3_177AC(UNDO.color);
}

void fn_3_142C4(void) {
    u8 i;

    for (i = 0; i < 0x80; i++) {
        if (lbl_3_bss_A1770[i] != 0) {
            fn_1_46B4(__OSCurrHeap, lbl_3_bss_A1770[i], "emblem.c", VERSION_SELECT(0x321, 0x326, 0x310));
            lbl_3_bss_A1770[i] = 0;
        }

        if (lbl_3_bss_A1774[i] != 0) {
            fn_1_46B4(__OSCurrHeap, lbl_3_bss_A1774[i], "emblem.c", VERSION_SELECT(0x326, 0x32b, 0x315));
            lbl_3_bss_A1774[i] = 0;
        }
    }

    if (lbl_3_bss_A1774 != 0) {
        fn_1_46B4(__OSCurrHeap, lbl_3_bss_A1774, "emblem.c", VERSION_SELECT(0x32e, 0x333, 0x31d));
        lbl_3_bss_A1774 = 0;
    }

    if (lbl_3_bss_A1770 != 0) {
        fn_1_46B4(__OSCurrHeap, lbl_3_bss_A1770, "emblem.c", VERSION_SELECT(0x334, 0x339, 0x323));
        lbl_3_bss_A1770 = 0;
    }
}

u8 fn_3_1441C(void) {
    return EDITOR.unk_1A == EDITOR.unk_18;
}

u8 fn_3_1443C(void) {
    return EDITOR.unk_1A == EDITOR.unk_16;
}

void fn_3_1445C(void) {
    if (!(EDITOR.flags & 0x04000000)) {
        if (fn_3_14600()) {
            return;
        }
    } else {
        EDITOR.flags &= ~0x04000000;
    }

    EDITOR.flags |= 0x10000000;
    if (EDITOR.unk_1A + 1 == 128) {
        EDITOR.unk_1A = 0;
    } else {
        EDITOR.unk_1A++;
    }
    if (EDITOR.unk_1A == EDITOR.unk_16) {
        if (EDITOR.unk_16 + 1 == 128) {
            EDITOR.unk_16 = 0;
        } else {
            EDITOR.unk_16++;
        }
    }
    if (EDITOR.unk_1A != EDITOR.unk_16) {
        EDITOR.unk_16 = EDITOR.unk_1A;
    }
    if (EDITOR.unk_18 == EDITOR.unk_16) {
        EDITOR.unk_18++;
    }
    if (EDITOR.unk_18 == 127) {
        EDITOR.unk_18 = 0;
    }
    if (UNDO.unk_C < 0x2000 && UNDO.unk_C != 0) {
        UNDO.flags = 0x20000000;
    }
    UNDO.x = EDITOR.x;
    UNDO.y = EDITOR.y;
    UNDO.color = fn_3_17820();
    UNDO.tool = fn_3_19C94();
    fn_80008BA8(UNDO.canvas, EDITOR.canvas, 0x2000);
}

u8 fn_3_14600(void) {
    if (EDITOR.tool == 11 || EDITOR.tool == 16 || EDITOR.tool == 15) {
        return 0;
    }
    if (EDITOR.x == UNDO.x && EDITOR.y == UNDO.y && EDITOR.color.r == UNDO.color.r &&
        EDITOR.color.g == UNDO.color.g && EDITOR.color.b == UNDO.color.b && EDITOR.color.a == UNDO.color.a &&
        EDITOR.tool == UNDO.tool) {
        return 1;
    }
    return 0;
}

/* empty in retail too */
void fn_3_146BC(s16 time) {
}
