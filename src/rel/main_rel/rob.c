#include "types.h"
#include "dol/av_model.h"
#include "layout_check.h"
#include "game/name_tables.h"
#include "rel/main_rel/load_api.h"
#include "rel/main_rel/objput_api.h"
#include "rel/main_rel/frustum.h"
#include "dolphin/gx/GXFunc.h"
#include "dol/gxutil.h"
#include "dolphin/os/OSCache.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "msl/string.h"
#include "msl/stdio.h"
#include "rel/main_rel/heap.h"
#include "dolphin/gx/GXStruct.h"
#include "rel/main_rel/archive_load.h"
#include "version.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"
#include "dolphin/types.h"
#include "game/vec3.h"
#include "game/pad.h"
#include "psvec.h"
#include "fpscr_floorf.h"
#include "sofdec/sj.h"
#include "game/rand.h"
#include "game/rob.h"

/* A model file a character wears or carries besides its own models. */
typedef struct {
    u16 id;
    u16 index;
    char *name;
    char *node;
} PartEntry;

/* The motions the debug viewer plays one after another. */
typedef struct RobMotionQueue {
    u8 count;
    u8 current;
    u16 motions[10];
    f32 blend[10];  /* frames over which the next motion blends in */
    f32 length[10];
    f32 frame;
    f32 total;
} RobMotionQueue;
CHECK_SIZE(RobMotionQueue, 0x70);

typedef struct Fn9012CCamera {
    u8 pad_0[0x1C];
    f32 unk_1C;
} Fn9012CCamera;

/* A .ltt file. */
typedef struct RobLipFile {
    s32 count;
    RobLipFrame frames[1];
} RobLipFile;

/* One of the flames of TANAKA's rocket. */
typedef struct RobFlame {
    Vec3 pos;
    const char *name;
} RobFlame;

struct ADXTHandle;
extern void ADXT_Stop(struct ADXTHandle *);
extern void *camera_get_state_object(void);
extern void camera_update_state(void *);
extern u8 fn_15_5864(void);
extern void fn_1_107930(Rob *rob);
extern void fn_1_107C4C(Rob *rob);
extern void fn_1_107C74(Rob *rob);
extern void fn_1_107F2C(Rob *rob);
extern void fn_1_107F50(Rob *rob);
extern void *fn_1_12A290(s32);
extern void fn_1_12A2B8(u32 value);
extern void fn_1_12A2D0(s32 archive);
extern s32 fn_1_12A32C(const char *path);
extern u8 *fn_1_12A6D8(const char *path);
extern void fn_1_12A734(s32 value);
extern s32 fn_1_12A8A4(const char *path, void *file);
extern s32 fn_1_12A9BC(const char *path, void *file);
extern u32 fn_1_12AAC8(const char *path);
extern void fn_1_12AB38(const char *directory);
extern void fn_1_12ABB4(void *);
extern struct AvTextureList *fn_1_12AC00(const char *path);
extern void game_b_reloc_table(MotionArchive *archive);
extern char *game_b_strtable_get(StringTable *table, u16 index);
extern s32 game_b_strtable_find(StringTable *table, const char *name);
extern MotaList *motasglist_eval_node(void *file);
extern void fn_1_42AD0(Skeleton *skeleton, const MotionRange *range, u16 motion, s32 blend, u16 flags);
extern void fn_1_43120(Skeleton *skeleton, u32 joint, Vec3 *target);
extern void *ord_tbl_get_entry_for_pos(Vec3 *);
extern s32 ord_tbl_get_entry_index(void *arg0);
extern void fn_1_557C4(AvModel *);
extern void fn_1_55924(AvModel *, s32);
extern void fn_1_56018(s32);
extern void fn_1_560F0(s32, void *);
extern void fn_1_5616C(s32 value, f32 value1, f32 value2);
extern void fn_1_56298(f32, f32, f32, f32);
static void fn_1_96C40_grid(s32 cx, s32 cz);
extern void get_perspective(f32 *, intptr_t, intptr_t, f32 *);
extern void fn_1_A8DD4(const char *format, ...);
extern void fn_1_A8EB0(int, int);
extern void fn_1_A8F40(u8 arg0);
extern void camera_c_set_view(Vec3 *, Vec3 *, s32);
extern void fn_80007AB4(u8 *arg0);
extern void fn_80009CAC(void *, u32);
extern u32 fn_80009FB4(void *);
extern void ADXT_StartFname(struct ADXTHandle *, const char *);
extern void fn_800711A8(AvModelArchive *archive);
extern AvModel *fn_80071268(AvModelArchive *archive, const char *name);
extern void fn_800713E0(AvModelArchive *archive, struct AvTextureList *textures);
extern void fn_80071718(struct AvTextureList *textures);
extern void fn_800725DC(GXColor *);
extern void fn_80072614(GXColor *);
extern f32 (**fn_80077A18(void))[4];
extern void fn_80077A20(AvModel *, intptr_t);
#include "game/pad_state.h"
extern void lbl_8006D7B0(void);
extern void lbl_8006E2C0(Vec3 *, f32, f32, f32);
extern u32 lbl_801A63C0;
#include "game/game_main.h"
#include "mathutil_data.h"
extern void mathutil_mtxA_rotate_x(int value);
extern void mathutil_mtxA_rotate_y(int value);
extern void mathutil_mtxA_rotate_z(int value);
void fn_1_7ECB8(void * arg0, u32 arg1, u32 arg2, f32 arg3);
void fn_1_7F1E8(void *arg0, u32 arg1, f32 arg2);
void fn_1_7F20C(void *arg0, u32 arg1, f32 arg2);
void fn_1_7F230(void *arg0, u32 arg1, f32 arg2);
void *fn_1_7F254(void *arg0, void *arg1);
uintptr_t fn_1_7F428(u32 arg0);
void *fn_1_7F49C(s16 arg0, s16 arg1, void *arg2);
void* fn_1_7F518(s16 car_type, void* car, s32 initialize);
void *fn_1_7F58C(s16 car_type, void *car, u8 suffix, s32 initialize);
void fn_1_7F934(void *arg0);
void fn_1_7FA04(uintptr_t arg0);
void fn_1_7FFF0(void);
void fn_1_8001C(void);
void fn_1_80058(s8 arg0, u8 *arg1);
void fn_1_800C4(u16 arg0, u8 *arg1);
void fn_1_80130(u16 arg0, u8 *arg1);
void fn_1_8019C(void *arg0);
void fn_1_801F8(s16 arg0, void *arg1);
void fn_1_80270(void *arg0, void *arg1);
void fn_1_80C18(u8 *arg0, u8 *arg1, s8 arg2);
s32 fn_1_80CC4(s32 id, s32 mode, s32 suffix, void *arg3);
void fn_1_80F1C(s32 arg0, void *arg1);
void fn_1_80F80(u32 *p, s16 idx, s16 mask);
void fn_1_810E4(uintptr_t arg0);
s32 fn_1_8171C(s32 value);
void fn_1_81778(void);
void fn_1_817C0(void);
void fn_1_81808(void *arg0);
void fn_1_81834(u8 value, s8 index_a, s8 index_b);
void *fn_1_82EDC(s16 arg0, s16 arg1, void *arg2);
void fn_1_835E0(void *car_context, void *initial_state, void *callback_context);
void fn_1_8365C(s32 enabled);
void fn_1_83694(u8 *car);
u8 fn_1_84794(s32 index);
s16 fn_1_847A8(s16 value, s16 divisor);
void fn_1_854D4(void);
void fn_1_85688(void);
void fn_1_85878(void);
void fn_1_8589C(uintptr_t value);
s32 fn_1_858A8(s16 *a, s16 *b);
void fn_1_85934(f32 arg);
void fn_1_85C58(s32 index, f32 arg1);
void fn_1_85F70(void);
void fn_1_85F90(void *obj, f32 a, f32 b, f32 c, f32 d, int mode);
void fn_1_8616C(void);
void fn_1_86194(void);
void fn_1_861B4(void);
int fn_1_8623C(void);
uintptr_t fn_1_86244(void);
void *fn_1_86254(int index);
uintptr_t fn_1_8627C(s32 index);
void fn_1_8636C(int index, void *arg);
void fn_1_863E4(int index, void *arg);
void fn_1_8645C(int index, void *arg);
u32 fn_1_864E8(int index);
u32 fn_1_864FC(u32 index);
u32 fn_1_86514(int index);
f32 fn_1_8652C(int index);
f32 fn_1_86544(s32 index);
f32 fn_1_8655C(int index);
f32 fn_1_86574(int index);
u8 fn_1_86624(void);
u8 fn_1_86634(int index);
u16 fn_1_8664C(int index);
u8 fn_1_86678(int index);
s8 fn_1_86690(s8 index);
s32 fn_1_866B4(u32 arg0);
u32 fn_1_8677C(u32 arg0);
f32 fn_1_867F8(int index);
u8 fn_1_86810(int index);
u8 fn_1_8682C(int index);
s16 fn_1_8683C(int index);
void *fn_1_868C0(s8 index);
void *fn_1_86900(s32 arg0);
void fn_1_869B0(int index, u32 *out);
void fn_1_869E0(int index, u32 *out);
u8 fn_1_86A10(u32 arg0);
f32 fn_1_86A2C_old(void * arg0);
void fn_1_87074(void);
void fn_1_875B4(void *arg, int value_1, int value_2, f32 value);
void fn_1_875EC(void *arg0, void *arg1, void *arg2);
void fn_1_892E8(u32 *p, u32 val);
void fn_1_8A168(void *arg0);
void fn_1_8B880(void);
void fn_1_8B8A4(void *arg);
u8 fn_1_8C3EC(void);
u8 fn_1_8C3FC(void);
f32 fn_1_8C40C(void);
f32 fn_1_8C44C(void);
f32 fn_1_8C48C(u32 index);
f32 fn_1_8C4BC(u32 index);
f32 fn_1_8C4EC(u32 index);
f32 fn_1_8C51C(u32 index);
f32 fn_1_8C54C(u32 index);
f32 fn_1_8C57C(u32 index);
f32 fn_1_8C5AC(u32 index);
u32 fn_1_8C5DC(u32 index);
u32 fn_1_8C60C(u32 index);
u32 fn_1_8C63C(u32 index);
u32 fn_1_8C66C(u32 index);
f32 fn_1_8C6A0(u32 index);
u32 fn_1_8C6D4(u32 index);
u32 fn_1_8C704(u32 index);
f32 fn_1_8C734(u32 index);
f32 fn_1_8C764(u32 index);
f32 fn_1_8C794(u32 index);
u8 fn_1_8C7C4(u32 index);
u8 fn_1_8C7F4(u32 index);
u16 fn_1_8C824(u32 index);
f32 fn_1_8C854(u32 index);
u32 fn_1_8C884(u32 arg0);
f32 fn_1_8C8C4(u32 index);
f32 fn_1_8C8DC(u32 index);
f32 fn_1_8C8F4(u32 index);
f32 fn_1_8C90C(s32 index);
f32 fn_1_8C924(s32 index);
s32 fn_1_8C93C(s32 index);
s32 fn_1_8C968(s32 index);
Obj_1_bss_6D838_Target *fn_1_8C994(void);
uintptr_t fn_1_8C9A4(void);
uintptr_t fn_1_8C9B8(void);
u32 *fn_1_8C9CC(void);
u32 *fn_1_8C9E0(void);
u8 *fn_1_8C9F4(void);
u32 *fn_1_8CA00(void);
uintptr_t fn_1_8CA0C(void);
uintptr_t fn_1_8CA20(void);
uintptr_t fn_1_8CA34(void);
uintptr_t fn_1_8CA48(void);
uintptr_t fn_1_8CA5C(void);
f32 fn_1_8CA70(u32 a, s32 b);
f32 fn_1_8CAF4(u32 a, s32 b);
u32 fn_1_8D5F0(s16 index);
s16 fn_1_8D640(s16 index);
u32 fn_1_8D690(s16 arg0);
u32 fn_1_8D72C(s16 index);
s16 fn_1_8D7C8(void);
void fn_1_8D894(Obj_1_bss_6D838_Target *car);
void fn_1_8D988(void);
void fn_1_8DAB4(void);
u8 fn_1_8DB94(void);
void fn_1_8DBA4(u8 value);
void fn_1_8DBB0(void);
void SetAllCarLOD(void);
void fn_1_8E188(void);
void fn_1_8E1E8(void);
void fn_1_8E244(void *arg0);
void fn_1_8E450(uintptr_t value);
void fn_1_8E480(void);
void fn_1_8E4A4(s32 id, u32 flags, u32 color_mask);
void fn_1_8E728(Rob *rob, u8 idx);
void fn_1_8E7D0(Rob *rob, s32 idx, u32 mask, u32 mask2);
void fn_1_8F198(Rob *rob, s32 idx, u32 mask, u32 mask2);
void fn_1_8F45C(Rob *rob, s32 idx, u32 mask, u32 mask2);
void fn_1_8F494(Rob *rob);
void fn_1_8F5A4(Rob *rob);
void RobExec(void *context);
void fn_1_8FE74(Rob *rob, RobSlot *slot, s32 arg2);
u32 fn_1_900B4(void);
void fn_1_900C4(void);
void fn_1_9012C(Rob *rob);
void fn_1_913FC(Rob *rob);
void fn_1_924CC(void);
void fn_1_9250C(void *arg0);
void RobDispClip(void *arg0);
void fn_1_92554(Rob *rob, s32 arg1);
void fn_1_933D8(Rob *rob, RobSlot *slot, s32 motion);
void fn_1_934CC(Rob *rob, RobSlot *slot, const char *name);
void fn_1_935E4(Rob *rob, RobSlot *slot, const char *name, f32 blend);
void fn_1_93734(Rob *rob, const char *name);
void fn_1_943F8(Rob *rob, const char *name, f32 blend);
char *fn_1_950E8(RobSlot *slot);
s32 fn_1_95120(RobSlot *slot);
void fn_1_95158(Rob *rob);
void fn_1_95210(RobMotionQueue *queue);
void fn_1_95238(Rob *rob, RobMotionQueue *queue);
void fn_1_9550C(Rob *rob, RobMotionQueue *queue);
void fn_1_956B8(RobMotionQueue *queue);
void fn_1_956EC(s32 id, u32 mask);
void fn_1_95950(Rob *rob);
void fn_1_95EF0(Rob *rob);
void fn_1_96130(const char *path);
void fn_1_9617C(RobSlot *slot, const char *path);
void fn_1_961F0(RobSlot *slot);
void fn_1_96230(Rob *rob, s32 idx, u32 mask1, u32 mask2, s32 flag);
void fn_1_96630(Rob *rob, u32 lod_mask, u32 color_mask);
void fn_1_96664(s32 character, u32 lod_mask, u32 color_mask);
void fn_1_966A0(Rob *rob);
void fn_1_967A8(Rob *rob, const char *path);
void fn_1_968FC(Rob *rob);
u16 fn_1_96968(void *arg, const char *name);
u16 fn_1_969E8(void *arg, const char *name);
u16 fn_1_96A68(void *arg, const char *name);
u16 fn_1_96AE8(void *arg, const char *name);
u16 fn_1_96B14(Rob *rob, const char *name, s32 index);
u16 fn_1_96BC0(void *arg, const char *name);
void fn_1_96C40(void *arg0);
void fn_1_96F20(Rob *rob);
s32 fn_1_97174(MotaList *list, s32 track_index, const char *name);
void fn_1_97204(Rob *rob, const char *name);
void fn_1_9724C(Rob *rob);
void fn_1_97288(Rob *rob);
void fn_1_977BC(Rob *rob, Skeleton *skeleton);
s16 fn_1_97F1C(Rob *rob, s16 index);
u8 fn_1_97F80(Rob *rob, const char *name);
s16 fn_1_98104(Rob *rob);
s32 fn_1_9818C(u32 arg0);

/* lbl_1_bss_6EAD0 (sound/stcoli object, rel/main_rel/stcoli.h layout) */
#include "game/sound_streams.h"

