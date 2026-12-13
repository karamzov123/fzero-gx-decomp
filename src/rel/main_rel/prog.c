#include "types.h"
#include "version.h"
#include "dol/av_display.h"
#include "game/pad.h"
#include "ppc_intrinsics.h"
#include "dolphin/hw_regs.h"
#include "dolphin/os/OSTime.h"
#include "dol/gx_tables.h"
#if VERSION == VERSION_PAL
#include "game/tv_mode.h"
#endif

/* The progressive scan prompt. */
typedef struct {
    u32 enabled;
    s8 state;
    u8 progressive;
    s16 timer;
} ProgScan;

/* A controller state (0x14 bytes). */
typedef struct {
    u16 button;
    u16 unk_2;
    u8 pad_4[0x4];
    u16 down;
    u16 unk_A;
    u8 pad_C[0x8];
} ProgPad;

typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} ProgColor;

extern GXRenderModeObj *lbl_801A6CF4;
extern GXRenderModeObj lbl_8019E150;
extern u8 lbl_801A66B0[];
extern s32 lbl_801A66B4;
extern GamePad lbl_1_bss_9F8[4];
extern s16 lbl_1_bss_962;
extern ProgPad lbl_1_bss_D58;

#include "game/pad.h"

extern void OSPanic(const char *file, int line, const char *msg, ...);
extern s32 OSGetResetCode(void);
extern u32 OSGetProgressiveMode(void);
extern void OSSetProgressiveMode(s32 mode);
extern u32 VIGetDTVStatus(void);
extern u32 VIGetTvFormat(void);
extern void VIConfigure(GXRenderModeObj *rmode);
extern void VIWaitForRetrace(void);
extern void VIFlush(void);
extern void GXAdjustForOverscan(GXRenderModeObj *rmIn, GXRenderModeObj *rmOut, u16 hor, u16 ver);
extern void GXSetCopyFilter(u8 aa, u8 *pattern, u8 vf, u8 *filter);
extern void GXCopyDisp(void *buf, u8 flag);
extern void GXSetViewport(f32 x, f32 y, f32 w, f32 h, f32 nearZ, f32 farZ);
extern void fn_8006CE1C(f32 value);
extern void fn_80070620(s32 value);
extern void fn_80074188(u32 x, u32 y, u32 w, u32 h);
extern void fn_8007423C(u32 x, u32 y, u32 w, u32 h);
extern void fn_800743C4(s32 w, u32 h);
extern void fn_1_3308(void);
extern void fn_1_4A00(s32 arg0, s32 arg1, u32 arg2);
extern s32 fn_1_4C10(void);
extern void fn_1_49410(void);
extern void fn_1_494DC(s16 size);
extern void fn_1_49514(ProgColor *color);
extern void fn_1_4954C(f32 value);
extern void fn_1_495B0(u32 flags);
extern void fn_1_495C8(u8 value);
extern void fn_1_4965C(u8 value);
extern void fn_1_496FC(f32 x, f32 y);
#if VERSION == VERSION_PAL
extern u32 OSGetEuRgb60Mode(void);
extern void OSSetEuRgb60Mode(u32 mode);
extern f32 GXGetYScaleFactor(u16 efbHeight, u16 xfbHeight);
extern u32 GXSetDispCopyYScale(f32 vscale);
extern GXRenderModeObj GXPal528IntDf;
extern GXRenderModeObj GXEurgb60Hz480IntDf;
extern u32 savedEuRgb60Mode;
extern void fn_1_4955C(f32 x, f32 y);
extern void fn_1_49590(f32 value);
extern void fn_1_4AE0C(const char *format, ...);
#endif
extern void fn_1_4A0D8(const char *text);
extern void fn_1_4AF10(const char *text);
extern void fn_1_549F4(void *mtx, void *pos, f32 arg2, f32 arg3, f32 arg4, f32 arg5);
extern void fn_1_54DCC(u8 *buf);
extern void fn_1_A9868(void);
extern void fn_1_A9A28(int x0, int y0, int x1, int y1, ProgColor *color);
extern void fn_1_AA538(void);

extern f32 fn_1_A6FE8(void);
extern void fn_1_A7024(f32 fovy, f32 aspect, f32 near, f32 far);
extern void fn_1_A714C(f32 *fovy, f32 *aspect, f32 *near, f32 *far);

void fn_1_A5F44(void);
s32 fn_1_A6480(void);
void fn_1_A6870(u32 *mode);

#if VERSION == VERSION_PAL
u8 tv_mode_language = 0; /* the language the question started in */
#endif
u32 lbl_1_bss_6F5F0;
#if VERSION != VERSION_JPN
u32 lbl_1_bss_6F5F4;
#endif
s32 lbl_1_bss_6F600;
#if VERSION == VERSION_PAL
TvMode rgn_lbl_1_bss_7031C;

