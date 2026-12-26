/* Screen mode, and the question about progressive scan or 60 Hz at the start. */
#include "game/sprite_flags.h"
#include "rel/main_rel/frustum_api.h"
#include "dolphin/os/OSRtc.h"
#include "dolphin/gx/GXInternal.h"
#include "dol/lg.h"
#include "dol/av.h"
#include "rel/main_rel/_prolog_b_api.h"
#include "rel/main_rel/driver_b_api.h"
#include "dolphin/os.h"
#include "minmax.h"
#include "dolphin/gx/GXStruct.h"
#include "types.h"
#include "rel/main_rel/heap.h"
#include "dolphin/gx/GXFunc.h"
#include "dolphin/vi.h"
#include "dol/gxutil.h"
#include "font.h"
#include "dolphin/os/OSError.h"
#include "version.h"
#include "dol/av_display.h"
#include "game/pad.h"
#include "ppc_intrinsics.h"
#include "dolphin/hw_regs.h"
#include "dolphin/os/OSTime.h"
#include "dol/gx_tables.h"
#include "game/language.h"
#if VERSION == VERSION_PAL
#include "game/tv_mode.h"
#endif

#include "game/main_rel/prog_types.h"

/* A color. */

#include "game/game_main.h"
#include "game/mode.h"
#include "game/pad_state.h"


#include "rel/main_rel/task_manager.h"
#include "dol/gx_state_cache.h"
#include "font_color.h"
#include "rel/main_rel/perspective.h"
#include "rel/main_rel/screen.h"
#if VERSION == VERSION_PAL
extern GXRenderModeObj GXPal528IntDf;
extern GXRenderModeObj GXEurgb60Hz480IntDf;
#endif

/* prog_question->state */
#define PROG_ASK 0
#define PROG_NOTHING 1  /* draws nothing; nothing sets it */
#define PROG_ANSWERED 2
#define PROG_SWITCH 3  /* the screen changes its mode */
#define PROG_SHOW_ANSWER 4
#define PROG_RESTART 5  /* the title asks again after a fade */

/* tv_mode_question.state (PAL) */

void prog_draw_question(void);
s32 prog_step_question(void);
void screen_apply_mode(u32 *mode);

#if VERSION == VERSION_PAL
u8 tv_mode_language = 0; /* the language the question started in */
#endif
u32 screen_mode;
#if VERSION != VERSION_JPN
TaskManager *prog_question_fade_arg; /* the title scene's task manager */
#endif
s32 screen_show_border_lines;
#if VERSION == VERSION_PAL
TvMode tv_mode_question;