/* TU B .bss 6E960..6EA00 */
s32 lbl_1_bss_6E960 = 0;
s32 lbl_1_bss_6E964 = 0;
s32 lbl_1_bss_6E968 = 0;
s32 lbl_1_bss_6E96C = 0;
s32 lbl_1_bss_6E970 = 0;
s32 lbl_1_bss_6E974 = 0;
s32 lbl_1_bss_6E978 = 0;
s32 lbl_1_bss_6E97C = 0;
s32 lbl_1_bss_6E980 = 0;
s32 lbl_1_bss_6E984 = 0;
s16 lbl_1_bss_6E988 = 0;
u32 lbl_1_bss_6E98C = 0;
RobMotionQueue lbl_1_bss_6E990;
/* TU B (retail rob.c) .data 209C0..27DE0, phase 1: every object in retail order (generated by gdata.py) */
char lbl_1_data_209C0[] = "GAZELLE";
char lbl_1_data_209C8[] = "JODY";
char lbl_1_data_209D0[] = "STEWART";
char lbl_1_data_209D8[] = "BABA";
char lbl_1_data_209E0[] = "GOROH";
char lbl_1_data_209E8[] = "PICO";
char lbl_1_data_209F0[] = "FALCON";
char lbl_1_data_209F8[] = "OCTMAN";
char lbl_1_data_20A00[] = "EAD";
char lbl_1_data_20A04[] = "JAMES";
char lbl_1_data_20A0C[] = "BILLY";
char lbl_1_data_20A14[] = "KATE";
char lbl_1_data_20A1C[] = "ZODA";
char lbl_1_data_20A24[] = "JACK";
char lbl_1_data_20A2C[] = "REX";
char lbl_1_data_20A30[] = "GORDON";
char lbl_1_data_20A38[] = "GUSTER";
char lbl_1_data_20A40[] = "BEASTMAN";
char lbl_1_data_20A4C[] = "LEON";
char lbl_1_data_20A54[] = "ARROW";
char lbl_1_data_20A5C[] = "MRS";
char lbl_1_data_20A60[] = "SHIO";
char lbl_1_data_20A68[] = "NEELSEN";
char lbl_1_data_20A70[] = "MICHAEL";
char lbl_1_data_20A78[] = "BLOOD";
char lbl_1_data_20A80[] = "TANAKA";
char lbl_1_data_20A88[] = "DRAQ";
char lbl_1_data_20A90[] = "ROGER";
char lbl_1_data_20A98[] = "CLASH";
char lbl_1_data_20AA0[] = "SHADOW";
char lbl_1_data_20AA8[] = "BOSS";
char lbl_1_data_20AB0[] = "DON";
char lbl_1_data_20AB4[] = "DIGIBOY";
char lbl_1_data_20ABC[] = "DAI";
char lbl_1_data_20AC0[] = "SPADE";
char lbl_1_data_20AC8[] = "DAIGOROH";
char lbl_1_data_20AD4[] = "PRISIA";
char lbl_1_data_20ADC[] = "LILY";
char lbl_1_data_20AE4[] = "PJ";
char lbl_1_data_20AE8[] = "QQQ";
char lbl_1_data_20AEC[] = "SHERLOCK";
char lbl_1_data_20AF8[] = "GOMA";
char lbl_1_data_20B00[] = "SAN";
char lbl_1_data_20B04[] = "GEN";
char lbl_1_data_20B08[] = "INTERVIEWER";
char *lbl_1_data_20B14[45] = { lbl_1_data_209C0, lbl_1_data_209C8, lbl_1_data_209D0, lbl_1_data_209D8, lbl_1_data_209E0, lbl_1_data_209E8, lbl_1_data_209F0, lbl_1_data_209F8, lbl_1_data_20A00, lbl_1_data_20A04, lbl_1_data_20A0C, lbl_1_data_20A14, lbl_1_data_20A1C, lbl_1_data_20A24, lbl_1_data_20A2C, lbl_1_data_20A30, lbl_1_data_20A38, lbl_1_data_20A40, lbl_1_data_20A4C, lbl_1_data_20A54, lbl_1_data_20A5C, lbl_1_data_20A60, lbl_1_data_20A68, lbl_1_data_20A70, lbl_1_data_20A78, lbl_1_data_20A80, lbl_1_data_20A88, lbl_1_data_20A90, lbl_1_data_20A98, lbl_1_data_20AA0, lbl_1_data_20AA8, lbl_1_data_20AB0, lbl_1_data_20AB4, lbl_1_data_20ABC, lbl_1_data_20AC0, lbl_1_data_20AC8, lbl_1_data_20AD4, lbl_1_data_20ADC, lbl_1_data_20AE4, lbl_1_data_20AE8, lbl_1_data_20AEC, lbl_1_data_20AF8, lbl_1_data_20B00, lbl_1_data_20B04, lbl_1_data_20B08 };
char lbl_1_data_20BC8[] = "gazelle";
char lbl_1_data_20BD0[] = "jody";
char lbl_1_data_20BD8[] = "stewart";
char lbl_1_data_20BE0[] = "baba";
char lbl_1_data_20BE8[] = "goroh";
char lbl_1_data_20BF0[] = "pico";
char lbl_1_data_20BF8[] = "falcon";
char lbl_1_data_20C00[] = "octman";
char lbl_1_data_20C08[] = "ead";
char lbl_1_data_20C0C[] = "james";
char lbl_1_data_20C14[] = "billy";
char lbl_1_data_20C1C[] = "kate";
char lbl_1_data_20C24[] = "zoda";
char lbl_1_data_20C2C[] = "jack";
char lbl_1_data_20C34[] = "rex";
char lbl_1_data_20C38[] = "gordon";
char lbl_1_data_20C40[] = "guster";
char lbl_1_data_20C48[] = "beastman";
char lbl_1_data_20C54[] = "leon";
char lbl_1_data_20C5C[] = "arrow";
char lbl_1_data_20C64[] = "mrs";
char lbl_1_data_20C68[] = "shio";
char lbl_1_data_20C70[] = "neelsen";
char lbl_1_data_20C78[] = "michael";
char lbl_1_data_20C80[] = "blood";
char lbl_1_data_20C88[] = "tanaka";
char lbl_1_data_20C90[] = "draq";
char lbl_1_data_20C98[] = "roger";
char lbl_1_data_20CA0[] = "clash";
char lbl_1_data_20CA8[] = "shadow";
char lbl_1_data_20CB0[] = "boss";
char lbl_1_data_20CB8[] = "don";
char lbl_1_data_20CBC[] = "digiboy";
char lbl_1_data_20CC4[] = "dai";
char lbl_1_data_20CC8[] = "spade";
char lbl_1_data_20CD0[] = "daigoroh";
char lbl_1_data_20CDC[] = "prisia";
char lbl_1_data_20CE4[] = "lily";
char lbl_1_data_20CEC[] = "pj";
char lbl_1_data_20CF0[] = "qqq";
char lbl_1_data_20CF4[] = "sherlock";
char lbl_1_data_20D00[] = "goma";
char lbl_1_data_20D08[] = "san";
char lbl_1_data_20D0C[] = "gen";
char lbl_1_data_20D10[] = "interviewer";
char *lbl_1_data_20D1C[45] = { lbl_1_data_20BC8, lbl_1_data_20BD0, lbl_1_data_20BD8, lbl_1_data_20BE0, lbl_1_data_20BE8, lbl_1_data_20BF0, lbl_1_data_20BF8, lbl_1_data_20C00, lbl_1_data_20C08, lbl_1_data_20C0C, lbl_1_data_20C14, lbl_1_data_20C1C, lbl_1_data_20C24, lbl_1_data_20C2C, lbl_1_data_20C34, lbl_1_data_20C38, lbl_1_data_20C40, lbl_1_data_20C48, lbl_1_data_20C54, lbl_1_data_20C5C, lbl_1_data_20C64, lbl_1_data_20C68, lbl_1_data_20C70, lbl_1_data_20C78, lbl_1_data_20C80, lbl_1_data_20C88, lbl_1_data_20C90, lbl_1_data_20C98, lbl_1_data_20CA0, lbl_1_data_20CA8, lbl_1_data_20CB0, lbl_1_data_20CB8, lbl_1_data_20CBC, lbl_1_data_20CC4, lbl_1_data_20CC8, lbl_1_data_20CD0, lbl_1_data_20CDC, lbl_1_data_20CE4, lbl_1_data_20CEC, lbl_1_data_20CF0, lbl_1_data_20CF4, lbl_1_data_20D00, lbl_1_data_20D08, lbl_1_data_20D0C, lbl_1_data_20D10 };
char lbl_1_data_20DD0[] = "\203}\203C\203e\203B\201[ \203K\203[\203\213";
char lbl_1_data_20DE4[] = "\203W\203\207\203f\203B \203T\203}\201[";
char lbl_1_data_20DF4[] = "\203h\203N\203^\201[ \203X\203`\203\205\203\217\201[\203g";
char lbl_1_data_20E0C[] = "\203o\203o";
char lbl_1_data_20E14[] = "\203T\203\200\203\211\203C \203S\203\215\201[";
char lbl_1_data_20E24[] = "\203s\203R";
char lbl_1_data_20E2C[] = "\203L\203\203\203v\203e\203\223 \203t\203@\203\213\203R\203\223";
char lbl_1_data_20E44[] = "\203I\203N\203g\203}\203\223";
char lbl_1_data_20E50[] = "\203~\203X\203^\201[ \203C\201[\201E\203G\203C\201E\203f\203B";
char lbl_1_data_20E6C[] = "\203W\203F\201[\203\200\203Y \203}\203N\203\211\203E\203h";
char lbl_1_data_20E84[] = "\203r\203\212\201[";
char lbl_1_data_20E8C[] = "\203P\203C\203g \203A\203\214\203\223";
char lbl_1_data_20E9C[] = "\203]\201[\203_";
char lbl_1_data_20EA4[] = "\203W\203\203\203b\203N \203\214\203r\203\223";
char lbl_1_data_20EB4[] = "\203o\203C\203I \203\214\203b\203N\203X";
char lbl_1_data_20EC4[] = "\203U \203X\203J\203\213";
char lbl_1_data_20ED0[] = "\203A\203\223\203g\203j\203I \203K\203X\203^\201[";
char lbl_1_data_20EE4[] = "\203r\201[\203X\203g\203}\203\223";
char lbl_1_data_20EF4[] = "\203\214\203I\203\223";
char lbl_1_data_20EFC[] = "\203X\201[\203p\201[ \203A\203\215\201[";
char lbl_1_data_20F0C[] = "\203~\203Z\203X \203A\203\215\201[";
char lbl_1_data_20F1C[] = "\203S\203}\201[\201\225\203V\203I\201[";
char lbl_1_data_20F2C[] = "\203V\203\213\203o\201[ \203j\201[\203\213\203Z\203\223";
char lbl_1_data_20F40[] = "\203}\203C\203P\203\213 \203`\203F\201[\203\223";
char lbl_1_data_20F54[] = "\203u\203\211\203b\203h \203t\203@\203\213\203R\203\223";
char lbl_1_data_20F68[] = "\203W\203\207\203\223 \203^\203i\203J";
char lbl_1_data_20F78[] = "\203h\203\211\203N";
char lbl_1_data_20F80[] = "\203\215\203W\203\203\201[ \203o\203X\203^\201[";
char lbl_1_data_20F94[] = "\203h\203N\203^\201[ \203N\203\211\203b\203V\203\205";
char lbl_1_data_20FA8[] = "\203u\203\211\203b\203N \203V\203\203\203h\201[";
char lbl_1_data_20FBC[] = "\203f\203X\203{\201[\203\223";
char lbl_1_data_20FC8[] = "\203h\203\223 \203W\201[\203j\201[";
char lbl_1_data_20FD8[] = "\203f\203W \203{\201[\203C";
char lbl_1_data_20FE4[] = "\203_\203C\201E\203T\203\223\201E\203Q\203\223";
char lbl_1_data_20FF8[] = "\203X\203y\201[\203h";
char lbl_1_data_21004[] = "\203_\203C\203S\203\215\201[";
char lbl_1_data_21010[] = "\203v\203\212\203\223\203V\203A";
char lbl_1_data_2101C[] = "\203\212\203\212\201[";
char lbl_1_data_21024[] = "\203s\201[\203W\203F\203C";
char lbl_1_data_21030[] = "\203L\203\205\201[\203X\203\212\201[";
char lbl_1_data_21040[] = "\203t\203F\203j\203b\203N\203X";
char lbl_1_data_21050[] = "\203S\203}\201[";
char lbl_1_data_21058[] = "\203T\203\223";
char lbl_1_data_21060[] = "\203Q\203\223";
char lbl_1_data_21068[] = "\203C\203\223\203^\203r\203\205\203\217\201[";
char *lbl_1_data_21078[45] = { lbl_1_data_20DD0, lbl_1_data_20DE4, lbl_1_data_20DF4, lbl_1_data_20E0C, lbl_1_data_20E14, lbl_1_data_20E24, lbl_1_data_20E2C, lbl_1_data_20E44, lbl_1_data_20E50, lbl_1_data_20E6C, lbl_1_data_20E84, lbl_1_data_20E8C, lbl_1_data_20E9C, lbl_1_data_20EA4, lbl_1_data_20EB4, lbl_1_data_20EC4, lbl_1_data_20ED0, lbl_1_data_20EE4, lbl_1_data_20EF4, lbl_1_data_20EFC, lbl_1_data_20F0C, lbl_1_data_20F1C, lbl_1_data_20F2C, lbl_1_data_20F40, lbl_1_data_20F54, lbl_1_data_20F68, lbl_1_data_20F78, lbl_1_data_20F80, lbl_1_data_20F94, lbl_1_data_20FA8, lbl_1_data_20FBC, lbl_1_data_20FC8, lbl_1_data_20FD8, lbl_1_data_20FE4, lbl_1_data_20FF8, lbl_1_data_21004, lbl_1_data_21010, lbl_1_data_2101C, lbl_1_data_21024, lbl_1_data_21030, lbl_1_data_21040, lbl_1_data_21050, lbl_1_data_21058, lbl_1_data_21060, lbl_1_data_21068 };
char lbl_1_data_2112C[] = "MIGHTY GAZELLE";
char lbl_1_data_2113C[] = "JODY SUMMER";
char lbl_1_data_21148[] = "Dr. STEWART";
char lbl_1_data_21154[] = "SAMURAI GOROH";
char lbl_1_data_21164[] = "CAPTAIN FALCON";
char lbl_1_data_21174[] = "OCTOMAN";
char lbl_1_data_2117C[] = "Mr. EAD";
char lbl_1_data_21184[] = "JAMES McCLOUD";
char lbl_1_data_21194[] = "KATE ALEN";
char lbl_1_data_211A0[] = "JACK LEVIN";
char lbl_1_data_211AC[] = "BIO REX";
char lbl_1_data_211B4[] = "THE SKULL";
char lbl_1_data_211C0[] = "ANTONIO GUSTER";
char lbl_1_data_211D0[] = "SUPER ARROW";
char lbl_1_data_211DC[] = "Mrs. ARROW";
char lbl_1_data_211E8[] = "GOMAR & SHIOH";
char lbl_1_data_211F8[] = "SILVER NEELSEN";
char lbl_1_data_21208[] = "MICHAEL CHAIN";
char lbl_1_data_21218[] = "BLOOD FALCON";
char lbl_1_data_21228[] = "JOHN TANAKA";
char lbl_1_data_21234[] = "ROGER BUSTER";
char lbl_1_data_21244[] = "Dr. CLASH";
char lbl_1_data_21250[] = "BLACK SHADOW";
char lbl_1_data_21260[] = "DEATHBORN";
char lbl_1_data_2126C[] = "DON GENIE";
char lbl_1_data_21278[] = "DIGI-BOY";
char lbl_1_data_21284[] = "DAI SAN GEN";
char lbl_1_data_21290[] = "PRINCIA";
char lbl_1_data_21298[] = "PHOENIX";
char lbl_1_data_212A0[] = "GOMAR";
char *lbl_1_data_212A8[45] = { lbl_1_data_2112C, lbl_1_data_2113C, lbl_1_data_21148, lbl_1_data_209D8, lbl_1_data_21154, lbl_1_data_209E8, lbl_1_data_21164, lbl_1_data_21174, lbl_1_data_2117C, lbl_1_data_21184, lbl_1_data_20A0C, lbl_1_data_21194, lbl_1_data_20A1C, lbl_1_data_211A0, lbl_1_data_211AC, lbl_1_data_211B4, lbl_1_data_211C0, lbl_1_data_20A40, lbl_1_data_20A4C, lbl_1_data_211D0, lbl_1_data_211DC, lbl_1_data_211E8, lbl_1_data_211F8, lbl_1_data_21208, lbl_1_data_21218, lbl_1_data_21228, lbl_1_data_20A88, lbl_1_data_21234, lbl_1_data_21244, lbl_1_data_21250, lbl_1_data_21260, lbl_1_data_2126C, lbl_1_data_21278, lbl_1_data_21284, lbl_1_data_20AC0, lbl_1_data_20AC8, lbl_1_data_21290, lbl_1_data_20ADC, lbl_1_data_20AE4, lbl_1_data_20AE8, lbl_1_data_21298, lbl_1_data_212A0, lbl_1_data_20B00, lbl_1_data_20B04, lbl_1_data_20B08 };
u8 lbl_1_data_2135C[40] = { 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0, 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0 };
u8 lbl_1_data_21384[20] = { 0, 1, 7, 8, 9, 3, 4, 5, 10, 16, 17, 18, 12, 13, 14, 29, 30, 31, 32, 33 };
char lbl_1_data_21398[] = "\"#$'(+,";
u8 lbl_1_data_213A0[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 lbl_1_data_213B0[20] = { 2, 5, 8, 11, 14, 15, 17, 19, 20, 22, 27, 30, 34, 35, 36, 37, 41, 42, 43, 44 };
u8 lbl_1_data_213C4[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 lbl_1_data_213D4[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 lbl_1_data_213E4[8] = { 16, 1, 5, 7, 8, 12, 13, 0 };
u8 lbl_1_data_213EC[40] = { 1, 3, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 1, 3, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0 };
u8 lbl_1_data_21414[20] = { 0, 1, 3, 4, 5, 7, 8, 9, 10, 12, 13, 14, 16, 17, 18, 29, 30, 31, 32, 33 };
char lbl_1_data_21428[] = "\"#$&'()*+,-";
u8 lbl_1_data_21434[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 lbl_1_data_21444[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 lbl_1_data_21454[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 lbl_1_data_21464[8] = { 16, 1, 5, 7, 8, 12, 13, 0 };
u8 lbl_1_data_2146C[40] = { 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0, 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0 };
u8 lbl_1_data_21494[20] = { 0, 1, 3, 4, 5, 7, 8, 9, 10, 16, 17, 18, 12, 13, 14, 29, 30, 31, 32, 33 };
char lbl_1_data_214A8[] = "\"#$&'()*+,-";
u8 lbl_1_data_214B4[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 lbl_1_data_214C4[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 lbl_1_data_214D4[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 lbl_1_data_214E4[8] = { 16, 1, 5, 7, 8, 12, 13, 0 };
u8 lbl_1_data_214EC[40] = { 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0, 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0 };
u8 lbl_1_data_21514[40] = { 0, 1, 7, 8, 9, 3, 4, 5, 10, 12, 13, 14, 16, 17, 18, 29, 30, 31, 32, 33, 34, 35, 36, 38, 39, 40, 41, 42, 43, 44, 45, 25, 26, 27, 21, 22, 23, 0, 0, 0 };
u8 lbl_1_data_2153C[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 lbl_1_data_2154C[16] = { 1, 5, 7, 8, 10, 12, 13, 15, 16, 23, 24, 26, 18, 19, 21, 0 };
u8 lbl_1_data_2155C[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 lbl_1_data_2156C[8] = { 16, 1, 5, 7, 8, 12, 13, 0 };
u8 lbl_1_data_21574[40] = { 1, 5, 6, 7, 8, 11, 12, 13, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 0, 1, 5, 6, 7, 8, 11, 12, 13, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 0 };
u8 lbl_1_data_2159C[28] = { 0, 1, 3, 4, 5, 7, 8, 9, 10, 16, 17, 18, 12, 13, 14, 43, 44, 39, 40, 34, 35, 36, 30, 31, 32, 0, 0, 0 };
u8 lbl_1_data_215B8[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 lbl_1_data_215C8[16] = { 1, 3, 5, 7, 8, 10, 12, 13, 15, 16, 18, 19, 21, 23, 24, 26 };
u8 lbl_1_data_215D8[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 3, 5, 7, 8, 10, 12, 13, 15 };
u8 lbl_1_data_215E8[8] = { 1, 3, 5, 7, 8, 12, 13, 16 };
u8 lbl_1_data_215F0[40] = { 1, 11, 12, 13, 6, 7, 8, 5, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 0, 1, 11, 12, 13, 6, 7, 8, 5, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 0 };
u8 lbl_1_data_21618[16] = { 0, 30, 31, 32, 34, 35, 36, 44, 40, 19, 25, 26, 27, 21, 22, 23 };
u8 lbl_1_data_21628[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 lbl_1_data_21638[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 12, 13, 15, 7, 8, 10, 3, 5 };
u8 lbl_1_data_21648[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 12, 13, 15, 7, 8, 10, 3, 5 };
u8 lbl_1_data_21658[8] = { 16, 1, 12, 13, 7, 8, 3, 5 };
u8 lbl_1_data_21660[72] = { 1, 11, 12, 13, 5, 6, 7, 8, 29, 30, 32, 37, 38, 33, 34, 35, 36, 40, 41, 43, 46, 47, 44, 45, 48, 49, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 1, 11, 12, 13, 5, 6, 7, 8, 29, 30, 32, 37, 38, 33, 34, 35, 36, 40, 41, 43, 46, 47, 44, 45, 48, 49, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0 };
u8 lbl_1_data_216A8[24] = { 0, 1, 3, 4, 5, 7, 8, 9, 10, 12, 13, 14, 16, 17, 18, 25, 26, 27, 21, 22, 23, 0, 0, 0 };
u8 lbl_1_data_216C0[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 lbl_1_data_216D0[20] = { 16, 18, 19, 21, 23, 24, 26, 1, 12, 13, 15, 5, 7, 8, 10, 29, 30, 40, 41, 0 };
u8 lbl_1_data_216E4[20] = { 16, 18, 19, 21, 23, 24, 26, 1, 12, 13, 15, 5, 7, 8, 10, 29, 30, 40, 41, 0 };
u8 lbl_1_data_216F8[8] = { 16, 1, 12, 13, 5, 7, 8, 0 };
u8 lbl_1_data_21700[40] = { 1, 3, 5, 11, 12, 13, 6, 7, 8, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 1, 3, 5, 11, 12, 13, 6, 7, 8, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0 };
u8 lbl_1_data_21728[36] = { 0, 1, 3, 4, 5, 7, 8, 9, 16, 17, 18, 12, 13, 14, 19, 25, 26, 27, 21, 22, 23, 43, 44, 45, 39, 40, 41, 34, 35, 36, 30, 31, 32, 0, 0, 0 };
u8 lbl_1_data_2174C[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 lbl_1_data_2175C[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 3, 5, 12, 13, 7, 8, 0, 0 };
u8 lbl_1_data_2176C[16] = { 0, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 0 };
u8 lbl_1_data_2177C[16] = { 1, 3, 5, 12, 13, 15, 7, 8, 10, 16, 18, 19, 21, 23, 24, 26 };
u8 lbl_1_data_2178C[12] = { 1, 5, 12, 13, 7, 8, 16, 18, 23, 0, 0, 0 };
u8 lbl_1_data_21798[40] = { 1, 5, 11, 12, 13, 6, 7, 8, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 0, 1, 5, 11, 12, 13, 6, 7, 8, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 0 };
u8 lbl_1_data_217C0[24] = { 0, 1, 7, 8, 9, 3, 4, 5, 10, 12, 13, 14, 16, 17, 18, 25, 26, 27, 21, 22, 23, 29, 30, 31 };
char lbl_1_data_217D8[] = " !\"#$&'()*+,-/0";
u8 lbl_1_data_217E8[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 lbl_1_data_217F8[4] = { 1, 0, 0, 0 };
u8 lbl_1_data_217FC[20] = { 16, 18, 19, 21, 22, 23, 24, 26, 27, 1, 5, 12, 13, 15, 7, 8, 10, 0, 0, 0 };
u8 lbl_1_data_21810[20] = { 16, 18, 19, 21, 22, 23, 24, 26, 27, 1, 5, 12, 13, 14, 7, 8, 9, 0, 0, 0 };
u8 lbl_1_data_21824[12] = { 16, 18, 23, 1, 5, 12, 13, 7, 8, 0, 0, 0 };
u8 lbl_1_data_21830[48] = { 1, 6, 7, 8, 11, 12, 13, 3, 5, 16, 18, 19, 21, 22, 29, 30, 32, 23, 24, 26, 27, 0, 0, 0, 1, 6, 7, 8, 11, 12, 13, 3, 5, 16, 18, 19, 21, 22, 29, 30, 32, 23, 24, 26, 27, 0, 0, 0 };
u8 lbl_1_data_21860[24] = { 0, 1, 3, 4, 5, 7, 8, 9, 10, 16, 17, 18, 12, 13, 14, 21, 22, 23, 25, 26, 27, 0, 0, 0 };
u8 lbl_1_data_21878[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 lbl_1_data_21888[20] = { 1, 7, 8, 10, 12, 13, 15, 5, 16, 18, 19, 21, 29, 30, 31, 23, 24, 26, 0, 0 };
u8 lbl_1_data_2189C[20] = { 1, 7, 8, 10, 12, 13, 15, 5, 16, 18, 19, 21, 29, 30, 31, 23, 24, 26, 0, 0 };
u8 lbl_1_data_218B0[8] = { 1, 7, 8, 12, 13, 5, 16, 0 };
u8 lbl_1_data_218B8[32] = { 1, 6, 7, 8, 11, 12, 13, 16, 18, 19, 21, 22, 23, 24, 26, 27, 1, 6, 7, 8, 11, 12, 13, 16, 18, 19, 21, 22, 23, 24, 26, 27 };
u8 lbl_1_data_218D8[40] = { 0, 1, 3, 4, 5, 7, 8, 9, 10, 12, 13, 14, 16, 17, 18, 29, 30, 31, 32, 33, 34, 35, 36, 42, 43, 44, 45, 38, 39, 40, 41, 25, 26, 27, 21, 22, 23, 0, 0, 0 };
u8 lbl_1_data_21900[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 lbl_1_data_21910[4] = { 1, 0, 0, 0 };
u8 lbl_1_data_21914[16] = { 1, 5, 7, 8, 10, 12, 13, 15, 16, 18, 19, 21, 23, 24, 26, 0 };
u8 lbl_1_data_21924[16] = { 1, 5, 7, 8, 10, 12, 13, 15, 16, 18, 19, 21, 23, 24, 26, 0 };
u8 lbl_1_data_21934[8] = { 1, 5, 7, 8, 12, 13, 16, 0 };
u8 lbl_1_data_2193C[16] = { 1, 5, 7, 8, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 29 };
u8 lbl_1_data_2194C[20] = { 32, 33, 0, 0, 1, 5, 7, 8, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 29 };
char lbl_1_data_21960[] = " !";
u8 lbl_1_data_21964[20] = { 0, 1, 3, 4, 5, 7, 8, 9, 12, 13, 14, 16, 17, 18, 29, 30, 31, 32, 33, 34 };
u8 lbl_1_data_21978[8] = { 35, 36, 39, 40, 41, 43, 44, 45 };
u8 lbl_1_data_21980[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 lbl_1_data_21990[20] = { 16, 23, 24, 26, 18, 19, 21, 29, 32, 1, 3, 5, 7, 8, 10, 12, 13, 15, 0, 0 };
u8 lbl_1_data_219A4[20] = { 16, 23, 24, 26, 18, 19, 21, 29, 32, 1, 3, 5, 7, 8, 10, 12, 13, 15, 0, 0 };
u8 lbl_1_data_219B8[8] = { 16, 1, 5, 7, 8, 10, 12, 13 };
u8 lbl_1_data_219C0[40] = { 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0, 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0 };
u8 lbl_1_data_219E8[24] = { 0, 1, 7, 8, 9, 3, 4, 5, 10, 12, 13, 14, 16, 17, 18, 21, 22, 23, 25, 26, 27, 30, 31, 32 };
char lbl_1_data_21A00[] = "\"#$";
u8 lbl_1_data_21A04[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 lbl_1_data_21A14[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 3, 5, 7, 8, 10, 12, 13, 15 };
u8 lbl_1_data_21A24[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 lbl_1_data_21A34[8] = { 16, 1, 5, 7, 8, 12, 13, 0 };
u8 lbl_1_data_21A3C[40] = { 1, 5, 6, 7, 8, 11, 12, 13, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 0, 1, 5, 6, 7, 8, 11, 12, 13, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 0 };
u8 lbl_1_data_21A64[28] = { 0, 1, 3, 4, 5, 7, 8, 9, 10, 16, 17, 18, 12, 13, 14, 43, 44, 45, 39, 40, 41, 34, 35, 36, 30, 31, 32, 0 };
u8 lbl_1_data_21A80[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 lbl_1_data_21A90[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 3, 5, 7, 8, 10, 12, 13, 15 };
u8 lbl_1_data_21AA0[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 3, 5, 7, 8, 10, 12, 13, 15 };
u8 lbl_1_data_21AB0[8] = { 16, 1, 5, 7, 8, 12, 13, 0 };
u8 lbl_1_data_21AB8[32] = { 1, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 1, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22 };
u8 lbl_1_data_21AD8[4] = { 0, 47, 48, 0 };
u8 lbl_1_data_21ADC[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 lbl_1_data_21AEC[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 lbl_1_data_21AFC[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 lbl_1_data_21B0C[8] = { 16, 1, 5, 7, 8, 12, 13, 0 };
u8 lbl_1_data_21B14[40] = { 1, 3, 5, 11, 12, 13, 6, 7, 8, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 1, 3, 5, 11, 12, 13, 6, 7, 8, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0 };
u8 lbl_1_data_21B3C[36] = { 0, 1, 3, 4, 5, 7, 8, 9, 16, 17, 18, 12, 13, 14, 19, 25, 26, 27, 21, 22, 23, 43, 44, 45, 39, 40, 41, 34, 35, 36, 30, 31, 32, 0, 0, 0 };
u8 lbl_1_data_21B60[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 lbl_1_data_21B70[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 3, 5, 12, 13, 7, 8, 0, 0 };
u8 lbl_1_data_21B80[16] = { 0, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 0 };
u8 lbl_1_data_21B90[16] = { 1, 3, 5, 12, 13, 15, 7, 8, 10, 16, 18, 19, 21, 23, 24, 26 };
u8 lbl_1_data_21BA0[12] = { 1, 5, 12, 13, 7, 8, 16, 18, 23, 0, 0, 0 };
u8 lbl_1_data_21BAC[40] = { 1, 5, 11, 12, 13, 6, 7, 8, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0, 1, 5, 11, 12, 13, 6, 7, 8, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0 };
u8 lbl_1_data_21BD4[28] = { 0, 16, 17, 18, 12, 13, 14, 1, 3, 4, 5, 7, 8, 9, 43, 44, 45, 39, 40, 41, 34, 35, 36, 30, 31, 32, 0, 0 };
u8 lbl_1_data_21BF0[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 lbl_1_data_21C00[16] = { 1, 3, 5, 12, 13, 7, 8, 16, 23, 24, 26, 18, 19, 21, 0, 0 };
u8 lbl_1_data_21C10[16] = { 0, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 0 };
u8 lbl_1_data_21C20[16] = { 1, 3, 5, 12, 13, 15, 7, 8, 10, 16, 23, 24, 26, 18, 19, 21 };
u8 lbl_1_data_21C30[8] = { 1, 5, 12, 13, 7, 8, 16, 0 };
u8 lbl_1_data_21C38[40] = { 1, 3, 5, 7, 8, 10, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0, 1, 3, 5, 7, 8, 10, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0 };
u8 lbl_1_data_21C60[24] = { 0, 1, 7, 8, 9, 3, 4, 5, 10, 15, 16, 17, 18, 11, 12, 13, 14, 19, 25, 26, 27, 21, 22, 23 };
char lbl_1_data_21C78[] = "/0";
u8 lbl_1_data_21C7C[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 lbl_1_data_21C8C[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 lbl_1_data_21C9C[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 lbl_1_data_21CAC[8] = { 16, 1, 5, 7, 8, 12, 13, 0 };
u8 lbl_1_data_21CB4[40] = { 1, 11, 12, 13, 6, 7, 8, 3, 5, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 1, 11, 12, 13, 6, 7, 8, 3, 5, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0 };
u8 lbl_1_data_21CDC[24] = { 0, 1, 3, 4, 5, 7, 8, 9, 10, 12, 13, 14, 16, 17, 18, 19, 21, 22, 23, 25, 26, 27, 0, 0 };
u8 lbl_1_data_21CF4[20] = { 0, 13, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 0, 0, 0 };
u8 lbl_1_data_21D08[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 12, 13, 15, 7, 8, 10, 3, 5 };
u8 lbl_1_data_21D18[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 12, 13, 15, 7, 8, 10, 3, 5 };
u8 lbl_1_data_21D28[8] = { 16, 1, 12, 13, 7, 8, 5, 0 };
u8 lbl_1_data_21D30[40] = { 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0, 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0 };
u8 lbl_1_data_21D58[24] = { 0, 1, 3, 4, 5, 7, 8, 9, 10, 16, 17, 18, 12, 13, 14, 25, 26, 27, 21, 22, 23, 0, 0, 0 };
u8 lbl_1_data_21D70[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 lbl_1_data_21D80[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 lbl_1_data_21D90[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 lbl_1_data_21DA0[8] = { 16, 1, 5, 7, 8, 12, 13, 0 };
u8 lbl_1_data_21DA8[20] = { 1, 3, 5, 6, 7, 8, 11, 12, 13, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0 };
u8 lbl_1_data_21DBC[20] = { 0, 1, 7, 8, 9, 3, 4, 5, 10, 15, 16, 17, 18, 11, 12, 13, 14, 0, 0, 0 };
u8 lbl_1_data_21DD0[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 lbl_1_data_21DE0[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 lbl_1_data_21DF0[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 lbl_1_data_21E00[8] = { 16, 1, 5, 7, 8, 12, 13, 0 };
u8 lbl_1_data_21E08[40] = { 1, 5, 11, 12, 13, 6, 7, 8, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 0, 1, 5, 11, 12, 13, 6, 7, 8, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 0 };
u8 lbl_1_data_21E30[28] = { 0, 1, 7, 8, 9, 3, 4, 5, 10, 12, 13, 14, 16, 17, 18, 25, 26, 27, 21, 22, 23, 47, 48, 34, 35, 36, 30, 31 };
char lbl_1_data_21E4C[] = " +,-'()";
u8 lbl_1_data_21E54[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 lbl_1_data_21E64[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 3, 5, 12, 13, 15, 7, 8, 10 };
u8 lbl_1_data_21E74[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 3, 5, 12, 13, 15, 7, 8, 10 };
u8 lbl_1_data_21E84[8] = { 16, 1, 3, 5, 12, 13, 7, 8 };
u8 lbl_1_data_21E8C[40] = { 1, 5, 6, 7, 8, 11, 12, 13, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 0, 1, 5, 6, 7, 8, 11, 12, 13, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 0 };
u8 lbl_1_data_21EB4[24] = { 0, 1, 7, 8, 9, 3, 4, 5, 10, 16, 17, 18, 12, 13, 14, 21, 22, 23, 25, 26, 27, 0, 0, 0 };
u8 lbl_1_data_21ECC[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 lbl_1_data_21EDC[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 3, 5, 7, 8, 10, 12, 13, 15 };
u8 lbl_1_data_21EEC[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 3, 5, 7, 8, 10, 12, 13, 15 };
u8 lbl_1_data_21EFC[8] = { 16, 1, 5, 7, 8, 12, 13, 0 };
u8 lbl_1_data_21F04[40] = { 1, 5, 11, 12, 13, 6, 7, 8, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 0, 1, 5, 11, 12, 13, 6, 7, 8, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 0 };
u8 lbl_1_data_21F2C[24] = { 0, 1, 7, 8, 9, 3, 4, 5, 10, 12, 13, 14, 16, 17, 18, 25, 26, 27, 21, 22, 23, 30, 31, 32 };
char lbl_1_data_21F44[] = "\"#$'()+,-0/";
u8 lbl_1_data_21F50[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 lbl_1_data_21F60[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 5, 12, 13, 15, 7, 8, 10, 0 };
u8 lbl_1_data_21F70[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 5, 12, 13, 15, 7, 8, 10, 0 };
u8 lbl_1_data_21F80[8] = { 16, 1, 5, 12, 13, 7, 8, 0 };
u8 lbl_1_data_21F88[40] = { 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0, 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0 };
u8 lbl_1_data_21FB0[28] = { 0, 1, 7, 8, 9, 3, 4, 5, 10, 12, 13, 14, 16, 17, 18, 19, 21, 22, 23, 25, 26, 27, 47, 48, 30, 31, 32, 34 };
u8 lbl_1_data_21FCC[8] = { 35, 36, 39, 40, 41, 43, 44, 45 };
u8 lbl_1_data_21FD4[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 lbl_1_data_21FE4[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 lbl_1_data_21FF4[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 lbl_1_data_22004[8] = { 16, 1, 5, 7, 8, 12, 13, 0 };
u8 lbl_1_data_2200C[48] = { 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 29, 32, 35, 36, 0, 0, 0, 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 29, 32, 35, 36, 0, 0, 0 };
u8 lbl_1_data_2203C[24] = { 0, 1, 8, 9, 3, 4, 5, 10, 12, 13, 14, 16, 17, 18, 47, 48, 34, 35, 36, 30, 31, 32, 43, 44 };
char lbl_1_data_22054[] = "-'(";
u8 lbl_1_data_22058[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 lbl_1_data_22068[20] = { 16, 23, 24, 26, 29, 32, 35, 36, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 lbl_1_data_2207C[20] = { 16, 23, 24, 26, 29, 32, 35, 36, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 lbl_1_data_22090[8] = { 16, 1, 5, 7, 8, 12, 13, 0 };
u8 lbl_1_data_22098[40] = { 1, 6, 7, 8, 11, 12, 13, 3, 5, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 1, 6, 7, 8, 11, 12, 13, 3, 5, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0 };
u8 lbl_1_data_220C0[40] = { 0, 1, 7, 8, 9, 3, 4, 5, 47, 48, 43, 44, 45, 39, 40, 41, 21, 22, 23, 25, 26, 27, 10, 15, 16, 17, 18, 11, 12, 13, 14, 33, 34, 35, 36, 29, 30, 31, 32, 0 };
u8 lbl_1_data_220E8[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 lbl_1_data_220F8[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 7, 8, 10, 12, 13, 15, 5, 0 };
u8 lbl_1_data_22108[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 7, 8, 10, 12, 13, 15, 5, 0 };
u8 lbl_1_data_22118[8] = { 16, 1, 7, 8, 12, 13, 5, 0 };
u8 lbl_1_data_22120[40] = { 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0, 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0 };
u8 lbl_1_data_22148[24] = { 0, 1, 7, 8, 9, 3, 4, 5, 10, 12, 13, 14, 16, 17, 18, 21, 22, 23, 25, 26, 27, 0, 0, 0 };
u8 lbl_1_data_22160[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 lbl_1_data_22170[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 lbl_1_data_22180[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 lbl_1_data_22190[8] = { 1, 5, 7, 8, 12, 13, 16, 0 };
u8 lbl_1_data_22198[40] = { 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0, 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0 };
u8 lbl_1_data_221C0[28] = { 0, 1, 7, 8, 9, 3, 4, 5, 10, 12, 13, 14, 16, 17, 18, 21, 22, 23, 25, 26, 27, 47, 48, 30, 31, 32, 34, 35 };
char lbl_1_data_221DC[] = "$'()+,-";
u8 lbl_1_data_221E4[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 lbl_1_data_221F4[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 lbl_1_data_22204[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 lbl_1_data_22214[8] = { 16, 1, 5, 7, 8, 12, 13, 0 };
u8 lbl_1_data_2221C[40] = { 1, 5, 6, 7, 8, 11, 12, 13, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 0, 1, 5, 6, 7, 8, 11, 12, 13, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 0 };
u8 lbl_1_data_22244[32] = { 0, 1, 7, 8, 9, 3, 4, 5, 10, 16, 17, 18, 12, 13, 14, 19, 25, 26, 27, 21, 22, 23, 33, 34, 35, 36, 29, 30, 31, 32, 0, 0 };
u8 lbl_1_data_22264[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 lbl_1_data_22274[4] = { 1, 0, 0, 0 };
u8 lbl_1_data_22278[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 lbl_1_data_22288[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 lbl_1_data_22298[8] = { 16, 1, 5, 7, 8, 12, 13, 0 };
u8 lbl_1_data_222A0[52] = { 16, 23, 24, 26, 27, 18, 19, 21, 22, 43, 46, 47, 38, 41, 42, 1, 12, 13, 15, 7, 8, 10, 28, 31, 32, 33, 36, 37, 16, 23, 24, 26, 27, 18, 19, 21, 22, 43, 46, 47, 38, 41, 42, 1, 12, 13, 15, 7, 8, 10, 28, 31 };
u8 lbl_1_data_222D4[4] = { 32, 33, 36, 37 };
u8 lbl_1_data_222D8[16] = { 0, 3, 4, 5, 7, 8, 9, 12, 13, 14, 16, 17, 18, 30, 31, 32 };
char lbl_1_data_222E8[] = "\"#$+,-'()";
u8 lbl_1_data_222F4[24] = { 1, 12, 13, 15, 7, 8, 10, 5, 28, 31, 32, 33, 36, 37, 16, 23, 24, 26, 18, 19, 21, 43, 46, 47 };
char lbl_1_data_2230C[] = "&)*";
u8 lbl_1_data_22310[24] = { 1, 12, 13, 15, 7, 8, 10, 5, 28, 31, 32, 33, 36, 37, 16, 23, 24, 26, 18, 19, 21, 43, 46, 47 };
char lbl_1_data_22328[] = "&)*";
u8 lbl_1_data_2232C[8] = { 1, 12, 13, 7, 8, 5, 16, 0 };
u8 lbl_1_data_22334[40] = { 1, 11, 12, 13, 6, 7, 8, 3, 5, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 1, 11, 12, 13, 6, 7, 8, 3, 5, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0 };
u8 lbl_1_data_2235C[4] = { 0, 1, 10, 0 };
u8 lbl_1_data_22360[20] = { 0, 13, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 0, 0, 0 };
u8 lbl_1_data_22374[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 12, 13, 15, 7, 8, 10, 5, 0 };
u8 lbl_1_data_22384[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 12, 13, 15, 7, 8, 10, 5, 0 };
u8 lbl_1_data_22394[12] = { 16, 18, 23, 1, 12, 13, 7, 8, 5, 0, 0, 0 };
u8 lbl_1_data_223A0[20] = { 1, 6, 7, 8, 11, 12, 13, 5, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 0 };
u8 lbl_1_data_223B4[24] = { 1, 0, 0, 0, 1, 6, 7, 8, 11, 12, 13, 5, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 0 };
u8 lbl_1_data_223CC[4] = { 0, 1, 10, 0 };
u8 lbl_1_data_223D0[12] = { 0, 14, 15, 16, 4, 5, 6, 10, 11, 12, 0, 0 };
u8 lbl_1_data_223DC[16] = { 1, 7, 8, 10, 12, 13, 15, 5, 16, 18, 19, 21, 23, 24, 26, 0 };
u8 lbl_1_data_223EC[16] = { 1, 7, 8, 10, 12, 13, 15, 5, 16, 18, 19, 21, 23, 24, 26, 0 };
u8 lbl_1_data_223FC[8] = { 1, 7, 8, 12, 13, 5, 16, 0 };
u8 lbl_1_data_22404[40] = { 1, 5, 11, 12, 13, 6, 7, 8, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 0, 1, 5, 11, 12, 13, 6, 7, 8, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 0 };
u8 lbl_1_data_2242C[28] = { 0, 1, 3, 4, 5, 7, 8, 9, 10, 16, 17, 18, 12, 13, 14, 21, 22, 23, 25, 26, 27, 34, 35, 36, 29, 30, 31, 32 };
char lbl_1_data_22448[] = "*+,-&'()0/";
u8 lbl_1_data_22454[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 lbl_1_data_22464[16] = { 1, 5, 12, 13, 15, 7, 8, 10, 16, 18, 19, 21, 23, 24, 26, 0 };
u8 lbl_1_data_22474[16] = { 1, 5, 12, 13, 15, 7, 8, 10, 16, 18, 19, 21, 23, 24, 26, 0 };
u8 lbl_1_data_22484[8] = { 16, 1, 5, 12, 13, 7, 8, 0 };
u8 lbl_1_data_2248C[32] = { 1, 3, 7, 8, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 1, 3, 7, 8, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0 };
u8 lbl_1_data_224AC[8] = { 0, 1, 18, 14, 46, 0, 0, 0 };
u8 lbl_1_data_224B4[4] = { 0, 14, 10, 0 };
u8 lbl_1_data_224B8[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 lbl_1_data_224C8[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 lbl_1_data_224D8[12] = { 16, 23, 18, 1, 5, 7, 8, 9, 12, 13, 14, 0 };
u8 lbl_1_data_224E4[48] = { 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 29, 32, 35, 38, 0, 0, 0, 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 29, 32, 35, 38, 0, 0, 0 };
u8 lbl_1_data_22514[12] = { 0, 1, 10, 12, 13, 14, 16, 17, 18, 0, 0, 0 };
u8 lbl_1_data_22520[8] = { 0, 14, 15, 4, 5, 10, 11, 12 };
u8 lbl_1_data_22528[20] = { 16, 23, 24, 26, 18, 19, 21, 29, 32, 35, 38, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 lbl_1_data_2253C[20] = { 16, 23, 24, 26, 18, 19, 21, 29, 32, 35, 38, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 lbl_1_data_22550[12] = { 16, 29, 32, 35, 1, 5, 7, 8, 12, 13, 0, 0 };
u8 lbl_1_data_2255C[40] = { 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0, 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0 };
u8 lbl_1_data_22584[40] = { 0, 1, 7, 8, 9, 3, 4, 5, 10, 16, 17, 18, 12, 13, 14, 47, 48, 29, 30, 31, 32, 33, 34, 35, 36, 38, 39, 40, 41, 42, 43, 44, 45, 25, 26, 27, 21, 22, 23, 0 };
u8 lbl_1_data_225AC[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 lbl_1_data_225BC[16] = { 1, 5, 7, 8, 10, 12, 13, 15, 16, 23, 24, 26, 18, 19, 21, 0 };
u8 lbl_1_data_225CC[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 lbl_1_data_225DC[8] = { 16, 1, 5, 7, 8, 12, 13, 0 };
u8 lbl_1_data_225E4[40] = { 1, 3, 5, 11, 12, 13, 6, 7, 8, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 1, 3, 5, 11, 12, 13, 6, 7, 8, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0 };
u8 lbl_1_data_2260C[36] = { 0, 1, 3, 4, 5, 7, 8, 9, 16, 17, 18, 12, 13, 14, 19, 25, 26, 27, 21, 22, 23, 43, 44, 45, 39, 40, 41, 34, 35, 36, 30, 31, 32, 0, 0, 0 };
u8 lbl_1_data_22630[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 lbl_1_data_22640[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 3, 5, 12, 13, 7, 8, 0, 0 };
u8 lbl_1_data_22650[16] = { 0, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 0 };
u8 lbl_1_data_22660[16] = { 1, 3, 5, 12, 13, 15, 7, 8, 10, 16, 18, 19, 21, 23, 24, 26 };
u8 lbl_1_data_22670[12] = { 1, 5, 12, 13, 7, 8, 16, 18, 23, 0, 0, 0 };
u8 lbl_1_data_2267C[40] = { 1, 11, 12, 13, 6, 7, 8, 5, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0, 1, 11, 12, 13, 6, 7, 8, 5, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0 };
u8 lbl_1_data_226A4[20] = { 0, 1, 7, 8, 9, 3, 4, 5, 10, 16, 17, 18, 12, 13, 14, 34, 35, 36, 30, 31 };
char lbl_1_data_226B8[] = " '()+,-";
u8 lbl_1_data_226C0[20] = { 0, 13, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 0, 0, 0 };
u8 lbl_1_data_226D4[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 12, 13, 15, 7, 8, 10, 5, 0 };
u8 lbl_1_data_226E4[16] = { 1, 12, 13, 15, 7, 8, 10, 5, 16, 23, 24, 26, 18, 19, 21, 0 };
u8 lbl_1_data_226F4[8] = { 1, 12, 13, 7, 8, 5, 16, 0 };
u8 lbl_1_data_226FC[40] = { 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0, 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0 };
u8 lbl_1_data_22724[28] = { 0, 1, 7, 8, 9, 3, 4, 5, 10, 12, 13, 14, 16, 17, 18, 38, 39, 40, 41, 42, 43, 44, 45, 29, 30, 31, 32, 33 };
char lbl_1_data_22740[] = "\"#$";
u8 lbl_1_data_22744[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 lbl_1_data_22754[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 lbl_1_data_22764[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 5, 7, 8, 10, 12, 13, 15, 0 };
u8 lbl_1_data_22774[8] = { 16, 1, 5, 7, 8, 12, 13, 0 };
u8 lbl_1_data_2277C[40] = { 1, 6, 7, 8, 5, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0, 1, 6, 7, 8, 5, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0 };
u8 lbl_1_data_227A4[24] = { 0, 15, 16, 17, 18, 11, 12, 13, 14, 1, 3, 4, 5, 7, 8, 9, 34, 35, 36, 30, 31, 32, 43, 44 };
u8 lbl_1_data_227BC[4] = { 45, 39, 40, 41 };
u8 lbl_1_data_227C0[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 lbl_1_data_227D0[16] = { 1, 7, 8, 3, 5, 12, 13, 16, 23, 24, 26, 18, 19, 21, 0, 0 };
u8 lbl_1_data_227E0[16] = { 0, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 0 };
u8 lbl_1_data_227F0[16] = { 1, 7, 8, 10, 3, 5, 12, 13, 15, 16, 23, 24, 26, 18, 19, 21 };
u8 lbl_1_data_22800[8] = { 1, 7, 8, 3, 5, 12, 13, 16 };
u8 lbl_1_data_22808[20] = { 1, 11, 12, 13, 3, 5, 6, 7, 8, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0 };
u8 lbl_1_data_2281C[24] = { 1, 0, 0, 0, 1, 11, 12, 13, 3, 5, 6, 7, 8, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0 };
u8 lbl_1_data_22834[16] = { 0, 25, 26, 27, 21, 22, 23, 39, 40, 41, 43, 44, 45, 30, 31, 32 };
char lbl_1_data_22844[] = "\"#$.0/";
u8 lbl_1_data_2284C[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 lbl_1_data_2285C[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 12, 13, 15, 3, 5, 7, 8, 10 };
u8 lbl_1_data_2286C[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 12, 13, 15, 3, 5, 7, 8, 10 };
u8 lbl_1_data_2287C[8] = { 16, 1, 12, 13, 5, 7, 8, 0 };
u8 lbl_1_data_22884[40] = { 1, 11, 12, 13, 6, 7, 8, 3, 5, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0, 1, 11, 12, 13, 6, 7, 8, 3, 5, 16, 18, 19, 21, 22, 23, 24, 26, 27, 0, 0 };
u8 lbl_1_data_228AC[32] = { 0, 1, 3, 4, 5, 7, 8, 9, 10, 12, 13, 14, 16, 17, 18, 20, 21, 22, 23, 24, 25, 26, 27, 33, 34, 35, 36, 29, 30, 31, 32, 0 };
u8 lbl_1_data_228CC[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 lbl_1_data_228DC[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 12, 13, 15, 7, 8, 10, 5, 0 };
u8 lbl_1_data_228EC[16] = { 16, 18, 19, 21, 23, 24, 26, 1, 12, 13, 15, 7, 8, 10, 5, 0 };
u8 lbl_1_data_228FC[8] = { 16, 1, 12, 13, 7, 8, 5, 0 };
u8 lbl_1_data_22904[40] = { 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0, 1, 5, 6, 7, 8, 11, 12, 13, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0 };
u8 lbl_1_data_2292C[28] = { 0, 1, 7, 8, 9, 3, 4, 5, 10, 16, 17, 18, 12, 13, 14, 19, 25, 26, 27, 21, 22, 23, 29, 30, 31, 32, 33, 34 };
char lbl_1_data_22948[] = "#$";
u8 lbl_1_data_2294C[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 lbl_1_data_2295C[8] = { 2, 11, 12, 6, 7, 0, 0, 0 };
u8 lbl_1_data_22964[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 3, 5, 7, 8, 10, 12, 13, 15 };
u8 lbl_1_data_22974[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 3, 5, 7, 8, 10, 12, 13, 15 };
u8 lbl_1_data_22984[8] = { 16, 1, 5, 7, 8, 12, 13, 0 };
u8 lbl_1_data_2298C[40] = { 1, 11, 12, 13, 6, 7, 8, 5, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0, 1, 11, 12, 13, 6, 7, 8, 5, 16, 23, 24, 26, 27, 18, 19, 21, 22, 0, 0, 0 };
u8 lbl_1_data_229B4[36] = { 0, 1, 7, 8, 9, 3, 4, 5, 10, 16, 17, 18, 12, 13, 14, 19, 25, 26, 27, 21, 22, 23, 43, 44, 45, 39, 40, 41, 34, 35, 36, 30, 31, 32, 48, 47 };
u8 lbl_1_data_229D8[16] = { 0, 14, 15, 16, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12 };
u8 lbl_1_data_229E8[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 12, 13, 15, 7, 8, 10, 3, 5 };
u8 lbl_1_data_229F8[16] = { 16, 23, 24, 26, 18, 19, 21, 1, 12, 13, 15, 7, 8, 10, 3, 5 };
u8 lbl_1_data_22A08[8] = { 16, 1, 12, 13, 7, 8, 5, 0 };
u8 lbl_1_data_22A10[4] = { 1, 0, 0, 0 };
u8 lbl_1_data_22A14[4] = { 12, 0, 0, 0 };
u8 lbl_1_data_22A18[4] = { 7, 0, 0, 0 };
char lbl_1_data_22A1C[] = "BODY";
char lbl_1_data_22A24[] = "FACE";
char lbl_1_data_22A2C[] = "HANDL";
char lbl_1_data_22A34[] = "HANDR";
char lbl_1_data_22A3C[] = "KATAATE";
char lbl_1_data_22A44[] = "_BOARD";
CharacterPart lbl_1_data_22A4C[6] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_21A3C }, { 0, 5, lbl_1_data_22A24, lbl_1_data_21A64 }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_21A80 }, { 0, 15, lbl_1_data_22A34, lbl_1_data_21A80 }, { 0, 0, lbl_1_data_22A3C, lbl_1_data_22A14 }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart lbl_1_data_22B24[5] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_215F0 }, { 0, 5, lbl_1_data_22A24, lbl_1_data_21618 }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_21628 }, { 0, 15, lbl_1_data_22A34, lbl_1_data_21628 }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart lbl_1_data_22BD8[5] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_21CB4 }, { 0, 5, lbl_1_data_22A24, lbl_1_data_21CDC }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_21CF4 }, { 0, 15, lbl_1_data_22A34, lbl_1_data_21CF4 }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart lbl_1_data_22C8C[5] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_22334 }, { 0, 5, lbl_1_data_22A24, lbl_1_data_2235C }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_22360 }, { 0, 15, lbl_1_data_22A34, lbl_1_data_22360 }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart lbl_1_data_22D40[5] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_22884 }, { 0, 5, lbl_1_data_22A24, lbl_1_data_228AC }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_228CC }, { 0, 15, lbl_1_data_22A34, lbl_1_data_228CC }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
char lbl_1_data_22DF4[] = "KATAATE_R";
char lbl_1_data_22E00[] = "KATAATE_L";
CharacterPart lbl_1_data_22E0C[7] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_21F04 }, { 0, 5, lbl_1_data_22A24, lbl_1_data_21F2C }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_21F50 }, { 0, 15, lbl_1_data_22A34, lbl_1_data_21F50 }, { 0, 0, lbl_1_data_22DF4, lbl_1_data_22A14 }, { 0, 0, lbl_1_data_22E00, lbl_1_data_22A18 }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart lbl_1_data_22F08[5] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_21E08 }, { 0, 5, lbl_1_data_22A24, lbl_1_data_21E30 }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_21E54 }, { 0, 15, lbl_1_data_22A34, lbl_1_data_21E54 }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart lbl_1_data_22FBC[3] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_222A0 }, { 0, 5, lbl_1_data_22A24, lbl_1_data_222D8 }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart lbl_1_data_23028[5] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_21660 }, { 0, 5, lbl_1_data_22A24, lbl_1_data_216A8 }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_216C0 }, { 0, 15, lbl_1_data_22A34, lbl_1_data_216C0 }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart lbl_1_data_230DC[5] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_2193C }, { 0, 5, lbl_1_data_22A24, lbl_1_data_21964 }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_21980 }, { 0, 15, lbl_1_data_22A34, lbl_1_data_21980 }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
char lbl_1_data_23190[] = "_STICK";
CharacterPart lbl_1_data_23198[6] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_2221C }, { 0, 5, lbl_1_data_22A24, lbl_1_data_22244 }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_22264 }, { 0, 15, lbl_1_data_22A34, lbl_1_data_22264 }, { 0, 0, lbl_1_data_23190, lbl_1_data_22274 }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart lbl_1_data_23270[5] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_2255C }, { 0, 5, lbl_1_data_22A24, lbl_1_data_22584 }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_225AC }, { 0, 15, lbl_1_data_22A34, lbl_1_data_225AC }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart lbl_1_data_23324[7] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_2146C }, { 0, 5, lbl_1_data_22A24, lbl_1_data_21494 }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_214B4 }, { 0, 15, lbl_1_data_22A34, lbl_1_data_214B4 }, { 0, 0, lbl_1_data_22DF4, lbl_1_data_22A14 }, { 0, 0, lbl_1_data_22E00, lbl_1_data_22A18 }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
char lbl_1_data_23420[] = "_MEKA";
CharacterPart lbl_1_data_23428[6] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_22904 }, { 0, 5, lbl_1_data_22A24, lbl_1_data_2292C }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_2294C }, { 0, 15, lbl_1_data_22A34, lbl_1_data_2294C }, { 0, 0, lbl_1_data_23420, lbl_1_data_2295C }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart lbl_1_data_23500[7] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_213EC }, { 0, 5, lbl_1_data_22A24, lbl_1_data_21414 }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_21434 }, { 0, 15, lbl_1_data_22A34, lbl_1_data_21434 }, { 0, 0, lbl_1_data_22DF4, lbl_1_data_22A14 }, { 0, 0, lbl_1_data_22E00, lbl_1_data_22A18 }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart lbl_1_data_235FC[5] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_21F88 }, { 0, 5, lbl_1_data_22A24, lbl_1_data_21FB0 }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_21FD4 }, { 0, 15, lbl_1_data_22A34, lbl_1_data_21FD4 }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
char lbl_1_data_236B0[] = "_OWL";
CharacterPart lbl_1_data_236B8[6] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_2135C }, { 0, 5, lbl_1_data_22A24, lbl_1_data_21384 }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_213A0 }, { 0, 15, lbl_1_data_22A34, lbl_1_data_213A0 }, { 0, 0, lbl_1_data_236B0, lbl_1_data_213B0 }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart lbl_1_data_23790[5] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_2200C }, { 0, 5, lbl_1_data_22A24, lbl_1_data_2203C }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_22058 }, { 0, 15, lbl_1_data_22A34, lbl_1_data_22058 }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart lbl_1_data_23844[5] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_21C38 }, { 0, 5, lbl_1_data_22A24, lbl_1_data_21C60 }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_21C7C }, { 0, 15, lbl_1_data_22A34, lbl_1_data_21C7C }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart lbl_1_data_238F8[5] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_22120 }, { 0, 5, lbl_1_data_22A24, lbl_1_data_22148 }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_22160 }, { 0, 15, lbl_1_data_22A34, lbl_1_data_22160 }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart lbl_1_data_239AC[5] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_21D30 }, { 0, 5, lbl_1_data_22A24, lbl_1_data_21D58 }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_21D70 }, { 0, 15, lbl_1_data_22A34, lbl_1_data_21D70 }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart lbl_1_data_23A60[5] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_21E8C }, { 0, 5, lbl_1_data_22A24, lbl_1_data_21EB4 }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_21ECC }, { 0, 15, lbl_1_data_22A34, lbl_1_data_21ECC }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart lbl_1_data_23B14[5] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_21574 }, { 0, 5, lbl_1_data_22A24, lbl_1_data_2159C }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_215B8 }, { 0, 15, lbl_1_data_22A34, lbl_1_data_215B8 }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart lbl_1_data_23BC8[5] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_2267C }, { 0, 5, lbl_1_data_22A24, lbl_1_data_226A4 }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_226C0 }, { 0, 15, lbl_1_data_22A34, lbl_1_data_226C0 }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart lbl_1_data_23C7C[5] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_22198 }, { 0, 5, lbl_1_data_22A24, lbl_1_data_221C0 }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_221E4 }, { 0, 15, lbl_1_data_22A34, lbl_1_data_221E4 }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart lbl_1_data_23D30[5] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_21BAC }, { 0, 5, lbl_1_data_22A24, lbl_1_data_21BD4 }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_21BF0 }, { 0, 15, lbl_1_data_22A34, lbl_1_data_21BF0 }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart lbl_1_data_23DE4[5] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_2277C }, { 0, 5, lbl_1_data_22A24, lbl_1_data_227A4 }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_227C0 }, { 0, 15, lbl_1_data_22A34, lbl_1_data_227C0 }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart lbl_1_data_23E98[5] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_219C0 }, { 0, 5, lbl_1_data_22A24, lbl_1_data_219E8 }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_21A04 }, { 0, 15, lbl_1_data_22A34, lbl_1_data_21A04 }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart lbl_1_data_23F4C[5] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_2298C }, { 0, 5, lbl_1_data_22A24, lbl_1_data_229B4 }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_229D8 }, { 0, 15, lbl_1_data_22A34, lbl_1_data_229D8 }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart lbl_1_data_24000[5] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_214EC }, { 0, 5, lbl_1_data_22A24, lbl_1_data_21514 }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_2153C }, { 0, 15, lbl_1_data_22A34, lbl_1_data_2153C }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart lbl_1_data_240B4[5] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_21AB8 }, { 0, 5, lbl_1_data_22A24, lbl_1_data_21AD8 }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_21ADC }, { 0, 15, lbl_1_data_22A34, lbl_1_data_21ADC }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart lbl_1_data_24168[5] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_224E4 }, { 0, 5, lbl_1_data_22A24, lbl_1_data_22514 }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_22520 }, { 0, 15, lbl_1_data_22A34, lbl_1_data_22520 }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart lbl_1_data_2421C[7] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_22404 }, { 0, 5, lbl_1_data_22A24, lbl_1_data_2242C }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_22454 }, { 0, 15, lbl_1_data_22A34, lbl_1_data_22454 }, { 0, 0, lbl_1_data_22DF4, lbl_1_data_22A14 }, { 0, 0, lbl_1_data_22E00, lbl_1_data_22A18 }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
char lbl_1_data_24318[] = "_KATANA";
CharacterPart lbl_1_data_24320[6] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_21798 }, { 0, 5, lbl_1_data_22A24, lbl_1_data_217C0 }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_217E8 }, { 0, 15, lbl_1_data_22A34, lbl_1_data_217E8 }, { 0, 0, lbl_1_data_24318, lbl_1_data_217F8 }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart lbl_1_data_243F8[5] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_2248C }, { 0, 5, lbl_1_data_22A24, lbl_1_data_224AC }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_224B4 }, { 0, 15, lbl_1_data_22A34, lbl_1_data_224B4 }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart lbl_1_data_244AC[5] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_21830 }, { 0, 5, lbl_1_data_22A24, lbl_1_data_21860 }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_21878 }, { 0, 15, lbl_1_data_22A34, lbl_1_data_21878 }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart lbl_1_data_24560[6] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_218B8 }, { 0, 5, lbl_1_data_22A24, lbl_1_data_218D8 }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_21900 }, { 0, 15, lbl_1_data_22A34, lbl_1_data_21900 }, { 0, 0, lbl_1_data_23190, lbl_1_data_21910 }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
char lbl_1_data_24638[] = "_OP";
CharacterPart lbl_1_data_2463C[6] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_223A0 }, { 0, 5, lbl_1_data_22A24, lbl_1_data_223CC }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_223D0 }, { 0, 15, lbl_1_data_22A34, lbl_1_data_223D0 }, { 0, 0, lbl_1_data_24638, lbl_1_data_223B4 }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart lbl_1_data_24714[5] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_21700 }, { 0, 5, lbl_1_data_22A24, lbl_1_data_21728 }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_2174C }, { 0, 15, lbl_1_data_22A34, lbl_1_data_2174C }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart lbl_1_data_247C8[5] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_225E4 }, { 0, 5, lbl_1_data_22A24, lbl_1_data_2260C }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_22630 }, { 0, 15, lbl_1_data_22A34, lbl_1_data_22630 }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart lbl_1_data_2487C[5] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_21B14 }, { 0, 5, lbl_1_data_22A24, lbl_1_data_21B3C }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_21B60 }, { 0, 15, lbl_1_data_22A34, lbl_1_data_21B60 }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart lbl_1_data_24930[5] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_22098 }, { 0, 5, lbl_1_data_22A24, lbl_1_data_220C0 }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_220E8 }, { 0, 15, lbl_1_data_22A34, lbl_1_data_220E8 }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
char lbl_1_data_249E4[] = "_CARD_JOKER01";
char lbl_1_data_249F4[] = "_CARD_JOKER02";
char lbl_1_data_24A04[] = "_CARD_JOKER03";
char lbl_1_data_24A14[] = "_CARD_JOKER04";
char lbl_1_data_24A24[] = "_CARD_ACE01";
char lbl_1_data_24A30[] = "_CARD_ACE02";
char lbl_1_data_24A3C[] = "_CARD_ACE03";
char lbl_1_data_24A48[] = "_CARD_ACE04";
char lbl_1_data_24A54[] = "_BALL01";
char lbl_1_data_24A5C[] = "_BALL02";
char lbl_1_data_24A64[] = "_BALL03";
char lbl_1_data_24A6C[] = "_BALL04";
char lbl_1_data_24A74[] = "_BALL05";
char lbl_1_data_24A7C[] = "_BALL06";
char lbl_1_data_24A84[] = "_BALL07";
char lbl_1_data_24A8C[] = "_BALL08";
CharacterPart lbl_1_data_24A94[21] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_22808 }, { 0, 5, lbl_1_data_22A24, lbl_1_data_22834 }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_2284C }, { 0, 15, lbl_1_data_22A34, lbl_1_data_2284C }, { 0, 0, lbl_1_data_249E4, lbl_1_data_2281C }, { 0, 0, lbl_1_data_249F4, lbl_1_data_2281C }, { 0, 0, lbl_1_data_24A04, lbl_1_data_2281C }, { 0, 0, lbl_1_data_24A14, lbl_1_data_2281C }, { 0, 0, lbl_1_data_24A24, lbl_1_data_2281C }, { 0, 0, lbl_1_data_24A30, lbl_1_data_2281C }, { 0, 0, lbl_1_data_24A3C, lbl_1_data_2281C }, { 0, 0, lbl_1_data_24A48, lbl_1_data_2281C }, { 0, 0, lbl_1_data_24A54, lbl_1_data_2281C }, { 0, 0, lbl_1_data_24A5C, lbl_1_data_2281C }, { 0, 0, lbl_1_data_24A64, lbl_1_data_2281C }, { 0, 0, lbl_1_data_24A6C, lbl_1_data_2281C }, { 0, 0, lbl_1_data_24A74, lbl_1_data_2281C }, { 0, 0, lbl_1_data_24A7C, lbl_1_data_2281C }, { 0, 0, lbl_1_data_24A84, lbl_1_data_2281C }, { 0, 0, lbl_1_data_24A8C, lbl_1_data_2281C }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart lbl_1_data_24D88[5] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_226FC }, { 0, 5, lbl_1_data_22A24, lbl_1_data_22724 }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_22744 }, { 0, 15, lbl_1_data_22A34, lbl_1_data_22744 }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart lbl_1_data_24E3C[5] = { { 0, 0, lbl_1_data_22A1C, lbl_1_data_21DA8 }, { 0, 5, lbl_1_data_22A24, lbl_1_data_21DBC }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_21DD0 }, { 0, 15, lbl_1_data_22A34, lbl_1_data_21DD0 }, { 0, 0, lbl_1_data_22A44, lbl_1_data_22A10 } };  /* fzgx-allow: A2 retail table words, not addresses */
char lbl_1_data_24EF0[] = "c_hara";
CharacterPart lbl_1_data_24EF8[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21A90 } };
CharacterPart lbl_1_data_24F1C[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21638 } };
CharacterPart lbl_1_data_24F40[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21D08 } };
CharacterPart lbl_1_data_24F64[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_22374 } };
CharacterPart lbl_1_data_24F88[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_228DC } };
CharacterPart lbl_1_data_24FAC[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21F60 } };
CharacterPart lbl_1_data_24FD0[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_222F4 } };
CharacterPart lbl_1_data_24FF4[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_216D0 } };
CharacterPart lbl_1_data_25018[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21990 } };
CharacterPart lbl_1_data_2503C[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21E64 } };
CharacterPart lbl_1_data_25060[2] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_22278 }, { 0, 0, lbl_1_data_23190, lbl_1_data_22274 } };
CharacterPart lbl_1_data_250A8[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_225BC } };
CharacterPart lbl_1_data_250CC[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_214C4 } };
CharacterPart lbl_1_data_250F0[2] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_22964 }, { 0, 0, lbl_1_data_23420, lbl_1_data_2295C } };
CharacterPart lbl_1_data_25138[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21444 } };
CharacterPart lbl_1_data_2515C[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21FE4 } };
CharacterPart lbl_1_data_25180[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_22068 } };
CharacterPart lbl_1_data_251A4[2] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_213C4 }, { 0, 0, lbl_1_data_236B0, lbl_1_data_213B0 } };
CharacterPart lbl_1_data_251EC[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21C8C } };
CharacterPart lbl_1_data_25210[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_22170 } };
CharacterPart lbl_1_data_25234[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21D80 } };
CharacterPart lbl_1_data_25258[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21EDC } };
CharacterPart lbl_1_data_2527C[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_215C8 } };
CharacterPart lbl_1_data_252A0[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_226D4 } };
CharacterPart lbl_1_data_252C4[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_221F4 } };
CharacterPart lbl_1_data_252E8[3] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21C00 }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_21C10 }, { 0, 15, lbl_1_data_22A34, lbl_1_data_21C10 } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart lbl_1_data_25354[3] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_227D0 }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_227E0 }, { 0, 15, lbl_1_data_22A34, lbl_1_data_227E0 } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart lbl_1_data_253C0[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21A14 } };
CharacterPart lbl_1_data_253E4[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_229E8 } };
CharacterPart lbl_1_data_25408[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21AEC } };
CharacterPart lbl_1_data_2542C[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_2154C } };
CharacterPart lbl_1_data_25450[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_22528 } };
CharacterPart lbl_1_data_25474[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_22464 } };
CharacterPart lbl_1_data_25498[2] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_217FC }, { 0, 0, lbl_1_data_24318, lbl_1_data_217F8 } };
CharacterPart lbl_1_data_254E0[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_224B8 } };
CharacterPart lbl_1_data_25504[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21888 } };
CharacterPart lbl_1_data_25528[2] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21914 }, { 0, 0, lbl_1_data_23190, lbl_1_data_21910 } };
CharacterPart lbl_1_data_25570[2] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_223DC }, { 0, 0, lbl_1_data_24638, lbl_1_data_223B4 } };
CharacterPart lbl_1_data_255B8[3] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_2175C }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_2176C }, { 0, 15, lbl_1_data_22A34, lbl_1_data_2176C } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart lbl_1_data_25624[3] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_22640 }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_22650 }, { 0, 15, lbl_1_data_22A34, lbl_1_data_22650 } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart lbl_1_data_25690[3] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21B70 }, { 0, 10, lbl_1_data_22A2C, lbl_1_data_21B80 }, { 0, 15, lbl_1_data_22A34, lbl_1_data_21B80 } };  /* fzgx-allow: A2 retail table words, not addresses */
CharacterPart lbl_1_data_256FC[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_220F8 } };
CharacterPart lbl_1_data_25720[17] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_2285C }, { 0, 0, lbl_1_data_249E4, lbl_1_data_2281C }, { 0, 0, lbl_1_data_249F4, lbl_1_data_2281C }, { 0, 0, lbl_1_data_24A04, lbl_1_data_2281C }, { 0, 0, lbl_1_data_24A14, lbl_1_data_2281C }, { 0, 0, lbl_1_data_24A24, lbl_1_data_2281C }, { 0, 0, lbl_1_data_24A30, lbl_1_data_2281C }, { 0, 0, lbl_1_data_24A3C, lbl_1_data_2281C }, { 0, 0, lbl_1_data_24A48, lbl_1_data_2281C }, { 0, 0, lbl_1_data_24A54, lbl_1_data_2281C }, { 0, 0, lbl_1_data_24A5C, lbl_1_data_2281C }, { 0, 0, lbl_1_data_24A64, lbl_1_data_2281C }, { 0, 0, lbl_1_data_24A6C, lbl_1_data_2281C }, { 0, 0, lbl_1_data_24A74, lbl_1_data_2281C }, { 0, 0, lbl_1_data_24A7C, lbl_1_data_2281C }, { 0, 0, lbl_1_data_24A84, lbl_1_data_2281C }, { 0, 0, lbl_1_data_24A8C, lbl_1_data_2281C } };
CharacterPart lbl_1_data_25984[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_22754 } };
CharacterPart lbl_1_data_259A8[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21DE0 } };
CharacterPart lbl_1_data_259CC[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21AA0 } };
CharacterPart lbl_1_data_259F0[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21648 } };
CharacterPart lbl_1_data_25A14[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21D18 } };
CharacterPart lbl_1_data_25A38[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_22384 } };
CharacterPart lbl_1_data_25A5C[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_228EC } };
CharacterPart lbl_1_data_25A80[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21F70 } };
CharacterPart lbl_1_data_25AA4[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_22310 } };
CharacterPart lbl_1_data_25AC8[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_216E4 } };
CharacterPart lbl_1_data_25AEC[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_219A4 } };
CharacterPart lbl_1_data_25B10[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21E74 } };
CharacterPart lbl_1_data_25B34[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_22288 } };
CharacterPart lbl_1_data_25B58[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_225CC } };
CharacterPart lbl_1_data_25B7C[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_214D4 } };
CharacterPart lbl_1_data_25BA0[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_22974 } };
CharacterPart lbl_1_data_25BC4[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21454 } };
CharacterPart lbl_1_data_25BE8[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21FF4 } };
CharacterPart lbl_1_data_25C0C[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_2207C } };
CharacterPart lbl_1_data_25C30[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_213D4 } };
CharacterPart lbl_1_data_25C54[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21C9C } };
CharacterPart lbl_1_data_25C78[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_22180 } };
CharacterPart lbl_1_data_25C9C[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21D90 } };
CharacterPart lbl_1_data_25CC0[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21EEC } };
CharacterPart lbl_1_data_25CE4[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_215D8 } };
CharacterPart lbl_1_data_25D08[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_226E4 } };
CharacterPart lbl_1_data_25D2C[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_22204 } };
CharacterPart lbl_1_data_25D50[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21C20 } };
CharacterPart lbl_1_data_25D74[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_227F0 } };
CharacterPart lbl_1_data_25D98[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21A24 } };
CharacterPart lbl_1_data_25DBC[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_229F8 } };
CharacterPart lbl_1_data_25DE0[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21AFC } };
CharacterPart lbl_1_data_25E04[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_2155C } };
CharacterPart lbl_1_data_25E28[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_2253C } };
CharacterPart lbl_1_data_25E4C[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_22474 } };
CharacterPart lbl_1_data_25E70[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21810 } };
CharacterPart lbl_1_data_25E94[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_224C8 } };
CharacterPart lbl_1_data_25EB8[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_2189C } };
CharacterPart lbl_1_data_25EDC[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21924 } };
CharacterPart lbl_1_data_25F00[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_223EC } };
CharacterPart lbl_1_data_25F24[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_2177C } };
CharacterPart lbl_1_data_25F48[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_22660 } };
CharacterPart lbl_1_data_25F6C[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21B90 } };
CharacterPart lbl_1_data_25F90[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_22108 } };
CharacterPart lbl_1_data_25FB4[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_2286C } };
CharacterPart lbl_1_data_25FD8[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_22764 } };
CharacterPart lbl_1_data_25FFC[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21DF0 } };
CharacterPart lbl_1_data_26020[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21AB0 } };
CharacterPart lbl_1_data_26044[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21658 } };
CharacterPart lbl_1_data_26068[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21D28 } };
CharacterPart lbl_1_data_2608C[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_22394 } };
CharacterPart lbl_1_data_260B0[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_228FC } };
CharacterPart lbl_1_data_260D4[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21F80 } };
CharacterPart lbl_1_data_260F8[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_2232C } };
CharacterPart lbl_1_data_2611C[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_216F8 } };
CharacterPart lbl_1_data_26140[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_219B8 } };
CharacterPart lbl_1_data_26164[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21E84 } };
CharacterPart lbl_1_data_26188[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_22298 } };
CharacterPart lbl_1_data_261AC[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_225DC } };
CharacterPart lbl_1_data_261D0[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_214E4 } };
CharacterPart lbl_1_data_261F4[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_22984 } };
CharacterPart lbl_1_data_26218[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21464 } };
CharacterPart lbl_1_data_2623C[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_22004 } };
CharacterPart lbl_1_data_26260[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_22090 } };
CharacterPart lbl_1_data_26284[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_213E4 } };
CharacterPart lbl_1_data_262A8[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21CAC } };
CharacterPart lbl_1_data_262CC[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_22190 } };
CharacterPart lbl_1_data_262F0[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21DA0 } };
CharacterPart lbl_1_data_26314[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21EFC } };
CharacterPart lbl_1_data_26338[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_215E8 } };
CharacterPart lbl_1_data_2635C[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_226F4 } };
CharacterPart lbl_1_data_26380[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_22214 } };
CharacterPart lbl_1_data_263A4[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21C30 } };
CharacterPart lbl_1_data_263C8[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_22800 } };
CharacterPart lbl_1_data_263EC[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21A34 } };
CharacterPart lbl_1_data_26410[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_22A08 } };
CharacterPart lbl_1_data_26434[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21B0C } };
CharacterPart lbl_1_data_26458[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_2156C } };
CharacterPart lbl_1_data_2647C[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_22550 } };
CharacterPart lbl_1_data_264A0[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_22484 } };
CharacterPart lbl_1_data_264C4[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21824 } };
CharacterPart lbl_1_data_264E8[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_224D8 } };
CharacterPart lbl_1_data_2650C[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_218B0 } };
CharacterPart lbl_1_data_26530[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21934 } };
CharacterPart lbl_1_data_26554[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_223FC } };
CharacterPart lbl_1_data_26578[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_2178C } };
CharacterPart lbl_1_data_2659C[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_22670 } };
CharacterPart lbl_1_data_265C0[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21BA0 } };
CharacterPart lbl_1_data_265E4[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_22118 } };
CharacterPart lbl_1_data_26608[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_2287C } };
CharacterPart lbl_1_data_2662C[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_22774 } };
CharacterPart lbl_1_data_26650[1] = { { 0, 0, lbl_1_data_24EF0, lbl_1_data_21E00 } };
u32 lbl_1_data_26674[45] = { 0xF4000000, 0xFC000000, 0xF4000000, 0xF4000000, 0xF4000000, 0xF4000000, 0xF4000000, 0xB4000000, 0xF4000000, 0xF4000000, 0xF4000000, 0xFC000000, 0xF4000000, 0xFC000000, 0xF4000000, 0xF4000000, 0xF4000000, 0xF4000000, 0xFC000000, 0xF4000000, 0xFC000000, 0xF4000000, 0xF4000000, 0xF4000000, 0xF4000000, 0xF4000000, 0xF4000000, 0xFC000000, 0xF4000000, 0xF4000000, 0xF4000000, 0xF4000000, 0xF4000000, 0xF4000000, 0xF4000000, 0xFC000000, 0xFC000000, 0xFC000000, 0xF4000000, 0xF4000000, 0xF4000000, 0xF4000000, 0xF4000000, 0xF4000000, 0xF0000000 };
CharacterPart *lbl_1_data_26728[45] = { lbl_1_data_240B4, lbl_1_data_22E0C, lbl_1_data_22D40, lbl_1_data_23500, lbl_1_data_22BD8, lbl_1_data_22C8C, lbl_1_data_22A4C, lbl_1_data_22FBC, lbl_1_data_23E98, lbl_1_data_23A60, lbl_1_data_24000, lbl_1_data_235FC, lbl_1_data_23F4C, lbl_1_data_22F08, lbl_1_data_24168, lbl_1_data_23844, lbl_1_data_239AC, lbl_1_data_23324, lbl_1_data_23790, lbl_1_data_236B8, lbl_1_data_23C7C, lbl_1_data_23DE4, lbl_1_data_23198, lbl_1_data_238F8, lbl_1_data_23B14, lbl_1_data_23428, lbl_1_data_230DC, lbl_1_data_23270, lbl_1_data_23028, lbl_1_data_23BC8, lbl_1_data_22B24, lbl_1_data_24560, lbl_1_data_244AC, lbl_1_data_24714, lbl_1_data_24A94, lbl_1_data_24320, lbl_1_data_2421C, lbl_1_data_24930, lbl_1_data_2463C, lbl_1_data_243F8, lbl_1_data_24D88, lbl_1_data_23D30, lbl_1_data_247C8, lbl_1_data_2487C, lbl_1_data_24E3C };
s32 lbl_1_data_267DC[45] = { 0x5, 0x7, 0x5, 0x7, 0x5, 0x5, 0x6, 0x3, 0x5, 0x5, 0x5, 0x5, 0x5, 0x5, 0x5, 0x5, 0x5, 0x7, 0x5, 0x6, 0x5, 0x5, 0x6, 0x5, 0x5, 0x6, 0x5, 0x5, 0x5, 0x5, 0x5, 0x6, 0x5, 0x5, 0x15, 0x6, 0x7, 0x5, 0x6, 0x5, 0x5, 0x5, 0x5, 0x5, 0x5 };
CharacterPart *lbl_1_data_26890[45] = { lbl_1_data_25408, lbl_1_data_24FAC, lbl_1_data_24F88, lbl_1_data_25138, lbl_1_data_24F40, lbl_1_data_24F64, lbl_1_data_24EF8, lbl_1_data_24FD0, lbl_1_data_253C0, lbl_1_data_25258, lbl_1_data_2542C, lbl_1_data_2515C, lbl_1_data_253E4, lbl_1_data_2503C, lbl_1_data_25450, lbl_1_data_251EC, lbl_1_data_25234, lbl_1_data_250CC, lbl_1_data_25180, lbl_1_data_251A4, lbl_1_data_252C4, lbl_1_data_25354, lbl_1_data_25060, lbl_1_data_25210, lbl_1_data_2527C, lbl_1_data_250F0, lbl_1_data_25018, lbl_1_data_250A8, lbl_1_data_24FF4, lbl_1_data_252A0, lbl_1_data_24F1C, lbl_1_data_25528, lbl_1_data_25504, lbl_1_data_255B8, lbl_1_data_25720, lbl_1_data_25498, lbl_1_data_25474, lbl_1_data_256FC, lbl_1_data_25570, lbl_1_data_254E0, lbl_1_data_25984, lbl_1_data_252E8, lbl_1_data_25624, lbl_1_data_25690, lbl_1_data_259A8 };
s32 lbl_1_data_26944[45] = { 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x2, 0x1, 0x3, 0x2, 0x1, 0x1, 0x2, 0x1, 0x1, 0x1, 0x1, 0x1, 0x2, 0x1, 0x3, 0x11, 0x2, 0x1, 0x1, 0x2, 0x1, 0x1, 0x3, 0x3, 0x3, 0x1 };
CharacterPart *lbl_1_data_269F8[45] = { lbl_1_data_25DE0, lbl_1_data_25A80, lbl_1_data_25A5C, lbl_1_data_25BC4, lbl_1_data_25A14, lbl_1_data_25A38, lbl_1_data_259CC, lbl_1_data_25AA4, lbl_1_data_25D98, lbl_1_data_25CC0, lbl_1_data_25E04, lbl_1_data_25BE8, lbl_1_data_25DBC, lbl_1_data_25B10, lbl_1_data_25E28, lbl_1_data_25C54, lbl_1_data_25C9C, lbl_1_data_25B7C, lbl_1_data_25C0C, lbl_1_data_25C30, lbl_1_data_25D2C, lbl_1_data_25D74, lbl_1_data_25B34, lbl_1_data_25C78, lbl_1_data_25CE4, lbl_1_data_25BA0, lbl_1_data_25AEC, lbl_1_data_25B58, lbl_1_data_25AC8, lbl_1_data_25D08, lbl_1_data_259F0, lbl_1_data_25EDC, lbl_1_data_25EB8, lbl_1_data_25F24, lbl_1_data_25FB4, lbl_1_data_25E70, lbl_1_data_25E4C, lbl_1_data_25F90, lbl_1_data_25F00, lbl_1_data_25E94, lbl_1_data_25FD8, lbl_1_data_25D50, lbl_1_data_25F48, lbl_1_data_25F6C, lbl_1_data_25FFC };
s32 lbl_1_data_26AAC[45] = { 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1 };
CharacterPart *lbl_1_data_26B60[45] = { lbl_1_data_26434, lbl_1_data_260D4, lbl_1_data_260B0, lbl_1_data_26218, lbl_1_data_26068, lbl_1_data_2608C, lbl_1_data_26020, lbl_1_data_260F8, lbl_1_data_263EC, lbl_1_data_26314, lbl_1_data_26458, lbl_1_data_2623C, lbl_1_data_26410, lbl_1_data_26164, lbl_1_data_2647C, lbl_1_data_262A8, lbl_1_data_262F0, lbl_1_data_261D0, lbl_1_data_26260, lbl_1_data_26284, lbl_1_data_26380, lbl_1_data_263C8, lbl_1_data_26188, lbl_1_data_262CC, lbl_1_data_26338, lbl_1_data_261F4, lbl_1_data_26140, lbl_1_data_261AC, lbl_1_data_2611C, lbl_1_data_2635C, lbl_1_data_26044, lbl_1_data_26530, lbl_1_data_2650C, lbl_1_data_26578, lbl_1_data_26608, lbl_1_data_264C4, lbl_1_data_264A0, lbl_1_data_265E4, lbl_1_data_26554, lbl_1_data_264E8, lbl_1_data_2662C, lbl_1_data_263A4, lbl_1_data_2659C, lbl_1_data_265C0, lbl_1_data_26650 };
s32 lbl_1_data_26C14[45] = { 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1, 0x1 };
JointMirror lbl_1_data_26CC8[17] = { { 0x18, 0, 0, 0, 0 }, { 0x18, 0, 0, 0, 1 }, { 0x18, 0, 0, 0, 2 }, { 0x18, 0, 0, 0, 3 }, { 0x18, 0, 0, 0, 4 }, { 0x18, 0, 0, 0, 5 }, { 0x18, 0, 0, 0, 6 }, { 0x18, 0, 0, 0, 7 }, { 0x18, 0, 0, 0, 8 }, { 0x18, 0, 0, 0, 9 }, { 0x18, 0, 0, 0, 10 }, { 0x18, 0, 0, 0, 11 }, { 0x18, 0, 0, 0, 12 }, { 0x18, 0, 0, 0, 13 }, { 0x18, 0, 0, 0, 14 }, { 0x18, 0, 0, 0, 15 }, { 0x18, 0, 0, 0, 16 } };
char lbl_1_data_26D50[] = "";
char lbl_1_data_26D54[] = "_1000";
char lbl_1_data_26D5C[] = "_500";
char lbl_1_data_26D64[] = "_100";
char lbl_1_data_26D6C[] = "_3000";
char lbl_1_data_26D74[] = "_cv1";
char lbl_1_data_26D7C[] = "_cv2";
char lbl_1_data_26D84[] = "_cv3";
char lbl_1_data_26D8C[] = "LIP_A";
char lbl_1_data_26D94[] = "LIP_I";
char lbl_1_data_26D9C[] = "LIP_U";
char lbl_1_data_26DA4[] = "LIP_E";
char lbl_1_data_26DAC[] = "LIP_O";
char lbl_1_data_26DB4[] = "FACE_DEF";
char *lbl_1_data_26DC0[6] = { lbl_1_data_26D8C, lbl_1_data_26D94, lbl_1_data_26D9C, lbl_1_data_26DA4, lbl_1_data_26DAC, lbl_1_data_26DB4 };
f32 lbl_1_data_26DD8 = 50.0f;
char lbl_1_data_26DDC[] = "int_02";
char lbl_1_data_26DE4[] = "int_03";
char lbl_1_data_26DEC[] = "int_04";
char lbl_1_data_26DF4[] = "int_04_fear";
char lbl_1_data_26E00[] = "int_05_fear";
char lbl_1_data_26E0C[] = "int_14";
char lbl_1_data_26E14[] = "int_15";
char lbl_1_data_26E1C[] = "int_16";
char lbl_1_data_26E24[] = "int_18";
char lbl_1_data_26E2C[] = "int_20";
char lbl_1_data_26E34[] = "int_21";
char lbl_1_data_26E3C[] = "int_23";
char lbl_1_data_26E44[] = "int_24";
char lbl_1_data_26E4C[] = "int_27";
char lbl_1_data_26E54[] = "int_28";
char lbl_1_data_26E5C[] = "int_31";
char lbl_1_data_26E64[] = "int_33";
char lbl_1_data_26E6C[] = "int_34";
char lbl_1_data_26E74[] = "int_35";
char lbl_1_data_26E7C[] = "int_36";
char lbl_1_data_26E84[] = "int_37";
char lbl_1_data_26E8C[] = "int_50";
char lbl_1_data_26E94[] = "int_51";
char lbl_1_data_26E9C[] = "int_52";
char lbl_1_data_26EA4[] = "int_com_1";
char lbl_1_data_26EB0[] = "int_com_2";
char lbl_1_data_26EBC[] = "int_com_3";
char lbl_1_data_26EC8[] = "int_com_4";
char lbl_1_data_26ED4[] = "int_com_5";
char lbl_1_data_26EE0[] = "int_com_6";
char lbl_1_data_26EEC[] = "int_com_7";
char lbl_1_data_26EF8[] = "int_com_8";
char lbl_1_data_26F04[] = "int_com_9";
char lbl_1_data_26F10[] = "int_com_10";
char lbl_1_data_26F1C[] = "int_com2_1";
char lbl_1_data_26F28[] = "int_com2_2";
char lbl_1_data_26F34[] = "int_com2_3";
char lbl_1_data_26F40[] = "int_com2_4";
char lbl_1_data_26F4C[] = "int_com2_5";
char lbl_1_data_26F58[] = "int_com2_6";
char lbl_1_data_26F64[] = "int_com2_7";
char lbl_1_data_26F70[] = "int_com2_8";
char lbl_1_data_26F7C[] = "int_com2_9";
char lbl_1_data_26F88[] = "int_com2_10";
char *lbl_1_data_26F94[45] = { lbl_1_data_26DDC, lbl_1_data_26DE4, lbl_1_data_26DEC, lbl_1_data_26DF4, lbl_1_data_26E00, lbl_1_data_26E0C, lbl_1_data_26E14, lbl_1_data_26E1C, lbl_1_data_26E24, lbl_1_data_26E2C, lbl_1_data_26E34, lbl_1_data_26E3C, lbl_1_data_26E44, lbl_1_data_26E4C, lbl_1_data_26E54, lbl_1_data_26E5C, lbl_1_data_26E5C, lbl_1_data_26E64, lbl_1_data_26E6C, lbl_1_data_26E74, lbl_1_data_26E7C, lbl_1_data_26E84, lbl_1_data_26E8C, lbl_1_data_26E94, lbl_1_data_26E9C, lbl_1_data_26EA4, lbl_1_data_26EB0, lbl_1_data_26EBC, lbl_1_data_26EC8, lbl_1_data_26ED4, lbl_1_data_26EE0, lbl_1_data_26EEC, lbl_1_data_26EF8, lbl_1_data_26F04, lbl_1_data_26F10, lbl_1_data_26F1C, lbl_1_data_26F28, lbl_1_data_26F34, lbl_1_data_26F40, lbl_1_data_26F4C, lbl_1_data_26F58, lbl_1_data_26F64, lbl_1_data_26F70, lbl_1_data_26F7C, lbl_1_data_26F88 };
char lbl_1_data_27048[] = "gazelle_board";
char lbl_1_data_27058[] = "BOARD";
char lbl_1_data_27060[] = "jody_board";
char lbl_1_data_2706C[] = "stewart_board";
char lbl_1_data_2707C[] = "baba_board";
char lbl_1_data_27088[] = "goroh_board";
char lbl_1_data_27094[] = "pico_board";
char lbl_1_data_270A0[] = "falcon_board";
char lbl_1_data_270B0[] = "octman_board";
char lbl_1_data_270C0[] = "ead_board";
char lbl_1_data_270CC[] = "james_board";
char lbl_1_data_270D8[] = "billy_board";
char lbl_1_data_270E4[] = "kate_board";
char lbl_1_data_270F0[] = "zoda_board";
char lbl_1_data_270FC[] = "jack_board";
char lbl_1_data_27108[] = "rex_board";
char lbl_1_data_27114[] = "gordon_board";
char lbl_1_data_27124[] = "guster_board";
char lbl_1_data_27134[] = "beastman_board";
char lbl_1_data_27144[] = "leon_board";
char lbl_1_data_27150[] = "arrow_board";
char lbl_1_data_2715C[] = "mrs_board";
char lbl_1_data_27168[] = "shio_board";
char lbl_1_data_27174[] = "neelsen_board";
char lbl_1_data_27184[] = "michael_board";
char lbl_1_data_27194[] = "blood_board";
char lbl_1_data_271A0[] = "tanaka_board";
char lbl_1_data_271B0[] = "draq_board";
char lbl_1_data_271BC[] = "roger_board";
char lbl_1_data_271C8[] = "clash_board";
char lbl_1_data_271D4[] = "shadow_board";
char lbl_1_data_271E4[] = "boss_board";
char lbl_1_data_271F0[] = "don_board";
char lbl_1_data_271FC[] = "digiboy_board";
char lbl_1_data_2720C[] = "dai_board";
char lbl_1_data_27218[] = "spade_board";
char lbl_1_data_27224[] = "daigoroh_board";
char lbl_1_data_27234[] = "prisia_board";
char lbl_1_data_27244[] = "lily_board";
char lbl_1_data_27250[] = "pj_board";
char lbl_1_data_2725C[] = "qqq_board";
char lbl_1_data_27268[] = "sherlock_board";
char lbl_1_data_27278[] = "goma_board";
char lbl_1_data_27284[] = "san_board";
char lbl_1_data_27290[] = "gen_board";
char lbl_1_data_2729C[] = "tanaka_meka";
char lbl_1_data_272A8[] = "MEKA";
char lbl_1_data_272B0[] = "arrow_owl";
char lbl_1_data_272BC[] = "OWL";
char lbl_1_data_272C0[] = "neelsen_stick";
char lbl_1_data_272D0[] = "TUE";
char lbl_1_data_272D4[] = "daigoroh_katana";
char lbl_1_data_272E4[] = "KATANA";
char lbl_1_data_272EC[] = "don_stick";
char lbl_1_data_272F8[] = "pj_op";
char lbl_1_data_27300[] = "OP";
char lbl_1_data_27304[] = "spade_card_ace01";
char lbl_1_data_27318[] = "CARD_ACE01";
char lbl_1_data_27324[] = "spade_card_ace02";
char lbl_1_data_27338[] = "CARD_ACE02";
char lbl_1_data_27344[] = "spade_card_ace03";
char lbl_1_data_27358[] = "CARD_ACE03";
char lbl_1_data_27364[] = "spade_card_ace04";
char lbl_1_data_27378[] = "CARD_ACE04";
char lbl_1_data_27384[] = "spade_card_joker01";
char lbl_1_data_27398[] = "CARD_JOKER01";
char lbl_1_data_273A8[] = "spade_card_joker02";
char lbl_1_data_273BC[] = "CARD_JOKER02";
char lbl_1_data_273CC[] = "spade_card_joker03";
char lbl_1_data_273E0[] = "CARD_JOKER03";
char lbl_1_data_273F0[] = "spade_card_joker04";
char lbl_1_data_27404[] = "CARD_JOKER04";
char lbl_1_data_27414[] = "spade_ball01";
char lbl_1_data_27424[] = "BALL01";
char lbl_1_data_2742C[] = "spade_ball02";
char lbl_1_data_2743C[] = "BALL02";
char lbl_1_data_27444[] = "spade_ball03";
char lbl_1_data_27454[] = "BALL03";
char lbl_1_data_2745C[] = "spade_ball04";
char lbl_1_data_2746C[] = "BALL04";
char lbl_1_data_27474[] = "spade_ball05";
char lbl_1_data_27484[] = "BALL05";
char lbl_1_data_2748C[] = "spade_ball06";
char lbl_1_data_2749C[] = "BALL06";
char lbl_1_data_274A4[] = "spade_ball07";
char lbl_1_data_274B4[] = "BALL07";
char lbl_1_data_274BC[] = "spade_ball08";
char lbl_1_data_274CC[] = "BALL08";
PartEntry lbl_1_data_274D4[66] = { { 0x0, 0, lbl_1_data_27048, lbl_1_data_27058 }, { 0x1, 0, lbl_1_data_27060, lbl_1_data_27058 }, { 0x2, 0, lbl_1_data_2706C, lbl_1_data_27058 }, { 0x3, 0, lbl_1_data_2707C, lbl_1_data_27058 }, { 0x4, 0, lbl_1_data_27088, lbl_1_data_27058 }, { 0x5, 0, lbl_1_data_27094, lbl_1_data_27058 }, { 0x6, 0, lbl_1_data_270A0, lbl_1_data_27058 }, { 0x7, 0, lbl_1_data_270B0, lbl_1_data_27058 }, { 0x8, 0, lbl_1_data_270C0, lbl_1_data_27058 }, { 0x9, 0, lbl_1_data_270CC, lbl_1_data_27058 }, { 0xA, 0, lbl_1_data_270D8, lbl_1_data_27058 }, { 0xB, 0, lbl_1_data_270E4, lbl_1_data_27058 }, { 0xC, 0, lbl_1_data_270F0, lbl_1_data_27058 }, { 0xD, 0, lbl_1_data_270FC, lbl_1_data_27058 }, { 0xE, 0, lbl_1_data_27108, lbl_1_data_27058 }, { 0xF, 0, lbl_1_data_27114, lbl_1_data_27058 }, { 0x10, 0, lbl_1_data_27124, lbl_1_data_27058 }, { 0x11, 0, lbl_1_data_27134, lbl_1_data_27058 }, { 0x12, 0, lbl_1_data_27144, lbl_1_data_27058 }, { 0x13, 0, lbl_1_data_27150, lbl_1_data_27058 }, { 0x14, 0, lbl_1_data_2715C, lbl_1_data_27058 }, { 0x15, 0, lbl_1_data_27168, lbl_1_data_27058 }, { 0x16, 0, lbl_1_data_27174, lbl_1_data_27058 }, { 0x17, 0, lbl_1_data_27184, lbl_1_data_27058 }, { 0x18, 0, lbl_1_data_27194, lbl_1_data_27058 }, { 0x19, 0, lbl_1_data_271A0, lbl_1_data_27058 }, { 0x1A, 0, lbl_1_data_271B0, lbl_1_data_27058 }, { 0x1B, 0, lbl_1_data_271BC, lbl_1_data_27058 }, { 0x1C, 0, lbl_1_data_271C8, lbl_1_data_27058 }, { 0x1D, 0, lbl_1_data_271D4, lbl_1_data_27058 }, { 0x1E, 0, lbl_1_data_271E4, lbl_1_data_27058 }, { 0x1F, 0, lbl_1_data_271F0, lbl_1_data_27058 }, { 0x20, 0, lbl_1_data_271FC, lbl_1_data_27058 }, { 0x21, 0, lbl_1_data_2720C, lbl_1_data_27058 }, { 0x22, 0, lbl_1_data_27218, lbl_1_data_27058 }, { 0x23, 0, lbl_1_data_27224, lbl_1_data_27058 }, { 0x24, 0, lbl_1_data_27234, lbl_1_data_27058 }, { 0x25, 0, lbl_1_data_27244, lbl_1_data_27058 }, { 0x26, 0, lbl_1_data_27250, lbl_1_data_27058 }, { 0x27, 0, lbl_1_data_2725C, lbl_1_data_27058 }, { 0x28, 0, lbl_1_data_27268, lbl_1_data_27058 }, { 0x29, 0, lbl_1_data_27278, lbl_1_data_27058 }, { 0x2A, 0, lbl_1_data_27284, lbl_1_data_27058 }, { 0x2B, 0, lbl_1_data_27290, lbl_1_data_27058 }, { 0x19, 1, lbl_1_data_2729C, lbl_1_data_272A8 }, { 0x13, 1, lbl_1_data_272B0, lbl_1_data_272BC }, { 0x16, 1, lbl_1_data_272C0, lbl_1_data_272D0 }, { 0x23, 1, lbl_1_data_272D4, lbl_1_data_272E4 }, { 0x1F, 1, lbl_1_data_272EC, lbl_1_data_272D0 }, { 0x26, 1, lbl_1_data_272F8, lbl_1_data_27300 }, { 0x22, 1, lbl_1_data_27304, lbl_1_data_27318 }, { 0x22, 2, lbl_1_data_27324, lbl_1_data_27338 }, { 0x22, 3, lbl_1_data_27344, lbl_1_data_27358 }, { 0x22, 4, lbl_1_data_27364, lbl_1_data_27378 }, { 0x22, 5, lbl_1_data_27384, lbl_1_data_27398 }, { 0x22, 6, lbl_1_data_273A8, lbl_1_data_273BC }, { 0x22, 7, lbl_1_data_273CC, lbl_1_data_273E0 }, { 0x22, 8, lbl_1_data_273F0, lbl_1_data_27404 }, { 0x22, 9, lbl_1_data_27414, lbl_1_data_27424 }, { 0x22, 10, lbl_1_data_2742C, lbl_1_data_2743C }, { 0x22, 11, lbl_1_data_27444, lbl_1_data_27454 }, { 0x22, 12, lbl_1_data_2745C, lbl_1_data_2746C }, { 0x22, 13, lbl_1_data_27474, lbl_1_data_27484 }, { 0x22, 14, lbl_1_data_2748C, lbl_1_data_2749C }, { 0x22, 15, lbl_1_data_274A4, lbl_1_data_274B4 }, { 0x22, 16, lbl_1_data_274BC, lbl_1_data_274CC } };
u32 lbl_1_data_277EC = 0x42;
u32 lbl_1_data_277F0 = 0xC7382A7E;
/* TU B .rodata 3E48: the coin/card suffix tables */
static const char *const sDirs[5] = { lbl_1_data_26D50, lbl_1_data_26D50, lbl_1_data_26D54, lbl_1_data_26D5C, lbl_1_data_26D64 };
static const char *const sPacks[5] = { lbl_1_data_26D50, lbl_1_data_26D6C, lbl_1_data_26D54, lbl_1_data_26D5C, lbl_1_data_26D64 };
static const char *const sExts[4] = { lbl_1_data_26D50, lbl_1_data_26D74, lbl_1_data_26D7C, lbl_1_data_26D84 };

