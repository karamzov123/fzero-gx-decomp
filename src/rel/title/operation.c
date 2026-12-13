/* operation.c: the title REL's operation guide (attract-mode "how to play" demo, the replay
 * loader and the license-card information pages). */
#include "types.h"
#include "version.h"
#include "ppc_intrinsics.h"
#include "dolphin/gx.h"

typedef struct {
    u8 r, g, b, a;
} OpColor;

/* One key of an animation curve (fn_1_9E14C evaluates a curve at a time). */
typedef struct {
    s32 type;
    f32 time;
    f32 value;
    f32 tanIn;
    f32 tanOut;
} OpCurveKey;

typedef struct {
    u32 count;
    OpCurveKey *keys;
} OpCurve;

/* A 2D sprite of the card pages: angle, scale and position. */
typedef struct {
    s16 angle;
    f32 scale;
    f32 unk_8;
    f32 x;
    f32 y;
    f32 z;
    u8 pad_18[0x24];
} OpSprite;

/* A scene of the operation guide: name and its init/main/exit handlers. */
typedef struct {
    char *name;
    void (*init)(void);
    void (*main)(void);
    void (*exit)(void);
} OpMode;

/* Help page cue of the guide's replay: the page starts at `frame` and runs `duration` frames. */
typedef struct {
    s32 frame;
    s32 duration;
    s32 pause;
    s32 timer;
} OpCue;

/* A recorded replay of the guide (operation/op_rep_<name>.bin) and the frame it starts at. */
typedef struct {
    char *name;
    s32 frame;
} OpReplay;

typedef struct {
    f32 v[13];
} OpView;

typedef struct {
    f32 m[3][4];
} OpMtx;

typedef struct {
    f32 x, y, z;
} OpVec;

typedef struct {
    u8 pad[0x484];
    u32 a;
    void *b, *c, *d, *e, *f, *g;
} OpMachine;

typedef struct {
    void *model;
    u32 unk_4;
} OpModelEntry;

typedef struct {
    OpModelEntry e[13];
} OpModels;

typedef struct {
    u32 a, b;
    OpModels *models;
} OpResource;

typedef struct {
    u8 pad[0x10];
    OpResource *jp;
    OpResource *en;
} OpResources;

typedef struct {
    f32 a, b, c, d, e;
} OpMotion;

typedef struct {
    s32 unk_0;
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
    u8 pad_18[0x14];
    f32 unk_2C;
    s32 unk_30;
    u32 unk_34;
    OpColor unk_38;
    u8 pad_3C[0x1C];
} OpFontPacket;

typedef struct {
    u8 pad_0[0xA];
    s8 err;
    u8 pad_B;
} OpPadStatus;

typedef struct {
    u8 pad_0[0x8];
    u16 buttons;
    u8 pad_A[0xA];
} OpPad;

extern s32 lbl_801A66B4;  /* language */
extern s32 lbl_801A66A0;
extern u32 lbl_801A6410;  /* heap */
extern u32 lbl_801A63C0;  /* random seed */
extern u32 lbl_801A66C8;
extern u32 lbl_1_data_3D544;
extern void **lbl_1_bss_6EAD0;
extern OpView lbl_1_data_1E5C0;
extern OpMotion lbl_1_bss_C70;
extern u8 lbl_1_bss_CC0;
extern OpResources lbl_1_bss_38460;
extern OpFontPacket lbl_1_rodata_26F8;
extern s16 lbl_1_bss_96A;
extern u32 lbl_1_bss_970;
extern void (*lbl_1_bss_26C60)(void);
extern u8 lbl_1_bss_8B3A0[];
extern u8 lbl_1_bss_7EFD8[];

extern void fn_1_14D728(void *, u32);
extern void fn_1_14DBCC(void *);
extern void fn_1_14DE80(void *, void **, void **, s32, f32);
extern void fn_1_14E054(void *, void *, s32, f32);
extern void fn_1_14E198(void *, void *, s32, f32);
extern void fn_1_2C688(void *);
extern void fn_1_3308(void);
extern u8 *fn_1_36AD0(void);
extern void fn_1_3EB78(s32, void *, void *, u32);
extern void fn_1_3EC88(s32, void *);
extern void fn_1_3ED8C(u32, u32, u32, u32, u32, u32, u32);
extern void fn_1_3EF08(u8);
extern void fn_1_3EF14(void *);
extern void fn_1_3EF8C(u8);
extern void fn_1_3EFF0(void *, u8);
extern void fn_1_3F02C(void *);
extern int fn_1_3F038(void);
extern void fn_1_3F894(void);
extern u32 fn_1_3F8C0(void);
extern void fn_1_3FBF4(u32);
extern u32 fn_1_411A4(u32);
extern u32 fn_1_412A0(u32);
extern s32 fn_1_45730(const char *, void *);
extern void fn_1_45850(void *);
extern void fn_1_458A0(void *, u32, u32, u32);
extern u32 fn_1_45B2C(void *);
extern u32 fn_1_4630(u32, u32, const char *, s32);
extern void fn_1_469BC(void);
extern void fn_1_46B4(u32, u32, const char *, s32);
extern u32 fn_1_46EE8(void);
extern void fn_1_47F74(int);
extern void fn_1_48140(int);
extern void fn_1_49410(void);
extern void fn_1_494DC(s16);
extern void fn_1_49514(void *);
extern void fn_1_4954C(f32);
extern void fn_1_4955C(f32, f32);
extern void fn_1_49590(f32);
extern void fn_1_495A0(f32);
extern void fn_1_495B0(u32);
extern void fn_1_495C8(u8);
extern void fn_1_4965C(u8);
extern void fn_1_496FC(f32, f32);
extern void fn_1_49738(void *);
extern void fn_1_49748(f32);
extern void fn_1_4AE0C(const char *, ...);
extern void fn_1_4BB0(void);
extern void fn_1_4CF3C(const char *, f32, ...);
extern void fn_1_4D0A0(void);
extern void fn_1_4D0D4(void *, f32);
extern int fn_1_4F734(OpFontPacket *);
extern void fn_1_5233C(void);
extern u32 fn_1_5370(s8, u32);
extern void fn_1_53B14(void *, f32, f32, f32, f32, f32);
extern void fn_1_556B8(void *);
extern void fn_1_55FF0(f32);
extern void fn_1_56000(s32, s32, s32);
extern void fn_1_5621C(f32, f32, f32, f32);
extern void fn_1_56298(f32, f32, f32, f32);
extern OpMachine *fn_1_86254(u32);
extern void fn_1_985EC(void *);
extern f32 fn_1_9E14C(f32, u32, OpCurveKey *);
extern u32 fn_1_A1588(void *, u32);
extern void fn_1_A2D84(u32);
extern f32 fn_1_A6FE8(void);
extern void fn_1_A7024(f32, f32, f32, f32);
extern void fn_1_A71CC(void);
extern void fn_1_A722C(void);
extern void fn_1_A8F78(void);
extern u32 fn_1_D0790(void);
extern void fn_1_D0D68(void *);
extern void fn_1_F2E50(u32);
extern void fn_1_F2EB8(void);
extern void fn_1_F38C0(void);
extern u32 fn_1_F453C(void *, u32 *, s32);
extern void fn_1_F4794(u16);
extern void fn_1_F47A0(u32);
extern void fn_1_F7870(void *);
extern void camera_init(void);
extern void DCFlushRange(void *, u32);
extern void GXGetProjectionv(f32 *);
extern void C_MTXOrtho(f32 (*)[4], f32, f32, f32, f32, f32, f32);
extern int sprintf(char *, const char *, ...);
extern void fn_80006E10(u32);
extern void fn_80008BA8(void *, const void *, u32);
extern void fn_80008BEC(void *, int, u32);
extern u32 OSSetCurrentHeap(u32);
extern void GXBegin(u32, u32, u32);
extern u32 GXSetTevColor(u32, void *);
extern void fn_8006CE1C(f32);
extern void fn_8006E978(f32 *, OpVec *, OpVec *);
#if VERSION == VERSION_JPN
extern void GXSetProjectionv(f32 *);
#else
extern void fn_80072270(f32 *);
#endif
extern void fn_8007245C(u32);
extern void fn_80072558(void);
extern void fn_80072864(u32);
extern void fn_800728A8(s32, s32, s32, s32);
extern void fn_80072AB0(s32, s32, s32);
extern void fn_80072C24(s32, s32, s32, s32, s32);
extern void fn_80072CC4(u32, u32, u32, u32, u32);
extern void fn_80072D64(u32, u32, u32, u32, u32, u32);
extern void fn_80072E20(s32, s32, s32, s32, u8, s32);
extern void fn_800734A8(u32, s32, s32, s32);
extern void fn_80073678(u32);
extern void fn_800737E4(f32 (*)[4], s32);
extern void fn_80073C6C(s32);
extern void fn_80074660(u32);
extern void fn_80074788(u32);
extern void fn_800747D0(u32, u32, u32, u32, u32, u32, u32);
extern void fn_80074918(u8, s32, u8);
extern f32 lbl_8006D0B4(f32);
extern f32 lbl_8006D188(s32);
extern f32 lbl_8006D21C(s32);
extern void lbl_8006D668(OpVec *);
extern void lbl_8006D758(void);
extern void lbl_8006DAEC(void);
extern void lbl_8006DB74(void *);
extern void lbl_8006DBAC(void *);
extern void lbl_8006DBE4(void);
extern void lbl_8006DC20(void);
extern void lbl_8006E0B4(f32, f32, f32);
extern void lbl_8006E14C(f32);
extern void mathutil_mtxA_from_quat(f32 *);
extern void mathutil_mtxA_rotate_x(s32);
extern void mathutil_mtxA_rotate_y(s32);
extern void mathutil_mtxA_rotate_z(s32);

void fn_8_5C54(s32 arg0);
void fn_8_5FD4(void);
void fn_8_6594(u32 arg0);
void fn_8_663C(void *arg0);
void fn_8_67B0(void);
void fn_8_67F8(void);
void fn_8_6C90(void);
void fn_8_6F1C(void);
void fn_8_71A8(void);
void fn_8_7484(void);
void fn_8_7734(void);
void fn_8_79C0(void);
void fn_8_7C4C(void);
void fn_8_7EFC(void);
void fn_8_81AC(void);
void fn_8_8440(void);
void fn_8_86FC(void);
void fn_8_89B8(void);
void fn_8_8C44(void);
void fn_8_8C48(void);
void fn_8_8C80(void);
void fn_8_8E00(void);
void fn_8_988C(void);
void fn_8_9B04(void);
void fn_8_9B40(void);
void fn_8_9B44(void);
void fn_8_9FB4(void);
void fn_8_A3A4(void);
void fn_8_A954(void);
void fn_8_ABBC(void);
void fn_8_ADF4(void);
void fn_8_B138(void);
void fn_8_B380(void);
void fn_8_B840(void);
void fn_8_BAEC(void);
void fn_8_BC04(void);
void fn_8_BD08(void);
void fn_8_C7B0(OpColor *color, f32 top, f32 bottom, f32 left, f32 right);
void fn_8_C9A8(s32 x, s32 y, f32 alpha);
void fn_8_CC2C(void *state, void *value);
void fn_8_CC4C(s32 x, s32 y);

static s32 lbl_8_bss_2A8 = 0;   /* the guide's music has been started */
static u32 lbl_8_bss_2AC = 0;   /* bit position in the replay stream */
static u8 *lbl_8_bss_2B0 = 0;   /* replay stream buffer */
static s32 lbl_8_bss_2B4 = 0;
static void *lbl_8_bss_2B8 = 0; /* card models */
static void *lbl_8_bss_2BC = 0;
static s32 lbl_8_bss_2C0 = 0;   /* scene countdown */
static s32 lbl_8_bss_2C4 = 0;
static s32 lbl_8_bss_2C8 = 0;   /* card page frame */
static OpSprite lbl_8_bss_2CC;
static OpSprite lbl_8_bss_308;
static OpSprite lbl_8_bss_344;
static OpSprite lbl_8_bss_380;
static s32 lbl_8_bss_3BC;
static s32 lbl_8_bss_3C0;
static s32 lbl_8_bss_3C4;
static s32 lbl_8_bss_3C8;
static s32 lbl_8_bss_3CC;   /* help page frame */
static s32 lbl_8_bss_3D0;   /* help page duration */
static s32 lbl_8_bss_3D4;   /* guide frame */
static s32 lbl_8_bss_3D8;   /* the replay is paused under the page */
static s32 lbl_8_bss_3DC;   /* current help page */
static s32 lbl_8_bss_3E0;
static u8 *lbl_8_bss_3E4[9];  /* replay data per demo */
static u8 *lbl_8_bss_408[9];  /* machine per demo */
static u8 *lbl_8_bss_42C[9];
static u8 *lbl_8_bss_450[9];
static u8 *lbl_8_bss_474[9][4];
static u32 lbl_8_bss_504[9];  /* replay data size */
static s32 lbl_8_bss_528;
static u8 lbl_8_bss_52C[0x14];  /* not referenced by any retail function */

/* Link states and race events (debug names; nothing in the REL reads them). */
char lbl_8_data_7E50[4] = "NON";
static char *lbl_8_data_8050[45] = {
    lbl_8_data_7E50,
    "MASTER RECV",
    "MASTER SEND",
    "SLAVE SEND",
    "SLAVE RECV",
    "INIT",
    "TEST",
    "TESTEND",
    "SETUP",
    "SETUP_DONE",
    "SETUP_COUNTER",
    "SETUP_CNT_DONE",
    "UNLINK",
    "COIN",
    "ENTRY_WAIT",
    "CHALLENGER",
    "CHALLENGER_OK",
    "ENTRY",
    "ENTRY_OK",
    "SINGLECHECK",
    "SINGLECHECK_OK",
    "COURSE",
    "COURSE_OK",
    "COURSE_DATA",
    "COURSE_DATA_OK",
    "MACHINE",
    "MACHINE_OK",
    "CONFIG",
    "CONFIG_OK",
    "COUNTERADJUST",
    "LINKWAIT",
    "LINKWAITOK",
    "LINKSEL",
    "LINKDELIVERYSTART",
    "LINKDELIVERY",
    "LINKDELIVERYOK",
    "LINKSELOK",
    "COURSEVIEW",
    "COURSEVIEW_OK",
    "LINKREQ",
    "LINKSTANDBY",
    "LINKOK",
    "LINK",
    "PAUSE",
    "ERROR",
};
static char *lbl_8_data_814C[8] = {"OVERTAKE", "JUMP", "ENEMYHIT", "WALLHIT", "SIDEBYSIDE", "START", "GOAL", "LAP"};
static OpMode lbl_8_data_817C[2] = {
    {"menu", fn_8_988C, fn_8_9B04, fn_8_9B40},
    {"watch", fn_8_8C48, fn_8_8E00, fn_8_8C80},
};

