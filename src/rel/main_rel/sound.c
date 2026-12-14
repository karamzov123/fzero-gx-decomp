#include "types.h"
#include "ppc_intrinsics.h"
#include "dolphin/types.h"
#include "msl/math.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/sound.h"
#include "dolphin/hw_regs.h"
#include "dolphin/os/OSTime.h"
#include "dolphin/dvd.h"
#include "rel/main_rel/ptclput.h"
#include "sofdec/sj.h"
#include "dolphin/os/OSFastCast.h"
#include "game/vec3.h"
#include "mathutil_vec_distance_sq.h"
#include "rel/main_rel/car_test.h"
#include "version.h"
#include "rel/main_rel/data/lbl_1_data_32FD0.h"

/* Sound channel passed to the channel calls: GFZP01 uses channel 1 where the other releases use 2 or 3. */
#if VERSION == VERSION_PAL
#define SOUND_CH(usa) 1
#else
#define SOUND_CH(usa) (usa)
#endif

/* Player slots the reset code walks (lbl_1_bss_6F248 and the channel setup): GFZP01 has two, the other releases four. */
#if VERSION == VERSION_PAL
#define SOUND_SLOTS 2
#else
#define SOUND_SLOTS 4
#endif

/* Source line passed to the allocator and its error reports: the Japanese release differs. */
#if VERSION == VERSION_JPN
#define SOUND_LINE(usa, jpn, pal) (jpn)
#elif VERSION == VERSION_PAL
#define SOUND_LINE(usa, jpn, pal) (pal)
#else
#define SOUND_LINE(usa, jpn, pal) (usa)
#endif






typedef struct SoundPair {
    s8 a;
    s8 b;
} SoundPair;

typedef struct SoundEntry {
    u32 unk_0;
    u8 pad_4[0x2C];
    u32 unk_30;
    u32 unk_34;
} SoundEntry;

typedef struct AdxSjdHandle AdxSjdHandle;

typedef struct ADXStream ADXStream;

typedef struct AXRNAHandle AXRNAHandle;

typedef struct ADX_AMP ADX_AMP;

typedef struct LSCObject LSCObject;

typedef struct ADXTHandle {
    s8 used;
    s8 status;
    s8 stream_type;
    s8 maximum_channels;
    AdxSjdHandle *decoder;
    ADXStream *stream;
    AXRNAHandle *rna;
    SJ *stream_sj;
    SJ *input_sj;
    SJ *output_sj[2];
    u8 *input_buffer;
    s32 input_buffer_size;
    s32 input_extra_size;
    u8 *output_buffer;
    s32 output_buffer_size;
    s32 output_buffer_distance;
    s32 server_frequency;
    s16 stream_buffer_sectors;
    s16 minimum_buffer_sectors;
    s16 output_volume;
    s16 output_pan[2];
    s16 field_46;
    s32 maximum_decode_samples;
    s32 loop_count;
    s32 link_data_length;
    s32 field_54;
    s32 field_58;
    s32 field_5C;
    s16 error_code;
    u8 reserved_62[2];
    s32 field_64;
    s16 field_68;
    s16 field_6A;
    s8 stream_loop_enabled;
    s8 auto_receiver;
    u8 reserved_6E[2];
    s8 suppress_playback;
    s8 decoder_ready;
    s8 paused;
    u8 reserved_73;
    ADX_AMP *amplifier;
    SJ *amplifier_input[2];
    SJ *amplifier_output[2];
    s32 time_offset;
    s32 eos_sector;
    s32 loop_sample_count;
    LSCObject *linked_stream_controller;
    s8 link_enabled;
    u8 reserved_99[3];
    u32 playback_time;
    s32 playback_start_vsync;
    s32 linked_decoded_samples;
    s8 pending_stream_start;
    u8 reserved_A9[3];
    u8 *work_end;
    const char *pending_filename;
    void *pending_directory;
    s32 pending_file_offset;
    s32 pending_file_sectors;
} ADXTHandle;

typedef struct {
    u8 unk_0[0x3A0];
    void *unk_3A0;
} SoundObject;

typedef struct {
    u8 unk_0;
    u8 unk_1;
} CounterEntry;

struct fn_1_A0D7C_lbl_801A6410 { u32 unk_0; };

typedef struct Sig_DVDOpen_DVDFileInfo Sig_DVDOpen_DVDFileInfo;

typedef void (*Sig_DVDOpen_DVDCallback)(s32 result, Sig_DVDOpen_DVDFileInfo *fileInfo);

struct Sig_DVDOpen_DVDFileInfo {
    DVDCommandBlock cb;
    u32 startAddr;
    u32 length;
    Sig_DVDOpen_DVDCallback callback;
};

typedef struct Sig_fn_800174D0_Fn800174D0Object {
    u8 pad30[0x30];
    u32 field30;
    u32 field34;
    void *field38;
} Sig_fn_800174D0_Fn800174D0Object;

typedef struct {
    u8 b0 : 4;
    u8 b4 : 1;
    u8 b5 : 3;
    u8 pad[5];
} BssA88;

typedef struct {
    u8 b0 : 4;
    u8 b4 : 1;
    u8 b5 : 3;
} BssCC0;

typedef struct SoundCar {
    u8 pad_0[0x4B0];
    s16 unk_4B0;
} SoundCar;

typedef struct {
    f32 x, y, z;
} SndVec;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Fn183D28Vec3;

typedef struct {
    u8 flags;
    u8 id;
    u8 pad2[0xE];
    f32 pitch;
} SndSlot;

typedef struct {
    u8 pad_0[0x3ba];
    s16 state;
    u8 pad_3BC[0x84];
} CarTestCar;

typedef struct {
    u8 pad_0[0x14c];
    Fn183D28Vec3 pos;
    u8 pad_158[0x200 - 0x158];
    f32 unk_200;
} Fn183D28Body;

typedef struct {
    u8 pad_0[0x8];
    Fn183D28Vec3 dir;
    f32 radius;
} Fn183D28Target;

typedef struct {
    s16 limit;
    s16 pad_2;
    Fn183D28Target **target;
    u8 pad_8[4];
} Fn183D28Entry;

typedef struct {
    u8 pad_0[0x8];
    Fn183D28Target **target;
} Fn183D28Slot;

typedef struct {
    u8 pad_0[0x344];
    Fn183D28Slot *slots[1];
} Fn183D28Alt;

typedef struct {
    u8 pad_0[0x320];
    s16 index;
    u8 pad_322[0xa];
    Fn183D28Body *body;
    Fn183D28Entry entries[6];
    u8 pad_378[0x18];
    u32 flags;
    u8 pad_394[0xc];
    Fn183D28Alt *alt;
} Fn183D28Car;
extern void *lbl_801A6410;
extern u32 OSGetSoundMode(void);
extern u32 fn_1_44A4(void);
extern u32 ARAlloc(u32 value);
extern u32 AXInit(void);
extern void MIXInit(void);
extern u32 ADXT_Create(u32, u32, u32);
extern u32 ADXM_SetupThrd(u32);
extern void ADXGC_SetupDvdFs(u32 *p);
extern s32 fn_80068BFC();
extern s32 fn_1_45D0();
extern void AIInit(u8 *stack);
extern void fn_1_4438(void);
extern u32 fn_1_9FE74(void *arg);
extern void fn_1_9FEE8(void *arg);
extern void fn_1_9FF50(void);
extern void fn_1_9FF54(void);
extern void fn_1_9FF58(void);
extern void fn_1_A04AC(void);
extern void fn_1_A2E24(u32 arg0, u32 arg1, s32 arg2);
extern void fn_80008BEC(void *dest, int value, u32 size);
extern void fn_80020724(void);
extern void AXRegisterCallback(u32 arg0);
extern void AXInitProfile(u32 buffer, u32 count);
extern void AXFXSetHooks(u32 arg0, u32 arg1);
extern void AXARTInit(void);
extern void ADXT_Init(void);
extern void fn_8004B7D4();
extern void fn_8004BBA4();
extern void fn_80065890();
extern u32 fn_8006589C(u32);
extern u32 fn_800658A8(u32);
extern int OSSetCurrentHeap();
extern void fn_1_46B4(u32 arg0, u32 arg1, const char *arg2, int arg3);
extern void fn_80067974(void);
extern void AXARTServiceSounds(void);
extern void MIXUpdateSettings(void);
extern u32 ARInit(u32 *stack_index_addr, u32 num_entries);
extern void ARQInit(void);
extern void fn_1_A2DF4(s32, void *, s32);
extern void fn_1_A0680(void);
extern s32 fn_80067898(u32 value);
extern void fn_800674FC(u16 arg0, u32 arg1, s16 arg2);
extern s16 camera_get_mode(void);
extern s32 fn_80067344(u32 arg0, u32 arg1, u32 arg2, u32 arg3);
extern void fn_1_A5470(s32 value);
extern u32 fn_1_3F13C(void);
extern u32 fn_1_EB0B0(void);
extern s32 fn_1_F1B94(void);
extern s8 fn_1_86690(s8 index);
extern s32 ADXT_GetStat(ADXTHandle *arg0);
extern s32 ADXT_GetStatPause(ADXTHandle *object);
extern void ADXT_Pause(ADXTHandle *handle, s32 paused);
extern int fn_1_3FC38(void);
extern s32 fn_80063094(s32 arg0, s32 arg1, s32 arg2);
extern s32 fn_80065D70(u32 arg0);
extern void fn_1_A266C(void);
extern u32 fn_1_3F1AC(void);
extern void ADXM_ExecMain(void);
extern u32 AXGetProfile(void);
extern void fn_1_A04C4(void);
extern void fn_1_446C(void);
extern u32 fn_80067DE4(void);
#if VERSION == VERSION_PAL
extern void fn_800678E4(s32 *a, s32 *b);
extern void fn_800686C4(void *tbl, void *bin, u32 n);
extern void fn_80067EC0(u32 n);
extern s32 lbl_1_data_345E8[16];
extern s32 lbl_1_data_34628[16];
#endif
extern u32 ARFree(u32 *arg0);
extern void ADXT_SetOutVol(ADXTHandle *arg0, s32 arg1);
extern void ADXT_Stop(ADXTHandle *handle);
extern s32 fn_1_D357C(void);
extern void ADXT_Destroy(ADXTHandle *arg0);
extern void ADXT_Finish(void);
extern void ADXM_ShutdownThrd(void);
extern void AXARTQuit(void);
extern void MIXQuit(void);
extern void AXQuit(void);
extern void fn_1_A0D7C(void);
extern u32 lbl_1_bss_6F5C0;
extern u8 lbl_1_bss_6F5C4[44];
extern s32 fn_1_3F864();
extern void fn_1_A3A1C(void);
extern void fn_1_A31E4(void);
extern u32 fn_1_864E8(s32 arg0);
extern void fn_1_A54FC(void);
extern void fn_1_A5590(void);
extern void fn_1_A24CC(void);
extern void fn_1_A116C(void);
extern BOOL DVDOpen(const char *fileName, DVDFileInfo *fileInfo);
extern s32 DVDClose();
extern s32 fn_800658B4(s32 arg0, u32 arg1);
extern u32 fn_80006354(void *arg0, u32 arg1, u32 arg2, u32 arg3);
extern u32 fn_80066C14(void *, u32);
extern s32 fn_1_F2F34(void);
extern void ADXT_StartFname(void *, const char *);
extern SoundObject *fn_1_86854(s8 arg0);
extern s16 fn_1_3F0C8(void);
extern void fn_1_3EF14(void *arg1);
extern u8 lbl_1_bss_A88[24];
extern u8 lbl_1_bss_CC0[152];
extern u32 fn_1_3F854(void);
extern u32 fn_1_86514(int index);
extern f32 fn_1_8652C(void *);
extern void fn_1_14E9E4(int arg0, void *arg1);
extern void *fn_1_86254(s32 index);
extern void fn_1_A4DF4(void);
extern s32 fn_800672E4(u32 arg0, s32 arg1);
extern s32 ADXT_GetOutVol(ADXTHandle *arg0);
extern u32 fn_1_864FC(u32 index);
extern u32 lbl_801A66C8[];
extern void fn_1_862D4(void *, SndVec *);
extern u32 fn_1_5910(void);
extern void fn_1_681C(u32 index, u32 *output);
extern s32 fn_1_58C4(void);
extern u32 lbl_8006DCA4(void);
extern void lbl_8006E1B0(Fn183D28Vec3 *, Fn183D28Vec3 *);
extern void fn_8006EF10(void *arg0, s16 *arg1, s16 *arg2);
extern f32 lbl_8006D188(s32);
extern void fn_1_8658C(int index, Vec3 *out);
extern void fn_1_6898(u32 index, u32 *output);
extern s32 camera_get_state(void);
extern f32 lbl_8006D0B4(f32);
extern s32 fn_80006B70(const char *, void *);
extern void *fn_80006DE8(void *);
extern u32 fn_80006D1C(void *, u32, s32, u32);
extern void fn_80006CE4(void *);
extern long fn_80009CD4(void *ptr, u32 arg1, const char *file, int line);
extern void OSReport(const char *msg, ...);
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern void OSLink(void *, void *);
extern void OSLinkFixed(void *, void *);
extern s8 fn_1_84408(CarTestCar *);
extern void fn_1_8E084(CarTestCar *, u32 *, s32);
extern s8 fn_1_84124(Fn183D28Car *, s8, s8, u8 *);
extern void lbl_8006DFE8(Fn183D28Vec3 *);
extern s8 fn_1_84644(Fn183D28Body *);

typedef struct {
    u8 flags;
    u8 id;
    u8 unk_2;
    u8 vol;
    s8 unk_4;
    u8 pad_5[5];
    u8 unk_A;
    u8 pad_B[5];
    f32 pitch;
} SndRow;

typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 pad_2[0x2];
} Obj_1_bss_6F244;