/* fzgx:begin fn_1_8E4A4 */
/* flag masks: the top two (or three, for special ids) bits select a variant */

#define FLAGS_HI2 (~0x3FFFFFFFu)

#define FLAGS_HI3 (~0x1FFFFFFFu)

static inline char *findPart(u32 id, u32 index) {
    u32 i;
    PartEntry *e = lbl_1_data_274D4;
    for (i = 0; i < lbl_1_data_277EC; i++) {
        if (id == e[i].id && index == e[i].index) {
            return lbl_1_data_274D4[i].name;
        }
    }
    return NULL;
}

static inline int isSpecial(s32 id) {
    return id == 0x15 || id == 0x29 || id == 0x21 || id == 0x2a || id == 0x2b;
}

void fn_1_8E4A4(s32 id, u32 flags, u32 color_mask) {
    char buf[64];

    char *name = lbl_1_data_20D1C[id];
    u32 hi;
    u32 i;
    int special;

    fn_1_96664(id, flags, color_mask);
    fn_1_956EC(id, flags);

    if (lbl_1_bss_960 == 14 && flags == 0x10000000) {
        sprintf(buf, "%s_win.mta", name);
        fn_1_96130(buf);
    } else {
        sprintf(buf, "%s_test.mta", name);
        fn_1_96130(buf);
        special = isSpecial(id);
        if ((flags & (special ? FLAGS_HI3 : FLAGS_HI2)) &&
            (lbl_1_data_26674[id] & 0x40000000)) {
            sprintf(buf, "%s_hand.mta", name);
            fn_1_96130(buf);
        }
        hi = flags & FLAGS_HI2;
        if (hi && (lbl_1_data_26674[id] & 0x20000000)) {
            sprintf(buf, "%s_face.mta", name);
            fn_1_96130(buf);
        }
        if (hi && (lbl_1_data_26674[id] & 0x10000000)) {
            sprintf(buf, "%s_lip.mta", name);
            fn_1_96130(buf);
        }
        if (hi && (lbl_1_data_26674[id] & 0x08000000)) {
            sprintf(buf, "%s_eye.mta", name);
            fn_1_96130(buf);
        }
        if ((flags & FLAGS_HI3) && (lbl_1_data_26674[id] & 0x04000000)) {
            for (i = 0; i < 20; i++) {
                sprintf(buf, "%s.mta", findPart(id, i));
                if (strcmp(buf, ".mta")) {
                    fn_1_96130(buf);
                }
            }
        }
    }
    sprintf(buf, "%s_common.mal", name);
    fn_1_96130(buf);
}
/* fzgx:end fn_1_8E4A4 */