/* Help page text: English, German, French, Spanish, Italian, Japanese. */
static char *lbl_8_data_81BC[6] = {"ACCELERATOR\n", "", "", "", "", "\203A\203N\203Z\203\213\n"};
static char *lbl_8_data_81F0[6] = {"speed up.\n", "", "", "", "", "\211\301\221\254\202\265\202\334\202\267\201B\n"};
static char *lbl_8_data_8224[6] = {"AIR BRAKE\n", "", "", "", "", "\203G\203A\203u\203\214\201[\203L\n"};
static char *lbl_8_data_8258[6] = {"slow down.\n", "", "", "", "", "\214\270\221\254\202\265\202\334\202\267\201B\n"};
static char *lbl_8_data_828C[6] = {"STEERING\n", "", "", "", "", "\203X\203e\203A\203\212\203\223\203O\n"};
static char *lbl_8_data_82E4[6] = {"Control your machine with\n", "", "", "", "", "\203X\203e\203A\203\212\203\223\203O\202\306\203A\203N\203Z\203\213\202\305\203}\203V\203\223\202\360\n"};
static char *lbl_8_data_8344[6] = {"the steering wheel and the accelerator.\n", "", "", "", "", "\203R\203\223\203g\203\215\201[\203\213\202\265\202\304\202\255\202\276\202\263\202\242\201B\n"};
static char *lbl_8_data_837C[6] = {"DASH PLATE\n", "", "", "", "", "\203_\203b\203V\203\205\203v\203\214\201[\203g\n"};
static char *lbl_8_data_83E4[6] = {"Speed will temporarily increase\n", "", "", "", "", "\222\312\211\337\202\267\202\351\202\306\203X\203s\201[\203h\202\252\210\352\216\236\223I\202\311\203A\203b\203v\202\265\202\334\202\267\n"};
static char *lbl_8_data_8420[6] = {"when passing over a dash plate.\n", "", "", "", "", ""};
static char *lbl_8_data_8458[6] = {"NORMAL TURN\n", "", "", "", "", "\203m\201[\203}\203\213\203^\201[\203\223\n"};
static char *lbl_8_data_84B8[6] = {"Cornering with the steering.\n", "", "", "", "", "\203X\203e\203A\203\212\203\223\203O\202\276\202\257\202\314\203R\201[\203i\203\212\203\223\203O\202\305\202\267\201B\n"};
static char *lbl_8_data_84EC[6] = {"SLIDE TURN\n", "", "", "", "", "\203X\203\211\203C\203h\203^\201[\203\223\n"};
static char *lbl_8_data_8554[6] = {"Pull the paddle while cornering.\n", "", "", "", "", "\203R\201[\203i\203\212\203\223\203O\222\206\202\311\203p\203h\203\213\203\214\203o\201[\202\360\210\370\202\253\202\334\202\267\201B\n"};
static char *lbl_8_data_8588[6] = {"DRIFT TURN\n", "", "", "", "", "\203h\203\212\203t\203g\203^\201[\203\223\n"};
static char *lbl_8_data_8600[6] = {"Brake before you enter the curve with the accelerator\n", "", "", "", "", "\203R\201[\203i\201[\202\314\216\350\221O\202\305\203A\203N\203Z\203\213\202\360\223\245\202\361\202\276\202\334\202\334\n"};
static char *lbl_8_data_8674[6] = {"stepped on, then turn the steering wheel.\n", "", "", "", "", "\203u\203\214\201[\203L\202\360\214y\202\255\223\245\202\335\202\310\202\252\202\347\203X\203e\203A\203\212\203\223\203O\202\360\220\330\202\350\202\334\202\267\n"};
static char *lbl_8_data_86A4[6] = {"BOOSTER\n", "", "", "", "", "\203u\201[\203X\203g\n"};
static char *lbl_8_data_8704[6] = {"The speed of the machine will instantly\n", "", "", "", "", "2\216\374\226\332\202\251\202\347\216g\227p\211\302\224\\\202\305\202\267\201B\n"};
static char *lbl_8_data_8770[6] = {"increase by pressing the boost button once.\n", "", "", "", "", "\217u\212\324\223I\202\311\203X\203s\201[\203h\202\252\203A\203b\203v\202\265\202\334\202\267\201B\n"};
static char *lbl_8_data_87DC[6] = {"Use the booster as many times as you want;\n", "", "", "", "", "\203u\201[\203X\203^\201[\202\311\211\361\220\224\220\247\214\300\202\315\202\240\202\350\202\334\202\271\202\361\202\252\201A\n"};
static char *lbl_8_data_8840[6] = {"however, usage depletes the energy.\n", "", "", "", "", "\216g\227p\202\267\202\351\202\306\203G\203l\203\213\203M\201[\202\360\217\301\224\357\202\265\202\334\202\267\201B\n"};
static char *lbl_8_data_887C[6] = {"ENERGY METER\n", "", "", "", "", "\203G\203i\203W\201[\203\201\201[\203^\201[\n"};
static char *lbl_8_data_88D0[6] = {"No energy, no boost.\n", "", "", "", "", "\203G\203l\203\213\203M\201[\202\252" "0\202\311\202\310\202\351\202\306\203u\201[\203X\203^\201[\202\315\n"};
static char *lbl_8_data_88FC[6] = {"", "", "", "", "", "\216g\227p\202\305\202\253\202\334\202\271\202\361\201B\n"};
static char *lbl_8_data_8924[6] = {"PIT\n", "", "", "", "", "\203s\203b\203g\n"};
static char *lbl_8_data_8974[6] = {"Energy can be replenished\n", "", "", "", "", "\203s\203b\203g\203G\203\212\203A\202\360\221\226\215s\202\267\202\351\202\306\n"};
static char *lbl_8_data_89CC[6] = {"by traveling through the pit area.\n", "", "", "", "", "\203G\203l\203\213\203M\201[\202\252\211\361\225\234\202\265\202\334\202\267\201B\n"};
static char *lbl_8_data_89F8[6] = {"JUMP\n", "", "", "", "", "\203W\203\203\203\223\203v\n"};
static char *lbl_8_data_8A58[6] = {"Pull or press the steering wheel to\n", "", "", "", "", "\203X\203e\203A\203\212\203\223\203O\202\314\217\343\211\272\202\305\224\362\213\227\227\243\202\342\n"};
static char *lbl_8_data_8ABC[6] = {"adjust your leap and landing point.\n", "", "", "", "", "\222\205\222n\222n\223_\202\360\203R\203\223\203g\203\215\201[\203\213\202\305\202\253\202\334\202\267\201B"};

/* Replay stream records: the entry list of a recorded race. */
typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 unk_3;
    u8 unk_4;
} OpEntry;

typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 unk_3;
    u8 unk_4;
    u8 unk_5;
    u8 unk_6[5];
    u8 unk_B;
} OpEntryInfo;

typedef struct {
    u8 unk_0[4];
    u8 unk_4[0x81BC];
} OpEntryMachine;

extern OpEntry lbl_1_bss_26B80[];

#define OP_READ(n) fn_1_F453C(lbl_8_bss_2B0, &lbl_8_bss_2AC, (n))

void fn_8_5C54(s32 arg0) {
    u8 locC[4];
    OpEntryInfo info[4];
    u8 loc8[4];
    u32 a;
    u32 count;
    s32 k;
    u32 i;
    u32 j;
    u8 v;
    u8 *src;
    s32 tmp;
    s32 n;

    lbl_8_bss_2AC = 0;
    tmp = OP_READ(8);
    tmp;
    tmp = OP_READ(6);
    a = tmp;
    fn_1_F47A0(OP_READ(32));
    tmp = OP_READ(32);
    lbl_801A63C0 = tmp;
    tmp = OP_READ(5);
    count = tmp;
    tmp = OP_READ(3);
    *(u16 *)(lbl_1_bss_8B3A0 + 8) = tmp;
    tmp = OP_READ(2);
    tmp;
    n = 0;
    for (i = 0; i < count; i++) {
        tmp = OP_READ(1);
        lbl_1_bss_26B80[i].unk_0 = tmp;
        tmp = OP_READ(6);
        lbl_1_bss_26B80[i].unk_1 = tmp;
        if (lbl_1_bss_26B80[i].unk_0 != 0) {
            tmp = OP_READ(2);
            lbl_1_bss_26B80[i].unk_2 = tmp;
            tmp = OP_READ(7);
            lbl_1_bss_26B80[i].unk_3 = tmp;
            k = n & 0xFF;
            locC[k] = lbl_1_bss_26B80[i].unk_1;
            loc8[k] = lbl_1_bss_26B80[i].unk_2;
            tmp = OP_READ(1);
            if ((u8)tmp) {
                for (j = 0; j < 0x81C0; j++) {
                    tmp = OP_READ(8);
                    v = tmp;
                    ((u8 *)&((OpEntryMachine *)fn_1_36AD0())[i])[j] = v;
                }
                src = ((OpEntryMachine *)fn_1_36AD0())[i].unk_4;
                fn_80008BA8(&info[k], src, 12);
            } else {
                info[k].unk_1 = lbl_1_bss_26B80[i].unk_1;
                info[k].unk_2 = 1 << lbl_1_bss_26B80[i].unk_2;
                info[k].unk_B = lbl_1_bss_26B80[i].unk_3;
                info[k].unk_4 = 0;
                info[k].unk_3 = 0;
                info[k].unk_5 = 0;
                info[k].unk_0 = 0;
                fn_80008BEC(info[i].unk_6, 0x41, 5);
            }
            n++;
        } else {
            lbl_1_bss_26B80[i].unk_2 = 0;
            lbl_1_bss_26B80[i].unk_3 = 0;
        }
    }
    for (k = 0; k < (n & 0xFF); k++) {
        tmp = OP_READ(2);
        lbl_1_bss_7EFD8[k + 0x38] = tmp + 1;
    }
    if (arg0 != 0) {
        fn_1_3EF8C(6);
        fn_1_3ED8C(0, 3, 1, (u8)a, 10, (u8)count, 0);
        fn_1_3EB78(n, locC, loc8, 0);
        fn_1_3EC88(n, info);
        fn_1_3EFF0(fn_8_6594, 1);
        fn_1_3F02C(fn_8_67B0);
    }
}

typedef struct {
    f32 x, y, z;
} OpReplayVec;

/* 0x80-byte record of a replay frame. */
typedef struct {
    u32 a : 15;
    u32 c : 3;
    u32 d : 5;
    u32 e : 5;
    u32 : 4;
    u32 b : 15;
    u32 f : 5;
    u32 g : 5;
    u32 h : 5;
    u32 : 2;
    OpReplayVec va[4];
    OpReplayVec vb[4];
    OpReplayVec vc;
    OpReplayVec vd;
} OpReplayFrame;

typedef struct {
    u8 b0, b1, b2, b3, b4, b5, b6;
} OpReplayRec;

typedef struct {
    u8 pad_0[0xA0];
    u16 recCount;
    u8 pad_A2[2];
    OpReplayRec recs[(0xFEF0 - 0xA4) / 7];
    u16 count;
    u8 pad_FEF2[0x5A];
    OpReplayFrame entries[1];
} OpReplayData;

typedef struct {
    u8 pad_0[0x18];
    u8 unk_18;
    u8 pad_19[0x27];
    OpReplayData *unk_40;
} OpReplayState;

#define op_replay (*(OpReplayState *)&lbl_1_bss_7EFD8)

static inline f32 op_read_f32(void) {
    u32 bits = OP_READ(32);
    return *(f32 *)&bits;
}

void fn_8_5FD4(void) {
    u8 buf[0x14B8];
    s32 i;
    s32 j;

    fn_1_3EF14(buf);
    op_replay.unk_40->count = OP_READ(8);
    op_replay.unk_18 = buf[8];
    for (i = 0; i < op_replay.unk_40->count; i++) {
        op_replay.unk_40->entries[i].a = OP_READ(14);
        op_replay.unk_40->entries[i].b = OP_READ(14);
        op_replay.unk_40->entries[i].c = OP_READ(4);
        op_replay.unk_40->entries[i].d = OP_READ(5);
        op_replay.unk_40->entries[i].e = OP_READ(5);
        op_replay.unk_40->entries[i].f = OP_READ(5);
        op_replay.unk_40->entries[i].g = OP_READ(5);
        op_replay.unk_40->entries[i].h = OP_READ(5);
        for (j = 0; j < op_replay.unk_18; j++) {
            op_replay.unk_40->entries[i].va[j].x = op_read_f32();
            op_replay.unk_40->entries[i].va[j].y = op_read_f32();
            op_replay.unk_40->entries[i].va[j].z = op_read_f32();
            op_replay.unk_40->entries[i].vb[j].x = op_read_f32();
            op_replay.unk_40->entries[i].vb[j].y = op_read_f32();
            op_replay.unk_40->entries[i].vb[j].z = op_read_f32();
        }
        op_replay.unk_40->entries[i].vc.x = op_read_f32();
        op_replay.unk_40->entries[i].vc.y = op_read_f32();
        op_replay.unk_40->entries[i].vc.z = op_read_f32();
        op_replay.unk_40->entries[i].vd.x = op_read_f32();
        op_replay.unk_40->entries[i].vd.y = op_read_f32();
        op_replay.unk_40->entries[i].vd.z = op_read_f32();
    }

    op_replay.unk_40->recCount = OP_READ(13);
    for (i = 0; i <= op_replay.unk_40->recCount; i++) {
        op_replay.unk_40->recs[i].b0 = OP_READ(8);
        op_replay.unk_40->recs[i].b3 = OP_READ(8);
        op_replay.unk_40->recs[i].b4 = OP_READ(7);
        op_replay.unk_40->recs[i].b5 = OP_READ(7);
        op_replay.unk_40->recs[i].b6 = OP_READ(8);
        op_replay.unk_40->recs[i].b1 = OP_READ(8);
        op_replay.unk_40->recs[i].b2 = OP_READ(8);
    }
    fn_1_F4794(op_replay.unk_40->recCount);
    op_replay.unk_40->recCount = 0;
}

int fn_8_6558(void) {
    return 0;
}

int fn_8_6560(void) {
    return 0;
}

int fn_8_6568(void) {
    return 2;
}

s32 fn_8_6570(void) {
    fn_1_D0790();
    return 0;
}

void fn_8_6594(u32 arg0) {
    u32 v0;
    u32 t1, t2;
    *(u32 *)((u8 *)arg0 + 168) = (u32)fn_8_6558;
    *(u32 *)((u8 *)arg0 + 196) = (u32)fn_8_6568;
    *(u32 *)((u8 *)arg0 + 204) = (u32)fn_8_6560;
    *(u32 *)((u8 *)arg0 + 172) = (u32)fn_8_6570;
    fn_1_5370(0, 0);
    *(u32 *)((u8 *)arg0 + 0) = (*(u32 *)((u8 *)arg0 + 0) | 513);
    v0 = (*(u32 *)(arg0) | 0x800000);
    *(u32 *)((u8 *)arg0 + 0) = v0;
    lbl_8_bss_2B4 = 0;
    t1 = fn_1_3F8C0();
    t2 = OSSetCurrentHeap(t1);
    fn_1_47F74(148);
    OSSetCurrentHeap(t2);
}

typedef struct {
    u32 unk_0;
    u8 pad_4[0xA4];
    u32 unk_A8;
    u32 unk_AC;
    u8 pad_B0[0x14];
    u32 unk_C4;
    u8 pad_C8[0x4];
    u32 unk_CC;
} OpTask;

typedef struct {
    u16 r, g, b;
    s32 unk_8;
    s32 unk_C;
} OpLight;

void fn_8_663C(void *arg0) {
    OpTask *__AXDSPTask = arg0;
    u32 flags;
    OpLight light1;
    OpLight light0;
    u32 t1;
    u32 t2;

    __AXDSPTask->unk_A8 = (u32)fn_8_6558;
    __AXDSPTask->unk_C4 = (u32)fn_8_6568;
    __AXDSPTask->unk_CC = (u32)fn_8_6560;
    __AXDSPTask->unk_AC = (u32)fn_8_6570;
    __AXDSPTask->unk_0 = __AXDSPTask->unk_0 | 513;
    __AXDSPTask->unk_0 = (__AXDSPTask->unk_0 | 0x200000) | 256;
    __AXDSPTask->unk_0 = __AXDSPTask->unk_0 | 32768;
    flags = __AXDSPTask->unk_0 | 0x1000000;
    __AXDSPTask->unk_0 = flags;
    lbl_8_bss_2B4 = 0;
    fn_1_5370(1, 0);
    t1 = fn_1_3F8C0();
    t2 = OSSetCurrentHeap(t1);
    lbl_8_bss_2B8 = (void *)fn_1_4630(lbl_801A6410, 2592, "operation.c", 985);
    lbl_8_bss_2BC = (void *)fn_1_4630(lbl_801A6410, 2592, "operation.c", 986);
    light1.unk_8 = 2;
    light1.r = 7;
    light1.g = 31;
    light1.b = 50;
    light0.unk_8 = 2;
    light0.r = 7;
    light0.g = 27;
    light0.b = 59;
    fn_80006E10((u32)"vehicle_parts/");
    fn_1_14D728(&light1, (u32)lbl_8_bss_2B8);
    fn_1_14D728(&light0, (u32)lbl_8_bss_2BC);
    fn_80006E10((u32)"..");
    OSSetCurrentHeap(t2);
}

void fn_8_67B0(void) {
    u32 t0, t1, t3;
    t0 = fn_1_3F8C0();
    t1 = OSSetCurrentHeap(t0);
    fn_1_48140(148);
    t3 = OSSetCurrentHeap(t1);
    fn_8_8C80();
}

void fn_8_67F8(void) {
    u32 t0, t1;

    t0 = fn_1_3F8C0();
    t1 = OSSetCurrentHeap(t0);
    fn_1_48140(148);
    if (lbl_8_bss_2B8 != 0) {
        fn_1_14DBCC(lbl_8_bss_2B8);
        fn_1_46B4(lbl_801A6410, (u32)lbl_8_bss_2B8, "operation.c", 1035);
        lbl_8_bss_2B8 = 0;
    }
    if (lbl_8_bss_2BC != 0) {
        fn_1_14DBCC(lbl_8_bss_2BC);
        fn_1_46B4(lbl_801A6410, (u32)lbl_8_bss_2BC, "operation.c", 1040);
        lbl_8_bss_2BC = 0;
    }
    OSSetCurrentHeap(t1);
    fn_8_8C80();
}

void fn_8_68D8(void) {
    lbl_8_bss_2C0 = 4;
    lbl_8_bss_2A8 = 0;
}

void fn_8_68F4(void) {
    if (lbl_8_bss_2C0 == 1) {
        if (lbl_8_bss_2B0 != 0) {
            fn_1_46B4(lbl_801A6410, (u32)lbl_8_bss_2B0, "operation.c", 1152);
        }
        lbl_8_bss_2B0 = (u8 *)fn_1_4630(lbl_801A6410, 0x90000 - 0x4000, "operation.c", 1154);
        if (lbl_801A66B4 == 5) {
            fn_1_411A4(4);
        } else {
            fn_1_411A4(5);
        }
        fn_8_988C();
        fn_8_9B04();
        fn_8_8C48();
        lbl_8_bss_2C0--;
    } else if (lbl_8_bss_2C0-- <= 0) {
        fn_8_8E00();
    }
}