/* The 50/60 Hz question, by message and language. */
static char *s_tv_mode_text[4][6] = {
    {
        "This version is compatible with 60Hz mode.\nPlease select mode.\n\nIf your television does not display\ncorrectly in 60Hz mode,\nplease select 50Hz mode.\n",
        "Diese Version unterst\374tzt den 60Hz-Modus.\nBitte einen Modus w\344hlen.\nWenn dein Fernseher kein akzeptables\nBild im 60Hz-Modus anzeigt,\nwechsle bitte in den 50Hz-Modus.",
        "Cette version est compatible avec le mode 60 Hz.\nVeuillez choisir un mode.\nSi votre t\351l\351viseur n'affiche\npas correctement le mode 60 Hz,\nchoisissez le mode 50 Hz.",
        "Este juego es compatible con el modo 60 Hz.\n\277Quieres verlo en ese modo?\nSi tu televisor no reproduce\ncorrectamente el modo 60 Hz,\nselecciona el modo 50 Hz.",
        "Questa versione pu\362 essere visualizzata in modalit\340 60Hz.\nSe il televisore non dovesse\nvisualizzare correttamente la modalit\340 60Hz,\nseleziona la modalit\340 50Hz.",
        "\202\261\202\314\203Q\201[\203\200\202\31560Hz\203\202\201[\203h\202\311\221\316\211\236\202\265\202\304\202\242\202\334\202\267\201B\n\203\202\201[\203h\202\360\221I\221\360\202\265\202\304\211\272\202\263\202\242\201B\n\n\203e\203\214\203r\202\311\202\346\202\301\202\304\202\31560Hz\203\202\201[\203h\202\305\220\263\217\355\202\311\216\312\202\347\202\310\202\242\217\352\215\207\202\252\202\240\202\350\202\334\202\267\201B\202\273\202\314\217\352\215\207\202\31550Hz\203\202\201[\203h\202\360\221I\221\360\202\265\202\304\211\272\202\263\202\242\n",
    },
    {
        "60Hz mode",
        "60Hz-Modus",
        "Mode 60 Hz",
        "Modo 60 Hz",
        "Modalit\340 60Hz",
        "60Hz\203\202\201[\203h",
    },
    {
        "50Hz mode",
        "50Hz-Modus",
        "Mode 50 Hz",
        "Modo 50 Hz",
        "Modalit\340 50Hz",
        "50Hz\203\202\201[\203h",
    },
    {
        "Screen display has been set to %dHz mode.\n",
        "Die Bildschirmdarstellung erfolgt im %dHz-Modus.\n",
        "L'affichage est en mode %d Hz.\n",
        "La pantalla se ha configurado en modo %d Hz.\n",
        "Visualizzazione impostata a %dHz.\n",
        "\211\346\226\312\225\\\216\246\203\202\201[\203h\202\315%dHz\203\202\201[\203h\202\311\203Z\203b\203g\202\263\202\352\202\334\202\265\202\275\201B\n",
    },
};
#endif
static ProgScan lbl_1_bss_6F5F8;
ProgScan *lbl_1_data_341B8 = &lbl_1_bss_6F5F8;

u16 fn_1_A5D88(void) {
    return lbl_801A6CF4->fbWidth;
}

u16 fn_1_A5D9C(void) {
    return lbl_801A6CF4->efbHeight;
}

u16 fn_1_A5DB0(void) {
#if VERSION == VERSION_PAL
    return 448;
#else
    return lbl_801A6CF4->xfbHeight;
#endif
}

// Return whether relocation processing is in one of the active states.
s8 fn_1_A5DC4(void) {
    if ((s32)lbl_1_bss_6F5F0 == 1 || (s32)lbl_1_bss_6F5F0 == 2) {
        return 1;
    }
    return 0;
}

void fn_1_A5DEC(void) {
    u32 ticks;
    u32 start;

    if (VIGetDTVStatus() != 0) {
        fn_1_3308();
        start = OSGetTick();
        do {
            ticks = (OS_BUS_CLOCK >> 2) / 1000;
        } while (((OSGetTick() / ticks) - (start / ticks)) < 500);
        fn_1_3308();
        if (PAD_BIT(lbl_1_bss_9F8[0].held.buttons, 9) || PAD_BIT(lbl_1_bss_9F8[1].held.buttons, 9) ||
            PAD_BIT(lbl_1_bss_9F8[2].held.buttons, 9) || PAD_BIT(lbl_1_bss_9F8[3].held.buttons, 9) ||
            OSGetProgressiveMode() != 0) {
            lbl_1_data_341B8->enabled = 1;
            return;
        }
        lbl_1_data_341B8->enabled = 0;
        return;
    }
    lbl_1_data_341B8->enabled = 0;
}