/* fzgx:begin fn_1_8E728 */
void fn_1_8E728(Rob *rob, u8 idx) {
    s32 i;

    if (rob != 0) {
        idx %= 4;
        /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
        if ((PPC_RLWNM(rob->color_mask, ((idx + 1) & 31), 31, 31) != 0)) {
            for (i = 0; i < 5; i++) {
                AvModelArchive *v0 = rob->models[i];
                struct AvTextureList *v1 = rob->textures[i][idx];
                if (v0 != 0 && v1 != 0) {
                    fn_800713E0(v0, v1);
                }
            }
            rob->color = idx;
        }
    }
}
#undef FLAGS_HI2
#undef FLAGS_HI3
/* fzgx:end fn_1_8E728 */

/* fzgx:begin fn_1_8E7D0 */
/* VIEWS */
/* The first archive slot in use, or -1. */
static inline s32 rob_first_slot(s32 *slots) {
    s32 value = -1;
    s32 i;

    for (i = 0; i < 5; i++) {
        if (slots[i] != -1) {
            value = slots[i];
            break;
        }
    }
    return value;
}

void fn_1_8E7D0(Rob *rob, s32 idx, u32 mask, u32 mask2) {
    char *name;
    s32 i;
    u32 face;
    u32 j;
    s32 handle;
    s32 k;
    char buf[0x40];
    s32 special;

    name = lbl_1_data_20D1C[idx];
    rob->loaded = 1;
    handle = rob_first_slot(rob->archives);
    if (handle != -1) {
        fn_1_12A2B8(1);
        fn_1_12A2D0(handle);
    } else {
        fn_1_12A2B8(0);
    }
    if (mask == 0) {
        mask = 0x80000000;
    }
    rob->motion_list = 0;
    rob->motion_list_file = 0;
    rob->unk_24 = 0;
    rob->hand_motion = 0;
    rob->flags = 0;
    rob->character = idx;
    if (mask >> 31) {
        rob->lod = 0;
    } else if ((mask >> 30) & 1) {
        rob->lod = 1;
    } else if ((mask >> 29) & 1) {
        rob->lod = 2;
    } else if ((mask >> 28) & 1) {
        rob->lod = 3;
    } else if ((mask >> 27) & 1) {
        rob->lod = 4;
    } else {
        rob->lod = 0;
        mask = 0x80000000;
    }
    rob->lod_mask = mask;
    if (mask2 >> 31) {
        rob->color = 0;
    } else if ((mask2 >> 30) & 1) {
        rob->color = 1;
    } else if ((mask2 >> 29) & 1) {
        rob->color = 2;
    } else if ((mask2 >> 28) & 1) {
        rob->color = 3;
    } else {
        rob->color = 0;
        mask2 = 0x80000000;
    }
    rob->color_mask = mask2;
    rob->prev_lod = rob->lod;
    rob->rot_z = 0;
    rob->rot_x = 0;
    rob->rot_y = 0;
    {
        Vec3 zero = {0.0f, 0.0f, 0.0f};

        rob->pos = zero;
    }
    rob->height = 0.0f;
    rob->scale = 1.0f;
    for (k = 0; k < 5; k++) {
        if (k == 0) {
            rob->parts[k] = lbl_1_data_26728[idx];
            rob->part_count[k] = lbl_1_data_267DC[idx];
        } else if (k == 1) {
            rob->parts[k] = lbl_1_data_26728[idx];
            rob->part_count[k] = lbl_1_data_267DC[idx];
        } else if (k == 2) {
            rob->parts[k] = lbl_1_data_26890[idx];
            rob->part_count[k] = lbl_1_data_26944[idx];
        } else if (k == 3) {
            rob->parts[k] = lbl_1_data_269F8[idx];
            rob->part_count[k] = lbl_1_data_26AAC[idx];
        } else if (k == 4) {
            rob->parts[k] = lbl_1_data_26B60[idx];
            rob->part_count[k] = lbl_1_data_26C14[idx];
        } else {
            rob->parts[k] = 0;
            rob->part_count[k] = 0;
        }
        rob->models[k] = 0;
        rob->textures[k][0] = 0;
        rob->textures[k][1] = 0;
        rob->textures[k][2] = 0;
        rob->textures[k][3] = 0;
    }
    fn_1_96630(rob, mask, mask2);
    {
        RobSlot slot = {0};

        rob->slots[ROB_BODY] = slot;
    }
    {
        RobSlot slot = {0};

        rob->slots[ROB_HAND_R] = slot;
    }
    {
        RobSlot slot = {0};

        rob->slots[ROB_HAND_L] = slot;
    }
    {
        RobSlot slot = {0};

        rob->slots[ROB_FACE] = slot;
    }
    {
        RobSlot slot = {0};

        rob->slots[ROB_LIP] = slot;
    }
    {
        RobSlot slot = {0};

        rob->slots[ROB_EYE] = slot;
    }
    for (k = 0; k < 20; k++) {
        RobSlot slot = {0};

        rob->accessories[k] = slot;
    }
    fn_1_95950(rob);
    if (lbl_1_bss_960 == 14 && mask == 0x10000000) {
        sprintf(buf, "%s_win.mta", name);
    } else {
        sprintf(buf, "%s_test.mta", name);
    }
    fn_1_9617C(&rob->slots[ROB_BODY], buf);
    special = idx == 0x15 || idx == 0x29 || idx == 0x21 || idx == 0x2A || idx == 0x2B;
    if ((mask & (special ? (1U << 31) | (1U << 30) | (1U << 29) : (1U << 31) | (1U << 30))) && (lbl_1_data_26674[idx] & 0x40000000)) {
        sprintf(buf, "%s_hand.mta", name);
        fn_1_9617C(&rob->slots[ROB_HAND_R], buf);
        rob->slots[ROB_HAND_L].motions = rob->slots[ROB_HAND_R].motions;
        if (rob->slots[ROB_HAND_L].skeleton != NULL && rob->slots[ROB_HAND_L].motions != NULL) {
            fn_1_426E4(rob->slots[ROB_HAND_L].skeleton, rob->slots[ROB_HAND_L].motions);
        }
    }
    face = mask & ((1U << 31) | (1U << 30));
    if (face && (lbl_1_data_26674[idx] & 0x20000000)) {
        sprintf(buf, "%s_face.mta", name);
        fn_1_9617C(&rob->slots[ROB_FACE], buf);
    }
    if (face && (lbl_1_data_26674[idx] & 0x10000000)) {
        sprintf(buf, "%s_lip.mta", name);
        fn_1_9617C(&rob->slots[ROB_LIP], buf);
    }
    if (face && (lbl_1_data_26674[idx] & 0x08000000)) {
        sprintf(buf, "%s_eye.mta", name);
        fn_1_9617C(&rob->slots[ROB_EYE], buf);
    }
    if ((mask & ((1U << 31) | (1U << 30) | (1U << 29))) && (lbl_1_data_26674[idx] & 0x04000000)) {
        for (j = 0; j < 20; j++) {
            if (rob->accessories[j].skeleton != NULL) {
                sprintf(buf, "%s.mta", findPart(rob->character, j));
                if (strcmp(buf, ".mta")) {
                    fn_1_9617C(&rob->accessories[j], buf);
                }
            }
        }
    }
    sprintf(buf, "%s_common.mal", name);
    fn_1_967A8(rob, buf);
    if (rob->slots[ROB_BODY].skeleton != NULL && rob->slots[ROB_BODY].motions != NULL) {
        fn_1_933D8(rob, &rob->slots[ROB_BODY], 0);
    }
    if (rob->slots[ROB_HAND_R].skeleton != NULL && rob->slots[ROB_HAND_R].motions != NULL) {
        fn_1_934CC(rob, &rob->slots[ROB_HAND_R], "TE_R");
    }
    if (rob->slots[ROB_HAND_L].skeleton != NULL && rob->slots[ROB_HAND_L].motions != NULL) {
        fn_1_934CC(rob, &rob->slots[ROB_HAND_L], "TE_RM");
    }
    if (rob->slots[ROB_FACE].skeleton != NULL && rob->slots[ROB_FACE].motions != NULL) {
        fn_1_934CC(rob, &rob->slots[ROB_FACE], lbl_1_data_22A24);
    }
    if (rob->slots[ROB_LIP].skeleton != NULL && rob->slots[ROB_LIP].motions != NULL) {
        fn_1_934CC(rob, &rob->slots[ROB_LIP], "LIP");
    }
    if (rob->slots[ROB_EYE].skeleton != NULL && rob->slots[ROB_EYE].motions != NULL) {
        fn_1_934CC(rob, &rob->slots[ROB_EYE], "EYE");
    }
    for (i = 0; i < 20; i++) {
        if (rob->accessories[i].skeleton != NULL && rob->accessories[i].motions != NULL) {
            fn_1_934CC(rob, &rob->accessories[i], "ACCE");
        }
    }
    fn_1_107930(rob);
    fn_80008BEC(&rob->speech, 0, sizeof(RobSpeech));
    rob->blink_wait = 0;
    rob->texture_scroll[0] = 0;
    rob->texture_scroll[1] = 0;
    rob->unk_4C4 = 0;
    if (handle != -1) {
        fn_1_12A2B8(0);
    }
}
/* fzgx:end fn_1_8E7D0 */