#if VERSION == VERSION_PAL
/* GFZP01 only: link-play state and event names, the first objects of the TU's .data. */
#pragma explicit_zero_data on
__declspec(section ".data") const char *lbl_1_data_2D260[45] = {
    "NON",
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
__declspec(section ".data") const char *lbl_1_data_2D35C[8] = {
    "OVERTAKE",
    "JUMP",
    "ENEMYHIT",
    "WALLHIT",
    "SIDEBYSIDE",
    "START",
    "GOAL",
    "LAP",
};
#pragma explicit_zero_data reset
#endif
char lbl_1_data_2CD30[24] = "/snd/adx_bgm/adv_ac.adx";

#pragma explicit_zero_data on
__declspec(section ".data") const char *lbl_1_data_2D7B8[0x61] = {
    lbl_1_data_2CD30,
    "/snd/adx_bgm/adv_gc.adx",
    "/snd/adx_bgm/bblue.adx",
    "/snd/adx_bgm/cardcheck.adx",
    "/snd/adx_bgm/casino.adx",
    "/snd/adx_bgm/casino_b.adx",
    "/snd/adx_bgm/course_view.adx",
    "/snd/adx_bgm/course_view_ac.adx",
    "/snd/adx_bgm/customize.adx",
    "/snd/adx_bgm/elev.adx",
    "/snd/adx_bgm/elev_b.adx",
    "/snd/adx_bgm/fire.adx",
    "/snd/adx_bgm/fire_b.adx",
    "/snd/adx_bgm/forest.adx",
    "/snd/adx_bgm/forest_b.adx",
    "/snd/adx_bgm/garage.adx",
    "/snd/adx_bgm/goal.adx",
    "/snd/adx_bgm/hyosho_ac.adx",
    "/snd/adx_bgm/interview.adx",
    "/snd/adx_bgm/interview_out.adx",
    "/snd/adx_bgm/lightning.adx",
    "/snd/adx_bgm/lightning_b.adx",
    "/snd/adx_bgm/meteor.adx",
    "/snd/adx_bgm/meteor_b.adx",
    "/snd/adx_bgm/missionclear.adx",
    "/snd/adx_bgm/mutecity.adx",
    "/snd/adx_bgm/mutecity_b.adx",
    "/snd/adx_bgm/ocean.adx",
    "/snd/adx_bgm/ocean_b.adx",
    "/snd/adx_bgm/openflag.adx",
    "/snd/adx_bgm/over.adx",
    "/snd/adx_bgm/point.adx",
    "/snd/adx_bgm/profile.adx",
    "/snd/adx_bgm/ptown.adx",
    "/snd/adx_bgm/ptown_b.adx",
    "/snd/adx_bgm/rainbow.adx",
    "/snd/adx_bgm/rainbow_b.adx",
    "/snd/adx_bgm/redcanyon.adx",
    "/snd/adx_bgm/replay.adx",
    "/snd/adx_bgm/retire.adx",
    "/snd/adx_bgm/roll.adx",
    "/snd/adx_bgm/sand.adx",
    "/snd/adx_bgm/sand_b.adx",
    "/snd/adx_bgm/secret_bb.adx",
    "/snd/adx_bgm/secret_mc.adx",
    "/snd/adx_bgm/selector.adx",
    "/snd/adx_bgm/selector_yobi.adx",
    "/snd/adx_bgm/story7.adx",
    "/snd/adx_bgm/story9.adx",
    "/snd/adx_bgm/storyend.adx",
    "/snd/adx_bgm/tower.adx",
    "/snd/adx_bgm/tower_b.adx",
    "/snd/adx_bgm/tutorial.adx",
    "/snd/adx_bgm/winingrun.adx",
    "/snd/adx_bgm/yobi1.adx",
    "/snd/adx_bgm/yobi2.adx",
    "/snd/char_bgm/antonio_t.adx",
    "/snd/char_bgm/arbingordon_t.adx",
    "/snd/char_bgm/arrowm_t.adx",
    "/snd/char_bgm/arrows_t.adx",
    "/snd/char_bgm/baba_t.adx",
    "/snd/char_bgm/beastman_t.adx",
    "/snd/char_bgm/billy_t.adx",
    "/snd/char_bgm/biorex_t.adx",
    "/snd/char_bgm/blackshadow_t.adx",
    "/snd/char_bgm/bloodfalcon_t.adx",
    "/snd/char_bgm/captainfalcon_t.adx",
    "/snd/char_bgm/clash_t.adx",
    "/snd/char_bgm/daigoroh_t.adx",
    "/snd/char_bgm/daisangen_t.adx",
    "/snd/char_bgm/deathbone_t.adx",
    "/snd/char_bgm/digiboy_t.adx",
    "/snd/char_bgm/don_t.adx",
    "/snd/char_bgm/draq_t.adx",
    "/snd/char_bgm/ead_t.adx",
    "/snd/char_bgm/gazelle_t.adx",
    "/snd/char_bgm/gommer_t.adx",
    "/snd/char_bgm/jacklevin_t.adx",
    "/snd/char_bgm/jamesmcloud_t.adx",
    "/snd/char_bgm/jodysummer_t.adx",
    "/snd/char_bgm/kate_t.adx",
    "/snd/char_bgm/leon_t.adx",
    "/snd/char_bgm/lily_t.adx",
    "/snd/char_bgm/michaelchain_t.adx",
    "/snd/char_bgm/octman_t.adx",
    "/snd/char_bgm/pico_t.adx",
    "/snd/char_bgm/pj_t.adx",
    "/snd/char_bgm/prisia_t.adx",
    "/snd/char_bgm/qqq_t.adx",
    "/snd/char_bgm/rogerbuster_t.adx",
    "/snd/char_bgm/samuraigoroh_t.adx",
    "/snd/char_bgm/sharock_t.adx",
    "/snd/char_bgm/silverneelsen_t.adx",
    "/snd/char_bgm/spade_t.adx",
    "/snd/char_bgm/stewart_t.adx",
    "/snd/char_bgm/tanaka_t.adx",
    "/snd/char_bgm/zoda_t.adx"
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") s16 lbl_1_data_2D93C[0x62] = {
    -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -75, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -40, -80, -80, -80, -80, -65, -65, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -84, -80, 0, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, 0
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") Data_lbl_1_data_32FD0 lbl_1_data_32FD0 = {
    (u8 *)"snd/ahx/arrow_1.ahx",
    (u8 *)"snd/ahx/arrow_10.ahx",
    (u8 *)"snd/ahx/arrow_11.ahx",
    (u8 *)"snd/ahx/arrow_12.ahx",
    (u8 *)"snd/ahx/arrow_13.ahx",
    (u8 *)"snd/ahx/arrow_14.ahx",
    (u8 *)"snd/ahx/arrow_15.ahx",
    (u8 *)"snd/ahx/arrow_16.ahx",
    (u8 *)"snd/ahx/arrow_2.ahx",
    (u8 *)"snd/ahx/arrow_3.ahx",
    (u8 *)"snd/ahx/arrow_4.ahx",
    (u8 *)"snd/ahx/arrow_5.ahx",
    (u8 *)"snd/ahx/arrow_6.ahx",
    (u8 *)"snd/ahx/arrow_7.ahx",
    (u8 *)"snd/ahx/arrow_8.ahx",
    (u8 *)"snd/ahx/arrow_9.ahx",
    (u8 *)"snd/ahx/baba_1.ahx",
    (u8 *)"snd/ahx/baba_10.ahx",
    (u8 *)"snd/ahx/baba_11.ahx",
    (u8 *)"snd/ahx/baba_12.ahx",
    (u8 *)"snd/ahx/baba_13.ahx",
    (u8 *)"snd/ahx/baba_14.ahx",
    (u8 *)"snd/ahx/baba_15.ahx",
    (u8 *)"snd/ahx/baba_16.ahx",
    (u8 *)"snd/ahx/baba_2.ahx",
    (u8 *)"snd/ahx/baba_3.ahx",
    (u8 *)"snd/ahx/baba_4.ahx",
    (u8 *)"snd/ahx/baba_5.ahx",
    (u8 *)"snd/ahx/baba_6.ahx",
    (u8 *)"snd/ahx/baba_7.ahx",
    (u8 *)"snd/ahx/baba_8.ahx",
    (u8 *)"snd/ahx/baba_9.ahx",
    (u8 *)"snd/ahx/beastman_1.ahx",
    (u8 *)"snd/ahx/beastman_10.ahx",
    (u8 *)"snd/ahx/beastman_11.ahx",
    (u8 *)"snd/ahx/beastman_12.ahx",
    (u8 *)"snd/ahx/beastman_13.ahx",
    (u8 *)"snd/ahx/beastman_14.ahx",
    (u8 *)"snd/ahx/beastman_15.ahx",
    (u8 *)"snd/ahx/beastman_16.ahx",
    (u8 *)"snd/ahx/beastman_2.ahx",
    (u8 *)"snd/ahx/beastman_3.ahx",
    (u8 *)"snd/ahx/beastman_4.ahx",
    (u8 *)"snd/ahx/beastman_5.ahx",
    (u8 *)"snd/ahx/beastman_6.ahx",
    (u8 *)"snd/ahx/beastman_7.ahx",
    (u8 *)"snd/ahx/beastman_8.ahx",
    (u8 *)"snd/ahx/beastman_9.ahx",
    (u8 *)"snd/ahx/billy_1.ahx",
    (u8 *)"snd/ahx/billy_10.ahx",
    (u8 *)"snd/ahx/billy_11.ahx",
    (u8 *)"snd/ahx/billy_12.ahx",
    (u8 *)"snd/ahx/billy_13.ahx",
    (u8 *)"snd/ahx/billy_14.ahx",
    (u8 *)"snd/ahx/billy_15.ahx",
    (u8 *)"snd/ahx/billy_16.ahx",
    (u8 *)"snd/ahx/billy_2.ahx",
    (u8 *)"snd/ahx/billy_3.ahx",
    (u8 *)"snd/ahx/billy_4.ahx",
    (u8 *)"snd/ahx/billy_5.ahx",
    (u8 *)"snd/ahx/billy_6.ahx",
    (u8 *)"snd/ahx/billy_7.ahx",
    (u8 *)"snd/ahx/billy_8.ahx",
    (u8 *)"snd/ahx/billy_9.ahx",
    (u8 *)"snd/ahx/blood_1.ahx",
    (u8 *)"snd/ahx/blood_10.ahx",
    (u8 *)"snd/ahx/blood_11.ahx",
    (u8 *)"snd/ahx/blood_12.ahx",
    (u8 *)"snd/ahx/blood_13.ahx",
    (u8 *)"snd/ahx/blood_14.ahx",
    (u8 *)"snd/ahx/blood_15.ahx",
    (u8 *)"snd/ahx/blood_16.ahx",
    (u8 *)"snd/ahx/blood_2.ahx",
    (u8 *)"snd/ahx/blood_3.ahx",
    (u8 *)"snd/ahx/blood_4.ahx",
    (u8 *)"snd/ahx/blood_5.ahx",
    (u8 *)"snd/ahx/blood_6.ahx",
    (u8 *)"snd/ahx/blood_7.ahx",
    (u8 *)"snd/ahx/blood_8.ahx",
    (u8 *)"snd/ahx/blood_9.ahx",
    (u8 *)"snd/ahx/boss_1.ahx",
    (u8 *)"snd/ahx/boss_10.ahx",
    (u8 *)"snd/ahx/boss_11.ahx",
    (u8 *)"snd/ahx/boss_12.ahx",
    (u8 *)"snd/ahx/boss_13.ahx",
    (u8 *)"snd/ahx/boss_14.ahx",
    (u8 *)"snd/ahx/boss_15.ahx",
    (u8 *)"snd/ahx/boss_16.ahx",
    (u8 *)"snd/ahx/boss_2.ahx",
    (u8 *)"snd/ahx/boss_3.ahx",
    (u8 *)"snd/ahx/boss_4.ahx",
    (u8 *)"snd/ahx/boss_5.ahx",
    (u8 *)"snd/ahx/boss_6.ahx",
    (u8 *)"snd/ahx/boss_7.ahx",
    (u8 *)"snd/ahx/boss_8.ahx",
    (u8 *)"snd/ahx/boss_9.ahx",
    (u8 *)"snd/ahx/clash_1.ahx",
    (u8 *)"snd/ahx/clash_10.ahx",
    (u8 *)"snd/ahx/clash_11.ahx",
    (u8 *)"snd/ahx/clash_12.ahx",
    (u8 *)"snd/ahx/clash_13.ahx",
    (u8 *)"snd/ahx/clash_14.ahx",
    (u8 *)"snd/ahx/clash_15.ahx",
    (u8 *)"snd/ahx/clash_16.ahx",
    (u8 *)"snd/ahx/clash_2.ahx",
    (u8 *)"snd/ahx/clash_3.ahx",
    (u8 *)"snd/ahx/clash_4.ahx",
    (u8 *)"snd/ahx/clash_5.ahx",
    (u8 *)"snd/ahx/clash_6.ahx",
    (u8 *)"snd/ahx/clash_7.ahx",
    (u8 *)"snd/ahx/clash_8.ahx",
    (u8 *)"snd/ahx/clash_9.ahx",
    (u8 *)"snd/ahx/daigoroh_1.ahx",
    (u8 *)"snd/ahx/daigoroh_10.ahx",
    (u8 *)"snd/ahx/daigoroh_11.ahx",
    (u8 *)"snd/ahx/daigoroh_12.ahx",
    (u8 *)"snd/ahx/daigoroh_13.ahx",
    (u8 *)"snd/ahx/daigoroh_14.ahx",
    (u8 *)"snd/ahx/daigoroh_15.ahx",
    (u8 *)"snd/ahx/daigoroh_16.ahx",
    (u8 *)"snd/ahx/daigoroh_2.ahx",
    (u8 *)"snd/ahx/daigoroh_3.ahx",
    (u8 *)"snd/ahx/daigoroh_4.ahx",
    (u8 *)"snd/ahx/daigoroh_5.ahx",
    (u8 *)"snd/ahx/daigoroh_6.ahx",
    (u8 *)"snd/ahx/daigoroh_7.ahx",
    (u8 *)"snd/ahx/daigoroh_8.ahx",
    (u8 *)"snd/ahx/daigoroh_9.ahx",
    (u8 *)"snd/ahx/daisangen_1.ahx",
    (u8 *)"snd/ahx/daisangen_10.ahx",
    (u8 *)"snd/ahx/daisangen_11.ahx",
    (u8 *)"snd/ahx/daisangen_12.ahx",
    (u8 *)"snd/ahx/daisangen_13.ahx",
    (u8 *)"snd/ahx/daisangen_14.ahx",
    (u8 *)"snd/ahx/daisangen_15.ahx",
    (u8 *)"snd/ahx/daisangen_16.ahx",
    (u8 *)"snd/ahx/daisangen_2.ahx",
    (u8 *)"snd/ahx/daisangen_3.ahx",
    (u8 *)"snd/ahx/daisangen_4.ahx",
    (u8 *)"snd/ahx/daisangen_5.ahx",
    (u8 *)"snd/ahx/daisangen_6.ahx",
    (u8 *)"snd/ahx/daisangen_7.ahx",
    (u8 *)"snd/ahx/daisangen_8.ahx",
    (u8 *)"snd/ahx/daisangen_9.ahx",
    (u8 *)"snd/ahx/digiboy_1.ahx",
    (u8 *)"snd/ahx/digiboy_10.ahx",
    (u8 *)"snd/ahx/digiboy_11.ahx",
    (u8 *)"snd/ahx/digiboy_12.ahx",
    (u8 *)"snd/ahx/digiboy_13.ahx",
    (u8 *)"snd/ahx/digiboy_14.ahx",
    (u8 *)"snd/ahx/digiboy_15.ahx",
    (u8 *)"snd/ahx/digiboy_16.ahx",
    (u8 *)"snd/ahx/digiboy_2.ahx",
    (u8 *)"snd/ahx/digiboy_3.ahx",
    (u8 *)"snd/ahx/digiboy_4.ahx",
    (u8 *)"snd/ahx/digiboy_5.ahx",
    (u8 *)"snd/ahx/digiboy_6.ahx",
    (u8 *)"snd/ahx/digiboy_7.ahx",
    (u8 *)"snd/ahx/digiboy_8.ahx",
    (u8 *)"snd/ahx/digiboy_9.ahx",
    (u8 *)"snd/ahx/don_1.ahx",
    (u8 *)"snd/ahx/don_10.ahx",
    (u8 *)"snd/ahx/don_11.ahx",
    (u8 *)"snd/ahx/don_12.ahx",
    (u8 *)"snd/ahx/don_13.ahx",
    (u8 *)"snd/ahx/don_14.ahx",
    (u8 *)"snd/ahx/don_15.ahx",
    (u8 *)"snd/ahx/don_16.ahx",
    (u8 *)"snd/ahx/don_2.ahx",
    (u8 *)"snd/ahx/don_3.ahx",
    (u8 *)"snd/ahx/don_4.ahx",
    (u8 *)"snd/ahx/don_5.ahx",
    (u8 *)"snd/ahx/don_6.ahx",
    (u8 *)"snd/ahx/don_7.ahx",
    (u8 *)"snd/ahx/don_8.ahx",
    (u8 *)"snd/ahx/don_9.ahx",
    (u8 *)"snd/ahx/draq_1.ahx",
    (u8 *)"snd/ahx/draq_10.ahx",
    (u8 *)"snd/ahx/draq_11.ahx",
    (u8 *)"snd/ahx/draq_12.ahx",
    (u8 *)"snd/ahx/draq_13.ahx",
    (u8 *)"snd/ahx/draq_14.ahx",
    (u8 *)"snd/ahx/draq_15.ahx",
    (u8 *)"snd/ahx/draq_16.ahx",
    (u8 *)"snd/ahx/draq_2.ahx",
    (u8 *)"snd/ahx/draq_3.ahx",
    (u8 *)"snd/ahx/draq_4.ahx",
    (u8 *)"snd/ahx/draq_5.ahx",
    (u8 *)"snd/ahx/draq_6.ahx",
    (u8 *)"snd/ahx/draq_7.ahx",
    (u8 *)"snd/ahx/draq_8.ahx",
    (u8 *)"snd/ahx/draq_9.ahx",
    (u8 *)"snd/ahx/ead_1.ahx",
    (u8 *)"snd/ahx/ead_10.ahx",
    (u8 *)"snd/ahx/ead_11.ahx",
    (u8 *)"snd/ahx/ead_12.ahx",
    (u8 *)"snd/ahx/ead_13.ahx",
    (u8 *)"snd/ahx/ead_14.ahx",
    (u8 *)"snd/ahx/ead_15.ahx",
    (u8 *)"snd/ahx/ead_16.ahx",
    (u8 *)"snd/ahx/ead_2.ahx",
    (u8 *)"snd/ahx/ead_3.ahx",
    (u8 *)"snd/ahx/ead_4.ahx",
    (u8 *)"snd/ahx/ead_5.ahx",
    (u8 *)"snd/ahx/ead_6.ahx",
    (u8 *)"snd/ahx/ead_7.ahx",
    (u8 *)"snd/ahx/ead_8.ahx",
    (u8 *)"snd/ahx/ead_9.ahx",
    (u8 *)"snd/ahx/falcon_1.ahx",
    (u8 *)"snd/ahx/falcon_10.ahx",
    (u8 *)"snd/ahx/falcon_11.ahx",
    (u8 *)"snd/ahx/falcon_12.ahx",
    (u8 *)"snd/ahx/falcon_13.ahx",
    (u8 *)"snd/ahx/falcon_14.ahx",
    (u8 *)"snd/ahx/falcon_15.ahx",
    (u8 *)"snd/ahx/falcon_16.ahx",
    (u8 *)"snd/ahx/falcon_2.ahx",
    (u8 *)"snd/ahx/falcon_3.ahx",
    (u8 *)"snd/ahx/falcon_4.ahx",
    (u8 *)"snd/ahx/falcon_5.ahx",
    (u8 *)"snd/ahx/falcon_6.ahx",
    (u8 *)"snd/ahx/falcon_7.ahx",
    (u8 *)"snd/ahx/falcon_8.ahx",
    (u8 *)"snd/ahx/falcon_9.ahx",
    (u8 *)"snd/ahx/gazelle_1.ahx",
    (u8 *)"snd/ahx/gazelle_10.ahx",
    (u8 *)"snd/ahx/gazelle_11.ahx",
    (u8 *)"snd/ahx/gazelle_12.ahx",
    (u8 *)"snd/ahx/gazelle_13.ahx",
    (u8 *)"snd/ahx/gazelle_14.ahx",
    (u8 *)"snd/ahx/gazelle_15.ahx",
    (u8 *)"snd/ahx/gazelle_16.ahx",
    (u8 *)"snd/ahx/gazelle_2.ahx",
    (u8 *)"snd/ahx/gazelle_3.ahx",
    (u8 *)"snd/ahx/gazelle_4.ahx",
    (u8 *)"snd/ahx/gazelle_5.ahx",
    (u8 *)"snd/ahx/gazelle_6.ahx",
    (u8 *)"snd/ahx/gazelle_7.ahx",
    (u8 *)"snd/ahx/gazelle_8.ahx",
    (u8 *)"snd/ahx/gazelle_9.ahx",
    (u8 *)"snd/ahx/gomar_shioh_1.ahx",
    (u8 *)"snd/ahx/gomar_shioh_10.ahx",
    (u8 *)"snd/ahx/gomar_shioh_11.ahx",
    (u8 *)"snd/ahx/gomar_shioh_12.ahx",
    (u8 *)"snd/ahx/gomar_shioh_13.ahx",
    (u8 *)"snd/ahx/gomar_shioh_14.ahx",
    (u8 *)"snd/ahx/gomar_shioh_15.ahx",
    (u8 *)"snd/ahx/gomar_shioh_16.ahx",
    (u8 *)"snd/ahx/gomar_shioh_2.ahx",
    (u8 *)"snd/ahx/gomar_shioh_3.ahx",
    (u8 *)"snd/ahx/gomar_shioh_4.ahx",
    (u8 *)"snd/ahx/gomar_shioh_5.ahx",
    (u8 *)"snd/ahx/gomar_shioh_6.ahx",
    (u8 *)"snd/ahx/gomar_shioh_7.ahx",
    (u8 *)"snd/ahx/gomar_shioh_8.ahx",
    (u8 *)"snd/ahx/gomar_shioh_9.ahx",
    (u8 *)"snd/ahx/gordon_1.ahx",
    (u8 *)"snd/ahx/gordon_10.ahx",
    (u8 *)"snd/ahx/gordon_11.ahx",
    (u8 *)"snd/ahx/gordon_12.ahx",
    (u8 *)"snd/ahx/gordon_13.ahx",
    (u8 *)"snd/ahx/gordon_14.ahx",
    (u8 *)"snd/ahx/gordon_15.ahx",
    (u8 *)"snd/ahx/gordon_16.ahx",
    (u8 *)"snd/ahx/gordon_2.ahx",
    (u8 *)"snd/ahx/gordon_3.ahx",
    (u8 *)"snd/ahx/gordon_4.ahx",
    (u8 *)"snd/ahx/gordon_5.ahx",
    (u8 *)"snd/ahx/gordon_6.ahx",
    (u8 *)"snd/ahx/gordon_7.ahx",
    (u8 *)"snd/ahx/gordon_8.ahx",
    (u8 *)"snd/ahx/gordon_9.ahx",
    (u8 *)"snd/ahx/goroh_1.ahx",
    (u8 *)"snd/ahx/goroh_10.ahx",
    (u8 *)"snd/ahx/goroh_11.ahx",
    (u8 *)"snd/ahx/goroh_12.ahx",
    (u8 *)"snd/ahx/goroh_13.ahx",
    (u8 *)"snd/ahx/goroh_14.ahx",
    (u8 *)"snd/ahx/goroh_15.ahx",
    (u8 *)"snd/ahx/goroh_16.ahx",
    (u8 *)"snd/ahx/goroh_2.ahx",
    (u8 *)"snd/ahx/goroh_3.ahx",
    (u8 *)"snd/ahx/goroh_4.ahx",
    (u8 *)"snd/ahx/goroh_5.ahx",
    (u8 *)"snd/ahx/goroh_6.ahx",
    (u8 *)"snd/ahx/goroh_7.ahx",
    (u8 *)"snd/ahx/goroh_8.ahx",
    (u8 *)"snd/ahx/goroh_9.ahx",
    (u8 *)"snd/ahx/guster_1.ahx",
    (u8 *)"snd/ahx/guster_10.ahx",
    (u8 *)"snd/ahx/guster_11.ahx",
    (u8 *)"snd/ahx/guster_12.ahx",
    (u8 *)"snd/ahx/guster_13.ahx",
    (u8 *)"snd/ahx/guster_14.ahx",
    (u8 *)"snd/ahx/guster_15.ahx",
    (u8 *)"snd/ahx/guster_16.ahx",
    (u8 *)"snd/ahx/guster_2.ahx",
    (u8 *)"snd/ahx/guster_3.ahx",
    (u8 *)"snd/ahx/guster_4.ahx",
    (u8 *)"snd/ahx/guster_5.ahx",
    (u8 *)"snd/ahx/guster_6.ahx",
    (u8 *)"snd/ahx/guster_7.ahx",
    (u8 *)"snd/ahx/guster_8.ahx",
    (u8 *)"snd/ahx/guster_9.ahx",
    (u8 *)"snd/ahx/int_02.ahx",
    (u8 *)"snd/ahx/int_03.ahx",
    (u8 *)"snd/ahx/int_04.ahx",
    (u8 *)"snd/ahx/int_04_fear.ahx",
    (u8 *)"snd/ahx/int_05_fear.ahx",
    (u8 *)"snd/ahx/int_14.ahx",
    (u8 *)"snd/ahx/int_15.ahx",
    (u8 *)"snd/ahx/int_16.ahx",
    (u8 *)"snd/ahx/int_18.ahx",
    (u8 *)"snd/ahx/int_20.ahx",
    (u8 *)"snd/ahx/int_21.ahx",
    (u8 *)"snd/ahx/int_23.ahx",
    (u8 *)"snd/ahx/int_24.ahx",
    (u8 *)"snd/ahx/int_27.ahx",
    (u8 *)"snd/ahx/int_28.ahx",
    (u8 *)"snd/ahx/int_31.ahx",
    (u8 *)"snd/ahx/int_32.ahx",
    (u8 *)"snd/ahx/int_33.ahx",
    (u8 *)"snd/ahx/int_34.ahx",
    (u8 *)"snd/ahx/int_35.ahx",
    (u8 *)"snd/ahx/int_36.ahx",
    (u8 *)"snd/ahx/int_37.ahx",
    (u8 *)"snd/ahx/int_50.ahx",
    (u8 *)"snd/ahx/int_51.ahx",
    (u8 *)"snd/ahx/int_52.ahx",
    (u8 *)"snd/ahx/int_arrow_11.ahx",
    (u8 *)"snd/ahx/int_arrow_12.ahx",
    (u8 *)"snd/ahx/int_arrow_13.ahx",
    (u8 *)"snd/ahx/int_arrow_14.ahx",
    (u8 *)"snd/ahx/int_arrow_15.ahx",
    (u8 *)"snd/ahx/int_arrow_16.ahx",
    (u8 *)"snd/ahx/int_baba_11.ahx",
    (u8 *)"snd/ahx/int_baba_12.ahx",
    (u8 *)"snd/ahx/int_baba_13.ahx",
    (u8 *)"snd/ahx/int_baba_14.ahx",
    (u8 *)"snd/ahx/int_baba_15.ahx",
    (u8 *)"snd/ahx/int_baba_16.ahx",
    (u8 *)"snd/ahx/int_beastman_11.ahx",
    (u8 *)"snd/ahx/int_beastman_12.ahx",
    (u8 *)"snd/ahx/int_beastman_13.ahx",
    (u8 *)"snd/ahx/int_beastman_14.ahx",
    (u8 *)"snd/ahx/int_beastman_15.ahx",
    (u8 *)"snd/ahx/int_beastman_16.ahx",
    (u8 *)"snd/ahx/int_billy_11.ahx",
    (u8 *)"snd/ahx/int_billy_12.ahx",
    (u8 *)"snd/ahx/int_billy_13.ahx",
    (u8 *)"snd/ahx/int_billy_14.ahx",
    (u8 *)"snd/ahx/int_billy_15.ahx",
    (u8 *)"snd/ahx/int_billy_16.ahx",
    (u8 *)"snd/ahx/int_blood_11.ahx",
    (u8 *)"snd/ahx/int_blood_12.ahx",
    (u8 *)"snd/ahx/int_blood_13.ahx",
    (u8 *)"snd/ahx/int_blood_14.ahx",
    (u8 *)"snd/ahx/int_blood_15.ahx",
    (u8 *)"snd/ahx/int_blood_16.ahx",
    (u8 *)"snd/ahx/int_boss_11.ahx",
    (u8 *)"snd/ahx/int_boss_12.ahx",
    (u8 *)"snd/ahx/int_boss_13.ahx",
    (u8 *)"snd/ahx/int_boss_14.ahx",
    (u8 *)"snd/ahx/int_boss_15.ahx",
    (u8 *)"snd/ahx/int_boss_16.ahx",
    (u8 *)"snd/ahx/int_clash_11.ahx",
    (u8 *)"snd/ahx/int_clash_12.ahx",
    (u8 *)"snd/ahx/int_clash_13.ahx",
    (u8 *)"snd/ahx/int_clash_14.ahx",
    (u8 *)"snd/ahx/int_clash_15.ahx",
    (u8 *)"snd/ahx/int_clash_16.ahx",
    (u8 *)"snd/ahx/int_com2_1.ahx",
    (u8 *)"snd/ahx/int_com2_10.ahx",
    (u8 *)"snd/ahx/int_com2_2.ahx",
    (u8 *)"snd/ahx/int_com2_3.ahx",
    (u8 *)"snd/ahx/int_com2_4.ahx",
    (u8 *)"snd/ahx/int_com2_5.ahx",
    (u8 *)"snd/ahx/int_com2_6.ahx",
    (u8 *)"snd/ahx/int_com2_7.ahx",
    (u8 *)"snd/ahx/int_com2_8.ahx",
    (u8 *)"snd/ahx/int_com2_9.ahx",
    (u8 *)"snd/ahx/int_com_1.ahx",
    (u8 *)"snd/ahx/int_com_10.ahx",
    (u8 *)"snd/ahx/int_com_2.ahx",
    (u8 *)"snd/ahx/int_com_3.ahx",
    (u8 *)"snd/ahx/int_com_4.ahx",
    (u8 *)"snd/ahx/int_com_5.ahx",
    (u8 *)"snd/ahx/int_com_6.ahx",
    (u8 *)"snd/ahx/int_com_7.ahx",
    (u8 *)"snd/ahx/int_com_8.ahx",
    (u8 *)"snd/ahx/int_com_9.ahx",
    (u8 *)"snd/ahx/int_dai_11.ahx",
    (u8 *)"snd/ahx/int_dai_12.ahx",
    (u8 *)"snd/ahx/int_dai_13.ahx",
    (u8 *)"snd/ahx/int_dai_14.ahx",
    (u8 *)"snd/ahx/int_dai_15.ahx",
    (u8 *)"snd/ahx/int_dai_16.ahx",
    (u8 *)"snd/ahx/int_daigoroh_11.ahx",
    (u8 *)"snd/ahx/int_daigoroh_12.ahx",
    (u8 *)"snd/ahx/int_daigoroh_13.ahx",
    (u8 *)"snd/ahx/int_daigoroh_14.ahx",
    (u8 *)"snd/ahx/int_daigoroh_15.ahx",
    (u8 *)"snd/ahx/int_daigoroh_16.ahx",
    (u8 *)"snd/ahx/int_digiboy_11.ahx",
    (u8 *)"snd/ahx/int_digiboy_12.ahx",
    (u8 *)"snd/ahx/int_digiboy_13.ahx",
    (u8 *)"snd/ahx/int_digiboy_14.ahx",
    (u8 *)"snd/ahx/int_digiboy_15.ahx",
    (u8 *)"snd/ahx/int_digiboy_16.ahx",
    (u8 *)"snd/ahx/int_don_11.ahx",
    (u8 *)"snd/ahx/int_don_12.ahx",
    (u8 *)"snd/ahx/int_don_13.ahx",
    (u8 *)"snd/ahx/int_don_14.ahx",
    (u8 *)"snd/ahx/int_don_15.ahx",
    (u8 *)"snd/ahx/int_don_16.ahx",
    (u8 *)"snd/ahx/int_draq_11.ahx",
    (u8 *)"snd/ahx/int_draq_12.ahx",
    (u8 *)"snd/ahx/int_draq_13.ahx",
    (u8 *)"snd/ahx/int_draq_14.ahx",
    (u8 *)"snd/ahx/int_draq_15.ahx",
    (u8 *)"snd/ahx/int_draq_16.ahx",
    (u8 *)"snd/ahx/int_ead_11.ahx",
    (u8 *)"snd/ahx/int_ead_12.ahx",
    (u8 *)"snd/ahx/int_ead_13.ahx",
    (u8 *)"snd/ahx/int_ead_14.ahx",
    (u8 *)"snd/ahx/int_ead_15.ahx",
    (u8 *)"snd/ahx/int_ead_16.ahx",
    (u8 *)"snd/ahx/int_falcon_11.ahx",
    (u8 *)"snd/ahx/int_falcon_12.ahx",
    (u8 *)"snd/ahx/int_falcon_13.ahx",
    (u8 *)"snd/ahx/int_falcon_14.ahx",
    (u8 *)"snd/ahx/int_falcon_15.ahx",
    (u8 *)"snd/ahx/int_falcon_16.ahx",
    (u8 *)"snd/ahx/int_gazelle_11.ahx",
    (u8 *)"snd/ahx/int_gazelle_12.ahx",
    (u8 *)"snd/ahx/int_gazelle_13.ahx",
    (u8 *)"snd/ahx/int_gazelle_14.ahx",
    (u8 *)"snd/ahx/int_gazelle_15.ahx",
    (u8 *)"snd/ahx/int_gazelle_16.ahx",
    (u8 *)"snd/ahx/int_gordon_11.ahx",
    (u8 *)"snd/ahx/int_gordon_12.ahx",
    (u8 *)"snd/ahx/int_gordon_13.ahx",
    (u8 *)"snd/ahx/int_gordon_14.ahx",
    (u8 *)"snd/ahx/int_gordon_15.ahx",
    (u8 *)"snd/ahx/int_gordon_16.ahx",
    (u8 *)"snd/ahx/int_goroh_11.ahx",
    (u8 *)"snd/ahx/int_goroh_12.ahx",
    (u8 *)"snd/ahx/int_goroh_13.ahx",
    (u8 *)"snd/ahx/int_goroh_14.ahx",
    (u8 *)"snd/ahx/int_goroh_15.ahx",
    (u8 *)"snd/ahx/int_goroh_16.ahx",
    (u8 *)"snd/ahx/int_guster_11.ahx",
    (u8 *)"snd/ahx/int_guster_12.ahx",
    (u8 *)"snd/ahx/int_guster_13.ahx",
    (u8 *)"snd/ahx/int_guster_14.ahx",
    (u8 *)"snd/ahx/int_guster_15.ahx",
    (u8 *)"snd/ahx/int_guster_16.ahx",
    (u8 *)"snd/ahx/int_jack_11.ahx",
    (u8 *)"snd/ahx/int_jack_12.ahx",
    (u8 *)"snd/ahx/int_jack_13.ahx",
    (u8 *)"snd/ahx/int_jack_14.ahx",
    (u8 *)"snd/ahx/int_jack_15.ahx",
    (u8 *)"snd/ahx/int_jack_16.ahx",
    (u8 *)"snd/ahx/int_james_11.ahx",
    (u8 *)"snd/ahx/int_james_12.ahx",
    (u8 *)"snd/ahx/int_james_13.ahx",
    (u8 *)"snd/ahx/int_james_14.ahx",
    (u8 *)"snd/ahx/int_james_15.ahx",
    (u8 *)"snd/ahx/int_james_16.ahx",
    (u8 *)"snd/ahx/int_jody_11.ahx",
    (u8 *)"snd/ahx/int_jody_12.ahx",
    (u8 *)"snd/ahx/int_jody_13.ahx",
    (u8 *)"snd/ahx/int_jody_14.ahx",
    (u8 *)"snd/ahx/int_jody_15.ahx",
    (u8 *)"snd/ahx/int_jody_16.ahx",
    (u8 *)"snd/ahx/int_kate_11.ahx",
    (u8 *)"snd/ahx/int_kate_12.ahx",
    (u8 *)"snd/ahx/int_kate_13.ahx",
    (u8 *)"snd/ahx/int_kate_14.ahx",
    (u8 *)"snd/ahx/int_kate_15.ahx",
    (u8 *)"snd/ahx/int_kate_16.ahx",
    (u8 *)"snd/ahx/int_leon_11.ahx",
    (u8 *)"snd/ahx/int_leon_12.ahx",
    (u8 *)"snd/ahx/int_leon_13.ahx",
    (u8 *)"snd/ahx/int_leon_14.ahx",
    (u8 *)"snd/ahx/int_leon_15.ahx",
    (u8 *)"snd/ahx/int_leon_16.ahx",
    (u8 *)"snd/ahx/int_lily_11.ahx",
    (u8 *)"snd/ahx/int_lily_12.ahx",
    (u8 *)"snd/ahx/int_lily_13.ahx",
    (u8 *)"snd/ahx/int_lily_14.ahx",
    (u8 *)"snd/ahx/int_lily_15.ahx",
    (u8 *)"snd/ahx/int_lily_16.ahx",
    (u8 *)"snd/ahx/int_michael_11.ahx",
    (u8 *)"snd/ahx/int_michael_12.ahx",
    (u8 *)"snd/ahx/int_michael_13.ahx",
    (u8 *)"snd/ahx/int_michael_14.ahx",
    (u8 *)"snd/ahx/int_michael_15.ahx",
    (u8 *)"snd/ahx/int_michael_16.ahx",
    (u8 *)"snd/ahx/int_mrs_11.ahx",
    (u8 *)"snd/ahx/int_mrs_12.ahx",
    (u8 *)"snd/ahx/int_mrs_13.ahx",
    (u8 *)"snd/ahx/int_mrs_14.ahx",
    (u8 *)"snd/ahx/int_mrs_15.ahx",
    (u8 *)"snd/ahx/int_mrs_16.ahx",
    (u8 *)"snd/ahx/int_neelsen_11.ahx",
    (u8 *)"snd/ahx/int_neelsen_12.ahx",
    (u8 *)"snd/ahx/int_neelsen_13.ahx",
    (u8 *)"snd/ahx/int_neelsen_14.ahx",
    (u8 *)"snd/ahx/int_neelsen_15.ahx",
    (u8 *)"snd/ahx/int_neelsen_16.ahx",
    (u8 *)"snd/ahx/int_octman_11.ahx",
    (u8 *)"snd/ahx/int_octman_12.ahx",
    (u8 *)"snd/ahx/int_octman_13.ahx",
    (u8 *)"snd/ahx/int_octman_14.ahx",
    (u8 *)"snd/ahx/int_octman_15.ahx",
    (u8 *)"snd/ahx/int_octman_16.ahx",
    (u8 *)"snd/ahx/int_pico_11.ahx",
    (u8 *)"snd/ahx/int_pico_12.ahx",
    (u8 *)"snd/ahx/int_pico_13.ahx",
    (u8 *)"snd/ahx/int_pico_14.ahx",
    (u8 *)"snd/ahx/int_pico_15.ahx",
    (u8 *)"snd/ahx/int_pico_16.ahx",
    (u8 *)"snd/ahx/int_pj_11.ahx",
    (u8 *)"snd/ahx/int_pj_12.ahx",
    (u8 *)"snd/ahx/int_pj_13.ahx",
    (u8 *)"snd/ahx/int_pj_14.ahx",
    (u8 *)"snd/ahx/int_pj_15.ahx",
    (u8 *)"snd/ahx/int_pj_16.ahx",
    (u8 *)"snd/ahx/int_prisia_11.ahx",
    (u8 *)"snd/ahx/int_prisia_12.ahx",
    (u8 *)"snd/ahx/int_prisia_13.ahx",
    (u8 *)"snd/ahx/int_prisia_14.ahx",
    (u8 *)"snd/ahx/int_prisia_15.ahx",
    (u8 *)"snd/ahx/int_prisia_16.ahx",
    (u8 *)"snd/ahx/int_qqq_11.ahx",
    (u8 *)"snd/ahx/int_qqq_12.ahx",
    (u8 *)"snd/ahx/int_qqq_13.ahx",
    (u8 *)"snd/ahx/int_qqq_14.ahx",
    (u8 *)"snd/ahx/int_qqq_15.ahx",
    (u8 *)"snd/ahx/int_qqq_16.ahx",
    (u8 *)"snd/ahx/int_rex_11.ahx",
    (u8 *)"snd/ahx/int_rex_12.ahx",
    (u8 *)"snd/ahx/int_rex_13.ahx",
    (u8 *)"snd/ahx/int_rex_14.ahx",
    (u8 *)"snd/ahx/int_rex_15.ahx",
    (u8 *)"snd/ahx/int_rex_16.ahx",
    (u8 *)"snd/ahx/int_roger_11.ahx",
    (u8 *)"snd/ahx/int_roger_12.ahx",
    (u8 *)"snd/ahx/int_roger_13.ahx",
    (u8 *)"snd/ahx/int_roger_14.ahx",
    (u8 *)"snd/ahx/int_roger_15.ahx",
    (u8 *)"snd/ahx/int_roger_16.ahx",
    (u8 *)"snd/ahx/int_shadow_11.ahx",
    (u8 *)"snd/ahx/int_shadow_12.ahx",
    (u8 *)"snd/ahx/int_shadow_13.ahx",
    (u8 *)"snd/ahx/int_shadow_14.ahx",
    (u8 *)"snd/ahx/int_shadow_15.ahx",
    (u8 *)"snd/ahx/int_shadow_16.ahx",
    (u8 *)"snd/ahx/int_sherlock_11.ahx",
    (u8 *)"snd/ahx/int_sherlock_12.ahx",
    (u8 *)"snd/ahx/int_sherlock_13.ahx",
    (u8 *)"snd/ahx/int_sherlock_14.ahx",
    (u8 *)"snd/ahx/int_sherlock_15.ahx",
    (u8 *)"snd/ahx/int_sherlock_16.ahx",
    (u8 *)"snd/ahx/int_shio_11.ahx",
    (u8 *)"snd/ahx/int_shio_12.ahx",
    (u8 *)"snd/ahx/int_shio_13.ahx",
    (u8 *)"snd/ahx/int_shio_14.ahx",
    (u8 *)"snd/ahx/int_shio_15.ahx",
    (u8 *)"snd/ahx/int_shio_16.ahx",
    (u8 *)"snd/ahx/int_spade_11.ahx",
    (u8 *)"snd/ahx/int_spade_12.ahx",
    (u8 *)"snd/ahx/int_spade_13.ahx",
    (u8 *)"snd/ahx/int_spade_14.ahx",
    (u8 *)"snd/ahx/int_spade_15.ahx",
    (u8 *)"snd/ahx/int_spade_16.ahx",
    (u8 *)"snd/ahx/int_stewart_11.ahx",
    (u8 *)"snd/ahx/int_stewart_12.ahx",
    (u8 *)"snd/ahx/int_stewart_13.ahx",
    (u8 *)"snd/ahx/int_stewart_14.ahx",
    (u8 *)"snd/ahx/int_stewart_15.ahx",
    (u8 *)"snd/ahx/int_stewart_16.ahx",
    (u8 *)"snd/ahx/int_tanaka_11.ahx",
    (u8 *)"snd/ahx/int_tanaka_12.ahx",
    (u8 *)"snd/ahx/int_tanaka_13.ahx",
    (u8 *)"snd/ahx/int_tanaka_14.ahx",
    (u8 *)"snd/ahx/int_tanaka_15.ahx",
    (u8 *)"snd/ahx/int_tanaka_16.ahx",
    (u8 *)"snd/ahx/int_zoda_11.ahx",
    (u8 *)"snd/ahx/int_zoda_12.ahx",
    (u8 *)"snd/ahx/int_zoda_13.ahx",
    (u8 *)"snd/ahx/int_zoda_14.ahx",
    (u8 *)"snd/ahx/int_zoda_15.ahx",
    (u8 *)"snd/ahx/int_zoda_16.ahx",
    (u8 *)"snd/ahx/jack_1.ahx",
    (u8 *)"snd/ahx/jack_10.ahx",
    (u8 *)"snd/ahx/jack_11.ahx",
    (u8 *)"snd/ahx/jack_12.ahx",
    (u8 *)"snd/ahx/jack_13.ahx",
    (u8 *)"snd/ahx/jack_14.ahx",
    (u8 *)"snd/ahx/jack_15.ahx",
    (u8 *)"snd/ahx/jack_16.ahx",
    (u8 *)"snd/ahx/jack_2.ahx",
    (u8 *)"snd/ahx/jack_3.ahx",
    (u8 *)"snd/ahx/jack_4.ahx",
    (u8 *)"snd/ahx/jack_5.ahx",
    (u8 *)"snd/ahx/jack_6.ahx",
    (u8 *)"snd/ahx/jack_7.ahx",
    (u8 *)"snd/ahx/jack_8.ahx",
    (u8 *)"snd/ahx/jack_9.ahx",
    (u8 *)"snd/ahx/james_1.ahx",
    (u8 *)"snd/ahx/james_10.ahx",
    (u8 *)"snd/ahx/james_11.ahx",
    (u8 *)"snd/ahx/james_12.ahx",
    (u8 *)"snd/ahx/james_13.ahx",
    (u8 *)"snd/ahx/james_14.ahx",
    (u8 *)"snd/ahx/james_15.ahx",
    (u8 *)"snd/ahx/james_16.ahx",
    (u8 *)"snd/ahx/james_2.ahx",
    (u8 *)"snd/ahx/james_3.ahx",
    (u8 *)"snd/ahx/james_4.ahx",
    (u8 *)"snd/ahx/james_5.ahx",
    (u8 *)"snd/ahx/james_6.ahx",
    (u8 *)"snd/ahx/james_7.ahx",
    (u8 *)"snd/ahx/james_8.ahx",
    (u8 *)"snd/ahx/james_9.ahx",
    (u8 *)"snd/ahx/jody_1.ahx",
    (u8 *)"snd/ahx/jody_10.ahx",
    (u8 *)"snd/ahx/jody_11.ahx",
    (u8 *)"snd/ahx/jody_12.ahx",
    (u8 *)"snd/ahx/jody_13.ahx",
    (u8 *)"snd/ahx/jody_14.ahx",
    (u8 *)"snd/ahx/jody_15.ahx",
    (u8 *)"snd/ahx/jody_16.ahx",
    (u8 *)"snd/ahx/jody_2.ahx",
    (u8 *)"snd/ahx/jody_3.ahx",
    (u8 *)"snd/ahx/jody_4.ahx",
    (u8 *)"snd/ahx/jody_5.ahx",
    (u8 *)"snd/ahx/jody_6.ahx",
    (u8 *)"snd/ahx/jody_7.ahx",
    (u8 *)"snd/ahx/jody_8.ahx",
    (u8 *)"snd/ahx/jody_9.ahx",
    (u8 *)"snd/ahx/kate_1.ahx",
    (u8 *)"snd/ahx/kate_10.ahx",
    (u8 *)"snd/ahx/kate_11.ahx",
    (u8 *)"snd/ahx/kate_12.ahx",
    (u8 *)"snd/ahx/kate_13.ahx",
    (u8 *)"snd/ahx/kate_14.ahx",
    (u8 *)"snd/ahx/kate_15.ahx",
    (u8 *)"snd/ahx/kate_16.ahx",
    (u8 *)"snd/ahx/kate_2.ahx",
    (u8 *)"snd/ahx/kate_3.ahx",
    (u8 *)"snd/ahx/kate_4.ahx",
    (u8 *)"snd/ahx/kate_5.ahx",
    (u8 *)"snd/ahx/kate_6.ahx",
    (u8 *)"snd/ahx/kate_7.ahx",
    (u8 *)"snd/ahx/kate_8.ahx",
    (u8 *)"snd/ahx/kate_9.ahx",
    (u8 *)"snd/ahx/leon_1.ahx",
    (u8 *)"snd/ahx/leon_10.ahx",
    (u8 *)"snd/ahx/leon_11.ahx",
    (u8 *)"snd/ahx/leon_12.ahx",
    (u8 *)"snd/ahx/leon_13.ahx",
    (u8 *)"snd/ahx/leon_14.ahx",
    (u8 *)"snd/ahx/leon_15.ahx",
    (u8 *)"snd/ahx/leon_16.ahx",
    (u8 *)"snd/ahx/leon_2.ahx",
    (u8 *)"snd/ahx/leon_3.ahx",
    (u8 *)"snd/ahx/leon_4.ahx",
    (u8 *)"snd/ahx/leon_5.ahx",
    (u8 *)"snd/ahx/leon_6.ahx",
    (u8 *)"snd/ahx/leon_7.ahx",
    (u8 *)"snd/ahx/leon_8.ahx",
    (u8 *)"snd/ahx/leon_9.ahx",
    (u8 *)"snd/ahx/lily_1.ahx",
    (u8 *)"snd/ahx/lily_10.ahx",
    (u8 *)"snd/ahx/lily_11.ahx",
    (u8 *)"snd/ahx/lily_12.ahx",
    (u8 *)"snd/ahx/lily_13.ahx",
    (u8 *)"snd/ahx/lily_14.ahx",
    (u8 *)"snd/ahx/lily_15.ahx",
    (u8 *)"snd/ahx/lily_16.ahx",
    (u8 *)"snd/ahx/lily_2.ahx",
    (u8 *)"snd/ahx/lily_3.ahx",
    (u8 *)"snd/ahx/lily_4.ahx",
    (u8 *)"snd/ahx/lily_5.ahx",
    (u8 *)"snd/ahx/lily_6.ahx",
    (u8 *)"snd/ahx/lily_7.ahx",
    (u8 *)"snd/ahx/lily_8.ahx",
    (u8 *)"snd/ahx/lily_9.ahx",
    (u8 *)"snd/ahx/michael_1.ahx",
    (u8 *)"snd/ahx/michael_10.ahx",
    (u8 *)"snd/ahx/michael_11.ahx",
    (u8 *)"snd/ahx/michael_12.ahx",
    (u8 *)"snd/ahx/michael_13.ahx",
    (u8 *)"snd/ahx/michael_14.ahx",
    (u8 *)"snd/ahx/michael_15.ahx",
    (u8 *)"snd/ahx/michael_16.ahx",
    (u8 *)"snd/ahx/michael_2.ahx",
    (u8 *)"snd/ahx/michael_3.ahx",
    (u8 *)"snd/ahx/michael_4.ahx",
    (u8 *)"snd/ahx/michael_5.ahx",
    (u8 *)"snd/ahx/michael_6.ahx",
    (u8 *)"snd/ahx/michael_7.ahx",
    (u8 *)"snd/ahx/michael_8.ahx",
    (u8 *)"snd/ahx/michael_9.ahx",
    (u8 *)"snd/ahx/mrs_1.ahx",
    (u8 *)"snd/ahx/mrs_10.ahx",
    (u8 *)"snd/ahx/mrs_11.ahx",
    (u8 *)"snd/ahx/mrs_12.ahx",
    (u8 *)"snd/ahx/mrs_13.ahx",
    (u8 *)"snd/ahx/mrs_14.ahx",
    (u8 *)"snd/ahx/mrs_15.ahx",
    (u8 *)"snd/ahx/mrs_16.ahx",
    (u8 *)"snd/ahx/mrs_2.ahx",
    (u8 *)"snd/ahx/mrs_3.ahx",
    (u8 *)"snd/ahx/mrs_4.ahx",
    (u8 *)"snd/ahx/mrs_5.ahx",
    (u8 *)"snd/ahx/mrs_6.ahx",
    (u8 *)"snd/ahx/mrs_7.ahx",
    (u8 *)"snd/ahx/mrs_8.ahx",
    (u8 *)"snd/ahx/mrs_9.ahx",
    (u8 *)"snd/ahx/neelsen_1.ahx",
    (u8 *)"snd/ahx/neelsen_10.ahx",
    (u8 *)"snd/ahx/neelsen_11.ahx",
    (u8 *)"snd/ahx/neelsen_12.ahx",
    (u8 *)"snd/ahx/neelsen_13.ahx",
    (u8 *)"snd/ahx/neelsen_14.ahx",
    (u8 *)"snd/ahx/neelsen_15.ahx",
    (u8 *)"snd/ahx/neelsen_16.ahx",
    (u8 *)"snd/ahx/neelsen_2.ahx",
    (u8 *)"snd/ahx/neelsen_3.ahx",
    (u8 *)"snd/ahx/neelsen_4.ahx",
    (u8 *)"snd/ahx/neelsen_5.ahx",
    (u8 *)"snd/ahx/neelsen_6.ahx",
    (u8 *)"snd/ahx/neelsen_7.ahx",
    (u8 *)"snd/ahx/neelsen_8.ahx",
    (u8 *)"snd/ahx/neelsen_9.ahx",
    (u8 *)"snd/ahx/octman_1.ahx",
    (u8 *)"snd/ahx/octman_10.ahx",
    (u8 *)"snd/ahx/octman_11.ahx",
    (u8 *)"snd/ahx/octman_12.ahx",
    (u8 *)"snd/ahx/octman_13.ahx",
    (u8 *)"snd/ahx/octman_14.ahx",
    (u8 *)"snd/ahx/octman_15.ahx",
    (u8 *)"snd/ahx/octman_16.ahx",
    (u8 *)"snd/ahx/octman_2.ahx",
    (u8 *)"snd/ahx/octman_3.ahx",
    (u8 *)"snd/ahx/octman_4.ahx",
    (u8 *)"snd/ahx/octman_5.ahx",
    (u8 *)"snd/ahx/octman_6.ahx",
    (u8 *)"snd/ahx/octman_7.ahx",
    (u8 *)"snd/ahx/octman_8.ahx",
    (u8 *)"snd/ahx/octman_9.ahx",
    (u8 *)"snd/ahx/pico_1.ahx",
    (u8 *)"snd/ahx/pico_10.ahx",
    (u8 *)"snd/ahx/pico_11.ahx",
    (u8 *)"snd/ahx/pico_12.ahx",
    (u8 *)"snd/ahx/pico_13.ahx",
    (u8 *)"snd/ahx/pico_14.ahx",
    (u8 *)"snd/ahx/pico_15.ahx",
    (u8 *)"snd/ahx/pico_16.ahx",
    (u8 *)"snd/ahx/pico_2.ahx",
    (u8 *)"snd/ahx/pico_3.ahx",
    (u8 *)"snd/ahx/pico_4.ahx",
    (u8 *)"snd/ahx/pico_5.ahx",
    (u8 *)"snd/ahx/pico_6.ahx",
    (u8 *)"snd/ahx/pico_7.ahx",
    (u8 *)"snd/ahx/pico_8.ahx",
    (u8 *)"snd/ahx/pico_9.ahx",
    (u8 *)"snd/ahx/pj_1.ahx",
    (u8 *)"snd/ahx/pj_10.ahx",
    (u8 *)"snd/ahx/pj_11.ahx",
    (u8 *)"snd/ahx/pj_12.ahx",
    (u8 *)"snd/ahx/pj_13.ahx",
    (u8 *)"snd/ahx/pj_14.ahx",
    (u8 *)"snd/ahx/pj_15.ahx",
    (u8 *)"snd/ahx/pj_16.ahx",
    (u8 *)"snd/ahx/pj_2.ahx",
    (u8 *)"snd/ahx/pj_3.ahx",
    (u8 *)"snd/ahx/pj_4.ahx",
    (u8 *)"snd/ahx/pj_5.ahx",
    (u8 *)"snd/ahx/pj_6.ahx",
    (u8 *)"snd/ahx/pj_7.ahx",
    (u8 *)"snd/ahx/pj_8.ahx",
    (u8 *)"snd/ahx/pj_9.ahx",
    (u8 *)"snd/ahx/prisia_1.ahx",
    (u8 *)"snd/ahx/prisia_10.ahx",
    (u8 *)"snd/ahx/prisia_11.ahx",
    (u8 *)"snd/ahx/prisia_12.ahx",
    (u8 *)"snd/ahx/prisia_13.ahx",
    (u8 *)"snd/ahx/prisia_14.ahx",
    (u8 *)"snd/ahx/prisia_15.ahx",
    (u8 *)"snd/ahx/prisia_16.ahx",
    (u8 *)"snd/ahx/prisia_2.ahx",
    (u8 *)"snd/ahx/prisia_3.ahx",
    (u8 *)"snd/ahx/prisia_4.ahx",
    (u8 *)"snd/ahx/prisia_5.ahx",
    (u8 *)"snd/ahx/prisia_6.ahx",
    (u8 *)"snd/ahx/prisia_7.ahx",
    (u8 *)"snd/ahx/prisia_8.ahx",
    (u8 *)"snd/ahx/prisia_9.ahx",
    (u8 *)"snd/ahx/qqq_1.ahx",
    (u8 *)"snd/ahx/qqq_10.ahx",
    (u8 *)"snd/ahx/qqq_11.ahx",
    (u8 *)"snd/ahx/qqq_12.ahx",
    (u8 *)"snd/ahx/qqq_13.ahx",
    (u8 *)"snd/ahx/qqq_14.ahx",
    (u8 *)"snd/ahx/qqq_15.ahx",
    (u8 *)"snd/ahx/qqq_16.ahx",
    (u8 *)"snd/ahx/qqq_2.ahx",
    (u8 *)"snd/ahx/qqq_3.ahx",
    (u8 *)"snd/ahx/qqq_4.ahx",
    (u8 *)"snd/ahx/qqq_5.ahx",
    (u8 *)"snd/ahx/qqq_6.ahx",
    (u8 *)"snd/ahx/qqq_7.ahx",
    (u8 *)"snd/ahx/qqq_8.ahx",
    (u8 *)"snd/ahx/qqq_9.ahx",
    (u8 *)"snd/ahx/rex_1.ahx",
    (u8 *)"snd/ahx/rex_10.ahx",
    (u8 *)"snd/ahx/rex_11.ahx",
    (u8 *)"snd/ahx/rex_12.ahx",
    (u8 *)"snd/ahx/rex_13.ahx",
    (u8 *)"snd/ahx/rex_14.ahx",
    (u8 *)"snd/ahx/rex_15.ahx",
    (u8 *)"snd/ahx/rex_16.ahx",
    (u8 *)"snd/ahx/rex_2.ahx",
    (u8 *)"snd/ahx/rex_3.ahx",
    (u8 *)"snd/ahx/rex_4.ahx",
    (u8 *)"snd/ahx/rex_5.ahx",
    (u8 *)"snd/ahx/rex_6.ahx",
    (u8 *)"snd/ahx/rex_7.ahx",
    (u8 *)"snd/ahx/rex_8.ahx",
    (u8 *)"snd/ahx/rex_9.ahx",
    (u8 *)"snd/ahx/roger_1.ahx",
    (u8 *)"snd/ahx/roger_10.ahx",
    (u8 *)"snd/ahx/roger_11.ahx",
    (u8 *)"snd/ahx/roger_12.ahx",
    (u8 *)"snd/ahx/roger_13.ahx",
    (u8 *)"snd/ahx/roger_14.ahx",
    (u8 *)"snd/ahx/roger_15.ahx",
    (u8 *)"snd/ahx/roger_16.ahx",
    (u8 *)"snd/ahx/roger_2.ahx",
    (u8 *)"snd/ahx/roger_3.ahx",
    (u8 *)"snd/ahx/roger_4.ahx",
    (u8 *)"snd/ahx/roger_5.ahx",
    (u8 *)"snd/ahx/roger_6.ahx",
    (u8 *)"snd/ahx/roger_7.ahx",
    (u8 *)"snd/ahx/roger_8.ahx",
    (u8 *)"snd/ahx/roger_9.ahx",
    (u8 *)"snd/ahx/shadow_1.ahx",
    (u8 *)"snd/ahx/shadow_10.ahx",
    (u8 *)"snd/ahx/shadow_11.ahx",
    (u8 *)"snd/ahx/shadow_12.ahx",
    (u8 *)"snd/ahx/shadow_13.ahx",
    (u8 *)"snd/ahx/shadow_14.ahx",
    (u8 *)"snd/ahx/shadow_15.ahx",
    (u8 *)"snd/ahx/shadow_16.ahx",
    (u8 *)"snd/ahx/shadow_2.ahx",
    (u8 *)"snd/ahx/shadow_3.ahx",
    (u8 *)"snd/ahx/shadow_4.ahx",
    (u8 *)"snd/ahx/shadow_5.ahx",
    (u8 *)"snd/ahx/shadow_6.ahx",
    (u8 *)"snd/ahx/shadow_7.ahx",
    (u8 *)"snd/ahx/shadow_8.ahx",
    (u8 *)"snd/ahx/shadow_9.ahx",
    (u8 *)"snd/ahx/sherlock_1.ahx",
    (u8 *)"snd/ahx/sherlock_10.ahx",
    (u8 *)"snd/ahx/sherlock_11.ahx",
    (u8 *)"snd/ahx/sherlock_12.ahx",
    (u8 *)"snd/ahx/sherlock_13.ahx",
    (u8 *)"snd/ahx/sherlock_14.ahx",
    (u8 *)"snd/ahx/sherlock_15.ahx",
    (u8 *)"snd/ahx/sherlock_16.ahx",
    (u8 *)"snd/ahx/sherlock_2.ahx",
    (u8 *)"snd/ahx/sherlock_3.ahx",
    (u8 *)"snd/ahx/sherlock_4.ahx",
    (u8 *)"snd/ahx/sherlock_5.ahx",
    (u8 *)"snd/ahx/sherlock_6.ahx",
    (u8 *)"snd/ahx/sherlock_7.ahx",
    (u8 *)"snd/ahx/sherlock_8.ahx",
    (u8 *)"snd/ahx/sherlock_9.ahx",
    (u8 *)"snd/ahx/spade_1.ahx",
    (u8 *)"snd/ahx/spade_10.ahx",
    (u8 *)"snd/ahx/spade_11.ahx",
    (u8 *)"snd/ahx/spade_12.ahx",
    (u8 *)"snd/ahx/spade_13.ahx",
    (u8 *)"snd/ahx/spade_14.ahx",
    (u8 *)"snd/ahx/spade_15.ahx",
    (u8 *)"snd/ahx/spade_16.ahx",
    (u8 *)"snd/ahx/spade_2.ahx",
    (u8 *)"snd/ahx/spade_3.ahx",
    (u8 *)"snd/ahx/spade_4.ahx",
    (u8 *)"snd/ahx/spade_5.ahx",
    (u8 *)"snd/ahx/spade_6.ahx",
    (u8 *)"snd/ahx/spade_7.ahx",
    (u8 *)"snd/ahx/spade_8.ahx",
    (u8 *)"snd/ahx/spade_9.ahx",
    (u8 *)"snd/ahx/stewart_1.ahx",
    (u8 *)"snd/ahx/stewart_10.ahx",
    (u8 *)"snd/ahx/stewart_11.ahx",
    (u8 *)"snd/ahx/stewart_12.ahx",
    (u8 *)"snd/ahx/stewart_13.ahx",
    (u8 *)"snd/ahx/stewart_14.ahx",
    (u8 *)"snd/ahx/stewart_15.ahx",
    (u8 *)"snd/ahx/stewart_16.ahx",
    (u8 *)"snd/ahx/stewart_2.ahx",
    (u8 *)"snd/ahx/stewart_3.ahx",
    (u8 *)"snd/ahx/stewart_4.ahx",
    (u8 *)"snd/ahx/stewart_5.ahx",
    (u8 *)"snd/ahx/stewart_6.ahx",
    (u8 *)"snd/ahx/stewart_7.ahx",
    (u8 *)"snd/ahx/stewart_8.ahx",
    (u8 *)"snd/ahx/stewart_9.ahx",
    (u8 *)"snd/ahx/tanaka_1.ahx",
    (u8 *)"snd/ahx/tanaka_10.ahx",
    (u8 *)"snd/ahx/tanaka_11.ahx",
    (u8 *)"snd/ahx/tanaka_12.ahx",
    (u8 *)"snd/ahx/tanaka_13.ahx",
    (u8 *)"snd/ahx/tanaka_14.ahx",
    (u8 *)"snd/ahx/tanaka_15.ahx",
    (u8 *)"snd/ahx/tanaka_16.ahx",
    (u8 *)"snd/ahx/tanaka_2.ahx",
    (u8 *)"snd/ahx/tanaka_3.ahx",
    (u8 *)"snd/ahx/tanaka_4.ahx",
    (u8 *)"snd/ahx/tanaka_5.ahx",
    (u8 *)"snd/ahx/tanaka_6.ahx",
    (u8 *)"snd/ahx/tanaka_7.ahx",
    (u8 *)"snd/ahx/tanaka_8.ahx",
    (u8 *)"snd/ahx/tanaka_9.ahx",
    (u8 *)"snd/ahx/zoda_1.ahx",
    (u8 *)"snd/ahx/zoda_10.ahx",
    (u8 *)"snd/ahx/zoda_11.ahx",
    (u8 *)"snd/ahx/zoda_12.ahx",
    (u8 *)"snd/ahx/zoda_13.ahx",
    (u8 *)"snd/ahx/zoda_14.ahx",
    (u8 *)"snd/ahx/zoda_15.ahx",
    (u8 *)"snd/ahx/zoda_16.ahx",
    (u8 *)"snd/ahx/zoda_2.ahx",
    (u8 *)"snd/ahx/zoda_3.ahx",
    (u8 *)"snd/ahx/zoda_4.ahx",
    (u8 *)"snd/ahx/zoda_5.ahx",
    (u8 *)"snd/ahx/zoda_6.ahx",
    (u8 *)"snd/ahx/zoda_7.ahx",
    (u8 *)"snd/ahx/zoda_8.ahx",
    (u8 *)"snd/ahx/zoda_9.ahx"
};
#pragma explicit_zero_data reset

char lbl_1_data_33E9C[25] = "/snd/normal_se/PACK0.bin";

char lbl_1_data_33EB8[25] = "/snd/normal_se/PACK1.bin";

char lbl_1_data_33ED4[25] = "/snd/normal_se/PACK2.bin";
char lbl_1_data_33EF0[25] = "/snd/normal_se/PACK3.bin";
Obj_1_data_33F0C lbl_1_data_33F0C = {
    (u32)lbl_1_data_33E9C,
    (u32)lbl_1_data_33EB8,
    (u32)lbl_1_data_33ED4,
    (u32)lbl_1_data_33EF0
};
#if VERSION == VERSION_PAL
/* GFZP01 only: one table-file path per language pack and two 0x40-byte settings blocks. */
char lbl_1_data_34568[25] = "/snd/normal_se/PACK0.tbl";
char lbl_1_data_34584[25] = "/snd/normal_se/PACK1.tbl";
char lbl_1_data_345A0[25] = "/snd/normal_se/PACK2.tbl";
char lbl_1_data_345BC[25] = "/snd/normal_se/PACK3.tbl";
Obj_1_data_33F0C lbl_1_data_345D8 = {
    (u32)lbl_1_data_34568,
    (u32)lbl_1_data_34584,
    (u32)lbl_1_data_345A0,
    (u32)lbl_1_data_345BC
};
s32 lbl_1_data_345E8[16] = {0x10000, 0x10000};
s32 lbl_1_data_34628[16] = {0x7A140, 0x635F00};
#endif
char lbl_1_data_33F1C[8] = "sound.c";
/* sound.c .bss 6EA98..6F520 in retail order */
u32 lbl_1_bss_6EA98 = 0;
u32 lbl_1_bss_6EA9C = 0;
/* volatile: the wait loop's start tick and flag; the flag is cleared by the fn_1_9FF58 callback (fn_1_A04C4 registers it) */
volatile OSTick lbl_1_bss_6EAA0 = 0;
volatile u8 lbl_1_bss_6EAA4 = 0; /* fzgx-allow: S2 cleared by the fn_1_9FF58 callback */
#if VERSION != VERSION_JPN
u8 lbl_1_bss_6EAA5 = 0; /* sound-disable flag; the Japanese release has none */
#endif
s8 lbl_1_bss_6EAA6 = 0;
u32 lbl_1_bss_6EAA8[2];
u8 lbl_1_bss_6EAB0;
u32 lbl_1_bss_6EAB4;
s16 lbl_1_bss_6EAB8;
f32 lbl_1_bss_6EABC;
f32 lbl_1_bss_6EAC0;
u8 lbl_1_bss_6EAC4;
u8 lbl_1_bss_6EAC5;
u8 lbl_1_bss_6EAC6;
u32 lbl_1_bss_6EAC8;
u32 lbl_1_bss_6EACC;
Obj_1_bss_6EAD0 lbl_1_bss_6EAD0;
SoundEntry lbl_1_bss_6EAD8[32];
u8 lbl_1_bss_6F1D8;
u32 lbl_1_bss_6F1DC;
u8 lbl_1_bss_6F1E0;
u8 lbl_1_bss_6F1E1;
SndRow lbl_1_bss_6F1E4[4];
u8 lbl_1_bss_6F234[4];
u8 lbl_1_bss_6F238;
u8 lbl_1_bss_6F239;
u32 lbl_1_bss_6F23C;
s8 lbl_1_bss_6F240;
s8 lbl_1_bss_6F241;
u8 lbl_1_bss_6F242;
u8 lbl_1_bss_6F243;
u8 lbl_1_bss_6F244;
u8 lbl_1_bss_6F245;
u8 lbl_1_bss_6F248[4];
SoundPair lbl_1_bss_6F24C[30];
SoundPair lbl_1_bss_6F288[30];
s8 lbl_1_bss_6F2C4;
u32 lbl_1_bss_6F2C8[4];
u8 lbl_1_bss_6F2D8[0x3C];
u8 lbl_1_bss_6F314;
u8 lbl_1_bss_6F315;
u8 lbl_1_bss_6F316;
u8 lbl_1_bss_6F317;
s16 lbl_1_bss_6F318;
u8 lbl_1_bss_6F31A;
s16 lbl_1_bss_6F31C[2];
f32 lbl_1_bss_6F320;
f32 lbl_1_bss_6F324;
u8 lbl_1_bss_6F328;
s16 lbl_1_bss_6F32C[30];
SoundPair lbl_1_bss_6F368[30];
f32 lbl_1_bss_6F3A4[30];
u8 lbl_1_bss_6F41C[0x104];
/* MWCC lays out unreferenced .bss objects in reverse definition order. */
u8 lbl_1_bss_6F59C[36];
f32 lbl_1_bss_6F524[30];
u8 lbl_1_bss_6F520[4];

// Initialize the sound resource and register it with the sound system.
u32 fn_1_9FE74(void *arg) {
    u32 result;

    fn_1_44A4();
    lbl_1_bss_6EA9C = (u32)OSSetCurrentHeap();
    result = ((u32)fn_1_45D0(lbl_801A6410, arg, lbl_1_data_33F1C, SOUND_LINE(0x94, 0x92, 185)));
    OSSetCurrentHeap(lbl_1_bss_6EA9C);
    return result;
}

// Initialize the sound resource and register it with the sound manager.
void fn_1_9FEE8(void *arg) {
    fn_1_44A4();
    lbl_1_bss_6EA9C = (u32)OSSetCurrentHeap();
    fn_1_46B4((u32)lbl_801A6410, (u32)(void *)(arg), (const char *)(void *)(lbl_1_data_33F1C), SOUND_LINE(0x9c, 0x9a, 193));
    OSSetCurrentHeap(lbl_1_bss_6EA9C);
}

// fn_1_9FF50: empty in retail (single blr).
void fn_1_9FF50(void) {
}

// fn_1_9FF54: empty in retail (single blr). GFZP01 has no such function.
#if VERSION != VERSION_PAL
void fn_1_9FF54(void) {
}
#endif

void fn_1_9FF58(void) {
    if (lbl_1_bss_6EAA6) {
        fn_80067974();
        AXARTServiceSounds();
        MIXUpdateSettings();
    }
    lbl_1_bss_6EAA4 = 0;
}

void fn_1_9FF9C(void) {
    ARInit( (u32 *)(u8 *)(lbl_1_bss_6EAA8), 2);
    ARQInit();
    lbl_1_bss_6EAB0 = 0;
}

struct fn_1_9FFD8_lbl_1_bss_6EA98 {
    u32 unk_0;
    u8 pad_4[0x9];
    u8 unk_D;
    u8 unk_E;
    u8 pad_F[0x9];
    u8 unk_18;
    u8 pad_19[0x3];
    u32 unk_1C;
    u16 unk_20;
    u8 pad_22[0x2];
    f32 unk_24;
    f32 unk_28;
    u8 unk_2C;
    u8 unk_2D;
    u8 unk_2E;
    u8 pad_2F[0x1];
    u32 unk_30;
    u32 unk_34;
    u32 unk_38;
};
struct fn_1_9FFD8_lbl_801A6410 {
    u32 unk_0;
};




void fn_1_9FFD8(void) {
    f32 f0;
    u32 v0;
    u32 v1;
    u32 t11;
    u32 t12;
    u32 t17;
    u32 t19;
    u32 t21;
    u32 t22;
    u32 t23;
    
    AIInit(0);
#if VERSION != VERSION_JPN
    lbl_1_bss_6EAA5 = 0;
#endif
    lbl_1_bss_6EAA6 = 0;
    AXFXSetHooks((u32)fn_1_9FE74, (u32)fn_1_9FEE8);
    AXInit();
    AXARTInit();
    MIXInit();
    AXRegisterCallback((u32)fn_1_9FF58);
    ADXGC_SetupDvdFs(0);
    ADXM_SetupThrd(0);
    ADXT_Init();
    fn_8004BBA4((u32)fn_1_9FF50, 0);
    lbl_1_bss_6EAB4 = 0;
    lbl_1_bss_6EAB8 = 0;
    lbl_1_bss_6EAB4 = 0;
    lbl_1_bss_6EAB8 = 0;
    f0 = 26.666666f;
    lbl_1_bss_6EABC = f0;
    lbl_1_bss_6EAC0 = f0;
    lbl_1_bss_6EAC4 = 0xff;
    lbl_1_bss_6EAC5 = 0;
    lbl_1_bss_6EAC6 = 0;
    fn_1_4438();
    t11 = fn_1_45D0(lbl_801A6410, 0x28000, lbl_1_data_33F1C, SOUND_LINE(0xf4, 0xf0, 281));
    lbl_1_bss_6EAC8 = t11;
    t12 = ARAlloc(0x6be000);
    lbl_1_bss_6EACC = t12;
    fn_80008BEC((void *)lbl_1_bss_6EAC8, 0, 0x28000);
    fn_80068BFC(1, 0x28000, 0x6be000, lbl_1_bss_6EAC8, lbl_1_bss_6EACC);
#if VERSION == VERSION_PAL
    fn_800678E4(lbl_1_data_345E8, lbl_1_data_34628);
    fn_80065890((u32)fn_1_A04AC);
#else
    fn_800658A8((u32)fn_1_A04AC);
    fn_8006589C((u32)fn_1_9FF54);
    t17 = fn_1_44A4();
    fn_80065890(t17);
#endif
    t19 = fn_1_45D0(lbl_801A6410, 0x974a0, lbl_1_data_33F1C, SOUND_LINE(0x10b, 0x107, 305));
    lbl_1_bss_6EAD0.unk_0 = (void *)t19;
    fn_80008BEC((void *)t19, 0, 0x974a0);
    t21 = ADXT_Create(2, ((u32)lbl_1_bss_6EAD0.unk_0 + 16), 0x4a248);
    v0 = (u32)lbl_1_bss_6EAD0.unk_0;
    *(u32 *)((u8 *)v0 + 0) = t21;
    t22 = ADXT_Create(2, (((u32)lbl_1_bss_6EAD0.unk_0 + 0x50000) - 0x5da8), 0x4a248);
    v1 = (u32)lbl_1_bss_6EAD0.unk_0;
    *(u32 *)((u8 *)v1 + 4) = t22;
    *(u32 *)((u8 *)lbl_1_bss_6EAD0.unk_0 + 8) = 0;
    *(u32 *)((u8 *)lbl_1_bss_6EAD0.unk_0 + 12) = 0;
    t23 = OSGetSoundMode();
    if (t23 == 0) {
        fn_1_A2E24(0, 0xa0000900, 0);
        fn_8004B7D4(1);
    } else {
        fn_1_A2E24(0, 0xa0000800, 0);
    }
    fn_80020724();
    AXInitProfile((u32)(&lbl_1_bss_6EAD8), 32);
    lbl_1_bss_6EA98 = 0;
    lbl_1_bss_6EAB0 = 1;
}

void fn_1_A0214(void) {
    u32 i;
    u32 count;

#if VERSION == VERSION_JPN
    AXRegisterCallback((u32)fn_1_9FF58);
#else
    if (lbl_1_bss_6EAA5 != 0) {
        return;
    }
#endif
    fn_1_A266C();
    lbl_1_bss_6F1D8 = fn_1_3F1AC() != 0;
    if (lbl_1_bss_6EAD0.unk_0 != NULL) {
        ADXM_ExecMain();
        count = AXGetProfile();
        for (i = 0; i < count; i++) {
            lbl_1_bss_6F1DC = lbl_1_bss_6EAD8[i].unk_30;
        }
    }
}

/* volatile: the wait loop's start tick and flag; the flag is cleared by the fn_1_9FF58 callback (fn_1_A04C4 registers it) */


/* Waits for the callback to clear the flag; after 100 ms, clears it, sets 0x6EAA5 and calls fn_1_A04C4. */
static inline void fn_1_A02F0_wait(void) {
    lbl_1_bss_6EAA0 = OSGetTick();
    lbl_1_bss_6EAA4 = 1;
    while (lbl_1_bss_6EAA4 != 0) {
        if (OSGetTick() - lbl_1_bss_6EAA0 >= OS_TIMER_CLOCK / 1000 * 100) {
            lbl_1_bss_6EAA4 = 0;
#if VERSION != VERSION_JPN
            lbl_1_bss_6EAA5 = 1;
#endif
            fn_1_A04C4();
        }
    }
}

void fn_1_A02F0(void) {
    if (lbl_1_bss_6EAB0 == 0) {
        return;
    }
    fn_1_A02F0_wait();
    fn_80065D70(0);
    fn_1_4438();
    fn_1_46B4((u32)lbl_801A6410, (u32)(void *)(lbl_1_bss_6EAC8), (const char *)(void *)(lbl_1_data_33F1C), SOUND_LINE(0x1BF, 0x1BD, 485));
    fn_1_446C();
    fn_80067DE4();
    ARFree(&lbl_1_bss_6EACC);
    if (lbl_1_bss_6EAD0.unk_0 == NULL) {
        return;
    }
    fn_1_4438();
#if VERSION == VERSION_PAL
    if (lbl_1_bss_6EAA5 == 0)
#endif
    {
        if (lbl_1_bss_6EAD0.unk_0->unk_0 != NULL) {
            ADXT_SetOutVol( (ADXTHandle *)(void *)(lbl_1_bss_6EAD0.unk_0->unk_0), -999);
            ADXT_Stop( (ADXTHandle *)(void *)(lbl_1_bss_6EAD0.unk_0->unk_0));
    #if VERSION == VERSION_JPN
            ADXT_Destroy( (ADXTHandle *)(void *)(lbl_1_bss_6EAD0.unk_0->unk_0));
    #else
            if (fn_1_D357C() == 0) {
                ADXT_Destroy( (ADXTHandle *)(void *)(lbl_1_bss_6EAD0.unk_0->unk_0));
            }
    #endif
        }
        if (lbl_1_bss_6EAD0.unk_0->unk_4 != NULL) {
            ADXT_SetOutVol( (ADXTHandle *)(void *)(lbl_1_bss_6EAD0.unk_0->unk_4), -999);
            ADXT_Stop( (ADXTHandle *)(void *)(lbl_1_bss_6EAD0.unk_0->unk_4));
    #if VERSION == VERSION_JPN
            ADXT_Destroy( (ADXTHandle *)(void *)(lbl_1_bss_6EAD0.unk_0->unk_4));
    #else
            if (fn_1_D357C() == 0) {
                ADXT_Destroy( (ADXTHandle *)(void *)(lbl_1_bss_6EAD0.unk_0->unk_4));
            }
    #endif
        }
    }
    lbl_1_bss_6EAD0.unk_0->unk_0 = NULL;
    lbl_1_bss_6EAD0.unk_0->unk_4 = NULL;
#if VERSION == VERSION_PAL
    if (lbl_1_bss_6EAA5 == 0) {
        ADXT_Finish();
    }
#else
    ADXT_Finish();
#endif
    ADXM_ShutdownThrd();
    fn_1_46B4((u32)lbl_801A6410, (u32)(void *)(lbl_1_bss_6EAD0.unk_0), (const char *)(void *)(lbl_1_data_33F1C), SOUND_LINE(0x1DA, 0x1D8, 516));
    lbl_1_bss_6EAD0.unk_0 = NULL;
    fn_1_446C();
    AXARTQuit();
    MIXQuit();
    AXQuit();
}

void fn_1_A04AC(void) {
    lbl_1_bss_6F1E0 = 1;
    lbl_1_bss_6F1E1 = 1;
}

void fn_1_A04C4(void) {
    u32 v1;
    u32 v2;
    u32 v3;
    u32 v4;
    u32 t1, t2, t15, t16, t17, t18, t19, t20;
    lbl_1_bss_6EAA6 = 0;
    AXFXSetHooks((u32)fn_1_9FE74, (u32)fn_1_9FEE8);
    AXRegisterCallback((u32)fn_1_9FF58);
    ADXGC_SetupDvdFs(0);
    ADXM_SetupThrd(0);
    fn_8004BBA4((u32)fn_1_9FF50, 0);
    lbl_1_bss_6EAB4 = 0;
    lbl_1_bss_6EAB8 = 0;
    lbl_1_bss_6EABC = 26.666666f;
    lbl_1_bss_6EAC0 = 26.666666f;
    lbl_1_bss_6EAC4 = 255;
    lbl_1_bss_6EAC5 = 0;
    fn_80008BEC((void *)lbl_1_bss_6EAC8, 0, (0x30000 + -32768));
#if VERSION == VERSION_PAL
    fn_80065890((u32)fn_1_A04AC);
#else
    fn_800658A8((u32)fn_1_A04AC);
    fn_8006589C((u32)fn_1_9FF54);
    fn_1_44A4();
    fn_80065890();
#endif
    ADXT_Stop(lbl_1_bss_6EAD0.unk_0->unk_0);
    ADXT_Destroy(lbl_1_bss_6EAD0.unk_0->unk_0);
    ADXT_Stop(lbl_1_bss_6EAD0.unk_0->unk_4);
    ADXT_Destroy(lbl_1_bss_6EAD0.unk_0->unk_4);
    fn_80008BEC((void *)lbl_1_bss_6EAD0.unk_0, 0, (0x90000 + 29856));
    t15 = ADXT_Create(2, ((u32)lbl_1_bss_6EAD0.unk_0 + 16), (0x50000 - 23992));
    v1 = (u32)lbl_1_bss_6EAD0.unk_0;
    *(u32 *)((u8 *)v1 + 0) = t15;
    t16 = ADXT_Create(2, (((u32)lbl_1_bss_6EAD0.unk_0 + 0x50000) - 23976), (0x50000 - 23992));
    v2 = (u32)lbl_1_bss_6EAD0.unk_0;
    *(u32 *)((u8 *)v2 + 4) = t16;
    *(u32 *)((u8 *)lbl_1_bss_6EAD0.unk_0 + 8) = 0;
    v3 = (u32)lbl_1_bss_6EAD0.unk_0;
    *(u32 *)((u8 *)v3 + 12) = 0;
    t17 = OSGetSoundMode();
    v4 = t17;
    if (t17 == 0) {
    v4 = 0;
    fn_1_A2E24(v4, (0xA0000000 + 2304), 0);
    v4 = t18;
    v4 = 1;
    fn_8004B7D4(v4);
    v4 = t19;
    } else {
    v4 = 0;
    fn_1_A2E24(v4, (0xA0000000 + 2048), 0);
    v4 = t20;
    }
    lbl_1_bss_6EAB0 = 1;
#if VERSION != VERSION_JPN
    lbl_1_bss_6EAA5 = 0;
#endif
}

typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 pad_3[0x11];
} fn_1_A0680_Voice;