void fn_8_69D8(void) {
    if (lbl_801A66B4 == 5) {
        fn_1_412A0(4);
    } else {
        fn_1_412A0(5);
    }
    if (lbl_8_bss_2B0 != 0) {
        fn_1_46B4(lbl_801A6410, (u32)lbl_8_bss_2B0, "operation.c", 1199);
        lbl_8_bss_2B0 = 0;
    }
}

void fn_8_6A50(void) {
    lbl_8_bss_2C4 = 0;
    lbl_8_bss_2C0 = 4;
    lbl_8_bss_2A8 = 0;
}

void fn_8_6A70(void) {
    u32 v0;
    u32 v1;
    u32 v3;
    s32 v5;
    u32 v6;

    v0 = lbl_8_bss_2C0;
    if ((s32)v0 == 1) {
        v1 = lbl_801A63C0;
        v0 = v1 * 0x676A4B6B;
        v3 = v0 + 0x33CB;
        v0 = (v3 >> 16) & 0x7FFF;
        lbl_801A63C0 = v3;
        v5 = ((s32)v0 >> 8) % 6;
        switch (v5) {
        case 0:
            v6 = 31;
            break;
        case 1:
            v6 = 32;
            break;
        case 2:
            v6 = 33;
            break;
        case 3:
            v6 = 34;
            break;
        case 4:
            v6 = 35;
            break;
        default:
            v6 = 36;
        }
        fn_1_3EF8C(6);
        fn_1_3ED8C(0, 3, 1, v6 & 0xFF, 10, 15, 0);
        fn_1_3EB78(0, 0, 0, 0);
        fn_1_3EFF0(fn_8_663C, 1);
        fn_1_3F02C(fn_8_67F8);
        fn_1_3EF08(0);
        lbl_8_bss_2C8 = 0;
        if (lbl_801A66B4 == 5) {
            fn_1_411A4(4);
        } else {
            fn_1_411A4(5);
        }
        lbl_8_bss_2C0 = lbl_8_bss_2C0 - 1;
        fn_80008BEC(&lbl_8_bss_2CC, 0, sizeof(OpSprite));
        fn_80008BEC(&lbl_8_bss_308, 0, sizeof(OpSprite));
        fn_80008BEC(&lbl_8_bss_344, 0, sizeof(OpSprite));
        fn_80008BEC(&lbl_8_bss_380, 0, sizeof(OpSprite));
        lbl_8_bss_3BC = 0;
        lbl_8_bss_3C0 = 0;
        lbl_8_bss_3C4 = 0;
        lbl_8_bss_3C8 = 0;
    } else {
        lbl_8_bss_2C0 = v0 - 1;
        if ((s32)v0 <= 0) {
            fn_8_BD08();
        }
    }
}

void fn_8_6C50(void) {
    if (lbl_801A66B4 == 5) {
        fn_1_412A0(4);
    } else {
        fn_1_412A0(5);
    }
}

/* WARNING: compiler-diff device, not original code. Retail's literal pool starts with
 * 15.0, 320.0f, 640.0f, 1.0, 150.0f, 0.1f, 20.0f, 0.8333333f and the int-to-double constant in this
 * order; 0.1f is read by no retail function, so the helper that used them was inlined and its
 * out-of-line copy stripped (strip_allow.txt). This stub reproduces that run. */
static void op_layout_rodata_page(f64 *d, f32 *f, s32 i) {
    d[0] = 15.0;
    f[0] = 320.0f;
    f[1] = 640.0f;
    d[1] = 1.0;
    f[2] = 150.0f;
    f[3] = 0.1f;
    f[4] = 20.0f;
    f[5] = 0.8333333f;
    d[2] = i;
}

void fn_8_6C90(void) {
    s32 n;
    f64 sq;
    f32 t;
    f32 k;
    OpColor c;

    if (lbl_8_bss_3CC == lbl_8_bss_3D0 - 0x1e) {
        fn_1_A2D84(0xA9120E00);
    }
    if (lbl_8_bss_3CC < 15.0) {
        t = (1.0 - (f32)lbl_8_bss_3CC / 15.0);
        n = (320.0f + (640.0f * t));
    } else if (lbl_8_bss_3CC > lbl_8_bss_3D0 - 15.0) {
        t = (1.0 - (f32)(lbl_8_bss_3D0 - lbl_8_bss_3CC) / 15.0);
        n = (320.0f - (640.0f * t));
    } else {
        t = 0.0f;
        n = 320;
    }
    sq = (1.0f - t) * (1.0f - t);
    fn_1_49410();
    fn_1_495B0(0x8000u << 16);
    fn_1_49590(0.5f);
    fn_1_495C8(9);
    fn_1_496FC(n, 150.0f);
    fn_1_4954C(0.09f);
    if ((lbl_801A66B4) == 5) {
        k = 1.0f;
        fn_1_4955C(k, k);
    } else {
        k = 0.8333333134651184f;
        fn_1_4955C(k, k);
    }
    fn_1_495A0(sq);
    fn_1_4D0A0();
    fn_1_49738(fn_1_5233C);
    fn_1_49748(5.0f);
    fn_1_4AE0C(lbl_8_data_81BC[lbl_801A66B4]);
    fn_1_49738(0);
    fn_1_4AE0C(lbl_8_data_81F0[lbl_801A66B4]);
    {
        OpColor base = { 0xFF, 0xFF, 0xFF, 0x00 };
        base.a = 255.0f * (f32)sq;
        c = base;
        fn_1_4D0D4(&c, 20.0f);
    }
}

void fn_8_6F1C(void) {
    OpColor c;
    f32 temp_f0;
    f32 temp_f2;
    f32 temp_f31;
    s32 var_r30;
    s32 count;

    if (lbl_8_bss_3CC == lbl_8_bss_3D0 - 1) {
        fn_1_A2D84(0xA9120D00U);
    }
    count = lbl_8_bss_3CC;
    if (count < 15.0) {
        temp_f2 = 1.0 - (f32)count / 15.0;
        temp_f0 = 640.0f * temp_f2;
        var_r30 = 320.0f + temp_f0;
    } else if (count > lbl_8_bss_3D0 - 15.0) {
        temp_f2 = 1.0 - (f32)(lbl_8_bss_3D0 - count) / 15.0;
        temp_f0 = 640.0f * temp_f2;
        var_r30 = 320.0f - temp_f0;
    } else {
        temp_f2 = 0.0f;
        var_r30 = 0x140;
    }
    temp_f0 = 1.0f - temp_f2;
    temp_f31 = temp_f0 * temp_f0;
    fn_1_49410();
    fn_1_495B0(0x80000000U);
    fn_1_49590(0.5f);
    fn_1_495C8(9);
    fn_1_496FC(var_r30, 150.0f);
    fn_1_4954C(0.09f);
    if (lbl_801A66B4 == 5) {
        fn_1_4955C(1.0f, 1.0f);
    } else {
        fn_1_4955C(0.833333313f, 0.833333313f);
    }
    fn_1_495A0(temp_f31);
    fn_1_4D0A0();
    fn_1_49738(fn_1_5233C);
    fn_1_49748(5.0f);
    fn_1_4AE0C(lbl_8_data_8224[lbl_801A66B4]);
    fn_1_49738(0);
    fn_1_4AE0C(lbl_8_data_8258[lbl_801A66B4]);
    {
        OpColor base = { 0xFF, 0xFF, 0xFF, 0x00 };
        base.a = 255.0f * temp_f31;
        c = base;
        fn_1_4D0D4(&c, 20.0f);
    }
}

void fn_8_71A8(void) {
    s32 x;
    f32 t;
    f32 sq;
    s32 cnt;
    s32 end;
    OpColor c2;

    if (lbl_8_bss_3CC == lbl_8_bss_3D0 - 1) {
        fn_1_A2D84(0xA9120A00);
    }
    cnt = lbl_8_bss_3CC;
    if (cnt < 15.0) {
        t = 1.0 - (f32)cnt / 15.0;
        x = 320.0f + (640.0f * t);
    } else {
        end = lbl_8_bss_3D0;
        if (cnt > end - 15.0) {
            t = 1.0 - (f32)(end - cnt) / 15.0;
            x = 320.0f - (640.0f * t);
        } else {
            t = 0.0f;
            x = 320;
        }
    }
    sq = (1.0f - t) * (1.0f - t);
    end = lbl_8_bss_3D0;
    if (end > cnt && cnt > end - 180) {
        fn_8_CC4C(0x1B7, 0xB1);
    }
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_49590(0.5f);
    fn_1_495C8(9);
    fn_1_496FC(x, 150.0f);
    fn_1_4954C(0.09f);
    if ((lbl_801A66B4) == 5) {
        fn_1_4955C(1.0f, 1.0f);
    } else {
        fn_1_4955C(0.8333333f, 0.8333333f);
    }
    fn_1_495A0(sq);
    fn_1_4D0A0();
    fn_1_49738(fn_1_5233C);
    fn_1_49748(5.0f);
    fn_1_4AE0C(lbl_8_data_828C[lbl_801A66B4]);
    fn_1_49738(0);
    fn_1_4AE0C(lbl_8_data_82E4[lbl_801A66B4]);
    fn_1_4AE0C(lbl_8_data_8344[lbl_801A66B4]);
    {
        OpColor c = { 0xFF, 0xFF, 0xFF, 0x00 };
        c.a = 255.0f * sq;
        c2 = c;
        fn_1_4D0D4(&c2, 20.0f);
    }
}

void fn_8_7484(void) {
    s32 x;
    f32 t;
    f32 alpha;
    s32 now;

    now = lbl_8_bss_3CC;
    if (now < 15.0) {
        t = 1.0 - (f32)now / 15.0;
        x = (640.0f * t) + 320.0f;
    } else if (now > lbl_8_bss_3D0 - 15.0) {
        t = 1.0 - (f32)(lbl_8_bss_3D0 - now) / 15.0;
        x = 320.0f - (640.0f * t);
    } else {
        t = 0.0f;
        x = 320;
    }
    alpha = 1.0f - t;
    alpha = alpha * alpha;
    if (lbl_8_bss_3D0 - 60 > now && now > lbl_8_bss_3D0 - 180) {
        fn_8_CC4C(0x12e, 0xad);
    }
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_49590(0.5f);
    fn_1_495C8(9);
    fn_1_496FC(x, 150.0f);
    fn_1_4954C(0.09f);
    if (lbl_801A66B4 == 5) {
        fn_1_4955C(1.0f, 1.0f);
    } else {
        fn_1_4955C(0.8333333f, 0.8333333f);
    }
    fn_1_495A0(alpha);
    fn_1_4D0A0();
    fn_1_49738(fn_1_5233C);
    fn_1_49748(5.0f);
    fn_1_4AE0C(lbl_8_data_837C[lbl_801A66B4]);
    fn_1_49738(0);
    fn_1_4AE0C(lbl_8_data_83E4[lbl_801A66B4]);
    fn_1_4AE0C(lbl_8_data_8420[lbl_801A66B4]);
    {
        OpColor arg;
        OpColor color = { 0xFF, 0xFF, 0xFF, 0x00 };

        color.a = 255.0f * alpha;
        arg = color;
        fn_1_4D0D4(&arg, 20.0f);
    }
}

void fn_8_7734(void) {
    s32 x;
    f32 t;
    f32 a;
    OpColor c;
    if (lbl_8_bss_3CC == lbl_8_bss_3D0 - 1) {
        fn_1_A2D84(0xA9120600);
    }
    if (lbl_8_bss_3CC < 15.0) {
        t = 1.0 - (f32)lbl_8_bss_3CC / 15.0;
        x = 320.0f + (640.0f * t);
    } else if (lbl_8_bss_3CC > lbl_8_bss_3D0 - 15.0) {
        t = 1.0 - (f32)(lbl_8_bss_3D0 - lbl_8_bss_3CC) / 15.0;
        x = 320.0f - (640.0f * t);
    } else {
        t = 0.0f;
        x = 320;
    }
    a = (1.0f - t) * (1.0f - t);
    fn_1_49410();
    fn_1_495B0((u32)1 << 31);
    fn_1_49590(0.5f);
    fn_1_495C8(9);
    fn_1_496FC(x, 150.0f);
    fn_1_4954C(0.09f);
    if ((lbl_801A66B4) == 5) {
        fn_1_4955C(1.0f, 1.0f);
    } else {
        fn_1_4955C(0.8333333f, 0.8333333f);
    }
    fn_1_495A0(a);
    fn_1_4D0A0();
    fn_1_49738(fn_1_5233C);
    fn_1_49748(5.0f);
    fn_1_4AE0C(lbl_8_data_8458[lbl_801A66B4]);
    fn_1_49738(0);
    fn_1_4AE0C(lbl_8_data_84B8[lbl_801A66B4]);
    {
        OpColor base = { 0xFF, 0xFF, 0xFF, 0x00 };
        base.a = 255.0f * a;
        c = base;
        fn_1_4D0D4(&c, 20.0f);
    }
}

void fn_8_79C0(void) {
    OpColor c;
    f32 temp_f0;
    f32 temp_f31;
    f32 var_f2;
    f32 tmp;
    s32 var_r30;

    if (lbl_8_bss_3CC == lbl_8_bss_3D0 - 1) {
        fn_1_A2D84(0xA9120800U);
    }
    if (lbl_8_bss_3CC < 15.0) {
        var_f2 = 1.0 - (f32)lbl_8_bss_3CC / 15.0;
        tmp = 640.0f * var_f2;
        var_r30 = 320.0f + tmp;
    } else if (lbl_8_bss_3CC > lbl_8_bss_3D0 - 15.0) {
        var_f2 = 1.0 - (f32)(lbl_8_bss_3D0 - lbl_8_bss_3CC) / 15.0;
        tmp = 640.0f * var_f2;
        var_r30 = 320.0f - tmp;
    } else {
        var_f2 = 0.0f;
        var_r30 = 0x140;
    }
    temp_f0 = 1.0f - var_f2;
    temp_f31 = temp_f0 * temp_f0;
    fn_1_49410();
    fn_1_495B0(0x80000000U);
    fn_1_49590(0.5f);
    fn_1_495C8(9U);
    fn_1_496FC(var_r30, 150.0f);
    fn_1_4954C(0.0900000036f);
    if ((lbl_801A66B4) == 5) {
        fn_1_4955C(1.0f, 1.0f);
    } else {
        fn_1_4955C(0.833333313f, 0.833333313f);
    }
    fn_1_495A0(temp_f31);
    fn_1_4D0A0();
    fn_1_49738(fn_1_5233C);
    fn_1_49748(5.0f);
    fn_1_4AE0C(lbl_8_data_84EC[lbl_801A66B4]);
    fn_1_49738(0);
    fn_1_4AE0C(lbl_8_data_8554[lbl_801A66B4]);
    {
        OpColor base = { 0xFF, 0xFF, 0xFF, 0x00 };
        base.a = 255.0f * temp_f31;
        c = base;
        fn_1_4D0D4(&c, 20.0f);
    }
}

void fn_8_7C4C(void) {
    OpColor arg;
    f32 t;
    s32 x;

    if (lbl_8_bss_3CC == lbl_8_bss_3D0 - 1) {
        fn_1_A2D84(0xA9120900);
    }
    if (lbl_8_bss_3CC < 15.0) {
        t = 1.0 - (f32)lbl_8_bss_3CC / 15.0;
        x = 320.0f + (640.0f * t);
    } else if (lbl_8_bss_3CC > lbl_8_bss_3D0 - 15.0) {
        t = 1.0 - (f32)(lbl_8_bss_3D0 - lbl_8_bss_3CC) / 15.0;
        x = 320.0f - (640.0f * t);
    } else {
        t = 0.0f;
        x = 320;
    }
    fn_1_49410();
    t = (1.0f - t) * (1.0f - t);
    fn_1_495B0(0x80000000);
    fn_1_49590(0.3f);
    fn_1_495C8(9);
    fn_1_496FC(x, 150.0f);
    fn_1_4954C(0.09f);
    if (lbl_801A66B4 == 5) {
        fn_1_4955C(1.0f, 1.0f);
    } else {
        fn_1_4955C(0.8333333f, 0.8333333f);
    }
    fn_1_495A0(t);
    fn_1_4D0A0();
    fn_1_49738(fn_1_5233C);
    fn_1_49748(5.0f);
    fn_1_4AE0C(lbl_8_data_8588[lbl_801A66B4]);
    fn_1_49738(0);
    fn_1_4AE0C(lbl_8_data_8600[lbl_801A66B4]);
    fn_1_4AE0C(lbl_8_data_8674[lbl_801A66B4]);
    {
        OpColor color = { 0xFF, 0xFF, 0xFF, 0x00 };
        color.a = 255.0f * t;
        arg = color;
        fn_1_4D0D4(&arg, 20.0f);
    }
}