/* fzgx:begin fn_1_8F198 */
void fn_1_8F198(Rob *rob, s32 idx, u32 mask, u32 mask2) {
    char buf[0x40];
    s32 i;
    s32 j;
    u32 size;
    char *name;
    u8 *src;
    u8 *dst;
    u32 orig;
    u32 total;

    name = lbl_1_data_20D1C[idx];
    if (mask == 0) {
        mask = 0x80000000;
    }
    if (mask2 == 0) {
        mask2 = 0x80000000;
    }
    rob->archives[0] = -1;
    rob->archives[1] = -1;
    rob->archives[2] = -1;
    rob->archives[3] = -1;
    rob->archives[4] = -1;

    for (i = 0; i < 5; i++) {
        /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
        if (!PPC_RLWNM(mask, (i + 1) & 0x1F, 31, 31)) {
            continue;
        }
        if (idx == 0x2C || i == 4) {
            continue;
        }
        strcpy(buf, "/chara/arc/");
        strcat(buf, name);
        strcat(buf, "_sel");
        switch (i) {
        case 1:
            strcat(buf, lbl_1_data_26D6C);
            break;
        case 2:
            strcat(buf, lbl_1_data_26D54);
            break;
        case 3:
            strcat(buf, lbl_1_data_26D5C);
            break;
        case 4:
            strcat(buf, lbl_1_data_26D64);
            break;
        }
        strcat(buf, ".arc.lz");
        rob->archives[i] = fn_1_12A32C(buf);
        if (rob->archives[i] == -1) {
            continue;
        }
        if (mask2 == 0x80000000 || mask2 == 0x40000000 || mask2 == 0x20000000 || mask2 == 0x10000000) {
            fn_1_12A2B8(1);
            fn_1_12A2D0(rob->archives[i]);
            fn_1_12AB38("chara");
            total = fn_80009FB4(fn_1_12A290(rob->archives[i]));
            orig = total;
            sprintf(buf, "%s%s%s.tpl", name, sDirs[i], sExts[0]);
            dst = fn_1_12A6D8(buf);
            for (j = 0; j < 4; j++) {
                sprintf(buf, "%s%s%s.tpl", name, sDirs[i], sExts[j]);
                src = fn_1_12A6D8(buf);
                size = fn_1_12AAC8(buf);
                /* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
                if (!PPC_RLWNM(mask2, (j + 1) & 0x1F, 31, 31)) {
                    total -= size;
                } else {
                    if (dst != src) {
                        fn_80008BA8(dst, src, size);
                        DCFlushRange(dst, size);
                    }
                    dst += size;
                }
            }
            if (orig != total) {
                fn_80009CAC(fn_1_12A290(rob->archives[i]), total);
            }
            fn_1_12AB38("..");
            fn_1_12A2B8(0);
        }
    }
    fn_1_8E7D0(rob, idx, mask, mask2);
}
/* fzgx:end fn_1_8F198 */

/* fzgx:begin fn_1_8F45C */
void fn_1_8F45C(Rob *rob, s32 idx, u32 mask, u32 mask2) {
    rob->archives[0] = -1;
    rob->archives[1] = -1;
    rob->archives[2] = -1;
    rob->archives[3] = -1;
    rob->archives[4] = -1;
    fn_1_8E7D0(rob, idx, mask, mask2);
}
/* fzgx:end fn_1_8F45C */

/* fzgx:begin fn_1_8F494 */
static inline void rob_free_slot(s32 *slot) {
    if (*slot != -1) {
        fn_1_12A734(*slot);
        *slot = -1;
    }
}

/* Frees the car's archive slots.
 * REVIEW NOTE: the two helpers above are inferred. Retail inlines this function in fn_1_9012C and fn_1_913FC and also
 * keeps it on its own. MWCC does both unasked only if the function is small before its own inlines are expanded; with
 * the two loop bodies as helpers it is, and all three match. F-Zero AX (disc GFZJ8P Rev C, main.dol, 800a2a4c) has the
 * same two loops and calls the function from its counterparts of both callers. */
void fn_1_8F494(Rob *rob) {
    s32 value;
    s32 k;

    if (rob->loaded != 0) {
        value = rob_first_slot(rob->archives);
        if (value != -1) {
            fn_1_12A2B8(1);
            fn_1_12A2D0(value);
        } else {
            fn_1_12A2B8(0);
        }
        fn_1_9724C(rob);
        fn_1_107C4C(rob);
        fn_1_966A0(rob);
        fn_1_95EF0(rob);
        fn_1_8F5A4(rob);
        GXInvalidateTexAll();
        for (k = 0; k < 5; k++) {
            rob_free_slot(&rob->archives[k]);
        }
        if (value != -1) {
            fn_1_12A2B8(0);
        }
        rob->loaded = 0;
    }
}
/* fzgx:end fn_1_8F494 */

/* fzgx:begin fn_1_8F5A4 */
void fn_1_8F5A4(Rob *rob) {
    u32 i;

    fn_1_961F0(&rob->slots[ROB_BODY]);
    fn_1_961F0(&rob->slots[ROB_HAND_R]);
    fn_1_961F0(&rob->slots[ROB_FACE]);
    fn_1_961F0(&rob->slots[ROB_LIP]);
    fn_1_961F0(&rob->slots[ROB_EYE]);
    for (i = 0; i < ROB_ACCESSORY_COUNT; i++) {
        fn_1_961F0(&rob->accessories[i]);
    }
    fn_1_968FC(rob);
}
/* fzgx:end fn_1_8F5A4 */

/* fzgx:begin RobExec */
/* Static helper. MWCC inlines it into RobExec. The retail link removed its out-of-line copy (strip_allow.txt). */
static void rob_open_lip(Rob *rob) {
    f32 saved = rob->slots[ROB_LIP].skeleton->blend_frame;

    rob->slots[ROB_LIP].skeleton->blend_frame = 100.0f * (1.0f - rob->speech.blend);
    fn_1_42E74(rob->slots[ROB_LIP].skeleton);
    rob->slots[ROB_LIP].skeleton->blend_frame = 1.0f + saved;
}

/* Static helper. MWCC inlines it into RobExec. The retail link removed its out-of-line copy (strip_allow.txt). */
static void rob_set_blink_wait(Rob *rob) {
    rob->blink_wait = (s32)(180.0f * (rand15() / 32767.0f));
}

static inline void fn_1_8F62C_part(Rob *rob, RobSlot *slot, u32 index) {
    MotaPose result;

    if (slot->own_motion != 0) {
        fn_1_42E74(slot->skeleton);
        {
            MotaPose init = {0xFFFF, 0xFFFF, -1.0f, 0xFFFF, 0xFFFF};

            slot->key = init;
        }
        return;
    }
    motasglist_interp_entry(rob->motion_list, index, &result);
    if (slot->key.next_motion != result.next_motion || slot->key.flags != result.flags || slot->key.value != result.value) {
        fn_1_933D8(rob, slot, result.next_motion != 0 ? (u16)(result.next_motion - 1) : 0);
        slot->key = result;
    }
    if (slot->key.flags & 2) {
        fn_1_42E74(slot->skeleton);
    } else {
        fn_1_43058(slot->skeleton, 0, 100, result.value);
    }
}

void RobExec(void *context) {
    Rob *rob = context;
    u8 match[20];
    Vec3 vec;
    u32 i;
    Skeleton *object;

    if (rob == NULL) {
        return;
    }
    if (rob->flags & (1U << 31)) {
        return;
    }
    if (rob->slots[ROB_BODY].skeleton->motion.flags & 4) {
        fn_1_95158(rob);
    }
    for (i = 0; i < 20; i++) {
        if (rob->accessories[i].skeleton != NULL && rob->accessories[i].motions != NULL
            && ((char *)strstr(game_b_strtable_get(&rob->accessories[i].motions->names, rob->accessories[i].motion),
                           game_b_strtable_get(&rob->slots[ROB_BODY].motions->names, rob->slots[ROB_BODY].motion))) != NULL) {
            match[i] = 1;
        } else {
            match[i] = 0;
        }
    }
    for (i = 0; i < 20; i++) {
        if (match[i] && rob->accessories[i].skeleton != NULL && rob->accessories[i].motions != NULL) {
            rob->accessories[i].skeleton->motion.frame = rob->slots[ROB_BODY].skeleton->motion.frame;
        }
    }
    if (rob->slots[ROB_BODY].skeleton != NULL && rob->slots[ROB_BODY].motions != NULL) {
        motasglist_reloc_entries(rob->motion_list);
        if (rob->flags & 0x10000000) {
            object = rob->motion_list->skeleton;
            lbl_8006DAEC();
            lbl_8006D758();
            lbl_8006E0B4(rob->pos.x, rob->pos.y + rob->height, rob->pos.z);
            mathutil_mtxA_rotate_z(rob->rot_z);
            mathutil_mtxA_rotate_y(rob->rot_y);
            mathutil_mtxA_rotate_x(rob->rot_x);
            lbl_8006E14C(rob->scale);
            fn_8006E250(&rob->look_at, &vec);
            fn_1_43120(object, 5, &vec);
            lbl_8006DB30();
        }
    }
    if (rob->slots[ROB_HAND_R].skeleton != NULL && rob->slots[ROB_HAND_R].motions != NULL) {
        fn_1_8F62C_part(rob, &rob->slots[ROB_HAND_R], 1);
    }
    if (rob->slots[ROB_HAND_L].skeleton != NULL && rob->slots[ROB_HAND_L].motions != NULL) {
        fn_1_8F62C_part(rob, &rob->slots[ROB_HAND_L], 0);
    }
    if (rob->slots[ROB_FACE].skeleton != NULL && rob->slots[ROB_FACE].motions != NULL) {
        if (strcmp(game_b_strtable_get(&rob->slots[ROB_FACE].motions->names, rob->slots[ROB_FACE].motion), "FACE_LAUGH") == 0) {
            Skeleton *skeleton = rob->slots[ROB_FACE].skeleton;

            if (skeleton->motion.frame >= skeleton->motion.length - 1.0f) {
                skeleton->motion.frame = skeleton->motion.length - 1.0f;
            }
        }
        fn_1_8F62C_part(rob, &rob->slots[ROB_FACE], 2);
    }
    for (i = 0; i < 20; i++) {
        if (match[i] && rob->accessories[i].skeleton != NULL && rob->accessories[i].motions != NULL) {
            fn_1_42E74(rob->accessories[i].skeleton);
        }
    }
    if (rob->speech.active != 0
        && (rob->slots[ROB_LIP].skeleton == NULL || rob->slots[ROB_LIP].motions == NULL
            || (rob->speech.active != 0 && rob->speech.index >= rob->speech.frame_count - 1))) {
        fn_1_9724C(rob);
    }
    if (rob->speech.active != 0) {
        fn_1_97288(rob);
    }
    if (rob->slots[ROB_LIP].skeleton != NULL && rob->slots[ROB_LIP].motions != NULL) {
        if (rob->speech.active != 0) {
            if (rob->speech.blend > 0.0f) {
                rob_open_lip(rob);
            } else {
                rob->slots[ROB_LIP].skeleton->blend_frame = rob->slots[ROB_LIP].skeleton->blend_length;
                fn_1_42E74(rob->slots[ROB_LIP].skeleton);
            }
        } else {
            fn_1_8F62C_part(rob, &rob->slots[ROB_LIP], 3);
        }
    }
    if (rob->slots[ROB_EYE].skeleton != NULL && rob->slots[ROB_EYE].motions != NULL) {
        if (rob->blink_wait != 0) {
            rob->blink_wait--;
        } else {
            if (rob->speech.active != 0 || lbl_1_bss_960 == 1) {
                fn_1_42E74(rob->slots[ROB_EYE].skeleton);
            } else {
                fn_1_43058(rob->slots[ROB_EYE].skeleton, rob->slots[ROB_EYE].skeleton->motion.start, rob->slots[ROB_EYE].skeleton->motion.end, 0.0f);
            }
            if (rob->slots[ROB_EYE].skeleton->motion.flags & 4) {
                rob_set_blink_wait(rob);
            }
        }
    }
    if (!(rob->flags & 0x20000000)) {
        fn_1_107C74(rob);
    }
    rob->prev_lod = rob->lod;
}
/* fzgx:end RobExec */

/* fzgx:begin fn_1_8FE74 */
void fn_1_8FE74(Rob *rob, RobSlot *slot, s32 arg2) {
    char *name;
    char *fmt;
    s32 i;

    if (slot->skeleton == NULL || slot->motions == NULL) {
        return;
    }
    if (slot == &rob->slots[ROB_BODY]) {
        name = "body ";
    } else if (slot == &rob->slots[ROB_HAND_R]) {
        name = "handr";
    } else if (slot == &rob->slots[ROB_HAND_L]) {
        name = "handl";
    } else if (slot == &rob->slots[ROB_FACE]) {
        name = "face ";
    } else if (slot == &rob->slots[ROB_LIP]) {
        name = "lip  ";
    } else if (slot == &rob->slots[ROB_EYE]) {
        name = "eye  ";
    } else {
        for (i = 0; i < 20; i++) {
            if (slot == &rob->accessories[i]) {
                name = "acce ";
                break;
            }
        }
    }
    if (arg2) {
        fmt = ">";
    } else {
        fmt = " ";
    }
    fn_1_A8DD4(fmt);
    fn_1_A8F40(0x33);
    fn_1_A8DD4("%s", name);
    fn_1_A8F40(0xFF);
    fn_1_A8DD4(":[%03d]", slot->motion);
    fn_1_A8F40(0xF3);
    fn_1_A8DD4("[%5.1f/%5.1f]", slot->skeleton->motion.frame, slot->skeleton->motion.length);
    fn_1_A8F40(0xFF);
    fn_1_A8DD4("%s \n", game_b_strtable_get(&slot->motions->names, slot->motion));
}
/* fzgx:end fn_1_8FE74 */

/* fzgx:begin fn_1_900B4 */
u32 fn_1_900B4(void) {
    return lbl_1_bss_6E978;
}
/* fzgx:end fn_1_900B4 */

/* fzgx:begin fn_1_900C4 */
RobMotionQueue *lbl_1_data_27920 = &lbl_1_bss_6E990;
s32 lbl_1_data_27924 = 1;
void fn_1_900C4(void) {
    lbl_1_bss_6E97C = 1;
    lbl_1_bss_6E978 = 0;
    lbl_1_bss_6E980 = 0;
    lbl_1_bss_6E960 = 0;
    lbl_1_bss_6E964 = 0;
    lbl_1_bss_6E968 = 0;
    lbl_1_bss_6E96C = 0;
    lbl_1_data_27924 = 1;
    lbl_1_bss_6E970 = 0;
    lbl_1_bss_6E974 = 0;
    fn_1_95210(lbl_1_data_27920);
}
/* fzgx:end fn_1_900C4 */

/* fzgx:begin fn_1_9012C */
static inline int fn_1_9012C_cycle(Rob *rob, RobSlot *slot, s32 step) {
    s32 count;
    s32 id;

    count = (u16)slot->motions->names.count;
    id = slot->motion + step;
    id = (id + count) % count;
    if (slot->motion != id) {
        fn_1_933D8(rob, slot, id & 0xFFFF);
        return 1;
    }
    return 0;
}

void fn_1_9012C(Rob *rob) {
    MotaPose result0;
    s32 step;
    s32 id148;
    s32 id168;
    u32 i;
    MotaPose result1;
    char buf[0x40];
    RobSlot *slot;
    u16 ids[20];
    s32 id188;
    s32 lines;
    Fn9012CCamera *cam;
    s32 cur;
    s32 dir;
    s32 id1A8;
    s32 id1E8;
    s32 id1C8;
    s32 same;

    cam = camera_get_state_object();
    if (lbl_1_bss_6E978 != 0 && lbl_1_bss_6E980 != 0) {
        fn_1_913FC(rob);
        return;
    }
    if (lbl_1_bss_6E97C != 0) {
        lbl_1_bss_6E97C = 0;
    }
    lines = 6;
    if (lbl_1_data_27924 != 0) {
        lines = 0x22;
    }
    if (rob->slots[ROB_LIP].skeleton != NULL && rob->slots[ROB_LIP].motions != NULL && ((lbl_1_bss_9F8[0].pressed.buttons >> 10) & 1)) {
        strcpy(buf, lbl_1_data_26D50);
        if (rob->character != 0x2C) {
            sprintf(buf, "%s_%d", lbl_1_data_20D1C[lbl_1_bss_6E964 % 45], lbl_1_bss_6E974 % 16 + 1);
        } else {
            strcpy(buf, lbl_1_data_26F94[lbl_1_bss_6E974]);
        }
        fn_1_97204(rob, buf);
    }
    if (lbl_1_bss_6E978 != 0 && PAD_BIT(lbl_1_bss_D58.pressed.buttons, 9)) {
        lbl_1_bss_6E960 = 0;
        lbl_1_bss_6E978 = 0;
    }
    if (lbl_1_bss_6E978 == 0 && PAD_BIT(lbl_1_bss_D58.pressed.buttons, 8)) {
        lbl_1_bss_6E960 = 0;
        lbl_1_bss_6E978 = 1;
    }
    if (lbl_1_bss_6E978 == 0) {
        dir = 0;
    } else if (PAD_BIT(lbl_1_bss_D58.repeat.buttons, 3)) {
        dir = -1;
    } else if (PAD_BIT(lbl_1_bss_D58.repeat.buttons, 2)) {
        dir = 1;
    } else {
        dir = 0;
    }
    while (dir != 0) {
        lbl_1_bss_6E960 = (lbl_1_bss_6E960 + dir + lines) % lines;
        switch (lbl_1_bss_6E960) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
            dir = 0;
            break;
        case 7:
            if (rob->slots[ROB_HAND_R].skeleton != NULL && rob->slots[ROB_HAND_R].motions != NULL) {
                dir = 0;
            }
            break;
        case 8:
            if (rob->slots[ROB_HAND_L].skeleton != NULL && rob->slots[ROB_HAND_L].motions != NULL) {
                dir = 0;
            }
            break;
        case 9:
            if (rob->slots[ROB_FACE].skeleton != NULL && rob->slots[ROB_FACE].motions != NULL) {
                dir = 0;
            }
            break;
        case 10:
            if (rob->slots[ROB_EYE].skeleton != NULL && rob->slots[ROB_EYE].motions != NULL) {
                dir = 0;
            }
            break;
        case 11:
        case 12:
        case 13:
            if (rob->slots[ROB_LIP].skeleton != NULL && rob->slots[ROB_LIP].motions != NULL) {
                dir = 0;
            }
            break;
        default:
            slot = &rob->accessories[lbl_1_bss_6E960 - 14];
            if (slot->skeleton != NULL && slot->motions != NULL) {
                dir = 0;
            }
            break;
        }
    }
    step = 0;
    if (lbl_1_bss_6E978) {
        if (PAD_BIT(lbl_1_bss_D58.repeat.buttons, 1)) {
            step = 1;
        } else if (PAD_BIT(lbl_1_bss_D58.repeat.buttons, 0)) {
            step = -1;
        }
    } else {
        if (PAD_BIT(lbl_1_bss_D58.repeat.buttons, 2)) {
            step = 1;
        } else if (PAD_BIT(lbl_1_bss_D58.repeat.buttons, 3)) {
            step = -1;
        }
        if (PAD_BIT(lbl_1_bss_D58.repeat.buttons, 1) || PAD_BIT(lbl_1_bss_D58.repeat.buttons, 0)) {
            lbl_1_bss_6E980 ^= 1;
        }
    }
    if (step != 0) {
        switch (lbl_1_bss_6E960) {
        case 0:
            lbl_1_bss_6E964 = (lbl_1_bss_6E964 + step + 45) % 45;
            break;
        case 1:
            lbl_1_bss_6E968 = (lbl_1_bss_6E968 + step + 5) % 5;
            break;
        case 2:
            lbl_1_bss_6E96C = (lbl_1_bss_6E96C + step + 4) % 4;
            break;
        case 3:
            lbl_1_data_27924 = (lbl_1_data_27924 + 1) % 2;
            break;
        case 4:
            lbl_1_bss_6E970 = (lbl_1_bss_6E970 + 1) % 2;
            break;
        case 5:
            cam->unk_1C += step;
            if (cam->unk_1C > 55.0f) {
                cam->unk_1C = 55.0f;
            }
            if (cam->unk_1C < 30.0f) {
                cam->unk_1C = 30.0f;
            }
            break;
        case 6:
            {
                s32 count = (u16)rob->slots[ROB_BODY].motions->names.count;
                s32 id;

                slot = &rob->slots[ROB_BODY];
                id = slot->motion + step;
                id = (id + count) % count;
                if (slot->motion != id) {
                    fn_1_933D8(rob, slot, id & 0xFFFF);
                }
            }
            break;
        case 7:
            slot = &rob->slots[ROB_HAND_R];
            if (slot->skeleton != NULL && slot->motions != NULL && fn_1_9012C_cycle(rob, slot, step)) {
                slot->own_motion = 1;
            }
            break;
        case 8:
            slot = &rob->slots[ROB_HAND_L];
            if (slot->skeleton != NULL && slot->motions != NULL && fn_1_9012C_cycle(rob, slot, step)) {
                slot->own_motion = 1;
            }
            break;
        case 9:
            slot = &rob->slots[ROB_FACE];
            if (slot->skeleton != NULL && slot->motions != NULL && fn_1_9012C_cycle(rob, slot, step)) {
                slot->own_motion = 1;
            }
            break;
        case 10:
            slot = &rob->slots[ROB_EYE];
            if (slot->skeleton != NULL && slot->motions != NULL && fn_1_9012C_cycle(rob, slot, step)) {
                slot->own_motion = 1;
            }
            break;
        case 11:
            slot = &rob->slots[ROB_LIP];
            if (slot->skeleton != NULL && slot->motions != NULL && fn_1_9012C_cycle(rob, slot, step)) {
                slot->own_motion = 1;
            }
            break;
        case 12:
            if (rob->character == 0x2C) {
                lbl_1_bss_6E974 = (lbl_1_bss_6E974 + step + 45) % 45;
            } else {
                lbl_1_bss_6E974 = (lbl_1_bss_6E974 + step + 16) % 16;
            }
            break;
        case 13:
            lbl_1_data_26DD8 = (((lbl_1_data_26DD8 + step) < (1.0f)) ? (1.0f) : (((lbl_1_data_26DD8 + step) > (100.0f)) ? (100.0f) : (lbl_1_data_26DD8 + step)));
            break;
        default:
            slot = &rob->accessories[lbl_1_bss_6E960 - 14];
            if (slot->skeleton != NULL && slot->motions != NULL && fn_1_9012C_cycle(rob, slot, step)) {
                slot->own_motion = 1;
            }
            break;
        }
    }
    if (lbl_1_bss_6E978 == 0) {
        fn_1_A8EB0(1, 4);
        fn_1_A8F40(0xF3);
        fn_1_A8DD4(">[%2d]%s \n", lbl_1_bss_6E964, lbl_1_data_20B14[lbl_1_bss_6E964]);
        fn_1_A8F40(0xFF);
        for (i = 1; i < 20; i++) {
            fn_1_A8EB0(1, (s16)(i + 4));
            fn_1_A8DD4(" [%2d]%s \n", (lbl_1_bss_6E964 + i) % 45, lbl_1_data_20B14[(lbl_1_bss_6E964 + i) % 45]);
        }
        fn_1_A8EB0(0xF, 4);
        fn_1_A8F40(0xF3);
        if (lbl_1_bss_6E980 != 0) {
            fn_1_A8DD4("-> List Play   (LR button)");
        } else {
            fn_1_A8DD4("-> Normal Play (LR button)");
        }
        fn_1_A8F40(0xFF);
        return;
    }
    cur = lbl_1_bss_6E964;
    lbl_1_bss_6E984 = lbl_1_bss_6E970 != 0;
    if (cur != rob->character) {
        same = cur == rob->character;
        id1C8 = 0;
        id1E8 = 0;
        id1A8 = 0;
        id188 = 0;
        id168 = 0;
        id148 = 0;
        for (i = 0; i < 20; i++) {
            ids[i] = 0;
        }
        if (same) {
            if (rob->slots[ROB_BODY].skeleton != NULL && rob->slots[ROB_BODY].motions != NULL) {
                id148 = rob->slots[ROB_BODY].motion;
            }
            if (rob->slots[ROB_HAND_R].skeleton != NULL && rob->slots[ROB_HAND_R].motions != NULL) {
                id168 = rob->slots[ROB_HAND_R].motion;
            }
            if (rob->slots[ROB_HAND_L].skeleton != NULL && rob->slots[ROB_HAND_L].motions != NULL) {
                id188 = rob->slots[ROB_HAND_L].motion;
            }
            if (rob->slots[ROB_FACE].skeleton != NULL && rob->slots[ROB_FACE].motions != NULL) {
                id1A8 = rob->slots[ROB_FACE].motion;
            }
            if (rob->slots[ROB_LIP].skeleton != NULL && rob->slots[ROB_LIP].motions != NULL) {
                id1C8 = rob->slots[ROB_LIP].motion;
            }
            if (rob->slots[ROB_EYE].skeleton != NULL && rob->slots[ROB_EYE].motions != NULL) {
                id1E8 = rob->slots[ROB_EYE].motion;
            }
            for (i = 0; i < 20; i++) {
                if (rob->accessories[i].skeleton != NULL && rob->accessories[i].motions != NULL) {
                    ids[i] = rob->accessories[i].motion;
                }
            }
        }
        fn_1_8F494(rob);
        fn_1_8F198(rob, lbl_1_bss_6E964, 0xF8000000, 0xF0000000);
        if (same) {
            if (rob->slots[ROB_BODY].skeleton != NULL && rob->slots[ROB_BODY].motions != NULL) {
                fn_1_933D8(rob, &rob->slots[ROB_BODY], id148);
            }
            if (rob->slots[ROB_HAND_R].skeleton != NULL && rob->slots[ROB_HAND_R].motions != NULL) {
                fn_1_933D8(rob, &rob->slots[ROB_HAND_R], id168);
            }
            if (rob->slots[ROB_HAND_L].skeleton != NULL && rob->slots[ROB_HAND_L].motions != NULL) {
                fn_1_933D8(rob, &rob->slots[ROB_HAND_L], id188);
            }
            if (rob->slots[ROB_FACE].skeleton != NULL && rob->slots[ROB_FACE].motions != NULL) {
                fn_1_933D8(rob, &rob->slots[ROB_FACE], id1A8);
            }
            if (rob->slots[ROB_LIP].skeleton != NULL && rob->slots[ROB_LIP].motions != NULL) {
                fn_1_933D8(rob, &rob->slots[ROB_LIP], id1C8);
            }
            if (rob->slots[ROB_EYE].skeleton != NULL && rob->slots[ROB_EYE].motions != NULL) {
                fn_1_933D8(rob, &rob->slots[ROB_EYE], id1E8);
            }
            for (i = 0; i < 20; i++) {
                if (rob->accessories[i].skeleton != NULL && rob->accessories[i].motions != NULL) {
                    fn_1_933D8(rob, &rob->accessories[i], ids[i]);
                }
            }
        }
    }
    if (lbl_1_bss_6E968 != rob->lod) {
        rob->lod = lbl_1_bss_6E968;
    }
    if (lbl_1_bss_6E96C != rob->color) {
        fn_1_8E728(rob, lbl_1_bss_6E96C);
    }
    motasglist_interp_entry(rob->motion_list, 0, &result0);
    motasglist_interp_entry(rob->motion_list, 1, &result1);
    motasglist_interp_entry(rob->motion_list, 2, &result1);
    motasglist_interp_entry(rob->motion_list, 3, &result1);
    motasglist_interp_entry(rob->motion_list, 4, &result1);
    motasglist_interp_entry(rob->motion_list, 5, &result1);
    fn_1_A8EB0(1, 3);
    fn_1_A8DD4(lbl_1_bss_6E960 == 0 ? ">" : " ");
    fn_1_A8F40(0xC3);
    fn_1_A8DD4("[%s] \n", lbl_1_data_20B14[lbl_1_bss_6E964]);
    fn_1_A8F40(0xFF);
    fn_1_A8DD4(lbl_1_bss_6E960 == 1 ? ">" : " ");
    fn_1_A8DD4("[%s] \n",
               lbl_1_bss_6E968 == 0 ? "HI"
               : lbl_1_bss_6E968 == 1 ? "3000"
               : lbl_1_bss_6E968 == 2 ? "1000"
               : lbl_1_bss_6E968 == 3 ? "500"
                                  : "100");
    fn_1_A8DD4(lbl_1_bss_6E960 == 2 ? ">" : " ");
    fn_1_A8DD4("chara_col : [%d]\n", lbl_1_bss_6E96C);
    fn_1_A8DD4(lbl_1_bss_6E960 == 3 ? ">" : " ");
    fn_1_A8DD4("char_disp : [%s]\n", lbl_1_data_27924 == 0 ? "ON" : "OFF");
    fn_1_A8DD4(lbl_1_bss_6E960 == 4 ? ">" : " ");
    fn_1_A8DD4("bg_color  : [%s]\n", lbl_1_bss_6E970 != 0 ? "GRAY" : "BLACK");
    fn_1_A8DD4(lbl_1_bss_6E960 == 5 ? ">" : " ");
    fn_1_A8DD4("perspect  : [%4.1f]\n", cam->unk_1C);
    if (lbl_1_data_27924 != 0) {
        fn_1_8FE74(rob, &rob->slots[ROB_BODY], lbl_1_bss_6E960 == 6);
        fn_1_8FE74(rob, &rob->slots[ROB_HAND_R], lbl_1_bss_6E960 == 7);
        fn_1_8FE74(rob, &rob->slots[ROB_HAND_L], lbl_1_bss_6E960 == 8);
        fn_1_8FE74(rob, &rob->slots[ROB_FACE], lbl_1_bss_6E960 == 9);
        fn_1_8FE74(rob, &rob->slots[ROB_EYE], lbl_1_bss_6E960 == 10);
        fn_1_8FE74(rob, &rob->slots[ROB_LIP], lbl_1_bss_6E960 == 11);
        if (rob->slots[ROB_LIP].skeleton != NULL && rob->slots[ROB_LIP].motions != NULL) {
            fn_1_A8DD4(lbl_1_bss_6E960 == 12 ? ">" : " ");
            if (rob->character == 0x2C) {
                fn_1_A8DD4("[%s] \n", lbl_1_data_26F94[lbl_1_bss_6E974]);
            } else {
                fn_1_A8DD4("[%s_%d] \n", lbl_1_data_20D1C[lbl_1_bss_6E964], lbl_1_bss_6E974 % 16 + 1);
            }
            fn_1_A8DD4(lbl_1_bss_6E960 == 13 ? ">" : " ");
            fn_1_A8DD4("VOL : %4.2f \n", lbl_1_data_26DD8);
        }
        for (i = 0; i < 20; i++) {
            if (rob->accessories[i].skeleton != NULL && rob->accessories[i].motions != NULL) {
                fn_1_8FE74(rob, &rob->accessories[i], lbl_1_bss_6E960 == i + 14);
            }
        }
    }
    RobExec(rob);
    rob->pos.x = 0.0f;
    rob->pos.y = 0.0f;
    rob->pos.z = 0.0f;
    if (PAD_BIT(lbl_1_bss_D58.held.buttons, 11)) {
        fn_1_96F20(rob);
    }
}
/* fzgx:end fn_1_9012C */

/* fzgx:begin fn_1_913FC */
void fn_1_913FC(Rob *rob) {
    char buf[0x40];
    u16 ids[20];
    MotaPose motion0;
    MotaPose motion;
    Fn9012CCamera *cam;
    s32 count;
    s32 move;
    s32 step;
    u32 i;
    u32 id148;
    u32 id168;
    u32 id188;
    u32 id1A8;
    u32 id1E8;
    u32 id1C8;
    s32 keep;
    u16 max;
    s32 total;

    cam = camera_get_state_object();
    if (lbl_1_bss_6E97C != 0) {
        lbl_1_bss_6E97C = 0;
    }
    if (lbl_1_data_27924 != 0) {
        count = lbl_1_data_27920->count * 2 + 7;
    } else {
        count = 6;
    }

    if (rob->slots[ROB_LIP].skeleton != NULL && rob->slots[ROB_LIP].motions != NULL && ((lbl_1_bss_9F8[0].pressed.buttons >> 10) & 1)) {
        strcpy(buf, lbl_1_data_26D50);
        if (rob->character != 0x2C) {
            sprintf(buf, "%s_%d", lbl_1_data_20D1C[lbl_1_bss_6E964 % 45],
                    lbl_1_bss_6E974 % 16 + 1);
        } else {
            strcpy(buf, lbl_1_data_26F94[lbl_1_bss_6E974]);
        }
        fn_1_97204(rob, buf);
    }

    if (lbl_1_bss_6E978 != 0 && PAD_BIT(lbl_1_bss_D58.pressed.buttons, 9) && lbl_1_data_27920->count == 0) {
        lbl_1_bss_6E960 = 0;
        lbl_1_bss_6E978 = 0;
    } else if (lbl_1_bss_6E978 != 0 && PAD_BIT(lbl_1_bss_D58.pressed.buttons, 9) && lbl_1_data_27920->count != 0) {
        lbl_1_data_27920->motions[lbl_1_data_27920->count - 1] = 0;
        lbl_1_data_27920->blend[lbl_1_data_27920->count - 1] = 0.0f;
        lbl_1_data_27920->length[lbl_1_data_27920->count - 1] = 0.0f;
        lbl_1_data_27920->count--;
    }
    if (lbl_1_bss_6E978 == 0 && PAD_BIT(lbl_1_bss_D58.pressed.buttons, 8)) {
        lbl_1_bss_6E960 = 0;
        lbl_1_bss_6E978 = 1;
    }

    if (lbl_1_bss_6E978 == 0) {
        move = 0;
    } else if (PAD_BIT(lbl_1_bss_D58.repeat.buttons, 3)) {
        move = -1;
    } else if (PAD_BIT(lbl_1_bss_D58.repeat.buttons, 2)) {
        move = 1;
    } else {
        move = 0;
    }
    lbl_1_bss_6E960 = (lbl_1_bss_6E960 + move + count) % count;

    step = 0;
    if (lbl_1_bss_6E978 != 0) {
        if (PAD_BIT(lbl_1_bss_D58.repeat.buttons, 1)) {
            step = 1;
        } else if (PAD_BIT(lbl_1_bss_D58.repeat.buttons, 0)) {
            step = -1;
        }
    } else {
        if (PAD_BIT(lbl_1_bss_D58.repeat.buttons, 2)) {
            step = 1;
        } else if (PAD_BIT(lbl_1_bss_D58.repeat.buttons, 3)) {
            step = -1;
        }
    }

    if (step != 0) {
        switch (lbl_1_bss_6E960) {
        case 0:
            lbl_1_bss_6E964 = (lbl_1_bss_6E964 + step + 45) % 45;
            fn_1_95210(lbl_1_data_27920);
            break;
        case 1:
            lbl_1_bss_6E968 = (lbl_1_bss_6E968 + step + 5) % 5;
            break;
        case 2:
            lbl_1_bss_6E96C = (lbl_1_bss_6E96C + step + 4) % 4;
            break;
        case 3:
            lbl_1_data_27924 = (lbl_1_data_27924 + 1) % 2;
            break;
        case 4:
            lbl_1_bss_6E970 = (lbl_1_bss_6E970 + 1) % 2;
            break;
        case 5:
            cam->unk_1C += step;
            if (cam->unk_1C > 55.0f) {
                cam->unk_1C = 55.0f;
            }
            if (cam->unk_1C < 30.0f) {
                cam->unk_1C = 30.0f;
            }
            break;
        }
    }

    if (lbl_1_bss_6E978 == 0) {
        fn_1_A8EB0(1, 3);
        fn_1_A8F40(0xF3);
        fn_1_A8DD4(">[%2d]%s \n", lbl_1_bss_6E964,
                   lbl_1_data_20B14[lbl_1_bss_6E964]);
        fn_1_A8F40(0xFF);
        for (i = 1; i < 20; i++) {
            fn_1_A8EB0(1, (s16)(i + 3));
            fn_1_A8DD4(" [%2d]%s \n", (lbl_1_bss_6E964 + i) % 45,
                       lbl_1_data_20B14[(lbl_1_bss_6E964 + i) % 45]);
        }
        return;
    }

    lbl_1_bss_6E984 = lbl_1_bss_6E970 != 0;
    if (lbl_1_bss_6E964 != rob->character) {
        keep = lbl_1_bss_6E964 == rob->character;
        for (i = 0; i < 20; i++) {
            ids[i] = 0;
        }
        id1C8 = 0;
        id1E8 = 0;
        id1A8 = 0;
        id188 = 0;
        id168 = 0;
        id148 = 0;
        if (keep) {
            if (rob->slots[ROB_BODY].skeleton != NULL && rob->slots[ROB_BODY].motions != NULL) {
                id148 = rob->slots[ROB_BODY].motion;
            }
            if (rob->slots[ROB_HAND_R].skeleton != NULL && rob->slots[ROB_HAND_R].motions != NULL) {
                id168 = rob->slots[ROB_HAND_R].motion;
            }
            if (rob->slots[ROB_HAND_L].skeleton != NULL && rob->slots[ROB_HAND_L].motions != NULL) {
                id188 = rob->slots[ROB_HAND_L].motion;
            }
            if (rob->slots[ROB_FACE].skeleton != NULL && rob->slots[ROB_FACE].motions != NULL) {
                id1A8 = rob->slots[ROB_FACE].motion;
            }
            if (rob->slots[ROB_LIP].skeleton != NULL && rob->slots[ROB_LIP].motions != NULL) {
                id1C8 = rob->slots[ROB_LIP].motion;
            }
            if (rob->slots[ROB_EYE].skeleton != NULL && rob->slots[ROB_EYE].motions != NULL) {
                id1E8 = rob->slots[ROB_EYE].motion;
            }
            for (i = 0; i < 20; i++) {
                if (rob->accessories[i].skeleton != NULL && rob->accessories[i].motions != NULL) {
                    ids[i] = rob->accessories[i].motion;
                }
            }
        }
        fn_1_8F494(rob);
        fn_1_8F198(rob, lbl_1_bss_6E964, 0xF8000000, 0xF0000000);
        if (keep) {
            if (rob->slots[ROB_BODY].skeleton != NULL && rob->slots[ROB_BODY].motions != NULL) {
                fn_1_933D8(rob, &rob->slots[ROB_BODY], id148);
            }
            if (rob->slots[ROB_HAND_R].skeleton != NULL && rob->slots[ROB_HAND_R].motions != NULL) {
                fn_1_933D8(rob, &rob->slots[ROB_HAND_R], id168);
            }
            if (rob->slots[ROB_HAND_L].skeleton != NULL && rob->slots[ROB_HAND_L].motions != NULL) {
                fn_1_933D8(rob, &rob->slots[ROB_HAND_L], id188);
            }
            if (rob->slots[ROB_FACE].skeleton != NULL && rob->slots[ROB_FACE].motions != NULL) {
                fn_1_933D8(rob, &rob->slots[ROB_FACE], id1A8);
            }
            if (rob->slots[ROB_LIP].skeleton != NULL && rob->slots[ROB_LIP].motions != NULL) {
                fn_1_933D8(rob, &rob->slots[ROB_LIP], id1C8);
            }
            if (rob->slots[ROB_EYE].skeleton != NULL && rob->slots[ROB_EYE].motions != NULL) {
                fn_1_933D8(rob, &rob->slots[ROB_EYE], id1E8);
            }
            for (i = 0; i < 20; i++) {
                if (rob->accessories[i].skeleton != NULL && rob->accessories[i].motions != NULL) {
                    fn_1_933D8(rob, &rob->accessories[i], ids[i]);
                }
            }
        }
    }

    if (lbl_1_bss_6E968 != rob->lod) {
        rob->lod = lbl_1_bss_6E968;
    }
    if (lbl_1_bss_6E96C != rob->color) {
        fn_1_8E728(rob, lbl_1_bss_6E96C);
    }

    motasglist_interp_entry(rob->motion_list, 0, &motion0);
    motasglist_interp_entry(rob->motion_list, 1, &motion);
    motasglist_interp_entry(rob->motion_list, 2, &motion);
    motasglist_interp_entry(rob->motion_list, 3, &motion);
    motasglist_interp_entry(rob->motion_list, 4, &motion);
    motasglist_interp_entry(rob->motion_list, 5, &motion);

    fn_1_A8EB0(1, 3);
    fn_1_A8DD4(lbl_1_bss_6E960 == 0 ? ">" : " ");
    fn_1_A8F40(0xC3);
    fn_1_A8DD4("[%s] \n", lbl_1_data_20B14[lbl_1_bss_6E964]);
    fn_1_A8F40(0xFF);
    fn_1_A8DD4(lbl_1_bss_6E960 == 1 ? ">" : " ");
    fn_1_A8DD4("[%s] \n", lbl_1_bss_6E968 == 0   ? "HI"
                                                : lbl_1_bss_6E968 == 1 ? "3000"
                                                : lbl_1_bss_6E968 == 2 ? "1000"
                                                : lbl_1_bss_6E968 == 3 ? "500"
                                                                                      : "100");
    fn_1_A8DD4(lbl_1_bss_6E960 == 2 ? ">" : " ");
    fn_1_A8DD4("chara_col : [%d]\n", lbl_1_bss_6E96C);
    fn_1_A8DD4(lbl_1_bss_6E960 == 3 ? ">" : " ");
    fn_1_A8DD4("char_disp : [%s]\n", lbl_1_data_27924 == 0 ? "ON" : "OFF");
    fn_1_A8DD4(lbl_1_bss_6E960 == 4 ? ">" : " ");
    fn_1_A8DD4("bg_color  : [%s]\n", lbl_1_bss_6E970 != 0 ? "GRAY" : "BLACK");
    fn_1_A8DD4(lbl_1_bss_6E960 == 5 ? ">" : " ");
    fn_1_A8DD4("perspect  : [%4.1f]\n", cam->unk_1C);
    fn_1_A8EB0(1, 0xB);

    for (i = 0; i < lbl_1_data_27920->count; i++) {
        if (lbl_1_bss_6E960 == i * 2 + 6) {
            if (PAD_BIT(lbl_1_bss_D58.repeat.buttons, 0)) {
                total = rob->slots[ROB_BODY].motions->names.count & 0x7FFFFFFF;
                lbl_1_data_27920->motions[i] = (lbl_1_data_27920->motions[i] - 1 + total) % total;
            } else if (PAD_BIT(lbl_1_bss_D58.repeat.buttons, 1)) {
                total = rob->slots[ROB_BODY].motions->names.count & 0x7FFFFFFF;
                lbl_1_data_27920->motions[i] = (lbl_1_data_27920->motions[i] + 1 + total) % total;
            }
            if (PAD_BIT(lbl_1_bss_D58.repeat.buttons, 0) || PAD_BIT(lbl_1_bss_D58.repeat.buttons, 1)) {
                lbl_1_data_27920->frame = 0.0f;
                lbl_1_data_27920->total = 0.0f;
                fn_1_933D8(rob, &rob->slots[ROB_BODY], lbl_1_data_27920->motions[i]);
            }
        } else if (lbl_1_bss_6E960 == i * 2 + 7) {
            if (PAD_BIT(lbl_1_bss_D58.repeat.buttons, 0)) {
                if (lbl_1_data_27920->blend[i] > 0.0f) {
                    lbl_1_data_27920->blend[i] -= 1.0f;
                }
            } else if (PAD_BIT(lbl_1_bss_D58.repeat.buttons, 1)) {
                if (lbl_1_data_27920->blend[i] < 1000.0f) {
                    lbl_1_data_27920->blend[i] += 1.0f;
                }
            }
        }
        fn_1_A8DD4(lbl_1_bss_6E960 == i * 2 + 6 ? ">" : " ");
        if (i == lbl_1_data_27920->current) {
            fn_1_A8F40(0xF3);
        }
        fn_1_A8DD4("[%s]\n", game_b_strtable_get(&rob->slots[ROB_BODY].motions->names, lbl_1_data_27920->motions[i]));
        fn_1_A8F40(0xFF);
        fn_1_A8DD4(lbl_1_bss_6E960 == i * 2 + 7 ? ">" : " ");
        fn_1_A8DD4("   \037 %4.1lf\n", lbl_1_data_27920->blend[i]);
    }

    if (lbl_1_bss_6E960 == lbl_1_data_27920->count * 2 + 6) {
        max = 0xFFFF;
        if (PAD_BIT(lbl_1_bss_D58.pressed.buttons, 8)) {
            max = rob->slots[ROB_BODY].motions->names.count;
            if (lbl_1_data_27920->count < 10 &&
                max != lbl_1_data_27920->motions[lbl_1_data_27920->count]) {
                lbl_1_data_27920->count++;
            }
        } else if (PAD_BIT(lbl_1_bss_D58.repeat.buttons, 0)) {
            max = rob->slots[ROB_BODY].motions->names.count;
            lbl_1_data_27920->motions[lbl_1_data_27920->count] =
                (lbl_1_data_27920->motions[lbl_1_data_27920->count] - 1 + (max + 1)) % (max + 1);
        } else if (PAD_BIT(lbl_1_bss_D58.repeat.buttons, 1)) {
            max = rob->slots[ROB_BODY].motions->names.count;
            lbl_1_data_27920->motions[lbl_1_data_27920->count] =
                (lbl_1_data_27920->motions[lbl_1_data_27920->count] + 1 + (max + 1)) % (max + 1);
        }
        if (PAD_BIT(lbl_1_bss_D58.repeat.buttons, 0) || PAD_BIT(lbl_1_bss_D58.repeat.buttons, 1)) {
            if (max != lbl_1_data_27920->motions[lbl_1_data_27920->count]) {
                fn_1_933D8(rob, &rob->slots[ROB_BODY], lbl_1_data_27920->motions[lbl_1_data_27920->count]);
            }
        }
    }
    fn_1_A8DD4(lbl_1_bss_6E960 == lbl_1_data_27920->count * 2 + 6 ? ">"
                                                                                             : " ");
    if ((s32)(rob->slots[ROB_BODY].motions->names.count & 0x7FFFFFFF) != lbl_1_data_27920->motions[lbl_1_data_27920->count]) {
        if (lbl_801A66A0 % 60 > 20) {
            fn_1_A8DD4("[%s]\n",
                       game_b_strtable_get(&rob->slots[ROB_BODY].motions->names, lbl_1_data_27920->motions[lbl_1_data_27920->count]));
        }
        keep = 0;
    } else {
        fn_1_A8DD4("[END]\n");
        keep = 1;
    }
    if (lbl_1_data_27920->count == 0) {
        keep = 0;
    }
    fn_1_A8EB0(1, 0xA);
    if (keep) {
        if (0.0f == lbl_1_data_27920->total) {
            fn_1_95238(rob, lbl_1_data_27920);
        } else {
            fn_1_9550C(rob, lbl_1_data_27920);
        }
        fn_1_A8DD4("TOTAL[%5.1lf/%5.1lf]", lbl_1_data_27920->frame, lbl_1_data_27920->total);
    } else {
        lbl_1_data_27920->frame = 0.0f;
        lbl_1_data_27920->total = 0.0f;
        fn_1_A8DD4("TOTAL[-----/-----]");
    }
    RobExec(rob);
    fn_1_956B8(lbl_1_data_27920);
    rob->pos.x = 0.0f;
    rob->pos.y = 0.0f;
    rob->pos.z = 0.0f;
    if (PAD_BIT(lbl_1_bss_D58.held.buttons, 11)) {
        fn_1_96F20(rob);
    }
}
/* fzgx:end fn_1_913FC */

/* fzgx:begin fn_1_924CC */
void fn_1_924CC(void) {
    if (lbl_1_bss_6E984 != 0) {
        GXColor color = {0x40, 0x40, 0x40, 0xFF};
        fn_80007AB4((u8 *)&color);
    }
}
/* fzgx:end fn_1_924CC */

/* fzgx:begin fn_1_9250C */
void fn_1_9250C(void *arg0) {
    fn_1_92554(arg0, 0);
}
/* fzgx:end fn_1_9250C */

/* fzgx:begin RobDispClip */
void RobDispClip(void *arg0) {
    fn_1_92554(arg0, 1);
}
/* fzgx:end RobDispClip */

/* fzgx:begin fn_1_92554 */
#include "mathutil_lc.h"
#include "mathutil_mtxA_get_translate_vec.h"
f32 lbl_1_data_27AB0[2] = {0};
f32 lbl_1_data_27AB8[2] = {0};

/* the skeleton a slot points at: its data block at unk_8 */

/* one 0x20-byte skeleton slot of the rob object */

/* one 0x24-byte part record */

/* one 0x20-byte item of a node */

static inline void fn_1_92554_place(Rob *rob) {
    lbl_8006DCA4();
    lbl_8006E0B4(rob->pos.x, rob->pos.y + rob->height, rob->pos.z);
    mathutil_mtxA_rotate_z(rob->rot_z);
    mathutil_mtxA_rotate_y(rob->rot_y);
    mathutil_mtxA_rotate_x(rob->rot_x);
    lbl_8006E14C(rob->scale);
}

static inline void fn_1_92554_items(AvModel *node, Rob *rob) {
    AvTexture *item;
    u32 e;
    f32 t;

    for (e = 0, item = (AvTexture *)(node + 1); e < node->textureCount; item++, e++) {
        if (item->flags & 0x20000) {
            u16 w = item->blend;
            u32 m = (w >> 8) & 3;

            t = (rob->texture_scroll[m] % 1000) / 1000.0f;
            if (e == 1) {
                rob->texture_scroll[m] += rand15() % 2 + 18;
            } else {
                rob->texture_scroll[m] += rand15() % 2 + 30;
            }
            fn_1_5616C(m, 0.0f, t);
        }
    }
}

void fn_1_92554(Rob *rob, s32 arg1) {
    f32 (**o)[4];
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    AvModelArchive *nodes;
    CharacterPart *part;
    AvModel *node;
    Skeleton *skeleton;
    Skeleton *lip;
    Skeleton *eye;
    f32 (**out)[4];
    SkeletonJoint *p;
    f32 *mtx;
    SkeletonJoint *base;
    s32 slot_part;
    s32 found;
    s32 active;
    u8 flag;
    f32 zero;
    f32 t;
    AvModel *node2;
    AvModelArchive *nodes2;
    char buf[0x100];
    char buf2[0x100];
    char buf3[0x100];

    zero = 0.0f;
    fn_1_56298(zero, zero, zero, zero);
    if (rob->flags & 0x40000000) {
        return;
    }
    out = fn_80077A18();
    nodes = rob->models[rob->lod];
    for (i = 0; i < rob->part_count[rob->lod]; i++) {
        part = &rob->parts[rob->lod][i];
        slot_part = 1;
        active = 0;
        if (strcmp(part->model_name, lbl_1_data_23190) == 0 ||
            strcmp(part->model_name, lbl_1_data_23420) == 0 ||
            strcmp(part->model_name, lbl_1_data_236B0) == 0 ||
            strcmp(part->model_name, lbl_1_data_24318) == 0 ||
            strcmp(part->model_name, lbl_1_data_24638) == 0 || strstr(part->model_name, "_CARD_JOKER") != NULL ||
            strstr(part->model_name, "_CARD_ACE") != NULL || strstr(part->model_name, "_BALL") != NULL) {
            active = 1;
        }
        if (active == 0 && strstr(part->model_name, lbl_1_data_22A44) == NULL) {
            slot_part = 0;
        }
        found = 0;
        for (j = 0; j < 20; j++) {
            if (rob->accessories[j].skeleton != NULL && rob->accessories[j].motions != NULL && slot_part != 0) {
                if (strcmp(part->model_name, lbl_1_data_23190) == 0) {
                    sprintf(buf, "%s_TUE", game_b_strtable_get(&rob->slots[ROB_BODY].motions->names, rob->slots[ROB_BODY].motion));
                } else {
                    sprintf(buf, "%s%s", game_b_strtable_get(&rob->slots[ROB_BODY].motions->names, rob->slots[ROB_BODY].motion), part->model_name);
                }
                if (strcmp(game_b_strtable_get(&rob->accessories[j].motions->names, rob->accessories[j].motion), buf) == 0) {
                    found = 1;
                }
                if (strncmp(game_b_strtable_get(&rob->slots[ROB_BODY].motions->names, rob->slots[ROB_BODY].motion), "INT_", 4) == 0 &&
                    strstr(part->model_name, lbl_1_data_24318) != NULL) {
                    found = 1;
                }
            }
        }
        if (found == 0 && slot_part != 0) {
            continue;
        }
        if (strstr(part->model_name, "_CARD_JOKER") != NULL || strstr(part->model_name, "_CARD_ACE") != NULL ||
            strstr(part->model_name, "_BALL") != NULL) {
            strncpy(buf2, part->model_name, strlen(part->model_name) - 2);
            active = 0;
            buf2[strlen(part->model_name) - 2] = active;
            node = fn_80071268(nodes, buf2);
        } else {
            node = fn_80071268(nodes, part->model_name);
        }
        if (node == NULL) {
            continue;
        }
        fn_1_92554_place(rob);
        lbl_8006DAEC();
        active = 0;
        if (slot_part != 0) {
            active = 1;
        } else {
            lbl_8006DFC4(rob->slots[ROB_BODY].skeleton->joints[part->joint].mtx);
        }
        if (test_sphere_in_frustum(&node->center, node->radius) != 0 || active != 0) {
            active = 1;
        } else {
            active = 0;
        }
        if (part->joint != 0) {
            lbl_8006DC20();
        } else {
            lbl_8006DB30();
        }
        lbl_8006E0A4(&part->pos);
        mathutil_mtxA_rotate_z(182.04445f * part->rot_z);
        mathutil_mtxA_rotate_y(182.04445f * part->rot_y);
        mathutil_mtxA_rotate_x(182.04445f * part->rot_x);
        if (strstr(part->model_name, lbl_1_data_272E4) != NULL &&
            ((char *)strstr(game_b_strtable_get(&rob->slots[ROB_BODY].motions->names, rob->slots[ROB_BODY].motion), "INT_")) != NULL) {
            fn_80077A20(node, 0);
            lbl_8006DFC4(rob->slots[ROB_BODY].skeleton->joints[1].mtx);
            lbl_8006E0B4(0.2025f, 0.065f, 0.085f);
            mathutil_mtxA_rotate_z(-0x8000);
            mathutil_mtxA_rotate_y(0x560B);
            mathutil_mtxA_rotate_x(0x8000);
        } else if ((node->flags & 0xC) && part->joints != NULL) {
            if (strstr(part->model_name, lbl_1_data_22A1C) != NULL ||
                strstr(part->model_name, lbl_1_data_24EF0) != NULL) {
                skeleton = rob->slots[ROB_BODY].skeleton;
            } else if (strstr(part->model_name, lbl_1_data_22A2C) != NULL) {
                skeleton = rob->slots[ROB_HAND_L].skeleton;
            } else if (strstr(part->model_name, lbl_1_data_22A34) != NULL) {
                skeleton = rob->slots[ROB_HAND_R].skeleton;
            } else if (slot_part != 0) {
                if (strcmp(part->model_name, lbl_1_data_23190) == 0) {
                    sprintf(buf3, "%s_TUE", game_b_strtable_get(&rob->slots[ROB_BODY].motions->names, rob->slots[ROB_BODY].motion));
                } else {
                    sprintf(buf3, "%s%s", game_b_strtable_get(&rob->slots[ROB_BODY].motions->names, rob->slots[ROB_BODY].motion), part->model_name);
                }
                for (j = 0; j < 20; j++) {
                    if (rob->accessories[j].skeleton != NULL && rob->accessories[j].motions != NULL &&
                        strcmp(game_b_strtable_get(&rob->accessories[j].motions->names, rob->accessories[j].motion), buf3) == 0) {
                        skeleton = rob->accessories[j].skeleton;
                        break;
                    }
                }
            } else {
                skeleton = rob->slots[ROB_FACE].skeleton;
            }
            if (lbl_1_bss_960 == 1) {
                eye = rob->slots[ROB_EYE].skeleton;
                lip = NULL;
            } else if (rob->speech.active != 0) {
                lip = rob->slots[ROB_LIP].skeleton;
                eye = rob->slots[ROB_EYE].skeleton;
            } else {
                lip = NULL;
                eye = NULL;
            }
            for (k = 0, o = out; k < node->matrixCount; k++, o++) {
                if (lip != NULL && skeleton == rob->slots[ROB_FACE].skeleton && part->joints[k] >= 1 && part->joints[k] <= 18) {
                    p = &lip->joints[part->joints[k]];
                } else if (eye != NULL && skeleton == rob->slots[ROB_FACE].skeleton && part->joints[k] >= 28 &&
                           part->joints[k] <= 48) {
                    p = &eye->joints[part->joints[k]] - 27;
                } else {
                    p = &skeleton->joints[part->joints[k]];
                }
                *o = p->mtx;
            }
        } else if (node->flags & 0xC) {
            fn_80077A20(node, 0);
        }
        if (strstr(part->model_name, lbl_1_data_22A3C) != NULL) {
            continue;
        }
        if (arg1 != 0 && active == 0) {
            continue;
        }
        fn_80072558();
        if (strcmp(part->model_name, lbl_1_data_22A44) == 0 && !(rob->flags & 0x08000000)) {
            lbl_1_data_277F0 = lbl_1_data_277F0 * 0x676A4B6B + 0x33CB;
            fn_1_56018(0);
            fn_1_92554_items(node, rob);
            fn_1_56018(1);
            fn_1_557C4(node);
            fn_1_56018(0);
        } else {
            fn_1_556B8(node);
        }
        if (rob->flags & 0x08000000) {
            fn_80077A20(node, 0);
        }
        if (rob->character == 25 && strcmp(part->model_name, lbl_1_data_23420) == 0) {
            fn_1_977BC(rob, skeleton);
        }
    }
    if (arg1 != 0) {
        fn_1_107F50(rob);
    } else {
        fn_1_107F2C(rob);
    }
    if (rob->character == 16 && (rob->lod == 0 || rob->lod == 1)) {
        flag = 1;
        if (strncmp(game_b_strtable_get(&rob->slots[ROB_BODY].motions->names, rob->slots[ROB_BODY].motion), "INT_14", 6) == 0) {
            n = rob->slots[ROB_BODY].skeleton->motion.frame;
            if (n >= 0 && n < 72) {
                node2 = fn_80071268(rob->models[rob->lod], "GUSTER_HELMET");
            } else if (n >= 72 && n < 164) {
                node2 = fn_80071268(rob->models[rob->lod], "GUSTER_MOHI");
                flag = 0;
            } else if (n >= 164 && n < 234) {
                node2 = fn_80071268(rob->models[rob->lod], "GUSTER_AFRO");
                flag = 0;
            } else if (n >= 234 && n < 330) {
                node2 = NULL;
            } else if (n >= 330 && n < 460) {
                node2 = fn_80071268(rob->models[rob->lod], "GUSTER_HELMET");
            } else {
                node2 = fn_80071268(rob->models[rob->lod], "GUSTER_MOHI_D");
                flag = 0;
            }
        } else {
            node2 = fn_80071268(rob->models[rob->lod], "GUSTER_HELMET");
        }
        if (node2 != NULL) {
            base = rob->slots[ROB_BODY].skeleton->joints;
            fn_1_92554_place(rob);
            lbl_8006DFC4(base[5].mtx);
            lbl_8006E0B4(0.05 * zero, 0.05 * zero, 0.05 * zero);
            mathutil_mtxA_rotate_z(0);
            mathutil_mtxA_rotate_y(0);
            mathutil_mtxA_rotate_x(0);
            fn_80072558();
            n = ord_tbl_get_entry_index(ord_tbl_get_entry_for_pos(&node2->center));
            if (flag) {
                fn_1_556B8(node2);
            } else {
                fn_1_55924(node2, n + j);
            }
        }
    }
    if (rob->character == 35 && rob->lod == 0 &&
        strncmp(game_b_strtable_get(&rob->slots[ROB_BODY].motions->names, rob->slots[ROB_BODY].motion), "INT_15", 6) == 0) {
        n = rob->slots[ROB_BODY].skeleton->motion.frame;
        node2 = fn_80071268(rob->models[rob->lod], "GOROH_FIGURE");
        if (node2 != NULL && n >= 86 && n <= 357) {
            base = rob->slots[ROB_BODY].skeleton->joints;
            fn_1_92554_place(rob);
            lbl_8006DFC4(base[15].mtx);
            lbl_8006E0B4(0.05f, 0.005f, -0.0175f);
            mathutil_mtxA_rotate_z(-0x2000);
            mathutil_mtxA_rotate_y(-0x293E);
            mathutil_mtxA_rotate_x(0xB60);
            fn_80072558();
            fn_1_556B8(node2);
        }
    }
    if (rob != NULL && rob->character == 32) {
        Vec3 v = {0.0f, 0.0f, 0.0f};
        Vec3 ra[2] = {{0.004585f, -0.05806f, -0.072865f}, {0.004585f, -0.05806f, 0.02932f}};
        Vec3 rb[2] = {{-0.004585f, -0.05806f, -0.072865f}, {-0.004585f, -0.05806f, 0.02932f}};

        if (rob->lod == 0 || rob->lod == 1) {
            p = rob->slots[ROB_BODY].skeleton->joints;
            nodes2 = rob->models[rob->lod];
            {
                Vec3 *r;
                f32 *prev;
                s32 w;

                for (r = ra, prev = lbl_1_data_27AB0, w = 0, mtx = &mathutilData->mtxA[0][0];
                     w < 2; w++, r++, prev++) {
                    lbl_8006D9D8(&rob->pos);
                    lbl_8006DFC4(p[21].mtx);
                    mathutil_mtxA_get_translate_vec(mtx, &v);
                    lbl_8006E0A4(r);
                    mathutil_mtxA_rotate_x(lbl_1_bss_6E988);
                    fn_80072558();
                    t = v.z - *prev;
                    *prev = v.z;
                    lbl_1_bss_6E988 -= (s16)(65535.0f * t);
                    fn_1_556B8(fn_80071268(nodes2, "SYARIN_R_F"));
                }
            }
            p = rob->slots[ROB_BODY].skeleton->joints;
            {
                Vec3 *r;
                f32 *prev;
                s32 w;

                for (r = rb, prev = lbl_1_data_27AB8, w = 0, mtx = &mathutilData->mtxA[0][0];
                     w < 2; w++, r++, prev++) {
                    lbl_8006D9D8(&rob->pos);
                    lbl_8006DFC4(p[26].mtx);
                    mathutil_mtxA_get_translate_vec(mtx, &v);
                    lbl_8006E0A4(r);
                    mathutil_mtxA_rotate_x(lbl_1_bss_6E988);
                    fn_80072558();
                    t = v.z - *prev;
                    *prev = v.z;
                    lbl_1_bss_6E988 -= (s16)(65535.0f * t);
                    fn_1_556B8(fn_80071268(nodes2, "SYARIN_R_F"));
                }
            }
        }
    }
}
/* fzgx:end fn_1_92554 */

/* fzgx:begin fn_1_933D8 */
void fn_1_933D8(Rob *rob, RobSlot *slot, s32 motion) {
    MotaList *list;
    s32 value;
    MotaGroup *group;

    if (slot == &rob->slots[ROB_BODY]) {
        list = rob->motion_list;
        fn_1_95158(rob);
        if (list != 0) {
            value = fn_1_97174(list, 0, game_b_strtable_get(&slot->skeleton->motions->names, motion));
            if (value < 0) {
                value = 0;
            }
            list->group = 0;
            if ((s32)list->group_count > 0) {
                group = list->groups;
            } else {
                group = list->extra_groups + -list->extra_group_base;
            }
            group->current = (u16)value;
        }
        fn_1_93734(rob, game_b_strtable_get(&slot->motions->names, motion));
    }
    fn_1_4270C(slot->skeleton, 0, motion);
    slot->motion = (u16)motion;
}
/* fzgx:end fn_1_933D8 */

/* fzgx:begin fn_1_934CC */
void fn_1_934CC(Rob *rob, RobSlot *slot, const char *name) {
    s32 value;
    MotaList *list;
    s32 result;
    MotaGroup *group;

    result = game_b_strtable_find(&slot->skeleton->motions->names, name);
    if (result + 0x10000u == 0xffff) {
        result = 0;
    }
    if (slot == &rob->slots[ROB_BODY]) {
        list = rob->motion_list;
        fn_1_95158(rob);
        if (list != 0) {
            value = fn_1_97174(list, 0, game_b_strtable_get(&slot->skeleton->motions->names, result & 0xffff));
            if (value < 0) {
                value = 0;
            }
            list->group = 0;
            if ((s32)list->group_count > 0) {
                group = list->groups;
            } else {
                group = list->extra_groups + -list->extra_group_base;
            }
            group->current = (u16)value;
        }
        fn_1_93734(rob, game_b_strtable_get(&slot->motions->names, result & 0xffff));
    }
    fn_1_4270C(slot->skeleton, 0, result & 0xffff);
    slot->motion = (u16)result;
}
/* fzgx:end fn_1_934CC */

/* fzgx:begin fn_1_935E4 */
// Starts the named motion on a slot, blending from the current one over the given number of frames.

void fn_1_935E4(Rob *rob, RobSlot *slot, const char *name, f32 blend) {
    u16 flags;
    u32 id;
    u16 short_value;
    MotaList *list;
    MotaGroup *group;
    s32 value;

    id = game_b_strtable_find(&slot->skeleton->motions->names, name);
    if (id + 0x10000 == 0xffff) {
        id = 0;
    }

    flags = 0;
    if (slot == &rob->slots[ROB_BODY]) {
        list = rob->motion_list;
        if (list != 0) {
            value = fn_1_97174(list, 0, game_b_strtable_get(&slot->skeleton->motions->names, id));
            if (value < 0) {
                value = 0;
            }

            short_value = value;
            list->group = 0;
            if ((s32)list->group_count > 0) {
                group = list->groups;
            } else {
                group = list->extra_groups + -list->extra_group_base;
            }
            group->current = short_value;
        }

        fn_1_943F8(rob, game_b_strtable_get(&slot->motions->names, id), blend);
    }

    if (blend > 50.0f) {
        flags |= 0xc0;
    } else {
        flags |= 0x60;
    }

    fn_1_42AD0(slot->skeleton, 0, id, blend, flags);
    slot->motion = id;
}
/* fzgx:end fn_1_935E4 */

/* fzgx:begin fn_1_93734 */
static inline char *lookup(PartEntry *tbl, u32 n, u32 kind, u32 idx) {
    u32 j;
    for (j = 0; j < n; j++) {
        if (kind == tbl[j].id && idx == tbl[j].index) {
            return tbl[j].node;
        }
    }
    return 0;
}

/* Hooks a slot up to animation entry ID; slot 0 also retargets the car node. */

#define APPLY(S, ID, F) \
    do { \
        if (S == &rob->slots[ROB_BODY]) { \
            MotaList *list = rob->motion_list; s32 value; MotaGroup *group; \
            fn_1_95158(rob); \
            if (list != 0) { \
                value = fn_1_97174(list, 0, game_b_strtable_get(&(S)->skeleton->motions->names, (ID) & 0xffff)); \
                if (value < 0) { \
                    value = 0; \
                } \
                list->group = 0; \
                if ((s32)list->group_count > 0) { \
                    group = list->groups; \
                } else { \
                    group = list->extra_groups + -list->extra_group_base; \
                } \
                group->current = (u16)value; \
            } \
            fn_1_93734(rob, game_b_strtable_get(&(S)->motions->names, (ID) & 0xffff)); \
        } \
        fn_1_4270C((S)->skeleton, 0, (ID) & 0xffff); \
        (S)->motion = ID; \
        (S)->own_motion = F; \
    } while (0)

void fn_1_93734(Rob *rob, const char *name) {
    char buf[0x40];
    u8 buf2[0x40];
    u32 id;
    RobSlot *sa;
    RobSlot *sc;
    RobSlot *sd;
    RobSlot *se;
    RobSlot *slot;
    RobSlot *sb;
    u32 i;
    sa = &rob->slots[ROB_HAND_L];
    if (sa->skeleton != 0 && sa->motions != 0) {
        sprintf(buf, "%s_TE_RM", name);
        id = game_b_strtable_find(&sa->skeleton->motions->names, buf);
        if (id != -1) {
            APPLY(sa, id, 1);
        } else {
            strcpy(buf, "TE_RM");
            id = game_b_strtable_find(&sa->skeleton->motions->names, buf);
            if (id == -1) {
                APPLY(sa, 0, 0);
            } else {
                APPLY(sa, id, 1);
            }
        }
    }

    sb = &rob->slots[ROB_HAND_R];
    if (sb->skeleton != 0 && sb->motions != 0) {
        sprintf(buf, "%s_TE_R", name);
        id = game_b_strtable_find(&sb->skeleton->motions->names, buf);
        if (id != -1) {
            APPLY(sb, id, 1);
        } else {
            strcpy(buf, "TE_R");
            id = game_b_strtable_find(&sb->skeleton->motions->names, buf);
            if (id == -1) {
                id = 0;
            }
            APPLY(sb, id, 0);
        }
    }

    sc = &rob->slots[ROB_FACE];
    if (sc->skeleton != 0 && sc->motions != 0) {
        sprintf(buf, "%s_FACE", name);
        if (strstr(name, "INT") != 0 && rob->character != 0x2c) {
            if ((u32)game_b_strtable_find(&sc->skeleton->motions->names, buf) == -1) {
                sprintf(buf, "INT_FACE_TEST", lbl_1_data_26D50);
            }
        }
        id = game_b_strtable_find(&sc->skeleton->motions->names, buf);
        if (id != -1) {
            APPLY(sc, id, 1);
        } else {
            APPLY(sc, 0, 0);
        }
    }

    sd = &rob->slots[ROB_LIP];
    if (sd->skeleton != 0 && sd->motions != 0) {
        sprintf(buf, "%s_LIP", name);
        id = game_b_strtable_find(&sd->skeleton->motions->names, buf);
        if (id != -1) {
            APPLY(sd, id, 1);
        } else {
            APPLY(sd, 0, 0);
        }
    }

    se = &rob->slots[ROB_EYE];
    if (se->skeleton != 0 && se->motions != 0) {
        sprintf(buf, "%s_EYE", name);
        id = game_b_strtable_find(&se->skeleton->motions->names, buf);
        if (id != -1) {
            APPLY(se, id, 1);
        } else {
            APPLY(se, 0, 0);
        }
    }

    for (i = 0; i < 20; i++) {
        slot = &rob->accessories[i];
        if (slot->skeleton != 0 && slot->motions != 0) {
            strcpy((char *)buf2, lookup(lbl_1_data_274D4, lbl_1_data_277EC, rob->character, i));
            if (buf2[0] != 0) {
                sprintf(buf, "%s_%s", name, buf2);
                id = game_b_strtable_find(&slot->skeleton->motions->names, buf);
                if (id != -1) {
                    APPLY(slot, id, 1);
                } else {
                    APPLY(slot, 0, 0);
                }
            }
        }
    }
}
#undef APPLY
/* fzgx:end fn_1_93734 */

/* fzgx:begin fn_1_943F8 */
/* Hooks a slot up to animation entry ID; slot 0 also retargets the car node. */

#define APPLY(S, ID, F) \
    do { \
        if (S == &rob->slots[ROB_BODY]) { \
            MotaList *list = rob->motion_list; s32 value; MotaGroup *group; \
            fn_1_95158(rob); \
            if (list != 0) { \
                value = fn_1_97174(list, 0, game_b_strtable_get(&(S)->skeleton->motions->names, (ID) & 0xffff)); \
                if (value < 0) { \
                    value = 0; \
                } \
                list->group = 0; \
                if ((s32)list->group_count > 0) { \
                    group = list->groups; \
                } else { \
                    group = list->extra_groups + -list->extra_group_base; \
                } \
                group->current = (u16)value; \
            } \
            fn_1_93734(rob, game_b_strtable_get(&(S)->motions->names, (ID) & 0xffff)); \
        } \
        fn_1_4270C((S)->skeleton, 0, (ID) & 0xffff); \
        (S)->motion = ID; \
        (S)->own_motion = F; \
    } while (0)

#define APPLYF(S, ID, F) \
    do { flags = 0; \
        if (S == &rob->slots[ROB_BODY]) { \
            MotaList *list = rob->motion_list; s32 value; MotaGroup *group; \
            if (list != 0) { \
                value = fn_1_97174(list, 0, game_b_strtable_get(&(S)->skeleton->motions->names, (ID) & 0xffff)); \
                if (value < 0) { \
                    value = 0; \
                } \
                list->group = 0; \
                if ((s32)list->group_count > 0) { \
                    group = list->groups; \
                } else { \
                    group = list->extra_groups + -list->extra_group_base; \
                } \
                group->current = (u16)value; \
            } \
            fn_1_943F8(rob, game_b_strtable_get(&(S)->motions->names, (ID) & 0xffff), blend); \
        } \
        if (blend > 50.0f) flags |= 0xc0; else flags |= 0x60; \
        fn_1_42AD0((S)->skeleton, 0, ID, blend, flags); \
        (S)->motion = ID; \
        (S)->own_motion = F; \
    } while (0)

void fn_1_943F8(Rob *rob, const char *name, f32 blend) {
    char buf[0x40];
    u8 buf2[0x40];
    u16 flags;
    u32 id;
    RobSlot *sc;
    RobSlot *sd;
    RobSlot *se;
    RobSlot *slot;
    RobSlot *sa;
    RobSlot *sb;
    u32 i;
    sa = &rob->slots[ROB_HAND_L];
    if (sa->skeleton != 0 && sa->motions != 0) {
        sprintf(buf, "%s_TE_RM", name);
        id = game_b_strtable_find(&sa->skeleton->motions->names, buf);
        if (id != -1) {
            APPLYF(sa, id, 1);
        } else {
            u32 fallback;
            strcpy(buf, "TE_RM");
            fallback = game_b_strtable_find(&sa->skeleton->motions->names, buf);
            if (fallback == -1) fallback = 0;
            APPLYF(sa, fallback, 0);
        }
    }

    sb = &rob->slots[ROB_HAND_R];
    if (sb->skeleton != 0 && sb->motions != 0) {
        sprintf(buf, "%s_TE_R", name);
        id = game_b_strtable_find(&sb->skeleton->motions->names, buf);
        if (id != -1) {
            APPLYF(sb, id, 1);
        } else {
            u32 fallback;
            strcpy(buf, "TE_R");
            fallback = game_b_strtable_find(&sb->skeleton->motions->names, buf);
            if (fallback == -1) {
                fallback = 0;
            }
            APPLYF(sb, fallback, 0);
        }
    }

    sc = &rob->slots[ROB_FACE];
    if (sc->skeleton != 0 && sc->motions != 0) {
        sprintf(buf, "%s_FACE", name);
        if (strstr(name, "INT") != 0 && rob->character != 0x2c) {
            if ((u32)game_b_strtable_find(&sc->skeleton->motions->names, buf) == -1) {
                sprintf(buf, "INT_FACE_TEST", lbl_1_data_26D50);
            }
        }
        id = game_b_strtable_find(&sc->skeleton->motions->names, buf);
        if (id != -1) {
            APPLY(sc, id, 1);
        } else {
            APPLY(sc, 0, 0);
        }
    }

    sd = &rob->slots[ROB_LIP];
    if (sd->skeleton != 0 && sd->motions != 0) {
        sprintf(buf, "%s_LIP", name);
        id = game_b_strtable_find(&sd->skeleton->motions->names, buf);
        if (id != -1) {
            APPLY(sd, id, 1);
        } else {
            APPLY(sd, 0, 0);
        }
    }

    se = &rob->slots[ROB_EYE];
    if (se->skeleton != 0 && se->motions != 0) {
        sprintf(buf, "%s_EYE", name);
        id = game_b_strtable_find(&se->skeleton->motions->names, buf);
        if (id != -1) {
            APPLY(se, id, 1);
        } else {
            APPLY(se, 0, 0);
        }
    }

    for (i = 0; i < 20; i++) {
        slot = &rob->accessories[i];
        if (slot->skeleton != 0 && slot->motions != 0) {
            strcpy((char *)buf2, lookup(lbl_1_data_274D4, lbl_1_data_277EC, rob->character, i));
            if (buf2[0] != 0) {
                sprintf(buf, "%s_%s", name, buf2);
                id = game_b_strtable_find(&slot->skeleton->motions->names, buf);
                if (id != -1) {
                    APPLY(slot, id, 1);
                } else {
                    APPLY(slot, 0, 0);
                }
            }
        }
    }
}
#undef APPLY
#undef APPLYF
/* fzgx:end fn_1_943F8 */

/* fzgx:begin fn_1_950E8 */
/* The name of the motion a slot plays. */
char *fn_1_950E8(RobSlot *slot) {
    if (slot == 0) {
        return 0;
    }
    return game_b_strtable_get(&slot->motions->names, slot->motion);
}
/* fzgx:end fn_1_950E8 */

/* fzgx:begin fn_1_95120 */
/* Has the motion of a slot ended? */
s32 fn_1_95120(RobSlot *slot) {
    s32 result;

    if (slot == 0) {
        return 0;
    }
    if (slot->skeleton->motion.frame >= slot->skeleton->motion.length) {
        result = 1;
    } else {
        result = 0;
    }
    return result;
}
/* fzgx:end fn_1_95120 */

/* fzgx:begin fn_1_95158 */
void fn_1_95158(Rob *rob) {
    f32 value0;
    f32 value1;

    lbl_8006DAEC();
    lbl_8006D758();
    lbl_8006E0B4(rob->pos.x, rob->pos.y + rob->height, rob->pos.z);
    mathutil_mtxA_rotate_z(rob->rot_z);
    mathutil_mtxA_rotate_y(rob->rot_y);
    mathutil_mtxA_rotate_x(rob->rot_x);
    lbl_8006E14C(rob->scale);
    lbl_8006DFC4(rob->slots[ROB_BODY].skeleton->joints->mtx);
    value0 = lbl_801A6D00->mtxA[0][3];
    value1 = lbl_801A6D00->mtxA[2][3];
    lbl_8006DB30();
    rob->pos.x = value0;
    rob->pos.z = value1;
}
/* fzgx:end fn_1_95158 */

/* fzgx:begin fn_1_95210 */
void fn_1_95210(RobMotionQueue *queue) {
    fn_80008BEC(queue, 0, sizeof(RobMotionQueue));
}
/* fzgx:end fn_1_95210 */

/* fzgx:begin fn_1_95238 */
static inline void rob_set_body_motion(Rob *rob, u16 id) {
    s32 value;
    MotaGroup *group;
    f32 (*mtx)[4];
    f32 z;
    f32 x;
    MotaList *list;

    list = rob->motion_list;
    lbl_8006DAEC();
    lbl_8006D758();
    lbl_8006E0B4(rob->pos.x, rob->pos.y + rob->height, rob->pos.z);
    mathutil_mtxA_rotate_z(rob->rot_z);
    mathutil_mtxA_rotate_y(rob->rot_y);
    mathutil_mtxA_rotate_x(rob->rot_x);
    lbl_8006E14C(rob->scale);
    lbl_8006DFC4(rob->slots[ROB_BODY].skeleton->joints->mtx);
    mtx = lbl_801A6D00->mtxA;
    x = mtx[0][3];
    z = mtx[2][3];
    lbl_8006DB30();
    rob->pos.x = x;
    rob->pos.z = z;
    if (list) {
        value = fn_1_97174(list, 0, game_b_strtable_get(&rob->slots[ROB_BODY].skeleton->motions->names, id));
        if (value < 0) {
            value = 0;
        }
        list->group = 0;
        if ((s32)list->group_count > 0) {
            group = list->groups;
        } else {
            group = list->extra_groups + -list->extra_group_base;
        }
        group->current = (u16)value;
    }
    fn_1_93734(rob, game_b_strtable_get(&rob->slots[ROB_BODY].motions->names, id));
    fn_1_4270C(rob->slots[ROB_BODY].skeleton, 0, id);
    rob->slots[ROB_BODY].motion = id;
}

/* Starts a motion queue: measures every motion in it and goes back to the first. */
void fn_1_95238(Rob *rob, RobMotionQueue *queue) {
    u32 i;

    queue->current = 0;
    queue->frame = 0.0f;
    queue->total = 0.0f;
    for (i = 0; i < queue->count; i++) {
        rob_set_body_motion(rob, queue->motions[i]);
        queue->total = queue->total + rob->slots[ROB_BODY].skeleton->motion.length;
        queue->length[i] = rob->slots[ROB_BODY].skeleton->motion.length;
    }
    rob_set_body_motion(rob, queue->motions[0]);
}
/* fzgx:end fn_1_95238 */

/* fzgx:begin fn_1_9550C */
/* Moves on to the motion that the queue's clock points at, blending over the previous entry's time. */
void fn_1_9550C(Rob *rob, RobMotionQueue *queue) {
    s32 tmp_ra2;
    f32 value;
    s32 tmp_ra1;
    u16 flags;
    u16 id;

    value = queue->frame;
    {
        u32 i;
        for (i = 0; i < queue->count; i++) {
            MotaList *list;
            f32 blend;

            value -= queue->length[i];
            if (value < (0.0f)) {
                tmp_ra1 = queue->current;

                if (tmp_ra1 == i) {
                    break;
                }
                if (i != 0) {
                    rob->slots[ROB_BODY].skeleton->blend_frame = (0.0f);
                    rob->slots[ROB_BODY].skeleton->blend_length = queue->blend[i - 1];
                }
                list = rob->motion_list;
                blend = rob->slots[ROB_BODY].skeleton->blend_length;
                id = queue->motions[i];
                flags = 0;
                if (list != 0) {
                    MotaGroup *group;
                    s32 result;

                    result = fn_1_97174(list, 0, game_b_strtable_get(&rob->slots[ROB_BODY].skeleton->motions->names, id));
                    if (result < 0) {
                        result = 0;
                    }
                    list->group = 0;
                    tmp_ra2 = list->group_count;
                    if (tmp_ra2 > 0) {
                        group = list->groups;
                    } else {
                        group = list->extra_groups + -list->extra_group_base;
                    }
                    group->current = (u16)result;
                }
                fn_1_943F8(rob, game_b_strtable_get(&rob->slots[ROB_BODY].motions->names, id), blend);
                if (blend > (50.0f)) {
                    flags |= 0xc0;
                } else {
                    flags |= 0x60;
                }
                fn_1_42AD0(rob->slots[ROB_BODY].skeleton, 0, id, blend, flags);
                rob->slots[ROB_BODY].motion = id;
                queue->current = i;
                break;
            }
        }
    }
}
/* fzgx:end fn_1_9550C */

/* fzgx:begin fn_1_956B8 */
void fn_1_956B8(RobMotionQueue *queue) {
    queue->frame += 1.0f;
    if (queue->frame >= queue->total) {
        queue->frame -= queue->total;
    }
}
/* fzgx:end fn_1_956B8 */

/* fzgx:begin fn_1_956EC */
/* Retail layout of the car.c .data section (lbl_1_data_209C0). */

void fn_1_956EC(s32 id, u32 mask) {
    char *name;
    u32 hi;
    u32 i;
    s32 special;
    char buf[64];

    name = lbl_1_data_20D1C[id];
    fn_1_12AB38("motion");
    sprintf(buf, "%s.skl", name);
    fn_1_465D0(buf, 1);

    special = isSpecial(id);
    if ((mask & (special ? (7u << 29) : (3u << 30))) &&
        (lbl_1_data_26674[id] & 0x40000000)) {
        sprintf(buf, "%s_handr.skl", name);
        fn_1_465D0(buf, 1);
        sprintf(buf, "%s_handl.skl", name);
        fn_1_465D0(buf, 1);
    }
    hi = mask & (3u << 30);
    if (hi && (lbl_1_data_26674[id] & 0x20000000)) {
        sprintf(buf, "%s_face.skl", name);
        fn_1_465D0(buf, 1);
    }
    if (hi && (lbl_1_data_26674[id] & 0x10000000)) {
        sprintf(buf, "%s_lip.skl", name);
        fn_1_465D0(buf, 1);
    }
    if (hi && (lbl_1_data_26674[id] & 0x08000000)) {
        sprintf(buf, "%s_eye.skl", name);
        fn_1_465D0(buf, 1);
    }
    if ((mask & (7u << 29)) && (lbl_1_data_26674[id] & 0x04000000)) {
        for (i = 0; i < 20; i++) {
            sprintf(buf, "%s.skl", findPart(id, i));
            if (strcmp(buf, ".skl")) {
                fn_1_465D0(buf, 1);
            }
        }
    }
    fn_1_12AB38("..");
}
/* fzgx:end fn_1_956EC */

/* fzgx:begin fn_1_95950 */
void fn_1_95950(Rob *rob) {
    u32 v9;
    RaceSelect *p_lbl_1_bss_8B3A0;
    char **v0;
    char *v2;
    u32 v1;
    u32 v18;
    Skeleton *skeleton;
    s32 special;
    s32 v4;
    u32 mask;
    char *name;
    char path[64];
    v0 = lbl_1_data_20D1C;
    v1 = rob->lod_mask;
    v2 = v0[rob->character];
    fn_1_12AB38("motion");
    sprintf(path, "%s.skl", v2);
    fn_1_12A8A4(path, &rob->slots[ROB_BODY].skeleton_file);
    rob->slots[ROB_BODY].skeleton = fn_1_4630(__OSCurrHeap, *rob->slots[ROB_BODY].skeleton_file * sizeof(SkeletonJoint) + sizeof(Skeleton), "rob.c", 0xae0);
    skeleton = rob->slots[ROB_BODY].skeleton;
    fn_1_4247C(skeleton, (SkeletonJoint *)(skeleton + 1), rob->slots[ROB_BODY].skeleton_file);
    special = rob->character == 0x15 || rob->character == 0x29 || rob->character == 0x21 || rob->character == 0x2a || rob->character == 0x2b;
    mask = special ? ~0x1fffffffU : ~0x3fffffffU;
    if ((v1 & mask) && (lbl_1_data_26674[rob->character] & 0x40000000)) {
        sprintf(path, "%s_handr.skl", v2);
        if (fn_1_12A8A4(path, &rob->slots[ROB_HAND_R].skeleton_file)) {
            rob->slots[ROB_HAND_R].skeleton = fn_1_4630(__OSCurrHeap, *rob->slots[ROB_HAND_R].skeleton_file * sizeof(SkeletonJoint) + sizeof(Skeleton), "rob.c", 0xaef);
            skeleton = rob->slots[ROB_HAND_R].skeleton;
            fn_1_4247C(skeleton, (SkeletonJoint *)(skeleton + 1), rob->slots[ROB_HAND_R].skeleton_file);
        }
        sprintf(path, "%s_handl.skl", v2);
        if (fn_1_12A8A4(path, &rob->slots[ROB_HAND_L].skeleton_file)) {
            rob->slots[ROB_HAND_L].skeleton = fn_1_4630(__OSCurrHeap, *rob->slots[ROB_HAND_L].skeleton_file * sizeof(SkeletonJoint) + sizeof(Skeleton), "rob.c", 0xaf6);
            skeleton = rob->slots[ROB_HAND_L].skeleton;
            fn_1_4247C(skeleton, (SkeletonJoint *)(skeleton + 1), rob->slots[ROB_HAND_L].skeleton_file);
            fn_1_426AC(rob->slots[ROB_HAND_L].skeleton, lbl_1_data_26CC8);
            skeleton = rob->slots[ROB_HAND_L].skeleton;
            skeleton->flags |= 2;
        }
    }
    v9 = v1 & ~0x3fffffffU;
    if (v9 && (lbl_1_data_26674[rob->character] & 0x20000000)) {
        sprintf(path, "%s_face.skl", v2);
        if (fn_1_12A8A4(path, &rob->slots[ROB_FACE].skeleton_file)) {
            rob->slots[ROB_FACE].skeleton = fn_1_4630(__OSCurrHeap, *rob->slots[ROB_FACE].skeleton_file * sizeof(SkeletonJoint) + sizeof(Skeleton), "rob.c", 0xb03);
            skeleton = rob->slots[ROB_FACE].skeleton;
            fn_1_4247C(skeleton, (SkeletonJoint *)(skeleton + 1), rob->slots[ROB_FACE].skeleton_file);
        }
    }
    if (v9 && (lbl_1_data_26674[rob->character] & 0x10000000)) {
        sprintf(path, "%s_lip.skl", v2);
        if (fn_1_12A8A4(path, &rob->slots[ROB_LIP].skeleton_file)) {
            rob->slots[ROB_LIP].skeleton = fn_1_4630(__OSCurrHeap, *rob->slots[ROB_LIP].skeleton_file * sizeof(SkeletonJoint) + sizeof(Skeleton), "rob.c", 0xb0d);
            skeleton = rob->slots[ROB_LIP].skeleton;
            fn_1_4247C(skeleton, (SkeletonJoint *)(skeleton + 1), rob->slots[ROB_LIP].skeleton_file);
        }
    }
    if (v9 && (lbl_1_data_26674[rob->character] & 0x8000000)) {
        sprintf(path, "%s_eye.skl", v2);
        if (fn_1_12A8A4(path, &rob->slots[ROB_EYE].skeleton_file)) {
            rob->slots[ROB_EYE].skeleton = fn_1_4630(__OSCurrHeap, *rob->slots[ROB_EYE].skeleton_file * sizeof(SkeletonJoint) + sizeof(Skeleton), "rob.c", 0xb17);
            skeleton = rob->slots[ROB_EYE].skeleton;
            fn_1_4247C(skeleton, (SkeletonJoint *)(skeleton + 1), rob->slots[ROB_EYE].skeleton_file);
        }
    }
    if ((v1 & ~0x1fffffffU) && (lbl_1_data_26674[rob->character] & 0x4000000)) {
        p_lbl_1_bss_8B3A0 = &lbl_1_bss_8B3A0;
        for (v18 = 0; v18 < 20; v18++) {
            RobSlot *slot = &rob->accessories[v18];
            v4 = rob->character;
            if (v4 == 34 && rob->lod == 2 && lbl_1_bss_960 == 1 && p_lbl_1_bss_8B3A0->unk_4 == 4) {
                if (v18 != 1 && v18 != 5 && v18 != 9 && v18 != 11 && v18 != 13 && v18 != 15) continue;
            } else if (v4 == 34 && rob->lod == 1 && lbl_1_bss_960 == 14) {
                if (v18 - 1 > 3 && fn_15_5864() == 4) continue;
            } else if (v4 == 19 && rob->lod == 2 && lbl_1_bss_960 == 1 && p_lbl_1_bss_8B3A0->unk_4 == 4) continue;
            name = findPart(rob->character, v18);
            sprintf(path, "%s.skl", name);
            if (strcmp(path, "san_board.skl") == 0 || strcmp(path, "gen_board.skl") == 0 || strcmp(path, "goma_board.skl") == 0) {
                slot->skeleton = 0;
            } else if (strcmp(path, ".skl") != 0 && fn_1_12A9BC(path, &slot->skeleton_file)) {
                slot->skeleton = fn_1_4630(__OSCurrHeap, *slot->skeleton_file * sizeof(SkeletonJoint) + sizeof(Skeleton), "rob.c", 0xb30);
                skeleton = slot->skeleton;
                fn_1_4247C(skeleton, (SkeletonJoint *)(skeleton + 1), slot->skeleton_file);
            }
        }
    }
    fn_1_12AB38("..");
}
/* fzgx:end fn_1_95950 */

/* fzgx:begin fn_1_95EF0 */
static inline void rob_free_skeleton(RobSlot *slot, s32 line) {
    if (slot->skeleton_file != NULL) {
        fn_1_12ABB4(slot->skeleton_file);
        slot->skeleton_file = NULL;
    }
    if (slot->skeleton != NULL) {
        fn_1_46B4(__OSCurrHeap, slot->skeleton, "rob.c", line);
        slot->skeleton = NULL;
    }
}

void fn_1_95EF0(Rob *rob) {
    u32 i;

    rob_free_skeleton(&rob->slots[ROB_BODY], 0xB44);
    rob_free_skeleton(&rob->slots[ROB_HAND_R], 0xB49);
    rob_free_skeleton(&rob->slots[ROB_HAND_L], 0xB4B);
    rob_free_skeleton(&rob->slots[ROB_FACE], 0xB4D);
    rob_free_skeleton(&rob->slots[ROB_LIP], 0xB4F);
    rob_free_skeleton(&rob->slots[ROB_EYE], 0xB51);
    for (i = 0; i < ROB_ACCESSORY_COUNT; i++) {
        rob_free_skeleton(&rob->accessories[i], 0xB54);
    }
}
/* fzgx:end fn_1_95EF0 */

/* fzgx:begin fn_1_96130 */
void fn_1_96130(const char *path) {
    fn_1_12AB38("motion");
    fn_1_465D0(path, 1);
    fn_1_12AB38("..");
}
/* fzgx:end fn_1_96130 */

/* fzgx:begin fn_1_9617C */
/* Loads the motions of a slot. */
void fn_1_9617C(RobSlot *slot, const char *path) {
    fn_1_12AB38("motion");
    if (fn_1_12A8A4(path, &slot->motions) != 0) {
        game_b_reloc_table(slot->motions);
        fn_1_426E4(slot->skeleton, slot->motions);
    }
    fn_1_12AB38("..");
}
/* fzgx:end fn_1_9617C */

/* fzgx:begin fn_1_961F0 */
void fn_1_961F0(RobSlot *slot) {
    if (slot->motions != 0) {
        fn_1_12ABB4(slot->motions);
        slot->motions = 0;
    }
}
/* fzgx:end fn_1_961F0 */

/* fzgx:begin fn_1_96230 */
/* bit n of a mask counted from the most significant bit */

/* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). */
#define MASK_BIT(mask, n) PPC_RLWNM((mask), ((n) + 1) & 0x1F, 31, 31)

void fn_1_96230(Rob *rob, s32 idx, u32 mask1, u32 mask2, s32 flag) {
    char buf[0x40];
    s32 ok[5][4];
    const char *name;
    s32 i;
    s32 j;
    s32 id;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 4; j++) {
            ok[i][j] = 0;
        }
    }
    name = lbl_1_data_20D1C[idx];
    for (i = 0; i < 5; i++) {
        if (!MASK_BIT(mask1, i)) {
            continue;
        }
        for (j = 0; j < 4; j++) {
            if (!MASK_BIT(mask2, j)) {
                continue;
            }
            if (flag == 0 && rob->archives[i] != -1 &&
                (mask2 == 0x80000000 || mask2 == 0x40000000 || mask2 == 0x20000000 ||
                 mask2 == 0x10000000)) {
                sprintf(buf, "%s%s%s.tpl", name, sDirs[i], sExts[0]);
            } else {
                sprintf(buf, "%s%s%s.tpl", name, sDirs[i], sExts[j]);
            }
            if (flag) {
                fn_1_12AB38("chara");
                ok[i][j] = fn_1_465D0(buf, 1) >= 0;
                fn_1_12AB38("..");
            } else {
                struct AvTextureList *file;

                if (rob->archives[i] != -1) {
                    fn_1_12A2B8(1);
                    fn_1_12A2D0(rob->archives[i]);
                } else {
                    fn_1_12A2B8(0);
                }
                fn_1_12AB38("chara");
                file = fn_1_12AC00(buf);
                rob->textures[i][j] = file;
                ok[i][j] = NULL != file;
                fn_1_12AB38("..");
            }
            if (ok[i][j] == 0) {
                sprintf(buf, "%s%s.tpl", name, sDirs[i]);
                if (flag) {
                    fn_1_12AB38("chara");
                    ok[i][j] = fn_1_465D0(buf, 1) >= 0;
                    fn_1_12AB38("..");
                } else {
                    struct AvTextureList *file;

                    if (rob->archives[i] != -1) {
                        fn_1_12A2B8(1);
                        fn_1_12A2D0(rob->archives[i]);
                    } else {
                        fn_1_12A2B8(0);
                    }
                    fn_1_12AB38("chara");
                    file = fn_1_12AC00(buf);
                    rob->textures[i][j] = file;
                    ok[i][j] = NULL != file;
                    fn_1_12AB38("..");
                }
            }
        }
        for (j = 0; j < 4; j++) {
            if (ok[i][j]) {
                sprintf(buf, "%s%s.gma", name, sPacks[i]);
                if (flag) {
                    fn_1_12AB38("chara");
                    fn_1_465D0(buf, 1);
                    fn_1_12AB38("..");
                } else {
                    if (rob->archives[i] != -1) {
                        fn_1_12A2B8(1);
                        fn_1_12A2D0(rob->archives[i]);
                    } else {
                        fn_1_12A2B8(0);
                    }
                    fn_1_12AB38("chara");
                    rob->models[i] = fn_1_12ADA0(buf, rob->textures[i][j]);
                    fn_1_12AB38("..");
                }
                break;
            }
        }
    }
    if (flag == 0) {
        id = rob_first_slot(rob->archives);
        if (id != -1) {
            fn_1_12A2B8(1);
            fn_1_12A2D0(id);
        } else {
            fn_1_12A2B8(0);
        }
    }
}
#undef MASK_BIT
/* fzgx:end fn_1_96230 */

/* fzgx:begin fn_1_96630 */
/* Retail .data 27C50..27C87 holds these five formats right after fn_1_96230's strings and no retail function
   reads them: a static loader of the coin models that the retail link removed (strip.txt). Its body is a
   reconstruction from its strings only. */
static void rob_load_coin_models(char *buf, char *name) {
    sprintf(buf, "%s_100.gma", name);
    sprintf(buf, "%s_500.gma", name);
    sprintf(buf, "%s_1000.gma", name);
    sprintf(buf, "%s_3000.gma", name);
    sprintf(buf, "%s.gma", name);
}
void fn_1_96630(Rob *rob, u32 lod_mask, u32 color_mask) {
    fn_1_96230(rob, rob->character, lod_mask, color_mask, 0);
}
/* fzgx:end fn_1_96630 */

/* fzgx:begin fn_1_96664 */
void fn_1_96664(s32 character, u32 lod_mask, u32 color_mask) {
    fn_1_96230(NULL, character, lod_mask, color_mask, 1);
}
/* fzgx:end fn_1_96664 */

/* fzgx:begin fn_1_966A0 */
void fn_1_966A0(Rob *rob) {
    int i;
    int j;
    s32 value;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 4; j++) {
            if (rob->textures[i][j] != 0) {
                if (rob->archives[i] != -1) {
                    fn_1_12A2D0(rob->archives[i]);
                }
                fn_80071718(rob->textures[i][j]);
                rob->textures[i][j] = 0;
            }
        }
        if (rob->models[i] != 0) {
            if (rob->archives[i] != -1) {
                fn_1_12A2D0(rob->archives[i]);
            }
            fn_800711A8(rob->models[i]);
            rob->models[i] = 0;
        }
    }

    value = rob_first_slot(rob->archives);
    if (value != -1) {
        fn_1_12A2D0(value);
    }
}
/* fzgx:end fn_1_966A0 */