typedef struct {
    u32 unk_0;
    u32 unk_4;
    u8 pad_8[0x8];
    u8 unk_10[0x4A248];
    u8 unk_4A258[0x4A248];
} fn_1_A0680_Players;


/* fn_1_A2DF4 passes its second argument, a sound command code, on as a pointer */
static inline void fn_1_A0680_send(s32 channel, u32 command, s32 value) {
    fn_1_A2DF4(channel, (void *)command, value);
}

/* volatile: the wait loop's start tick and flag; the flag is cleared by the fn_1_9FF58 callback (fn_1_A04C4 registers it) */


/* Waits for the callback to clear the flag; after 100 ms, clears it, sets 0x6EAA5 and calls fn_1_A04C4. */
static inline void fn_1_A0680_wait(void) {
    lbl_1_bss_6EAA0 = OSGetTick();
    lbl_1_bss_6EAA4 = 1;
    while (lbl_1_bss_6EAA4 != 0) {
        if (OSGetTick() - lbl_1_bss_6EAA0 >= OS_TIMER_CLOCK / 1000 * 100) {
            lbl_1_bss_6EAA4 = 0;
#if VERSION != VERSION_JPN
            lbl_1_bss_6EAA5 = 1;
#endif
            fn_1_A04C4();
        }
    }
}

