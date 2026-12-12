#include "types.h"
#include "ppc_intrinsics.h"
#include "game/pad.h"
#include "rel/main_rel/heap.h"
#include "rel/main_rel/task.h"
#include "dolphin/gx/GXStruct.h"
#include "game/vec3.h"
#include "version.h"

/* The message tables hold English, German, French, Spanish, Italian and Japanese; the other releases leave the four European columns empty. */
#if VERSION == VERSION_PAL
#define CUSTOMIZE_EURO(de, fr, es, it) de, fr, es, it
#else
#define CUSTOMIZE_EURO(de, fr, es, it) "", "", "", ""
#endif
/* The Japanese release leaves the English column empty too. */
#if VERSION == VERSION_JPN
#define CUSTOMIZE_EN(en) ""
#define CUSTOMIZE_LOCAL static inline
#define CUSTOMIZE_CONFIRM_PANEL() customize_save_panel()
#define CUSTOMIZE_CONFIRM_Y 320.0f
#define CUSTOMIZE_CONFIRM_SCALE
#else
#define CUSTOMIZE_EN(en) en
#define CUSTOMIZE_LOCAL
#define CUSTOMIZE_CONFIRM_PANEL() fn_3_12D4()
#define CUSTOMIZE_CONFIRM_Y 320.0f
#define CUSTOMIZE_CONFIRM_SCALE fn_1_4954C(0.08f);
#endif

/* ---- other TUs (prototypes from their definitions) ---- */
void fn_3_1308C(u32 *, void *, void *); /* rel/customize/emblem.c */
void fn_3_11F60(void *, void *); /* rel/customize/emb_paste_editor.c */
void fn_1_A0680(void); /* rel/main_rel/sound.c */
void fn_1_3CF0(void *, u32); /* rel/main_rel/_prolog_b.c */
void fn_1_5124(void *, void *); /* rel/main_rel/camera.c */
void fn_80074CF4(f32, f32, f32); /* dol/av/avmaterial.c */
u16 fn_1_A5DB0(void); /* rel/main_rel/prog.c */
u16 fn_1_A5D88(void); /* rel/main_rel/prog.c */
void fn_1_411A4(u32); /* rel/main_rel/game_b.c */
u32 fn_1_7BA08(u16, u16, u16); /* rel/main_rel/light.c */
void fn_1_7BA48(void *); /* rel/main_rel/light.c */
s32 fn_1_465D0(char *, s32); /* rel/main_rel/load.c */
void fn_1_545B8(void); /* rel/main_rel/ord_tbl.c */
void fn_1_7BAF8(void *); /* rel/main_rel/light.c */
void fn_3_11FA0(void); /* rel/customize/emb_paste_editor.c */
void fn_3_130A8(void); /* rel/customize/emblem.c */
void fn_1_3C78(void); /* rel/main_rel/_prolog_b.c */
void fn_1_41A8(void); /* rel/main_rel/_prolog_b.c */
void fn_1_6400(void); /* rel/main_rel/camera.c */
void fn_1_8D168(void *); /* rel/main_rel/car.c */
void fn_1_412A0(u32); /* rel/main_rel/game_b.c */
void fn_1_56298(f32, f32, f32, f32); /* rel/main_rel/objput.c */
void fn_1_A0AA4(void); /* rel/main_rel/sound.c */
s32 fn_1_46DC4(const char *path); /* rel/main_rel/load.c (defined with an s32 parameter) */
void fn_1_53C9C(GXColor *, const char *, f32, f32, f32, f32, f32); /* rel/main_rel/sprite.c */
u8 fn_1_F8C50(s32); /* rel/main_rel/spline_d.c */
void fn_3_2BFB4(void); /* rel/customize/toolkit_b.c */
u32 fn_1_B7F08(void); /* rel/main_rel/memcard.c */
s32 fn_1_F7954(void); /* rel/main_rel/spline_c.c */
void fn_3_23524(void); /* rel/customize/toolkit_b.c */
s16 fn_1_F7B80(void); /* rel/main_rel/spline_d.c */
void fn_80008BA8(void *, void *, u32); /* dol/render/render_util.c */
s16 fn_1_14F118(s16, s16); /* rel/main_rel/sel_static_disp_c.c */
s32 fn_1_F809C(s16); /* rel/main_rel/spline_d.c */
s16 fn_1_14F090(s16, s16); /* rel/main_rel/sel_static_disp_c.c */
s16 fn_1_14F01C(s16); /* rel/main_rel/sel_static_disp_c.c */
u32 fn_1_151BE8(s16, s16); /* rel/main_rel/bg_aur_b.c */
s32 fn_1_8D690(s16); /* rel/main_rel/car.c */
void fn_80008BEC(void *, int, u32); /* dol/render/render_util.c */
void * fn_1_435C(void *); /* rel/main_rel/_prolog_b.c */
void fn_1_8CED0(void *, u16, u16); /* rel/main_rel/car.c */
void fn_1_8D0A4(void *); /* rel/main_rel/car.c */
void fn_1_47F74(s32); /* rel/main_rel/bitmap.c */
void fn_1_F8D5C(s16, void *); /* rel/main_rel/spline_d.c */
int sprintf(char *, const char *, ...); /* dol/printf.c */
void fn_3_2B774(void); /* rel/customize/toolkit_b.c */
void fn_1_4A00(s32, u8, void *); /* rel/main_rel/alloc.c */
void fn_1_A2D84(u32); /* rel/main_rel/sound.c */
void fn_1_407C(void); /* rel/main_rel/_prolog_b.c */
void fn_1_3CC4(void); /* rel/main_rel/_prolog_b.c */
void camera_update(void); /* rel/main_rel/camera.c */
void fn_8006CE1C(f32); /* dol/lg/lg_view.c */
void fn_1_48140(int); /* rel/main_rel/bitmap.c */
char * strcpy(char *, const char *); /* dol/runtime/string.c */
char *strstr(const char *, const char *); /* dol/runtime/string.c */
size_t strlen(const char *); /* dol/runtime/string.c */
char * strncpy(char *, const char *, size_t); /* dol/runtime/string.c */
char * strcat(char *, const char *); /* dol/runtime/string.c */
u32 fn_1_4AEC0(u32); /* rel/main_rel/font.c */
void fn_1_4AEB4(f32); /* rel/main_rel/font.c */
void fn_1_49410(void); /* rel/main_rel/font.c */
void fn_1_4966C(f32, f32); /* rel/main_rel/font.c */
void fn_1_495B0(u32); /* rel/main_rel/font.c */
void fn_1_49590(f32); /* rel/main_rel/font.c */
void fn_1_4955C(f32, f32); /* rel/main_rel/font.c */
void fn_1_4954C(f32); /* rel/main_rel/font.c */
void fn_1_495C8(u8); /* rel/main_rel/font.c */
void fn_1_496FC(f32, f32); /* rel/main_rel/font.c */
void fn_1_4A0D8(const char *); /* rel/main_rel/font.c */
void fn_1_131004(void); /* rel/main_rel/custom_memcard.c */
void fn_1_426C(u32); /* rel/main_rel/_prolog_b.c */
void fn_1_130EE8(void *, void *); /* rel/main_rel/custom_memcard.c */
void fn_3_255DC(void); /* rel/customize/toolkit_b.c */
void fn_3_273F4(void); /* rel/customize/toolkit_b.c */
void fn_3_29508(void); /* rel/customize/toolkit_b.c */
void fn_3_29C94(void); /* rel/customize/toolkit_b.c */
void fn_3_2AAF4(void); /* rel/customize/toolkit_b.c */
void fn_1_A176C(void *, s32); /* rel/main_rel/sound.c */
void fn_3_2C164(void); /* rel/customize/toolkit_b.c */
s16 fn_1_152CB4(s32, s16, s16, void *, s16, s16); /* rel/main_rel/bg_aur_b.c */
u32 fn_1_8D5F0(s16); /* rel/main_rel/car.c */
s32 fn_1_F7BE4(s16); /* rel/main_rel/spline_d.c */
s32 fn_1_152970(s16 *, s16 *, s16, u32, void *, s16, s16); /* rel/main_rel/bg_aur_b.c */
int fn_1_4C10(void); /* rel/main_rel/alloc.c */
void fn_1_1280(u32); /* rel/main_rel/mode.c */
int fn_1_FD324(void *); /* rel/main_rel/bg_cas_c.c */
int fn_1_FD844(void *, void *); /* rel/main_rel/bg_cas_c.c */
void * fn_1_7F254(void *, s16); /* rel/main_rel/car.c */
void fn_1_FD27C(void *, void *); /* rel/main_rel/bg_cas_c.c */
void fn_1_FDC00(void *, void *, f32); /* rel/main_rel/bg_cas_c.c */
void fn_1_7F3AC(void *); /* rel/main_rel/car.c: defined with four parameters, called with one */
void fn_3_11FB4(u8, u8, void *); /* rel/customize/emb_paste_editor.c (defined with a u32) */
f32 fn_1_A6FE8(void); /* rel/main_rel/prog_b.c */
void fn_1_DCE60(void *); /* rel/main_rel/bg_for.c: defined with a second (f32 aspect) parameter; callers pass one */
void fn_1_80F1C(s32, void *); /* rel/main_rel/car.c */
void fn_1_14DBCC(void *); /* rel/main_rel/sel_static_disp_c.c */
void fn_80071718(void *); /* dol/av/avload.c */
void fn_1_80058(s8, void *); /* rel/main_rel/car.c */
s32 fn_1_12A32C(const char *path); /* defined returning void */ /* rel/main_rel/archive.c */
void fn_1_12A2B8(u32); /* rel/main_rel/archive.c */
void fn_1_80C18(void *, void *, s8); /* rel/main_rel/car.c */
void fn_1_12A734(s32); /* rel/main_rel/archive.c */
void fn_1_12A2D0(s32); /* rel/main_rel/archive.c */
void fn_1_7F934(void *); /* rel/main_rel/car.c */
void fn_1_15BB34(void *); /* rel/main_rel/bg_win.c */
s32 fn_8006FDEC(void); /* dol/av/avframe.c */
void fn_1_F7D6C(void); /* rel/main_rel/spline_d.c */
void fn_1_F7E24(void); /* rel/main_rel/spline_d.c */
void fn_1_F7D18(void); /* rel/main_rel/spline_d.c */
void fn_1_F7DC0(void); /* rel/main_rel/spline_d.c */
s32 fn_1_F8A38(u32); /* rel/main_rel/spline_d.c (defined returning u32) */
void fn_1_F8AD4(u32); /* rel/main_rel/spline_d.c */
void fn_1_F8A58(u32); /* rel/main_rel/spline_d.c */
void fn_1_F83F0(s16); /* rel/main_rel/spline_d.c */
void fn_1_F8C74(s32); /* rel/main_rel/spline_d.c */
void fn_1_F8C00(s32); /* rel/main_rel/spline_d.c */
u32 fn_1_15BBC4(void); /* rel/main_rel/bg_win.c (defined returning u16) */
void fn_1_FDFF4(void); /* rel/main_rel/bg_cas_c.c */
void fn_1_FC4E0(void *, int); /* rel/main_rel/bg_cas_c.c */
void fn_1_BC29C(void); /* rel/main_rel/memcard.c */
void fn_1_B9C0C(void); /* rel/main_rel/memcard.c */
u8 fn_1_B7C00(void); /* rel/main_rel/memcard.c */
u8 fn_1_B7CD4(void); /* rel/main_rel/memcard.c */
u32 fn_1_B7C5C(void); /* rel/main_rel/memcard.c */
s16 fn_1_14F014(void); /* rel/main_rel/sel_static_disp_c.c (defined returning int) */
void fn_1_DCED0(void *); /* rel/main_rel/bg_for.c */
void fn_1_F8580(void); /* rel/main_rel/spline_d.c */
void fn_1_14DC68(void *, s16); /* rel/main_rel/sel_static_disp_c.c */
void fn_1_4AE0C(const char*, ...); /* rel/main_rel/font.c */
int fn_1_F8334(s16); /* rel/main_rel/spline_d.c */
u32 fn_1_14D6D8(s16); /* rel/main_rel/sel_static_disp_c.c */
s16 fn_1_14F344(s16); /* rel/main_rel/sel_static_disp_c.c */
void fn_1_14E9E4(s16, void *); /* rel/main_rel/sel_static_disp_c.c (defined with an int index) */
void fn_1_12AB38(void *); /* rel/main_rel/archive.c */
void * fn_1_D3884(void *); /* rel/main_rel/mdlload.c */
void fn_1_12A2C4(u32); /* rel/main_rel/archive.c */
void fn_1_14D994(u8 *, u32, int); /* rel/main_rel/sel_static_disp_c.c */
int memcmp(const void *, const void *, size_t); /* dol/runtime/mem.c */
void fn_1_151BDC(void *); /* rel/main_rel/bg_aur_b.c */
void fn_1_FE5C4(s16, void *, void *, u8); /* rel/main_rel/bg_cas_c.c (defined with u32 pointers) */
void fn_1_4D494(void); /* rel/main_rel/font.c */
void fn_1_49514(GXColor); /* rel/main_rel/font.c */
void fn_1_49528(GXColor); /* rel/main_rel/font.c */
void fn_1_4D4C8(GXColor, f32, f32); /* rel/main_rel/font.c */
void fn_1_53BD8(GXColor *, f32, f32, f32, f32, f32); /* rel/main_rel/sprite.c */
void fn_1_54278(s32, s32); /* rel/main_rel/sprite.c */
void fn_1_5428C(f32); /* rel/main_rel/sprite.c */
int fn_1_B7EC4(int); /* rel/main_rel/memcard.c */
int fn_1_B800C(s32); /* rel/main_rel/memcard.c */
void fn_1_B80F0(s32); /* rel/main_rel/memcard.c */
s32 fn_1_B7C6C(u32); /* rel/main_rel/memcard.c */
s32 fn_1_B8338(s32); /* rel/main_rel/memcard.c */
void fn_1_B8E84(s32, u8 *, s32 *, s32 *); /* rel/main_rel/memcard.c */
void fn_1_131084(void *, s32); /* rel/main_rel/custom_memcard.c */
int fn_1_B7E98(int); /* rel/main_rel/memcard.c */
void fn_1_131050(void *, s32); /* rel/main_rel/custom_memcard.c */
void fn_1_12B4(void); /* rel/main_rel/mode.c */
void fn_1_12FC(void); /* rel/main_rel/mode.c */
void fn_1_1300(void); /* rel/main_rel/mode.c */
void fn_3_11FF0(void); /* rel/customize/emb_paste_editor.c */
void fn_3_12910(void); /* rel/customize/emb_paste_editor.c */
void fn_3_12B14(void); /* rel/customize/emb_paste_editor.c */
void fn_3_1304C(void); /* rel/customize/emb_paste_editor.c */
void fn_3_13050(void); /* rel/customize/emb_paste_editor.c */
void fn_3_13054(void); /* rel/customize/emb_paste_editor.c */
void fn_3_13058(void); /* rel/customize/emb_paste_editor.c */
void fn_3_1305C(void); /* rel/customize/emb_paste_editor.c */
void fn_3_13060(void); /* rel/customize/emb_paste_editor.c */
void fn_3_13064(void); /* rel/customize/emb_paste_editor.c */
void fn_3_13068(void); /* rel/customize/emb_paste_editor.c */
void fn_3_1306C(void); /* rel/customize/emb_paste_editor.c */
void fn_3_13070(void); /* rel/customize/emb_paste_editor.c */
void fn_3_13074(void); /* rel/customize/emb_paste_editor.c */
void fn_3_13078(void); /* rel/customize/emb_paste_editor.c */
void fn_3_130C8(void); /* rel/customize/emblem.c */
void fn_3_1338C(void); /* rel/customize/emblem.c */
void fn_3_1349C(void); /* rel/customize/emblem.c */
s32 fn_1_1310E0(void); /* rel/main_rel/custom_memcard.c */
void fn_1_1310B8(void); /* rel/main_rel/custom_memcard.c */
void fn_1_495D8(u16, u16, f32); /* rel/main_rel/font.c */
void fn_1_152208(s16 *, s16, void *, s16, s16); /* rel/main_rel/bg_aur_b.c */
void fn_1_FE004(void); /* rel/main_rel/bg_cas_c.c */
s32 fn_1_80CC4(s32, s32, s32, void *); /* rel/main_rel/car.c */
void fn_1_14DB48(u32 *, void *, u32); /* rel/main_rel/sel_static_disp_c.c */
void fn_3_2B268(void); /* rel/customize/toolkit_b.c */
s32 fn_1_F9244(s16); /* rel/main_rel/spline_d.c */
void fn_1_7B2E8(u32); /* rel/main_rel/screen_effect_b.c */
void fn_1_7B4C0(void); /* rel/main_rel/screen_effect_b.c */
s32 fn_1_F9028(s16); /* rel/main_rel/spline_d.c */
void fn_1_F946C(s16); /* rel/main_rel/spline_d.c */
void fn_1_F9888(s16); /* rel/main_rel/spline_d.c */
void fn_1_F9A80(void); /* rel/main_rel/spline_d.c */
void fn_1_F8214(s16); /* rel/main_rel/spline_d.c */
void fn_1_FDEC8(void *, void *); /* rel/main_rel/bg_cas_c.c */
u32 fn_1_151E20(u32, s16); /* rel/main_rel/bg_aur_b.c */
void fn_1_151E74(u32 *, s16, int); /* rel/main_rel/bg_aur_b.c */
void fn_3_286BC(void); /* rel/customize/toolkit_b.c */
void fn_1_152510(s16 *, s16, void *, s16, s16); /* rel/main_rel/bg_aur_b.c */
void fn_3_C128(void); /* rel/customize/emb_memcard.c */
void fn_3_C188(void); /* rel/customize/emb_memcard.c */
void fn_3_C234(void); /* rel/customize/emb_memcard.c */
void fn_3_C328(void); /* rel/customize/emb_memcard.c */
void fn_3_C3B4(void); /* rel/customize/emb_memcard.c */
void fn_1_4FD64(f32); /* rel/main_rel/sprite.c */
void fn_80074918(u8, s32, u8); /* dol/av/gxcache.c */
void fn_80074788(u8); /* dol/av/gxcache.c */
void fn_80074660(u8); /* dol/av/gxcache.c */
void fn_80073678(u8); /* dol/av/gxcache.c */
void fn_80073C6C(s32); /* dol/av/gxcache.c */
void fn_800747D0(u32, u8, s32, s32, u32, s32, s32); /* dol/av/gxcache.c */
void fn_80072AB0(s32, s32, s32); /* dol/av/gxcache.c */
void fn_800734A8(s32, s32, s32, s32); /* dol/av/gxcache.c */
void fn_80072C24(s32, s32, s32, s32, s32); /* dol/av/gxcache.c */
void fn_80072D64(s32, s32, s32, s32, u8, s32); /* dol/av/gxcache.c */
void fn_80072CC4(s32, s32, s32, s32, s32); /* dol/av/gxcache.c */
void fn_80072E20(s32, s32, s32, s32, u8, s32); /* dol/av/gxcache.c */
void fn_800728A8(s32, s32, s32, s32); /* dol/av/gxcache.c */
void fn_80072864(s32); /* dol/av/gxcache.c */
void fn_8007245C(u32); /* dol/av/gxutil.c */
void fn_8003462C(u32, u32, u16); /* dol/gx/GXGeometry.c */
void fn_1_BC310(void *); /* rel/main_rel/memcard.c */
s32 fn_1_BA144(void *); /* rel/main_rel/memcard.c */
void fn_1_C0510(void *); /* rel/main_rel/memcard.c */
s32 fn_1_F7EDC(s16); /* rel/main_rel/spline_d.c */
s16 fn_1_8D640(s16); /* rel/main_rel/car.c */
void fn_1_F7CAC(s16); /* rel/main_rel/spline_d.c */
void fn_1_F8030(void); /* rel/main_rel/spline_d.c */
void fn_1_FE014(void *, void *); /* rel/main_rel/bg_cas_c.c */
GXColor fn_800081C8(GXColor, GXColor, f32);

/* ---- the TU's .bss ---- */
/* the customize scene state */
typedef struct {
    u32 flags;
    s16 unk_4;
    s16 controller;
    s16 index;
    s16 unk_A;
    s16 unk_C;
    s16 unk_E;
    u8 pad_10[0x14];
    u32 status;
    s16 unk_28;
    s16 unk_2A;
    s16 unk_2C;
    u8 pad_2E[2];
} CustomizeState;
extern CustomizeState lbl_3_bss_F0;
extern s32 lbl_3_bss_0;
extern s32 lbl_3_bss_4;
extern s32 lbl_3_bss_8;
extern s32 lbl_3_bss_C;
extern void *lbl_3_bss_10;
extern s16 lbl_3_bss_18;
extern u8 lbl_3_bss_1A;
extern u8 lbl_3_bss_1B;
extern u8 lbl_3_bss_1C;
extern u8 lbl_3_bss_1D;
typedef struct {
    u8 id;
    u8 pad_1[3];
    u32 object[1];
} CustomizePart;
typedef struct {
    s16 count;
    s16 items[26];
} CustomizeChoices;
/* the part selection panel */
typedef struct {
    CustomizePart parts[3];
    s16 category;
    s16 variants[3];
    CustomizeChoices choices[3];
    s16 index;
    s16 scroll;
    s16 sel[3];
    s16 level;
    s16 machine;
} CustomizePanel;
extern CustomizePanel lbl_3_bss_20;
extern s32 lbl_3_bss_120;
/* an emblem placed on the machine (0x2060 bytes) */
typedef struct {
    s16 part;
    u8 pad_2[2];
    u32 flags;
    u8 pad_8[0x2058];
} CustomizeEmblem;
/* a garage save record */
typedef struct {
    u32 flags;
    u8 pad_4;
    u8 unk_5;
    u8 pad_6;
    u8 unk_7;
    u8 unk_8;
    u8 pad_9[0x17];
    CustomizeEmblem emblems[4];
    u8 unk_81A0;
    u8 pad_81A1[3];
    CustomizePart parts[3];
    u8 pad_81BC[0x81C0 - 0x81BC];
} CustomizePlayer;
extern CustomizePlayer lbl_3_bss_140[4];
extern u32 *lbl_3_bss_20840;
extern s16 lbl_3_bss_20844;
extern u32 lbl_3_bss_20848;
extern void *lbl_3_bss_2084C;
extern void *lbl_3_bss_20850;
/* a 0x440-byte entry record */
typedef struct {
    u8 pad_0[0x324];
    s32 value;
    u8 pad_328[0x68];
    u32 unk_390;
    u8 pad_394[0xC];
    void *unk_3A0;
    void *unk_3A4;
    u8 pad_3A8[0x12];
    s16 unk_3BA;
    u8 pad_3BC[0x84];
} CustomizeEntry;
extern CustomizeEntry *lbl_3_bss_20854;
extern CustomizeEntry lbl_3_bss_20860[4];
extern u8 lbl_3_bss_21960[4][0xA20];
typedef struct {
    u8 pad[0x64];
} CustomizeView;
extern CustomizeView lbl_3_bss_241E0[4];
extern u32 lbl_3_bss_24370;
/* the pending confirmation: a callback run with its argument once the save completes */
typedef s32 (*CustomizeConfirmFn)(s16 *);
extern CustomizeConfirmFn lbl_3_bss_24374;
extern s16 *lbl_3_bss_24378;
/* the memory card save dialog (separate variables: retail addresses them off the .bss base) */
extern u8 save_slot;
extern u8 save_state;
extern u8 save_previous_state;
extern s32 save_frame;
extern s32 save_attempts;
extern u8 save_error;
extern s32 save_free_blocks;
extern s32 save_free_files;
#if VERSION != VERSION_JPN
extern s32 save_result;
#endif
extern u8 save_choice;
extern s32 save_timer;
extern s32 save_unk_24;
extern u8 save_unk_28;
extern u32 lbl_3_bss_243A8;
extern CustomizePlayer lbl_3_bss_243C0; /* the record as it was on entry, to detect changes */
extern s16 lbl_3_bss_2C580;
/* the 7x7 machine select grid (fn_1_152208) */
typedef struct {
    s16 id;
    u16 pad_2;
    u32 flags;
} CustomizeGridCell;
extern CustomizeGridCell lbl_3_bss_2C584[7][7];
extern s16 lbl_3_data_0[42];
extern s16 lbl_3_data_54[42];
extern s32 lbl_3_bss_2C70C[45];
/* a machine model being shown (0x10440 bytes) */
typedef struct {
    CustomizeEntry *entry;
    u8 unk_4;
    u8 pad_5[7];
    u32 unk_C;
    u8 pad_10[0x10420 - 0x10];
    u32 unk_10420;
    int (*unk_10424)(void *);
    void (*unk_10428)(void *, void *, f32);
    void (*unk_1042C)(void *, void *);
    u8 pad_10430[0x10];
} CustomizeModel;
extern CustomizeModel lbl_3_bss_2C7C0[4];
/* a shop item record (0x10 bytes), filled by fn_1_14E9E4 */
typedef struct {
    s16 unk_0;
    s16 unk_2;
    u8 pad_4[6];
    s16 unk_A;
    u8 pad_C[4];
} CustomizeItem;
extern CustomizeItem lbl_3_bss_6D8C0[75];
extern u32 lbl_3_bss_6DD70;
extern u8 lbl_3_bss_6DD74;
/* the customize screen camera (0xA0 bytes, the layout of bg_for.c's camera) */
typedef struct {
    Vec3 pos;
    Vec3 prev_pos;
    Vec3 target;
    Vec3 up;
    f32 fovy;
    f32 aspect;
    f32 near;
    f32 far;
    f32 proj[3][4];
    f32 view[3][4];
} CustomizeCamera;
extern CustomizeCamera lbl_3_bss_6DD78;
extern u8 lbl_3_bss_6DE20[0xFD40];
/* a vehicle part load request (0x20 bytes) */
typedef struct {
    s16 id;
    u8 pad_2[2];
    u32 mask;
    u8 flags;
    u8 pad_9[0x17];
} CustomizePartLoad;
extern CustomizePartLoad lbl_3_bss_7DB60[41];
extern s32 lbl_3_bss_7E080;
/* a course's selection entry (10 bytes), filled by fn_1_F8D5C */
typedef struct {
    s16 unk_0;
    s16 unk_2;
    s16 unk_4;
    s16 unk_6;
    s16 unk_8;
} CustomizeCourse;
extern CustomizeCourse lbl_3_bss_7E084[44];
extern s16 lbl_3_bss_7E23C;
extern CustomizeItem lbl_3_bss_7E240[3][25];
extern CustomizeItem lbl_3_bss_7E6F0[75];
extern s16 lbl_3_bss_7EBA0;
extern CustomizeEntry *lbl_3_bss_7EBA4; /* the machine being painted, and its 0xA20-byte texture */
extern u8 *lbl_3_bss_7EBA8;
extern s16 lbl_3_bss_7EBAC;
extern s16 lbl_3_bss_7EBB0[41];
extern s16 lbl_3_bss_7EC02;
extern u32 lbl_3_bss_7EC04;
extern s16 lbl_3_bss_7EC08;
/* WARNING: compiler-diff device, not original code: retail .bss 0x7EC0C..0x7ED58 is never accessed */
extern u8 customize_bss_tail[0x14C];
/* WARNING: compiler-diff device, not original code: retail .bss gaps nothing in this TU accesses */
extern u8 customize_bss_unused_14[0x4];
extern u8 customize_bss_unused_124[0x1C];
extern u8 customize_bss_unused_20858[0x8];
extern u8 customize_bss_unused_243AC[VERSION_SELECT(0x14, 0x14, 0x18)];
extern u8 customize_bss_unused_6DE18[0x8];


/* ---- the TU's .data ---- */
extern s16 lbl_3_data_A8[6];
extern u32 lbl_3_data_B4;
extern s32 lbl_3_data_B8;
extern u32 lbl_3_data_BC[2];
extern s16 lbl_3_data_C4;
extern char *lbl_3_data_160[6];
extern char *lbl_3_data_228[6];
extern char *lbl_3_data_2E4[6];
extern char *lbl_3_data_35C[6];
extern char *lbl_3_data_3EC[6];
extern char *lbl_3_data_630[6];
#if VERSION != VERSION_JPN
extern char *lbl_3_data_6A0[6];
#endif
extern char *lbl_3_data_73C[6];
extern char *lbl_3_data_7BC[6];
extern char *lbl_3_data_858[6];
extern char *lbl_3_data_8E0[6];
#if VERSION != VERSION_JPN
extern char *lbl_3_data_924[6];
#endif
extern char *lbl_3_data_9B8[6];
extern char *lbl_3_data_A60[6];
extern char *lbl_3_data_AC0[6];
extern char *lbl_3_data_B2C[6];
extern char *lbl_3_data_C8C[6];
extern char *lbl_3_data_D38[6];
extern char *lbl_3_data_DA8[6];
extern char *lbl_3_data_DF8[6];
extern char *lbl_3_data_E1C[6];
extern char *lbl_3_data_E40[6];
extern const char *lbl_3_data_E80[2][6];
extern char *lbl_3_data_F00[6];
/* the shop's item table list (fn_1_15BB34) */
typedef struct {
    s32 count;
    u32 **tables;
} CustomizeTableList;
extern CustomizeTableList lbl_3_data_115C;
extern s16 lbl_3_data_11D0;
extern s32 lbl_3_data_11D4;
extern s32 lbl_3_data_11D8;
/* a scene: its name and its init, main and exit functions */
typedef struct {
    char name[32];
    void (*func[3])(void);
} CustomizeScene;
extern CustomizeScene lbl_3_data_1230[21];
/* a text menu entry (0x24 bytes): column, row, the next mode and the label */
typedef struct {
    u8 unk_0;
    u8 unk_1;
    s16 unk_2;
    char unk_4[0x20];
} MenuEntry;
extern MenuEntry lbl_3_data_1748[5];
extern MenuEntry lbl_3_data_1814[4];

