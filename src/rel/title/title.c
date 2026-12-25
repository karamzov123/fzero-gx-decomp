#include "game/track_id.h"
#include "game/load_command.h"
#include "game/game_camera.h"
#include "game/sound_id.h"
#include "dolphin/gx/GXEnum.h"
#include "game/sprite_flags.h"
#include "game/image_id.h"
#include "game/race_mode.h"
#include "rel/main_rel/sprite_api.h"
#include "rel/main_rel/game_api.h"
#include "rel/main_rel/alloc_api.h"
#include "dol/render.h"
#include "dol/av.h"
#include "dol/lg.h"
#include "rel/main_rel/_prolog_c_api.h"
#include "rel/main_rel/_prolog_d_api.h"
#include "rel/main_rel/game_b_api.h"
#include "rel/main_rel/font_api.h"
#include "rel/main_rel/light_api.h"
#include "rel/main_rel/spline_c_api.h"
#include "rel/title/operation_api.h"
#include "rel/title/operation_b_api.h"
#include "rel/title/name_entry_api.h"
#include "rel/main_rel/screen.h"
#include "dol/gx_state_cache.h"
#include "rel/main_rel/camera_api.h"
#include "font_color.h"
#include "rel/main_rel/screen_effect_api.h"
#include "rel/main_rel/car_api.h"
#include "rel/main_rel/background_api.h"
#include "rel/main_rel/sound_api.h"
#include "rel/main_rel/driver_api.h"
#include "rel/main_rel/memcard_api.h"
#include "rel/main_rel/enemy_ctrl_api.h"
#include "rel/main_rel/spline_api.h"
#include "types.h"
#include "game/scene_models.h"
#include "game/memcard_request.h"
#include "game/race_state.h"
#include "game/save_data.h"
#include "game/pad_state.h"
#include "game/movie_display.h"
#include "game/rel_module.h"
#include "game/race_select.h"
#include "rel/main_rel/load_api.h"
#include "rel/main_rel/bitmap_api.h"
#include "rel/main_rel/sound_se.h"
#include "dolphin/gx/GXFunc.h"
#include "dolphin/vi.h"
#include "dol/gxutil.h"
#include "dolphin/os/OSTime.h"
#include "dolphin/os/OSCache.h"
#include "dol/mathutil.h"
#include "msl/string.h"
#include "msl/stdio.h"
#include "dolphin/os/OSError.h"
#include "rel/main_rel/heap.h"
#include "dolphin/gx/GXStruct.h"
#include "game/pad.h"
#include "font.h"
#include "version.h"
#include "game/rand.h"
#include "rel/main_rel/task_manager.h"

#include "game/mode.h"

#include "game/system_cursor.h"
#include "rel/main_rel/ghost_api.h"
extern u8 debug_save_buffer[];
#include "game/sound_streams.h"

#include "game/game_main.h"

#include "mathutil_data.h"
#include "game/language.h"

extern void GXInitTexObj(void *obj, void* image_ptr, u16 width, u16 height, u32 format, u32 wrap_s, u32 wrap_t, u8 mipmap);
#if VERSION == VERSION_PAL
#include "game/tv_mode.h"
#define FRAMES(n) tv_scale_frame_count(n)
#else
#define FRAMES(n) (n)
#endif
extern void game_init_race_state(RaceState *setup, u8 lap_count, u8 time_limit_laps, u8 course_or_cup, u8 next_game_mode, u8 racers, u32 flags);
#ifdef __MWERKS__
#else
#endif
#if VERSION == VERSION_JPN
extern s32 prog_update_question(void);
#define GAME_DATA_READY() prog_update_question()
#else
extern s32 prog_update_question(void *);
#define GAME_DATA_READY() prog_update_question(title_event_manager)
#endif

void title_demo_race_setup(RaceState *obj);

/* debug state names (nothing in the module reads the table) */
char *title_state_names[45] = {
    "NON", "MASTER RECV", "MASTER SEND", "SLAVE SEND", "SLAVE RECV", "INIT", "TEST", "TESTEND",
    "SETUP", "SETUP_DONE", "SETUP_COUNTER", "SETUP_CNT_DONE", "UNLINK", "COIN", "ENTRY_WAIT",
    "CHALLENGER", "CHALLENGER_OK", "ENTRY", "ENTRY_OK", "SINGLECHECK", "SINGLECHECK_OK",
    "COURSE", "COURSE_OK", "COURSE_DATA", "COURSE_DATA_OK", "MACHINE", "MACHINE_OK", "CONFIG",
    "CONFIG_OK", "COUNTERADJUST", "LINKWAIT", "LINKWAITOK", "LINKSEL", "LINKDELIVERYSTART",
    "LINKDELIVERY", "LINKDELIVERYOK", "LINKSELOK", "COURSEVIEW", "COURSEVIEW_OK", "LINKREQ",
    "LINKSTANDBY", "LINKOK", "LINK", "PAUSE", "ERROR",
};

void title_warning_init(void);
void title_warning_main(void);
void title_warning_exit(void);
void title_logo_init(void);
void title_logo_main(void);
void title_logo_exit(void);
void title_demo_init(void);
void title_demo_main(void);
void title_demo_exit(void);
void title_menu_init(void);
void title_menu_main(void);
void title_menu_exit(void);
void title_title_init(void);
void title_title_main(void);
void title_title_exit(void);
void title_prog_init(void);
void title_prog_main(void);
void title_prog_exit(void);
void title_memcard_init(void);
void title_memcard_main(void);
void title_memcard_exit(void);
void title_operation_init(void);
void title_operation_main(void);
void title_operation_exit(void);
void title_rating_init(void);
void title_rating_main(void);
void title_rating_exit(void);
void title_card_init(void);
void title_card_main(void);
void title_card_exit(void);
void title_ranking_init(void);
void title_ranking_main(void);
void title_ranking_exit(void);
void title_movie_init(void);
void title_movie_main(void);
void title_movie_exit(void);
#if VERSION == VERSION_PAL
void title_sel50_60_init(void);
void title_sel50_60_main(void);
void title_sel50_60_exit(void);
#endif

SubmodeEntry title_scenes[] = {
    { "prog", title_prog_init, title_prog_main, title_prog_exit },
    { "memcard", title_memcard_init, title_memcard_main, title_memcard_exit },
    { "title", title_title_init, title_title_main, title_title_exit },
    { "demo", title_demo_init, title_demo_main, title_demo_exit },
    { "menu", title_menu_init, title_menu_main, title_menu_exit },
    { "logo", title_logo_init, title_logo_main, title_logo_exit },
    { "warning", title_warning_init, title_warning_main, title_warning_exit },
    { "operation", title_operation_init, title_operation_main, title_operation_exit },
    { "rating", title_rating_init, title_rating_main, title_rating_exit },
    { "card", title_card_init, title_card_main, title_card_exit },
    { "ranking", title_ranking_init, title_ranking_main, title_ranking_exit },
    { "movie", title_movie_init, title_movie_main, title_movie_exit },
#if VERSION == VERSION_PAL
    { "sel50_60", title_sel50_60_init, title_sel50_60_main, title_sel50_60_exit },
#endif
};

/* Demo text: {frames to wait, command}; 6 ends the list. */
typedef struct {
    s16 wait;
    s16 cmd;
} TitleStep;

static TitleStep title_steps[2] = { { 11040, 0 }, { 300, 6 } };

/* .bss objects of title.c, named by retail offset. The scalars with an initializer come first. */
u8 title_demo_is_start_pressed = 0;  /* demo: START was pressed */
u8 title_leaves_attract_loop = 0;  /* Start pressed, leave the attract loop */
u8 title_shows_press_start = 0;  /* "press start" is shown */
f32 title_demo_menu_files_queued = 0.0f;
void *title_light_buf = 0;  /* light work */
u8 title_fire_buffer_index = 0;  /* fire buffer being read */
u8 title_fire_texels[2 * 256] __attribute__((aligned(32)));  /* fire I8 texture, double buffered */
f32 title_inverse_logo_alpha;
s16 title_demo_course;  /* demo course */
int title_demo_frames_left;  /* demo text frames left */
int title_demo_step;  /* demo text step */
u8 title_demo_race_start_cleared;
TaskManager *title_main_event_manager;
TaskManager *title_event_manager;
u8 title_cleared_u8;
u8 title_is_fading_to_menu;
u16 title_logo_frames_left;  /* logo frames left */
u8 title_logo_step;   /* logo step */
u8 title_logo_fading_out;
u8 title_scene_is_ending;
s32 title_memcard_state_frames;  /* frames in this memory card state */
u8 title_memcard_previous_state;
u32 title_memcard_mount_tries;  /* tries */
/* title_memcard_state[0] */
#define TITLE_CARD_START 0
#define TITLE_CARD_MOUNT 1
#define TITLE_CARD_LOAD_DEBUG_FILE 2  /* nothing goes to it */
#define TITLE_CARD_LOADING_DEBUG_FILE 3
#define TITLE_CARD_MOUNTED 4
#define TITLE_CARD_CHECK_SPACE 5
#define TITLE_CARD_CHECK_FILE 6  /* nothing goes to it */
#define TITLE_CARD_CHECKING_FILE 7
#define TITLE_CARD_NO_CARD 8
#define TITLE_CARD_ASK_NO_CARD 9  /* start without loading? */
#define TITLE_CARD_NOT_LOADED 10
#define TITLE_CARD_RETRY 11
#define TITLE_CARD_ASK_INSERT_CARD 12
#define TITLE_CARD_CANCELLED 13
#define TITLE_CARD_CANCELLED_NOT_LOADED 14
#define TITLE_CARD_LOAD 15
#define TITLE_CARD_LOADING 16
#define TITLE_CARD_NO_FILE 17
#define TITLE_CARD_CHECK_ROOM 18
#define TITLE_CARD_NEW_FILE 19
#define TITLE_CARD_ASK_NEW_FILE 20
#define TITLE_CARD_NO_SPACE 21
#define TITLE_CARD_ASK_NO_SPACE 22  /* continue without saving? */
#define TITLE_CARD_NO_SPACE_NOT_SAVED 23
#define TITLE_CARD_SAVE_NEW_FILE 24
#define TITLE_CARD_ENTER_NAME_MESSAGE 25
#define TITLE_CARD_OPEN_NAME_ENTRY 26
#define TITLE_CARD_NAME_ENTRY 27
#define TITLE_CARD_CARD_REMOVED 28
#define TITLE_CARD_SAVING_NEW_FILE 29
#define TITLE_CARD_NEW_FILE_REFUSED 30
#define TITLE_CARD_ASK_WITHOUT_FILE 31  /* continue without saving? */
#define TITLE_CARD_WITHOUT_FILE 32
#define TITLE_CARD_CARD_DAMAGED 33
#define TITLE_CARD_ASK_CARD_DAMAGED 34
#define TITLE_CARD_WRONG_DEVICE 35
#define TITLE_CARD_ASK_WRONG_DEVICE 36
#define TITLE_CARD_CHECK_LAST_SLOT 37
#define TITLE_CARD_SPACE_WARNING 38
#define TITLE_CARD_DONE 39
#define TITLE_CARD_DONE_WAIT 40
#define TITLE_CARD_LEAVE 41
u8 title_memcard_state[2]; /* memory card state; nothing reads the second byte */
u8 title_memcard_has_file;
s32 title_memcard_free_blocks;
s32 title_memcard_free_files;
#if VERSION != VERSION_JPN
s32 title_memcard_result;   /* last memory card result */
#endif
u8 title_memcard_yes_no_cursor;   /* yes/no cursor, 1 = no */
s32 title_memcard_message_timer;
u8 title_entered_name[0x20];  /* the entered name */
s32 title_light_event;  /* light task */
s32 title_license_card_disp_event;  /* license card display event */
#if VERSION == VERSION_PAL
/* The letter tables title_find_half_width_char uses for the selected language. */
char *title_wide_upper;
char *title_wide_lower;
char *title_upper;
char *title_lower;
#endif
/* Unknown retail object: nothing in the module reads it. */
u32 title_unused_six_words[6];

#define TEX_WIDTH(image) (bitmap_get_image_width(image))
#define TEX_HEIGHT(image) ((bitmap_get_image_height(image) >> 2) & 0x3FFF)

static void draw_press_start_image(void) {
    FontDrawPacket packet;
    packet = sprite_default_packet;
    packet.image = BMP_ADV_START;
    sprite_set_image_rect(&packet, packet.image, 0, TEX_HEIGHT(packet.image) * 3, TEX_WIDTH(packet.image), TEX_HEIGHT(packet.image));
    packet.x = 320.0f;
    packet.y = 362.0f;
    packet.z = 1.0f;
    packet.flags = SPRITE_TOP;
    SprToBuf(&packet);
}

/* The blinking "press start" line. */
#if VERSION == VERSION_JPN
#define PRESS_START_LIT (game_frame_count & 0x18)
#else
#define PRESS_START_LIT (title_shows_press_start && (game_frame_count & 0x18))
#endif

static void draw_press_start(void) {
    sprite_set_wide_anchor(320);
    if (PRESS_START_LIT) {
        draw_press_start_image();
    }
    sprite_clear_wide_anchor();
}

/* Byte offset of a texel in the tiled 16x16 I8 fire texture; buf picks the buffer.
   Tiles past the end of a buffer give texel zero. */
static inline u32 fire_offset(u32 x, u32 y, u32 buf) {
    u32 tile = ((x / 8) + (y / 4) * 2) * 32;
    u32 tile_x = x % 8;
    u32 tile_y = y % 4;

    return tile > 255 ? 0 : tile + tile_y * 8 + tile_x + buf * 256;
}