/* Unless 0x6EAA5 is set: waits around fn_1_A0D7C, creates the two ADX players if missing, clears the voice
 * tables and sends the sound system its start-up commands. */
void fn_1_A0680(void) {
    s32 i;

#if VERSION != VERSION_JPN
    if (lbl_1_bss_6EAA5 != 0) {
        return;
    }
#endif
    fn_1_A0680_wait();
    fn_1_A0D7C();
    fn_1_A0680_wait();

    if (lbl_1_bss_6EAD0.unk_0 != NULL) {
        if (lbl_1_bss_6EAD0.unk_0->unk_0 == 0) {
            lbl_1_bss_6EAD0.unk_0->unk_0 =
                (struct ADXTHandle *)ADXT_Create(2, (u32)(void *)(lbl_1_bss_6EAD0.unk_0->unk_10), sizeof(lbl_1_bss_6EAD0.unk_0->unk_10));
        }
        if (lbl_1_bss_6EAD0.unk_0->unk_4 == 0) {
            lbl_1_bss_6EAD0.unk_0->unk_4 =
                (struct ADXTHandle *)ADXT_Create(2, (u32)(void *)(lbl_1_bss_6EAD0.unk_0->unk_4A258), sizeof(lbl_1_bss_6EAD0.unk_0->unk_4A258));
        }
    }

    lbl_1_bss_6EAC6 = 1;
    lbl_1_bss_6EAA6 = 1;
    fn_80008BEC(lbl_1_bss_6F1E4, 0, sizeof(lbl_1_bss_6F1E4));
    for (i = 0; i < 4; i++) {
        lbl_1_bss_6F1E4[i].id = 0xFF;
        lbl_1_bss_6F1E4[i].unk_2 = 0;
        lbl_1_bss_6F234[i] = 0;
    }
    fn_80008BEC(lbl_1_bss_6EAD8, 0, sizeof(lbl_1_bss_6EAD8));
    lbl_1_bss_6EAB4 = 0;
    lbl_1_bss_6F238 = 0;
    lbl_1_bss_6F239 = 0;
    lbl_1_bss_6F23C = 0;
    lbl_1_bss_6EAC4 = 0xFF;
    lbl_1_bss_6F240 = 0;
    lbl_1_bss_6F241 = 0;
    lbl_1_bss_6F242 = 0;
    lbl_1_bss_6F243 = 0;
    lbl_1_bss_6F244 = 1;
    if (lbl_1_bss_6F245 != 0) {
        fn_1_A2E24(0x10, 0xA0010000, 0);
    } else {
        fn_1_A2E24(0x10, 0xA0010000, 0x7F);
    }
    fn_1_A2E24(0x10, 0xA0100000, 0x7F);
    fn_1_A0680_send(0x10, 0xA5100000, 0);
    fn_1_A0680_send(0, 0xA6000000, 0);
    fn_1_A0680_send(1, 0xA6000000, 0);
    fn_1_A0680_send(2, 0xA6000000, 0);
    fn_1_A0680_send(3, 0xA6000000, 0);
    fn_1_A0680_send(6, 0xA6000000, 0);
    fn_1_A0680_send(7, 0xA6000000, 0);
    fn_1_A0680_send(5, 0xA6000000, 0);
    fn_1_A0680_send(4, 0xA6000000, 0);
    for (i = 0; i < SOUND_SLOTS; i++) {
        lbl_1_bss_6F248[i] = 9;
    }
}

void fn_1_A0978(void) {
    SndRow *slot;
    s32 i;
    s32 id;
    u32 flags;

    if (fn_1_3F864() == 0
#if VERSION != VERSION_JPN
        || lbl_1_bss_6EAA5 != 0
#endif
        ) {
        return;
    }
    fn_1_A3A1C();
    fn_1_A31E4();
    slot = lbl_1_bss_6F1E4;
    for (i = 0; i < lbl_1_bss_6F2C4; slot++, i++) {
        id = slot->id;
        flags = fn_1_864E8(id);
        if (!(flags & 0x800000)) {
            s8 *count;
            SoundPair *pair;
            pair = &lbl_1_bss_6F24C[id];
            count = &pair->b;
            (*count)++;
            if (*count > 10) {
                pair->a = 0;
                *count = 10;
            }
        }
        if (!(flags & 0x2000000)) {
            s8 *count;
            SoundPair *pair;
            pair = &lbl_1_bss_6F288[id];
            count = &pair->b;
            (*count)++;
            if (*count > 30) {
                pair->a = 0;
                *count = 30;
            }
        }
    }
    fn_1_A54FC();
    fn_1_A5590();
    fn_1_A24CC();
}

/* fn_1_A2DF4 passes its second argument, a sound command code, on as a pointer */
static inline void fn_1_A0AA4_send(s32 channel, u32 command, s32 value) {
    fn_1_A2DF4(channel, (void *)command, value);
}

/* volatile: the wait loop's start tick and flag; the flag is cleared by the fn_1_9FF58 callback (fn_1_A04C4 registers it) */


/* Waits for the callback to clear the flag; after 100 ms, clears it, sets 0x6EAA5 and calls fn_1_A04C4. */
static inline void fn_1_A0AA4_wait(void) {
    lbl_1_bss_6EAA0 = OSGetTick();
    lbl_1_bss_6EAA4 = 1;
    while (lbl_1_bss_6EAA4 != 0) {
        if (OSGetTick() - lbl_1_bss_6EAA0 >= OS_TIMER_CLOCK / 1000 * 100) {
            lbl_1_bss_6EAA4 = 0;
#if VERSION != VERSION_JPN
            lbl_1_bss_6EAA5 = 1;
#endif
            fn_1_A04C4();
        }
    }
}