/* ---- the TU's .rodata (to become literals) ---- */
extern f32 lbl_3_rodata_0[];
extern f32 lbl_3_rodata_44[45];
extern const s16 lbl_3_rodata_19C[4];
extern u8 lbl_3_rodata_1A4[];
extern u32 lbl_3_rodata_248[6];
extern const f32 lbl_3_rodata_260;
extern const f64 lbl_3_rodata_268;
/* ---- this TU's functions ---- */
void fn_3_0(s16 arg0, s32 arg1);
void _prolog(void);
void fn_3_844(void);
void fn_3_8F8(void);
void _epilog(void);
s32 fn_3_AF8(s16 *index);
s32 fn_3_B30(s16 *index);
s32 fn_3_B68(s16 *index);
void fn_3_BA0(void);
void fn_3_BFC(char *destination, const char *text, const char *source, const char *suffix);
void fn_3_CB4(const char *name);
CUSTOMIZE_LOCAL void fn_3_E64(u8 *arg0);
CUSTOMIZE_LOCAL void fn_3_10A4(u8 *arg0);
void fn_3_12D4(void);
void fn_3_131C(s32 y, const char *text);
void fn_3_14C4(u8 *arg0);
void fn_3_14E4(void);
void fn_3_15A0(void);
void fn_3_33A0(void);
void fn_3_3438(void);
void fn_3_368C(void);
void fn_3_381C(void);
void fn_3_39F0(void);
void fn_3_3AE8(s16 arg0, MenuEntry *arg1, s16 arg2);
void fn_3_3E58(void);
void fn_3_3F20(void);
void fn_3_41B0(void);
void fn_3_4218(void);
void fn_3_4380(void);
s32 fn_3_4538(void);
void fn_3_48E0(void);
void fn_3_4A84(void);
void fn_3_4BEC(void);
void fn_3_4C58(void);
void fn_3_4F08(void);
s16 fn_3_5070(void);
void fn_3_5500(void);
void fn_3_5A50(void);
void fn_3_5B9C(void);
void fn_3_5C4C(void);
void fn_3_5C8C(void);
void fn_3_5CBC(void);
void fn_3_5CE4(Vec3 *pos, Vec3 *target);
void fn_3_5D84(s16 index);
void fn_3_5E88(s16 index);
void fn_3_5F28(void);
void fn_3_60C8(void);
void fn_3_61B8(void);
void fn_3_6270(void);
void fn_3_6540(void);
void fn_3_65B0(u32 value);
void fn_3_679C(void);
void fn_3_680C(void);
s16 fn_3_6AC4(void);
void fn_3_6D2C(void);
void fn_3_6E14(void);
void fn_3_6F90(void);
void fn_3_7038(void);
s16 fn_3_7360(void);
void fn_3_7594(void);
void fn_3_7688(void);
void fn_3_7770(void);
void fn_3_77B0(void);
void fn_3_7864(void);
void fn_3_7868(void);
void fn_3_786C(void);
void fn_3_7870(void);
void fn_3_78C8(s32 enabled);
void fn_3_7A08(s16 *arg0, s16 *arg1, int arg2);
void fn_3_7A30(void);
void fn_3_7B94(void);
void fn_3_7CF8(void);
void fn_3_7E5C(void);
s32 fn_3_837C(s16 arg0);
s16 fn_3_83CC(void);
void fn_3_8A90(void);
void fn_3_968C(void);
void fn_3_9710(void);
void fn_3_9800(void);
void fn_3_990C(void);
s32 fn_3_9CA8(void);
void fn_3_A12C(void);
void fn_3_AC4C(void);
void fn_3_ACF4(void);
void fn_3_AE74(void);
s16 fn_3_B270(void);
void fn_3_B5FC(void);
void fn_3_B6E4(void);
void fn_3_B984(CustomizePlayer *player, CustomizePlayer *saved);
void fn_3_BA74(void);
void fn_3_BC60(void);
void fn_3_BD00(s16 arg0, s16 arg1, s16 arg2, u32 arg3);
void fn_3_BD30(void);

/* ==== prologue ==== */
extern void *lbl_1_bss_6D82C;
extern void **lbl_1_bss_6EAD0; /* the sound state: its first word is the BGM stream handle */

extern s16 lbl_1_bss_96A;
typedef struct {
    s32 unk_0;
    u8 unk_4;
} Obj_1_bss_970;
extern Obj_1_bss_970 lbl_1_bss_970;
extern GamePad lbl_1_bss_9F8[4];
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

extern u32 lbl_801A6410;
extern s32 lbl_801A66B4;
extern void OSReport(const char *format, ...);
extern void *memset(void *, int, u32);
extern u32 lbl_801A66C8[];

s16 lbl_3_data_0[42] = {
    1, 0, 3, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17,
    18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31,
    32, 33, 34, 35, 36, 37, 38, 39, 40, -1, -1, -1, -1, -1
};
s16 lbl_3_data_54[42] = {
    6, 2, 5, 4, 1, 0, 3, 7, 8, 9, 10, 11, 12, 13,
    14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27,
    28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, -1
};
s16 lbl_3_data_A8[6] = {-1, 0, -1, -1, -1, -1};
u32 lbl_3_data_B4 = -1;
s32 lbl_3_data_B8 = -1;
u32 lbl_3_data_BC[2] = {-1, -1};
s16 lbl_3_data_C4 = -1;

char *lbl_3_data_160[6] = {
    CUSTOMIZE_EN("Return to previous screen\nwithout saving changes. OK?"), CUSTOMIZE_EURO("Ohne Speichern zur\374ck zum\n vorherigen Bildschirm. Einverstanden?", "Voulez-vous retourner \340 l'\351cran\n pr\351c\351dent sans sauvegarder les changements?", "\277Deseas volver a la pantalla\n anterior sin guardar los cambios?", "Vuoi tornare allo schermo\n precedente senza salvare?"), "\214\273[\202\260\202\361]\215\335[\202\264\202\242]\202\314\225\317[\202\326\202\361]\215X[\202\261\202\244]\202\360\203Z\201[\203u\202\271\202\270\202\311\n\221O\202\314\211\346\226\312\202\311\226\337[\202\340\202\307]\202\350\202\334\202\267\201B\202\346\202\353\202\265\202\242\202\305\202\267\202\251?\n",
};

char *lbl_3_data_228[6] = {
    CUSTOMIZE_EN("Selected parts and pilot.\nSave and return to\nthe previous screen. OK?"), CUSTOMIZE_EURO("Zubeh\366r und Pilot wurden ausgew\344hlt.\n Speichern und zum vorherigen\n Bildschirm zur\374ckkehren?", "Le pilote et les \351l\351ments ont\n \351t\351 s\351lectionn\351s. Voulez-vous\n sauvegarder et retourner \340 l'\351cran pr\351c\351dent?", "Has seleccionado m\363dulos y un\n piloto. \277Deseas guardar los\n datos y volver a la pantalla anterior?", "Selezionati pezzi e pilota.\n Vuoi salvare e tornare\n allo schermo precedente?"), "\214\273[\202\260\202\361]\215\335[\202\264\202\242]\202\314\203p\201[\203c\201A\203p\203C\203\215\203b\203g\202\311\214\210\222\350\202\265\202\334\202\267\201B\n\203Z\201[\203u\202\265\202\304\221O\202\314\211\346\226\312\202\311\226\337[\202\340\202\307]\202\350\202\334\202\267\201B\202\346\202\353\202\265\202\242\202\305\202\267\202\251?\n",
};

char *lbl_3_data_2E4[6] = {
    CUSTOMIZE_EN("Select the current color.\nSave and return to\nthe previous screen. OK?"), CUSTOMIZE_EURO("Aktuelle Farbe ausw\344hlen.\n Speichern und zum vorherigen\n Bildschirm zur\374ckkehren?", "La couleur actuelle a \351t\351\n s\351lectionn\351e. Voulez-vous sauvegarder\n et retourner \340 l'\351cran pr\351c\351dent?", "Han combiado los colores. \277Deseas\n guardar los datos y volver\n a la pantalla anterior?", "Colore attuale selezionato.\n Vuoi salvare e tornare allo\n schermo precedente?"), "\214\273[\202\260\202\361]\215\335[\202\264\202\242]\202\314\203J\203\211\201[\202\311\214\210\222\350\202\265\202\334\202\267\201B\n\203Z\201[\203u\202\265\202\304\221O\202\314\211\346\226\312\202\311\226\337[\202\340\202\307]\202\350\202\334\202\267\201B\202\346\202\353\202\265\202\242\202\305\202\267\202\251?\n",
};

char *lbl_3_data_35C[6] = {
    CUSTOMIZE_EN("Save current changes. OK?"), CUSTOMIZE_EURO("Aktuelle \304nderungen speichern?", "Voulez-vous sauvegarder\n les derniers changements?", "\277Deseas guardar los cambios?", "Vuoi salvare i cambiamenti attuali?"), "\214\273[\202\260\202\361]\215\335[\202\264\202\242]\202\314\225\317[\202\326\202\361]\215X[\202\261\202\244]\202\360\203Z\201[\203u\202\265\202\334\202\267\201B\n\202\346\202\353\202\265\202\242\202\305\202\267\202\251?",
};

char *lbl_3_data_3EC[6] = {
    CUSTOMIZE_EN("There are %d free blocks of space\non the Memory Card in SLOT."), CUSTOMIZE_EURO("Auf der Memory Card (Speicherkarte)\n in SLOT stehen %d Bl\366cke zur Verf\374gung.", "Il y a %d blocs libres sur la Memory\n Card (carte m\351moire) dans le SLOT. ", "El n\372mero de bloques libres que hay en la\nMemory Card (tarjeta de memoria) de la SLOT es %d.", "Blocchi liberi nella Memory Card\n (Scheda Memoria) nello SLOT: %d."), "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\315\n%d\203u\203\215\203b\203N\202\314\213\363[\202\240]\202\253\202\252\202\240\202\350\202\334\202\267",
};

char *lbl_3_data_448[6] = {
    CUSTOMIZE_EN("Garage Data was not saved."), CUSTOMIZE_EURO("Fuhrpark-Daten wurden nicht\n gespeichert.", "Les donn\351es du garage n'ont\n pas \351t\351 sauvegard\351es.", "No se han guardado los\n datos del garaje.", "I dati garage non sono\n stati salvati."), "\203K\203\214\201[\203W\203f\201[\203^\202\315\203Z\201[\203u\202\263\202\352\202\334\202\271\202\361\202\305\202\265\202\275",
};

char *lbl_3_data_630[6] = {
    CUSTOMIZE_EN("There is not enough free space on the Memory Card in SLOT.\nTo save F-ZERO GX Garage Data, you need at least 1 free file and\n18 free blocks. (To manage files on the Memory Card, please go to\nthe Nintendo GameCube Memory Card management screen.)"), CUSTOMIZE_EURO("Es befindet sich nicht gen\374gend freier Platz auf der Memory Card\n(Speicherkarte) in Steckplatz A. F-ZERO GX Fuhrpark-Daten ben\366tigen\nzum Speichern 1 Datei und 18 Bl\366cke. (Bitte rufe den Memory Card\n(Speicherkarten)-Bildschirm auf, um die Inhalte deiner Memory Card\n(Speicherkarte) zu verwalten.)", "Il n'y a pas assez d'espace libre sur la Memory Card (carte\nm\351moire) dans le Slot A. F-ZERO GX n\351cessite au moins 1 fichier\net 18 blocs pour \352tre sauvegard\351. Pour g\351rer le contenu de\nvotre Memory Card (carte m\351moire), utilisez l'Ecran Memory\nCard (carte m\351moire).", "No hay espacio libre suficiente en la Memory Card (tarjeta de\nmemoria) de la Ranura A. Para guardar datos del garaje de F-ZERO GX,\nse requiere al menos 1 archivo y 18 bloques libres. Para reorganizar\nel contenido de la Memory Card (tarjeta de memoria), ve a la pantalla\nMemory Card (tarjeta de memoria) de la consola Nintendo GameCube. ", "Lo spazio libero nella Memory Card (Scheda Memoria) nello Slot A\n\350 insufficiente. Per salvare i dati garage di F-ZERO GX sono\nnecessari 1 file e 18 blocchi. Per organizzare i file nella Memory\nCard (Scheda Memoria) utilizza lo schermo Memory Card\n(Scheda Memoria) del Nintendo GameCube."), "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\202\315\213\363\202\253\227e\227\312\202\252\202\310\202\242\202\251\201A\203t\203@\203C\203\213\220\224\202\314\220\247\214\300\202\360\n\211z\202\246\202\304\202\265\202\334\202\242\202\334\202\267\201B\203Z\201[\203u\202\267\202\351\202\311\202\315\217\255\202\310\202\255\202\306\202\340\203t\203@\203C\203\2131\202\302\202\306\n18\203u\203\215\203b\203N\225K\227v\202\305\202\267\201B(\203\201\203\202\203\212\201[\203J\201[\203h\202\314\223\340\227e\202\360\220\256\227\235\202\267\202\351\202\311\202\315\201A\n\226{\221\314\202\314\203\201\203\202\203\212\201[\203J\201[\203h\211\346\226\312\202\305\215s\202\310\202\301\202\304\202\255\202\276\202\263\202\242)",
};

#if VERSION != VERSION_JPN
char *lbl_3_data_6A0[6] = {
    CUSTOMIZE_EN("The Memory Card in SLOT\nis corrupted and cannot be used."), CUSTOMIZE_EURO("Die Memory Card (Speicherkarte) in SLOT\nist besch\344digt und kann\nnicht verwendet werden.", "La Memory Card (carte m\351moire) dans\nle SLOT est endommag\351e et ne\npeut pas \352tre utilis\351e.", "La Memory Card (tarjeta de memoria) de la\nSLOT est\341 da\361ada y no\npuede utilizarse.", "I dati nella Memory Card (Scheda\nMemoria) nello SLOT sono danneggiati\ne non possono essere utilizzati."), "\203G\203\223\203R\201[\203h\202\252\202\250\202\251\202\265\202\242\202\305\202\267\202\346",
};
#endif

char *lbl_3_data_73C[6] = {
    CUSTOMIZE_EN("The Memory Card in SLOT\nis damaged and cannot be used."), CUSTOMIZE_EURO("Die Memory Card (Speicherkarte) in SLOT\nist besch\344digt und kann\nnicht verwendet werden.", "La Memory Card (carte m\351moire) dans\nle SLOT est endommag\351e et ne\npeut pas \352tre utilis\351e.", "La Memory Card (tarjeta de memoria) de la\nSLOT est\341 da\361ada y no\npuede utilizarse.", "I dati nella Memory Card (Scheda\nMemoria) nello SLOT sono danneggiati\ne non possono essere utilizzati."), "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\315\201A\203f\201[\203^\202\252\n\202\261\202\355\202\352\202\304\202\242\202\351\202\314\202\305\216g[\202\265]\227p[\202\346\202\244]\202\305\202\253\202\334\202\271\202\361\201B",
};

char *lbl_3_data_7BC[6] = {
    CUSTOMIZE_EN("Please insert a functional Memory Card in SLOT."), CUSTOMIZE_EURO("Bitte stecke eine funktionierende\nMemory Card (Speicherkarte) in SLOT.", "Veuillez ins\351rer une Memory Card\n(carte m\351moire) valide dans le SLOT.", "Inserta una Memory Card (tarjeta de\nmemoria) v\341lida en la SLOT.", "Inserisci una Memory Card\n(Scheda Memoria) idonea nello SLOT."), "SLOT\202\311\216g[\202\265]\227p[\202\346\202\244]\202\267\202\351\203\201\203\202\203\212\201[\203J\201[\203h\202\360\202\263\202\265\202\304\202\255\202\276\202\263\202\242",
};

char *lbl_3_data_858[6] = {
    CUSTOMIZE_EN("The device in SLOT is not supported.\nPlease insert a Memory Card."), CUSTOMIZE_EURO("Das Objekt in SLOT wird nicht als Memory Card\n(Speicherkarte) anerkannt. Bitte\nstecke eine Memory Card (Speicherkarte) ein.", "L'objet ins\351r\351 dans le SLOT\nn'est pas valide. Remplacez-le par\nune Memory Card (carte m\351moire).", "El objeto insertado en la SLOT no\nes v\341lido. Inserta una\nMemory Card (tarjeta de memoria).", "L'oggetto presente nello SLOT non \350 idoneo.\nInserisci una Memory Card (Scheda Memoria) idonea."), "SLOT\202\311\202\315\203\201\203\202\203\212\201[\203J\201[\203h\210\310[\202\242]\212O[\202\252\202\242]\202\314\202\340\202\314\202\252\n\202\263\202\263\202\301\202\304\202\242\202\334\202\267\201B",
};

char *lbl_3_data_8E0[6] = {
    CUSTOMIZE_EN("Please select the Memory Card Slot to be used."), CUSTOMIZE_EURO("Bitte w\344hle einen Steckplatz f\374r\ndie Memory Card (Speicherkarte) aus.", "Veuillez s\351lectionner le\nSlot que vous voulez utiliser.", "Selecciona la ranura que\nvas a utilizar.", "Seleziona lo Slot per Memory Card\n(Scheda Memoria) da utilizzare."), "\216g[\202\265]\227p[\202\346\202\244]\202\267\202\351\203\201\203\202\203\212\201[\203J\201[\203h\203X\203\215\203b\203g\202\360\n\221I[\202\246\202\347]\202\361\202\305\202\255\202\276\202\263\202\242",
};

#if VERSION != VERSION_JPN
char *lbl_3_data_924[6] = {
    CUSTOMIZE_EN("\203\237\201cContinue without saving\n\203\262\201cTry again"), CUSTOMIZE_EURO("\203\237-Knopf: Ohne Speichern fortfahren\n \203\262-Knopf: Wiederholen", "Bouton \203\237: Continuer sans sauvegarder\n Bouton \203\262: R\351essayer", "Bot\363n \203\237: continuar sin guardar\n Bot\363n \203\262: volver a intentarlo", "Pulsante \203\237: Prosegui senza salvare Pulsante\n \203\262: Riprova"), "",
};
#endif

char *lbl_3_data_9B8[6] = {
    CUSTOMIZE_EN("Garage Data cannot be saved.\nContinue without saving?"), CUSTOMIZE_EURO("Fuhrpark-Daten k\366nnen nicht\ngespeichert werden.\nFortfahren ohne Speichern?", "Les donn\351es du garage n'ont\npas pu \352tre sauvegard\351es.\nVoulez-vous continuer sans sauvegarder?", "No se pueden guardar los datos del garaje.\n\277Deseas continuar sin guardar?", "Non \350 possibile salvare i dati garage.\nContinuare senza salvare?"), "\202\261\202\314\202\334\202\334\202\305\202\315\201A\203K\203\214\201[\203W\203f\201[\203^\202\360\n\203Z\201[\203u\202\305\202\253\202\334\202\271\202\361\202\252\202\346\202\353\202\265\202\242\202\305\202\267\202\251?",
};

char *lbl_3_data_A60[6] = {
    CUSTOMIZE_EN("No Memory Card was detected.\nGarage Data could not be loaded."), CUSTOMIZE_EURO("Es wurde keine Memory Card (Speicherkarte)\ngefunden. Fuhrpark-Daten k\366nnen\nnicht geladen werden.", "Aucune Memory Card (carte m\351moire)\nn'est d\351tect\351e. Les donn\351es du\ngarage ne peuvent pas \352tre charg\351es.", "No se ha detectado ninguna Memory\nCard (tarjeta de memoria).\nNo se han cargado los datos del garaje.", "Non \350 stata trovata alcuna Memory\nCard (Scheda Memoria).\nImpossibile caricare i dati garage."), "\203\201\203\202\203\212\201[\203J\201[\203h\202\252\214\251[\202\335]\202\302\202\251\202\350\202\334\202\271\202\361\201B\n\203K\203\214\201[\203W\203f\201[\203^\202\360\203\215\201[\203h\202\305\202\253\202\334\202\271\202\361\202\305\202\265\202\275\201B",
};

char *lbl_3_data_AC0[6] = {
    CUSTOMIZE_EN("Garage Data was not loaded."), CUSTOMIZE_EURO("Fuhrpark-Daten wurden nicht geladen.", "Les donn\351es du garage\nn'ont pas \351t\351 charg\351es.", "No se han cargado los datos del garaje.", "I dati garage non sono stati caricati."), "\203K\203\214\201[\203W\203f\201[\203^\202\315\203\215\201[\203h\202\263\202\352\202\334\202\271\202\361\202\305\202\265\202\275\201B",
};

char *lbl_3_data_B2C[6] = {
    CUSTOMIZE_EN("Garage Data was not created."), CUSTOMIZE_EURO("Fuhrpark-Daten wurden nicht erstellt.", "Les donn\351es du garage\nn'ont pas \351t\351 cr\351\351es.", "No se han creado los datos del garaje.", "I dati garage non sono stati creati."), "\203K\203\214\201[\203W\203f\201[\203^\202\315\215\354[\202\263\202\255]\220\254[\202\271\202\242]\202\263\202\352\202\334\202\271\202\361\202\305\202\265\202\275\201B",
};

char *lbl_3_data_C8C[6] = {
    CUSTOMIZE_EN("There is no Garage Data on the Memory\nCard in SLOT. Would you like to create\nGarage Data on the Memory Card in SLOT?\n(1 free file and 18 free blocks are required.)"), CUSTOMIZE_EURO("Es befinden sich keine Fuhrpark-Daten auf der\nMemory Card (Speicherkarte) in SLOT. Sollen jetzt\nFuhrpark-Daten auf der Memory Card (Speicherkarte)\nin SLOT erstellt werden? (Dazu werden 1 Datei und\n 18 Bl\366cke ben\366tigt.)", "Il n'y a pas de donn\351es de garage sur la Memory Card\n(carte m\351moire) dans le SLOT. Voulez-vous cr\351er\ndes donn\351es de garage sur la Memory Card (carte\nm\351moire) dans le SLOT? (1 fichier libre et\n18 blocs libres sont n\351cessaires)", "No hay ning\372n archivo de datos del garaje en la\nMemory Card (tarjeta de memoria) de la SLOT.\n\277Quieres crear uno? (Se requiere 1 archivo\ny 18 bloques libres).", "Nella Memory Card (Scheda Memoria) nello SLOT non\nsono presenti dati garage. Vuoi creare i dati garage\nnella Memory Card (Scheda Memoria) nello SLOT?\nSono necessari 1 file e 18 blocchi liberi."), "SLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\202\315\203K\203\214\201[\203W\203f\201[\203^\202\252\n\202\240\202\350\202\334\202\271\202\361\201BSLOT\202\314\203\201\203\202\203\212\201[\203J\201[\203h\202\311\n\203K\203\214\201[\203W\203f\201[\203^\202\360\215\354[\202\263\202\255]\220\254[\202\271\202\242]\202\265\202\304\202\340\202\346\202\353\202\265\202\242\202\305\202\267\202\251?\n(18\203u\203\215\203b\203N\216g[\202\265]\227p[\202\346\202\244]\202\265\202\334\202\267)",
};

char *lbl_3_data_D38[6] = {
    CUSTOMIZE_EN("Once you're ready, press the \203\237 Button.\nPress the \203\240 Button to cancel."), CUSTOMIZE_EURO("Sobald du bereit bist, dr\374cke \203\237-Knopf.\nDr\374cke \203\240-Knopf, um den Vorgang abzubrechen.", "Appuyez sur \203\237 lorsque vous \352tes pr\352t.\nAppuyez sur \203\240 pour annuler.", "Pulsa \203\237 para empezar.\nPulsa \203\240 para cancelar.", "Una volta terminato premi \203\237.\n Premi \203\240 per annullare."), "\217\200[\202\266\202\343]\224\365[\202\361\202\321]\202\252\202\305\202\253\202\275\202\347\203\237\202\360\211\237[\202\250]\202\265\202\304\202\255\202\276\202\263\202\242\201B\n\203\240\202\305\203L\203\203\203\223\203Z\203\213\202\265\202\334\202\267\201B",
};

char *lbl_3_data_DA8[6] = {
    CUSTOMIZE_EN("Cancel Memory Card operations."), CUSTOMIZE_EURO("Memory Card (Speicherkarten)-Vorg\344nge\n abgebrochen.", "Annuler les op\351rations sur\n la Memory Card (carte m\351moire).", "Cancelar las operaciones de la\n Memory Card (tarjeta de memoria)", "Annulla le operazioni nella\n Memory Card (Scheda Memoria)."), "\203\201\203\202\203\212\201[\203J\201[\203h\202\314\215\354[\202\263\202\254]\213\306[\202\345\202\244]\202\360\203L\203\203\203\223\203Z\203\213\202\265\202\334\202\265\202\275\201B",
};

char *lbl_3_data_DF8[6] = {
    CUSTOMIZE_EN("Please Press the \203\237 Button."), CUSTOMIZE_EURO("Bitte dr\374cke \203\237.", "Veuillez appuyer sur \203\237.", "Pulsa \203\237. ", "Premi \203\237."), "\203\237\202\360\211\237[\202\250]\202\265\202\304\202\255\202\276\202\263\202\242\201B",
};

char *lbl_3_data_E1C[6] = {
    CUSTOMIZE_EN("YES"), CUSTOMIZE_EURO("JA", "OUI", "S\315", "S\315"), "\202\315\202\242",
};

char *lbl_3_data_E40[6] = {
    CUSTOMIZE_EN(VERSION_SELECT("NO", "NO\n", "NO")), CUSTOMIZE_EURO("NEIN", "NON", "NO", "NO"), "\202\242\202\242\202\246",
};

const char *lbl_3_data_E80[2][6] = {
    {CUSTOMIZE_EN("Slot A"), CUSTOMIZE_EURO("Steckplatz A", "Slot A", "Ranura A", "Slot A"), "\203X\203\215\203b\203gA"},
    {CUSTOMIZE_EN("Slot B"), CUSTOMIZE_EURO("Steckplatz B", "Slot B", "Ranura B", "Slot B"), "\203X\203\215\203b\203gB"},
};

char *lbl_3_data_F00[6] = {
    CUSTOMIZE_EN("Clearing registration. OK?"), CUSTOMIZE_EURO("Anmeldung l\366schen?", "Voulez-vous annuler l'enregistrement?", "\277Deseas borrar el registro?", "Vuoi cancellare la registrazione?"), "\223o[\202\306\202\244]\230^[\202\353\202\255]\202\360\203N\203\212\203A\202\265\202\334\202\267\201B\n\202\346\202\353\202\265\202\242\202\305\202\267\202\251?",
};


u32 lbl_3_data_F18[18] = {
    0x01000021, 0x01000041, 0x01000081, 0x01000101, 0x01000011, 0x01000011,
    0x01000101, 0x01000081, 0x01000041, 0x01000021, 0x01000011, 0x01000011,
    0x01000041, 0x01000041, 0x01000101, 0x01000101, 0x01000101, 0xFFFFFFFF
};
u32 lbl_3_data_F60[17] = {
    0x01000011, 0x01000011, 0x01000011, 0x01000021, 0x01000021, 0x01000021,
    0x01000021, 0x01000041, 0x01000041, 0x01000081, 0x01000081, 0x01000101,
    0x01000101, 0x01000101, 0x01000041, 0x01000041, 0xFFFFFFFF
};
u32 lbl_3_data_FA4[20] = {
    0x01000021, 0x01000021, 0x01000081, 0x01000101, 0x01000041, 0x01000011,
    0x01000011, 0x01000041, 0x01000081, 0x01000101, 0x01000021, 0x01000081,
    0x01000101, 0x01000011, 0x01000021, 0x01000101, 0x01000081, 0x01000041,
    0x01000041, 0xFFFFFFFF
};
u32 lbl_3_data_FF4[9] = {
    0x0100002F, 0x0100001F, 0x0100004F, 0x0100001F, 0x0100002F, 0x0100001F,
    0x0100004F, 0x0100002F, 0xFFFFFFFF
};
u32 lbl_3_data_1018[9] = {
    0x0100002F, 0x0100010F, 0x0100002F, 0x0100001F, 0x0100004F, 0x0100008F,
    0x0100008F, 0x0100001F, 0xFFFFFFFF
};
u32 lbl_3_data_103C[9] = {
    0x0100008F, 0x0100010F, 0x0100001F, 0x0100010F, 0x0100008F, 0x0100002F,
    0x0100010F, 0x0100001F, 0xFFFFFFFF
};
u32 lbl_3_data_1060[9] = {
    0x0100004F, 0x0100004F, 0x0100001F, 0x0100010F, 0x0100008F, 0x0100001F,
    0x0100002F, 0x0100004F, 0xFFFFFFFF
};
u32 lbl_3_data_1084[9] = {
    0x0100010F, 0x0100001F, 0x0100002F, 0x0100008F, 0x0100008F, 0x0100010F,
    0x0100001F, 0x0100002F, 0xFFFFFFFF
};
u32 lbl_3_data_10A8[18] = {
    0x01000011, 0x01000081, 0x01000101, 0x01000081, 0x01000011, 0x01000041,
    0x01000021, 0x01000011, 0x01000081, 0x01000101, 0x01000081, 0x01000101,
    0x01000011, 0x01000021, 0x01000011, 0x01000021, 0x01000011, 0xFFFFFFFF
};
u32 lbl_3_data_10F0[17] = {
    0x01000021, 0x01000021, 0x01000021, 0x01000041, 0x01000021, 0x01000021,
    0x01000021, 0x01000041, 0x01000011, 0x01000011, 0x01000081, 0x01000101,
    0x01000081, 0x01000101, 0x01000081, 0x01000101, 0xFFFFFFFF
};
u32 *lbl_3_data_1134[10] = {
    lbl_3_data_F18, lbl_3_data_F60, lbl_3_data_FA4, lbl_3_data_FF4, lbl_3_data_1018,
    lbl_3_data_103C, lbl_3_data_1060, lbl_3_data_1084, lbl_3_data_10A8, lbl_3_data_10F0
};
CustomizeTableList lbl_3_data_115C = {10, lbl_3_data_1134};

/* the course and vehicle archives the garage needs: inlined into _prolog */
static void preload_archives(void) {
    char tpl[0x20];
    char gma[0x20];
    s16 k;
    s32 id;

    fn_1_465D0("vehicle/vehicle_sel.arc.lz", 2);
    fn_1_465D0("vehicle_parts/parts_all.arc.lz", 2);
    for (k = 0; k < 0x2C; k++) {
        CustomizeCourse info;
        fn_1_F8D5C(k, &info);
        if (info.unk_2 == 1 && (id = info.unk_6) >= 0) {
            sprintf(tpl, "%s/selst%02d.tpl.lz", "stage", id);
            sprintf(gma, "%s/selst%02d.gma.lz", "stage", id);
            fn_1_465D0(tpl, 1);
            fn_1_465D0(gma, 1);
        }
    }
}

s16 lbl_3_data_11D0 = 1;
s32 lbl_3_data_11D4 = -1;
s32 lbl_3_data_11D8 = -1;