void fn_1_A5EFC(void) {
#if VERSION != VERSION_PAL
    lbl_1_bss_6F5F0 = 0;
    if ((s32)lbl_1_data_341B8->enabled != 0) {
        lbl_1_data_341B8->state = 0;
        lbl_1_data_341B8->progressive = 1;
        lbl_1_data_341B8->timer = 600;
    }
#endif
}

#if VERSION == VERSION_JPN
static char s_display_in[] = "\203v\203\215\203O\203\214\203b\203V\203u\203\202\201[\203h\202\305";
static char s_prog_question[] = "\225\\[\202\320\202\345\202\244]\216\246[\202\266]\202\265\202\334\202\267\202\251\201H";
static char s_yes[] = "\202\315\202\242";
static char s_no[] = "\202\242\202\242\202\246";
static char s_cursor_yes[] = "[\201@\201@]";
static char s_cursor_no[] = "[\201@\201@\201@]";
static char s_set_to[] = "\211\346[\202\252]\226\312[\202\337\202\361 ]\225\\[\202\320\202\345\202\244]\216\246[\202\266]\203\202\201[\203h\202\315";
static char s_prog_mode[] = "\203v\203\215\203O\203\214\203b\203V\203u\203\202\201[\203h\202\311";
static char s_interlace[] = "\203C\203\223\203^\201[\203\214\201[\203X\203\202\201[\203h\202\311";
static char s_was_set[] = "\203Z\203b\203g\202\263\202\352\202\334\202\265\202\275\201B";
/* The English wording: in the retail data, but nothing shows it. */
static char s_display_in_english[] = "Would you like to display in";
static char s_prog_question_english[] = "progressive scan mode?";
static char s_yes_english[] = "Yes";
static char s_no_english[] = "No";
static char s_cursor_yes_english[] = "<     >";
static char s_cursor_no_english[] = "<    >";
static char s_set_to_english[] = "Screen display has been set to";
static char s_prog_mode_english[] = "progressive scan mode.";
static char s_interlace_english[] = "interlace mode.";

