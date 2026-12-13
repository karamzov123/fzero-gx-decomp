#include "types.h"
#include "dolphin/gx/GXStruct.h"
#include "game/pad.h"
#include "font.h"
#include "version.h"

/* Controller status, one per port (PADStatus layout). */
typedef struct {
    u8 pad_0[0xA];
    s8 err;
    u8 pad_B;
} TitlePadStatus;

/* The demo object whose handlers fn_8_784 installs. */
typedef struct {
    u32 flags;
    u8 pad_4[0xA4];
    int (*step)(u32 *flags);
    s32 (*end)(void);
    u8 pad_B0[0x14];
    int (*start)(void);
    u8 pad_C8[4];
    int (*idle)(void);
} TitleDemoObj;

/* Movie player request (lbl_1_bss_58); opening counts the attract loop. */
typedef struct {
    u8 language;
    u8 unk_1;
    u8 unk_2;
    u8 unk_3;
    u16 width;
    u16 height;
    u16 unk_8;
    u16 unk_A;
    f32 scale_x;
    f32 scale_y;
    u8 unk_14;
    s8 opening;
    u8 unk_16;
    s8 unk_17;
    s16 unk_18;
    u8 pad_1A[2];
    s32 unk_1C;
    u8 pad_20[0xC];
} TitleMovieState;

/* Memory card request (fn_1_AA6D8). */
typedef struct {
    u8 file;
    u32 size;
    char *name;
    void *buffer;
    u8 pad_10[0x14];
} TitleCardRequest;

typedef struct {
    u8 pad_0[0x94];
    u32 unk_94;
    u8 pad_98[6];
    u8 player_port;
    u8 pad_9F[0x14C - 0x9F];
} TitleGameState;

extern s16 lbl_1_bss_960;
extern s16 lbl_1_bss_962;
extern s16 lbl_1_bss_964;
extern s16 lbl_1_bss_966;
extern s16 lbl_1_bss_968;
extern s16 lbl_1_bss_96A;
extern s32 lbl_1_bss_970;
extern TitlePadStatus lbl_1_bss_9C8[4];
extern GamePad lbl_1_bss_9F8[4];
extern TitleMovieState lbl_1_bss_58;
extern char lbl_1_bss_198[][0x40];
extern u32 *lbl_1_bss_718C0;
extern u8 lbl_1_bss_718E0[];
extern u8 lbl_1_bss_7AC40[];
extern s32 lbl_1_bss_7180C;
extern u32 lbl_1_bss_7C850[3];
extern TitleGameState lbl_1_bss_8B3A0;
extern void **lbl_1_bss_6EAD0;
extern void (*lbl_1_bss_7167C)(void);
extern void (*lbl_1_bss_71680)(void);
extern void (*lbl_1_bss_71684)(void);
extern void (*lbl_1_bss_71688)(void);
extern void (*lbl_1_bss_7168C)(void);
extern const FontDrawPacket lbl_1_rodata_26F8;
extern u32 lbl_801A63C0;
extern void *lbl_801A6410;
extern u32 lbl_801A66A0;
extern s32 lbl_801A66B4;
extern u8 lbl_801A66B8;
extern u8 lbl_801A66B9;
extern u8 lbl_801A66BA;
extern u32 lbl_801A6D00;

extern void *memset(void *, int, u32);
extern int sprintf(char *, const char *, ...);
extern char *strcpy(char *, const char *);
extern char *strcat(char *, const char *);
extern void OSReport(const char *, ...);
extern u32 OSGetTick(void);
extern void DCFlushRange(void *, u32);
extern void GXInitTexObj(void *, void *, u16, u16, s32, s32, s32, u8);
extern void GXLoadTexMtxImm(u32, u32, u32);
#if VERSION == VERSION_PAL
/* 50/60 Hz display choice. */
typedef struct {
    s16 ask;
    s16 unk_2;
    s16 unk_4;
    s16 unk_6;
} TitleTvMode;
extern TitleTvMode rgn_lbl_1_bss_7031C;
extern u32 VIGetTvFormat(void);
extern s32 fn_80008E30(s32); /* 60 Hz frame count to the display's frame rate */
extern void rgn_fn_1_A721C(void);
extern s16 rgn_fn_1_A728C(void);
#define FRAMES(n) fn_80008E30(n)
#else
#define FRAMES(n) (n)
#endif
extern void fn_80005E0C(void);
extern void fn_80007AB4(GXColor *);
extern u32 fn_800081C8(GXColor, GXColor, f32);
extern void fn_8006CE1C(f32);
extern void lbl_8006D7F4(f32, f32, f32);
extern void lbl_8006DAEC(void);
extern void lbl_8006DB30(void);
extern void lbl_8006E15C(f32, f32, f32);
extern void fn_800729B0(s32, s32, s32, s32, s32);
extern void fn_80072AB0(s32, s32, s32);
extern void fn_80072C24(s32, s32, s32, s32, s32);
extern void fn_80072CC4(s32, s32, s32, s32, s32);
extern void fn_80072D64(s32, s32, s32, s32, u8, s32);
extern void fn_80072E20(s32, s32, s32, s32, u8, s32);
extern void fn_800734A8(u32, s32, s32, s32);
extern void fn_80073678(u32);
extern void fn_80073778(void *, s32);
extern void fn_80073898(u32);
extern void fn_80073C6C(s32);
extern void fn_800745A4(u32, s32, s32, u32, u32, u32);
extern void fn_80074660(u32);

extern u32 fn_1_37E98(void);
extern void fn_1_3CC4(u32);
extern void fn_1_3CF0(void *, u32);
extern s32 fn_1_3F8C(const char *, void (*)(void), void *, u32);
extern u32 fn_1_407C(u32);
extern void fn_1_41A8(void);
extern void fn_1_426C(s32);
extern u32 fn_1_435C(void *);
extern void *fn_1_45D0(void *, u32, const char *, s32);
extern void fn_1_46B4(void *, void *, const char *, s32);
extern void fn_1_4A00(s32, u8, void *);
extern s32 fn_1_4C10(void);
extern s32 fn_1_4CAC(void);
extern void fn_1_4FEC(void);
extern s32 fn_1_509C(void);
extern void fn_1_5104(void);
extern void fn_1_5370(s32, s32);
extern void fn_1_3EB78(s32, s32, s32, s32);
extern void fn_1_3ED8C(s32, s32, s32, u8, s32, s32, s32);
extern void fn_1_3EF08(u8);
extern void fn_1_3EF14(void *);
extern void fn_1_3EF8C(u8);
extern void fn_1_3EFF0(void (*)(TitleDemoObj *), u8);
extern int fn_1_3F038(void);
extern s32 fn_1_3FC38(void);
extern void fn_1_3FC68(s32);
extern void fn_1_4100C(void);
extern void fn_1_41104(u32);
extern s32 fn_1_465D0(char *, s32);
extern void fn_1_46A60(void);
extern u32 fn_1_4706C(void);
extern void fn_1_479F0(s32);
extern void fn_1_47A60(s16);
extern u32 fn_1_47E54(u32);
extern u32 fn_1_47F74(s32);
extern u32 fn_1_48140(s32);
extern u16 fn_1_48690(u32);
extern u16 fn_1_486C4(u32);
extern void fn_1_49410(void);
extern void fn_1_49514(GXColor);
extern void fn_1_49528(GXColor);
extern void fn_1_4954C(f32);
extern void fn_1_4955C(f32, f32);
extern void fn_1_49590(f32);
extern void fn_1_495B0(u32);
extern void fn_1_495C8(u8);
extern void fn_1_495FC(void);
extern void fn_1_49614(void);
extern void fn_1_4966C(f32, f32);
extern void fn_1_496FC(f32, f32);
extern void fn_1_4AEB4(f32);
extern void fn_1_4AEC0(u32);
extern void fn_1_4D0A0(void);
extern void fn_1_4D2AC(GXColor *, f32, f32);
extern void fn_1_4D494(void);
extern void fn_1_4D4C8(GXColor, f32, f32);
extern s32 fn_1_4E724(FontDrawPacket *);
extern void fn_1_4FD64(void);
extern void fn_1_52070(u32);
extern void fn_1_52088(void);
extern void fn_1_53BD8(GXColor *, f32, f32, f32, f32, f32);
extern void fn_1_53C9C(GXColor *, char *, f32, f32, f32, f32, f32);
extern void fn_1_54278(s32, s32);
extern void fn_1_5428C(f32);
extern u32 fn_1_7BA08(s32, s32, s32);
extern void fn_1_7BA48(void *);
extern void fn_1_7BAF8(void);
extern void fn_1_7B084(s32, s32);
extern char *fn_1_7F518(s16, char *, s32);
extern void fn_1_7FFF0(void);
extern void fn_1_8001C(void);
extern void fn_1_9A958(s32, s32);
extern void fn_1_A1340(void);
extern void fn_1_A1360(void);
extern void fn_1_A1364(u32);
extern void fn_1_A1588(void *, u8);
extern void fn_1_A2D84(u32);
extern void fn_1_A5EFC(void);
#if VERSION == VERSION_JPN
extern s32 fn_1_A66FC(void);
#define GAME_DATA_READY() fn_1_A66FC()
#else
extern s32 fn_1_A66FC(void *);
#define GAME_DATA_READY() fn_1_A66FC(lbl_8_bss_238)
#endif
extern void fn_1_A8F78(void);
extern s32 fn_1_AA6D8(s32, s32, TitleCardRequest *);
extern u8 fn_1_B7C00(void);
extern s32 fn_1_B7C5C(void);
extern void fn_1_B7CE4(s32, char *);
extern void fn_1_B7E14(char *);
extern s32 fn_1_B7E98(s32);
extern s32 fn_1_B7EC4(s32);
extern s32 fn_1_B800C(s32);
extern void fn_1_B80F0(s32);
extern void fn_1_B8338(s32);
extern s32 fn_1_B88C4(void);
extern void fn_1_B8E84(s32, u8 *, s32 *, s32 *);
extern s32 fn_1_B8EDC(s32);
extern void fn_1_C3378(void);
extern void fn_1_C34F0(void);
extern u32 fn_1_C3688(void);
extern void fn_1_D0790(void);
extern s32 fn_1_F7954(void);
extern void fn_1_F7A20(void);

extern void fn_8_68D8(void);
extern void fn_8_68F4(void);
extern void fn_8_69D8(void);
extern void fn_8_6A50(void);
extern void fn_8_6A70(void);
extern void fn_8_6C50(void);
extern void fn_8_C038(void);
extern void fn_8_D024(void);
extern void fn_8_D034(void);
extern void fn_8_D5F4(void);
extern u32 fn_8_F9E4(void *, void *, u32);
extern s32 fn_8_FC5C(void);
extern void fn_8_FF9C(void);
extern void fn_8_10084(char *);
extern void fn_8_100B4(void);