void fn_8_7EFC(void) {
    s32 x;
    f32 t;
    f32 alpha;
    OpColor color;
    if (lbl_8_bss_3CC == lbl_8_bss_3D0 - 1)
        fn_1_A2D84(0xA9120100);
    if (lbl_8_bss_3CC < 15.0) {
        t = 1.0 - (f32)lbl_8_bss_3CC / 15.0;
        x = 320.0f + (640.0f * t);
    } else if (lbl_8_bss_3CC > lbl_8_bss_3D0 - 15.0) {
        t = 1.0 - (f32)(lbl_8_bss_3D0 - lbl_8_bss_3CC) / 15.0;
        x = 320.0f - (640.0f * t);
    } else {
        t = 0.0f;
        x = 320;
    }
    alpha = (1.0f - t) * (1.0f - t);
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_49590(0.5f);
    fn_1_495C8(9);
    fn_1_496FC(x, 150.0f);
    fn_1_4954C(0.09f);
    if (lbl_801A66B4 == 5) fn_1_4955C(1.0f, 1.0f);
    else fn_1_4955C(0.8333333f, 0.8333333f);
    fn_1_495A0(alpha);
    fn_1_4D0A0();
    fn_1_49738(fn_1_5233C);
    fn_1_49748(5.0f);
    fn_1_4AE0C(lbl_8_data_86A4[lbl_801A66B4]);
    fn_1_49738(0);
    fn_1_4AE0C(lbl_8_data_8704[lbl_801A66B4]);
    fn_1_4AE0C(lbl_8_data_8770[lbl_801A66B4]);
    {
        OpColor white = {255, 255, 255, 0};
        white.a = (255.0f * alpha);
        color = white;
        fn_1_4D0D4(&color, 20.0f);
    }
}

void fn_8_81AC(void) {
    f32 t;
    f32 alpha;
    s32 x;
    if (lbl_8_bss_3CC == lbl_8_bss_3D0 - 1) {
        fn_1_A2D84(0xA9120C00);
    }
    if (lbl_8_bss_3CC < 15.0) {
        t = 1.0 - (f32)lbl_8_bss_3CC / 15.0;
        x = 320.0f + (640.0f * t);
    } else if (lbl_8_bss_3CC > lbl_8_bss_3D0 - 15.0) {
        t = 1.0 - (f32)(lbl_8_bss_3D0 - lbl_8_bss_3CC) / 15.0;
        x = 320.0f - (640.0f * t);
    } else {
        t = 0.0f;
        x = 320;
    }
    alpha = (1.0f - t) * (1.0f - t);
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_49590(0.5f);
    fn_1_495C8(9);
    fn_1_496FC(x, 150.0f);
    fn_1_4954C(0.09f);
    if (lbl_801A66B4 == 5) {
        fn_1_4955C(1.0f, 1.0f);
    } else {
        fn_1_4955C(0.8333333f, 0.8333333f);
    }
    fn_1_495A0(alpha);
    fn_1_4D0A0();
    fn_1_4AE0C(lbl_8_data_87DC[lbl_801A66B4]);
    fn_1_4AE0C(lbl_8_data_8840[lbl_801A66B4]);
    {
        OpColor c2;
        OpColor init = { 0xFF, 0xFF, 0xFF, 0x00 };
        init.a = 255.0f * alpha;
        c2 = init;
        fn_1_4D0D4(&c2, 20.0f);
    }
    if (lbl_8_bss_3CC < 240 && lbl_8_bss_3CC > 0) {
        fn_8_CC4C(505, 394);
    }
}

void fn_8_8440(void) {
    s32 x;
    f32 t;
    f32 alpha;
    OpColor color;
    if (lbl_8_bss_3CC == lbl_8_bss_3D0 - 1)
        fn_1_A2D84(0xA9120200);
    if (lbl_8_bss_3CC < 15.0) {
        t = 1.0 - (f32)lbl_8_bss_3CC / 15.0;
        x = 320.0f + (640.0f * t);
    } else if (lbl_8_bss_3CC > lbl_8_bss_3D0 - 15.0) {
        t = 1.0 - (f32)(lbl_8_bss_3D0 - lbl_8_bss_3CC) / 15.0;
        x = 320.0f - (640.0f * t);
    } else {
        t = 0.0f;
        x = 320;
    }
    alpha = (1.0f - t) * (1.0f - t);
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_49590(0.5f);
    fn_1_495C8(9);
    fn_1_496FC(x, 150.0f);
    fn_1_4954C(0.09f);
    if (lbl_801A66B4 == 5) fn_1_4955C(1.0f, 1.0f);
    else fn_1_4955C(0.8333333f, 0.8333333f);
    fn_1_495A0(alpha);
    fn_1_4D0A0();
    fn_1_49738(fn_1_5233C);
    fn_1_49748(5.0f);
    fn_1_4AE0C(lbl_8_data_887C[lbl_801A66B4]);
    fn_1_49738(0);
    fn_1_4AE0C(lbl_8_data_88D0[lbl_801A66B4]);
    fn_1_4AE0C(lbl_8_data_88FC[lbl_801A66B4]);
    {
        OpColor white = {255, 255, 255, 0};
        white.a = (255.0f * alpha);
        color = white;
        fn_1_4D0D4(&color, 20.0f);
    }
    fn_8_CC4C(505, 394);
}

void fn_8_86FC(void) {
    s32 x;
    f32 t, alpha;

    if (lbl_8_bss_3CC == lbl_8_bss_3D0 - 1)
        fn_1_A2D84(0xA9120300);
    if (lbl_8_bss_3CC < 15.0) {
        t = 1.0 - (f32)lbl_8_bss_3CC / 15.0;
        x = 320.0f + (640.0f * t);
    } else if (lbl_8_bss_3CC > lbl_8_bss_3D0 - 15.0) {
        t = 1.0 - (f32)(lbl_8_bss_3D0 - lbl_8_bss_3CC) / 15.0;
        x = 320.0f - (640.0f * t);
    } else {
        t = 0.0f;
        x = 320;
    }
    alpha = (1.0f - t) * (1.0f - t);
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_49590(0.5f);
    fn_1_495C8(9);
    fn_1_496FC(x, 150.0f);
    fn_1_4954C(0.09f);
    if (lbl_801A66B4 == 5) fn_1_4955C(1.0f, 1.0f);
    else fn_1_4955C(0.8333333f, 0.8333333f);
    fn_1_495A0(alpha);
    fn_1_4D0A0();
    fn_1_49738(fn_1_5233C);
    fn_1_49748(5.0f);
    fn_1_4AE0C(lbl_8_data_8924[lbl_801A66B4]);
    fn_1_49738(0);
    fn_1_4AE0C(lbl_8_data_8974[lbl_801A66B4]);
    fn_1_4AE0C(lbl_8_data_89CC[lbl_801A66B4]);
    {
        OpColor copy;
        OpColor c = {255, 255, 255, 0};
        c.a = 255.0f * alpha;
        copy = c;
        fn_1_4D0D4(&copy, 20.0f);
    }
    fn_8_CC4C(505, 394);
}

void fn_8_89B8(void) {
    s32 x;
    f32 t;
    f32 alpha;
    OpColor color;
    if (lbl_8_bss_3CC < 15.0) {
        t = 1.0 - (f32)lbl_8_bss_3CC / 15.0;
        x = 320.0f + (640.0f * t);
    } else if (lbl_8_bss_3CC > lbl_8_bss_3D0 - 15.0) {
        t = 1.0 - (f32)(lbl_8_bss_3D0 - lbl_8_bss_3CC) / 15.0;
        x = 320.0f - (640.0f * t);
    } else {
        t = 0.0f;
        x = 320;
    }
    alpha = (1.0f - t) * (1.0f - t);
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_49590(0.5f);
    fn_1_495C8(9);
    fn_1_496FC(x, 150.0f);
    fn_1_4954C(0.09f);
    if (lbl_801A66B4 == 5) fn_1_4955C(1.0f, 1.0f);
    else fn_1_4955C(0.8333333f, 0.8333333f);
    fn_1_495A0(alpha);
    fn_1_4D0A0();
    fn_1_49738(fn_1_5233C);
    fn_1_49748(5.0f);
    fn_1_4AE0C(lbl_8_data_89F8[lbl_801A66B4]);
    fn_1_49738(0);
    fn_1_4AE0C(lbl_8_data_8A58[lbl_801A66B4]);
    fn_1_4AE0C(lbl_8_data_8ABC[lbl_801A66B4]);
    {
        OpColor white = {255, 255, 255, 0};
        white.a = (255.0f * alpha);
        color = white;
        fn_1_4D0D4(&color, 20.0f);
    }
    fn_8_CC4C(0x1b7, 0xb1);
}

void fn_8_8C44(void) {
}

void fn_8_8C48(void) {
    lbl_1_bss_26C60 = fn_8_5FD4;
    lbl_8_bss_3D4 = 0;
    lbl_8_bss_3CC = 0;
    lbl_8_bss_3D8 = 0;
    lbl_8_bss_3DC = -1;
    lbl_8_bss_3E0 = 0;
}

void fn_8_8C80(void) {
    s32 i;
    s32 j;

    fn_1_469BC();
    fn_1_46EE8();
    for (i = 0; i < 9; i++) {
        if (lbl_8_bss_3E4[i] != 0) {
            fn_1_46B4(lbl_801A6410, (u32)lbl_8_bss_3E4[i], "operation.c", 1975);
            lbl_8_bss_3E4[i] = 0;
        }
        if (lbl_8_bss_408[i] != 0) {
            fn_1_46B4(lbl_801A6410, (u32)lbl_8_bss_408[i], "operation.c", 1979);
            lbl_8_bss_408[i] = 0;
        }
        if (lbl_8_bss_42C[i] != 0) {
            fn_1_46B4(lbl_801A6410, (u32)lbl_8_bss_42C[i], "operation.c", 1983);
            lbl_8_bss_42C[i] = 0;
        }
        if (lbl_8_bss_450[i] != 0) {
            fn_1_46B4(lbl_801A6410, (u32)lbl_8_bss_450[i], "operation.c", 1987);
            lbl_8_bss_450[i] = 0;
        }
        for (j = 0; j < 4; j++) {
            if (lbl_8_bss_474[i][j] != 0) {
                fn_1_46B4(lbl_801A6410, (u32)lbl_8_bss_474[i][j], "operation.c", 1992);
                lbl_8_bss_474[i][j] = 0;
            }
        }
    }
}

/* The help pages of the guide, in cue order. */
static void (*lbl_8_data_8AF4[13])(void) = {
    fn_8_6C90,
    fn_8_6F1C,
    fn_8_71A8,
    fn_8_7484,
    fn_8_7734,
    fn_8_79C0,
    fn_8_7C4C,
    fn_8_7EFC,
    fn_8_81AC,
    fn_8_8440,
    fn_8_86FC,
    fn_8_89B8,
    fn_8_8C44,
};
static OpCue lbl_8_data_8B28[13] = {
    {100, 120, 0, 0},
    {240, 120, 0, 0},
    {470, 180, 0, 0},
    {730, 300, 1, 180},
    {1060, 300, 1, 150},
    {1420, 300, 1, 150},
    {1780, 300, 1, 150},
    {2200, 300, 1, 180},
    {2500, 150, 0, 0},
    {2730, 240, 1, 150},
    {2930, 240, 1, 120},
    {3220, 240, 1, 150},
    {3480, -1, 0, 0},
};
static OpReplay lbl_8_data_8C64[9] = {
    {"run_stop", 1},
    {"left_right", 390},
    {"dash_plate", 720},
    {"normal_turn", 1050},
    {"slide_turn", 1410},
    {"drift_turn", 1770},
    {"boost", 2130},
    {"boost_energy_pit", 2700},
    {"jump", 3180},
};
static char lbl_8_data_8CAC[] = "\221\200\215\354\220\340\226\276\202\360\202\315\202\266\202\337\202\334\202\267(\211\274)";  /* not referenced by any retail function */

typedef union {
    f64 align;
    u32 v[0x14B8 / 4];
} OpWork;

