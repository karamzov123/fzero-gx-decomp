#include "game/language.h"
#include "dolphin/gx/GXEnum.h"
#include "game/sprite_flags.h"
#include "game/image_id.h"
#include "rel/main_rel/ranking_b_api.h"
#include "dolphin/gx/GXInternal.h"
#include "rel/main_rel/_prolog_c_api.h"
#include "rel/main_rel/_prolog_d_api.h"
#include "rel/main_rel/game_b_api.h"
#include "sofdec/adx_lib.h"
#include "dolphin/os/OSRtc.h"
#include "msl/stdlib.h"
#include "dol/lg.h"
#include "dol/av.h"
#include "sofdec/mwply.h"
#include "dolphin/os_address.h"
#include "types.h"
#include "game/scene_models.h"
#include "game/load_handle.h"
#include "game/movie_display.h"
#include "game/movie_player_table.h"
#include "game/rel_module.h"
#include "rel/main_rel/load_api.h"
#include "rel/main_rel/bitmap_api.h"
#include "dolphin/gx/GXFunc.h"
#include "dolphin/vi.h"
#include "dol/gxutil.h"
#include "dolphin/os/OSCache.h"
#include "dol/mem_util.h"
#include "msl/string.h"
#include "msl/stdio.h"
#include "dolphin/os/OSError.h"
#include "rel/main_rel/heap.h"
#include "version.h"
#include "font.h"
#include "dolphin/gx.h"
#include "dolphin/GXVert.h"
#include "dol/gx_state_cache.h"
#include "font_color.h"
#include "rel/main_rel/screen.h"
#include "rel/main_rel/sound_api.h"
#include "rel/main_rel/game_api.h"
#include "rel/main_rel/sel_static_disp_api.h"
#include "rel/main_rel/spline_api.h"
#include "rel/main_rel/sprite_api.h"
#include "rel/main_rel/mode_api.h"
#include "dolphin/ar.h"
#include "minmax.h"

/* sBgmMode */
enum {
    MOVIE_BGM_NONE = 0,
    MOVIE_BGM_IN = 1,
    MOVIE_BGM_IN_AT_END = 2, /* when the movie ends */
    MOVIE_BGM_OUT = 3,
    MOVIE_BGM_RESUME = 4,
};

/* sFadeMode */
enum {
    MOVIE_FADE_NONE = 0,
    MOVIE_FADE_IN = 1,
    MOVIE_FADE_OUT = 2,
};

/* main_rel and DOL interfaces used by the movie module */

/* MovieCommand.type, by the words of the scripts */
#define MOVIE_CMD_CUT 0
#define MOVIE_CMD_WAIT 1
#define MOVIE_CMD_PLAY 2  /* any other line: the name of a movie */
#define MOVIE_CMD_BMP 3
#define MOVIE_CMD_CAPTURE 4  /* CAP: a picture that the game captured */
#define MOVIE_CMD_BGM_END 5  /* BGMED */
#define MOVIE_CMD_BGM_IN 6
#define MOVIE_CMD_BGM_IN_MOVIE 7  /* BGMINM */
#define MOVIE_CMD_BGM_OUT 8
#define MOVIE_CMD_MAX 9  /* MAXON, MAXOFF */
#define MOVIE_CMD_STRL 10
#define MOVIE_CMD_STRL_WAIT 11
#define MOVIE_CMD_END 12

typedef struct MovieCommand {
    s16 type;
    s16 param;
    s16 frames;
} MovieCommand;

typedef struct MovieSubtitle {
    s32 start;
    s32 length;
    s32 size;
    s32 line;
    u8 text[0x100];
} MovieSubtitle;

typedef struct MovieMenuEntry {
    u8 x;
    u8 y;
    s16 id;
    char name[0x40];
} MovieMenuEntry;

/* one pad's button words: held, trigger and repeat */

#include "game/game_main.h"
#include "game/mode.h"

#include "game/system_cursor.h"
#include "game/pad.h"
#include "game/pad_state.h"
#include "game/sound_streams.h"
#include "rel/profile/profile_state.h"

#include "rel/main_rel/task_manager.h"
#include "game/rel_module.h"
#if VERSION == VERSION_PAL
/* PAL only: copies a string, turning each \ooo escape into its character */
extern void decode_octal_escapes(const char *, char *);
#endif
#if VERSION == VERSION_PAL
#endif
extern void (*disc_error_set_begin_callback(void (*callback)(void)))(void);
extern void (*disc_error_set_end_callback(void (*callback)(void)))(void);

void movie_mode_main(void);
void movie_mode_draw(void);
void movie_submode_init(void);
void movie_mpeg_init(void);
void movie_mpeg_main(void);
void movie_mpeg_exit(void);
void movie_test_init(void);
void movie_test_main(void);
void movie_test_exit(void);
void movie_test_draw_menu(MovieMenuEntry *menu);
void movie_mpeg_play_init(void);
void movie_mpeg_play_main(void *context);
s16 movie_parse_number(u8 *text, s8 start, s8 count);
void movie_mpeg_play_disp(void *context);
void movie_mpeg_stop(void);
void movie_mpeg_play_exit(void);
void movie_mpeg_select_subtitle_file(s8 index);
u32 movie_mpeg_read_subtitle(MovieSubtitle *subtitle);
void movie_pause_for_disc_error(void);
void movie_resume_after_disc_error(void);

/* .bss: the player state block, then the module variables in first-use order */
static MwsPlayer *sPlayer = NULL;     /* 0x00 */
static s32 sBgmId = 0;                  /* 0x04 */
static s32 sBgmWait = 0;                /* 0x08 */
static s32 sBgmFade = 0;                /* 0x0C */
static s8 sBgmMode = MOVIE_BGM_NONE;                 /* 0x10 */
static s8 sBgmSync = 0;                 /* 0x11 */
static u8 sBufIndex = 0;                /* 0x12 */
static s8 sLineCount = 0;               /* 0x13 */
static s8 sCmdIndex = 0;                /* 0x14 */
static s32 sTimer = 0;                  /* 0x18 */
static u8 sAdvance = 0;                 /* 0x1C */
static void (*sPrevDiscErrorBeginCallback)(void) = NULL;  /* 0x20 */
static void (*sPrevDiscErrorEndCallback)(void) = NULL;  /* 0x24 */
static TaskManager *sStaffRollMainEventManager = 0;                  /* 0x28 */
static TaskManager *sStaffRollDispEventManager = 0;                  /* 0x2C */
static TaskManager *sPlayMainEventManager = 0;                  /* 0x30 */
static TaskManager *sPlayDispEventManager = 0;                  /* 0x34 */
static RelModule sRelInfo;                /* 0x38 */
/* sMode */
enum {
    MOVIE_STOPPED = -2,
    MOVIE_ENDED = -1, /* the script is over */
    MOVIE_READY = 0,
    MOVIE_PLAYING = 1,
    MOVIE_LEAVING = 2, /* fades out on the way back to the profile */
};
static s8 sMode;            /* 0x40 */
static s8 sPauseReq;        /* 0x41 */
static void *sWork;         /* 0x44 */
static u8 sDeflicker;       /* 0x48 */
static s16 sWidth;          /* 0x4A */
static s16 sHeight;         /* 0x4C */
static s16 sPosX;           /* 0x4E */
static s16 sPosY;           /* 0x50 */
static f32 sScaleX;         /* 0x54 */
static f32 sScaleY;         /* 0x58 */
/* sKind */
enum {
    MOVIE_KIND_MOVIE,
    MOVIE_KIND_CREDITS,      /* the lines of the credits tests */
    MOVIE_KIND_STAFF_ROLL    /* the story movies in a small window beside the staff roll */
};
static s8 sKind;            /* 0x5C */
static s8 sLanguage;        /* 0x5D */
static s8 sFurigana;        /* 0x5E */
static s8 sBackground;      /* 0x5F */
static s8 sSkipMask;        /* 0x60 */
static s8 sLogo;            /* 0x61 */
static s8 sPadPort;         /* 0x62 */
static s16 sVolume;         /* 0x64 */
#if VERSION == VERSION_PAL
static s8 sPal50;           /* the TV mode is 50 Hz, not EURGB60 */
#endif
#if VERSION != VERSION_JPN
static s8 sSubtitles;       /* 0x66 */
#endif
static s8 sFadeMode;        /* 0x67 */
static f32 sFade;           /* 0x68 */
static f32 sFadeStep;       /* 0x6C */
static u32 sTexSizeY;       /* 0x70 */
static u32 sTexSizeUV;      /* 0x74 */
static void *sPlaneY[2];    /* 0x78 */
static void *sPlaneUV[2];   /* 0x80 */
static GXTexObj sTexY;      /* 0x88 */
static GXTexObj sTexUV;     /* 0xA8 */
static u32 sCaptureSize;    /* 0xC8 */
static void *sCapture;      /* 0xCC */
static MwsFrame sFrame;   /* 0xD0 */
static MovieCommand sCommands[100];         /* 0x11C */
static char sMovieFiles[30][64];            /* 0x374 */
static char *sSubtitleFiles[30];            /* 0xAF4 */
static s32 sStaffRoll;      /* 0xB6C */
static ARQRequest sArq;     /* 0xB70 */
static char *sSubtitleText; /* 0xB90 */
static u8 movie_unused_36_bytes[0x24];  /* 0xB94 */

/* .data */
u16 movie_unused_ten_halfwords[10] = { 0x2E4, 0x19A, 0x1F4, 0x1FE, 0x2DA, 0x140, 0x280, 0x3CA, 0x2D0, 0x000 };