void fn_8_784(TitleDemoObj *obj);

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

void fn_8_BD8(void);
void fn_8_BDC(void);
void fn_8_BE0(void);
void fn_8_BE4(void);
void fn_8_EC4(void);
void fn_8_1304(void);
void fn_8_1344(void);
void fn_8_1394(void);
void fn_8_1C08(void);
void fn_8_1C0C(void);
void fn_8_1C10(void);
void fn_8_1C14(void);
void fn_8_1C18(void);
void fn_8_1C90(void);
void fn_8_1F64(void);
void fn_8_1F74(void);
void fn_8_1FB0(void);
void fn_8_2120(void);
void fn_8_25F8(void);
void fn_8_2660(void);
void fn_8_4E8C(void);
void fn_8_4E90(void);
void fn_8_4F64(void);
void fn_8_516C(void);
void fn_8_520C(void);
void fn_8_5210(void);
void fn_8_5214(void);
void fn_8_5218(void);
void fn_8_530C(void);
void fn_8_5514(void);
void fn_8_55CC(void);
void fn_8_5608(void);
void fn_8_5810(void);
void fn_8_5B44(void);
void fn_8_5C4C(void);
void fn_8_5C50(void);
#if VERSION == VERSION_PAL
void rgn_fn_8_2454(void);
void rgn_fn_8_2494(void);
void rgn_fn_8_24DC(void);
#endif

typedef struct {
    char *name;
    void (*init)(void);
    void (*main)(void);
    void (*exit)(void);
} TitleScene;

TitleScene title_scenes[] = {
    { "prog", fn_8_1F74, fn_8_1FB0, fn_8_2120 },
    { "memcard", fn_8_25F8, fn_8_2660, fn_8_4E8C },
    { "title", fn_8_1C18, fn_8_1C90, fn_8_1F64 },
    { "demo", fn_8_1344, fn_8_1394, fn_8_1C08 },
    { "menu", fn_8_1C0C, fn_8_1C10, fn_8_1C14 },
    { "logo", fn_8_BE4, fn_8_EC4, fn_8_1304 },
    { "warning", fn_8_BD8, fn_8_BDC, fn_8_BE0 },
    { "operation", fn_8_4E90, fn_8_4F64, fn_8_516C },
    { "rating", fn_8_520C, fn_8_5210, fn_8_5214 },
    { "card", fn_8_5218, fn_8_530C, fn_8_5514 },
    { "ranking", fn_8_55CC, fn_8_5608, fn_8_5810 },
    { "movie", fn_8_5B44, fn_8_5C4C, fn_8_5C50 },
#if VERSION == VERSION_PAL
    { "sel50_60", rgn_fn_8_2454, rgn_fn_8_2494, rgn_fn_8_24DC },
#endif
};

/* Demo text: {frames to wait, command}; 6 ends the list. */
typedef struct {
    s16 wait;
    s16 cmd;
} TitleStep;

static TitleStep title_steps[2] = { { 11040, 0 }, { 300, 6 } };

/* .bss objects of title.c, named by retail offset. The scalars with an initializer come first. */
u8 lbl_8_bss_0 = 0;  /* demo: waiting for Start */
u8 lbl_8_bss_1 = 0;  /* Start pressed, leave the attract loop */
u8 lbl_8_bss_2 = 0;  /* "press start" is shown */
f32 lbl_8_bss_4 = 0.0f;
void *lbl_8_bss_8 = 0;  /* light work */
u8 lbl_8_bss_C = 0;  /* fire buffer being read */
u8 lbl_8_bss_20[2 * 256] __attribute__((aligned(32)));  /* fire I8 texture, double buffered */
f32 lbl_8_bss_220;
s16 lbl_8_bss_224;  /* demo course */
int lbl_8_bss_228;  /* demo text frames left */
int lbl_8_bss_22C;  /* demo text step */
u8 lbl_8_bss_230;
void *lbl_8_bss_234;
void *lbl_8_bss_238;
u8 lbl_8_bss_23C;
u8 lbl_8_bss_23D;
u16 lbl_8_bss_23E;  /* logo frames left */
u8 lbl_8_bss_240;   /* logo step */
u8 lbl_8_bss_241;
u8 lbl_8_bss_242;
s32 lbl_8_bss_244;  /* frames in this memory card state */
u8 lbl_8_bss_248;
u32 lbl_8_bss_24C;  /* tries */
u8 lbl_8_bss_250[2]; /* memory card state; nothing reads the second byte */
u8 lbl_8_bss_252;
s32 lbl_8_bss_254;
s32 lbl_8_bss_258;
#if VERSION != VERSION_JPN
s32 lbl_8_bss_25C;   /* last memory card result */
#endif
u8 lbl_8_bss_260;   /* yes/no cursor, 1 = no */
s32 lbl_8_bss_264;
u8 lbl_8_bss_268[0x20];  /* the entered name */
s32 lbl_8_bss_288;  /* light task */
s32 lbl_8_bss_28C;  /* operation card display task */
#if VERSION == VERSION_PAL
/* The letter tables fn_8_5840 uses for the selected language. */
char *title_wide_upper;
char *title_wide_lower;
char *title_upper;
char *title_lower;
#endif
/* Unknown retail object: nothing in the module reads it. */
u32 lbl_8_bss_290[6];

#define TEX_WIDTH(image) (fn_1_48690(image))
#define TEX_HEIGHT(image) ((fn_1_486C4(image) >> 2) & 0x3FFF)

static void draw_press_start_image(void) {
    FontDrawPacket packet;
    packet = lbl_1_rodata_26F8;
    packet.image = 0x102;
    fn_1_51678(&packet, packet.image, 0, TEX_HEIGHT(packet.image) * 3, TEX_WIDTH(packet.image), TEX_HEIGHT(packet.image));
    packet.x = 320.0f;
    packet.y = 362.0f;
    packet.z = 1.0f;
    packet.flags = 6;
    fn_1_4F734(&packet);
}

/* The blinking "press start" line. */
#if VERSION == VERSION_JPN
#define PRESS_START_LIT (lbl_801A66A0 & 0x18)
#else
#define PRESS_START_LIT (lbl_8_bss_2 && (lbl_801A66A0 & 0x18))
#endif

static void draw_press_start(void) {
    fn_1_52070(320);
    if (PRESS_START_LIT) {
        draw_press_start_image();
    }
    fn_1_52088();
}

/* Tiled 16x16 I8 offset; out-of-range tile bases select byte zero. */
inline static s32 fire_texel_offset(u32 x, u32 y, u32 buf)
{
  u32 t = ((x / 8) + ((y / 4) * 2)) * 32;
  u32 column = x % 8;
  return (t > 255) ? (0) : (((((y % 4) * 8) + t) + column) + (buf * 256));
}

inline static s32 fire_row_offset(u32 x, u32 tile_y, u32 row, u32 buf)
{
  u32 t;
  u32 column;
  t = ((x / 8) + tile_y) * 32;
  column = x % 8;
  return (t > 255) ? (0) : (((t + row) + column) + (buf * 256));
}

inline static s32 fire_row_byte_offset(u32 x, u32 tile_y, u32 row, u32 buf)
{
  u32 t;
  u32 column;
  t = ((x / 8) + tile_y) * 32;
  column = x % 8;
  return (t > 255) ? (0) : (((t + row) + column) + buf);
}

/* WARNING: compiler-diff device, not original code */
#pragma opt_loop_invariants off
void fn_8_0(const FontDrawPacket *packet, FontVertex *vertices)
{
  u32 src;
  s32 v;
  u32 y;
  struct
  {
    u32 value;
  } tile_below;  /* WARNING: compiler-diff device, not original code (one-field carrier) */
  struct
  {
    u32 value;
  } tile_above;  /* WARNING: compiler-diff device, not original code (one-field carrier) */
  struct
  {
    u32 value;
  } tile_y;  /* WARNING: compiler-diff device, not original code (one-field carrier) */
  struct
  {
    u32 value;
  } i;  /* WARNING: compiler-diff device, not original code (one-field carrier) */
  u32 next;
  u32 tex_obj[8];
  fn_80074660(2);
  fn_80073678(3);
  fn_80073898(0);
  fn_800729B0(0, 0, 1, 2, 3);
  fn_800729B0(1, 0, 0, 0, 2);
  fn_80073C6C(1);
  fn_800745A4(0, 1, 4, 60, 0, 125);
  fn_80072AB0(1, 0, 1);
  fn_800734A8(1, 0, 0, 4);
  fn_80072C24(1, 8, 9, 8, 15);
  fn_80072D64(1, 8, 0, 0, 1, 3);
  fn_80072CC4(1, 7, 7, 7, 0);
  fn_80072E20(1, 0, 0, 0, 1, 0);
  next = (lbl_8_bss_C ^ 1) * 256;
  {
    u32 seed_x;
    for (seed_x = 0; seed_x < 16; seed_x++)
    {
      i.value = fire_texel_offset(seed_x, 14, lbl_8_bss_C);
      if ((seed_x % 8) == (OSGetTick() & 7))
      {
        v = 255;
      }
      else
        if (i.value[lbl_8_bss_20] > 40)
      {
        v = i.value[lbl_8_bss_20] - 40;
      }
      else
      {
        v = 0;
      }
      lbl_8_bss_20[i.value] = v;
      lbl_8_bss_20[fire_texel_offset(seed_x, 15, lbl_8_bss_C)] = 0;
    }

  }
  {
    src = lbl_8_bss_C;
    for (y = 1; y < 15; y++)
    {
      tile_y.value = (y / 4) * 2;
      tile_below.value = ((y + 1) / 4) * 2;
      tile_above.value = ((y - 1) / 4) * 2;
      {
        u32 col;
        for (col = 0; col < 16; col++)
        {
          u32 center = fire_row_offset(col, tile_y.value, (y % 4) * 8, src);
          u32 right = fire_row_offset(col + 1, tile_y.value, (y % 4) * 8, src);
          u32 left = fire_row_offset(col - 1, tile_y.value, (y % 4) * 8, src);
          u32 below = fire_row_offset(col, tile_below.value, ((y + 1) % 4) * 8, src);
          u32 above = fire_row_offset(col, tile_above.value, ((y - 1) % 4) * 8, src);
          v = (lbl_8_bss_20[center] + lbl_8_bss_20[right] + lbl_8_bss_20[left]) * 2;
          v += lbl_8_bss_20[below] + lbl_8_bss_20[above];
          v = (v * 9) / 64;
          if (v > 255)
          {
            v = 255;
          }
          lbl_8_bss_20[fire_row_offset(col, tile_above.value, ((y - 1) % 4) * 8, src ^ 1)] = v;
        }

      }
    }

  }
  DCFlushRange(lbl_8_bss_20 + next, 256);
  GXInitTexObj(tex_obj, lbl_8_bss_20 + next, 16, 16, 1, 2, 2, 0);
  fn_80073778(tex_obj, 1);
  lbl_8_bss_C ^= 1;
  lbl_8006DAEC();
  lbl_8006D7F4(0.0f, 0.4f, 0.0f);
  lbl_8006E15C(3.5f, 0.67f, 1.0f);
  GXLoadTexMtxImm(lbl_801A6D00, 30, 1);
  GXLoadTexMtxImm(lbl_801A6D00, 64, 0);
  lbl_8006DB30();
  fn_80072AB0(2, 0, 0);
  fn_800745A4(1, 1, 4, 30, 0, 125);
  fn_80073C6C(2);
  fn_800734A8(2, 1, 1, 4);
  fn_80072C24(2, 15, 8, 6, 0);
  fn_80072D64(2, 1, 0, 0, 1, 0);
  fn_80072CC4(2, 7, 7, 7, 0);
  fn_80072E20(2, 0, 0, 0, 1, 0);
}