#pragma opt_propagation off
void fn_8_8E00(void) {
    s32 count;
    OpWork work;
    OpMtx m1, m0;
    OpView view;
    OpVec up, eye;
    f32 quat[4];
    void *save_b, *save_c, *save_d, *save_e;
    OpReplay *replay;
    u32 *size;
    u8 **data;
    u8 **machine_data;
    u8 *(*part_data)[4];
    u8 **data_450;
    u8 **data_42C;
    s32 i;
    OpMachine *machine;
    u32 save_a;
    void *save_f, *save_g;
    OpCue *cue;
    s32 j;
    struct { OpMotion *p; } motion;
    s32 next_count;
    s32 mode;
    void *model0, *model1, *model2, *model3, *model4, *model5, *model6, *model7;
    f32 x, tx, sz;
    f32 a, b, c, d, e;
    f32 scale;
    f32 v;
    OpView *src;

    fn_1_3EF14(&work);
    if (lbl_8_bss_3CC <= 0) fn_1_3FBF4(0);
    {
        size = lbl_8_bss_504;
        data = lbl_8_bss_3E4;
        machine_data = lbl_8_bss_408;
        replay = lbl_8_data_8C64;
        part_data = lbl_8_bss_474;
        data_450 = lbl_8_bss_450;
        data_42C = lbl_8_bss_42C;
        for (i = 0; i < 9; i++, replay++, size++, data++, machine_data++, part_data++, data_450++, data_42C++) {
            if (lbl_8_bss_3D4 == replay->frame) {
                fn_80008BA8(lbl_8_bss_2B0, data[0], size[0]);
                fn_8_5C54(0);
                machine = fn_1_86254(0);
                save_a = machine->a; save_b = machine->b; save_c = machine->c; save_d = machine->d; save_e = machine->e; save_f = machine->f; save_g = machine->g;
                fn_80008BA8(machine, machine_data[0], 0x620);
                machine->a = save_a; machine->b = save_b; machine->c = save_c; machine->d = save_d; machine->e = save_e; machine->f = save_f; machine->g = save_g;
                fn_80008BA8(machine->b, part_data[0][0], 0xc0);
                fn_80008BA8(machine->c, part_data[0][1], 0xc0);
                fn_80008BA8(machine->d, part_data[0][2], 0xc0);
                fn_80008BA8(machine->e, part_data[0][3], 0xc0);
                fn_80008BA8(machine->f, data_450[0], 0x194);
                fn_80008BA8(machine->g, data_42C[0], 0x1fc);
                fn_1_2C688(machine);
                fn_1_985EC(machine);
                lbl_1_bss_26C60();
                fn_1_F2E50(1);
                fn_1_F38C0();
                fn_1_F2EB8();
                camera_init();
                fn_1_3308();
            }
        }
    }
    if (fn_1_3F038()) {
        lbl_1_bss_96A = 0xa3;
        return;
    }
    lbl_1_data_3D544 |= 0x40000000;
    fn_1_D0D68(0);
    if (lbl_8_bss_3D4 > 3 && lbl_8_bss_2A8 == 0) {
        fn_1_A1588(*lbl_1_bss_6EAD0, 0x34);
        lbl_8_bss_2A8 = 1;
    }
    {
        cue = lbl_8_data_8B28;
        for (j = 0; j < 13; j++, cue++) {
            if (lbl_8_bss_3D4 == cue->frame && cue->duration == -1) {
                lbl_8_bss_3D4 = 59940;
            } else if (lbl_8_bss_3D4 == cue->frame) {
                s32 timer, pause, duration;
                duration = cue->duration;
                pause = cue->pause;
                timer = cue->timer;
                lbl_8_bss_3CC = duration;
                lbl_8_bss_3D0 = duration;
                lbl_8_bss_3D8 = pause;
                lbl_8_bss_528 = timer;
                lbl_8_bss_3DC = j;
                if (pause) fn_1_3FBF4(1);
            }
        }
    }
    if (lbl_8_bss_3D8 && lbl_8_bss_528 <= 0) {
        fn_1_3FBF4(0);
        lbl_8_bss_3D8 = 0;
        lbl_8_bss_528 = 0;
    }
    {
        s32 timer = lbl_8_bss_528;
        count = lbl_8_bss_3CC;
        lbl_8_bss_528 = timer - 1;
        if (count > 0) {
            s32 index = lbl_8_bss_3DC;
            lbl_8_bss_3CC = count - 1;
            if (index >= 0 && index < 13) {
                void (**pages)(void) = lbl_8_data_8AF4;
                pages[index]();
            }
        }
    }
    if (lbl_8_bss_3D4 > 59940)
        fn_8006CE1C((lbl_8_bss_3D4 - 59940) / 60.0f);
    if (lbl_8_bss_3D4 > 60000) {
        fn_8006CE1C(1.0f);
        fn_1_3F894();
    }
    {
        src = &lbl_1_data_1E5C0;
        mode = lbl_801A66B4;
        motion.p = &lbl_1_bss_C70;
        count = lbl_8_bss_3D4;
        next_count = count + 1;
        lbl_8_bss_3D4 = next_count;
        view = *src;
        a = motion.p->a; b = motion.p->b; c = motion.p->c; d = motion.p->d; e = motion.p->e;
    }
    if (mode == 5 && !lbl_1_bss_38460.jp) return;
    if (mode != 5 && !lbl_1_bss_38460.en) return;
    if (mode == 5) {
        model0 = lbl_1_bss_38460.jp->models->e[0].model; model1 = lbl_1_bss_38460.jp->models->e[2].model;
        model2 = lbl_1_bss_38460.jp->models->e[3].model; model3 = lbl_1_bss_38460.jp->models->e[4].model;
        model4 = lbl_1_bss_38460.jp->models->e[5].model; model5 = lbl_1_bss_38460.jp->models->e[6].model;
        model6 = lbl_1_bss_38460.jp->models->e[12].model; model7 = lbl_1_bss_38460.jp->models->e[11].model;
    } else {
        model0 = lbl_1_bss_38460.en->models->e[0].model; model1 = lbl_1_bss_38460.en->models->e[2].model;
        model2 = lbl_1_bss_38460.en->models->e[3].model; model3 = lbl_1_bss_38460.en->models->e[4].model;
        model4 = lbl_1_bss_38460.en->models->e[5].model; model5 = lbl_1_bss_38460.en->models->e[6].model;
        model6 = lbl_1_bss_38460.en->models->e[12].model; model7 = lbl_1_bss_38460.en->models->e[11].model;
    }
    {
        f32 input3 = src->v[3];
        f32 factor = 0.7f;
        f32 p3 = input3 * factor;
        f32 p4 = src->v[4] * factor;
        view.v[3] = p3 - p4;
        view.v[4] = p3 + p4;
    }
    view.v[5] = src->v[5];
    fn_1_F7870(&view);
    scale = 0.01f / (240.0f / lbl_8006D21C(0x1000));
    fn_1_A71CC();
    fn_1_A7024(45.0f, fn_1_A6FE8(), 0.001f, 100.0f);
    {
        static const OpVec up0 = {0.0f, 0.0f, 1.0f};
        up = up0;
    }
    {
        OpVec temp = {0.0f, 0.0f, 0.01f};
        x = -200.0f * scale;
        temp.x = x;
        temp.y = 120.0f * scale;
        eye = temp;
    }
    lbl_8006D668(&eye);
    fn_8006E978(quat, &up, &eye);
    mathutil_mtxA_from_quat(quat);
    lbl_8006DB74(&m0);
    lbl_8006D758();
    tx = 200.0f * scale;
    lbl_8006E0B4(tx, -120.0f * scale, -0.01f);
    sz = 10.0f * scale;
    lbl_8006E14C(sz);
    lbl_8006DB74(&m1);
    lbl_8006DBAC(&m1);
    fn_80072558();
    if (model3) fn_1_556B8(model3);
    fn_1_5621C(1.0f, 1.0 - PPC_FABS(d), 1.0 - PPC_FABS(d), 1.0f);
    lbl_8006DBAC(&m1);
    mathutil_mtxA_rotate_x(-10240.0f * d);
    lbl_8006E0B4(1.8f, 0.0f, 0.0f);
    fn_80072558();
    if (model0) fn_1_556B8(model0);
    v = 1.0f;
    fn_1_5621C(v, v, v, v);
    fn_1_5621C(1.0f, 1.0 - PPC_FABS(e), 1.0 - PPC_FABS(e), 1.0f);
    lbl_8006DBAC(&m1);
    mathutil_mtxA_rotate_x(-10240.0f * e);
    lbl_8006E0B4(-1.8f, 0.0f, 0.0f);
    fn_80072558();
    if (model4) fn_1_556B8(model4);
    v = 1.0f;
    fn_1_5621C(v, v, v, v);
    {
        static const OpVec up0 = {0.0f, 0.0f, 1.0f};
        up = up0;
    }
    {
        OpVec temp = {0.0f, 0.0f, 0.01f};
        temp.x = x;
        temp.y = -20.0f * scale;
        eye = temp;
    }
    lbl_8006D668(&eye);
    fn_8006E978(quat, &up, &eye);
    mathutil_mtxA_from_quat(quat);
    lbl_8006DB74(&m0);
    lbl_8006D758();
    lbl_8006E0B4(tx, 20.0f * scale, -0.01f);
    mathutil_mtxA_rotate_z(-4096.0f * a);
    mathutil_mtxA_rotate_x(-2048.0f * b);
    lbl_8006E14C(sz);
    lbl_8006DB74(&m1);
    fn_80072558();
    if (model5) fn_1_556B8(model5);
    if (c > 0.0f) fn_1_5621C(1.0f, 1.0 - PPC_FABS(c), 1.0 - PPC_FABS(c), 1.0f);
    lbl_8006DBAC(&m1);
    lbl_8006E0B4(1.1f, 0.0f, -0.51f);
    if (c > 0.0f) mathutil_mtxA_rotate_y(4096.0f * c);
    if (model6) fn_1_556B8(model6);
    v = 1.0f;
    fn_1_5621C(v, v, v, v);
    if (c < 0.0f) fn_1_5621C(1.0f, 1.0 - PPC_FABS(c), 1.0 - PPC_FABS(c), 1.0f);
    lbl_8006DBAC(&m1);
    lbl_8006E0B4(-1.1f, 0.0f, -0.51f);
    if (c < 0.0f) mathutil_mtxA_rotate_y(4096.0f * c);
    if (model7) fn_1_556B8(model7);
    v = 1.0f;
    fn_1_5621C(v, v, v, v);
    if ((lbl_1_bss_CC0 >> 6) & 1) lbl_8_bss_3E0 = 5;
    if (lbl_8_bss_3E0 > 0) {
        v = 0.8f;
        fn_1_56298(v, v, v, v);
        lbl_8_bss_3E0--;
    }
    lbl_8006DBAC(&m1);
    fn_80072558();
    if (model1) fn_1_556B8(model1);
    lbl_8006DBAC(&m1);
    fn_80072558();
    if (lbl_8_bss_3E0 > 0) {
        v = 0.8f;
        fn_1_56298(v, v, v, v);
    }
    fn_1_556B8(model2);
    v = 0.0f;
    fn_1_56298(v, v, v, v);
    fn_1_A722C();
}
#pragma opt_propagation reset

void fn_8_988C(void) {
    OpReplay *replay;
    u32 *size;
    u8 **data;
    u8 **machine_data;
    u8 **data_42C;
    u8 **data_450;
    u8 **part_data;
    u8 res[0x5c];
    u8 buf[0xfc];
    s32 i;
    u32 base;
    s32 j;
    u32 dest;

    fn_1_A8F78();
    fn_1_4BB0();
    fn_8006CE1C(0.0f);
    lbl_1_bss_970 = 1200;
    replay = lbl_8_data_8C64;
    size = lbl_8_bss_504;
    data = lbl_8_bss_3E4;
    machine_data = lbl_8_bss_408;
    data_42C = lbl_8_bss_42C;
    data_450 = lbl_8_bss_450;
    part_data = lbl_8_bss_474[0];
    for (i = 0; i < 9; i++) {
        sprintf((char *)buf, "operation/op_rep_%s.bin", replay->name);
        if (fn_1_45730((const char *)buf, res) != 0) {
            size[0] = fn_1_45B2C(res);
            data[0] = (u8 *)fn_1_4630(lbl_801A6410, size[0], "operation.c", 2454);
            DCFlushRange(data[0], size[0] + 32);
            fn_1_458A0(res, (u32)data[0], (size[0] + 31) & ~31, 0);
            fn_1_45850(res);
        }
        sprintf((char *)buf, "operation/op_fzc_%s.bin", replay->name);
        if (fn_1_45730((const char *)buf, res) != 0) {
            machine_data[0] = (u8 *)fn_1_4630(lbl_801A6410, 0x620, "operation.c", 2472);
            data_42C[0] = (u8 *)fn_1_4630(lbl_801A6410, 0x1fc, "operation.c", 2473);
            data_450[0] = (u8 *)fn_1_4630(lbl_801A6410, 0x194, "operation.c", 2474);
            for (j = 0; j < 4; j++) {
                part_data[j] = (u8 *)fn_1_4630(lbl_801A6410, 0xc0, "operation.c", 2476);
            }
            fn_1_458A0(res, (u32)lbl_8_bss_2B0, (fn_1_45B2C(res) + 31) & ~31, 0);
            fn_1_45850(res);
            base = (u32)lbl_8_bss_2B0;
            fn_80008BA8(machine_data[0], (void *)base, 0x5a0);
            fn_80008BA8(data_42C[0], (void *)(base + 0x5a0), 0x1fc);
            dest = base + 0x79c;
            for (j = 0; j < 4; j++) {
                fn_80008BA8(part_data[j], (void *)dest, 0xc0);
                dest += 0xc0;
            }
            fn_80008BA8(data_450[0], (void *)dest, 0x194);
        }
        replay++;
        size++;
        data++;
        machine_data++;
        data_42C++;
        data_450++;
        part_data += 4;
    }
}

void fn_8_9B04(void) {
    fn_80008BA8(lbl_8_bss_2B0, lbl_8_bss_3E4[0], lbl_8_bss_504[0]);
    fn_8_5C54(1);
}

void fn_8_9B40(void) {
}

/* Animation curves of the card pages (x, y, z, scale, and the two blend curves). */
static OpCurveKey lbl_8_data_8CF8[17] = {
    {2, 0.0f, -177.00002f, 0.0f, 0.0f},
    {2, 0.2f, -184.29779f, -111.64445f, -111.64445f},
    {2, 0.266667f, -194.14139f, -180.8272f, -180.8272f},
    {2, 0.333333f, -207.04805f, -179.88008f, -179.88008f},
    {2, 0.383333f, -213.26259f, -30.940248f, -30.940248f},
    {2, 0.416667f, -210.7446f, 244.74016f, 244.74016f},
    {2, 0.433333f, -204.91837f, 532.42267f, 532.42267f},
    {2, 0.45f, -192.99718f, 1015.92413f, 1015.92413f},
    {2, 0.466667f, -171.05423f, 1586.4982f, 1586.4982f},
    {2, 0.5f, -106.00941f, 1985.25f, 1985.25f},
    {2, 0.516667f, -73.93891f, 1801.9858f, 1801.9858f},
    {2, 0.55f, -21.404093f, 1388.5887f, 1388.5887f},
    {2, 0.583333f, 19.791256f, 1107.8204f, 1107.8204f},
    {2, 0.616667f, 53.020123f, 898.4202f, 898.4202f},
    {2, 0.683333f, 101.78193f, 583.99713f, 583.99713f},
    {2, 0.766667f, 137.99571f, 303.45953f, 303.45953f},
    {2, 1.0f, 160.00002f, 0.0f, 0.0f},
};
static OpCurveKey lbl_8_data_8E4C[16] = {
    {2, 0.0f, 138.0f, 0.0f, 0.0f},
    {2, 0.183333f, 125.271f, -216.68176f, -216.68176f},
    {2, 0.35f, 42.899998f, -856.38934f, -856.38934f},
    {2, 0.4f, -6.801069f, -1132.3663f, -1132.3663f},
    {2, 0.416667f, -26.424244f, -1213.1177f, -1213.1177f},
    {2, 0.433333f, -47.238323f, -1248.5437f, -1248.5437f},
    {2, 0.45f, -68.042366f, -1121.5836f, -1121.5836f},
    {2, 0.466667f, -84.62444f, -691.1536f, -691.1536f},
    {2, 0.483333f, -91.08082f, -87.94076f, -87.94076f},
    {2, 0.516667f, -77.706764f, 675.6911f, 675.6911f},
    {2, 0.533333f, -65.032745f, 794.5109f, 794.5109f},
    {2, 0.566667f, -37.285107f, 824.327f, 824.327f},
    {2, 0.6f, -10.870999f, 748.455f, 748.455f},
    {2, 0.666667f, 32.131477f, 538.3303f, 538.3303f},
    {2, 0.75f, 66.58791f, 298.7617f, 298.7617f},
    {2, 1.0f, 9e+01f, 0.0f, 0.0f},
};
static OpCurveKey lbl_8_data_8F8C[2] = {
    {2, 0.0f, 0.0f, 0.0f, 0.0f},
    {2, 1.0f, 0.0f, 0.0f, 0.0f},
};
static OpCurveKey lbl_8_data_8FB4[3] = {
    {2, 0.0f, 0.0f, 0.0f, 0.0f},
    {2, 0.580228f, 0.795051f, 1.0f, 1.0f},
    {2, 1.0f, 1.0f, 0.0f, 0.0f},
};
static OpCurveKey lbl_8_data_8FF0[3] = {
    {2, 0.0f, 0.5f, 0.0f, 0.0f},
    {2, 0.5f, 0.5f, 0.0f, 0.0f},
    {2, 1.0f, 0.5f, 0.0f, 0.0f},
};
static OpCurve lbl_8_data_902C[5] = {
    {17, lbl_8_data_8CF8},
    {16, lbl_8_data_8E4C},
    {2, lbl_8_data_8F8C},
    {3, lbl_8_data_8FB4},
    {3, lbl_8_data_8FF0},
};
static OpCurveKey lbl_8_data_9054[10] = {
    {2, 0.0f, -161.49538f, 0.0f, 0.0f},
    {2, 0.2f, -155.60663f, 82.429054f, 82.429054f},
    {2, 0.266667f, -147.56592f, 173.49886f, 173.49886f},
    {2, 0.316667f, -135.70575f, 318.16455f, 318.16455f},
    {2, 0.383333f, -105.47284f, 594.67554f, 594.67554f},
    {2, 0.483333f, -26.658165f, 961.6803f, 961.6803f},
    {2, 0.516667f, 6.137211f, 943.4238f, 943.4238f},
    {2, 0.583333f, 60.092823f, 688.85876f, 688.85876f},
    {2, 0.716667f, 126.328926f, 330.98026f, 330.98026f},
    {2, 1.0f, 160.1824f, 0.0f, 0.0f},
};
static OpCurveKey lbl_8_data_911C[9] = {
    {2, 0.0f, 90.093445f, 0.0f, 0.0f},
    {2, 0.216667f, 73.16291f, -205.13216f, -205.13216f},
    {2, 0.283333f, 56.18966f, -297.7627f, -297.7627f},
    {2, 0.4f, 23.881685f, -168.21928f, -168.21928f},
    {2, 0.483333f, 22.539864f, 153.79956f, 153.79956f},
    {2, 0.55f, 38.971466f, 281.70392f, 281.70392f},
    {2, 0.6f, 52.64627f, 257.01224f, 257.01224f},
    {2, 0.7f, 73.69887f, 162.1952f, 162.1952f},
    {2, 1.0f, 91.408676f, 0.0f, 0.0f},
};
static OpCurveKey lbl_8_data_91D0[2] = {
    {2, 0.0f, 0.0f, 0.0f, 0.0f},
    {2, 1.0f, 0.0f, 0.0f, 0.0f},
};
static OpCurveKey lbl_8_data_91F8[3] = {
    {2, 0.0f, 0.0f, 0.0f, 0.0f},
    {2, 0.649339f, 0.858503f, 1.0f, 1.0f},
    {2, 1.0f, 1.0f, 0.0f, 0.0f},
};
static OpCurveKey lbl_8_data_9234[3] = {
    {2, 0.0f, 0.5f, 0.0f, 0.0f},
    {2, 0.5f, 0.5f, 0.0f, 0.0f},
    {2, 1.0f, 0.5f, 0.0f, 0.0f},
};
static OpCurve lbl_8_data_9270[5] = {
    {10, lbl_8_data_9054},
    {9, lbl_8_data_911C},
    {2, lbl_8_data_91D0},
    {3, lbl_8_data_91F8},
    {3, lbl_8_data_9234},
};
static OpCurveKey lbl_8_data_9298[15] = {
    {2, 0.0f, -71.0f, 0.0f, 0.0f},
    {2, 0.216667f, -88.80731f, -272.35635f, -272.35635f},
    {2, 0.283333f, -113.4f, -470.6827f, -470.6827f},
    {2, 0.316667f, -130.77267f, -567.2658f, -567.2658f},
    {2, 0.35f, -150.88936f, -620.15173f, -620.15173f},
    {2, 0.383333f, -170.8685f, -510.8762f, -510.8762f},
    {2, 0.416667f, -181.87267f, -47.468266f, -47.468266f},
    {2, 0.45f, -169.95003f, 908.45355f, 908.45355f},
    {2, 0.466667f, -149.58589f, 1516.7302f, 1516.7302f},
    {2, 0.5f, -85.02881f, 1999.0741f, 1999.0741f},
    {2, 0.516667f, -52.756557f, 1788.7354f, 1788.7354f},
    {2, 0.566667f, 18.222612f, 1146.8055f, 1146.8055f},
    {2, 0.633333f, 79.23173f, 728.847f, 728.847f},
    {2, 0.766667f, 141.97197f, 262.5364f, 262.5364f},
    {2, 1.0f, 160.00002f, 0.0f, 0.0f},
};
static OpCurveKey lbl_8_data_93C4[17] = {
    {2, 0.0f, 9e+01f, 0.0f, 0.0f},
    {2, 0.216667f, 76.83815f, -203.32216f, -203.32216f},
    {2, 0.316667f, 43.453022f, -502.0282f, -502.0282f},
    {2, 0.383333f, -2.396483f, -935.5528f, -935.5528f},
    {2, 0.416667f, -38.627026f, -1217.5443f, -1217.5443f},
    {2, 0.433333f, -59.84807f, -1281.3187f, -1281.3187f},
    {2, 0.45f, -81.33765f, -1186.1992f, -1186.1992f},
    {2, 0.466667f, -99.38804f, -805.1299f, -805.1299f},
    {2, 0.483333f, -108.17531f, -185.60052f, -185.60052f},
    {2, 0.5f, -105.57472f, 402.07812f, 402.07812f},
    {2, 0.516667f, -94.772705f, 758.0333f, 758.0333f},
    {2, 0.533333f, -80.30692f, 908.2088f, 908.2088f},
    {2, 0.55f, -64.499054f, 949.7517f, 949.7517f},
    {2, 0.583333f, -33.362717f, 891.8599f, 891.8599f},
    {2, 0.65f, 18.374249f, 652.30133f, 652.30133f},
    {2, 0.716667f, 53.875824f, 419.70862f, 419.70862f},
    {2, 1.0f, 9e+01f, 0.0f, 0.0f},
};
static OpCurveKey lbl_8_data_9518[2] = {
    {2, 0.0f, 0.0f, 0.0f, 0.0f},
    {2, 1.0f, 0.0f, 0.0f, 0.0f},
};
static OpCurveKey lbl_8_data_9540[3] = {
    {2, 0.0f, 0.0f, 0.0f, 0.0f},
    {2, 0.5f, 0.717514f, 1.33686f, 1.33686f},
    {2, 1.0f, 1.0f, 0.0f, 0.0f},
};
static OpCurveKey lbl_8_data_957C[3] = {
    {2, 0.0f, 0.5f, 0.0f, 0.0f},
    {2, 0.5f, 0.5f, 0.0f, 0.0f},
    {2, 1.0f, 0.5f, 0.0f, 0.0f},
};
static OpCurve lbl_8_data_95B8[5] = {
    {15, lbl_8_data_9298},
    {17, lbl_8_data_93C4},
    {2, lbl_8_data_9518},
    {3, lbl_8_data_9540},
    {3, lbl_8_data_957C},
};