void fn_1_A5F44(void) {
    ProgColor color;

    fn_1_49410();
    fn_1_494DC(42);
    fn_1_495B0(0x80000000);
    fn_1_4965C(0);
    color = (ProgColor){0xFF, 0xFF, 0xFF, 0x00};
    fn_1_49514(&color);
    fn_1_4954C(0.1f);
    fn_1_495C8(9);
    switch (lbl_1_data_341B8->state) {
    case 0:
        fn_1_496FC(320.0f, 184.0f);
        fn_1_4AF10(s_display_in);
        fn_1_496FC(320.0f, 221.0f);
        fn_1_4AF10(s_prog_question);
        fn_1_496FC(256.0f, 258.0f);
        fn_1_4AF10(s_yes);
        if ((s32)lbl_1_data_341B8->progressive == 1) {
            fn_1_496FC(256.0f, 258.0f);
            fn_1_4A0D8(s_cursor_yes);
        }
        fn_1_496FC(384.0f, 258.0f);
        fn_1_4AF10(s_no);
        if ((s32)lbl_1_data_341B8->progressive != 1) {
            fn_1_496FC(384.0f, 258.0f);
            fn_1_4A0D8(s_cursor_no);
        }
        break;
    case 4:
        fn_1_496FC(320.0f, 184.0f);
        fn_1_4AF10(s_set_to);
        fn_1_496FC(320.0f, 258.0f);
        fn_1_4AF10(s_was_set);
        fn_1_496FC(320.0f, 221.0f);
        if ((s32)lbl_1_data_341B8->progressive == 1) {
            fn_1_4AF10(s_prog_mode);
        } else {
            fn_1_4AF10(s_interlace);
        }
        break;
    case 1:
        return;
    }
}
#else
void fn_1_A5F44(void) {
#if VERSION == VERSION_PAL
    char *displayIn[6] = {
        "Would you like to display in",
        "Soll die Darstellung auf Progessive Scan",
        "Voulez-vous afficher l'image",
        "\277Deseas activar al modo",
        "Visualizzare in modalit\340",
        "\203v\203\215\203O\203\214\203b\203V\203u\203\202\201[\203h\202\305",
    };
    char *progQuestion[6] = {
        "Progressive Scan Mode?",
        "(Vollbild) umgeschaltet werden?",
        "en mode progressif?",
        "de escaneo progresivo?",
        "scansione progressiva?",
        "\225\\[\202\320\202\345\202\244]\216\246[\202\266]\202\265\202\334\202\267\202\251\201H",
    };
    char *yes[6] = {
        "YES",
        "JA",
        "OUI",
        "S\315",
        "S\354",
        "\202\315\202\242",
    };
    char *no[6] = {
        "NO",
        "NO",
        "NEIN",
        "NON",
        "NO",
        "\202\242\202\242\202\246",
    };
    char *cursorYes[6] = {
        "<      >",
        "<    >",
        "<      >",
        "<    >",
        "<    >",
        "[\201@\201@]",
    };
    char *cursorNo[6] = {
        "<    >",
        "<    >",
        "<        >",
        "<      >",
        "<    >",
        "[\201@\201@\201@]",
    };
    char *setTo[6] = {
        "",
        "",
        "",
        "",
        "",
        "\211\346[\202\252]\226\312[\202\337\202\361 ]\225\\[\202\320\202\345\202\244]\216\246[\202\266]\203\202\201[\203h\202\315",
    };
    char *progMode[6] = {
        "Screen display has been set to",
        "Der Progressuve Scan",
        "Le mode progressif est activ\351.",
        "Se ha activado el modo",
        "La modalit\340 a scansione",
        "\203v\203\215\203O\203\214\203b\203V\203u\203\202\201[\203h\202\311",
    };
    char *progMode2[6] = {
        "Progressive Scan Mode.",
        "(Vollbild-)Modus wurde eingeschaltet.",
        "",
        "de escaneo progresivo.",
        "progressiva \350 stata attivata.",
        "",
    };
    char *interlace[6] = {
        "Screen display has been set to",
        "Die Bildschirmdarstellung",
        "Le mode progressif est d\351sactiv\351.",
        "Se ha activado el modo entrelazado.",
        "La modalit\340 a scansione",
        "\203C\203\223\203^\201[\203\214\201[\203X\203\202\201[\203h\202\311",
    };
    char *interlace2[6] = {
        "Interlace Mode.",
        "erfolgt im 50 Hz-Modus.",
        "",
        "",
        "progressiva \350 stata disattivata.",
        "",
    };
    char *wasSet[6] = {
        "",
        "",
        "",
        "",
        "",
        "\203Z\203b\203g\202\263\202\352\202\334\202\265\202\275\201B",
    };
#else
    char *displayIn[6] = {"Would you like to display in", "", "", "", "",
                          "\203v\203\215\203O\203\214\203b\203V\203u\203\202\201[\203h\202\305"};
    char *progQuestion[6] = {"Progressive Scan Mode?", "", "", "", "",
                             "\225\\[\202\320\202\345\202\244]\216\246[\202\266]\202\265\202\334\202\267\202\251\201H"};
    char *yes[6] = {"YES", "", "", "", "", "\202\315\202\242"};
    char *no[6] = {"NO", "", "", "", "", "\202\242\202\242\202\246"};
    char *cursorYes[6] = {"<     >", "", "", "", "", "[\201@\201@]"};
    char *cursorNo[6] = {"<    >", "", "", "", "", "[\201@\201@\201@]"};
    char *setTo[6] = {"Screen display has been set to", "", "", "", "",
                      "\211\346[\202\252]\226\312[\202\337\202\361 ]\225\\[\202\320\202\345\202\244]\216\246[\202\266]\203\202\201[\203h\202\315"};
    char *progMode[6] = {"Progressive Scan Mode.", "", "", "", "",
                         "\203v\203\215\203O\203\214\203b\203V\203u\203\202\201[\203h\202\311"};
    char *interlace[6] = {"Interlace Mode.", "", "", "", "",
                          "\203C\203\223\203^\201[\203\214\201[\203X\203\202\201[\203h\202\311"};
    char *wasSet[6] = {"", "", "", "", "", "\203Z\203b\203g\202\263\202\352\202\334\202\265\202\275\201B"};
#endif
    ProgColor color;

    fn_1_49410();
    fn_1_494DC(42);
    fn_1_495B0(0x80000000);
    fn_1_4965C(0);
    color = (ProgColor){0xFF, 0xFF, 0xFF, 0x00};
    fn_1_49514(&color);
#if VERSION == VERSION_PAL
    fn_1_49590(0.5f);
#endif
    fn_1_4954C(0.1f);
    fn_1_495C8(9);
    switch (lbl_1_data_341B8->state) {
    case 0:
    case 5:
        fn_1_496FC(320.0f, 184.0f);
        fn_1_4AF10(displayIn[lbl_801A66B4]);
        fn_1_496FC(320.0f, 221.0f);
        fn_1_4AF10(progQuestion[lbl_801A66B4]);
        fn_1_496FC(256.0f, 258.0f);
        fn_1_4AF10(yes[lbl_801A66B4]);
        if ((s32)lbl_1_data_341B8->progressive == 1 && lbl_1_data_341B8->state != 5) {
            fn_1_496FC(256.0f, 258.0f);
            fn_1_4A0D8(cursorYes[lbl_801A66B4]);
        }
        fn_1_496FC(384.0f, 258.0f);
        fn_1_4AF10(no[lbl_801A66B4]);
        if ((s32)lbl_1_data_341B8->progressive != 1 && lbl_1_data_341B8->state != 5) {
            fn_1_496FC(384.0f, 258.0f);
            fn_1_4A0D8(cursorNo[lbl_801A66B4]);
        }
        break;
    case 4:
        fn_1_496FC(320.0f, 184.0f);
        fn_1_4AF10(setTo[lbl_801A66B4]);
        fn_1_496FC(320.0f, 221.0f);
        if ((s32)lbl_1_data_341B8->progressive == 1) {
            fn_1_4AF10(progMode[lbl_801A66B4]);
#if VERSION == VERSION_PAL
            fn_1_4AF10(progMode2[lbl_801A66B4]);
#endif
        } else {
            fn_1_4AF10(interlace[lbl_801A66B4]);
#if VERSION == VERSION_PAL
            fn_1_4AF10(interlace2[lbl_801A66B4]);
#endif
        }
        if (lbl_801A66B4 != 5) {
            fn_1_496FC(320.0f, 258.0f);
            fn_1_4AF10(wasSet[lbl_801A66B4]);
        }
        break;
    case 1:
        return;
    }
}
#endif