#pragma opt_loop_invariants reset

/* The fire logo: the burning pass, then the plain logo over it. */
static void draw_logo(f32 alpha) {
    FontDrawPacket packet;
    fn_1_52070(320);
    packet = lbl_1_rodata_26F8;
    packet.image = 0x300;
    packet.x = 320.0f;
    packet.y = 120.0f;
    packet.z = 2.0f;
    packet.flags = 6;
    packet.color.r = 255;
    packet.color.g = 255;
    packet.color.b = 255;
    packet.alpha = alpha;
    packet.flags |= 0x4000000;
    packet.vertex_callback = fn_8_0;
    fn_1_4F734(&packet);
    packet.flags &= ~0x4000000;
    packet.image = 0x302;
    packet.alpha = 0.75f * alpha;
    packet.z = 3.0f;
    fn_1_4F734(&packet);
    lbl_8_bss_220 = 1.0f - alpha;
    fn_1_52088();
}

/* The copyright line. */
static void draw_copyright(void) {
    FontDrawPacket packet;
    fn_1_52070(96);
    packet = lbl_1_rodata_26F8;
    packet.image = 0x100;
    packet.x = 16.0f;
    packet.y = 464.0f;
    packet.z = 0.01f;
    packet.flags = 13;
    fn_1_51678(&packet, 0x100, 0, 0, 250, 34);
    fn_1_4F734(&packet);
    fn_1_52088();
    fn_1_52070(544);
    lbl_8_bss_220 = 1.0f;
    fn_1_52088();
}

/* Choose what follows the attract loop: the opening movie on every other pass, else the demo race. */
static void start_demo(void) {
    s32 opening = lbl_1_bss_58.opening;
    switch (opening) {
    case 1:
    case 3:
        lbl_1_bss_96A = 0xA4;
        break;
    case 0:
    case 2:
    default:
        lbl_1_bss_96A = 0x9C;
        break;
    }
    lbl_1_bss_58.opening = (opening + 1) & 3;
    if (lbl_1_bss_96A == 0x9C) {
        fn_1_3EF8C(6);
        fn_1_3ED8C(0, 3, 1, lbl_8_bss_224, 10, 30, 0);
        fn_1_3EB78(0, 0, 0, 0);
        fn_1_3EFF0(fn_8_784, 1);
        fn_8006CE1C(1.0f);
        fn_1_3EF08(1);
    }
}

/* Look for Start on the first `count` connected pads and make that port the active player. */
static s32 check_start(GamePad *pad, TitlePadStatus *status, s32 count) {
    s32 port;
    for (port = 0; port < count; port++, status++, pad++) {
        if (status->err == 0 && (pad->pressed.buttons & 0x1000)) {
            lbl_1_bss_8B3A0.player_port = port;
            return 1;
        }
    }
    return 0;
}

int fn_8_4D8(u32 *flags) {
    if (lbl_8_bss_228 != 0) {
        lbl_8_bss_228--;
    } else {
        lbl_8_bss_22C++;
        lbl_8_bss_228 = FRAMES(title_steps[lbl_8_bss_22C].wait);
    }
    if (title_steps[lbl_8_bss_22C].cmd == 6) {
        *flags &= ~4;
        return 2;
    }
    if (title_steps[lbl_8_bss_22C].cmd == 0) {
        *flags &= ~4;
    } else {
        *flags |= 4;
        fn_1_49410();
        fn_1_495C8(9);
        fn_1_495FC();
        fn_1_4954C(0.1f);
        switch (title_steps[lbl_8_bss_22C].cmd) {
        case 1:
            fn_1_496FC(320.0f, 120.0f);
            fn_1_4A0D8("NINTENDO");
            break;
        case 2:
            fn_1_496FC(320.0f, 360.0f);
            fn_1_4A0D8("AMUSEMENT VISION");
            break;
        case 3:
            fn_1_496FC(320.0f, 240.0f);
            fn_1_4A0D8("F-ZERO for GC");
            break;
        case 4:
            fn_1_496FC(320.0f, 120.0f);
            fn_1_4A0D8("NINTENDO");
            fn_1_496FC(320.0f, 240.0f);
            fn_1_4A0D8("F-ZERO for GC");
            fn_1_496FC(320.0f, 360.0f);
            fn_1_4A0D8("AMUSEMENT VISION");
            break;
        case 5:
            fn_1_496FC(320.0f, 200.0f);
            fn_1_4A0D8("WELCOME TO");
            fn_1_496FC(320.0f, 240.0f);
            fn_1_4A0D8("OVER 2000km/h WORLD!");
            break;
        }
        fn_1_49614();
    }
    check_start(lbl_1_bss_9F8, lbl_1_bss_9C8, 1);
    return 0;
}

int fn_8_6FC(void) {
    return 0;
}

int fn_8_704(void) {
    lbl_8_bss_0 = 1;
    check_start(lbl_1_bss_9F8, lbl_1_bss_9C8, 1);
    return 6;
}

s32 fn_8_754(void) {
    lbl_8_bss_230 = 0;
    fn_1_D0790();
    return 0;
}

void fn_8_784(TitleDemoObj *obj) {
    obj->step = fn_8_4D8;
    obj->start = fn_8_704;
    obj->idle = fn_8_6FC;
    obj->end = fn_8_754;
    lbl_8_bss_228 = 0;
    lbl_8_bss_22C = -1;
    fn_1_5370(1, 0);
    obj->flags |= VERSION_SELECT(0x8208109, 0x8208109, 0x208109);
    fn_1_A1588(*lbl_1_bss_6EAD0, 1);
}

extern void fn_8_954(void);
extern void fn_8_AA8(void);
extern void fn_8_B7C(void);

void _prolog(void) {
    lbl_8_bss_234 = fn_1_45D0(lbl_801A6410, 0x173C, "title.c", VERSION_SELECT(753, 764, 751));
    lbl_8_bss_238 = fn_1_45D0(lbl_801A6410, 0x173C, "title.c", VERSION_SELECT(754, 765, 752));
    fn_1_3CF0(lbl_8_bss_234, 0x80);
    fn_1_3CF0(lbl_8_bss_238, 0x80);
    fn_1_479F0(lbl_1_bss_960);
    lbl_1_bss_7167C = fn_8_954;
    lbl_1_bss_71680 = fn_8_AA8;
    lbl_1_bss_71684 = fn_8_B7C;
    lbl_8_bss_23C = 0;
    if (lbl_1_bss_964 == 8 && lbl_1_bss_58.unk_1C != 0) {
        lbl_1_bss_8B3A0.player_port = 0;
        lbl_1_bss_968 = 1;
    } else {
        lbl_1_bss_96A = 0x9E;
    }
    lbl_8_bss_23D = 0;
    fn_1_A8F78();
}

/* Nobody has left the attract loop yet. */
#if VERSION == VERSION_JPN
#define LOOP_RUNS_ON (lbl_8_bss_1 == 0)
#else
#define LOOP_RUNS_ON (lbl_8_bss_2 == 0 || lbl_8_bss_1 == 0)
#endif

void fn_8_954(void) {
    if (lbl_1_bss_968 != -1 || lbl_1_bss_96A != -1) {
        return;
    }
    if (LOOP_RUNS_ON) {
        if (lbl_8_bss_23D == 0) {
            if (lbl_8_bss_2 == 0) {
                return;
            }
            if (check_start(lbl_1_bss_9F8, lbl_1_bss_9C8, 1) == 0) {
                return;
            }
            if (fn_1_4C10() == 0 || fn_1_4CAC() != 0) {
                fn_1_4A00(0, 15, lbl_8_bss_238);
            }
            lbl_8_bss_23D = 1;
            return;
        }
        if (fn_1_4C10() != 0) {
            return;
        }
    }
    if (!lbl_801A66B8) {
        fn_1_A5EFC();
        lbl_801A66B8 = 1;
    }
    lbl_1_bss_8B3A0.unk_94 = 0;
    lbl_1_bss_968 = 1;
    lbl_8_bss_23D = 0;
    lbl_8_bss_1 = 0;
    lbl_801A66BA = 0;
}

void fn_8_AA8(void) {
    fn_1_3CC4(fn_1_407C(fn_1_435C(lbl_8_bss_234)));
    fn_1_407C(fn_1_435C(lbl_8_bss_238));
}

/* Load the game data that is kept for good. */
static void load_game_data(void) {
    if (!lbl_801A66B9) {
        fn_1_4FEC();
        fn_1_C3378();
        fn_1_F7A20();
        lbl_801A66B9 = 1;
    }
}

void _epilog(void) {
    load_game_data();
    if (fn_1_3FC38()) {
        fn_1_37E98();
    }
    fn_1_435C(lbl_8_bss_234);
    fn_1_41A8();
    fn_1_435C(lbl_8_bss_238);
    fn_1_41A8();
    fn_1_47A60(lbl_1_bss_960);
}

/* Start scene lbl_1_bss_962: install its main and exit handlers and run its init. */
void fn_8_B7C(void) {
    int scene = lbl_1_bss_962 - 0x99;
    lbl_1_bss_71688 = title_scenes[scene].main;
    lbl_1_bss_7168C = title_scenes[scene].exit;
    title_scenes[scene].init();
}

void fn_8_BD8(void) {
}

void fn_8_BDC(void) {
}