/* WARNING: compiler-diff device, not original code: literal-pool primer. Retail .rodata 0x0..0x27 holds
   literals nothing in this TU loads in that order (profile.c's pool starts with the same run): the original
   most likely defined a shared static helper here that mwld stripped. */
static const u32 customize_rodata_0_pad[1] = { 0 };
static void customize_layout_rodata_0(volatile f32 *o, volatile f64 *d, volatile u32 *w) { /* fzgx-allow: S2 layout stub sink */
    w[0] = customize_rodata_0_pad[0];
    o[0] = 320.0f;
    o[0] = 240.0f;
    o[0] = 0.001f;
    o[0] = 0.01f;
    o[0] = 0.5f;
    o[0] = 480.0f;
    o[0] = 2.0f;
    d[0] = 4503599627370496.0;
}

CustomizeState lbl_3_bss_F0;
s32 lbl_3_bss_0;
s32 lbl_3_bss_4;
s32 lbl_3_bss_8;
s32 lbl_3_bss_C;
void *lbl_3_bss_10;
s16 lbl_3_bss_18;
u8 lbl_3_bss_1A;
u8 lbl_3_bss_1B;
u8 lbl_3_bss_1C;
u8 lbl_3_bss_1D;
CustomizePanel lbl_3_bss_20;
s32 lbl_3_bss_120;
CustomizePlayer lbl_3_bss_140[4];
u32 *lbl_3_bss_20840;
s16 lbl_3_bss_20844;
u32 lbl_3_bss_20848;
void *lbl_3_bss_2084C;
void *lbl_3_bss_20850;
CustomizeEntry *lbl_3_bss_20854;
CustomizeEntry lbl_3_bss_20860[4];
u8 lbl_3_bss_21960[4][0xA20];
CustomizeView lbl_3_bss_241E0[4];
u32 lbl_3_bss_24370;
CustomizeConfirmFn lbl_3_bss_24374;
s16 *lbl_3_bss_24378;
u8 save_slot;
u8 save_state;
u8 save_previous_state;
s32 save_frame;
s32 save_attempts;
u8 save_error;
s32 save_free_blocks;
s32 save_free_files;
#if VERSION != VERSION_JPN
s32 save_result;
#endif
u8 save_choice;
s32 save_timer;
s32 save_unk_24;
u8 save_unk_28;
u32 lbl_3_bss_243A8;
CustomizePlayer lbl_3_bss_243C0;
s16 lbl_3_bss_2C580;
CustomizeGridCell lbl_3_bss_2C584[7][7];
s32 lbl_3_bss_2C70C[45];
CustomizeModel lbl_3_bss_2C7C0[4];
CustomizeItem lbl_3_bss_6D8C0[75];
u32 lbl_3_bss_6DD70;
u8 lbl_3_bss_6DD74;
CustomizeCamera lbl_3_bss_6DD78;
u8 lbl_3_bss_6DE20[0xFD40];
CustomizePartLoad lbl_3_bss_7DB60[41];
s32 lbl_3_bss_7E080;
CustomizeCourse lbl_3_bss_7E084[44];
s16 lbl_3_bss_7E23C;
CustomizeItem lbl_3_bss_7E240[3][25];
CustomizeItem lbl_3_bss_7E6F0[75];
s16 lbl_3_bss_7EBA0;
CustomizeEntry *lbl_3_bss_7EBA4;
u8 *lbl_3_bss_7EBA8;
s16 lbl_3_bss_7EBAC;
s16 lbl_3_bss_7EBB0[41];
s16 lbl_3_bss_7EC02;
u32 lbl_3_bss_7EC04;
s16 lbl_3_bss_7EC08;
u8 customize_bss_tail[0x14C];
u8 customize_bss_unused_14[0x4];
u8 customize_bss_unused_124[0x1C];
u8 customize_bss_unused_20858[0x8];
u8 customize_bss_unused_243AC[VERSION_SELECT(0x14, 0x14, 0x18)];
u8 customize_bss_unused_6DE18[0x8];

/* WARNING: compiler-diff device, not original code: .bss order primer. MWCC emits .bss objects in
   first-access order; retail has them in address order, which this TU's code does not access in. */
static void customize_layout_bss_order(void) {
    volatile u8 s;  /* fzgx-allow: S2 layout primer sink */
    s = *(u8 *)&lbl_3_bss_0;
    s = *(u8 *)&lbl_3_bss_4;
    s = *(u8 *)&lbl_3_bss_8;
    s = *(u8 *)&lbl_3_bss_C;
    s = *(u8 *)&lbl_3_bss_10;
    s = *(u8 *)&customize_bss_unused_14;
    s = *(u8 *)&lbl_3_bss_18;
    s = *(u8 *)&lbl_3_bss_1A;
    s = *(u8 *)&lbl_3_bss_1B;
    s = *(u8 *)&lbl_3_bss_1C;
    s = *(u8 *)&lbl_3_bss_1D;
    s = *(u8 *)&lbl_3_bss_20;
    s = *(u8 *)&lbl_3_bss_F0;
    s = *(u8 *)&lbl_3_bss_120;
    s = *(u8 *)&customize_bss_unused_124;
    s = *(u8 *)&lbl_3_bss_140;
    s = *(u8 *)&lbl_3_bss_20840;
    s = *(u8 *)&lbl_3_bss_20844;
    s = *(u8 *)&lbl_3_bss_20848;
    s = *(u8 *)&lbl_3_bss_2084C;
    s = *(u8 *)&lbl_3_bss_20850;
    s = *(u8 *)&lbl_3_bss_20854;
    s = *(u8 *)&customize_bss_unused_20858;
    s = *(u8 *)&lbl_3_bss_20860;
    s = *(u8 *)&lbl_3_bss_21960;
    s = *(u8 *)&lbl_3_bss_241E0;
    s = *(u8 *)&lbl_3_bss_24370;
    s = *(u8 *)&lbl_3_bss_24374;
    s = *(u8 *)&lbl_3_bss_24378;
    s = *(u8 *)&save_slot;
    s = *(u8 *)&save_state;
    s = *(u8 *)&save_previous_state;
    s = *(u8 *)&save_frame;
    s = *(u8 *)&save_attempts;
    s = *(u8 *)&save_error;
    s = *(u8 *)&save_free_blocks;
    s = *(u8 *)&save_free_files;
#if VERSION != VERSION_JPN
    s = *(u8 *)&save_result;
#endif
    s = *(u8 *)&save_choice;
    s = *(u8 *)&save_timer;
    s = *(u8 *)&save_unk_24;
    s = *(u8 *)&save_unk_28;
    s = *(u8 *)&lbl_3_bss_243A8;
    s = *(u8 *)&customize_bss_unused_243AC;
    s = *(u8 *)&lbl_3_bss_243C0;
    s = *(u8 *)&lbl_3_bss_2C580;
    s = *(u8 *)&lbl_3_bss_2C584;
    s = *(u8 *)&lbl_3_bss_2C70C;
    s = *(u8 *)&lbl_3_bss_2C7C0;
    s = *(u8 *)&lbl_3_bss_6D8C0;
    s = *(u8 *)&lbl_3_bss_6DD70;
    s = *(u8 *)&lbl_3_bss_6DD74;
    s = *(u8 *)&lbl_3_bss_6DD78;
    s = *(u8 *)&customize_bss_unused_6DE18;
    s = *(u8 *)&lbl_3_bss_6DE20;
    s = *(u8 *)&lbl_3_bss_7DB60;
    s = *(u8 *)&lbl_3_bss_7E080;
    s = *(u8 *)&lbl_3_bss_7E084;
    s = *(u8 *)&lbl_3_bss_7E23C;
    s = *(u8 *)&lbl_3_bss_7E240;
    s = *(u8 *)&lbl_3_bss_7E6F0;
    s = *(u8 *)&lbl_3_bss_7EBA0;
    s = *(u8 *)&lbl_3_bss_7EBA4;
    s = *(u8 *)&lbl_3_bss_7EBA8;
    s = *(u8 *)&lbl_3_bss_7EBAC;
    s = *(u8 *)&lbl_3_bss_7EBB0;
    s = *(u8 *)&lbl_3_bss_7EC02;
    s = *(u8 *)&lbl_3_bss_7EC04;
    s = *(u8 *)&lbl_3_bss_7EC08;
    s = *(u8 *)&customize_bss_tail;
}

/* ==== fn_3_0 ==== */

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



static inline void helper(CustomizePanel *bss20) {
    s16 i;
    s16 *pIndex;
    s32 j;

    for (i = 0; i < 3; i++) {
        bss20->variants[i] = 0;
        bss20->parts[i].id = fn_1_14F090(i, bss20->variants[i]);
        pIndex = &bss20->variants[i];
        while (fn_1_F809C(bss20->parts[i].id) == 0) {
            s32 val;

            if ((val = *pIndex + 1) > fn_1_14F01C(i) - 1) {
                val = 0;
            } else if (val < 0) {
                val = fn_1_14F01C(i) - 1;
            }
            *pIndex = val;
            bss20->parts[i].id = fn_1_14F090(i, *pIndex);
        }
        for (j = 0; (s16)j < 1; j++) {
            bss20->parts[i].object[j] = fn_1_151BE8(bss20->parts[i].id, j);
        }
    }
    lbl_3_bss_20.machine = 6;
}

static inline void helper_b(CustomizePanel *bss20) {
    s16 i;
    s32 j;

    for (i = 0; i < 3; i++) {
        bss20->variants[i] = 0;
        bss20->parts[i].id = fn_1_14F090(i, bss20->variants[i]);
        while (fn_1_F809C(bss20->parts[i].id) == 0) {
            s32 val;

            if ((val = bss20->variants[i] + 1) > fn_1_14F01C(i) - 1) {
                val = 0;
            } else if (val < 0) {
                val = fn_1_14F01C(i) - 1;
            }
            bss20->variants[i] = val;
            bss20->parts[i].id = fn_1_14F090(i, bss20->variants[i]);
        }
        for (j = 0; (s16)j < 1; j++) {
            bss20->parts[i].object[j] = fn_1_151BE8(bss20->parts[i].id, j);
        }
    }
    lbl_3_bss_20.machine = 6;
}

static inline void helper_c(CustomizePanel *bss20) {
    s16 i;
    s32 j;

    for (i = 0; i < 3; i++) {
        bss20->variants[i] = 0;
        bss20->parts[i].id = fn_1_14F090(i, bss20->variants[i]);
        while (fn_1_F809C(bss20->parts[i].id) == 0) {
            s32 val;

            if ((val = bss20->variants[i] + 1) > fn_1_14F01C(i) - 1) {
                val = 0;
            } else if (val < 0) {
                val = fn_1_14F01C(i) - 1;
            }
            bss20->variants[i] = val;
            bss20->parts[i].id = fn_1_14F090(i, bss20->variants[i]);
        }
        for (j = 0; (s16)j < 1; j++) {
            bss20->parts[i].object[j] = fn_1_151BE8(bss20->parts[i].id, j);
        }
    }
    lbl_3_bss_20.machine = 6;
}

/* The index table at the head of the work buffer. */
#define BSS20 (&lbl_3_bss_20)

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

            fn_80008BA8(&lbl_3_bss_20, p + 0x81A4, 0x18);
            for (i = 0; i < 3; i++) {
                BSS20->variants[i] = fn_1_14F118(BSS20->parts[i].id, i);
                if (BSS20->variants[i] == -1) {
                    flag = 1;
                }
                if (arg1 != 0 && fn_1_F809C(BSS20->parts[i].id) == 0) {
                    flag = 1;
                }
                if (flag == 1) {
                    helper(BSS20);
                    return;
                }
            }

            if (arg1 != 0 && fn_1_8D690((&lbl_3_bss_140[0].unk_81A0)[offset]) == 0) {
                lbl_3_bss_20.machine = 6;
            } else {
                lbl_3_bss_20.machine = (&lbl_3_bss_140[0].unk_81A0)[offset];
            }
        } else {
            helper_b(&lbl_3_bss_20);
            lbl_3_bss_20.machine = (&lbl_3_bss_140[0].unk_81A0)[offset];
        }
    } else {
        helper_c(&lbl_3_bss_20);
    }
}

/* ==== _prolog ==== */


typedef struct {
    u8 pad_0[0x324];
    s32 unk_324;
    u8 pad_328[0x440 - 0x328];
} PrologRec;

typedef struct {
    u32 flags;
    u16 unk_4;
    u16 unk_6;
    u16 unk_8;
    u16 unk_A;
    u8 pad_C[0x24];
} PrologF0;

typedef struct {
    u8 pad[0x64];
} PrologSlot;

typedef struct {
    u8 pad_0[0x48F8];
    u32 unk_48F8;
} Obj_1_bss_7F0C0;
extern Obj_1_bss_7F0C0 lbl_1_bss_7F0C0;


extern void (*lbl_1_bss_7167C)(void);
extern void (*lbl_1_bss_71680)(void);
extern void (*lbl_1_bss_71684)(void);

/* the garage camera's starting position and target */
static const Vec3 camera_start_pos = {0.0f, 10.0f, 10.0f};
static const Vec3 camera_start_target = {0.0f, 0.0f, 0.0f};

void _prolog(void) {
    u16 i;
    s16 j;
    u32 count;

    fn_80008BEC(&lbl_3_bss_20844, 0, 2);
    lbl_3_bss_20848 = 1;
    fn_1_A0680();
    lbl_3_bss_2084C = fn_1_45D0(lbl_801A6410, 0x9BC, "customize.c", VERSION_SELECT(0x3BA, 0x3E1, 0x3A1));
    lbl_3_bss_20850 = fn_1_45D0(lbl_801A6410, 0x9BC, "customize.c", VERSION_SELECT(0x3BB, 0x3E2, 0x3A2));
    fn_1_3CF0(lbl_3_bss_2084C, 0x20);
    fn_1_3CF0(lbl_3_bss_20850, 0x20);
    lbl_1_bss_970.unk_0 = 0;
    lbl_1_bss_970.unk_4 = 0;
    fn_1_435C(lbl_3_bss_2084C);
    fn_1_435C(lbl_3_bss_20850);
    fn_1_3F8C("DrawOrdSys", (TaskCallback)fn_1_545B8, 0, 0xE);
    fn_1_5124(lbl_3_bss_2084C, lbl_3_bss_20850);
    fn_80074CF4(0.25f, 0.25f, 0.25f);
    OSReport("Start Customize : %d\n", lbl_801A66C8[0]);
    lbl_1_bss_96A = 0x5C;
    lbl_3_bss_F0.flags |= 0x80000000;
    lbl_1_bss_7167C = fn_3_844;
    lbl_1_bss_71680 = fn_3_8F8;
    lbl_1_bss_71684 = fn_3_BA0;
    lbl_3_bss_20854 = fn_1_45D0(lbl_801A6410, 0xAE40, "customize.c", VERSION_SELECT(0x3ED, 0x414, 0x3D4));
    for (i = 0; i < 0x29; i++) {
        memset(&lbl_3_bss_20854[i], 0, sizeof(CustomizeEntry));
        lbl_3_bss_20854[i].value = -1;
    }
    fn_80008BEC(lbl_3_bss_20860, 0, sizeof(lbl_3_bss_20860));
    lbl_3_bss_20860[0].value = -1;
    lbl_3_bss_20860[1].value = -1;
    lbl_3_bss_20860[2].value = -1;
    lbl_3_bss_20860[3].value = -1;
    fn_80008BEC(lbl_3_bss_21960, 0, sizeof(lbl_3_bss_21960));
    fn_3_1308C(lbl_3_bss_20840, lbl_3_bss_2084C, lbl_3_bss_20850);
    fn_3_11F60(lbl_3_bss_2084C, lbl_3_bss_20850);
    for (j = 0; j < sizeof(lbl_3_bss_241E0) / sizeof(lbl_3_bss_241E0[0]); j++) {
        fn_1_8CED0(&lbl_3_bss_241E0[j], fn_1_A5D88(), fn_1_A5DB0());
        fn_1_8D0A4(&lbl_3_bss_241E0[j]);
    }
    fn_1_47F74(0x9A);
    fn_1_47F74(0xA0);
    fn_1_47F74(0x89);
    fn_1_411A4(1);
    fn_1_411A4(3);
    lbl_3_bss_10 = fn_1_45D0(lbl_801A6410, fn_1_7BA08(0x20, 0x20, 0x40), "customize.c", VERSION_SELECT(0x40F, 0x436, 0x3F6));
    fn_1_7BA48(lbl_3_bss_10);
    fn_1_435C(lbl_3_bss_20850);
    fn_1_3F8C("LightMain", (TaskCallback)fn_1_7BAF8, lbl_3_bss_10, 2);
    {
        Vec3 pos;
        Vec3 target;
        target = camera_start_target;
        pos = camera_start_pos;
        fn_3_5CE4(&pos, &target);
    }
    lbl_3_bss_F0.controller = 0;
    lbl_3_bss_F0.index = 0;
    lbl_3_bss_F0.unk_A = lbl_801A66B4;
    count = lbl_1_bss_7F0C0.unk_48F8;
    lbl_3_bss_24370 = (count > 99999) ? 99999 : count;
    preload_archives();
}

/* ==== fn_3_844 ==== */


extern s16 lbl_1_bss_962;
extern s16 lbl_1_bss_968;
extern u32 lbl_1_bss_6EAB4;

void fn_3_844(void) {
    fn_3_2B774();
    fn_3_BD30();

    if (lbl_1_bss_962 == 0x5c) {
        if ((lbl_1_bss_9F8[0].pressed.buttons >> 9) & 1) {
            fn_1_4A00(0, 0xf, lbl_3_bss_20850);
            lbl_1_bss_970.unk_0 = 0x10;
            fn_1_A2D84(0xA9010200);
            lbl_1_bss_6EAB4 |= 0x24;
        }

        if (lbl_1_bss_970.unk_0 > 0) {
            if (--lbl_1_bss_970.unk_0 == 0) {
                lbl_1_bss_968 = 1;
            }
        }
    }
}

/* ==== fn_3_8F8 ==== */


void fn_3_8F8(void) {
    fn_1_435C(lbl_3_bss_2084C);
    fn_1_407C();
    fn_1_3CC4();
    camera_update();
    fn_1_435C(lbl_3_bss_20850);
    fn_1_407C();
}

/* ==== _epilog ==== */


void _epilog(void) {
    u16 i;

    fn_8006CE1C(0.0f);
    fn_1_3C78();
    fn_1_435C(lbl_3_bss_2084C);
    fn_1_41A8();
    fn_1_435C(lbl_3_bss_20850);
    fn_1_41A8();
    fn_1_6400();
    fn_1_46B4(lbl_801A6410, lbl_3_bss_10, "customize.c", VERSION_SELECT(0x45E, 0x483, 0x442));
    lbl_3_bss_10 = 0;
    fn_1_46B4(lbl_801A6410, lbl_3_bss_2084C, "customize.c", VERSION_SELECT(0x461, 0x486, 0x445));
    fn_1_46B4(lbl_801A6410, lbl_3_bss_20850, "customize.c", VERSION_SELECT(0x462, 0x487, 0x446));
    OSReport("End   Customize : %d\n", lbl_801A66C8[0]);
    fn_1_46B4(lbl_801A6410, lbl_3_bss_20854, "customize.c", VERSION_SELECT(0x465, 0x48A, 0x449));
    lbl_3_bss_20854 = 0;
    for (i = 0; i < 4; i++) {
        fn_1_8D168(&lbl_3_bss_241E0[i]);
    }
    fn_1_48140(0x9A);
    fn_1_48140(0x89);
    fn_1_412A0(1);
    fn_1_412A0(3);
    fn_80008BEC(&lbl_3_bss_140, 0, 0x20700);
    fn_3_11FA0();
    fn_3_130A8();
    lbl_1_bss_970.unk_4 = 0;
    fn_1_56298(0.0f, 0.0f, 0.0f, 0.0f);
    fn_1_A0AA4();
    fn_1_46DC4("vehicle/vehicle_sel.arc.lz");
    fn_1_46DC4("vehicle_parts/parts_all.arc.lz");
}

/* ==== fn_3_AF8 ==== */
s32 fn_3_AF8(s16 *index) {
    u32 *entry = &lbl_3_bss_140[*index].flags;

    *entry |= (u32)1 << 31;
    *entry &= 0xBFFFFFFF;
    return 0;
}

s32 fn_3_B30(s16 *index) {
    u32 *entry = &lbl_3_bss_140[*index].flags;

    *entry |= (u32)1 << 31;
    *entry |= (u32)1 << 30;
    return 0;
}

s32 fn_3_B68(s16 *index) {
    u32 *entry = &lbl_3_bss_140[*index].flags;

    *entry &= 0xbfffffffu;
    *entry &= 0x7fffffffu;
    return 0;
}

CustomizeScene lbl_3_data_1230[21] = {
    {"SMD_CUST_TOP", {fn_1_12B4, fn_1_12FC, fn_1_1300}},
    {"SMD_CUST_MENU", {fn_3_3E58, fn_3_3F20, fn_3_41B0}},
    {"SMD_CUST_MEMCARD_SAVE", {fn_3_368C, fn_3_381C, fn_3_39F0}},
    {"SMD_CUST_MEMCARD_LOAD", {fn_3_14E4, fn_3_15A0, fn_3_33A0}},
    {"SMD_CUST_GARAGE", {fn_3_4F08, fn_3_5500, fn_3_5B9C}},
    {"SMD_CUST_FZCAR_SEL", {fn_3_4380, fn_3_48E0, fn_3_4BEC}},
    {"SMD_CUST_GARAGE_MENU", {fn_3_5C4C, fn_3_5C8C, fn_3_5CBC}},
    {"SMD_CUST_EMB_TOPMENU", {fn_3_1304C, fn_3_13050, fn_3_13054}},
    {"SMD_CUST_EMB_MENU", {fn_3_13058, fn_3_1305C, fn_3_13060}},
    {"SMD_CUST_EMB_MAKER", {fn_3_130C8, fn_3_1349C, fn_3_1338C}},
    {"SMD_CUST_EMB_PRO", {fn_3_13064, fn_3_13068, fn_3_1306C}},
    {"SMD_CUST_EMB_MEM", {fn_3_13070, fn_3_13074, fn_3_13078}},
    {"SMD_CUST_SHOP_MENU", {fn_3_7038, fn_3_7594, fn_3_7688}},
    {"SMD_CUST_PASTE", {fn_3_11FF0, fn_3_12910, fn_3_12B14}},
    {"SMD_CUST_MACHINE_NAME", {fn_3_7770, fn_3_77B0, fn_3_7864}},
    {"SMD_CUST_PILOT_SEL", {fn_3_7868, fn_3_786C, fn_3_7870}},
    {"SMD_CUST_PARTS_CUST", {fn_3_7E5C, fn_3_8A90, fn_3_9710}},
    {"SMD_CUST_COLCH_MENU", {fn_3_990C, fn_3_A12C, fn_3_ACF4}},
    {"SMD_CUST_CAR_SHOP_MENU", {fn_3_AE74, fn_3_B5FC, fn_3_B6E4}},
    {"SMD_CUST_SHOP_TOP", {fn_3_61B8, fn_3_6270, fn_3_6540}},
    {"SMD_CUST_ITEM_SHOP", {fn_3_680C, fn_3_6D2C, fn_3_6E14}},
};

/* ==== fn_3_BA0 ==== */

extern void (*lbl_1_bss_71688)(void);
extern void (*lbl_1_bss_7168C)(void);

void fn_3_BA0(void) {
    CustomizeScene *scene;
    s16 index;

    scene = lbl_3_data_1230;
    index = lbl_1_bss_962;
    scene += index - 0x5b;
    lbl_1_bss_71688 = scene->func[1];
    lbl_1_bss_7168C = scene->func[2];
    scene->func[0]();
}

/* ==== fn_3_BFC ==== */

void fn_3_BFC(char *destination, const char *text, const char *source, const char *suffix) {
    char buffer[0x400];
    char *prefix;
    unsigned int source_length;
    unsigned int prefix_length;

    strcpy(buffer, text);
    prefix = strstr(buffer, source);
    if (prefix == 0) {
        strcpy(destination, buffer);
    } else {
        source_length = strlen(source);
        if (prefix != buffer) {
            prefix_length = (unsigned int)(prefix - buffer);
            strncpy(destination, buffer, prefix_length);
            destination[prefix_length] = 0;
        } else {
            destination[0] = 0;
        }
        strcat(destination, suffix);
        strcat(destination, prefix + source_length);
    }
}

/* the white dialog panel; small enough that -inline auto also emits it out of line (mwld strips that copy) */
static void customize_save_panel(void) {
    GXColor color = {255, 255, 255, 255};
    fn_1_53BD8(&color, 320.0f, 240.0f, VERSION_SELECT(500.0f, 600.0f, 500.0f), VERSION_SELECT(300.0f, 350.0f, 300.0f), 0.1f);
}

/* ==== fn_3_CB4 ==== */

typedef struct fn_3_CB4_CustomizeData {
    u8 pad_0[0x630];
    char *names[6];
    u8 pad_648[0xe80 - 0x648];
    char *paths[1][6];
    u8 pad_e98[0x15cc - 0xe98];
    char suffix[4];
} fn_3_CB4_CustomizeData;

typedef struct CustomizePool {
    f32 values[0x58 / 4];
    u32 color;
    f32 more[9];
} CustomizePool;

void fn_3_CB4(const char *name) {
    GXColor color = {255, 255, 255, 255};
    char buffer[0x400];

    fn_1_4AEC0(1);
    fn_1_4AEB4(1.5f);
    fn_1_49410();
    fn_1_4966C(-1.0f, 8.0f);
#if VERSION != VERSION_JPN
    if (lbl_801A66B4 != 5) {
        fn_1_495B0(0x80000000);
        fn_1_49590(0.5f);
        fn_1_4966C(-1.0f, 4.0f);
    }
#endif
    fn_3_BFC(buffer, name, "SLOT", lbl_3_data_E80[save_slot][lbl_801A66B4]);
    fn_3_BFC(buffer, buffer, "SLOT", lbl_3_data_E80[save_slot][lbl_801A66B4]);
    fn_3_BFC(buffer, buffer, "SLOT", lbl_3_data_E80[save_slot][lbl_801A66B4]);
    if (name == lbl_3_data_630[lbl_801A66B4]) {
        fn_1_53C9C(&color, buffer, 320.0f, 150.0f, 0.09f, 30.0f, 0.55f);
    } else {
        fn_1_53C9C(&color, buffer, 320.0f, 150.0f, 0.09f, 30.0f, 0.75f);
    }
    fn_1_4AEC0(0);
    fn_1_4AEB4(0.0f);
}

/* centres the message text on line y */
static void message_position(s32 y) {
    fn_1_496FC(320.0f, y);
}

/* ==== fn_3_E64 ==== */

typedef struct CustomizeNameEntry {
    const char *names[6];
} CustomizeNameEntry;

struct fn_3_E64_fn_3_3438_lbl_3_data_B8 {
    u32 unk_0;
};

struct fn_3_E64_fn_3_4BEC_lbl_3_data_B8 {
    u32 unk_0;
};

struct fn_3_E64_fn_3_9710_lbl_3_data_B8 {
    u32 unk_0;
};

struct fn_3_E64_fn_3_61B8_lbl_1_bss_6EAD0 {
    u32 unk_0;
};

struct fn_3_E64_fn_3_61B8_lbl_3_bss_120 {
    u32 unk_0;
};

struct fn_3_E64_fn_3_61B8_lbl_3_bss_243A8 {
    u32 unk_0;
};

typedef struct {
    u8 pad_0[8];
    u16 unk_8;
    u8 pad_A[6];
    u16 unk_10;
    u16 unk_12;
} fn_3_E64_Controller;

typedef struct fn_3_78C8_CustomizeEntry {
    u8 pad[0x20];
    s16 count;
    s16 values[0x0a];
} fn_3_78C8_CustomizeEntry;

typedef struct {
    s16 index;
} fn_3_E64_Fn3AF8Arg;

struct fn_3_E64_Entry { u8 pad_390[0x390]; u32 flags; u8 pad_394[0x10]; u32 ready; u8 pad_3a8[0x98]; };

typedef struct {
    u8 pad[0x324];
    s32 value;
    u8 tail[0x118];
} fn_3_5E88_CustomizeEntry;

struct fn_3_4C58_Copy160 { u32 a[41]; };

typedef struct {
    void *value;
} Sig_fn_1_FD27C_fn_1_FD27C_Fn1FD27CArg0;

typedef struct {
    u8 pad[0x40f0];
    void *value;
} Sig_fn_1_FD27C_fn_1_FD27C_Fn1FD27CArg1;

struct fn_3_E64_InitData { u32 words[41]; };

struct fn_3_E64_fn_3_60C8_lbl_1_bss_6D82C {
    u32 unk_0;
};

typedef struct {
    s16 id;
    u8 pad_2[0x2];
    u32 mask;
    u8 flags;
    u8 pad_9[0x17];
} CustomizeSlot;

typedef struct {
    u8 pad[0x324];
    u32 value;
    u8 tail[0x118];
} fn_3_5F28_CustomizeEntry;

struct fn_3_E64_fn_3_60C8_lbl_3_bss_20854 {
    u32 unk_0;
};

struct fn_3_E64_fn_3_60C8_lbl_3_data_11D4 {
    u32 unk_0;
};

struct fn_3_E64_fn_3_679C_lbl_3_bss_7E080 {
    u32 unk_0;
};

struct fn_3_E64_fn_3_968C_lbl_3_data_11D8 {
    u32 unk_0;
};

struct fn_3_E64_fn_3_9710_lbl_3_data_11D8 {
    u32 unk_0;
};











extern u8 jumptable_3_data_18E4[40];








/* Retail .data head (lbl_3_data_0 .. 0xC6): the part index tables. */
/* lbl_3_data_0 (0xA8 bytes) and the rest of the part index tables. */


/* Retail literal pool (lbl_3_rodata_0 onward), primed in first-use order. */