void fn_1_A0AA4(void) {
#if VERSION != VERSION_JPN
    if (lbl_1_bss_6EAA5 != 0) {
        return;
    }
#endif
    if (lbl_1_bss_6EAC6 != 0) {
        fn_1_A0AA4_send(0x10, 0xA6000000, 0);
        fn_1_A0AA4_send(0x10, 0xA5100000, 0);
        fn_1_A2E24(0x10, 0xA0000300, 0);
        fn_1_A2E24(0x10, 0xA0000400, 0);
        fn_1_A2E24(0x10, 0xA0000100, 0);
        fn_1_A0AA4_wait();
        fn_1_A116C();
        lbl_1_bss_6EAC6 = 0;
    }
    if (lbl_1_bss_6EAD0.unk_0 == NULL) {
        return;
    }
#if VERSION != VERSION_JPN
    if (fn_1_D357C() != 0) {
        return;
    }
#endif
    if (lbl_1_bss_960 == 1 && lbl_1_bss_962 == 0x10) {
        return;
    }
#if VERSION == VERSION_PAL
    if (lbl_1_bss_6EAA5 == 0)
#endif
    {
        if (lbl_1_bss_6EAD0.unk_0->unk_0 != NULL) {
            ADXT_SetOutVol( (ADXTHandle *)(void *)(lbl_1_bss_6EAD0.unk_0->unk_0), -999);
            ADXT_Stop( (ADXTHandle *)(void *)(lbl_1_bss_6EAD0.unk_0->unk_0));
            ADXT_Destroy( (ADXTHandle *)(void *)(lbl_1_bss_6EAD0.unk_0->unk_0));
        }
        if (lbl_1_bss_6EAD0.unk_0->unk_4 != NULL) {
            ADXT_SetOutVol( (ADXTHandle *)(void *)(lbl_1_bss_6EAD0.unk_0->unk_4), -999);
            ADXT_Stop( (ADXTHandle *)(void *)(lbl_1_bss_6EAD0.unk_0->unk_4));
            ADXT_Destroy( (ADXTHandle *)(void *)(lbl_1_bss_6EAD0.unk_0->unk_4));
        }
    }
    lbl_1_bss_6EAD0.unk_0->unk_0 = NULL;
    lbl_1_bss_6EAD0.unk_0->unk_4 = NULL;
}

enum {
    ADDR_A6000000 = 0xA6000000,
    ADDR_A5100000 = 0xA5100000,
    ADDR_A0000300 = 0xA0000300,
    ADDR_A0000400 = 0xA0000400,
    ADDR_FFFFFFFF = 0xFFFFFFFF
};


// Initialize the sound resources once the sound system is enabled.
void fn_1_A0C68(void) {
    s32 i;

    if (lbl_1_bss_6EAC6 != 0) {
        fn_1_A2DF4(0x10, (void *)ADDR_A6000000, 0);
        fn_1_A2DF4(0x10, (void *)ADDR_A5100000, 0);

        for (i = 1; i < SOUND_SLOTS; i++) {
            fn_1_A2E24(i, ADDR_A0000300, 0);
        }

        fn_1_A2E24(0x10, ADDR_A0000400, 0);
        fn_80008BEC(lbl_1_bss_6F1E4, 0, 0x50);
        lbl_1_bss_6F244 = 0;
    }
}

void fn_1_A0D20(void) {
    s32 i;

    if (lbl_1_bss_6EAC6 == 0) {
        return;
    }
    lbl_1_bss_6F244 = 1;
    lbl_1_bss_6F240 = 0;
    for (i = 0; i < 4; i++) {
        lbl_1_bss_6F2C8[i] &= ~0x80;
    }
}

#if VERSION == VERSION_PAL
/* Loads one sound-effect pack (its .bin and .tbl files) for player slot `slot` and passes both buffers to fn_800686C4.
 * The rounded .bin length is spelled out at both uses: that common subexpression, not a declared local,
 * is what retail keeps in r27 (a CSE value is numbered below every inline local and coloured last). */
static inline void fn_1_A0D7C_load(const char *bin_path, const char *tbl_path, u32 slot) {
    DVDFileInfo info_bin;
    DVDFileInfo info_tbl;
    void *buf_bin;
    void *buf_tbl;
    u32 len_tbl;
    u32 len_bin;

    DVDOpen(bin_path, &info_bin);
    DVDOpen(tbl_path, &info_tbl);
    len_bin = info_bin.length;
    len_tbl = (info_tbl.length + 31) & ~31;
    buf_bin = (void *)fn_1_45D0(lbl_801A6410, (len_bin + 31) & ~31, lbl_1_data_33F1C, SOUND_LINE(766, 757, 815));
    buf_tbl = (void *)fn_1_45D0(lbl_801A6410, len_tbl, lbl_1_data_33F1C, SOUND_LINE(766, 757, 816));
    if (buf_bin && buf_tbl) {
        fn_80006354(&info_bin, (u32)buf_bin, (len_bin + 31) & ~31, 0);
        fn_80006354(&info_tbl, (u32)buf_tbl, len_tbl, 0);
        DVDClose((DVDCommandBlock *)&info_bin);
        DVDClose((DVDCommandBlock *)&info_tbl);
        fn_800686C4(buf_tbl, buf_bin, slot);
        fn_1_46B4((u32)lbl_801A6410, (u32)buf_bin, lbl_1_data_33F1C, SOUND_LINE(791, 782, 849));
        fn_1_46B4((u32)lbl_801A6410, (u32)buf_tbl, lbl_1_data_33F1C, SOUND_LINE(791, 782, 850));
    }
    fn_80067EC0(slot);
}

void fn_1_A0D7C(void) {
    switch (lbl_1_bss_960) {
    case 7:
        fn_1_A0D7C_load((const char *)lbl_1_data_33F0C.unk_0, (const char *)lbl_1_data_345D8.unk_0, 0);
        fn_800658B4(0xA4000000, 0);
        break;
    case 10:
        fn_1_A0D7C_load((const char *)lbl_1_data_33F0C.unk_0, (const char *)lbl_1_data_345D8.unk_0, 0);
        fn_800658B4(0xA4000000, 0);
        break;
    case 2: case 8: case 9: case 12:
        fn_1_A0D7C_load((const char *)lbl_1_data_33F0C.unk_4, (const char *)lbl_1_data_345D8.unk_4, 1);
        break;
    case 1: case 5: case 13:
        fn_1_A0D7C_load((const char *)lbl_1_data_33F0C.unk_8, (const char *)lbl_1_data_345D8.unk_8, 1);
        break;
    case 4:
        if (lbl_1_bss_962 == 61) break;
        fn_1_A0D7C_load((const char *)lbl_1_data_33F0C.unk_C, (const char *)lbl_1_data_345D8.unk_C, 1);
        break;
    case 14: case 16:
        fn_1_A0D7C_load((const char *)lbl_1_data_33F0C.unk_C, (const char *)lbl_1_data_345D8.unk_C, 1);
        break;
    }
}
#else
void fn_1_A0D7C(void) {
    DVDFileInfo loc_134;
    DVDFileInfo loc_F8;
    DVDFileInfo loc_BC;
    DVDFileInfo loc_80;
    DVDFileInfo loc_44;
    DVDFileInfo loc_8;
    void *buffer_134;
    u32 length_134;
    u32 length_F8;
    void *buffer_F8;
    u32 length_BC;
    void *buffer_BC;
    u32 length_80;
    void *buffer_80;
    u32 length_44;
    void *buffer_44;
    u32 length_8;
    void *buffer_8;
    switch (lbl_1_bss_960) {
    case 7:
        DVDOpen((const char *)lbl_1_data_33F0C.unk_0, &loc_134);
        length_134 = loc_134.length;
        buffer_134 = (void *)fn_1_45D0(lbl_801A6410, length_134 = (length_134 + 31) & ~31, lbl_1_data_33F1C, SOUND_LINE(766, 757, 766));
        if (buffer_134) {
            fn_80006354(&loc_134, (u32)buffer_134, length_134, 0);
            DVDClose((DVDCommandBlock *)&loc_134);
            fn_80066C14(buffer_134, 0);
            fn_1_46B4((u32)lbl_801A6410, (u32)buffer_134, lbl_1_data_33F1C, SOUND_LINE(791, 782, 791));
        }
        fn_800658B4(0xA4000000, 0);
        break;
    case 10:
        DVDOpen((const char *)lbl_1_data_33F0C.unk_0, &loc_F8);
        length_F8 = loc_F8.length;
        buffer_F8 = (void *)fn_1_45D0(lbl_801A6410, length_F8 = (length_F8 + 31) & ~31, lbl_1_data_33F1C, SOUND_LINE(766, 757, 766));
        if (buffer_F8) {
            fn_80006354(&loc_F8, (u32)buffer_F8, length_F8, 0);
            DVDClose((DVDCommandBlock *)&loc_F8);
            fn_80066C14(buffer_F8, 0);
            fn_1_46B4((u32)lbl_801A6410, (u32)buffer_F8, lbl_1_data_33F1C, SOUND_LINE(791, 782, 791));
        }
        fn_800658B4(0xA4000000, 0);
        break;
    case 2: case 8: case 9: case 12:
        DVDOpen((const char *)lbl_1_data_33F0C.unk_4, &loc_BC);
        length_BC = loc_BC.length;
        buffer_BC = (void *)fn_1_45D0(lbl_801A6410, length_BC = (length_BC + 31) & ~31, lbl_1_data_33F1C, SOUND_LINE(766, 757, 766));
        if (buffer_BC) {
            fn_80006354(&loc_BC, (u32)buffer_BC, length_BC, 0);
            DVDClose((DVDCommandBlock *)&loc_BC);
            fn_80066C14(buffer_BC, 1);
            fn_1_46B4((u32)lbl_801A6410, (u32)buffer_BC, lbl_1_data_33F1C, SOUND_LINE(791, 782, 791));
        }
        break;
    case 1: case 5: case 13:
        DVDOpen((const char *)lbl_1_data_33F0C.unk_8, &loc_80);
        length_80 = loc_80.length;
        buffer_80 = (void *)fn_1_45D0(lbl_801A6410, length_80 = (length_80 + 31) & ~31, lbl_1_data_33F1C, SOUND_LINE(766, 757, 766));
        if (buffer_80) {
            fn_80006354(&loc_80, (u32)buffer_80, length_80, 0);
            DVDClose((DVDCommandBlock *)&loc_80);
            fn_80066C14(buffer_80, 2);
            fn_1_46B4((u32)lbl_801A6410, (u32)buffer_80, lbl_1_data_33F1C, SOUND_LINE(791, 782, 791));
        }
        break;
    case 4:
        if (lbl_1_bss_962 == 61) break;
        DVDOpen((const char *)lbl_1_data_33F0C.unk_C, &loc_44);
        length_44 = loc_44.length;
        buffer_44 = (void *)fn_1_45D0(lbl_801A6410, length_44 = (length_44 + 31) & ~31, lbl_1_data_33F1C, SOUND_LINE(766, 757, 766));
        if (buffer_44) {
            fn_80006354(&loc_44, (u32)buffer_44, length_44, 0);
            DVDClose((DVDCommandBlock *)&loc_44);
            fn_80066C14(buffer_44, 3);
            fn_1_46B4((u32)lbl_801A6410, (u32)buffer_44, lbl_1_data_33F1C, SOUND_LINE(791, 782, 791));
        }
        break;
    case 14: case 16:
        DVDOpen((const char *)lbl_1_data_33F0C.unk_C, &loc_8);
        length_8 = loc_8.length;
        buffer_8 = (void *)fn_1_45D0(lbl_801A6410, length_8 = (length_8 + 31) & ~31, lbl_1_data_33F1C, SOUND_LINE(766, 757, 766));
        if (buffer_8) {
            fn_80006354(&loc_8, (u32)buffer_8, length_8, 0);
            DVDClose((DVDCommandBlock *)&loc_8);
            fn_80066C14(buffer_8, 3);
            fn_1_46B4((u32)lbl_801A6410, (u32)buffer_8, lbl_1_data_33F1C, SOUND_LINE(791, 782, 791));
        }
        break;
    }
}
#endif

void fn_1_A116C(void) {
    switch (lbl_1_bss_960) {
    case 2:
    case 8:
    case 9:
    case 12:
        fn_80065D70(1);
        break;
    case 1:
    case 5:
    case 13:
        fn_80065D70(SOUND_CH(2));
        break;
    case 4:
        if (lbl_1_bss_962 != 0x3D) {
            fn_80065D70(SOUND_CH(3));
        }
        break;
    case 14:
    case 16:
        fn_80065D70(SOUND_CH(3));
        break;
    }
}

/* volatile: the wait loop of fn_1_A1364 polls these; the fn_1_9FF58 callback clears the flag */



/* fn_1_A2DF4 passes its second argument, a sound command code, on as a pointer */
static inline void sound_send_command(s32 channel, u32 command, s32 value) {
    fn_1_A2DF4(channel, (void *)command, value);
}

void fn_1_A11EC(void) {
    s32 i;

#if VERSION != VERSION_JPN
    if (lbl_1_bss_6EAA5 != 0) {
        return;
    }
#endif
    for (i = 0; i < 4; i++) {
        lbl_1_bss_6F1E4[i].unk_2 = 0;
    }
    fn_80008BEC(lbl_1_bss_6F2D8, 0, sizeof(lbl_1_bss_6F2D8));
    fn_80008BEC(lbl_1_bss_6F1E4, 0, sizeof(lbl_1_bss_6F1E4));
    for (i = 0; i < 4; i++) {
        lbl_1_bss_6F1E4[i].id = 0xFF;
        lbl_1_bss_6F1E4[i].unk_2 = 0;
    }
    lbl_1_bss_6EAB4 = 0;
    lbl_1_bss_6F314 = 0;
    lbl_1_bss_6F315 = 0;
    lbl_1_bss_6F316 = 1;
    lbl_1_bss_6F317 = 1;
    lbl_1_bss_6F239 = 0;
    lbl_1_bss_6F23C = 0;
    lbl_1_bss_6F318 = 0;
    lbl_1_bss_6F240 = 0;
    lbl_1_bss_6F241 = 0;
    lbl_1_bss_6F242 = 0;
    lbl_1_bss_6F243 = 0;
    lbl_1_bss_6F244 = 1;
    fn_1_A2E24(0x10, 0xA0000300, 0);
    sound_send_command(6, 0xA6000000, 0);
    sound_send_command(7, 0xA6000000, 0);
    sound_send_command(5, 0xA6000000, 0);
    sound_send_command(4, 0xA6000000, 0);
    fn_1_A2E24(0x10, 0xA0100000, 0x7F);
    for (i = 0; i < SOUND_SLOTS; i++) {
        lbl_1_bss_6F248[i] = 9;
    }
}

void fn_1_A1340(void) {
    fn_1_A0680();
}

// fn_1_A1360: empty in retail (single blr).
void fn_1_A1360(void) {
}

/* Waits for the callback to clear the flag; after 100 ms, clears it, sets 0x6EAA5 and calls fn_1_A04C4. */
static inline void fn_1_A1364_wait(void) {
    lbl_1_bss_6EAA0 = OSGetTick();
    lbl_1_bss_6EAA4 = 1;
    while (lbl_1_bss_6EAA4 != 0) {
        if (OSGetTick() - lbl_1_bss_6EAA0 >= OS_TIMER_CLOCK / 1000 * 100) {
            lbl_1_bss_6EAA4 = 0;
#if VERSION != VERSION_JPN
            lbl_1_bss_6EAA5 = 1;
#endif
            fn_1_A04C4();
        }
    }
}

void fn_1_A1364(void) {
#if VERSION != VERSION_JPN
    if (lbl_1_bss_6EAA5 != 0) {
        return;
    }
#endif
    if (lbl_1_bss_6EAC6 != 0) {
        sound_send_command(0x10, 0xA6000000, 0);
        sound_send_command(0x10, 0xA5100000, 0);
        fn_1_A2E24(0x10, 0xA0000300, 0);
        fn_1_A2E24(0x10, 0xA0000400, 0);
        fn_1_A2E24(0x10, 0xA0000100, 0);
        fn_1_A1364_wait();
        fn_1_A116C();
        lbl_1_bss_6EAC6 = 0;
    }
    if (lbl_1_bss_6EAD0.unk_0 == NULL) {
        return;
    }
#if VERSION != VERSION_JPN
    if (fn_1_D357C() != 0) {
        return;
    }
#endif
    if (lbl_1_bss_960 == 1 && lbl_1_bss_962 == 0x10) {
        return;
    }
#if VERSION == VERSION_PAL
    if (lbl_1_bss_6EAA5 == 0)
#endif
    {
        if (lbl_1_bss_6EAD0.unk_0->unk_0 != NULL) {
            ADXT_SetOutVol( (ADXTHandle *)(void *)(lbl_1_bss_6EAD0.unk_0->unk_0), -999);
            ADXT_Stop( (ADXTHandle *)(void *)(lbl_1_bss_6EAD0.unk_0->unk_0));
            ADXT_Destroy( (ADXTHandle *)(void *)(lbl_1_bss_6EAD0.unk_0->unk_0));
        }
        if (lbl_1_bss_6EAD0.unk_0->unk_4 != NULL) {
            ADXT_SetOutVol( (ADXTHandle *)(void *)(lbl_1_bss_6EAD0.unk_0->unk_4), -999);
            ADXT_Stop( (ADXTHandle *)(void *)(lbl_1_bss_6EAD0.unk_0->unk_4));
            ADXT_Destroy( (ADXTHandle *)(void *)(lbl_1_bss_6EAD0.unk_0->unk_4));
        }
    }
    lbl_1_bss_6EAD0.unk_0->unk_0 = NULL;
    lbl_1_bss_6EAD0.unk_0->unk_4 = NULL;
}

#define S_FLAGS lbl_1_bss_6EAB4
#define S_FADE0 lbl_1_bss_6EABC
#define S_FADE1 lbl_1_bss_6EAC0
#define S_TRACK lbl_1_bss_6EAC4
#define S_HANDLES lbl_1_bss_6EAD0.unk_0
#define S_DISABLED lbl_1_bss_6F31A
#define S_VOLUME lbl_1_bss_6F31C[0]
#define S_TARGET0 lbl_1_bss_6F320
#define S_TARGET1 lbl_1_bss_6F324
#define S_CYCLE lbl_1_bss_6F328

void fn_1_A1588(void *h, u8 track) {
    void **handles;
    u32 index;
    u32 flags;
    if (S_DISABLED || !h || h == (void *)-1) return;
    handles = (void **)S_HANDLES;
    if (h == handles[0]) {
        u32 flags = S_FLAGS;
        S_FLAGS = flags & ~4;
        if (flags & 1) S_VOLUME = ((s16 *)&lbl_1_data_2D93C)[track];
        else {
            S_FADE0 = 26.666666f;
            S_TARGET0 = ((s16 *)&lbl_1_data_2D93C)[track];
        }
    }
    if (h == handles[1]) {
        u32 flags = S_FLAGS;
        S_FLAGS = flags & ~8;
        if (flags & 2) {
            lbl_1_bss_6F31C[1] = ((s16 *)&lbl_1_data_2D93C)[track];
        } else {
            S_FADE1 = 16.666666f;
            S_TARGET1 = ((s16 *)&lbl_1_data_2D93C)[track];
        }
    }
    index = track;
    ADXT_StartFname(h, ((const char **)&lbl_1_data_2D7B8)[track]);
    flags = S_FLAGS;
    if (flags & 3) {
        if (flags & 1) S_TARGET0 = -400.0f;
        if (flags & 2) S_TARGET1 = -400.0f;
        ADXT_SetOutVol( (ADXTHandle *)(void *)(h), -400);
    } else {
        ADXT_SetOutVol( (ADXTHandle *)(void *)(h), ((s16 *)&lbl_1_data_2D93C)[index]);
    }
    S_TRACK = track;
}

#define S_FLAGS lbl_1_bss_6EAB4
#define S_FADE0 lbl_1_bss_6EABC
#define S_FADE1 lbl_1_bss_6EAC0
#define S_TRACK lbl_1_bss_6EAC4
#define S_HANDLES lbl_1_bss_6EAD0.unk_0
#define S_DISABLED lbl_1_bss_6F31A
#define S_VOLUME lbl_1_bss_6F31C[0]
#define S_TARGET0 lbl_1_bss_6F320
#define S_TARGET1 lbl_1_bss_6F324
#define S_CYCLE lbl_1_bss_6F328

void fn_1_A176C(void *h, s32 track) {
    void **handles;
    u32 index;
    u32 flags;
    if (S_DISABLED || S_TRACK == (u8)track) return;
    if (!h || h == (void *)-1) return;
    handles = (void **)S_HANDLES;
    if (h == handles[0]) {
        u32 flags = S_FLAGS;
        S_FLAGS = flags & ~4;
        if (flags & 1) S_VOLUME = ((s16 *)&lbl_1_data_2D93C)[(u8)track];
        else {
            S_FADE0 = 26.666666f;
            S_TARGET0 = ((s16 *)&lbl_1_data_2D93C)[(u8)track];
        }
    }
    if (h == handles[1]) {
        u32 flags = S_FLAGS;
        S_FLAGS = flags & ~8;
        if (flags & 2) {
            lbl_1_bss_6F31C[1] = ((s16 *)&lbl_1_data_2D93C)[(u8)track];
        } else {
            S_FADE1 = 10.0f;
            S_TARGET1 = ((s16 *)&lbl_1_data_2D93C)[(u8)track];
        }
    }
    index = (u8)track;
    ADXT_StartFname(h, ((const char **)&lbl_1_data_2D7B8)[(u8)track]);
    flags = S_FLAGS;
    if (flags & 3) {
        if (flags & 1) S_TARGET0 = -400.0f;
        if (flags & 2) S_TARGET1 = -400.0f;
        ADXT_SetOutVol( (ADXTHandle *)(void *)(h), -400);
    } else {
        ADXT_SetOutVol( (ADXTHandle *)(void *)(h), ((s16 *)&lbl_1_data_2D93C)[index]);
    }
    S_TRACK = track;
}

#define S_FLAGS lbl_1_bss_6EAB4
#define S_FADE0 lbl_1_bss_6EABC
#define S_FADE1 lbl_1_bss_6EAC0
#define S_TRACK lbl_1_bss_6EAC4
#define S_HANDLES lbl_1_bss_6EAD0.unk_0
#define S_DISABLED lbl_1_bss_6F31A
#define S_VOLUME lbl_1_bss_6F31C[0]
#define S_TARGET0 lbl_1_bss_6F320
#define S_TARGET1 lbl_1_bss_6F324


static inline void setup(s32 h, u32 *handles, u8 id) {
 u32 flags;
 if (h == handles[0]) {
  flags = S_FLAGS; S_FLAGS = flags & ~4;
  if (flags & 1) S_VOLUME = ((s16 *)&lbl_1_data_2D93C)[id];
  else {
   S_FADE0 = 26.666666f; S_TARGET0 = ((s16 *)&lbl_1_data_2D93C)[id];
  }
 }
 if (h == handles[1]) {
  flags = S_FLAGS; S_FLAGS = flags & ~8;
  if (flags & 2) lbl_1_bss_6F31C[1] = ((s16 *)&lbl_1_data_2D93C)[id];
  else {
   S_FADE1 = 16.666666f; S_TARGET1 = ((s16 *)&lbl_1_data_2D93C)[id];
  }
 }
 ADXT_StartFname( (void *)((ADXTHandle *)(u32)(h)), (char *)(u32)(((u32 *)&lbl_1_data_2D7B8)[id]));
 flags = S_FLAGS;
 if (flags & 3) {
  if (flags & 1) S_TARGET0 = -400.0f;
  if (flags & 2) S_TARGET1 = -400.0f;
  ADXT_SetOutVol( (ADXTHandle *)(u32)(h), -400);
 } else ADXT_SetOutVol( (ADXTHandle *)(u32)(h), ((s16 *)&lbl_1_data_2D93C)[id]);
 S_TRACK = id;
}
const char lbl_1_rodata_42FC[42] __attribute__((aligned(4))) = "KO^<ZUBTJN>P`M\07798=Q;:L\\SA_IYC@FHGE]DWRVX[";
void fn_1_A1964(u8 arg) {
 u32 *handles = (u32 *)S_HANDLES;
 s8 id;
 u32 h;
 if (!handles) return;
 if (arg >= 41) id = -1;
 else id = lbl_1_rodata_42FC[arg];
 if (id == -1) {
  h = handles[0];
  if (!S_DISABLED && h != 0 && h != -1) setup(h, handles, 66);
 } else {
  h = handles[0];
  if (!S_DISABLED && h != 0 && h != -1) setup(h, handles, id);
 }
}

const u16 lbl_1_rodata_4328[42] __attribute__((aligned(8))) = {
    0x1600U, 0x1500U, 0x1200U, 0x1700U, 0x1400U, 0x1300U, 0x1000U, 0x1800U, 0x1A00U, 0x2300U, 0x1C00U, 0x2700U, 0x2400U, 0x2200U, 0x1B00U, 0x2E00U, 0x2C00U, 0x2B00U, 0x2900U, 0x2600U, 0x2000U, 0x1E00U, 0x1D00U, 0x2500U, 0x2100U, 0x1F00U, 0x2A00U, 0x2800U, 0x1900U, 0x2D00U, 0x2F00U, 0x1100U, 0x3100U, 0x3200U, 0x3300U, 0x3400U, 0x3500U, 0x3600U, 0x3700U, 0x3800U, 0x3000U, 0x0000U
};
void fn_1_A1CE8(u32 arg0) {
    s16 v;
    if (lbl_1_bss_6EAD0.unk_0 == NULL || (u8)arg0 >= 0x2D || lbl_1_bss_6F243 != 0) {
        return;
    }
    if (ADXT_GetStat( (ADXTHandle *)(u32)(lbl_1_bss_6EAD0.unk_0->unk_0)) == 3) {
        if ((u8)arg0 < 0x29) {
            v = lbl_1_rodata_4328[(u8)arg0];
        } else if ((u8)arg0 == 0x29) {
            v = 0x100;
        } else if ((u8)arg0 == 0x2A) {
            v = 0;
        } else if ((u8)arg0 == 0x2B) {
            v = 0x200;
        } else if ((u8)arg0 == 0x2C) {
            v = 0x300;
        }
        fn_80067898(0xA8000000 | v);
        lbl_1_bss_6F243 = 1;
    }
}