void fn_8_BE0(void) {
}

/* 15-bit random number. */
static inline s32 title_rand(void) {
    lbl_801A63C0 = lbl_801A63C0 * 0x676A4B6B + 0x33CB;
    return (lbl_801A63C0 >> 16) & 0x7FFF;
}

void fn_8_BE4(void) {
    char name[0x20];

    if (lbl_1_bss_966 != 0xA1) {
        fn_1_47F74(0x8E);
    }
    lbl_8_bss_23E = 30;
    if (lbl_801A66BA == 0) {
        lbl_8_bss_2 = 1;
        lbl_8_bss_240 = 0;
    } else {
        lbl_8_bss_240 = 1;
    }
    switch ((title_rand() >> 8) % 14) {
    case 0: lbl_8_bss_224 = 1; break;
    case 1: lbl_8_bss_224 = 16; break;
    case 2: lbl_8_bss_224 = 8; break;
    case 3: lbl_8_bss_224 = 26; break;
    case 4: lbl_8_bss_224 = 5; break;
    case 5: lbl_8_bss_224 = 14; break;
    case 6: lbl_8_bss_224 = 7; break;
    case 7: lbl_8_bss_224 = 11; break;
    case 8: lbl_8_bss_224 = 13; break;
    case 9: lbl_8_bss_224 = 3; break;
    case 10: lbl_8_bss_224 = 15; break;
    case 11: lbl_8_bss_224 = 10; break;
    case 12: lbl_8_bss_224 = 29; break;
    case 13: lbl_8_bss_224 = 9; break;
    case 14: lbl_8_bss_224 = 27; break;
    default: lbl_8_bss_224 = 1; break;
    }

    if (lbl_1_bss_58.opening == 0 || lbl_1_bss_58.opening == 2) {
        s8 i;
        fn_1_4706C();
        fn_1_46A60();
        fn_1_47E54(1);
        fn_1_47E54(3);
        fn_1_7B084(lbl_8_bss_224, 0);
        fn_1_9A958(lbl_8_bss_224, 0);
        fn_1_7FFF0();
        fn_1_8001C();
        for (i = 0; i < 41; i++) {
            char tmp[0x20];
            sprintf(name, "vehicle/%s_e.arc.lz", fn_1_7F518(i, tmp, 0));
            fn_1_465D0(name, 1);
        }
        fn_1_4100C();
        fn_1_41104(2);
    } else {
        fn_1_4706C();
        fn_1_47E54(1);
        fn_1_47E54(0x87);
        fn_1_465D0("movie/story00.txt", 1);
        fn_1_465D0("movie/story01A.txt", 1);
        fn_1_465D0("vehicle/vehicle_sel.arc.lz", 1);
        fn_1_41104(1);
        fn_1_47E54(0x9A);
        fn_1_47E54(0x9B);
        fn_1_47E54(0x9D);
        fn_1_47E54(0xA1);
        fn_1_47E54(0x9C);
        fn_1_47E54(0xA2);
    }
    fn_8006CE1C(0.0f);
    fn_1_A1340();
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
    { { 0x8E00, 6, 0x63 }, { 0x8E01, 6, 0x100 } },
    { { 0x8E03, 10, 0xF0 }, { -1, 0, 0 } },
    { { -1, 0, 0 }, { -1, 0, 0 } },
};

void fn_8_EC4(void) {
    FontDrawPacket packet;

    fn_1_52070(320);
    fn_80005E0C();
    fn_80005E0C();
    if (lbl_8_bss_23E != 0) {
        lbl_8_bss_23E--;
    }
    fn_1_A1360();
    {
        GXColor color = { 0, 0, 0, 0 };
        fn_80007AB4(&color);
    }

    if (title_logo_lines[lbl_8_bss_240][0].image != -2) {
        packet = lbl_1_rodata_26F8;
        packet.x = 320.0f;
        packet.z = 3.0f;
        if (lbl_8_bss_23E > 30) {
            packet.alpha = 1.0f;
        } else {
            packet.alpha = lbl_8_bss_23E / 30.0f;
        }
        packet.image = title_logo_lines[lbl_8_bss_240][0].image;
        packet.flags = title_logo_lines[lbl_8_bss_240][0].flags;
        packet.y = title_logo_lines[lbl_8_bss_240][0].y;
        fn_1_4E724(&packet);
        if (title_logo_lines[lbl_8_bss_240][1].image != -1) {
            packet.image = title_logo_lines[lbl_8_bss_240][1].image;
            packet.flags = title_logo_lines[lbl_8_bss_240][1].flags;
            packet.y = title_logo_lines[lbl_8_bss_240][1].y;
            fn_1_4E724(&packet);
        }
    }

    if (lbl_8_bss_241) {
        if (fn_1_4C10()) {
            fn_1_52088();
            return;
        }
        if (lbl_801A66BA) {
#if VERSION == VERSION_PAL
            lbl_1_bss_96A = rgn_lbl_1_bss_7031C.ask ? 0xA5 : 0x99;
#else
            lbl_1_bss_96A = 0x99;
#endif
            lbl_801A66BA = 0;
        } else {
            start_demo();
        }
        fn_1_52088();
        return;
    }

    if (lbl_8_bss_23E > 30) {
        fn_1_52088();
        return;
    }
    if (title_logo_lines[lbl_8_bss_240 + 1][0].image == -1) {
        if (fn_1_4C10()) {
            fn_1_52088();
            return;
        }
        fn_1_4A00(0, 15, lbl_8_bss_238);
#if VERSION == VERSION_PAL
        switch (VIGetTvFormat()) {
        case 0:
        case 2:
        default:
            rgn_lbl_1_bss_7031C.ask = 0;
            break;
        case 1:
        case 5:
            rgn_lbl_1_bss_7031C.ask = 1;
            break;
        }
#endif
        lbl_8_bss_241 = 1;
        fn_1_52088();
        return;
    }
    packet = lbl_1_rodata_26F8;
    packet.z = 2.0f;
    packet.x = 320.0f;
    packet.alpha = (30 - lbl_8_bss_23E) / 30.0f;
    packet.image = title_logo_lines[lbl_8_bss_240 + 1][0].image;
    packet.flags = title_logo_lines[lbl_8_bss_240 + 1][0].flags;
    packet.y = title_logo_lines[lbl_8_bss_240 + 1][0].y;
    fn_1_4E724(&packet);
    if (title_logo_lines[lbl_8_bss_240 + 1][1].image != -1) {
        packet.image = title_logo_lines[lbl_8_bss_240 + 1][1].image;
        packet.flags = title_logo_lines[lbl_8_bss_240 + 1][1].flags;
        packet.y = title_logo_lines[lbl_8_bss_240 + 1][1].y;
        fn_1_4E724(&packet);
    }
    if (lbl_8_bss_23E == 0) {
        lbl_8_bss_23E = 280;
        lbl_8_bss_240++;
    }
    fn_1_52088();
}

void fn_8_1304(void) {
    lbl_8_bss_2 = 0;
    lbl_8_bss_241 = 0;
    fn_1_A8F78();
    fn_1_A1364(fn_1_48140(0x8E));
}

void fn_8_1344(void) {
    lbl_8_bss_242 = 0;
    lbl_8_bss_4 = 0.0f;
    fn_1_47F74(1);
    fn_1_47F74(3);
}

/* The running demo, as fn_1_3EF14 reports it. */
typedef struct {
    u32 flags;
    u8 pad_4[0x14B4];
} TitleDemoInfo;

/* Demo length: the race, then the last 20 seconds. */
#define DEMO_FRAMES (FRAMES(9840) + FRAMES(1200))

void fn_8_1394(void) {
#if VERSION != VERSION_JPN
    TitleDemoInfo info;
#endif

    lbl_8_bss_220 = 1.0f;
    if (DEMO_FRAMES - FRAMES(60) < lbl_8_bss_228 && lbl_8_bss_228 <= DEMO_FRAMES) {
        draw_logo((DEMO_FRAMES - lbl_8_bss_228) / (f32)FRAMES(60));
    }
    if (DEMO_FRAMES - FRAMES(60) - FRAMES(300) < lbl_8_bss_228 && lbl_8_bss_228 <= DEMO_FRAMES - FRAMES(60)) {
        draw_logo(1.0f);
    }
    if (DEMO_FRAMES - FRAMES(60) - FRAMES(300) - FRAMES(60) < lbl_8_bss_228 && lbl_8_bss_228 <= DEMO_FRAMES - FRAMES(60) - FRAMES(300)) {
        draw_logo(1.0f - (DEMO_FRAMES - FRAMES(60) - FRAMES(300) - lbl_8_bss_228) / (f32)FRAMES(60));
    }
    if (fn_1_3FC38() != 0 && lbl_8_bss_228 == FRAMES(1200)) {
        fn_1_5370(4, 0);
        fn_1_3FC68(0);
    }
    if (FRAMES(1200) - FRAMES(180) < lbl_8_bss_228 && lbl_8_bss_228 <= FRAMES(1200)) {
        draw_logo((FRAMES(1200) - lbl_8_bss_228) / (f32)FRAMES(180));
    }
    if (lbl_8_bss_228 <= FRAMES(1200) - FRAMES(180)) {
        draw_logo(1.0f);
    }
#if VERSION != VERSION_JPN
    fn_1_3EF14(&info);
    /* no "press start" in the last and first three seconds of each half */
#if VERSION == VERSION_PAL
    if (lbl_8_bss_228 <= 180.0f) {
        lbl_8_bss_2 = 0;
        info.flags &= ~4;
    } else if (FRAMES(1200) - 180.0f <= lbl_8_bss_228 && lbl_8_bss_228 <= FRAMES(1200)) {
        lbl_8_bss_2 = 0;
        info.flags &= ~4;
    } else if (DEMO_FRAMES - 180.0f <= lbl_8_bss_228) {
        lbl_8_bss_2 = 0;
        info.flags &= ~4;
    } else {
        lbl_8_bss_2 = 1;
        info.flags |= 4;
    }
#else
    if (DEMO_FRAMES - 180.0f <= lbl_8_bss_228) {
        lbl_8_bss_2 = 0;
        info.flags &= ~4;
    } else if (FRAMES(1200) - 180.0f <= lbl_8_bss_228 && lbl_8_bss_228 <= FRAMES(1200)) {
        lbl_8_bss_2 = 0;
        info.flags &= ~4;
    } else {
        lbl_8_bss_2 = 1;
        info.flags |= 4;
    }
#endif
#endif
    if (lbl_8_bss_228 == 15 && fn_1_4C10() == 0) {
        lbl_8_bss_242 = 1;
    }
    if (lbl_8_bss_242 != 0) {
        if (fn_1_3F038() != 0) {
            if (lbl_8_bss_0 != 0) {
                lbl_8_bss_1 = 1;
                lbl_8_bss_0 = 0;
            } else {
                lbl_1_bss_96A = 0x9E;
            }
        }
        fn_1_52088();
        return;
    }
    draw_copyright();
    draw_press_start();
    if (fn_1_3F038() != 0) {
        if (lbl_8_bss_0 != 0) {
            lbl_8_bss_1 = 1;
            lbl_8_bss_0 = 0;
        } else {
            lbl_1_bss_96A = 0x9B;
        }
    }
    fn_1_52088();
    if (!lbl_8_bss_4) {
        fn_1_465D0("vehicle/vehicle_sel.arc.lz", 1);
        fn_1_41104(1);
        fn_1_47E54(0x9A);
        fn_1_47E54(0x9B);
        fn_1_47E54(0x9D);
        fn_1_47E54(0xA1);
        fn_1_47E54(0x9C);
        fn_1_47E54(0xA2);
        lbl_8_bss_4 = 1.0f;
    }
}