/* The card pages of the attract sequence: handler, length and duration of each page. */
static void (*lbl_8_data_95E0[11])(void) = {
    fn_8_9B44,
    fn_8_9FB4,
    fn_8_A3A4,
    fn_8_A954,
    fn_8_ABBC,
    fn_8_BAEC,
    fn_8_ADF4,
    fn_8_B138,
    fn_8_BC04,
    fn_8_B380,
    fn_8_B840,
};
static s32 lbl_8_data_960C[11] = {480, 480, 480, 480, 480, 30, 300, 300, 30, 480, 480};
static s32 lbl_8_data_9638[11] = {480, 480, 480, 480, 480, 30, 300, 300, 30, 480, 480};
static s32 lbl_8_data_9664 = 11;

/* Card page text: English, German, French, Spanish, Italian, Japanese. */
static char *lbl_8_data_96AC[6] = {"A total of 40 + alpha card variations.", "", "", "", "", "\203J\201[\203h\202\315\221S\225\224\202\305" "41\216\355\227\336+\203\277\201B\n"};
static char *lbl_8_data_9778[6] = {"You will get an original machine\nas you create the F-ZERO LICENSE CARD.", "", "", "", "", "/bcff8040/F-ZERO \203\211\203C\203Z\203\223\203X\203J\201[\203h/bcffffff/\202\360\215\354\220\254\202\267\202\351\202\306\n/bcffff00/\203I\203\212\203W\203i\203\213\203}\203V\203\223/bcffffff/\202\252\202\340\202\347\202\246\202\334\202\267\201B\n"};
static char *lbl_8_data_982C[6] = {"You will earn the Pilot Points by playing\nwith your F-ZERO LICENSE CARD.", "", "", "", "", "\203J\201[\203h\202\360\216g\202\301\202\304\203v\203\214\203C\202\267\202\351\202\306\n/bcff8040/\203p\203C\203\215\203b\203g\203|\203C\203\223\203g/bcffffff/\202\252\223\374\202\350\202\334\202\267\201B"};
static char *lbl_8_data_990C[6] = {"Collect and exchange the Pilot Points\nfor parts items to build\nyour own custom machine.", "", "", "", "", "\202\261\202\314\203|\203C\203\223\203g\202\360\217W\202\337\202\351\202\306/bcff8040/\203p\201[\203c\202\314\214\360\212\267/bcffffff/\202\252\202\305\202\253\202\334\202\267\201B\n\216\251\225\252\202\276\202\257\202\314\203}\203V\203\223\202\311\203J\203X\203^\203}\203C\203Y\202\265\202\304\202\255\202\276\202\263\202\242\201B"};
static char *lbl_8_data_99BC[6] = {"You can save other information like\npilot rank earnings and racing data.", "", "", "", "", "\202\261\202\314\221\274\202\311\202\340\203p\203C\203\215\203b\203g\203\211\203\223\203N\202\314\212l\223\276\202\342\n\203v\203\214\203C\203f\201[\203^\202\360\203Z\201[\203u\202\267\202\351\202\261\202\306\202\252\202\305\202\253\202\334\202\267\201B"};
static char *lbl_8_data_9AB8[6] = {"You will get your password\nby playing the Time Attack Mode\nwith your F-ZERO LICENSE CARD.", "", "", "", "", "F-ZERO\203\211\203C\203Z\203\223\203X\203J\201[\203h\202\360\216g\227p\202\265\202\304\n/bcff8040/\203^\203C\203\200\203A\203^\203b\203N\203\202\201[\203h/bcffffff/\202\360\203v\203\214\203C\202\267\202\351\202\306\n/bcffff00/\203p\203X\203\217\201[\203h/bcffffff/\202\252\225\\\216\246\202\263\202\352\202\334\202\267\201B"};
static char *lbl_8_data_9B8C[6] = {"Enter your password at the\nF-ZERO official website to join\nthe Internet Ranking!", "", "", "", "", "F-ZERO\214\366\216\256\203y\201[\203W\202\305\203p\203X\203\217\201[\203h\202\360\223\374\227\315\202\267\202\352\202\316\201A\n/bcff8040/\203C\203\223\203^\201[\203l\203b\203g\203\211\203\223\203L\203\223\203O/bcffffff/\202\311\216Q\211\301\202\305\202\253\202\334\202\267\201B"};
static char *lbl_8_data_9CA0[6] = {"You can exchange your F-ZERO GX data\nwith F-ZERO AX by using\nthe NINTENDO GAMECUBE Memory Card.", "", "", "", "", "/bcff8040/\203j\203\223\203e\203\223\203h\201[\203Q\201[\203\200\203L\203\205\201[\203u\227p\203\\\203t\203g\nF-ZERO GX/bcffffff/\202\314\203f\201[\203^\202\314\223\374\202\301\202\275\203\201\203\202\203\212\201[\203J\201[\203h\202\360\n\216g\227p\202\267\202\351\202\306\201A/bcffff00/F-ZERO AX/bcffffff/\202\306\n\230A\223\256\202\305\202\253\202\334\202\267\201B"};
static char *lbl_8_data_9E04[6] = {"You can load your F-ZERO GX machine data\nfrom your Memory Card and you can\nalso download the F-ZERO AX machine data\nto your Memory Card.", "", "", "", "", "\203\201\203\202\203\212\201[\203J\201[\203h\202\360\221}\223\374\202\267\202\351\202\306\201A/bcff8040/\203j\203\223\203e\203\223\203h\201[\n\203Q\201[\203\200\203L\203\205\201[\203u\227p\203\\\203t\203gF-ZERO GX/bcffffff/\202\314\n\203}\203V\203\223\203f\201[\203^\202\314\203\215\201[\203h\202\342/bcffff00/F-ZERO AX/bcffffff/\202\314\n\203X\203y\203V\203\203\203\213\203f\201[\203^\202\360\203_\203E\203\223\203\215\201[\203h\202\305\202\253\202\334\202\267\201B"};
static char *lbl_8_data_A01C[6] = {"Please make sure there is no foreign object in the\nslot, before you insert the Memory Card. Memory\nCards without F-ZERO GX game data can not be\nused. Do not touch the Memory Card during the game\nplay. It can damage the file. It is recommended to\nsave only the F-ZERO GX data in the Memory Card.", "", "", "", "", "/bc808080/\203\201\203\202\203\212\201[\203J\201[\203h\202\360\215\267\202\265\215\236\202\336\221O\202\311\203X\203\215\203b\203g\202\311\210\331\217\355\202\252\202\310\202\242\202\261\202\306\202\360\n\212m\224F\202\265\202\304\211\272\202\263\202\242\201B/bc5050a0/F-ZERO GX/bc808080/\210\310\212O\202\314\203f\201[\203^\202\360\n\223\374\202\352\202\310\202\242\202\305\216g\227p\202\267\202\351\202\261\202\306\202\360\220\204\217\247\202\265\202\334\202\267\201B\n\203v\203\214\203C\222\206\202\314\203J\201[\203h\202\314\224\262\202\253\215\267\202\265\202\315\201A\220\342\221\316\202\311\202\250\202\342\202\337\202\255\202\276\202\263\202\242\201B"};

void fn_8_9B44(void) {
    f32 first;
    s32 x;
    f32 t;
    f32 alpha;
    f32 f;
    f64 blend;
    if (lbl_8_bss_3CC == lbl_8_bss_3D0 - 1) {
        fn_1_A2D84(0xA9100100);
    }
    if (lbl_8_bss_3CC < 15.0) {
        t = 1.0 - (f32)lbl_8_bss_3CC / 15.0;
        x = 320.0f + (640.0f * t);
    } else if (lbl_8_bss_3CC > lbl_8_bss_3D0 - 15.0) {
        t = 1.0 - (f32)(lbl_8_bss_3D0 - lbl_8_bss_3CC) / 15.0;
        x = 320.0f - (640.0f * t);
    } else {
        t = 0.0f;
        x = 320;
    }
    alpha = (1.0f - t) * (1.0f - t);
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_49590(0.5f);
    fn_1_495C8(9);
    fn_1_496FC(x, 345.0f);
    fn_1_4954C(0.09f);
    fn_1_4955C(0.8333333f, 0.8333333f);
    fn_1_495A0(alpha);
    fn_1_4D0A0();
    fn_1_49738(fn_1_5233C);
    fn_1_49748(5.0f);
    fn_1_4AE0C(lbl_8_data_96AC[lbl_801A66B4]);
    fn_1_49738(0);
    {
        OpColor arg;
        OpColor color = {255, 255, 255, 0};
        color.a = 255.0f * alpha;
        arg = color;
        fn_1_4D0D4(&arg, 20.0f);
    }
    if (lbl_8_bss_3CC < lbl_8_bss_3D0 - 180) {
        alpha = (f32)lbl_8_bss_3CC / (lbl_8_bss_3D0 - 180);
        alpha = 2.0f * (1.0f - alpha);
        if (alpha > 1.0f) {
            alpha = 1.0f;
        }
        first = fn_1_9E14C(0.0f, lbl_8_data_95B8[0].count, lbl_8_data_95B8[0].keys);
        fn_1_9E14C(0.0f, lbl_8_data_95B8[1].count, lbl_8_data_95B8[1].keys);
        fn_1_9E14C(0.0f, lbl_8_data_95B8[2].count, lbl_8_data_95B8[2].keys);
        lbl_8_bss_2CC.x = fn_1_9E14C(alpha, lbl_8_data_95B8[0].count, lbl_8_data_95B8[0].keys);
        lbl_8_bss_2CC.y = fn_1_9E14C(alpha, lbl_8_data_95B8[1].count, lbl_8_data_95B8[1].keys);
        lbl_8_bss_2CC.z = fn_1_9E14C(alpha, lbl_8_data_95B8[2].count, lbl_8_data_95B8[2].keys);
        lbl_8_bss_2CC.scale = fn_1_9E14C(alpha, lbl_8_data_95B8[3].count, lbl_8_data_95B8[3].keys);
        blend = 0.85 * (lbl_8_bss_2CC.x - first);
        lbl_8_bss_2CC.x = first + blend;
    }
    lbl_8_bss_380.x = -160.0f;
    lbl_8_bss_380.y = 90.0f;
    if (lbl_8_bss_3CC > lbl_8_bss_3D0 - 60) {
        f = (lbl_8_bss_3D0 - lbl_8_bss_3CC) / 60.0f;
        lbl_8_bss_380.scale = f;
        lbl_8_bss_380.scale = f * f;
    } else if (lbl_8_bss_3CC < 60) {
        f = lbl_8_bss_3CC / 60.0f;
        lbl_8_bss_380.scale = f;
        lbl_8_bss_380.scale = f * f;
    } else {
        lbl_8_bss_380.scale = 1.0f;
    }
    lbl_8_bss_3BC = 0;
    if (lbl_8_bss_3CC < lbl_8_bss_3D0 - 90 && lbl_8_bss_3CC > lbl_8_bss_3D0 - 180 &&
        lbl_8_bss_3CC % 30 > 10) {
        lbl_8_bss_3BC = 1;
    }
}

void fn_8_9FB4(void) {
    s32 x;
    s32 end;
    s32 cnt;
    f32 t;
    f32 sq;
    f32 base;
    f64 d;

    cnt = lbl_8_bss_3CC;
    if (cnt < 15.0) {
        t = 1.0 - (f32)cnt / 15.0;
        x = 320.0f + (640.0f * t);
    } else {
        end = lbl_8_bss_3D0;
        if (cnt > end - 15.0) {
            t = 1.0 - (f32)(end - cnt) / 15.0;
            x = 320.0f - (640.0f * t);
        } else {
            t = 0.0f;
            x = 320;
        }
    }
    sq = (1.0f - t) * (1.0f - t);
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_49590(0.5f);
    fn_1_495C8(9);
    fn_1_496FC(x, 345.0f);
    fn_1_4954C(0.09f);
    fn_1_4955C(0.8333333f, 0.8333333f);
    fn_1_495A0(sq);
    fn_1_4D0A0();
    fn_1_49738(fn_1_5233C);
    fn_1_49748(5.0f);
    fn_1_4AE0C(lbl_8_data_9778[lbl_801A66B4]);
    fn_1_49738(0);
    {
        OpColor arg;
        OpColor color = { 0xFF, 0xFF, 0xFF, 0x00 };
        color.a = 255.0f * sq;
        arg = color;
        fn_1_4D0D4(&arg, 20.0f);
    }
    {
        s32 duration;
        if (lbl_8_bss_3CC > lbl_8_bss_3D0 - 30) {
            lbl_8_bss_2CC.x = 112.0f - 272.0f * (lbl_8_bss_3D0 - lbl_8_bss_3CC) / 30.0f;
            lbl_8_bss_2CC.y = 90.0f;
        } else {
            lbl_8_bss_2CC.x = -160.0f;
            lbl_8_bss_2CC.y = 90.0f;
        }
        lbl_8_bss_2CC.angle = 0;
        lbl_8_bss_344.angle = lbl_801A66A0 << 9;
        duration = lbl_8_bss_3D0 - 90;
        if (lbl_8_bss_3CC < duration) {
            t = (f32)lbl_8_bss_3CC / duration;
            t = 2.0f * (1.0f - t);
            if (t > 1.0f) {
                t = 1.0f;
            }
            base = fn_1_9E14C(0.0f, lbl_8_data_9270[0].count, lbl_8_data_9270[0].keys);
            fn_1_9E14C(0.0f, lbl_8_data_9270[1].count, lbl_8_data_9270[1].keys);
            fn_1_9E14C(0.0f, lbl_8_data_9270[2].count, lbl_8_data_9270[2].keys);
            lbl_8_bss_344.x = fn_1_9E14C(t, lbl_8_data_9270[0].count, lbl_8_data_9270[0].keys);
            lbl_8_bss_344.y = fn_1_9E14C(t, lbl_8_data_9270[1].count, lbl_8_data_9270[1].keys);
            lbl_8_bss_344.z = fn_1_9E14C(t, lbl_8_data_9270[2].count, lbl_8_data_9270[2].keys);
            lbl_8_bss_344.y -= 70.0f;
            lbl_8_bss_344.scale = fn_1_9E14C(t, lbl_8_data_9270[3].count, lbl_8_data_9270[3].keys);
            d = 0.85 * (lbl_8_bss_344.x - base);
            lbl_8_bss_344.x = base + d;
        }
    }
}