s32 fn_1_A6480(void) {
    s32 buttonA;
#if VERSION == VERSION_JPN /* Japan's code keeps start and buttonB in each other's registers */
    s32 start;
    s32 buttonB;
#else
    s32 buttonB;
    s32 start;
#endif

    buttonA = 1;
    if (!PAD_BIT(lbl_1_bss_D58.down, 0) && !PAD_BIT(lbl_1_bss_D58.unk_A, 0)) {
        buttonA = 0;
    }
    buttonB = 1;
    if (!PAD_BIT(lbl_1_bss_D58.down, 1) && !PAD_BIT(lbl_1_bss_D58.unk_A, 1)) {
        buttonB = 0;
    }
    start = PAD_BIT(lbl_1_bss_D58.down, 8);
    switch (lbl_1_data_341B8->state) {
    case 0:
#if VERSION != VERSION_JPN
        fn_8006CE1C(0.0f);
#endif
        if (((u32)PPC_CNTLZW(((-2147483647 - 1) - OSGetResetCode())) >> 5) != 0) {
            lbl_1_data_341B8->state = 2;
        } else {
            if (buttonA != 0) {
                lbl_1_data_341B8->progressive = 1;
            } else if (buttonB != 0) {
                lbl_1_data_341B8->progressive = 0;
            }
            if ((--lbl_1_data_341B8->timer) <= 0 || start != 0) {
                lbl_1_data_341B8->state = 2;
            }
        }
        break;
    case 2:
        if ((s32)lbl_1_data_341B8->progressive == 1) {
            lbl_1_data_341B8->timer = 100;
            OSSetProgressiveMode(1);
        } else {
            lbl_1_data_341B8->timer = 1;
            OSSetProgressiveMode(0);
        }
        lbl_1_data_341B8->state = 3;
        break;
    case 3:
        if (--lbl_1_data_341B8->timer <= 0) {
            lbl_1_data_341B8->state = 4;
            lbl_1_data_341B8->timer = 300;
        } else if (lbl_1_data_341B8->timer == 70) {
            fn_80070620(1);
        }
        break;
    case 4:
        if ((--lbl_1_data_341B8->timer) <= 0 || start != 0) {
            return 1;
        }
        break;
#if VERSION != VERSION_JPN
    case 5:
        if (fn_1_4C10() == 0) {
            lbl_1_data_341B8->state = 0;
            lbl_1_data_341B8->progressive = 1;
            lbl_1_data_341B8->timer = 600;
        }
        break;
#endif
    }
    return 0;
}