void fn_8_1C08(void) {
}

void fn_8_1C0C(void) {
}

void fn_8_1C10(void) {
}

void fn_8_1C14(void) {
}

void fn_8_1C18(void) {
    fn_8006CE1C(0.0f);
    fn_1_4A00(1, 15, lbl_8_bss_238);
    lbl_1_bss_970 = FRAMES(600);
    fn_1_4706C();
    fn_1_7B084(lbl_8_bss_224, 0);
    fn_1_9A958(lbl_8_bss_224, 0);
    lbl_8_bss_2 = 1;
}

void fn_8_1C90(void) {
    draw_copyright();
    draw_press_start();
    draw_logo(1.0f);
    if (lbl_1_bss_970 != 0) {
        if (--lbl_1_bss_970 == 15 && fn_1_4C10() == 0) {
            fn_1_4A00(0, 15, lbl_8_bss_238);
        }
    } else if (fn_1_4C10() == 0) {
        lbl_1_bss_96A = 0x9E;
    }
}

void fn_8_1F64(void) {
    lbl_8_bss_2 = 0;
}

void fn_8_1F74(void) {
    fn_8006CE1C(0.0f);
    if (lbl_801A66B8 == 0) {
        fn_1_A5EFC();
    }
}

void fn_8_1FB0(void) {
    if (lbl_801A66B8 != 0 || GAME_DATA_READY() != 0) {
        if (lbl_1_bss_7180C == 0) {
            load_game_data();
            start_demo();
        } else {
            lbl_1_bss_96A = 0x9A;
        }
        lbl_801A66B8 = 1;
    }
}

void fn_8_2120(void) {
}

#if VERSION == VERSION_PAL
/* The 50/60 Hz question. */
void rgn_fn_8_2454(void) {
    fn_8006CE1C(0.0f);
    if (rgn_lbl_1_bss_7031C.unk_6 != 2) {
        rgn_fn_1_A721C();
    }
}

void rgn_fn_8_2494(void) {
    if (rgn_lbl_1_bss_7031C.unk_6 == 2 || rgn_fn_1_A728C() != 0) {
        lbl_1_bss_96A = 0x9A;
    }
}

void rgn_fn_8_24DC(void) {
}
#endif

#if VERSION != VERSION_JPN
/* The larger message window. */
static void draw_large_window(void) {
    GXColor color = { 255, 255, 255, 255 };
    fn_1_53BD8(&color, 320.0f, 240.0f, 500.0f, 400.0f, 0.08f);
    if (lbl_8_bss_244 == 3) {
        fn_1_A2D84(0xA9010600);
    }
}

#endif

/* The message window. */
static void draw_window(void) {
    GXColor color = { 255, 255, 255, 255 };
    fn_1_53BD8(&color, 320.0f, 240.0f, VERSION_SELECT(500.0f, 600.0f, 500.0f), VERSION_SELECT(300.0f, 350.0f, 300.0f), 0.08f);
    if (lbl_8_bss_244 == 3) {
        fn_1_A2D84(0xA9010600);
    }
}

#if VERSION == VERSION_JPN
/* The Japanese build has one text style and one window. */
static void draw_message(char *text) {
    GXColor color = { 255, 255, 255, 255 };
    fn_1_4AEC0(1);
    fn_1_4AEB4(1.5f);
    fn_1_49410();
    fn_1_4966C(-1.0f, 8.0f);
    if (text == title_msg_no_space[lbl_801A66B4]) {
        fn_1_53C9C(&color, text, 320.0f, 150.0f, 0.07f, 30.0f, 0.55f);
    } else {
        fn_1_53C9C(&color, text, 320.0f, 150.0f, 0.07f, 30.0f, 0.75f);
    }
    fn_1_4AEC0(0);
    fn_1_4AEB4(0.0f);
}

static void draw_line(char *text, f32 y) {
    fn_1_4AEC0(1);
    fn_1_4AEB4(1.5f);
    fn_1_49410();
    fn_1_4955C(0.75f, 0.75f);
    fn_1_4954C(0.07f);
    fn_1_495C8(9);
    fn_1_496FC(320.0f, y);
    fn_1_4966C(-1.0f, 8.0f);
    fn_1_4A0D8(text);
    fn_1_4AEC0(0);
    fn_1_4AEB4(0.0f);
}

/* "Yes" and "No" side by side; the cursor's one is lit. */
static void draw_yes_no(u8 *no, f32 z) {
    GXColor blend;

    *(u32 *)&blend = fn_800081C8((GXColor){ 0xA0, 0x50, 0x50, 0x00 }, (GXColor){ 0xA0, 0xA0, 0xA0, 0x00 }, 1.0f);
    fn_1_49410();
    fn_1_4955C(0.75f, 0.75f);
    fn_1_4954C(z);
    fn_1_495C8(9);
    fn_1_496FC(288.0f, 320.0f);
    fn_1_495C8(10);
    if (*no == 0) {
        fn_1_4D494();
        fn_1_49514((GXColor){ 0xFF, 0xFF, 0xFF, 0x00 });
        fn_1_4AE0C("%s", title_memcard_text[TITLE_TEXT_YES][lbl_801A66B4]);
        fn_1_4D4C8(blend, z, 10.0f);
    } else {
        fn_1_49514((GXColor){ 0x70, 0x70, 0x70, 0x00 });
        fn_1_49528((GXColor){ 0x00, 0x00, 0x00, 0x00 });
        fn_1_4AE0C("%s", title_memcard_text[TITLE_TEXT_YES][lbl_801A66B4]);
    }
    fn_1_496FC(352.0f, 320.0f);
    fn_1_495C8(8);
    if (*no == 0) {
        fn_1_49514((GXColor){ 0x70, 0x70, 0x70, 0x00 });
        fn_1_49528((GXColor){ 0x00, 0x00, 0x00, 0x00 });
        fn_1_4AE0C("%s", title_memcard_text[TITLE_TEXT_NO][lbl_801A66B4]);
    } else {
        fn_1_4D494();
        fn_1_49514((GXColor){ 0xFF, 0xFF, 0xFF, 0x00 });
        fn_1_4AE0C("%s", title_memcard_text[TITLE_TEXT_NO][lbl_801A66B4]);
        fn_1_4D4C8(blend, z, 10.0f);
    }
}

static void ask_yes_no(u8 *no) {
    draw_yes_no(no, 0.07f);
}
#else
/* Japanese text gets wider letters, the other languages a shadow. */
static inline void begin_text_style(void) {
    if (lbl_801A66B4 == 5) {
        fn_1_4AEC0(1);
        fn_1_4AEB4(1.5f);
        fn_1_4966C(-1.0f, 8.0f);
    } else {
        fn_1_49590(0.5f);
        fn_1_495B0(0x80000000);
        fn_1_4966C(-1.0f, 4.0f);
    }
}

static inline void end_text_style(void) {
    if (lbl_801A66B4 == 5) {
        fn_1_4AEC0(0);
        fn_1_4AEB4(0.0f);
    }
}

/* A message paragraph; the "no space" message is the long one. */
static void draw_message(char *text) {
    GXColor color = { 255, 255, 255, 255 };
    fn_1_49410();
    begin_text_style();
    if (text == title_msg_no_space[lbl_801A66B4]) {
        fn_1_53C9C(&color, text, 320.0f, 190.0f, 0.07f, 30.0f, 0.55f);
    } else {
        fn_1_53C9C(&color, text, 320.0f, 150.0f, 0.07f, 30.0f, 0.75f);
    }
    end_text_style();
}

/* One centred line. */
static void draw_line(char *text, f32 y) {
    fn_1_49410();
    begin_text_style();
    fn_1_4955C(0.75f, 0.75f);
    fn_1_4954C(0.07f);
    fn_1_495C8(9);
    fn_1_496FC(320.0f, y);
    fn_1_4A0D8(text);
    end_text_style();
}

/* "Yes" and "No" side by side at height y; the cursor's one is lit. */
void fn_8_2124(s32 y, u8 *no, f32 z) {
    GXColor blend;

    *(u32 *)&blend = fn_800081C8((GXColor){ 0xA0, 0x50, 0x50, 0x00 }, (GXColor){ 0xA0, 0xA0, 0xA0, 0x00 }, 1.0f);
    fn_1_49410();
    fn_1_4955C(0.75f, 0.75f);
    fn_1_4954C(z);
    fn_1_495C8(9);
    if (lbl_801A66B4 != 5) {
        fn_1_49590(0.5f);
        fn_1_495B0(0x80000000);
        fn_1_4966C(0.0f, 4.0f);
    }
    fn_1_496FC(288.0f, y);
    fn_1_495C8(10);
    if (*no == 0) {
        fn_1_4D494();
        fn_1_49514((GXColor){ 0xFF, 0xFF, 0xFF, 0x00 });
        fn_1_4AE0C("%s", title_memcard_text[TITLE_TEXT_YES][lbl_801A66B4]);
        fn_1_4D4C8(blend, z, 10.0f);
    } else {
        fn_1_49514((GXColor){ 0x70, 0x70, 0x70, 0x00 });
        fn_1_49528((GXColor){ 0x00, 0x00, 0x00, 0x00 });
        fn_1_4AE0C("%s", title_memcard_text[TITLE_TEXT_YES][lbl_801A66B4]);
    }
    fn_1_496FC(352.0f, y);
    fn_1_495C8(8);
    if (*no == 0) {
        fn_1_49514((GXColor){ 0x70, 0x70, 0x70, 0x00 });
        fn_1_49528((GXColor){ 0x00, 0x00, 0x00, 0x00 });
        fn_1_4AE0C("%s", title_memcard_text[TITLE_TEXT_NO][lbl_801A66B4]);
    } else {
        fn_1_4D494();
        fn_1_49514((GXColor){ 0xFF, 0xFF, 0xFF, 0x00 });
        fn_1_4AE0C("%s", title_memcard_text[TITLE_TEXT_NO][lbl_801A66B4]);
        fn_1_4D4C8(blend, z, 10.0f);
    }
}