CUSTOMIZE_LOCAL void fn_3_E64(u8 *arg0) {
    GXColor from = {0xA0, 0x50, 0x50, 0x00};
    GXColor to = {0xA0, 0xA0, 0xA0, 0x00};
    GXColor color;

    color = fn_800081C8(from, to, 1.0f);
    fn_1_49410();
    fn_1_4955C(0.75f, 0.75f);
#if VERSION == VERSION_JPN
    fn_1_4954C(0.09f);
#endif
    fn_1_495C8(9);
#if VERSION != VERSION_JPN
    if (lbl_801A66B4 != 5) {
        fn_1_495B0(0x80000000);
        fn_1_49590(0.5f);
        fn_1_4966C(-1.0f, 4.0f);
    }
#endif
    fn_1_496FC(288.0f, CUSTOMIZE_CONFIRM_Y);
    fn_1_495C8(10);
    if (*arg0 == 0) {
        fn_1_4D494();
        {
            GXColor white0 = {0xFF, 0xFF, 0xFF, 0x00};
            fn_1_49514(white0);
        }
        CUSTOMIZE_CONFIRM_SCALE
        fn_1_4AE0C("%s", lbl_3_data_E1C[lbl_801A66B4]);
        fn_1_4D4C8(color, 0.09f, 10.0f);
    } else {
        {
            GXColor grey0 = {0x70, 0x70, 0x70, 0x00};
            fn_1_49514(grey0);
        }
        {
            GXColor black0 = {0x00, 0x00, 0x00, 0x00};
            fn_1_49528(black0);
        }
        CUSTOMIZE_CONFIRM_SCALE
        fn_1_4AE0C("%s", lbl_3_data_E1C[lbl_801A66B4]);
    }
    fn_1_496FC(352.0f, CUSTOMIZE_CONFIRM_Y);
    fn_1_495C8(8);
    if (*arg0 == 0) {
        {
            GXColor grey1 = {0x70, 0x70, 0x70, 0x00};
            fn_1_49514(grey1);
        }
        {
            GXColor black1 = {0x00, 0x00, 0x00, 0x00};
            fn_1_49528(black1);
        }
        CUSTOMIZE_CONFIRM_SCALE
        fn_1_4AE0C("%s", lbl_3_data_E40[lbl_801A66B4]);
    } else {
        fn_1_4D494();
        {
            GXColor white1 = {0xFF, 0xFF, 0xFF, 0x00};
            fn_1_49514(white1);
        }
        CUSTOMIZE_CONFIRM_SCALE
        fn_1_4AE0C("%s", lbl_3_data_E40[lbl_801A66B4]);
        fn_1_4D4C8(color, 0.09f, 10.0f);
    }
}

#if VERSION != VERSION_JPN
/* ==== fn_3_10A4 ==== */




CUSTOMIZE_LOCAL void fn_3_10A4(u8 *arg0) {
    GXColor from = {0xA0, 0x50, 0x50, 0x00};
    GXColor to = {0xA0, 0xA0, 0xA0, 0x00};
    GXColor color;

    color = fn_800081C8(from, to, 1.0f);
    fn_1_49410();
    fn_1_4955C(0.75f, 0.75f);
    fn_1_4954C(0.09f);
    fn_1_495C8(9);
#if VERSION != VERSION_JPN
    if (lbl_801A66B4 != 5) {
        fn_1_495B0(0x80000000);
        fn_1_49590(0.5f);
        fn_1_4966C(-1.0f, 4.0f);
    }
#endif
    fn_1_496FC(288.0f, 300.0f);
    fn_1_495C8(10);
    if (((0) == (*arg0))) {
        fn_1_4D494();
        {
            GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
            fn_1_49514(c);
        }
        fn_1_4AE0C("%s", lbl_3_data_E80[0][lbl_801A66B4]);
        fn_1_4D4C8(color, 0.09f, 10.0f);
    } else {
        {
            GXColor c = {0x70, 0x70, 0x70, 0x00};
            fn_1_49514(c);
        }
        {
            GXColor c = {0x00, 0x00, 0x00, 0x00};
            fn_1_49528(c);
        }
        fn_1_4AE0C("%s", lbl_3_data_E80[0][lbl_801A66B4]);
    }
    fn_1_496FC(352.0f, 300.0f);
    fn_1_495C8(8);
    if (((0) == (*arg0))) {
        {
            GXColor c = {0x70, 0x70, 0x70, 0x00};
            fn_1_49514(c);
        }
        {
            GXColor c = {0x00, 0x00, 0x00, 0x00};
            fn_1_49528(c);
        }
        fn_1_4AE0C("%s", lbl_3_data_E80[1][lbl_801A66B4]);
    } else {
        fn_1_4D494();
        {
            GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
            fn_1_49514(c);
        }
        fn_1_4AE0C("%s", lbl_3_data_E80[1][lbl_801A66B4]);
        fn_1_4D4C8(color, 0.09f, 10.0f);
    }
}

#endif
/* ==== fn_3_12D4 ==== */


void fn_3_12D4(void) {
    customize_save_panel();
}

/* ==== fn_3_131C ==== */



void fn_3_131C(s32 y, const char *text) {
    f32 v0;
    char scratch[0x400];

    fn_1_4AEC0(1);
    fn_1_4AEB4(1.5f);
    fn_1_49410();
    v0 = 0.75f;
    fn_1_4955C(v0, v0);
    fn_1_4954C(0.09000000357627869f);
    fn_1_495C8(9);
    message_position(y);
    fn_1_4966C(-1.0f, 8.0f);

#if VERSION != VERSION_JPN
    if (lbl_801A66B4 != 5) {
        fn_1_495B0(0x80000000);
        fn_1_49590(0.5f);
        fn_1_4966C(-1.0f, 4.0f);
    }
#endif

    fn_3_BFC(scratch, text, "SLOT",
             lbl_3_data_E80[save_slot][lbl_801A66B4]);
    fn_3_BFC(scratch, scratch, "SLOT",
             lbl_3_data_E80[save_slot][lbl_801A66B4]);
    fn_3_BFC(scratch, scratch, "SLOT",
             lbl_3_data_E80[save_slot][lbl_801A66B4]);
    fn_1_4A0D8(scratch);
    fn_1_4AEC0(0);
    fn_1_4AEB4(0.0f);
}

/* ==== fn_3_14C4 ==== */

void fn_3_14C4(u8 *arg0) {
    fn_3_E64(arg0);
}

#if VERSION == VERSION_JPN
/* The Japanese release compiles this helper after fn_3_14C4: its retail literal pool follows the one fn_3_E64 shares with its callers. */
/* ==== fn_3_10A4 ==== */




CUSTOMIZE_LOCAL void fn_3_10A4(u8 *arg0) {
    GXColor from = {0xA0, 0x50, 0x50, 0x00};
    GXColor to = {0xA0, 0xA0, 0xA0, 0x00};
    GXColor color;

    color = fn_800081C8(from, to, 1.0f);
    fn_1_49410();
    fn_1_4955C(0.75f, 0.75f);
    fn_1_4954C(0.09f);
    fn_1_495C8(9);
#if VERSION != VERSION_JPN
    if (lbl_801A66B4 != 5) {
        fn_1_495B0(0x80000000);
        fn_1_49590(0.5f);
        fn_1_4966C(-1.0f, 4.0f);
    }
#endif
    fn_1_496FC(288.0f, 300.0f);
    fn_1_495C8(10);
    if (((0) == (*arg0))) {
        fn_1_4D494();
        {
            GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
            fn_1_49514(c);
        }
        fn_1_4AE0C("%s", lbl_3_data_E80[0][lbl_801A66B4]);
        fn_1_4D4C8(color, 0.09f, 10.0f);
    } else {
        {
            GXColor c = {0x70, 0x70, 0x70, 0x00};
            fn_1_49514(c);
        }
        {
            GXColor c = {0x00, 0x00, 0x00, 0x00};
            fn_1_49528(c);
        }
        fn_1_4AE0C("%s", lbl_3_data_E80[0][lbl_801A66B4]);
    }
    fn_1_496FC(352.0f, 300.0f);
    fn_1_495C8(8);
    if (((0) == (*arg0))) {
        {
            GXColor c = {0x70, 0x70, 0x70, 0x00};
            fn_1_49514(c);
        }
        {
            GXColor c = {0x00, 0x00, 0x00, 0x00};
            fn_1_49528(c);
        }
        fn_1_4AE0C("%s", lbl_3_data_E80[1][lbl_801A66B4]);
    } else {
        fn_1_4D494();
        {
            GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
            fn_1_49514(c);
        }
        fn_1_4AE0C("%s", lbl_3_data_E80[1][lbl_801A66B4]);
        fn_1_4D4C8(color, 0.09f, 10.0f);
    }
}

#endif
/* ==== fn_3_14E4 ==== */

void fn_3_14E4(void) {
    fn_1_4A00(1, 0xf, lbl_3_bss_20850);
    fn_1_130EE8(lbl_3_bss_2084C, lbl_3_bss_20850);
    fn_1_435C(lbl_3_bss_20850);
    lbl_3_data_BC[0] = fn_1_3F8C("CustomizeMemcardDisp", (TaskCallback)fn_3_2BFB4, 0, 8);
    fn_1_47F74(0x85);
    fn_1_47F74(0xa1);
    save_state = 0;
    save_previous_state = 0xff;
    save_frame = 0;
    fn_1_A176C(*lbl_1_bss_6EAD0, 8);
    save_attempts = 0;
}

/* ==== fn_3_15A0 ==== */

typedef struct {
    u8 pad_0[6];
    s16 controller;
} CustomizeController;






#define customize_save_move(c, choice) customize_save_move_impl(c, choice)



static inline void customize_save_text(const char *text, f32 y) {
    char buffer[1024];
    fn_1_4AEC0(1);
    fn_1_4AEB4(1.5f);
    fn_1_49410();
    fn_1_4955C(0.75f, 0.75f);
    fn_1_4954C(0.09f);
    fn_1_495C8(9);
    fn_1_496FC(320.0f, y);
    fn_1_4966C(-1.0f, 8.0f);
#if VERSION != VERSION_JPN
    if (lbl_801A66B4 != 5) {
        fn_1_495B0(0x80000000);
        fn_1_49590(0.5f);
        fn_1_4966C(-1.0f, 4.0f);
    }
#endif
    fn_3_BFC(buffer, (void *)text, "SLOT", lbl_3_data_E80[save_slot][lbl_801A66B4]);
    fn_3_BFC(buffer, buffer, "SLOT", lbl_3_data_E80[save_slot][lbl_801A66B4]);
    fn_3_BFC(buffer, buffer, "SLOT", lbl_3_data_E80[save_slot][lbl_801A66B4]);
    fn_1_4A0D8(buffer);
    fn_1_4AEC0(0);
    fn_1_4AEB4(0.0f);
}
static inline void customize_save_move_impl(s32 controller, u8 *choice) {
    if (PAD_BIT(lbl_1_bss_9F8[controller].repeat.buttons, 0) || PAD_BIT(lbl_1_bss_9F8[controller].repeat.analog, 0)) {
        *choice = 0;
        fn_1_A2D84(0xA9000000 | (0x11300));
    }
    if (PAD_BIT(lbl_1_bss_9F8[controller].repeat.buttons, 1) || PAD_BIT(lbl_1_bss_9F8[controller].repeat.analog, 1)) {
        *choice = 1;
        fn_1_A2D84(0xA9000000 | (0x11300));
    }
}
static inline void customize_save_result(s32 save_result, int allow_missing) {
    if (save_result == -6 || save_result == -13) {
        if (save_attempts > 1) save_state = 26;
        else save_state = 8;
    } else if (save_result == 0 || (allow_missing && save_result == -3)) {
        save_state = 2;
    } else if (save_result == -2) {
        save_state = 28;
    } else {
        save_state = 26;
    }
}
void fn_3_15A0(void) {
#if VERSION == VERSION_JPN
    s32 save_result;
#endif
    f32 progress, remaining, size;
    s32 controller = lbl_3_bss_F0.controller;
    char message[1024];

    if (fn_1_B7C00()) return;
    {
        s32 frame = save_frame + 1;
        u8 state = save_state;
        save_frame = frame;
        if (state != save_previous_state) {
            save_previous_state = state;
            save_frame = 0;
        }
    }
    if (save_frame < 10) {
        progress = save_frame / 10.0f;
        remaining = 1.0f - progress;
        size = 320.0f * remaining;
        size *= remaining;
        fn_1_54278((s32)size, 0);
        fn_1_5428C(progress * progress);
    } else {
        fn_1_54278(0, 0);
        fn_1_5428C(1.0f);
    }
    switch (save_state) {
    case 0:
        save_error = 0;
        save_free_blocks = 0;
        save_free_files = 0;
        save_slot = 0;
        save_state = 1;
        fn_80008BEC(&lbl_3_bss_140, 0, 0x20700);
        save_attempts++;
        break;
    case 1:
        if (fn_1_B7EC4(0) && fn_1_B7EC4(1)) {
            if (save_frame == 0) fn_1_A2D84(0xA9000000 | (0x10600));
            customize_save_panel();
            customize_save_text(lbl_3_data_8E0[lbl_801A66B4], 220.0f);
            fn_3_10A4(&save_slot);
            customize_save_move(controller, &save_slot);
            if (PAD_BIT(lbl_1_bss_9F8[controller].pressed.buttons, 8)) {
                fn_1_A2D84(0xA9000000 | (0x11100));
                save_result = fn_1_B800C(save_slot);
                fn_1_B80F0(save_slot);
                customize_save_result(save_result, 1);
            }
#if VERSION != VERSION_JPN
            else if (PAD_BIT(lbl_1_bss_9F8[controller].pressed.buttons, 9)) {
                lbl_1_bss_96A = 0x5C;
            }
#endif
        } else if (fn_1_B7EC4(0)) {
            save_slot = 0;
            save_result = fn_1_B800C(0);
            fn_1_B80F0(save_slot);
            customize_save_result(save_result, 0);
        } else if (fn_1_B7EC4(1)) {
            save_slot = 1;
            save_result = fn_1_B800C(1);
            fn_1_B80F0(save_slot);
            customize_save_result(save_result, 0);
        } else {
            save_state = 6;
        }
        break;
    case 2:
        save_state = 3;
        break;
    case 3:
        if (!fn_1_B7EC4(save_slot)) {
            save_state = 6;
        } else if (!fn_1_B7C6C(save_slot)) {
            fn_1_B8338(save_slot);
            fn_1_B8E84(3, &save_error, &save_free_blocks, &save_free_files);
            if (save_error) save_state = 8;
            else if (save_free_blocks >= 18 && save_free_files > 0) save_state = 13;
            else save_state = 15;
        } else {
            save_state = 6;
        }
        break;
    case 26:
        if (!fn_1_B7C00()) {
            save_attempts = 0;
            save_choice = 1;
            save_state = 27;
        }
        break;
    case 27:
        if (!fn_1_B7C00()) {
            if (save_frame == 0) fn_1_A2D84(0xA9000000 | (0x10600));
            customize_save_panel();
#if VERSION != VERSION_JPN
            if (save_result == -13 || save_result == -6)
                fn_3_CB4(lbl_3_data_6A0[lbl_801A66B4]);
            else
#endif
                fn_3_CB4(lbl_3_data_73C[lbl_801A66B4]);
            customize_save_text(lbl_3_data_9B8[lbl_801A66B4], 240.0f);
            fn_3_E64(&save_choice);
            customize_save_move(controller, &save_choice);
            if (PAD_BIT(lbl_1_bss_9F8[controller].pressed.buttons, 8)) {
                if (save_choice == 0) {
                    fn_1_A2D84(0xA9000000 | (0x11100));
                    save_timer = 120;
                    save_state = 17;
                } else {
                    fn_1_A2D84(0xA9000000 | (0x11000));
                    save_state = 22;
                }
            }
        }
        break;
    case 28:
        if (!fn_1_B7C00()) {
            save_choice = 1;
            save_state = 29;
        }
        break;
    case 29:
        if (!fn_1_B7C00()) {
            if (save_frame == 0) fn_1_A2D84(0xA9000000 | (0x10600));
            customize_save_panel();
            fn_3_CB4(lbl_3_data_858[lbl_801A66B4]);
#if VERSION == VERSION_JPN
            customize_save_text(lbl_3_data_9B8[lbl_801A66B4], 240.0f);
            fn_3_E64(&save_choice);
            customize_save_move(controller, &save_choice);
            if (PAD_BIT(lbl_1_bss_9F8[controller].pressed.buttons, 8)) {
                if (save_choice == 0) {
                    fn_1_A2D84(0xA9000000 | (0x11100));
                    save_timer = 120;
                    save_state = 17;
                } else {
                    fn_1_A2D84(0xA9000000 | (0x11000));
                    save_state = 22;
                }
            }
#else
            customize_save_text(lbl_3_data_924[lbl_801A66B4], 280.0f);
            if (((lbl_1_bss_9F8[0].pressed.buttons >> 8) & 1)) {
                fn_1_A2D84(0xA9000000 | (0x11100));
                save_timer = 120;
                save_state = 17;
            } else if (((lbl_1_bss_9F8[0].pressed.buttons >> 11) & 1)) {
                fn_1_A2D84(0xA9000000 | (0x11000));
                save_state = 22;
            }
#endif
        }
        break;
    case 6:
        if (!fn_1_B7C00()) {
            save_timer = 120;
            save_state = 7;
        }
        break;
    case 7:
        if (!fn_1_B7C00()) {
            if (save_frame == 0) fn_1_A2D84(0xA9000000 | (0x10600));
            customize_save_panel();
            customize_save_text(lbl_3_data_A60[lbl_801A66B4], 240.0f);
            if (save_timer-- < 0) {
                save_slot = 2;
                lbl_1_bss_96A = 0x5F;
            }
        }
        break;
    case 4:
        if (!fn_1_B7C00()) save_state = 5;
        break;
    case 5:
        if (!fn_1_B7C00()) {
            if (save_error) save_state = 8;
            else save_state = 11;
        }
        break;
    case 8:
        if (!fn_1_B7C00()) {
            fn_1_131084(&lbl_3_bss_140, save_slot);
            save_state = 9;
        }
        break;
    case 9:
        if (!fn_1_B7C00()) {
            save_result = fn_1_B7C5C();
            if (save_result != 0) {
                fn_80008BEC(&lbl_3_bss_140, 0, 0x20700);
                save_state = 0;
            } else {
                save_state = 10;
            }
        }
        break;
    case 10:
        lbl_1_bss_96A = 0x5F;
        break;
    case 11:
        if (!fn_1_B7C00()) save_state = 12;
        break;
    case 12:
        if (!fn_1_B7C00()) {
            if (save_free_blocks >= 18 && save_free_files > 0) save_state = 13;
            else save_state = 15;
        }
        break;
    case 13:
        if (!fn_1_B7C00()) {
            save_choice = 0;
            save_state = 14;
        }
        break;
    case 14:
        if (!fn_1_B7C00()) {
            if (!fn_1_B7E98(save_slot)) {
                save_state = 22;
                break;
            }
            if (save_frame == 0) fn_1_A2D84(0xA9000000 | (0x10600));
            customize_save_panel();
            sprintf(message, lbl_3_data_3EC[lbl_801A66B4], save_free_blocks);
            fn_3_CB4(message);
            customize_save_text(lbl_3_data_C8C[lbl_801A66B4], 240.0f);
            fn_3_E64(&save_choice);
            customize_save_move(controller, &save_choice);
            if (PAD_BIT(lbl_1_bss_9F8[controller].pressed.buttons, 8)) {
                if (save_choice == 0) {
                    fn_1_A2D84(0xA9000000 | (0x11100));
                    save_timer = 120;
                    save_state = 18;
                } else {
                    fn_1_A2D84(0xA9000000 | (0x11000));
                    save_state = 20;
                }
            }
        }
        break;
    case 18:
        if (!fn_1_B7C00()) {
            fn_1_131050(&lbl_3_bss_140, save_slot);
            save_state = 19;
        }
        break;
    case 19:
        if (!fn_1_B7C00()) {
            if ((s32)fn_1_B7C5C() == 0) lbl_1_bss_96A = 0x5F;
            else save_state = 0;
        }
        break;
    case 20:
        if (!fn_1_B7C00()) {
            save_timer = 120;
            save_state = 21;
        }
        break;
    case 21:
        if (!fn_1_B7C00()) {
            if (save_frame == 0) fn_1_A2D84(0xA9000000 | (0x10600));
            customize_save_panel();
            customize_save_text(lbl_3_data_B2C[lbl_801A66B4], 240.0f);
            if (save_timer-- < 0) lbl_1_bss_96A = 0x5F;
        }
        break;
    case 15:
        if (!fn_1_B7C00()) {
            save_choice = 1;
            save_state = 16;
        }
        break;
    case 16:
        if (!fn_1_B7C00()) {
            if (save_frame == 0) fn_1_A2D84(0xA9000000 | (0x10600));
            customize_save_panel();
            fn_3_CB4(lbl_3_data_630[lbl_801A66B4]);
            customize_save_text(lbl_3_data_9B8[lbl_801A66B4], 240.0f);
            fn_3_E64(&save_choice);
            customize_save_move(controller, &save_choice);
            if (PAD_BIT(lbl_1_bss_9F8[controller].pressed.buttons, 8)) {
                if (save_choice == 0) {
                    fn_1_A2D84(0xA9000000 | (0x11100));
                    save_timer = 120;
                    save_state = 17;
                } else {
                    fn_1_A2D84(0xA9000000 | (0x11000));
                    save_state = 22;
                }
            }
        }
        break;
    case 17:
        if (!fn_1_B7C00()) {
            if (save_frame == 0) fn_1_A2D84(0xA9000000 | (0x10600));
            customize_save_panel();
            customize_save_text(lbl_3_data_B2C[lbl_801A66B4], 240.0f);
            if (save_timer-- < 0) {
                save_slot = 2;
                lbl_1_bss_96A = 0x5F;
            }
        }
        break;
    case 22:
        if (!fn_1_B7C00()) save_state = 23;
        break;
    case 23:
        if (!fn_1_B7C00()) {
            if (save_frame == 0) fn_1_A2D84(0xA9000000 | (0x10600));
            customize_save_panel();
            fn_3_CB4(lbl_3_data_7BC[lbl_801A66B4]);
            customize_save_text(lbl_3_data_D38[lbl_801A66B4], 260.0f);
            if (PAD_BIT(lbl_1_bss_9F8[controller].pressed.buttons, 8)) {
                fn_1_A2D84(0xA9000000 | (0x11100));
                save_state = 0;
            } else if (PAD_BIT(lbl_1_bss_9F8[controller].pressed.buttons, 9)) {
                save_timer = 120;
                fn_1_A2D84(0xA9000000 | (0x11000));
                save_state = 24;
            }
        }
        break;
    case 24:
        if (save_frame == 0) fn_1_A2D84(0xA9000000 | (0x10600));
        customize_save_panel();
        customize_save_text(lbl_3_data_DA8[lbl_801A66B4], 240.0f);
        if (save_timer-- < 0) save_state = 25;
        break;
    case 25:
        if (!fn_1_B7C00()) {
            if (save_frame == 0) fn_1_A2D84(0xA9000000 | (0x10600));
            customize_save_panel();
            customize_save_text(lbl_3_data_AC0[lbl_801A66B4], 210.0f);
            customize_save_text(lbl_3_data_DF8[lbl_801A66B4], 320.0f);
            if (PAD_BIT(lbl_1_bss_9F8[controller].pressed.buttons, 8)) {
                fn_1_A2D84(0xA9000000 | (0x11100));
                save_slot = 2;
                lbl_1_bss_96A = 0x5F;
            }
        }
        break;
    }
    fn_1_54278(0, 0);
    fn_1_5428C(1.0f);
}

/* ==== fn_3_33A0 ==== */


void fn_3_33A0(void) {
    fn_1_131004();
    if (*(s32 *)lbl_3_data_BC != -1) {
        fn_1_435C(lbl_3_bss_20850);
        fn_1_426C(lbl_3_data_BC[0]);
        lbl_3_data_BC[0] = (u32)-1;
    }
    if (lbl_3_bss_F0.flags & ((u32)1 << 31)) {
        fn_1_47F74(0x85);
        fn_1_47F74(0xa1);
    }
    lbl_3_bss_F0.flags &= 0x02ffffff;
}

/* ==== fn_3_3438 ==== */


void fn_3_3438(void) {
    if ((lbl_3_bss_F0.flags & 0x40000000) && ((lbl_1_bss_96A) != 0x6B)) {
        fn_3_968C();
        if (lbl_3_data_B8 != -1) {
            fn_1_435C(lbl_3_bss_20850);
            fn_1_426C(lbl_3_data_B8);
            lbl_3_data_B8 = -1;
        }
    } else if ((lbl_3_bss_F0.flags & 0x20000000) && ((lbl_1_bss_96A) != 0x6C)) {
        fn_3_AC4C();
        if (lbl_3_data_B8 != -1) {
            fn_1_435C(lbl_3_bss_20850);
            fn_1_426C(lbl_3_data_B8);
            lbl_3_data_B8 = -1;
        }
    } else if ((lbl_3_bss_F0.flags & 0x10000000) && ((lbl_1_bss_96A) != 0x60)) {
        fn_3_4A84();
        if (lbl_3_data_B8 != -1) {
            fn_1_435C(lbl_3_bss_20850);
            fn_1_426C(lbl_3_data_B8);
            lbl_3_data_B8 = -1;
        }
    } else if ((lbl_3_bss_F0.flags & 0x08000000) && ((lbl_1_bss_96A) != 0x68)) {
        if (lbl_3_data_B8 != -1) {
            fn_1_435C(lbl_3_bss_20850);
            fn_1_426C(lbl_3_data_B8);
            lbl_3_data_B8 = -1;
        }
    } else if ((lbl_3_bss_F0.flags & 0x04000000) && ((lbl_1_bss_96A) != 0x5F)) {
        fn_3_5A50();
        if (lbl_3_data_B8 != -1) {
            fn_1_435C(lbl_3_bss_20850);
            fn_1_426C(lbl_3_data_B8);
            lbl_3_data_B8 = -1;
        }
    } else if (lbl_3_bss_F0.flags & 0x01000000) {
        fn_1_48140(0xA3);
        if (lbl_3_data_B8 != -1) {
            fn_1_435C(lbl_3_bss_20850);
            fn_1_426C(lbl_3_data_B8);
            lbl_3_data_B8 = -1;
        }
    }
    lbl_3_bss_F0.flags &= 0x02FFFFFF;
}

/* ==== fn_3_368C ==== */

struct fn_3_368C_lbl_3_data_0 {
    u8 pad_0[0xB8];
    u32 unk_B8;
};
struct fn_3_368C_lbl_3_bss_0 {
    u8 pad_0[0xF0];
    u32 unk_F0;
    u8 pad_F4[0x2C];
    u32 unk_120;
};


void fn_3_368C(void) {
    u32 flags;

    save_unk_28 = 0;
    save_unk_24 = 0;
    fn_1_130EE8(lbl_3_bss_2084C, lbl_3_bss_20850);
    flags = lbl_3_bss_F0.flags;
    lbl_3_bss_120 = -1;
    if ((flags & 0x40000000) && lbl_3_data_B8 == -1) {
        fn_3_7CF8();
        lbl_3_data_B8 = fn_1_3F8C("CD_PartsSelDisp", (TaskCallback)fn_3_255DC, 0, 8);
    } else if ((flags & 0x20000000) && lbl_3_data_B8 == -1) {
        fn_3_9800();
        lbl_3_data_B8 = fn_1_3F8C("CD_ColChgDisp", (TaskCallback)fn_3_273F4, 0, 8);
    } else if ((flags & 0x10000000) && lbl_3_data_B8 == -1) {
        fn_3_4218();
        lbl_3_data_B8 = fn_1_3F8C("CD_FZCarSelDisp", (TaskCallback)fn_3_29508, 0, 8);
    } else if ((flags & 0x08000000) && lbl_3_data_B8 == -1) {
    } else if ((flags & 0x04000000) && lbl_3_data_B8 == -1) {
        fn_3_4C58();
        lbl_3_data_B8 = fn_1_3F8C("CD_SaveNoSel", (TaskCallback)fn_3_29C94, 0, 8);
    } else if ((flags & 0x01000000) && lbl_3_data_B8 == -1) {
        fn_1_47F74(163);
        lbl_3_data_B8 = fn_1_3F8C("CD_ShopTopDisp", (TaskCallback)fn_3_2AAF4, 0, 8);
    }
}

/* ==== fn_3_381C ==== */
typedef struct {
    s32 unk_0;
    s32 unk_4;
    s32 unk_8;
    u8 pad_C[0xE4];
    u32 unk_F0;
    u8 pad_F4[0x20];
    u32 unk_114;
    u8 pad_118[8];
    s32 unk_120;
} ObjA;

typedef struct {
    u8 pad_0[0x850];
    void *unk_850;
    u8 pad_854[0x3B28];
    u8 unk_437C;
    u8 pad_437D[0x23];
    u32 unk_43A0;
    u8 unk_43A4;
    u8 pad_43A5[3];
    u32 unk_43A8;
} ObjB;

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */



void fn_3_381C(void) {
    s32 res;

    if (fn_1_1310E0() != 0) {
        return;
    }
    if (lbl_3_bss_120 == -1) {
        fn_1_4C10();
    }
    if ((lbl_3_bss_F0.status & 0x80000000) && !(lbl_3_bss_F0.status & 0x1) && !(lbl_3_bss_F0.flags & 0x2)) {
        res = 1;
    } else if (fn_1_4C10() != 0) {
        res = 1;
    } else {
        res = 0;
    }
    if (res != 0) {
        return;
    }
    if (lbl_3_bss_120 != -1) {
        lbl_1_bss_96A = lbl_3_bss_120;
        lbl_3_bss_120 = -1;
        return;
    }
    if (lbl_3_bss_0 != 0) {
        save_unk_24 = 1;
        lbl_3_bss_0 = 0;
        fn_1_131050(lbl_3_bss_140, save_slot);
        return;
    }
    if (lbl_3_bss_4 != 0) {
        save_unk_24 = 1;
        lbl_3_bss_4 = 0;
        fn_1_131050(lbl_3_bss_140, 4);
        return;
    }
    if (lbl_3_bss_8 != 0) {
        save_unk_28 = 1;
        save_unk_24 = 1;
        lbl_3_bss_8 = 0;
        fn_1_1310B8();
        return;
    }
    if (fn_1_1310E0() != 0) {
        return;
    }
    lbl_3_bss_120 = 0x5f;
    {
        u32 *p = &lbl_3_data_B4;
        if ((s32)*p != -1) {
            lbl_3_bss_120 = *p;
            *p = -1;
        }
    }
    if ((lbl_3_bss_120 == 0x5f && !(lbl_3_bss_F0.flags & 0x04000000)) || (lbl_3_bss_F0.flags & 0x01000000)) {
        fn_1_4A00(0, 0xf, (void *)lbl_3_bss_20850);
        lbl_3_bss_243A8 = 0;
    } else if (lbl_3_bss_120 == 0x5f && (lbl_3_bss_F0.flags & 0x04000000)) {
        lbl_3_bss_F0.flags |= 0x02000000;
    }
}