/* fzgx:begin fn_1_967A8 */
/* Loads the motion list and resolves the motion names it uses. */
void fn_1_967A8(Rob *rob, const char *path) {
    u32 i;

    fn_1_12AB38("motion");
    fn_1_12A8A4(path, &rob->motion_list_file);
    rob->motion_list = motasglist_eval_node(rob->motion_list_file);
    rob->motion_list->skeleton_file = rob->slots[ROB_BODY].skeleton_file;
    rob->motion_list->skeleton = rob->slots[ROB_BODY].skeleton;
    rob->motion_list->character = rob->character;
    motasglist_bind_data(rob->motion_list, rob->slots[ROB_BODY].motions);
    motasglist_for_each_type(rob->motion_list, 0, fn_1_96968, rob);
    motasglist_for_each_type(rob->motion_list, 1, fn_1_96968, rob);
    motasglist_for_each_type(rob->motion_list, 2, fn_1_969E8, rob);
    motasglist_for_each_type(rob->motion_list, 3, fn_1_96BC0, rob);
    motasglist_for_each_type(rob->motion_list, 4, fn_1_96A68, rob);
    for (i = 0; i < ROB_ACCESSORY_COUNT; i++) {
        lbl_1_bss_6E98C = i;
        motasglist_for_each_type(rob->motion_list, 5, fn_1_96AE8, rob);
    }
    fn_1_12AB38("..");
}
/* fzgx:end fn_1_967A8 */