/* The same for a question on the normal window. */
void fn_8_23AC(u8 *no, f32 z) {
    GXColor blend;

    *(u32 *)&blend = fn_800081C8((GXColor){ 0xA0, 0x50, 0x50, 0x00 }, (GXColor){ 0xA0, 0xA0, 0xA0, 0x00 }, 1.0f);
    fn_1_49410();
    fn_1_4955C(0.75f, 0.75f);
    fn_1_4954C(z);
    fn_1_495C8(9);
    if (lbl_801A66B4 != 5) {
        fn_1_49590(0.5f);
        fn_1_495B0(0x80000000);
        fn_1_4966C(0.0f, 4.0f);
    }
    fn_1_496FC(288.0f, 320.0f);
    fn_1_495C8(10);
    if (*no == 0) {
        fn_1_4D494();
        fn_1_49514((GXColor){ 0xFF, 0xFF, 0xFF, 0x00 });
        fn_1_4AE0C("%s", title_memcard_text[TITLE_TEXT_YES][lbl_801A66B4]);
        fn_1_4D4C8(blend, z, 10.0f);
    } else {
        fn_1_49514((GXColor){ 0x70, 0x70, 0x70, 0x00 });
        fn_1_49528((GXColor){ 0x00, 0x00, 0x00, 0x00 });
        fn_1_4AE0C("%s", title_memcard_text[TITLE_TEXT_YES][lbl_801A66B4]);
    }
    fn_1_496FC(352.0f, 320.0f);
    fn_1_495C8(8);
    if (*no == 0) {
        fn_1_49514((GXColor){ 0x70, 0x70, 0x70, 0x00 });
        fn_1_49528((GXColor){ 0x00, 0x00, 0x00, 0x00 });
        fn_1_4AE0C("%s", title_memcard_text[TITLE_TEXT_NO][lbl_801A66B4]);
    } else {
        fn_1_4D494();
        fn_1_49514((GXColor){ 0xFF, 0xFF, 0xFF, 0x00 });
        fn_1_4AE0C("%s", title_memcard_text[TITLE_TEXT_NO][lbl_801A66B4]);
        fn_1_4D4C8(blend, z, 10.0f);
    }
}
#endif

static void move_yes_no(u8 *no) {
    if ((lbl_1_bss_9F8[0].repeat.buttons & 1) || (lbl_1_bss_9F8[0].repeat.analog & 1)) {
        *no = 0;
        fn_1_A2D84(0xA9011300);
    }
    if (((lbl_1_bss_9F8[0].repeat.buttons >> 1) & 1) || ((lbl_1_bss_9F8[0].repeat.analog >> 1) & 1)) {
        *no = 1;
        fn_1_A2D84(0xA9011300);
    }
}

void fn_8_25F8(void) {
    load_game_data();
    lbl_8_bss_244 = 0;
    lbl_8_bss_248 = 255;
    lbl_8_bss_24C = 0;
}

#define PAD_PRESSED(n) ((lbl_1_bss_9F8[0].pressed.buttons >> (n)) & 1)

/* The result of the last card operation; only the Japanese build does not keep it. */
#if VERSION == VERSION_JPN
#define CARD_RESULT ret
#define DRAW_YES_NO(no, z) draw_yes_no(no, z)
#define ASK_YES_NO(no) ask_yes_no(no)
#else
#define CARD_RESULT lbl_8_bss_25C
#define DRAW_YES_NO(no, z) fn_8_23AC(no, z)
#define ASK_YES_NO(no) fn_8_23AC(no, 0.07f)
#endif

/* A one-byte character in the entered name; PAL also has the accented letters. */
#if VERSION == VERSION_PAL
#define IS_ONE_BYTE(c) ((u8)(c) < 0x80 || (u8)(c) >= 0xA0)
#else
#define IS_ONE_BYTE(c) ((u8)(c) < 0x80)
#endif

/* Japanese full-width text to ASCII, see below. */
u8 *fn_8_5840(u8 *key);