/* ==== fn_3_39F0 ==== */

struct Selection {
    u8 pad_0[8];
    s16 unk_8;
};
struct State {
    u8 pad_0[0x4374];
    void (*unk_4374)(u32);
    u32 unk_4378;
    u8 pad_437C[0x24];
    s32 unk_43A0;
    u8 unk_43A4;
    u8 pad_43A5[0x1B];
    u8 unk_43C0[1];
};

void fn_3_39F0(void) {
    if ((s32)fn_1_B7F08() == 1 && save_unk_28 == 0 || save_unk_24 == 0) {
        fn_80008BA8(&lbl_3_bss_140[lbl_3_bss_F0.index], &lbl_3_bss_243C0, sizeof(CustomizePlayer));
    } else if ((s32)fn_1_B7F08() != 0 && save_unk_28 != 0) {
        fn_1_F7954();
    } else {
        if (lbl_3_bss_24374 != 0) {
            lbl_3_bss_24374(lbl_3_bss_24378);
            lbl_3_bss_24374 = 0;
        }
        fn_80008BA8(&lbl_3_bss_243C0, &lbl_3_bss_140[lbl_3_bss_F0.index], sizeof(CustomizePlayer));
    }
    fn_1_131004();
    fn_3_3438();
}

MenuEntry lbl_3_data_16B8[4] = {
    {2, 3, 95, "\203K\203\214\201[\203W"},
    {2, 4, 100, "\203G\203\223\203u\203\214\203\200"},
    {2, 5, 110, "\203V\203\207\203b\203v"},
    {0, 0, -1, ""},
};
MenuEntry lbl_3_data_1748[5] = {
    {2, 3, 97, "\203G\203f\203B\203b\203g\203J\201[\202P"},
    {2, 4, 97, "\203G\203f\203B\203b\203g\203J\201[\202Q"},
    {2, 5, 97, "\203G\203f\203B\203b\203g\203J\201[\202R"},
    {2, 6, 97, "\203G\203f\203B\203b\203g\203J\201[\202S"},
    {0, 0, -1, ""},
};

/* ==== fn_3_3AE8 ==== */

typedef struct {
    u8 pad_0[0x4];
    u8 unk_4;
} Obj_1_bss_970_np_fn_3_3AE8;



/* Retail literal pool (lbl_3_rodata_0 .. 0xF8), primed in first-use order. */

/* Wraps a menu cursor into [0, max]. */

void fn_3_3AE8(s16 arg0, MenuEntry *arg1, s16 arg2) {
    CustomizeState *state;
    s16 idx;
    u16 i;
    f32 x;
    f32 y;

    state = &lbl_3_bss_F0;
    idx = state->controller;
    i = 0;
    if (fn_1_4C10() == 0 && ((lbl_1_bss_9F8[idx].held.analog >> 9) & 1) == 0) {
        if (arg1 != NULL) {
            s16 player = state->controller;
            s16 d = 0;
            s32 sel;
            s32 max;
            if (PAD_BIT(lbl_1_bss_9F8[player].repeat.buttons, 0) || PAD_BIT(lbl_1_bss_9F8[player].repeat.analog, 0) ||
                PAD_BIT(lbl_1_bss_9F8[player].repeat.buttons, 3) || PAD_BIT(lbl_1_bss_9F8[player].repeat.analog, 3)) {
                d = -1;
            }
            if (PAD_BIT(lbl_1_bss_9F8[player].repeat.buttons, 1) || PAD_BIT(lbl_1_bss_9F8[player].repeat.analog, 1) ||
                PAD_BIT(lbl_1_bss_9F8[player].repeat.buttons, 2) || PAD_BIT(lbl_1_bss_9F8[player].repeat.analog, 2)) {
                d++;
            }
            max = arg0;
            sel = lbl_1_bss_970.unk_4 + d;
            if (sel > max) {
                sel = 0;
            } else if (sel < 0) {
                sel = max;
            }
            lbl_1_bss_970.unk_4 = sel;
        }
        if ((lbl_1_bss_9F8[idx].pressed.buttons >> 8) & 1) {
            lbl_3_bss_2C580 = arg1[lbl_1_bss_970.unk_4].unk_2;
            fn_1_4A00(0, 15, lbl_3_bss_20850);
            lbl_3_data_A8[0] = 15;
            lbl_1_bss_6EAB4 |= 0x24;
        }
    }
    if ((lbl_1_bss_9F8[0].pressed.buttons >> 9) & 1) {
        fn_1_4A00(0, 15, lbl_3_bss_20850);
        lbl_3_data_A8[0] = 16;
        lbl_3_bss_2C580 = arg2;
        lbl_1_bss_6EAB4 |= 0x24;
    }
    if (lbl_3_data_A8[0] > 0) {
        if (--lbl_3_data_A8[0] == 0) {
            lbl_1_bss_96A = lbl_3_bss_2C580;
            fn_3_0(lbl_3_bss_F0.index, 1);
            return;
        }
    }
    fn_1_49410();
    fn_1_495D8(2, 2, 1.0f);
    if (arg1 == lbl_3_data_1748) {
        return;
    }
    for (; arg1[i].unk_2 != -1; i++) {
        MenuEntry *e = &arg1[i];
        x = (e->unk_0 * 24 + 50);
        y = (e->unk_1 * 24 + 50);
        fn_1_496FC(x, y);
        fn_1_4AE0C("%s", e->unk_4);
        if (i == lbl_1_bss_970.unk_4) {
            fn_1_496FC(x - 24.0f - 4.0f, y);
            {
                GXColor c = {0xFF, 0x00, 0x00, 0x00};
                fn_1_49514(c);
            }
            fn_1_4A0D8("\x81\x84");
            {
                GXColor c = {0xFF, 0xFF, 0xFF, 0x00};
                fn_1_49514(c);
            }
        }
    }
}

/* ==== fn_3_3E58 ==== */


void fn_3_3E58(void) {
    fn_1_4A00(1, 15, lbl_3_bss_20850);
    lbl_3_bss_243A8 = 0;
    lbl_3_data_C4 = -1;
    fn_1_435C(lbl_3_bss_20850);
    if (lbl_3_data_B8 == -1) {
        lbl_3_data_B8 = fn_1_3F8C("CustomizeTopDisp", (TaskCallback)fn_3_2C164, 0, 8);
    }
    fn_1_A176C(*lbl_1_bss_6EAD0, 46);
    lbl_3_bss_120 = -1;
    fn_1_47F74(133);
    fn_1_47F74(161);
}

/* ==== fn_3_3F20 ==== */