/* fzgx:begin _prolog */
void _prolog(void) {
    TaskManager *manager;

    sStaffRollMainEventManager = alloc_from_heap(__OSCurrHeap, TASK_MANAGER_SIZE(2), "movie.c", VERSION_SELECT(244, 254, 243));
    sStaffRollDispEventManager = alloc_from_heap(__OSCurrHeap, TASK_MANAGER_SIZE(2), "movie.c", VERSION_SELECT(245, 255, 244));
    event_init(sStaffRollMainEventManager, 2);
    event_init(sStaffRollDispEventManager, 2);
    sPlayMainEventManager = alloc_from_heap(__OSCurrHeap, TASK_MANAGER_SIZE(2), "movie.c", VERSION_SELECT(248, 258, 247));
    manager = alloc_from_heap(__OSCurrHeap, TASK_MANAGER_SIZE(2), "movie.c", VERSION_SELECT(249, 259, 248));
    sPlayDispEventManager = manager;
    event_init(sPlayMainEventManager, 2);
    event_init(sPlayDispEventManager, 2);
    StaffRollStop();
    if (mode_prev != MD_STORY) {
        load_mode_bitmaps(8);
    }
    system_cursor.countdown = 0;
    system_cursor.selected = 0;
    if (strcmp(movie_script_commands[0], "TESTMODE") != 0) { mode_next_submode = SMD_MOVIE_MPEG; } else { mode_next_submode = SMD_MOVIE_TEST; }
    rel_loader_mode_main = movie_mode_main;
    rel_loader_mode_draw = movie_mode_draw;
    rel_loader_submode_init = movie_submode_init;
    rel_load_module(VERSION_SELECT("fze.movie_module.rel", "fzp.movie_module.rel", "fz.movie_module.rel"), &sRelInfo);
    if (mode_prev != MD_PROFILE) {
        screen_fade_set_alpha(0.0f);
    } else {
        fade_begin(SCREEN_FADE_IN, 0xF, sStaffRollDispEventManager);
        profile_state.flags |= PROFILE_KEEP_STATE;
    }
    sPlayer = 0;
    sPrevDiscErrorBeginCallback = disc_error_set_begin_callback(movie_pause_for_disc_error);
    sPrevDiscErrorEndCallback = disc_error_set_end_callback(movie_resume_after_disc_error);
    sound_scene_begin();
}
/* fzgx:end _prolog */

/* fzgx:begin movie_mode_main */
void movie_mode_main(void) {
    if (system_cursor.countdown > 0) {
        system_cursor.countdown -= 1;
    }
}
/* fzgx:end movie_mode_main */

/* fzgx:begin movie_mode_draw */
void movie_mode_draw(void) {
    event_set_manager(sStaffRollMainEventManager);
    event_exec();
    event_set_manager(sPlayMainEventManager);
    event_exec();
    timer_set_main_events_done();
    event_set_manager(sStaffRollDispEventManager);
    event_exec();
    event_set_manager(sPlayDispEventManager);
    event_exec();
}
/* fzgx:end movie_mode_draw */

/* fzgx:begin _epilog */
void _epilog(void) {
    screen_fade_set_alpha(0.0f);
    timer_clear_unread_flag();
    StaffRollStop();
    event_set_manager(sStaffRollMainEventManager);
    event_exit();
    event_set_manager(sStaffRollDispEventManager);
    event_exit();
    event_set_manager(sPlayMainEventManager);
    event_exit();
    event_set_manager(sPlayDispEventManager);
    event_exit();
    sound_scene_end();
    load_free_mode_bitmaps(8);
    disc_error_set_begin_callback(sPrevDiscErrorBeginCallback);
    disc_error_set_end_callback(sPrevDiscErrorEndCallback);
    sPrevDiscErrorBeginCallback = 0;
    sPrevDiscErrorEndCallback = 0;
    RelDest(&sRelInfo);
}
/* fzgx:end _epilog */