/* fzgx:begin fn_1_968FC */
void fn_1_968FC(Rob *rob) {
    if (rob->motion_list_file != 0) {
        fn_1_12ABB4(rob->motion_list_file);
        rob->motion_list_file = 0;
    }

    if (rob->motion_list != 0) {
        rob->motion_list->skeleton_file = 0;
        rob->motion_list->skeleton = 0;
        motasglist_apply_track(rob->motion_list);
        rob->motion_list = 0;
    }
}
/* fzgx:end fn_1_968FC */

/* fzgx:begin fn_1_96968 */
/* The hand motion of that name, plus one (motasglist_for_each_type callback). */
u16 fn_1_96968(void *arg, const char *name) {
    Rob *rob = arg;

    if (rob->slots[ROB_HAND_R].skeleton != 0 && rob->slots[ROB_HAND_R].motions != 0) {
        rob->hand_motion = game_b_strtable_find(&rob->slots[ROB_HAND_R].motions->names, "TE_R");
        return (game_b_strtable_find(&rob->slots[ROB_HAND_R].motions->names, name) + 1);
    }

    rob->hand_motion = 0;
    return 0;
}
/* fzgx:end fn_1_96968 */

/* fzgx:begin fn_1_969E8 */
/* The face motion of that name, plus one (motasglist_for_each_type callback). */
u16 fn_1_969E8(void *arg, const char *name) {
    Rob *rob = arg;

    if (rob->slots[ROB_FACE].skeleton != 0 && rob->slots[ROB_FACE].motions != 0) {
        rob->face_motion = game_b_strtable_find(&rob->slots[ROB_FACE].motions->names, lbl_1_data_22A24);
        return (game_b_strtable_find(&rob->slots[ROB_FACE].motions->names, name) + 1);
    }

    rob->face_motion = 0;
    return 0;
}
/* fzgx:end fn_1_969E8 */