extern u32 lbl_801A66A8;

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
    CustomizeState *pObj;

    err = 0;
    idx = lbl_3_bss_F0.controller;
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
        lbl_3_bss_243A8 = 0;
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
    flags = lbl_3_bss_F0.status;
    if ((flags & (~((u32)-1 >> 1))) != 0 &&
        (flags & 1) == 0 &&
        (lbl_3_bss_F0.flags & 2) == 0) {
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

/* ==== fn_3_41B0 ==== */

void fn_3_41B0(void) {
    if (lbl_3_data_B8 != -1) {
        fn_1_435C(lbl_3_bss_20850);
        fn_1_426C(lbl_3_data_B8);
        lbl_3_data_B8 = -1;
    }
    fn_1_48140(0x85);
    fn_1_48140(0xa1);
}

/* ==== fn_3_4218 ==== */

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

/* ==== fn_3_4380 ==== */


typedef struct {
    u8 pad_0[0x9E];
    u8 controller;
} Obj_1_bss_8B3A0;
extern s16 lbl_1_bss_966;
extern Obj_1_bss_8B3A0 lbl_1_bss_8B3A0;

void fn_3_4380(void) {
    s16 value, unused, lower, upper;
    s16 controller = lbl_3_bss_F0.controller;

    if (lbl_1_bss_966 != 93) {
        fn_1_4A00(1, 15, lbl_3_bss_20850);
        lbl_3_bss_243A8 = 0;
        if (lbl_3_data_B8 == -1) {
            fn_8006FDEC();
            lbl_3_data_B8 = fn_1_3F8C("CD_FZCarSelDisp", (TaskCallback)fn_3_29508, 0, 8);
        }
        fn_3_4218();
        lbl_3_bss_20.scroll = 0;
    }
    lbl_3_bss_140[lbl_3_bss_F0.index].flags |= 0x80000000;
    lbl_3_bss_140[lbl_3_bss_F0.index].flags &= ~0x40000000;
    fn_1_152208(lbl_3_data_54, 42, lbl_3_bss_2C584, 7, 7);
    lbl_1_bss_8B3A0.controller = controller;
    if (lbl_3_data_C4 == -1) {
        lbl_3_data_C4 = 6;
    } else {
        do {
            fn_1_152970(&value, &unused, lbl_3_data_C4, 0, lbl_3_bss_2C584, 7, 7);
            fn_3_7A08(&lower, &upper, 3);
            if (value < lower || value > upper) {
                lbl_3_bss_20.scroll--;
            }
        } while (value < lower || value > upper);
    }
    lbl_3_bss_120 = -1;
}

/* ==== fn_3_4538 ==== */




s32 fn_3_4538(void) {
    CustomizeState *state;
    s16 port;
    s32 result;
    s16 dx;
    s16 dy;
    s16 index;
    s16 prev;
    s32 found;
    s16 i;
    s16 lo, hi, x, y;

    state = &lbl_3_bss_F0;
    prev = lbl_3_data_C4;
    port = state->controller;
    index = state->index;
    result = 0;
    dx = 0;
    dy = 0;
    found = 0;
    for (i = 0; i < 41; i++) {
        if ((fn_1_8D5F0(i) & 0x10000000) && fn_1_F7BE4(i)) {
            found = 1;
            break;
        }
    }
    if (PAD_BIT(lbl_1_bss_9F8[port].repeat.buttons, 3) || PAD_BIT(lbl_1_bss_9F8[port].repeat.analog, 3)) {
        dx = -1;
    }
    if (PAD_BIT(lbl_1_bss_9F8[port].repeat.buttons, 2) || PAD_BIT(lbl_1_bss_9F8[port].repeat.analog, 2)) {
        dx++;
    }
    if (PAD_BIT(lbl_1_bss_9F8[port].repeat.buttons, 0) || PAD_BIT(lbl_1_bss_9F8[port].repeat.analog, 0)) {
        dy = -1;
    }
    if (PAD_BIT(lbl_1_bss_9F8[port].repeat.buttons, 1) || PAD_BIT(lbl_1_bss_9F8[port].repeat.analog, 1)) {
        dy++;
    }
    if (dy != 0 || dx != 0) {
        lbl_3_data_C4 = fn_1_152CB4(lbl_3_data_C4, dx, dy, lbl_3_bss_2C584, 7, 7);
        if (!found) {
            if (((u16)(lbl_3_data_C4 - 24) <= 2 || lbl_3_data_C4 == 27) && dx > 0 && prev == lbl_3_data_C4) {
                lbl_3_data_C4 = 30;
            }
        } else {
            if (lbl_3_data_C4 == 34 && dx > 0 && prev == lbl_3_data_C4) {
                lbl_3_data_C4 = 40;
            }
        }
    }
    if (prev != lbl_3_data_C4) {
        fn_1_A2D84(0xA9010000);
    }
    fn_1_152970(&x, &y, lbl_3_data_C4, 0, lbl_3_bss_2C584, 7, 7);
    fn_3_7A08(&lo, &hi, 3);
    if (x < lo || x > hi) {
        fn_3_BD00(dx, 0, dx * 10, 0x800000);
        lbl_3_bss_20.scroll -= dx;
    }
    if (fn_1_F7BE4(lbl_3_data_C4)) {
        s16 selection = lbl_3_data_C4;
        lbl_3_bss_140[index].unk_81A0 = selection;
        lbl_3_bss_140[index].unk_5 = selection;
    } else {
        lbl_3_bss_140[index].unk_81A0 = lbl_3_bss_243C0.unk_81A0;
        lbl_3_bss_140[index].unk_5 = lbl_3_bss_243C0.unk_81A0;
    }
    if (fn_1_F7BE4(lbl_3_data_C4) && fn_3_837C(state->index) == 1) {
        if (PAD_BIT(lbl_1_bss_9F8[port].pressed.buttons, 12) || PAD_BIT(lbl_1_bss_9F8[port].pressed.buttons, 11)) {
            result = 12;
            fn_1_A2D84(0xA9010100);
        } else if (PAD_BIT(lbl_1_bss_9F8[port].pressed.buttons, 8)) {
            result = 11;
            fn_1_A2D84(0xA9010100);
        }
    }
    if (PAD_BIT(lbl_1_bss_9F8[port].pressed.buttons, 9)) {
        result = -1;
        fn_1_A2D84(0xA9010200);
    }
    return result;
}

/* ==== fn_3_48E0 ==== */

typedef struct {
    s16 index;
} Sig_fn_3_AF8_Fn3AF8Arg;

typedef struct {
    u32 flags;   /* 0x00 */
    u32 unk_4;   /* 0x04 */
    s16 unk_8;   /* 0x08 */
    u8 pad_a[0x1A];
    u32 unk_24;  /* 0x24 */
    u8 pad_28[0x8];
} Fn3_48E0_State;



static inline int fn_3_48E0_busy(void) {
    u32 v = lbl_3_bss_F0.status;
    if ((v & 0x80000000) && !(v & 1) && !(lbl_3_bss_F0.flags & 2)) {
        return 1;
    }
    if (fn_1_4C10()) {
        return 1;
    }
    return 0;
}

void fn_3_48E0(void) {
    s32 prev;
    s16 res;

    if (lbl_3_bss_120 == -1) {
        fn_1_4C10();
    }
    if (fn_3_48E0_busy()) {
        return;
    }
    prev = lbl_3_bss_120;
    if (prev != -1) {
        lbl_3_bss_120 = -1;
        lbl_1_bss_96A = prev;
        return;
    }
    res = fn_3_4538();
    if (res == -1) {
        fn_80008BA8(&lbl_3_bss_140[lbl_3_bss_F0.index], &lbl_3_bss_243C0, sizeof(CustomizePlayer));
        lbl_3_bss_120 = 0x5f;
        return;
    }
    switch (res) {
    case 12:
        lbl_3_bss_0 = 1;
        lbl_3_bss_120 = 0x5d;
        fn_1_1280(1);
        lbl_3_data_B4 = 0x60;
        lbl_3_bss_24374 = fn_3_AF8;
        lbl_3_bss_24378 = &lbl_3_bss_F0.index;
        lbl_3_bss_F0.flags |= 0x10000000;
        break;
    case 11:
        lbl_3_bss_0 = 1;
        lbl_3_bss_120 = 0x5d;
        fn_1_1280(1);
        lbl_3_data_B4 = 0x5f;
        lbl_3_bss_24374 = fn_3_AF8;
        lbl_3_bss_24378 = &lbl_3_bss_F0.index;
        lbl_3_bss_F0.flags |= 0x10000000;
        break;
    }
}

/* ==== fn_3_4A84 ==== */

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

/* ==== fn_3_4BEC ==== */

void fn_3_4BEC(void) {
    if ((lbl_3_bss_F0.flags & 0x10000000) == 0) {
        fn_3_4A84();
        if (lbl_3_data_B8 != -1) {
            fn_1_435C(lbl_3_bss_20850);
            fn_1_426C(lbl_3_data_B8);
            lbl_3_data_B8 = -1;
        }
    }
}

/* ==== fn_3_4C58 ==== */

void fn_3_4C58(void) {
    s16 i;
    s16 j;
    for (i = 0; i < 4; i++) fn_3_5D84(i);
    fn_80008BEC(lbl_3_bss_2C70C, 0, 0xa4);

    for (j = 0; j < 4; j++) {
        s32 sounds[41] = {
            0x4a, 0x54, 0x38, 0x3e, 0x37, 0x55, 0x30, 0x35, 0x3a, 0x40, 0x44, 0x50, 0x33, 0x2e,
            0x31, 0x4f, 0x39, 0x3d, 0x4c, 0x3f, 0x48, 0x52, 0x45, 0x53, 0x3c, 0x56, 0x43, 0x42,
            0x32, 0x2f, 0x34, 0x36, 0x4d, 0x46, 0x41, 0x51, 0x4e, 0x47, 0x3b, 0x4b, 0x49,
        };
        CustomizePlayer *m = &lbl_3_bss_140[j];
        u32 flags = m->flags;
        if ((flags & 0x80000000) != 0 && (flags & 0x40000000) == 0) {
            if (lbl_3_bss_2C70C[m->unk_81A0] == 0) {
                fn_1_47F74(sounds[m->unk_81A0]);
                lbl_3_bss_2C70C[m->unk_81A0] = 1;
            }
        }
    }

    fn_80008BEC(lbl_3_bss_2C7C0, 0, sizeof(lbl_3_bss_2C7C0));
    for (i = 0; i < 4; i++) {
        CustomizePlayer *m = &lbl_3_bss_140[i];
        CustomizeModel *dst = &lbl_3_bss_2C7C0[i];
        CustomizeEntry *entry = &lbl_3_bss_20860[i];
        u8 *src = lbl_3_bss_21960[i];
        u8 v5 = m->unk_5;
        dst->unk_C = 0x80000000;
        if (m->unk_7 == 0) continue;
        if ((m->flags & 0x80000000) == 0) continue;
        if ((m->flags & 0x40000000) != 0) {
            m->unk_8 = 3;
            entry->unk_390 = 0x04000000;
            entry->unk_3A0 = src;
        } else {
            m->unk_5 = m->unk_81A0;
            if (m->unk_5 == 40) m->unk_8 = 3;
            else if (m->unk_5 == 4) m->unk_8 = 2;
            else m->unk_8 = 1;
        }
        if (m->unk_7 != 0 && m->unk_7 <= 4) {
            if (entry->unk_3A4 == 0) entry->unk_3A4 = fn_1_7F254(m, 2);
            entry->unk_3BA = 1;
            dst->unk_4 = 4;
            dst->entry = entry;
            dst->unk_10428 = fn_1_FDC00;
            dst->unk_1042C = fn_1_FD27C;
            dst->unk_10424 = fn_1_FD324;
            dst->unk_10420 = 0;
            dst->unk_C = 0x20000000;
            fn_1_FD844(m, dst);
            if ((m->flags & 0x40000000) != 0) {
                entry->unk_390 &= ~0x04000000;
                entry->unk_3A0 = 0;
            } else m->unk_5 = v5;
        }
    }
}

/* fn_1_14E9E4(i, entry) for each of the fn_1_14F014() 6D8C0 entries; a helper, so its counter gets its own
 * register, as in retail */
static inline void load_items(void) {
    s16 i;

    for (i = 0; i < fn_1_14F014(); i++) {
        fn_1_14E9E4(i, &lbl_3_bss_6D8C0[i]);
    }
}

/* ==== fn_3_4F08 ==== */


struct B0 {
    u8 pad_0[0x18];
    u16 unk_18;
};

struct F0 {
    u32 flags;
    u32 pad_4;
    s16 unk_8;
    s16 unk_A;
    s16 unk_C;
};


typedef struct lbl_3_bss_18_t {
    u16 unk_18;
    u8 pad_2[0x6];
} lbl_3_bss_18_t;

typedef struct lbl_3_bss_F0_t {
    u8 byte_F0;
    u8 pad_1[0x2f];
} lbl_3_bss_F0_t;

typedef struct lbl_3_bss_120_t {
    u8 byte_120;
    u8 pad_1[0x1f];
} lbl_3_bss_120_t;

void fn_3_4F08(void) {
    CustomizeState *f;
    CustomizeItem *q;
    s16 i;

    lbl_3_bss_18 = 10;
    f = &lbl_3_bss_F0;
    fn_3_0(f->index, 1);
    q = lbl_3_bss_6D8C0;
    for (i = 0; i < fn_1_14F014(); i++) {
        fn_1_14E9E4(i, q);
        q++;
    }
    fn_3_6F90();
    if (lbl_1_bss_966 == 0x5d && (lbl_3_bss_F0.flags & 0x2000000)) {
        fn_3_5A50();
        fn_3_4C58();
        lbl_3_bss_F0.flags &= ~0x2000000;
    } else {
        fn_3_4C58();
        fn_1_4A00(1, 0xf, lbl_3_bss_20850);
        lbl_3_bss_243A8 = 0;
        if ((s32)lbl_3_data_B8 == -1) {
            fn_8006FDEC();
            lbl_3_data_B8 = fn_1_3F8C("CD_SaveNoSel", (TaskCallback)fn_3_29C94, 0, 8);
        }
        fn_1_A176C(*lbl_1_bss_6EAD0, 8);
    }
    lbl_3_bss_120 = -1;
    lbl_3_bss_F0.unk_C = 0;
    if (lbl_1_bss_966 != 0x5d || !(lbl_3_bss_F0.flags & 0x2000000)) {
        fn_1_FE004();
        lbl_3_bss_6DD70 = 0;
    }
}

/* ==== fn_3_5070 ==== */
typedef struct {
    s16 unk_0;
    s16 unk_2;
    s16 unk_4;
    s16 player;
    s16 sel;
    s16 unk_A;
    s16 state;
    s16 values[4];
} CustomizeMenu;


/* value + delta clamped to [lo, hi]; the sum is formed inside so the operand
 * temporaries are created in retail's order (value load before the delta). */
static inline s32 stepMenuValue(s32 value, s32 delta, s16 lo, s16 hi) {
    s32 sum = value + delta;
    return sum < lo ? lo : (sum > hi ? hi : sum);
}

/* The value table of the menu record; the helper's local is numbered with the inlined body. */
static inline s16 *menuValues(void) { s16 *p = &lbl_3_bss_F0.unk_E; return p; }

s16 fn_3_5070(void) {
    s16 v;
    s16 player = lbl_3_bss_F0.controller;
    s16 *values;
    s16 dir;
    s16 lo;
    s16 hi;
    s16 result = 0;
    s16 prev;
    s16 old;
    s32 n;
    s16 state;
    prev = -1;

    n = lbl_3_bss_18 + 1;
    lbl_3_bss_18 = (n < 10) ? n : 10;

    state = lbl_3_bss_F0.unk_C;
    switch (state) {
    case 0:
        dir = 0;
        if ((PAD_BIT(lbl_1_bss_9F8[player].repeat.buttons, 0)) || (PAD_BIT(lbl_1_bss_9F8[player].repeat.analog, 0))) {
            dir = -1;
        }
        if ((PAD_BIT(lbl_1_bss_9F8[player].repeat.buttons, 1)) || (PAD_BIT(lbl_1_bss_9F8[player].repeat.analog, 1))) {
            dir++;
        }
        if (dir != 0) {
            fn_1_A2D84(0xA9010000);
            prev = lbl_3_bss_F0.index;
            lbl_3_bss_F0.index = ((lbl_3_bss_F0.index + dir) > 3) ? 0 : (((lbl_3_bss_F0.index + dir) < 0) ? 3 : (lbl_3_bss_F0.index + dir));
        }
        fn_3_0(lbl_3_bss_F0.index, 1);
        if (prev != -1) {
            s16 angles[4] = {0, 1, 2, 3};
            s16 from;
            s16 to;

            from = angles[prev] * 90;
            to = angles[lbl_3_bss_F0.index] * 90;
            if (dir < 0 && from < to) {
                from += 360;
            }
            if (dir > 0 && from > to) {
                to += 360;
            }
            fn_3_BD00((s16)(dir * 5), from, to, 0x40000000);
            return 0;
        }
        if (PAD_BIT(lbl_1_bss_9F8[player].pressed.buttons, 8)) {
            lbl_3_bss_F0.unk_C++;
            fn_1_A2D84(0xA9010100);
            fn_3_BD00(1, 0, 16, 0x20000000);
        } else if (PAD_BIT(lbl_1_bss_9F8[player].pressed.buttons, 9)) {
            fn_1_A2D84(0xA9010200);
            result = -1;
        }
        break;
    case 1:
        if (!(lbl_3_bss_140[lbl_3_bss_F0.index].flags & 0x80000000)) {
            lo = 0;
            hi = 1;
        } else {
            lo = 0;
            hi = 3;
            if (!(lbl_3_bss_140[lbl_3_bss_F0.index].flags & 0x40000000)) {
                lo = 2;
            }
        }
        values = menuValues();
        v = values[state];
        if (v < lo) {
            v = lo;
        } else if (v > hi) {
            v = hi;
        }
        values[state] = v;
        old = values[lbl_3_bss_F0.unk_C];
        dir = 0;
        if ((PAD_BIT(lbl_1_bss_9F8[player].repeat.buttons, 0)) || (PAD_BIT(lbl_1_bss_9F8[player].repeat.analog, 0))) {
            dir = -1;
        }
        if ((PAD_BIT(lbl_1_bss_9F8[player].repeat.buttons, 1)) || (PAD_BIT(lbl_1_bss_9F8[player].repeat.analog, 1))) {
            dir++;
        }
        /* Read the active menu state after polling input. */
        {
            s32 state = (s16)lbl_3_bss_F0.unk_C;
            values[state] = stepMenuValue(values[state], dir, lo, hi);
        }
        if (old != values[lbl_3_bss_F0.unk_C]) {
            fn_1_A2D84(0xA9010000);
        }
        if (PAD_BIT(lbl_1_bss_9F8[player].pressed.buttons, 8)) {
            if (!(lbl_3_bss_140[lbl_3_bss_F0.index].flags & 0x80000000)) {
                switch (values[lbl_3_bss_F0.unk_C]) {
                case 0:
                    result = 1;
                    break;
                case 1:
                    result = 2;
                    break;
                }
            } else {
                switch (values[lbl_3_bss_F0.unk_C]) {
                case 0:
                    result = 3;
                    break;
                case 1:
                    result = 4;
                    break;
                case 2:
                    result = 5;
                    break;
                case 3:
                    lbl_3_bss_6DD74 = 1;
                    result = 6;
                    lbl_3_bss_1D = 0;
                    break;
                }
                lbl_3_bss_F0.unk_C = 0;
            }
            fn_1_A2D84(0xA9010100);
        } else if (PAD_BIT(lbl_1_bss_9F8[player].pressed.buttons, 9)) {
            lbl_3_bss_F0.unk_C--;
            fn_1_A2D84(0xA9010200);
            fn_3_BD00(1, 0, 16, 0x10000000);
        }
        break;
    }
    return result;
}

/* ==== fn_3_5500 ==== */

/* retail reads and writes +0x0 as a word (lwz/stw), where globals.h types it as bytes */



/* the retail TU's .bss objects this function uses, likewise */

/* 1 when +0x24 bit 31 is set, +0x24 bit 0 and +0x0 bit 1 are clear, or fn_1_4C10 returns nonzero */
static inline s32 should_skip(void) {
    if ((lbl_3_bss_F0.status & 0x80000000) && !(lbl_3_bss_F0.status & 1) &&
        !(lbl_3_bss_F0.flags & 2)) {
        return 1;
    }
    if (fn_1_4C10() != 0) {
        return 1;
    }
    return 0;
}

/* the shared exit of results 1 to 5: next mode, then fn_1_FDFF4 and fn_1_4A00 */
static inline void result_exit(s32 next) {
    lbl_3_bss_120 = next;
    fn_1_FDFF4();
    fn_1_4A00(0, 15, lbl_3_bss_20850);
    lbl_3_bss_243A8 = 0;
}

void fn_3_5500(void) {
    s16 port;
    s16 result;
    u32 buttons;

    port = lbl_3_bss_F0.controller;
    if (lbl_3_bss_120 == -1) {
        fn_1_4C10();
    }
    if (should_skip()) {
        return;
    }

    if (lbl_3_bss_120 != -1) {
        if (!(lbl_3_bss_F0.flags & 0x04000000)) {
            if (lbl_3_data_B8 != -1) {
                fn_1_435C(lbl_3_bss_20850);
                fn_1_426C(lbl_3_data_B8);
                lbl_3_data_B8 = -1;
            }
            fn_3_5A50();
        }
        lbl_1_bss_96A = lbl_3_bss_120;
        lbl_3_bss_120 = -1;
        return;
    }

    if (lbl_3_bss_1D != 0) {
        CUSTOMIZE_CONFIRM_PANEL();
        customize_save_text(lbl_3_data_F00[lbl_801A66B4], 220.0f);
        fn_3_E64(&lbl_3_bss_6DD74);
        if ((PAD_BIT(lbl_1_bss_9F8[port].repeat.buttons, 0)) || (PAD_BIT(lbl_1_bss_9F8[port].repeat.analog, 0))) {
            lbl_3_bss_6DD74 = 0;
            fn_1_A2D84(0xA9011300);
        }
        if ((PAD_BIT(lbl_1_bss_9F8[port].repeat.buttons, 1)) || (PAD_BIT(lbl_1_bss_9F8[port].repeat.analog, 1))) {
            lbl_3_bss_6DD74 = 1;
            fn_1_A2D84(0xA9011300);
        }
        if (PAD_BIT(lbl_1_bss_9F8[port].pressed.buttons, 9)) {
            lbl_3_bss_6DD74 = 1;
        }
        buttons = lbl_1_bss_9F8[port].pressed.buttons;
        if (((buttons >> 8) & 1) || ((buttons >> 9) & 1)) {
            lbl_3_bss_1D = 0;
            if (lbl_3_bss_6DD74 == 0) {
                result = 6;
                fn_1_A2D84(0xA9010100);
            } else {
                fn_1_A2D84(0xA9010200);
                lbl_3_bss_120 = 0x5F;
                return;
            }
        } else {
            return;
        }
    } else {
        result = fn_3_5070();
        if (result == 6 && lbl_3_bss_1D == 0) {
            lbl_3_bss_1D = 1;
            return;
        }
    }

    if (result == -1) {
        lbl_3_bss_120 = 0x5C;
        return;
    }
    if (result != 0) {
        fn_80008BA8(&lbl_3_bss_243C0, &lbl_3_bss_140[lbl_3_bss_F0.index], sizeof(CustomizePlayer));
    }
    switch (result) {
    case 1:
        result_exit(0x6B);
        break;
    case 2:
        result_exit(0x60);
        break;
    case 3:
        result_exit(0x6B);
        break;
    case 4:
        result_exit(0x6C);
        break;
    case 5:
        result_exit(0x68);
        break;
    case 6:
        lbl_3_bss_6DD70 |= 1 << lbl_3_bss_F0.index;
        lbl_3_bss_0 = 1;
        lbl_3_bss_120 = 0x5D;
        fn_1_1280(1);
        fn_1_FDFF4();
        lbl_3_data_B4 = 0x5F;
        lbl_3_bss_F0.flags |= 0x04000000;
        lbl_3_bss_24374 = fn_3_B68;
        lbl_3_bss_24378 = &lbl_3_bss_F0.index;
        break;
    }
}

/* ==== fn_3_5A50 ==== */



void fn_3_5A50(void) {
    s16 i;
    for (i = 0; i < 4; i++) fn_3_5E88(i);
    {
        s32 sounds[41] = {
            0x4a, 0x54, 0x38, 0x3e, 0x37, 0x55, 0x30, 0x35, 0x3a, 0x40, 0x44, 0x50, 0x33, 0x2e,
            0x31, 0x4f, 0x39, 0x3d, 0x4c, 0x3f, 0x48, 0x52, 0x45, 0x53, 0x3c, 0x56, 0x43, 0x42,
            0x32, 0x2f, 0x34, 0x36, 0x4d, 0x46, 0x41, 0x51, 0x4e, 0x47, 0x3b, 0x4b, 0x49,
        };

        for (i = 0; i < 0x29U; i++) {
            if (lbl_3_bss_2C70C[i] != 0) fn_1_48140(sounds[i]);
        }
    }
    for (i = 0; i < 4; i++) {
        CustomizeEntry *entry = &lbl_3_bss_20860[i];
        u32 shift = 1;
        if (entry->unk_3A4 != 0) {
            /* WARNING: compiler-diff device, not original code: __rlwnm with the rotate amount in a register */
            if (PPC_RLWNM(lbl_3_bss_140[i].flags, shift, 31, 31)) {
                entry->unk_390 |= 0x04000000;
                fn_1_7F3AC(entry);
                entry->unk_390 &= ~0x04000000;
            } else fn_1_7F3AC(entry);
            entry->unk_3A4 = 0;
        }
    }
}

/* ==== fn_3_5B9C ==== */


void fn_3_5B9C(void) {
    s16 i;

    for (i = 0; i < 4; i++) {
        if (lbl_3_bss_6DD70 & (1 << i)) {
            fn_80008BEC(&lbl_3_bss_140[i], 0, sizeof(CustomizePlayer));
        }
    }

    fn_3_11FB4(save_slot, lbl_3_bss_F0.index, lbl_3_bss_140);
}

/* ==== fn_3_5C4C ==== */
void fn_3_5C4C(void) {
    lbl_1_bss_970.unk_4 = 0;
    fn_1_4A00(1, 15, lbl_3_bss_20850);
}

MenuEntry lbl_3_data_1814[4] = {
    {2, 3, 108, "\203J\203\211\201[\203`\203F\203\223\203W"},
    {2, 4, 107, "\203}\203V\203\223\203J\203X\203^\203}\203C\203Y"},
    {2, 5, 104, "\203G\203\223\203u\203\214\203\200\202\314\202\315\202\350\202\302\202\257"},
    {0, 0, -1, ""},
};

/* ==== fn_3_5C8C ==== */

void fn_3_5C8C(void) {
    fn_3_3AE8(2, lbl_3_data_1814, 0x5d);
}

/* ==== fn_3_5CBC ==== */

void fn_3_5CBC(void) {
    fn_8006CE1C(0.0f);
}

/* ==== fn_3_5CE4 ==== */

/* Places the camera. The positions are copied from the pointer parameters' own homes,
   as retail does (the bytes copied are the two pointers and the up vector). */
void fn_3_5CE4(Vec3 *pos, Vec3 *target) {
    Vec3 up = {0.0f, 1.0f, 0.0f};

    fn_80008BA8(&lbl_3_bss_6DD78.pos, &pos, sizeof(Vec3));
    fn_80008BA8(&lbl_3_bss_6DD78.target, &target, sizeof(Vec3));
    lbl_3_bss_6DD78.up = up;
    fn_1_A6FE8();
    fn_1_DCE60(&lbl_3_bss_6DD78);
}

/* ==== fn_3_5D84 ==== */




void fn_3_5D84(s16 index) {
    lbl_3_bss_20860[index].value = -1;
    if (lbl_3_bss_140[index].flags & 0x80000000) {
        if (!(lbl_3_bss_140[index].flags & 0x40000000)) {
            lbl_3_bss_20860[index].value = (s16)fn_1_80CC4(lbl_3_bss_140[index].unk_5, 1, 0, &lbl_3_bss_20860[index]);
        } else {
            if (lbl_1_bss_6D82C == 0) {
                fn_1_12AB38("vehicle/");
                lbl_1_bss_6D82C = fn_1_D3884("carcmntex.tpl");
                fn_1_12AB38("..");
            }
            fn_1_14DB48(&lbl_3_bss_140[index].flags, lbl_3_bss_21960[index], 1U << lbl_3_bss_20848);
        }
    }
}

/* ==== fn_3_5E88 ==== */





void fn_3_5E88(s16 index) {
    if (lbl_3_bss_20860[index].value != -1) {
        fn_1_80F1C((s16)lbl_3_bss_20860[index].value, &lbl_3_bss_20860[index]);
        lbl_3_bss_20860[index].value = -1;
    }

    fn_1_14DBCC(lbl_3_bss_21960[index]);

    if (lbl_1_bss_6D82C != 0) {
        fn_80071718(lbl_1_bss_6D82C);
        lbl_1_bss_6D82C = 0;
    }
}

/* ==== fn_3_5F28 ==== */
void fn_3_5F28(void) {
    s16 i;

    for (i = 0; i < 41; i++) {
        fn_1_80058(i, &lbl_3_bss_7DB60[i]);
        lbl_3_bss_7DB60[i].id = i;
        lbl_3_bss_7DB60[i].flags = 0;
        lbl_3_bss_7DB60[i].flags |= 0x10;
        lbl_3_bss_7DB60[i].mask = 1 << lbl_3_data_11D0;
    }
    lbl_3_data_11D4 = fn_1_12A32C("vehicle/vehicle_sel.arc.lz");
    fn_1_12A2B8(1);
    fn_1_80C18(lbl_3_bss_20854, lbl_3_bss_7DB60, 41);
    fn_1_12A2B8(0);
    for (i = 0; i < 41; i++) {
        lbl_3_bss_20854[i].value = lbl_3_data_11D4;
    }
}

/* ==== fn_3_60C8 ==== */

void fn_3_60C8(void) {
    s16 i;

    if (lbl_3_data_11D4 != -1) {
        fn_1_12A2B8(1);
        fn_1_12A2D0(lbl_3_data_11D4);
    } else {
        fn_1_12A2B8(0);
    }
    for (i = 0; i < 41; i++) {
        fn_1_7F934(&lbl_3_bss_20854[i]);
    }
    if (lbl_1_bss_6D82C != 0) {
        fn_80071718(lbl_1_bss_6D82C);
        lbl_1_bss_6D82C = 0;
    }
    if (lbl_3_data_11D4 != -1) {
        fn_1_12A734(lbl_3_data_11D4);
    }
    lbl_3_data_11D4 = -1;
    fn_1_12A2B8(0);
}

/* ==== fn_3_61B8 ==== */
void fn_3_61B8(void) {
    if (lbl_3_data_B8 == -1) {
        fn_8006FDEC();
        lbl_3_data_B8 = fn_1_3F8C("CD_ShopTopDisp", (TaskCallback)fn_3_2AAF4, 0, 8);
    }
    fn_1_4A00(1, 15, lbl_3_bss_20850);
    lbl_3_bss_243A8 = 0;
    lbl_3_bss_120 = -1;
    fn_1_47F74(163);
    fn_1_A176C(*lbl_1_bss_6EAD0, 15);
    fn_1_15BB34(&lbl_3_data_115C);
}

/* ==== fn_3_6270 ==== */



static inline int input_blocked(CustomizeState *obj) {
    if ((obj->status & 0x80000000) && !(obj->status & 1) && !(obj->flags & 2)) {
        return 1;
    }
    if (fn_1_4C10()) {
        return 1;
    }
    return 0;
}

/* the pad part as a helper: its locals take their own registers, as in retail */
static inline void pad_input(void) {
    s16 horiz;
    s16 vert;
    s32 port;
    s32 next;

    horiz = 0;
    vert = 0;
    port = lbl_3_bss_F0.controller;
    if ((lbl_1_bss_9F8[port].repeat.buttons >> 3) & 1 || (lbl_1_bss_9F8[port].repeat.analog >> 3) & 1) {
        vert--;
        fn_1_A2D84(0xA9010000);
        lbl_801A66A8 = 0;
    }
    if ((lbl_1_bss_9F8[port].repeat.buttons >> 2) & 1 || (lbl_1_bss_9F8[port].repeat.analog >> 2) & 1) {
        vert++;
        fn_1_A2D84(0xA9010000);
        lbl_801A66A8 = 0;
    }
    next = lbl_3_bss_20844 + vert;
    lbl_3_bss_20844 = next > 2 ? 0 : (next < 0 ? 2 : next);

    if ((lbl_1_bss_9F8[port].pressed.buttons >> 9) & 1) {
        horiz = -1;
        fn_1_A2D84(0xA9010200);
    }
    if ((lbl_1_bss_9F8[port].pressed.buttons >> 8) & 1) {
        horiz = 1;
        fn_1_A2D84(0xA9010100);
    }

    if (horiz == -1) {
        if (lbl_3_bss_8 != 0) {
            lbl_3_bss_120 = 0x5D;
            fn_1_1280(1);
            lbl_3_data_B4 = 0x5C;
            lbl_3_bss_F0.flags |= 0x1000000;
        } else {
            fn_1_4A00(0, 15, lbl_3_bss_20850);
            lbl_3_bss_243A8 = 0;
            lbl_1_bss_6EAB4 |= 0x24;
            lbl_3_bss_120 = 0x5C;
        }
    } else if (horiz != 0) {
        switch (lbl_3_bss_20844) {
        case 0:
            fn_1_4A00(0, 15, lbl_3_bss_20850);
            lbl_3_bss_243A8 = 0;
            lbl_3_bss_120 = 0x6D;
            break;
        case 1:
            fn_1_4A00(0, 15, lbl_3_bss_20850);
            lbl_3_bss_243A8 = 0;
            lbl_3_bss_120 = 0x67;
            break;
        case 2:
            fn_1_4A00(0, 15, lbl_3_bss_20850);
            lbl_3_bss_243A8 = 0;
            lbl_3_bss_120 = 0x6F;
            break;
        }
    }
}

void fn_3_6270(void) {
    s32 prev;

    fn_3_679C();
    if (lbl_3_bss_120 == -1) {
        fn_1_4C10();
    }
    if (input_blocked(&lbl_3_bss_F0)) {
        return;
    }
    prev = lbl_3_bss_120;
    if (prev != -1) {
        lbl_3_bss_120 = -1;
        lbl_1_bss_96A = prev;
        return;
    }

    pad_input();
}

/* ==== fn_3_6540 ==== */

void fn_3_6540(void) {
    if (lbl_1_bss_96A != 0x5d) {
        if (lbl_3_data_B8 != -1) {
            fn_1_435C(lbl_3_bss_20850);
            fn_1_426C(lbl_3_data_B8);
            lbl_3_data_B8 = -1;
        }
        fn_1_48140(0xa3);
    }
}

/* WARNING: compiler-diff device, not original code: literal primer. Retail keeps the strings
   (.data 0x18C4..0x18E3) and literals (.rodata 0x254..0x25F) of a function mwld stripped here,
   apparently a pilot-face loader; its body is unknown. */
static void customize_layout_rodata_face(volatile f32 *o, const char *volatile *s, volatile GXColor *c) { /* fzgx-allow: S2 layout stub sink */
    GXColor white = {255, 255, 255, 255};
    s[0] = "chara";
    s[0] = "%s_face.tpl";
    s[0] = "%s_face.gma";
    *c = white;
    o[0] = 200.0f;
    o[0] = 0.6f;
}

/* ==== fn_3_65B0 ==== */


void fn_3_65B0(u32 value) {
    switch ((u16)value) {
    case 0:
        fn_1_F7D6C();
        fn_1_F7E24();
        break;
    case 1:
        fn_1_F7D18();
        fn_1_F7DC0();
        break;
    case 2:
        if (fn_1_F8A38(0) == 0) {
            fn_1_F8AD4(0);
        }
        fn_1_F8A58(0);
        if (fn_1_F8A38(1) == 0) {
            fn_1_F8AD4(1);
        }
        fn_1_F8A58(1);
        if (fn_1_F8A38(2) == 0) {
            fn_1_F8AD4(2);
        }
        fn_1_F8A58(2);
        if (fn_1_F8A38(3) == 0) {
            fn_1_F8AD4(3);
        }
        fn_1_F8A58(3);
        if (fn_1_F8A38(4) == 0) {
            fn_1_F8AD4(4);
        }
        fn_1_F8A58(4);
        if (fn_1_F8A38(5) == 0) {
            fn_1_F8AD4(5);
        }
        fn_1_F8A58(5);
        break;
    case 3:
        fn_1_F83F0(0x11);
        fn_1_F83F0(0x26);
        fn_1_F83F0(0x34);
        break;
    case 4:
        fn_1_F83F0(0x16);
        fn_1_F83F0(0x30);
        fn_1_F83F0(0x3e);
        break;
    case 5:
        fn_1_F83F0(8);
        fn_1_F83F0(0x2c);
        fn_1_F83F0(0x49);
        break;
    case 6:
        fn_1_F83F0(0xb);
        fn_1_F83F0(0x2e);
        fn_1_F83F0(0x39);
        break;
    case 7:
        fn_1_F83F0(1);
        fn_1_F83F0(0x1a);
        fn_1_F83F0(0x46);
        break;
    case 8:
        if (fn_1_F8C50(1) == 0) {
            fn_1_F8C74(1);
        }
        fn_1_F8C00(1);
        break;
    case 9:
        if (fn_1_F8C50(0) == 0) {
            fn_1_F8C74(0);
        }
        fn_1_F8C00(0);
        break;
    }
}


/* ==== fn_3_679C ==== */


void fn_3_679C(void) {
    u32 button = fn_1_15BBC4();

    if ((u16)button != 0xFFFF) {
        if (lbl_3_bss_7E080 == 0) {
            lbl_3_bss_7E080 = 1;
            fn_3_65B0(button);
            fn_1_A2D84(0xA9000400);
            lbl_3_bss_8 = 1;
        }
    } else {
        lbl_3_bss_7E080 = 0;
    }
}

/* ==== fn_3_680C ==== */

typedef struct {
    u8 pad_0[0x324];
    u32 unk_324;
    u8 pad_328[0x118];
} Slot_3_bss_20854;


typedef struct {
    u8 pad_0[0xC2];
    s16 unk_C2;
    s16 unk_C4;
    u8 pad_C6[0xA];
} fn_3_680C_Obj_3_bss_20;

/* the retail TU's .data objects this function uses, at their retail offsets */


void fn_3_680C(void) {
    s16 i;
    s16 count;
    s16 lo;
    s16 hi;

    fn_3_5F28();

    if (lbl_3_data_B8 == -1) {
        fn_8006FDEC();
        lbl_3_data_B8 = fn_1_3F8C("CD_ItemShopDisp", (TaskCallback)fn_3_2B268, 0, 8);
    }
    fn_1_4A00(1, 15, lbl_3_bss_20850);
    lbl_3_bss_243A8 = 0;
    lbl_3_bss_120 = -1;

    i = 0;
    count = 0;
    for (; i < 44; i++) {
        if (fn_1_F9244(i) != 0) {
            fn_1_F8D5C(i, &lbl_3_bss_7E084[count++]);
        }
    }
    lbl_3_bss_7E23C = count;

    lbl_3_bss_20.index = 0;
    lbl_3_bss_20.scroll = 0;
    for (i = 0; i < lbl_3_bss_20.index; i++) {
        fn_3_7A08(&lo, &hi, 5);
        if (lbl_3_bss_20.index > hi) {
            lbl_3_bss_20.scroll--;
        }
    }
    if (lbl_3_bss_7E23C > 0 && lbl_3_bss_7E084[lbl_3_bss_20.index].unk_2 == 1) {
        fn_1_7B2E8(lbl_3_bss_7E084[lbl_3_bss_20.index].unk_6);
    }
    fn_1_47F74(0xA3);
    lbl_3_bss_C = 0;
}

/* ==== fn_3_6AC4 ==== */



/* one frame of the 7E084 list (7E23C entries) for the pad in F0's unk_6: the pad's 0x10/0x12 bits 3 and 2 move the
 * cursor (bss_20 +0xC2) up and down, clamped to the list; on a move, sound 0xA9010000 (sound_play), course_unload when
 * the old entry's unk_2 is 1 and course_map_load(unk_6) when the new one's is; scrolls (fn_3_BD00, +0xC4) when the
 * cursor leaves the rows fn_3_7A08 reports. Bit 8 of +0x8 takes the entry's unk_4 from 7F0C0 +0x48F8 when
 * fn_1_F9028(unk_0) is 0 and the amount covers it. Returns -1 when bit 9 of +0x0 is set, else 0 */
s16 fn_3_6AC4(void) {
    s16 old;
    s16 lo;
    s32 d;
    s16 id;
    s16 delta;
    s16 hi;
    s16 cost;
    s16 port;

    port = lbl_3_bss_F0.controller;
    delta = 0;
    if (PAD_BIT(lbl_1_bss_9F8[port].repeat.buttons, 3) || PAD_BIT(lbl_1_bss_9F8[port].repeat.analog, 3)) {
        delta = -1;
    }
    if (PAD_BIT(lbl_1_bss_9F8[port].repeat.buttons, 2) || PAD_BIT(lbl_1_bss_9F8[port].repeat.analog, 2)) {
        delta++;
    }

    d = delta;
    old = lbl_3_bss_20.index;
    {
        s32 cur;

        cur = old;
        cur += d;
        if (cur < 0) {
            cur = 0;
        } else if (cur > lbl_3_bss_7E23C - 1) {
            cur = lbl_3_bss_7E23C - 1;
        }
        lbl_3_bss_20.index = cur;

        if (old != (s16)cur && lbl_3_bss_7E23C > 0) {
            /* byte offset, so retail's addi; lhax form */
            if (*(s16 *)((u8 *)lbl_3_bss_7E084 + old * 10 + 2) == 1) {
                fn_1_7B4C0();
            }
            if (lbl_3_bss_7E084[lbl_3_bss_20.index].unk_2 == 1) {
                fn_1_7B2E8(lbl_3_bss_7E084[lbl_3_bss_20.index].unk_6);
            }
            fn_1_A2D84(0xA9010000);
            lbl_801A66A8 = 0;
            fn_3_7A08(&lo, &hi, 5);
            if (lbl_3_bss_20.index < lo || lbl_3_bss_20.index > hi) {
                fn_3_BD00(delta, 0, (s16)(d * 10), 0x08000001);
                lbl_3_bss_20.scroll -= delta;
            }
        }
    }
    if (PAD_BIT(lbl_1_bss_9F8[port].pressed.buttons, 8) && lbl_3_bss_7E23C > 0) {
        CustomizeCourse *entry = &lbl_3_bss_7E084[lbl_3_bss_20.index];

        cost = entry->unk_4;
        id = entry->unk_0;
        if (fn_1_F9028(id) == 0 && lbl_1_bss_7F0C0.unk_48F8 >= cost) {
            lbl_1_bss_7F0C0.unk_48F8 -= cost;
            fn_1_F946C(id);
            fn_1_F9888(id);
            lbl_3_bss_8 = 1;
            fn_1_A2D84(0xA9010100);
            lbl_3_bss_C = 1;
        } else {
            fn_1_A2D84(0xA9011400);
        }
    }

    if (PAD_BIT(lbl_1_bss_9F8[port].held.buttons, 9)) {
        fn_1_A2D84(0xA9010200);
        return -1;
    }
    return 0;
}

/* ==== fn_3_6D2C ==== */




void fn_3_6D2C(void) {
    u32 flags;
    s32 ready;

    if (lbl_3_bss_120 == -1) {
        fn_1_4C10();
    }

    flags = lbl_3_bss_F0.status;
    if ((flags & (~((u32)-1 >> 1))) != 0 &&
        (flags & 1) == 0 &&
        (lbl_3_bss_F0.flags & 2) == 0) {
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

/* ==== fn_3_6E14 ==== */


struct Obj3_Idx {
    u8 pad_0[0xC2];
    s16 idx;
};

struct Obj3_Tab {
    u8 pad_0[0x850];
    u32 arg;
    u32 base;
};



typedef struct lbl_3_bss_C_t {
    s32 unk_C;
    u8 pad_4[0x8];
} lbl_3_bss_C_t;

typedef struct lbl_3_bss_20_t {
    u8 byte_20;
    u8 pad_1[0xcf];
} lbl_3_bss_20_t;

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */

static inline void fn_3_6E14_each(void) {
    s16 i;
    for (i = 0; i < 0x29; i++) {
        fn_1_7F934((void *)((u8 *)lbl_3_bss_20854 + i * 0x440));
    }
}

void fn_3_6E14(void) {
    s16 *arr = (s16 *)lbl_3_bss_7E084;

    if (arr[lbl_3_bss_20.index * 5 + 1] == 1) {
        fn_1_7B4C0();
    }

    if (lbl_3_data_11D4 != -1) {
        fn_1_12A2B8(1);
        fn_1_12A2D0(lbl_3_data_11D4);
    } else {
        fn_1_12A2B8(0);
    }

    fn_3_6E14_each();

    if (lbl_1_bss_6D82C != 0) {
        fn_80071718((void *)lbl_1_bss_6D82C);
        lbl_1_bss_6D82C = 0;
    }

    if (lbl_3_data_11D4 != -1) {
        fn_1_12A734(lbl_3_data_11D4);
    }

    lbl_3_data_11D4 = -1;
    fn_1_12A2B8(0);

    if (lbl_3_bss_8 != 0 && lbl_3_bss_C != 0) {
        fn_1_F9A80();
    }

    if (-1 != lbl_3_data_B8) {
        fn_1_435C(lbl_3_bss_20850);
        fn_1_426C(lbl_3_data_B8);
        lbl_3_data_B8 = -1;
    }

    fn_1_48140(0xa3);
}

/* ==== fn_3_6F90 ==== */


void fn_3_6F90(void) {
    s16 counts[3];
    s16 i;
    s32 row;

    fn_80008BEC(counts, 0, sizeof(counts));
    for (i = 0; i < fn_1_14F014(); i++) {
        row = lbl_3_bss_6D8C0[i].unk_2;
        fn_80008BA8(&lbl_3_bss_7E240[row][counts[row]], &lbl_3_bss_6D8C0[i], sizeof(CustomizeItem));
        counts[row]++;
    }
}

static inline void sort_items(s16 *counts) {
    s16 i;
    s32 row;

    fn_80008BEC(counts, 0, 3 * sizeof(s16));
    for (i = 0; i < fn_1_14F014(); i++) {
        row = lbl_3_bss_6D8C0[i].unk_2;
        fn_80008BA8(&lbl_3_bss_7E240[row][counts[row]], &lbl_3_bss_6D8C0[i], sizeof(CustomizeItem));
        counts[row]++;
    }
}

/* ==== fn_3_7038 ==== */


void fn_3_7038(void) {
    s16 i;
    s16 j;
    s16 total;
    s16 counts2[3];
    s16 counts1[3];
    s16 lo;
    s16 hi;

    fn_1_4A00(1, 15, lbl_3_bss_20850);
    lbl_3_bss_243A8 = 0;
    if (lbl_3_data_B8 == -1) {
        fn_8006FDEC();
        lbl_3_data_B8 = fn_1_3F8C("CD_PartsShopDisp", (TaskCallback)fn_3_23524, 0, 8);
    }

    load_items();
    sort_items(counts1);

    if (lbl_1_bss_6D82C == 0) {
        fn_1_12AB38("vehicle/");
        lbl_1_bss_6D82C = fn_1_D3884("carcmntex.tpl");
        fn_1_12AB38("..");
    }
    lbl_3_data_11D8 = fn_1_12A32C("vehicle_parts/parts_all.arc.lz");
    fn_1_12A2B8(1);
    fn_1_12A2C4(1);
    fn_1_14D994(lbl_3_bss_6DE20, 1 << lbl_3_bss_20848, 1);
    fn_1_12A2B8(0);
    fn_1_12A2C4(0);
    sort_items(counts2);

    lbl_3_bss_120 = -1;
    fn_1_151BDC(0);
    fn_3_78C8(1);

    lbl_3_bss_20.category = 0;
    lbl_3_bss_20.parts[0].id = lbl_3_bss_20.choices[0].items[0];
    lbl_3_bss_20.parts[1].id = lbl_3_bss_20.choices[1].items[0];
    lbl_3_bss_20.parts[2].id = lbl_3_bss_20.choices[2].items[0];
    total = 0;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < lbl_3_bss_20.choices[i].count; j++) {
            fn_1_14E9E4(lbl_3_bss_20.choices[i].items[j], &lbl_3_bss_7E6F0[total]);
            total++;
        }
    }
    lbl_3_bss_7EBA0 = total;

    lbl_3_bss_20.index = 0;
    lbl_3_bss_20.scroll = 0;
    for (i = 0; i < lbl_3_bss_20.index; i++) {
        fn_3_7A08(&lo, &hi, 6);
        if (lbl_3_bss_20.index > hi) {
            lbl_3_bss_20.scroll--;
        }
    }
    fn_1_47F74(0xA3);
    lbl_3_bss_C = 0;
}

/* ==== fn_3_7360 ==== */

typedef struct {
    u8 pad_0[0xC2];
    s16 unk_C2;
    s16 unk_C4;
    u8 pad_C6[0xA];
} Obj_3_bss_20;




/* one frame of the 7E084 list (7E23C entries) for the pad in F0's unk_6: the pad's 0x10/0x12 bits 3 and 2 move the
 * cursor (bss_20 +0xC2) up and down, clamped to the list; on a move, sound 0xA9010000 (sound_play), course_unload when
 * the old entry's unk_2 is 1 and course_map_load(unk_6) when the new one's is; scrolls (fn_3_BD00, +0xC4) when the
 * cursor leaves the rows fn_3_7A08 reports. Bit 8 of +0x8 takes the entry's unk_4 from 7F0C0 +0x48F8 when
 * fn_1_F9028(unk_0) is 0 and the amount covers it. Returns -1 when bit 9 of +0x0 is set, else 0 */
s16 fn_3_7360(void) {
    s32 cur;
    s32 max;
    s16 old;
    CustomizePanel *s;
    s16 lo;
    s32 d;
    s16 id;
    s16 delta;
    s16 hi;
    s16 cost;
    s16 port;

    port = lbl_3_bss_F0.controller;
    delta = 0;
    if (PAD_BIT(lbl_1_bss_9F8[port].repeat.buttons, 3) || PAD_BIT(lbl_1_bss_9F8[port].repeat.analog, 3)) {
        delta = -1;
    }
    if (PAD_BIT(lbl_1_bss_9F8[port].repeat.buttons, 2) || PAD_BIT(lbl_1_bss_9F8[port].repeat.analog, 2)) {
        delta++;
    }

    d = delta;
    s = &lbl_3_bss_20;
    old = s->index;
    cur = old;
    cur += d;
    if (cur < 0) {
        cur = 0;
    } else {
        max = lbl_3_bss_7EBA0 - 1;
        if (cur > max) {
            cur = max;
        }
    }
    s->index = cur;
        lbl_3_bss_18 = (lbl_3_bss_18 + 1 < 10) ? lbl_3_bss_18 + 1 : 10;
    if (old != s->index) {
        lbl_3_bss_18 = 0;
        fn_1_A2D84(0xA9010000);
        lbl_801A66A8 = 0;
        if (old != s->index) {
            fn_3_7A08(&lo, &hi, 6);
            if (s->index < lo || s->index > hi) {
                fn_3_BD00(delta, 0, (s16)(d * 10), 0x08000001);
                lbl_3_bss_20.scroll -= delta;
            }
        }
    }
    if (PAD_BIT(lbl_1_bss_9F8[port].pressed.buttons, 8)) {
        CustomizeItem *entry = &lbl_3_bss_7E6F0[s->index];

        id = entry->unk_0;
        cost = entry->unk_A;
        if (fn_1_F809C(id) == 0 && lbl_1_bss_7F0C0.unk_48F8 >= cost) {
            lbl_1_bss_7F0C0.unk_48F8 -= cost;
            fn_1_F8214(id);
            lbl_3_bss_8 = 1;
            fn_1_A2D84(0xA9010100);
            lbl_3_bss_C = 1;
        } else {
            fn_1_A2D84(0xA9011400);
        }
    }

    if (PAD_BIT(lbl_1_bss_9F8[port].held.buttons, 9)) {
        fn_1_A2D84(0xA9010200);
        return -1;
    }
    return 0;
}

/* ==== fn_3_7594 ==== */


void fn_3_7594(void) {
    u32 flags;
    s32 ready;

    if (lbl_3_bss_120 == -1) {
        fn_1_4C10();
    }

    flags = lbl_3_bss_F0.status;
    if ((flags & (~((u32)-1 >> 1))) != 0 &&
        (flags & 1) == 0 &&
        (lbl_3_bss_F0.flags & 2) == 0) {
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
        } else {
            fn_1_DCED0(&lbl_3_bss_6DD78);
            if (fn_3_7360() == -1) {
                fn_1_4A00(0, 15, lbl_3_bss_20850);
                lbl_3_bss_243A8 = 0;
                lbl_3_bss_120 = 110;
            }
        }
    }
}

/* ==== fn_3_7688 ==== */


void fn_3_7688(void) {
    if (lbl_3_bss_8 != 0 && lbl_3_bss_C != 0) {
        fn_1_F8580();
    }

    if (lbl_3_data_11D8 != -1) {
        fn_1_12A2B8(1);
        fn_1_12A2D0(lbl_3_data_11D8);
    }

    fn_1_14DC68(lbl_3_bss_6DE20, 25);
    fn_1_12A2B8(0);

    if (lbl_3_data_11D8 != -1) {
        fn_1_12A734(lbl_3_data_11D8);
    }

    lbl_3_data_11D8 = -1;

    if (lbl_3_data_B8 != -1) {
        fn_1_435C(lbl_3_bss_20850);
        fn_1_426C(lbl_3_data_B8);
        lbl_3_data_B8 = -1;
    }

    fn_1_48140(163);
}