/* Advances the fire texture one frame and sets up the stages that draw it over the logo. */
void title_logo_fire_callback(const FontDrawPacket *packet, FontVertex *vertices) {
    u32 y;
    u32 x;
    s32 heat;
    u32 i;
    u32 texel;
    u32 next;
    u32 tex_obj[8];

    gx_cache_set_num_tex_gens(2);
    gx_cache_set_num_tev_stages(3);
    gx_cache_set_num_ind_stages(0);
    gx_cache_set_tev_swap_mode_table(GX_TEV_SWAP0, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA);
    gx_cache_set_tev_swap_mode_table(GX_TEV_SWAP1, GX_CH_RED, GX_CH_RED, GX_CH_RED, GX_CH_BLUE);
    gx_cache_set_tev_direct(GX_TEVSTAGE1);
    gx_cache_set_tex_coord_gen2(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, GX_IDENTITY, 0, GX_PTIDENTITY);
    gx_cache_set_tev_swap_mode(GX_TEVSTAGE1, GX_TEV_SWAP0, GX_TEV_SWAP1);
    gx_cache_set_tev_order(GX_TEVSTAGE1, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    gx_cache_set_tev_color_in(GX_TEVSTAGE1, GX_CC_TEXC, GX_CC_TEXA, GX_CC_TEXC, GX_CC_ZERO);
    gx_cache_set_tev_color_op(GX_TEVSTAGE1, GX_TEV_COMP_R8_GT, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVREG2);
    gx_cache_set_tev_alpha_in(GX_TEVSTAGE1, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    gx_cache_set_tev_alpha_op(GX_TEVSTAGE1, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    next = (title_fire_buffer_index ^ 1) * 256;

    /* the bottom rows: one hot texel in eight, the others cool down */
    for (i = 0; i < 16; i++) {
        texel = fire_offset(i, 14, title_fire_buffer_index);
        if (i % 8 == (OSGetTick() & 7)) {
            heat = 255;
        } else if (title_fire_texels[texel] > 40) {
            heat = title_fire_texels[texel] - 40;
        } else {
            heat = 0;
        }
        title_fire_texels[texel] = heat;
        title_fire_texels[fire_offset(i, 15, title_fire_buffer_index)] = 0;
    }

    /* every texel becomes the weighted mean of its neighbours, one row up in the other buffer */
    for (y = 1; y < 15; y++) {
        for (x = 0; x < 16; x++) {
            s32 center = fire_offset(x, y, title_fire_buffer_index);
            s32 right = fire_offset(x + 1, y, title_fire_buffer_index);
            s32 left = fire_offset(x - 1, y, title_fire_buffer_index);
            s32 below = fire_offset(x, y + 1, title_fire_buffer_index);
            s32 above = fire_offset(x, y - 1, title_fire_buffer_index);

            heat = (title_fire_texels[center] + title_fire_texels[right] + title_fire_texels[left]) * 2;
            heat += title_fire_texels[below] + title_fire_texels[above];
            heat = heat * 9 / 64;
            if (heat > 255) {
                heat = 255;
            }
            title_fire_texels[fire_offset(x, y - 1, title_fire_buffer_index ^ 1)] = heat;
        }
    }

    DCFlushRange(title_fire_texels + next, 256);
    GXInitTexObj(tex_obj, title_fire_texels + next, 16, 16, GX_TF_I8, GX_MIRROR, GX_MIRROR, 0);
    gx_cache_load_tex_obj(tex_obj, GX_TEXMAP1);
    title_fire_buffer_index ^= 1;
    mathutil_mtxA_push();
    mathutil_mtxA_from_translate_xyz(0.0f, 0.4f, 0.0f);
    mathutil_mtxA_scale_xyz(3.5f, 0.67f, 1.0f);
    GXLoadTexMtxImm(av_system_mathutil_data->mtxA, GX_TEXMTX0, GX_MTX2x4);
    GXLoadTexMtxImm(av_system_mathutil_data->mtxA, GX_PTTEXMTX0, GX_MTX3x4);
    mathutil_mtxA_pop();
    gx_cache_set_tev_swap_mode(GX_TEVSTAGE2, GX_TEV_SWAP0, GX_TEV_SWAP0);
    gx_cache_set_tex_coord_gen2(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX0, GX_TEXMTX0, 0, GX_PTIDENTITY);
    gx_cache_set_tev_direct(GX_TEVSTAGE2);
    gx_cache_set_tev_order(GX_TEVSTAGE2, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR0A0);
    gx_cache_set_tev_color_in(GX_TEVSTAGE2, GX_CC_ZERO, GX_CC_TEXC, GX_CC_C2, GX_CC_CPREV);
    gx_cache_set_tev_color_op(GX_TEVSTAGE2, GX_TEV_SUB, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
    gx_cache_set_tev_alpha_in(GX_TEVSTAGE2, GX_CA_ZERO, GX_CA_ZERO, GX_CA_ZERO, GX_CA_APREV);
    gx_cache_set_tev_alpha_op(GX_TEVSTAGE2, GX_TEV_ADD, GX_TB_ZERO, GX_CS_SCALE_1, 1, GX_TEVPREV);
}

/* The fire logo: the burning pass, then the plain logo over it. */
static void draw_logo(f32 alpha) {
    FontDrawPacket packet;
    sprite_set_wide_anchor(320);
    packet = sprite_default_packet;
    packet.image = BMP_ADVGC_LOGO_GC;
    packet.x = 320.0f;
    packet.y = 120.0f;
    packet.z = 2.0f;
    packet.flags = SPRITE_TOP;
    packet.color.r = 255;
    packet.color.g = 255;
    packet.color.b = 255;
    packet.alpha = alpha;
    packet.flags |= SPRITE_CALLBACK;
    packet.vertex_callback = title_logo_fire_callback;
    SprToBuf(&packet);
    packet.flags &= ~SPRITE_CALLBACK;
    packet.image = BMP_ADVGC_LOGO_GC_W;
    packet.alpha = 0.75f * alpha;
    packet.z = 3.0f;
    SprToBuf(&packet);
    title_inverse_logo_alpha = 1.0f - alpha;
    sprite_clear_wide_anchor();
}

/* The copyright line. */
static void draw_copyright(void) {
    FontDrawPacket packet;
    sprite_set_wide_anchor(96);
    packet = sprite_default_packet;
    packet.image = BMP_ADV_CHOSAKU;
    packet.x = 16.0f;
    packet.y = 464.0f;
    packet.z = 0.01f;
    packet.flags = SPRITE_BOTTOM_LEFT;
    sprite_set_image_rect(&packet, BMP_ADV_CHOSAKU, 0, 0, 250, 34);
    SprToBuf(&packet);
    sprite_clear_wide_anchor();
    sprite_set_wide_anchor(544);
    title_inverse_logo_alpha = 1.0f;
    sprite_clear_wide_anchor();
}

/* Choose what follows the attract loop: the opening movie on every other pass, else the demo race. */
static void title_start_movie_or_demo(void) {
    switch (movie_display.opening) {
    case 1:
    case 3:
        mode_next_submode = SMD_TITLE_MOVIE;
        break;
    case 0:
    case 2:
    default:
        mode_next_submode = SMD_TITLE_DEMO;
        break;
    }
    movie_display.opening = (movie_display.opening + 1) & 3;
    if (mode_next_submode == SMD_TITLE_DEMO) {
        game_set_race_mode(RACE_MODE_NO_RECORD);
        game_init_race_state(0, 3, 1, title_demo_course, MD_TITLE, 30, 0);
        game_set_player_cars(0, 0, 0, 0);
        game_request_start(title_demo_race_setup, 1);
        screen_fade_set_alpha(1.0f);
        game_set_demo_player_car_count(1);
    }
}

/* Look for Start on the first `count` connected pads and make that port the active player. */
static s32 check_start(GamePad *pad, PADStatus *status, s32 count) {
    s32 port;
    for (port = 0; port < count; port++, status++, pad++) {
        if (status->err == 0 && (pad->pressed.buttons & (1 << PAD_START))) {
            race_select.port = port;
            return 1;
        }
    }
    return 0;
}

s32 title_demo_race_update(RaceState *race) {
    if (title_demo_frames_left != 0) {
        title_demo_frames_left--;
    } else {
        title_demo_step++;
        title_demo_frames_left = FRAMES(title_steps[title_demo_step].wait);
    }
    if (title_steps[title_demo_step].cmd == 6) {
        race->flags &= ~RACE_FLAG_SUSPENDED;
        return 2;
    }
    if (title_steps[title_demo_step].cmd == 0) {
        race->flags &= ~RACE_FLAG_SUSPENDED;
    } else {
        race->flags |= RACE_FLAG_SUSPENDED;
        font_reset();
        font_set_align(TEXT_CENTER | TEXT_MIDDLE);
        font_enable_shadow();
        font_set_z(0.1f);
        switch (title_steps[title_demo_step].cmd) {
        case 1:
            font_set_pos(320.0f, 120.0f);
            font_print("NINTENDO");
            break;
        case 2:
            font_set_pos(320.0f, 360.0f);
            font_print("AMUSEMENT VISION");
            break;
        case 3:
            font_set_pos(320.0f, 240.0f);
            font_print("F-ZERO for GC");
            break;
        case 4:
            font_set_pos(320.0f, 120.0f);
            font_print("NINTENDO");
            font_set_pos(320.0f, 240.0f);
            font_print("F-ZERO for GC");
            font_set_pos(320.0f, 360.0f);
            font_print("AMUSEMENT VISION");
            break;
        case 5:
            font_set_pos(320.0f, 200.0f);
            font_print("WELCOME TO");
            font_set_pos(320.0f, 240.0f);
            font_print("OVER 2000km/h WORLD!");
            break;
        }
        font_disable_shadow();
    }
    check_start(pad_buttons, pad_status, 1);
    return 0;
}

s32 title_demo_race_check_end(RaceState *race) {
    return 0;
}

s32 title_demo_race_update_paused(void) {
    title_demo_is_start_pressed = 1;
    check_start(pad_buttons, pad_status, 1);
    return 6;
}

s32 title_demo_race_start(RaceState *race) {
    title_demo_race_start_cleared = 0;
    hud_hide_all();
    return 0;
}

void title_demo_race_setup(RaceState *race) {
    race->race_update = title_demo_race_update;
    race->race_update_paused = title_demo_race_update_paused;
    race->check_race_end = title_demo_race_check_end;
    race->race_start_init = title_demo_race_start;
    title_demo_frames_left = 0;
    title_demo_step = -1;
    camera_set_type(CAMERA_TYPE_LIVE, 0);
    race->flags |= VERSION_SELECT(0x8208109, 0x8208109, 0x208109);
    sound_bgm_play(sound_streams->bgm, TRACK_ADV_GC);
}

extern void title_mode_main(void);
extern void title_mode_draw(void);
extern void title_submode_init(void);

void _prolog(void) {
    title_main_event_manager = alloc_from_heap(__OSCurrHeap, TASK_MANAGER_SIZE(0x80), "title.c", VERSION_SELECT(753, 764, 751));
    title_event_manager = alloc_from_heap(__OSCurrHeap, TASK_MANAGER_SIZE(0x80), "title.c", VERSION_SELECT(754, 765, 752));
    event_init(title_main_event_manager, 0x80);
    event_init(title_event_manager, 0x80);
    load_mode_bitmaps(mode_current);
    rel_loader_mode_main = title_mode_main;
    rel_loader_mode_draw = title_mode_draw;
    rel_loader_submode_init = title_submode_init;
    title_cleared_u8 = 0;
    if (mode_prev == MD_MOVIE && movie_display.skipped != 0) {
        race_select.port = 0;
        mode_next = MD_SEL;
    } else {
        mode_next_submode = SMD_TITLE_LOGO;
    }
    title_is_fading_to_menu = 0;
    debug_text_clear();
}

/* Nobody has left the attract loop yet. */
#if VERSION == VERSION_JPN
#define LOOP_RUNS_ON (title_leaves_attract_loop == 0)
#else
#define LOOP_RUNS_ON (title_shows_press_start == 0 || title_leaves_attract_loop == 0)
#endif

void title_mode_main(void) {
    if (mode_next != -1 || mode_next_submode != -1) {
        return;
    }
    if (LOOP_RUNS_ON) {
        if (title_is_fading_to_menu == 0) {
            if (title_shows_press_start == 0) {
                return;
            }
            if (check_start(pad_buttons, pad_status, 1) == 0) {
                return;
            }
            if (fade_is_active() == 0 || fade_is_fade_in() != 0) {
                fade_begin(SCREEN_FADE_OUT, 15, title_event_manager);
            }
            title_is_fading_to_menu = 1;
            return;
        }
        if (fade_is_active() != 0) {
            return;
        }
    }
    if (!game_prog_question_started) {
        prog_start_question();
        game_prog_question_started = 1;
    }
    race_select.flags = 0;
    mode_next = MD_SEL;
    title_is_fading_to_menu = 0;
    title_leaves_attract_loop = 0;
    game_first_boot = 0;
}

void title_mode_draw(void) {
    event_set_manager(title_main_event_manager);
    event_exec();
    timer_set_main_events_done();
    event_set_manager(title_event_manager);
    event_exec();
}

/* Load the game data that is kept for good. */
static void title_init_game_data(void) {
    if (!game_data_initialized) {
        debug_save_reset();
        memcard_reset_game_data();
        game_progress_init();
        game_data_initialized = 1;
    }
}

void _epilog(void) {
    title_init_game_data();
    if (game_is_initialized()) {
        game_exit();
    }
    event_set_manager(title_main_event_manager);
    event_exit();
    event_set_manager(title_event_manager);
    event_exit();
    load_free_mode_bitmaps(mode_current);
}

/* Start scene mode_current_submode: install its main and exit handlers and run its init. */
void title_submode_init(void) {
    int scene = mode_current_submode - SMD_TITLE_PROG;
    rel_loader_submode_main = title_scenes[scene].main;
    rel_loader_submode_exit = title_scenes[scene].exit;
    title_scenes[scene].init();
}

void title_warning_init(void) {
}

void title_warning_main(void) {
}

void title_warning_exit(void) {
}

/* 15-bit random number. */
void title_logo_init(void) {
    char name[0x20];

    if (mode_prev_submode != SMD_TITLE_RATING) {
        bitmap_load(IMAGE_GROUP_LOGO);
    }
    title_logo_frames_left = 30;
    if (game_first_boot == 0) {
        title_shows_press_start = 1;
        title_logo_step = 0;
    } else {
        title_logo_step = 1;
    }
    switch ((rand15() >> 8) % 14) {
    case 0: title_demo_course = 1; break;
    case 1: title_demo_course = 16; break;
    case 2: title_demo_course = 8; break;
    case 3: title_demo_course = 26; break;
    case 4: title_demo_course = 5; break;
    case 5: title_demo_course = 14; break;
    case 6: title_demo_course = 7; break;
    case 7: title_demo_course = 11; break;
    case 8: title_demo_course = 13; break;
    case 9: title_demo_course = 3; break;
    case 10: title_demo_course = 15; break;
    case 11: title_demo_course = 10; break;
    case 12: title_demo_course = 29; break;
    case 13: title_demo_course = 9; break;
    case 14: title_demo_course = 27; break;
    default: title_demo_course = 1; break;
    }

    if (movie_display.opening == 0 || movie_display.opening == 2) {
        s8 i;
        load_free_all_slots();
        load_queue_reset_aram_cursor();
        bitmap_preload(IMAGE_GROUP_ADV);
        bitmap_preload(IMAGE_GROUP_ADVGC);
        stage_preload(title_demo_course, 0);
        background_preload(title_demo_course, 0);
        car_preload_common_textures();
        car_preload_crash_models();
        for (i = 0; i < 41; i++) {
            char file_name_buf[0x20];
            sprintf(name, "vehicle/%s_e.arc.lz", car_get_file_name(i, file_name_buf, 0));
            load_queue_file(name, LOAD_CMD_FILE);
        }
        scene_models_preload_effects();
        scene_models_preload(SCENE_MODELS_RACE);
    } else {
        load_free_all_slots();
        bitmap_preload(IMAGE_GROUP_ADV);
        bitmap_preload(IMAGE_GROUP_END);
        load_queue_file("movie/story00.txt", LOAD_CMD_FILE);
        load_queue_file("movie/story01A.txt", LOAD_CMD_FILE);
        load_queue_file("vehicle/vehicle_sel.arc.lz", LOAD_CMD_FILE);
        scene_models_preload(SCENE_MODELS_SEL);
        bitmap_preload(IMAGE_GROUP_SEL);
        bitmap_preload(IMAGE_GROUP_SEL1P);
        bitmap_preload(IMAGE_GROUP_SEL4P);
        bitmap_preload(IMAGE_GROUP_SELGF);
        bitmap_preload(IMAGE_GROUP_SEL1W);
        bitmap_preload(IMAGE_GROUP_SELTA);
    }
    screen_fade_set_alpha(0.0f);
    sound_mode_init();
}

typedef struct {
    char *name;
    char *help;
    s32 mode;
} TitleMenuItem;

/* debug menu entries (nothing in the module reads the table) */
TitleMenuItem title_menu_items[13] = {
    { "\203Z\203\214\203N\203^", "\203f\203t\203H\203\213\203g\203Z\203\214\203N\203^\202\311\223\374\202\350\202\334\202\267", 1 },
    { "\203Z\203\214\203N\203^2", "\203Z\203J\203\223\203h\203Z\203\214\203N\203^\202\311\223\374\202\350\202\334\202\267", -2 },
    { "AC\203Z\203\214\203N\203^", "AC\203Z\203\214\203N\203^\202\311\223\374\202\350\202\334\202\267", -4 },
    { "\203\200\201[\203r\201[\203e\203X\203g", "\203\200\201[\203r\201[\202\360\202\335\202\334\202\267", 8 },
    { "\203J\203X\203^\203}\203C\203Y", "\203J\203X\203^\203}\203C\203Y\202\360\202\250\202\261\202\310\202\242\202\334\202\267", 5 },
    { "\202\255\202\351\202\334\202\242\202\353Change", "\216\324\202\314\220F\202\360\225\317\202\246\202\334\202\267", 6 },
    { "\203X\203g\201[\203\212\201[\203\202\201[\203h", "\203X\203g\201[\203\212\201[\203\202\201[\203h\202\360\202\315\202\266\202\337\202\334\202\267", 9 },
    { "\203\212\203v\203\214\203C", "\203\212\203v\203\214\203C\212\323\217\334\203\202\201[\203h\202\305\202\267", 12 },
    { "\203I\203v\203V\203\207\203\223", "\203Q\201[\203\200\202\314\220\335\222\350\202\360\225\317\202\246\202\334\202\267", 3 },
    { "\203p\203C\203\215\203b\203g\203\202\201[\203h", "\203p\203C\203\215\203b\203g\203\202\201[\203h\202\311\223\374\202\350\202\334\202\267", 13 },
    { "\225\\\217\262\221\344\203\202\201[\203h", "\225\\\217\262\221\344\202\305\202\267", 14 },
    { "\203C\203\223\203^\203r\203\205\201[\203\202\201[\203h", "\203C\203\223\203^\203r\203\205\201[\203\202\201[\203h\202\305\202\267", 16 },
    { "\203e\203X\203g\203\202\201[\203h", "\203e\203X\203g\203\202\201[\203h\202\311\223\374\202\350\202\334\202\267", 4 },
};

/* memory card messages: English, German, French, Spanish, Italian, Japanese. The strings are
 * static and separate, not table literals: retail keeps every repeated text as its own copy */
#if VERSION == VERSION_JPN
static char mes_nocard_e[] = "There is no Memory Card in SLOT. ";
#else
static char mes_nocard_e[] =
    "A Memory Card is not inserted in SLOT.\n"
    "Please properly insert a Memory Card.";
#endif
#if VERSION == VERSION_PAL
static char mes_nocard_g[] =
    "Es ist keine Memory Card (Speicherkarte)\n"
    "in SLOT eingesteckt. Bitte\n"
    "stecke eine Memory Card\n"
    " (Speicherkarte) in SLOT ein.";
static char mes_nocard_f[] =
    "Aucune Memory Card (carte m\351moire)\n"
    " n'est d\351tect\351e. Veuillez ins\351rer\n"
    " une Memory Card (carte m\351moire).";
static char mes_nocard_s[] =
    "No se ha detectado ninguna Memory Card\n"
    " (tarjeta de memoria). Inserta una Memory Card.";
static char mes_nocard_i[] =
    "Nello Slot A non \350 inserita\n"
    "alcuna Memory Card (Scheda Memoria). Inserisci una\n"
    "Memory Card (Scheda Memoria).";
#else
static char mes_nocard_g[] = "NOCARD GER";
static char mes_nocard_f[] = "NOCARD FRA";
static char mes_nocard_s[] = "NOCARD SPA";
static char mes_nocard_i[] = "NOCARD ITA";
#endif
static char mes_nocard_j[] =
    "SLOT\202\311\203\201\203\202\203\212\201[\203J\201[\203h\202\252\214\251[\202\335]\202\302\202\251\202\350\202\334\202\271\202\361\201B\n"
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\314\220\332[\202\271\202\302]\221\261[\202\274\202\255]\202\360\212m[\202\251\202\255]\224F[\202\311\202\361]\202\265\202\304\202\255\202\276\202\263\202\242\201B";
#if VERSION == VERSION_JPN
static char mes_wrongdevice_e[] =
    "The device in SLOT is not supported. \n"
    "Replace with a Memory Card. ";
#else
static char mes_wrongdevice_e[] =
    "The device in SLOT is not supported.\n"
    "Please insert a Memory Card.";
#endif
#if VERSION == VERSION_PAL
static char mes_wrongdevice_g[] =
    "Das Objekt in SLOT wird nicht als\n"
    "Memory Card (Speicherkarte) anerkannt.\n"
    "Bitte stecke eine Memory Card ein.";
static char mes_wrongdevice_f[] =
    "L'objet ins\351r\351 dans le SLOT n'est pas valide.\n"
    "Remplacez-le par une Memory Card (carte m\351moire).";
static char mes_wrongdevice_s[] =
    "El objeto insertado en la SLOT no es v\341lido.\n"
    "Inserta una Memory Card (tarjeta de memoria).";
static char mes_wrongdevice_i[] =
    "L'oggetto presente nello SLOT non \350 idoneo.\n"
    "Inserisci una Memory Card (Scheda Memoria) idonea.";
#else
static char mes_wrongdevice_g[] = "WRONGDEVICE GER";
static char mes_wrongdevice_f[] = "WRONGDEVICE FRA";
static char mes_wrongdevice_s[] = "WRONGDEVICE SPA";
static char mes_wrongdevice_i[] = "WRONGDEVICE ITA";
#endif
static char mes_wrongdevice_j[] =
    "SLOT\202\311\202\315\n"
    "\203\201\203\202\203\212\201[\203J\201[\203h\210\310[\202\242]\212O[\202\252\202\242]\202\314\202\340\202\314\202\252\202\263\202\263\202\301\202\304\202\242\202\334\202\267\201B\n"
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\360\202\263\202\265\202\304\202\255\202\276\202\263\202\242\201B";
#if VERSION == VERSION_JPN
static char mes_fatal_e[] =
    "An error has occurred. \n"
    "\n"
    "Turn the power off and refer to the\n"
    "Nintendo GameCube Instruction Booklet\n"
    "for more information. ";
#else
static char mes_fatal_e[] =
    "A fatal error has occured.\n"
    "Turn the power off and refer to the Nintendo GameCube\n"
    "hardware manual for details. ";
#endif
static char mes_fatal_g[] = "FATAL GER";
static char mes_fatal_f[] = "FATAL FRA";
static char mes_fatal_s[] = "FATAL SPA";
static char mes_fatal_i[] = "FATAL ITA";
static char mes_fatal_j[] =
    "\222v[\202\277]\226\275[\202\337\202\242]\223I[\202\304\202\253]\202\310\203G\203\211\201[\202\252\213N[\202\250]\202\261\202\350\202\334\202\265\202\275\201B\n"
    "\n"
    "\226{[\202\331\202\361]\221\314[\202\275\202\242]\202\314\203p\203\217\201[\203{\203^\203\223\202\360\211\237[\202\250]\202\265\202\304\n"
    "\223d[\202\305\202\361]\214\271[\202\260\202\361]\202\360\202n\202e\202e\202\311\202\265\201A\n"
    "\226{[\202\331\202\361]\221\314[\202\275\202\242]\202\314\216\346[\202\306]\202\350\210\265[\202\240\202\302\202\251]\202\242\220\340[\202\271\202\302]\226\276[\202\337\202\242]\217\221[\202\265\202\345]\202\314\n"
    "\216w[\202\265]\216\246[\202\266]\202\311\217][\202\265\202\275\202\252]\202\301\202\304\202\255\202\276\202\263\202\242\201B";
#if VERSION == VERSION_JPN
static char mes_version_e[] = "Version Error. ";
#else
static char mes_version_e[] =
    "This data version is incorrect.\n"
    "Save game data again in the Game Data menu in Options. ";
#endif
static char mes_version_g[] = "VERSION GER";
static char mes_version_f[] = "VERSION FRA";
static char mes_version_s[] = "VERSION SPA";
static char mes_version_i[] = "VERSION ITA";
static char mes_version_j[] =
    "\203f\201[\203^\202\314\203o\201[\203W\203\207\203\223\202\252\210\341[\202\277\202\252]\202\242\202\334\202\267\201B\n"
    "\203I\203v\203V\203\207\203\223\202\314\203Q\201[\203\200\203f\201[\203^\202\305\n"
    "\203f\201[\203^\202\360\203Z\201[\203u\202\265\222\274[\202\310\202\250]\202\265\202\304\202\255\202\276\202\263\202\242\201B";
#if VERSION == VERSION_USA
static char mes_caption_load_retry_e[] =
    "\203\237 \201c Continue without loading\n"
    "  \203\262 \201c Try again ";
#elif VERSION == VERSION_PAL
static char mes_caption_load_retry_e[] =
    "\203\237 \201c Continue without loading\n"
    " \203\262 \201c Try again ";
#else
static char mes_caption_load_retry_e[] =
    "\203\237 \201c Continue without loading\n"
    "\203\262 \201c Retry";
#endif
#if VERSION == VERSION_PAL
static char mes_caption_load_retry_g[] =
    "\203\237-Knopf: Ohne Laden fortfahren\n"
    "\203\262-Knopf: Wiederholen";
static char mes_caption_load_retry_f[] =
    "\203\237: Continuer sans charger\n"
    "\203\262: R\351essayer";
static char mes_caption_load_retry_s[] =
    "\203\237: continuar sin cargar el archivo\n"
    "\203\262: volver a intentarlo";
static char mes_caption_load_retry_i[] =
    "\203\237: Prosegui senza caricare\n"
    "\203\262: Riprova";
#else
static char mes_caption_load_retry_g[] = "CAPTION_LOAD_RETRY GER";
static char mes_caption_load_retry_f[] = "CAPTION_LOAD_RETRY FRA";
static char mes_caption_load_retry_s[] = "CAPTION_LOAD_RETRY SPA";
static char mes_caption_load_retry_i[] = "CAPTION_LOAD_RETRY ITA";
#endif
static char mes_caption_load_retry_j[] = "\203\237\201c\203\215\201[\203h\202\271\202\270\202\311\217I[\202\250]\202\355\202\351 \203\262\201c\203\212\203g\203\211\203C";
#if VERSION == VERSION_JPN
static char mes_caption_save_retry_e[] =
    "\203\237 \201c Continue without saving\n"
    "\203\262 \201c Retry";
#else
static char mes_caption_save_retry_e[] =
    "\203\237 \201c Continue without saving\n"
    "\203\262 \201c Try again ";
#endif
#if VERSION == VERSION_PAL
static char mes_caption_save_retry_g[] =
    "\203\237-Knopf: Ohne Speichern fortfahren\n"
    " \203\262-Knopf: Wiederholen";
static char mes_caption_save_retry_f[] =
    "\203\237: Continuer sans sauvegarder\n"
    "\203\262: R\351essayer";
static char mes_caption_save_retry_s[] =
    "\203\237: continuar sin guardar\n"
    "\203\262: volver a intentarlo";
static char mes_caption_save_retry_i[] =
    "\203\237: Prosegui senza salvare\n"
    "\203\262: Riprova";
#else
static char mes_caption_save_retry_g[] = "CAPTION_SAVE_RETRY GER";
static char mes_caption_save_retry_f[] = "CAPTION_SAVE_RETRY FRA";
static char mes_caption_save_retry_s[] = "CAPTION_SAVE_RETRY SPA";
static char mes_caption_save_retry_i[] = "CAPTION_SAVE_RETRY ITA";
#endif
static char mes_caption_save_retry_j[] = "\203\237\201c\203Z\201[\203u\202\271\202\270\202\311\217I[\202\250]\202\355\202\351 \203\262\201c\203\212\203g\203\211\203C";
#if VERSION == VERSION_JPN
static char mes_caption_list_retry_e[] =
    "\203\237 \201c Quit without reading the list\n"
    "\203\262 \201c Retry";
#else
static char mes_caption_list_retry_e[] =
    "\203\237 \201c Continue without saving\n"
    "\203\262 \201c Try again";
#endif
#if VERSION == VERSION_PAL
static char mes_caption_list_retry_g[] =
    "\203\237-Knopf: Ohne Speichern fortfahren\n"
    " \203\262-Knopf: Wiederholen";
static char mes_caption_list_retry_f[] =
    "\203\237: Continuer sans sauvegarder\n"
    "\203\262: R\351essayer";
static char mes_caption_list_retry_s[] =
    "\203\237: continuar sin guardar\n"
    "\203\262: volver a intentarlo";
static char mes_caption_list_retry_i[] =
    "\203\237: Prosegui senza salvare\n"
    "\203\262: Riprova";
#else
static char mes_caption_list_retry_g[] = "CAPTION_LIST_RETRY GER";
static char mes_caption_list_retry_f[] = "CAPTION_LIST_RETRY FRA";
static char mes_caption_list_retry_s[] = "CAPTION_LIST_RETRY SPA";
static char mes_caption_list_retry_i[] = "CAPTION_LIST_RETRY ITA";
#endif
static char mes_caption_list_retry_j[] = "\203\237\201c\203\212\203X\203g\202\360\216\346[\202\306]\202\347\202\270\202\311\217I[\202\250]\202\355\202\351 \203\262\201c\203\212\203g\203\211\203C";
#if VERSION == VERSION_JPN
static char mes_caption_delete_retry_e[] =
    "\203\237 \201c Continue without deleting\n"
    "\203\262 \201c Retry";
#else
static char mes_caption_delete_retry_e[] =
    "\203\237 \201c Continue without erasing\n"
    "\203\262 \201c Try again ";
#endif
#if VERSION == VERSION_PAL
static char mes_caption_delete_retry_g[] =
    "\203\237-Knopf: Ohne L\366schen fortfahren\n"
    " \203\262-Knopf: Wiederholen ";
static char mes_caption_delete_retry_f[] =
    "\203\237: Continuer sans effacer\n"
    "\203\262: R\351essayer";
static char mes_caption_delete_retry_s[] =
    "\203\237: continuar sin borrar\n"
    "\203\262: volver a intentarlo";
static char mes_caption_delete_retry_i[] =
    "\203\237: Prosegui senza cancellare\n"
    " \203\262: Riprova";
#else
static char mes_caption_delete_retry_g[] = "CAPTION_DELETE_RETRY GER";
static char mes_caption_delete_retry_f[] = "CAPTION_DELETE_RETRY FRA";
static char mes_caption_delete_retry_s[] = "CAPTION_DELETE_RETRY SPA";
static char mes_caption_delete_retry_i[] = "CAPTION_DELETE_RETRY ITA";
#endif
static char mes_caption_delete_retry_j[] = "\203\237\201c\217\301[\202\257]\202\263\202\270\202\311\217I[\202\250]\202\355\202\351 \203\262\201c\203\212\203g\203\211\203C";
#if VERSION == VERSION_JPN
static char mes_caption_delete_retry2_e[] =
    "\203\237 \201c Continue without checking\n"
    "\203\262 \201c Retry";
#else
static char mes_caption_delete_retry2_e[] =
    "\203\237 \201c Continue without checking\n"
    "\203\262 \201c Try again ";
#endif
static char mes_caption_delete_retry2_g[] = "CAPTION_DELETE_RETRY GER";
static char mes_caption_delete_retry2_f[] = "CAPTION_DELETE_RETRY FRA";
static char mes_caption_delete_retry2_s[] = "CAPTION_DELETE_RETRY SPA";
static char mes_caption_delete_retry2_i[] = "CAPTION_DELETE_RETRY ITA";
static char mes_caption_delete_retry2_j[] = "\203\237\201c\203`\203F\203b\203N\202\271\202\270\202\311\217I[\202\250]\202\355\202\351 \203\262\201c\203\212\203g\203\211\203C";
#if VERSION == VERSION_JPN
static char mes_caption_load_retry_choice_e[] =
    "\203\237 \201c Continue without loading\n"
    "\203\262 \201c Retry\n"
    "\203\264 \201c Choose a Slot";
#else
static char mes_caption_load_retry_choice_e[] =
    "\203\237 \201c Continue without loading\n"
    "\203\262 \201c Try again\n"
    "\203\264 \201c Choose Slot ";
#endif
#if VERSION == VERSION_PAL
static char mes_caption_load_retry_choice_g[] =
    "\203\237-Knopf: Ohne Laden fortfahren\n"
    " \203\262-Knopf: Wiederholen\n"
    " \203\264-Knopf: Steckplatz w\344hlen";
static char mes_caption_load_retry_choice_f[] =
    "\203\237: Continuer sans charger\n"
    "\203\262: R\351essayer\n"
    "\203\264: Choisir le Slot";
static char mes_caption_load_retry_choice_s[] =
    "\203\237: continuar sin cargar el archivo\n"
    "\203\262: volver a intentarlo\n"
    "\203\264: elegir ranura";
static char mes_caption_load_retry_choice_i[] =
    "\203\237: Prosegui senza caricare\n"
    "\203\262: Riprova\n"
    "\203\264: Scegli Slot";
#else
static char mes_caption_load_retry_choice_g[] = "CAPTION_LOAD_RETRY_CHOICE GER";
static char mes_caption_load_retry_choice_f[] = "CAPTION_LOAD_RETRY_CHOICE FRA";
static char mes_caption_load_retry_choice_s[] = "CAPTION_LOAD_RETRY_CHOICE SPA";
static char mes_caption_load_retry_choice_i[] = "CAPTION_LOAD_RETRY_CHOICE ITA";
#endif
static char mes_caption_load_retry_choice_j[] =
    "\203\237\201c\203\215\201[\203h\202\271\202\270\202\311\217I[\202\250]\202\355\202\351\n"
    "\203\262\201c\203\212\203g\203\211\203C \203\264\201c\203X\203\215\203b\203g\202\360\221I[\202\246\202\347]\202\324";
#if VERSION == VERSION_JPN
static char mes_caption_save_retry_choice_e[] =
    "\203\237 \201c Continue without saving\n"
    "\203\262 \201c Retry\n"
    "\203\264 \201c Choose a Slot";
#else
static char mes_caption_save_retry_choice_e[] =
    "\203\237 \201c Continue without saving\n"
    "\203\262 \201c Try again\n"
    "\203\264 \201c Choose Slot ";
#endif
#if VERSION == VERSION_PAL
static char mes_caption_save_retry_choice_g[] =
    "\203\237-Knopf: Ohne Speichern fortfahren\n"
    " \203\262-Knopf: Wiederholen\n"
    " \203\264-Knopf: Steckplatz w\344hlen";
static char mes_caption_save_retry_choice_f[] =
    "\203\237: Continuer sans sauvegarder\n"
    "\203\262: R\351essayer\n"
    "\203\264: Choisir le Slot";
static char mes_caption_save_retry_choice_s[] =
    "\203\237: continuar sin guardar\n"
    "\203\262: volver a intentarlo\n"
    "\203\264: elegir ranura";
static char mes_caption_save_retry_choice_i[] =
    "\203\237: Prosegui senza salvare\n"
    "\203\262: Riprova\n"
    "\203\264: Scegli Slot";
#else
static char mes_caption_save_retry_choice_g[] = "CAPTION_SAVE_RETRY_CHOICE GER";
static char mes_caption_save_retry_choice_f[] = "CAPTION_SAVE_RETRY_CHOICE FRA";
static char mes_caption_save_retry_choice_s[] = "CAPTION_SAVE_RETRY_CHOICE SPA";
static char mes_caption_save_retry_choice_i[] = "CAPTION_SAVE_RETRY_CHOICE ITA";
#endif
static char mes_caption_save_retry_choice_j[] =
    "\203\237\201c\203Z\201[\203u\202\271\202\270\202\311\217I[\202\250]\202\355\202\351\n"
    "\203\262\201c\203\212\203g\203\211\203C \203\264\201c\203X\203\215\203b\203g\202\360\221I[\202\246\202\347]\202\324";
#if VERSION == VERSION_JPN
static char mes_caption_list_retry_choice_e[] =
    "\203\237 \201c Quit without reading the list\n"
    "\203\262 \201c Retry";
#else
static char mes_caption_list_retry_choice_e[] =
    "\203\237 \201c Continue without saving\n"
    "\203\262 \201c Try again ";
#endif
#if VERSION == VERSION_PAL
static char mes_caption_list_retry_choice_g[] =
    "\203\237-Knopf: Ohne Speichern fortfahren\n"
    " \203\262-Knopf: Wiederholen\n"
    " \203\264-Knopf: Steckplatz w\344hlen";
static char mes_caption_list_retry_choice_f[] =
    "\203\237: Continuer sans sauvegarder\n"
    "\203\262: R\351essayer\n"
    "\203\264: Choisir le Slot";
static char mes_caption_list_retry_choice_s[] =
    "\203\237: continuar sin guardar\n"
    "\203\262: volver a intentarlo\n"
    "\203\264: elegir ranura";
static char mes_caption_list_retry_choice_i[] =
    "\203\237: Prosegui senza salvare\n"
    "\203\262: Riprova\n"
    "\203\264: Scegli Slot";
#else
static char mes_caption_list_retry_choice_g[] = "CAPTION_LIST_RETRY_CHOICE GER";
static char mes_caption_list_retry_choice_f[] = "CAPTION_LIST_RETRY_CHOICE FRA";
static char mes_caption_list_retry_choice_s[] = "CAPTION_LIST_RETRY_CHOICE SPA";
static char mes_caption_list_retry_choice_i[] = "CAPTION_LIST_RETRY_CHOICE ITA";
#endif
static char mes_caption_list_retry_choice_j[] =
    "\203\237\201c\203\212\203X\203g\202\360\216\346[\202\306]\202\347\202\270\202\311\217I[\202\250]\202\355\202\351\n"
    "\203\262\201c\203\212\203g\203\211\203C";
#if VERSION == VERSION_JPN
static char mes_caption_delete_retry_choice_e[] =
    "\203\237 \201c Continue without deleting\n"
    "\203\262 \201c Retry\n"
    "\203\264 \201c Choose a Slot";
#else
static char mes_caption_delete_retry_choice_e[] =
    "\203\237 \201c Continue without erasing\n"
    "\203\262 \201c Try again\n"
    "\203\264 \201c Choose Slot ";
#endif
#if VERSION == VERSION_PAL
static char mes_caption_delete_retry_choice_g[] =
    "\203\237-Knopf: Ohne L\366schen fortfahren\n"
    " \203\262-Knopf: Wiederholen\n"
    " \203\264-Knopf: Steckplatz w\344hlen";
static char mes_caption_delete_retry_choice_f[] =
    "\203\237: Continuer sans effacer\n"
    "\203\262: R\351essayer\n"
    "\203\264: Choisir le Slot";
static char mes_caption_delete_retry_choice_s[] =
    "\203\237: continuar sin borrar\n"
    "\203\262: volver a intentarlo\n"
    "\203\264: elegir ranura";
static char mes_caption_delete_retry_choice_i[] =
    "\203\237: Prosegui senza cancellare\n"
    "\203\262: Riprova\n"
    "\203\264: Scegli Slot";
#else
static char mes_caption_delete_retry_choice_g[] = "CAPTION_DELETE_RETRY_CHOICE GER";
static char mes_caption_delete_retry_choice_f[] = "CAPTION_DELETE_RETRY_CHOICE FRA";
static char mes_caption_delete_retry_choice_s[] = "CAPTION_DELETE_RETRY_CHOICE SPA";
static char mes_caption_delete_retry_choice_i[] = "CAPTION_DELETE_RETRY_CHOICE ITA";
#endif
static char mes_caption_delete_retry_choice_j[] =
    "\203\237\201c\217\301[\202\257]\202\263\202\270\202\311\217I[\202\250]\202\355\202\351\n"
    "\203\262\201c\203\212\203g\203\211\203C \203\264\201c\203X\203\215\203b\203g\202\360\221I[\202\246\202\347]\202\324";
#if VERSION == VERSION_JPN
static char mes_caption_delete_retry_choice2_e[] =
    "\203\237 \201c Continue without checking\n"
    "\203\262 \201c Retry\n"
    "\203\264 \201c Choose a Slot";
#else
static char mes_caption_delete_retry_choice2_e[] =
    "\203\237 \201c Continue without checking\n"
    "\203\262 \201c Try again\n"
    "\203\264 \201c Choose Slot ";
#endif
static char mes_caption_delete_retry_choice2_g[] = "CAPTION_DELETE_RETRY_CHOICE GER";
static char mes_caption_delete_retry_choice2_f[] = "CAPTION_DELETE_RETRY_CHOICE FRA";
static char mes_caption_delete_retry_choice2_s[] = "CAPTION_DELETE_RETRY_CHOICE SPA";
static char mes_caption_delete_retry_choice2_i[] = "CAPTION_DELETE_RETRY_CHOICE ITA";
static char mes_caption_delete_retry_choice2_j[] =
    "\203\237\201c\203`\203F\203b\203N\202\271\202\270\202\311\217I[\202\250]\202\355\202\351\n"
    "\203\262\201c\203\212\203g\203\211\203C \203\264\201c\203X\203\215\203b\203g\202\360\221I[\202\246\202\347]\202\324";
#if VERSION == VERSION_JPN
static char mes_caption_a_e[] = "Please press \203\237. ";
#else
static char mes_caption_a_e[] = "Please press the \203\237 Button. ";
#endif
#if VERSION == VERSION_PAL
static char mes_caption_a_g[] = "\203\237-Knopf dr\374cken.";
static char mes_caption_a_f[] = "Appuyez sur \203\237.";
static char mes_caption_a_s[] = "Pulsa \203\237.";
static char mes_caption_a_i[] = "Premi \203\237.";
#else
static char mes_caption_a_g[] = "CAPTION_A GER";
static char mes_caption_a_f[] = "CAPTION_A FRA";
static char mes_caption_a_s[] = "CAPTION_A SPA";
static char mes_caption_a_i[] = "CAPTION_A ITA";
#endif
static char mes_caption_a_j[] = "\203\237\202\360\211\237[\202\250]\202\265\202\304\202\255\202\276\202\263\202\242\201B";
#if VERSION == VERSION_JPN
static char mes_caption_a2_e[] = "\203\237 \201c Delete. ";
#else
static char mes_caption_a2_e[] = "\203\237 \201c Delete file";
#endif
#if VERSION == VERSION_PAL
static char mes_caption_a2_g[] = "\203\237-Knopf: L\366schen";
static char mes_caption_a2_f[] = "\203\237: Effacer";
static char mes_caption_a2_s[] = "\203\237: borrar";
static char mes_caption_a2_i[] = "\203\237: Cancella";
#else
static char mes_caption_a2_g[] = "CAPTION_A GER";
static char mes_caption_a2_f[] = "CAPTION_A FRA";
static char mes_caption_a2_s[] = "CAPTION_A SPA";
static char mes_caption_a2_i[] = "CAPTION_A ITA";
#endif
static char mes_caption_a2_j[] = "\203\237\201c\217\301[\202\257]\202\267";
#if VERSION == VERSION_JPN
static char mes_caption_load_choice_e[] =
    "\203\237 \201c Continue without loading\n"
    "\203\264 \201c Choose a Slot";
#else
static char mes_caption_load_choice_e[] =
    "\203\237 \201c Continue without loading\n"
    "\203\264 \201c Choose a Slot ";
#endif
#if VERSION == VERSION_PAL
static char mes_caption_load_choice_g[] =
    "\203\237-Knopf: Ohne Laden fortfahren\n"
    " \203\264-Knopf: Steckplatz w\344hlen";
static char mes_caption_load_choice_f[] =
    "\203\237: Continuer sans charger\n"
    "\203\264: Choisir le Slot";
static char mes_caption_load_choice_s[] =
    "\203\237: continuar sin cargar el archivo\n"
    "\203\264: elegir ranura";
static char mes_caption_load_choice_i[] =
    "\203\237: Prosegui senza caricare\n"
    "\203\264: Scegli Slot";
#else
static char mes_caption_load_choice_g[] = "CAPTION_LOAD_CHOICE GER";
static char mes_caption_load_choice_f[] = "CAPTION_LOAD_CHOICE FRA";
static char mes_caption_load_choice_s[] = "CAPTION_LOAD_CHOICE SPA";
static char mes_caption_load_choice_i[] = "CAPTION_LOAD_CHOICE ITA";
#endif
static char mes_caption_load_choice_j[] =
    "\203\237\201c\203\215\201[\203h\202\271\202\270\202\311\217I[\202\250]\202\355\202\351\n"
    "\203\264\201c\203X\203\215\203b\203g\202\360\221I[\202\246\202\347]\202\324";
#if VERSION == VERSION_JPN
static char mes_caption_save_choice_e[] =
    "\203\237 \201c Continue without saving\n"
    "\203\264 \201c Choose a Slot";
#else
static char mes_caption_save_choice_e[] =
    "\203\237 \201c Continue without saving\n"
    "\203\264 \201c Choose a Slot ";
#endif
#if VERSION == VERSION_PAL
static char mes_caption_save_choice_g[] =
    "\203\237-Knopf: Ohne Speichern fortfahren\n"
    " \203\264-Knopf: Steckplatz w\344hlen";
static char mes_caption_save_choice_f[] =
    "\203\237: Continuer sans sauvegarder\n"
    "\203\264: Choisir le Slot";
static char mes_caption_save_choice_s[] =
    "\203\237: continuar sin guardar\n"
    "\203\264: elegir ranura";
static char mes_caption_save_choice_i[] =
    "\203\237: Prosegui senza salvare\n"
    "\203\264: Scegli Slot";
#else
static char mes_caption_save_choice_g[] = "CAPTION_SAVE_CHOICE GER";
static char mes_caption_save_choice_f[] = "CAPTION_SAVE_CHOICE FRA";
static char mes_caption_save_choice_s[] = "CAPTION_SAVE_CHOICE SPA";
static char mes_caption_save_choice_i[] = "CAPTION_SAVE_CHOICE ITA";
#endif
static char mes_caption_save_choice_j[] =
    "\203\237\201c\203Z\201[\203u\202\271\202\270\202\311\217I[\202\250]\202\355\202\351\n"
    "\203\264\201c\203X\203\215\203b\203g\202\360\221I[\202\246\202\347]\202\324";
#if VERSION == VERSION_JPN
static char mes_caption_list_choice_e[] = "\203\237 \201c Quit without reading the list";
#else
static char mes_caption_list_choice_e[] = "\203\237 \201c Continue without saving";
#endif
#if VERSION == VERSION_PAL
static char mes_caption_list_choice_g[] = "\203\237-Knopf: Ohne Speichern fortfahren";
static char mes_caption_list_choice_f[] = "\203\237: Continuer sans sauvegarder";
static char mes_caption_list_choice_s[] = "\203\237: continuar sin guardar";
static char mes_caption_list_choice_i[] = "\203\237: Prosegui senza salvare";
#else
static char mes_caption_list_choice_g[] = "CAPTION_LIST_CHOICE GER";
static char mes_caption_list_choice_f[] = "CAPTION_LIST_CHOICE FRA";
static char mes_caption_list_choice_s[] = "CAPTION_LIST_CHOICE SPA";
static char mes_caption_list_choice_i[] = "CAPTION_LIST_CHOICE ITA";
#endif
static char mes_caption_list_choice_j[] = "\203\237\201c\203\212\203X\203g\202\360\216\346[\202\306]\202\347\202\270\202\311\217I[\202\250]\202\355\202\351";
#if VERSION == VERSION_JPN
static char mes_caption_delete_choice_e[] =
    "\203\237 \201c Continue without deleting\n"
    "\203\264 \201c Choose a Slot";
#else
static char mes_caption_delete_choice_e[] =
    "\203\237 \201c Continue without erasing\n"
    "\203\264 \201c Choose a Slot ";
#endif
#if VERSION == VERSION_PAL
static char mes_caption_delete_choice_g[] =
    "\203\237-Knopf: Ohne L\366schen fortfahren\n"
    " \203\264-Knopf: Steckplatz w\344hlen";
static char mes_caption_delete_choice_f[] =
    "\203\237: Continuer sans effacer\n"
    "\203\264: Choisir le Slot";
static char mes_caption_delete_choice_s[] =
    "\203\237: continuar sin borrar\n"
    "\203\264: elegir ranura";
static char mes_caption_delete_choice_i[] =
    "\203\237: Prosegui senza cancellare\n"
    "\203\264: Scegli Slot";
#else
static char mes_caption_delete_choice_g[] = "CAPTION_DELETE_CHOICE GER";
static char mes_caption_delete_choice_f[] = "CAPTION_DELETE_CHOICE FRA";
static char mes_caption_delete_choice_s[] = "CAPTION_DELETE_CHOICE SPA";
static char mes_caption_delete_choice_i[] = "CAPTION_DELETE_CHOICE ITA";
#endif
static char mes_caption_delete_choice_j[] =
    "\203\237\201c\202\257\202\263\202\270\202\311\217I[\202\250]\202\355\202\351\n"
    "\203\264\201c\203X\203\215\203b\203g\202\360\221I[\202\246\202\347]\202\324";
#if VERSION == VERSION_JPN
static char mes_caption_delete_choice2_e[] =
    "\203\237 \201c Continue without checking\n"
    "\203\264 \201c Choose a Slot";
#else
static char mes_caption_delete_choice2_e[] =
    "\203\237 \201c Continue without checking\n"
    "\203\264 \201c Choose a Slot ";
#endif
static char mes_caption_delete_choice2_g[] = "CAPTION_DELETE_CHOICE GER";
static char mes_caption_delete_choice2_f[] = "CAPTION_DELETE_CHOICE FRA";
static char mes_caption_delete_choice2_s[] = "CAPTION_DELETE_CHOICE SPA";
static char mes_caption_delete_choice2_i[] = "CAPTION_DELETE_CHOICE ITA";
static char mes_caption_delete_choice2_j[] =
    "\203\237\201c\203`\203F\203b\203N\202\271\202\270\202\311\217I[\202\250]\202\355\202\351\n"
    "\203\264\201c\203X\203\215\203b\203g\202\360\221I[\202\246\202\347]\202\324";
#if VERSION == VERSION_JPN
static char mes_caption_load_retry_format_e[] =
    "\203\237 \201c Continue without loading\n"
    "\203\262 \201c Retry\n"
    "\203\264 \201c Format";
#else
static char mes_caption_load_retry_format_e[] =
    "\203\237 \201c Continue without loading\n"
    "\203\262 \201c Try again\n"
    "\203\264 \201c Format ";
#endif
#if VERSION == VERSION_PAL
static char mes_caption_load_retry_format_g[] =
    "\203\237-Knopf: Ohne Laden fortfahren\n"
    " \203\262-Knopf: Wiederholen\n"
    " \203\264-Knopf: Formatieren";
static char mes_caption_load_retry_format_f[] =
    "\203\237: Continuer sans charger\n"
    "\203\262: R\351essayer\n"
    "\203\264: Formater";
static char mes_caption_load_retry_format_s[] =
    "\203\237: continuar sin cargar el archivo\n"
    "\203\262: volver a intentarlo\n"
    "\203\264: formatear";
static char mes_caption_load_retry_format_i[] =
    "\203\237: Prosegui senza caricare\n"
    "\203\262: Riprova\n"
    "\203\264: Formatta";
#else
static char mes_caption_load_retry_format_g[] = "CAPTION_LOAD_RETRY_FORMAT GER";
static char mes_caption_load_retry_format_f[] = "CAPTION_LOAD_RETRY_FORMAT FRA";
static char mes_caption_load_retry_format_s[] = "CAPTION_LOAD_RETRY_FORMAT SPA";
static char mes_caption_load_retry_format_i[] = "CAPTION_LOAD_RETRY_FORMAT ITA";
#endif
static char mes_caption_load_retry_format_j[] =
    "\203\237\201c\203\215\201[\203h\202\271\202\270\202\311\217I[\202\250]\202\355\202\351\n"
    "\203\262\201c\203\212\203g\203\211\203C \203\264\201c\203t\203H\201[\203}\203b\203g\202\267\202\351";
#if VERSION == VERSION_JPN
static char mes_caption_save_retry_format_e[] =
    "\203\237 \201c Continue without saving\n"
    "\203\262 \201c Retry\n"
    "\203\264 \201c Format";
#else
static char mes_caption_save_retry_format_e[] =
    "\203\237 \201c Continue without saving\n"
    "\203\262 \201c Try again\n"
    "\203\264 \201c Format ";
#endif
#if VERSION == VERSION_PAL
static char mes_caption_save_retry_format_g[] =
    "\203\237-Knopf: Ohne Speichern fortfahren\n"
    " \203\262-Knopf: Wiederholen\n"
    " \203\264-Knopf: Formatieren ";
static char mes_caption_save_retry_format_f[] =
    "\203\237: Continuer sans sauvegarder\n"
    "\203\262: R\351essayer\n"
    "\203\264: Formater";
static char mes_caption_save_retry_format_s[] =
    "\203\237: continuar sin guardar\n"
    "\203\262: volver a intentarlo\n"
    "\203\264: formatear";
static char mes_caption_save_retry_format_i[] =
    "\203\237: Prosegui senza salvare\n"
    "\203\262: Riprova\n"
    "\203\264: Formatta";
#else
static char mes_caption_save_retry_format_g[] = "CAPTION_SAVE_RETRY_FORMAT GER";
static char mes_caption_save_retry_format_f[] = "CAPTION_SAVE_RETRY_FORMAT FRA";
static char mes_caption_save_retry_format_s[] = "CAPTION_SAVE_RETRY_FORMAT SPA";
static char mes_caption_save_retry_format_i[] = "CAPTION_SAVE_RETRY_FORMAT ITA";
#endif
static char mes_caption_save_retry_format_j[] =
    "\203\237\201c\203Z\201[\203u\202\271\202\270\202\311\217I[\202\250]\202\355\202\351\n"
    "\203\262\201c\203\212\203g\203\211\203C \203\264\201c\203t\203H\201[\203}\203b\203g\202\267\202\351";
#if VERSION == VERSION_JPN
static char mes_caption_list_retry_format_e[] =
    "\203\237 \201c Quit without reading the list\n"
    "\203\262 \201c Retry\n"
    "\203\264 \201c Format";
#else
static char mes_caption_list_retry_format_e[] =
    "\203\237 \201c Continue without saving\n"
    "\203\262 \201c Try again\n"
    "\203\264 \201c Format ";
#endif
#if VERSION == VERSION_PAL
static char mes_caption_list_retry_format_g[] =
    "\203\237-Knopf: Ohne Speichern fortfahren\n"
    " \203\262-Knopf: Wiederholen\n"
    " \203\264-Knopf: Formatieren";
static char mes_caption_list_retry_format_f[] =
    "\203\237: Continuer sans sauvegarder\n"
    "\203\262: R\351essayer\n"
    "\203\264: Formater";
static char mes_caption_list_retry_format_s[] =
    "\203\237: continuar sin guardar\n"
    "\203\262: volver a intentarlo\n"
    "\203\264: formatear";
static char mes_caption_list_retry_format_i[] =
    "\203\237: Prosegui senza salvare\n"
    "\203\262: Riprova\n"
    "\203\264: Formatta";
#else
static char mes_caption_list_retry_format_g[] = "CAPTION_LIST_RETRY_FORMAT GER";
static char mes_caption_list_retry_format_f[] = "CAPTION_LIST_RETRY_FORMAT FRA";
static char mes_caption_list_retry_format_s[] = "CAPTION_LIST_RETRY_FORMAT SPA";
static char mes_caption_list_retry_format_i[] = "CAPTION_LIST_RETRY_FORMAT ITA";
#endif
static char mes_caption_list_retry_format_j[] =
    "\203\237\201c\203\212\203X\203g\202\360\202\306\202\347\202\270\202\311\217I[\202\250]\202\355\202\351\n"
    "\203\262\201c\203\212\203g\203\211\203C \203\264\201c\203t\203H\201[\203}\203b\203g\202\267\202\351";
#if VERSION == VERSION_JPN
static char mes_caption_delete_retry_format_e[] =
    "\203\237 \201c Continue without deleting\n"
    "\203\262 \201c Retry\n"
    "\203\264 \201c Format";
#else
static char mes_caption_delete_retry_format_e[] =
    "\203\237 \201c Continue without erasing\n"
    "\203\262 \201c Try again\n"
    "\203\264 \201c Format ";
#endif
#if VERSION == VERSION_PAL
static char mes_caption_delete_retry_format_g[] =
    "\203\237-Knopf: Ohne L\366schen fortfahren\n"
    " \203\262-Knopf: Wiederholen\n"
    " \203\264-Knopf: Formatieren";
static char mes_caption_delete_retry_format_f[] =
    "\203\237: Continuer sans effacer\n"
    "\203\262: R\351essayer\n"
    "\203\264: Formater";
static char mes_caption_delete_retry_format_s[] =
    "\203\237: continuar sin borrar\n"
    "\203\262: volver a intentarlo\n"
    "\203\264: formatear";
static char mes_caption_delete_retry_format_i[] =
    "\203\237: Prosegui senza cancellare\n"
    "\203\262: Riprova\n"
    "\203\264: Formatta";
#else
static char mes_caption_delete_retry_format_g[] = "CAPTION_DELETE_RETRY_FORMAT GER";
static char mes_caption_delete_retry_format_f[] = "CAPTION_DELETE_RETRY_FORMAT FRA";
static char mes_caption_delete_retry_format_s[] = "CAPTION_DELETE_RETRY_FORMAT SPA";
static char mes_caption_delete_retry_format_i[] = "CAPTION_DELETE_RETRY_FORMAT ITA";
#endif
static char mes_caption_delete_retry_format_j[] =
    "\203\237\201c\202\257\202\263\202\270\202\311\217I[\202\250]\202\355\202\351\n"
    "\203\262\201c\203\212\203g\203\211\203C \203\264\201c\203t\203H\201[\203}\203b\203g\202\267\202\351";
#if VERSION == VERSION_JPN
static char mes_caption_delete_retry_format2_e[] =
    "\203\237 \201c Continue without checking\n"
    "\203\262 \201c Retry\n"
    "\203\264 \201c Format";
#else
static char mes_caption_delete_retry_format2_e[] =
    "\203\237 \201c Continue without checking\n"
    "\203\262 \201c Try again\n"
    "\203\264 \201c Format ";
#endif
static char mes_caption_delete_retry_format2_g[] = "CAPTION_DELETE_RETRY_FORMAT GER";
static char mes_caption_delete_retry_format2_f[] = "CAPTION_DELETE_RETRY_FORMAT FRA";
static char mes_caption_delete_retry_format2_s[] = "CAPTION_DELETE_RETRY_FORMAT SPA";
static char mes_caption_delete_retry_format2_i[] = "CAPTION_DELETE_RETRY_FORMAT ITA";
static char mes_caption_delete_retry_format2_j[] =
    "\203\237\201c\203`\203F\203b\203N\202\271\202\270\202\311\217I[\202\250]\202\355\202\351\n"
    "\203\262\201c\203\212\203g\203\211\203C \203\264\201c\203t\203H\201[\203}\203b\203g\202\267\202\351";
#if VERSION == VERSION_USA
static char mes_caption_save_retry2_e[] =
    "\203\237 \201c Begin without saveing\n"
    "\203\262 \201c Try again";
#elif VERSION == VERSION_PAL
static char mes_caption_save_retry2_e[] =
    "\203\237 \201c Begin without saving\n"
    "\203\262 \201c Try again";
#else
static char mes_caption_save_retry2_e[] =
    "\203\237 \201c Continue without saving new file\n"
    "\203\262 \201c Retry";
#endif
#if VERSION == VERSION_PAL
static char mes_caption_save_retry2_g[] =
    "\203\237-Knopf: Ohne Speichern starten\n"
    " \203\262-Knopf: Wiederholen";
static char mes_caption_save_retry2_f[] =
    "\203\237: Commencer sans sauvegarder\n"
    "\203\262: R\351essayer";
static char mes_caption_save_retry2_s[] =
    "\203\237: comenzar sin guardar\n"
    "\203\262: volver a intentarlo";
static char mes_caption_save_retry2_i[] =
    "\203\237: Inizia senza salvare\n"
    "\203\262: Riprova";
#else
static char mes_caption_save_retry2_g[] = "CAPTION_SAVE_RETRY GER";
static char mes_caption_save_retry2_f[] = "CAPTION_SAVE_RETRY FRA";
static char mes_caption_save_retry2_s[] = "CAPTION_SAVE_RETRY SPA";
static char mes_caption_save_retry2_i[] = "CAPTION_SAVE_RETRY ITA";
#endif
static char mes_caption_save_retry2_j[] = "\203\237\201c\203Z\201[\203u\202\271\202\270\202\311\216n[\202\315\202\266]\202\337\202\351 \203\262\201c\203\212\203g\203\211\203C";
#if VERSION == VERSION_JPN
static char mes_caption_save_retry3_e[] =
    "\203\237 \201c Continue without saving new file\n"
    "\203\262 \201c Retry\n"
    "\203\264 \201c Manage Memory Card";
#else
static char mes_caption_save_retry3_e[] =
    "\203\237 \201c Begin without saving\n"
    "\203\262 \201c Try again\n"
    "\203\264 \201c Reset and access system Memory Card screen";
#endif
#if VERSION == VERSION_PAL
static char mes_caption_save_retry3_g[] =
    "\203\237-Knopf: Ohne Speichern starten\n"
    "\203\262-Knopf: Erneut versuchen\n"
    "\203\264-Knopf: Reset und Zugriff auf den Memory Card- (Speicherkarten) Men\374bildschirm";
static char mes_caption_save_retry3_f[] =
    "\203\237: Commencer sans sauvegarder\n"
    "\203\262: R\351essayer\n"
    "\203\264: Red\351marrer la console et acc\351der\n"
    " \340 l'Ecran Memory Card (carte m\351moire)";
static char mes_caption_save_retry3_s[] =
    "\203\237: continuar sin cargar el archivo\n"
    "\203\262: volver a intentarlo\n"
    "\203\264: reiniciar e ir a la pantalla Memory Card (tarjeta de memoria)";
static char mes_caption_save_retry3_i[] =
    "\203\237: Inizia senza salvare\n"
    "\203\262: Riprova\n"
    "\203\264: Accedi allo schermo Memory Card (Scheda Memoria)";
#else
static char mes_caption_save_retry3_g[] = "CAPTION_SAVE_RETRY GER";
static char mes_caption_save_retry3_f[] = "CAPTION_SAVE_RETRY FRA";
static char mes_caption_save_retry3_s[] = "CAPTION_SAVE_RETRY SPA";
static char mes_caption_save_retry3_i[] = "CAPTION_SAVE_RETRY ITA";
#endif
static char mes_caption_save_retry3_j[] =
    "\203\237\201c\203Z\201[\203u\202\271\202\270\202\311\216n[\202\315\202\266]\202\337\202\351 \203\262\201c\203\212\203g\203\211\203C\n"
    "\203\264\201c\203\212\203Z\203b\203g\202\265\202\304\226{[\202\331\202\361]\221\314[\202\275\202\242]\203\201\203\202\203\212\201[\203J\201[\203h\211\346[\202\252]\226\312[\202\337\202\361]\202\326";
#if VERSION == VERSION_JPN
static char mes_choice_slot_e[] =
    "Please select the Slot\n"
    "containing the Memory Card. ";
#else
static char mes_choice_slot_e[] = "Choose the Slot with the Memory Card inserted. ";
#endif
#if VERSION == VERSION_PAL
static char mes_choice_slot_g[] =
    "W\344hle den Steckplatz, in dem eine\n"
    " Memory Card (Speicherkarte) eingesteckt ist.";
static char mes_choice_slot_f[] =
    "Choisir le Slot contenant la Memory Card\n"
    " (carte m\351moire). ";
static char mes_choice_slot_s[] =
    "Selecciona la ranura que contiene la\n"
    " Memory Card (tarjeta de memoria).";
static char mes_choice_slot_i[] =
    "Scegli lo Slot in cui \350 inserita\n"
    " una Memory Card (Scheda Memoria).";
#else
static char mes_choice_slot_g[] = "CHOICE_SLOT GER";
static char mes_choice_slot_f[] = "CHOICE_SLOT FRA";
static char mes_choice_slot_s[] = "CHOICE_SLOT SPA";
static char mes_choice_slot_i[] = "CHOICE_SLOT ITA";
#endif
static char mes_choice_slot_j[] =
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\360\202\263\202\265\202\275\203X\203\215\203b\203g\202\360\n"
    "\221I[\202\246\202\347]\202\361\202\305\202\255\202\276\202\263\202\242\201B";
#if VERSION == VERSION_JPN
static char mes_caption_choice_e[] =
    "Please use \203\255 or \203\265\n"
    "and press \203\237 to select. \n"
    "You can cancel by pressing \203\240. ";
#else
static char mes_caption_choice_e[] =
    "Use  \203\255 or \203\265to select.\n"
    "Press the \203\237 Button to confirm and the \203\240 Button cancel. ";
#endif
#if VERSION == VERSION_PAL
static char mes_caption_choice_g[] =
    "Benutze \203\255 oder \203\265 zum Ausw\344hlen.\n"
    " Dr\374cke \203\237-Knopf, um deine\n"
    " Wahl zu best\344tigen und \203\240-Knopf zum Widerrufen.";
static char mes_caption_choice_f[] =
    "S\351lectionner avec \203\255 ou \203\265.\n"
    " Appuyer sur \203\237 pour confirmer\n"
    " ou sur \203\240 pour annuler.";
static char mes_caption_choice_s[] =
    "Elige una opci\363n con \203\255 o \203\265.\n"
    " Pulsa \203\237 para confirmar y\n"
    "\203\240 para cancelar.";
static char mes_caption_choice_i[] =
    "\203\255 e \203\265: Seleziona.\n"
    " \203\237: Conferma. \203\240: Annulla. ";
#else
static char mes_caption_choice_g[] = "CAPTION_CHOICE GER";
static char mes_caption_choice_f[] = "CAPTION_CHOICE FRA";
static char mes_caption_choice_s[] = "CAPTION_CHOICE SPA";
static char mes_caption_choice_i[] = "CAPTION_CHOICE ITA";
#endif
static char mes_caption_choice_j[] =
    "\203\255\202\251\203\265\202\305\221I[\202\246\202\347]\202\361\202\305\201A\203\237\202\305\214\210[\202\253]\202\337\202\304\202\255\202\276\202\263\202\242\201B\n"
    "\203\240\202\305\203L\203\203\203\223\203Z\203\213\202\265\202\334\202\267\201B";
#if VERSION == VERSION_JPN
static char mes_nosave_exit_e[] =
    "FILE Data has not been saved\n"
    "in the Memory Card. ";
#else
static char mes_nosave_exit_e[] =
    "The FILE Data save to the Memory Card\n"
    "in SLOT has been cancelled.";
#endif
#if VERSION == VERSION_PAL
static char mes_nosave_exit_g[] =
    "Der Speichervorgang der FILE-\n"
    "Daten auf die Memory Card\n"
    "(Speicherkarte) in SLOT wurde abgebrochen.";
static char mes_nosave_exit_f[] =
    "La sauvegarde des donn\351es FILE sur\n"
    "la Memory Card dans le SLOT\n"
    " a \351t\351 annul\351e. ";
static char mes_nosave_exit_s[] =
    "No se han guardado los datos FILE en\n"
    "la Memory Card (tarjeta de memoria)\n"
    " de la SLOT.";
static char mes_nosave_exit_i[] =
    "Il salvataggio della lista dei\n"
    " dati della Memory Card (Scheda Memoria)\n"
    " nello SLOT \350 stato annullato. ";
#else
static char mes_nosave_exit_g[] = "NOSAVE_EXIT GER";
static char mes_nosave_exit_f[] = "NOSAVE_EXIT FRA";
static char mes_nosave_exit_s[] = "NOSAVE_EXIT SPA";
static char mes_nosave_exit_i[] = "NOSAVE_EXIT ITA";
#endif
static char mes_nosave_exit_j[] =
    "FILE\203f\201[\203^\202\314\n"
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\326\202\314\203Z\201[\203u\202\360\222\206[\202\277\202\343\202\244]\216~[\202\265]\202\265\202\334\202\265\202\275\201B";
#if VERSION == VERSION_JPN
static char mes_wrong_sector_e[] =
    "The Memory Card in SLOT\n"
    "is incompatible with\n"
    "the GAME_NAME game. ";
#else
static char mes_wrong_sector_e[] =
    "The Memory Card in SLOT\n"
    "is damaged and cannot be used.";
#endif
#if VERSION == VERSION_PAL
static char mes_wrong_sector_g[] =
    "Die Memory Card (Speicherkarte) in SLOT ist\n"
    "besch\344digt und kann nicht verwendet werden.";
static char mes_wrong_sector_f[] =
    "La Memory Card (carte m\351moire) dans le SLOT\n"
    "est endommag\351e et ne peut \352tre utilis\351e.";
static char mes_wrong_sector_s[] =
    "La Memory Card (tarjeta de memoria) de la SLOT\n"
    "est\341 da\361ada y no puede utilizarse.\n"
    "Inserta otra Memory Card.";
static char mes_wrong_sector_i[] =
    "La Memory Card (Scheda Memoria) nello SLOT \350\n"
    "danneggiata e non pu\362 essere utilizzata.";
#else
static char mes_wrong_sector_g[] = "WRONG_SECTOR GER";
static char mes_wrong_sector_f[] = "WRONG_SECTOR FRA";
static char mes_wrong_sector_s[] = "WRONG_SECTOR SPA";
static char mes_wrong_sector_i[] = "WRONG_SECTOR ITA";
#endif
static char mes_wrong_sector_j[] =
    "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\315\n"
    "\202\261\202\355\202\352\202\304\202\242\202\351\202\314\202\305\216g[\202\265]\227p[\202\346\202\244]\202\305\202\253\202\334\202\271\202\361\201B";
#if VERSION == VERSION_JPN
static char mes_wrong_card_e[] =
    "The Memory Card in SLOT is damaged\n"
    "and cannot be used. ";
#else
static char mes_wrong_card_e[] =
    "The Memory Card in SLOT\n"
    "is damaged and cannot be used.";
#endif
#if VERSION == VERSION_PAL
static char mes_wrong_card_g[] =
    "Die Memory Card (Speicherkarte) in SLOT ist\n"
    "besch\344digt und kann nicht verwendet werden.";
static char mes_wrong_card_f[] =
    "La Memory Card (carte m\351moire) dans le SLOT\n"
    "est endommag\351e et ne peut \352tre utilis\351e.";
static char mes_wrong_card_s[] =
    "La Memory Card (tarjeta de memoria) de la SLOT\n"
    "est\341 da\361ada y no puede utilizarse.\n"
    "Inserta otra Memory Card.";
static char mes_wrong_card_i[] =
    "La Memory Card (Scheda Memoria) nello SLOT \350\n"
    "danneggiata e non pu\362 essere utilizzata.";
#else
static char mes_wrong_card_g[] = "WRONG_CARD GER";
static char mes_wrong_card_f[] = "WRONG_CARD FRA";
static char mes_wrong_card_s[] = "WRONG_CARD SPA";
static char mes_wrong_card_i[] = "WRONG_CARD ITA";
#endif
static char mes_wrong_card_j[] =
    "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\315\n"
    "\202\261\202\355\202\352\202\304\202\242\202\351\202\314\202\305\216g[\202\265]\227p[\202\346\202\244]\202\305\202\253\202\334\202\271\202\361\201B";
#if VERSION != VERSION_JPN
static char mes_encoding_e[] =
    "The Memory Card in SLOT\n"
    "is corrupted and must be formatted.\n"
    "OK to format the Memory Card now?";
#if VERSION == VERSION_PAL
static char mes_encoding_g[] =
    "Die Memory Card (Speicherkarte) in SLOT\n"
    "ist fehlerhaft und muss formatiert werden.";
static char mes_encoding_f[] =
    "La Memory Card (carte m\351moire) dans le\n"
    " SLOT contient des donn\351es corrompues et a\n"
    " besoin d'\352tre format\351e.";
static char mes_encoding_s[] =
    "La Memory Card (tarjeta de memoria) de la\n"
    " SLOT contiene datos da\361ados y hay que\n"
    " formatearla. ";
static char mes_encoding_i[] =
    "La Memory Card (Scheda Memoria) nello\n"
    " SLOT contiene dati danneggiati e deve\n"
    " essere formattata.";
#else
static char mes_encoding_g[] = "ENCODING GER";
static char mes_encoding_f[] = "ENCODING FRA";
static char mes_encoding_s[] = "ENCODING SPA";
static char mes_encoding_i[] = "ENCODING ITA";
#endif
static char mes_encoding_j[] =
    "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\315\216g[\202\302\202\251]\202\246\202\334\202\271\202\361\201B\n"
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\360\223\374[\202\242]\202\352\222\274[\202\310\202\250]\202\265\202\304\202\255\202\276\202\263\202\242\201B";
#endif
#if VERSION == VERSION_JPN
static char mes_encoding2_e[] =
    "The Memory Card in SLOT is formatted\n"
    "for another market\n"
    "and needs to be formatted. ";
#else
static char mes_encoding2_e[] =
    "The Memory Card in SLOT\n"
    "is corrupted and must be formatted.";
#endif
#if VERSION == VERSION_PAL
static char mes_encoding2_g[] =
    "Die Memory Card (Speicherkarte) in SLOT\n"
    "ist fehlerhaft und muss formatiert werden.";
static char mes_encoding2_f[] =
    "La Memory Card (carte m\351moire) dans le\n"
    " SLOT contient des donn\351es\n"
    " corrompues et a besoin d'\352tre format\351e.";
static char mes_encoding2_s[] =
    "La Memory Card (tarjeta de memoria) de la\n"
    " SLOT contiene datos da\361ados\n"
    " y hay que formatearla.";
static char mes_encoding2_i[] =
    "La Memory Card (Scheda Memoria) nello\n"
    " SLOT contiene dati danneggiati\n"
    " e deve essere formattata.";
#else
static char mes_encoding2_g[] = "ENCODING GER";
static char mes_encoding2_f[] = "ENCODING FRA";
static char mes_encoding2_s[] = "ENCODING SPA";
static char mes_encoding2_i[] = "ENCODING ITA";
#endif
static char mes_encoding2_j[] =
    "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\315\216g[\202\302\202\251]\202\246\202\334\202\271\202\361\201B\n"
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\360\223\374[\202\242]\202\352\222\274[\202\310\202\250]\202\265\202\304\202\255\202\276\202\263\202\242\201B";
#if VERSION == VERSION_JPN
static char mes_format_query_e[] =
    "The Memory Card in SLOT is corrupt\n"
    "and needs to be formatted. \n"
    "OK?";
#else
static char mes_format_query_e[] =
    "The Memory Card in SLOT\n"
    "is corrupted and must be formatted.\n"
    "OK to format the Memory Card now?";
#endif
#if VERSION == VERSION_PAL
static char mes_format_query_g[] =
    "Die Memory Card (Speicherkarte) in SLOT\n"
    "ist fehlerhaft und muss formatiert werden.\n"
    "Soll sie jetzt formatiert werden?";
static char mes_format_query_f[] =
    "La Memory Card (carte m\351moire) dans le SLOT\n"
    " contient des donn\351es corrompues et a besoin\n"
    " d'\352tre format\351e. Voulez-vous la formater?";
static char mes_format_query_s[] =
    "La Memory Card (tarjeta de memoria) de la\n"
    " SLOT est\341 da\361ada y hay\n"
    " que formatearla. \277Deseas formatearla?";
static char mes_format_query_i[] =
    "La Memory Card (Scheda Memoria) nello\n"
    " SLOT contiene dati danneggiati e deve\n"
    " essere formattata. Vuoi formattare?";
#else
static char mes_format_query_g[] = "FORMAT_QUERY GER";
static char mes_format_query_f[] = "FORMAT_QUERY FRA";
static char mes_format_query_s[] = "FORMAT_QUERY SPA";
static char mes_format_query_i[] = "FORMAT_QUERY ITA";
#endif
static char mes_format_query_j[] =
    "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\315\203f\201[\203^\202\252\n"
    "\202\261\202\355\202\352\202\304\202\242\202\351\202\314\202\305\203t\203H\201[\203}\203b\203g\202\252\225K\227v\202\305\202\267\201B\n"
    "\203t\203H\201[\203}\203b\203g\202\265\202\304\202\340\202\346\202\353\202\265\202\242\202\305\202\267\202\251\201H";
#if VERSION == VERSION_JPN
static char mes_format_query2_e[] =
    "Do you want to format\n"
    "the Memory Card in SLOT?";
#else
static char mes_format_query2_e[] =
    "OK to format the\n"
    "Memory Card in SLOT?";
#endif
static char mes_format_query2_g[] = "FORMAT_QUERY2 GER";
static char mes_format_query2_f[] = "FORMAT_QUERY2 FRA";
static char mes_format_query2_s[] = "FORMAT_QUERY2 SPA";
static char mes_format_query2_i[] = "FORMAT_QUERY2 ITA";
static char mes_format_query2_j[] =
    "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\360\n"
    "\203t\203H\201[\203}\203b\203g\202\265\202\304\202\340\202\346\202\353\202\265\202\242\202\305\202\267\202\251\201H";
static char mes_slot_a_e[] = "Slot A";
#if VERSION == VERSION_PAL
static char mes_slot_a_g[] = "Steckplatz A";
static char mes_slot_a_f[] = "Slot A";
static char mes_slot_a_s[] = "Ranura A";
static char mes_slot_a_i[] = "Slot A";
#else
static char mes_slot_a_g[] = "SLOT_A GER";
static char mes_slot_a_f[] = "SLOT_A FRA";
static char mes_slot_a_s[] = "SLOT_A SPA";
static char mes_slot_a_i[] = "SLOT_A ITA";
#endif
static char mes_slot_a_j[] = "\203X\203\215\203b\203g\202`";
static char mes_slot_b_e[] = "Slot B";
#if VERSION == VERSION_PAL
static char mes_slot_b_g[] = "Steckplatz B";
static char mes_slot_b_f[] = "Slot B";
static char mes_slot_b_s[] = "Ranura B";
static char mes_slot_b_i[] = "Slot B";
#else
static char mes_slot_b_g[] = "SLOT_B GER";
static char mes_slot_b_f[] = "SLOT_B FRA";
static char mes_slot_b_s[] = "SLOT_B SPA";
static char mes_slot_b_i[] = "SLOT_B ITA";
#endif
static char mes_slot_b_j[] = "\203X\203\215\203b\203g\202a";
static char mes_hai_e[] = "YES";
#if VERSION == VERSION_PAL
static char mes_hai_g[] = "JA";
static char mes_hai_f[] = "OUI";
static char mes_hai_s[] = "S\315";
static char mes_hai_i[] = "S\315";
#else
static char mes_hai_g[] = "HAI GER";
static char mes_hai_f[] = "HAI FRA";
static char mes_hai_s[] = "HAI SPA";
static char mes_hai_i[] = "HAI ITA";
#endif
static char mes_hai_j[] = "\202\315\202\242";
#if VERSION == VERSION_PAL
static char mes_iie_e[] = "NO\n";
static char mes_iie_g[] = "NEIN";
static char mes_iie_f[] = "NON";
static char mes_iie_s[] = "NO";
static char mes_iie_i[] = "NO";
#else
static char mes_iie_e[] = "NO";
static char mes_iie_g[] = "IIE GER";
static char mes_iie_f[] = "IIE FRA";
static char mes_iie_s[] = "IIE SPA";
static char mes_iie_i[] = "IIE ITA";
#endif
static char mes_iie_j[] = "\202\242\202\242\202\246";
#if VERSION == VERSION_JPN
static char mes_format_cancel_e[] =
    "Stopped formatting Memory Card\n"
    "in SLOT. ";
#else
static char mes_format_cancel_e[] =
    "Formatting of the Memory Card in SLOT\n"
    "has been cancelled.";
#endif
#if VERSION == VERSION_PAL
static char mes_format_cancel_g[] =
    "Der Formatiervorgang der Memory Card (Speicherkarte)\n"
    " in SLOT wurde abgebrochen.";
static char mes_format_cancel_f[] =
    "Le formatage de la Memory Card (carte m\351moire)\n"
    " dans le SLOT a \351t\351 annul\351.";
static char mes_format_cancel_s[] =
    "Se ha cancelado el formateo de la Memory Card\n"
    " (tarjeta de memoria) insertada en la SLOT.";
static char mes_format_cancel_i[] =
    "La formattazione della Memory Card (Scheda Memoria)\n"
    " nello SLOT \350 stata annullata.";
#else
static char mes_format_cancel_g[] = "FORMAT_CANCEL GER";
static char mes_format_cancel_f[] = "FORMAT_CANCEL FRA";
static char mes_format_cancel_s[] = "FORMAT_CANCEL SPA";
static char mes_format_cancel_i[] = "FORMAT_CANCEL ITA";
#endif
static char mes_format_cancel_j[] =
    "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\314\n"
    "\203t\203H\201[\203}\203b\203g\202\360\222\206[\202\277\202\343]\216~[\202\244\202\265]\202\265\202\334\202\265\202\275\201B";
#if VERSION == VERSION_JPN
static char mes_noent_e[] =
    "There is insufficient space to save\n"
    "all types of new files in SLOT. \n"
    "\n"
    "GAME_NAME requires:\n"
    "1 file and 2 blocks to save Game Data\n"
    "1 file and 2 to 10 blocks\n"
    "to save Replay Data. \n"
    "Existing Game Data may be\n"
    "loaded and overwritten. \n";
#else
static char mes_noent_e[] =
    "The Memory Card in SLOT does not have\n"
    "enough free space. F-ZERO GX requires the\n"
    "following to save its different types of data:\n"
    "(To manage files on the Memory Card,\n"
    "please go to the Nintendo GameCube\n"
    "Memory Card management screen.)\n"
    "Game Data: 1 File and 4 Blocks\n"
    "Garage Data: 1 File and 18 Blocks\n"
    "Ghost Data: 1 File and 3 Blocks\n"
    "Emblem Data: 1 File and 3 Blocks\n"
    "Replay Data: 1 File and 3\201`13 Blocks";
#endif
#if VERSION == VERSION_PAL
static char mes_noent_g[] =
    "Es befindet sich nicht gen\374gend freier Platz\n"
    "auf der Memory Card (Speicherkarte) in SLOT. \n"
    "F-ZERO GX ben\366tigt den nachstehenden Platz\n"
    "zum Speichern der verschiedenen Dateien\n"
    "und Bl\366cke:\n"
    "Spielstand-Daten: 1 freie Datei und 4 Bl\366cke\n"
    "Fuhrpark-Daten: 1 freie Datei und 18 Bl\366cke\n"
    "Geist-Daten: 1 freie Datei und 3 Bl\366cke\n"
    "Abzeichen-Daten: 1 freie Datei und 3 Bl\366cke\n"
    "Replay-Daten: 1 freie Datei und 3 ~ 13 Bl\366cke";
static char mes_noent_f[] =
    "Il n'y a pas assez d'espace libre sur la Memory Card\n"
    "(carte m\351moire) dans le SLOT pour sauvegarder tous les\n"
    "types de fichiers. Les fichiers F-ZERO existants peuvent\n"
    "\352tre effac\351s ou remplac\351s. (Pour g\351rer le\n"
    "contenu de votre Memory Card (carte m\351moire), utilisez\n"
    "l'Ecran Memory Card (carte m\351moire).) L'espace libre\n"
    "n\351cessaire pour sauvegarder les donn\351es varie\n"
    "en fonction du type de donn\351es \340 sauvegarder:\n"
    "Donn\351es de jeu:   1 fichier et 4 blocs\n"
    "Donn\351es du garage:  1 fichier et 18 blocs\n"
    "Donn\351es du fant\364me:   1 fichier et 3 blocs\n"
    "Donn\351es de l'embl\350me: 1 fichier et 3 blocs\n"
    "Donn\351es de la course:   1 fichier et 3\201`13 blocs";
static char mes_noent_s[] =
    "No hay suficiente espacio libre en la Memory Card\n"
    "(tarjeta de memoria) de la SLOT. Para guardar cada\n"
    "tipo de datos, F-ZERO GX requiere:\n"
    "Datos del juego: 1 archivo y 4 bloques\n"
    "Datos del garaje: 1 archivo y 18 bloques\n"
    "Datos de nave fantasma: 1 archivo y 3 bloques\n"
    "Datos de escudos: 1 archivo y 3 bloques\n"
    "Datos de repetici\363n: 1 archivo y de 3 a 13 bloques";
static char mes_noent_i[] =
    "Lo spazio libero nella Memory Card (Scheda Memoria)\n"
    "nello SLOT \350 insufficiente per salvare tutti i nuovi\n"
    "tipi di dati. \310 possibile cancellare i dati di F-ZERO\n"
    "che si trovano nella Memory Card (Scheda Memoria).\n"
    "Vai allo schermo Memory Card (Scheda Memoria) del\n"
    "Nintendo GameCube per organizzare i dati della Memory\n"
    "Card (Scheda Memoria).\n"
    "Dati di gioco: 1 file e 4 blocchi\n"
    "Dati garage: 1 file and 18 blocchi\n"
    "Dati fantasma: 1 file and 3 blocchi\n"
    "Dati simbolo: 1 file and 3 blocchi\n"
    "Dati replay: 1 file e da 3 a 13 blocchi";
#else
static char mes_noent_g[] = "NOENT GER";
static char mes_noent_f[] = "NOENT FRA";
static char mes_noent_s[] = "NOENT SPA";
static char mes_noent_i[] = "NOENT ITA";
#endif
static char mes_noent_j[] =
    "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\213\363[\202\240]\202\253\227e[\202\346\202\244 ]\227\312[\202\350\202\345\202\244]\202\252\202\310\202\242\202\251\201A\n"
    "\203t\203@\203C\203\213\220\224[\202\267\202\244]\202\314\220\247[\202\271\202\242]\214\300[\202\260\202\361]\202\360\211z[\202\261]\202\246\202\304\202\265\202\334\202\242\202\334\202\267\201B\n"
    "F-ZERO GX\202\314\212e[\202\251\202\255]\203t\203@\203C\203\213\202\360\203Z\201[\203u\202\267\202\351\202\311\202\315\n"
    "\217\255[\202\267\202\255]\202\310\202\255\202\306\202\340\210\310[\202\242]\211\272[\202\251]\202\314\213\363[\202\240]\202\253\227e[\202\346\202\244 ]\227\312[\202\350\202\345\202\244]\202\252\225K[\202\320\202\302]\227v[\202\346\202\244]\202\305\202\267\201B\n"
    "(\203\201\203\202\203\212\201[\203J\201[\203h\202\314\223\340[\202\310\202\242]\227e[\202\346\202\244]\202\360\220\256[\202\271\202\242]\227\235[\202\350]\202\267\202\351\202\311\202\315\201A\n"
    "\226{[\202\331\202\361]\221\314[\202\275\202\242]\202\314\203\201\203\202\203\212\201[\203J\201[\203h\211\346[\202\252]\226\312[\202\337\202\361]\202\305\215s[\202\250\202\261]\202\310\202\301\202\304\202\255\202\276\202\263\202\242)\n"
    "  \203Q\201[\203\200\203f\201[\203^:\203t\203@\203C\203\213\202P\202\302\202\306\202S\203u\203\215\203b\203N\n"
    " \203K\203\214\201[\203W\203f\201[\203^:\203t\203@\203C\203\213\202P\202\302\202\306\202P\202W\203u\203\215\203b\203N\n"
    " \203S\201[\203X\203g\203f\201[\203^:\203t\203@\203C\203\213\202P\202\302\202\306\202R\203u\203\215\203b\203N\n"
    "\203G\203\223\203u\203\214\203\200\203f\201[\203^:\203t\203@\203C\203\213\202P\202\302\202\306\202R\203u\203\215\203b\203N\n"
    "  \203\212\203v\203\214\203C\203f\201[\203^:\203t\203@\203C\203\213\202P\202\302\202\306\202R\201`\202P\202R\203u\203\215\203b\203N\n";
#if VERSION == VERSION_JPN
static char mes_noent2_e[] =
    "There is insufficient space\n"
    "to save this Replay Data. \n"
    "\n"
    "This Replay Data requires\n"
    "1 file and REQUIRED blocks to save. \n"
    "There are no files available\n"
    "on this Memory Card. ";
#else
static char mes_noent2_e[] =
    "There is not enough free space on the\n"
    "Memory Card in SLOT. To save FILE Data,\n"
    "you need at least 1 file and REQUIRED blocks.\n"
    "(To manage files on the Memory Card,\n"
    "please go to the Nintendo GameCube\n"
    "Memory Card management screen.)";
#endif
#if VERSION == VERSION_PAL
static char mes_noent2_g[] =
    "Es befindet sich nicht gen\374gend freier Platz auf\n"
    "der Memory Card (Speicherkarte) in SLOT. Um FILE-Daten\n"
    "zu speichern, werden mindestens 1 Datei und REQUIRED Bl\366cke\n"
    "ben\366tigt. Bitte rufe den Memory Card (Speicherkarten)-\n"
    "Bildschirm deines Nintendo GameCube auf, um die Inhalte\n"
    "der Memory Card zu verwalten.";
static char mes_noent2_f[] =
    "Il n'y a pas assez d'espace libre sur  la Memory Card\n"
    "(carte m\351moire) dans le SLOT. 1 fichier et REQUIRED blocs\n"
    "sont n\351cessaires pour sauvegarder les donn\351es FILE.\n"
    "Pour g\351rer le contenu de votre Memory Card (carte\n"
    "m\351moire), utilisez l'Ecran Memory Card (carte m\351moire).";
static char mes_noent2_s[] =
    "No hay suficiente espacio libre en la Memory Card (tarjeta\n"
    "de memoria). Para guardar los datos FILE, se requiere el\n"
    "menos 1 archivo y REQUIRED bloques. Ve a la pantalla Memory\n"
    "Card (tarjeta de memoria) para reorganizar el contenido de\n"
    "la Memory Card.";
static char mes_noent2_i[] =
    "Lo spazio libero nella Memory Card (Scheda Memoria)\n"
    "nello SLOT \350 insufficiente. Per salvare F-ZERO GX sono\n"
    "necessari 1 file e REQUIRED blocchi. Vai allo schermo Memory\n"
    "Card (Scheda Memoria) del Nintendo GameCube per\n"
    "organizzare i dati della Memory Card.";
#else
static char mes_noent2_g[] = "NOENT GER";
static char mes_noent2_f[] = "NOENT FRA";
static char mes_noent2_s[] = "NOENT SPA";
static char mes_noent2_i[] = "NOENT ITA";
#endif
static char mes_noent2_j[] =
    "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\213\363[\202\240]\202\253\227e[\202\346\202\244 ]\227\312[\202\350\202\345\202\244]\202\252\202\310\202\242\202\251\201A\n"
    "\203t\203@\203C\203\213\220\224[\202\267\202\244]\202\314\220\247[\202\271\202\242]\214\300[\202\260\202\361]\202\360\211z[\202\261]\202\246\202\304\202\265\202\334\202\242\202\334\202\267\201B\n"
    "FILE\203f\201[\203^\202\360\203Z\201[\203u\202\267\202\351\202\311\202\315\n"
    "\217\255[\202\267\202\255]\202\310\202\255\202\306\202\340\203t\203@\203C\203\2131\202\302\202\306REQUIRED\203u\203\215\203b\203N\225K[\202\320\202\302]\227v[\202\346\202\244]\202\305\202\267\201B\n"
    "(\203\201\203\202\203\212\201[\203J\201[\203h\202\314\223\340[\202\310\202\242]\227e[\202\346\202\244]\202\360\220\256[\202\271\202\242]\227\235[\202\350]\202\267\202\351\202\311\202\315\201A\n"
    "\226{[\202\331\202\361]\221\314[\202\275\202\242]\202\314\203\201\203\202\203\212\201[\203J\201[\203h\211\346[\202\252]\226\312[\202\337\202\361]\202\305\215s[\202\250\202\261]\202\310\202\301\202\304\202\255\202\276\202\263\202\242)\n";
#if VERSION == VERSION_JPN
static char mes_insspace_e[] =
    "There is insufficient space to save\n"
    "all types of new files in SLOT. \n"
    "\n"
    "GAME_NAME requires:\n"
    "1 file and 2 blocks to save Game Data\n"
    "1 file and 2 to 10 blocks\n"
    "to save Replay Data. \n"
    "Existing Game Data may be\n"
    "loaded and overwritten. \n";
#else
static char mes_insspace_e[] =
    "The Memory Card in SLOT does not have\n"
    "enough free space. F-ZERO GX requires the\n"
    "following to save its different types of data:\n"
    "(To manage files on the Memory Card,\n"
    "please go to the Nintendo GameCube\n"
    "Memory Card management screen.)\n"
    "Game Data: 1 File and 4 Blocks\n"
    "Garage Data: 1 File and 18 Blocks\n"
    "Ghost Data: 1 File and 3 Blocks\n"
    "Emblem Data: 1 File and 3 Blocks\n"
    "Replay Data: 1 File and 3\201`13 Blocks";
#endif
#if VERSION == VERSION_PAL
static char mes_insspace_g[] =
    "Es befindet sich nicht gen\374gend freier Platz auf der Memory Card\n"
    "(Speicherkarte) in SLOT, um alle neuen Dateien zu speichern.\n"
    "Bereits bestehende F-ZERO Dateien k\366nnten evtl. gel\366scht oder\n"
    "\374berschrieben werden. (Bitte rufe den Memory Card (Speicherkarten)-\n"
    "Bildschirm deines Nintendo GameCube auf, um die Inhalte der Memory\n"
    "Card (Speicherkarte) zu verwalten.) Um eine neue Datei anzulegen,\n"
    "wird die nachstehende Anzahl an freien Dateien und Bl\366cken ben\366tigt.\n"
    "Spielstand-Daten: 1 freie Datei und 4 Bl\366cke\n"
    "Fuhrpark-Daten: 1 freie Datei und 18 Bl\366cke\n"
    "Geist-Daten: 1 freie Datei und 3 Bl\366cke\n"
    "Abzeichen-Daten: 1 freie Datei und 3 Bl\366cke\n"
    "Replay-Daten: 1 freie Datei und 3 ~ 13 Bl\366cke";
static char mes_insspace_f[] =
    "Il n'y a pas assez d'espace libre sur la Memory Card (carte m\351moire)\n"
    "dans le SLOT pour sauvegarder tous les types de fichiers. Les fichiers\n"
    "F-ZERO existants peuvent \352tre effac\351s ou remplac\351s. (Pour\n"
    "g\351rer le contenu de votre Memory Card (carte m\351moire), utilisez\n"
    "l'Ecran Memory Card (carte m\351moire.) L'espace libre n\351cessaire\n"
    "pour sauvegarder les donn\351es varie en fonction\n"
    "du type de donn\351es \340 sauvegarder:\n"
    "Donn\351es de jeu:   1 fichier et 4 blocs\n"
    "Donn\351es du garage:  1 fichier et 18 blocs\n"
    "Donn\351es du fant\364me:   1 fichier et 3 blocs\n"
    "Donn\351es de l'embl\350me: 1 fichier et 3 blocs\n"
    "Donn\351es de la course:   1 fichier et 3\201`13 blocs";
static char mes_insspace_s[] =
    "No hay suficiente espacio libre en la Memory Card (tarjeta de memoria).\n"
    "Es posible que se borren o sobrescriban archivos existentes de F-ZERO.\n"
    "Para reorganizar el contenido de la Memory Card (tarjeta de memoria),\n"
    "ve a la pantalla Memory Card (tarjeta de memoria) de la consola\n"
    "Nintendo GameCube. Para guardar nuevos datos, se requiere el siguiente\n"
    "n\372mero de archivos y bloques libres:\n"
    "Datos del juego: 1archivo y 4 bloques\n"
    "Datos del garaje: 1archivo y 18 bloques\n"
    "Datos de nave fantasma: 1archivo y 3 bloques\n"
    "Datos de escudos: 1archivo y 3 bloques\n"
    "Datos de repetici\363n: 1archivo y de 3 a 13 bloques";
static char mes_insspace_i[] =
    "Lo spazio libero nella Memory Card (Scheda Memoria) nello SLOT\n"
    "\350 insufficiente per salvare tutti i nuovi tipi di dati. \310 possibile\n"
    "cancellare i dati di F-ZERO che si trovano nella Memory Card\n"
    "(Scheda Memoria). Vai allo schermo Memory Card (Scheda Memoria) del\n"
    "Nintendo GameCube per organizzare i dati della Memory Card\n"
    "(Scheda Memoria). \n"
    "Dati di gioco: 1 file e 4 blocchi\n"
    "Dati garage: 1 file e 18 blocchi\n"
    "Dati fantasma: 1 file e 3 blocchi\n"
    "Dati simbolo: 1 file e 3 blocchi\n"
    "Dati replay: 1 file e da 3 a 13 blocchi";
#else
static char mes_insspace_g[] = "INSSPACE GER";
static char mes_insspace_f[] = "INSSPACE FRA";
static char mes_insspace_s[] = "INSSPACE SPA";
static char mes_insspace_i[] = "INSSPACE ITA";
#endif
static char mes_insspace_j[] =
    "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\213\363[\202\240]\202\253\227e[\202\346\202\244 ]\227\312[\202\350\202\345\202\244]\202\252\202\310\202\242\202\251\201A\n"
    "\203t\203@\203C\203\213\220\224[\202\267\202\244]\202\314\220\247[\202\271\202\242]\214\300[\202\260\202\361]\202\360\211z[\202\261]\202\246\202\304\202\265\202\334\202\242\202\334\202\267\201B\n"
    "F-ZERO GX\202\314\212e[\202\251\202\255]\203t\203@\203C\203\213\202\360\203Z\201[\203u\202\267\202\351\202\311\202\315\n"
    "\217\255[\202\267\202\255]\202\310\202\255\202\306\202\340\210\310[\202\242]\211\272[\202\251]\202\314\213\363[\202\240]\202\253\227e[\202\346\202\244 ]\227\312[\202\350\202\345\202\244]\202\252\225K[\202\320\202\302]\227v[\202\346\202\244]\202\305\202\267\201B\n"
    "(\203\201\203\202\203\212\201[\203J\201[\203h\202\314\223\340[\202\310\202\242]\227e[\202\346\202\244]\202\360\220\256[\202\271\202\242]\227\235[\202\350]\202\267\202\351\202\311\202\315\201A\n"
    "\226{[\202\331\202\361]\221\314[\202\275\202\242]\202\314\203\201\203\202\203\212\201[\203J\201[\203h\211\346[\202\252]\226\312[\202\337\202\361]\202\305\215s[\202\250\202\261]\202\310\202\301\202\304\202\255\202\276\202\263\202\242)\n"
    "  \203Q\201[\203\200\203f\201[\203^:\203t\203@\203C\203\213\202P\202\302\202\306\202S\203u\203\215\203b\203N\n"
    " \203K\203\214\201[\203W\203f\201[\203^:\203t\203@\203C\203\213\202P\202\302\202\306\202P\202W\203u\203\215\203b\203N\n"
    " \203S\201[\203X\203g\203f\201[\203^:\203t\203@\203C\203\213\202P\202\302\202\306\202R\203u\203\215\203b\203N\n"
    "\203G\203\223\203u\203\214\203\200\203f\201[\203^:\203t\203@\203C\203\213\202P\202\302\202\306\202R\203u\203\215\203b\203N\n"
    "  \203\212\203v\203\214\203C\203f\201[\203^:\203t\203@\203C\203\213\202P\202\302\202\306\202R\201`\202P\202R\203u\203\215\203b\203N\n";
#if VERSION == VERSION_JPN
static char mes_insspace_replay_e[] =
    "There is insufficient space\n"
    "to save this Replay Data. \n"
    "\n"
    "This Replay Data requires\n"
    "1 file and REQUIRED blocks to save. \n"
    "There are FREE block(s) available\n"
    "on this Memory Card. ";
#else
static char mes_insspace_replay_e[] =
    "The Memory Card in SLOT does not\n"
    "have enough free space. At least 1 file\n"
    "and REQUIRED blocks are needed to save\n"
    "FILE Data. (To manage files on the Memory\n"
    "Card, please go to the Nintendo GameCube\n"
    "Memory Card management screen.)";
#endif
#if VERSION == VERSION_PAL
static char mes_insspace_replay_g[] =
    "Es befindet sich nicht gen\374gend freier Platz auf der Memory\n"
    "Card (Speicherkarte) in SLOT. Um FILE-Daten zu speichern,\n"
    "werden mindestens 1 Datei und REQUIRED Bl\366cke ben\366tigt.\n"
    "Bitte rufe den Memory Card (Speicherkarten)-Bildschirm deines\n"
    "Nintendo GameCube auf, um die Inhalte der Memory Card\n"
    "(Speicherkarte) zu verwalten.";
static char mes_insspace_replay_f[] =
    "Il n'y a pas assez d'espace libre sur  la Memory Card\n"
    "(carte m\351moire) dans le SLOT. 1 fichier et REQUIRED blocs\n"
    "sont n\351cessaires pour sauvegarder les donn\351es FILE.\n"
    "Pour g\351rer le contenu de votre Memory Card (carte m\351moire),\n"
    "utilisez l'Ecran Memory Card (carte m\351moire).";
static char mes_insspace_replay_s[] =
    "No hay suficiente espacio libre en la Memory Card (tarjeta de\n"
    "memoria). Para guardar los datos FILE, se requiere el menos 1 archivo\n"
    "y REQUIRED bloques. Ve a la pantalla Memory Card (tarjeta de memoria)\n"
    "para reorganizar el contenido de la Memory Card.";
static char mes_insspace_replay_i[] =
    "Lo spazio libero nella Memory Card (Scheda Memoria)\n"
    "nello SLOT \350 insufficiente. Per salvare F-ZERO GX sono\n"
    "necessari 1 file e REQUIRED blocchi. Vai allo schermo Memory\n"
    "Card (Scheda Memoria) del Nintendo GameCube per\n"
    "organizzare i dati della Memory Card.";
#else
static char mes_insspace_replay_g[] = "INSSPACE_REPLAY GER";
static char mes_insspace_replay_f[] = "INSSPACE_REPLAY FRA";
static char mes_insspace_replay_s[] = "INSSPACE_REPLAY SPA";
static char mes_insspace_replay_i[] = "INSSPACE_REPLAY ITA";
#endif
static char mes_insspace_replay_j[] =
    "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\213\363[\202\240]\202\253\227e[\202\346\202\244 ]\227\312[\202\350\202\345\202\244]\202\252\202\310\202\242\202\251\201A\n"
    "\203t\203@\203C\203\213\220\224[\202\267\202\244]\202\314\220\247[\202\271\202\242]\214\300[\202\260\202\361]\202\360\211z[\202\261]\202\246\202\304\202\265\202\334\202\242\202\334\202\267\201B\n"
    "FILE\203f\201[\203^\202\360\203Z\201[\203u\202\267\202\351\202\311\202\315\n"
    "\217\255[\202\267\202\255]\202\310\202\255\202\306\202\340\203t\203@\203C\203\2131\202\302\202\306REQUIRED\203u\203\215\203b\203N\225K[\202\320\202\302]\227v[\202\346\202\244]\202\305\202\267\201B\n"
    "(\203\201\203\202\203\212\201[\203J\201[\203h\202\314\223\340[\202\310\202\242]\227e[\202\346\202\244]\202\360\220\256[\202\271\202\242]\227\235[\202\350]\202\267\202\351\202\311\202\315\201A\n"
    "\226{[\202\331\202\361]\221\314[\202\275\202\242]\202\314\203\201\203\202\203\212\201[\203J\201[\203h\211\346[\202\252]\226\312[\202\337\202\361]\202\305\215s[\202\250\202\261]\202\310\202\301\202\304\202\255\202\276\202\263\202\242)\n";
#if VERSION == VERSION_JPN
static char mes_overwrite_query_e[] =
    "The FILE Data exists in SLOT. \n"
    "Overwrite?";
#else
static char mes_overwrite_query_e[] =
    "There is already FILE Data\n"
    "on the Memory Card in SLOT.\n"
    "OK to save over this data?";
#endif
#if VERSION == VERSION_PAL
static char mes_overwrite_query_g[] =
    "Auf der Memory Card (Speicherkarte) in SLOT\n"
    "sind bereits Fuhrpark-Daten vorhanden.\n"
    "Ist es in Ordnung, diese Daten zu \374berschreiben?";
static char mes_overwrite_query_f[] =
    "La Memory Card (carte m\351moire) dans le\n"
    " SLOT contient d\351j\340 des donn\351es FILE.\n"
    "Remplacer la sauvegarde existante?";
static char mes_overwrite_query_s[] =
    "La Memory Card (tarjeta de memoria) de la\n"
    "SLOT ya contiene datos FILE.\n"
    "\277Deseas sobrescribirlos?";
static char mes_overwrite_query_i[] =
    "La Memory Card (Scheda Memoria) nello\n"
    " SLOT contiene gi\340 dati FILE.\n"
    " Vuoi sovrascrivere i dati presenti?";
#else
static char mes_overwrite_query_g[] = "OVERWRITE_QUERY GER";
static char mes_overwrite_query_f[] = "OVERWRITE_QUERY FRA";
static char mes_overwrite_query_s[] = "OVERWRITE_QUERY SPA";
static char mes_overwrite_query_i[] = "OVERWRITE_QUERY ITA";
#endif
static char mes_overwrite_query_j[] =
    "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\202\315\n"
    "\202\267\202\305\202\311FILE\203f\201[\203^\202\252\202\240\202\350\202\334\202\267\201B\n"
    "\217\343[\202\244\202\355]\217\221[\202\252]\202\253\202\265\202\304\202\340\202\346\202\353\202\265\202\242\202\305\202\267\202\251\201H";
#if VERSION == VERSION_JPN
static char mes_overwrite_cancel_e[] = "Stopped saving over FILE Data. ";
#else
static char mes_overwrite_cancel_e[] =
    "The FILE Data overwrite\n"
    "was canceled.";
#endif
#if VERSION == VERSION_PAL
static char mes_overwrite_cancel_g[] =
    "Das \334berschreiben der\n"
    " FILE-Daten wurde abgebrochen.";
static char mes_overwrite_cancel_f[] =
    "Le remplacement des donn\351es\n"
    " FILE a \351t\351 annul\351.";
static char mes_overwrite_cancel_s[] =
    "No se han sobrescrito\n"
    " los datos FILE.";
static char mes_overwrite_cancel_i[] =
    "La sovrascrittura dei dati\n"
    " FILE \350 stata annullata.";
#else
static char mes_overwrite_cancel_g[] = "OVERWRITE_CANCEL GER";
static char mes_overwrite_cancel_f[] = "OVERWRITE_CANCEL FRA";
static char mes_overwrite_cancel_s[] = "OVERWRITE_CANCEL SPA";
static char mes_overwrite_cancel_i[] = "OVERWRITE_CANCEL ITA";
#endif
static char mes_overwrite_cancel_j[] =
    "FILE\203f\201[\203^\202\314\n"
    "\217\343[\202\244\202\355]\217\221[\202\252]\202\253\202\360\222\206[\202\277\202\343]\216~[\202\244\202\265]\202\265\202\334\202\265\202\275\201B";
#if VERSION == VERSION_JPN
static char mes_save_end_e[] =
    "Finished saving FILE Data\n"
    "into Memory Card in SLOT. ";
#else
static char mes_save_end_e[] =
    "FILE Data was saved to\n"
    "the Memory Card in SLOT. ";
#endif
#if VERSION == VERSION_PAL
static char mes_save_end_g[] =
    "Die FILE-Daten wurden auf\n"
    "die Memory Card (Speicherkarte)\n"
    "in SLOT gespeichert.";
static char mes_save_end_f[] =
    "Les donn\351es FILE ont \351t\351\n"
    " sauvegard\351es sur la Memory Card\n"
    " (carte m\351moire) dans le SLOT.";
static char mes_save_end_s[] =
    "Se han guardado los datos FILE\n"
    " en la Memory Card (tarjeta\n"
    " de memoria) de la SLOT.";
static char mes_save_end_i[] =
    "I dati FILE sono stati salvati\n"
    " nella Memory Card (Scheda\n"
    " Memoria) nello SLOT.";
#else
static char mes_save_end_g[] = "SAVE_END GER";
static char mes_save_end_f[] = "SAVE_END FRA";
static char mes_save_end_s[] = "SAVE_END SPA";
static char mes_save_end_i[] = "SAVE_END ITA";
#endif
static char mes_save_end_j[] =
    "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\326\n"
    "FILE\203f\201[\203^\202\314\203Z\201[\203u\202\252\217I[\202\250]\202\355\202\350\202\334\202\265\202\275\201B";
static char mes_remain_blocks_e[] = "Free blocks in SLOT:";
#if VERSION == VERSION_PAL
static char mes_remain_blocks_g[] = "Freie Bl\366cke in SLOT:";
static char mes_remain_blocks_f[] = "Blocs libres dans le SLOT:";
static char mes_remain_blocks_s[] = "Bloques libres en la SLOT:";
static char mes_remain_blocks_i[] = "Blocchi liberi nello SLOT:";
#else
static char mes_remain_blocks_g[] = "REMAIN_BLOCKS GER";
static char mes_remain_blocks_f[] = "REMAIN_BLOCKS FRA";
static char mes_remain_blocks_s[] = "REMAIN_BLOCKS SPA";
static char mes_remain_blocks_i[] = "REMAIN_BLOCKS ITA";
#endif
static char mes_remain_blocks_j[] = "SLOT\202\314\213\363[\202\240]\202\253\203u\203\215\203b\203N\201F";
static char mes_blocks_e[] = "Blocks:";
#if VERSION == VERSION_PAL
static char mes_blocks_g[] = "Bl\366cke:";
static char mes_blocks_f[] = "Blocs:";
static char mes_blocks_s[] = "Bloques:";
static char mes_blocks_i[] = "Blocchi:";
#else
static char mes_blocks_g[] = "BLOCKS GER";
static char mes_blocks_f[] = "BLOCKS FRA";
static char mes_blocks_s[] = "BLOCKS SPA";
static char mes_blocks_i[] = "BLOCKS ITA";
#endif
static char mes_blocks_j[] = "\203u\203\215\203b\203N\201F";
#if VERSION == VERSION_JPN
static char mes_noload_exit_e[] =
    "Could not load FILE Data\n"
    "from Memory Card. ";
#else
static char mes_noload_exit_e[] =
    "Loading FILE Data from\n"
    "the Memory Card was cancelled. ";
#endif
#if VERSION == VERSION_PAL
static char mes_noload_exit_g[] =
    "Der Ladevorgang der Spielstand-Daten\n"
    " von der Memory Card (Speicherkarte)\n"
    " wurde abgebrochen.";
static char mes_noload_exit_f[] =
    "Le chargement des donn\351es\n"
    " de jeu a \351t\351 annul\351.";
static char mes_noload_exit_s[] =
    "No se han cargado los\n"
    " datos del juego.";
static char mes_noload_exit_i[] =
    "Il caricamento dei dati dalla\n"
    " Memory Card (Scheda Memoria) \350 stato annullato. ";
#else
static char mes_noload_exit_g[] = "NOLOAD_EXIT GER";
static char mes_noload_exit_f[] = "NOLOAD_EXIT FRA";
static char mes_noload_exit_s[] = "NOLOAD_EXIT SPA";
static char mes_noload_exit_i[] = "NOLOAD_EXIT ITA";
#endif
static char mes_noload_exit_j[] =
    "FILE\203f\201[\203^\202\314\n"
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\251\202\347\202\314\203\215\201[\203h\202\360\222\206[\202\277\202\343\202\244]\216~[\202\265]\202\265\202\334\202\265\202\275\201B";
#if VERSION == VERSION_JPN
static char mes_format_end_e[] =
    "Finished formatting Memory Card\n"
    "in SLOT. ";
#else
static char mes_format_end_e[] = "The Memory Card in SLOT has been formatted.";
#endif
#if VERSION == VERSION_PAL
static char mes_format_end_g[] =
    "Die Memory Card (Speicherkarte)\n"
    " in SLOT wurde formatiert.";
static char mes_format_end_f[] =
    "Le formatage de la Memory Card\n"
    " (carte m\351moire) dans le SLOT a r\351ussi.";
static char mes_format_end_s[] =
    "Se ha formateado la Memory Card\n"
    " (tarjeta de memoria) de la SLOT.";
static char mes_format_end_i[] =
    "La Memory Card (Scheda Memoria)\n"
    " nello SLOT \350 stata formattata.";
#else
static char mes_format_end_g[] = "FORMAT_END GER";
static char mes_format_end_f[] = "FORMAT_END FRA";
static char mes_format_end_s[] = "FORMAT_END SPA";
static char mes_format_end_i[] = "FORMAT_END ITA";
#endif
static char mes_format_end_j[] =
    "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\314\n"
    "\203t\203H\201[\203}\203b\203g\202\252\217I[\202\250]\202\355\202\350\202\334\202\265\202\275\201B";
#if VERSION == VERSION_JPN
static char mes_load_end_e[] =
    "Finished loading FILE Data\n"
    "from Memory Card in SLOT. ";
#else
static char mes_load_end_e[] =
    "The FILE Data has been loaded\n"
    "from the Memory Card in SLOT. ";
#endif
#if VERSION == VERSION_PAL
static char mes_load_end_g[] =
    "Die FILE-Daten wurden von der\n"
    " Memory Card (Speicherkarte)\n"
    " in SLOT geladen.";
static char mes_load_end_f[] =
    "Le chargement des donn\351es\n"
    " FILE contenues sur la Memory Card (carte m\351moire)\n"
    " dans le SLOT a r\351ussi.";
static char mes_load_end_s[] =
    "Se han cargado los datos FILE\n"
    " de la Memory Card (tarjeta\n"
    " de memoria) insertada en la SLOT.";
static char mes_load_end_i[] =
    "I dati FILE sono stati caricati\n"
    " dalla Memory Card (Scheda\n"
    " Memoria) nello SLOT.";
#else
static char mes_load_end_g[] = "LOAD_END GER";
static char mes_load_end_f[] = "LOAD_END FRA";
static char mes_load_end_s[] = "LOAD_END SPA";
static char mes_load_end_i[] = "LOAD_END ITA";
#endif
static char mes_load_end_j[] =
    "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\251\202\347\202\314\n"
    "FILE\203f\201[\203^\202\314\203\215\201[\203h\202\252\217I[\202\250]\202\355\202\350\202\334\202\265\202\275\201B";
#if VERSION == VERSION_JPN
static char mes_data_broken_e[] =
    "This FILE Data is corrupt\n"
    "and must be deleted. ";
#else
static char mes_data_broken_e[] =
    "The F-ZERO GX FILE Data on\n"
    "the Memory Card in SLOT\n"
    "is corrupted and must be deleted.";
#endif
#if VERSION == VERSION_PAL
static char mes_data_broken_g[] =
    "Die FILE-Daten sind\n"
    " fehlerhaft und m\374ssen\n"
    " gel\366scht werden.";
static char mes_data_broken_f[] =
    "La Memory Card (carte m\351moire) dans\n"
    " le SLOT contient des donn\351es FILE\n"
    " corrompues qui doivent \352tre effac\351es.";
static char mes_data_broken_s[] =
    "Los datos FILE est\341n da\361ados\n"
    " y hay que borrarlos.";
static char mes_data_broken_i[] =
    "I dati FILE sono danneggiati\n"
    " e devono essere cancellati.";
#else
static char mes_data_broken_g[] = "DATA_BROKEN GER";
static char mes_data_broken_f[] = "DATA_BROKEN FRA";
static char mes_data_broken_s[] = "DATA_BROKEN SPA";
static char mes_data_broken_i[] = "DATA_BROKEN ITA";
#endif
static char mes_data_broken_j[] =
    "FILE\203f\201[\203^\202\252\202\261\202\355\202\352\202\304\202\242\202\334\202\267\201B\n"
    "\203t\203@\203C\203\213\202\360\217\301[\202\265\202\345\202\244]\213\216[ \202\253\202\345]\202\265\202\334\202\267\201B";
#if VERSION == VERSION_JPN
static char mes_detach_e[] =
    "The Memory Card was removed. \n"
    "The operation has been stopped. ";
#else
static char mes_detach_e[] =
    "The Memory Card in SLOT was removed.\n"
    "Memory Card access was stopped. ";
#endif
#if VERSION == VERSION_PAL
static char mes_detach_g[] =
    "Die Memory Card (Speicherkarte) in SLOT\n"
    " wurde entfernt. Zugriff auf die\n"
    " Memory Card (Speicherkarte)\n"
    " wurde abgebrochen.";
static char mes_detach_f[] =
    "La Memory Card (carte m\351moire) dans\n"
    " le SLOT a \351t\351 retir\351e.\n"
    " L'acc\350s \340 la Memory Card\n"
    " (carte m\351moire) a \351t\351 annul\351.";
static char mes_detach_s[] =
    "Se ha extra\355do la Memory Card\n"
    " (tarjeta de memoria) de la SLOT.\n"
    " Se ha detenido el proceso.";
static char mes_detach_i[] =
    "La Memory Card (Scheda Memoria)\n"
    " \350 stata rimossa dallo SLOT. Interrotto\n"
    " l'accesso alla Memory Card (Scheda Memoria).";
#else
static char mes_detach_g[] = "DETACH GER";
static char mes_detach_f[] = "DETACH FRA";
static char mes_detach_s[] = "DETACH SPA";
static char mes_detach_i[] = "DETACH ITA";
#endif
static char mes_detach_j[] =
    "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\252\224\262[\202\312]\202\251\202\352\202\334\202\265\202\275\201B\n"
    "\215\354[\202\263\202\254]\213\306[\202\345\202\244]\202\360\222\206[\202\277\202\343]\216~[\202\244\202\265]\202\265\202\334\202\267\201B";
#if VERSION == VERSION_JPN
static char mes_nofile_e[] = "There is no FILE Data in SLOT. ";
#else
static char mes_nofile_e[] =
    "There is no FILE Data on\n"
    "the Memory Card in SLOT. ";
#endif
#if VERSION == VERSION_PAL
static char mes_nofile_g[] =
    "Auf der Memory Card (Speicherkarte)\n"
    " in SLOT befinden sich keine FILE-Daten.";
static char mes_nofile_f[] =
    "La Memory Card (carte m\351moire)\n"
    " dans le SLOT ne contient pas\n"
    " de donn\351es FILE.";
static char mes_nofile_s[] =
    "No existen datos FILE en la\n"
    "Memory Card (tarjeta\n"
    " de memoria) de la SLOT.";
static char mes_nofile_i[] =
    "Nella Memory Card (Scheda Memoria)\n"
    " nello SLOT non si trovano dati FILE.";
#else
static char mes_nofile_g[] = "NOFILE GER";
static char mes_nofile_f[] = "NOFILE FRA";
static char mes_nofile_s[] = "NOFILE SPA";
static char mes_nofile_i[] = "NOFILE ITA";
#endif
static char mes_nofile_j[] =
    "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\202\315\n"
    "FILE\203f\201[\203^\202\252\202\240\202\350\202\334\202\271\202\361\201B";
#if VERSION != VERSION_JPN
static char mes_nofile2_e[] =
    "There is no Replay Data on\n"
    "the Memory Card in SLOT. ";
#if VERSION == VERSION_PAL
static char mes_nofile2_g[] =
    "Auf der Memory Card (Speicherkarte)\n"
    " in SLOT befinden sich keine Replay-Daten.";
static char mes_nofile2_f[] =
    "La Memory Card (carte m\351moire)\n"
    " dans le SLOT ne contient pas\n"
    " de donn\351es de la course.";
static char mes_nofile2_s[] =
    "No hay de repetici\363n en la Memory Card\n"
    " (tarjeta de memoria) de la SLOT.";
static char mes_nofile2_i[] =
    "Nella Memory Card (Scheda Memoria)\n"
    " nello SLOT non si trovano dati replay.";
#else
static char mes_nofile2_g[] = "NOFILE GER";
static char mes_nofile2_f[] = "NOFILE FRA";
static char mes_nofile2_s[] = "NOFILE SPA";
static char mes_nofile2_i[] = "NOFILE ITA";
#endif
static char mes_nofile2_j[] =
    "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\202\315\n"
    "FILE\203f\201[\203^\202\252\202\240\202\350\202\334\202\271\202\361\201B";
#endif
#if VERSION != VERSION_JPN
static char mes_nofile3_e[] =
    "There is no Ghost Data on\n"
    "the Memory Card in SLOT. ";
#if VERSION == VERSION_PAL
static char mes_nofile3_g[] =
    "Auf der Memory Card (Speicherkarte)\n"
    " in SLOT befinden sich keine Geist-Daten.";
static char mes_nofile3_f[] =
    "La Memory Card (carte m\351moire)\n"
    " dans le SLOT ne contient pas\n"
    " de donn\351es du fant\364me.";
static char mes_nofile3_s[] =
    "No hay datos de nave fantasma en la Memory Card\n"
    " (tarjeta de memoria) de la SLOT.";
static char mes_nofile3_i[] =
    "Nella Memory Card (Scheda Memoria)\n"
    " nello SLOT non si trovano dati fantasma.";
#else
static char mes_nofile3_g[] = "NOFILE GER";
static char mes_nofile3_f[] = "NOFILE FRA";
static char mes_nofile3_s[] = "NOFILE SPA";
static char mes_nofile3_i[] = "NOFILE ITA";
#endif
static char mes_nofile3_j[] =
    "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\202\315\n"
    "FILE\203f\201[\203^\202\252\202\240\202\350\202\334\202\271\202\361\201B";
#endif
#if VERSION != VERSION_JPN
static char mes_nofile4_e[] =
    "There is no Emblem Data on\n"
    "the Memory Card in SLOT. ";
#if VERSION == VERSION_PAL
static char mes_nofile4_g[] =
    "Auf der Memory Card (Speicherkarte)\n"
    " in SLOT befinden sich keine Abzeichen-Daten.";
static char mes_nofile4_f[] =
    "La Memory Card (carte m\351moire)\n"
    " dans le SLOT ne contient pas\n"
    " de donn\351es de l'embl\350me.";
static char mes_nofile4_s[] =
    "No hay del escudo en la Memory Card\n"
    " (tarjeta de memoria) de la SLOT.";
static char mes_nofile4_i[] =
    "Nella Memory Card (Scheda Memoria)\n"
    " nello SLOT non si trovano dati simbolo.";
#else
static char mes_nofile4_g[] = "NOFILE GER";
static char mes_nofile4_f[] = "NOFILE FRA";
static char mes_nofile4_s[] = "NOFILE SPA";
static char mes_nofile4_i[] = "NOFILE ITA";
#endif
static char mes_nofile4_j[] =
    "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\202\315\n"
    "FILE\203f\201[\203^\202\252\202\240\202\350\202\334\202\271\202\361\201B";
#endif
#if VERSION == VERSION_JPN
static char mes_nolist_exit_e[] =
    "Could not read the list of the FILE Data\n"
    "in SLOT. ";
#else
static char mes_nolist_exit_e[] =
    "Unable to get the data list\n"
    "on the Memory Card in SLOT. ";
#endif
#if VERSION == VERSION_PAL
static char mes_nolist_exit_g[] =
    "Die Liste der Daten konnte auf\n"
    " die Memory Card (Speicherkarte)\n"
    " in SLOT nicht gespeichert werden.";
static char mes_nolist_exit_f[] =
    "Impossible d'obtenir la liste des\n"
    " donn\351es contenues sur la Memory\n"
    " Card (carte m\351moire) dans le SLOT.";
static char mes_nolist_exit_s[] =
    "No se han podido leer los\n"
    " datos de la Memory Card\n"
    " (tarjeta de memoria) de la SLOT.";
static char mes_nolist_exit_i[] =
    "Impossibile caricare la lista\n"
    " dei dati della Memory Card\n"
    " (Scheda Memoria) nello SLOT.";
#else
static char mes_nolist_exit_g[] = "NOLIST_EXIT GER";
static char mes_nolist_exit_f[] = "NOLIST_EXIT FRA";
static char mes_nolist_exit_s[] = "NOLIST_EXIT SPA";
static char mes_nolist_exit_i[] = "NOLIST_EXIT ITA";
#endif
static char mes_nolist_exit_j[] =
    "SLOT\202\314\203f\201[\203^\203\212\203X\203g\202\252\n"
    "\202\306\202\352\202\334\202\271\202\361\202\305\202\265\202\275\201B";
#if VERSION == VERSION_JPN
static char mes_list_no_exist_e[] =
    "There is no FILE Data\n"
    "in Memory Card in SLOT. ";
#else
static char mes_list_no_exist_e[] =
    "There is no data on\n"
    "the Memory Card in SLOT. ";
#endif
#if VERSION == VERSION_PAL
static char mes_list_no_exist_g[] =
    "Auf der Memory Card (Speicherkarte)\n"
    " in SLOT befinden sich keine Spielstand-Daten.";
static char mes_list_no_exist_f[] =
    "Aucune donn\351e sur la Memory Card\n"
    " (carte m\351moire) dans le SLOT.";
static char mes_list_no_exist_s[] =
    "No existen en la  Memory Card\n"
    " (tarjeta de memoria) de la SLOT.";
static char mes_list_no_exist_i[] =
    "Nella Memory Card (Scheda Memoria)\n"
    " nello SLOT  non vi sono dati.";
#else
static char mes_list_no_exist_g[] = "LIST_NO_EXIST GER";
static char mes_list_no_exist_f[] = "LIST_NO_EXIST FRA";
static char mes_list_no_exist_s[] = "LIST_NO_EXIST SPA";
static char mes_list_no_exist_i[] = "LIST_NO_EXIST ITA";
#endif
static char mes_list_no_exist_j[] =
    "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\202\315\n"
    "\203f\201[\203^\202\2521\202\302\202\340\202\240\202\350\202\334\202\271\202\361\202\305\202\265\202\275\201B";
#if VERSION == VERSION_JPN
static char mes_list_end_e[] =
    "Finished reading\n"
    "the list of the FILE Data\n"
    "on Memory Card in SLOT. ";
#else
static char mes_list_end_e[] =
    "The data list on the Memory Card\n"
    "in SLOT has been loaded.";
#endif
#if VERSION == VERSION_PAL
static char mes_list_end_g[] =
    "Die Liste der Daten von der\n"
    " Memory Card (Speicherkarte)\n"
    " in SLOT wurde geladen.";
static char mes_list_end_f[] =
    "La liste des donn\351es\n"
    " contenues sur la Memory Card\n"
    " (carte m\351moire) dans le\n"
    " SLOT a \351t\351 charg\351e.";
static char mes_list_end_s[] =
    "Se han cargado los datos\n"
    " de la Memory Card (tarjeta de\n"
    " memoria) insertada en la SLOT.";
static char mes_list_end_i[] =
    "\310 stata caricata la lista\n"
    " dei dati della Memory Card\n"
    " (Scheda Memoria) che si trova\n"
    " nello SLOT. ";
#else
static char mes_list_end_g[] = "LIST_END GER";
static char mes_list_end_f[] = "LIST_END FRA";
static char mes_list_end_s[] = "LIST_END SPA";
static char mes_list_end_i[] = "LIST_END ITA";
#endif
static char mes_list_end_j[] =
    "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\314\n"
    "\203f\201[\203^\203\212\203X\203g\202\360\223\307[\202\346]\202\335\202\261\202\335\202\334\202\265\202\275\201B";
#if VERSION == VERSION_JPN
static char mes_check_end_e[] = "CHECK_END_ENG";
#else
static char mes_check_end_e[] = "Done checking the Memory Card in SLOT.";
#endif
#if VERSION == VERSION_PAL
static char mes_check_end_g[] =
    "\334berpr\374fung der\n"
    " Memory Card (Speicherkarte)\n"
    " in SLOT abgeschlossen.";
static char mes_check_end_f[] =
    "V\351rification de la\n"
    " Memory Card (carte m\351moire)\n"
    " dans le SLOT termin\351e.";
static char mes_check_end_s[] =
    "Se ha efectuado la\n"
    " comprobaci\363n de la Memory Card\n"
    " (tarjeta de memoria) de la SLOT.";
static char mes_check_end_i[] =
    "Il controllo della Memory\n"
    " Card (Scheda Memoria) nello\n"
    " SLOT \350 stato completato.";
#else
static char mes_check_end_g[] = "CHECK_END GER";
static char mes_check_end_f[] = "CHECK_END FRA";
static char mes_check_end_s[] = "CHECK_END SPA";
static char mes_check_end_i[] = "CHECK_END ITA";
#endif
static char mes_check_end_j[] =
    "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\314\n"
    "\203`\203F\203b\203N\202\252[\202\265]\217I[\202\343\202\244]\227\271[\202\350\202\345]\202\265[\202\244]\202\334\202\265\202\275\201B";
#if VERSION == VERSION_JPN
static char mes_nodel_exit_e[] = "Did not delete the FILE Data in SLOT. ";
#else
static char mes_nodel_exit_e[] =
    "FILE Data deletion on the Memory Card\n"
    "in SLOT was cancelled.";
#endif
#if VERSION == VERSION_PAL
static char mes_nodel_exit_g[] =
    "Der L\366schvorgang der\n"
    " FILE-Daten auf der Memory Card\n"
    " (Speicherkarte) wurde abgebrochen.";
static char mes_nodel_exit_f[] =
    "L'effacement des donn\351es\n"
    " FILE sur la Memory Card (carte\n"
    " m\351moire) dans le SLOT a \351t\351 annul\351.";
static char mes_nodel_exit_s[] =
    "No se han borrado los datos FILE de\n"
    " la Memory Card (tarjeta de\n"
    " memoria) insertada en la SLOT.";
static char mes_nodel_exit_i[] =
    "La cancellazione dei dati FILE\n"
    " nella Memory Card (Scheda Memoria)\n"
    " nello SLOT \350 stata annullata.";
#else
static char mes_nodel_exit_g[] = "NODEL_EXIT GER";
static char mes_nodel_exit_f[] = "NODEL_EXIT FRA";
static char mes_nodel_exit_s[] = "NODEL_EXIT SPA";
static char mes_nodel_exit_i[] = "NODEL_EXIT ITA";
#endif
static char mes_nodel_exit_j[] = "SLOT\202\314FILE\203f\201[\203^\202\314\215\355[\202\263\202\255]\217\234[\202\266\202\345]\202\360\222\206[\202\277\202\343\202\244]\216~[\202\265]\202\265\202\334\202\265\202\275\201B";
#if VERSION == VERSION_JPN
static char mes_delete_end_e[] =
    "Deleted a file in the FILE Data\n"
    "in SLOT";
#else
static char mes_delete_end_e[] = "1 FILE Data was erased from the Memory Card in SLOT.";
#endif
#if VERSION == VERSION_PAL
static char mes_delete_end_g[] =
    "Von der Memory Card (Speicherkarte)\n"
    " in SLOT wurde 1 Datei der\n"
    " FILE-Daten gel\366scht.";
static char mes_delete_end_f[] =
    "Les donn\351es FILE ont \351t\351\n"
    " effac\351es de la Memory Card\n"
    " (carte m\351moire) dans le SLOT.";
static char mes_delete_end_s[] =
    "Se ha borrado 1 archivo de\n"
    "datos FILE de la Memory Card\n"
    "(tarjeta de memoria) insertada\n"
    " en la SLOT. ";
static char mes_delete_end_i[] =
    "Cancellato 1 file di dati\n"
    " FILE della Memory Card\n"
    " (Scheda Memoria) nello SLOT.";
#else
static char mes_delete_end_g[] = "DELETE_END GER";
static char mes_delete_end_f[] = "DELETE_END FRA";
static char mes_delete_end_s[] = "DELETE_END SPA";
static char mes_delete_end_i[] = "DELETE_END ITA";
#endif
static char mes_delete_end_j[] = "SLOT\202\314FILE\203f\201[\203^\202\360\202P\202\302\217\301[\202\257]\202\265\202\334\202\265\202\275\201B";
#if VERSION == VERSION_JPN
static char mes_format_now_e[] = "Now formatting";
#else
static char mes_format_now_e[] = "NOW FORMATTING";
#endif
#if VERSION == VERSION_PAL
static char mes_format_now_g[] = "FORMATIERVORGANG...";
static char mes_format_now_f[] = "FORMATAGE EN  COURS";
static char mes_format_now_s[] = "FORMATEANDO...";
static char mes_format_now_i[] = "FORMATTAZIONE IN CORSO";
#else
static char mes_format_now_g[] = "FORMAT_NOW GER";
static char mes_format_now_f[] = "FORMAT_NOW FRA";
static char mes_format_now_s[] = "FORMAT_NOW SPA";
static char mes_format_now_i[] = "FORMAT_NOW ITA";
#endif
static char mes_format_now_j[] = "NOW FORMATTING";
#if VERSION == VERSION_JPN
static char mes_save_now_e[] = "Now saving";
#else
static char mes_save_now_e[] = "NOW SAVING";
#endif
#if VERSION == VERSION_PAL
static char mes_save_now_g[] = "SPEICHERVORGANG...";
static char mes_save_now_f[] = "SAUVEGARDE EN COURS";
static char mes_save_now_s[] = "GUARDANDO...";
static char mes_save_now_i[] = "SALVATAGGIO IN CORSO";
#else
static char mes_save_now_g[] = "SAVE_NOW GER";
static char mes_save_now_f[] = "SAVE_NOW FRA";
static char mes_save_now_s[] = "SAVE_NOW SPA";
static char mes_save_now_i[] = "SAVE_NOW ITA";
#endif
static char mes_save_now_j[] = "NOW SAVING";
#if VERSION == VERSION_JPN
static char mes_list_now_e[] = " Now reading the list";
#else
static char mes_list_now_e[] = "NOW MAKING LIST";
#endif
#if VERSION == VERSION_PAL
static char mes_list_now_g[] = "LISTE WIRD ERSTELLT...";
static char mes_list_now_f[] = "CREATION DE LA LISTE EN COURS";
static char mes_list_now_s[] = "CREANDO LISTA...";
static char mes_list_now_i[] = "PREPARAZIONE LISTA";
#else
static char mes_list_now_g[] = "LIST_NOW GER";
static char mes_list_now_f[] = "LIST_NOW FRA";
static char mes_list_now_s[] = "LIST_NOW SPA";
static char mes_list_now_i[] = "LIST_NOW ITA";
#endif
static char mes_list_now_j[] = "NOW MAKING LIST";
#if VERSION == VERSION_JPN
static char mes_list_now2_e[] = " Now checking";
#else
static char mes_list_now2_e[] = "NOW CHECKING";
#endif
static char mes_list_now2_g[] = "LIST_NOW GER";
static char mes_list_now2_f[] = "LIST_NOW FRA";
static char mes_list_now2_s[] = "LIST_NOW SPA";
static char mes_list_now2_i[] = "LIST_NOW ITA";
static char mes_list_now2_j[] = "NOW CHECKING";
#if VERSION == VERSION_JPN
static char mes_access_e[] =
    "Loading FILE Data from Memory Card. \n"
    "Do not touch the Memory Card\n"
    "or the POWER Button. ";
#else
static char mes_access_e[] =
    "Accessing the Memory Card in SLOT.\n"
    "Do not touch the Memory Card or POWER Button.";
#endif
#if VERSION == VERSION_PAL
static char mes_access_g[] =
    "Zugriff auf die Memory Card (Speicherkarte) in\n"
    "SLOT. Bitte entferne nicht die Memory Card\n"
    "(Speicherkarte) und bet\344tige nicht den POWER-Schalter.";
static char mes_access_f[] =
    "Acc\350s \340 la Memory Card (carte m\351moire) dans le\n"
    "SLOT en cours... Veuillez ne pas toucher \340 la\n"
    "Memory Card (carte m\351moire) ni au bouton POWER.";
static char mes_access_s[] =
    "Se van a guardar los datos. No toques\n"
    "ni la Memory Card (tarjeta de\n"
    "memoria) ni el Bot\363n POWER.";
static char mes_access_i[] =
    "Accesso alla Memory Card (Scheda Memoria) nello\n"
    "SLOT in corso. Non toccare la Memory Card\n"
    "(Scheda Memoria) o il pulsante POWER.";
#else
static char mes_access_g[] = "ACCESS GER";
static char mes_access_f[] = "ACCESS FRA";
static char mes_access_s[] = "ACCESS SPA";
static char mes_access_i[] = "ACCESS ITA";
#endif
static char mes_access_j[] =
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\311\203A\203N\203Z\203X\222\206[\202\277\202\343\202\244]\202\305\202\267\201B\n"
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\342\223d[\202\305\202\361]\214\271[\202\260\202\361]\202\311\220G[\202\263\202\355]\202\347\202\310\202\242\202\305\202\255\202\276\202\263\202\242\201B\n";
#if VERSION == VERSION_JPN
static char mes_access2_e[] =
    "Accessing Memory Card. \n"
    "Do not touch the Memory Card\n"
    "or the POWER Button. ";
#else
static char mes_access2_e[] =
    "Accessing the Memory Card in SLOT.\n"
    "Do not touch the Memory Card or POWER Button.";
#endif
#if VERSION == VERSION_PAL
static char mes_access2_g[] =
    "Zugriff auf die Memory Card (Speicherkarte) in\n"
    "SLOT. Bitte entferne nicht die Memory Card\n"
    "(Speicherkarte) und bet\344tige nicht den POWER-Schalter.";
static char mes_access2_f[] =
    "Acc\350s \340 la Memory Card (carte m\351moire) dans le\n"
    "SLOT en cours... Veuillez ne pas toucher \340 la\n"
    "Memory Card (carte m\351moire) ni au bouton POWER.";
static char mes_access2_s[] =
    "Se van a guardar los datos. No toques\n"
    "ni la Memory Card (tarjeta de\n"
    "memoria) ni el Bot\363n POWER.";
static char mes_access2_i[] =
    "Accesso alla Memory Card (Scheda Memoria) nello\n"
    "SLOT in corso. Non toccare la Memory Card\n"
    "(Scheda Memoria) o il pulsante POWER.";
#else
static char mes_access2_g[] = "ACCESS GER";
static char mes_access2_f[] = "ACCESS FRA";
static char mes_access2_s[] = "ACCESS SPA";
static char mes_access2_i[] = "ACCESS ITA";
#endif
static char mes_access2_j[] =
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\311\203A\203N\203Z\203X\222\206[\202\277\202\343\202\244]\202\305\202\267\201B\n"
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\342\223d[\202\305\202\361]\214\271[\202\260\202\361]\202\311\220G[\202\263\202\355]\202\347\202\310\202\242\202\305\202\255\202\276\202\263\202\242\201B\n";
#if VERSION == VERSION_JPN
static char mes_save_query_e[] =
    "Do you want to save\n"
    "FILE Data in SLOT?";
#else
static char mes_save_query_e[] = "OK to save FILE to the Memory Card in SLOT?";
#endif
#if VERSION == VERSION_PAL
static char mes_save_query_g[] =
    "Sollen die FILE-Daten auf die\n"
    " Memory Card (Speicherkarte)\n"
    " in SLOT gespeichert werden?";
static char mes_save_query_f[] =
    "Voulez-vous sauvegarder les\n"
    " donn\351es FILE sur la Memory Card\n"
    " (carte m\351moire) dans le SLOT?";
static char mes_save_query_s[] =
    "\277Seguro que deseas guardar\n"
    " los datos FILE en la Memory Card (tarjeta\n"
    " de memoria) de la SLOT?";
static char mes_save_query_i[] =
    "Vuoi salvare i dati FILE nella\n"
    " Memory Card (Scheda\n"
    " Memoria) nello SLOT?";
#else
static char mes_save_query_g[] = "SAVE_QUERY GER";
static char mes_save_query_f[] = "SAVE_QUERY FRA";
static char mes_save_query_s[] = "SAVE_QUERY SPA";
static char mes_save_query_i[] = "SAVE_QUERY ITA";
#endif
static char mes_save_query_j[] =
    "SLOT\202\311FILE\202\360\203Z\201[\203u\202\265\202\304\202\340\n"
    "\202\346\202\353\202\265\202\242\202\305\202\267\202\251\201H";
#if VERSION == VERSION_JPN
static char mes_cannot_save_e[] =
    "You can't save data if you\n"
    "start with this Memory Card. ";
#else
static char mes_cannot_save_e[] =
    "If you start now,\n"
    "you will not be able to save.";
#endif
#if VERSION == VERSION_PAL
static char mes_cannot_save_g[] =
    "Wenn du jetzt beginnst,\n"
    " kannst du nicht mehr speichern!";
static char mes_cannot_save_f[] =
    "Votre partie ne pourra pas \352tre\n"
    " sauvegard\351e si vous commencez maintenant.";
static char mes_cannot_save_s[] =
    "Si comienzas a jugar ahora,\n"
    " no podr\341s guardar datos.";
static char mes_cannot_save_i[] =
    "Se inizi il gioco ora\n"
    " non potrai salvare.";
#else
static char mes_cannot_save_g[] = "CANNOT_SAVE GER";
static char mes_cannot_save_f[] = "CANNOT_SAVE FRA";
static char mes_cannot_save_s[] = "CANNOT_SAVE SPA";
static char mes_cannot_save_i[] = "CANNOT_SAVE ITA";
#endif
static char mes_cannot_save_j[] =
    "\202\261\202\314\202\334\202\334\216n[\202\315\202\266]\202\337\202\275\217\352[\202\316]\215\207[\202\240\202\242]\n"
    "\203Z\201[\203u\202\305\202\253\202\334\202\271\202\361";
#if VERSION == VERSION_JPN
static char mes_cannot_save_nocard_e[] =
    "No Memory Card Detected. \n"
    "You can't save data\n"
    "without a Memory Card. ";
#else
static char mes_cannot_save_nocard_e[] =
    "There are no Memory Cards inserted properly.\n"
    "Please check connections or insert a Memory Card.\n"
    "If you start now, you will not be able to save the game.";
#endif
#if VERSION == VERSION_PAL
static char mes_cannot_save_nocard_g[] =
    "Es sind keine Memory Cards (Speicherkarten)\n"
    "ordnungsgem\344\337 eingesteckt. Bitte \374berpr\374fe die\n"
    "Verbindungen oder stecke eine Memory Card (Speicherkarte)\n"
    "ein. Wenn du jetzt beginnst, kannst du nicht speichern.";
static char mes_cannot_save_nocard_f[] =
    "Aucune Memory Card (carte m\351moire) n'est d\351tect\351e.\n"
    "Veuillez v\351rifier qu'une Memory Card (carte m\351moire)\n"
    "est bien ins\351r\351e. Sans Memory Card (carte m\351moire)\n"
    "votre partie ne pourra pas \352tre sauvegard\351e.";
static char mes_cannot_save_nocard_s[] =
    "No se ha detectado ninguna Memory Card (tarjeta de\n"
    "memoria). Comprueba las conexiones o inserta una Memory\n"
    "Card. Si comienzas a jugar ahora, no podr\341s guardar datos.";
static char mes_cannot_save_nocard_i[] =
    "Nello SLOT non \350 inserita alcuna Memory Card (Scheda\n"
    "Memoria) o la Memory Card (Scheda Memoria) non \350 inserita\n"
    "correttamente. Se inizi il gioco ora non potrai salvare.";
#else
static char mes_cannot_save_nocard_g[] = "CANNOT_SAVE_NOCARD GER";
static char mes_cannot_save_nocard_f[] = "CANNOT_SAVE_NOCARD FRA";
static char mes_cannot_save_nocard_s[] = "CANNOT_SAVE_NOCARD SPA";
static char mes_cannot_save_nocard_i[] = "CANNOT_SAVE_NOCARD ITA";
#endif
static char mes_cannot_save_nocard_j[] =
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\252\214\251[\202\335]\202\302\202\251\202\350\202\334\202\271\202\361\201B\n"
    "\220\332[\202\271\202\302]\221\261[\202\274\202\255]\202\360\212m[\202\251\202\255]\224F[\202\311\202\361]\202\265\202\304\202\255\202\276\202\263\202\242\201B\n"
    "\202\261\202\314\202\334\202\334\216n[\202\315\202\266]\202\337\202\275\217\352[\202\316]\215\207[\202\240\202\242]\n"
    "\203Z\201[\203u\202\305\202\253\202\334\202\271\202\361";
#if VERSION == VERSION_JPN
static char mes_cannot_save_nocard2_e[] =
    "You can't save data\n"
    "without a Memory Card. ";
#else
static char mes_cannot_save_nocard2_e[] =
    "The device in SLOT is not supported.\n"
    "Please insert a Memory Card.";
#endif
#if VERSION == VERSION_PAL
static char mes_cannot_save_nocard2_g[] =
    "Das Objekt in SLOT wird nicht als\n"
    " Memory Card (Speicherkarte) anerkannt.\n"
    " Bitte stecke eine Memory Card ein.";
static char mes_cannot_save_nocard2_f[] =
    "L'objet ins\351r\351 dans le SLOT\n"
    " n'est pas valide.  Remplacez-le par\n"
    " une Memory Card (carte m\351moire).";
static char mes_cannot_save_nocard2_s[] =
    "El objeto insertado en la SLOT no\n"
    " es v\341lido.  Inserta una Memory\n"
    " Card (tarjeta de memoria).";
static char mes_cannot_save_nocard2_i[] =
    "L'oggetto presente nello SLOT non\n"
    " \350 idoneo. Inserisci una Memory\n"
    " Card (Scheda Memoria) idonea.";
#else
static char mes_cannot_save_nocard2_g[] = "CANNOT_SAVE_NOCARD GER";
static char mes_cannot_save_nocard2_f[] = "CANNOT_SAVE_NOCARD FRA";
static char mes_cannot_save_nocard2_s[] = "CANNOT_SAVE_NOCARD SPA";
static char mes_cannot_save_nocard2_i[] = "CANNOT_SAVE_NOCARD ITA";
#endif
static char mes_cannot_save_nocard2_j[] =
    "\203\201\203\202\203\212\201[\203J\201[\203h\210\310\212O\202\314\202\340\202\314\202\252\214\251[\202\335]\202\302\202\251\202\350\202\334\202\265\202\275\201B\n"
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\360\202\263\202\265\202\304\202\255\202\276\202\263\202\242\201B";
#if VERSION == VERSION_JPN
static char mes_other_data_e[] = "This card isn't a same card. ";
#else
static char mes_other_data_e[] =
    "Either Game Data was not loaded\n"
    "or the original Memory Card,\n"
    "from which the Game data was loaded,\n"
    "has been removed.";
#endif
#if VERSION == VERSION_PAL
static char mes_other_data_g[] =
    "Entweder konnten die Spielstand-Daten nicht geladen\n"
    " werden oder die urspr\374nglich eingesteckte Memory\n"
    " Card (Speicherkarte), von der die Spielstand-Daten\n"
    " geladen worden waren, wurde entfernt.";
static char mes_other_data_f[] =
    "Soit le chargement de la partie a \351chou\351,\n"
    " soit la Memory Card (carte m\351moire) contenant\n"
    " la sauvegarde a \351t\351 retir\351e.";
static char mes_other_data_s[] =
    "No se han cargado los datos del juego o se ha\n"
    " extra\355do la Memory Card (tarjeta de memoria)\n"
    " que conten\355a dichos datos.";
static char mes_other_data_i[] =
    "I dati di gioco non sono stati caricati,\n"
    " oppure \350 stata rimossa la Memory Card\n"
    " (Scheda Memoria) da cui il gioco \350 stato\n"
    " caricato inizialmente.";
#else
static char mes_other_data_g[] = "GER";
static char mes_other_data_f[] = "FRA";
static char mes_other_data_s[] = "SPA";
static char mes_other_data_i[] = "ITA";
#endif
static char mes_other_data_j[] =
    "\203Q\201[\203\200\203f\201[\203^\202\252\203\215\201[\203h\202\263\202\352\202\304\202\242\202\310\202\242\202\251\n"
    "\203Q\201[\203\200\203f\201[\203^\202\360\203\215\201[\203h\202\265\202\275\203\201\203\202\203\212\201[\203J\201[\203h\n"
    "\202\305\202\315\202\240\202\350\202\334\202\271\202\361\201B(\203Q\201[\203\200\203f\201[\203^\202\314\203Z\201[\203u\201A\n"
    "\203\215\201[\203h\202\315\201A\203I\203v\203V\203\207\203\223\202\314\203\201\203\202\203\212\201[\203J\201[\203h\n"
    "\203\201\203j\203\205\201[\202\251\202\347\211\302[\202\251]\224\\[\202\314\202\244]\202\305\202\267\201B)";
#if VERSION == VERSION_JPN
static char mes_other_data2_e[] = "This card isn't a same card. ";
#else
static char mes_other_data2_e[] =
    "Either Game Data was not loaded\n"
    "or the original Memory Card,\n"
    "from which the Game data was loaded,\n"
    " has been removed.";
#endif
#if VERSION == VERSION_PAL
static char mes_other_data2_g[] =
    "Entweder konnten die Spielstand-Daten nicht geladen\n"
    " werden oder die urspr\374nglich eingesteckte Memory\n"
    " Card (Speicherkarte), von der die Spielstand-Daten\n"
    " geladen worden waren, wurde entfernt.";
static char mes_other_data2_f[] =
    "Soit le chargement de la partie a \351chou\351,\n"
    " soit la Memory Card (carte m\351moire) contenant\n"
    " la sauvegarde a \351t\351 retir\351e.";
static char mes_other_data2_s[] =
    "No se han cargado los datos del juego o se ha\n"
    " extra\355do la Memory Card (tarjeta de memoria)\n"
    " que conten\355a dichos datos.";
static char mes_other_data2_i[] =
    "I dati di gioco non sono stati caricati,\n"
    " oppure \350 stata rimossa la Memory Card\n"
    " (Scheda Memoria) da cui il gioco \350 stato\n"
    " caricato inizialmente.";
#else
static char mes_other_data2_g[] = "GER";
static char mes_other_data2_f[] = "FRA";
static char mes_other_data2_s[] = "SPA";
static char mes_other_data2_i[] = "ITA";
#endif
static char mes_other_data2_j[] =
    "\203Q\201[\203\200\203f\201[\203^\202\252\203\215\201[\203h\202\263\202\352\202\304\202\242\202\310\202\242\202\251\n"
    "\203Q\201[\203\200\203f\201[\203^\202\360\203\215\201[\203h\202\265\202\275\203\201\203\202\203\212\201[\203J\201[\203h\n"
    "\202\305\202\315\202\240\202\350\202\334\202\271\202\361\201B";
static char mes_file_e[] = "Data";
#if VERSION == VERSION_PAL
static char mes_file_g[] = "Daten";
static char mes_file_f[] = "Donn\351es";
static char mes_file_s[] = "datos";
static char mes_file_i[] = "Dati";
#else
static char mes_file_g[] = "File GER";
static char mes_file_f[] = "File FRA";
static char mes_file_s[] = "File SPA";
static char mes_file_i[] = "File ITA";
#endif
static char mes_file_j[] = "\203f\201[\203^";
static char mes_system_e[] = "Game";
#if VERSION == VERSION_PAL
static char mes_system_g[] = "Spiel";
static char mes_system_f[] = "de jeu";
static char mes_system_s[] = "del juego";
static char mes_system_i[] = "di gioco";
#else
static char mes_system_g[] = "System GER";
static char mes_system_f[] = "System FRA";
static char mes_system_s[] = "System SPA";
static char mes_system_i[] = "System ITA";
#endif
static char mes_system_j[] = "\203Q\201[\203\200";
static char mes_debug_e[] = "Debug";
static char mes_debug_g[] = "Debug GER";
static char mes_debug_f[] = "Debug FRA";
static char mes_debug_s[] = "Debug SPA";
static char mes_debug_i[] = "Debug ITA";
static char mes_debug_j[] = "\203f\203o\203b\203O";
static char mes_replay_e[] = "Replay";
#if VERSION == VERSION_PAL
static char mes_replay_g[] = "Replay";
static char mes_replay_f[] = "de la course";
static char mes_replay_s[] = "de repetici\363n";
static char mes_replay_i[] = "replay";
#else
static char mes_replay_g[] = "Replay GER";
static char mes_replay_f[] = "Replay FRA";
static char mes_replay_s[] = "Replay SPA";
static char mes_replay_i[] = "Replay ITA";
#endif
static char mes_replay_j[] = "\203\212\203v\203\214\203C";
static char mes_emblem_e[] = "Emblem";
#if VERSION == VERSION_PAL
static char mes_emblem_g[] = "Abzeichen";
static char mes_emblem_f[] = "de l'embl\350me";
static char mes_emblem_s[] = "de escudos";
static char mes_emblem_i[] = "simbolo";
#else
static char mes_emblem_g[] = "Emblem GER";
static char mes_emblem_f[] = "Emblem FRA";
static char mes_emblem_s[] = "Emblem SPA";
static char mes_emblem_i[] = "Emblem ITA";
#endif
static char mes_emblem_j[] = "\203G\203\223\203u\203\214\203\200";
static char mes_ghost_e[] = "Ghost";
#if VERSION == VERSION_PAL
static char mes_ghost_g[] = "Geist";
static char mes_ghost_f[] = "du fant\364me";
static char mes_ghost_s[] = "de nave fantasma";
static char mes_ghost_i[] = "fantasma";
#else
static char mes_ghost_g[] = "Ghost GER";
static char mes_ghost_f[] = "Ghost FRA";
static char mes_ghost_s[] = "Ghost SPA";
static char mes_ghost_i[] = "Ghost ITA";
#endif
static char mes_ghost_j[] = "\203S\201[\203X\203g";
#if VERSION == VERSION_PAL
static char mes_replay2_e[] = "Replay";
static char mes_replay2_g[] = "Replay";
static char mes_replay2_f[] = "Donn\351es de la course";
static char mes_replay2_s[] = "Datos de repetici\363n";
static char mes_replay2_i[] = "Dati replay";
static char mes_replay2_j[] = "\203\212\203v\203\214\203C";
#endif
#if VERSION == VERSION_PAL
static char mes_emblem2_e[] = "Emblem";
static char mes_emblem2_g[] = "Abzeichen";
static char mes_emblem2_f[] = "Donn\351es de l'embl\350me";
static char mes_emblem2_s[] = "Datos de escudos";
static char mes_emblem2_i[] = "Dati simbolo";
static char mes_emblem2_j[] = "\203G\203\223\203u\203\214\203\200";
#endif
#if VERSION == VERSION_PAL
static char mes_ghost2_e[] = "Ghost";
static char mes_ghost2_g[] = "Geist";
static char mes_ghost2_f[] = "Donn\351es du fant\364me";
static char mes_ghost2_s[] = "Datos de nave fantasma";
static char mes_ghost2_i[] = "Dati fantasma";
static char mes_ghost2_j[] = "\203S\201[\203X\203g";
#endif
#if VERSION == VERSION_JPN
static char mes_custom_e[] = "Custom";
#else
static char mes_custom_e[] = "Garage";
#endif
#if VERSION == VERSION_PAL
static char mes_custom_g[] = "Fuhrpark";
static char mes_custom_f[] = "Donn\351es du garage";
static char mes_custom_s[] = "Datos del garaje";
static char mes_custom_i[] = "Dati Garage";
#else
static char mes_custom_g[] = "Custom GER";
static char mes_custom_f[] = "Custom FRA";
static char mes_custom_s[] = "Custom SPA";
static char mes_custom_i[] = "Custom ITA";
#endif
static char mes_custom_j[] = "\203K\203\214\201[\203W";
static char mes_game_e[] = "Game";
#if VERSION == VERSION_PAL
static char mes_game_g[] = "Spiel";
static char mes_game_f[] = "Donn\351es de jeu";
static char mes_game_s[] = "Datos del juego";
static char mes_game_i[] = "Dati di gioco";
#else
static char mes_game_g[] = "Game GER";
static char mes_game_f[] = "Game FRA";
static char mes_game_s[] = "Game SPA";
static char mes_game_i[] = "Game ITA";
#endif
static char mes_game_j[] = "\203Q\201[\203\200";
#if VERSION == VERSION_PAL
static char mes_garage_e[] = "Garage";
static char mes_garage_g[] = "Fuhrpark";
static char mes_garage_f[] = "du garage";
static char mes_garage_s[] = "del garaje";
static char mes_garage_i[] = "Garage";
static char mes_garage_j[] = "\203K\203\214\201[\203W";
#endif
#if VERSION == VERSION_PAL
static char mes_game2_e[] = "Game";
static char mes_game2_g[] = "Spiel";
static char mes_game2_f[] = "de jeu";
static char mes_game2_s[] = "del juego";
static char mes_game2_i[] = "di gioco";
static char mes_game2_j[] = "\203Q\201[\203\200";
#endif
#if VERSION == VERSION_JPN
static char mes_not_enough_e[] = "ENG";
#else
static char mes_not_enough_e[] =
    "There is not enough free space on the Memory Card\n"
    "in %s to save all types of new files.\n"
    "Existing F-ZERO GX files may be erased or overwritten.\n"
    "(To manage files on the Memory Card, please go to\n"
    "the Memory Card management screen.) In order to save\n"
    "a new file, the following number of free files\n"
    "and blocks must be available:";
#endif
#if VERSION == VERSION_PAL
static char mes_not_enough_g[] =
    "Es befindet sich nicht gen\374gend freier Platz auf der\n"
    "Memory Card (Speicherkarte) in %s, um alle neuen\n"
    "Dateien zu speichern. Bereits bestehende F-ZERO Dateien k\366nnten\n"
    "evtl. gel\366scht oder \374berschrieben werden. (Bitte rufe\n"
    "den Memory Card (Speicherkarten)-Bildschirm deines Nintendo\n"
    "GameCube auf, um die Inhalte der Memory Card (Speicherkarte)\n"
    "zu verwalten.) Um eine neue Datei anzulegen, wird die\n"
    "nachstehende Anzahl an freien Dateien und Bl\366cken ben\366tigt.\n"
    "Spielstand-Daten:";
static char mes_not_enough_f[] =
    "Il n'y a pas assez d'espace libre sur la Memory Card\n"
    "(carte m\351moire) dans le %s pour sauvegarder tous les\n"
    "types de fichiers. Les fichiers F-ZERO existants peuvent\n"
    "\352tre effac\351s ou remplac\351s. (Pour g\351rer le contenu\n"
    "de votre Memory Card (carte m\351moire), utilisez l'Ecran\n"
    "Memory Card (carte m\351moire).) L'espace libre n\351cessaire\n"
    "pour sauvegarder les donn\351es varie en fonction du type de\n"
    "donn\351es \340 sauvegarder:";
static char mes_not_enough_s[] =
    "No hay suficiente espacio libre en la Memory Card\n"
    "(tarjeta de memoria). Es posible que se borren o sobrescriban\n"
    "archivos existentes de F-ZERO. Para reorganizar el contenido\n"
    "de la Memory Card (tarjeta de memoria), ve a la pantalla\n"
    "Memory Card (tarjeta de memoria) de la consola Nintendo\n"
    "GameCube. Para guardar nuevos datos, se requiere el siguiente\n"
    "n\372mero de archivos y bloques libres:";
static char mes_not_enough_i[] =
    "Lo spazio libero nella Memory Card (Scheda Memoria) nello\n"
    "%s \350 insufficiente per salvare tutti i nuovi tipi di dati.\n"
    "\310 possibile cancellare i dati di F-ZERO che si trovano nella\n"
    "Memory Card (Scheda Memoria). Vai allo schermo Memory Card\n"
    "(Scheda Memoria) del Nintendo GameCube per organizzare i dati\n"
    "della Memory Card (Scheda Memoria).  Dati di gioco:";
#else
static char mes_not_enough_g[] = "GER";
static char mes_not_enough_f[] = "FRA";
static char mes_not_enough_s[] = "SPA";
static char mes_not_enough_i[] = "ITA";
#endif
static char mes_not_enough_j[] =
    "\202\242\202\255\202\302\202\251\202\314\203f\201[\203^\202\315\203Z\201[\203u\202\305\202\253\202\334\202\271\202\361\201B\n"
    "%s\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\213\363[\202\240]\202\253\227e\227\312\202\252\202\310\202\242\202\251\201A\n"
    "\203t\203@\203C\203\213\220\224[\202\267\202\244]\202\314\220\247[\202\271\202\242]\214\300[\202\260\202\361]\202\360\211z[\202\261]\202\246\202\304\202\265\202\334\202\242\202\334\202\267\201B\n"
    "\203Z\201[\203u\202\267\202\351\202\311\202\315\217\255[\202\267\202\255]\202\310\202\255\202\306\202\340\210\310[\202\242]\211\272[\202\251]\202\314\213\363[\202\240]\202\253\227e[\202\346\202\244 ]\227\312[\202\350\202\345\202\244]\202\252\225K[\202\320\202\302]\227v[\202\346\202\244]\202\305\202\267\201B\n"
    "(\203\201\203\202\203\212\201[\203J\201[\203h\202\314\223\340[\202\310\202\242]\227e[\202\346\202\244]\202\360\220\256[\202\271\202\242]\227\235[\202\350]\202\267\202\351\202\311\202\315\201A\n"
    "\226{[\202\331\202\361]\221\314[\202\275\202\242]\202\314\203\201\203\202\203\212\201[\203J\201[\203h\211\346[\202\252]\226\312[\202\337\202\361]\202\305\215s[\202\250\202\261]\202\310\202\301\202\304\202\255\202\276\202\263\202\242)\n";
#if VERSION == VERSION_USA
static char mes_need_blocks_e[] = "/bcffa0a0/1/bcffffff/ File and /bcffa0a0/        /bcffffff/ Blocks";
#elif VERSION == VERSION_PAL
static char mes_need_blocks_e[] =
    "/bcffa0a0/1/bcffffff/ File and /bcffa0a0/            /bcffffff/ Blocks";
#else
static char mes_need_blocks_e[] = "ENG";
#endif
#if VERSION == VERSION_PAL
static char mes_need_blocks_g[] = "/bcffa0a0/1/bcffffff/ Datei und /bcffa0a0/         /bcffffff/ Bl\366cke";
static char mes_need_blocks_f[] = "/bcffa0a0/1/bcffffff/ fichier et /bcffa0a0/        /bcffffff/ blocs";
static char mes_need_blocks_s[] = "/bcffa0a0/1/bcffffff/ archivo y /bcffa0a0/         /bcffffff/ bloques";
static char mes_need_blocks_i[] =
    "/bcffa0a0/1/bcffffff/ file e     /bcffa0a0/             /bcffffff/ blocchi";
#else
static char mes_need_blocks_g[] = "GER";
static char mes_need_blocks_f[] = "FRA";
static char mes_need_blocks_s[] = "SPA";
static char mes_need_blocks_i[] = "ITA";
#endif
static char mes_need_blocks_j[] = "\203t\203@\203C\203\213/bcffa0a0/1/bcffffff/\202\302 \202\306/bcffa0a0/%4d/bcffffff/\203u\203\215\203b\203N";
#if VERSION == VERSION_JPN
static char mes_need_blocks_range_e[] = "ENG";
#else
static char mes_need_blocks_range_e[] = "/bcffa0a0/1/bcffffff/ File and /bcffa0a0/\202R\201`%2d/bcffffff/ Blocks";
#endif
#if VERSION == VERSION_PAL
static char mes_need_blocks_range_g[] = "/bcffa0a0/1/bcffffff/ Datei und /bcffa0a0/\202R\201`\202P\202R/bcffffff/ Bl\366cke";
static char mes_need_blocks_range_f[] = "/bcffa0a0/1/bcffffff/ fichier et /bcffa0a0/\202R\201`\202P\202R/bcffffff/ blocs";
static char mes_need_blocks_range_s[] = "/bcffa0a0/1/bcffffff/ archivo y /bcffa0a0/\202R a \202P\202R/bcffffff/ bloques";
static char mes_need_blocks_range_i[] = "/bcffa0a0/1/bcffffff/ file e da /bcffa0a0/\202R a \202P\202R/bcffffff/ blocchi";
#else
static char mes_need_blocks_range_g[] = "GER";
static char mes_need_blocks_range_f[] = "FRA";
static char mes_need_blocks_range_s[] = "SPA";
static char mes_need_blocks_range_i[] = "ITA";
#endif
static char mes_need_blocks_range_j[] = "\203t\203@\203C\203\213/bcffa0a0/1/bcffffff/\202\302 \202\306/bcffa0a0/\202R\201`%2d/bcffffff/\203u\203\215\203b\203N";
#if VERSION == VERSION_JPN
static char mes_no_card_e[] = "NO MEMORY CARD";
#else
static char mes_no_card_e[] =
    "No Memory Card in SLOT.\n"
    "Please insert a Memory Card.";
#endif
#if VERSION == VERSION_PAL
static char mes_no_card_g[] =
    "Es befindet sich keine Memory Card\n"
    " (Speicherkarte) in SLOT.\n"
    " Bitte stecke eine Memory\n"
    " Card (Speicherkarte) ein.";
static char mes_no_card_f[] =
    "Aucune Memory Card (carte m\351moire)\n"
    " n'est d\351tect\351e. Veuillez ins\351rer\n"
    " une Memory Card (carte m\351moire).";
static char mes_no_card_s[] =
    "No se ha detectado ninguna Memory Card\n"
    " (tarjeta de memoria) en la SLOT.\n"
    " Inserta una Memory Card.";
static char mes_no_card_i[] =
    "Nello SLOT non \350 inserita alcuna\n"
    " Memory Card (Scheda Memoria). Inserisci\n"
    " una Memory Card (Scheda Memoria).";
#else
static char mes_no_card_g[] = "GER";
static char mes_no_card_f[] = "FRA";
static char mes_no_card_s[] = "SPA";
static char mes_no_card_i[] = "ITA";
#endif
static char mes_no_card_j[] =
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\252\214\251[\202\335]\202\302\202\251\202\350\202\334\202\271\202\361\201B\n"
    "\220\332[\202\271\202\302]\221\261[\202\274\202\255]\202\360\212m[\202\251\202\255]\224F[\202\311\202\361]\202\265\202\304\202\255\202\276\202\263\202\242\201B";
static char mes_save_e[] = "SAVE";
#if VERSION == VERSION_PAL
static char mes_save_g[] = "SPEICHERN";
static char mes_save_f[] = "SAUVEGARDER";
static char mes_save_s[] = "GUARDAR";
static char mes_save_i[] = "SALVA";
#else
static char mes_save_g[] = "GER";
static char mes_save_f[] = "FRA";
static char mes_save_s[] = "SPA";
static char mes_save_i[] = "ITA";
#endif
static char mes_save_j[] = "\203Z\201[\203u";
static char mes_load_e[] = "LOAD";
#if VERSION == VERSION_PAL
static char mes_load_g[] = "LADEN";
static char mes_load_f[] = "CHARGER";
static char mes_load_s[] = "CARGAR";
static char mes_load_i[] = "CARICA";
#else
static char mes_load_g[] = "GER";
static char mes_load_f[] = "FRA";
static char mes_load_s[] = "SPA";
static char mes_load_i[] = "ITA";
#endif
static char mes_load_j[] = "\203\215\201[\203h";
static char mes_copy_e[] = "COPY";
#if VERSION == VERSION_PAL
static char mes_copy_g[] = "KOPIEREN";
static char mes_copy_f[] = "COPIER";
static char mes_copy_s[] = "COPIAR";
static char mes_copy_i[] = "COPIA";
#else
static char mes_copy_g[] = "GER";
static char mes_copy_f[] = "FRA";
static char mes_copy_s[] = "SPA";
static char mes_copy_i[] = "ITA";
#endif
static char mes_copy_j[] = "\203R\203s\201[";
#if VERSION == VERSION_JPN
static char mes_erase_e[] = "DEL";
#else
static char mes_erase_e[] = "ERASE";
#endif
#if VERSION == VERSION_PAL
static char mes_erase_g[] = "L\326SCHEN";
static char mes_erase_f[] = "EFFACER";
static char mes_erase_s[] = "BORRAR";
static char mes_erase_i[] = "CANCELLA";
#else
static char mes_erase_g[] = "GER";
static char mes_erase_f[] = "FRA";
static char mes_erase_s[] = "SPA";
static char mes_erase_i[] = "ITA";
#endif
static char mes_erase_j[] = "\202\257 \202\267";
#if VERSION == VERSION_JPN
static char mes_cannot_use_e[] = "This memory card can't use";
#else
static char mes_cannot_use_e[] =
    "This Memory Card cannot be used.\n"
    "Please remove it. ";
#endif
#if VERSION == VERSION_PAL
static char mes_cannot_use_g[] =
    "Diese Memory Card (Speicherkarte)\n"
    " kann nicht verwendet werden.\n"
    " Bitte entferne sie aus SLOT.";
static char mes_cannot_use_f[] =
    "La Memory Card (carte m\351moire)\n"
    " dans le SLOT ne peut \352tre\n"
    " utilis\351e.  Veuillez la retirer du SLOT. ";
static char mes_cannot_use_s[] =
    "No se puede utilizar esta Memory Card\n"
    " (tarjeta de memoria).\n"
    " Extr\341ela de la SLOT.";
static char mes_cannot_use_i[] =
    "L'oggetto presente non \350 idoneo.\n"
    " Inserisci una Memory Card\n"
    " (Scheda Memoria) idonea.";
#else
static char mes_cannot_use_g[] = "GER";
static char mes_cannot_use_f[] = "FRA";
static char mes_cannot_use_s[] = "SPA";
static char mes_cannot_use_i[] = "ITA";
#endif
static char mes_cannot_use_j[] =
    "\202\261\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\315\216g[\202\265]\227p[\202\346\202\244]\202\305\202\253\202\334\202\271\202\361\201B\n"
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\360\224\262[\202\312]\202\242\202\304\202\255\202\276\202\263\202\242\201B";
#if VERSION == VERSION_JPN
static char mes_accessing_e[] = "This memory card can't use";
#else
static char mes_accessing_e[] =
    "Accessing the Memory Card in Slot A. Do not touch the Memory Card or POWER Button.";
#endif
#if VERSION == VERSION_PAL
static char mes_accessing_g[] =
    "Zugriff auf die Memory Card (Speicherkarte) in Steckplatz A. Bitte entferne nicht die Memory Card (Speicherkarte) und bet\344tige nicht den POWER-Schalter.";
static char mes_accessing_f[] =
    "Acc\350s \340 la Memory Card (carte m\351moire) dans le Slot A en cours... Veuillez ne pas toucher \340 la Memory Card (carte m\351moire) ni au bouton POWER.";
static char mes_accessing_s[] =
    "Se van a guardar los datos. No toques ni la Memory Card (tarjeta de memoria) ni el Bot\363n POWER.";
static char mes_accessing_i[] =
    "Accesso alla Memory Card (Scheda Memoria) nello Slot A in corso. Non toccare la Memory Card (Scheda Memoria) o il pulsante POWER.";
#else
static char mes_accessing_g[] = "GER";
static char mes_accessing_f[] = "FRA";
static char mes_accessing_s[] = "SPA";
static char mes_accessing_i[] = "ITA";
#endif
static char mes_accessing_j[] =
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\311\203A\203N\203Z\203X\222\206\202\305\202\267\201B\203\201\203\202\203\212\201[\203J\201[\203h\202\342\223d\214\271\202\311\220G\202\347\202\310\202\242\202\305\202\255\202\276\202\263\202\242\201B";
static char mes_saving_e[] = "Saving";
#if VERSION == VERSION_PAL
static char mes_saving_g[] = "SPEICHERN";
static char mes_saving_f[] = "Sauvegarde en cours";
static char mes_saving_s[] = "Guardando";
static char mes_saving_i[] = "Salvataggio";
#else
static char mes_saving_g[] = "GER";
static char mes_saving_f[] = "FRA";
static char mes_saving_s[] = "SPA";
static char mes_saving_i[] = "ITA";
#endif
static char mes_saving_j[] = "\203Z\201[\203u\222\206";
#if VERSION == VERSION_JPN
static char mes_list_no_exist2_e[] =
    "There is no FILE Data\n"
    "in Memory Card in SLOT. ";
#else
static char mes_list_no_exist2_e[] =
    "Some F-ZERO GX files on\n"
    "the Memory Card in SLOT are corrupted.\n";
#endif
#if VERSION == VERSION_PAL
static char mes_list_no_exist2_g[] =
    "Einige F-ZERO GX Daten auf\n"
    " der Memory Card (Speicherkarte)\n"
    " in SLOT sind fehlerhaft.";
static char mes_list_no_exist2_f[] =
    "Certains fichiers F-ZERO GX\n"
    " sur la Memory Card (carte m\351moire)\n"
    " dans le SLOT sont corrompus.";
static char mes_list_no_exist2_s[] =
    "Algunos archivos de F-ZERO GX\n"
    " contenidos en la Memory Card (tarjeta de\n"
    " memoria) de la SLOT est\341n da\361ados.";
static char mes_list_no_exist2_i[] =
    "Alcuni dati di F-ZERO GX nella\n"
    " Memory Card (Scheda Memoria)\n"
    " nello SLOT sono danneggiati.";
#else
static char mes_list_no_exist2_g[] = "LIST_NO_EXIST GER";
static char mes_list_no_exist2_f[] = "LIST_NO_EXIST FRA";
static char mes_list_no_exist2_s[] = "LIST_NO_EXIST SPA";
static char mes_list_no_exist2_i[] = "LIST_NO_EXIST ITA";
#endif
static char mes_list_no_exist2_j[] =
    "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\202\315\n"
    "\203f\201[\203^\202\2521\202\302\202\340\202\240\202\350\202\334\202\271\202\361\202\305\202\265\202\275\201B\n"
    "(\202\261\202\355\202\352\202\275\203f\201[\203^\202\252\221\266[\202\273\202\361]\215\335[\202\264\202\242]\202\265\202\304\202\242\202\334\202\267\201B\n"
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\314\223\340[\202\310\202\242]\227e[\202\346\202\244]\202\360\220\256[\202\271\202\242]\227\235[\202\350]\202\267\202\351\202\311\202\315\201A\n"
    "\226{[\202\331\202\361]\221\314[\202\275\202\242]\202\314\203\201\203\202\203\212\201[\203J\201[\203h\211\346\226\312\202\305\202\250\202\261\202\310\202\301\202\304\202\255\202\276\202\263\202\242)";
#if VERSION == VERSION_JPN
static char mes_list_end2_e[] =
    "Finished reading\n"
    "the list of the FILE Data\n"
    "on Memory Card in SLOT. ";
#else
static char mes_list_end2_e[] =
    "The data list on the Memory Card in SLOT\n"
    "has been read. (Some F-ZERO GX files on\n"
    "the Memory Card in SLOT are corrupted.)";
#endif
#if VERSION == VERSION_PAL
static char mes_list_end2_g[] =
    "Die Liste der Daten von der Memory Card\n"
    "(Speicherkarte) in SLOT wurde gelesen.\n"
    "(Einige F-ZERO GX Dateien auf der Memory Card\n"
    "(Speicherkarte) in SLOT sind fehlerhaft.";
static char mes_list_end2_f[] =
    "La liste des donn\351es contenues sur la Memory\n"
    "Card (carte m\351moire) dans le SLOT a \351t\351 lue.\n"
    "Certains fichiers F-ZERO GX sur la Memory Card\n"
    "(carte m\351moire) dans le SLOT sont corrompus.";
static char mes_list_end2_s[] =
    "Se han le\355do los datos de la Memory Card\n"
    "(tarjeta de memoria) de la SLOT. La Memory Card\n"
    "de la SLOT contiene archivos da\361ados de\n"
    "F-ZERO GX. ";
static char mes_list_end2_i[] =
    "La lista dei dati della Memory Card (Scheda\n"
    "Memoria) nello SLOT \350 stata caricata. Alcuni\n"
    "dati nella Memory Card (Scheda Memoria) nello\n"
    "SLOT sono danneggiati.";
#else
static char mes_list_end2_g[] = "LIST_END GER";
static char mes_list_end2_f[] = "LIST_END FRA";
static char mes_list_end2_s[] = "LIST_END SPA";
static char mes_list_end2_i[] = "LIST_END ITA";
#endif
static char mes_list_end2_j[] =
    "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\314\n"
    "\203f\201[\203^\203\212\203X\203g\202\360\223\307[\202\346]\202\335\202\261\202\335\202\334\202\265\202\275\201B\n"
    "(\202\261\202\355\202\352\202\275\203f\201[\203^\202\252\221\266[\202\273\202\361]\215\335[\202\264\202\242]\202\265\202\304\202\242\202\334\202\267\201B\n"
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\314\223\340[\202\310\202\242]\227e[\202\346\202\244]\202\360\220\256[\202\271\202\242]\227\235[\202\350]\202\267\202\351\202\311\202\315\201A\n"
    "\226{[\202\331\202\361]\221\314[\202\275\202\242]\202\314\203\201\203\202\203\212\201[\203J\201[\203h\211\346\226\312\202\305\202\250\202\261\202\310\202\301\202\304\202\255\202\276\202\263\202\242)";
#if VERSION != VERSION_JPN
static char mes_list_no_exist3_e[] =
    "Some F-ZERO GX files on\n"
    "the Memory Card in SLOT are corrupted.\n"
    "Please go to Options to manage the Memory Card.";
#if VERSION == VERSION_PAL
static char mes_list_no_exist3_g[] =
    "Einige F-ZERO GX Dateien auf der Memory\n"
    "Card (Speicherkarte) in SLOT sind fehlerhaft.\n"
    "Du kannst unter dem Men\374punkt Optionen die\n"
    "Daten der Memory Card (Speicherkarte) verwalten.";
static char mes_list_no_exist3_f[] =
    "Certains fichiers F-ZERO GX sur la Memory Card\n"
    "(carte m\351moire) dans le SLOT sont corrompus.\n"
    "Pour g\351rer le contenu de votre Memory Card\n"
    "(carte m\351moire), utilisez l'Ecran Memory Card\n"
    "(carte m\351moire) depuis le menu d'options. ";
static char mes_list_no_exist3_s[] =
    "La Memory Card (tarjeta de memoria) de la SLOT\n"
    "contiene archivos da\361ados de F-ZERO GX. Ve a\n"
    "Options para reorganizar la Memory\n"
    "Card (tarjeta de memoria). ";
static char mes_list_no_exist3_i[] =
    "Alcuni dati nella Memory Card (Scheda Memoria)\n"
    "nello SLOT sono danneggiati. Per organizzare\n"
    "la Memory Card (Scheda Memoria) vai allo\n"
    "schermo Memory Card (Scheda Memoria)\n"
    "dal menu Opzioni.";
#else
static char mes_list_no_exist3_g[] = "LIST_NO_EXIST GER";
static char mes_list_no_exist3_f[] = "LIST_NO_EXIST FRA";
static char mes_list_no_exist3_s[] = "LIST_NO_EXIST SPA";
static char mes_list_no_exist3_i[] = "LIST_NO_EXIST ITA";
#endif
static char mes_list_no_exist3_j[] = "";
#endif
#if VERSION != VERSION_JPN
static char mes_list_end3_e[] =
    "The data list on the Memory Card in SLOT\n"
    "has been read. (Some F-ZERO GX files on\n"
    "the Memory Card in SLOT are corrupted.\n"
    "Please go to Options manage the Memory Card.)";
#if VERSION == VERSION_PAL
static char mes_list_end3_g[] =
    "Die Liste der Daten von der Memory Card\n"
    "(Speicherkarte) in SLOT wurde gelesen.\n"
    "(Einige F-ZERO GX Dateien auf der Memory Card\n"
    "(Speicherkarte) in SLOT sind fehlerhaft. Du\n"
    "kannst unter dem Men\374punkt Optionen die\n"
    "Daten der Memory Card (Speicherkarte) verwalten)";
static char mes_list_end3_f[] =
    "La liste des donn\351es contenues sur la\n"
    "Memory Card (carte m\351moire) dans le SLOT\n"
    "a \351t\351 lue. Certains fichiers F-ZERO GX\n"
    "sur la Memory Card (carte m\351moire) dans le\n"
    "SLOT sont corrompus. Pour g\351rer le contenu de\n"
    "votre Memory Card (carte m\351moire), utilisez\n"
    "l'Ecran Memory Card (carte m\351moire) depuis\n"
    "le menu d'options.";
static char mes_list_end3_s[] =
    "Se han le\355do los datos de la Memory Card\n"
    "(tarjeta de memoria) de la SLOT. (La Memory Card de\n"
    "la SLOT contiene archivos da\361ados de F-ZERO GX.\n"
    "Ve a Options para reorganizar la Memory Card\n"
    "(tarjeta de memoria).";
static char mes_list_end3_i[] =
    "Alcuni dati nella Memory Card (Scheda Memoria)\n"
    "nello SLOT sono danneggiati. Per organizzare la\n"
    "Memory Card (Scheda Memoria) vai allo schermo\n"
    "Memory Card (Scheda Memoria) dal menu Opzioni.";
#else
static char mes_list_end3_g[] = "LIST_END GER";
static char mes_list_end3_f[] = "LIST_END FRA";
static char mes_list_end3_s[] = "LIST_END SPA";
static char mes_list_end3_i[] = "LIST_END ITA";
#endif
static char mes_list_end3_j[] = "";
#endif
#if VERSION == VERSION_JPN
static char mes_list_end4_e[] = "ENG";
#else
static char mes_list_end4_e[] =
    "No Memory Card found in Slot A. Please re-insert the\n"
    "original Memory Card from which the Game data was loaded.\n"
    "\203\237 Button \201c Retry\n"
    "\203\240 Button \201c Continue without saving";
#endif
#if VERSION == VERSION_PAL
static char mes_list_end4_g[] =
    "Es befindet sich keine Memory Card (Speicherkarte)\n"
    "in Slot A. Bitte stecke die urspr\374ngliche\n"
    "Memory Card (Speicherkarte), von der die\n"
    "Spielstand-Daten geladen wurden, wieder ein.\n"
    "\203\237-Knopf: Wiederholen\n"
    "\203\240-Knopf: Ohne Speichern fortfahren";
static char mes_list_end4_f[] =
    "Aucune Memory Card (carte m\351moire) n'est\n"
    "d\351tect\351e dans le Slot A. Veuillez ins\351rer\n"
    "la Memory Card (carte m\351moire) contenant la\n"
    "sauvegarde utilis\351e pour la partie en cours.\n"
    "\203\237 - R\351essayer\n"
    "\203\240 - Continuer sans sauvegarder";
static char mes_list_end4_s[] =
    "No se ha detectado ninguna Memory Card\n"
    "(tarjeta de memoria) en la Ranura A. Inserta la\n"
    "Memory Card que contiene los datos del juego.\n"
    "\203\237: volver a intentar\n"
    "\203\240: continuar sin guardar";
static char mes_list_end4_i[] =
    "Nello Slot A non \350 inserita alcuna Memory\n"
    "Card (Scheda Memoria). Inserisci la Memory Card\n"
    "(Scheda memoria) originale dalla quale sono\n"
    "stati caricati i dati di gioco.\n"
    "\203\237: Riprova\n"
    "\203\240: Continua senza salvare ";
#else
static char mes_list_end4_g[] = "LIST_END GER";
static char mes_list_end4_f[] = "LIST_END FRA";
static char mes_list_end4_s[] = "LIST_END SPA";
static char mes_list_end4_i[] = "LIST_END ITA";
#endif
static char mes_list_end4_j[] =
    "\203X\203\215\203b\203g\202`\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\252\224\262[\202\312]\202\251\202\352\202\304\202\242\202\334\202\267\201B\n"
    "\203Q\201[\203\200\203f\201[\203^\202\360\203\215\201[\203h\202\265\202\275\203\201\203\202\203\212\201[\203J\201[\203h\202\360\n"
    "\203X\203\215\203b\203g\202`\202\311\202\263\202\265\202\304\203\237\203{\203^\203\223\202\360\211\237[\202\250]\202\265\202\304\202\255\202\276\202\263\202\242\201B\n"
    "\203L\203\203\203\223\203Z\203\213\202\267\202\351\202\311\202\315\203\240\202\360\211\237[\202\250]\202\265\202\304\202\255\202\276\202\263\202\242\201B";
#if VERSION == VERSION_JPN
static char mes_list_end5_e[] = "ENG";
#else
static char mes_list_end5_e[] =
    "Are you sure you\n"
    "want to delete this?";
#endif
#if VERSION == VERSION_PAL
static char mes_list_end5_g[] =
    "M\366chtest du das\n"
    " wirklich l\366schen?";
static char mes_list_end5_f[] = "Confirmer l'effacement?";
static char mes_list_end5_s[] =
    "\277Seguro que quieres\n"
    " borrar estos datos?";
static char mes_list_end5_i[] =
    "Questi dati di gioco\n"
    " verranno cancellati.\n"
    "Vuoi proseguire?";
#else
static char mes_list_end5_g[] = "LIST_END GER";
static char mes_list_end5_f[] = "LIST_END FRA";
static char mes_list_end5_s[] = "LIST_END SPA";
static char mes_list_end5_i[] = "LIST_END ITA";
#endif
static char mes_list_end5_j[] =
    "\226{[\202\331\202\361]\223\226[\202\306\202\244]\202\311\217\301[\202\257]\202\265\202\304\202\340\n"
    "\202\346\202\353\202\265\202\242\202\305\202\267\202\251?";
#if VERSION == VERSION_JPN
static char mes_list_end6_e[] = "ENG";
#else
static char mes_list_end6_e[] =
    "The device in SLOT is not a Memory Card.\n"
    "Please insert a Memory Card.";
#endif
#if VERSION == VERSION_PAL
static char mes_list_end6_g[] =
    "Das Objekt in SLOT wird nicht als\n"
    " Memory Card (Speicherkarte) anerkannt.\n"
    " Bitte stecke eine Memory Card\n"
    " (Speicherkarte) ein.";
static char mes_list_end6_f[] =
    "L'objet ins\351r\351 dans\n"
    " le SLOT n'est pas valide.\n"
    "  Remplacez-le par une Memory\n"
    " Card (carte m\351moire).";
static char mes_list_end6_s[] =
    "El objeto insertado en la\n"
    " SLOT no es v\341lido.\n"
    " Inserta una Memory\n"
    " Card (tarjeta de memoria). ";
static char mes_list_end6_i[] =
    "L'oggetto presente nello SLOT\n"
    " non \350 idoneo.\n"
    " Inserisci una Memory\n"
    " Card (Scheda Memoria) idonea.";
#else
static char mes_list_end6_g[] = "LIST_END GER";
static char mes_list_end6_f[] = "LIST_END FRA";
static char mes_list_end6_s[] = "LIST_END SPA";
static char mes_list_end6_i[] = "LIST_END ITA";
#endif
static char mes_list_end6_j[] =
    "\203\201\203\202\203\212\201[\203J\201[\203h\210\310\212O\202\314\202\340\202\314\202\252\214\251[\202\335]\202\302\202\251\202\350\202\334\202\265\202\275\201B\n"
    "\202\261\202\314\202\334\202\334\202\305\202\315\215\354[\202\263\202\254]\213\306[\202\345\202\244]\202\252\225\333[\202\331]\221\266[\202\274\202\361]\202\305\202\253\202\334\202\271\202\361\201B";
#if VERSION == VERSION_JPN
static char mes_list_end7_e[] = "ENG";
#else
static char mes_list_end7_e[] =
    "Created Emblems cannot be\n"
    "saved to this Memory Card.";
#endif
#if VERSION == VERSION_PAL
static char mes_list_end7_g[] =
    "Die erstellten Abzeichen k\366nnen\n"
    " nicht auf diese Memory Card\n"
    " (Speicherkarte) gespeichert werden.";
static char mes_list_end7_f[] =
    "Les embl\350mes cr\351\351s ne\n"
    " peuvent pas \352tre sauvegard\351s\n"
    "  sur la Memory Card (carte m\351moire).";
static char mes_list_end7_s[] =
    "No se pueden guardar los\n"
    " escudos que has creado en esta\n"
    " Memory Card (tarjeta de memoria).";
static char mes_list_end7_i[] =
    "I simboli creati non possono\n"
    " essere salvati nella Memory\n"
    " Card (Scheda Memoria).";
#else
static char mes_list_end7_g[] = "LIST_END GER";
static char mes_list_end7_f[] = "LIST_END FRA";
static char mes_list_end7_s[] = "LIST_END SPA";
static char mes_list_end7_i[] = "LIST_END ITA";
#endif
static char mes_list_end7_j[] = "\202\261\202\314\202\334\202\334\202\305\202\315\203G\203\223\203u\203\214\203\200\202\314\215\354[\202\263\202\254]\213\306[\202\345\202\244]\202\252\225\333[\202\331]\221\266[\202\274\202\361]\202\305\202\253\202\334\202\271\202\361\201B";
static char mes_overwrite_query2_e[] =
    "The FILE Data exists in SLOT. \n"
    "Overwrite?";
#if VERSION == VERSION_PAL
static char mes_overwrite_query2_g[] =
    "In SLOT gibt es bereits FILE-Daten.\n"
    " Sollen diese \374berschrieben\n"
    " werden?";
static char mes_overwrite_query2_f[] =
    "La Memory Card (carte m\351moire)\n"
    " dans le SLOT contient d\351j\340 des\n"
    " donn\351es FILE. Remplacer\n"
    " la sauvegarde?";
static char mes_overwrite_query2_s[] =
    "Ya existen datos FILE en la SLOT.\n"
    " \277Deseas sobrescribirlos?";
static char mes_overwrite_query2_i[] =
    "Nella Memory Card (Scheda Memoria)\n"
    " nello SLOT vi sono gi\340\n"
    " dati FILE. Vuoi sovrascriverli?";
#else
static char mes_overwrite_query2_g[] = "OVERWRITE_QUERY GER";
static char mes_overwrite_query2_f[] = "OVERWRITE_QUERY FRA";
static char mes_overwrite_query2_s[] = "OVERWRITE_QUERY SPA";
static char mes_overwrite_query2_i[] = "OVERWRITE_QUERY ITA";
#endif
static char mes_overwrite_query2_j[] = "    \217\343[\202\244\202\355]\217\221[\202\252]\202\253\202\265\202\304\202\340\202\346\202\353\202\265\202\242\202\305\202\267\202\251\201H    ";
#if VERSION != VERSION_JPN
static char mes_new_create_e[] = "Create a New File";
#if VERSION == VERSION_PAL
static char mes_new_create_g[] = "Neue Spielstand-Daten erstellen.";
static char mes_new_create_f[] = "Cr\351er un nouveau fichier";
static char mes_new_create_s[] = "Crear un nuevo archivo";
static char mes_new_create_i[] = "Crea nuovi dati di gioco.";
#else
static char mes_new_create_g[] = "NEW_CREATE GER";
static char mes_new_create_f[] = "NEW_CREATE FRA";
static char mes_new_create_s[] = "NEW_CREATE SPA";
static char mes_new_create_i[] = "NEW_CREATE ITA";
#endif
static char mes_new_create_j[] = "\220V\213K\215\354\220\254";
#endif
#if VERSION != VERSION_JPN
static char mes_new_create_do_e[] = "Create a new file.";
#if VERSION == VERSION_PAL
static char mes_new_create_do_g[] = "Neue Spielstand-Daten erstellen.";
static char mes_new_create_do_f[] = "Cr\351er un nouveau fichier";
static char mes_new_create_do_s[] = "Crea un nuevo archivo.";
static char mes_new_create_do_i[] = "Crea nuovi dati di gioco.";
#else
static char mes_new_create_do_g[] = "NEW_CREATE_DO GER";
static char mes_new_create_do_f[] = "NEW_CREATE_DO FRA";
static char mes_new_create_do_s[] = "NEW_CREATE_DO SPA";
static char mes_new_create_do_i[] = "NEW_CREATE_DO ITA";
#endif
static char mes_new_create_do_j[] = "\220V\213K\202\311\203t\203@\203C\203\213\202\360\215\354\220\254\202\265\202\334\202\267\201B";
#endif
#if VERSION != VERSION_JPN
static char mes_new_create_dont_e[] = "Cannot create a new file.";
#if VERSION == VERSION_PAL
static char mes_new_create_dont_g[] = "Es konnten keine neuen Spielstand-Daten erstellt werden.";
static char mes_new_create_dont_f[] = "La cr\351ation du fichier a \351chou\351.";
static char mes_new_create_dont_s[] = "No se puede crear un nuevo archivo.";
static char mes_new_create_dont_i[] = "Non \350 possibile creare nuovi dati di gioco.";
#else
static char mes_new_create_dont_g[] = "NEW_CREATE_DONT GER";
static char mes_new_create_dont_f[] = "NEW_CREATE_DONT FRA";
static char mes_new_create_dont_s[] = "NEW_CREATE_DONT SPA";
static char mes_new_create_dont_i[] = "NEW_CREATE_DONT ITA";
#endif
static char mes_new_create_dont_j[] = "\220V\213K\202\311\203t\203@\203C\203\213\202\360\215\354\220\254\202\305\202\253\202\334\202\271\202\361\201B";
#endif
#if VERSION != VERSION_JPN
static char mes_free_space_e[] = "%d block(s) of space available.";
#if VERSION == VERSION_PAL
static char mes_free_space_g[] = "Freie Bl\366cke zur Verf\374gung: %d.";
static char mes_free_space_f[] = "%d bloc(s) libre(s) disponible(s).";
static char mes_free_space_s[] = "Bloques libres: %d";
static char mes_free_space_i[] = "Blocchi disponibili: %d.";
#else
static char mes_free_space_g[] = "FREE_SPACE GER";
static char mes_free_space_f[] = "FREE_SPACE FRA";
static char mes_free_space_s[] = "FREE_SPACE SPA";
static char mes_free_space_i[] = "FREE_SPACE ITA";
#endif
static char mes_free_space_j[] = "\213\363\202\253\227e\227\312 %d\203u\203\215\203b\203N";
#endif
#if VERSION != VERSION_JPN
static char mes_free_need_space_e[] = "%d block(s) needed. (%d free block(s) available)";
#if VERSION == VERSION_PAL
static char mes_free_need_space_g[] = "Ben\366tigte Bl\366cke: %d (freie Bl\366cke zur Verf\374gung: %d)";
static char mes_free_need_space_f[] = "%d blocs n\351cessaires. %d bloc(s) libre(s) disponible(s).";
static char mes_free_need_space_s[] = "Bloques requeridos: %d (Bloques disponibles: %d)";
static char mes_free_need_space_i[] = "Blocchi necessari: %d. Blocchi disponibili: %d.";
#else
static char mes_free_need_space_g[] = "FREE_NEED_SPACE GER";
static char mes_free_need_space_f[] = "FREE_NEED_SPACE FRA";
static char mes_free_need_space_s[] = "FREE_NEED_SPACE SPA";
static char mes_free_need_space_i[] = "FREE_NEED_SPACE ITA";
#endif
static char mes_free_need_space_j[] = "%d\203u\203\215\203b\203N\225K\227v(\213\363\202\253\227e\227\312 %d\203u\203\215\203b\203N)";
#endif
#if VERSION != VERSION_JPN
static char mes_broken_file_e[] = "Corrupt File";
#if VERSION == VERSION_PAL
static char mes_broken_file_g[] = "Fehlerhafte Datei";
static char mes_broken_file_f[] = "Fichier corrompu";
static char mes_broken_file_s[] = "Archivo da\361ado";
static char mes_broken_file_i[] = "Dati danneggiati";
#else
static char mes_broken_file_g[] = "BROKEN_FILE GER";
static char mes_broken_file_f[] = "BROKEN_FILE FRA";
static char mes_broken_file_s[] = "BROKEN_FILE SPA";
static char mes_broken_file_i[] = "BROKEN_FILE ITA";
#endif
static char mes_broken_file_j[] = "\211\363\202\352\202\275\203t\203@\203C\203\213";
#endif
#if VERSION != VERSION_JPN
static char mes_broken_file_del_e[] = "This file is corrupted and must be deleted.";
#if VERSION == VERSION_PAL
static char mes_broken_file_del_g[] = "Die Datei ist fehlerhaft und muss gel\366scht werden.";
static char mes_broken_file_del_f[] = "Ce fichier est corrompu et doit \352tre effac\351.";
static char mes_broken_file_del_s[] =
    "Este archivo contiene datos\n"
    "da\361ados y hay que eliminarlo.";
static char mes_broken_file_del_i[] =
    "Questi dati sono danneggiati\n"
    "e devono essere cancellati.";
#else
static char mes_broken_file_del_g[] = "BROKEN_FILE_DEL GER";
static char mes_broken_file_del_f[] = "BROKEN_FILE_DEL FRA";
static char mes_broken_file_del_s[] = "BROKEN_FILE_DEL SPA";
static char mes_broken_file_del_i[] = "BROKEN_FILE_DEL ITA";
#endif
static char mes_broken_file_del_j[] = "\202\261\202\314\203t\203@\203C\203\213\202\315\211\363\202\352\202\304\202\242\202\351\202\314\202\305\217\301\202\267\225K\227v\202\252\202\240\202\350\202\334\202\267\201B";
#endif
#if VERSION == VERSION_PAL
static char mes_access_complete_e[] = "ACCESS COMPLETE";
static char mes_access_complete_g[] = "ZUGRIFF ABGESCHLOSSEN!";
static char mes_access_complete_f[] = "ACCES TERMINE";
static char mes_access_complete_s[] = "ACCESO COMPLETO";
static char mes_access_complete_i[] = "ACCESSO COMPLETO";
static char mes_access_complete_j[] = "";
#endif
#if VERSION == VERSION_PAL
static char mes_warning_e[] = "WARNING";
static char mes_warning_g[] = "ACHTUNG!";
static char mes_warning_f[] = "ATTENTION";
static char mes_warning_s[] = "AVISO";
static char mes_warning_i[] = "ATTENZIONE";
static char mes_warning_j[] = "";
#endif

#define MES_ROW(name) { name##_e, name##_g, name##_f, name##_s, name##_i, name##_j }

char *title_memcard_text[][6] = {
    MES_ROW(mes_nocard),
    MES_ROW(mes_wrongdevice),
    MES_ROW(mes_fatal),
    MES_ROW(mes_version),
    MES_ROW(mes_caption_load_retry),
    MES_ROW(mes_caption_save_retry),
    MES_ROW(mes_caption_list_retry),
    MES_ROW(mes_caption_delete_retry),
    MES_ROW(mes_caption_delete_retry2),
    MES_ROW(mes_caption_load_retry_choice),
    MES_ROW(mes_caption_save_retry_choice),
    MES_ROW(mes_caption_list_retry_choice),
    MES_ROW(mes_caption_delete_retry_choice),
    MES_ROW(mes_caption_delete_retry_choice2),
    MES_ROW(mes_caption_a),
    MES_ROW(mes_caption_a2),
    MES_ROW(mes_caption_load_choice),
    MES_ROW(mes_caption_save_choice),
    MES_ROW(mes_caption_list_choice),
    MES_ROW(mes_caption_delete_choice),
    MES_ROW(mes_caption_delete_choice2),
    MES_ROW(mes_caption_load_retry_format),
    MES_ROW(mes_caption_save_retry_format),
    MES_ROW(mes_caption_list_retry_format),
    MES_ROW(mes_caption_delete_retry_format),
    MES_ROW(mes_caption_delete_retry_format2),
    MES_ROW(mes_caption_save_retry2),
    MES_ROW(mes_caption_save_retry3),
    MES_ROW(mes_choice_slot),
    MES_ROW(mes_caption_choice),
    MES_ROW(mes_nosave_exit),
    MES_ROW(mes_wrong_sector),
    MES_ROW(mes_wrong_card),
#if VERSION != VERSION_JPN
    MES_ROW(mes_encoding),
#endif
    MES_ROW(mes_encoding2),
    MES_ROW(mes_format_query),
    MES_ROW(mes_format_query2),
    MES_ROW(mes_slot_a),
    MES_ROW(mes_slot_b),
    MES_ROW(mes_hai),
    MES_ROW(mes_iie),
    MES_ROW(mes_format_cancel),
    MES_ROW(mes_noent),
    MES_ROW(mes_noent2),
    MES_ROW(mes_insspace),
    MES_ROW(mes_insspace_replay),
    MES_ROW(mes_overwrite_query),
    MES_ROW(mes_overwrite_cancel),
    MES_ROW(mes_save_end),
    MES_ROW(mes_remain_blocks),
    MES_ROW(mes_blocks),
    MES_ROW(mes_noload_exit),
    MES_ROW(mes_format_end),
    MES_ROW(mes_load_end),
    MES_ROW(mes_data_broken),
    MES_ROW(mes_detach),
    MES_ROW(mes_nofile),
#if VERSION != VERSION_JPN
    MES_ROW(mes_nofile2),
    MES_ROW(mes_nofile3),
    MES_ROW(mes_nofile4),
#endif
    MES_ROW(mes_nolist_exit),
    MES_ROW(mes_list_no_exist),
    MES_ROW(mes_list_end),
    MES_ROW(mes_check_end),
    MES_ROW(mes_nodel_exit),
    MES_ROW(mes_delete_end),
    MES_ROW(mes_format_now),
    MES_ROW(mes_save_now),
    MES_ROW(mes_list_now),
    MES_ROW(mes_list_now2),
    MES_ROW(mes_access),
    MES_ROW(mes_access2),
    MES_ROW(mes_save_query),
    MES_ROW(mes_cannot_save),
    MES_ROW(mes_cannot_save_nocard),
    MES_ROW(mes_cannot_save_nocard2),
    MES_ROW(mes_other_data),
    MES_ROW(mes_other_data2),
    MES_ROW(mes_file),
    MES_ROW(mes_system),
    MES_ROW(mes_debug),
    MES_ROW(mes_replay),
    MES_ROW(mes_emblem),
    MES_ROW(mes_ghost),
#if VERSION == VERSION_PAL
    MES_ROW(mes_replay2),
    MES_ROW(mes_emblem2),
    MES_ROW(mes_ghost2),
#endif
    MES_ROW(mes_custom),
    MES_ROW(mes_game),
#if VERSION == VERSION_PAL
    MES_ROW(mes_garage),
    MES_ROW(mes_game2),
#endif
    MES_ROW(mes_not_enough),
    MES_ROW(mes_need_blocks),
    MES_ROW(mes_need_blocks_range),
    MES_ROW(mes_no_card),
    MES_ROW(mes_save),
    MES_ROW(mes_load),
    MES_ROW(mes_copy),
    MES_ROW(mes_erase),
    MES_ROW(mes_cannot_use),
    MES_ROW(mes_accessing),
    MES_ROW(mes_saving),
    MES_ROW(mes_list_no_exist2),
    MES_ROW(mes_list_end2),
#if VERSION != VERSION_JPN
    MES_ROW(mes_list_no_exist3),
    MES_ROW(mes_list_end3),
#endif
    MES_ROW(mes_list_end4),
    MES_ROW(mes_list_end5),
    MES_ROW(mes_list_end6),
    MES_ROW(mes_list_end7),
    MES_ROW(mes_overwrite_query2),
#if VERSION != VERSION_JPN
    MES_ROW(mes_new_create),
    MES_ROW(mes_new_create_do),
    MES_ROW(mes_new_create_dont),
    MES_ROW(mes_free_space),
    MES_ROW(mes_free_need_space),
    MES_ROW(mes_broken_file),
    MES_ROW(mes_broken_file_del),
#endif
#if VERSION == VERSION_PAL
    MES_ROW(mes_access_complete),
    MES_ROW(mes_warning),
#endif
};

/* memory card scene messages, same language order */
static char *title_msg_no_card[6] = {
#if VERSION == VERSION_JPN
    "",
#else
    "A Memory Card is not inserted in Slot A.\n"
    "Please properly insert a Memory Card.",
#endif
#if VERSION == VERSION_PAL
    "Es ist keine Memory Card (Speicherkarte)\n"
    "in Steckplatz A eingesteckt. Bitte stecke eine\n"
    " Memory Card (Speicherkarte) in Steckplatz A ein.",
    "Aucune Memory Card (carte m\351moire) n'est\n"
    " d\351tect\351e. Veuillez ins\351rer\n"
    " une Memory Card (carte m\351moire).",
    "No se ha detectado ninguna Memory\n"
    " Card (tarjeta de memoria).\n"
    " Inserta una Memory Card.",
    "Nello Slot A non \350 inserita alcuna\n"
    " Memory Card (Scheda Memoria). Inserisci\n"
    " una Memory Card (Scheda Memoria).",
#else
    "",
    "",
    "",
    "",
#endif
    "\203X\203\215\203b\203gA\202\311\203\201\203\202\203\212\201[\203J\201[\203h\202\252\214\251[\202\335]\202\302\202\251\202\350\202\334\202\271\202\361\201B\n"
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\314\220\332[\202\271\202\302]\221\261[\202\274\202\255]\202\360\212m[\202\251\202\255]\224F[\202\311\202\361]\202\265\202\304\202\255\202\276\202\263\202\242\201B",
};
static char *title_msg_free_blocks[6] = {
#if VERSION == VERSION_JPN
    "",
#else
    "There are %d blocks of free space\n"
    "on the Memory Card in Slot A.",
#endif
#if VERSION == VERSION_PAL
    "Anzahl der freien Bl\366cke\n"
    " auf der Memory Card\n"
    "(Speicherkarte) in Steckplatz A: %d",
    "La Memory Card (carte\n"
    " m\351moire) dans le Slot A\n"
    " contient %d blocs libres.",
    "El n\372mero de bloques libres que hay en la\n"
    "Memory Card (tarjeta de memoria) de la Ranura A es %d.",
    "La Memory Card (Scheda\n"
    " Memoria) nello Slot A dispone\n"
    " di %d blocchi liberi.",
#else
    "",
    "",
    "",
    "",
#endif
    "\203X\203\215\203b\203gA\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\315\n"
    "%d\203u\203\215\203b\203N\202\314\213\363[\202\240]\202\253\202\252\202\240\202\350\202\334\202\267",
};
static char *title_msg_not_saved[6] = {
#if VERSION == VERSION_JPN
    "",
#else
    "The game could not be saved.",
#endif
#if VERSION == VERSION_PAL
    "Der Spielstand konnte nicht gespeichert werden.",
    "Le jeu n'a pas pu \352tre sauvegard\351.",
    "No se han podido guardar los datos del juego.",
    "Non \350 stato possibile salvare il gioco.",
#else
    "",
    "",
    "",
    "",
#endif
    "\203Q\201[\203\200\203f\201[\203^\202\315\203Z\201[\203u\202\263\202\352\202\334\202\271\202\361\202\305\202\265\202\275",
};
static char *title_msg_no_space[6] = {
#if VERSION == VERSION_JPN
    "",
#else
    "There is not enough free space on the Memory Card\n"
    "in Slot A to save all types of new files .\n"
    "Existing F-ZERO GX files may be erased or overwritten.\n"
    "(To manage files on the Memory Card, please go to the\n"
    "Nintendo GameCube Memory Card management screen.)\n"
    "In order to save a new file, the following number of\n"
    "free files and blocks must be available:\n"
    "Game 1 file and 4 blocks\n"
    "Garage 1 file and 18 blocks\n"
    "Ghost 1 file and 3 blocks\n"
    "Emblem 1 file and 3 blocks\n"
    "Replay 1 file and 3\201`13 blocks\n",
#endif
#if VERSION == VERSION_PAL
    "Es befindet sich nicht gen\374gend freier Platz auf der Memory Card\n"
    "(Speicherkarte) in Steckplatz A, um alle neuen Dateien zu speichern.\n"
    "Bereits bestehende F-ZERO Dateien k\366nnten evtl. gel\366scht oder\n"
    "\374berschrieben werden. (Bitte rufe den Memory Card (Speicherkarten)\n"
    "-Bildschirm deines Nintendo GameCube auf, um die Inhalte der Memory\n"
    "Card (Speicherkarte) zu verwalten.) Um eine neue Datei anzulegen,\n"
    "wird die nachstehende Anzahl an freien Dateien und Bl\366cken ben\366tigt.\n"
    "Spielstand-Daten: 1 freie Datei und 4 Bl\366cke\n"
    "Fuhrpark-Daten: 1freie Datei und 18 Bl\366cke\n"
    "Geist-Daten: 1 freie Datei und 3 Bl\366cke\n"
    "Abzeichen-Daten: 1 freie Datei und 3 Bl\366cke\n"
    "Replay-Daten: 1 freie Datei und 3\201`13 Bl\366cke",
    "Soit il n'y a pas assez d'espace libre sur la Memory Card (carte\n"
    "m\351moire), soit le nombre de fichiers exc\350de la limite. Pour\n"
    "sauvegarder, au moins 1 fichier et 4 blocs sont n\351cessaires. Pour\n"
    "g\351rer le contenu de votre Memory Card (carte m\351moire), utilisez\n"
    " l'Ecran Memory Card (carte m\351moire).\n"
    "Donn\351es de jeu:   1 fichier et 4 blocs\n"
    "Donn\351es du garage:  1 fichier et 18 blocs\n"
    "Donn\351es du fant\364me:   1 fichier et 3 blocs\n"
    "Donn\351es de l'embl\350me: 1 fichier et 3 blocs\n"
    "Donn\351es de la course:   1 fichier et 3\201`13 blocs",
    "No hay suficiente espacio libre en la Memory Card (tarjeta de memoria).\n"
    "Es posible que se borren o sobrescriban archivos existentes de F-ZERO.\n"
    "Para reorganizar el contenido de la Memory Card (tarjeta de memoria),\n"
    "ve a la pantalla Memory Card (tarjeta de memoria) de la consola\n"
    "Nintendo GameCube. Para guardar nuevos datos, se requiere el siguiente\n"
    "n\372mero de archivos y bloques libres:\n"
    "Datos del juego: 1 archivo y 4 bloques\n"
    "Datos del garaje: 1 archivo y 18 bloques\n"
    "Datos de nave fantasma: 1 archivo y 3 bloques\n"
    "Datos de escudos: 1 archivo y 3 bloques\n"
    "Datos de repetici\363n: 1 archivo y de 3 a 13 bloques",
    "Lo spazio libero nella Memory Card (Scheda Memoria) nello Slot A\n"
    "\350 insufficiente per salvare tutti i nuovi tipi di dati. \310 possibile\n"
    "cancellare i dati di F-ZERO che si trovano nella Memory Card\n"
    "(Scheda Memoria). Vai allo schermo Memory Card (Scheda Memoria) del\n"
    "Nintendo GameCube per organizzare i dati della Memory Card\n"
    "(Scheda Memoria).\n"
    "Dati di gioco: 1 file e 4 blocchi\n"
    "Dati garage: 1 file and 18 blocchi\n"
    "Dati fantasma: 1 file and 3 blocchi\n"
    "Dati simbolo: 1 file and 3 blocchi\n"
    "Dati replay: 1 file e da 3 a 13 blocchi",
#else
    "",
    "",
    "",
    "",
#endif
    "\203X\203\215\203b\203gA\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\213\363\202\253\227e\227\312\202\252\202\310\202\242\202\251\201A\203t\203@\203C\203\213\220\224\202\314\220\247\214\300\202\360\n"
    "\211z\202\246\202\304\202\265\202\334\202\242\202\334\202\267\201B\203Z\201[\203u\202\267\202\351\202\311\202\315\217\255\202\310\202\255\202\306\202\340\203t\203@\203C\203\2131\202\302\202\306\n"
    "4\203u\203\215\203b\203N\225K\227v\202\305\202\267\201B(\203\201\203\202\203\212\201[\203J\201[\203h\202\314\223\340\227e\202\360\220\256\227\235\202\267\202\351\202\311\202\315\201A\n"
    "\226{\221\314\202\314\203\201\203\202\203\212\201[\203J\201[\203h\211\346\226\312\202\305\215s\202\310\202\301\202\304\202\255\202\276\202\263\202\242)",
};
#if VERSION != VERSION_JPN
static char *title_msg_corrupted[6] = {
    "The Memory Card in Slot A\n"
    "is corrupted and cannot be used.",
#if VERSION == VERSION_PAL
    "Die Memory Card (Speicherkarte)\n"
    " in Steckplatz A ist besch\344digt\n"
    " und kann nicht verwendet werden.",
    "La Memory Card (carte m\351moire)\n"
    " dans le Slot A est endommag\351e\n"
    " et ne peut pas \352tre utilis\351e.",
    "La Memory Card (tarjeta de memoria)\n"
    " de la Ranura A est\341 da\361ada\n"
    " y no puede utilizarse.",
    "La Memory Card (Scheda Memoria)\n"
    " nello Slot A \350 danneggiata e\n"
    " non pu\362 essere utilizzata.",
#else
    "",
    "",
    "",
    "",
#endif
    "\203G\203\223\203R\201[\203h\202\252\202\250\202\251\202\265\202\242\202\305\202\267\202\346",
};
#endif
static char *title_msg_damaged[6] = {
#if VERSION == VERSION_JPN
    "",
#else
    "The Memory Card in Slot A is damaged\n"
    "and cannot be used. ",
#endif
#if VERSION == VERSION_PAL
    "Die Memory Card (Speicherkarte)\n"
    " in Steckplatz A ist besch\344digt\n"
    " und kann nicht verwendet werden.",
    "La Memory Card (carte m\351moire)\n"
    " dans le Slot A est endommag\351e\n"
    " et ne peut pas \352tre utilis\351e.",
    "La Memory Card (tarjeta de memoria)\n"
    " de la Ranura A est\341 da\361ada\n"
    " y no puede utilizarse.",
    "La Memory Card (Scheda Memoria)\n"
    " nello Slot A \350 danneggiata e\n"
    " non pu\362 essere utilizzata.",
#else
    "",
    "",
    "",
    "",
#endif
    "\203X\203\215\203b\203gA\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\315\201A\203f\201[\203^\202\252\n"
    "\202\261\202\355\202\352\202\304\202\242\202\351\202\314\202\305\216g[\202\265]\227p[\202\346\202\244]\202\305\202\253\202\334\202\271\202\361\201B",
};
static char *title_msg_insert_card[6] = {
#if VERSION == VERSION_JPN
    "",
#else
    "Please insert a Memory Card into Slot A. ",
#endif
#if VERSION == VERSION_PAL
    "Bitte stecke eine Memory Card\n"
    " (Speicherkarte) in Steckplatz A.",
    "Veuillez ins\351rer une Memory\n"
    " Card (carte m\351moire) dans le Slot A.",
    "Inserta una Memory Card (tarjeta\n"
    " de memoria) en la Ranura A.",
    "Inserisci una Memory Card\n"
    " (Scheda Memoria) nello Slot A.",
#else
    "",
    "",
    "",
    "",
#endif
    "\203X\203\215\203b\203gA\202\311\216g[\202\265]\227p[\202\346\202\244]\202\267\202\351\203\201\203\202\203\212\201[\203J\201[\203h\202\360\202\263\202\265\202\304\202\255\202\276\202\263\202\242",
};
static char *title_msg_wrong_device[6] = {
#if VERSION == VERSION_JPN
    "",
#else
    "The device in Slot A is not supported.\n"
    "Please insert a Memory Card.",
#endif
#if VERSION == VERSION_PAL
    "Das Objekt in Steckplatz A wird nicht als\n"
    " Memory Card (Speicherkarte) anerkannt.\n"
    " Bitte stecke eine Memory Card (Speicherkarte) ein.",
    "L'objet ins\351r\351 dans le Slot A\n"
    " n'est pas valide. Remplacez-le par\n"
    " une Memory Card (carte m\351moire).",
    "El objeto insertado en la Ranura A\n"
    " no es v\341lido. Inserta una\n"
    " Memory Card (tarjeta de memoria). ",
    "L'oggetto presente nello Slot A\n"
    " non \350 idoneo. Inserisci una\n"
    " Memory Card (Scheda Memoria) idonea.",
#else
    "",
    "",
    "",
    "",
#endif
    "\203X\203\215\203b\203gA\202\311\202\315\n"
    "\203\201\203\202\203\212\201[\203J\201[\203h\210\310[\202\242]\212O[\202\252\202\242]\202\314\202\340\202\314\202\252\202\263\202\263\202\301\202\304\202\242\202\334\202\267\201B",
};
#if VERSION != VERSION_JPN
static char *title_msg_continue_retry[6] = {
    "\203\237\201cContinue without saving\n"
    "\203\262\201cTry again",
#if VERSION == VERSION_PAL
    "\203\237-Knopf: Ohne Speichern fortfahren\n"
    "\203\262-Knopf: Wiederholen",
    "Bouton \203\237: Continuer sans sauvegarder\n"
    " Bouton \203\262: R\351essayer",
    "Bot\363n \203\237: continuar sin guardar\n"
    " Bot\363n \203\262: volver a intentarlo",
    "Pulsante \203\237: Prosegui senza salvare\n"
    "Pulsante \203\262: Riprova",
#else
    "",
    "",
    "",
    "",
#endif
    "",
};
#endif
static char *title_msg_cannot_load[6] = {
#if VERSION == VERSION_JPN
    "",
#else
    "Game Data cannot be loaded.\n"
    "Continue without saving? ",
#endif
#if VERSION == VERSION_PAL
    "Spielstand-Daten k\366nnen nicht geladen\n"
    " werden. Ohne Speichern fortfahren?",
    "Les donn\351es de jeu ne peuvent pas \352tre\n"
    " charg\351es. Voulez-vous continuer sans sauvegarder?",
    "No se pueden cargar los datos del juego.\n"
    "\277Deseas continuar sin guardar?",
    "I dati di gioco non possono essere caricati.\n"
    "  Vuoi continuare senza salvare?",
#else
    "",
    "",
    "",
    "",
#endif
    "\202\261\202\314\202\334\202\334\202\305\202\315\201A\203Q\201[\203\200\203f\201[\203^\202\360\n"
    "\203\215\201[\203h\202\305\202\253\202\334\202\271\202\361\202\252\202\346\202\353\202\265\202\242\202\305\202\267\202\251?",
};
static char *title_msg_cannot_save[6] = {
#if VERSION == VERSION_JPN
    "",
#else
    "Game Data cannot be saved.\n"
    " Continue without saving? ",
#endif
#if VERSION == VERSION_PAL
    "Spielstand-Daten k\366nnen nicht\n"
    " gespeichert werden.\n"
    " Ohne Speichern fortfahren?",
    "Les donn\351es de jeu ne\n"
    " peuvent pas \352tre sauvegard\351es.\n"
    " Voulez-vous continuer sans sauvegarder?",
    "No se han podido guardar los datos del juego.\n"
    "\277Deseas continuar sin guardar?",
    "Impossibile salvare i dati di gioco.\n"
    "Vuoi proseguire senza salvare?",
#else
    "",
    "",
    "",
    "",
#endif
    "\202\261\202\314\202\334\202\334\202\305\202\315\201A\203Q\201[\203\200\203f\201[\203^\202\360\n"
    "\203Z\201[\203u\202\305\202\253\202\334\202\271\202\361\202\252\202\346\202\353\202\265\202\242\202\305\202\267\202\251?",
};
static char *title_msg_load_failed[6] = {
#if VERSION == VERSION_JPN
    "",
#else
    "Game Data could not be saved.\n"
    " You can save and load data from\n"
    " the Memory Card menu under Options. ",
#endif
#if VERSION == VERSION_PAL
    "Spielstand-Daten k\366nnen nicht gespeichert\n"
    " werden. Du kannst Daten im Memory Card\n"
    " Men\374 unter Optionen speichern und laden.",
    "Les donn\351es de jeu n'ont pas pu \352tre\n"
    " sauvegard\351es. Vous pouvez\n"
    " charger et sauvegarder des donn\351es\n"
    " en choisissant Memory Card (carte m\351moire)\n"
    " dans le menu d'Options.",
    "No se han podido guardar los datos del juego.\n"
    "Puedes guardar o cargar datos en la pantalla\n"
    "Memory Card (tarjeta de memoria) de Options.",
    "Non \350 stato possibile salvare i dati di gioco.\n"
    "Puoi salvare o caricare dati nello schermo Memory\n"
    "Card (Scheda Memoria) accessibile dal menu Opzioni.",
#else
    "",
    "",
    "",
    "",
#endif
    "\203Q\201[\203\200\203f\201[\203^\202\315\203\215\201[\203h\202\263\202\352\202\334\202\271\202\361\202\305\202\265\202\275\201B\n"
    "\203Q\201[\203\200\203f\201[\203^\202\314\203Z\201[\203u\201A\203\215\201[\203h\202\315\201A\n"
    "\203I\203v\203V\203\207\203\223\202\314\203\201\203\202\203\212\201[\203J\201[\203h\203\201\203j\203\205\201[\202\251\202\347\211\302[\202\251]\224\\[\202\314\202\244]\202\305\202\267\201B",
};
static char *title_msg_save_failed[6] = {
#if VERSION == VERSION_JPN
    "",
#else
    "Game Data could not be saved.\n"
    "You can save and load data from\n"
    "the Memory Card menu under Options.",
#endif
#if VERSION == VERSION_PAL
    "Spielstand-Daten k\366nnen nicht gespeichert\n"
    " werden. Du kannst Daten im Memory Card\n"
    " Men\374 unter Optionen speichern und laden.",
    "Les donn\351es de jeu n'ont pas pu \352tre\n"
    " sauvegard\351es. Vous pouvez\n"
    " charger et sauvegarder des donn\351es\n"
    " en choisissant Memory Card (carte m\351moire)\n"
    " dans le menu d'Options.",
    "No se han podido guardar los datos del\n"
    "juego. Puedes guardar o cargar datos en\n"
    "la pantalla Memory Card (tarjeta de\n"
    "memoria) de Options.",
    "Non \350 stato possibile salvare i dati di gioco.\n"
    "Puoi salvare o caricare dati nello schermo Memory\n"
    "Card (Scheda Memoria) accessibile dal menu Opzioni.",
#else
    "",
    "",
    "",
    "",
#endif
    "\203Q\201[\203\200\203f\201[\203^\202\315\203Z\201[\203u\202\263\202\352\202\334\202\271\202\361\202\305\202\265\202\275\201B\n"
    "\203Q\201[\203\200\203f\201[\203^\202\314\203Z\201[\203u\201A\203\215\201[\203h\202\315\201A\n"
    "\203I\203v\203V\203\207\203\223\202\314\203\201\203\202\203\212\201[\203J\201[\203h\203\201\203j\203\205\201[\202\251\202\347\211\302[\202\251]\224\\[\202\314\202\244]\202\305\202\267\201B",
};
static char *title_msg_no_file[6] = {
#if VERSION == VERSION_JPN
    "",
#else
    "There is no F-ZERO GX save file\n"
    "on the Memory Card in Slot A.\n"
    "Would you like to create a save file now? \n"
    "(1 save file uses 4 blocks of memory.)\n",
#endif
#if VERSION == VERSION_PAL
    "Auf der Memory Card (Speicherkarte) in Steckplatz A\n"
    "befinden sich keine Spielstand-Daten von F-ZERO GX.\n"
    "Soll f\374r das Spiel eine Datei erstellt werden?\n"
    "(1 Datei ben\366tigt 4 Bl\366cke.)",
    "Il n'y a pas de donn\351es F-ZERO GX sauvegard\351es\n"
    "sur la Memory Card (carte m\351moire) dans le Slot A.\n"
    "Voulez-vous cr\351er un fichier de sauvegarde maintenant?\n"
    "(Un fichier de sauvegarde utilise 4 blocs de m\351moire.)",
    "No hay ning\372n archivo de F-ZERO GX en la Memory\n"
    "Card de la Ranura A. \277Deseas crear un archivo?\n"
    "(Se requieren 4 bloques libres).",
    "Nella Memory Card (Scheda Memoria) nello Slot A non\n"
    "si trovano dati di gioco di F-ZERO GX. Vuoi creare\n"
    "un file di dati di gioco ora? Un file di dati di\n"
    "gioco occupa 4 blocchi nella Memory Card (Scheda Memoria).",
#else
    "",
    "",
    "",
    "",
#endif
    "\203X\203\215\203b\203gA\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\202\315F-ZERO GX\202\314\n"
    "\203Q\201[\203\200\203f\201[\203^\202\252\202\240\202\350\202\334\202\271\202\361\201B\203X\203\215\203b\203gA\202\314\n"
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\311\203Q\201[\203\200\203f\201[\203^\202\360\215\354[\202\263\202\255]\220\254[\202\271\202\242]\202\265\202\304\202\340\n"
    "\202\346\202\353\202\265\202\242\202\305\202\267\202\251?(4\203u\203\215\203b\203N\216g[\202\265]\227p[\202\346\202\244]\202\265\202\334\202\267)",
};
static char *title_msg_enter_name[6] = {
#if VERSION == VERSION_JPN
    "",
#else
    "Advancing to user name\n"
    "registration screen.",
#endif
#if VERSION == VERSION_PAL
    "Weiter zur Registrierung des Namens.",
    "Acc\350s \340 l'\351cran d'enregistrement du nom.",
    "Accediendo a la pantalla de registro del nombre de usuario.",
    "Apertura dello schermo di registrazione del nome in corso.",
#else
    "",
    "",
    "",
    "",
#endif
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\311\203\206\201[\203U\201[\226\274[\202\337\202\242]\202\360\223o[\202\306\202\244]\230^[\202\353\202\255]\202\265\202\334\202\267\201B",
};
static char *title_msg_card_removed[6] = {
#if VERSION == VERSION_JPN
    "",
#else
    "The Memory Card in Slot A was removed.\n"
    " The process has been cancelled.",
#endif
#if VERSION == VERSION_PAL
    "Die Memory Card (Speicherkarte)\n"
    " wurde aus Steckplatz A entfernt.\n"
    " Der Vorgang wurde abgebrochen.",
    "La Memory Card (carte m\351moire)\n"
    " dans le Slot A a \351t\351 retir\351e.\n"
    " L'op\351ration a \351t\351 annul\351e. ",
    "Se ha extra\355do la Memory Card\n"
    " (tarjeta de memoria) de la Ranura A.\n"
    " Se ha cancelado la operaci\363n.",
    "La Memory Card (Scheda Memoria)\n"
    " nello Slot A \350 stata rimossa.\n"
    " Il processo \350 stato annullato.",
#else
    "",
    "",
    "",
    "",
#endif
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\252\224\262\202\251\202\352\202\334\202\265\202\275\201B\n"
    "\215\354\213\306\202\360\203L\203\203\203\223\203Z\203\213\202\265\202\334\202\267\201B",
};
static char *title_msg_press_when_ready[6] = {
#if VERSION == VERSION_JPN
    "",
#else
    "Press the \203\237 Button when ready.\n"
    " Press the \203\240 Button to cancel. ",
#endif
#if VERSION == VERSION_PAL
    "Dr\374cke \203\237, sobald du bereit bist.\n"
    " Dr\374cke \203\240 zum Abbrechen.",
    "Appuyez sur \203\237 lorsque\n"
    " vous \352tes pr\352t.\n"
    " Appuyez sur \203\240 pour annuler.",
    "Pulsa \203\237 para empezar.\n"
    " Pulsa \203\240 para cancelar.",
    "Premi il pulsante \203\237 per proseguire.\n"
    " Premi il pulsante \203\240 per annullare.",
#else
    "",
    "",
    "",
    "",
#endif
    "\217\200\224\365\202\252\202\305\202\253\202\275\202\347\203\237\202\360\211\237\202\265\202\304\202\255\202\276\202\263\202\242\201B\n"
    "\203\240\202\305\203L\203\203\203\223\203Z\203\213\202\265\202\334\202\267\201B",
};
static char *title_msg_cancelled[6] = {
#if VERSION == VERSION_JPN
    "",
#else
    "The Memory Card process was cancelled. ",
#endif
#if VERSION == VERSION_PAL
    "Memory Card (Speicherkarten)-Vorgang\n"
    " wurde abgebrochen.",
    "L'op\351ration a \351t\351 annul\351e.",
    "Se ha cancelado la operaci\363n\n"
    " con la Memory Card (tarjeta de memoria).",
    "Il processo della Memory Card\n"
    " (Scheda Memoria) \350 stato annullato.",
#else
    "",
    "",
    "",
    "",
#endif
    "\203\201\203\202\203\212\201[\203J\201[\203h\202\314\215\354[\202\263\202\254]\213\306[\202\345\202\244]\202\360\203L\203\203\203\223\203Z\203\213\202\265\202\334\202\265\202\275\201B",
};
static char *title_msg_press_a[6] = {
#if VERSION == VERSION_JPN
    "",
#else
    "Please press the \203\237 Button. ",
#endif
#if VERSION == VERSION_PAL
    "Bitte dr\374cke \203\237.",
    "Veuillez appuyer sur \203\237.",
    "Pulsa \203\237.",
    "Premi \203\237.",
#else
    "",
    "",
    "",
    "",
#endif
    "\203\237\202\360\211\237\202\265\202\304\202\255\202\276\202\263\202\242\201B",
};
static char *title_msg_register_name[6] = {
#if VERSION == VERSION_JPN
    "",
#else
    "Register this name on the\n"
    "Memory Card in Slot A? ",
#endif
#if VERSION == VERSION_PAL
    "Diesen Namen auf der Memory Card\n"
    " (Speicherkarte) in Steckplatz A registrieren?",
    "Enregistrer ce nom sur la Memory Card\n"
    " (carte m\351moire) dans le Slot A?",
    "\277Quieres registrar este nombre en\n"
    " la Memory Card (tarjeta de memoria) de la Ranura A?",
    "Vuoi registrare questo nome nella\n"
    " Memory Card (Scheda Memoria) nello Slot A?",
#else
    "",
    "",
    "",
    "",
#endif
    "\202\261\202\314\226\274\221O\202\305\203\201\203\202\203\212\201[\203J\201[\203h\202\311\n"
    "\223o\230^\202\265\202\304\202\340\202\346\202\353\202\265\202\242\202\305\202\267\202\251?",
};

/* Rows of title_memcard_text used for the yes/no questions. */
#define TITLE_TEXT_YES VERSION_SELECT(39, 39, 38)
#define TITLE_TEXT_NO (TITLE_TEXT_YES + 1)

/* Title logo lines, two text images per step: -2 = none, -1 = end. */
typedef struct {
    s32 image;
    u8 flags;
    u16 y;
} TitleLogoLine;

static const TitleLogoLine title_logo_lines[4][2] = {
    { { -2, 0, 0 }, { -2, 0, 0 } },
    { { BMP_LOGO_NINTENDO, 6, 0x63 }, { BMP_LOGO_SEGA, 6, 0x100 } },
    { { BMP_LOGO_AV, 10, 0xF0 }, { -1, 0, 0 } },
    { { -1, 0, 0 }, { -1, 0, 0 } },
};

void title_logo_main(void) {
    FontDrawPacket packet;

    sprite_set_wide_anchor(320);
    boot_picture_busy_wait();
    boot_picture_busy_wait();
    if (title_logo_frames_left != 0) {
        title_logo_frames_left--;
    }
    sound_mode_main();
    render_claim_clear_color((GXColor){0, 0, 0, 0});

    if (title_logo_lines[title_logo_step][0].image != -2) {
        packet = sprite_default_packet;
        packet.x = 320.0f;
        packet.z = 3.0f;
        if (title_logo_frames_left > 30) {
            packet.alpha = 1.0f;
        } else {
            packet.alpha = title_logo_frames_left / 30.0f;
        }
        packet.image = title_logo_lines[title_logo_step][0].image;
        packet.flags = title_logo_lines[title_logo_step][0].flags;
        packet.y = title_logo_lines[title_logo_step][0].y;
        sprite_draw_now(&packet);
        if (title_logo_lines[title_logo_step][1].image != -1) {
            packet.image = title_logo_lines[title_logo_step][1].image;
            packet.flags = title_logo_lines[title_logo_step][1].flags;
            packet.y = title_logo_lines[title_logo_step][1].y;
            sprite_draw_now(&packet);
        }
    }

    if (title_logo_fading_out) {
        if (fade_is_active()) {
            sprite_clear_wide_anchor();
            return;
        }
        if (game_first_boot) {
#if VERSION == VERSION_PAL
            mode_next_submode = tv_mode_question.ask ? SMD_TITLE_SEL50_60 : SMD_TITLE_PROG;
#else
            mode_next_submode = SMD_TITLE_PROG;
#endif
            game_first_boot = 0;
        } else {
            title_start_movie_or_demo();
        }
        sprite_clear_wide_anchor();
        return;
    }

    if (title_logo_frames_left > 30) {
        sprite_clear_wide_anchor();
        return;
    }
    if (title_logo_lines[title_logo_step + 1][0].image == -1) {
        if (fade_is_active()) {
            sprite_clear_wide_anchor();
            return;
        }
        fade_begin(SCREEN_FADE_OUT, 15, title_event_manager);
#if VERSION == VERSION_PAL
        switch (VIGetTvFormat()) {
        case VI_NTSC:
        case VI_MPAL:
        default:
            tv_mode_question.ask = 0;
            break;
        case VI_PAL:
        case VI_EURGB60:
            tv_mode_question.ask = 1;
            break;
        }
#endif
        title_logo_fading_out = 1;
        sprite_clear_wide_anchor();
        return;
    }
    packet = sprite_default_packet;
    packet.z = 2.0f;
    packet.x = 320.0f;
    packet.alpha = (30 - title_logo_frames_left) / 30.0f;
    packet.image = title_logo_lines[title_logo_step + 1][0].image;
    packet.flags = title_logo_lines[title_logo_step + 1][0].flags;
    packet.y = title_logo_lines[title_logo_step + 1][0].y;
    sprite_draw_now(&packet);
    if (title_logo_lines[title_logo_step + 1][1].image != -1) {
        packet.image = title_logo_lines[title_logo_step + 1][1].image;
        packet.flags = title_logo_lines[title_logo_step + 1][1].flags;
        packet.y = title_logo_lines[title_logo_step + 1][1].y;
        sprite_draw_now(&packet);
    }
    if (title_logo_frames_left == 0) {
        title_logo_frames_left = 280;
        title_logo_step++;
    }
    sprite_clear_wide_anchor();
}

void title_logo_exit(void) {
    title_shows_press_start = 0;
    title_logo_fading_out = 0;
    debug_text_clear();
    bitmap_free(IMAGE_GROUP_LOGO);
    sound_mode_exit();
}

void title_demo_init(void) {
    title_scene_is_ending = 0;
    title_demo_menu_files_queued = 0.0f;
    bitmap_load(IMAGE_GROUP_ADV);
    bitmap_load(IMAGE_GROUP_ADVGC);
}

/* Demo length: the race, then the last 20 seconds. */
#define DEMO_FRAMES (FRAMES(9840) + FRAMES(1200))

void title_demo_main(void) {
#if VERSION != VERSION_JPN
    RaceState info;
#endif

    title_inverse_logo_alpha = 1.0f;
    if (DEMO_FRAMES - FRAMES(60) < title_demo_frames_left && title_demo_frames_left <= DEMO_FRAMES) {
        draw_logo((DEMO_FRAMES - title_demo_frames_left) / (f32)FRAMES(60));
    }
    if (DEMO_FRAMES - FRAMES(60) - FRAMES(300) < title_demo_frames_left && title_demo_frames_left <= DEMO_FRAMES - FRAMES(60)) {
        draw_logo(1.0f);
    }
    if (DEMO_FRAMES - FRAMES(60) - FRAMES(300) - FRAMES(60) < title_demo_frames_left && title_demo_frames_left <= DEMO_FRAMES - FRAMES(60) - FRAMES(300)) {
        draw_logo(1.0f - (DEMO_FRAMES - FRAMES(60) - FRAMES(300) - title_demo_frames_left) / (f32)FRAMES(60));
    }
    if (game_is_initialized() != 0 && title_demo_frames_left == FRAMES(1200)) {
        camera_set_type(CAMERA_TYPE_LIVE_4, 0);
        game_set_car_effects_enabled(0);
    }
    if (FRAMES(1200) - FRAMES(180) < title_demo_frames_left && title_demo_frames_left <= FRAMES(1200)) {
        draw_logo((FRAMES(1200) - title_demo_frames_left) / (f32)FRAMES(180));
    }
    if (title_demo_frames_left <= FRAMES(1200) - FRAMES(180)) {
        draw_logo(1.0f);
    }
#if VERSION != VERSION_JPN
    game_get_race_state(&info);
    /* no "press start" in the last and first three seconds of each half */
#if VERSION == VERSION_PAL
    if (title_demo_frames_left <= 180.0f) {
        title_shows_press_start = 0;
        info.flags &= ~RACE_FLAG_SUSPENDED;
    } else if (FRAMES(1200) - 180.0f <= title_demo_frames_left && title_demo_frames_left <= FRAMES(1200)) {
        title_shows_press_start = 0;
        info.flags &= ~RACE_FLAG_SUSPENDED;
    } else if (DEMO_FRAMES - 180.0f <= title_demo_frames_left) {
        title_shows_press_start = 0;
        info.flags &= ~RACE_FLAG_SUSPENDED;
    } else {
        title_shows_press_start = 1;
        info.flags |= RACE_FLAG_SUSPENDED;
    }
#else
    if (DEMO_FRAMES - 180.0f <= title_demo_frames_left) {
        title_shows_press_start = 0;
        info.flags &= ~RACE_FLAG_SUSPENDED;
    } else if (FRAMES(1200) - 180.0f <= title_demo_frames_left && title_demo_frames_left <= FRAMES(1200)) {
        title_shows_press_start = 0;
        info.flags &= ~RACE_FLAG_SUSPENDED;
    } else {
        title_shows_press_start = 1;
        info.flags |= RACE_FLAG_SUSPENDED;
    }
#endif
#endif
    if (title_demo_frames_left == 15 && fade_is_active() == 0) {
        title_scene_is_ending = 1;
    }
    if (title_scene_is_ending != 0) {
        if (game_run_frame() != 0) {
            if (title_demo_is_start_pressed != 0) {
                title_leaves_attract_loop = 1;
                title_demo_is_start_pressed = 0;
            } else {
                mode_next_submode = SMD_TITLE_LOGO;
            }
        }
        sprite_clear_wide_anchor();
        return;
    }
    draw_copyright();
    draw_press_start();
    if (game_run_frame() != 0) {
        if (title_demo_is_start_pressed != 0) {
            title_leaves_attract_loop = 1;
            title_demo_is_start_pressed = 0;
        } else {
            mode_next_submode = SMD_TITLE_MAIN;
        }
    }
    sprite_clear_wide_anchor();
    if (!title_demo_menu_files_queued) {
        load_queue_file("vehicle/vehicle_sel.arc.lz", LOAD_CMD_FILE);
        scene_models_preload(SCENE_MODELS_SEL);
        bitmap_preload(IMAGE_GROUP_SEL);
        bitmap_preload(IMAGE_GROUP_SEL1P);
        bitmap_preload(IMAGE_GROUP_SEL4P);
        bitmap_preload(IMAGE_GROUP_SELGF);
        bitmap_preload(IMAGE_GROUP_SEL1W);
        bitmap_preload(IMAGE_GROUP_SELTA);
        title_demo_menu_files_queued = 1.0f;
    }
}

void title_demo_exit(void) {
}

void title_menu_init(void) {
}

void title_menu_main(void) {
}

void title_menu_exit(void) {
}

void title_title_init(void) {
    screen_fade_set_alpha(0.0f);
    fade_begin(SCREEN_FADE_IN, 15, title_event_manager);
    system_cursor.countdown = FRAMES(600);
    load_free_all_slots();
    stage_preload(title_demo_course, 0);
    background_preload(title_demo_course, 0);
    title_shows_press_start = 1;
}

void title_title_main(void) {
    draw_copyright();
    draw_press_start();
    draw_logo(1.0f);
    if (system_cursor.countdown != 0) {
        if (--system_cursor.countdown == 15 && fade_is_active() == 0) {
            fade_begin(SCREEN_FADE_OUT, 15, title_event_manager);
        }
    } else if (fade_is_active() == 0) {
        mode_next_submode = SMD_TITLE_LOGO;
    }
}

void title_title_exit(void) {
    title_shows_press_start = 0;
}

void title_prog_init(void) {
    screen_fade_set_alpha(0.0f);
    if (game_prog_question_started == 0) {
        prog_start_question();
    }
}

void title_prog_main(void) {
    if (game_prog_question_started != 0 || GAME_DATA_READY() != 0) {
        if (memcard_enabled == 0) {
            title_init_game_data();
            title_start_movie_or_demo();
        } else {
            mode_next_submode = SMD_TITLE_MEMCARD;
        }
        game_prog_question_started = 1;
    }
}

void title_prog_exit(void) {
}

#if VERSION == VERSION_PAL
/* The 50/60 Hz question. */
void title_sel50_60_init(void) {
    screen_fade_set_alpha(0.0f);
    if (tv_mode_question.state != TV_MODE_DONE) {
        tv_mode_start_question();
    }
}

void title_sel50_60_main(void) {
    if (tv_mode_question.state == TV_MODE_DONE || tv_mode_update_question() != 0) {
        mode_next_submode = SMD_TITLE_MEMCARD;
    }
}

void title_sel50_60_exit(void) {
}
#endif

#if VERSION != VERSION_JPN
/* The larger message window. */
static void draw_large_window(void) {
    GXColor color = { 255, 255, 255, 255 };
    sprite_draw_window(&color, 320.0f, 240.0f, 500.0f, 400.0f, 0.08f);
    if (title_memcard_state_frames == 3) {
        sound_se_play(SE_WINDOW_OPEN);
    }
}

#endif

/* The message window. */
static void draw_window(void) {
    GXColor color = { 255, 255, 255, 255 };
    sprite_draw_window(&color, 320.0f, 240.0f, VERSION_SELECT(500.0f, 600.0f, 500.0f), VERSION_SELECT(300.0f, 350.0f, 300.0f), 0.08f);
    if (title_memcard_state_frames == 3) {
        sound_se_play(SE_WINDOW_OPEN);
    }
}

#if VERSION == VERSION_JPN
/* The Japanese build has one text style and one window. */
static void draw_message(char *text) {
    GXColor color = { 255, 255, 255, 255 };
    font_set_furigana_markup(1);
    font_set_furigana_offset_y(1.5f);
    font_reset();
    font_set_spacing(-1.0f, 8.0f);
    if (text == title_msg_no_space[main_language]) {
        sprite_draw_text_in_frame(&color, 320.0f, 150.0f, 0.07f, 30.0f, 0.55f, text);
    } else {
        sprite_draw_text_in_frame(&color, 320.0f, 150.0f, 0.07f, 30.0f, 0.75f, text);
    }
    font_set_furigana_markup(0);
    font_set_furigana_offset_y(0.0f);
}

static void draw_line(char *text, f32 y) {
    font_set_furigana_markup(1);
    font_set_furigana_offset_y(1.5f);
    font_reset();
    font_set_scale(0.75f, 0.75f);
    font_set_z(0.07f);
    font_set_align(TEXT_CENTER | TEXT_MIDDLE);
    font_set_pos(320.0f, y);
    font_set_spacing(-1.0f, 8.0f);
    font_print(text);
    font_set_furigana_markup(0);
    font_set_furigana_offset_y(0.0f);
}

/* "Yes" and "No" side by side; the cursor's one is lit. */
static void draw_yes_no(u8 *no, f32 z) {
    GXColor blend = color_pulse((GXColor){0xA0, 0x50, 0x50, 0x00}, (GXColor){0xA0, 0xA0, 0xA0, 0x00}, 1.0f);
    font_reset();
    font_set_scale(0.75f, 0.75f);
    font_set_z(z);
    font_set_align(TEXT_CENTER | TEXT_MIDDLE);
    font_set_pos(288.0f, 320.0f);
    font_set_align(TEXT_RIGHT | TEXT_MIDDLE);
    if (*no == 0) {
        font_begin_highlight_bounds();
        font_set_color((GXColor){0xFF, 0xFF, 0xFF, 0x00});
        font_printf("%s", title_memcard_text[TITLE_TEXT_YES][main_language]);
        font_draw_highlight(blend, z, 10.0f);
    } else {
        font_set_color((GXColor){0x70, 0x70, 0x70, 0x00});
        font_set_add_color((GXColor){0x00, 0x00, 0x00, 0x00});
        font_printf("%s", title_memcard_text[TITLE_TEXT_YES][main_language]);
    }
    font_set_pos(352.0f, 320.0f);
    font_set_align(TEXT_LEFT | TEXT_MIDDLE);
    if (*no == 0) {
        font_set_color((GXColor){0x70, 0x70, 0x70, 0x00});
        font_set_add_color((GXColor){0x00, 0x00, 0x00, 0x00});
        font_printf("%s", title_memcard_text[TITLE_TEXT_NO][main_language]);
    } else {
        font_begin_highlight_bounds();
        font_set_color((GXColor){0xFF, 0xFF, 0xFF, 0x00});
        font_printf("%s", title_memcard_text[TITLE_TEXT_NO][main_language]);
        font_draw_highlight(blend, z, 10.0f);
    }
}

static void ask_yes_no(u8 *no) {
    draw_yes_no(no, 0.07f);
}
#else
/* Japanese text gets wider letters, the other languages a shadow. */
static inline void begin_text_style(void) {
    if (main_language == LANGUAGE_JAPANESE) {
        font_set_furigana_markup(1);
        font_set_furigana_offset_y(1.5f);
        font_set_spacing(-1.0f, 8.0f);
    } else {
        font_set_space_scale(0.5f);
        font_enable_flags(FONT_PROPORTIONAL);
        font_set_spacing(-1.0f, 4.0f);
    }
}

static inline void end_text_style(void) {
    if (main_language == LANGUAGE_JAPANESE) {
        font_set_furigana_markup(0);
        font_set_furigana_offset_y(0.0f);
    }
}

/* A message paragraph; the "no space" message is the long one. */
static void draw_message(char *text) {
    GXColor color = { 255, 255, 255, 255 };
    font_reset();
    begin_text_style();
    if (text == title_msg_no_space[main_language]) {
        sprite_draw_text_in_frame(&color, 320.0f, 190.0f, 0.07f, 30.0f, 0.55f, text);
    } else {
        sprite_draw_text_in_frame(&color, 320.0f, 150.0f, 0.07f, 30.0f, 0.75f, text);
    }
    end_text_style();
}

/* One centred line. */
static void draw_line(char *text, f32 y) {
    font_reset();
    begin_text_style();
    font_set_scale(0.75f, 0.75f);
    font_set_z(0.07f);
    font_set_align(TEXT_CENTER | TEXT_MIDDLE);
    font_set_pos(320.0f, y);
    font_print(text);
    end_text_style();
}

/* "Yes" and "No" side by side at height y; the cursor's one is lit. */
void title_draw_yes_no_at(s32 y, u8 *no, f32 z) {
    GXColor blend = color_pulse((GXColor){0xA0, 0x50, 0x50, 0x00}, (GXColor){0xA0, 0xA0, 0xA0, 0x00}, 1.0f);
    font_reset();
    font_set_scale(0.75f, 0.75f);
    font_set_z(z);
    font_set_align(TEXT_CENTER | TEXT_MIDDLE);
    if (main_language != LANGUAGE_JAPANESE) {
        font_set_space_scale(0.5f);
        font_enable_flags(FONT_PROPORTIONAL);
        font_set_spacing(0.0f, 4.0f);
    }
    font_set_pos(288.0f, y);
    font_set_align(TEXT_RIGHT | TEXT_MIDDLE);
    if (*no == 0) {
        font_begin_highlight_bounds();
        font_set_color((GXColor){0xFF, 0xFF, 0xFF, 0x00});
        font_printf("%s", title_memcard_text[TITLE_TEXT_YES][main_language]);
        font_draw_highlight(blend, z, 10.0f);
    } else {
        font_set_color((GXColor){0x70, 0x70, 0x70, 0x00});
        font_set_add_color((GXColor){0x00, 0x00, 0x00, 0x00});
        font_printf("%s", title_memcard_text[TITLE_TEXT_YES][main_language]);
    }
    font_set_pos(352.0f, y);
    font_set_align(TEXT_LEFT | TEXT_MIDDLE);
    if (*no == 0) {
        font_set_color((GXColor){0x70, 0x70, 0x70, 0x00});
        font_set_add_color((GXColor){0x00, 0x00, 0x00, 0x00});
        font_printf("%s", title_memcard_text[TITLE_TEXT_NO][main_language]);
    } else {
        font_begin_highlight_bounds();
        font_set_color((GXColor){0xFF, 0xFF, 0xFF, 0x00});
        font_printf("%s", title_memcard_text[TITLE_TEXT_NO][main_language]);
        font_draw_highlight(blend, z, 10.0f);
    }
}

/* The same for a question on the normal window. */
void title_draw_yes_no(u8 *no, f32 z) {
    GXColor blend = color_pulse((GXColor){0xA0, 0x50, 0x50, 0x00}, (GXColor){0xA0, 0xA0, 0xA0, 0x00}, 1.0f);
    font_reset();
    font_set_scale(0.75f, 0.75f);
    font_set_z(z);
    font_set_align(TEXT_CENTER | TEXT_MIDDLE);
    if (main_language != LANGUAGE_JAPANESE) {
        font_set_space_scale(0.5f);
        font_enable_flags(FONT_PROPORTIONAL);
        font_set_spacing(0.0f, 4.0f);
    }
    font_set_pos(288.0f, 320.0f);
    font_set_align(TEXT_RIGHT | TEXT_MIDDLE);
    if (*no == 0) {
        font_begin_highlight_bounds();
        font_set_color((GXColor){0xFF, 0xFF, 0xFF, 0x00});
        font_printf("%s", title_memcard_text[TITLE_TEXT_YES][main_language]);
        font_draw_highlight(blend, z, 10.0f);
    } else {
        font_set_color((GXColor){0x70, 0x70, 0x70, 0x00});
        font_set_add_color((GXColor){0x00, 0x00, 0x00, 0x00});
        font_printf("%s", title_memcard_text[TITLE_TEXT_YES][main_language]);
    }
    font_set_pos(352.0f, 320.0f);
    font_set_align(TEXT_LEFT | TEXT_MIDDLE);
    if (*no == 0) {
        font_set_color((GXColor){0x70, 0x70, 0x70, 0x00});
        font_set_add_color((GXColor){0x00, 0x00, 0x00, 0x00});
        font_printf("%s", title_memcard_text[TITLE_TEXT_NO][main_language]);
    } else {
        font_begin_highlight_bounds();
        font_set_color((GXColor){0xFF, 0xFF, 0xFF, 0x00});
        font_printf("%s", title_memcard_text[TITLE_TEXT_NO][main_language]);
        font_draw_highlight(blend, z, 10.0f);
    }
}
#endif

static void move_yes_no(u8 *no) {
    if ((pad_buttons[0].repeat.buttons & (1 << PAD_LEFT)) || (pad_buttons[0].repeat.analog & (1 << PAD_STICK_LEFT))) {
        *no = 0;
        sound_se_play(SE_DIALOG_MOVE);
    }
    if (((pad_buttons[0].repeat.buttons >> PAD_RIGHT) & 1) || ((pad_buttons[0].repeat.analog >> PAD_STICK_RIGHT) & 1)) {
        *no = 1;
        sound_se_play(SE_DIALOG_MOVE);
    }
}

void title_memcard_init(void) {
    title_init_game_data();
    title_memcard_state_frames = 0;
    title_memcard_previous_state = 255;
    title_memcard_mount_tries = 0;
}

#define PAD_PRESSED(n) ((pad_buttons[0].pressed.buttons >> (n)) & 1)

/* The result of the last card operation; only the Japanese build does not keep it. */
#if VERSION == VERSION_JPN
#define CARD_RESULT ret
#define DRAW_YES_NO(no, z) draw_yes_no(no, z)
#define ASK_YES_NO(no) ask_yes_no(no)
#else
#define CARD_RESULT title_memcard_result
#define DRAW_YES_NO(no, z) title_draw_yes_no(no, z)
#define ASK_YES_NO(no) title_draw_yes_no(no, 0.07f)
#endif

/* A one-byte character in the entered name; PAL also has the accented letters. */
#if VERSION == VERSION_PAL
#define IS_ONE_BYTE(c) ((u8)(c) < 0x80 || (u8)(c) >= 0xA0)
#else
#define IS_ONE_BYTE(c) ((u8)(c) < 0x80)
#endif

/* Japanese full-width text to ASCII, see below. */
u8 *title_find_half_width_char(u8 *key);

/* The memory card scene. */
void title_memcard_main(void) {
    MemcardRequest request;
    char message[0x400];
    char card_name[0x20];
    char text[0x20];
    s32 ret;
    u8 *src;
    u8 *dst;
    u8 *cp;

    title_memcard_state_frames++;
    if (title_memcard_state[0] != title_memcard_previous_state) {
        title_memcard_previous_state = title_memcard_state[0];
        title_memcard_state_frames = 0;
    }
    if (title_memcard_state_frames < 10) {
        f32 f = title_memcard_state_frames / 10.0f;
        sprite_set_offset(320.0f * (1.0f - f) * (1.0f - f), 0);
        sprite_set_alpha_scale(f * f);
    } else {
        sprite_set_offset(0, 0);
        sprite_set_alpha_scale(1.0f);
    }
    memset(&request, 0, sizeof(request));
    switch (title_memcard_state[0]) {
    case TITLE_CARD_START:
        title_memcard_has_file = 0;
        title_memcard_free_blocks = 0;
        title_memcard_free_files = 0;
        title_memcard_state[0] = TITLE_CARD_MOUNT;
        title_memcard_mount_tries++;
        break;
    case TITLE_CARD_MOUNT:
        CARD_RESULT = memcard_mount_and_check(0);
        memcard_unmount(0);
        if (CARD_RESULT == -6 || CARD_RESULT == -13) {
            if (title_memcard_mount_tries >= 2) {
                title_memcard_state[0] = TITLE_CARD_CARD_DAMAGED;
            } else {
                title_memcard_state[0] = TITLE_CARD_LOAD;
            }
        } else if (CARD_RESULT == 0 || CARD_RESULT == -3) {
            title_memcard_state[0] = TITLE_CARD_MOUNTED;
        } else if (CARD_RESULT == -2) {
            title_memcard_state[0] = TITLE_CARD_WRONG_DEVICE;
        } else {
            title_memcard_state[0] = TITLE_CARD_CARD_DAMAGED;
        }
        break;
    case TITLE_CARD_MOUNTED:
#if VERSION == VERSION_PAL
        title_memcard_mount_tries = 0;
#endif
        title_memcard_state[0] = TITLE_CARD_CHECK_SPACE;
        break;
    case TITLE_CARD_LOAD_DEBUG_FILE:
        if (memcard_get_busy_slots() == 0) {
            request.file_type = MEMCARD_FILE_DEBUG;
            request.flags = CARD_OVERWRITE | CARD_MAY_BE_MISSING;
            request.buffer = debug_save_buffer;
            memcard_start_request(CARD_MODE_LOAD, CARD_SLOT_A, &request);
            title_memcard_state[0] = TITLE_CARD_LOADING_DEBUG_FILE;
        }
        break;
    case TITLE_CARD_LOADING_DEBUG_FILE:
        if (memcard_get_busy_slots() == 0) {
            ret = CARD_RESULT = memcard_get_result();
            if (ret == 0) {
                debug_save_apply_loaded();
                title_memcard_state[0] = TITLE_CARD_CHECK_SPACE;
            } else if (ret == -4 || ret == -121 || ret == -122) {
                request.file_type = MEMCARD_FILE_DEBUG;
                memcard_make_file_comment(0, card_name);
                request.comment = card_name;
                debug_save_update_buffer();
                request.buffer = debug_save_buffer;
                request.flags = CARD_OVERWRITE_KEPT | CARD_BECOMES_GAME_CARD;
                memcard_start_request(CARD_MODE_SAVE, CARD_SLOT_A, &request);
            } else {
                title_memcard_state[0] = TITLE_CARD_CHECK_SPACE;
            }
        }
        break;
    case TITLE_CARD_CHECK_SPACE:
        if (memcard_is_card_available(0) == 0) {
            title_memcard_state[0] = TITLE_CARD_NO_CARD;
        } else if (memcard_is_card_available(0) != 0) {
            memcard_read_space_info(0);
            memcard_get_space_info(MEMCARD_FILE_GAME, &title_memcard_has_file, &title_memcard_free_blocks, &title_memcard_free_files);
            if (title_memcard_has_file != 0) {
                title_memcard_state[0] = TITLE_CARD_LOAD;
            } else if (title_memcard_free_blocks >= 4 && title_memcard_free_files > 0) {
                title_memcard_state[0] = TITLE_CARD_NEW_FILE;
            } else {
                title_memcard_state[0] = TITLE_CARD_NO_SPACE;
            }
        }
        break;
    case TITLE_CARD_CARD_DAMAGED:
        title_memcard_yes_no_cursor = 1;
        title_memcard_mount_tries = 0;
        title_memcard_state[0] = TITLE_CARD_ASK_CARD_DAMAGED;
        break;
    case TITLE_CARD_ASK_CARD_DAMAGED:
        if (memcard_get_busy_slots() != 0) {
            break;
        }
        if (memcard_is_card_inserted(0) == 0) {
            title_memcard_state[0] = TITLE_CARD_RETRY;
            break;
        }
        draw_window();
#if VERSION == VERSION_JPN
        draw_message(title_msg_damaged[main_language]);
#else
        if (CARD_RESULT == -13 || CARD_RESULT == -6) {
            draw_message(title_msg_corrupted[main_language]);
        } else {
            draw_message(title_msg_damaged[main_language]);
        }
#endif
        draw_line(title_msg_cannot_load[main_language], 240.0f);
        ASK_YES_NO(&title_memcard_yes_no_cursor);
        move_yes_no(&title_memcard_yes_no_cursor);
        if (PAD_PRESSED(PAD_A)) {
            if (title_memcard_yes_no_cursor == 0) {
                sound_se_play(SE_DIALOG_DECIDE);
                title_memcard_state[0] = TITLE_CARD_NOT_LOADED;
                memcard_reset_game_data();
                game_progress_init();
            } else {
                sound_se_play(SE_DIALOG_CANCEL);
                title_memcard_state[0] = TITLE_CARD_RETRY;
            }
        }
        break;
    case TITLE_CARD_WRONG_DEVICE:
        title_memcard_yes_no_cursor = 1;
        title_memcard_state[0] = TITLE_CARD_ASK_WRONG_DEVICE;
        break;
    case TITLE_CARD_ASK_WRONG_DEVICE:
        if (memcard_get_busy_slots() != 0) {
            break;
        }
        draw_window();
        draw_message(title_msg_wrong_device[main_language]);
#if VERSION == VERSION_JPN
        draw_line(title_msg_cannot_load[main_language], 240.0f);
        ASK_YES_NO(&title_memcard_yes_no_cursor);
        move_yes_no(&title_memcard_yes_no_cursor);
        if (PAD_PRESSED(PAD_A)) {
            if (title_memcard_yes_no_cursor == 0) {
                sound_se_play(SE_DIALOG_DECIDE);
                title_memcard_state[0] = TITLE_CARD_NOT_LOADED;
                memcard_reset_game_data();
                game_progress_init();
            } else {
                sound_se_play(SE_DIALOG_CANCEL);
                title_memcard_state[0] = TITLE_CARD_RETRY;
            }
        }
#else
        draw_line(title_msg_continue_retry[main_language], 280.0f);
        if (PAD_PRESSED(PAD_A)) {
            sound_se_play(SE_DIALOG_DECIDE);
            title_memcard_state[0] = TITLE_CARD_NOT_LOADED;
            memcard_reset_game_data();
            game_progress_init();
        } else if (PAD_PRESSED(PAD_Y)) {
            sound_se_play(SE_DIALOG_CANCEL);
            title_memcard_state[0] = TITLE_CARD_RETRY;
        }
#endif
        break;
    case TITLE_CARD_NO_CARD:
        if (memcard_get_busy_slots() != 0) {
            break;
        }
        title_memcard_yes_no_cursor = 1;
        title_memcard_state[0] = TITLE_CARD_ASK_NO_CARD;
        break;
    case TITLE_CARD_ASK_NO_CARD:
        if (memcard_get_busy_slots() != 0) {
            break;
        }
        draw_window();
        draw_message(title_msg_no_card[main_language]);
        draw_line(title_msg_cannot_load[main_language], 240.0f);
        ASK_YES_NO(&title_memcard_yes_no_cursor);
        move_yes_no(&title_memcard_yes_no_cursor);
        if (PAD_PRESSED(PAD_A)) {
            if (title_memcard_yes_no_cursor == 0) {
                sound_se_play(SE_DIALOG_DECIDE);
                title_memcard_state[0] = TITLE_CARD_NOT_LOADED;
                memcard_reset_game_data();
                game_progress_init();
            } else {
                sound_se_play(SE_DIALOG_CANCEL);
                title_memcard_state[0] = TITLE_CARD_RETRY;
            }
        }
        break;
    case TITLE_CARD_NOT_LOADED:
        draw_window();
        draw_line(title_msg_load_failed[main_language], 210.0f);
        draw_line(title_msg_press_a[main_language], 320.0f);
        if (PAD_PRESSED(PAD_A)) {
            sound_se_play(SE_DIALOG_DECIDE);
            title_memcard_state[0] = TITLE_CARD_CHECK_LAST_SLOT;
        }
        break;
    case TITLE_CARD_CHECK_FILE:
        if (memcard_get_busy_slots() != 0) {
            break;
        }
        title_memcard_state[0] = TITLE_CARD_CHECKING_FILE;
        break;
    case TITLE_CARD_CHECKING_FILE:
        if (memcard_get_busy_slots() != 0) {
            break;
        }
        if (title_memcard_has_file != 0) {
            title_memcard_state[0] = TITLE_CARD_LOAD;
        } else {
            title_memcard_state[0] = TITLE_CARD_NO_FILE;
        }
        break;
    case TITLE_CARD_LOAD:
        if (memcard_get_busy_slots() != 0) {
            break;
        }
        request.file_type = MEMCARD_FILE_GAME;
        request.flags = CARD_OVERWRITE | CARD_MAY_BE_MISSING;
        request.buffer = &memcard_game_data;
        memcard_start_request(CARD_MODE_LOAD, CARD_SLOT_A, &request);
        title_memcard_state[0] = TITLE_CARD_LOADING;
        break;
    case TITLE_CARD_LOADING:
        if (memcard_get_busy_slots() != 0) {
            break;
        }
        ret = CARD_RESULT = memcard_get_result();
        if (ret != 0) {
            title_memcard_state[0] = TITLE_CARD_START;
        } else if (ret == 0) {
            memcard_apply_game_data();
            title_memcard_state[0] = TITLE_CARD_CHECK_LAST_SLOT;
        } else {
            title_memcard_state[0] = TITLE_CARD_CHECK_LAST_SLOT;
        }
        break;
    case TITLE_CARD_NO_FILE:
        if (memcard_get_busy_slots() != 0) {
            break;
        }
        title_memcard_state[0] = TITLE_CARD_CHECK_ROOM;
        break;
    case TITLE_CARD_CHECK_ROOM:
        if (memcard_get_busy_slots() != 0) {
            break;
        }
        if (title_memcard_free_blocks >= 4 && title_memcard_free_files > 0) {
            title_memcard_state[0] = TITLE_CARD_NEW_FILE;
        } else {
            title_memcard_state[0] = TITLE_CARD_NO_SPACE;
        }
        break;
    case TITLE_CARD_NEW_FILE:
        if (memcard_get_busy_slots() != 0) {
            break;
        }
        title_memcard_yes_no_cursor = 0;
        title_memcard_state[0] = TITLE_CARD_ASK_NEW_FILE;
        break;
    case TITLE_CARD_ASK_NEW_FILE:
        if (memcard_get_busy_slots() != 0) {
            break;
        }
        if (memcard_is_card_inserted(0) == 0) {
            title_memcard_state[0] = TITLE_CARD_RETRY;
            break;
        }
        draw_window();
        sprintf(message, title_msg_free_blocks[main_language], title_memcard_free_blocks);
        draw_message(message);
        draw_line(title_msg_no_file[main_language], 240.0f);
        ASK_YES_NO(&title_memcard_yes_no_cursor);
        move_yes_no(&title_memcard_yes_no_cursor);
        if (PAD_PRESSED(PAD_A)) {
            if (title_memcard_yes_no_cursor == 0) {
                title_memcard_message_timer = 60;
                title_memcard_state[0] = TITLE_CARD_ENTER_NAME_MESSAGE;
                sound_se_play(SE_DIALOG_DECIDE);
            } else {
                title_memcard_state[0] = TITLE_CARD_NEW_FILE_REFUSED;
                sound_se_play(SE_DIALOG_CANCEL);
            }
        }
        break;
    case TITLE_CARD_ENTER_NAME_MESSAGE:
        if (memcard_get_busy_slots() != 0) {
            break;
        }
        draw_window();
        draw_line(title_msg_enter_name[main_language], 240.0f);
        if (title_memcard_message_timer-- < 0) {
            title_memcard_state[0] = TITLE_CARD_OPEN_NAME_ENTRY;
        }
        break;
    case TITLE_CARD_CARD_REMOVED:
        if (memcard_get_busy_slots() != 0) {
            break;
        }
        draw_window();
        draw_line(title_msg_card_removed[main_language], 240.0f);
        if (title_memcard_message_timer-- < 0) {
            title_memcard_state[0] = TITLE_CARD_START;
        }
        break;
    case TITLE_CARD_OPEN_NAME_ENTRY:
        title_name_entry_init(title_main_event_manager, title_event_manager, race_select.port);
        title_memcard_yes_no_cursor = 1;
        title_memcard_state[0] = TITLE_CARD_NAME_ENTRY;
        break;
    case TITLE_CARD_NAME_ENTRY:
        if (memcard_get_busy_slots() != 0) {
            break;
        }
        if (memcard_is_card_inserted(0) == 0) {
            title_name_entry_exit();
            title_memcard_message_timer = 120;
            title_memcard_state[0] = TITLE_CARD_CARD_REMOVED;
        } else if (title_name_entry_update() != 0) {
                move_yes_no(&title_memcard_yes_no_cursor);
            if (PAD_PRESSED(PAD_B)) {
                title_memcard_yes_no_cursor = 1;
                sound_se_play(SE_DIALOG_MOVE);
            }
            if (PAD_PRESSED(PAD_A) || PAD_PRESSED(PAD_B)) {
                if (title_memcard_yes_no_cursor == 0) {
                    title_name_entry_get_name((char *)title_entered_name);
                    title_name_entry_exit();
                    title_memcard_state[0] = TITLE_CARD_SAVE_NEW_FILE;
                } else {
                    title_name_entry_resume();
                }
            }
            sprite_draw_buffer();
            font_begin_text_bounds();
            font_set_furigana_markup(1);
            font_set_furigana_offset_y(1.5f);
            font_reset();
            font_set_scale(0.75f, 0.75f);
            font_set_z(0.09f - 0.07f);
            font_set_align(TEXT_CENTER | TEXT_MIDDLE);
            font_set_pos(320.0f, 220.0f);
            font_set_spacing(-1.0f, 8.0f);
#if VERSION != VERSION_JPN
            if (main_language != LANGUAGE_JAPANESE) {
                font_enable_flags(FONT_PROPORTIONAL);
                font_set_space_scale(0.5f);
                font_set_spacing(-1.0f, 4.0f);
            }
#endif
            font_print(title_msg_register_name[main_language]);
            font_set_furigana_markup(0);
            font_set_furigana_offset_y(0.0f);
            DRAW_YES_NO(&title_memcard_yes_no_cursor, 0.09f - 0.07f);
            {
                GXColor color = { 255, 255, 255, 255 };
                font_draw_window_at_z(color, 0.1f - 0.07f, 40.0f);
            }
        }
        break;
    case TITLE_CARD_SAVE_NEW_FILE:
        if (memcard_get_busy_slots() != 0) {
            break;
        }
#if VERSION != VERSION_JPN
        OSReport("@#$@#$@$  %s\n", title_entered_name);
#endif
        if (main_language != LANGUAGE_JAPANESE) {
            strcpy(text, (char *)title_entered_name);
            src = (u8 *)text;
            dst = title_entered_name;
            while (*src != 0) {
                if (IS_ONE_BYTE(*src)) {
                    *dst = *src;
                    src++;
                    dst++;
                } else {
                    cp = title_find_half_width_char(src);
                    if (cp != 0) {
                        *dst = *cp;
                        dst++;
                    }
                    src += 2;
                }
            }
            *dst = 0;
        }
#if VERSION != VERSION_JPN
        OSReport("@#$@#$@$  %s\n", title_entered_name);
#endif
        if (title_entered_name[0] == 0) {
            sprintf((char *)title_entered_name, "\x83G\x83t\x83[\x83\x8D");
        }
        strcpy(memcard_game_data.name, (char *)title_entered_name);
        sync_game_progress_save();
        memcard_make_file_comment(1, card_name);
        card_name[8] = ' ';
        card_name[9] = '\0';
        strcat(card_name, (char *)title_entered_name);
        memcard_set_game_comment(card_name);
        memcard_race_settings->timestamp = memcard_make_timestamp();
        request.file_type = MEMCARD_FILE_GAME;
        request.comment = card_name;
        request.buffer = &memcard_game_data;
        request.flags = CARD_OVERWRITE_KEPT | CARD_BECOMES_GAME_CARD;
        memcard_start_request(CARD_MODE_SAVE, CARD_SLOT_A, &request);
        title_memcard_state[0] = TITLE_CARD_SAVING_NEW_FILE;
        break;
    case TITLE_CARD_SAVING_NEW_FILE:
        if (memcard_get_busy_slots() != 0) {
            break;
        }
        ret = memcard_get_result();
        if (ret == 0) {
            memcard_apply_game_data();
            title_memcard_state[0] = TITLE_CARD_CHECK_LAST_SLOT;
        } else {
            title_memcard_state[0] = TITLE_CARD_START;
        }
        break;
    case TITLE_CARD_NEW_FILE_REFUSED:
        if (memcard_get_busy_slots() != 0) {
            break;
        }
        title_memcard_yes_no_cursor = 1;
        title_memcard_state[0] = TITLE_CARD_ASK_WITHOUT_FILE;
        break;
    case TITLE_CARD_ASK_WITHOUT_FILE:
        if (memcard_get_busy_slots() != 0) {
            break;
        }
        draw_window();
        draw_message(title_msg_not_saved[main_language]);
        draw_line(title_msg_cannot_save[main_language], 240.0f);
        ASK_YES_NO(&title_memcard_yes_no_cursor);
        move_yes_no(&title_memcard_yes_no_cursor);
        if (PAD_PRESSED(PAD_A)) {
            if (title_memcard_yes_no_cursor == 0) {
                title_memcard_state[0] = TITLE_CARD_WITHOUT_FILE;
                memcard_reset_game_data();
                game_progress_init();
                sound_se_play(SE_DIALOG_DECIDE);
            } else {
                title_memcard_state[0] = TITLE_CARD_RETRY;
                sound_se_play(SE_DIALOG_CANCEL);
            }
        }
        break;
    case TITLE_CARD_WITHOUT_FILE:
        if (memcard_get_busy_slots() != 0) {
            break;
        }
        draw_window();
        draw_line(title_msg_load_failed[main_language], 210.0f);
        draw_line(title_msg_press_a[main_language], 320.0f);
        if (PAD_PRESSED(PAD_A)) {
            title_memcard_state[0] = TITLE_CARD_CHECK_LAST_SLOT;
            sound_se_play(SE_DIALOG_DECIDE);
        }
        break;
    case TITLE_CARD_NO_SPACE:
        if (memcard_get_busy_slots() != 0) {
            break;
        }
        title_memcard_yes_no_cursor = 1;
        title_memcard_state[0] = TITLE_CARD_ASK_NO_SPACE;
        break;
    case TITLE_CARD_ASK_NO_SPACE:
        if (memcard_get_busy_slots() != 0) {
            break;
        }
#if VERSION == VERSION_JPN
        draw_window();
        draw_message(title_msg_no_space[main_language]);
        draw_line(title_msg_cannot_save[main_language], 240.0f);
        ask_yes_no(&title_memcard_yes_no_cursor);
#else
        draw_large_window();
        draw_message(title_msg_no_space[main_language]);
        draw_line(title_msg_cannot_save[main_language], 345.0f);
        title_draw_yes_no_at(400, &title_memcard_yes_no_cursor, 0.07f);
#endif
        move_yes_no(&title_memcard_yes_no_cursor);
        if (PAD_PRESSED(PAD_A)) {
            if (title_memcard_yes_no_cursor == 0) {
                title_memcard_state[0] = TITLE_CARD_NO_SPACE_NOT_SAVED;
                memcard_reset_game_data();
                game_progress_init();
                sound_se_play(SE_DIALOG_DECIDE);
            } else {
                title_memcard_state[0] = TITLE_CARD_RETRY;
                sound_se_play(SE_DIALOG_CANCEL);
            }
        }
        break;
    case TITLE_CARD_NO_SPACE_NOT_SAVED:
        if (memcard_get_busy_slots() != 0) {
            break;
        }
        draw_window();
        draw_line(title_msg_save_failed[main_language], 210.0f);
        draw_line(title_msg_press_a[main_language], 320.0f);
        if (PAD_PRESSED(PAD_A)) {
            title_memcard_state[0] = TITLE_CARD_CHECK_LAST_SLOT;
            sound_se_play(SE_DIALOG_DECIDE);
        }
        break;
    case TITLE_CARD_RETRY:
        if (memcard_get_busy_slots() != 0) {
            break;
        }
        title_memcard_state[0] = TITLE_CARD_ASK_INSERT_CARD;
        break;
    case TITLE_CARD_ASK_INSERT_CARD:
        if (memcard_get_busy_slots() != 0) {
            break;
        }
        draw_window();
        draw_message(title_msg_insert_card[main_language]);
        draw_line(title_msg_press_when_ready[main_language], 260.0f);
        if (PAD_PRESSED(PAD_A)) {
            title_memcard_state[0] = TITLE_CARD_START;
            sound_se_play(SE_DIALOG_DECIDE);
        } else if (PAD_PRESSED(PAD_B)) {
            title_memcard_message_timer = 60;
            title_memcard_state[0] = TITLE_CARD_CANCELLED;
            sound_se_play(SE_DIALOG_CANCEL);
        }
        break;
    case TITLE_CARD_CANCELLED:
        draw_window();
        draw_line(title_msg_cancelled[main_language], 240.0f);
        if (title_memcard_message_timer-- < 0) {
            title_memcard_state[0] = TITLE_CARD_CANCELLED_NOT_LOADED;
            memcard_reset_game_data();
            game_progress_init();
        }
        break;
    case TITLE_CARD_CANCELLED_NOT_LOADED:
        if (memcard_get_busy_slots() != 0) {
            break;
        }
        draw_window();
        draw_line(title_msg_load_failed[main_language], 210.0f);
        draw_line(title_msg_press_a[main_language], 320.0f);
        if (PAD_PRESSED(PAD_A)) {
            title_memcard_state[0] = TITLE_CARD_CHECK_LAST_SLOT;
            sound_se_play(SE_DIALOG_DECIDE);
        }
        break;
    case TITLE_CARD_CHECK_LAST_SLOT:
        if (memcard_read_last_slot_space_info() != 0) {
            title_memcard_state[0] = TITLE_CARD_SPACE_WARNING;
        } else {
            title_memcard_state[0] = TITLE_CARD_DONE;
        }
        break;
    case TITLE_CARD_SPACE_WARNING:
        if (memcard_draw_space_warning(0) != 0) {
            title_memcard_state[0] = TITLE_CARD_DONE;
        }
        break;
    case TITLE_CARD_DONE:
        title_memcard_state[0] = TITLE_CARD_DONE_WAIT;
        break;
    case TITLE_CARD_DONE_WAIT:
        title_memcard_state[0] = TITLE_CARD_LEAVE;
        break;
    case TITLE_CARD_LEAVE:
        title_start_movie_or_demo();
        break;
    }
    sprite_set_offset(0, 0);
    sprite_set_alpha_scale(1.0f);
}

void title_memcard_exit(void) {
}

void title_operation_init(void) {
    if (title_is_fading_to_menu == 0) {
        title_scene_is_ending = 0;
        operation_init();
        if (title_light_buf != 0) {
            alloc_free_to_heap(__OSCurrHeap, title_light_buf, "title.c", VERSION_SELECT(3359, 3479, 3187));
            title_light_buf = 0;
        }
        title_light_buf = alloc_from_heap(__OSCurrHeap, light_calc_buf_size(32, 32, 64), "title.c", VERSION_SELECT(3362, 3482, 3190));
        light_init_buf(title_light_buf);
        event_set_manager(title_event_manager);
        title_light_event = event_set("LightMain", LightMain, title_light_buf, 2);
    }
}

void title_operation_main(void) {
    if (title_is_fading_to_menu != 0) {
        game_run_frame();
        return;
    }
    if (title_scene_is_ending != 0) {
        if (game_run_frame() != 0) {
            if (title_demo_is_start_pressed != 0) {
                title_leaves_attract_loop = 1;
                title_demo_is_start_pressed = 0;
                return;
            }
            mode_next_submode = SMD_TITLE_RANKING;
        }
        return;
    }
    draw_copyright();
    draw_press_start();
    operation_update();
}

void title_operation_exit(void) {
    event_set_manager(title_event_manager);
    if (title_light_event != 0) {
        event_remove(title_light_event);
        title_light_event = 0;
    }
    if (title_light_buf != 0) {
        alloc_free_to_heap(__OSCurrHeap, title_light_buf, "title.c", VERSION_SELECT(3405, 3525, 3233));
        title_light_buf = 0;
    }
    ghost_title_exit_count++;
    if (title_is_fading_to_menu == 0) {
        operation_exit();
    }
}

void title_rating_init(void) {
}

void title_rating_main(void) {
}

void title_rating_exit(void) {
}

void title_card_init(void) {
    if (title_is_fading_to_menu == 0) {
        title_scene_is_ending = 0;
        license_card_init();
        if (title_light_buf != 0) {
            alloc_free_to_heap(__OSCurrHeap, title_light_buf, "title.c", VERSION_SELECT(3506, 3626, 3334));
            title_light_buf = 0;
        }
        title_light_buf = alloc_from_heap(__OSCurrHeap, light_calc_buf_size(32, 32, 64), "title.c", VERSION_SELECT(3509, 3629, 3337));
        light_init_buf(title_light_buf);
        event_set_manager(title_event_manager);
        title_light_event = event_set("LightMain", LightMain, title_light_buf, 2);
        title_license_card_disp_event = event_set("OperationCardDisp", OperationCardDisp, 0, 0x1C);
    }
}

void title_card_main(void) {
    if (title_is_fading_to_menu != 0) {
        game_run_frame();
        return;
    }
    if (title_scene_is_ending != 0) {
        if (game_run_frame() != 0) {
            if (title_demo_is_start_pressed != 0) {
                title_leaves_attract_loop = 1;
                title_demo_is_start_pressed = 0;
                return;
            }
            mode_next_submode = SMD_TITLE_RANKING;
        }
        return;
    }
    draw_copyright();
    draw_press_start();
    license_card_update();
}

void title_card_exit(void) {
    event_set_manager(title_event_manager);
    if (title_license_card_disp_event != 0) {
        event_remove(title_license_card_disp_event);
        title_license_card_disp_event = 0;
    }
    if (title_light_event != 0) {
        event_remove(title_light_event);
        title_light_event = 0;
    }
    if (title_light_buf != 0) {
        alloc_free_to_heap(__OSCurrHeap, title_light_buf, "title.c", VERSION_SELECT(3560, 3680, 3388));
        title_light_buf = 0;
    }
    ghost_title_exit_count++;
    if (title_is_fading_to_menu == 0) {
        license_card_exit();
    }
}

void title_ranking_init(void) {
    if (title_is_fading_to_menu == 0) {
        title_scene_is_ending = 0;
        title_ranking_screen_init();
    }
}

void title_ranking_main(void) {
    if (title_is_fading_to_menu != 0) {
        game_run_frame();
        return;
    }
    if (title_scene_is_ending != 0) {
        if (game_run_frame() != 0) {
            if (title_demo_is_start_pressed != 0) {
                title_leaves_attract_loop = 1;
                title_demo_is_start_pressed = 0;
                return;
            }
            mode_next_submode = SMD_TITLE_LOGO;
        }
        return;
    }
    draw_copyright();
    draw_press_start();
    title_ranking_screen_update();
}

void title_ranking_exit(void) {
    if (title_is_fading_to_menu == 0) {
        title_ranking_screen_exit();
    }
}

/* Two-byte (Shift-JIS) character tables and the ASCII characters they stand for. */
#if VERSION == VERSION_PAL
/* The letter tables take the accented letters of the selected language as well. */
static char title_wide_upper_english[] = "\202`\202a\202b\202c\202d\202e\202f\202g\202h\202i\202j\202k\202l\202m\202n\202o\202p\202q\202r\202s\202t\202u\202v\202w\202x\202y\201\347\201\350";
static char title_wide_lower_english[] = "\202\201\202\202\202\203\202\204\202\205\202\206\202\207\202\210\202\211\202\212\202\213\202\214\202\215\202\216\202\217\202\220\202\221\202\222\202\223\202\224\202\225\202\226\202\227\202\230\202\231\202\232\201\347\201\350";
static char title_upper_english[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ  ";
static char title_lower_english[] = "abcdefghijklmnopqrstuvwxyz  ";
static char title_wide_upper_german[] = "\202`\202a\202b\202c\202d\202e\202f\202g\202h\202i\202j\202k\202l\202m\202n\202o\202p\202q\202r\202s\202t\202u\202v\202w\202x\202y\206\304\206\326\206\334\201\347\201\350";
static char title_wide_lower_german[] = "\202\201\202\202\202\203\202\204\202\205\202\206\202\207\202\210\202\211\202\212\202\213\202\214\202\215\202\216\202\217\202\220\202\221\202\222\202\223\202\224\202\225\202\226\202\227\202\230\202\231\202\232\206\337\206\344\206\366\206\374\201\347\201\350";
static char title_upper_german[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ\304\326\334  ";
static char title_lower_german[] = "abcdefghijklmnopqrstuvwxyz\337\344\366\374  ";
static char title_wide_upper_french[] = "\202`\202a\202b\202c\202d\202e\202f\202g\202h\202i\202j\202k\202l\202m\202n\202o\202p\202q\202r\202s\202t\202u\202v\202w\202x\202y\206\302\206\300\206\304\206\307\206\311\206\310\206\312\206\313\206\316\206\317\206\324\206\275\206\326\206\331\206\333\206\334\201\347\201\350";
static char title_wide_lower_french[] = "\202\201\202\202\202\203\202\204\202\205\202\206\202\207\202\210\202\211\202\212\202\213\202\214\202\215\202\216\202\217\202\220\202\221\202\222\202\223\202\224\202\225\202\226\202\227\202\230\202\231\202\232\206\342\206\340\206\344\206\347\206\351\206\350\206\352\206\353\206\356\206\357\206\364\206\276\206\366\206\371\206\373\206\374\201\347\201\350";
static char title_upper_french[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ\302\300\304\307\311\310\312\313\316\317\324\275\326\331\333\334  ";
static char title_lower_french[] = "abcdefghijklmnopqrstuvwxyz\342\340\344\347\351\350\352\353\356\357\364\276\366\371\373\374  ";
static char title_wide_upper_spanish[] = "\202`\202a\202b\202c\202d\202e\202f\202g\202h\202i\202j\202k\202l\202m\202n\202o\202p\202q\202r\202s\202t\202u\202v\202w\202x\202y\206\301\206\311\206\315\206\321\206\323\206\332\206\334\201\347\201\350";
static char title_wide_lower_spanish[] = "\202\201\202\202\202\203\202\204\202\205\202\206\202\207\202\210\202\211\202\212\202\213\202\214\202\215\202\216\202\217\202\220\202\221\202\222\202\223\202\224\202\225\202\226\202\227\202\230\202\231\202\232\206\341\206\351\206\355\206\361\206\363\206\372\206\374\201\347\201\350";
static char title_upper_spanish[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ\301\311\315\321\323\332\334  ";
static char title_lower_spanish[] = "abcdefghijklmnopqrstuvwxyz\341\351\355\361\363\372\374  ";
static char title_wide_upper_italian[] = "\202`\202a\202b\202c\202d\202e\202f\202g\202h\202i\202j\202k\202l\202m\202n\202o\202p\202q\202r\202s\202t\202u\202v\202w\202x\202y\206\300\206\310\206\311\206\314\206\322\206\331\201\347\201\350";
static char title_wide_lower_italian[] = "\202\201\202\202\202\203\202\204\202\205\202\206\202\207\202\210\202\211\202\212\202\213\202\214\202\215\202\216\202\217\202\220\202\221\202\222\202\223\202\224\202\225\202\226\202\227\202\230\202\231\202\232\206\340\206\350\206\351\206\354\206\362\206\371\201\347\201\350";
static char title_upper_italian[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ\300\310\311\314\322\331  ";
static char title_lower_italian[] = "abcdefghijklmnopqrstuvwxyz\340\350\351\354\362\371  ";
static char title_wide_signs[] = "\x81" "C\x81" "D\x81H\x81I\x81{\x81|\x81^\x81_\x81\x81\x81\x83\x81\x84\x81" "F\x81G\x81L\x81M\x81O\x81Q\x81" "b\x81i\x81j\x81m\x81n\x81o\x81p\x81\x90\x81\x93\x81\x94\x81\x95\x81\x96\x81\x97\x81@";
static char title_wide_digits[] = "\x82O\x82P\x82Q\x82R\x82S\x82T\x82U\x82V\x82W\x82X";
static char title_signs[] = ",.?!+-/\\=<>:;'`^_|()[]{}$%#&*@  ";
static char title_digits[] = "0123456789";
#else
static char title_wide_upper[] = "\x82`\x82" "a\x82" "b\x82" "c\x82" "d\x82" "e\x82" "f\x82g\x82h\x82i\x82j\x82k\x82l\x82m\x82n\x82o\x82p\x82q\x82r\x82s\x82t\x82u\x82v\x82w\x82x\x82y";
static char title_wide_lower[] = "\x82\x81\x82\x82\x82\x83\x82\x84\x82\x85\x82\x86\x82\x87\x82\x88\x82\x89\x82\x8A\x82\x8B\x82\x8C\x82\x8D\x82\x8E\x82\x8F\x82\x90\x82\x91\x82\x92\x82\x93\x82\x94\x82\x95\x82\x96\x82\x97\x82\x98\x82\x99\x82\x9A";
#if VERSION == VERSION_JPN
static char title_wide_signs[] = "\x81" "C\x81" "D\x81H\x81I\x81{\x81|\x81^\x81_\x81\x81\x81\x83\x81\x84\x81" "F\x81G\x81L\x81M\x81O\x81Q\x81" "b\x81i\x81j\x81m\x81n\x81o\x81p\x81\x90\x81\x93\x81\x94\x81\x95\x81\x96\x81\x97\201\347\201\350";
#else
static char title_wide_signs[] = "\x81" "C\x81" "D\x81H\x81I\x81{\x81|\x81^\x81_\x81\x81\x81\x83\x81\x84\x81" "F\x81G\x81L\x81M\x81O\x81Q\x81" "b\x81i\x81j\x81m\x81n\x81o\x81p\x81\x90\x81\x93\x81\x94\x81\x95\x81\x96\x81\x97\x81@";
#endif
static char title_wide_digits[] = "\x82O\x82P\x82Q\x82R\x82S\x82T\x82U\x82V\x82W\x82X";
static char title_upper[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
static char title_lower[] = "abcdefghijklmnopqrstuvwxyz";
#if VERSION == VERSION_JPN
static char title_signs[] = ",.?!+-/\\=<>:;'`^_|()[]{}$%#&*@";
#else
static char title_signs[] = ",.?!+-/\\=<>:;'`^_|()[]{}$%#&*@  ";
#endif
static char title_digits[] = "0123456789";
#endif

#define FIND_CODE(key, codes, size, chars)                                       \
    for (i = 0; i < (size); i += 2) {                                            \
        if ((key)[0] == (u8)(codes)[i] && (key)[1] == (u8)(codes)[i + 1]) {      \
            return (u8 *)&(chars)[i / 2];                                        \
        }                                                                        \
    }

/* The ASCII character for a two-byte one, or 0. */
u8 *title_find_half_width_char(u8 *key) {
    s32 i;
#if VERSION == VERSION_PAL
    s32 upper_size;
    s32 lower_size;

    switch (main_language) {
    case LANGUAGE_ENGLISH:
    default:
        title_wide_upper = title_wide_upper_english;
        title_wide_lower = title_wide_lower_english;
        title_upper = title_upper_english;
        title_lower = title_lower_english;
        upper_size = sizeof(title_wide_upper_english);
        lower_size = sizeof(title_wide_lower_english);
        break;
    case LANGUAGE_GERMAN:
        title_wide_upper = title_wide_upper_german;
        title_wide_lower = title_wide_lower_german;
        title_upper = title_upper_german;
        title_lower = title_lower_german;
        upper_size = sizeof(title_wide_upper_german);
        lower_size = sizeof(title_wide_lower_german);
        break;
    case LANGUAGE_FRENCH:
        title_wide_upper = title_wide_upper_french;
        title_wide_lower = title_wide_lower_french;
        title_upper = title_upper_french;
        title_lower = title_lower_french;
        upper_size = sizeof(title_wide_upper_french);
        lower_size = sizeof(title_wide_lower_french);
        break;
    case LANGUAGE_SPANISH:
        title_wide_upper = title_wide_upper_spanish;
        title_wide_lower = title_wide_lower_spanish;
        title_upper = title_upper_spanish;
        title_lower = title_lower_spanish;
        upper_size = sizeof(title_wide_upper_spanish);
        lower_size = sizeof(title_wide_lower_spanish);
        break;
    case LANGUAGE_ITALIAN:
        title_wide_upper = title_wide_upper_italian;
        title_wide_lower = title_wide_lower_italian;
        title_upper = title_upper_italian;
        title_lower = title_lower_italian;
        upper_size = sizeof(title_wide_upper_italian);
        lower_size = sizeof(title_wide_lower_italian);
        break;
    }

    FIND_CODE(key, title_wide_upper, upper_size, title_upper)
    FIND_CODE(key, title_wide_lower, lower_size, title_lower)
#else
    FIND_CODE(key, title_wide_upper, sizeof(title_wide_upper), title_upper)
    FIND_CODE(key, title_wide_lower, sizeof(title_wide_lower), title_lower)
#endif
    FIND_CODE(key, title_wide_signs, sizeof(title_wide_signs), title_signs)
    FIND_CODE(key, title_wide_digits, sizeof(title_wide_digits), title_digits)
    return 0;
}

void title_movie_init(void) {
    movie_display.language = main_language;
    movie_display.furigana = 1;
    movie_display.background = 0;
    movie_display.kind = MOVIE_KIND_MOVIE;
    movie_display.width = 640;
    movie_display.height = 336;
    movie_display.x = 0;
    movie_display.y = 0;
    movie_display.scale_x = 1.0f;
    movie_display.scale_y = 1.0f;
    movie_display.skip_mask = MOVIE_SKIP_A | MOVIE_SKIP_B | MOVIE_SKIP_START;
    movie_display.logo = 0;
    movie_display.pad_port = -1;
    movie_display.volume = -1;
    movie_display.skipped = 0;

    if (movie_display.opening == 2) {
        strcpy(movie_script_commands[0], "movie/story00");
    } else {
        strcpy(movie_script_commands[0], "movie/story01A");
    }
    strcpy(movie_script_commands[1], "end");

    movie_display.skip_mask = MOVIE_SKIP_START;
    movie_display.logo = 1;
    movie_display.pad_port = 0;
    mode_next = MD_MOVIE;
}

void title_movie_main(void) {
}

void title_movie_exit(void) {
}