#define S_FLAGS lbl_1_bss_6EAB4
#define S_FADE0 lbl_1_bss_6EABC
#define S_FADE1 lbl_1_bss_6EAC0
#define S_TRACK lbl_1_bss_6EAC4
#define S_HANDLES lbl_1_bss_6EAD0.unk_0
#define S_DISABLED lbl_1_bss_6F31A
#define S_VOLUME lbl_1_bss_6F31C[0]
#define S_TARGET0 lbl_1_bss_6F320
#define S_TARGET1 lbl_1_bss_6F324
#define S_CYCLE lbl_1_bss_6F328

static inline void play(u8 track) {
    void **handles = (void **)S_HANDLES;
    void *h = handles[0];
    u32 index;
    u32 flags;
    if (S_DISABLED || !h || h == (void *)-1) return;
    if (h == handles[0]) {
        u32 flags = S_FLAGS;
        S_FLAGS = flags & ~4;
        if (flags & 1) S_VOLUME = ((s16 *)&lbl_1_data_2D93C)[track];
        else {
            S_FADE0 = 26.666666f;
            S_TARGET0 = ((s16 *)&lbl_1_data_2D93C)[track];
        }
    }
    if (h == handles[1]) {
        u32 flags = S_FLAGS;
        S_FLAGS = flags & ~8;
        if (flags & 2) {
            lbl_1_bss_6F31C[1] = ((s16 *)&lbl_1_data_2D93C)[track];
        } else {
            S_FADE1 = 16.666666f;
            S_TARGET1 = ((s16 *)&lbl_1_data_2D93C)[track];
        }
    }
    index = track;
    ADXT_StartFname(h, ((const char **)&lbl_1_data_2D7B8)[track]);
    flags = S_FLAGS;
    if (flags & 3) {
        if (flags & 1) S_TARGET0 = -400.0f;
        if (flags & 2) S_TARGET1 = -400.0f;
        ADXT_SetOutVol( (ADXTHandle *)(void *)(h), -400);
    } else {
        ADXT_SetOutVol( (ADXTHandle *)(void *)(h), ((s16 *)&lbl_1_data_2D93C)[index]);
    }
    S_TRACK = track;
}
const u8 lbl_1_rodata_437C[48] __attribute__((aligned(4))) = {
    0x29U, 0x19U, 0x19U, 0x19U, 0x19U, 0x32U, 0x21U, 0x21U, 0x14U, 0x14U, 0x0DU, 0x0DU, 0x14U, 0x21U, 0x1BU, 0x0BU, 0x04U, 0x0BU, 0x0BU, 0x16U, 0x16U, 0x32U, 0xFFU, 0x14U, 0x09U, 0x29U, 0x29U, 0x1BU, 0x23U, 0x04U, 0xFFU, 0x32U, 0x16U, 0x21U, 0x14U, 0x0DU, 0x19U, 0x19U, 0x25U, 0x04U, 0x02U, 0x14U, 0x2FU, 0x19U, 0x30U, 0x23U, 0x00U, 0x00U
};
const s8 lbl_1_rodata_43AC[8] __attribute__((aligned(4))) = {
    27, 33, 20, 11, 2, 13, 0, 0
};
void fn_1_A1DCC(u8 arg0) {
    s8 track;
    /* All guards share the retail epilogue. */
    if (lbl_1_bss_960 == 10 || !S_HANDLES || fn_1_F2F34() != 0) goto end;
    S_TRACK = 255;
    if (arg0 > 45) track = -1;
    else if (lbl_1_bss_8CA24 || lbl_1_bss_8B5F0) track = 44;
    else if (lbl_1_bss_8B5F1) track = 43;
    else track = ((lbl_1_rodata_437C)[arg0]);
    if (track == -1) {
        if (++S_CYCLE > 5) S_CYCLE = 0;
        play(lbl_1_rodata_43AC[S_CYCLE]);
    } else {
        play(track);
    }
end:
    return;
}

/* begin sofdec/adxt.h (deltawave784/fzgx, CC0) */
#ifndef SOFDEC_ADXT_H
#define SOFDEC_ADXT_H

/* CRI ADX talker (ADXT) handle, shared by the ADXT_* / adxt_* units of the DOL. */

/* begin layout_check.h (deltawave784/fzgx, CC0) */
#ifndef LAYOUT_CHECK_H
#define LAYOUT_CHECK_H

/* Compile-time layout checks for owned types. They declare array typedefs
 * only, so they emit no code or data under MWCC: a wrong size or offset is
 * a negative array bound and fails the compile. */
#define LAYOUT_CHECK_JOIN2(a, b) a##b
#define LAYOUT_CHECK_JOIN(a, b) LAYOUT_CHECK_JOIN2(a, b)
#define CHECK_SIZE(T, size) \
    typedef char LAYOUT_CHECK_JOIN(layout_size_, T)[(sizeof(T) == size) ? 1 : -1]
#define CHECK_OFFSET(T, field, offset) \
    typedef char LAYOUT_CHECK_JOIN(LAYOUT_CHECK_JOIN(layout_offset_, T), __LINE__) \
        [((size_t)&((T *)0)->field == offset) ? 1 : -1]

#endif

/* end layout_check.h */







CHECK_OFFSET(ADXTHandle, decoder, 0x4);
CHECK_OFFSET(ADXTHandle, output_volume, 0x40);
CHECK_OFFSET(ADXTHandle, error_code, 0x60);
CHECK_OFFSET(ADXTHandle, stream_loop_enabled, 0x6C);
CHECK_OFFSET(ADXTHandle, amplifier, 0x74);
CHECK_OFFSET(ADXTHandle, linked_stream_controller, 0x94);
CHECK_OFFSET(ADXTHandle, playback_time, 0x9C);
CHECK_OFFSET(ADXTHandle, pending_file_sectors, 0xBC);
CHECK_SIZE(ADXTHandle, 0xC0);

#endif

/* end sofdec/adxt.h */



typedef struct {
    s8 id;      /* voice line index, -1 = none */
    u8 pad;
    s16 se;     /* sound effect id */
} CueEntry;



const u8 lbl_1_rodata_43B4[184] __attribute__((aligned(4))) = {
    0x2AU, 0x00U, 0x0AU, 0x00U, 0x1AU, 0x00U, 0x06U, 0x00U, 0x1AU, 0x00U, 0x06U, 0x00U, 0x1AU, 0x00U, 0x06U, 0x00U, 0x1AU, 0x00U, 0x06U, 0x00U, 0x33U, 0x00U, 0x04U, 0x00U, 0x22U, 0x00U, 0x08U, 0x00U, 0x22U, 0x00U, 0x08U, 0x00U, 0x15U, 0x00U, 0x07U, 0x00U, 0x15U, 0x00U, 0x07U, 0x00U, 0x0EU, 0x00U, 0x09U, 0x00U, 0x0EU, 0x00U, 0x09U, 0x00U, 0x15U, 0x00U, 0x07U, 0x00U, 0x22U, 0x00U, 0x08U, 0x00U, 0x1CU, 0x00U, 0x0DU, 0x00U, 0x0CU, 0x00U, 0x0CU, 0x00U, 0x05U, 0x00U, 0x0FU, 0x00U, 0x0CU, 0x00U, 0x0CU, 0x00U, 0x0CU, 0x00U, 0x0CU, 0x00U, 0x17U, 0x00U, 0x05U, 0x00U, 0x17U, 0x00U, 0x05U, 0x00U, 0x33U, 0x00U, 0x04U, 0x00U, 0xFFU, 0x00U, 0xFFU, 0xFFU, 0x15U, 0x00U, 0x07U, 0x00U, 0x0AU, 0x00U, 0x0EU, 0x00U, 0x2AU, 0x00U, 0x0AU, 0x00U, 0x2AU, 0x00U, 0x0AU, 0x00U, 0x1CU, 0x00U, 0x0DU, 0x00U, 0x24U, 0x00U, 0x0BU, 0x00U, 0x05U, 0x00U, 0x0FU, 0x00U, 0xFFU, 0x00U, 0xFFU, 0xFFU, 0x33U, 0x00U, 0x04U, 0x00U, 0x17U, 0x00U, 0x05U, 0x00U, 0x22U, 0x00U, 0x08U, 0x00U, 0x15U, 0x00U, 0x07U, 0x00U, 0x0EU, 0x00U, 0x09U, 0x00U, 0x1AU, 0x00U, 0x06U, 0x00U, 0x1AU, 0x00U, 0x06U, 0x00U, 0xFFU, 0x00U, 0xFFU, 0xFFU, 0x05U, 0x00U, 0x0FU, 0x00U, 0xFFU, 0x00U, 0xFFU, 0xFFU, 0xFFU, 0x00U, 0xFFU, 0xFFU, 0xFFU, 0x00U, 0xFFU, 0xFFU, 0x1AU, 0x00U, 0x06U, 0x00U, 0xFFU, 0x00U, 0xFFU, 0xFFU, 0x24U, 0x00U, 0x0BU, 0x00U
};
void fn_1_A2210(u8 cue)
{
    ADXTHandle *handle;
    s16 se;
    s8 id;
    ADXTHandle **handles;
    u32 flags;
    const CueEntry *entry;

    if (lbl_1_bss_6EAD0.unk_0 == NULL) {
        return;
    }
    if (lbl_1_bss_8CA24) {
        return;
    }
    if (lbl_1_bss_8B5F0) {
        return;
    }
    if (lbl_1_bss_8B5F1 || lbl_1_bss_6F242) {
        return;
    }
    if (fn_1_F2F34() != 0) {
        return;
    }
    if (ADXT_GetStat(lbl_1_bss_6EAD0.unk_0->unk_0) != 3) {
        return;
    }

    if (cue > 0x2D) {
        id = -1;
        se = -1;
    } else {
        entry = (const CueEntry *)lbl_1_rodata_43B4;
        id = entry[cue].id;
        se = entry[cue].se;
    }

    if (id != -1) {
        handles = (void *)lbl_1_bss_6EAD0.unk_0;
        handle = handles[1];
        if (!lbl_1_bss_6F31A && handle != 0 && handle != (ADXTHandle *)ADDR_FFFFFFFF) {
            if (handle == handles[0]) {
                flags = lbl_1_bss_6EAB4;
                lbl_1_bss_6EAB4 = flags & ~4;
                if (flags & 1) {
                    lbl_1_bss_6F31C[0] = lbl_1_data_2D93C[(u8)id];
                } else {
                    s32 v = lbl_1_data_2D93C[(u8)id];
                    lbl_1_bss_6EABC = 26.666666f;
                    lbl_1_bss_6F320 = v;
                }
            }
            if (handle == handles[1]) {
                flags = lbl_1_bss_6EAB4;
                lbl_1_bss_6EAB4 = flags & ~8;
                if (flags & 2) {
                    lbl_1_bss_6F31C[1] = lbl_1_data_2D93C[(u8)id];
                } else {
                    lbl_1_bss_6EAC0 = 16.666666f;
                    lbl_1_bss_6F324 = lbl_1_data_2D93C[(u8)id];
                }
            }
            ADXT_StartFname(handle, lbl_1_data_2D7B8[(u8)id]);
            flags = lbl_1_bss_6EAB4;
            if (flags & 3) {
                if (flags & 1) {
                    lbl_1_bss_6F320 = -400.0f;
                }
                if (flags & 2) {
                    lbl_1_bss_6F324 = -400.0f;
                }
                ADXT_SetOutVol(handle, -400);
            } else {
                ADXT_SetOutVol(handle, lbl_1_data_2D93C[(u8)id]);
            }
            lbl_1_bss_6EAC4 = id;
        }
        ADXT_Pause((ADXTHandle *)lbl_1_bss_6EAD0.unk_0->unk_4, 1);
        fn_80067898(se | 0xA8000000);
    }
    flags = lbl_1_bss_6F23C;
    lbl_1_bss_6F242 = 1;
    lbl_1_bss_6F23C = flags | 0x20;
}

/* begin sofdec/adxt.h (deltawave784/fzgx, CC0) */
#ifndef SOFDEC_ADXT_H
#define SOFDEC_ADXT_H

/* CRI ADX talker (ADXT) handle, shared by the ADXT_* / adxt_* units of the DOL. */

/* begin layout_check.h (deltawave784/fzgx, CC0) */
#ifndef LAYOUT_CHECK_H
#define LAYOUT_CHECK_H

/* Compile-time layout checks for owned types. They declare array typedefs
 * only, so they emit no code or data under MWCC: a wrong size or offset is
 * a negative array bound and fails the compile. */
#define LAYOUT_CHECK_JOIN2(a, b) a##b
#define LAYOUT_CHECK_JOIN(a, b) LAYOUT_CHECK_JOIN2(a, b)
#define CHECK_SIZE(T, size) \
    typedef char LAYOUT_CHECK_JOIN(layout_size_, T)[(sizeof(T) == size) ? 1 : -1]
#define CHECK_OFFSET(T, field, offset) \
    typedef char LAYOUT_CHECK_JOIN(LAYOUT_CHECK_JOIN(layout_offset_, T), __LINE__) \
        [((size_t)&((T *)0)->field == offset) ? 1 : -1]

#endif

/* end layout_check.h */







CHECK_OFFSET(ADXTHandle, decoder, 0x4);
CHECK_OFFSET(ADXTHandle, output_volume, 0x40);
CHECK_OFFSET(ADXTHandle, error_code, 0x60);
CHECK_OFFSET(ADXTHandle, stream_loop_enabled, 0x6C);
CHECK_OFFSET(ADXTHandle, amplifier, 0x74);
CHECK_OFFSET(ADXTHandle, linked_stream_controller, 0x94);
CHECK_OFFSET(ADXTHandle, playback_time, 0x9C);
CHECK_OFFSET(ADXTHandle, pending_file_sectors, 0xBC);
CHECK_SIZE(ADXTHandle, 0xC0);

#endif

/* end sofdec/adxt.h */
/* begin game/main_rel/sound_types.h (deltawave784/fzgx, CC0) */
#ifndef GAME_MAIN_REL_SOUND_TYPES_H
#define GAME_MAIN_REL_SOUND_TYPES_H

// Types (and the externs that name them) of sound.c, hoisted out of its prologue so that
// a block can compile standalone and under the prologue. Hand-owned (librarian).

/* sofdec/adxt.h: inlined above */



#endif  // GAME_MAIN_REL_SOUND_TYPES_H

/* end game/main_rel/sound_types.h */


typedef struct {
    ADXTHandle *unk_0;
    ADXTHandle *unk_4;
} fn_1_A24CC_AdxPair;

typedef struct {
    u8 pad_0[0x38];
    fn_1_A24CC_AdxPair *unk_38;
    u8 pad_3C[0x748 - 0x3C];
    u8 unk_748;
    u8 unk_749;
    u8 pad_74A[0x7A4 - 0x74A];
    u32 unk_7A4;
} fn_1_A24CC_SoundState;

typedef struct {
    u8 pad_0[0x118];
    s32 unk_118;
} fn_1_A24CC_Entry;

typedef struct {
    u8 pad_0[4];
    u8 unk_4;
    u8 unk_5;
    u8 unk_6;
    u8 pad_7[7];
    u8 ids[30];
    fn_1_A24CC_Entry *entries[30];
    u8 pad_A4[0x14C0 - 0xA4];
} fn_1_A24CC_RaceInfo;




void fn_1_A24CC(void) {
    
    fn_1_A24CC_RaceInfo info;
    fn_1_A24CC_Entry *entry;
    s32 id;
    u32 i;
    u8 first;
    s8 slot;
    u32 flags;

    if (lbl_1_bss_960 != 2 && lbl_1_bss_960 != 9) {
        return;
    }
    if (fn_1_3F0C8() != 0x29) {
        return;
    }
    fn_1_3EF14(&info);
    if (lbl_1_bss_8CA24 != 0 || lbl_1_bss_8B5F0 != 0 || lbl_1_bss_8B5F1 != 0 || info.unk_5 == 3 ||
        info.unk_5 == 4 || info.unk_4 == 1) {
        return;
    }
    if (fn_1_F2F34() != 0) {
        return;
    }

    first = info.unk_6;
    for (i = 0; i < 30; i++) {
        id = info.ids[i];
        flags = fn_1_864E8(id);
        entry = info.entries[i];
        if (!(flags & 0x200)) {
            break;
        }
    }

    if (first > 0x2D) {
        slot = -1;
    } else {
        slot = lbl_1_rodata_43B4[first * 4];
    }

    if (id == 0xFF) {
        return;
    }
    if (entry->unk_118 == (u8)(info.unk_4 - 1) && lbl_1_bss_6F1E0 != 0 && lbl_1_bss_6F1E1 != 0 && slot != -1) {
        ADXT_Stop(lbl_1_bss_6EAD0.unk_0->unk_0);
        ADXT_Pause(lbl_1_bss_6EAD0.unk_0->unk_4, 0);
        flags = lbl_1_bss_6F23C;
        lbl_1_bss_6F1E1 = 0;
        lbl_1_bss_6F23C = flags & ~0x20;
    }
    lbl_1_bss_6F1E0 = 0;
}

/* begin sofdec/adxt.h (deltawave784/fzgx, CC0) */
#ifndef SOFDEC_ADXT_H
#define SOFDEC_ADXT_H

/* CRI ADX talker (ADXT) handle, shared by the ADXT_* / adxt_* units of the DOL. */

/* begin layout_check.h (deltawave784/fzgx, CC0) */
#ifndef LAYOUT_CHECK_H
#define LAYOUT_CHECK_H

/* Compile-time layout checks for owned types. They declare array typedefs
 * only, so they emit no code or data under MWCC: a wrong size or offset is
 * a negative array bound and fails the compile. */
#define LAYOUT_CHECK_JOIN2(a, b) a##b
#define LAYOUT_CHECK_JOIN(a, b) LAYOUT_CHECK_JOIN2(a, b)
#define CHECK_SIZE(T, size) \
    typedef char LAYOUT_CHECK_JOIN(layout_size_, T)[(sizeof(T) == size) ? 1 : -1]
#define CHECK_OFFSET(T, field, offset) \
    typedef char LAYOUT_CHECK_JOIN(LAYOUT_CHECK_JOIN(layout_offset_, T), __LINE__) \
        [((size_t)&((T *)0)->field == offset) ? 1 : -1]

#endif

/* end layout_check.h */







CHECK_OFFSET(ADXTHandle, decoder, 0x4);
CHECK_OFFSET(ADXTHandle, output_volume, 0x40);
CHECK_OFFSET(ADXTHandle, error_code, 0x60);
CHECK_OFFSET(ADXTHandle, stream_loop_enabled, 0x6C);
CHECK_OFFSET(ADXTHandle, amplifier, 0x74);
CHECK_OFFSET(ADXTHandle, linked_stream_controller, 0x94);
CHECK_OFFSET(ADXTHandle, playback_time, 0x9C);
CHECK_OFFSET(ADXTHandle, pending_file_sectors, 0xBC);
CHECK_SIZE(ADXTHandle, 0xC0);

#endif

/* end sofdec/adxt.h */

typedef struct {
    ADXTHandle *unk_0;
    ADXTHandle *unk_4;
} fn_1_A266C_Streams;

typedef struct {
    u8 pad_0[0x2];
    u8 unk_2;
    u8 pad_3[0x11];
} fn_1_A266C_FadeEntry;




void fn_1_A266C(void) {
    s32 vol;
    u8 fadedOut;
    u32 i;
    s8 level;
    u8 silent;
    s32 d;
    u32 flags;

    if (lbl_1_bss_6EAD0.unk_0 == 0) {
        return;
    }

    /* stream 0 fade in */
    if ((lbl_1_bss_6EAB4 & 1) && lbl_1_bss_6EAD0.unk_0->unk_0 != 0 && lbl_1_bss_6F31A == 0) {
        vol = (lbl_1_bss_6F320 += lbl_1_bss_6EABC);
        if (lbl_1_bss_6F31C[0] > vol) {
            ADXT_SetOutVol(lbl_1_bss_6EAD0.unk_0->unk_0, vol);
        } else {
            ADXT_SetOutVol(lbl_1_bss_6EAD0.unk_0->unk_0, lbl_1_bss_6F31C[0]);
            lbl_1_bss_6EAB4 &= ~1;
        }
    }
    /* stream 1 fade in (retail reads the stream 0 fader for the volume) */
    if ((lbl_1_bss_6EAB4 & 2) && lbl_1_bss_6EAD0.unk_0->unk_4 != 0 && lbl_1_bss_6F31A == 0) {
        lbl_1_bss_6F324 += lbl_1_bss_6EAC0;
        vol = lbl_1_bss_6F320;
        if (lbl_1_bss_6F31C[1] > vol) {
            ADXT_SetOutVol(lbl_1_bss_6EAD0.unk_0->unk_4, vol);
        } else {
            ADXT_SetOutVol(lbl_1_bss_6EAD0.unk_0->unk_4, lbl_1_bss_6F31C[1]);
            lbl_1_bss_6EAB4 &= ~2;
        }
    }
    /* stream 0 fade out */
    if ((lbl_1_bss_6EAB4 & 4) && lbl_1_bss_6EAD0.unk_0->unk_0 != 0 && lbl_1_bss_6F31A == 0) {
        vol = (lbl_1_bss_6F320 -= lbl_1_bss_6EABC);
        if (vol > -400) {
            ADXT_SetOutVol(lbl_1_bss_6EAD0.unk_0->unk_0, vol);
        } else {
            ADXT_Stop(lbl_1_bss_6EAD0.unk_0->unk_0);
            lbl_1_bss_6EAB4 &= ~4;
        }
    }
    /* stream 1 fade out */
    if ((lbl_1_bss_6EAB4 & 8) && lbl_1_bss_6EAD0.unk_0->unk_4 != 0 && lbl_1_bss_6F31A == 0) {
        vol = (lbl_1_bss_6F324 -= lbl_1_bss_6EAC0);
        if (vol > -400) {
            ADXT_SetOutVol(lbl_1_bss_6EAD0.unk_0->unk_4, vol);
        } else {
            ADXT_Stop(lbl_1_bss_6EAD0.unk_0->unk_4);
            lbl_1_bss_6EAB4 &= ~8;
        }
    }

    flags = lbl_1_bss_6EAB4;
    if (!(flags & 0x20)) {
        return;
    }
    fadedOut = 0;
    silent = 0;
    if (flags & 0x80) {
        for (i = 1; (s32)i < SOUND_SLOTS; i++) {
            d = fn_800672E4(i, 0xa0100000) - lbl_1_bss_6F248[i];
            if (d < 0) {
                d = 0;
            }
            fn_1_A2E24(i, 0xa0100000, d);
        }
        i = 1;
        silent = 1;
        fadedOut = 1;
        for (; (s32)i < SOUND_SLOTS; i++) {
            if (fn_800672E4(i, 0xa0100000) == 0) {
                silent++;
            }
        }
        lbl_1_bss_6F244 = 0;
    } else {
        for (i = 0; (s32)i < SOUND_SLOTS; i++) {
            d = fn_800672E4(i, 0xa0100000) - lbl_1_bss_6F248[i];
            if (d < 0) {
                d = 0;
            }
            fn_1_A2E24(i, 0xa0100000, d);
        }
        for (i = 0; (s32)i < SOUND_SLOTS; i++) {
            if (fn_800672E4(i, 0xa0100000) == 0) {
                silent++;
            }
        }
    }

    if (lbl_1_bss_6EAC6) {
        for (i = 0; (s32)i < 4; i++) {
            level = lbl_1_bss_6F1E4[i].unk_2;
            level -= 2;
            if (level < 0) {
                level = 0;
                fn_1_A2DF4(i, (void *)ADDR_A6000000, 0);
                fadedOut++;
            }
            fn_1_A2DF4(i, (void *)ADDR_A5100000, level);
            lbl_1_bss_6F1E4[i].unk_2 = level;
        }
        if (fadedOut >= 4) {
            fn_1_A2E24(0x10, 0xa0000400, 0);
        }
    } else {
        fadedOut = 4;
    }

    if (silent >= SOUND_SLOTS && fadedOut >= 4) {
        fn_1_A2E24(0x10, 0xa0000300, 0);
        fn_1_A2E24(0x10, 0xa0000100, 0);
        fn_1_A2E24(0x10, 0xa0100000, 0x7f);
        lbl_1_bss_6EAB4 &= ~0x20;
        fn_1_A4DF4();
    }
}

struct fn_1_A2A70_lbl_1_bss_6EA98 {
    u8 pad_0[0x1C];
    u32 unk_1C;
    u8 pad_20[0x4];
    f32 unk_24;
    f32 unk_28;
    u8 pad_2C[0xC];
    void **unk_38;
    u8 pad_3C[0x774];
    u8 unk_7B0[4];
    u8 pad_7B4[0xD4];
    f32 unk_888;
    f32 unk_88C;
};