void fn_8_A3A4(void) {
    s32 pos;
    f32 t;
    f32 u;
    f32 lab_t0;

    if (lbl_8_bss_3CC < 15.0) {
        t = 1.0 - (f32)lbl_8_bss_3CC / 15.0;
        pos = 320.0f + 640.0f * t;
    } else if (lbl_8_bss_3CC > lbl_8_bss_3D0 - 15.0) {
        t = 1.0 - (f32)(lbl_8_bss_3D0 - lbl_8_bss_3CC) / 15.0;
        pos = 320.0f - 640.0f * t;
    } else {
        t = 0.0f;
        pos = 0x140;
    }
    u = 1.0f - t;
    t = u * u;
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_49590(0.5f);
    fn_1_495C8(9);
    fn_1_496FC(pos, 345.0f);
    fn_1_4954C(0.0900000036f);
    fn_1_4955C(0.833333313f, 0.833333313f);
    fn_1_495A0(t);
    fn_1_4D0A0();
    fn_1_49738(fn_1_5233C);
    fn_1_49748(5.0f);
    fn_1_4AE0C(lbl_8_data_982C[lbl_801A66B4]);
    fn_1_49738(0);
    {
        OpColor arg;
        OpColor color = { 0xFF, 0xFF, 0xFF, 0x00 };
        color.a = 255.0f * t;
        arg = color;
        fn_1_4D0D4(&arg, 20.0f);
    }
    fn_1_49410();
    fn_1_494DC(5);
    fn_1_495B0(0x80000000);
    fn_1_49738(fn_8_CC2C);
    fn_1_49748(5.0f);
    fn_1_49590(0.5f);
    fn_1_495C8(9);
    fn_1_496FC(pos, 345.0f);
    fn_1_4954C(0.0900000036f);
    fn_1_4955C(1.0f, 1.11111116f);
    {
        OpColor red = { 0xFF, 0x40, 0x40, 0xFF };
        fn_1_49514(&red);
    }
    if (lbl_8_bss_3CC <= lbl_8_bss_3D0 && lbl_8_bss_3CC > lbl_8_bss_3D0 * 2 / 3) {
        t = (f32)(lbl_8_bss_3CC - lbl_8_bss_3D0 * 2 / 3) / (lbl_8_bss_3D0 / 3);
        fn_1_495A0(lbl_8006D0B4(t));
        fn_1_496FC(160.0f, 150.0f - 60.0f * (1.0f - t) * (1.0f - t));
        fn_1_4AE0C("1000PTS");
    }
    if (lbl_8_bss_3CC <= lbl_8_bss_3D0 * 5 / 6 && lbl_8_bss_3CC > lbl_8_bss_3D0 * 3 / 6) {
        t = (f32)(lbl_8_bss_3CC - lbl_8_bss_3D0 * 3 / 6) / (lbl_8_bss_3D0 / 3);
        lab_t0 = lbl_8006D0B4(t);
        fn_1_495A0(lab_t0);
        fn_1_496FC(160.0f, 150.0f - 60.0f * (1.0f - t) * (1.0f - t));
        fn_1_4AE0C("2000PTS");
    }
    if (lbl_8_bss_3CC <= lbl_8_bss_3D0 * 2 / 3 && lbl_8_bss_3CC > lbl_8_bss_3D0 / 3) {
        t = (f32)(lbl_8_bss_3CC - lbl_8_bss_3D0 / 3) / (lbl_8_bss_3D0 / 3);
        fn_1_495A0(lbl_8006D0B4(t));
        fn_1_496FC(160.0f, 150.0f - 60.0f * (1.0f - t) * (1.0f - t));
        fn_1_4AE0C("4000PTS");
    }
    if (lbl_8_bss_3CC <= lbl_8_bss_3D0 * 3 / 6 && lbl_8_bss_3CC > lbl_8_bss_3D0 / 6) {
        t = (f32)(lbl_8_bss_3CC - lbl_8_bss_3D0 / 6) / (lbl_8_bss_3D0 / 3);
        fn_1_495A0(lbl_8006D0B4(t));
        fn_1_496FC(160.0f, 150.0f - 60.0f * (1.0f - t) * (1.0f - t));
        fn_1_4AE0C("8000PTS");
    }
    lbl_8_bss_2CC.angle = 0;
    lbl_8_bss_344.angle = lbl_801A66A0 << 9;
}

void fn_8_A954(void) {
    s32 position;
    f32 t;
    f32 opacity;
    if (lbl_8_bss_3CC < 15.0) {
        t = 1.0 - (f32)lbl_8_bss_3CC / 15.0;
        position = 320.0f + 640.0f * t;
    } else if (lbl_8_bss_3CC > lbl_8_bss_3D0 - 15.0) {
        t = 1.0 - (f32)(lbl_8_bss_3D0 - lbl_8_bss_3CC) / 15.0;
        position = 320.0f - 640.0f * t;
    } else {
        t = 0.0f;
        position = 320;
    }
    t = 1.0f - t;
    opacity = t * t;
    fn_1_49410();
    fn_1_495B0(0x8000u << 16);
    fn_1_49590(0.5f);
    fn_1_495C8(9);
    fn_1_496FC(position, 345.0f);
    fn_1_4954C(0.0900000036f);
    fn_1_4955C(0.833333313f, 0.833333313f);
    fn_1_495A0(opacity);
    fn_1_4D0A0();
    fn_1_49738(fn_1_5233C);
    fn_1_49748(5.0f);
    fn_1_4AE0C(lbl_8_data_990C[lbl_801A66B4]);
    fn_1_49738(0);
    {
        OpColor copy;
        OpColor color = { 0xFF, 0xFF, 0xFF, 0x00 };
        color.a = 255.0f * opacity;
        copy = color;
        fn_1_4D0D4(&copy, 20.0f);
    }
    if (lbl_8_bss_3CC == lbl_8_bss_3D0 / 2 + 60) {
        lbl_8_bss_3C8 = 120;
        lbl_8_bss_3C4 = 1;
    }
    lbl_8_bss_2CC.angle = 0;
    lbl_8_bss_344.angle = lbl_801A66A0 << 9;
}

void fn_8_ABBC(void) {
    s32 x;
    f32 t;
    f32 alpha;
    if (lbl_8_bss_3CC < 15.0) {
        t = 1.0 - (f32)lbl_8_bss_3CC / 15.0;
        x = 320.0f + (640.0f * t);
    } else if (lbl_8_bss_3CC > lbl_8_bss_3D0 - 15.0) {
        t = 1.0 - (f32)(lbl_8_bss_3D0 - lbl_8_bss_3CC) / 15.0;
        x = 320.0f - (640.0f * t);
    } else {
        t = 0.0f;
        x = 320;
    }
    alpha = (1.0f - t) * (1.0f - t);
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_49590(0.5f);
    fn_1_495C8(9);
    fn_1_496FC(x, 345.0f);
    fn_1_4954C(0.09f);
    fn_1_4955C(0.8333333f, 0.8333333f);
    fn_1_495A0(alpha);
    fn_1_4D0A0();
    fn_1_49738(fn_1_5233C);
    fn_1_49748(5.0f);
    fn_1_4AE0C(lbl_8_data_99BC[lbl_801A66B4]);
    fn_1_49738(0);
    {
        OpColor color2;
        OpColor color = { 255, 255, 255, 0 };
        color.a = 255.0f * alpha;
        color2 = color;
        fn_1_4D0D4(&color2, 20.0f);
    }
    lbl_8_bss_2CC.angle = 0;
    lbl_8_bss_344.angle = lbl_801A66A0 << 9;
}

void fn_8_ADF4(void) {
    s32 cb;
    f32 t;
    f32 alpha;
    f32 inv;
    OpColor color2;
    s32 ca;
    s32 x;
    if (lbl_8_bss_3CC == lbl_8_bss_3D0 - 1) {
        fn_1_A2D84(0xA9121600);
    }
    if (lbl_8_bss_3CC < 15.0) {
        t = (1.0 - (f32)lbl_8_bss_3CC / 15.0);
        x = 320.0f + (640.0f * t);
    } else if (lbl_8_bss_3CC > lbl_8_bss_3D0 - 15.0) {
        t = (1.0 - (f32)(lbl_8_bss_3D0 - lbl_8_bss_3CC) / 15.0);
        x = 320.0f - (640.0f * t);
    } else {
        t = 0.0f;
        x = 320;
    }
    alpha = (1.0f - t) * (1.0f - t);
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_49590(0.5f);
    fn_1_495C8(9);
    fn_1_496FC(x, 345.0f);
    fn_1_4954C(0.09f);
    fn_1_4955C(0.8333333134651184f, 0.8333333134651184f);
    fn_1_495A0(alpha);
    fn_1_4D0A0();
    fn_1_49738(fn_1_5233C);
    fn_1_49748(5.0f);
    fn_1_4AE0C(lbl_8_data_9AB8[lbl_801A66B4]);
    fn_1_49738(0);
    {
        OpColor color = { 0xFF, 0xFF, 0xFF, 0x00 };
        color.a = 255.0f * alpha;
        color2 = color;
        fn_1_4D0D4(&color2, 20.0f);
    }
    lbl_8_bss_380.scale = 0.0f;
    lbl_8_bss_344.scale = 0.0f;
    lbl_8_bss_308.scale = 0.0f;
    lbl_8_bss_2CC.scale = 1.0f;
    lbl_8_bss_2CC.x = 0.0f;
    lbl_8_bss_2CC.y = 90.0f;
    if (lbl_8_bss_3CC > lbl_8_bss_3D0 - 30) {
        alpha = (lbl_8_bss_3D0 - lbl_8_bss_3CC) / 30.0f;
        inv = 1.0f - alpha;
        alpha = alpha * alpha;
        alpha = alpha * alpha;
        ca = (100.0f * inv);
        fn_8_C9A8(ca, ca, alpha);
        cb = (-100.0f * inv);
        fn_8_C9A8(ca, cb, alpha);
        fn_8_C9A8(cb, ca, alpha);
        fn_8_C9A8(cb, cb, alpha);
    } else {
        fn_8_C9A8(0, 0, 1.0f);
    }
}

static inline void op_place_sprite(OpSprite *sprite, f32 scale, f32 x, f32 y) {
    sprite->scale = scale;
    sprite->x = x;
    sprite->y = y;
}

void fn_8_B138(void) {
    s32 current;
    s32 limit;
    s32 target;
    f32 blend;
    f32 alpha;

    current = lbl_8_bss_3CC;
    if (current < 15.0) {
        blend = 1.0 - ((f32)current / 15.0);
        target = (640.0f * blend) + 320.0f;
    } else {
        limit = lbl_8_bss_3D0;
        if (current > (limit - 15.0)) {
            blend = 1.0 - ((f32)(limit - current) / 15.0);
            target = 320.0f - (blend * 640.0f);
        } else {
            blend = 0.0f;
            target = 0x140;
        }
    }
    {
        f32 d = 1.0f - blend;
        alpha = d * d;
    }
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_49590(0.5f);
    fn_1_495C8(9);
    fn_1_496FC(target, 345.0f);
    fn_1_4954C(0.0900000036f);
    fn_1_4955C(0.833333313f, 0.833333313f);
    fn_1_495A0(alpha);
    fn_1_4D0A0();
    fn_1_49738(fn_1_5233C);
    fn_1_49748(5.0f);
    fn_1_4AE0C(lbl_8_data_9B8C[lbl_801A66B4]);
    fn_1_49738(0);
    {
        OpColor copy;
        OpColor color = { 0xFF, 0xFF, 0xFF, 0x00 };
        color.a = 255.0f * alpha;
        copy = color;
        fn_1_4D0D4(&copy, 20.0f);
    }
    op_place_sprite(&lbl_8_bss_2CC, 1.0f, 0.0f, 90.0f);
    fn_8_C9A8(0, 0, 1.0f);
}

static inline void op_update_banner(OpSprite *banner) {
#define dur lbl_8_bss_3D0
#define timer lbl_8_bss_3CC
    f32 t;
    banner->x = -160.0f;
    banner->y = 90.0f;
    if (timer > dur - 60) {
        t = (dur - timer) / 60.0f;
        banner->scale = t;
        banner->scale = t * t;
    } else {
        banner->scale = 1.0f;
    }
    lbl_8_bss_3C0 = 0;
    if (timer < dur - 90 && timer > dur - 180 && timer % 30 > 10) {
        lbl_8_bss_3C0 = 1;
    }
}


#undef dur
#undef timer

void fn_8_B380(void) {

    s32 dur;
    OpSprite *logo;
    OpSprite *banner;
    OpCurve *curves;
    OpCurve *curvesY;
    OpCurve *curvesZ;
    s32 x;
    f32 ratio;
    f32 scale;
#define fade scale
    f32 base;
    f32 t;
    f64 delta;
    s32 timer;

    if (lbl_8_bss_3CC == lbl_8_bss_3D0 - 1) {
        fn_1_A2D84(0xA9121000);
    }

    if (lbl_8_bss_3CC < 15.0) {
        ratio = 1.0 - (f32)lbl_8_bss_3CC / 15.0;
        x = 320.0f + (640.0f * ratio);
    } else if (lbl_8_bss_3CC > lbl_8_bss_3D0 - 15.0) {
        ratio = 1.0 - (f32)(lbl_8_bss_3D0 - lbl_8_bss_3CC) / 15.0;
        x = 320.0f - (640.0f * ratio);
    } else {
        ratio = 0.0f;
        x = 320;
    }
    fade = (1.0f - ratio) * (1.0f - ratio);

    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_49590(0.5f);
    fn_1_495C8(9);
    fn_1_496FC(x, 345.0f);
    fn_1_4954C(0.09f);
    fn_1_4955C(0.8333333f, 0.8333333f);
    fn_1_495A0(fade);
    fn_1_49738(fn_1_5233C);
    fn_1_49748(5.0f);
    fn_1_4AE0C(lbl_8_data_9CA0[lbl_801A66B4]);
    fn_1_49738(0);

{
    OpColor color = { 0xFF, 0xFF, 0xFF, 0xFF };
    color.a = 255.0f * fade;
    fn_1_53B14(&color, x, 345.0f, 541.0f, 100.0f, 0.11f);
}

    if (lbl_8_bss_3CC < lbl_8_bss_3D0 - 180) {
        scale = (f32)lbl_8_bss_3CC / (lbl_8_bss_3D0 - 180);
        scale = 2.0f * (1.0f - scale);
        if (scale > 1.0f) {
            scale = 1.0f;
        }
        curves = (OpCurve *)(u8 *)lbl_8_data_902C;
        base = fn_1_9E14C(0.0f, lbl_8_data_902C[0].count, curves[0].keys);
        curvesY = (OpCurve *)(u8 *)lbl_8_data_902C;
        fn_1_9E14C(0.0f, curvesY[1].count, curvesY[1].keys);
        curvesZ = (OpCurve *)(u8 *)lbl_8_data_902C;
        fn_1_9E14C(0.0f, curvesZ[2].count, curvesZ[2].keys);
        t = fn_1_9E14C(scale, lbl_8_data_902C[0].count, ((OpCurve *)(u8 *)lbl_8_data_902C)[0].keys);
        logo = &lbl_8_bss_308;
        logo->x = t;
        logo->y = fn_1_9E14C(scale, curvesY[1].count, curvesY[1].keys);
        logo->z = fn_1_9E14C(scale, curvesZ[2].count, curvesZ[2].keys);
        logo->scale = fn_1_9E14C(scale, curvesZ[3].count, curvesZ[3].keys);
        delta = 0.85 * (logo->x - base);
        t = 20.0f * scale;
        logo->x = base + delta;
        logo->y = logo->y + t;
    }

    op_update_banner(&lbl_8_bss_380);

    fn_1_49410();
    if (lbl_801A66B4 == 5) {
        fn_1_4955C(0.48f, 0.48f);
    } else {
        fn_1_4955C(0.44f, 0.44f);
    }
    fn_1_495C8(18);
    fn_1_495B0(0x80000000);
    fn_1_49590(0.5f);
    fn_1_496FC(591.0f, 289.0f);
    fn_1_4AE0C(lbl_8_data_A01C[lbl_801A66B4]);
}


void fn_8_B840(void) {
    f32 t;
    f32 opacity;
    s32 frame = lbl_8_bss_3CC;
    s32 x;
    if (frame < 15.0) {
        t = 1.0 - (f32)frame / 15.0;
        x = 320.0f + (640.0f * t);
    } else if (frame > lbl_8_bss_3D0 - 15.0) {
        t = 1.0 - (f32)(lbl_8_bss_3D0 - frame) / 15.0;
        x = 320.0f - (640.0f * t);
    } else {
        t = 0.0f;
        x = 320;
    }
    t = 1.0f - t;
    opacity = t * t;
    fn_1_49410();
    fn_1_495B0(1U << 31);
    fn_1_49590(0.5f);
    fn_1_495C8(9);
    fn_1_496FC(x, 345.0f);
    fn_1_4954C(0.09f);
    fn_1_4955C(0.8333333134651184f, 0.8333333134651184f);
    fn_1_495A0(opacity);
    fn_1_49738(fn_1_5233C);
    fn_1_49748(5.0f);
    fn_1_4AE0C(lbl_8_data_9E04[lbl_801A66B4]);
    fn_1_49738(0);
    {
        OpColor color = {255, 255, 255, 255};
        color.a = 255.0f * opacity;
        fn_1_53B14(&color, x, 345.0f, 541.0f, 100.0f, 0.11f);
    }
    fn_1_49410();
    if ((lbl_801A66B4) == 5) {
        fn_1_4955C(0.48f, 0.48f);
    } else {
        fn_1_4955C(0.44f, 0.44f);
    }
    fn_1_495C8(18);
    fn_1_495B0(1U << 31);
    fn_1_49590(0.5f);
    fn_1_496FC(591.0f, 289.0f);
    fn_1_4AE0C(lbl_8_data_A01C[lbl_801A66B4]);
}