#if VERSION == VERSION_PAL
/* PAL does not ask for progressive scan. */
s32 fn_1_A66FC(s32 value) {
    return 1;
}
#else
// Records the reset state and performs the appropriate relocation startup or recovery.
s32 fn_1_A66FC(s32 value) {
    s32 result;

#if VERSION != VERSION_JPN
    lbl_1_bss_6F5F4 = value;
#endif
    if (((u32)PPC_CNTLZW(((-2147483647 - 1) - OSGetResetCode())) >> 5) != 0) {
        if (OSGetProgressiveMode() != 0) {
            result = 1;
        } else {
            OSSetProgressiveMode(0);
            lbl_1_data_341B8->enabled = 0;
            result = 1;
        }
        if (lbl_801A66B0[3] != 0) {
            lbl_1_bss_6F5F0 = 1;
            fn_1_A6870(&lbl_1_bss_6F5F0);
        }
    } else if ((s32)lbl_1_data_341B8->enabled != 0) {
        fn_1_A5F44();
        result = fn_1_A6480();
    } else {
        OSSetProgressiveMode(0);
        lbl_1_data_341B8->enabled = 0;
        result = 1;
    }
    return result;
}
#endif

void fn_1_A67E8(void) {
    s32 mode;
    s32 next;

    next = lbl_1_bss_6F5F0 + 1;
    if (next > 3) {
        mode = 0;
    } else {
        mode = 3;
        if (next >= 0) {
            mode = next;
        }
    }
    lbl_1_bss_6F5F0 = mode;
    fn_1_A6870(&lbl_1_bss_6F5F0);
}

void fn_1_A6840(u32 value) {
    u32 *value_ptr;

    value_ptr = &lbl_1_bss_6F5F0;
    *value_ptr = value & 0xff;
    fn_1_A6870(value_ptr);
}

#if VERSION == VERSION_PAL
/* Sets up the framebuffer size of the display mode. */
static inline void set_overscan(u32 *mode) {
    switch (*mode) {
    case 0:
    case 1:
        GXAdjustForOverscan(lbl_801A6CF4, &lbl_8019E150, 0, 16);
        break;
    case 2:
        lbl_801A6CF4->xfbHeight = 360;
        lbl_801A6CF4->viHeight = 360;
        lbl_801A6CF4->viXOrigin = 40;
        lbl_801A6CF4->viYOrigin = 60;
        GXAdjustForOverscan(lbl_801A6CF4, &lbl_8019E150, 0, 12);
        break;
    case 3:
        GXAdjustForOverscan(lbl_801A6CF4, &lbl_8019E150, 0, 0);
        break;
    }
}
#endif