/* ==== fn_3_7770 ==== */

void fn_3_7770(void) {
    fn_1_4A00(1, 0xf, lbl_3_bss_20850);
    lbl_3_data_A8[0] = (u16)-1;
}

/* ==== fn_3_77B0 ==== */


void fn_3_77B0(void) {
    if (((lbl_1_bss_9F8[0].pressed.buttons >> 9) & 1) != 0 && fn_1_4C10() == 0) {
        fn_1_4A00(0, 15, lbl_3_bss_20850);
        lbl_3_data_A8[0] = 0x10;
    }
    if (lbl_3_data_A8[0] > 0 && --lbl_3_data_A8[0] == 0) {
        lbl_1_bss_96A = 0x61;
    } else {
        fn_1_496FC(100.0f, 100.0f);
        fn_1_4AE0C("\202\310\202\334\202\246\202\360\202\253\202\337\202\304\202\255\202\276\202\263\202\242\n");
    }
}

/* ==== fn_3_7864 ==== */
// fn_3_7864: empty in retail (single blr).
void fn_3_7864(void) {
}

/* ==== fn_3_7868 ==== */
// fn_3_7868: empty in retail (single blr).
void fn_3_7868(void) {
}

/* ==== fn_3_786C ==== */
// fn_3_786C: empty in retail (single blr).
void fn_3_786C(void) {
}

/* ==== fn_3_7870 ==== */
void fn_3_7870(void) {
    if (lbl_3_data_B8 != -1) {
        fn_1_435C(lbl_3_bss_20850);
        fn_1_426C(lbl_3_data_B8);
        lbl_3_data_B8 = -1;
    }
}

/* ==== fn_3_78C8 ==== */

void fn_3_78C8(s32 enabled) {
    s16 i;
    s32 j;

    fn_80008BEC(lbl_3_bss_20.choices, 0, sizeof(lbl_3_bss_20.choices));
    for (i = 0; i < 75; i++) {
        if (enabled != 0) {
            if (fn_1_F8334(i) != 0 && (fn_1_14D6D8(i) & 0x40000000) == 0) {
                s16 row = fn_1_14F344(i);

                lbl_3_bss_20.choices[row].items[lbl_3_bss_20.choices[row].count++] = i;
            }
        } else if (fn_1_F809C(i) != 0) {
            s16 row = fn_1_14F344(i);

            lbl_3_bss_20.choices[row].items[lbl_3_bss_20.choices[row].count++] = i;
        }
    }
    for (j = 0; j < 3; j++) {
        lbl_3_bss_20.choices[j].items[lbl_3_bss_20.choices[j].count] = -1;
    }
}

/* ==== fn_3_7A08 ==== */
void fn_3_7A08(s16 *arg0, s16 *arg1, int arg2) {
    *arg0 = -lbl_3_bss_20.scroll;
    *arg1 = *arg0 + arg2 - 1;
}

/* ==== fn_3_7A30 ==== */

void fn_3_7A30(void) {
    fn_1_47F74(0x65);
    fn_1_47F74(0x6d);
    fn_1_47F74(0x80);
    fn_1_47F74(0x58);
    fn_1_47F74(0x69);
    fn_1_47F74(0x75);
    fn_1_47F74(0x64);
    fn_1_47F74(0x74);
    fn_1_47F74(0x63);
    fn_1_47F74(0x6c);
    fn_1_47F74(0x5a);
    fn_1_47F74(0x6e);
    fn_1_47F74(0x82);
    fn_1_47F74(0x6b);
    fn_1_47F74(0x79);
    fn_1_47F74(0x68);
    fn_1_47F74(0x6a);
    fn_1_47F74(0x59);
    fn_1_47F74(0x6f);
    fn_1_47F74(0x57);
    fn_1_47F74(0x72);
    fn_1_47F74(0x7e);
    fn_1_47F74(0x73);
    fn_1_47F74(0x71);
    fn_1_47F74(0x5b);
    fn_1_47F74(0x81);
    fn_1_47F74(0x62);
    fn_1_47F74(0x7a);
    fn_1_47F74(0x5d);
    fn_1_47F74(0x7c);
    fn_1_47F74(0x5c);
    fn_1_47F74(0x61);
    fn_1_47F74(0x60);
    fn_1_47F74(0x5e);
    fn_1_47F74(0x7f);
    fn_1_47F74(0x5f);
    fn_1_47F74(0x77);
    fn_1_47F74(0x70);
    fn_1_47F74(0x76);
    fn_1_47F74(0x78);
    fn_1_47F74(0x7d);
}

/* ==== fn_3_7B94 ==== */

void fn_3_7B94(void) {
    fn_1_48140(0x65);
    fn_1_48140(0x6d);
    fn_1_48140(0x80);
    fn_1_48140(0x58);
    fn_1_48140(0x69);
    fn_1_48140(0x75);
    fn_1_48140(0x64);
    fn_1_48140(0x74);
    fn_1_48140(0x63);
    fn_1_48140(0x6c);
    fn_1_48140(0x5a);
    fn_1_48140(0x6e);
    fn_1_48140(0x82);
    fn_1_48140(0x6b);
    fn_1_48140(0x79);
    fn_1_48140(0x68);
    fn_1_48140(0x6a);
    fn_1_48140(0x59);
    fn_1_48140(0x6f);
    fn_1_48140(0x57);
    fn_1_48140(0x72);
    fn_1_48140(0x7e);
    fn_1_48140(0x73);
    fn_1_48140(0x71);
    fn_1_48140(0x5b);
    fn_1_48140(0x81);
    fn_1_48140(0x62);
    fn_1_48140(0x7a);
    fn_1_48140(0x5d);
    fn_1_48140(0x7c);
    fn_1_48140(0x5c);
    fn_1_48140(0x61);
    fn_1_48140(0x60);
    fn_1_48140(0x5e);
    fn_1_48140(0x7f);
    fn_1_48140(0x5f);
    fn_1_48140(0x77);
    fn_1_48140(0x70);
    fn_1_48140(0x76);
    fn_1_48140(0x78);
    fn_1_48140(0x7d);
}

/* ==== fn_3_7CF8 ==== */


void fn_3_7CF8(void) {
    load_items();
    fn_3_6F90();
    if (lbl_1_bss_6D82C == 0) {
        fn_1_12AB38("vehicle/");
        lbl_1_bss_6D82C = fn_1_D3884("carcmntex.tpl");
        fn_1_12AB38("..");
    }
    lbl_3_data_11D8 = fn_1_12A32C("vehicle_parts/parts_all.arc.lz");
    fn_1_12A2B8(1);
    fn_1_12A2C4(1);
    fn_1_14D994(lbl_3_bss_6DE20, 1u << lbl_3_bss_20848, 1);
    fn_1_12A2B8(0);
    fn_1_12A2C4(0);
    fn_3_7A30();
}

/* ==== fn_3_7E5C ==== */


/* the position of the selected part in its category's list */
static inline s16 find_part(void) {
    s16 i;

    for (i = 0; i < lbl_3_bss_20.choices[lbl_3_bss_20.category].count; i++) {
        if (lbl_3_bss_20.choices[lbl_3_bss_20.category].items[i] == lbl_3_bss_20.parts[lbl_3_bss_20.category].id) {
            break;
        }
    }
    return i;
}

void fn_3_7E5C(void) {
    s16 i;
    s32 j;
    s16 n;
    s32 count;
    s16 k;

    lbl_3_bss_1A = 0;
    lbl_3_bss_1B = 0;
    lbl_3_bss_1C = 0;
    lbl_3_bss_7EBAC = fn_1_F7B80();
    fn_80008BA8(&lbl_3_bss_243C0, &lbl_3_bss_140[lbl_3_bss_F0.index], sizeof(CustomizePlayer));

    if (lbl_1_bss_966 != 0x5D) {
        fn_1_4A00(1, 15, lbl_3_bss_20850);
        lbl_3_bss_243A8 = 0;
        if (lbl_3_data_B8 == -1) {
            fn_8006FDEC();
            lbl_3_data_B8 = fn_1_3F8C("CD_PartsSelDisp", (TaskCallback)fn_3_255DC, 0, 8);
        }
        fn_3_7CF8();

        lbl_3_bss_20.category = 0;
        fn_3_0(lbl_3_bss_F0.index, 1);
        fn_1_151BDC(&lbl_3_bss_140[lbl_3_bss_F0.index]);
        fn_3_78C8(0);
        if (!(lbl_3_bss_140[lbl_3_bss_F0.index].flags & 0x40000000)) {
            for (i = 0; i < 3; i++) {
                for (j = 0; (s16)j < 1; j++) {
                    u32 v = fn_1_151BE8(lbl_3_bss_20.parts[i].id, j);

                    lbl_3_bss_20.parts[i].object[j] = v;
                    lbl_3_bss_140[lbl_3_bss_F0.index].parts[i].object[j] = v;
                }
            }
        }
    }

    lbl_3_bss_120 = -1;
    lbl_3_bss_140[lbl_3_bss_F0.index].unk_5 = lbl_3_bss_F0.index + 0x29;
    lbl_3_bss_140[lbl_3_bss_F0.index].unk_8 = 3;
    lbl_3_bss_20.index = find_part();
    lbl_3_bss_20.scroll = 0;
    for (i = 0; i < (count = lbl_3_bss_20.index); i++) {
        if (count > (s16)((s16)-lbl_3_bss_20.scroll + 5)) {
            lbl_3_bss_20.scroll--;
        }
    }

    lbl_3_bss_140[lbl_3_bss_F0.index].flags |= 0x80000000;
    lbl_3_bss_140[lbl_3_bss_F0.index].flags |= 0x40000000;
    n = 0;
    if (fn_1_F7BE4(30) != 0) {
        lbl_3_bss_7EBB0[n++] = 30;
    }
    for (i = 0; i < 41; i++) {
        if (i != 30 && fn_1_F7BE4(i) != 0) {
            lbl_3_bss_7EBB0[n++] = i;
        }
    }
    lbl_3_bss_7EC02 = n;
    if (lbl_3_bss_140[lbl_3_bss_F0.index].unk_7 <= 4) {
        fn_3_BA74();
        fn_1_FE5C4(lbl_3_bss_20.category, lbl_3_bss_6DE20, &lbl_3_bss_20, 0);
        fn_1_FE004();
        lbl_3_bss_7EC04 = 0;
    }
}

/* ==== fn_3_837C ==== */

s32 fn_3_837C(s16 index) {
    return memcmp(&lbl_3_bss_243C0, &lbl_3_bss_140[index], sizeof(CustomizePlayer)) != 0;
}

/* ==== fn_3_83CC ==== */

s16 fn_3_83CC(void)
{
    s16 result;
    s16 controller;
    s16 slot;
    s16 step;
    s16 newIndex;
    s16 oldIndex;
    s16 tabStep;
    s16 i;
    s32 j;

    result = 0;
    controller = lbl_3_bss_F0.controller;
    tabStep = 0;
    slot = lbl_3_bss_F0.index;
    step = 0;

    if ((PAD_BIT(lbl_1_bss_9F8[controller].repeat.analog, 8)))
        tabStep = -1;
    if ((PAD_BIT(lbl_1_bss_9F8[controller].repeat.analog, 9)))
        tabStep++;
    if (tabStep) {
        s32 category;
        lbl_801A66A8 = 0;
        fn_1_A2D84(0xA9010000);
        category = lbl_3_bss_20.category + tabStep;
        lbl_3_bss_20.category = category > 3 ? 0 : category < 0 ? 3 : category;
    }
    /* Observe the current UI mode separately from the following list scan. */
    if (lbl_3_bss_20.category != 3) {
        s32 next;
        if (((PAD_BIT(lbl_1_bss_9F8[controller].repeat.buttons, 3))) ||
            ((PAD_BIT(lbl_1_bss_9F8[controller].repeat.analog, 3))))
            step = -1;
        if (((PAD_BIT(lbl_1_bss_9F8[controller].repeat.buttons, 2))) ||
            ((PAD_BIT(lbl_1_bss_9F8[controller].repeat.analog, 2))))
            step++;
        for (oldIndex = 0; oldIndex < lbl_3_bss_20.choices[lbl_3_bss_20.category].count; oldIndex++) {
            if (lbl_3_bss_20.choices[lbl_3_bss_20.category].items[oldIndex] ==
                lbl_3_bss_20.parts[lbl_3_bss_20.category].id)
                break;
        }
        next = oldIndex + step;
        if (next < 0)
            next = 0;
        else if (next > lbl_3_bss_20.choices[lbl_3_bss_20.category].count - 1)
            next = lbl_3_bss_20.choices[lbl_3_bss_20.category].count - 1;
        newIndex = next;
        lbl_3_bss_20.parts[lbl_3_bss_20.category].id =
            lbl_3_bss_20.choices[lbl_3_bss_20.category].items[newIndex];
        lbl_3_bss_20.variants[lbl_3_bss_20.category] =
            fn_1_14F118(lbl_3_bss_20.parts[lbl_3_bss_20.category].id, lbl_3_bss_20.category);
        lbl_3_bss_18 = lbl_3_bss_18 + 1 < 10 ? lbl_3_bss_18 + 1 : 10;
        if (oldIndex != newIndex || tabStep) {
            lbl_3_bss_18 = 0;
            fn_1_A2D84(0xA9010000);
            lbl_801A66A8 = 0;
            if (tabStep) {
                s32 count;
                lbl_3_bss_20.index = find_part();
                for (lbl_3_bss_20.scroll = i = 0;
                     i < (count = lbl_3_bss_20.index); i++) {
                    if (count > (s16)((s16)-lbl_3_bss_20.scroll + 5))
                        lbl_3_bss_20.scroll--;
                }
            }
            if (oldIndex != newIndex) {
                s16 selected;
                s32 selectedValue;
                s16 top;
                s16 bottom;
                for (selected = 0; selected < lbl_3_bss_20.choices[lbl_3_bss_20.category].count; selected++) {
                    if (lbl_3_bss_20.choices[lbl_3_bss_20.category].items[selected] ==
                        lbl_3_bss_20.parts[lbl_3_bss_20.category].id)
                        break;
                }
                selectedValue = selected;
                top = -lbl_3_bss_20.scroll;
                lbl_3_bss_20.index = selected;
                bottom = top + 5;
                if (selectedValue < top || selectedValue > bottom) {
                    fn_3_BD00(step, 0, (s32)(s16)(step * 10), 0x08000001);
                    lbl_3_bss_20.scroll -= step;
                }
            }
        }
        for (i = 0; i < 3; i++) {
            for (j = 0; (s16)j < 1; j++)
                lbl_3_bss_20.parts[i].object[j] = fn_1_151BE8(lbl_3_bss_20.parts[i].id, j);
        }
        if ((lbl_3_bss_243C0.flags & 0x80000000) && (lbl_3_bss_243C0.flags & 0x40000000)) {
            for (i = 0; i < 3; i++) {
                if (lbl_3_bss_243C0.parts[i].id == lbl_3_bss_20.parts[i].id)
                    fn_80008BA8(lbl_3_bss_20.parts[i].object,
                        lbl_3_bss_243C0.parts[i].object, 4);
            }
        }
    } else {
        s16 selected;
        if (tabStep) {
            fn_3_BD00(1, 0, 10, 0x01000000);
            return 0;
        }
        if (((PAD_BIT(lbl_1_bss_9F8[controller].repeat.buttons, 0))) ||
            ((PAD_BIT(lbl_1_bss_9F8[controller].repeat.analog, 0))))
            step = -1;
        if (((PAD_BIT(lbl_1_bss_9F8[controller].repeat.buttons, 1))) ||
            ((PAD_BIT(lbl_1_bss_9F8[controller].repeat.analog, 1))))
            step++;
        if (step) {
            fn_1_A2D84(0xA9010000);
            if (step < 0)
                fn_3_BD00(step, 0, (s32)(s16)(step * 5), 0x02000001);
            else
                fn_3_BD00(step, 0, (s32)(s16)(step * 5), 0x04000001);
        }
        for (i = 0; i < 41; i++) {
            if (lbl_3_bss_20.machine == lbl_3_bss_7EBB0[i]) {
                selected = i;
                break;
            }
        }
        do {
            s32 next = selected + step;
            s32 last = lbl_3_bss_7EC02 - 1;
            if (next > last)
                next = 0;
            else if (next < 0)
                next = last;
            selected = next;
        } while (!fn_1_F7BE4(lbl_3_bss_7EBB0[selected]));
        lbl_3_bss_20.machine = lbl_3_bss_7EBB0[selected];
    }
    {
        s32 recordOffset = slot * 0x81C0;
        fn_80008BA8((u8 *)&lbl_3_bss_140 + recordOffset + 0x81A4, &lbl_3_bss_20, 0x18);
        ((u8 (*)[1])((u8 *)&lbl_3_bss_140 + 0x10000))[recordOffset][-0x7E60] = lbl_3_bss_20.machine;
        if ((PAD_BIT(lbl_1_bss_9F8[controller].pressed.buttons, 11))) {
            result = 12;
            if (!!memcmp(&lbl_3_bss_243C0, (u8 *)&lbl_3_bss_140 + recordOffset, 0x81C0) == 1)
                fn_1_A2D84(0xA9010100);
            lbl_3_bss_18 = 10;
        }
        if (((PAD_BIT(lbl_1_bss_9F8[controller].pressed.buttons, 12))) ||
            ((PAD_BIT(lbl_1_bss_9F8[controller].pressed.buttons, 8)))) {
            result = 11;
            if (!!memcmp(&lbl_3_bss_243C0, (u8 *)&lbl_3_bss_140 + recordOffset, 0x81C0) == 1)
                fn_1_A2D84(0xA9010100);
            else
                fn_1_A2D84(0xA9010200);
            lbl_3_bss_18 = 10;
        }
        if ((PAD_BIT(lbl_1_bss_9F8[controller].pressed.buttons, 9))) {
            result = 13;
            fn_1_A2D84(0xA9010200);
            lbl_3_bss_18 = 10;
        }
    }
    return result;
}

/* ==== fn_3_8A90 ==== */

static inline s32 customize_save_differs(CustomizePlayer *save) {
    return memcmp(&lbl_3_bss_243C0, save, sizeof(CustomizePlayer)) != 0;
}

typedef struct {
    s16 index;
} Sig_fn_3_B30_Fn3B30Data;
typedef struct Sig_fn_1_53BD8_Fn153BD8Color {
    u8 r, g, b, a;
} Sig_fn_1_53BD8_Fn153BD8Color;
typedef struct Sig_fn_1_DCED0_fn_1_DCED0_Vec3 {
    u32 x;
    u32 y;
    u32 z;
} Sig_fn_1_DCED0_fn_1_DCED0_Vec3;
typedef struct Sig_fn_1_DCED0_BgForObject {
    Sig_fn_1_DCED0_fn_1_DCED0_Vec3 value00;
    Sig_fn_1_DCED0_fn_1_DCED0_Vec3 value0c;
    u8 unk18[0xc];
    u32 value24;
    u8 unk28[0x8];
    f32 value30;
    f32 value34;
    f32 value38;
    f32 value3c;
    u8 unk40[0x30];
    u8 unk70[1];
} Sig_fn_1_DCED0_BgForObject;







/* The TU's .rodata objects, in retail order. */

/* The TU's .bss objects, in retail order (MWCC addresses them off the section base). */

/* Returns to the previous screen through fn_3_B30. */
#define SET_RETURN_CALLBACK()                                          \
    do {                                                               \
        lbl_3_bss_24374 = fn_3_B30;                     \
        lbl_3_bss_24378 = &lbl_3_bss_F0.index;          \
        lbl_3_bss_F0.flags |= 0x40000000;                              \
    } while (0)

/* Confirm-dialog cursor: left/right move it between yes (0) and no (1). */
static inline void dialog_cursor(s16 ctrl, u8 *choice) {
    if ((lbl_1_bss_9F8[ctrl].repeat.buttons & 1) || (lbl_1_bss_9F8[ctrl].repeat.analog & 1)) {
        *choice = 0;
        fn_1_A2D84(0xA9011300);
    }
    if (((lbl_1_bss_9F8[ctrl].repeat.buttons >> 1) & 1) || ((lbl_1_bss_9F8[ctrl].repeat.analog >> 1) & 1)) {
        *choice = 1;
        fn_1_A2D84(0xA9011300);
    }
}
/* Confirm-dialog input: B also selects no; A or B confirms the current choice. */
#define DIALOG_INPUT(CONFIRM)                            \
    do {                                                 \
        u16 *held;                                       \
        dialog_cursor(ctrl, &lbl_3_bss_6DD74);           \
        held = &lbl_1_bss_9F8[ctrl].pressed.buttons;                \
        if ((*held >> 9) & 1) {                          \
            lbl_3_bss_6DD74 = 1;                         \
        }                                                \
        if (((*held >> 8) & 1) || ((*held >> 9) & 1)) {  \
            CONFIRM                                      \
        }                                                \
    } while (0)

/* Draws the dialog text MSG with the current save slot name. */
#define DIALOG_DRAW(MSGTBL)                         \
    do {                                            \
        CUSTOMIZE_CONFIRM_PANEL();                                \
        customize_save_text((MSGTBL)[lbl_801A66B4], 220.0f); \
        fn_3_E64(&lbl_3_bss_6DD74);                 \
    } while (0)

void fn_3_8A90(void) {
    CustomizeState *state;
    s16 idx = lbl_3_bss_F0.index;
    s16 ctrl = lbl_3_bss_F0.controller;
    s32 ready;
    s16 result;

    state = &lbl_3_bss_F0;

    lbl_3_bss_7EC04 = 1;
    if (lbl_3_bss_1A != 0) {
        DIALOG_INPUT({
            if (lbl_3_bss_6DD74 == 0) {
                fn_1_A2D84(0xA9011100);
                fn_1_FDFF4();
                lbl_3_bss_120 = 0x5D;
                fn_1_1280(1);
                lbl_3_data_B4 = 0x5F;
                SET_RETURN_CALLBACK();
            } else {
                fn_1_A2D84(0xA9011000);
            }
            lbl_3_bss_1A = 0;
        });
        DIALOG_DRAW(lbl_3_data_160);
    } else if (lbl_3_bss_1B != 0) {
        DIALOG_INPUT({
            if (lbl_3_bss_6DD74 == 0) {
                lbl_3_bss_0 = 1;
                lbl_3_bss_120 = 0x5D;
                fn_1_1280(1);
                lbl_3_data_B4 = 0x5F;
                SET_RETURN_CALLBACK();
                fn_1_FDFF4();
                fn_3_B984(&lbl_3_bss_140[idx], &lbl_3_bss_243C0);
                fn_1_A2D84(0xA9011100);
            } else {
                fn_1_A2D84(0xA9011000);
            }
            lbl_3_bss_1B = 0;
        });
        DIALOG_DRAW(lbl_3_data_228);
    } else if (lbl_3_bss_1C != 0) {
        DIALOG_INPUT({
            if (lbl_3_bss_6DD74 == 0) {
                lbl_3_bss_0 = 1;
                lbl_3_bss_120 = 0x5D;
                fn_1_1280(1);
                lbl_3_data_B4 = 0x6B;
                SET_RETURN_CALLBACK();
                fn_1_FDFF4();
                fn_3_B984(&lbl_3_bss_140[idx], &lbl_3_bss_243C0);
                fn_1_A2D84(0xA9011100);
            } else {
                fn_1_A2D84(0xA9011000);
            }
            lbl_3_bss_1C = 0;
        });
        DIALOG_DRAW(lbl_3_data_35C);
    } else {
        lbl_3_bss_7EC04 = 0;
        if (lbl_3_bss_120 == -1) {
            fn_1_4C10();
        }
        if ((lbl_3_bss_F0.status & 0x80000000) && !(lbl_3_bss_F0.status & 1) && !(lbl_3_bss_F0.flags & 2)) {
            ready = 1;
        } else if (fn_1_4C10() != 0) {
            ready = 1;
        } else {
            ready = 0;
        }
        if (ready != 0) {
            return;
        }
        if (lbl_3_bss_120 != -1) {
            s32 next = lbl_3_bss_120;
            lbl_3_bss_120 = -1;
            lbl_1_bss_96A = next;
            return;
        }
        fn_1_DCED0(&lbl_3_bss_6DD78);
        result = fn_3_83CC();
        if (result == 13) {
            if (fn_3_837C(idx) == 1) {
                lbl_3_bss_6DD74 = 1;
                lbl_3_bss_1A = 1;
            } else {
                lbl_3_bss_120 = 0x5F;
                fn_1_1280(1);
            }
            return;
        }
        if (result == 12 && fn_3_837C(idx) == 1) {
            lbl_3_bss_6DD74 = 1;
            lbl_3_bss_1C = 1;
            return;
        }
        if (result == 11) {
            if (fn_3_837C(idx) == 1) {
                lbl_3_bss_6DD74 = 1;
                lbl_3_bss_1B = 1;
            } else {
                lbl_3_bss_120 = 0x5F;
                fn_1_1280(1);
            }
            return;
        }
        if (lbl_3_bss_20.category < 3) {
            if ((lbl_1_bss_9F8[state->controller].held.buttons >> 10) & 1) {
                fn_1_FE5C4(lbl_3_bss_20.category, lbl_3_bss_6DE20, &lbl_3_bss_20, 1);
            } else {
                fn_1_FE5C4(lbl_3_bss_20.category, lbl_3_bss_6DE20, &lbl_3_bss_20, 0);
            }
        }
        if (result == -1) {
            CustomizePlayer *save = &lbl_3_bss_140[idx];
            if (customize_save_differs(save) == 1) {
                fn_3_B984(save, &lbl_3_bss_243C0);
                lbl_3_bss_0 = 1;
            }
            fn_1_FDFF4();
            lbl_3_bss_120 = 0x5D;
            fn_1_1280(1);
            lbl_3_data_B4 = 0x5F;
            SET_RETURN_CALLBACK();
        } else {
            switch (result) {
            case 7:
                if (fn_3_837C(idx) == 1) {
                    lbl_3_bss_0 = 1;
                }
                lbl_3_bss_120 = 0x5D;
                fn_1_1280(1);
                lbl_3_data_B4 = 0x6B;
                SET_RETURN_CALLBACK();
                fn_1_FDFF4();
                break;
            case 9:
                lbl_3_bss_120 = 0x6B;
                fn_1_FDFF4();
                fn_1_4A00(0, 15, lbl_3_bss_20850);
                lbl_3_bss_243A8 = 0;
                break;
            case 8:
                lbl_3_bss_120 = 0x6C;
                fn_1_FDFF4();
                fn_1_4A00(0, 15, lbl_3_bss_20850);
                lbl_3_bss_243A8 = 0;
                break;
            case 10:
                lbl_3_bss_120 = 0x6A;
                fn_1_FDFF4();
                fn_1_4A00(0, 15, lbl_3_bss_20850);
                lbl_3_bss_243A8 = 0;
                break;
            }
        }
    }
}

/* ==== fn_3_968C ==== */

void fn_3_968C(void) {
    if (lbl_3_data_11D8 != -1) {
        fn_1_12A2B8(1);
        fn_1_12A2D0(lbl_3_data_11D8);
    }
    fn_1_14DC68(lbl_3_bss_6DE20, 25);
    fn_1_12A2B8(0);
    if (lbl_3_data_11D8 != -1) {
        fn_1_12A734(lbl_3_data_11D8);
    }
    lbl_3_data_11D8 = -1;
    fn_3_7B94();
}

/* ==== fn_3_9710 ==== */


void fn_3_9710(void) {
    if ((lbl_3_bss_F0.flags & 0x40000000) == 0) {
        fn_3_968C();
        fn_3_7870();
        fn_1_151BDC(0);
    }
    fn_3_BC60();
    fn_1_FE5C4(0, 0, 0, 0);
}

/* ==== fn_3_9800 ==== */

void fn_3_9800(void) {
    fn_3_5D84(lbl_3_bss_F0.index);
}

/* ==== fn_3_990C ==== */

void fn_3_990C(void) {
    s16 idx;
    CustomizePlayer *player_2;
    u8 i;

    idx = lbl_3_bss_F0.index;
    lbl_3_bss_1A = 0;
    lbl_3_bss_1B = 0;
    lbl_3_bss_1C = 0;
    lbl_3_bss_140[idx].flags |= 0x80000000;
    lbl_3_bss_140[idx].flags |= 0x40000000;
    fn_3_0(idx, 0);
    fn_80008BA8(lbl_3_bss_140[lbl_3_bss_F0.index].parts, lbl_3_bss_20.parts, sizeof(lbl_3_bss_20.parts));
    lbl_3_bss_140[lbl_3_bss_F0.index].unk_81A0 = lbl_3_bss_20.machine;
    if (lbl_1_bss_966 != 0x5D) {
        fn_3_5D84(lbl_3_bss_F0.index);
        if (lbl_3_data_B8 == -1) {
            fn_8006FDEC();
            lbl_3_data_B8 = fn_1_3F8C("CD_ColChgDisp", (TaskCallback)fn_3_273F4, 0, 8);
        }
        fn_1_4A00(1, 15, lbl_3_bss_20850);
        lbl_3_bss_243A8 = 0;
    }
    lbl_3_data_A8[0] = -1;
    lbl_3_bss_20.category = 0;
    lbl_3_bss_20.level = 0;
    lbl_3_bss_20.sel[0] = 0;
    lbl_3_bss_20.sel[1] = 0;
    lbl_3_bss_20.sel[2] = 0;
    fn_1_151BDC(&lbl_3_bss_140[lbl_3_bss_F0.index]);
    lbl_3_bss_120 = -1;
    i = lbl_3_bss_F0.index;
    lbl_3_bss_7EBA4 = fn_1_45D0(lbl_801A6410, 0x440, "customize.c", VERSION_SELECT(0x108F, 0x10B4, 0x1045));
    lbl_3_bss_7EBA8 = fn_1_45D0(lbl_801A6410, 0xA20, "customize.c", VERSION_SELECT(0x1090, 0x10B5, 0x1046));
    fn_80008BEC(lbl_3_bss_7EBA4, 0, 0x440);
    fn_80008BEC(lbl_3_bss_7EBA8, 0, 0xA20);
    lbl_3_bss_7EBA4->unk_3A0 = lbl_3_bss_7EBA8;
    fn_80008BA8(lbl_3_bss_7EBA4->unk_3A0, lbl_3_bss_21960[i], 0xA20);
    lbl_3_bss_7EBA4->unk_390 = 0x04000000;
    player_2 = &lbl_3_bss_140[i];
    lbl_3_bss_7EBA4->unk_3A4 = fn_1_7F254(player_2, 2);
    lbl_3_bss_2C7C0[i].unk_4 = 4;
    lbl_3_bss_7EBA4->unk_3BA = 1;
    lbl_3_bss_2C7C0[i].entry = lbl_3_bss_7EBA4;
    lbl_3_bss_2C7C0[i].unk_10428 = fn_1_FDC00;
    lbl_3_bss_2C7C0[i].unk_1042C = fn_1_FDEC8;
    lbl_3_bss_2C7C0[i].unk_10424 = fn_1_FD324;
    lbl_3_bss_2C7C0[i].unk_10420 = 0;
    lbl_3_bss_2C7C0[i].unk_C = 0x20000000;
    fn_1_FD844(player_2, &lbl_3_bss_2C7C0[i]);
    fn_1_FE004();
}