/* The 50/60 Hz question, by message and language. */
static char *s_tv_mode_text[4][6] = {
    {
        "This version is compatible with 60Hz mode.\nPlease select mode.\n\nIf your television does not display\n"
        "correctly in 60Hz mode,\nplease select 50Hz mode.\n",
        "Diese Version unterst\374tzt den 60Hz-Modus.\nBitte einen Modus w\344hlen.\n"
        "Wenn dein Fernseher kein akzeptables\nBild im 60Hz-Modus anzeigt,\nwechsle bitte in den 50Hz-Modus.",
        "Cette version est compatible avec le mode 60 Hz.\nVeuillez choisir un mode.\n"
        "Si votre t\351l\351viseur n'affiche\npas correctement le mode 60 Hz,\nchoisissez le mode 50 Hz.",
        "Este juego es compatible con el modo 60 Hz.\n\277Quieres verlo en ese modo?\nSi tu televisor no reproduce\n"
        "correctamente el modo 60 Hz,\nselecciona el modo 50 Hz.",
        "Questa versione pu\362 essere visualizzata in modalit\340 60Hz.\nSe il televisore non dovesse\n"
        "visualizzare correttamente la modalit\340 60Hz,\nseleziona la modalit\340 50Hz.",
        "\202\261\202\314\203Q\201[\203\200\202\31560Hz\203\202\201[\203h\202\311\221\316\211\236\202\265\202\304\202\242\202\334\202\267\201B\n"
        "\203\202\201[\203h\202\360\221I\221\360\202\265\202\304\211\272\202\263\202\242\201B\n\n"
        "\203e\203\214\203r\202\311\202\346\202\301\202\304\202\31560Hz\203\202\201[\203h\202\305\220\263\217\355\202\311\216\312\202\347\202\310\202\242\217\352\215\207\202\252\202\240\202\350\202\334\202\267\201B\202\273\202\314\217\352\215\207\202\31550Hz\203\202\201[\203h\202\360\221I\221\360\202\265\202\304\211\272\202\263\202\242\n",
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
static ProgScan prog_question_state;
ProgScan *prog_question = &prog_question_state;

u16 screen_get_fb_width(void) {
    return av_system_render_mode_ptr->fbWidth;
}

u16 screen_get_efb_height(void) {
    return av_system_render_mode_ptr->efbHeight;
}

u16 screen_get_xfb_height(void) {
#if VERSION == VERSION_PAL
    return 448;
#else
    return av_system_render_mode_ptr->xfbHeight;
#endif
}

// Return 1 when the screen mode is wide.
s8 screen_is_wide(void) {
    if ((s32)screen_mode == SCREEN_WIDE || (s32)screen_mode == SCREEN_LETTERBOX) {
        return 1;
    }
    return 0;
}

void prog_init_question(void) {
    u32 ticks;
    u32 start;

    if (VIGetDTVStatus() != 0) {
        pad_update();
        start = OSGetTick();
        do {
            ticks = (OS_BUS_CLOCK >> 2) / 1000;
        } while (((OSGetTick() / ticks) - (start / ticks)) < 500);
        pad_update();
        if (PAD_BIT(pad_buttons[0].held.buttons, PAD_B) || PAD_BIT(pad_buttons[1].held.buttons, PAD_B) ||
            PAD_BIT(pad_buttons[2].held.buttons, PAD_B) || PAD_BIT(pad_buttons[3].held.buttons, PAD_B) ||
            OSGetProgressiveMode() != 0) {
            prog_question->enabled = 1;
            return;
        }
        prog_question->enabled = 0;
        return;
    }
    prog_question->enabled = 0;
}

void prog_start_question(void) {
#if VERSION != VERSION_PAL
    screen_mode = SCREEN_NORMAL;
    if ((s32)prog_question->enabled != 0) {
        prog_question->state = PROG_ASK;
        prog_question->progressive = 1;
        prog_question->timer = 600;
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
static char s_set_to[] =
    "\211\346[\202\252]\226\312[\202\337\202\361 ]\225\\[\202\320\202\345\202\244]\216\246[\202\266]\203\202\201[\203h\202\315";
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

void prog_draw_question(void) {
    GXColor color;

    font_reset();
    font_set_type(FONT_ASC_24x24);
    font_enable_flags(FONT_PROPORTIONAL);
    font_set_style(0);
    color = (GXColor){0xFF, 0xFF, 0xFF, 0x00};
    font_set_color(color);
    font_set_z(0.1f);
    font_set_align(TEXT_CENTER | TEXT_MIDDLE);
    switch (prog_question->state) {
    case PROG_ASK:
        font_set_pos(320.0f, 184.0f);
        font_print_furigana_markup(s_display_in);
        font_set_pos(320.0f, 221.0f);
        font_print_furigana_markup(s_prog_question);
        font_set_pos(256.0f, 258.0f);
        font_print_furigana_markup(s_yes);
        if ((s32)prog_question->progressive == 1) {
            font_set_pos(256.0f, 258.0f);
            font_print(s_cursor_yes);
        }
        font_set_pos(384.0f, 258.0f);
        font_print_furigana_markup(s_no);
        if ((s32)prog_question->progressive != 1) {
            font_set_pos(384.0f, 258.0f);
            font_print(s_cursor_no);
        }
        break;
    case PROG_SHOW_ANSWER:
        font_set_pos(320.0f, 184.0f);
        font_print_furigana_markup(s_set_to);
        font_set_pos(320.0f, 258.0f);
        font_print_furigana_markup(s_was_set);
        font_set_pos(320.0f, 221.0f);
        if ((s32)prog_question->progressive == 1) {
            font_print_furigana_markup(s_prog_mode);
        } else {
            font_print_furigana_markup(s_interlace);
        }
        break;
    case PROG_NOTHING:
        return;
    }
}
#else
/* Draws the progressive scan question of the start screen, or its answer. */
void prog_draw_question(void) {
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
    GXColor color;

    font_reset();
    font_set_type(FONT_ASC_24x24);
    font_enable_flags(FONT_PROPORTIONAL);
    font_set_style(0);
    color = (GXColor){0xFF, 0xFF, 0xFF, 0x00};
    font_set_color(color);
#if VERSION == VERSION_PAL
    font_set_space_scale(0.5f);
#endif
    font_set_z(0.1f);
    font_set_align(TEXT_CENTER | TEXT_MIDDLE);
    switch (prog_question->state) {
    case PROG_ASK:
    case PROG_RESTART:
        font_set_pos(320.0f, 184.0f);
        font_print_furigana_markup(displayIn[main_language]);
        font_set_pos(320.0f, 221.0f);
        font_print_furigana_markup(progQuestion[main_language]);
        font_set_pos(256.0f, 258.0f);
        font_print_furigana_markup(yes[main_language]);
        if ((s32)prog_question->progressive == 1 && prog_question->state != PROG_RESTART) {
            font_set_pos(256.0f, 258.0f);
            font_print(cursorYes[main_language]);
        }
        font_set_pos(384.0f, 258.0f);
        font_print_furigana_markup(no[main_language]);
        if ((s32)prog_question->progressive != 1 && prog_question->state != PROG_RESTART) {
            font_set_pos(384.0f, 258.0f);
            font_print(cursorNo[main_language]);
        }
        break;
    case PROG_SHOW_ANSWER:
        font_set_pos(320.0f, 184.0f);
        font_print_furigana_markup(setTo[main_language]);
        font_set_pos(320.0f, 221.0f);
        if ((s32)prog_question->progressive == 1) {
            font_print_furigana_markup(progMode[main_language]);
#if VERSION == VERSION_PAL
            font_print_furigana_markup(progMode2[main_language]);
#endif
        } else {
            font_print_furigana_markup(interlace[main_language]);
#if VERSION == VERSION_PAL
            font_print_furigana_markup(interlace2[main_language]);
#endif
        }
        if (main_language != LANGUAGE_JAPANESE) {
            font_set_pos(320.0f, 258.0f);
            font_print_furigana_markup(wasSet[main_language]);
        }
        break;
    case PROG_NOTHING:
        return;
    }
}
#endif

s32 prog_step_question(void) {
    s32 left;
#if VERSION == VERSION_JPN /* Japan's code keeps button_a and right in each other's registers */
    s32 button_a;
    s32 right;
#else
    s32 right;
    s32 button_a;
#endif

    left = 1;
    if (!PAD_BIT(pad_any_buttons.pressed.buttons, PAD_LEFT) && !PAD_BIT(pad_any_buttons.pressed.analog, PAD_STICK_LEFT)) {
        left = 0;
    }
    right = 1;
    if (!PAD_BIT(pad_any_buttons.pressed.buttons, PAD_RIGHT) && !PAD_BIT(pad_any_buttons.pressed.analog, PAD_STICK_RIGHT)) {
        right = 0;
    }
    button_a = PAD_BIT(pad_any_buttons.pressed.buttons, PAD_A);
    switch (prog_question->state) {
    case PROG_ASK:
#if VERSION != VERSION_JPN
        screen_fade_set_alpha(0.0f);
#endif
        if (((u32)PPC_CNTLZW(((-2147483647 - 1) - OSGetResetCode())) >> 5) != 0) {
            prog_question->state = PROG_ANSWERED;
        } else {
            if (left != 0) {
                prog_question->progressive = 1;
            } else if (right != 0) {
                prog_question->progressive = 0;
            }
            if ((--prog_question->timer) <= 0 || button_a != 0) {
                prog_question->state = PROG_ANSWERED;
            }
        }
        break;
    case PROG_ANSWERED:
        if ((s32)prog_question->progressive == 1) {
            prog_question->timer = 100;
            OSSetProgressiveMode(1);
        } else {
            prog_question->timer = 1;
            OSSetProgressiveMode(0);
        }
        prog_question->state = PROG_SWITCH;
        break;
    case PROG_SWITCH:
        if (--prog_question->timer <= 0) {
            prog_question->state = PROG_SHOW_ANSWER;
            prog_question->timer = 300;
        } else if (prog_question->timer == 70) {
            av_system_set_render_mode(1);
        }
        break;
    case PROG_SHOW_ANSWER:
        if ((--prog_question->timer) <= 0 || button_a != 0) {
            return 1;
        }
        break;
#if VERSION != VERSION_JPN
    case PROG_RESTART:
        if (fade_is_active() == 0) {
            prog_question->state = PROG_ASK;
            prog_question->progressive = 1;
            prog_question->timer = 600;
        }
        break;
#endif
    }
    return 0;
}

#if VERSION == VERSION_PAL
/* PAL does not ask for progressive scan. */
s32 prog_update_question(void *manager) {
    return 1;
}
#else
/* The Japanese release does not take the task manager. */
#if VERSION == VERSION_JPN
#define PROGRESSIVE_ASK_PARAMS void
#else
#define PROGRESSIVE_ASK_PARAMS void *manager
#endif

// Records the reset state and performs the appropriate relocation startup or recovery.
s32 prog_update_question(PROGRESSIVE_ASK_PARAMS) {
    s32 result;

#if VERSION != VERSION_JPN
    prog_question_fade_arg = manager;
#endif
    if (((u32)PPC_CNTLZW(((-2147483647 - 1) - OSGetResetCode())) >> 5) != 0) {
        if (OSGetProgressiveMode() != 0) {
            result = 1;
        } else {
            OSSetProgressiveMode(0);
            prog_question->enabled = 0;
            result = 1;
        }
        if (game_reset_saved_data[3] != 0) {
            screen_mode = SCREEN_WIDE;
            screen_apply_mode(&screen_mode);
        }
    } else if ((s32)prog_question->enabled != 0) {
        prog_draw_question();
        result = prog_step_question();
    } else {
        OSSetProgressiveMode(0);
        prog_question->enabled = 0;
        result = 1;
    }
    return result;
}
#endif

void screen_cycle_mode(void) {
    s32 mode;
    s32 next;

    next = screen_mode + 1;
    if (next > SCREEN_NO_OVERSCAN) {
        mode = SCREEN_NORMAL;
    } else {
        mode = SCREEN_NO_OVERSCAN;
        if (next >= 0) {
            mode = next;
        }
    }
    screen_mode = mode;
    screen_apply_mode(&screen_mode);
}

void screen_set_mode(u8 value) {
    u32 *value_ptr;

    value_ptr = &screen_mode;
    *value_ptr = value & 0xff;
    screen_apply_mode(value_ptr);
}

#if VERSION == VERSION_PAL
/* Sets up the framebuffer size of the display mode. */
static inline void set_overscan(u32 *mode) {
    switch (*mode) {
    case SCREEN_NORMAL:
    case SCREEN_WIDE:
        GXAdjustForOverscan(av_system_render_mode_ptr, &av_system_render_mode, 0, 16);
        break;
    case SCREEN_LETTERBOX:
        av_system_render_mode_ptr->xfbHeight = 360;
        av_system_render_mode_ptr->viHeight = 360;
        av_system_render_mode_ptr->viXOrigin = 40;
        av_system_render_mode_ptr->viYOrigin = 60;
        GXAdjustForOverscan(av_system_render_mode_ptr, &av_system_render_mode, 0, 12);
        break;
    case SCREEN_NO_OVERSCAN:
        GXAdjustForOverscan(av_system_render_mode_ptr, &av_system_render_mode, 0, 0);
        break;
    }
}
#endif

static inline void screen_configure_overscan(void) {
    GXAdjustForOverscan(av_system_render_mode_ptr, &av_system_render_mode, 0, 16);
    av_system_render_mode_ptr = &av_system_render_mode;
    VIConfigure(&av_system_render_mode);
    VIWaitForRetrace();
    VIWaitForRetrace();
    VIFlush();
}

/* Configures the video output for a screen mode: normal, wide, letterbox or without overscan, for the TV format in
 * use. */
void screen_apply_mode(u32 *mode) {
    GXRenderModeObj *rmode;
    s32 tv;
    s8 flag;
    Frustum frustum;
    f32 fovy;
    f32 aspect;
    f32 near;
    f32 far;

#if VERSION == VERSION_PAL
    switch (VIGetTvFormat()) {
    case VI_NTSC:
        av_system_render_mode_ptr = OSGetProgressiveMode() != 0 ? &GXNtsc480Prog : &GXNtsc480IntDf;
        set_overscan(mode);
        break;
    case VI_MPAL:
        av_system_render_mode_ptr = &GXMpal480IntDf;
        set_overscan(mode);
        break;
    case VI_PAL:
    case VI_EURGB60:
        if (OSGetEuRgb60Mode() == 1) {
            av_system_render_mode_ptr = &GXEurgb60Hz480IntDf;
            set_overscan(mode);
        } else {
            av_system_render_mode_ptr = &GXPal528IntDf;
            GXAdjustForOverscan(av_system_render_mode_ptr, &av_system_render_mode, 0, 0);
            av_system_render_mode.efbHeight = 448;
        }
        break;
    default:
        OSPanic("prog.c", 650, "init_system: invalid TV format\n");
        break;
    }
    av_system_render_mode_ptr = &av_system_render_mode;
#else
    switch (VIGetTvFormat()) {
    case VI_NTSC:
        if (OSGetProgressiveMode() != 0) {
            *av_system_render_mode_ptr = GXNtsc480Prog;
        } else {
            *av_system_render_mode_ptr = GXNtsc480IntDf;
        }
        break;
    case 1:
        *av_system_render_mode_ptr = GXPal528IntDf;
        break;
    case 2:
        *av_system_render_mode_ptr = GXMpal480IntDf;
        break;
    default:
        OSPanic("prog.c", VERSION_SELECT(557, 0, 573), "init_system: invalid TV format\n");
        break;
    }

    switch (*mode) {
    case SCREEN_NORMAL:
        screen_configure_overscan();
        *mode = SCREEN_NORMAL;
        break;
    case SCREEN_WIDE:
        screen_configure_overscan();
        *mode = SCREEN_WIDE;
        break;
    case SCREEN_LETTERBOX:
        av_system_render_mode_ptr->xfbHeight = 360;
        av_system_render_mode_ptr->viHeight = 360;
        av_system_render_mode_ptr->viXOrigin = 40;
        av_system_render_mode_ptr->viYOrigin = 60;
        GXAdjustForOverscan(av_system_render_mode_ptr, &av_system_render_mode, 0, 12);
        av_system_render_mode_ptr = &av_system_render_mode;
        VIConfigure(&av_system_render_mode);
        VIWaitForRetrace();
        VIWaitForRetrace();
        VIFlush();
        *mode = SCREEN_LETTERBOX;
        break;
    case SCREEN_NO_OVERSCAN:
        GXAdjustForOverscan(av_system_render_mode_ptr, &av_system_render_mode, 0, 0);
        av_system_render_mode_ptr = &av_system_render_mode;
        VIConfigure(&av_system_render_mode);
        VIWaitForRetrace();
        VIWaitForRetrace();
        VIFlush();
        *mode = SCREEN_NO_OVERSCAN;
        break;
    }
#endif

    gx_cache_set_disp_copy_src(0, 0, av_system_render_mode_ptr->fbWidth, av_system_render_mode_ptr->efbHeight);
    gx_cache_set_disp_copy_dst(av_system_render_mode_ptr->fbWidth, av_system_render_mode_ptr->xfbHeight);
#if VERSION == VERSION_PAL
    GXSetDispCopyYScale(GXGetYScaleFactor(av_system_render_mode_ptr->efbHeight, av_system_render_mode_ptr->xfbHeight));
#endif
    GXCopyDisp(av_system_display->frameBuffers[0], 1);
    GXCopyDisp(av_system_display->frameBuffers[1], 0);
    GXCopyDisp(av_system_display->frameBuffers[0], 0);
#if VERSION == VERSION_PAL
    VIConfigure(av_system_render_mode_ptr);
    VIWaitForRetrace();
    VIWaitForRetrace();
    VIFlush();
#endif

    frustum_get(&frustum);
    frustum_set_camera(&frustum.eye, &frustum.rot, frustum.fov, get_aspect_ratio(), frustum.offsetX, frustum.offsetY);
    get_perspective(&fovy, &aspect, &near, &far);
    set_perspective(fovy, get_aspect_ratio(), near, far);

    rmode = av_system_render_mode_ptr;
    GXSetViewport(0.0f, 0.0f, rmode->fbWidth, rmode->efbHeight, 0.0f, 1.0f);
    gx_cache_set_scissor(0, 0, av_system_render_mode_ptr->fbWidth, av_system_render_mode_ptr->efbHeight);
    GXSetCopyFilter(av_system_render_mode_ptr->aa, av_system_render_mode_ptr->sample_pattern, 1, av_system_render_mode_ptr->vfilter);

    tv = screen_mode;
    if (tv == SCREEN_WIDE || tv == SCREEN_LETTERBOX) {
        flag = 1;
    } else {
        flag = 0;
    }
    if (flag) {
        game_reset_saved_data[3] = 1;
    } else {
        game_reset_saved_data[3] = 0;
    }
}

void screen_draw_border_lines(void) {
#if VERSION != VERSION_PAL
    if (448.0f == av_system_render_mode_ptr->xfbHeight)
#endif
    {
        draw2d_begin();
        {
            GXColor color = {0xFF, 0x00, 0x00, 0xFF};
            draw2d_line(0, 25, 640, 25, color);
        }
        {
            GXColor color = {0xFF, 0x00, 0x00, 0xFF};
            draw2d_line(0, 454, 640, 454, color);
        }
        draw2d_end();
    }
}

u32 *screen_get_mode_ptr(void) {
    return &screen_mode;
}

s32 screen_get_mode(void) {
    return screen_mode;
}

#if VERSION != VERSION_JPN
s32 prog_is_question_open(void) {
    s32 result = 0;
    s8 state;

    if (mode_current_submode == SMD_TITLE_PROG) {
        state = prog_question->state;
        if (state == PROG_ASK || state == PROG_RESTART) {
            result = 1;
        }
    }

    return result;
}

s32 prog_is_question_restarting(void) {
    s32 result = 0;

    if (mode_current_submode == SMD_TITLE_PROG) {
        if (prog_question->state == PROG_RESTART) {
            result = 1;
        }
    }

    return result;
}

void prog_restart_question(void) {
    fade_begin(SCREEN_FADE_OUT, 0x3c, prog_question_fade_arg);
    prog_question->state = PROG_RESTART;
}
#endif

#if VERSION == VERSION_PAL
static char *tv_mode_text(s16 message, s16 language);

/* Starts the 50/60 Hz question. */
void tv_mode_start_question(void) {
    tv_mode_question.use60 = savedEuRgb60Mode != 0;
    tv_mode_question.timer = 0;
    tv_mode_question.state = TV_MODE_ASK;
    OSSetEuRgb60Mode(0);
    screen_apply_mode(&screen_mode);
    tv_mode_language = main_language;
}

/* The 50/60 Hz question: returns 1 when it is over. */
s16 tv_mode_update_question(void) {
    s16 move = 0;
    s32 answer;
    s32 rate;
    GXColor color;

    font_reset();
    font_set_type(FONT_ASC_24x24);
    font_enable_flags(FONT_PROPORTIONAL);
    font_set_style(0);
    font_set_align(TEXT_CENTER | TEXT_MIDDLE);
    color = (GXColor){0xFF, 0xFF, 0xFF, 0x00};
    font_set_color(color);
    font_set_z(0.1f);
    font_set_space_scale(0.5f);
    switch (tv_mode_question.state) {
    case TV_MODE_ASK:
        font_set_pos(320.0f, 240.0f);
        font_set_scale(0.75f, 0.75f);
        font_printf(tv_mode_text(0, tv_mode_language));
        font_set_pos(600.0f, 120.0f);
        font_set_scale(1.25f, 1.25f);
        font_printf("%d\n", (600 - tv_mode_question.timer) / 60 + 1);
        font_set_scale(1.0f, 1.0f);
        if (tv_mode_question.use60) {
            GXColor color = {0xF0, 0xF0, 0x00, 0x00};
            font_set_color(color);
        } else {
            GXColor color = {0x80, 0x80, 0x80, 0x00};
            font_set_color(color);
        }
        font_set_pos(160.0f, 360.0f);
        font_printf("%s", tv_mode_text(1, tv_mode_language));
        if (!tv_mode_question.use60) {
            GXColor color = {0xF0, 0xF0, 0x00, 0x00};
            font_set_color(color);
        } else {
            GXColor color = {0x80, 0x80, 0x80, 0x00};
            font_set_color(color);
        }
        font_set_pos(480.0f, 360.0f);
        font_printf("%s", tv_mode_text(2, tv_mode_language));
        if (PAD_BIT(pad_any_buttons.pressed.buttons, PAD_LEFT) || PAD_BIT(pad_any_buttons.pressed.analog, PAD_STICK_LEFT)) {
            move = 1;
        }
        if (PAD_BIT(pad_any_buttons.pressed.buttons, PAD_RIGHT) || PAD_BIT(pad_any_buttons.pressed.analog, PAD_STICK_RIGHT)) {
            move--;
        }
        answer = tv_mode_question.use60 + move;
        tv_mode_question.use60 = CLAMP_LOW_FIRST(answer, 0, 1);
        if (tv_mode_question.timer > 600 || (tv_mode_question.timer > 60 && PAD_BIT(pad_any_buttons.pressed.buttons, PAD_A))) {
            tv_mode_question.state = TV_MODE_SHOW_ANSWER;
            tv_mode_question.timer = 0;
        }
        break;
    case TV_MODE_SHOW_ANSWER:
        font_set_pos(320.0f, 240.0f);
        font_set_scale(0.75f, 0.75f);
        rate = tv_mode_question.use60 ? 60 : 50;
        font_printf(tv_mode_text(3, tv_mode_language), rate);
        if (tv_mode_question.timer > 180 || (tv_mode_question.timer > 60 && PAD_BIT(pad_any_buttons.pressed.buttons, PAD_A))) {
            tv_mode_question.state = TV_MODE_DONE;
            if (tv_mode_question.use60) {
                OSSetEuRgb60Mode(1);
            } else {
                OSSetEuRgb60Mode(0);
            }
            screen_apply_mode(&screen_mode);
        }
        break;
    case TV_MODE_DONE:
        return 1;
    }
    tv_mode_question.timer++;
    return 0;
}

static char *tv_mode_text(s16 message, s16 language) {
    return s_tv_mode_text[message][language];
}
#endif