void fn_1_A2A70(u32 arg0, s32 arg1) {
    s32 v0_2;
    f32 v1;
    s32 v0;
    /* WARNING: compiler-diff device, not original code: volatile stack slot; a plain s32 changes 90 disassembly lines.
     * Tried: helpers that take the value or the result by pointer, pointer to const included, and structs, unions and
     * arrays; MWCC keeps the value in a register in all of them. No other function in GX has this store and reload. */
    volatile s32 loc_8;  /* fzgx-allow: S2 retail round-trips the float through a stack slot */
    u8 *v11;
    s32 i;
    
    if (arg1 > 0) {
        if (arg0 & 1) {
            lbl_1_bss_6EAB4 &= ~4;
            lbl_1_bss_6EABC = 400.0f / arg1;
        }
        if (arg0 & 2) {
            lbl_1_bss_6EAB4 &= ~8;
            lbl_1_bss_6EAC0 = 400.0f / arg1;
        }
        if (arg0 & 4) {
            lbl_1_bss_6F320 = (s32)ADXT_GetOutVol(((void **)lbl_1_bss_6EAD0.unk_0)[0]);
            v1 = 400.0f + (s32)ADXT_GetOutVol(((void **)lbl_1_bss_6EAD0.unk_0)[0]);
            lbl_1_bss_6EAB4 &= ~1;
            lbl_1_bss_6EABC = v1 / arg1;
        }
        if (arg0 & 8) {
            lbl_1_bss_6F324 = (s32)ADXT_GetOutVol(((void **)lbl_1_bss_6EAD0.unk_0)[1]);
            v1 = 400.0f + (s32)ADXT_GetOutVol(((void **)lbl_1_bss_6EAD0.unk_0)[1]);
            lbl_1_bss_6EAC0 = v1 / arg1;
            if (arg0 & 0x40) {
                v0 = (s32)(ADXT_GetOutVol(((void **)lbl_1_bss_6EAD0.unk_0)[1]) + 600) / arg1;
                lbl_1_bss_6EAC0 = v0;
                loc_8 = lbl_1_bss_6EAC0;
                lbl_1_bss_6EAC0 = loc_8;
                if (lbl_1_bss_6EAC0 < 1.0f) {
                    lbl_1_bss_6EAC0 = 1.0f;
                }
            }
            lbl_1_bss_6EAB4 &= ~2;
        }
        i = 0;
        v11 = lbl_1_bss_6F248;
        for (; i < SOUND_SLOTS; i++) {
            v0_2 = fn_800672E4(i, 0xA0100000) / arg1;
            if (v0_2 <= 0) v0_2 = 0;
            *v11++ = v0_2 + 1;
        }
        if (lbl_1_bss_6EABC < 0.0f)
            lbl_1_bss_6EABC = 1.0f;
        if (lbl_1_bss_6EAC0 < 0.0f)
            lbl_1_bss_6EAC0 = 1.0f;
    }
}

void fn_1_A2D84(u32 arg0) {
    if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 0x2D) {
        fn_80067898(arg0);
    }
}

void fn_1_A2DC4(u32 arg0) {
    if (lbl_1_bss_6F1DC <= 0x2D) {
        fn_80067898(arg0);
    }
}

// Forwards the sound event while sound processing is enabled.
void fn_1_A2DF4(s32 arg0, void *arg1, s32 arg2) {
    if (lbl_1_bss_6EAC6 != 0) {
        fn_80063094(arg0, (s32)(void *)(arg1), arg2);
    }
}

// Notifies the sound system when sound processing is enabled.
void fn_1_A2E24(u32 arg0, u32 arg1, s32 arg2) {
    if (lbl_1_bss_6EAC6 != 0) {
        fn_800674FC(arg0, arg1, arg2);
    }
}

typedef struct {
    u8 unk_0[0x6C0];
    s16 unk_6C0;
} fn_1_A2E5C_SoundData;




const u32 lbl_1_rodata_4478[41] __attribute__((aligned(8))) = {
    0xA9080F00U, 0xA9080600U, 0xA9080200U, 0xA9080800U, 0xA9080400U, 0xA9080300U, 0xA9080000U, 0xA9080900U, 0xA9080B00U, 0xA9081200U, 0xA9081A00U, 0xA9081100U, 0xA9081300U, 0xA9081B00U, 0xA9080C00U, 0xA9081C00U, 0xA9080500U, 0xA9080D00U, 0xA9081900U, 0xA9081500U, 0xA9081600U, 0xA9080E00U, 0xA9081000U, 0xA9081400U, 0xA9080100U, 0xA9080700U, 0xA9081800U, 0xA9081700U, 0xA9080A00U, 0xA9081D00U, 0xA9080000U, 0xA9081F00U, 0xA9082000U, 0xA9082100U, 0xA9082200U, 0xA9082300U, 0xA9082400U, 0xA9082500U, 0xA9082600U, 0xA9082800U, 0xA9082700U
};
const u32 lbl_1_rodata_451C[5] __attribute__((aligned(4))) = {
    0xA9082D00U, 0xA9082C00U, 0xA9082B00U, 0xA9082A00U, 0xA9082900U
};
void fn_1_A2E5C(s32 arg0, s32 arg1) {
    s16 local[8];
    u8 *entry;
    s8 i;

    if (fn_1_3F864() != 0) {
        entry = (u8 *)&lbl_1_bss_6F1E4[0];
        i = 0;
        while (i < lbl_1_bss_6F2C4) {
            if (arg0 == entry[1] && entry[2] != 0) {
                fn_80067344(1, 0x10, 0xB0270000, entry[2]);
                if (arg1 != 0) {
                    if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 0x2D) {
                        fn_80067898(0xA9090B00);
                    }
                } else if (fn_1_86690(arg0) > 0x28) {
                    fn_1_A2E5C_SoundData *data;
                    u32 snd;
                    s16 half;
                    data = (fn_1_A2E5C_SoundData *)fn_1_86854(fn_1_86690(arg0))->unk_3A0;
                    fn_1_14E9E4(data->unk_6C0, local);
                    half = (local[4] >> 1);
                    snd = lbl_1_rodata_451C[half];
                    if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 0x2D) {
                        fn_80067898(snd);
                    }
                } else {
                    u32 snd = lbl_1_rodata_4478[fn_1_86690(arg0)];
                    if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 0x2D) {
                        fn_80067898(snd);
                    }
                }
            }
            entry += 0x14;
            i++;
        }
    }
}

typedef struct {
    s8 unk_0;
    s8 unk_1;
} CounterPair;





static inline f32 fn_1_A2FC8_clamp(f32 x, f32 hi, f32 lo)
{
    return x < lo ? lo : (x > hi ? hi : x);
}
void fn_1_A2FC8(s32 arg0, f32 arg1, u32 unused2, u32 unused3, u32 unused4) {
    
    s32 id = arg0;
    u8 snd;
    s32 i;
    s32 found = 0;
    s32 idx;
    f32 f1;

    for (i = 0; i < lbl_1_bss_6F2C4; i++) {
        if (id == lbl_1_bss_6F1E4[i].id) {
            idx = i;
            found = 1;
        }
    }
    if (found == 0) {
        return;
    }
    {
        u8 *tab = (u8 *)lbl_1_bss_6F1E4;
        s32 off = idx * 0x14;

        snd = tab[off + 2];
    }
    if (snd == 0) {
        /* fzgx-allow: S1 no sound assigned: join the shared counter-update tail */
        goto tail;
    }
    if (lbl_1_bss_6F24C[id].a != 0) {
        /* fzgx-allow: S1 already counting: join the shared counter-update tail */
        goto tail;
    }
    if (fn_1_864E8(id) & (0x800
#if VERSION != VERSION_JPN
                          | 0x80
#endif
                          )) {
        return;
    }
    fn_80067344(1, 0x10, 0xB0270000, snd);

    {
        f32 scale = 0.25f;
        f1 = fn_1_A2FC8_clamp(arg1 * scale, 1.0f, 0.0f);
    }

    if (f1 < 0.125f) {
        if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 0x2D) {
            fn_80067898(0xA9090000);
        }
    } else if (f1 < 0.400000006f) {
        if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 0x2D) {
            fn_80067898(0xA9090200);
        }
    } else if (f1 < 0.75f) {
        if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 0x2D) {
            fn_80067898(0xA9090500);
        }
    } else {
        if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 0x2D) {
            fn_80067898(0xA9090600);
        }
    }

tail:
    /* fzgx-allow: S1 shared tail reached from three exits */
    lbl_1_bss_6F24C[id].a++;
    lbl_1_bss_6F24C[id].b = 0;
    if (lbl_1_bss_6F24C[id].a > 6) {
        lbl_1_bss_6F24C[id].a = 0;
    }
}








void fn_1_A31E4(void) {
    SndRow *tbl;
    s32 n;
    s32 count = 0;
    u8 count2;
    s32 id;
    u32 flags;
    f32 f;
    s32 i;
    count2 = 0;

    if (fn_1_3F864() != 0) {
        n = ((s32)fn_1_3F854());
        tbl = lbl_1_bss_6F1E4;
        for (i = 0; i < n; i++) {
            id = tbl[i].id;
            flags = fn_1_864E8(id);
            if (id != 0xFF && !(flags & 0x280)) {
                if ((fn_1_86514(id) >> 27) & 1) {
                    if (!(lbl_1_bss_6EAB4 & 0x20)) {
                        fn_80067344(1, 7, 0xB0070000, tbl[i].unk_A);
                    }
                    count++;
                }
                if ((((BssA88 *)&lbl_1_bss_A88))[i].b4) {
                    count2++;
                }
                f = fn_1_8652C( (void *)(s32)(id));
                if ((((BssCC0 *)&lbl_1_bss_CC0))[i].b4 && f > 100.0f && fn_1_3F0C8() != 0x28) {
                    fn_80067344(1, 0x10, 0xB0270000, tbl[i].unk_2);
                    if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 0x2D) {
                        fn_80067898(0xA9091500);
                    }
                }
            }
        }
        if (lbl_1_bss_6F240 < (u8)count) {
            if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 0x2D) {
                fn_80067898(0xA9090C00);
            }
        } else if (lbl_1_bss_6F240 > (u8)count && (u8)count == 0) {
            if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 0x2D) {
                fn_80067898(0xA9090D00);
            }
        }
        if (lbl_1_bss_6F241 > count2 && count2 == 0) {
            if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 0x2D) {
                fn_80067898(0xA9091600);
            }
        }
        lbl_1_bss_6F240 = count;
        lbl_1_bss_6F241 = count2;
    }
}

void fn_1_A33F0(s32 arg0, f32 arg1) {
    u8 *row;
    u8 *entry;
    u8 *counter_entry;
    s8 i;
    s8 count;

    count = 0;
    if (fn_1_3F864() == 0) {
        return;
    }

    counter_entry = (u8 *)&lbl_1_bss_6F288[arg0];
    row = (u8 *)&lbl_1_bss_6F1E4[0];
    entry = counter_entry + 1;
    i = 0;
    while (i < lbl_1_bss_6F2C4) {
        if (arg0 == ((1)[row])) {
            if (count > 2) {
                return;
            }
            if (((2)[row]) != 0) {
                if ((s8)((0)[counter_entry]) == 0) {
                    fn_80067344(1, 0x10, 0xB0270000, ((2)[row]));
                    if (arg1 <= 0.100000001f) {
                        if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 0x2D) {
                            fn_80067898(0xA9090200);
                        }
                    } else if (arg1 <= 0.200000003f) {
                        if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 0x2D) {
                            fn_80067898(0xA9090200);
                        }
                    } else {
                        if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 0x2D) {
                            fn_80067898(0xA9090600);
                        }
                    }
                    count++;
                }
            }
            counter_entry[0]++;
            entry[0] = 0;
            if ((s8)((0)[counter_entry]) > 6) {
                counter_entry[0] = 0;
            }
        }
        row += 0x14;
        i++;
    }
}

void fn_1_A358C(u32 arg0) {
    u8* entry;
    u32* flags;
    s32 id = arg0;
    s32 i;
    if (fn_1_3F864() != 0) {
        entry = (u8 *)&lbl_1_bss_6F1E4[0];
        flags = lbl_1_bss_6F2C8;
        i = 0;
        while (i < lbl_1_bss_6F2C4) {
            if (id == entry[1] && entry[2] != 0 && (fn_1_864E8(id) & 0x400) != 0 &&
                (*flags & 0x400) == 0 && lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 0x2D) {
                fn_80067898(0xA9091000);
            }
            entry += 0x14;
            flags++;
            i++;
        }
    }
}

#define PLAY_SE(id)                                                                 \
    if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 45) {          \
        fn_80067898(id);                                                            \
    }

#define ABS(v) PPC_ABS(v)

void fn_1_A3654(u32 player, u32 id) {
    f32 speed;
    u32 flags;
    u32 flags2;
    SoundCar *obj;
    s32 car = player;

    speed = fn_1_8652C((void *)car);
    flags = fn_1_864E8(car);
    flags2 = fn_1_864FC(car);

    if (lbl_1_bss_6F1E4[id].unk_2 != 0) {
        if ((flags & 0x8) && !(lbl_1_bss_6F2C8[id] & 0x8)) {
            PLAY_SE(0xA9090E00);
        } else if ((flags & 0x20000) && !(lbl_1_bss_6F2C8[id] & 0x20000)) {
            PLAY_SE(0xA9091D00);
        } else if ((flags & 0x80) && !(lbl_1_bss_6F2C8[id] & 0x80) && !(flags & 0x200)) {
            PLAY_SE(0xA9091100);
        }

        if (flags & 0x100000) {
            PLAY_SE(0xA9091300);
        } else if (flags & 0x80000) {
            PLAY_SE(0xA9091400);
        }

        if (flags & 0x200) {
            return;
        }

        if ((flags & 0x10000) && !(lbl_1_bss_6F2C8[id] & 0x10000)) {
            PLAY_SE(0xA9091C00);
            PLAY_SE(0xA9091600);
        }

        obj = ((SoundCar *)fn_1_86254(car));
        if (ABS((s32)obj->unk_4B0) >= 100 && lbl_1_bss_6F32C[id] == 0 && speed > 100.0f) {
            PLAY_SE(0xA9091B00);
            lbl_1_bss_6F32C[id] = obj->unk_4B0;
        } else if (ABS((s32)obj->unk_4B0) < 100 && lbl_1_bss_6F32C[id] != 0) {
            PLAY_SE(0xA9091C00);
            lbl_1_bss_6F32C[id] = 0;
        }
    }

    if ((flags & 0x80) && !(lbl_1_bss_6F2C8[id] & 0x80)) {
        PLAY_SE(0xA9091C00);
        PLAY_SE(0xA9091600);
        lbl_1_bss_6F32C[id] = 0;
    }

    if ((flags2 & 0x10) && ((lbl_801A66C8[0] + 1) & 7) == 0) {
        PLAY_SE(0xA9092E00);
        PLAY_SE(0xA9091200);
    }
}

#define CL(x) ((x) < 1 ? 1 : (x) > 127 ? 127 : (x))

void fn_1_A3A1C(void) {
    u8 *row;
    s8 i;
    s32 id;
    u8 *pair;
    u8 *slot;
    u32 flags;
    u8 volume;
    s32 level;
    s32 clamped;

    row = (u8 *)&lbl_1_bss_6F1E4[0];
    i = 0;
    while (i < lbl_1_bss_6F2C4) {
        id = row[1];
        flags = fn_1_864E8(id);
        if ((flags & 0x10) && fn_1_8652C((void *)id) > 5.0f) {
            volume = row[2];
            if (volume != 0) {
                slot = (u8 *)&lbl_1_bss_6F368[id];
                if ((s8)slot[0] == 0) {
#if VERSION == VERSION_PAL
                    fn_80067344(1, 0x10, 0xB0270000, volume);
#endif
                    if (flags & 0x200) {
                        fn_80067344(1, 0x10, 0xB0270000, volume);
                        if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 0x2D) {
                            fn_80067898(0xA9090700);
                        }
                    } else {
                        fn_80067344(1, 0x10, 0xB0270000, (u8)CL(volume + 50));
                        if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 0x2D) {
                            fn_80067898(0xA9090800);
                        }
                    }
                }
            }
            slot = (u8 *)&lbl_1_bss_6F368[id];
            slot[0]++;
            slot[1] = 0;
            if ((s8)slot[0] > 6) {
                slot[0] = 0;
            }
        } else {
            pair = (u8 *)&lbl_1_bss_6F368[id];
            slot = pair + 1;
            slot[0]++;
            if ((s8)slot[0] > 60) {
                pair[0] = 0;
                slot[0] = 60;
            }
        }
        row += 0x14;
        i++;
    }
}

void fn_1_A3BD8(s32 index, u32 value) {
    u8 on = lbl_1_bss_6F1E4[index].unk_2;
    s8 level = lbl_1_bss_6F1E4[index].unk_4;

    if (on != 0) {
        fn_80067344(1, 0x10, 0xB0270000, on);
        fn_80067344(1, 0x10, 0xB02A0000, level);
        if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 0x2D) {
            fn_80067898(value);
        }
    }
}

void fn_1_A3C78(s32 arg0, s32 arg1) {
    u8 *entry;

    if (fn_1_3F864(arg0, arg1) != 0) {
        switch (arg1) {
        case 0:
            if ((fn_1_864E8(arg0) & 0x280) == 0) {
                entry = (u8 *)&lbl_1_bss_6F1E4[0];
                arg1 = 0;
                while (arg1 < lbl_1_bss_6F2C4) {
                    if (arg0 == *(entry + 1) && *(entry + 2) != 0) {
                        fn_80067344(1, 0x10, 0xB0270000, *(entry + 2));
                        if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 0x2D) {
                            fn_80067898(0xA9090F00);
                        }
                    }
                    entry += 0x14;
                    arg1++;
                }
            }
            break;
        }
    }
}

#define SQ(x) ((x) * (x))
static inline f32 fn_1_A3D5C_CLAMP(f32 x, f32 lo, f32 hi) {
    if (x < lo) {
        return lo;
    }
    if (x > hi) {
        return hi;
    }
    return x;
}

u8 fn_1_A3D5C(void *obj, s8 *pan, s8 *span, u8 *vol) {
    s32 other;
    f32 distSq;
    f32 fade;
    f32 level;
    f32 balance;
    f32 t;
    u8 ret;
    SndVec local;
    SndVec pos;
    SndVec cam;
    s16 pitch;
    s16 yaw;

    other = camera_get_mode();
    fn_1_862D4(obj, &pos);
    fn_1_681C((u8)fn_1_5910(), (u32 *)(SndVec *)(&cam));
    {
        f32 dz, dy, dx;
        /* load-then-subtract keeps each load in its difference's register (retail: fsubs f3, f3, f0) */
        dx = cam.x;
        dx -= pos.x;
        dy = cam.y;
        dy -= pos.y;
        dz = cam.z;
        dz -= pos.z;
        distSq = dx * dx;
        distSq += dy * dy;
        distSq += dz * dz;
    }
    if (distSq > 90000.0f) {
        *pan = 0;
        *span = 0;
        *vol = 0;
        return 0;
    }

    lbl_8006DCA4();
    lbl_8006E1B0( (Fn183D28Vec3 *)(SndVec *)(&pos), (Fn183D28Vec3 *)(SndVec *)(&local));
    fn_8006EF10(&local, &pitch, &yaw);

    balance = fn_1_8652C(obj);
    if (other != -1) {
        t = ((t = 0.001f * (balance - fn_1_8652C((void *)other))) < -1.0f) ? -1.0f : ((t > 1.0f) ? 1.0f : t);
        if (t < 0.0f) {
            balance = 1.0f - lbl_8006D188((s16)(0.5f * (32768.0f * -t)));
        } else {
            balance = 1.0f + lbl_8006D188((s16)(0.5f * (32768.0f * t)));
        }
    } else {
        balance = 1.0f;
    }

    level = 0.5f * (32768.0f * (distSq / 90000.0f));
    level = lbl_8006D188((s16)(__OSf32tou16(level) + 0x4000));
    level = fn_1_A3D5C_CLAMP(127.0f * (balance * (level * level)), 0.0f, 127.0f);
    fade = 127.0f * fn_1_A3D5C_CLAMP(1.0f - distSq / 5625.0f, 0.0f, 1.0f);

    switch (fn_1_58C4()) {
    case 1:
        break;
    case 2:
        level *= 0.9f;
        fade *= 0.9f;
        break;
    case 3:
        level *= 0.85f;
        fade *= 0.85f;
        break;
    case 4:
        level *= 0.8f;
        fade *= 0.8f;
        break;
    }

    ret = __OSf32tou8(level);
    *vol = __OSf32tou8(fade);

    if (ABS(yaw) < 0x4000) {
        *pan = (s8)(0.0039f * (f32)(-yaw));
    } else if (yaw > 0) {
        *pan = (s8)(0.0039f * (f32)(-(0x8000 - yaw)));
    } else {
        *pan = (s8)(0.0039f * (f32)(-(-0x8000 - yaw)));
    }
    *span = (s8)(0.0039 * (ABS(yaw) - 0x4000));

    *pan = (*pan < -64) ? -64 : ((*pan > 63) ? 63 : *pan);
    *span = (*span < -64) ? -64 : ((*span > 63) ? 63 : *span);

    if (OSGetSoundMode() == 0) {
        *pan = 0;
    }
    return ret;
}

/* The sound TU's .bss (retail lbl_1_bss_6EA98): retail addresses every
   object below off one section base register, so they are defined here in
   retail order. */
typedef struct {
    u8 flags;
    u8 id;
    u8 unk2;
    u8 vol;
    u8 pad4[0x10];
} fn_1_A4268_Chan;





/* Number of the car's four units with bit 2 set. */
#define FN_1_A4268_COUNT(n, car)                                   \
    n = 0;                                                         \
    if ((*(u32 *)((u8 *)(car) + 0x244) & 0x4) != 0) { n = 1; }     \
    if ((*(u32 *)((u8 *)(car) + 0x2A0) & 0x4) != 0) { n++; }       \
    if ((*(u32 *)((u8 *)(car) + 0x2FC) & 0x4) != 0) { n++; }       \
    if ((*(u32 *)((u8 *)(car) + 0x358) & 0x4) != 0) { n++; }

static inline u8 fn_1_A4268_CountUnits(void *id) {
    u8 count = 0;
    void *car = fn_1_86254( (int)(void *)(id));
    u32 unit;
    for (unit = 0; unit < 4; unit++) {
        if ((*((u8 *)car + 0x244 + unit * 0x5C) & 0x4) != 0) {
            count++;
        }
    }
    return count;
}

void fn_1_A4268(void *arg0, u32 arg1, u32 arg2, u32 arg3) {
#if VERSION == VERSION_JPN
    u8 v23;
#endif
    s32 v0;
    f32 v1;
    u32 j;
#if VERSION != VERSION_JPN
    u8 v23;
    u32 v19;
#endif
    u8 v12;
    u8 v13;
    u8 v4;
    u8 v5;
    u8 v7;
    u32 i;
    void *v14;
    f32 v15;
    u8 v27;
    s8 v30;
    s32 v31;
    f32 v40;
    u8 loc_C;
    u8 loc_8;
    s32 t0;
    void *t2;

    v12 = 0;
    v13 = 0;
    t0 = fn_1_58C4();
    if (lbl_1_bss_6EAC6 == 0) {
        return;
    }
    v4 = 0;
    v5 = 0;
    if ((u32)t0 > 1) {
        for (i = 0; i < t0; i++) {
            v0 = lbl_1_bss_6F1E4[i].id;
            if ((u32)v0 != 255 && (fn_1_864E8( (s32)((void *)v0)) & 0x2) != 0) {
                v4 = i;
                break;
            }
        }
        for (j = 0; j < t0; j++) {
            v0 = lbl_1_bss_6F1E4[j].id;
            if ((u32)v0 != 255) {
                v7 = 0;
                t2 = fn_1_86254( (int)((void *)v0));
                for (v31 = 0; v31 < 4; v31++) {
                    if ((*(u32 *)((u8 *)t2 + 0x244 + v31 * 0x5C) & 0x4) != 0) {
                        v7++;
                    }
                }
                if (v7 != 0) {
                    v5 = j;
                    break;
                }
            }
        }
    }
    if (v4 == arg2) {
        v12 = 1;
    }
    if (v5 == arg2) {
        v13 = 1;
    }
    v14 = fn_1_86254( (int)(void *)(arg0));
    if (v12 != 0) {
        if (fn_1_8652C(arg0) > 5.0f && fn_1_3F864() != 0 && (arg1 & 0x880) == 0 && (arg1 & 0x2) != 0) {
            v15 = *(f32 *)((u8 *)v14 + 384);
            if (v15 < 0.0f) {
                v1 = 30.0f - (f32)(-0.600000024f * v15);
            } else {
                v1 = 30.0f + (f32)(1.61666667f * v15);
            }
            loc_C = __OSf32tou8(v1);
            if (lbl_1_bss_6EAC6 != 0) {
                fn_80063094(6, (s32)((void *)0xA6000000), loc_C); /* fzgx-allow: A2 sound command code */
            }
            if (lbl_1_bss_6EAC6 != 0) {
                fn_80063094(6, (s32)((void *)0xA5100000), arg3 & 0xFF); /* fzgx-allow: A2 sound command code */
            }
            lbl_1_bss_6F1E4[arg2].flags |= 8;
        }
        v0 = lbl_1_bss_6F2C8[arg2];
        if ((v0 & 0x2) == 0 || ((arg1 & 0x80) != 0 && (v0 & 0x80) == 0) || ((arg1 & 0x800) != 0 && (v0 & 0x800) == 0)) {
            if ((lbl_1_bss_6F1E4[arg2].flags & 0x8) != 0) {
                if (lbl_1_bss_6EAC6 != 0) {
                    fn_80063094(6, (s32)((void *)0xA6000000), 0); /* fzgx-allow: A2 sound command code */
                }
                if (lbl_1_bss_6EAC6 != 0) {
                    fn_80063094(6, (s32)((void *)0xA5100000), 0); /* fzgx-allow: A2 sound command code */
                }
                lbl_1_bss_6F1E4[arg2].flags &= ~8;
            }
        }
    }
#if VERSION != VERSION_JPN
    v19 = (arg1 & 0x80);
    if (v19 != 0) {
        return;
    }
#endif
    FN_1_A4268_COUNT(v23, v14);
    if (v23 != 0) {
        v40 = 127.0f * lbl_1_bss_6F3A4[(u32)arg0];
        loc_8 = __OSf32tou8(v40);
        v27 = lbl_1_bss_6F1E4[arg2].vol;
        if (v27 < loc_8) {
            v27++;
        } else if (v27 > loc_8) {
            v27--;
        }
        lbl_1_bss_6F1E4[arg2].vol = (v27 > 127) ? 127 : v27;
        if (lbl_1_bss_6F234[arg2] == 0) {
            fn_80067344(1, 16, 0xB0270000, lbl_1_bss_6F1E4[arg2].unk_2);
            if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 45) {
                fn_80067898(0xA9092900);
            }
        }
        lbl_1_bss_6F234[arg2] = v23;
    } else {
        v30 = (lbl_1_bss_6F1E4[arg2].vol = 0);
        if (v30 > 0) {
            v30--;
        }
        lbl_1_bss_6F1E4[arg2].vol = v30;
    }
    if (v13 == 0) {
        return;
    }
    if (v23 != 0) {
        v0 = (arg3 & 0xFF) + 50;
        arg3 = ((v0 < 1) ? 1 : ((v0 > 127) ? 127 : v0)) & 0xFF;
                if (
#if VERSION == VERSION_JPN
            (arg1 & 0x80) != 0
#else
            v19 != 0
#endif
            && (lbl_1_bss_6F1E4[arg2].flags & 0x10) != 0) {
            if (lbl_1_bss_6EAC6 != 0) {
                fn_80063094(7, (s32)((void *)0xA6000000), 0); /* fzgx-allow: A2 sound command code */
            }
            if (lbl_1_bss_6EAC6 != 0) {
                fn_80063094(7, (s32)((void *)0xA5100000), 0); /* fzgx-allow: A2 sound command code */
            }
            lbl_1_bss_6F1E4[arg2].flags &= ~16;
            return;
        }
        v27 = lbl_1_bss_6F1E4[arg2].vol;
        if (lbl_1_bss_6EAC6 != 0) {
            fn_80063094(7, (s32)((void *)0xA6000000), v27); /* fzgx-allow: A2 sound command code */
        }
        if (lbl_1_bss_6EAC6 != 0) {
            fn_80063094(7, (s32)((void *)0xA5100000), arg3); /* fzgx-allow: A2 sound command code */
        }
        lbl_1_bss_6F1E4[arg2].flags |= 16;
    } else if ((lbl_1_bss_6F1E4[arg2].flags & 0x10) != 0) {
        if (lbl_1_bss_6EAC6 != 0) {
            fn_80063094(7, (s32)((void *)0xA6000000), 0); /* fzgx-allow: A2 sound command code */
        }
        if (lbl_1_bss_6EAC6 != 0) {
            fn_80063094(7, (s32)((void *)0xA5100000), 0); /* fzgx-allow: A2 sound command code */
        }
        lbl_1_bss_6F1E4[arg2].flags &= ~16;
    }
}