void fn_1_A6870(u32 *mode) {
    GXRenderModeObj *rmode;
    s32 tv;
    s8 flag;
    struct {
        u8 unk_0[0x6c];
        f32 unk_6c[6];
    } loc_18;
    f32 loc_14;
    f32 loc_10;
    f32 loc_C;
    f32 loc_8;

#if VERSION == VERSION_PAL
    switch (VIGetTvFormat()) {
    case 0:
        lbl_801A6CF4 = OSGetProgressiveMode() != 0 ? &GXNtsc480Prog : &GXNtsc480IntDf;
        set_overscan(mode);
        break;
    case 2:
        lbl_801A6CF4 = &GXMpal480IntDf;
        set_overscan(mode);
        break;
    case 1:
    case 5:
        if (OSGetEuRgb60Mode() == 1) {
            lbl_801A6CF4 = &GXEurgb60Hz480IntDf;
            set_overscan(mode);
        } else {
            lbl_801A6CF4 = &GXPal528IntDf;
            GXAdjustForOverscan(lbl_801A6CF4, &lbl_8019E150, 0, 0);
            lbl_8019E150.efbHeight = 448;
        }
        break;
    default:
        OSPanic("prog.c", 650, "init_system: invalid TV format\n");
        break;
    }
    lbl_801A6CF4 = &lbl_8019E150;
#else
    switch (VIGetTvFormat()) {
    case 0:
        if (OSGetProgressiveMode() != 0) {
            *lbl_801A6CF4 = GXNtsc480Prog;
        } else {
            *lbl_801A6CF4 = GXNtsc480IntDf;
        }
        break;
    case 1:
        *lbl_801A6CF4 = GXPal528IntDf;
        break;
    case 2:
        *lbl_801A6CF4 = GXMpal480IntDf;
        break;
    default:
        OSPanic("prog.c", VERSION_SELECT(557, 0, 573), "init_system: invalid TV format\n");
        break;
    }

    switch (*mode) {
    case 0:
        GXAdjustForOverscan(lbl_801A6CF4, &lbl_8019E150, 0, 16);
        lbl_801A6CF4 = &lbl_8019E150;
        VIConfigure(&lbl_8019E150);
        VIWaitForRetrace();
        VIWaitForRetrace();
        VIFlush();
        *mode = 0;
        break;
    case 1:
        GXAdjustForOverscan(lbl_801A6CF4, &lbl_8019E150, 0, 16);
        lbl_801A6CF4 = &lbl_8019E150;
        VIConfigure(&lbl_8019E150);
        VIWaitForRetrace();
        VIWaitForRetrace();
        VIFlush();
        *mode = 1;
        break;
    case 2:
        lbl_801A6CF4->xfbHeight = 360;
        lbl_801A6CF4->viHeight = 360;
        lbl_801A6CF4->viXOrigin = 40;
        lbl_801A6CF4->viYOrigin = 60;
        GXAdjustForOverscan(lbl_801A6CF4, &lbl_8019E150, 0, 12);
        lbl_801A6CF4 = &lbl_8019E150;
        VIConfigure(&lbl_8019E150);
        VIWaitForRetrace();
        VIWaitForRetrace();
        VIFlush();
        *mode = 2;
        break;
    case 3:
        GXAdjustForOverscan(lbl_801A6CF4, &lbl_8019E150, 0, 0);
        lbl_801A6CF4 = &lbl_8019E150;
        VIConfigure(&lbl_8019E150);
        VIWaitForRetrace();
        VIWaitForRetrace();
        VIFlush();
        *mode = 3;
        break;
    }
#endif

    fn_8007423C(0, 0, lbl_801A6CF4->fbWidth, lbl_801A6CF4->efbHeight);
    fn_800743C4(lbl_801A6CF4->fbWidth, lbl_801A6CF4->xfbHeight);
#if VERSION == VERSION_PAL
    GXSetDispCopyYScale(GXGetYScaleFactor(lbl_801A6CF4->efbHeight, lbl_801A6CF4->xfbHeight));
#endif
    GXCopyDisp((void *)lbl_801A6D30->frameBuffers[0], 1);
    GXCopyDisp((void *)lbl_801A6D30->frameBuffers[1], 0);
    GXCopyDisp((void *)lbl_801A6D30->frameBuffers[0], 0);
#if VERSION == VERSION_PAL
    VIConfigure(lbl_801A6CF4);
    VIWaitForRetrace();
    VIWaitForRetrace();
    VIFlush();
#endif

    fn_1_54DCC(loc_18.unk_0);
    fn_1_549F4(loc_18.unk_0, loc_18.unk_6c, loc_18.unk_6c[2], fn_1_A6FE8(), loc_18.unk_6c[4], loc_18.unk_6c[5]);
    fn_1_A714C(&loc_14, &loc_10, &loc_C, &loc_8);
    fn_1_A7024(loc_14, fn_1_A6FE8(), loc_C, loc_8);

    rmode = lbl_801A6CF4;
    GXSetViewport(0.0f, 0.0f, rmode->fbWidth, rmode->efbHeight, 0.0f, 1.0f);
    fn_80074188(0, 0, lbl_801A6CF4->fbWidth, lbl_801A6CF4->efbHeight);
    GXSetCopyFilter(lbl_801A6CF4->aa, lbl_801A6CF4->sample_pattern[0], 1, lbl_801A6CF4->vfilter);

    tv = lbl_1_bss_6F5F0;
    if (tv == 1 || tv == 2) {
        flag = 1;
    } else {
        flag = 0;
    }
    if (flag) {
        lbl_801A66B0[3] = 1;
    } else {
        lbl_801A66B0[3] = 0;
    }
}

void fn_1_A6E68(void) {
#if VERSION != VERSION_PAL
    if (448.0f == lbl_801A6CF4->xfbHeight)
#endif
    {
        fn_1_A9868();
        {
            ProgColor color = {0xFF, 0x00, 0x00, 0xFF};
            fn_1_A9A28(0, 25, 640, 25, &color);
        }
        {
            ProgColor color = {0xFF, 0x00, 0x00, 0xFF};
            fn_1_A9A28(0, 454, 640, 454, &color);
        }
        fn_1_AA538();
    }
}

u32 *fn_1_A6F10(void) {
    return &lbl_1_bss_6F5F0;
}

u32 fn_1_A6F1C(void) {
    return lbl_1_bss_6F5F0;
}

#if VERSION != VERSION_JPN
s32 fn_1_A6F2C(void) {
    s32 result = 0;
    s8 state;

    if (lbl_1_bss_962 == 0x99) {
        state = lbl_1_data_341B8->state;
        if (state == 0 || state == 5) {
            result = 1;
        }
    }

    return result;
}

s32 fn_1_A6F6C(void) {
    s32 result = 0;

    if (lbl_1_bss_962 == 0x99) {
        if (lbl_1_data_341B8->state == 5) {
            result = 1;
        }
    }

    return result;
}