NamedSubmodeEntry movie_submodes[4] = {
    { "SMD_MOVIE_TOP", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { "SMD_MOVIE_TEST", movie_test_init, movie_test_main, movie_test_exit },
    { "SMD_MOVIE_MPEG", movie_mpeg_init, movie_mpeg_main, movie_mpeg_exit },
    { "SMD_MOVIE_BOTTOM", mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
};

MovieMenuEntry movie_test_menu[63] = {
    {2, 0, 3, "\x81" "E\x83v\x83\x8D\x83\x8D\x81[\x83O"},
    {2, 1, 4, "\x81" "E\x83V\x83i\x83\x8A\x83I\x81@\x82PA"},
    {2, 2, 5, "\x81" "E\x83V\x83i\x83\x8A\x83I\x81@\x82PB"},
    {2, 3, 6, "\x81" "E\x83V\x83i\x83\x8A\x83I\x81@\x82QA"},
    {2, 4, 7, "\x81" "E\x83V\x83i\x83\x8A\x83I\x81@\x82QB"},
    {2, 5, 8, "\x81" "E\x83V\x83i\x83\x8A\x83I\x81@\x82RA"},
    {2, 6, 9, "\x81" "E\x83V\x83i\x83\x8A\x83I\x81@\x82RB"},
    {2, 7, 10, "\x81" "E\x83V\x83i\x83\x8A\x83I\x81@\x82SA"},
    {2, 8, 11, "\x81" "E\x83V\x83i\x83\x8A\x83I\x81@\x82SB"},
    {2, 9, 12, "\x81" "E\x83V\x83i\x83\x8A\x83I\x81@\x82TA"},
    {2, 10, 13, "\x81" "E\x83V\x83i\x83\x8A\x83I\x81@\x82TB"},
    {2, 11, 14, "\x81" "E\x83V\x83i\x83\x8A\x83I\x81@\x82UA"},
    {2, 12, 15, "\x81" "E\x83V\x83i\x83\x8A\x83I\x81@\x82UB"},
    {2, 13, 16, "\x81" "E\x83V\x83i\x83\x8A\x83I\x81@\x82VA"},
    {2, 14, 17, "\x81" "E\x83V\x83i\x83\x8A\x83I\x81@\x82VB"},
    {2, 15, 18, "\x81" "E\x83V\x83i\x83\x8A\x83I\x81@\x82WA"},
    {2, 16, 19, "\x81" "E\x83V\x83i\x83\x8A\x83I\x81@\x82WB"},
    {2, 17, 20, "\x81" "E\x83V\x83i\x83\x8A\x83I\x81@\x82XA"},
    {2, 18, 21, "\x81" "E\x83V\x83i\x83\x8A\x83I\x81@\x82XB"},
    {2, 19, 30, "\x81" "E\x83G\x83\x93\x83" "f\x83" "B\x83\x93\x83O"},
    {2, 20, 31, "\x81" "E\x83L\x83\x83\x83v\x83`\x83\x83\x81[\x83" "e\x83X\x83g"},
    {14, 0, 40, "\x81" "EE)\x83" "f\x83X\x83{\x81[\x83\x93"},
    {14, 1, 41, "\x81" "EE)\x83}\x83" "C\x83" "e\x83" "B\x81[\x83K\x83[\x83\x8B"},
    {14, 2, 42, "\x81" "EE)\x83W\x83\x87\x83" "f\x83" "B\x81[\x83T\x83}\x81["},
    {14, 3, 43, "\x81" "EE)\x83h\x83N\x83^\x81[\x83X\x83`\x83\x85\x83\x8F\x81[\x83g"},
    {14, 4, 44, "\x81" "EE)\x83o\x83o"},
    {14, 5, 45, "\x81" "EE)\x83T\x83\x80\x83\x89\x83" "C\x83S\x83\x8D\x81["},
    {14, 6, 46, "\x81" "EE)\x83s\x83R"},
    {14, 7, 47, "\x81" "EE)\x83L\x83\x83\x83v\x83" "e\x83\x93\x83t\x83@\x83\x8B\x83R\x83\x93"},
    {14, 8, 48, "\x81" "EE)\x83I\x83N\x83g\x83}\x83\x93"},
    {14, 9, 49, "\x81" "EE)Mr.EAD"},
    {14, 10, 50, "\x81" "EE)\x83W\x83" "F\x81[\x83\x80\x83X\x83}\x83N\x83\x89\x83" "E\x83h"},
    {14, 11, 51, "\x81" "EE)\x83r\x83\x8A\x81["},
    {14, 12, 52, "\x81" "EE)\x83P\x83" "C\x83g\x83" "A\x83\x8C\x83\x93"},
    {14, 13, 53, "\x81" "EE)\x83]\x81[\x83_"},
    {14, 14, 54, "\x81" "EE)\x83W\x83\x83\x83" "b\x83N\x83\x8C\x83r\x83\x93"},
    {14, 15, 55, "\x81" "EE)\x83o\x83" "C\x83I\x83\x8C\x83" "b\x83N\x83X"},
    {14, 16, 56, "\x81" "EE)\x83U\x81" "E\x83X\x83J\x83\x8B"},
    {14, 17, 57, "\x81" "EE)\x83" "A\x83\x93\x83g\x83j\x83I\x83K\x83X\x83^\x81["},
    {14, 18, 58, "\x81" "EE)\x83r\x81[\x83X\x83g\x83}\x83\x93"},
    {14, 19, 59, "\x81" "EE)\x83\x8C\x83I\x83\x93"},
    {14, 20, 60, "\x81" "EE)\x83X\x81[\x83p\x81[\x83" "A\x83\x8D\x81["},
    {30, 0, 61, "\x81" "EE)\x83~\x83Z\x83X\x83" "A\x83\x8D\x81["},
    {30, 1, 62, "\x81" "EE)\x83S\x83}\x81[\x81\x95\x83V\x83I\x81["},
    {30, 2, 63, "\x81" "EE)\x83V\x83\x8B\x83o\x81[\x83j\x81[\x83\x8B\x83Z\x83\x93"},
    {30, 3, 64, "\x81" "EE)\x83}\x83" "C\x83P\x83\x8B\x83`\x83" "F\x81[\x83\x93"},
    {30, 4, 65, "\x81" "EE)\x83u\x83\x89\x83" "b\x83h\x83t\x83@\x83\x8B\x83R\x83\x93"},
    {30, 5, 66, "\x81" "EE)\x83W\x83\x87\x83\x93\x83^\x83i\x83J"},
    {30, 6, 67, "\x81" "EE)\x83h\x83\x89\x83N"},
    {30, 7, 68, "\x81" "EE)\x83\x8D\x83W\x83\x83\x81[\x83o\x83X\x83^\x81["},
    {30, 8, 69, "\x81" "EE)\x83h\x83N\x83^\x81[\x83N\x83\x89\x83" "b\x83V\x83\x85"},
    {30, 9, 70, "\x81" "EE)\x83u\x83\x89\x83" "b\x83N\x83V\x83\x83\x83h\x81["},
    {30, 10, 71, "\x81" "EE)\x83h\x83\x93\x83W\x81[\x83j\x81["},
    {30, 11, 72, "\x81" "EE)\x83" "f\x83W\x83{\x81[\x83" "C"},
    {30, 12, 73, "\x81" "EE)\x83_\x83" "C\x83T\x83\x93\x83Q\x83\x93"},
    {30, 13, 74, "\x81" "EE)\x83X\x83y\x81[\x83h"},
    {30, 14, 75, "\x81" "EE)\x83_\x83" "C\x83S\x83\x8D\x81["},
    {30, 15, 76, "\x81" "EE)\x83v\x83\x8A\x83\x93\x83V\x83" "A\x83\x89\x83\x82\x81[\x83h"},
    {30, 16, 77, "\x81" "EE)\x83\x8A\x83\x8A\x81[\x83t\x83\x89\x83" "C\x83\x84\x81["},
    {30, 17, 78, "\x81" "EE)PJ"},
    {30, 18, 79, "\x81" "EE)QQQ"},
    {30, 19, 80, "\x81" "EE)\x83t\x83" "F\x83j\x83" "b\x83N\x83X"},
    {0, 0, -1, ""},
};

/* fzgx:begin movie_submode_init */
void movie_submode_init(void) {
    NamedSubmodeEntry *task;

    task = movie_submodes;
    task += mode_current_submode - SMD_MOVIE_TOP;
    rel_loader_submode_main = task->main;
    rel_loader_submode_exit = task->exit;
    task->init();
}
/* fzgx:end movie_submode_init */

/* fzgx:begin movie_mpeg_init */
void movie_mpeg_init(void) {

    sMode = MOVIE_READY;
    sPauseReq = 0;
    sWork = 0;
    sDeflicker = 1;
    sWidth = movie_display.width;
    sHeight = movie_display.height;
    sPosX = movie_display.x;
    sPosY = movie_display.y;
    sScaleX = movie_display.scale_x;
    sScaleY = movie_display.scale_y;
    sKind = movie_display.kind;
    sLanguage = movie_display.language;
    sFurigana = movie_display.furigana;
    sBackground = movie_display.background;
    sSkipMask = movie_display.skip_mask;
    sLogo = movie_display.logo;
    sPadPort = movie_display.pad_port;
    sVolume = movie_display.volume;
#if VERSION == VERSION_PAL
    sPal50 = OSGetEuRgb60Mode() != 1;
#endif
    if (sBackground) {
        bitmap_load(IMAGE_GROUP_SEL);
        bitmap_load(IMAGE_GROUP_SEL1P);
        bitmap_load(IMAGE_GROUP_PRO);
        scene_models_load(SCENE_MODELS_SEL);
    }
    if (sLogo) {
        bitmap_load(IMAGE_GROUP_ADV);
    }
#if VERSION != VERSION_JPN
    sSubtitles = sLanguage == LANGUAGE_ENGLISH ? (s8)game_progress_is_subtitles_on() : 1;
#endif
    movie_display.skipped = 0;
    if (sKind == MOVIE_KIND_STAFF_ROLL) {
        system_cursor.countdown = 1;
    }
    movie_mpeg_play_init();
}
/* fzgx:end movie_mpeg_init */

/* fzgx:begin movie_mpeg_main */
#if VERSION != VERSION_JPN
static inline void toggleSubtitles(void) {
    sSubtitles = !sSubtitles;
    game_progress_toggle_subtitles();
}
#endif

void movie_mpeg_main(void) {
    u32 flags;
    s32 a;
    s32 b;
    s32 start;
#if VERSION != VERSION_JPN
    s32 z;
#endif

    if (sMode == MOVIE_PLAYING || sMode == MOVIE_READY) {
        flags = 0;
        if (sFadeMode == MOVIE_FADE_IN) {
#if VERSION != VERSION_JPN
            z = 0;
#endif
            start = 0;
            b = 0;
            a = 0;
        } else if (!(sPadPort < 0 || sPadPort >= 4)) {
            a = PAD_BIT(pad_buttons[sPadPort].pressed.buttons, PAD_A);
            b = PAD_BIT(pad_buttons[sPadPort].pressed.buttons, PAD_B);
#if VERSION != VERSION_JPN
            z = PAD_BIT(pad_buttons[sPadPort].pressed.buttons, PAD_Z);
#endif
            start = PAD_BIT(pad_buttons[sPadPort].pressed.buttons, PAD_START);
        } else {
            a = PAD_BIT(pad_buttons[0].pressed.buttons, PAD_A);
            b = PAD_BIT(pad_buttons[0].pressed.buttons, PAD_B);
#if VERSION != VERSION_JPN
            z = PAD_BIT(pad_buttons[0].pressed.buttons, PAD_Z);
#endif
            start = PAD_BIT(pad_buttons[0].pressed.buttons, PAD_START);
        }
        if ((sSkipMask & MOVIE_SKIP_A) && a != 0) {
            flags |= MOVIE_SKIP_A;
        } else if ((sSkipMask & MOVIE_SKIP_B) && b != 0) {
            flags |= MOVIE_SKIP_B;
        } else if ((sSkipMask & MOVIE_SKIP_START) && start != 0) {
            flags |= MOVIE_SKIP_START;
        }
#if VERSION == VERSION_USA
        if (z != 0) {
            toggleSubtitles();
        }
#elif VERSION == VERSION_PAL
        /* the other languages always keep their subtitles on */
        if (z != 0 && sLanguage == LANGUAGE_ENGLISH) {
            toggleSubtitles();
        }
#endif
        if (flags != 0) {
            movie_mpeg_play_exit();
            movie_display.skipped = flags;
        }
    } else if (sMode == MOVIE_ENDED) {
        if (mode_prev == MD_PROFILE) {
            sMode = MOVIE_LEAVING;
            fade_begin(SCREEN_FADE_OUT, 15, sStaffRollDispEventManager);
        } else {
            movie_mpeg_play_exit();
        }
    } else if (sMode == MOVIE_LEAVING) {
        if (fade_is_active() == 0) {
            movie_mpeg_play_exit();
        }
    } else if (sMode != MOVIE_READY) {
        mode_next = mode_prev;
    }
}
/* fzgx:end movie_mpeg_main */

/* fzgx:begin movie_mpeg_exit */
void movie_mpeg_exit(void) {
    if (sBackground != 0) {
        bitmap_free(IMAGE_GROUP_SEL);
        bitmap_free(IMAGE_GROUP_SEL1P);
        bitmap_free(IMAGE_GROUP_PRO);
        scene_models_free(SCENE_MODELS_SEL);
    }
    if (sLogo != 0) {
        bitmap_free(IMAGE_GROUP_ADV);
    }
}
/* fzgx:end movie_mpeg_exit */

/* fzgx:begin movie_test_init */
void movie_test_init(void) {
    f32 one;

    one = 1.0f;
    sMode = MOVIE_STOPPED;
    sPauseReq = 0;
    sWork = 0;
    sLanguage = VERSION_SELECT(main_language, main_language, LANGUAGE_JAPANESE);
    sFurigana = 1;
    sPosX = 0;
    sPosY = 0;
    sScaleX = one;
    sScaleY = one;
    sDeflicker = 1;
#if VERSION == VERSION_PAL
    sPal50 = OSGetEuRgb60Mode() != 1;
#endif
    sBackground = 0;
    sVolume = -1;
#if VERSION == VERSION_USA
    sSubtitles = 1;
#endif
    system_cursor.selected = 0;
    bitmap_load(IMAGE_GROUP_SEL);
    bitmap_load(IMAGE_GROUP_SEL1P);
    bitmap_load(IMAGE_GROUP_PRO);
    scene_models_load(SCENE_MODELS_SEL);
    screen_fade_set_alpha(0.0f);
}
/* fzgx:end movie_test_init */

/* fzgx:begin movie_test_main */
#include "game/pad.h"

void movie_test_main(void) {
    s32 delta;
    s8 v;
    MwsPlayer *player;

    if (sMode == MOVIE_PLAYING) {
        if (sPauseReq != 0) {
            sPauseReq = 0;
            player = sPlayer;
            player->interface->pause(player, 0);
        }
    } else if (sMode == MOVIE_ENDED) {
        movie_mpeg_play_exit();
    } else if (StaffRollIsActive() == 0 && sMode == MOVIE_STOPPED) {
        delta = 0;
        if (PAD_BIT(pad_any_buttons.pressed.buttons, PAD_Z)) {
            sLanguage++;
            v = sLanguage;
            sLanguage = (v > LANGUAGE_JAPANESE) ? -1 : v;
        }
        movie_test_draw_menu(movie_test_menu);
        if (PAD_BIT(pad_any_buttons.repeat.buttons, PAD_UP) || PAD_BIT(pad_any_buttons.repeat.analog, PAD_STICK_UP)) {
            delta = -1;
        } else if (PAD_BIT(pad_any_buttons.repeat.buttons, PAD_DOWN) || PAD_BIT(pad_any_buttons.repeat.analog, PAD_STICK_DOWN)) {
            delta = 1;
        }
        if (!PAD_BIT(pad_any_buttons.held.analog, PAD_TRIGGER_R)) {
            if (PAD_BIT(pad_any_buttons.repeat.buttons, PAD_RIGHT) || PAD_BIT(pad_any_buttons.repeat.analog, PAD_STICK_RIGHT)) {
                delta += 21;
            } else if (PAD_BIT(pad_any_buttons.repeat.buttons, PAD_LEFT) || PAD_BIT(pad_any_buttons.repeat.analog, PAD_STICK_LEFT)) {
                delta -= 21;
            }
        }
        if (delta != 0) {
            system_cursor.selected = (system_cursor.selected + (u32)delta + 62) % 62;
        }
    }

    if (sMode != MOVIE_STOPPED && PAD_BIT(pad_any_buttons.pressed.buttons, PAD_B)) {
        StaffRollStop();
        ADXT_Stop(sound_streams->bgm);
        movie_mpeg_play_exit();
    }

    if (PAD_BIT(pad_any_buttons.pressed.buttons, PAD_X)) {
#if VERSION == VERSION_PAL
        sPal50 = !sPal50;
#else
        sDeflicker = 1 - sDeflicker;
        av_system_set_deflicker(sDeflicker);
#endif
    }
    if (PAD_BIT(pad_any_buttons.pressed.buttons, PAD_Y)) {
        sFurigana = 1 - sFurigana;
    }
    if (PAD_BIT(pad_any_buttons.pressed.analog, PAD_TRIGGER_L)) {
        sBackground = 1 - sBackground;
    }

    if (PAD_BIT(pad_any_buttons.held.analog, PAD_TRIGGER_L)) {
        if (PAD_BIT(pad_any_buttons.repeat.buttons, PAD_UP) || PAD_BIT(pad_any_buttons.repeat.analog, PAD_STICK_UP)) {
            sScaleX += 0.1f;
            sScaleY += 0.1f;
        } else if (PAD_BIT(pad_any_buttons.repeat.buttons, PAD_DOWN) || PAD_BIT(pad_any_buttons.repeat.analog, PAD_STICK_DOWN)) {
            sScaleX -= 0.1f;
            sScaleY -= 0.1f;
        }
    }

    if (PAD_BIT(pad_any_buttons.held.analog, PAD_TRIGGER_R)) {
        if (PAD_BIT(pad_any_buttons.repeat.buttons, PAD_UP) || PAD_BIT(pad_any_buttons.repeat.analog, PAD_STICK_UP)) {
            sPosY -= 8.0f;
        } else if (PAD_BIT(pad_any_buttons.repeat.buttons, PAD_DOWN) || PAD_BIT(pad_any_buttons.repeat.analog, PAD_STICK_DOWN)) {
            sPosY += 8.0f;
        }
        if (PAD_BIT(pad_any_buttons.repeat.buttons, PAD_RIGHT) || PAD_BIT(pad_any_buttons.repeat.analog, PAD_STICK_RIGHT)) {
            sPosX += 8.0f;
        } else if (PAD_BIT(pad_any_buttons.repeat.buttons, PAD_LEFT) || PAD_BIT(pad_any_buttons.repeat.analog, PAD_STICK_LEFT)) {
            sPosX -= 8.0f;
        }
    }

    if (PAD_BIT(pad_any_buttons.pressed.buttons, PAD_A)) {
        if (sMode != MOVIE_STOPPED) {
            movie_mpeg_play_exit();
        }
        switch (movie_test_menu[system_cursor.selected].id) {
        case 3: strcpy(movie_script_commands[0], "movie/story00"); goto single; /* fzgx-allow: S1 cases 3-21 share the single-movie tail */
        case 4: strcpy(movie_script_commands[0], "movie/story01A"); goto single; /* fzgx-allow: S1 cases 3-21 share the single-movie tail */
        case 5: strcpy(movie_script_commands[0], "movie/story01B"); goto single; /* fzgx-allow: S1 cases 3-21 share the single-movie tail */
        case 6: strcpy(movie_script_commands[0], "movie/story02A"); goto single; /* fzgx-allow: S1 cases 3-21 share the single-movie tail */
        case 7: strcpy(movie_script_commands[0], "movie/story02B"); goto single; /* fzgx-allow: S1 cases 3-21 share the single-movie tail */
        case 8: strcpy(movie_script_commands[0], "movie/story03A"); goto single; /* fzgx-allow: S1 cases 3-21 share the single-movie tail */
        case 9: strcpy(movie_script_commands[0], "movie/story03B"); goto single; /* fzgx-allow: S1 cases 3-21 share the single-movie tail */
        case 10: strcpy(movie_script_commands[0], "movie/story04A"); goto single; /* fzgx-allow: S1 cases 3-21 share the single-movie tail */
        case 11: strcpy(movie_script_commands[0], "movie/story04B"); goto single; /* fzgx-allow: S1 cases 3-21 share the single-movie tail */
        case 12: strcpy(movie_script_commands[0], "movie/story05A"); goto single; /* fzgx-allow: S1 cases 3-21 share the single-movie tail */
        case 13: strcpy(movie_script_commands[0], "movie/story05B"); goto single; /* fzgx-allow: S1 cases 3-21 share the single-movie tail */
        case 14: strcpy(movie_script_commands[0], "movie/story06A"); goto single; /* fzgx-allow: S1 cases 3-21 share the single-movie tail */
        case 15: strcpy(movie_script_commands[0], "movie/story06B"); goto single; /* fzgx-allow: S1 cases 3-21 share the single-movie tail */
        case 16: strcpy(movie_script_commands[0], "movie/story07A"); goto single; /* fzgx-allow: S1 cases 3-21 share the single-movie tail */
        case 17: strcpy(movie_script_commands[0], "movie/story07B"); goto single; /* fzgx-allow: S1 cases 3-21 share the single-movie tail */
        case 18: strcpy(movie_script_commands[0], "movie/story08A"); goto single; /* fzgx-allow: S1 cases 3-21 share the single-movie tail */
        case 19: strcpy(movie_script_commands[0], "movie/story08B"); goto single; /* fzgx-allow: S1 cases 3-21 share the single-movie tail */
        case 20: strcpy(movie_script_commands[0], "movie/story09A"); goto single; /* fzgx-allow: S1 cases 3-21 share the single-movie tail */
        case 21:
            strcpy(movie_script_commands[0], "movie/story09B");
        single:
            strcpy(movie_script_commands[1], "end");
            sKind = MOVIE_KIND_MOVIE;
            sVolume = -1;
            sScaleX = 1.0f;
            sScaleY = 1.0f;
            sWidth = 0x280;
            sHeight = 0x150;
            sPosX = 0;
            sPosY = 0;
            sDeflicker = 1;
            break;
        case 30:
            strcpy(movie_script_commands[0], "MAXON");
            strcpy(movie_script_commands[1], "BGMED");
            strcpy(movie_script_commands[2], "movie/story09B");
            strcpy(movie_script_commands[3], "STRL");
            strcpy(movie_script_commands[4], "MAXOFF");
            strcpy(movie_script_commands[5], "WAIT_0100");
            strcpy(movie_script_commands[6], "CUT0010");
            strcpy(movie_script_commands[7], "movie/story01B");
            strcpy(movie_script_commands[8], "CUT0140");
            strcpy(movie_script_commands[9], "movie/story02B");
            strcpy(movie_script_commands[10], "CUT0010");
            strcpy(movie_script_commands[11], "movie/story03B");
            strcpy(movie_script_commands[12], "CUT0065");
            strcpy(movie_script_commands[13], "movie/story04B");
            strcpy(movie_script_commands[14], "CUT0070");
            strcpy(movie_script_commands[15], "movie/story05B");
            strcpy(movie_script_commands[16], "CUT0080");
            strcpy(movie_script_commands[17], "movie/story06B");
            strcpy(movie_script_commands[18], "CUT1190");
            strcpy(movie_script_commands[19], "movie/story07B");
            strcpy(movie_script_commands[20], "CUT0000");
            strcpy(movie_script_commands[21], "movie/story08B");
            strcpy(movie_script_commands[22], "BGMOU_0500_0500");
            strcpy(movie_script_commands[23], "WAIT_1200");
            strcpy(movie_script_commands[24], "end");
            sKind = MOVIE_KIND_STAFF_ROLL;
            system_cursor.countdown = 1;
            sWidth = 0x280;
            movie_display.width = 0x280;
            sHeight = 0x150;
            movie_display.height = 0x150;
            sScaleX = 0.5f;
            movie_display.scale_x = 0.5f;
            sScaleY = 0.5f;
            movie_display.scale_y = 0.5f;
            sPosX = 0x88;
            movie_display.x = 0x88;
            sPosY = 0;
            movie_display.y = 0;
            sLanguage = -1;
            sFurigana = 0;
            sDeflicker = 1;
            sVolume = 0;
            break;
        case 31:
            strcpy(movie_script_commands[0], "STRL");
            strcpy(movie_script_commands[1], "CAP01_0900");
            strcpy(movie_script_commands[2], "CAP02_0900");
            strcpy(movie_script_commands[3], "CAP03_0900");
            strcpy(movie_script_commands[4], "CAP04_0900");
            strcpy(movie_script_commands[5], "CAP05_0900");
            strcpy(movie_script_commands[6], "CAP06_0900");
            strcpy(movie_script_commands[7], "end");
            sWidth = 0x140;
            sHeight = 0xF0;
            if (sBackground != 0) {
                sPosX = 0;
            } else {
                sPosX = 0x88;
            }
            sVolume = -1;
            sScaleX = 1.0f;
            sScaleY = 1.0f;
            sKind = MOVIE_KIND_CREDITS;
            sPosY = 0;
            sDeflicker = 1;
            break;
        case 40: case 41: case 42: case 43: case 44: case 45: case 46: case 47:
        case 48: case 49: case 50: case 51: case 52: case 53: case 54: case 55:
        case 56: case 57: case 58: case 59: case 60: case 61: case 62: case 63:
        case 64: case 65: case 66: case 67: case 68: case 69: case 70: case 71:
        case 72: case 73: case 74: case 75: case 76: case 77: case 78: case 79:
        case 80:
            strcpy(movie_script_commands[0], "STRL");
            strcpy(movie_script_commands[1], "WAIT_0200");
            sprintf(movie_script_commands[2], "BMP%02d_0300", movie_test_menu[system_cursor.selected].id - 40);
            strcpy(movie_script_commands[3], "BGMINM0120_0240");
            sprintf(movie_script_commands[4], "movie/ending/%s", movie_ending_codes[movie_test_menu[system_cursor.selected].id - 40]);
            strcpy(movie_script_commands[5], "WAIT_0200");
            strcpy(movie_script_commands[6], "CAP01_0900");
            strcpy(movie_script_commands[7], "WAIT_0200");
            strcpy(movie_script_commands[8], "CAP02_0900");
            strcpy(movie_script_commands[9], "WAIT_0200");
            strcpy(movie_script_commands[10], "CAP03_0900");
            strcpy(movie_script_commands[11], "WAIT_0200");
            strcpy(movie_script_commands[12], "CAP04_0900");
            strcpy(movie_script_commands[13], "WAIT_0200");
            strcpy(movie_script_commands[14], "CAP05_0900");
            strcpy(movie_script_commands[15], "WAIT_0200");
            strcpy(movie_script_commands[16], "CAP06_0900");
            strcpy(movie_script_commands[17], "STRLWAIT");
            strcpy(movie_script_commands[18], "BGMOU_0200_0500");
            strcpy(movie_script_commands[19], "WAIT_0600");
            strcpy(movie_script_commands[20], "end");
            sWidth = 0x140;
            sHeight = 0xF0;
            if (sBackground != 0) {
                sPosX = 0;
            } else {
                sPosX = 0x88;
            }
            sVolume = -1;
            sScaleX = 1.0f;
            sScaleY = 1.0f;
            sKind = MOVIE_KIND_CREDITS;
            sPosY = 0;
            sDeflicker = 1;
            break;
        }
#if VERSION == VERSION_PAL
        sSubtitles = sLanguage == LANGUAGE_ENGLISH ? (s8)game_progress_is_subtitles_on() : 1;
#endif
        movie_mpeg_play_init();
    }

    if (PAD_BIT(pad_any_buttons.pressed.buttons, PAD_START) && !PAD_BIT(pad_any_buttons.held.analog, PAD_TRIGGER_R)) {
        mode_next = MD_TITLE;
    }
}
/* fzgx:end movie_test_main */

/* fzgx:begin movie_test_exit */
void movie_test_exit(void) {
    if (sMode != MOVIE_STOPPED) {
        movie_mpeg_play_exit();
    }
    bitmap_free(IMAGE_GROUP_SEL);
    bitmap_free(IMAGE_GROUP_SEL1P);
    bitmap_free(IMAGE_GROUP_PRO);
    scene_models_free(SCENE_MODELS_SEL);
}
/* fzgx:end movie_test_exit */

/* fzgx:begin movie_test_draw_menu */
void movie_test_draw_menu(MovieMenuEntry *menu) {
    MovieMenuEntry *entry;
    s32 i;
    f32 x;
    f32 y;

    font_reset();
    font_set_scale(0.5f, 0.5f);
    font_set_color((GXColor){0x80, 0xFF, 0x80, 0xFF});
    for (entry = menu, i = 0; entry->id != -1; entry++, i++) {
        x = entry->x * 12 + 50;
        y = entry->y * 12 + 50;
        font_set_pos(x, y);
        font_printf("%s", entry->name);
        if (i == system_cursor.selected) {
            font_set_pos(x - 12.0f - 4.0f, y);
            font_set_color((GXColor){0xFF, 0x00, VERSION_SELECT(0x00, 0xFF, 0x00), 0xFF});
            font_print("\x81\x84");
            font_set_color((GXColor){0x80, 0xFF, 0x80, 0xFF});
        }
    }
    font_set_color((GXColor){0xFF, 0xFF, 0x80, 0xFF});
    font_set_pos(80.0f, 360.0f);
    font_set_scale(0.6f, 0.6f);
    font_set_style(2);
#if VERSION == VERSION_PAL
    font_printf("\203\214\201[\203g\201@\201@\201@ : %-5s   ( CHANGE:X )\n", !sPal50 ? "59.94" : "50.00");
#else
    font_printf("\x83" "f\x83t\x83\x8A\x83" "b\x83J\x81[ : %-3s     ( CHANGE:X )\n", sDeflicker ? "ON" : "OFF");
#endif
    font_printf("\x83X\x83P\x81[\x83\x8B   : %3.1f     ( CHANGE:L\x83g\x83\x8A\x83K\x81[+\x83p\x83" "b\x83hUD )\n", sScaleX);
    font_printf("\x83|\x83W\x83V\x83\x87\x83\x93  : %3d,%3d ( CHANGE:R\x83g\x83\x8A\x83K\x81[+\x83p\x83" "b\x83h )\n", sPosX, sPosY);
    font_printf("\x82\xB0\x82\xF1\x82\xB2    : %8s( CHANGE:Z )\n",
               sLanguage == LANGUAGE_JAPANESE ? "JAPANESE" :
               sLanguage == LANGUAGE_ENGLISH ? "ENGLISH " :
               sLanguage == LANGUAGE_GERMAN ? "GERMAN  " :
               sLanguage == LANGUAGE_FRENCH ? "FRENCH  " :
               sLanguage == LANGUAGE_SPANISH ? "SPANISH " :
               sLanguage == LANGUAGE_ITALIAN ? "ITALIAN " : "");
    font_printf("\x82\xD3\x82\xE8\x82\xAA\x82\xC8   : %-3s     ( CHANGE:Y )\n", sFurigana ? "ON" : "OFF");
    font_printf("\x94w\x8Ci     : %-3s     ( CHANGE:L )\n", sBackground ? "ON" : "OFF");
}
/* fzgx:end movie_test_draw_menu */

/* fzgx:begin movie_mpeg_play_init */
void movie_mpeg_play_init(void) {
    MovieCommand *command;
    s16 pending;
    s8 i;
    u32 size;
    LoadHandle result;
    MwsCreateParams config;
    MwsInitParam init;
    char path[32];

    pending = 0;
    GXInvalidateTexAll();
    sFadeMode = MOVIE_FADE_NONE;
    sFade = 1.0f;
    sFadeStep = 0.0f;
    sTexSizeY = OSRoundUp32B(GXGetTexBufferSize(sWidth, sHeight, GX_TF_I8, 0, 0));
    sTexSizeUV = OSRoundUp32B(GXGetTexBufferSize(sWidth / 2, sHeight / 2, GX_TF_IA8, 0, 0));
    for (i = 0; i < 2; i++) {
        sPlaneY[i] = alloc_from_heap(__OSCurrHeap, sTexSizeY, "movie.c", VERSION_SELECT(1074, 1103, 1052));
        sPlaneUV[i] = alloc_from_heap(__OSCurrHeap, sTexSizeUV, "movie.c", VERSION_SELECT(1075, 1104, 1053));
        DCInvalidateRange(sPlaneY[i], sTexSizeY);
        DCInvalidateRange(sPlaneUV[i], sTexSizeUV);
        mem_util_set(sPlaneY[i], 0, sTexSizeY);
        mem_util_set(sPlaneUV[i], 0x80, sTexSizeUV);
    }
    GXInitTexObj(&sTexY, sPlaneY[0], sWidth, sHeight, GX_TF_I8, GX_CLAMP, GX_CLAMP, 0);
    GXInitTexObj(&sTexUV, sPlaneUV[0], sWidth / 2, sHeight / 2, GX_TF_IA8, GX_CLAMP, GX_CLAMP, 0);
    GXInitTexObjLOD(&sTexY, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, 0, 0, GX_ANISO_1);
    GXInitTexObjLOD(&sTexUV, GX_NEAR, GX_NEAR, 0.0f, 0.0f, 0.0f, 0, 0, GX_ANISO_1);
    if (mode_prev != MD_PROFILE) {
        sCaptureSize = OSRoundUp32B(GXGetTexBufferSize(320, 224, GX_TF_I8, 0, 0));
        sCapture = alloc_from_heap(__OSCurrHeap, sCaptureSize, "movie.c", VERSION_SELECT(1089, 1118, 1067));
        DCInvalidateRange(sCapture, sCaptureSize);
    } else {
        sCapture = 0;
    }
    mem_util_set(&init, 0, sizeof(init));
#if VERSION == VERSION_PAL
    init.frame_rate = !sPal50 ? 59.94f : 50.0f;
#else
    init.frame_rate = 59.94f;
#endif
    init.display_cycle = 1;
    init.display_latency = 1;
    init.server_mode = 0;
    movie_mwPlyInitSfdFx_func(&init);
    mem_util_set(&config, 0, sizeof(MwsCreateParams));
    config.composition_mode = 0;
    config.file_type = 1;
    config.maximum_bps = 0xC00000;
    config.width = 640;
    config.height = 448;
    config.frame_count = 3;
    config.stream_count = 4;
    config.work_size = movie_mwPlyCalcWorkCprmSfd_func(&config);
    config.work = alloc_from_heap(__OSCurrHeap, config.work_size, "movie.c", VERSION_SELECT(1113, 1146, 1091));
    sPlayer = movie_mwPlyCreateSofdec_func(&config);
    sWork = config.work;
    mem_util_set(&sFrame, 0, sizeof(sFrame));
    sLineCount = 0;
    command = sCommands;
    while (strcmp(movie_script_commands[sLineCount], "end") != 0) {
        char language[2] = "";
        command->type = MOVIE_CMD_CUT;
        if (strncmp(movie_script_commands[sLineCount], "CUT", 3) == 0) {
            pending = movie_parse_number((u8 *)movie_script_commands[sLineCount], 3, 4);
            command->type = MOVIE_CMD_CUT;
            command->param = 0;
            command->frames = 0;
        } else if (strncmp(movie_script_commands[sLineCount], "STRLWAIT", 8) == 0) {
            command->type = MOVIE_CMD_STRL_WAIT;
            command->param = 0;
            command->frames = 0;
        } else if (strncmp(movie_script_commands[sLineCount], "STRL", 4) == 0) {
            command->type = MOVIE_CMD_STRL;
            command->param = 0;
            command->frames = 0;
        } else if (strncmp(movie_script_commands[sLineCount], "MAX", 3) == 0) {
            if (strncmp(movie_script_commands[sLineCount], "MAXON", 5) == 0) {
                command->type = MOVIE_CMD_MAX;
                command->param = 1;
                command->frames = 0;
            } else {
                command->type = MOVIE_CMD_MAX;
                command->param = 0;
                command->frames = 0;
            }
        } else if (strncmp(movie_script_commands[sLineCount], "WAIT_", 5) == 0) {
            command->type = MOVIE_CMD_WAIT;
            command->param = 0;
            command->frames = movie_parse_number((u8 *)movie_script_commands[sLineCount], 5, 4);
        } else if (strncmp(movie_script_commands[sLineCount], "BMP", 3) == 0) {
            command->type = MOVIE_CMD_BMP;
            command->param = movie_parse_number((u8 *)movie_script_commands[sLineCount], 3, 2);
            command->frames = movie_parse_number((u8 *)movie_script_commands[sLineCount], 6, 4);
        } else if (strncmp(movie_script_commands[sLineCount], "CAP", 3) == 0) {
            command->type = MOVIE_CMD_CAPTURE;
            command->param = movie_parse_number((u8 *)movie_script_commands[sLineCount], 3, 2) - 1;
            command->frames = movie_parse_number((u8 *)movie_script_commands[sLineCount], 6, 4);
        } else if (strncmp(movie_script_commands[sLineCount], "BGM", 3) == 0) {
            if (strncmp(movie_script_commands[sLineCount], "BGMED", 5) == 0) {
                command->type = MOVIE_CMD_BGM_END;
                command->param = 0;
                command->frames = 0;
            } else {
                if (strncmp(movie_script_commands[sLineCount], "BGMINM", 6) == 0) {
                    command->type = MOVIE_CMD_BGM_IN_MOVIE;
                } else if (strncmp(movie_script_commands[sLineCount], "BGMIN", 5) == 0) {
                    command->type = MOVIE_CMD_BGM_IN;
                } else if (strncmp(movie_script_commands[sLineCount], "BGMOU", 5) == 0) {
                    command->type = MOVIE_CMD_BGM_OUT;
                }
                command->param = movie_parse_number((u8 *)movie_script_commands[sLineCount], 6, 4);
                command->frames = movie_parse_number((u8 *)movie_script_commands[sLineCount], 11, 4);
            }
        } else {
            sprintf(sMovieFiles[sLineCount], "%s.sfd", movie_script_commands[sLineCount]);
            command->type = MOVIE_CMD_PLAY;
            command->param = 0;
            command->frames = pending;
            pending = 0;
            if (sLanguage != -1) {
                switch (sLanguage) {
                case LANGUAGE_ENGLISH: language[0] = 'e'; break;
                case LANGUAGE_GERMAN: language[0] = 'g'; break;
                case LANGUAGE_FRENCH: language[0] = 'f'; break;
                case LANGUAGE_ITALIAN: language[0] = 'i'; break;
#if VERSION == VERSION_PAL
                case LANGUAGE_SPANISH: language[0] = 's'; break;
#endif
                default: language[0] = 0; break;
                }
                sprintf(path, "%s%s.txt", movie_script_commands[sLineCount], language);
                if (load_open(path, &result) == 0) {
                    sSubtitleFiles[sLineCount] = NULL;
                } else {
                    size = OSRoundUp32B(load_get_size(&result));
                    if (sSubtitleFiles[sLineCount] != NULL) {
                        OSPanic("movie.c", VERSION_SELECT(1223, 1257, 1201), "QA");
                    }
                    sSubtitleFiles[sLineCount] = alloc_zeroed_from_heap(__OSCurrHeap, size, "movie.c", VERSION_SELECT(1224, 1258, 1202));
                    load_read(&result, sSubtitleFiles[sLineCount], size, 0);
                }
            }
        }
        command++;
        sLineCount++;
    }
    command->type = MOVIE_CMD_END;
    command->param = 0;
    command->frames = 0;
    if (VIGetNextField() != 0) {
        VIWaitForRetrace();
    }
    event_set_manager(sPlayMainEventManager);
    event_set("movie_mpeg_play_main", movie_mpeg_play_main, 0, 1);
    event_set_manager(sPlayDispEventManager);
    event_set("movie_mpeg_play_disp", movie_mpeg_play_disp, 0, 1);
    av_system_set_deflicker(sDeflicker);
    sFadeMode = MOVIE_FADE_NONE;
    sFade = 1.0f;
    sFadeStep = 0.0f;
    sStaffRoll = 0;
    sCmdIndex = -1;
    sAdvance = 1;
    sMode = MOVIE_READY;
}
/* fzgx:end movie_mpeg_play_init */

/* fzgx:begin movie_mpeg_play_main */
void movie_mpeg_play_main(void *context) {
    u16 maxDuration;
    MovieCommand *command;
    u32 aram;
    MovieSubtitle subtitle;
    u16 duration;
    f32 frameScale;
    f32 textY;
    s16 start, end;
#if VERSION == VERSION_PAL
    char text[256];
#endif

    maxDuration = 0;

    if (sAdvance != 0) {
        sCmdIndex++;
        if (sCmdIndex >= 30) {
            sCmdIndex = 29;
            sCommands[29].type = MOVIE_CMD_END;
        }
        command = &sCommands[sCmdIndex];
        switch (command->type) {
        case MOVIE_CMD_STRL_WAIT:
            sAdvance = 0;
            break;
        case MOVIE_CMD_STRL:
            if (sStaffRoll == 0) {
#if VERSION == VERSION_PAL
                StaffRollInit(0, 0, OSGetEuRgb60Mode() == 1 ? 0.79f : 0.86f);
#else
                StaffRollInit(0, 0, 0.75f);
#endif
                event_set_manager(sStaffRollMainEventManager);
                event_set("StaffRollMain", StaffRollMain, 0, 2);
                event_set_manager(sStaffRollDispEventManager);
                event_set("StaffRollDisp", StaffRollDisp, 0, 2);
                sStaffRoll = 1;
            }
            break;
        case MOVIE_CMD_MAX:
            if (command->param != 0) {
                sWidth = 640;
                sHeight = 336;
                sPosX = 0;
                sPosY = 0;
                sScaleX = 1.0f;
                sScaleY = 1.0f;
            } else {
                sWidth = movie_display.width;
                sHeight = movie_display.height;
                sPosX = movie_display.x;
                sPosY = movie_display.y;
                sScaleX = movie_display.scale_x;
                sScaleY = movie_display.scale_y;
            }
            break;
        case MOVIE_CMD_WAIT:
            sTimer = command->frames;
            sAdvance = 0;
            break;
        case MOVIE_CMD_PLAY:
            sPlayer->interface->start_fname(sPlayer, sMovieFiles[sCmdIndex]);
            sFadeMode = MOVIE_FADE_IN;
            sFade = 0.0f;
            sFadeStep = 0.016666668f;
            sMode = MOVIE_PLAYING;
            sAdvance = 0;
            break;
        case MOVIE_CMD_BMP:
            sFadeMode = MOVIE_FADE_IN;
            sFade = 0.0f;
            sFadeStep = 0.016666668f;
            sTimer = command->frames;
            sAdvance = 0;
            break;
        case MOVIE_CMD_CAPTURE:
            sFadeMode = MOVIE_FADE_IN;
            sFade = 0.0f;
            sFadeStep = 0.016666668f;
            sTimer = command->frames;
            sAdvance = 0;
            aram = 0xF24000;
            aram += command->param * sCaptureSize;
            DCInvalidateRange(sCapture, sCaptureSize);
            ARQPostRequest(&sArq, 0, 1, 1, aram, (uintptr_t)sCapture, sCaptureSize, 0);
            GXInvalidateTexAll();
            break;
        case MOVIE_CMD_BGM_END:
            sBgmId = 49;
            sBgmSync = 1;
            sBgmMode = MOVIE_BGM_RESUME;
            sound_bgm_play(sound_streams->bgm, 49);
            ADXT_Pause(sound_streams->bgm, 1);
            sBgmWait = 0;
            break;
        case MOVIE_CMD_BGM_IN_MOVIE:
            sBgmId = 40;
            sBgmSync = 1;
            sBgmMode = MOVIE_BGM_IN_AT_END;
            sBgmWait = command->param;
            sBgmFade = command->frames;
            break;
        case MOVIE_CMD_BGM_IN:
            sBgmId = 40;
            sBgmSync = 0;
            sBgmMode = MOVIE_BGM_IN;
            sBgmWait = command->param;
            sBgmFade = command->frames;
            break;
        case MOVIE_CMD_BGM_OUT:
            sBgmSync = 0;
            sBgmMode = MOVIE_BGM_OUT;
            sBgmWait = command->param;
            sBgmFade = command->frames;
            break;
        case MOVIE_CMD_END:
            sMode = MOVIE_ENDED;
            system_cursor.countdown = 1;
            break;
        }
    } else {
        command = &sCommands[sCmdIndex];
    }
    switch (command->type) {
    case MOVIE_CMD_STRL_WAIT:
        if (StaffRollIsFinished() != 0) {
            sAdvance = 1;
        }
        break;
    case MOVIE_CMD_WAIT:
        if (sTimer > 0) {
            sTimer--;
        } else {
            sAdvance = 1;
        }
        break;
    case MOVIE_CMD_BMP:
        if (sTimer == 60) {
            sFadeMode = MOVIE_FADE_OUT;
            sFade = 1.0f;
            sFadeStep = 0.016666668f;
        }
        if (sTimer > 0) {
            sTimer--;
        } else {
            sAdvance = 1;
        }
        break;
    case MOVIE_CMD_CAPTURE:
        if (sTimer == 60) {
            sFadeMode = MOVIE_FADE_OUT;
            sFade = 1.0f;
            sFadeStep = 0.016666668f;
        }
        if (sTimer > 0) {
            sTimer--;
        } else {
            sAdvance = 1;
        }
        break;
    case MOVIE_CMD_PLAY:
        movie_mwPlyGetCurFrm_func(sPlayer, &sFrame);
        movie_mpeg_select_subtitle_file(sCmdIndex);
        frameScale = 30000.0f / sFrame.frame_rate;
        while (sSubtitleText != 0) {
            movie_mpeg_read_subtitle(&subtitle);
            start = subtitle.start * frameScale;
            end = frameScale * (subtitle.start + subtitle.length);
            duration = end - start;
            if (start > sFrame.movie_frame_number || sFrame.movie_frame_number >= end) {
                continue;
            }
            textY = screen_is_wide() ? 360 : 334;
            maxDuration = MAX(duration, maxDuration);
#if VERSION != VERSION_JPN
            if (!sSubtitles) {
                continue;
            }
#endif
            font_reset();
            font_enable_shadow();
            font_enable_flags(FONT_PROPORTIONAL);
            if (sLanguage == LANGUAGE_JAPANESE) {
                font_set_style(4);
            } else {
                font_set_style(2);
                font_set_scale(subtitle.size / 32.0f, subtitle.size / 24.0f);
            }
            font_set_align(TEXT_CENTER);
            font_set_space_scale(0.5f);
#if VERSION == VERSION_PAL
            decode_octal_escapes((char *)subtitle.text, text);
#else
            font_set_furigana_visible(sFurigana);
            font_set_furigana_markup(1);
#endif
            font_set_pos(320.0f, textY + ((subtitle.size + 14) * subtitle.line));
#if VERSION == VERSION_PAL
            font_printf("%s", text);
#else
            font_printf("%s", subtitle.text);
#endif
            font_set_pos(321.0f, textY + ((subtitle.size + 14) * subtitle.line));
#if VERSION == VERSION_PAL
            font_printf("%s", text);
#else
            font_printf("%s", subtitle.text);
#endif
#if VERSION != VERSION_PAL
            font_set_furigana_markup(0);
#endif
        }
        if (sFrame.buffer != NULL) {
            GXInvalidateTexAll();
            GXInitTexObjData(&sTexY, sPlaneY[sBufIndex]);
            GXInitTexObjData(&sTexUV, sPlaneUV[sBufIndex]);
            movie_mwPlyFxCnvFrmY84C44_func(sPlayer, &sFrame, sPlaneY[sBufIndex], sPlaneUV[sBufIndex]);
            DCFlushRangeNoSync(sPlaneY[sBufIndex], sTexSizeY);
            DCFlushRangeNoSync(sPlaneUV[sBufIndex], sTexSizeUV);
            sBufIndex++;
            if (sBufIndex >= 2) {
                sBufIndex = 0;
            }
            movie_mwPlyRelCurFrm_func(sPlayer);
            if (sFrame.movie_frame_number >= movie_mwPlyGetMaxFrameCount_func(sPlayer) - command->frames - 30 && !sFadeMode) {
                sFadeMode = MOVIE_FADE_OUT;
                sFade = 1.0f;
                sFadeStep = 0.016666668f;
            }
        }
        break;
    }
    if (sBgmMode != MOVIE_BGM_NONE && (!sBgmSync || sPlayer->interface->get_stat(sPlayer) == 2)) {
        if (sBgmMode == MOVIE_BGM_IN_AT_END) {
            if (sFrame.movie_frame_number >= movie_mwPlyGetMaxFrameCount_func(sPlayer) - sBgmWait / 2) {
                sound_fade_flags |= SOUND_FADE_BGM_IN;
                sound_stream_fade(SOUND_FADE_BGM_IN, sBgmFade);
                sound_bgm_play(sound_streams->bgm, (u8)sBgmId);
                sBgmMode = MOVIE_BGM_NONE;
            }
        } else if (sBgmWait > 0) {
            sBgmWait--;
        } else if (sBgmWait == 0) {
            switch (sBgmMode) {
            case MOVIE_BGM_IN:
                sound_fade_flags |= SOUND_FADE_BGM_IN;
                sound_stream_fade(SOUND_FADE_BGM_IN, sBgmFade);
                sound_bgm_play(sound_streams->bgm, (u8)sBgmId);
                break;
            case MOVIE_BGM_OUT:
                sound_fade_flags |= SOUND_FADE_BGM_OUT;
                sound_stream_fade(SOUND_FADE_BGM_OUT, sBgmFade);
                break;
            case MOVIE_BGM_RESUME:
                ADXT_Pause(sound_streams->bgm, 0);
                break;
            }
            sBgmMode = MOVIE_BGM_NONE;
        }
    }
    switch (sFadeMode) {
    case MOVIE_FADE_IN:
        if (sFade + sFadeStep < 1.0f) {
            if (command->type != MOVIE_CMD_PLAY || sPlayer->interface->get_stat(sPlayer) == 2) {
                sFade += sFadeStep;
            }
        } else {
            sFade = 1.0f;
            sFadeMode = MOVIE_FADE_NONE;
        }
        if (sVolume == -1 && sMode == MOVIE_PLAYING) {
            sPlayer->interface->set_out_vol(sPlayer, 0);
        } else {
            sPlayer->interface->set_out_vol(sPlayer, sVolume - 999);
        }
        break;
    case MOVIE_FADE_OUT:
        if (sFade - sFadeStep > 0.0f) {
            sFade -= sFadeStep;
        } else {
            sFade = 0.0f;
            sFadeMode = MOVIE_FADE_NONE;
            if (sMode == MOVIE_PLAYING) {
                movie_mpeg_stop();
            }
            sAdvance = 1;
        }
        if (sVolume == -1 && sMode == MOVIE_PLAYING) {
            sPlayer->interface->set_out_vol(sPlayer, (s32)(500.0f * sFade) - 499);
        } else {
            sPlayer->interface->set_out_vol(sPlayer, sVolume - 999);
        }
        break;
    }
}
/* fzgx:end movie_mpeg_play_main */

/* fzgx:begin movie_parse_number */
s16 movie_parse_number(u8 *text, s8 start, s8 count) {
    s16 value = 0;
    s8 i;

    for (i = 0; i < count; i++) {
        value *= 10;
        value += text[start + i] - '0';
    }
    return value;
}
/* fzgx:end movie_parse_number */

/* fzgx:begin movie_mpeg_play_disp */
#define FIFO_Z 0.00010000000474974513f

void movie_mpeg_play_disp(void *context) {
    MovieCommand *entry;
    f32 screenW;
    f32 screenH;
    f32 savedHeight;
    s32 x;
    s32 y;
    f32 right;
    f32 left;
    f32 top;
    f32 bottom;
    f32 width;
    s16 h;
    FontDrawPacket title;
    FontDrawPacket logo;
    FontDrawPacket picture;
    FontDrawPacket fade;

    entry = &sCommands[sCmdIndex];
    if (sBackground != 0) {
#if VERSION == VERSION_PAL
        char *playing[5] = {
            "Now Playing a Movie.",
            "Film abspielen.",
            "Visionnage en cours.",
            "Est\341s viendo una pel\355cula.",
            "Filmato in corso.",
        };

#endif
        SelS_DispSpriteBG();
        sels_disp_button_guide(GUIDE_RETURN);
#if VERSION == VERSION_PAL
        sels_disp_message_bar(playing[main_language]);
#elif VERSION == VERSION_JPN
        sels_disp_message_bar("\203\200\201[\203r\201[\215\304\220\266\222\206\202\305\202\267\201B");
#else
        sels_disp_message_bar("Now Playing a Movie. ");
#endif
        title = sprite_default_packet;
        title.image = BMP_PRO_TOP_PROFILES;
        title.x = 167.0f;
        title.y = 38.0f;
        title.z = 90.0f;
        title.flags = SPRITE_CENTER;
        SprToBuf(&title);
        SelS_DispPolygonBG(NULL);
    }
    if (sLogo != 0) {
        sprite_set_wide_anchor(16);
        logo = sprite_default_packet;
        logo.image = BMP_ADV_CHOSAKU;
        logo.x = 16.0f;
        logo.y = 464.0f;
        logo.z = 0.01f;
        logo.flags = SPRITE_BOTTOM_LEFT;
        logo.alpha = sFade;
        sprite_set_image_rect(&logo, BMP_ADV_CHOSAKU, 0, 0, 250, 34);
        SprToBuf(&logo);
        sprite_clear_wide_anchor();
        sprite_set_wide_anchor(624);
        logo = sprite_default_packet;
        logo.image = BMP_ADV_LOGO_GC_S;
        logo.x = 616.0f;
        logo.y = 424.0f;
        logo.z = 2.0f;
        logo.flags = SPRITE_TOP_RIGHT;
        logo.alpha = sFade;
        SprToBuf(&logo);
        logo.image = BMP_ADV_LOGO_GC_W_S;
        logo.alpha = 0.75f * sFade;
        logo.z = 3.0f;
        SprToBuf(&logo);
        sprite_clear_wide_anchor();
    }
    if (screen_is_wide() != 0) {
        screenW = 640.0f;
        screenH = 360.0f;
    } else {
        screenW = 640.0f;
        screenH = 480.0f;
    }
    savedHeight = screen_2d_set_height(screenH);
    screen_2d_setup_projection();
    switch (entry->type) {
    case MOVIE_CMD_BMP:
    case MOVIE_CMD_CAPTURE:
        sprite_save_wide_anchor();
        sprite_clear_wide_anchor();
        x = sPosX + ((screenW - (s16)(sWidth * sScaleX)) / 2.0f);
        h = sHeight;
        y = sPosY + ((screenH - (s16)(h * sScaleX)) / 2.0f);
        picture = sprite_default_packet;
        width = (sWidth * sScaleX) / 8.0f;
        picture.x = (s16)x;
        picture.y = (480.0f * (s16)y) / screenH;
        picture.z += 0.1f;
        picture.image = BMP_WHITE_MASK8X8;
        picture.scale_x *= width;
        picture.scale_y *= ((480.0f * (h * sScaleY)) / screenH) / 8.0f;
        picture.color = (GXColor){0, 0, 0, 255};
        sprite_draw_now(&picture);
        if (entry->type == MOVIE_CMD_BMP) {
            picture = sprite_default_packet;
            picture.y = (480.0f * (s16)y) / screenH;
            picture.x = (s16)x;
            picture.scale_x *= (sWidth * sScaleX) / 320.0f;
            picture.scale_y *= ((480.0f * (sHeight * sScaleY)) / screenH) / 240.0f;
            picture.image = entry->param + BMP_END_MV_00;
            sprite_draw_now(&picture);
        } else if (entry->type == MOVIE_CMD_CAPTURE) {
            if (entry->param < game_get_capture_count()) {
                picture = sprite_default_packet;
                picture.y = (480.0f * (s16)y) / screenH;
                picture.x = (s16)x;
                picture.scale_x *= (sWidth * sScaleX) / 320.0f;
                picture.scale_y *= ((480.0f * (sHeight * sScaleY)) / screenH) / 224.0f;
                picture.color_add.r = 160;
                picture.color_add.g = 128;
                picture.color_add.b = 80;
                picture.color.r = 160;
                picture.color.g = 160;
                picture.color.b = 160;
                sprite_draw_pixels_now(&picture, 1, 320, 224, sCapture);
            }
        }
        sprite_restore_wide_anchor();
        break;
    case MOVIE_CMD_PLAY:
        if (sPlayer->interface->get_stat(sPlayer) == 2) {
            gx_cache_set_num_tex_gens(2);
            gx_cache_set_tex_coord_gen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, 0, GX_PTIDENTITY);
            gx_cache_set_tex_coord_gen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, 0, GX_PTIDENTITY);
            gx_cache_set_num_tev_stages(4);
#if VERSION != VERSION_JPN
            gx_cache_set_tev_direct(GX_TEVSTAGE0);
            gx_cache_set_tev_direct(GX_TEVSTAGE1);
            gx_cache_set_tev_direct(GX_TEVSTAGE2);
            gx_cache_set_tev_direct(GX_TEVSTAGE3);
#endif
            gx_cache_set_tev_order(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP1, GX_COLOR_NULL);
            gx_cache_set_tev_color_in(GX_TEVSTAGE0, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_C0);
            gx_cache_set_tev_color_op(GX_TEVSTAGE0, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 0, GX_TEVPREV);
            gx_cache_set_tev_alpha_in(GX_TEVSTAGE0, GX_CA_ZERO, GX_CA_TEXA, GX_CA_KONST, GX_CA_A0);
            gx_cache_set_tev_alpha_op(GX_TEVSTAGE0, GX_TEV_SUB, GX_TB_ZERO, GX_CS_SCALE_1, 0, GX_TEVPREV);
            gx_cache_set_tev_kcolor_sel(GX_TEVSTAGE0, GX_TEV_KCSEL_K0);
            gx_cache_set_tev_kalpha_sel(GX_TEVSTAGE0, GX_TEV_KASEL_K0_A);
            gx_cache_set_tev_swap_mode(GX_TEVSTAGE0, GX_TEV_SWAP0, GX_TEV_SWAP1);
            gx_cache_set_tev_order(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP0, GX_COLOR_NULL);
            gx_cache_set_tev_color_in(GX_TEVSTAGE1, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_CPREV);
            gx_cache_set_tev_color_op(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_2, 0, GX_TEVPREV);
            gx_cache_set_tev_alpha_in(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_TEXA, GX_CA_KONST, GX_CA_APREV);
            gx_cache_set_tev_alpha_op(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_2, 0, GX_TEVPREV);
            gx_cache_set_tev_kcolor_sel(GX_TEVSTAGE1, GX_TEV_KCSEL_K1);
            gx_cache_set_tev_kalpha_sel(GX_TEVSTAGE1, GX_TEV_KASEL_K1_A);
            gx_cache_set_tev_swap_mode(GX_TEVSTAGE1, GX_TEV_SWAP0, GX_TEV_SWAP0);
            gx_cache_set_tev_order(GX_TEVSTAGE2, GX_TEXCOORD0, GX_TEXMAP1, GX_COLOR_NULL);
            gx_cache_set_tev_color_in(GX_TEVSTAGE2, GX_CC_ZERO, GX_CC_TEXC, GX_CC_KONST, GX_CC_CPREV);
            gx_cache_set_tev_color_op(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
            gx_cache_set_tev_alpha_in(GX_TEVSTAGE2, GX_CA_ZERO, GX_CA_TEXA, GX_CA_KONST, GX_CA_APREV);
            gx_cache_set_tev_alpha_op(GX_TEVSTAGE2, GX_TEV_SUB, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
            gx_cache_set_tev_kcolor_sel(GX_TEVSTAGE2, GX_TEV_KCSEL_K2);
            gx_cache_set_tev_kalpha_sel(GX_TEVSTAGE2, GX_TEV_KASEL_K2_A);
            gx_cache_set_tev_swap_mode(GX_TEVSTAGE2, GX_TEV_SWAP0, GX_TEV_SWAP2);
            gx_cache_set_tev_order(GX_TEVSTAGE3, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
            gx_cache_set_tev_color_in(GX_TEVSTAGE3, GX_CC_CPREV, GX_CC_APREV, GX_CC_KONST, GX_CC_ZERO);
            gx_cache_set_tev_color_op(GX_TEVSTAGE3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
            gx_cache_set_tev_alpha_in(GX_TEVSTAGE3, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO);
            gx_cache_set_tev_alpha_op(GX_TEVSTAGE3, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
            gx_cache_set_tev_swap_mode(GX_TEVSTAGE3, GX_TEV_SWAP0, GX_TEV_SWAP0);
            gx_cache_set_tev_kcolor_sel(GX_TEVSTAGE3, GX_TEV_KCSEL_K3);
            { GXColorS10 tev_color_reg1 = {-111, 0, -138, 68};
              GXSetTevColorS10(GX_TEVREG0, tev_color_reg1); }
            { GXColor konst_color_0 = {102, 0, 255, 50};
              gx_cache_set_tev_kcolor(GX_KCOLOR0, konst_color_0); }
            { GXColor konst_color_1 = {148, 0, 148, 148};
              gx_cache_set_tev_kcolor(GX_KCOLOR1, konst_color_1); }
            { GXColor konst_color_2 = {203, 0, 5, 207};
              gx_cache_set_tev_kcolor(GX_KCOLOR2, konst_color_2); }
            { GXColor konst_color_3 = {0, 255, 0, 0};
              gx_cache_set_tev_kcolor(GX_KCOLOR3, konst_color_3); }
            gx_cache_set_tev_swap_mode_table(GX_TEV_SWAP0, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA);
            gx_cache_set_tev_swap_mode_table(GX_TEV_SWAP1, GX_CH_RED, GX_CH_ALPHA, GX_CH_ALPHA, GX_CH_ALPHA);
            gx_cache_set_tev_swap_mode_table(GX_TEV_SWAP2, GX_CH_RED, GX_CH_RED, GX_CH_ALPHA, GX_CH_RED);
            gx_cache_set_num_chans(0);
            gx_cache_set_num_ind_stages(0);
            gx_cache_set_z_mode(1, GX_ALWAYS, 0);
            gx_cache_set_blend_mode(GX_BM_BLEND, GX_BL_ONE, GX_BL_ZERO, GX_LO_CLEAR);
            gx_cache_load_tex_obj(&sTexY, GX_TEXMAP0);
            gx_cache_load_tex_obj(&sTexUV, GX_TEXMAP1);
            gxutil_draw_noop();
            gxutil_set_vtx_desc_direct(GX_VA_BIT(GX_VA_POS) | GX_VA_BIT(GX_VA_TEX0));
            gxutil_set_vtx_attr_fmt(GX_VTXFMT0, GX_VA_POS, GX_POS_XYZ, GX_F32, 0);
            gxutil_set_vtx_attr_fmt(GX_VTXFMT0, GX_VA_TEX0, GX_TEX_ST, GX_S16, 0);
            gx_cache_set_cull_mode(GX_CULL_BACK);
            GXBegin(GX_QUADS, GX_VTXFMT0, 4);
            h = sHeight;
            left = sPosX + ((screenW - (sWidth * sScaleX)) / 2.0f);
            top = sPosY + ((screenH - (h * sScaleX)) / 2.0f);
            right = left + (sWidth * sScaleX);
            GXPosition3f32(right, top, FIFO_Z);
            GXTexCoord2u16(1, 0);
            GX_WRITE_F32(right);
            bottom = top + (h * sScaleY);
            GX_WRITE_F32(bottom);
            GX_WRITE_F32(FIFO_Z);
            GXTexCoord2u16(1, 1);
            GXPosition3f32(left, bottom, FIFO_Z);
            GXTexCoord2u16(0, 1);
            GXPosition3f32(left, top, FIFO_Z);
            GXTexCoord2u16(0, 0);
            gx_cache_invalidate();
        }
        break;
    }
    sprite_save_wide_anchor();
    sprite_clear_wide_anchor();
    fade = sprite_default_packet;
    fade.x = (s16)(sPosX + ((screenW - (s16)(sWidth * sScaleX)) / 2.0f));
    fade.y = (480.0f * (s16)(sPosY + ((screenH - (s16)(sHeight * sScaleX)) / 2.0f))) / screenH;
    fade.z = 0.10001f;
    fade.scale_x = (sWidth * sScaleX) / 8.0f;
    fade.scale_y = ((480.0f * (sHeight * sScaleY)) / screenH) / 8.0f;
    fade.flags = SPRITE_TOP_LEFT;
    fade.image = BMP_WHITE_MASK8X8;
    fade.color = (GXColor){0, 0, 0, 0};
    fade.alpha = 1.0f - sFade;
    sprite_draw_now(&fade);
    sprite_restore_wide_anchor();
    screen_2d_set_height(savedHeight);
}
/* fzgx:end movie_mpeg_play_disp */

/* fzgx:begin movie_mpeg_stop */
void movie_mpeg_stop(void) {
    sPlayer->interface->stop(sPlayer);
    sMode = MOVIE_READY;
    sPauseReq = 0;
}
/* fzgx:end movie_mpeg_stop */

/* fzgx:begin movie_mpeg_play_exit */
void movie_mpeg_play_exit(void) {
    MwsPlayer *player;
    u8 i;
    s8 n;

    if (sMode == MOVIE_PLAYING) {
        player = sPlayer;
        player->interface->stop(player);
        sMode = MOVIE_READY;
        sPauseReq = 0;
    }
    player = sPlayer;
    player->interface->destroy(player);
    movie_mwPlyFinishSfdFx_func();
    sPlayer = 0;
    alloc_free_to_heap(__OSCurrHeap, sWork, "movie.c", VERSION_SELECT(1945, 2001, 1911));
    sWork = 0;
    sSubtitleText = 0;

    while ((n = sLineCount) >= 0) {
        if (sSubtitleFiles[n] != 0) {
            alloc_free_to_heap(__OSCurrHeap, sSubtitleFiles[n], "movie.c", VERSION_SELECT(1951, 2007, 1917));
        }
        sSubtitleFiles[sLineCount] = 0;
        sLineCount--;
    }

    for (i = 0; i < 2; i++) {
        if (sPlaneY[i] != 0) {
            alloc_free_to_heap(__OSCurrHeap, sPlaneY[i], "movie.c", VERSION_SELECT(1957, 2013, 1923));
            sPlaneY[i] = 0;
        }
        if (sPlaneUV[i] != 0) {
            alloc_free_to_heap(__OSCurrHeap, sPlaneUV[i], "movie.c", VERSION_SELECT(1958, 2014, 1924));
            sPlaneUV[i] = 0;
        }
    }
    if (sCapture != 0) {
        alloc_free_to_heap(__OSCurrHeap, sCapture, "movie.c", VERSION_SELECT(1960, 2016, 1926));
        sCapture = 0;
    }
    StaffRollStop();
    event_set_manager(sStaffRollMainEventManager);
    event_exit();
    event_set_manager(sStaffRollDispEventManager);
    event_exit();
    event_set_manager(sPlayMainEventManager);
    event_exit();
    event_set_manager(sPlayDispEventManager);
    event_exit();
    av_system_set_deflicker(1);
    sMode = MOVIE_STOPPED;
}
/* fzgx:end movie_mpeg_play_exit */

/* fzgx:begin movie_mpeg_select_subtitle_file */
void movie_mpeg_select_subtitle_file(s8 index) {
    sSubtitleText = sSubtitleFiles[index];
}
/* fzgx:end movie_mpeg_select_subtitle_file */

/* fzgx:begin movie_mpeg_read_subtitle */
u32 movie_mpeg_read_subtitle(MovieSubtitle *subtitle) {
    u32 count;
    s32 bracket;
    s16 i;
    u8 c;

    count = 0;
    bracket = 0;
    sscanf(sSubtitleText, "%d,%d,%d,%d,%255c", &subtitle->start, &subtitle->length,
                &subtitle->size, &subtitle->line, subtitle->text);
    if (subtitle->start == -1) {
        sSubtitleText = 0;
    } else {
        i = 0;
        while ((c = subtitle->text[i]) != '*' && i < 255) {
            if (c == '[') {
                bracket = 1;
            } else if (c == ']') {
                bracket = 0;
            }
            i++;
            if (bracket == 0) {
                count++;
            }
        }
        subtitle->text[i] = 0;
        sSubtitleText = strchr(sSubtitleText, '\n') + 1;
    }
    if (sLanguage == LANGUAGE_JAPANESE) {
        count = (count >> 1) & 0x7f;
    }
    return count;
}
/* fzgx:end movie_mpeg_read_subtitle */

/* fzgx:begin movie_pause_for_disc_error */
void movie_pause_for_disc_error(void) {
    MwsPlayer *player;

    if (sPrevDiscErrorBeginCallback != 0) {
        sPrevDiscErrorBeginCallback();
    }
    player = sPlayer;
    if (player != 0) {
        player->interface->pause(player, 1);
    }
}
/* fzgx:end movie_pause_for_disc_error */

/* fzgx:begin movie_resume_after_disc_error */
void movie_resume_after_disc_error(void) {
    MwsPlayer *player;

    if (sPrevDiscErrorBeginCallback != 0) {
        sPrevDiscErrorEndCallback();
    }
    player = sPlayer;
    if (player != 0) {
        player->interface->pause(player, 0);
    }
}
/* fzgx:end movie_resume_after_disc_error */