void fn_8_BAEC(void) {
    if (lbl_8_bss_3CC == lbl_8_bss_3D0 / 2) {
        fn_80008BEC(&lbl_8_bss_2CC, 0, sizeof(OpSprite));
        fn_80008BEC(&lbl_8_bss_308, 0, sizeof(OpSprite));
        fn_80008BEC(&lbl_8_bss_344, 0, sizeof(OpSprite));
        fn_80008BEC(&lbl_8_bss_380, 0, sizeof(OpSprite));
        fn_1_5370(1, 0);
    }
    lbl_8_bss_344.angle = lbl_801A66A0 * 512;
    fn_8006CE1C(1.0f - (f32)PPC_FABS((f32)(lbl_8_bss_3D0 / 2 - lbl_8_bss_3CC)) / (lbl_8_bss_3D0 / 2));
}

void fn_8_BC04(void) {
    if (lbl_8_bss_3CC == lbl_8_bss_3D0 / 2) {
        fn_80008BEC(&lbl_8_bss_2CC, 0, sizeof(OpSprite));
        fn_80008BEC(&lbl_8_bss_308, 0, sizeof(OpSprite));
        fn_80008BEC(&lbl_8_bss_344, 0, sizeof(OpSprite));
        fn_80008BEC(&lbl_8_bss_380, 0, sizeof(OpSprite));
        fn_1_5370(1, 0);
    }
    fn_8006CE1C(1.0f - (f32)PPC_FABS((f32)(lbl_8_bss_3CC - lbl_8_bss_3D0 / 2)) / (lbl_8_bss_3D0 / 2));
}

#pragma opt_propagation off
void fn_8_BD08(void) {
    u8 buf[0x14B8];
    OpFontPacket pkt;
    s32 *durs;
    s32 *lens;
    s32 frame;
    s32 count;
    s32 i;
    s32 sum;
    s32 idx;

    fn_1_3EF14(buf);
    pkt = lbl_1_rodata_26F8;
    pkt.unk_0 = 0x12;
    {
        static const OpColor clear = { 0x00, 0x00, 0x00, 0x00 };
        pkt.unk_38 = clear;
    }
    pkt.unk_2C = 0.5f;
    pkt.unk_30 = 6;
    pkt.unk_4 = 320.0f;
    pkt.unk_8 = 0.0f;
    pkt.unk_14 = 6.5f;
    pkt.unk_10 = 81.25f;
    fn_1_4F734(&pkt);
    fn_1_49410();
    fn_1_494DC(5);
    fn_1_495B0(0x80000000);
    fn_1_49738(fn_8_CC2C);
    fn_1_49748(5.0f);
    fn_1_49590(0.5f);
    fn_1_495C8(1);
    fn_1_496FC(320.0f, 26.0f);
    fn_1_4954C(0.09f);
    fn_1_4955C(1.1111112f, 1.1111112f);
    if (lbl_8_bss_2C8 < 0x96F) {
        fn_1_4CF3C("F-ZERO LICENSE CARD", 620.0f);
    } else if (lbl_8_bss_2C8 < 0xBE5) {
        fn_1_4CF3C("INTERNET RANKING", 620.0f);
    } else if (lbl_8_bss_2C8 < 0xFB4) {
        fn_1_4CF3C("NINTENDO GAMECUBE MEMORY CARD", 620.0f);
    }
    if (fn_1_3F038() != 0) {
        lbl_1_bss_96A = 0xA3;
        return;
    }
    if (lbl_8_bss_2C8 > 3 && lbl_8_bss_2A8 == 0) {
        fn_1_A1588(*lbl_1_bss_6EAD0, 0x34);
        lbl_8_bss_2A8 = 1;
    }
    count = lbl_8_data_9664;
    durs = lbl_8_data_9638;
    lens = lbl_8_data_960C;
    frame = lbl_8_bss_2C8;
    sum = 0;
    for (i = 0; i < count; i++) {
        if (sum == frame) {
            lbl_8_bss_3DC = i;
            lbl_8_bss_3CC = lbl_8_bss_3D0 = *durs;
        }
        sum += *lens;
        durs++;
        lens++;
    }
    if (lbl_8_bss_3CC <= 0) {
        lbl_8_bss_3CC = 0;
        lbl_8_bss_3D0 = 0;
        lbl_8_bss_3DC = -1;
    }
    lbl_8_bss_344.angle = lbl_8_bss_2CC.angle = lbl_8_bss_308.angle = lbl_801A66A0 << 9;
    if (lbl_8_bss_3CC > 0) {
        lbl_8_bss_3CC--;
        idx = lbl_8_bss_3DC;
        if (idx >= 0 && idx < count) {
            lbl_8_data_95E0[idx]();
        }
    }
    if (lbl_8_bss_2C8 == 0xFB4) {
        lbl_8_bss_2C8 = 59940;
    }
    if (lbl_8_bss_2C8 >= 59940) {
        if (lbl_8_bss_2C4 != 0) {
            fn_8006CE1C(1.0f);
        } else {
            fn_8006CE1C((lbl_8_bss_2C8 - 59940) / 60.0f);
        }
    }
    if (lbl_8_bss_2C8 > 60000) {
        fn_8006CE1C(1.0f);
        fn_1_3F894();
    }
    lbl_8_bss_2C8++;
}
#pragma opt_propagation reset

static inline void op_draw_part(OpSprite *part, void *model, f32 k, f32 scale) {
    fn_1_56000(1, 7, 1);
    lbl_8006D758();
    lbl_8006E0B4(part->x * k, (part->y - 30.0f) * k, -0.01f);
    mathutil_mtxA_rotate_y(part->angle);
    lbl_8006E14C(scale * part->scale);
    fn_80072558();
    fn_1_556B8(model);
    fn_1_56000(1, 3, 1);
}

static inline void op_draw_emblem(OpSprite *part, void *model, f32 k, void **a, void **b) {
    lbl_8006D758();
    lbl_8006E0B4(part->x * k, (part->y - 30.0f) * k, -0.01f);
    mathutil_mtxA_rotate_x(0x1000);
    mathutil_mtxA_rotate_y(part->angle);
    lbl_8006E14C(0.001f * part->scale);
    fn_80072558();
    fn_1_14DE80(model, a, b, 1, 1.0f);
    lbl_8006DAEC();
    fn_1_14E054(model, *a, 1, 1.0f);
    lbl_8006DBE4();
    fn_1_14E198(model, *b, 1, 1.0f);
    lbl_8006DC20();
}

static inline void op_draw_band(void *model, f32 x, f32 y, f32 k) {
    lbl_8006D758();
    lbl_8006E0B4(x * k, y * k, -0.009f);
    lbl_8006E14C(1.5e-5f);
    fn_80072558();
    fn_1_5621C(1.0f, 1.0f, 0.0f, 1.0f);
    fn_1_556B8(model);
    fn_1_5621C(1.0f, 1.0f, 1.0f, 1.0f);
}

#pragma opt_dead_assignments off
void fn_8_C038(void) {
    f32 c;
    f32 sc;
    OpView camera;
    f32 ortho[4][4];
    f32 projection[7];
    void *shadow;
    void *glow;
    void *emblem;
    void *ring0;
    void *ring1;
    void *band;
    void *logo;
    f32 a;
    f32 b;
    f32 k;
    s32 n;
    f32 t;
    shadow = 0;
    glow = 0;
    c = lbl_1_data_1E5C0.v[3];
    a = c;
    a *= 0.7f;
    sc = 0.7f;
    b = lbl_1_data_1E5C0.v[4] * sc;
    camera = lbl_1_data_1E5C0;
    camera.v[3] = a - b;
    camera.v[4] = a + b;
    camera.v[5] = lbl_1_data_1E5C0.v[5];
    fn_1_F7870(&camera);
    if (lbl_801A66B4 == 5 && lbl_1_bss_38460.jp == 0) {
        return;
    }
    if (lbl_801A66B4 != 5 && lbl_1_bss_38460.en == 0) {
        return;
    }
    if (lbl_801A66B4 == 5) {
        ring0 = lbl_1_bss_38460.jp->models->e[8].model;
        ring1 = lbl_1_bss_38460.jp->models->e[10].model;
        logo = lbl_1_bss_38460.jp->models->e[7].model;
        band = lbl_1_bss_38460.jp->models->e[9].model;
    } else {
        ring0 = lbl_1_bss_38460.en->models->e[8].model;
        ring1 = lbl_1_bss_38460.en->models->e[10].model;
        logo = lbl_1_bss_38460.en->models->e[7].model;
        band = lbl_1_bss_38460.en->models->e[9].model;
    }
    GXGetProjectionv(projection);
    C_MTXOrtho(ortho, 0.0f, 448.0f, 0.0f, 640.0f, 0.0f, 100.0f);
    fn_800737E4(ortho, 1);
    lbl_8006D758();
    fn_80072558();
    {
        OpColor shade = { 0x00, 0x00, 0x00, 0x80 };
        fn_8_C7B0(&shade, -1.0f, 481.0f, -1.0f, 641.0f);
    }
#if VERSION == VERSION_JPN
    GXSetProjectionv(projection);
#else
    fn_80072270(projection);
#endif
    fn_1_A71CC();
    fn_1_A7024(45.0f, fn_1_A6FE8(), 0.001f, 100.0f);
    k = 0.01f / (240.0f / lbl_8006D21C(0x1000));
    if (logo != 0) {
        op_draw_part(&lbl_8_bss_380, logo, k, 1.5e-5f);
    }
    if (ring0 != 0) {
        op_draw_part(&lbl_8_bss_2CC, ring0, k, 6e-5f);
    }
    if (ring1 != 0) {
        op_draw_part(&lbl_8_bss_308, ring1, k, 5e-5f);
    }
    if (lbl_8_bss_3C4 != 0 && lbl_8_bss_3C8 <= 0) {
        emblem = lbl_8_bss_2BC;
    } else if (lbl_8_bss_3C4 != 0) {
        n = lbl_8_bss_3C8;
        t = (n - 60) / 30.0f;
        if (n > 90.0) {
            emblem = (n % 10 > 9) ? lbl_8_bss_2BC : lbl_8_bss_2B8;
        } else if (n > 60.0) {
            emblem = (n % 10 > 6) ? lbl_8_bss_2BC : lbl_8_bss_2B8;
        } else if (n > 30.0) {
            emblem = (n % 10 > 4) ? lbl_8_bss_2BC : lbl_8_bss_2B8;
        } else {
            emblem = (n % 10 > 1) ? lbl_8_bss_2BC : lbl_8_bss_2B8;
        }
        lbl_8_bss_3C8--;
    } else {
        emblem = lbl_8_bss_2B8;
    }
    if (emblem != 0) {
        fn_1_56000(1, 7, 1);
        op_draw_emblem(&lbl_8_bss_344, emblem, k, &shadow, &glow);
        fn_1_56000(1, 3, 1);
        op_draw_emblem(&lbl_8_bss_344, emblem, k, &shadow, &glow);
    }
    if (band != 0) {
        k = 0.009f / (240.0f / lbl_8006D21C(0x1000));
        fn_1_56000(1, 7, 1);
        if (lbl_8_bss_3C0 != 0) {
            op_draw_band(band, -177.0f, 108.0f, k);
        }
        if (lbl_8_bss_3BC != 0) {
            op_draw_band(band, -71.0f, 60.0f, k);
        }
        fn_1_56000(1, 3, 1);
    }
    fn_1_A722C();
}
#pragma opt_dead_assignments reset

/* Game code writes the pipe through a pointer, which can alias other memory: retail reloads
   the z constant for every vertex, which the named GXWGFifo object would let the compiler skip. */
#define GX_PIPE (*(volatile PPCWGPipe *)GX_FIFO_BASE)  /* volatile: hardware port */
#define GXPosition3f32(x, y, z) (GX_PIPE.f32 = (x), GX_PIPE.f32 = (y), GX_PIPE.f32 = (z))

void fn_8_C7B0(OpColor *color, f32 top, f32 bottom, f32 left, f32 right) {
    OpColor c;
    fn_80074918(1, 7, 1);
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
    c = *color;
    GXSetTevColor(1, &c);
    GXBegin(128, 7, 4);
    GXPosition3f32(left, top, -1.0f);
    GXPosition3f32(right, top, -1.0f);
    GXPosition3f32(right, bottom, -1.0f);
    GXPosition3f32(left, bottom, -1.0f);
    fn_80074918(1, 3, 1);
}

void fn_8_C9A8(s32 x, s32 y, f32 alpha) {
    OpColor copy;
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_49590(0.5f);
    fn_1_495C8(8);
    fn_1_4954C(0.0900000036f);
    fn_1_495A0(alpha);
    fn_1_4965C(4);
    fn_1_49738(fn_1_5233C);
    fn_1_49748(3.0f);
    {
        OpColor color = { 0xFF, 0xC8, 0x00, 0x00 };
        color.a = 255.0f * alpha;
        copy = color;
        fn_1_49514(&copy);
    }
    fn_1_4955C(2.0f, 2.0f);
    fn_1_496FC(x + 100, y + 240);
    fn_1_4AE0C("http");
    fn_1_4955C(2.0f, 2.0f);
    fn_1_496FC(x + 189, y + 240);
    fn_1_4AE0C(":");
    fn_1_4955C(1.0f, 2.0f);
    fn_1_496FC(x + 221, y + 240);
    fn_1_4AE0C("//");
    fn_1_4955C(2.0f, 2.0f);
    fn_1_496FC(x + 269, y + 240);
    fn_1_4AE0C("f-zero.jp");
    fn_1_4955C(1.0f, 2.0f);
    fn_1_496FC(x + 520, y + 240);
    fn_1_4AE0C("/");
}

typedef struct {
    f32 value;
    u8 unk04[0x08];
    f32 delta;
} OpTextValue;

typedef struct {
    u8 unk00[0x54];
    f32 delta;
} OpTextState;

void fn_8_CC2C(void *arg0, void *arg1) {
    OpTextState *state = arg0;
    OpTextValue *value = arg1;
    f32 current;
    f32 delta;
    current = value->value;
    value->value = current + (delta = state->delta);
    value->delta = value->delta + delta;
}

#pragma opt_propagation off
#pragma opt_lifetimes off
void fn_8_CC4C(s32 x, s32 y) {
    void *model;
    s32 arg1 = y;
    s32 arg0 = x;
    s32 lang;
    f32 v1;
    f32 v3;
    f32 v13;
    f32 v12;
    f32 v11;
    f32 v4;
    f32 v9;
    f32 v14;

    lang = lbl_801A66B4;
    if (lang != 5 || lbl_1_bss_38460.jp != 0) {
        if (lang == 5 || lbl_1_bss_38460.en != 0) {
            if (lang == 5) {
                model = lbl_1_bss_38460.jp->models->e[1].model;
            } else {
                model = lbl_1_bss_38460.en->models->e[1].model;
            }
            fn_1_56000(1, 7, 1);
            v1 = lbl_8006D21C(4096);
            v3 = 240.0f;
            v1 = v3 / v1;
            v4 = 0.03f / v1;
            fn_1_A71CC();
            fn_1_A7024(45.0f, fn_1_A6FE8(), 0.001f, 100.0f);
            v1 = (lbl_801A66C8 % 40);
            v9 = v1 / 40.0f;
            lbl_8006D758();
            v1 = (s32)(arg0 - 320);
            v11 = v1 * v4;
            v1 = v11;
            v12 = (s32)(arg1 - 240) * v4;
            lbl_8006E0B4(v1, v12, -0.03f);
            v1 = 40.0f;
            v1 = v1 * v9;
            v13 = (v1 - 20.0f) * v4;
            v1 = v13;
            lbl_8006E0B4(v1, v13, 0.0f);
            mathutil_mtxA_rotate_z(-8192);
            v1 = 0.000055f;
            lbl_8006E14C(v1);
            fn_80072558();
            v4 = 32768.0f * v9;
            v14 = v4;
            v1 = lbl_8006D188((s32)v4);
            fn_1_55FF0(v1);
            v1 = 0.0f;
            fn_1_5621C(v1, v1, v1, 1.0f);
            fn_1_556B8(model);
            v1 = 1.0f;
            fn_1_5621C(v1, v1, v1, v1);
            lbl_8006D758();
            v1 = v11;
            lbl_8006E0B4(v1, v12, -0.03f);
            v1 = v13;
            lbl_8006E0B4(v1, v13, 0.0f);
            mathutil_mtxA_rotate_z(-8192);
            v1 = 0.00005f;
            lbl_8006E14C(v1);
            fn_80072558();
            v1 = lbl_8006D188((s32)v14);
            fn_1_55FF0(v1);
            v1 = 1.0f;
            fn_1_5621C(v1, v1, 0.0f, v1);
            fn_1_556B8(model);
            v1 = 1.0f;
            fn_1_5621C(v1, v1, v1, v1);
            fn_1_A722C();
            v1 = 1.0f;
            fn_1_55FF0(v1);
            fn_1_56000(1, 3, 1);
        }
    }
}
#pragma opt_lifetimes reset
#pragma opt_propagation reset