void fn_1_A6FA0(void) {
    fn_1_4A00(0, 0x3c, lbl_1_bss_6F5F4);
    lbl_1_data_341B8->state = 5;
}
#endif

#if VERSION == VERSION_PAL
static char *tv_mode_text(s16 message, s16 language);

/* Starts the 50/60 Hz question. */
void rgn_fn_1_A721C(void) {
    rgn_lbl_1_bss_7031C.use60 = savedEuRgb60Mode != 0;
    rgn_lbl_1_bss_7031C.timer = 0;
    rgn_lbl_1_bss_7031C.state = 0;
    OSSetEuRgb60Mode(0);
    fn_1_A6870(&lbl_1_bss_6F5F0);
    tv_mode_language = lbl_801A66B4;
}

/* The 50/60 Hz question: returns 1 when it is over. */
s16 rgn_fn_1_A728C(void) {
    s16 move = 0;
    s32 answer;
    s32 rate;
    ProgColor color;

    fn_1_49410();
    fn_1_494DC(42);
    fn_1_495B0(0x80000000);
    fn_1_4965C(0);
    fn_1_495C8(9);
    color = (ProgColor){0xFF, 0xFF, 0xFF, 0x00};
    fn_1_49514(&color);
    fn_1_4954C(0.1f);
    fn_1_49590(0.5f);
    switch (rgn_lbl_1_bss_7031C.state) {
    case 0:
        fn_1_496FC(320.0f, 240.0f);
        fn_1_4955C(0.75f, 0.75f);
        fn_1_4AE0C(tv_mode_text(0, tv_mode_language));
        fn_1_496FC(600.0f, 120.0f);
        fn_1_4955C(1.25f, 1.25f);
        fn_1_4AE0C("%d\n", (600 - rgn_lbl_1_bss_7031C.timer) / 60 + 1);
        fn_1_4955C(1.0f, 1.0f);
        if (rgn_lbl_1_bss_7031C.use60) {
            ProgColor color = {0xF0, 0xF0, 0x00, 0x00};
            fn_1_49514(&color);
        } else {
            ProgColor color = {0x80, 0x80, 0x80, 0x00};
            fn_1_49514(&color);
        }
        fn_1_496FC(160.0f, 360.0f);
        fn_1_4AE0C("%s", tv_mode_text(1, tv_mode_language));
        if (!rgn_lbl_1_bss_7031C.use60) {
            ProgColor color = {0xF0, 0xF0, 0x00, 0x00};
            fn_1_49514(&color);
        } else {
            ProgColor color = {0x80, 0x80, 0x80, 0x00};
            fn_1_49514(&color);
        }
        fn_1_496FC(480.0f, 360.0f);
        fn_1_4AE0C("%s", tv_mode_text(2, tv_mode_language));
        if (PAD_BIT(lbl_1_bss_D58.down, 0) || PAD_BIT(lbl_1_bss_D58.unk_A, 0)) {
            move = 1;
        }
        if (PAD_BIT(lbl_1_bss_D58.down, 1) || PAD_BIT(lbl_1_bss_D58.unk_A, 1)) {
            move--;
        }
        answer = rgn_lbl_1_bss_7031C.use60 + move;
        rgn_lbl_1_bss_7031C.use60 = answer < 0 ? 0 : answer > 1 ? 1 : answer;
        if (rgn_lbl_1_bss_7031C.timer > 600 || (rgn_lbl_1_bss_7031C.timer > 60 && PAD_BIT(lbl_1_bss_D58.down, 8))) {
            rgn_lbl_1_bss_7031C.state = 1;
            rgn_lbl_1_bss_7031C.timer = 0;
        }
        break;
    case 1:
        fn_1_496FC(320.0f, 240.0f);
        fn_1_4955C(0.75f, 0.75f);
        rate = rgn_lbl_1_bss_7031C.use60 ? 60 : 50;
        fn_1_4AE0C(tv_mode_text(3, tv_mode_language), rate);
        if (rgn_lbl_1_bss_7031C.timer > 180 || (rgn_lbl_1_bss_7031C.timer > 60 && PAD_BIT(lbl_1_bss_D58.down, 8))) {
            rgn_lbl_1_bss_7031C.state = 2;
            if (rgn_lbl_1_bss_7031C.use60) {
                OSSetEuRgb60Mode(1);
            } else {
                OSSetEuRgb60Mode(0);
            }
            fn_1_A6870(&lbl_1_bss_6F5F0);
        }
        break;
    case 2:
        return 1;
    }
    rgn_lbl_1_bss_7031C.timer++;
    return 0;
}

static char *tv_mode_text(s16 message, s16 language) {
    return s_tv_mode_text[message][language];
}
#endif