/* ==== fn_3_9CA8 ==== */



typedef struct {
    f32 unk_0;
    u8 pad_4[0x1C];
} Entry_BF0;

/* Objects of this TU's .bss, defined here so they share one section base. */

extern Entry_BF0 lbl_1_bss_BF0[];


/* Layout primer: touches the .bss objects in retail order (dropped at integration). */

/* Nonzero when the edited save entry differs from the stored one. */
static inline s32 save_changed(CustomizePlayer *save) {
    return memcmp(&lbl_3_bss_243C0, save, sizeof(CustomizePlayer)) != 0;
}

#define WRAP(v, lo, hi) ((v) > (hi) ? (lo) : ((v) < (lo) ? (hi) : (v)))

static inline s32 wrap(s32 v, s32 lo, s32 hi) {
    return WRAP(v, lo, hi);
}
#define CLAMP(v, lo, hi) ((v) < (lo) ? (lo) : ((v) > (hi) ? (hi) : (v)))

s32 fn_3_9CA8(void) {
    CustomizePlayer *save;
    s16 value_2;
    s16 index;
    s16 value;
    s32 result;
    s16 slot;
    s16 lr;
    s32 ud;
    s16 fine;
    s16 i;
    s32 count;
    s32 sum;
    u32 *entry;
    s16 got;

    result = 0;
    lr = 0;
    ud = 0;
    fine = 0;
    slot = lbl_3_bss_F0.index;
    index = lbl_3_bss_F0.controller;
    count = lbl_3_bss_18 + 1;
    lbl_3_bss_18 = (count >= 10) ? 10 : count;

    if (PAD_BIT(lbl_1_bss_9F8[index].repeat.analog, 8)) {
        lr = -1;
    }
    if (PAD_BIT(lbl_1_bss_9F8[index].repeat.analog, 9)) {
        lr++;
    }
    if ((PAD_BIT(lbl_1_bss_9F8[index].repeat.buttons, 3)) || (PAD_BIT(lbl_1_bss_9F8[index].repeat.analog, 3))) {
        ud--;
        fn_1_A2D84(0xA9010000);
        lbl_801A66A8 = 0;
    }
    if ((PAD_BIT(lbl_1_bss_9F8[index].repeat.buttons, 2)) || (PAD_BIT(lbl_1_bss_9F8[index].repeat.analog, 2))) {
        ud++;
        fn_1_A2D84(0xA9010000);
        lbl_801A66A8 = 0;
    }
    value = 3.375 * lbl_1_bss_BF0[index].unk_0;
    if (PAD_BIT(lbl_1_bss_9F8[index].repeat.buttons, 0)) {
        fine = -1;
    }
    if (PAD_BIT(lbl_1_bss_9F8[index].repeat.buttons, 1)) {
        fine++;
    }
    value += fine;

    if (lr != 0) {
        lbl_801A66A8 = 0;
        fn_1_A2D84(0xA9010000);
        count = lbl_3_bss_20.category + lr;
        lbl_3_bss_20.category = WRAP(count, 0, 2);
    }

    do {
        lbl_3_bss_20.sel[lbl_3_bss_20.category] = wrap(lbl_3_bss_20.sel[lbl_3_bss_20.category], 0, 0);
    } while (fn_1_151E20(lbl_3_bss_20.parts[lbl_3_bss_20.category].object[lbl_3_bss_20.sel[lbl_3_bss_20.category]], 3) == 0xFF);

    count = lbl_3_bss_20.level + (s16)ud;
    lbl_3_bss_20.level = WRAP(count, 0, 2);
    entry = &lbl_3_bss_20.parts[lbl_3_bss_20.category].object[lbl_3_bss_20.sel[lbl_3_bss_20.category]];
    got = fn_1_151E20(*entry, lbl_3_bss_20.level);
    sum = got + value;
    value_2 = CLAMP(sum, 0, 0xFF);
    fn_1_151E74(entry, lbl_3_bss_20.level, value_2);

    if (lbl_3_bss_7EC08 > value_2) {
        for (i = 0; i < lbl_3_bss_7EC08 - value_2; i++) {
            if ((value_2 - i) % 10 == 0) {
                fn_1_A2D84(0xA9010300);
            }
        }
    } else if (lbl_3_bss_7EC08 < value_2) {
        for (i = 0; i < value_2 - lbl_3_bss_7EC08; i++) {
            if ((value_2 - i) % 10 == 0) {
                fn_1_A2D84(0xA9010300);
            }
        }
    }
    lbl_3_bss_7EC08 = value_2;

    save = &lbl_3_bss_140[slot];
    fn_80008BA8(save->parts, lbl_3_bss_20.parts, sizeof(lbl_3_bss_20.parts));

    if (PAD_BIT(lbl_1_bss_9F8[index].pressed.buttons, 9)) {
        result = 13;
        fn_1_A2D84(0xA9010200);
    }
    if (PAD_BIT(lbl_1_bss_9F8[index].pressed.buttons, 11)) {
        result = 12;
        if (save_changed(save) == 1) {
            fn_1_A2D84(0xA9010100);
        }
    }
    if ((PAD_BIT(lbl_1_bss_9F8[index].pressed.buttons, 12)) || (PAD_BIT(lbl_1_bss_9F8[index].pressed.buttons, 8))) {
        result = 11;
        if (save_changed(save) == 1) {
            fn_1_A2D84(0xA9010100);
        } else {
            fn_1_A2D84(0xA9010200);
        }
    }
    return result;
}

/* ==== fn_3_A12C ==== */


/* lbl_1_bss_9F8: per-controller button state, 0x14 bytes each.
 * Volatile: retail rereads every button word at each test. */

typedef struct {
    u8 pad_0[0xB4];
    u32 unk_B4;
    u8 pad_B8[0xA8];
} fn_3_A12C_Data;





/* The TU's .rodata objects, in retail order. */

/* The TU's .bss objects, in retail order (MWCC addresses them off the section base). */

#undef SET_RETURN_CALLBACK
#undef DIALOG_INPUT
#undef DIALOG_DRAW
/* Returns to the previous screen through fn_3_B30. */
#define SET_RETURN_CALLBACK()                              \
    do {                                                   \
        lbl_3_bss_24374 = fn_3_B30;                        \
        lbl_3_bss_24378 = &lbl_3_bss_F0.index;             \
        lbl_3_bss_F0.flags |= 0x20000000;                  \
    } while (0)

/* Confirm-dialog input: left/right move the cursor, A/start confirm. */
#define DIALOG_INPUT(CONFIRM)                                                              \
    do {                                                                                   \
        u32 held;                                                                          \
        if ((PAD_BIT(lbl_1_bss_9F8[ctrl].repeat.buttons, 0)) || (PAD_BIT(lbl_1_bss_9F8[ctrl].repeat.analog, 0))) {          \
            lbl_3_bss_6DD74 = 0;                                                           \
            fn_1_A2D84(0xA9011300);                                                        \
        }                                                                                  \
        if ((PAD_BIT(lbl_1_bss_9F8[ctrl].repeat.buttons, 1)) || (PAD_BIT(lbl_1_bss_9F8[ctrl].repeat.analog, 1))) { \
            lbl_3_bss_6DD74 = 1;                                                           \
            fn_1_A2D84(0xA9011300);                                                        \
        }                                                                                  \
        if (PAD_BIT(lbl_1_bss_9F8[ctrl].pressed.buttons, 9)) {                                         \
            lbl_3_bss_6DD74 = 1;                                                           \
        }                                                                                  \
        held = lbl_1_bss_9F8[ctrl].pressed.buttons;                                                   \
        if (((held >> 8) & 1) || ((held >> 9) & 1)) {                                      \
            CONFIRM                                                                        \
        }                                                                                  \
    } while (0)

#define data_unk_160 lbl_3_data_160
#define data_unk_2E4 lbl_3_data_2E4
#define data_unk_35C lbl_3_data_35C

/* Draws the dialog text MSG with the current save slot name. */
#define DIALOG_DRAW(MSGTBL)                             \
    do {                                                \
        CUSTOMIZE_CONFIRM_PANEL();                                    \
        customize_save_text((data_##MSGTBL)[lbl_801A66B4], 220.0f); \
        fn_3_E64(&lbl_3_bss_6DD74);                     \
    } while (0)

void fn_3_A12C(void) {
    s16 idx;
    s16 ctrl;
    s32 result;
    s32 ready;
    s32 differ;
    idx = lbl_3_bss_F0.index;
    ctrl = lbl_3_bss_F0.controller;

    if (lbl_3_bss_1A != 0) {
        DIALOG_INPUT({
            if (lbl_3_bss_6DD74 == 0) {
                lbl_3_bss_120 = 0x5D;
                fn_1_1280(1);
                fn_1_FDFF4();
                lbl_3_data_B4 = 0x5F;
                SET_RETURN_CALLBACK();
                fn_1_FDFF4();
                fn_1_A2D84(0xA9011100);
            } else {
                fn_1_A2D84(0xA9011000);
            }
            lbl_3_bss_1A = 0;
        });
        DIALOG_DRAW(unk_160);
    } else if (lbl_3_bss_1B != 0) {
        DIALOG_INPUT({
            if (lbl_3_bss_6DD74 == 0) {
                lbl_3_bss_0 = 1;
                lbl_3_bss_120 = 0x5D;
                fn_1_1280(1);
                fn_1_FDFF4();
                lbl_3_data_B4 = 0x5F;
                SET_RETURN_CALLBACK();
                fn_1_FDFF4();
                fn_1_A2D84(0xA9011100);
            } else {
                fn_1_A2D84(0xA9011000);
            }
            lbl_3_bss_1B = 0;
        });
        DIALOG_DRAW(unk_2E4);
    } else if (lbl_3_bss_1C != 0) {
        DIALOG_INPUT({
            if (lbl_3_bss_6DD74 == 0) {
                lbl_3_bss_0 = 1;
                lbl_3_bss_120 = 0x5D;
                fn_1_1280(1);
                fn_1_FDFF4();
                lbl_3_data_B4 = 0x6C;
                SET_RETURN_CALLBACK();
                fn_1_A2D84(0xA9011100);
            } else {
                fn_1_A2D84(0xA9011000);
            }
            lbl_3_bss_1C = 0;
        });
        DIALOG_DRAW(unk_35C);
    } else {
        if (lbl_3_bss_120 == -1) {
            fn_1_4C10();
        }
        if ((lbl_3_bss_F0.status & 0x80000000) && !(lbl_3_bss_F0.status & 1) && !(lbl_3_bss_F0.flags & 2)) {
            ready = 1;
        } else if (fn_1_4C10() != 0) {
            ready = 1;
        } else {
            ready = 0;
        }
        if (ready == 0) {
            if (lbl_3_bss_120 != -1) {
                s32 next = lbl_3_bss_120;
                lbl_3_bss_120 = -1;
                lbl_1_bss_96A = next;
            } else {
                fn_1_DCED0(&lbl_3_bss_6DD78);
                result = fn_3_9CA8();
                if ((s16)result == 13) {
                    differ = memcmp(&lbl_3_bss_243C0, &lbl_3_bss_140[idx], sizeof(CustomizePlayer)) != 0;
                    if (differ == 1) {
                        lbl_3_bss_6DD74 = 1;
                        lbl_3_bss_1A = 1;
                    } else {
                        lbl_3_bss_120 = 0x5F;
                        fn_1_1280(1);
                    }
                } else if ((s16)result == 12 &&
                           (differ = memcmp(&lbl_3_bss_243C0, &lbl_3_bss_140[idx], sizeof(CustomizePlayer)) != 0) == 1) {
                    lbl_3_bss_6DD74 = 1;
                    lbl_3_bss_1C = 1;
                } else if ((s16)result == 11) {
                    differ = memcmp(&lbl_3_bss_243C0, &lbl_3_bss_140[idx], sizeof(CustomizePlayer)) != 0;
                    if (differ == 1) {
                        lbl_3_bss_6DD74 = 1;
                        lbl_3_bss_1B = 1;
                    } else {
                        lbl_3_bss_120 = 0x5F;
                        fn_1_1280(1);
                    }
                } else if ((s16)result == -1) {
                    differ = memcmp(&lbl_3_bss_243C0, &lbl_3_bss_140[idx], sizeof(CustomizePlayer)) != 0;
                    if (differ == 1) {
                        lbl_3_bss_0 = 1;
                    }
                    fn_1_FDFF4();
                    lbl_3_bss_120 = 0x5D;
                    fn_1_1280(1);
                    lbl_3_data_B4 = 0x5F;
                    SET_RETURN_CALLBACK();
                } else {
                    switch ((s16)result) {
                    case 7:
                        differ = memcmp(&lbl_3_bss_243C0, &lbl_3_bss_140[idx], sizeof(CustomizePlayer)) != 0;
                        if (differ == 1) {
                            lbl_3_bss_0 = 1;
                        }
                        lbl_3_bss_120 = 0x5D;
                        fn_1_1280(1);
                        fn_1_FDFF4();
                        lbl_3_data_B4 = 0x6C;
                        SET_RETURN_CALLBACK();
                        break;
                    case 9:
                        lbl_3_bss_120 = 0x6B;
                        fn_1_FDFF4();
                        fn_1_4A00(0, 15, lbl_3_bss_20850);
                        lbl_3_bss_243A8 = 0;
                        break;
                    case 8:
                        lbl_3_bss_120 = 0x6C;
                        fn_1_FDFF4();
                        fn_1_4A00(0, 15, lbl_3_bss_20850);
                        lbl_3_bss_243A8 = 0;
                        break;
                    }
                }
            }
        }
    }
}

/* ==== fn_3_AC4C ==== */

typedef struct {
    u8 pad[0x324];
    s32 value;
    u8 tail[0x118];
} fn_3_AC4C_CustomizeEntry;


void fn_3_AC4C(void) {
    fn_3_AC4C_CustomizeEntry *entries = (fn_3_AC4C_CustomizeEntry *)lbl_3_bss_20860;
    s16 index = lbl_3_bss_F0.index;

    if ((*((entries) + index)).value != -1) {
        fn_1_80F1C((s16)(*((entries) + index)).value, &entries[index]);
        (*((entries) + index)).value = -1;
    }

    fn_1_14DBCC(lbl_3_bss_21960[index]);

    if (lbl_1_bss_6D82C != 0) {
        fn_80071718(lbl_1_bss_6D82C);
        lbl_1_bss_6D82C = 0;
    }
}

/* ==== customize.c ==== */
#undef lbl_3_bss_2C584
typedef struct Sig_fn_1_152CB4_Fn152CB4Cell {
    s16 id;
    u8 pad[2];
    u32 flags;
} Sig_fn_1_152CB4_Fn152CB4Cell;




typedef struct {
    u8 pad[0x3a4];
    u32 field_3a4;
} CustomizeObject;



void fn_3_ACF4(void) {
    if ((lbl_3_bss_F0.flags & 0x20000000) == 0) {
        fn_3_5E88(lbl_3_bss_F0.index);
        fn_1_151BDC(0);
        fn_3_7870();
    }
    if (lbl_3_bss_7EBA4->unk_3A4 != 0) {
        fn_1_7F3AC(lbl_3_bss_7EBA4);
    }
    if (lbl_3_bss_7EBA4 != 0) {
        fn_1_46B4(lbl_801A6410, lbl_3_bss_7EBA4, "customize.c", VERSION_SELECT(0x11b3, 0x11D8, 0x1169));
    }
    if (lbl_3_bss_7EBA8 != 0) {
        fn_1_46B4(lbl_801A6410, lbl_3_bss_7EBA8, "customize.c", VERSION_SELECT(0x11b5, 0x11DA, 0x116B));
    }
    lbl_3_bss_7EBA4 = 0;
    lbl_3_bss_7EBA8 = 0;
}


void fn_3_AE74(void) {
    s16 saved;
    s16 lo;
    s16 hi;
    s16 a;
    s16 b;

    saved = lbl_3_bss_F0.controller;
    fn_3_5F28();

    if (lbl_3_data_B8 == -1) {
        fn_8006FDEC();
        lbl_3_data_B8 = fn_1_3F8C("CD_CarShopDisp", (TaskCallback)fn_3_286BC, 0, 8);
    }
    fn_1_4A00(1, 15, lbl_3_bss_20850);
    lbl_3_bss_243A8 = 0;
    fn_1_152510(lbl_3_data_0, 42, lbl_3_bss_2C584, 7, 7);
    lbl_1_bss_8B3A0.controller = saved;
    lbl_3_bss_20.scroll = 0;
    if (lbl_3_data_C4 == -1) {
        lbl_3_data_C4 = 1;
    } else {
        do {
            fn_1_152970(&a, &b, lbl_3_data_C4, 0, lbl_3_bss_2C584, 7, 7);
            lo = -lbl_3_bss_20.scroll;
            hi = lo + 2;
            if (a < lo || a > hi) {
                lbl_3_bss_20.scroll--;
            }
        } while (a < lo || a > hi);
    }

    lbl_3_bss_120 = -1;
    fn_1_47F74(0x4A);
    fn_1_47F74(0x54);
    fn_1_47F74(0x38);
    fn_1_47F74(0x3E);
    fn_1_47F74(0x37);
    fn_1_47F74(0x55);
    fn_1_47F74(0x30);
    fn_1_47F74(0x35);
    fn_1_47F74(0x3A);
    fn_1_47F74(0x40);
    fn_1_47F74(0x44);
    fn_1_47F74(0x50);
    fn_1_47F74(0x33);
    fn_1_47F74(0x2E);
    fn_1_47F74(0x31);
    fn_1_47F74(0x4F);
    fn_1_47F74(0x39);
    fn_1_47F74(0x3D);
    fn_1_47F74(0x4C);
    fn_1_47F74(0x3F);
    fn_1_47F74(0x48);
    fn_1_47F74(0x52);
    fn_1_47F74(0x45);
    fn_1_47F74(0x53);
    fn_1_47F74(0x3C);
    fn_1_47F74(0x56);
    fn_1_47F74(0x43);
    fn_1_47F74(0x42);
    fn_1_47F74(0x32);
    fn_1_47F74(0x2F);
    fn_1_47F74(0x34);
    fn_1_47F74(0x36);
    fn_1_47F74(0x4D);
    fn_1_47F74(0x46);
    fn_1_47F74(0x41);
    fn_1_47F74(0x51);
    fn_1_47F74(0x4E);
    fn_1_47F74(0x47);
    fn_1_47F74(0x3B);
    fn_1_47F74(0x4B);
    fn_1_47F74(0x49);
    fn_1_47F74(0xA3);
    lbl_3_bss_C = 0;
}

s16 fn_3_B270(void) {
    s16 port;
    s16 dx;
    s16 dy;
    s16 prev;
    s32 found;
    s16 i;
    s16 row;
    s16 col;
    s16 lo;
    s16 hi;
    u32 money;
    s16 id;
    s16 cost;
    s16 row2;
    s16 col2;

    port = lbl_3_bss_F0.controller;
    prev = lbl_3_data_C4;
    dx = 0;
    dy = 0;
    found = 0;
    for (i = 0; i < 41; i++) {
        if ((fn_1_8D5F0(i) & 0x10000000) && fn_1_F7EDC(i)) {
            found = 1;
            break;
        }
    }

    if (PAD_BIT(lbl_1_bss_9F8[port].repeat.buttons, 3) || PAD_BIT(lbl_1_bss_9F8[port].repeat.analog, 3)) {
        dx = -1;
    }
    if (PAD_BIT(lbl_1_bss_9F8[port].repeat.buttons, 2) || PAD_BIT(lbl_1_bss_9F8[port].repeat.analog, 2)) {
        dx++;
    }
    if (PAD_BIT(lbl_1_bss_9F8[port].repeat.buttons, 0) || PAD_BIT(lbl_1_bss_9F8[port].repeat.analog, 0)) {
        dy = -1;
    }
    if (PAD_BIT(lbl_1_bss_9F8[port].repeat.buttons, 1) || PAD_BIT(lbl_1_bss_9F8[port].repeat.analog, 1)) {
        dy++;
    }

    if (dy != 0 || dx != 0) {
        lbl_3_data_C4 = fn_1_152CB4(lbl_3_data_C4, dx, dy, lbl_3_bss_2C584, 7, 7);
        if (!found) {
            if (lbl_3_data_C4 == 24 && dx > 0 && prev == lbl_3_data_C4) {
                lbl_3_data_C4 = 30;
            }
        } else {
            if (((u16)(lbl_3_data_C4 - 34) <= 3 || lbl_3_data_C4 == 38) && dx > 0 && prev == lbl_3_data_C4) {
                lbl_3_data_C4 = 40;
            }
        }
    }

    if (prev != lbl_3_data_C4) {
        fn_1_A2D84(0xA9010000);
    }
    fn_1_152970(&row, &col, lbl_3_data_C4, 0, lbl_3_bss_2C584, 7, 7);
    lo = -lbl_3_bss_20.scroll;
    hi = lo + 2;
    if (row < lo || row > hi) {
        fn_3_BD00(dx, 0, dx * 10, 0x800000);
        lbl_3_bss_20.scroll -= dx;
    }

    if ((lbl_1_bss_9F8[port].pressed.buttons >> 8) & 1) {
        id = lbl_3_data_C4;
        cost = fn_1_8D640(id);
        if (fn_1_F7EDC(id) != 0 && fn_1_F7BE4(id) == 0 &&
            (money = lbl_1_bss_7F0C0.unk_48F8) >= cost) {
            lbl_1_bss_7F0C0.unk_48F8 = money - cost;
            fn_1_F7CAC(id);
            lbl_3_bss_8 = 1;
            fn_1_152970(&row2, &col2, id, 0, lbl_3_bss_2C584, 7, 7);
            lbl_3_bss_2C584[row2][col2].flags |= 0x8000000;
            fn_1_A2D84(0xA9010100);
            lbl_3_bss_C = 1;
        } else {
            fn_1_A2D84(0xA9011400);
        }
    }

    if ((lbl_1_bss_9F8[port].pressed.buttons >> 9) & 1) {
        fn_1_A2D84(0xA9010200);
        return -1;
    }
    return 0;
}

void fn_3_B5FC(void) {
    u32 flags;
    s32 ready;

    if (lbl_3_bss_120 == -1) {
        fn_1_4C10();
    }

    flags = lbl_3_bss_F0.status;
    if ((flags & (~((u32)-1 >> 1))) != 0 &&
        (flags & 1) == 0 &&
        (lbl_3_bss_F0.flags & 2) == 0) {
        ready = 1;
    } else if (fn_1_4C10() != 0) {
        ready = 1;
    } else {
        ready = 0;
    }

    if (ready == 0) {
        if ((lbl_3_bss_120) != -1) {
            s32 value = lbl_3_bss_120;
            lbl_3_bss_120 = -1;
            lbl_1_bss_96A = value;
        } else if (fn_3_B270() == (s16)-1) {
            fn_1_4A00(0, 15, lbl_3_bss_20850);
            lbl_3_bss_243A8 = 0;
            lbl_3_bss_120 = 110;
        }
    }
}

void fn_3_B6E4(void) {
    if (lbl_3_bss_8 != 0 && lbl_3_bss_C != 0) {
        fn_1_F8030();
    }
    fn_3_60C8();
    fn_3_7870();
    fn_1_48140(74);
    fn_1_48140(84);
    fn_1_48140(56);
    fn_1_48140(62);
    fn_1_48140(55);
    fn_1_48140(85);
    fn_1_48140(48);
    fn_1_48140(53);
    fn_1_48140(58);
    fn_1_48140(64);
    fn_1_48140(68);
    fn_1_48140(80);
    fn_1_48140(51);
    fn_1_48140(46);
    fn_1_48140(49);
    fn_1_48140(79);
    fn_1_48140(57);
    fn_1_48140(61);
    fn_1_48140(76);
    fn_1_48140(63);
    fn_1_48140(72);
    fn_1_48140(82);
    fn_1_48140(69);
    fn_1_48140(83);
    fn_1_48140(60);
    fn_1_48140(86);
    fn_1_48140(67);
    fn_1_48140(66);
    fn_1_48140(50);
    fn_1_48140(47);
    fn_1_48140(52);
    fn_1_48140(54);
    fn_1_48140(77);
    fn_1_48140(70);
    fn_1_48140(65);
    fn_1_48140(81);
    fn_1_48140(78);
    fn_1_48140(71);
    fn_1_48140(59);
    fn_1_48140(75);
    fn_1_48140(73);
    fn_1_48140(163);
}


void fn_3_B984(CustomizePlayer *player, CustomizePlayer *saved) {
    u8 i;
    u8 j;

    for (i = 0; i < 3; i++) {
        if (saved->parts[i].id != lbl_3_bss_20.parts[i].id) {
            for (j = 0; j < 4; j++) {
                if ((player->emblems[j].flags & 0x80000000) != 0 && player->emblems[j].part == i) {
                    fn_80008BEC(&player->emblems[j], 0, sizeof(CustomizeEmblem));
                }
            }
            fn_1_FDFF4();
            fn_1_FC4E0(&lbl_3_bss_2C7C0[lbl_3_bss_F0.index], 1);
        }
    }
}


void fn_3_BA74(void) {
    CustomizePlayer *player;
    u8 idx;
    u8 i;

    idx = lbl_3_bss_F0.index;
    lbl_3_bss_7EBA4 = fn_1_45D0(lbl_801A6410, sizeof(CustomizeEntry), "customize.c", VERSION_SELECT(0x1281, 0x12A6, 0x1237));
    lbl_3_bss_7EBA8 = fn_1_45D0(lbl_801A6410, 0xA20, "customize.c", VERSION_SELECT(0x1282, 0x12A7, 0x1238));
    fn_80008BEC(lbl_3_bss_7EBA4, 0, sizeof(CustomizeEntry));
    fn_80008BEC(lbl_3_bss_7EBA8, 0, 0xA20);
    lbl_3_bss_7EBA4->unk_3A0 = lbl_3_bss_7EBA8;
    player = &lbl_3_bss_140[idx];
    for (i = 0; i < 3; i++) {
        s32 off = i * 0x360;
        fn_80008BA8(lbl_3_bss_7EBA8 + off,
                    lbl_3_bss_6DE20 + (player->parts[i].id - i * 25) * 0xA20 + off, 0x360);
    }
    lbl_3_bss_7EBA4->unk_390 = 0x4000000;
    lbl_3_bss_7EBA4->unk_3A4 = fn_1_7F254(player, 2);
    lbl_3_bss_2C7C0[idx].unk_4 = 4;
    lbl_3_bss_7EBA4->unk_3BA = 1;
    lbl_3_bss_2C7C0[idx].entry = lbl_3_bss_7EBA4;
    lbl_3_bss_2C7C0[idx].unk_10428 = fn_1_FDC00;
    lbl_3_bss_2C7C0[idx].unk_1042C = fn_1_FE014;
    lbl_3_bss_2C7C0[idx].unk_10424 = fn_1_FD324;
    lbl_3_bss_2C7C0[idx].unk_10420 = 0;
    lbl_3_bss_2C7C0[idx].unk_C = 0x20000000;
    fn_1_FD844(player, &lbl_3_bss_2C7C0[idx]);
}

void fn_3_BC60(void) {
    if (lbl_3_bss_7EBA4 != 0) {
        fn_1_7F3AC(lbl_3_bss_7EBA4);
    }
    if (lbl_3_bss_7EBA8 != 0) {
        fn_1_46B4(lbl_801A6410, lbl_3_bss_7EBA8, "customize.c", VERSION_SELECT(0x12ad, 0x12D2, 0x1263));
    }
    if (lbl_3_bss_7EBA4 != 0) {
        fn_1_46B4(lbl_801A6410, lbl_3_bss_7EBA4, "customize.c", VERSION_SELECT(0x12af, 0x12D4, 0x1265));
    }
    lbl_3_bss_7EBA4 = 0;
    lbl_3_bss_7EBA8 = 0;
}

void fn_3_BD00(s16 arg0, s16 arg1, s16 arg2, u32 arg3) {
    lbl_3_bss_F0.status = 0;
    lbl_3_bss_F0.status |= 0x80000000;
    lbl_3_bss_F0.status |= arg3;
    lbl_3_bss_F0.unk_28 = arg0;
    lbl_3_bss_F0.unk_2A = arg1;
    lbl_3_bss_F0.unk_2C = arg2;
}

void fn_3_BD30(void) {
    s16 current;
    s16 value;

    if ((*(u32 *)&(*(u16 (*)[24])&lbl_3_bss_F0)[18] & 0x80000000) == 0) {
        return;
    }
    value = *(s16 *)&(*(u16 (*)[24])&lbl_3_bss_F0)[20];
    current = *(s16 *)&(*(u16 (*)[24])&lbl_3_bss_F0)[21];
    current += value;
    *(s16 *)&(*(u16 (*)[24])&lbl_3_bss_F0)[21] = current;
    if (value <= 0 || current < *(s16 *)&(*(u16 (*)[24])&lbl_3_bss_F0)[22]) {
        if (value >= 0) {
            return;
        }
        if (*(s16 *)&(*(u16 (*)[24])&lbl_3_bss_F0)[21] > *(s16 *)&(*(u16 (*)[24])&lbl_3_bss_F0)[22]) {
            return;
        }
    }
    *(u32 *)&(*(u16 (*)[24])&lbl_3_bss_F0)[18] = 0;
}