static inline f32 fn_1_A47F4_CLAMP(f32 x, f32 lo, f32 hi) {
    if (x < lo) {
        return lo;
    }
    if (x > hi) {
        return hi;
    }
    return x;
}


void fn_1_A47F4(s32 index, u8 vol, u32 player, s8 *pitch, s8 *fine) {
    s32 closer;
    s32 faster;
    u8 id;
    s32 mode;
    s32 state;
    f32 speed;
    f32 bend;
    f32 scale;
    f32 d0;
    f32 d1;
    f32 base;
    f32 dist;
    f32 rel;
    Vec3 pos;
    Vec3 next;
    Vec3 cam;
    Vec3 eye;

    id = lbl_1_bss_6F1E4[index].id;
    fn_1_862D4( (void *)(u8)(id), (SndVec *)(Vec3 *)(&pos));
    fn_1_8658C(id, &next);
    speed = fn_1_8652C( (void *)(u8)(id));
    fn_1_681C(player, (u32 *)(Vec3 *)(&cam));
    fn_1_6898(player, (u32 *)(Vec3 *)(&eye));

    dist = 216.0 * lbl_8006D0B4(mathutil_vec_distance_sq(&cam, &eye));
    d1 = mathutil_vec_distance_sq(&next, &eye);
    d0 = mathutil_vec_distance_sq(&pos, &cam);
    if (d0 <= d1) {
        closer = 1;
    } else {
        closer = 0;
    }
    if (dist > speed) {
        faster = 1;
    } else {
        faster = 0;
    }
    base = 1.7322835f * __OSu8tof32(&vol);
    base = 220.0f + base;
    rel = dist - speed;
    if (speed >= 1025.0f) {
        speed = 1025.0f;
    }
    if (dist >= 925.0f) {
        dist = 925.0f;
    }
    speed = 1225.0f - speed;
    dist = 1225.0f - dist;

    mode = camera_get_mode();
    state = camera_get_state();
    if (mode == id && (s8)state != 9) {
        scale = 1.0f;
    } else if (faster) {
        scale = 1.0f;
    } else {
        rel = PPC_FABS(rel);
        if (rel > 50.0f) {
            scale = 50.0f / rel;
        } else {
            scale = 1.0f;
        }
    }
    bend = base * (dist / (speed * scale));
    bend = (bend - base) / 1.0594631;
    bend = 0.01f * bend;
    bend = fn_1_A47F4_CLAMP(bend, -3.0f, 32.0f);
    if (closer | (lbl_1_bss_6F1E4[index].flags & 1)) {
        lbl_1_bss_6F1E4[index].pitch = bend;
    } else {
        bend = lbl_1_bss_6F1E4[index].pitch;
        bend -= 1.0f;
        bend = fn_1_A47F4_CLAMP(bend, -3.0f, 32.0f);
        lbl_1_bss_6F1E4[index].pitch = bend;
    }
    *pitch = __OSf32tos8(bend);
    bend = (bend - __OSs8tof32(pitch)) / 0.015625f;
    *fine = __OSf32tos8(bend);
    *pitch = (*pitch < -3) ? -3 : ((*pitch > 32) ? 32 : *pitch);
    *fine = (*fine < -64) ? -64 : ((*fine > 63) ? 63 : *fine);
}

typedef struct {
    u8 pad[0x10C];
    s32 field_10C;
    s32 field_110;
} FnA4BC8State;

void fn_1_A4BC8(u32 arg0, u8 arg1, FnA4BC8State *state) {
    u32 flags;

    flags = fn_1_864E8(arg0);
    fn_1_86254(arg0);

    if (!(flags & 0x00010880)) {
        if (state->field_10C && state->field_110 &&
            !(lbl_1_bss_6F1D8) && lbl_1_bss_6F1DC <= 0x2D) {
            fn_80067898(0xA9061800);
        }

        if ((flags & 0x00040000) &&
            !(lbl_1_bss_6F1D8) && lbl_1_bss_6F1DC <= 0x2D) {
            fn_80067898(0xA9092000);
        }
    }
}

void fn_1_A4C9C(s32 index, u8 value) {
    s32 mode;

    mode = camera_get_mode();
    if (value == lbl_1_bss_6F2D8[index * 2]) {
        return;
    }

    fn_80067344(1, 2, 0xB0270000, 0x7F);

    switch (value) {
    case 2:
        fn_1_A5470(mode);
        lbl_1_bss_6F2D8[index * 2] = value;
        break;
    case 1:
        lbl_1_bss_6F2D8[index * 2] = value;
        break;
    case 3:
        if ((fn_1_3F13C() & 0xFF) == 2 && fn_1_EB0B0() != 0) {
            if (fn_1_F1B94() == 1) {
                if (lbl_1_bss_6F1DC <= 0x2D) {
                    fn_80067898(0xA9064E00);
                }
                lbl_1_bss_6F2D8[index * 2] = value;
            } else if (fn_1_F1B94() == 3) {
                if (lbl_1_bss_6F1DC <= 0x2D) {
                    fn_80067898(0xA9064F00);
                }
                lbl_1_bss_6F2D8[index * 2] = value;
            }
        } else {
            if (lbl_1_bss_6F1DC <= 0x2D) {
                fn_80067898(0xA9062200);
            }
            lbl_1_bss_6F2D8[index * 2] = value;
        }
        break;
    }
}

void fn_1_A4DF4(void) {
    u32 v0;
    u32 v1;
    u32 v2;
    u32 v3;
    u32 v4;
    u32 v5;
    if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 45) {
    v0 = 0xA9090000;
    v0 += 4608;
    fn_80067898(v0);
    }
    if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 45) {
    v1 = 0xA9090000;
    v1 += 5632;
    fn_80067898(v1);
    }
    if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 45) {
    v2 = 0xA9090000;
    v2 += 7168;
    fn_80067898(v2);
    }
    if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 45) {
    v3 = 0xA9090000;
    v3 += 9216;
    fn_80067898(v3);
    }
    if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 45) {
    v4 = 0xA9090000;
    v4 += 11776;
    fn_80067898(v4);
    }
    if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 45) {
    v5 = 0xA9090000;
    v5 += 3328;
    fn_80067898(v5);
    }
}

void fn_1_A4F18(s32 value) {
    if (lbl_1_bss_6F238 != (u8)value) {
        fn_80067344(1, 0x10, 0xB0270000, 0x7F);

        switch ((u8)value) {
        case 3:
            if (!lbl_1_bss_6F1D8 && lbl_1_bss_6F1DC <= 0x2D) {
                fn_80067898(0xA9091A00);
            }
            if (!lbl_1_bss_6F1D8 && lbl_1_bss_6F1DC <= 0x2D) {
                fn_80067898(0xA9060000);
            }
            break;
        case 2:
            if (!lbl_1_bss_6F1D8 && lbl_1_bss_6F1DC <= 0x2D) {
                fn_80067898(0xA9091A00);
            }
            if (!lbl_1_bss_6F1D8 && lbl_1_bss_6F1DC <= 0x2D) {
                fn_80067898(0xA9060100);
            }
            break;
        case 1:
            if (!lbl_1_bss_6F1D8 && lbl_1_bss_6F1DC <= 0x2D) {
                fn_80067898(0xA9091A00);
            }
            if (!lbl_1_bss_6F1D8 && lbl_1_bss_6F1DC <= 0x2D) {
                fn_80067898(0xA9060200);
            }
            break;
        case 0:
            if (!lbl_1_bss_6F1D8 && lbl_1_bss_6F1DC <= 0x2D) {
                fn_80067898(0xA9091A00);
            }
            if (!lbl_1_bss_6F1D8 && lbl_1_bss_6F1DC <= 0x2D) {
                fn_80067898(0xA9060300);
            }
            break;
        }
    }

    lbl_1_bss_6F238 = value;
}

const u32 lbl_1_rodata_45D0[] __attribute__((aligned(8))) = {
    0xA9130F00U, 0xA9141A00U, 0xA9131000U, 0xA9141100U, 0xA9130100U, 0xA9140200U, 0xA9131100U, 0xA9141300U, 0xA9130300U, 0xA9140F00U, 0xA9130200U, 0xA9140300U, 0xA9130000U, 0xA9140000U, 0xA9131200U, 0xA9141400U, 0xA9131300U, 0xA9141600U, 0xA9131400U, 0xA9141D00U, 0xA9131500U, 0xA9142400U, 0xA9131600U, 0xA9141C00U, 0xA9131700U, 0xA9141E00U, 0xA9131800U, 0xA9142600U, 0xA9131900U, 0xA9141700U, 0xA9131A00U, 0xA9142700U, 0xA9131B00U, 0xA9141000U, 0xA9131C00U, 0xA9141800U, 0xA9131D00U, 0xA9142300U, 0xA9131E00U, 0xA9141F00U, 0xA9131F00U, 0xA9142000U, 0xA9132000U, 0xA9141900U, 0xA9132100U, 0xA9141B00U, 0xA9132200U, 0xA9142500U, 0xA9132300U, 0xA9140100U, 0xA9132400U, 0xA9141200U, 0xA9132500U, 0xA9142200U, 0xA9132600U, 0xA9142100U, 0xA9132700U, 0xA9141500U, 0xA9132800U, 0xA9142800U, 0xA9130E00U, 0xA9140E00U, 0xA9130D00U, 0xA9140A00U, 0xA9130700U, 0xA9140800U, 0xA9130900U, 0xA9140900U, 0xA9130B00U, 0xA9140B00U, 0xA9130800U, 0xA9140700U, 0xA9130500U, 0xA9140500U, 0xA9130A00U, 0xA9140D00U, 0xA9130C00U, 0xA9140C00U, 0xA9130600U, 0xA9140600U, 0xA9130400U, 0xA9140400U
};
void fn_1_A50C8(s32 index) {
    u32 value;

    if (index > 0x28) {
        value = 0xA9100700;
    } else {
        value = lbl_1_rodata_45D0[index * 2];
    }

    fn_80067344(SOUND_CH(2), 0xF, 0xB0270000, 0x7F);

    if (!lbl_1_bss_6F1D8 && lbl_1_bss_6F1DC <= 0x2D) {
        fn_80067898(value);
    }
}

void fn_1_A514C(s32 index) {
    u32 value;

    if (index <= 0x28) {
        value = lbl_1_rodata_45D0[index * 2 + 1];
        fn_80067344(SOUND_CH(2), 0xf, 0xb0270000, 0x7f);
        if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 0x2d) {
            fn_80067898(value);
        }
    }
}

const u32 lbl_1_rodata_4718[] __attribute__((aligned(8))) = {
    0xA9020000U, 0xA9020200U, 0xA9020500U, 0xA9020700U, 0xA9020A00U, 0xA9020800U
};
void fn_1_A51C8(s16 index) {
    u32 value;

    if (index <= 6) {
        value = lbl_1_rodata_4718[index];
        fn_80067344(SOUND_CH(2), 0xF, 0xB0270000, 0x7F);

        if (!lbl_1_bss_6F1D8 && lbl_1_bss_6F1DC <= 0x2D) {
            fn_80067898(value);
        }
    }
}

const u32 lbl_1_rodata_4730[] __attribute__((aligned(8))) = {
    0xA9062300U, 0xA9062400U, 0xA9062500U, 0xA9062600U, 0xA9062700U, 0xA9062800U, 0xA9062900U, 0xA9062A00U, 0xA9062B00U, 0xA9062C00U, 0xA9062D00U, 0xA9062E00U, 0xA9062F00U, 0xA9063000U, 0xA9063100U, 0xA9063200U, 0xA9063300U, 0xA9063400U, 0xA9063500U, 0xA9063600U, 0xA9063700U, 0xA9063800U, 0xA9063900U, 0xA9063A00U, 0xA9063B00U, 0xA9063C00U, 0xA9063D00U, 0xA9063E00U, 0xA9063F00U, 0xA9064000U
};
void fn_1_A5244(u8 index) {
    u32 value;

    if (index <= 0x1D) {
        value = lbl_1_rodata_4730[index];
        fn_80067344(1, 2, 0xB0270000, 0x7F);

        if (lbl_1_bss_6F1DC <= 0x2D) {
            fn_80067898(value);
        }
    }
}

const u32 lbl_1_rodata_47A8[] __attribute__((aligned(8))) = {
    0xA9070100U, 0xA9070200U, 0xA9070300U, 0xA9070400U, 0xA9070500U, 0xA9070600U, 0xA9070700U, 0xA9070800U, 0xA9070900U, 0xA9070A00U, 0xA9070B00U, 0xA9070C00U, 0xA9070D00U, 0xA9070E00U, 0xA9070F00U, 0xA9071000U, 0xA9071100U, 0xA9071200U, 0xA9071300U, 0xA9071400U, 0xA9071500U, 0xA9071600U, 0xA9071700U, 0xA9071800U, 0xA9071900U, 0xA9071A00U, 0xA9071B00U, 0xA9071C00U, 0xA9071D00U, 0xA9071E00U
};
void fn_1_A52B0(s32 index) {
    u32 value;

    if ((u8)index > 0x1E) {
        return;
    }

    value = lbl_1_rodata_47A8[(u8)index - 1];

    fn_80067344(1, 0xF, 0xB0270000, 0x7F);

    if (!lbl_1_bss_6F1D8 && lbl_1_bss_6F1DC <= 0x2D) {
        fn_80067898(value);
    }
}

void fn_1_A5330(u8 value, s16 index) {
    lbl_1_bss_6F41C[index] = value;
}

void fn_1_A5344(u8 value, s16 index) {
    s32 i;

    if (lbl_1_bss_6F41C[index] > value) {
        for (i = 0; i < (lbl_1_bss_6F41C[index] - value); i++) {
            if ((value - i) % 10 == 0 && lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 0x2d) {
                fn_80067898(0xa9010300);
            }
        }
    } else if (lbl_1_bss_6F41C[index] < value) {
        for (i = 0; i < (value - lbl_1_bss_6F41C[index]); i++) {
            if ((value - i) % 10 == 0 && lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 0x2d) {
                fn_80067898(0xa9010300);
            }
        }
    }

    lbl_1_bss_6F41C[index] = value;
}

// Starts the requested sound and suppresses playback when the channel limit is reached.
const u32 lbl_1_rodata_4820[41] __attribute__((aligned(8))) = {
    0xA9091E00U, 0xA9091F00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091F00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091F00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091F00U, 0xA9091F00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U
};
void fn_1_A5470(s32 value) {
    s32 sound_id;
    u32 sound_resource;

    if (value == -1) {
        return;
    }

    sound_id = (s8)value;
    sound_id = fn_1_86690(sound_id);
    sound_resource = lbl_1_rodata_4820[(s8)sound_id];

    fn_80067344(1, 0x10, 0xB0270000, 0x7F);
    if (sound_resource != 0 && lbl_1_bss_6F1D8 == 0 &&
        lbl_1_bss_6F1DC <= 0x2D) {
        fn_80067898(sound_resource);
    }
}

void fn_1_A54FC(void) {
    if ((lbl_1_bss_6F23C & 1) == 0
#if VERSION != VERSION_JPN
        || lbl_1_bss_6F1D8 != 0
#endif
        ) {
        return;
    }

    lbl_1_bss_6F318++;
    if (lbl_1_bss_6F318 == 0x78) {
        if (lbl_1_bss_6F1D8 == 0 &&
            lbl_1_bss_6F1DC <= 0x2d) {
            fn_80067898(0xA9065100);
        }
        lbl_1_bss_6F23C &= ~1;
        lbl_1_bss_6F318 = 0;
    }
}

// fn_1_A5590: empty in retail (single blr).
void fn_1_A5590(void) {
}

/* begin game/main_rel/car_test_types.h (deltawave784/fzgx@13b0aeca (CC0)) */
#ifndef GAME_MAIN_REL_CAR_TEST_TYPES_H
#define GAME_MAIN_REL_CAR_TEST_TYPES_H

// Types (and the externs that name them) of car_test.c, hoisted out of its prologue so that
// a block can compile standalone and under the prologue. Hand-owned (librarian).









typedef struct {
    u32 flags;
    u8 pad_4[0x5];
    u8 count;
    u8 pad_A[0x14AE];
    f64 pad_14B8;
} CarTestInfo;



#endif  // GAME_MAIN_REL_CAR_TEST_TYPES_H

/* end game/main_rel/car_test_types.h */



static inline f32 clamp_value(f32 x, f32 hi, f32 lo)
{
    if (x < lo) {
        return lo;
    }
    if (x > hi) {
        return hi;
    }
    return x;
}

static inline f32 fn_1_A5594_level(f32 d, f32 range)
{
    f32 one = 1.0f;
    return clamp_value(one - d / range, one, 0.0f);
}
void fn_1_A5594(u32 arg0, Fn183D28Vec3 *pos)
{
    Fn183D28Vec3 rel;
    f32 listener[3];
    s16 dist;
    s16 angle;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 distance;
    f32 scaled;
    f32 t;
    u8 vol;
    s8 raw;
    s8 pan;

    fn_1_681C((u8)fn_1_5910(), (u32 *)listener);
    dx = listener[0];
    dx = dx - pos->x;
    dy = listener[1] - pos->y;
    dz = listener[2] - pos->z;
    distance = dx * dx;
    distance += dy * dy;
    distance += dz * dz;
    if (distance > 250000.0f) {
        return;
    }
    lbl_8006DCA4();
    lbl_8006E1B0(pos, &rel);
    fn_8006EF10(&rel, &dist, &angle);
    t = fn_1_A5594_level(distance, 250000.0f);
    /* retail: OSFastCast __OSf32tou8 (psq_st ..., 1, qr2; lbz) */
    scaled = 127.0f * t;
    vol = __OSf32tou8(scaled);
    if (PPC_ABS(angle) < 0x4000) {
        raw = 0.00389999989f * -angle;
    } else if (angle > 0) {
        raw = 0.00389999989f * -(0x8000 - angle);
    } else {
        raw = 0.00389999989f * -(-0x8000 - angle);
    }
    pan = raw < -64 ? -64 : (raw > 63 ? 63 : raw);
    if (OSGetSoundMode() == 0) {
        pan = 0;
    }
    fn_80067344(1, 16, 0xB0270000, vol);
    fn_80067344(1, 16, 0xB02A0000, pan);
    if (lbl_1_bss_6F1D8 == 0 && lbl_1_bss_6F1DC <= 45) {
        fn_80067898(arg0);
    }
    fn_80067344(1, 16, 0xB02A0000, 0);
}

u8 fn_1_A5848(void) {
    return lbl_1_bss_6F1E0;
}

void fn_1_A5858(u8 value) {
    lbl_1_bss_6F1E0 = value;
}

void fn_1_A5864(void) {
    if (lbl_1_bss_6EAD0.unk_0 != 0) {
        if (lbl_1_bss_6EAD0.unk_0->unk_0 != 0 &&
            ADXT_GetStat( (ADXTHandle *)(u32)(lbl_1_bss_6EAD0.unk_0->unk_0)) == 3) {
            if (ADXT_GetStatPause( (ADXTHandle *)(u32)(lbl_1_bss_6EAD0.unk_0->unk_0)) == 0) {
                ADXT_Pause( (ADXTHandle *)(u32)(lbl_1_bss_6EAD0.unk_0->unk_0), 1);
            }
        }

        if (lbl_1_bss_6EAD0.unk_0->unk_4 != 0 &&
            ADXT_GetStat( (ADXTHandle *)(u32)(lbl_1_bss_6EAD0.unk_0->unk_4)) == 3) {
            if (ADXT_GetStatPause( (ADXTHandle *)(u32)(lbl_1_bss_6EAD0.unk_0->unk_4)) == 0) {
                ADXT_Pause( (ADXTHandle *)(u32)(lbl_1_bss_6EAD0.unk_0->unk_4), 1);
            }
        }

        if (fn_1_3FC38() != 0) {
            if (lbl_1_bss_6EAC6 != 0) {
                fn_800674FC(0x10, 0xA0000300, 0);
            }
            if (lbl_1_bss_6EAC6 != 0) {
                fn_800674FC(0x10, 0xA0000400, 0);
            }
            if (lbl_1_bss_6EAC6 != 0) {
                fn_800674FC(0, 0xA0020000, 0);
            }
        }
    }
}

// Updates active sound handles and emits the sound-system notification when enabled.
void fn_1_A59AC(void) {
    u8 *sound = (u8 *)&lbl_1_bss_6EA98;

    if (*(u32 *)(sound + 0x38) != 0) {
        if (*(u32 *)(*(u32 *)(sound + 0x38)) != 0 &&
            ADXT_GetStat( (ADXTHandle *)(u32)(*(u32 *)(*(u32 *)(sound + 0x38)))) == 3 &&
            ADXT_GetStatPause( (ADXTHandle *)(u32)(*(u32 *)(*(u32 *)(sound + 0x38)))) != 0) {
            ADXT_Pause( (ADXTHandle *)(u32)(*(u32 *)(*(u32 *)(sound + 0x38))), 0);
        }

        if (fn_1_3FC38() == 0 || *(sound + 0x749) == 0) {
            if (*(u32 *)(*(u32 *)(sound + 0x38) + 4) != 0 &&
                ADXT_GetStat( (ADXTHandle *)(u32)(*(u32 *)(*(u32 *)(sound + 0x38) + 4))) == 3 &&
                ADXT_GetStatPause( (ADXTHandle *)(u32)(*(u32 *)(*(u32 *)(sound + 0x38) + 4))) != 0) {
                ADXT_Pause( (ADXTHandle *)(u32)(*(u32 *)(*(u32 *)(sound + 0x38) + 4)), 0);
            }
        }

        if (fn_1_3FC38() != 0 && *(sound + 0x2e) != 0) {
            fn_800674FC(0, 0xA0030000, 0);
        }
    }
}

typedef struct Fn1A5AA0Section {
    u8 pad_0[0x20];
    u32 unk20;
    u8 pad_24[0x10];
    void (*unk34)(void);
    u8 pad_38[0x10];
    u32 unk48;
} Fn1A5AA0Section;

typedef struct Fn1A5AA0Object {
    void *unk0;
    void *unk4;
} Fn1A5AA0Object;

void fn_1_A5AA0(const char *arg0, Fn1A5AA0Object *arg1) {
    u8 *p = (u8 *)&lbl_1_data_33FF0;
    u32 buf[18];
    u32 count;
    s32 flag;
    u32 avail;
    u32 link;
    Fn1A5AA0Section *s;
    u32 sz;
    void *b;

    if ((s32)lbl_1_bss_6F5C0 >= 10) {
        OSReport((const char *)(p + 0x148), arg0);
        OSPanic((const char *)(p + 0x150), 0x3b, (const char *)(p + 0x160));
    }

    count = lbl_1_bss_6F5C0;
    lbl_1_bss_6F5C0 = count + 1;
    *(u32 *)((u8 *)&lbl_1_bss_6F5C4 + (count << 2)) = (u32)arg1;
    arg1->unk0 = 0;
    arg1->unk4 = 0;

    if (fn_80006B70(arg0, buf) != 0) {
        avail = ((u32)fn_80006DE8(buf) + 0x1f) & ~0x1f;
        flag = avail;
        arg1->unk0 = (void *)fn_1_45D0(((u8 *)lbl_801A6410), avail, (const char *)(p + 0x150), 0x48);
        flag = fn_80006D1C(buf, (u32)arg1->unk0, flag, 0);
        fn_80006CE4(buf);

        if (flag != 0) {
            s = (Fn1A5AA0Section *)arg1->unk0;
            link = ((((0x1f) + ((u32)s)) + s->unk48)) & ~0x1f;
            sz = (link + s->unk20) - (u32)s;

            if (sz > avail) {
                flag = ((s32)fn_80009CD4(s, sz, (const char *)(p + 0x150), 0x55));
                if (flag == 0) {
                    b = (void *)fn_1_45D0(((u8 *)lbl_801A6410), ((Fn1A5AA0Section *)arg1->unk0)->unk20, (const char *)(p + 0x150), 0x58);
                    arg1->unk4 = b;
                    link = (u32)b;
                }
            }

            if (flag != 0) {
                OSLinkFixed(arg1->unk0, (void *)link);
            } else {
                OSLink(arg1->unk0, (void *)link);
            }

            ((Fn1A5AA0Section *)arg1->unk0)->unk34();
        } else {
            OSReport((const char *)(p + 0x148), arg0);
            OSPanic((const char *)(p + 0x150), 0x64, (const char *)(p + 0x17c));
        }
    } else {
        OSReport((const char *)(p + 0x148), arg0);
        OSPanic((const char *)(p + 0x150), 0x69, (const char *)(p + 0x190));
    }
}