/* fzgx:begin fn_1_96A68 */
/* The eye motion of that name, plus one (motasglist_for_each_type callback). */
u16 fn_1_96A68(void *arg, const char *name) {
    Rob *rob = arg;

    if (rob->slots[ROB_EYE].skeleton != 0 && rob->slots[ROB_EYE].motions != 0) {
        rob->eye_motion = game_b_strtable_find(&rob->slots[ROB_EYE].motions->names, "EYE");
        return (game_b_strtable_find(&rob->slots[ROB_EYE].motions->names, name) + 1);
    }

    rob->eye_motion = 0;
    return 0;
}
/* fzgx:end fn_1_96A68 */

/* fzgx:begin fn_1_96AE8 */
u16 fn_1_96AE8(void *arg, const char *name) {
    return fn_1_96B14(arg, name, lbl_1_bss_6E98C);
}
/* fzgx:end fn_1_96AE8 */

/* fzgx:begin fn_1_96B14 */
u16 fn_1_96B14(Rob *rob, const char *name, s32 index) {
    if (rob->accessories[index].skeleton != 0 && rob->accessories[index].motions != 0) {
        rob->accessory_motions[index] = game_b_strtable_find(&rob->accessories[index].motions->names, "ACCE");
        return (game_b_strtable_find(&rob->accessories[index].motions->names, name) + 1);
    }

    rob->accessory_motions[index] = 0;
    return 0;
}
/* fzgx:end fn_1_96B14 */

/* fzgx:begin fn_1_96BC0 */
/* The lip motion of that name, plus one (motasglist_for_each_type callback). */
u16 fn_1_96BC0(void *arg, const char *name) {
    Rob *rob = arg;

    if (rob->slots[ROB_LIP].skeleton != 0 && rob->slots[ROB_LIP].motions != 0) {
        rob->lip_motion = game_b_strtable_find(&rob->slots[ROB_LIP].motions->names, "LIP");
        return (game_b_strtable_find(&rob->slots[ROB_LIP].motions->names, name) + 1);
    }

    rob->lip_motion = 0;
    return 0;
}
/* fzgx:end fn_1_96BC0 */

/* fzgx:begin fn_1_96C40 */
/* Unknown retail object: .rodata 4014 (-1.0f) between the 935E4 and fn_1_96C40 constants; no retail function reads it. */
const f32 lbl_1_rodata_4014 = -1.0f;
#include "dolphin/GXVert.h"

void fn_1_96C40(void *arg0) {
    Rob *rob = arg0;
    GXColor colA = {0x40, 0x40, 0x60, 0x80};
    GXColor colB = {0x00, 0x00, 0x00, 0x00};
    s32 pass;
    s32 i;
    s32 j;
    s32 cx;
    s32 cz;
    GXColor c0;
    GXColor c1;
    f32 x0;
    f32 x1;
    f32 z0;
    f32 z1;

    lbl_8006DCA4();
    GXLoadPosMtxImm(lbl_801A6D00->mtxA, 0);
    cx = (s32)rob->pos.x;
    cz = (s32)rob->pos.z;
    fn_800724C8();
    fn_8007245C(0x2200);
    fn_80074788(1);
    c0 = colA;
    fn_800725DC(&c0);
    c1 = colB;
    fn_80072614(&c1);
    fn_800747D0(4, 0, 0, 0, 0, 0, 2);
    fn_80074660(0);
    fn_80073678(1);
    fn_80073C6C(0);
    fn_80072AB0(0, 0, 0);
    fn_800734A8(0, 255, 255, 4);
    fn_80072EDC(0, 4);
    fn_80072864(0);
    for (pass = 0; pass < 2; pass++) {
        for (i = -10; i <= 10; i++) {
            x0 = (cx + i) - 0.5f;
            x1 = 0.5f + (cx + i);
            for (j = -10; j <= 10; j++) {
                if ((u32)pass == ((i + j) & 1)) {
                    continue;
                }
                z0 = (cz + j) - 0.5f;
                z1 = 0.5f + (cz + j);
                GXBegin(0x80, 7, 4);
                GXPosition3f32(x0, 0.0f, z0);
                GXTexCoord2f32(0.0f, 0.0f);
                GXPosition3f32(x1, 0.0f, z0);
                GXTexCoord2f32(1.0f, 0.0f);
                GXPosition3f32(x1, 0.0f, z1);
                GXTexCoord2f32(1.0f, 1.0f);
                GXPosition3f32(x0, 0.0f, z1);
                GXTexCoord2f32(0.0f, 1.0f);
            }
        }
        {
            GXColor colC = {0x00, 0x20, 0x40, 0x80};

            fn_800725DC(&colC);
        }
    }
}

/* fzgx:end fn_1_96C40 */

/* fzgx:begin fn_1_96F20 */
/* Unknown retail object: .rodata 4028..407B, seven vectors between fn_1_96C40's and fn_1_96F20's literals; no
   retail function reads them. */
static const Vec3 lbl_1_rodata_4028[7] = {
    {0.0f, 0.0f, -0.085f}, {0.0f, -0.085f, 0.0f}, {0.0f, 1.0f, 0.0f}, {1.0f, 0.0f, 0.0f},
    {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f, 1.0f},
};
/* VIEWS */
void fn_1_96F20(Rob *rob) {
    Vec3 sp40;
    Vec3 sp34;
    Vec3 sp28;
    Vec3 sp1C;
    Vec3 sp10;
    f32 spC;
    f32 sp8;
    AvModel *head;
    void *cam;
    SkeletonJoint *joint;
    f32 f31_val;
    f32 mtx_x, mtx_y, mtx_z;

    cam = camera_get_state_object();
    head = fn_80071268(rob->models[rob->lod], lbl_1_data_22A1C);
    if (!head) {
        head = fn_80071268(rob->models[rob->lod], lbl_1_data_24EF0);
    }
    if (!head) {
        return;
    }

    camera_update_state(cam);
    lbl_8006E1F0(&sp10, 0.0f, 1.0f, 0.0f);
    get_perspective(&spC, 0, 0, &sp8);

    f31_val = lbl_8006D21C((0.5f * spC * 182.04445f));

    lbl_8006DAEC();
    joint = rob->slots[ROB_BODY].skeleton->joints;
    lbl_8006E0B4(rob->pos.x, rob->pos.y + rob->height, rob->pos.z);
    mathutil_mtxA_rotate_z(rob->rot_z);
    mathutil_mtxA_rotate_y(rob->rot_y);
    mathutil_mtxA_rotate_x(rob->rot_x);
    lbl_8006E14C(rob->scale);
    lbl_8006DFC4(joint->mtx);

    mtx_x = lbl_801A6D00->mtxA[0][3];
    mtx_y = lbl_801A6D00->mtxA[1][3];
    mtx_z = lbl_801A6D00->mtxA[2][3];
    lbl_8006DB30();

    sp28.x = mtx_x;
    sp28.y = mtx_y;
    sp28.z = mtx_z + (1.25f * head->radius) / f31_val;
    sp28.x *= 0.15f;
    sp28.y *= 0.15f;
    sp28.z *= 0.15f;
    if (sp28.z > sp8 + (mtx_z - head->radius)) {
        sp28.z = sp8 + (mtx_z - head->radius);
    }

    lbl_8006E2C0(&sp1C, 0.0f, 0.0f, mtx_z - sp28.z);
    fn_8006E250((void *)&sp28, (void *)&sp40);

    sp34.x = sp40.x + sp1C.x;
    sp34.y = sp40.y + sp1C.y;
    sp34.z = sp40.z + sp1C.z;

    camera_c_set_view(&sp40, &sp34, 0);
}
/* fzgx:end fn_1_96F20 */

/* fzgx:begin fn_1_97174 */
/* The entry of a motion list group that is called name, or -1. */
s32 fn_1_97174(MotaList *list, s32 track_index, const char *name) {
    MotaGroup *group = motasglist_get_entry(list, track_index);
    s32 index = 0;

    while (index < group->count) {
        MotaMotion *entry = motasglist_get_track_item(list, track_index, index);
        if (strcmp(list->names + entry->name, name) == 0) {
            return index;
        }
        index++;
    }
    return -1;
}
/* fzgx:end fn_1_97174 */

/* fzgx:begin fn_1_97204 */
/* Says the named line. */
void fn_1_97204(Rob *rob, const char *name) {
    fn_1_9724C(rob);
    if (fn_1_97F80(rob, name)) {
        return;
    }
}
/* fzgx:end fn_1_97204 */

/* fzgx:begin fn_1_9724C */
void fn_1_9724C(Rob *rob) {
    if (fn_1_98104(rob) == 0) {
        ADXT_Stop(lbl_1_bss_6EAD0->voice);
    }
}
/* fzgx:end fn_1_9724C */

/* fzgx:begin fn_1_97288 */
void fn_1_97288(Rob *rob) {
    char path[64];
    MotionRange blendIn;
    MotionRange current;
    MotionRange sub;
    u32 id;
    f32 vol;
    s32 i;
    s32 n;
    s32 rate;

    rob->slots[ROB_LIP].own_motion = 0;
    if (rob->speech.start != 0) {
        id = game_b_strtable_find(&rob->slots[ROB_LIP].skeleton->motions->names, lbl_1_data_26DC0[rob->speech.frames[rob->speech.index].vowel]);
        if (id == -1) {
            id = 0;
        }
        fn_1_4270C(rob->slots[ROB_LIP].skeleton, 0, rob->slots[ROB_LIP].motion = id);
        ADXT_Stop(lbl_1_bss_6EAD0->voice);
        if (strstr(rob->speech.name, "int_")) {
            sprintf(path, "snd/ahx/%s.ahx", rob->speech.name);
        } else if (strstr(rob->speech.name, lbl_1_data_20D00) || strstr(rob->speech.name, lbl_1_data_20C68)) {
            sprintf(path, "snd/ahx/gomar_shioh_%s.ahx", rob->speech.name + 5);
        } else if (strstr(rob->speech.name, "dai_") || strstr(rob->speech.name, lbl_1_data_20D08) ||
                   strstr(rob->speech.name, lbl_1_data_20D0C)) {
            sprintf(path, "snd/ahx/daisangen_%s.ahx", rob->speech.name + 4);
        } else {
            sprintf(path, "snd/ahx/%s.ahx", rob->speech.name);
        }
        ADXT_StartFname(lbl_1_bss_6EAD0->voice, path);
        rob->speech.start = 0;
        rob->speech.vowel = rob->speech.prev_vowel = rob->speech.frames[rob->speech.index].vowel;
        rob->speech.count = 0;
    } else if (rob->speech.index < rob->speech.frame_count - 1) {
        rob->speech.index++;
        vol = rob->speech.frames[rob->speech.index].volume / 65536.0f;
        vol = vol < 0.0f ? 0.0f : vol > lbl_1_data_26DD8 ? lbl_1_data_26DD8 : vol;
        if (rob->speech.vowel == rob->speech.frames[rob->speech.index].vowel) {
            rob->speech.count++;
        } else {
            rob->speech.count = 1;
            rob->speech.prev_vowel = rob->speech.vowel;
            rob->speech.prev_volume = rob->speech.volume;
            rob->speech.vowel = rob->speech.frames[rob->speech.index].vowel;
            rob->speech.blend = 0.0f;
            for (i = rob->speech.index; i < rob->speech.frame_count - 1; i++) {
                if (rob->speech.vowel != rob->speech.frames[i].vowel) {
                    break;
                }
            }
            n = i - rob->speech.index;
            rob->speech.length = n < 2 ? 2 : n > 8 ? 8 : n;
        }
        rob->speech.blend = ((f32)rob->speech.length - (f32)rob->speech.count) / (f32)rob->speech.length;
        if (rob->speech.blend < 0.0f) {
            rob->speech.blend = 0.0f;
        }
        rob->speech.volume = vol / lbl_1_data_26DD8;
        if (rob->speech.volume < 0.0f) {
            rob->speech.volume = 0.0f;
        }
        if (rob->speech.blend > 0.0f) {
            id = game_b_strtable_find(&rob->slots[ROB_LIP].skeleton->motions->names, lbl_1_data_26DC0[rob->speech.prev_vowel]);
            if (id == -1) {
                id = 0;
            }
            rate = 100.0f * rob->speech.prev_volume;
            blendIn.end = 0xFFFF;
            blendIn.restart = rate;
            blendIn.start = rate;
            fn_1_4270C(rob->slots[ROB_LIP].skeleton, &blendIn, rob->slots[ROB_LIP].motion = id);
            fn_1_42E74(rob->slots[ROB_LIP].skeleton);
        }
        id = game_b_strtable_find(&rob->slots[ROB_LIP].skeleton->motions->names, lbl_1_data_26DC0[rob->speech.vowel]);
        if (id == -1) {
            id = 0;
        }
        rate = 100.0f * rob->speech.volume;
        current.end = 0xFFFF;
        current.restart = rate;
        current.start = rate;
        if (rob->speech.blend <= 0.0f) {
            fn_1_4270C(rob->slots[ROB_LIP].skeleton, &current, rob->slots[ROB_LIP].motion = id);
        } else {
            fn_1_42AD0(rob->slots[ROB_LIP].skeleton, &current, rob->slots[ROB_LIP].motion = id, 100, 84);
        }
        if (rob->slots[ROB_FACE].skeleton != NULL && rob->slots[ROB_FACE].motions != NULL) {
            rate = 100.0f * rob->speech.volume;
            sub.end = 0xFFFF;
            sub.restart = rate;
            sub.start = rate;
            fn_1_4270C(rob->slots[ROB_FACE].skeleton, &sub, rob->slots[ROB_FACE].motion);
        }
    }
}
/* fzgx:end fn_1_97288 */

/* fzgx:begin fn_1_977BC */
RobFlame lbl_1_data_27CF0[8] = {
    {{-0.019215f, 0.004005f, 0.0265f}, "FIRE1"},
    {{-0.019215f, 0.004005f, -0.0265f}, "FIRE1"},
    {{-0.019215f, -0.016995f, 0.0265f}, "FIRE2"},
    {{-0.019215f, -0.016995f, -0.0265f}, "FIRE2"},
    {{0.009785f, 0.033005f, 0.013f}, "FIRE2"},
    {{0.009785f, 0.033005f, -0.013f}, "FIRE2"},
    {{0.009785f, 0.046005f, 0.0165f}, "FIRE2"},
    {{0.009785f, 0.046005f, -0.0165f}, "FIRE2"},
};
static inline char *rob_name(RobSlot *slot) {
    return slot == 0 ? 0 : game_b_strtable_get(&slot->motions->names, slot->motion);
}

static inline void rob_transform(Rob *rob, SkeletonJoint *joint) {
    lbl_8006DCA4();
    lbl_8006E0B4(rob->pos.x, rob->pos.y + rob->height, rob->pos.z);
    mathutil_mtxA_rotate_z(rob->rot_z);
    mathutil_mtxA_rotate_y(rob->rot_y);
    mathutil_mtxA_rotate_x(rob->rot_x);
    lbl_8006E14C(rob->scale);
    lbl_8006DFC4(joint->mtx);
}

static inline void fn_1_977BC_loop4(AvModel *model) {
    AvTexture *material;
    f32 offset;
    u32 j;
    f32 matrix[3][4];
        offset = 0.5f * (rand15() / 32767.0f);
        material = (AvTexture *)(model + 1);
        for (j = 0; j < model->textureCount; material++, j++) {
            if (material->flags & 0x20000) {
                fn_1_56018(1);
                lbl_8006D784(matrix);
                matrix[1][3] = offset;
                matrix[0][0] = 1.0f;
                matrix[1][1] = 1.0f;
                matrix[2][2] = 1.0f;
                fn_1_560F0(0, matrix);
            }
        }
}

void fn_1_977BC(Rob *rob, Skeleton *skeleton) {
    f32 depth[8];
    u32 order[8];
    u32 i;
    u32 j;
    u32 draw_i;
    u32 index;
    AvModelArchive *model_set;
    SkeletonJoint *joint;
    f32 scale;
    RobFlame *parts;
    scale = 1.0f;
    joint = &skeleton->joints[2];
    model_set = rob->models[rob->lod];
    if (strcmp(rob_name(&rob->slots[ROB_BODY]), "WIN_3RD") == 0) {
        f32 t = rob->slots[ROB_BODY].skeleton->motion.frame;
        if (320.0f <= t && t <= 420.0f) return;
        if (315.0f <= t && t <= 320.0f) scale = (320.0f - t) / 5.0f;
        else if (420.0f <= t && t <= 435.0f) scale = (4.0f * (t - 420.0f)) / 15.0f;
        else if (435.0f <= t && t <= 450.0f) scale = 1.0f + (3.0f * (450.0f - t)) / 15.0f;
    } else if (strcmp(rob_name(&rob->slots[ROB_BODY]), "SEL_DEC") == 0) {
        f32 t = rob->slots[ROB_BODY].skeleton->motion.frame;
        if (80.0f <= t && t <= 175.0f) return;
        if (175.0f <= t && t <= 195.0f) scale = (4.0f * (t - 175.0f)) / 20.0f;
        else if (195.0f <= t && t <= 215.0f) scale = 1.0f + (3.0f * (215.0f - t)) / 20.0f;
    } else if (strcmp(rob_name(&rob->slots[ROB_BODY]), "WIN_1ST") == 0) {
        f32 t = rob->slots[ROB_BODY].skeleton->motion.frame;
        if (330.0f <= t && t <= 355.0f) return;
        if (355.0f <= t && t <= 375.0f) scale = (4.0f * (t - 355.0f)) / 20.0f;
        else if (375.0f <= t && t <= 390.0f) scale = 1.0f + (3.0f * (390.0f - t)) / 15.0f;
    } else if (strcmp(rob_name(&rob->slots[ROB_BODY]), "WIN_2ND") == 0) {
        f32 t = rob->slots[ROB_BODY].skeleton->motion.frame;
        if (395.0f <= t && t <= 482.0f) return;
        if (482.0f <= t && t <= 500.0f) scale = (4.0f * (t - 482.0f)) / 18.0f;
        else if (500.0f <= t && t <= 520.0f) scale = 1.0f + (3.0f * (520.0f - t)) / 20.0f;
    }
    parts = lbl_1_data_27CF0;
    for (i = 0; i < 8; i++) {
        order[i] = i;
        {
        Vec3 pos = { 0.0f, 0.0f, 0.0f };
        rob_transform(rob, joint);
        lbl_8006E0A4(&parts[i]);
        fn_80072558();
        lbl_8006E1B0(&pos, &pos);
        depth[i] = pos.z;
        }
    }
    for (i = 0; i < 8; i++) {
        for (j = i; j < 8; j++) {
            if (depth[j] > depth[i]) {
                f32 z = depth[i];
                u32 k = order[i];
                depth[i] = depth[j];
                order[i] = order[j];
                depth[j] = z;
                order[j] = k;
            }
        }
    }
    for (draw_i = 0; draw_i < 8; draw_i++) {
{
    AvModel *model;
        model = fn_80071268(model_set, lbl_1_data_27CF0[order[draw_i]].name);
        fn_1_977BC_loop4(model);
        rob_transform(rob, joint);
        {
            RobFlame *p = lbl_1_data_27CF0;
            lbl_8006E0A4(p + order[draw_i]);
        }
        lbl_8006D7B0();
        lbl_8006E15C(scale * (2.5f + (f32)(0.4f * (rand15() / 32767.0f))),
                    scale * (1.4f + (f32)(0.5f * (rand15() / 32767.0f))), 1.0f);
        fn_80072558();
        if (draw_i == 0) index = ord_tbl_get_entry_index(ord_tbl_get_entry_for_pos(&model->center));
        if (index + draw_i < 0x1000) fn_1_55924(model, index + draw_i);
}
    }
}
/* fzgx:end fn_1_977BC */

/* fzgx:begin fn_1_97F1C */
#if VERSION == VERSION_PAL
extern u32 OSGetEuRgb60Mode(void);
#endif
/* Formats the indexed message and stores its parsed value in the object. */

s16 fn_1_97F1C(Rob *rob, s16 index) {
    char buffer[0x80];

#if VERSION == VERSION_PAL
    /* PAL looks for a 50 Hz variant of the lip archive. */
    if (OSGetEuRgb60Mode()) {
        sprintf(buffer, "lip/%s.lip.arc", lbl_1_data_20D1C[index]);
    } else {
        sprintf(buffer, "lip/%s_p.lip.arc", lbl_1_data_20D1C[index]);
    }
#else
    sprintf(buffer, "lip/%s.lip.arc", lbl_1_data_20D1C[index]);
#endif
    rob->speech.archive = fn_1_12A32C(buffer);
    return rob->speech.archive;
}
/* fzgx:end fn_1_97F1C */

/* fzgx:begin fn_1_97F80 */
u8 fn_1_97F80(Rob *rob, const char *name) {
    RobLipFile *file = 0;
    char path[0x40];
    u32 length;

    if (name == 0 || strstr(name, lbl_1_data_26D50) == 0) {
        return 0;
    }

    sprintf(path, "%s.ltt", name);
    if (strcmp(path, "san_12.ltt") == 0 ||
        strcmp(path, "dai_9.ltt") == 0 ||
        strcmp(path, "gen_8.ltt") == 0 ||
        strcmp(path, "gen_9.ltt") == 0) {
        return 1;
    }

    fn_1_12A2D0(rob->speech.archive);
    fn_1_12A2B8(1);
    fn_1_12AB38("lip/");
    if (fn_1_12A8A4(path, &file) == 0) {
        return 0;
    }

    fn_1_12AB38("..");
    fn_1_12A2B8(0);
    length = strlen(name);
    rob->speech.active = 1;
    rob->speech.start = 1;
    rob->speech.file = file;
    rob->speech.frame_count = file->count;
    rob->speech.frames = file->frames;
    rob->speech.name = fn_1_4630(__OSCurrHeap,
                            (length + 0x20) & ~0x1f,
                            "rob.c", VERSION_SELECT(0xfa9, 0xfb0, 0xfa9));
    strcpy(rob->speech.name, name);
    return 1;
}
/* fzgx:end fn_1_97F80 */

/* fzgx:begin fn_1_98104 */
s16 fn_1_98104(Rob *rob) {
    RobSpeech *speech = &rob->speech;
    s32 archive;

    if (speech == 0) {
        return 0;
    }

    archive = speech->archive;
    if (speech->name != 0) {
        fn_1_46B4(__OSCurrHeap, speech->name, "rob.c", VERSION_SELECT(0xfc0, 0xfc7, 0xfc0));
        speech->name = 0;
    }

    fn_80008BEC(speech, 0, sizeof(RobSpeech));
    speech->archive = archive;
    return 1;
}
/* fzgx:end fn_1_98104 */

/* fzgx:begin fn_1_9818C */
s32 fn_1_9818C(u32 arg0) {
    s16 id = arg0;

    if (id != -1) {
        fn_1_12A734(id);
        return 1;
    }
    return 0;
}
/* fzgx:end fn_1_9818C */