/* The memory card scene. */
void fn_8_2660(void) {
    TitleCardRequest request;
    char message[0x400];
    char card_name[0x20];
    char text[0x20];
    s32 ret;
    u8 *src;
    u8 *dst;
    u8 *cp;

    lbl_8_bss_244++;
    if (lbl_8_bss_250[0] != lbl_8_bss_248) {
        lbl_8_bss_248 = lbl_8_bss_250[0];
        lbl_8_bss_244 = 0;
    }
    if (lbl_8_bss_244 < 10) {
        f32 f = lbl_8_bss_244 / 10.0f;
        fn_1_54278((s32)(320.0f * (1.0f - f) * (1.0f - f)), 0);
        fn_1_5428C(f * f);
    } else {
        fn_1_54278(0, 0);
        fn_1_5428C(1.0f);
    }
    memset(&request, 0, sizeof(request));
    switch (lbl_8_bss_250[0]) {
    case 0:
        lbl_8_bss_252 = 0;
        lbl_8_bss_254 = 0;
        lbl_8_bss_258 = 0;
        lbl_8_bss_250[0] = 1;
        lbl_8_bss_24C++;
        break;
    case 1:
        CARD_RESULT = fn_1_B800C(0);
        fn_1_B80F0(0);
        if (CARD_RESULT == -6 || CARD_RESULT == -13) {
            if (lbl_8_bss_24C >= 2) {
                lbl_8_bss_250[0] = 33;
            } else {
                lbl_8_bss_250[0] = 15;
            }
        } else if (CARD_RESULT == 0 || CARD_RESULT == -3) {
            lbl_8_bss_250[0] = 4;
        } else if (CARD_RESULT == -2) {
            lbl_8_bss_250[0] = 35;
        } else {
            lbl_8_bss_250[0] = 33;
        }
        break;
    case 4:
#if VERSION == VERSION_PAL
        lbl_8_bss_24C = 0;
#endif
        lbl_8_bss_250[0] = 5;
        break;
    case 2:
        if (fn_1_B7C00() == 0) {
            request.file = 0;
            request.size = 0x104;
            request.buffer = lbl_1_bss_7AC40;
            fn_1_AA6D8(2, 0, &request);
            lbl_8_bss_250[0] = 3;
        }
        break;
    case 3:
        if (fn_1_B7C00() == 0) {
            ret = CARD_RESULT = fn_1_B7C5C();
            if (ret == 0) {
                fn_1_5104();
                lbl_8_bss_250[0] = 5;
            } else if (ret == -4 || ret == -121 || ret == -122) {
                request.file = 0;
                fn_1_B7CE4(0, card_name);
                request.name = card_name;
                fn_1_509C();
                request.buffer = lbl_1_bss_7AC40;
                request.size = 0x14000;
                fn_1_AA6D8(0, 0, &request);
            } else {
                lbl_8_bss_250[0] = 5;
            }
        }
        break;
    case 5:
        if (fn_1_B7EC4(0) == 0) {
            lbl_8_bss_250[0] = 8;
        } else if (fn_1_B7EC4(0) != 0) {
            fn_1_B8338(0);
            fn_1_B8E84(1, &lbl_8_bss_252, &lbl_8_bss_254, &lbl_8_bss_258);
            if (lbl_8_bss_252 != 0) {
                lbl_8_bss_250[0] = 15;
            } else if (lbl_8_bss_254 >= 4 && lbl_8_bss_258 > 0) {
                lbl_8_bss_250[0] = 19;
            } else {
                lbl_8_bss_250[0] = 21;
            }
        }
        break;
    case 33:
        lbl_8_bss_260 = 1;
        lbl_8_bss_24C = 0;
        lbl_8_bss_250[0] = 34;
        break;
    case 34:
        if (fn_1_B7C00() != 0) {
            break;
        }
        if (fn_1_B7E98(0) == 0) {
            lbl_8_bss_250[0] = 11;
            break;
        }
        draw_window();
#if VERSION == VERSION_JPN
        draw_message(title_msg_damaged[lbl_801A66B4]);
#else
        if (CARD_RESULT == -13 || CARD_RESULT == -6) {
            draw_message(title_msg_corrupted[lbl_801A66B4]);
        } else {
            draw_message(title_msg_damaged[lbl_801A66B4]);
        }
#endif
        draw_line(title_msg_cannot_load[lbl_801A66B4], 240.0f);
        ASK_YES_NO(&lbl_8_bss_260);
        move_yes_no(&lbl_8_bss_260);
        if (PAD_PRESSED(8)) {
            if (lbl_8_bss_260 == 0) {
                fn_1_A2D84(0xA9011100);
                lbl_8_bss_250[0] = 10;
                fn_1_C3378();
                fn_1_F7A20();
            } else {
                fn_1_A2D84(0xA9011000);
                lbl_8_bss_250[0] = 11;
            }
        }
        break;
    case 35:
        lbl_8_bss_260 = 1;
        lbl_8_bss_250[0] = 36;
        break;
    case 36:
        if (fn_1_B7C00() != 0) {
            break;
        }
        draw_window();
        draw_message(title_msg_wrong_device[lbl_801A66B4]);
#if VERSION == VERSION_JPN
        draw_line(title_msg_cannot_load[lbl_801A66B4], 240.0f);
        ASK_YES_NO(&lbl_8_bss_260);
        move_yes_no(&lbl_8_bss_260);
        if (PAD_PRESSED(8)) {
            if (lbl_8_bss_260 == 0) {
                fn_1_A2D84(0xA9011100);
                lbl_8_bss_250[0] = 10;
                fn_1_C3378();
                fn_1_F7A20();
            } else {
                fn_1_A2D84(0xA9011000);
                lbl_8_bss_250[0] = 11;
            }
        }
#else
        draw_line(title_msg_continue_retry[lbl_801A66B4], 280.0f);
        if (PAD_PRESSED(8)) {
            fn_1_A2D84(0xA9011100);
            lbl_8_bss_250[0] = 10;
            fn_1_C3378();
            fn_1_F7A20();
        } else if (PAD_PRESSED(11)) {
            fn_1_A2D84(0xA9011000);
            lbl_8_bss_250[0] = 11;
        }
#endif
        break;
    case 8:
        if (fn_1_B7C00() != 0) {
            break;
        }
        lbl_8_bss_260 = 1;
        lbl_8_bss_250[0] = 9;
        break;
    case 9:
        if (fn_1_B7C00() != 0) {
            break;
        }
        draw_window();
        draw_message(title_msg_no_card[lbl_801A66B4]);
        draw_line(title_msg_cannot_load[lbl_801A66B4], 240.0f);
        ASK_YES_NO(&lbl_8_bss_260);
        move_yes_no(&lbl_8_bss_260);
        if (PAD_PRESSED(8)) {
            if (lbl_8_bss_260 == 0) {
                fn_1_A2D84(0xA9011100);
                lbl_8_bss_250[0] = 10;
                fn_1_C3378();
                fn_1_F7A20();
            } else {
                fn_1_A2D84(0xA9011000);
                lbl_8_bss_250[0] = 11;
            }
        }
        break;
    case 10:
        draw_window();
        draw_line(title_msg_load_failed[lbl_801A66B4], 210.0f);
        draw_line(title_msg_press_a[lbl_801A66B4], 320.0f);
        if (PAD_PRESSED(8)) {
            fn_1_A2D84(0xA9011100);
            lbl_8_bss_250[0] = 37;
        }
        break;
    case 6:
        if (fn_1_B7C00() != 0) {
            break;
        }
        lbl_8_bss_250[0] = 7;
        break;
    case 7:
        if (fn_1_B7C00() != 0) {
            break;
        }
        if (lbl_8_bss_252 != 0) {
            lbl_8_bss_250[0] = 15;
        } else {
            lbl_8_bss_250[0] = 17;
        }
        break;
    case 15:
        if (fn_1_B7C00() != 0) {
            break;
        }
        request.file = 1;
        request.size = 0x104;
        request.buffer = lbl_1_bss_718E0;
        fn_1_AA6D8(2, 0, &request);
        lbl_8_bss_250[0] = 16;
        break;
    case 16:
        if (fn_1_B7C00() != 0) {
            break;
        }
        ret = CARD_RESULT = fn_1_B7C5C();
        if (ret != 0) {
            lbl_8_bss_250[0] = 0;
        } else if (ret == 0) {
            fn_1_C34F0();
            lbl_8_bss_250[0] = 37;
        } else {
            lbl_8_bss_250[0] = 37;
        }
        break;
    case 17:
        if (fn_1_B7C00() != 0) {
            break;
        }
        lbl_8_bss_250[0] = 18;
        break;
    case 18:
        if (fn_1_B7C00() != 0) {
            break;
        }
        if (lbl_8_bss_254 >= 4 && lbl_8_bss_258 > 0) {
            lbl_8_bss_250[0] = 19;
        } else {
            lbl_8_bss_250[0] = 21;
        }
        break;
    case 19:
        if (fn_1_B7C00() != 0) {
            break;
        }
        lbl_8_bss_260 = 0;
        lbl_8_bss_250[0] = 20;
        break;
    case 20:
        if (fn_1_B7C00() != 0) {
            break;
        }
        if (fn_1_B7E98(0) == 0) {
            lbl_8_bss_250[0] = 11;
            break;
        }
        draw_window();
        sprintf(message, title_msg_free_blocks[lbl_801A66B4], lbl_8_bss_254);
        draw_message(message);
        draw_line(title_msg_no_file[lbl_801A66B4], 240.0f);
        ASK_YES_NO(&lbl_8_bss_260);
        move_yes_no(&lbl_8_bss_260);
        if (PAD_PRESSED(8)) {
            if (lbl_8_bss_260 == 0) {
                lbl_8_bss_264 = 60;
                lbl_8_bss_250[0] = 25;
                fn_1_A2D84(0xA9011100);
            } else {
                lbl_8_bss_250[0] = 30;
                fn_1_A2D84(0xA9011000);
            }
        }
        break;
    case 25:
        if (fn_1_B7C00() != 0) {
            break;
        }
        draw_window();
        draw_line(title_msg_enter_name[lbl_801A66B4], 240.0f);
        if (lbl_8_bss_264-- < 0) {
            lbl_8_bss_250[0] = 26;
        }
        break;
    case 28:
        if (fn_1_B7C00() != 0) {
            break;
        }
        draw_window();
        draw_line(title_msg_card_removed[lbl_801A66B4], 240.0f);
        if (lbl_8_bss_264-- < 0) {
            lbl_8_bss_250[0] = 0;
        }
        break;
    case 26:
        fn_8_F9E4(lbl_8_bss_234, lbl_8_bss_238, lbl_1_bss_8B3A0.player_port);
        lbl_8_bss_260 = 1;
        lbl_8_bss_250[0] = 27;
        break;
    case 27:
        if (fn_1_B7C00() != 0) {
            break;
        }
        if (fn_1_B7E98(0) == 0) {
            fn_8_FF9C();
            lbl_8_bss_264 = 120;
            lbl_8_bss_250[0] = 28;
        } else if (fn_8_FC5C() != 0) {
                move_yes_no(&lbl_8_bss_260);
            if (PAD_PRESSED(9)) {
                lbl_8_bss_260 = 1;
                fn_1_A2D84(0xA9011300);
            }
            if (PAD_PRESSED(8) || PAD_PRESSED(9)) {
                if (lbl_8_bss_260 == 0) {
                    fn_8_10084((char *)lbl_8_bss_268);
                    fn_8_FF9C();
                    lbl_8_bss_250[0] = 24;
                } else {
                    fn_8_100B4();
                }
            }
            fn_1_4FD64();
            fn_1_4D0A0();
            fn_1_4AEC0(1);
            fn_1_4AEB4(1.5f);
            fn_1_49410();
            fn_1_4955C(0.75f, 0.75f);
            fn_1_4954C(0.09f - 0.07f);
            fn_1_495C8(9);
            fn_1_496FC(320.0f, 220.0f);
            fn_1_4966C(-1.0f, 8.0f);
#if VERSION != VERSION_JPN
            if (lbl_801A66B4 != 5) {
                fn_1_495B0(0x80000000);
                fn_1_49590(0.5f);
                fn_1_4966C(-1.0f, 4.0f);
            }
#endif
            fn_1_4A0D8(title_msg_register_name[lbl_801A66B4]);
            fn_1_4AEC0(0);
            fn_1_4AEB4(0.0f);
            DRAW_YES_NO(&lbl_8_bss_260, 0.09f - 0.07f);
            {
                GXColor color = { 255, 255, 255, 255 };
                fn_1_4D2AC(&color, 0.1f - 0.07f, 40.0f);
            }
        }
        break;
    case 24:
        if (fn_1_B7C00() != 0) {
            break;
        }
#if VERSION != VERSION_JPN
        OSReport("@#$@#$@$  %s\n", lbl_8_bss_268);
#endif
        if (lbl_801A66B4 != 5) {
            strcpy(text, (char *)lbl_8_bss_268);
            src = (u8 *)text;
            dst = lbl_8_bss_268;
            while (*src != 0) {
                if (IS_ONE_BYTE(*src)) {
                    *dst = *src;
                    src++;
                    dst++;
                } else {
                    cp = fn_8_5840(src);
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
        OSReport("@#$@#$@$  %s\n", lbl_8_bss_268);
#endif
        if (lbl_8_bss_268[0] == 0) {
            sprintf((char *)lbl_8_bss_268, "\x83G\x83t\x83[\x83\x8D");
        }
        strcpy((char *)lbl_1_bss_718E0 + 0x5522, (char *)lbl_8_bss_268);
        fn_1_F7954();
        fn_1_B7CE4(1, card_name);
        card_name[8] = ' ';
        card_name[9] = '\0';
        strcat(card_name, (char *)lbl_8_bss_268);
        fn_1_B7E14(card_name);
        *lbl_1_bss_718C0 = fn_1_C3688();
        request.file = 1;
        request.name = card_name;
        request.buffer = lbl_1_bss_718E0;
        request.size = 0x14000;
        fn_1_AA6D8(0, 0, &request);
        lbl_8_bss_250[0] = 29;
        break;
    case 29:
        if (fn_1_B7C00() != 0) {
            break;
        }
        ret = fn_1_B7C5C();
        if (ret == 0) {
            fn_1_C34F0();
            lbl_8_bss_250[0] = 37;
        } else {
            lbl_8_bss_250[0] = 0;
        }
        break;
    case 30:
        if (fn_1_B7C00() != 0) {
            break;
        }
        lbl_8_bss_260 = 1;
        lbl_8_bss_250[0] = 31;
        break;
    case 31:
        if (fn_1_B7C00() != 0) {
            break;
        }
        draw_window();
        draw_message(title_msg_not_saved[lbl_801A66B4]);
        draw_line(title_msg_cannot_save[lbl_801A66B4], 240.0f);
        ASK_YES_NO(&lbl_8_bss_260);
        move_yes_no(&lbl_8_bss_260);
        if (PAD_PRESSED(8)) {
            if (lbl_8_bss_260 == 0) {
                lbl_8_bss_250[0] = 32;
                fn_1_C3378();
                fn_1_F7A20();
                fn_1_A2D84(0xA9011100);
            } else {
                lbl_8_bss_250[0] = 11;
                fn_1_A2D84(0xA9011000);
            }
        }
        break;
    case 32:
        if (fn_1_B7C00() != 0) {
            break;
        }
        draw_window();
        draw_line(title_msg_load_failed[lbl_801A66B4], 210.0f);
        draw_line(title_msg_press_a[lbl_801A66B4], 320.0f);
        if (PAD_PRESSED(8)) {
            lbl_8_bss_250[0] = 37;
            fn_1_A2D84(0xA9011100);
        }
        break;
    case 21:
        if (fn_1_B7C00() != 0) {
            break;
        }
        lbl_8_bss_260 = 1;
        lbl_8_bss_250[0] = 22;
        break;
    case 22:
        if (fn_1_B7C00() != 0) {
            break;
        }
#if VERSION == VERSION_JPN
        draw_window();
        draw_message(title_msg_no_space[lbl_801A66B4]);
        draw_line(title_msg_cannot_save[lbl_801A66B4], 240.0f);
        ask_yes_no(&lbl_8_bss_260);
#else
        draw_large_window();
        draw_message(title_msg_no_space[lbl_801A66B4]);
        draw_line(title_msg_cannot_save[lbl_801A66B4], 345.0f);
        fn_8_2124(400, &lbl_8_bss_260, 0.07f);
#endif
        move_yes_no(&lbl_8_bss_260);
        if (PAD_PRESSED(8)) {
            if (lbl_8_bss_260 == 0) {
                lbl_8_bss_250[0] = 23;
                fn_1_C3378();
                fn_1_F7A20();
                fn_1_A2D84(0xA9011100);
            } else {
                lbl_8_bss_250[0] = 11;
                fn_1_A2D84(0xA9011000);
            }
        }
        break;
    case 23:
        if (fn_1_B7C00() != 0) {
            break;
        }
        draw_window();
        draw_line(title_msg_save_failed[lbl_801A66B4], 210.0f);
        draw_line(title_msg_press_a[lbl_801A66B4], 320.0f);
        if (PAD_PRESSED(8)) {
            lbl_8_bss_250[0] = 37;
            fn_1_A2D84(0xA9011100);
        }
        break;
    case 11:
        if (fn_1_B7C00() != 0) {
            break;
        }
        lbl_8_bss_250[0] = 12;
        break;
    case 12:
        if (fn_1_B7C00() != 0) {
            break;
        }
        draw_window();
        draw_message(title_msg_insert_card[lbl_801A66B4]);
        draw_line(title_msg_press_when_ready[lbl_801A66B4], 260.0f);
        if (PAD_PRESSED(8)) {
            lbl_8_bss_250[0] = 0;
            fn_1_A2D84(0xA9011100);
        } else if (PAD_PRESSED(9)) {
            lbl_8_bss_264 = 60;
            lbl_8_bss_250[0] = 13;
            fn_1_A2D84(0xA9011000);
        }
        break;
    case 13:
        draw_window();
        draw_line(title_msg_cancelled[lbl_801A66B4], 240.0f);
        if (lbl_8_bss_264-- < 0) {
            lbl_8_bss_250[0] = 14;
            fn_1_C3378();
            fn_1_F7A20();
        }
        break;
    case 14:
        if (fn_1_B7C00() != 0) {
            break;
        }
        draw_window();
        draw_line(title_msg_load_failed[lbl_801A66B4], 210.0f);
        draw_line(title_msg_press_a[lbl_801A66B4], 320.0f);
        if (PAD_PRESSED(8)) {
            lbl_8_bss_250[0] = 37;
            fn_1_A2D84(0xA9011100);
        }
        break;
    case 37:
        if (fn_1_B88C4() != 0) {
            lbl_8_bss_250[0] = 38;
        } else {
            lbl_8_bss_250[0] = 39;
        }
        break;
    case 38:
        if (fn_1_B8EDC(0) != 0) {
            lbl_8_bss_250[0] = 39;
        }
        break;
    case 39:
        lbl_8_bss_250[0] = 40;
        break;
    case 40:
        lbl_8_bss_250[0] = 41;
        break;
    case 41:
        start_demo();
        break;
    }
    fn_1_54278(0, 0);
    fn_1_5428C(1.0f);
}

void fn_8_4E8C(void) {
}

void fn_8_4E90(void) {
    if (lbl_8_bss_23D == 0) {
        lbl_8_bss_242 = 0;
        fn_8_68D8();
        if (lbl_8_bss_8 != 0) {
            fn_1_46B4(lbl_801A6410, lbl_8_bss_8, "title.c", VERSION_SELECT(3359, 3479, 3187));
            lbl_8_bss_8 = 0;
        }
        lbl_8_bss_8 = fn_1_45D0(lbl_801A6410, fn_1_7BA08(32, 32, 64), "title.c", VERSION_SELECT(3362, 3482, 3190));
        fn_1_7BA48(lbl_8_bss_8);
        fn_1_435C(lbl_8_bss_238);
        lbl_8_bss_288 = fn_1_3F8C("LightMain", fn_1_7BAF8, lbl_8_bss_8, 2);
    }
}

void fn_8_4F64(void) {
    if (lbl_8_bss_23D != 0) {
        fn_1_3F038();
        return;
    }
    if (lbl_8_bss_242 != 0) {
        if (fn_1_3F038() != 0) {
            if (lbl_8_bss_0 != 0) {
                lbl_8_bss_1 = 1;
                lbl_8_bss_0 = 0;
                return;
            }
            lbl_1_bss_96A = 0xA3;
        }
        return;
    }
    draw_copyright();
    draw_press_start();
    fn_8_68F4();
}

void fn_8_516C(void) {
    fn_1_435C(lbl_8_bss_238);
    if (lbl_8_bss_288 != 0) {
        fn_1_426C(lbl_8_bss_288);
        lbl_8_bss_288 = 0;
    }
    if (lbl_8_bss_8 != 0) {
        fn_1_46B4(lbl_801A6410, lbl_8_bss_8, "title.c", VERSION_SELECT(3405, 3525, 3233));
        lbl_8_bss_8 = 0;
    }
    lbl_1_bss_7C850[0]++;
    if (lbl_8_bss_23D == 0) {
        fn_8_69D8();
    }
}

void fn_8_520C(void) {
}

void fn_8_5210(void) {
}

void fn_8_5214(void) {
}

void fn_8_5218(void) {
    if (lbl_8_bss_23D == 0) {
        lbl_8_bss_242 = 0;
        fn_8_6A50();
        if (lbl_8_bss_8 != 0) {
            fn_1_46B4(lbl_801A6410, lbl_8_bss_8, "title.c", VERSION_SELECT(3506, 3626, 3334));
            lbl_8_bss_8 = 0;
        }
        lbl_8_bss_8 = fn_1_45D0(lbl_801A6410, fn_1_7BA08(32, 32, 64), "title.c", VERSION_SELECT(3509, 3629, 3337));
        fn_1_7BA48(lbl_8_bss_8);
        fn_1_435C(lbl_8_bss_238);
        lbl_8_bss_288 = fn_1_3F8C("LightMain", fn_1_7BAF8, lbl_8_bss_8, 2);
        lbl_8_bss_28C = fn_1_3F8C("OperationCardDisp", fn_8_C038, 0, 0x1C);
    }
}

void fn_8_530C(void) {
    if (lbl_8_bss_23D != 0) {
        fn_1_3F038();
        return;
    }
    if (lbl_8_bss_242 != 0) {
        if (fn_1_3F038() != 0) {
            if (lbl_8_bss_0 != 0) {
                lbl_8_bss_1 = 1;
                lbl_8_bss_0 = 0;
                return;
            }
            lbl_1_bss_96A = 0xA3;
        }
        return;
    }
    draw_copyright();
    draw_press_start();
    fn_8_6A70();
}

void fn_8_5514(void) {
    fn_1_435C(lbl_8_bss_238);
    if (lbl_8_bss_28C != 0) {
        fn_1_426C(lbl_8_bss_28C);
        lbl_8_bss_28C = 0;
    }
    if (lbl_8_bss_288 != 0) {
        fn_1_426C(lbl_8_bss_288);
        lbl_8_bss_288 = 0;
    }
    if (lbl_8_bss_8 != 0) {
        fn_1_46B4(lbl_801A6410, lbl_8_bss_8, "title.c", VERSION_SELECT(3560, 3680, 3388));
        lbl_8_bss_8 = 0;
    }
    lbl_1_bss_7C850[0]++;
    if (lbl_8_bss_23D == 0) {
        fn_8_6C50();
    }
}

void fn_8_55CC(void) {
    if (lbl_8_bss_23D == 0) {
        lbl_8_bss_242 = 0;
        fn_8_D024();
    }
}

void fn_8_5608(void) {
    if (lbl_8_bss_23D != 0) {
        fn_1_3F038();
        return;
    }
    if (lbl_8_bss_242 != 0) {
        if (fn_1_3F038() != 0) {
            if (lbl_8_bss_0 != 0) {
                lbl_8_bss_1 = 1;
                lbl_8_bss_0 = 0;
                return;
            }
            lbl_1_bss_96A = 0x9E;
        }
        return;
    }
    draw_copyright();
    draw_press_start();
    fn_8_D034();
}

void fn_8_5810(void) {
    if (lbl_8_bss_23D == 0) {
        fn_8_D5F4();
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
u8 *fn_8_5840(u8 *key) {
    s32 i;
#if VERSION == VERSION_PAL
    s32 upper_size;
    s32 lower_size;

    switch (lbl_801A66B4) {
    case 0:
    default:
        title_wide_upper = title_wide_upper_english;
        title_wide_lower = title_wide_lower_english;
        title_upper = title_upper_english;
        title_lower = title_lower_english;
        upper_size = sizeof(title_wide_upper_english);
        lower_size = sizeof(title_wide_lower_english);
        break;
    case 1:
        title_wide_upper = title_wide_upper_german;
        title_wide_lower = title_wide_lower_german;
        title_upper = title_upper_german;
        title_lower = title_lower_german;
        upper_size = sizeof(title_wide_upper_german);
        lower_size = sizeof(title_wide_lower_german);
        break;
    case 2:
        title_wide_upper = title_wide_upper_french;
        title_wide_lower = title_wide_lower_french;
        title_upper = title_upper_french;
        title_lower = title_lower_french;
        upper_size = sizeof(title_wide_upper_french);
        lower_size = sizeof(title_wide_lower_french);
        break;
    case 3:
        title_wide_upper = title_wide_upper_spanish;
        title_wide_lower = title_wide_lower_spanish;
        title_upper = title_upper_spanish;
        title_lower = title_lower_spanish;
        upper_size = sizeof(title_wide_upper_spanish);
        lower_size = sizeof(title_wide_lower_spanish);
        break;
    case 4:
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

void fn_8_5B44(void) {
    lbl_1_bss_58.language = lbl_801A66B4;
    lbl_1_bss_58.unk_1 = 1;
    lbl_1_bss_58.unk_2 = 0;
    lbl_1_bss_58.unk_3 = 0;
    lbl_1_bss_58.width = 640;
    lbl_1_bss_58.height = 336;
    lbl_1_bss_58.unk_8 = 0;
    lbl_1_bss_58.unk_A = 0;
    lbl_1_bss_58.scale_x = 1.0f;
    lbl_1_bss_58.scale_y = 1.0f;
    lbl_1_bss_58.unk_14 = 7;
    lbl_1_bss_58.unk_16 = 0;
    lbl_1_bss_58.unk_17 = -1;
    lbl_1_bss_58.unk_18 = -1;
    lbl_1_bss_58.unk_1C = 0;

    if (lbl_1_bss_58.opening == 2) {
        strcpy(lbl_1_bss_198[0], "movie/story00");
    } else {
        strcpy(lbl_1_bss_198[0], "movie/story01A");
    }
    strcpy(lbl_1_bss_198[1], "end");

    lbl_1_bss_58.unk_14 = 4;
    lbl_1_bss_58.unk_16 = 1;
    lbl_1_bss_58.unk_17 = 0;
    lbl_1_bss_968 = 8;
}

void fn_8_5C4C(void) {
}

void fn_8_5C50(void) {
}
