#include "types.h"
#include "game/pad_state.h"
#include "game/game_main.h"
#include "game/sound_streams.h"
#include "rel/main_rel/camera_view.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "dolphin/os/OSError.h"
#include "rel/main_rel/heap.h"
#include "ppc_intrinsics.h"
#include "dolphin/types.h"
#include "msl/math.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/sound.h"
#include "dolphin/hw_regs.h"
#include "dolphin/os/OSTime.h"
#include "dolphin/dvd.h"
#include "dol/avfile.h"
#include "dolphin/ax.h"
#include "rel/main_rel/ptclput.h"
#include "sofdec/sj.h"
#include "dolphin/os/OSFastCast.h"
#include "game/vec3.h"
#include "mathutil_vec_distance_sq.h"
#include "rel/main_rel/car_test.h"
#include "game/main_rel/car_types.h"
#include "version.h"

/* Sound bank passed to the bank calls: GFZP01 uses bank 1 where the other releases use 2 or 3. */
#if VERSION == VERSION_PAL
#define SOUND_BANK(usa) 1
#else
#define SOUND_BANK(usa) (usa)
#endif

/* Sound banks the reset code walks (sound_bank_fade_steps and the channel setup): GFZP01 has two, the other releases four. */
#if VERSION == VERSION_PAL
#define SOUND_BANKS 2
#else
#define SOUND_BANKS 4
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
    s8 hit_count;
    s8 idle_frames;
} SoundPair;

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
    s16 cleared_46;
    s32 maximum_decode_samples;
    s32 loop_count;
    s32 loop_end_padding;
    s32 cleared_54;
    s32 cleared_58;
    s32 cleared_5C;
    s16 error_code;
    u8 reserved_62[2];
    s32 cleared_64;
    s16 cleared_68;
    s16 cleared_6A;
    s8 stream_loop_enabled;
    s8 auto_recover;
    u8 reserved_6E[2];
    s8 suppress_playback;
    s8 play_start_ready;
    s8 paused;
    u8 reserved_73;
    ADX_AMP *amp;
    SJ *amp_input[2];
    SJ *amp_output[2];
    s32 time_offset;
    s32 eos_sector;
    s32 trap_num_samples;
    LSCObject *linked_stream_controller;
    s8 link_enabled;
    u8 reserved_99[3];
    u32 playback_time;
    s32 playback_start_vsync;
    s32 linked_decoded_samples;
    s8 pending_stream_start;
    u8 reserved_A9[3];
    u8 *filename_buffer;
    const char *pending_filename;
    void *pending_directory;
    s32 pending_offset_sectors;
    s32 pending_file_sectors;
} ADXTHandle;

typedef struct {
    u8 before_parts[0x3A0];
    void *parts;
} SoundObject;

typedef struct SoundCar {
    u8 pad_0[0x4B0];
    s16 slide_roll_angle;
} SoundCar;

typedef struct {
    f32 x, y, z;
} SndVec;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} TfVec3;

extern u32 OSGetSoundMode(void);
extern int alloc_get_system_heap(void);
extern u32 ARAlloc(u32 value);
extern u32 AXInit(void);
extern void MIXInit(void);
extern struct ADXTHandle *ADXT_Create(s32, void *, s32);
extern void ADXM_SetupThrd(void *params);
extern void ADXGC_SetupDvdFs(u32 *p);
extern s32 SndInit();
extern void AIInit(u8 *stack);
extern void alloc_switch_to_system_heap(void);
extern void *sound_axfx_alloc(u32 size);
extern void sound_axfx_free(void *ptr);
extern void sound_adx_error_callback(void);
extern void sound_snd_error_callback(void);
extern void sound_ax_frame_callback(void);
extern void sound_command_callback(void);
extern void sound_send_system_command(u32 bank, u32 command, s32 command_value);
extern void AXClearUnreadBytes(void);
extern void AXRegisterCallback(void (*callback)(void));
extern void AXInitProfile(uintptr_t buffer, u32 count);
extern void AXFXSetHooks(void *(*alloc)(u32), void (*free)(void *));
extern void AXARTInit(void);
extern void ADXT_Init(void);
extern void ADXT_SetOutputMono();
extern void ADXT_EntryErrFunc(void (*callback)(void *object, const char *message), void *object);
extern void SndSetFxHeap();
extern void SndSetErrorCallback(void (*callback)(s32, u32));
extern void SndSetCommandCallback(void (*callback)(u32, u32));
extern void SndUpdate(void);
extern void AXARTServiceSounds(void);
extern void MIXUpdateSettings(void);
extern u32 ARInit(u32 *stack_index_addr, u32 num_entries);
extern void ARQInit(void);
extern void sound_send_track_command(s32, u32, s32);
extern void sound_scene_begin(void);
extern s32 SndSendCommand(u32 value);
extern s32 SndSendSystemCommand(u16 id, u32 command, s16 value);
extern s32 SndSendControlChange(u32 bank, u32 part, u32 command, u32 setting);
extern void sound_play_course_out_se(s32 value);
extern u32 game_get_race_mode(void);
extern u32 ghost_get_count(void);
extern s32 ghost_get_result(void);
extern s8 car_get_kind(s8 index);
extern s32 ADXT_GetStat(ADXTHandle *adxt);
extern s32 ADXT_GetStatPause(ADXTHandle *object);
extern void ADXT_Pause(ADXTHandle *handle, s32 paused);
#ifdef __MWERKS__
extern int game_is_initialized(void);
#else
extern u8 game_is_initialized(void);
#endif
extern s32 SndSendTrackCommand(s32 track, s32 command, s32 setting);
extern s32 SndFreeBank(u32 bankIndex);
extern void sound_stream_fade_update(void);
extern u32 game_is_pause_flag_set(void);
extern void ADXM_ExecMain(void);
extern u32 AXGetProfile(void);
extern void sound_system_restart(void);
extern void alloc_restore_heap(void);
extern u32 SndExit(void);
#if VERSION == VERSION_PAL
extern void SndSetAreaSizes(s32 *a, s32 *b);
extern void SndLoadBankAndWaves(void *tbl, void *bin, u32 n);
extern void SndAttachBank(u32 n);
extern s32 sound_bank_area_sizes[16];
extern s32 sound_wave_area_sizes[16];
#endif
extern u32 ARFree(u32 *length);
extern void ADXT_SetOutVol(ADXTHandle *adxt, s32 volume);
extern void ADXT_Stop(ADXTHandle *handle);
extern s32 reset_is_requested(void);
extern void ADXT_Destroy(ADXTHandle *adxt);
extern void ADXT_Finish(void);
extern void ADXM_ShutdownThrd(void);
extern void AXARTQuit(void);
extern void MIXQuit(void);
extern void AXQuit(void);
extern void sound_load_mode_bank(void);
extern u32 rel_loaded_count;
extern void *rel_loaded_modules[11];
extern s32 game_is_sound_enabled();
extern void sound_update_car_landing_se(void);
extern void sound_update_car_pit_and_brake_sounds(void);
extern u32 car_get_flags(s32 index);
extern void sound_update_retire_se(void);
extern void sound_update_noop(void);
extern void sound_update_final_lap_bgm(void);
extern void sound_unload_mode_bank(void);
extern BOOL DVDOpen(const char *fileName, DVDFileInfo *fileInfo);
extern s32 DVDClose();
extern s32 SndSendFxCommand(s32 command, u32 fx_word);
extern s32 disc_read_sync(DVDFileInfo *fileInfo, void *buffer, s32 length, s32 offset);
extern u32 SndLoadBank(void *, u32);
extern s32 replay_is_playing(void);
extern void ADXT_StartFname(void *, const char *);
#ifdef __MWERKS__
extern SoundObject *car_find_data_by_kind(s8 id);
#else
extern SoundObject *car_find_data_by_kind(s32 id);
#endif
extern s16 game_get_submode(void);
extern void game_get_race_state(RaceState *);
extern u32 game_get_player_count(void);
extern u32 car_get_surface_flags(int index);
extern f32 car_get_speed(s32 index);
extern void parts_get_info(s16 part, void *out);
extern void *car_get_body(s32 index);
extern void sound_stop_car_loop_sounds(void);
extern s32 SndGetBankVolume(u32 bankIndex, s32 command);
extern s32 ADXT_GetOutVol(ADXTHandle *adxt);
extern u32 car_get_flags2(u32 index);
extern void car_get_pos(s32 index, SndVec *out);
extern void mathutil_vec_to_pitch_yaw(void *vec, s16 *pitch, s16 *yaw);
extern f32 mathutil_sin(s32);
extern void car_get_prev_pos(int index, Vec3 *out);
extern void camera_get_view_prev_pos(u8 index, u32 *output);
extern s32 camera_get_mode(void);
extern long OSResizeAllocFileLine(void *ptr, u32 size, const char *file, int line);
extern void OSLink(void *, void *);
extern void OSLinkFixed(void *, void *);

#include "game/sound_slot.h"




#if VERSION == VERSION_PAL
/* GFZP01 only: link-play state and event names, the first objects of the TU's .data. */
const char *sound_link_state_names[45] = {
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
const char *sound_replay_event_names[8] = {
    "OVERTAKE",
    "JUMP",
    "ENEMYHIT",
    "WALLHIT",
    "SIDEBYSIDE",
    "START",
    "GOAL",
    "LAP",
};
#endif
char sound_str_adv_ac_path[24] = "/snd/adx_bgm/adv_ac.adx";

const char *sound_track_paths[0x61] = {
    sound_str_adv_ac_path,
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

s16 sound_track_volumes[0x62] = {
    -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -75, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -40, -80, -80, -80, -80, -65, -65, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -84, -80, 0, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, -80, 0
};

u8 *sound_voice_paths[947] = {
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

char sound_str_pack_bin_path_0[25] = "/snd/normal_se/PACK0.bin";

char sound_str_pack_bin_path_1[25] = "/snd/normal_se/PACK1.bin";

char sound_str_pack_bin_path_2[25] = "/snd/normal_se/PACK2.bin";
char sound_str_pack_bin_path_3[25] = "/snd/normal_se/PACK3.bin";
SoundPackPaths sound_pack_bin_paths = {
    sound_str_pack_bin_path_0,
    sound_str_pack_bin_path_1,
    sound_str_pack_bin_path_2,
    sound_str_pack_bin_path_3
};
#if VERSION == VERSION_PAL
/* GFZP01 only: one table-file path per language pack and two 0x40-byte settings blocks. */
char sound_str_pack_tbl_path_0[25] = "/snd/normal_se/PACK0.tbl";
char sound_str_pack_tbl_path_1[25] = "/snd/normal_se/PACK1.tbl";
char sound_str_pack_tbl_path_2[25] = "/snd/normal_se/PACK2.tbl";
char sound_str_pack_tbl_path_3[25] = "/snd/normal_se/PACK3.tbl";
SoundPackPaths sound_pack_tbl_paths = {
    sound_str_pack_tbl_path_0,
    sound_str_pack_tbl_path_1,
    sound_str_pack_tbl_path_2,
    sound_str_pack_tbl_path_3
};
s32 sound_bank_area_sizes[16] = {0x10000, 0x10000};
s32 sound_wave_area_sizes[16] = {0x7A140, 0x635F00};
#endif
char sound_str_file[8] = "sound.c";
/* sound.c .bss 6EA98..6F520 in retail order */
u32 sound_cleared_first_word = 0;
u32 sound_saved_heap = 0;
/* volatile: the wait loop's start tick and flag; the flag is cleared by the sound_ax_frame_callback callback (sound_system_restart registers it) */
volatile OSTick sound_callback_wait_tick = 0;
volatile u8 sound_callback_wait_flag = 0; /* fzgx-allow: S2 cleared by the sound_ax_frame_callback callback */
#if VERSION != VERSION_JPN
u8 sound_is_disabled = 0; /* sound-disable flag; the Japanese release has none */
#endif
s8 sound_ax_update_is_enabled = 0;
u32 sound_aram_stack[2];
u8 sound_is_initialized;
u32 sound_fade_flags;
s16 sound_cleared_on_system_init_s16;
f32 sound_bgm_fade_step;
f32 sound_voice_fade_step;
u8 sound_current_track;
u8 sound_cleared_on_system_init_u8;
u8 sound_scene_is_active;
uintptr_t sound_bank_mem;
u32 sound_bank_aram;
SoundStreams *sound_streams;
AXPROFILE sound_ax_profiles[32];
u8 sound_is_paused;
u32 sound_active_voice_count;
u8 sound_command_received;
u8 sound_final_lap_bgm_is_pending;
SoundSlot sound_car_slots[4];
u8 sound_prev_drift_counts[4];
u8 sound_prev_countdown_value;
u8 sound_starter_se_played;
u32 sound_pending_flags;
s8 sound_prev_recharge_car_count;
s8 sound_prev_brake_pad_count;
u8 sound_final_lap_bgm_is_prepared;
u8 sound_bgm_sequence_started;
u8 sound_car_sounds_enabled;
u8 sound_scene_volume_off;
u8 sound_bank_fade_steps[4];
SoundPair sound_wall_hits[30];
SoundPair sound_car_hits[30];
s8 sound_car_slot_count;
u32 sound_prev_car_flags[4];
u8 sound_prev_result_values[0x3C];
u8 sound_cleared_on_race_reset_a;
u8 sound_cleared_on_race_reset_b;
u8 sound_race_bgm_pending;
u8 sound_fail_bgm_pending;
s16 sound_retire_se_timer;
u8 sound_streams_disabled;
s16 sound_stream_target_volumes[2];
f32 sound_bgm_volume;
f32 sound_voice_volume;
u8 sound_fallback_track_index;
s16 sound_prev_roll_angles[30];
SoundPair sound_car_landings[30];
f32 car_drift_amounts[30];
u8 sound_counter_values[0x104];
/* MWCC lays out unreferenced .bss objects in reverse definition order. */
u8 sound_cars_by_distance[36];
f32 sound_car_dists_sq[30];
u8 sound_prev_car_laps[4];

// Initialize the sound resource and register it with the sound system.
void *sound_axfx_alloc(u32 size) {
    uintptr_t result;

    sound_saved_heap = OSSetCurrentHeap(alloc_get_system_heap());
    result = ((uintptr_t)alloc_from_heap(__OSCurrHeap, size, sound_str_file, SOUND_LINE(0x94, 0x92, 185)));
    OSSetCurrentHeap(sound_saved_heap);
    return (void *)result;
}

// Frees to the system heap for the AXFX library.
void sound_axfx_free(void *ptr) {
    sound_saved_heap = OSSetCurrentHeap(alloc_get_system_heap());
    alloc_free_to_heap(__OSCurrHeap, ptr, sound_str_file, SOUND_LINE(0x9c, 0x9a, 193));
    OSSetCurrentHeap(sound_saved_heap);
}

// sound_adx_error_callback: empty in retail (single blr).
void sound_adx_error_callback(void) {
}

// sound_snd_error_callback: empty in retail (single blr). GFZP01 has no such function.
#if VERSION != VERSION_PAL
void sound_snd_error_callback(void) {
}
#endif

void sound_ax_frame_callback(void) {
    if (sound_ax_update_is_enabled) {
        SndUpdate();
        AXARTServiceSounds();
        MIXUpdateSettings();
    }
    sound_callback_wait_flag = 0;
}

void sound_aram_init(void) {
    ARInit( (u32 *)(u8 *)(sound_aram_stack), 2);
    ARQInit();
    sound_is_initialized = 0;
}





void sound_system_init(void) {
    f32 fade_step;
    uintptr_t bank_mem;
    u32 bank_aram;
    u32 system_heap;
    u32 sound_mode;
    
    AIInit(0);
#if VERSION != VERSION_JPN
    sound_is_disabled = 0;
#endif
    sound_ax_update_is_enabled = 0;
    AXFXSetHooks(sound_axfx_alloc, sound_axfx_free);
    AXInit();
    AXARTInit();
    MIXInit();
    AXRegisterCallback(sound_ax_frame_callback);
    ADXGC_SetupDvdFs(0);
    ADXM_SetupThrd(0);
    ADXT_Init();
    ADXT_EntryErrFunc((void (*)(void *, const char *))sound_adx_error_callback, NULL);
    sound_fade_flags = 0;
    sound_cleared_on_system_init_s16 = 0;
    sound_fade_flags = 0;
    sound_cleared_on_system_init_s16 = 0;
    fade_step = 26.666666f;
    sound_bgm_fade_step = fade_step;
    sound_voice_fade_step = fade_step;
    sound_current_track = 0xff;
    sound_cleared_on_system_init_u8 = 0;
    sound_scene_is_active = 0;
    alloc_switch_to_system_heap();
    bank_mem = (uintptr_t)alloc_from_heap(__OSCurrHeap, 0x28000, sound_str_file, SOUND_LINE(0xf4, 0xf0, 281));
    sound_bank_mem = bank_mem;
    bank_aram = ARAlloc(0x6be000);
    sound_bank_aram = bank_aram;
    mem_util_set((void *)sound_bank_mem, 0, 0x28000);
    SndInit(1, 0x28000, 0x6be000, sound_bank_mem, sound_bank_aram);
#if VERSION == VERSION_PAL
    SndSetAreaSizes(sound_bank_area_sizes, sound_wave_area_sizes);
    SndSetCommandCallback((void *)sound_command_callback);
#else
    SndSetCommandCallback((void *)sound_command_callback);
    SndSetErrorCallback((void *)sound_snd_error_callback);
    system_heap = alloc_get_system_heap();
    SndSetFxHeap(system_heap);
#endif
    sound_streams = (SoundStreams *)alloc_from_heap(__OSCurrHeap, sizeof(SoundStreams), sound_str_file, SOUND_LINE(0x10b, 0x107, 305));
    mem_util_set(sound_streams, 0, sizeof(SoundStreams));
    sound_streams->bgm = ADXT_Create(2, sound_streams->bgm_work, sizeof(sound_streams->bgm_work));
    sound_streams->voice = ADXT_Create(2, sound_streams->voice_work, sizeof(sound_streams->voice_work));
    sound_streams->cleared_word_08 = 0;
    sound_streams->cleared_word_0C = 0;
    sound_mode = OSGetSoundMode();
    if (sound_mode == 0) {
        sound_send_system_command(0, 0xa0000900, 0);
        ADXT_SetOutputMono(1);
    } else {
        sound_send_system_command(0, 0xa0000800, 0);
    }
    AXClearUnreadBytes();
    AXInitProfile((uintptr_t)(&sound_ax_profiles), 32);
    sound_cleared_first_word = 0;
    sound_is_initialized = 1;
}

void sound_system_update(void) {
    u32 i;
    u32 count;

#if VERSION == VERSION_JPN
    AXRegisterCallback(sound_ax_frame_callback);
#else
    if (sound_is_disabled != 0) {
        return;
    }
#endif
    sound_stream_fade_update();
    sound_is_paused = game_is_pause_flag_set() != 0;
    if (sound_streams != NULL) {
        ADXM_ExecMain();
        count = AXGetProfile();
        for (i = 0; i < count; i++) {
            sound_active_voice_count = sound_ax_profiles[i].axNumVoices;
        }
    }
}

/* Waits for the callback to clear the flag; after 100 ms, clears it, sets 0x6EAA5 and calls sound_system_restart. */
static inline void sound_wait_callback(void) {
    sound_callback_wait_tick = OSGetTick();
    sound_callback_wait_flag = 1;
    while (sound_callback_wait_flag != 0) {
        if (OSGetTick() - sound_callback_wait_tick >= OS_TIMER_CLOCK / 1000 * 100) {
            sound_callback_wait_flag = 0;
#if VERSION != VERSION_JPN
            sound_is_disabled = 1;
#endif
            sound_system_restart();
        }
    }
}

void sound_system_shutdown(void) {
    if (sound_is_initialized == 0) {
        return;
    }
    sound_wait_callback();
    SndFreeBank(0);
    alloc_switch_to_system_heap();
    alloc_free_to_heap(__OSCurrHeap, (void *)sound_bank_mem, sound_str_file, SOUND_LINE(0x1BF, 0x1BD, 485));
    alloc_restore_heap();
    SndExit();
    ARFree(&sound_bank_aram);
    if (sound_streams == NULL) {
        return;
    }
    alloc_switch_to_system_heap();
#if VERSION == VERSION_PAL
    if (sound_is_disabled == 0)
#endif
    {
        if (sound_streams->bgm != NULL) {
            ADXT_SetOutVol(sound_streams->bgm, -999);
            ADXT_Stop(sound_streams->bgm);
    #if VERSION == VERSION_JPN
            ADXT_Destroy(sound_streams->bgm);
    #else
            if (reset_is_requested() == 0) {
                ADXT_Destroy(sound_streams->bgm);
            }
    #endif
        }
        if (sound_streams->voice != NULL) {
            ADXT_SetOutVol(sound_streams->voice, -999);
            ADXT_Stop(sound_streams->voice);
    #if VERSION == VERSION_JPN
            ADXT_Destroy(sound_streams->voice);
    #else
            if (reset_is_requested() == 0) {
                ADXT_Destroy(sound_streams->voice);
            }
    #endif
        }
    }
    sound_streams->bgm = NULL;
    sound_streams->voice = NULL;
#if VERSION == VERSION_PAL
    if (sound_is_disabled == 0) {
        ADXT_Finish();
    }
#else
    ADXT_Finish();
#endif
    ADXM_ShutdownThrd();
    alloc_free_to_heap(__OSCurrHeap, sound_streams, sound_str_file, SOUND_LINE(0x1DA, 0x1D8, 516));
    sound_streams = NULL;
    alloc_restore_heap();
    AXARTQuit();
    MIXQuit();
    AXQuit();
}

void sound_command_callback(void) {
    sound_command_received = 1;
    sound_final_lap_bgm_is_pending = 1;
}

void sound_system_restart(void) {
    u32 mode_or_argument;
    u32 sound_mode, unset_a, unset_b, unset_c;
    sound_ax_update_is_enabled = 0;
    AXFXSetHooks(sound_axfx_alloc, sound_axfx_free);
    AXRegisterCallback(sound_ax_frame_callback);
    ADXGC_SetupDvdFs(0);
    ADXM_SetupThrd(0);
    ADXT_EntryErrFunc((void (*)(void *, const char *))sound_adx_error_callback, NULL);
    sound_fade_flags = 0;
    sound_cleared_on_system_init_s16 = 0;
    sound_bgm_fade_step = 26.666666f;
    sound_voice_fade_step = 26.666666f;
    sound_current_track = 255;
    sound_cleared_on_system_init_u8 = 0;
    mem_util_set((void *)sound_bank_mem, 0, (0x30000 + -32768));
#if VERSION == VERSION_PAL
    SndSetCommandCallback((void *)sound_command_callback);
#else
    SndSetCommandCallback((void *)sound_command_callback);
    SndSetErrorCallback((void *)sound_snd_error_callback);
    SndSetFxHeap(alloc_get_system_heap());
#endif
    ADXT_Stop(sound_streams->bgm);
    ADXT_Destroy(sound_streams->bgm);
    ADXT_Stop(sound_streams->voice);
    ADXT_Destroy(sound_streams->voice);
    mem_util_set(sound_streams, 0, sizeof(SoundStreams));
    sound_streams->bgm = ADXT_Create(2, sound_streams->bgm_work, sizeof(sound_streams->bgm_work));
    sound_streams->voice = ADXT_Create(2, sound_streams->voice_work, sizeof(sound_streams->voice_work));
    sound_streams->cleared_word_08 = 0;
    sound_streams->cleared_word_0C = 0;
    sound_mode = OSGetSoundMode();
    mode_or_argument = sound_mode;
    if (sound_mode == 0) {
    mode_or_argument = 0;
    sound_send_system_command(mode_or_argument, (0xA0000000 + 2304), 0);
    mode_or_argument = unset_a;
    mode_or_argument = 1;
    ADXT_SetOutputMono(mode_or_argument);
    mode_or_argument = unset_b;
    } else {
    mode_or_argument = 0;
    sound_send_system_command(mode_or_argument, (0xA0000000 + 2048), 0);
    mode_or_argument = unset_c;
    }
    sound_is_initialized = 1;
#if VERSION != VERSION_JPN
    sound_is_disabled = 0;
#endif
}




/* volatile: the wait loop's start tick and flag; the flag is cleared by the sound_ax_frame_callback callback (sound_system_restart registers it) */


/* Waits for the callback to clear the flag; after 100 ms, clears it, sets 0x6EAA5 and calls sound_system_restart. */
/* Unless 0x6EAA5 is set: waits around sound_load_mode_bank, creates the two ADX players if missing, clears the voice
 * tables and sends the sound system its start-up commands. */
void sound_scene_begin(void) {
    s32 i;

#if VERSION != VERSION_JPN
    if (sound_is_disabled != 0) {
        return;
    }
#endif
    sound_wait_callback();
    sound_load_mode_bank();
    sound_wait_callback();

    if (sound_streams != NULL) {
        if (sound_streams->bgm == 0) {
            sound_streams->bgm =
                ADXT_Create(2, sound_streams->bgm_work, sizeof(sound_streams->bgm_work));
        }
        if (sound_streams->voice == 0) {
            sound_streams->voice =
                ADXT_Create(2, sound_streams->voice_work, sizeof(sound_streams->voice_work));
        }
    }

    sound_scene_is_active = 1;
    sound_ax_update_is_enabled = 1;
    mem_util_set(sound_car_slots, 0, sizeof(sound_car_slots));
    for (i = 0; i < 4; i++) {
        sound_car_slots[i].id = 0xFF;
        sound_car_slots[i].se_volume = 0;
        sound_prev_drift_counts[i] = 0;
    }
    mem_util_set(sound_ax_profiles, 0, sizeof(sound_ax_profiles));
    sound_fade_flags = 0;
    sound_prev_countdown_value = 0;
    sound_starter_se_played = 0;
    sound_pending_flags = 0;
    sound_current_track = 0xFF;
    sound_prev_recharge_car_count = 0;
    sound_prev_brake_pad_count = 0;
    sound_final_lap_bgm_is_prepared = 0;
    sound_bgm_sequence_started = 0;
    sound_car_sounds_enabled = 1;
    if (sound_scene_volume_off != 0) {
        sound_send_system_command(0x10, 0xA0010000, 0);
    } else {
        sound_send_system_command(0x10, 0xA0010000, 0x7F);
    }
    sound_send_system_command(0x10, 0xA0100000, 0x7F);
    sound_send_track_command(0x10, 0xA5100000, 0);
    sound_send_track_command(0, 0xA6000000, 0);
    sound_send_track_command(1, 0xA6000000, 0);
    sound_send_track_command(2, 0xA6000000, 0);
    sound_send_track_command(3, 0xA6000000, 0);
    sound_send_track_command(6, 0xA6000000, 0);
    sound_send_track_command(7, 0xA6000000, 0);
    sound_send_track_command(5, 0xA6000000, 0);
    sound_send_track_command(4, 0xA6000000, 0);
    for (i = 0; i < SOUND_BANKS; i++) {
        sound_bank_fade_steps[i] = 9;
    }
}

void sound_update_race(void) {
    SoundSlot *slot;
    s32 i;
    s32 id;
    u32 flags;

    if (game_is_sound_enabled() == 0
#if VERSION != VERSION_JPN
        || sound_is_disabled != 0
#endif
        ) {
        return;
    }
    sound_update_car_landing_se();
    sound_update_car_pit_and_brake_sounds();
    slot = sound_car_slots;
    for (i = 0; i < sound_car_slot_count; slot++, i++) {
        id = slot->id;
        flags = car_get_flags(id);
        if (!(flags & 0x800000)) {
            s8 *count;
            SoundPair *pair;
            pair = &sound_wall_hits[id];
            count = &pair->idle_frames;
            (*count)++;
            if (*count > 10) {
                pair->hit_count = 0;
                *count = 10;
            }
        }
        if (!(flags & 0x2000000)) {
            s8 *count;
            SoundPair *pair;
            pair = &sound_car_hits[id];
            count = &pair->idle_frames;
            (*count)++;
            if (*count > 30) {
                pair->hit_count = 0;
                *count = 30;
            }
        }
    }
    sound_update_retire_se();
    sound_update_noop();
    sound_update_final_lap_bgm();
}

void sound_scene_end(void) {
#if VERSION != VERSION_JPN
    if (sound_is_disabled != 0) {
        return;
    }
#endif
    if (sound_scene_is_active != 0) {
        sound_send_track_command(0x10, 0xA6000000, 0);
        sound_send_track_command(0x10, 0xA5100000, 0);
        sound_send_system_command(0x10, 0xA0000300, 0);
        sound_send_system_command(0x10, 0xA0000400, 0);
        sound_send_system_command(0x10, 0xA0000100, 0);
        sound_wait_callback();
        sound_unload_mode_bank();
        sound_scene_is_active = 0;
    }
    if (sound_streams == NULL) {
        return;
    }
#if VERSION != VERSION_JPN
    if (reset_is_requested() != 0) {
        return;
    }
#endif
    if (mode_current == 1 && mode_current_submode == 0x10) {
        return;
    }
#if VERSION == VERSION_PAL
    if (sound_is_disabled == 0)
#endif
    {
        if (sound_streams->bgm != NULL) {
            ADXT_SetOutVol(sound_streams->bgm, -999);
            ADXT_Stop(sound_streams->bgm);
            ADXT_Destroy(sound_streams->bgm);
        }
        if (sound_streams->voice != NULL) {
            ADXT_SetOutVol(sound_streams->voice, -999);
            ADXT_Stop(sound_streams->voice);
            ADXT_Destroy(sound_streams->voice);
        }
    }
    sound_streams->bgm = NULL;
    sound_streams->voice = NULL;
}

enum {
    SND_TRACK_PLAY = 0xA6000000,
    SND_TRACK_VOLUME = 0xA5100000,
    SND_CMD_A0000300 = 0xA0000300,
    SND_CMD_A0000400 = 0xA0000400,
    SND_CMD_FFFFFFFF = 0xFFFFFFFF
};


// Stops the looping sounds of the race.
void sound_stop_race_sounds(void) {
    s32 i;

    if (sound_scene_is_active != 0) {
        sound_send_track_command(0x10, SND_TRACK_PLAY, 0);
        sound_send_track_command(0x10, SND_TRACK_VOLUME, 0);

        for (i = 1; i < SOUND_BANKS; i++) {
            sound_send_system_command(i, SND_CMD_A0000300, 0);
        }

        sound_send_system_command(0x10, SND_CMD_A0000400, 0);
        mem_util_set(sound_car_slots, 0, 0x50);
        sound_car_sounds_enabled = 0;
    }
}

void sound_enable_car_sounds(void) {
    s32 i;

    if (sound_scene_is_active == 0) {
        return;
    }
    sound_car_sounds_enabled = 1;
    sound_prev_recharge_car_count = 0;
    for (i = 0; i < 4; i++) {
        sound_prev_car_flags[i] &= ~0x80;
    }
}

#if VERSION == VERSION_PAL
/* Loads one sound-effect pack (its .bin and .tbl files) into bank `slot` and passes both buffers to SndLoadBankAndWaves.
 * The rounded .bin length is spelled out at both uses: that common subexpression, not a declared local,
 * is what retail keeps in r27 (a CSE value is numbered below every inline local and coloured last). */
static inline void sound_load_bank_files(const char *bin_path, const char *tbl_path, u32 slot) {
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
    buf_bin = (void *)alloc_from_heap(__OSCurrHeap, (len_bin + 31) & ~31, sound_str_file, SOUND_LINE(766, 757, 815));
    buf_tbl = (void *)alloc_from_heap(__OSCurrHeap, len_tbl, sound_str_file, SOUND_LINE(766, 757, 816));
    if (buf_bin && buf_tbl) {
        disc_read_sync(&info_bin, buf_bin, (len_bin + 31) & ~31, 0);
        disc_read_sync(&info_tbl, buf_tbl, len_tbl, 0);
        DVDClose((DVDCommandBlock *)&info_bin);
        DVDClose((DVDCommandBlock *)&info_tbl);
        SndLoadBankAndWaves(buf_tbl, buf_bin, slot);
        alloc_free_to_heap(__OSCurrHeap, buf_bin, sound_str_file, SOUND_LINE(791, 782, 849));
        alloc_free_to_heap(__OSCurrHeap, buf_tbl, sound_str_file, SOUND_LINE(791, 782, 850));
    }
    SndAttachBank(slot);
}

void sound_load_mode_bank(void) {
    switch (mode_current) {
    case 7:
        sound_load_bank_files((const char *)sound_pack_bin_paths.pack0, (const char *)sound_pack_tbl_paths.pack0, 0);
        SndSendFxCommand(0xA4000000, 0);
        break;
    case 10:
        sound_load_bank_files((const char *)sound_pack_bin_paths.pack0, (const char *)sound_pack_tbl_paths.pack0, 0);
        SndSendFxCommand(0xA4000000, 0);
        break;
    case 2: case 8: case 9: case 12:
        sound_load_bank_files((const char *)sound_pack_bin_paths.pack1, (const char *)sound_pack_tbl_paths.pack1, 1);
        break;
    case 1: case 5: case 13:
        sound_load_bank_files((const char *)sound_pack_bin_paths.pack2, (const char *)sound_pack_tbl_paths.pack2, 1);
        break;
    case 4:
        if (mode_current_submode == 61) break;
        sound_load_bank_files((const char *)sound_pack_bin_paths.pack3, (const char *)sound_pack_tbl_paths.pack3, 1);
        break;
    case 14: case 16:
        sound_load_bank_files((const char *)sound_pack_bin_paths.pack3, (const char *)sound_pack_tbl_paths.pack3, 1);
        break;
    }
}
#else
void sound_load_mode_bank(void) {
    DVDFileInfo mode7_pack0_file;
    DVDFileInfo mode10_pack0_file;
    DVDFileInfo pack1_file;
    DVDFileInfo pack2_file;
    DVDFileInfo mode4_pack3_file;
    DVDFileInfo pack3_file;
    void *mode7_pack0_buffer;
    u32 mode7_pack0_length;
    u32 mode10_pack0_length;
    void *mode10_pack0_buffer;
    u32 pack1_length;
    void *pack1_buffer;
    u32 pack2_length;
    void *pack2_buffer;
    u32 mode4_pack3_length;
    void *mode4_pack3_buffer;
    u32 pack3_length;
    void *pack3_buffer;
    switch (mode_current) {
    case 7:
        DVDOpen((const char *)sound_pack_bin_paths.pack0, &mode7_pack0_file);
        mode7_pack0_length = mode7_pack0_file.length;
        mode7_pack0_buffer = (void *)alloc_from_heap(__OSCurrHeap, mode7_pack0_length = (mode7_pack0_length + 31) & ~31, sound_str_file, SOUND_LINE(766, 757, 766));
        if (mode7_pack0_buffer) {
            disc_read_sync(&mode7_pack0_file, mode7_pack0_buffer, mode7_pack0_length, 0);
            DVDClose((DVDCommandBlock *)&mode7_pack0_file);
            SndLoadBank(mode7_pack0_buffer, 0);
            alloc_free_to_heap(__OSCurrHeap, mode7_pack0_buffer, sound_str_file, SOUND_LINE(791, 782, 791));
        }
        SndSendFxCommand(0xA4000000, 0);
        break;
    case 10:
        DVDOpen((const char *)sound_pack_bin_paths.pack0, &mode10_pack0_file);
        mode10_pack0_length = mode10_pack0_file.length;
        mode10_pack0_buffer = (void *)alloc_from_heap(__OSCurrHeap, mode10_pack0_length = (mode10_pack0_length + 31) & ~31, sound_str_file, SOUND_LINE(766, 757, 766));
        if (mode10_pack0_buffer) {
            disc_read_sync(&mode10_pack0_file, mode10_pack0_buffer, mode10_pack0_length, 0);
            DVDClose((DVDCommandBlock *)&mode10_pack0_file);
            SndLoadBank(mode10_pack0_buffer, 0);
            alloc_free_to_heap(__OSCurrHeap, mode10_pack0_buffer, sound_str_file, SOUND_LINE(791, 782, 791));
        }
        SndSendFxCommand(0xA4000000, 0);
        break;
    case 2: case 8: case 9: case 12:
        DVDOpen((const char *)sound_pack_bin_paths.pack1, &pack1_file);
        pack1_length = pack1_file.length;
        pack1_buffer = (void *)alloc_from_heap(__OSCurrHeap, pack1_length = (pack1_length + 31) & ~31, sound_str_file, SOUND_LINE(766, 757, 766));
        if (pack1_buffer) {
            disc_read_sync(&pack1_file, pack1_buffer, pack1_length, 0);
            DVDClose((DVDCommandBlock *)&pack1_file);
            SndLoadBank(pack1_buffer, 1);
            alloc_free_to_heap(__OSCurrHeap, pack1_buffer, sound_str_file, SOUND_LINE(791, 782, 791));
        }
        break;
    case 1: case 5: case 13:
        DVDOpen((const char *)sound_pack_bin_paths.pack2, &pack2_file);
        pack2_length = pack2_file.length;
        pack2_buffer = (void *)alloc_from_heap(__OSCurrHeap, pack2_length = (pack2_length + 31) & ~31, sound_str_file, SOUND_LINE(766, 757, 766));
        if (pack2_buffer) {
            disc_read_sync(&pack2_file, pack2_buffer, pack2_length, 0);
            DVDClose((DVDCommandBlock *)&pack2_file);
            SndLoadBank(pack2_buffer, 2);
            alloc_free_to_heap(__OSCurrHeap, pack2_buffer, sound_str_file, SOUND_LINE(791, 782, 791));
        }
        break;
    case 4:
        if (mode_current_submode == 61) break;
        DVDOpen((const char *)sound_pack_bin_paths.pack3, &mode4_pack3_file);
        mode4_pack3_length = mode4_pack3_file.length;
        mode4_pack3_buffer = (void *)alloc_from_heap(__OSCurrHeap, mode4_pack3_length = (mode4_pack3_length + 31) & ~31, sound_str_file, SOUND_LINE(766, 757, 766));
        if (mode4_pack3_buffer) {
            disc_read_sync(&mode4_pack3_file, mode4_pack3_buffer, mode4_pack3_length, 0);
            DVDClose((DVDCommandBlock *)&mode4_pack3_file);
            SndLoadBank(mode4_pack3_buffer, 3);
            alloc_free_to_heap(__OSCurrHeap, mode4_pack3_buffer, sound_str_file, SOUND_LINE(791, 782, 791));
        }
        break;
    case 14: case 16:
        DVDOpen((const char *)sound_pack_bin_paths.pack3, &pack3_file);
        pack3_length = pack3_file.length;
        pack3_buffer = (void *)alloc_from_heap(__OSCurrHeap, pack3_length = (pack3_length + 31) & ~31, sound_str_file, SOUND_LINE(766, 757, 766));
        if (pack3_buffer) {
            disc_read_sync(&pack3_file, pack3_buffer, pack3_length, 0);
            DVDClose((DVDCommandBlock *)&pack3_file);
            SndLoadBank(pack3_buffer, 3);
            alloc_free_to_heap(__OSCurrHeap, pack3_buffer, sound_str_file, SOUND_LINE(791, 782, 791));
        }
        break;
    }
}
#endif

void sound_unload_mode_bank(void) {
    switch (mode_current) {
    case 2:
    case 8:
    case 9:
    case 12:
        SndFreeBank(1);
        break;
    case 1:
    case 5:
    case 13:
        SndFreeBank(SOUND_BANK(2));
        break;
    case 4:
        if (mode_current_submode != 0x3D) {
            SndFreeBank(SOUND_BANK(3));
        }
        break;
    case 14:
    case 16:
        SndFreeBank(SOUND_BANK(3));
        break;
    }
}


void sound_reset_race(void) {
    s32 i;

#if VERSION != VERSION_JPN
    if (sound_is_disabled != 0) {
        return;
    }
#endif
    for (i = 0; i < 4; i++) {
        sound_car_slots[i].se_volume = 0;
    }
    mem_util_set(sound_prev_result_values, 0, sizeof(sound_prev_result_values));
    mem_util_set(sound_car_slots, 0, sizeof(sound_car_slots));
    for (i = 0; i < 4; i++) {
        sound_car_slots[i].id = 0xFF;
        sound_car_slots[i].se_volume = 0;
    }
    sound_fade_flags = 0;
    sound_cleared_on_race_reset_a = 0;
    sound_cleared_on_race_reset_b = 0;
    sound_race_bgm_pending = 1;
    sound_fail_bgm_pending = 1;
    sound_starter_se_played = 0;
    sound_pending_flags = 0;
    sound_retire_se_timer = 0;
    sound_prev_recharge_car_count = 0;
    sound_prev_brake_pad_count = 0;
    sound_final_lap_bgm_is_prepared = 0;
    sound_bgm_sequence_started = 0;
    sound_car_sounds_enabled = 1;
    sound_send_system_command(0x10, 0xA0000300, 0);
    sound_send_track_command(6, 0xA6000000, 0);
    sound_send_track_command(7, 0xA6000000, 0);
    sound_send_track_command(5, 0xA6000000, 0);
    sound_send_track_command(4, 0xA6000000, 0);
    sound_send_system_command(0x10, 0xA0100000, 0x7F);
    for (i = 0; i < SOUND_BANKS; i++) {
        sound_bank_fade_steps[i] = 9;
    }
}

void sound_mode_init(void) {
    sound_scene_begin();
}

// sound_mode_main: empty in retail (single blr).
void sound_mode_main(void) {
}

/* Stops all sounds, frees the bank of the mode and closes the streams. */
void sound_mode_exit(void) {
#if VERSION != VERSION_JPN
    if (sound_is_disabled != 0) {
        return;
    }
#endif
    if (sound_scene_is_active != 0) {
        sound_send_track_command(0x10, 0xA6000000, 0);
        sound_send_track_command(0x10, 0xA5100000, 0);
        sound_send_system_command(0x10, 0xA0000300, 0);
        sound_send_system_command(0x10, 0xA0000400, 0);
        sound_send_system_command(0x10, 0xA0000100, 0);
        sound_wait_callback();
        sound_unload_mode_bank();
        sound_scene_is_active = 0;
    }
    if (sound_streams == NULL) {
        return;
    }
#if VERSION != VERSION_JPN
    if (reset_is_requested() != 0) {
        return;
    }
#endif
    if (mode_current == 1 && mode_current_submode == 0x10) {
        return;
    }
#if VERSION == VERSION_PAL
    if (sound_is_disabled == 0)
#endif
    {
        if (sound_streams->bgm != NULL) {
            ADXT_SetOutVol(sound_streams->bgm, -999);
            ADXT_Stop(sound_streams->bgm);
            ADXT_Destroy(sound_streams->bgm);
        }
        if (sound_streams->voice != NULL) {
            ADXT_SetOutVol(sound_streams->voice, -999);
            ADXT_Stop(sound_streams->voice);
            ADXT_Destroy(sound_streams->voice);
        }
    }
    sound_streams->bgm = NULL;
    sound_streams->voice = NULL;
}

#define S_FLAGS sound_fade_flags
#define S_FADE0 sound_bgm_fade_step
#define S_FADE1 sound_voice_fade_step
#define S_TRACK sound_current_track
#define S_HANDLES sound_streams
#define S_DISABLED sound_streams_disabled
#define S_TARGET0 sound_stream_target_volumes[0]
#define S_VOLUME0 sound_bgm_volume
#define S_VOLUME1 sound_voice_volume
#define S_CYCLE sound_fallback_track_index

/* sets the volume of a track on its stream; `fade` is the voice stream's rate */
static inline void sound_track_volume(void *h, u8 track, f32 fade) {
    SoundStreams *handles = S_HANDLES;
    u32 flags;

    if (h == handles->bgm) {
        flags = S_FLAGS;
        S_FLAGS = flags & ~4;
        if (flags & 1) {
            S_TARGET0 = ((s16 *)&sound_track_volumes)[track];
        } else {
            S_FADE0 = 26.666666f;
            S_VOLUME0 = ((s16 *)&sound_track_volumes)[track];
        }
    }
    if (h == handles->voice) {
        flags = S_FLAGS;
        S_FLAGS = flags & ~8;
        if (flags & 2) {
            sound_stream_target_volumes[1] = ((s16 *)&sound_track_volumes)[track];
        } else {
            S_FADE1 = fade;
            S_VOLUME1 = ((s16 *)&sound_track_volumes)[track];
        }
    }
}

/* starts a track; it stays silent while the volume is muted */
static inline void sound_track_start(void *h, u8 track) {
    u32 flags;

    ADXT_StartFname(h, ((const char **)&sound_track_paths)[track]);
    flags = S_FLAGS;
    if (flags & 3) {
        if (flags & 1) S_VOLUME0 = -400.0f;
        if (flags & 2) S_VOLUME1 = -400.0f;
        ADXT_SetOutVol(h, -400);
    } else {
        ADXT_SetOutVol(h, ((s16 *)&sound_track_volumes)[track]);
    }
}

void sound_bgm_play(void *h, u8 track) {
    if (S_DISABLED || !h || h == (void *)-1) return;
    sound_track_volume(h, track, 16.666666f);
    sound_track_start(h, track);
    S_TRACK = track;
}

void sound_bgm_play_new(void *h, s32 track) {
    if (S_DISABLED || S_TRACK == (u8)track) return;
    if (!h || h == (void *)-1) return;
    sound_track_volume(h, track, 10.0f);
    sound_track_start(h, track);
    S_TRACK = track;
}

const char sound_pilot_theme_tracks[42] __attribute__((aligned(4))) = "KO^<ZUBTJN>P`M\07798=Q;:L\\SA_IYC@FHGE]DWRVX[";
void sound_play_pilot_theme(u8 pilot) {
 SoundStreams *handles = S_HANDLES;
 s8 id;
 if (!handles) return;
 if (pilot >= 41) id = -1;
 else id = sound_pilot_theme_tracks[pilot];
 if (id == -1) {
  sound_bgm_play(handles->bgm, 66);
 } else {
  sound_bgm_play(handles->bgm, id);
 }
}

const u16 sound_bgm_sequence_ids[42] __attribute__((aligned(8))) = {
    0x1600U, 0x1500U, 0x1200U, 0x1700U, 0x1400U, 0x1300U, 0x1000U, 0x1800U, 0x1A00U, 0x2300U, 0x1C00U, 0x2700U, 0x2400U, 0x2200U, 0x1B00U, 0x2E00U, 0x2C00U, 0x2B00U, 0x2900U, 0x2600U, 0x2000U, 0x1E00U, 0x1D00U, 0x2500U, 0x2100U, 0x1F00U, 0x2A00U, 0x2800U, 0x1900U, 0x2D00U, 0x2F00U, 0x1100U, 0x3100U, 0x3200U, 0x3300U, 0x3400U, 0x3500U, 0x3600U, 0x3700U, 0x3800U, 0x3000U, 0x0000U
};
void sound_play_bgm_sequence(u32 sequence) {
    s16 v;
    if (sound_streams == NULL || (u8)sequence >= 0x2D || sound_bgm_sequence_started != 0) {
        return;
    }
    if (ADXT_GetStat(sound_streams->bgm) == 3) {
        if ((u8)sequence < 0x29) {
            v = sound_bgm_sequence_ids[(u8)sequence];
        } else if ((u8)sequence == 0x29) {
            v = 0x100;
        } else if ((u8)sequence == 0x2A) {
            v = 0;
        } else if ((u8)sequence == 0x2B) {
            v = 0x200;
        } else if ((u8)sequence == 0x2C) {
            v = 0x300;
        }
        SndSendCommand(0xA8000000 | v);
        sound_bgm_sequence_started = 1;
    }
}

const u8 sound_course_tracks[48] __attribute__((aligned(4))) = {
    0x29U, 0x19U, 0x19U, 0x19U, 0x19U, 0x32U, 0x21U, 0x21U, 0x14U, 0x14U, 0x0DU, 0x0DU, 0x14U, 0x21U, 0x1BU, 0x0BU, 0x04U, 0x0BU, 0x0BU, 0x16U, 0x16U, 0x32U, 0xFFU, 0x14U, 0x09U, 0x29U, 0x29U, 0x1BU, 0x23U, 0x04U, 0xFFU, 0x32U, 0x16U, 0x21U, 0x14U, 0x0DU, 0x19U, 0x19U, 0x25U, 0x04U, 0x02U, 0x14U, 0x2FU, 0x19U, 0x30U, 0x23U, 0x00U, 0x00U
};
const s8 sound_fallback_tracks[8] __attribute__((aligned(4))) = {
    27, 33, 20, 11, 2, 13, 0, 0
};
void sound_play_course_bgm(u8 course_id) {
    s8 track;
    /* All guards share the retail epilogue. */
    if (mode_current == 10 || !S_HANDLES || replay_is_playing() != 0) goto end;
    S_TRACK = 255;
    if (course_id > 45) track = -1;
    else if (sel_secret_course_music || sels_music_0_on) track = 44;
    else if (sels_music_1_on) track = 43;
    else track = ((sound_course_tracks)[course_id]);
    if (track == -1) {
        if (++S_CYCLE > 5) S_CYCLE = 0;
        sound_bgm_play(S_HANDLES->bgm, sound_fallback_tracks[S_CYCLE]);
    } else {
        sound_bgm_play(S_HANDLES->bgm, track);
    }
end:
    return;
}






typedef struct {
    s8 track;      /* number of the music file, -1 = none */
    u8 pad;
    s16 song;     /* number of the song in the bank */
} CueEntry;

const CueEntry sound_final_lap_cues[46] = {
    {42, 0, 0x0A00},
    {26, 0, 0x0600},
    {26, 0, 0x0600},
    {26, 0, 0x0600},
    {26, 0, 0x0600},
    {51, 0, 0x0400},
    {34, 0, 0x0800},
    {34, 0, 0x0800},
    {21, 0, 0x0700},
    {21, 0, 0x0700},
    {14, 0, 0x0900},
    {14, 0, 0x0900},
    {21, 0, 0x0700},
    {34, 0, 0x0800},
    {28, 0, 0x0D00},
    {12, 0, 0x0C00},
    {5, 0, 0x0F00},
    {12, 0, 0x0C00},
    {12, 0, 0x0C00},
    {23, 0, 0x0500},
    {23, 0, 0x0500},
    {51, 0, 0x0400},
    {-1, 0, -1},
    {21, 0, 0x0700},
    {10, 0, 0x0E00},
    {42, 0, 0x0A00},
    {42, 0, 0x0A00},
    {28, 0, 0x0D00},
    {36, 0, 0x0B00},
    {5, 0, 0x0F00},
    {-1, 0, -1},
    {51, 0, 0x0400},
    {23, 0, 0x0500},
    {34, 0, 0x0800},
    {21, 0, 0x0700},
    {14, 0, 0x0900},
    {26, 0, 0x0600},
    {26, 0, 0x0600},
    {-1, 0, -1},
    {5, 0, 0x0F00},
    {-1, 0, -1},
    {-1, 0, -1},
    {-1, 0, -1},
    {26, 0, 0x0600},
    {-1, 0, -1},
    {36, 0, 0x0B00},
};
void sound_prepare_final_lap_bgm(u8 course_id)
{
    s16 song;
    s8 id;
    u32 flags;
    const CueEntry *entry;

    if (sound_streams == NULL) {
        return;
    }
    if (sel_secret_course_music) {
        return;
    }
    if (sels_music_0_on) {
        return;
    }
    if (sels_music_1_on || sound_final_lap_bgm_is_prepared) {
        return;
    }
    if (replay_is_playing() != 0) {
        return;
    }
    if (ADXT_GetStat(sound_streams->bgm) != 3) {
        return;
    }

    if (course_id > 0x2D) {
        id = -1;
        song = -1;
    } else {
        entry = sound_final_lap_cues;
        id = entry[course_id].track;
        song = entry[course_id].song;
    }

    if (id != -1) {
        sound_bgm_play(sound_streams->voice, id);
        ADXT_Pause(sound_streams->voice, 1);
        SndSendCommand(song | 0xA8000000);
    }
    flags = sound_pending_flags;
    sound_final_lap_bgm_is_prepared = 1;
    sound_pending_flags = flags | 0x20;
}





typedef struct {
    u8 pad_0[0x118];
    s32 lap;
} SoundRaceRecord;





void sound_update_final_lap_bgm(void) {
    
    RaceState info;
    SoundRaceRecord *entry;
    s32 id;
    u32 i;
    u8 course_id;
    s8 track;
    u32 flags;

    if (mode_current != 2 && mode_current != 9) {
        return;
    }
    if (game_get_submode() != 0x29) {
        return;
    }
    game_get_race_state(&info);
    if (sel_secret_course_music != 0 || sels_music_0_on != 0 || sels_music_1_on != 0 || info.mode == 3 ||
        info.mode == 4 || info.lap_count == 1) {
        return;
    }
    if (replay_is_playing() != 0) {
        return;
    }

    course_id = info.course_id;
    for (i = 0; i < 30; i++) {
        id = info.rank_order[i];
        flags = car_get_flags(id);
        entry = info.records[i];
        if (!(flags & 0x200)) {
            break;
        }
    }

    if (course_id > 0x2D) {
        track = -1;
    } else {
        track = sound_final_lap_cues[course_id].track;
    }

    if (id == 0xFF) {
        return;
    }
    if (entry->lap == (u8)(info.lap_count - 1) && sound_command_received != 0 && sound_final_lap_bgm_is_pending != 0 && track != -1) {
        ADXT_Stop(sound_streams->bgm);
        ADXT_Pause(sound_streams->voice, 0);
        flags = sound_pending_flags;
        sound_final_lap_bgm_is_pending = 0;
        sound_pending_flags = flags & ~0x20;
    }
    sound_command_received = 0;
}







void sound_stream_fade_update(void) {
    s32 vol;
    u8 fadedOut;
    u32 i;
    s8 level;
    u8 silent;
    s32 d;
    u32 flags;

    if (sound_streams == 0) {
        return;
    }

    /* stream 0 fade in */
    if ((sound_fade_flags & 1) && sound_streams->bgm != 0 && sound_streams_disabled == 0) {
        vol = (sound_bgm_volume += sound_bgm_fade_step);
        if (sound_stream_target_volumes[0] > vol) {
            ADXT_SetOutVol(sound_streams->bgm, vol);
        } else {
            ADXT_SetOutVol(sound_streams->bgm, sound_stream_target_volumes[0]);
            sound_fade_flags &= ~1;
        }
    }
    /* stream 1 fade in (retail reads the stream 0 fader for the volume) */
    if ((sound_fade_flags & 2) && sound_streams->voice != 0 && sound_streams_disabled == 0) {
        sound_voice_volume += sound_voice_fade_step;
        vol = sound_bgm_volume;
        if (sound_stream_target_volumes[1] > vol) {
            ADXT_SetOutVol(sound_streams->voice, vol);
        } else {
            ADXT_SetOutVol(sound_streams->voice, sound_stream_target_volumes[1]);
            sound_fade_flags &= ~2;
        }
    }
    /* stream 0 fade out */
    if ((sound_fade_flags & 4) && sound_streams->bgm != 0 && sound_streams_disabled == 0) {
        vol = (sound_bgm_volume -= sound_bgm_fade_step);
        if (vol > -400) {
            ADXT_SetOutVol(sound_streams->bgm, vol);
        } else {
            ADXT_Stop(sound_streams->bgm);
            sound_fade_flags &= ~4;
        }
    }
    /* stream 1 fade out */
    if ((sound_fade_flags & 8) && sound_streams->voice != 0 && sound_streams_disabled == 0) {
        vol = (sound_voice_volume -= sound_voice_fade_step);
        if (vol > -400) {
            ADXT_SetOutVol(sound_streams->voice, vol);
        } else {
            ADXT_Stop(sound_streams->voice);
            sound_fade_flags &= ~8;
        }
    }

    flags = sound_fade_flags;
    if (!(flags & 0x20)) {
        return;
    }
    fadedOut = 0;
    silent = 0;
    if (flags & 0x80) {
        for (i = 1; (s32)i < SOUND_BANKS; i++) {
            d = SndGetBankVolume(i, 0xa0100000) - sound_bank_fade_steps[i];
            if (d < 0) {
                d = 0;
            }
            sound_send_system_command(i, 0xa0100000, d);
        }
        i = 1;
        silent = 1;
        fadedOut = 1;
        for (; (s32)i < SOUND_BANKS; i++) {
            if (SndGetBankVolume(i, 0xa0100000) == 0) {
                silent++;
            }
        }
        sound_car_sounds_enabled = 0;
    } else {
        for (i = 0; (s32)i < SOUND_BANKS; i++) {
            d = SndGetBankVolume(i, 0xa0100000) - sound_bank_fade_steps[i];
            if (d < 0) {
                d = 0;
            }
            sound_send_system_command(i, 0xa0100000, d);
        }
        for (i = 0; (s32)i < SOUND_BANKS; i++) {
            if (SndGetBankVolume(i, 0xa0100000) == 0) {
                silent++;
            }
        }
    }

    if (sound_scene_is_active) {
        for (i = 0; (s32)i < 4; i++) {
            level = sound_car_slots[i].se_volume;
            level -= 2;
            if (level < 0) {
                level = 0;
                sound_send_track_command(i, SND_TRACK_PLAY, 0);
                fadedOut++;
            }
            sound_send_track_command(i, SND_TRACK_VOLUME, level);
            sound_car_slots[i].se_volume = level;
        }
        if (fadedOut >= 4) {
            sound_send_system_command(0x10, 0xa0000400, 0);
        }
    } else {
        fadedOut = 4;
    }

    if (silent >= SOUND_BANKS && fadedOut >= 4) {
        sound_send_system_command(0x10, 0xa0000300, 0);
        sound_send_system_command(0x10, 0xa0000100, 0);
        sound_send_system_command(0x10, 0xa0100000, 0x7f);
        sound_fade_flags &= ~0x20;
        sound_stop_car_loop_sounds();
    }
}




void sound_stream_fade(u32 flags, s32 frames) {
    s32 bank_step;
    f32 volume_range;
    s32 voice_step;
    volatile s32 truncated_step;  /* fzgx-allow: S2 retail round-trips the float through a stack slot */
    u8 *bank_step_ptr;
    s32 i;
    
    if (frames > 0) {
        if (flags & 1) {
            sound_fade_flags &= ~4;
            sound_bgm_fade_step = 400.0f / frames;
        }
        if (flags & 2) {
            sound_fade_flags &= ~8;
            sound_voice_fade_step = 400.0f / frames;
        }
        if (flags & 4) {
            sound_bgm_volume = (s32)ADXT_GetOutVol(sound_streams->bgm);
            volume_range = 400.0f + (s32)ADXT_GetOutVol(sound_streams->bgm);
            sound_fade_flags &= ~1;
            sound_bgm_fade_step = volume_range / frames;
        }
        if (flags & 8) {
            sound_voice_volume = (s32)ADXT_GetOutVol(sound_streams->voice);
            volume_range = 400.0f + (s32)ADXT_GetOutVol(sound_streams->voice);
            sound_voice_fade_step = volume_range / frames;
            if (flags & 0x40) {
                voice_step = (s32)(ADXT_GetOutVol(sound_streams->voice) + 600) / frames;
                sound_voice_fade_step = voice_step;
                truncated_step = sound_voice_fade_step;
                sound_voice_fade_step = truncated_step;
                if (sound_voice_fade_step < 1.0f) {
                    sound_voice_fade_step = 1.0f;
                }
            }
            sound_fade_flags &= ~2;
        }
        i = 0;
        bank_step_ptr = sound_bank_fade_steps;
        for (; i < SOUND_BANKS; i++) {
            bank_step = SndGetBankVolume(i, 0xA0100000) / frames;
            if (bank_step <= 0) bank_step = 0;
            *bank_step_ptr++ = bank_step + 1;
        }
        if (sound_bgm_fade_step < 0.0f)
            sound_bgm_fade_step = 1.0f;
        if (sound_voice_fade_step < 0.0f)
            sound_voice_fade_step = 1.0f;
    }
}

void sound_se_play(u32 sound_id) {
    if (sound_is_paused == 0 && sound_active_voice_count <= 0x2D) {
        SndSendCommand(sound_id);
    }
}

void sound_se_play_always(u32 sound_id) {
    if (sound_active_voice_count <= 0x2D) {
        SndSendCommand(sound_id);
    }
}

// Forwards the sound event while sound processing is enabled.
void sound_send_track_command(s32 track, u32 command, s32 command_value) {
    if (sound_scene_is_active != 0) {
        SndSendTrackCommand(track, (s32)command, command_value);
    }
}

// Notifies the sound system when sound processing is enabled.
void sound_send_system_command(u32 bank, u32 command, s32 command_value) {
    if (sound_scene_is_active != 0) {
        SndSendSystemCommand(bank, command, command_value);
    }
}

typedef struct {
    u8 body_and_cockpit[0x6C0];
    s16 booster_part;
} SoundCarParts;




const u32 sound_boost_se_by_car[41] __attribute__((aligned(8))) = {
    0xA9080F00U, 0xA9080600U, 0xA9080200U, 0xA9080800U, 0xA9080400U, 0xA9080300U, 0xA9080000U, 0xA9080900U, 0xA9080B00U, 0xA9081200U, 0xA9081A00U, 0xA9081100U, 0xA9081300U, 0xA9081B00U, 0xA9080C00U, 0xA9081C00U, 0xA9080500U, 0xA9080D00U, 0xA9081900U, 0xA9081500U, 0xA9081600U, 0xA9080E00U, 0xA9081000U, 0xA9081400U, 0xA9080100U, 0xA9080700U, 0xA9081800U, 0xA9081700U, 0xA9080A00U, 0xA9081D00U, 0xA9080000U, 0xA9081F00U, 0xA9082000U, 0xA9082100U, 0xA9082200U, 0xA9082300U, 0xA9082400U, 0xA9082500U, 0xA9082600U, 0xA9082800U, 0xA9082700U
};
const u32 sound_custom_car_boost_se[5] __attribute__((aligned(4))) = {
    0xA9082D00U, 0xA9082C00U, 0xA9082B00U, 0xA9082A00U, 0xA9082900U
};
void sound_play_car_boost_se(s32 car, s32 use_common_se) {
    s16 local[8];
    u8 *entry;
    s8 i;

    if (game_is_sound_enabled() != 0) {
        entry = (u8 *)&sound_car_slots[0];
        i = 0;
        while (i < sound_car_slot_count) {
            if (car == entry[1] && entry[2] != 0) {
                SndSendControlChange(1, 0x10, 0xB0270000, entry[2]);
                if (use_common_se != 0) {
                    if (sound_is_paused == 0 && sound_active_voice_count <= 0x2D) {
                        SndSendCommand(0xA9090B00);
                    }
                } else if (car_get_kind(car) > 0x28) {
                    SoundCarParts *data;
                    u32 snd;
                    s16 half;
                    data = (SoundCarParts *)car_find_data_by_kind(car_get_kind(car))->parts;
                    parts_get_info(data->booster_part, local);
                    half = (local[4] >> 1);
                    snd = sound_custom_car_boost_se[half];
                    if (sound_is_paused == 0 && sound_active_voice_count <= 0x2D) {
                        SndSendCommand(snd);
                    }
                } else {
                    u32 snd = sound_boost_se_by_car[car_get_kind(car)];
                    if (sound_is_paused == 0 && sound_active_voice_count <= 0x2D) {
                        SndSendCommand(snd);
                    }
                }
            }
            entry += 0x14;
            i++;
        }
    }
}






static inline f32 sound_wall_hit_clamp(f32 x, f32 hi, f32 lo)
{
    return x < lo ? lo : (x > hi ? hi : x);
}
void sound_play_car_wall_hit_se(s32 car, f32 power) {
    
    s32 id = car;
    u8 snd;
    s32 i;
    s32 found = 0;
    s32 idx;
    f32 strength;

    for (i = 0; i < sound_car_slot_count; i++) {
        if (id == sound_car_slots[i].id) {
            idx = i;
            found = 1;
        }
    }
    if (found == 0) {
        return;
    }
    {
        u8 *tab = (u8 *)sound_car_slots;
        s32 off = idx * 0x14;

        snd = tab[off + 2];
    }
    if (snd == 0) {
        /* fzgx-allow: S1 no sound assigned: join the shared counter-update tail */
        goto tail;
    }
    if (sound_wall_hits[id].hit_count != 0) {
        /* fzgx-allow: S1 already counting: join the shared counter-update tail */
        goto tail;
    }
    if (car_get_flags(id) & (0x800
#if VERSION != VERSION_JPN
                          | 0x80
#endif
                          )) {
        return;
    }
    SndSendControlChange(1, 0x10, 0xB0270000, snd);

    {
        f32 scale = 0.25f;
        strength = sound_wall_hit_clamp(power * scale, 1.0f, 0.0f);
    }

    if (strength < 0.125f) {
        if (sound_is_paused == 0 && sound_active_voice_count <= 0x2D) {
            SndSendCommand(0xA9090000);
        }
    } else if (strength < 0.400000006f) {
        if (sound_is_paused == 0 && sound_active_voice_count <= 0x2D) {
            SndSendCommand(0xA9090200);
        }
    } else if (strength < 0.75f) {
        if (sound_is_paused == 0 && sound_active_voice_count <= 0x2D) {
            SndSendCommand(0xA9090500);
        }
    } else {
        if (sound_is_paused == 0 && sound_active_voice_count <= 0x2D) {
            SndSendCommand(0xA9090600);
        }
    }

tail:
    /* shared tail reached from three exits */
    sound_wall_hits[id].hit_count++;
    sound_wall_hits[id].idle_frames = 0;
    if (sound_wall_hits[id].hit_count > 6) {
        sound_wall_hits[id].hit_count = 0;
    }
}








void sound_update_car_pit_and_brake_sounds(void) {
    SoundSlot *tbl;
    s32 n;
    s32 count = 0;
    u8 brake_pad_count;
    s32 id;
    u32 flags;
    f32 f;
    s32 i;
    brake_pad_count = 0;

    if (game_is_sound_enabled() != 0) {
        n = ((s32)game_get_player_count());
        tbl = sound_car_slots;
        for (i = 0; i < n; i++) {
            id = tbl[i].id;
            flags = car_get_flags(id);
            if (id != 0xFF && !(flags & 0x280)) {
                if ((car_get_surface_flags(id) >> 27) & 1) {
                    if (!(sound_fade_flags & 0x20)) {
                        SndSendControlChange(1, 7, 0xB0070000, tbl[i].volume);
                    }
                    count++;
                }
                if ((pad_controls[i].requests >> 3) & 1) {
                    brake_pad_count++;
                }
                f = car_get_speed(id);
                if (((pad_new_requests[i] >> 3) & 1) && f > 100.0f && game_get_submode() != 0x28) {
                    SndSendControlChange(1, 0x10, 0xB0270000, tbl[i].se_volume);
                    if (sound_is_paused == 0 && sound_active_voice_count <= 0x2D) {
                        SndSendCommand(0xA9091500);
                    }
                }
            }
        }
        if (sound_prev_recharge_car_count < (u8)count) {
            if (sound_is_paused == 0 && sound_active_voice_count <= 0x2D) {
                SndSendCommand(0xA9090C00);
            }
        } else if (sound_prev_recharge_car_count > (u8)count && (u8)count == 0) {
            if (sound_is_paused == 0 && sound_active_voice_count <= 0x2D) {
                SndSendCommand(0xA9090D00);
            }
        }
        if (sound_prev_brake_pad_count > brake_pad_count && brake_pad_count == 0) {
            if (sound_is_paused == 0 && sound_active_voice_count <= 0x2D) {
                SndSendCommand(0xA9091600);
            }
        }
        sound_prev_recharge_car_count = count;
        sound_prev_brake_pad_count = brake_pad_count;
    }
}

void sound_play_car_hit_se(s32 car, f32 intensity) {
    u8 *row;
    u8 *entry;
    u8 *counter_entry;
    s8 i;
    s8 count;

    count = 0;
    if (game_is_sound_enabled() == 0) {
        return;
    }

    counter_entry = (u8 *)&sound_car_hits[car];
    row = (u8 *)&sound_car_slots[0];
    entry = counter_entry + 1;
    i = 0;
    while (i < sound_car_slot_count) {
        if (car == ((1)[row])) {
            if (count > 2) {
                return;
            }
            if (((2)[row]) != 0) {
                if ((s8)((0)[counter_entry]) == 0) {
                    SndSendControlChange(1, 0x10, 0xB0270000, ((2)[row]));
                    if (intensity <= 0.100000001f) {
                        if (sound_is_paused == 0 && sound_active_voice_count <= 0x2D) {
                            SndSendCommand(0xA9090200);
                        }
                    } else if (intensity <= 0.200000003f) {
                        if (sound_is_paused == 0 && sound_active_voice_count <= 0x2D) {
                            SndSendCommand(0xA9090200);
                        }
                    } else {
                        if (sound_is_paused == 0 && sound_active_voice_count <= 0x2D) {
                            SndSendCommand(0xA9090600);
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

void sound_play_car_engine_start_se(u32 car) {
    u8* entry;
    u32* flags;
    s32 id = car;
    s32 i;
    if (game_is_sound_enabled() != 0) {
        entry = (u8 *)&sound_car_slots[0];
        flags = sound_prev_car_flags;
        i = 0;
        while (i < sound_car_slot_count) {
            if (id == entry[1] && entry[2] != 0 && (car_get_flags(id) & 0x400) != 0 &&
                (*flags & 0x400) == 0 && sound_is_paused == 0 && sound_active_voice_count <= 0x2D) {
                SndSendCommand(0xA9091000);
            }
            entry += 0x14;
            flags++;
            i++;
        }
    }
}

#define PLAY_SE(id)                                                                 \
    if (sound_is_paused == 0 && sound_active_voice_count <= 45) {          \
        SndSendCommand(id);                                                            \
    }

#define ABS(v) PPC_ABS(v)

void sound_play_car_event_se(u32 car_index, u32 slot) {
    f32 speed;
    u32 flags;
    u32 flags2;
    SoundCar *obj;
    s32 car = car_index;

    speed = car_get_speed(car);
    flags = car_get_flags(car);
    flags2 = car_get_flags2(car);

    if (sound_car_slots[slot].se_volume != 0) {
        if ((flags & 0x8) && !(sound_prev_car_flags[slot] & 0x8)) {
            PLAY_SE(0xA9090E00);
        } else if ((flags & 0x20000) && !(sound_prev_car_flags[slot] & 0x20000)) {
            PLAY_SE(0xA9091D00);
        } else if ((flags & 0x80) && !(sound_prev_car_flags[slot] & 0x80) && !(flags & 0x200)) {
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

        if ((flags & 0x10000) && !(sound_prev_car_flags[slot] & 0x10000)) {
            PLAY_SE(0xA9091C00);
            PLAY_SE(0xA9091600);
        }

        obj = ((SoundCar *)car_get_body(car));
        if (ABS((s32)obj->slide_roll_angle) >= 100 && sound_prev_roll_angles[slot] == 0 && speed > 100.0f) {
            PLAY_SE(0xA9091B00);
            sound_prev_roll_angles[slot] = obj->slide_roll_angle;
        } else if (ABS((s32)obj->slide_roll_angle) < 100 && sound_prev_roll_angles[slot] != 0) {
            PLAY_SE(0xA9091C00);
            sound_prev_roll_angles[slot] = 0;
        }
    }

    if ((flags & 0x80) && !(sound_prev_car_flags[slot] & 0x80)) {
        PLAY_SE(0xA9091C00);
        PLAY_SE(0xA9091600);
        sound_prev_roll_angles[slot] = 0;
    }

    if ((flags2 & 0x10) && ((game_total_frame_count + 1) & 7) == 0) {
        PLAY_SE(0xA9092E00);
        PLAY_SE(0xA9091200);
    }
}

#define CL(x) ((x) < 1 ? 1 : (x) > 127 ? 127 : (x))

void sound_update_car_landing_se(void) {
    u8 *row;
    s8 i;
    s32 id;
    u8 *pair;
    u8 *counter;
    u32 flags;
    u8 volume;

    row = (u8 *)&sound_car_slots[0];
    i = 0;
    while (i < sound_car_slot_count) {
        id = row[1];
        flags = car_get_flags(id);
        if ((flags & 0x10) && car_get_speed(id) > 5.0f) {
            volume = row[2];
            if (volume != 0) {
                counter = (u8 *)&sound_car_landings[id];
                if ((s8)counter[0] == 0) {
#if VERSION == VERSION_PAL
                    SndSendControlChange(1, 0x10, 0xB0270000, volume);
#endif
                    if (flags & 0x200) {
                        SndSendControlChange(1, 0x10, 0xB0270000, volume);
                        if (sound_is_paused == 0 && sound_active_voice_count <= 0x2D) {
                            SndSendCommand(0xA9090700);
                        }
                    } else {
                        SndSendControlChange(1, 0x10, 0xB0270000, (u8)CL(volume + 50));
                        if (sound_is_paused == 0 && sound_active_voice_count <= 0x2D) {
                            SndSendCommand(0xA9090800);
                        }
                    }
                }
            }
            counter = (u8 *)&sound_car_landings[id];
            counter[0]++;
            counter[1] = 0;
            if ((s8)counter[0] > 6) {
                counter[0] = 0;
            }
        } else {
            pair = (u8 *)&sound_car_landings[id];
            counter = pair + 1;
            counter[0]++;
            if ((s8)counter[0] > 60) {
                pair[0] = 0;
                counter[0] = 60;
            }
        }
        row += 0x14;
        i++;
    }
}

void sound_play_car_slot_se(s32 index, u32 value) {
    u8 volume = sound_car_slots[index].se_volume;
    s8 pan = sound_car_slots[index].pan;

    if (volume != 0) {
        SndSendControlChange(1, 0x10, 0xB0270000, volume);
        SndSendControlChange(1, 0x10, 0xB02A0000, pan);
        if (sound_is_paused == 0 && sound_active_voice_count <= 0x2D) {
            SndSendCommand(value);
        }
    }
}

void sound_play_car_low_energy_se(s32 car, s32 counter) {
    u8 *entry;

    if (game_is_sound_enabled(car, counter) != 0) {
        switch (counter) {
        case 0:
            if ((car_get_flags(car) & 0x280) == 0) {
                entry = (u8 *)&sound_car_slots[0];
                counter = 0;
                while (counter < sound_car_slot_count) {
                    if (car == *(entry + 1) && *(entry + 2) != 0) {
                        SndSendControlChange(1, 0x10, 0xB0270000, *(entry + 2));
                        if (sound_is_paused == 0 && sound_active_voice_count <= 0x2D) {
                            SndSendCommand(0xA9090F00);
                        }
                    }
                    entry += 0x14;
                    counter++;
                }
            }
            break;
        }
    }
}

#define SQ(x) ((x) * (x))
static inline f32 sound_volume_clamp(f32 x, f32 lo, f32 hi) {
    if (x < lo) {
        return lo;
    }
    if (x > hi) {
        return hi;
    }
    return x;
}

u8 sound_calc_car_volume_and_pan(u32 index, s8 *pan, s8 *span, u8 *vol) {
    s32 other;
    f32 distSq;
    f32 fade;
    f32 level;
    f32 speed_gain;
    f32 t;
    u8 ret;
    SndVec local;
    SndVec pos;
    SndVec cam;
    s16 pitch;
    s16 yaw;

    other = camera_get_current_view_car();
    car_get_pos(index, &pos);
    camera_get_view_pos((u8)camera_get_current_view(), (u32 *)(SndVec *)(&cam));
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

    mathutil_mtxA_from_mtxB();
    mathutil_mtxA_tf_point( (TfVec3 *)(SndVec *)(&pos), (TfVec3 *)(SndVec *)(&local));
    mathutil_vec_to_pitch_yaw(&local, &pitch, &yaw);

    speed_gain = car_get_speed(index);
    if (other != -1) {
        t = ((t = 0.001f * (speed_gain - car_get_speed(other))) < -1.0f) ? -1.0f : ((t > 1.0f) ? 1.0f : t);
        if (t < 0.0f) {
            speed_gain = 1.0f - mathutil_sin((s16)(0.5f * (32768.0f * -t)));
        } else {
            speed_gain = 1.0f + mathutil_sin((s16)(0.5f * (32768.0f * t)));
        }
    } else {
        speed_gain = 1.0f;
    }

    level = 0.5f * (32768.0f * (distSq / 90000.0f));
    level = mathutil_sin((s16)(__OSf32tou16(level) + 0x4000));
    level = sound_volume_clamp(127.0f * (speed_gain * (level * level)), 0.0f, 127.0f);
    fade = 127.0f * sound_volume_clamp(1.0f - distSq / 5625.0f, 0.0f, 1.0f);

    switch (camera_get_view_count()) {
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

/* The sound TU's .bss (retail sound_cleared_first_word): retail addresses every
   object below off one section base register, so they are defined here in
   retail order. */





/* Number of the car's four units with bit 2 set. */
#define SOUND_COUNT_DRIFT_CORNERS(n, car)                                   \
    n = 0;                                                         \
    if ((((CarBody *)(car))->corners[0].flags & 0x4) != 0) { n = 1; } \
    if ((((CarBody *)(car))->corners[1].flags & 0x4) != 0) { n++; }   \
    if ((((CarBody *)(car))->corners[2].flags & 0x4) != 0) { n++; }   \
    if ((((CarBody *)(car))->corners[3].flags & 0x4) != 0) { n++; }

void sound_update_car_air_and_drift_sounds(s32 car_index, u32 flags, u32 slot, u32 volume) {
#if VERSION == VERSION_JPN
    u8 drift_point_count;
#endif
    s32 scratch_word;
    f32 air_level_f;
    u32 j;
#if VERSION != VERSION_JPN
    u8 drift_point_count;
    u32 is_out;
#endif
    u8 plays_air;
    u8 plays_drift;
    u8 air_slot;
    u8 drift_slot;
    u8 point_count;
    u32 i;
    void *body;
    f32 pitch;
    u8 drift_volume;
    s8 fade_volume;
    s32 point;
    f32 drift_level;
    u8 air_level;
    u8 target_volume;
    s32 view_count;
    void *car_body;

    plays_air = 0;
    plays_drift = 0;
    view_count = camera_get_view_count();
    if (sound_scene_is_active == 0) {
        return;
    }
    air_slot = 0;
    drift_slot = 0;
    if ((u32)view_count > 1) {
        for (i = 0; i < view_count; i++) {
            scratch_word = sound_car_slots[i].id;
            if ((u32)scratch_word != 255 && (car_get_flags(scratch_word) & 0x2) != 0) {
                air_slot = i;
                break;
            }
        }
        for (j = 0; j < view_count; j++) {
            scratch_word = sound_car_slots[j].id;
            if ((u32)scratch_word != 255) {
                point_count = 0;
                car_body = car_get_body(scratch_word);
                for (point = 0; point < 4; point++) {
                    if ((((CarBody *)car_body)->corners[point].flags & 0x4) != 0) {
                        point_count++;
                    }
                }
                if (point_count != 0) {
                    drift_slot = j;
                    break;
                }
            }
        }
    }
    if (air_slot == slot) {
        plays_air = 1;
    }
    if (drift_slot == slot) {
        plays_drift = 1;
    }
    body = car_get_body(car_index);
    if (plays_air != 0) {
        if (car_get_speed(car_index) > 5.0f && game_is_sound_enabled() != 0 && (flags & 0x880) == 0 && (flags & 0x2) != 0) {
            pitch = ((CarBody *)body)->air_pitch;
            if (pitch < 0.0f) {
                air_level_f = 30.0f - (f32)(-0.600000024f * pitch);
            } else {
                air_level_f = 30.0f + (f32)(1.61666667f * pitch);
            }
            air_level = __OSf32tou8(air_level_f);
            if (sound_scene_is_active != 0) {
                SndSendTrackCommand(6, 0xA6000000, air_level); /* fzgx-allow: A2 sound command code */
            }
            if (sound_scene_is_active != 0) {
                SndSendTrackCommand(6, 0xA5100000, volume & 0xFF); /* fzgx-allow: A2 sound command code */
            }
            sound_car_slots[slot].flags |= 8;
        }
        scratch_word = sound_prev_car_flags[slot];
        if ((scratch_word & 0x2) == 0 || ((flags & 0x80) != 0 && (scratch_word & 0x80) == 0) || ((flags & 0x800) != 0 && (scratch_word & 0x800) == 0)) {
            if ((sound_car_slots[slot].flags & 0x8) != 0) {
                if (sound_scene_is_active != 0) {
                    SndSendTrackCommand(6, 0xA6000000, 0); /* fzgx-allow: A2 sound command code */
                }
                if (sound_scene_is_active != 0) {
                    SndSendTrackCommand(6, 0xA5100000, 0); /* fzgx-allow: A2 sound command code */
                }
                sound_car_slots[slot].flags &= ~8;
            }
        }
    }
#if VERSION != VERSION_JPN
    is_out = (flags & 0x80);
    if (is_out != 0) {
        return;
    }
#endif
    SOUND_COUNT_DRIFT_CORNERS(drift_point_count, body);
    if (drift_point_count != 0) {
        drift_level = 127.0f * car_drift_amounts[(u32)car_index];
        target_volume = __OSf32tou8(drift_level);
        drift_volume = sound_car_slots[slot].vol;
        if (drift_volume < target_volume) {
            drift_volume++;
        } else if (drift_volume > target_volume) {
            drift_volume--;
        }
        sound_car_slots[slot].vol = (drift_volume > 127) ? 127 : drift_volume;
        if (sound_prev_drift_counts[slot] == 0) {
            SndSendControlChange(1, 16, 0xB0270000, sound_car_slots[slot].se_volume);
            if (sound_is_paused == 0 && sound_active_voice_count <= 45) {
                SndSendCommand(0xA9092900);
            }
        }
        sound_prev_drift_counts[slot] = drift_point_count;
    } else {
        fade_volume = (sound_car_slots[slot].vol = 0);
        if (fade_volume > 0) {
            fade_volume--;
        }
        sound_car_slots[slot].vol = fade_volume;
    }
    if (plays_drift == 0) {
        return;
    }
    if (drift_point_count != 0) {
        scratch_word = (volume & 0xFF) + 50;
        volume = ((scratch_word < 1) ? 1 : ((scratch_word > 127) ? 127 : scratch_word)) & 0xFF;
                if (
#if VERSION == VERSION_JPN
            (flags & 0x80) != 0
#else
            is_out != 0
#endif
            && (sound_car_slots[slot].flags & 0x10) != 0) {
            if (sound_scene_is_active != 0) {
                SndSendTrackCommand(7, 0xA6000000, 0); /* fzgx-allow: A2 sound command code */
            }
            if (sound_scene_is_active != 0) {
                SndSendTrackCommand(7, 0xA5100000, 0); /* fzgx-allow: A2 sound command code */
            }
            sound_car_slots[slot].flags &= ~16;
            return;
        }
        drift_volume = sound_car_slots[slot].vol;
        if (sound_scene_is_active != 0) {
            SndSendTrackCommand(7, 0xA6000000, drift_volume); /* fzgx-allow: A2 sound command code */
        }
        if (sound_scene_is_active != 0) {
            SndSendTrackCommand(7, 0xA5100000, volume); /* fzgx-allow: A2 sound command code */
        }
        sound_car_slots[slot].flags |= 16;
    } else if ((sound_car_slots[slot].flags & 0x10) != 0) {
        if (sound_scene_is_active != 0) {
            SndSendTrackCommand(7, 0xA6000000, 0); /* fzgx-allow: A2 sound command code */
        }
        if (sound_scene_is_active != 0) {
            SndSendTrackCommand(7, 0xA5100000, 0); /* fzgx-allow: A2 sound command code */
        }
        sound_car_slots[slot].flags &= ~16;
    }
}

static inline f32 sound_doppler_clamp(f32 x, f32 lo, f32 hi) {
    if (x < lo) {
        return lo;
    }
    if (x > hi) {
        return hi;
    }
    return x;
}


void sound_calc_car_doppler_pitch(s32 index, u8 engine_pitch, u8 view, s8 *pitch, s8 *fine) {
    s32 closer;
    s32 faster;
    u8 id;
    s32 view_car;
    s32 camera_mode;
    f32 speed;
    f32 bend;
    f32 scale;
    f32 dist_sq_now;
    f32 prev_dist_sq;
    f32 base;
    f32 cam_speed;
    f32 rel;
    Vec3 pos;
    Vec3 prev_pos;
    Vec3 cam;
    Vec3 prev_cam;

    id = sound_car_slots[index].id;
    car_get_pos((u8)id, (SndVec *)&pos);
    car_get_prev_pos(id, &prev_pos);
    speed = car_get_speed((u8)id);
    camera_get_view_pos(view, (u32 *)(Vec3 *)(&cam));
    camera_get_view_prev_pos(view, (u32 *)(Vec3 *)(&prev_cam));

    cam_speed = 216.0 * mathutil_sqrt(mathutil_vec_distance_sq(&cam, &prev_cam));
    prev_dist_sq = mathutil_vec_distance_sq(&prev_pos, &prev_cam);
    dist_sq_now = mathutil_vec_distance_sq(&pos, &cam);
    if (dist_sq_now <= prev_dist_sq) {
        closer = 1;
    } else {
        closer = 0;
    }
    if (cam_speed > speed) {
        faster = 1;
    } else {
        faster = 0;
    }
    base = 1.7322835f * __OSu8tof32(&engine_pitch);
    base = 220.0f + base;
    rel = cam_speed - speed;
    if (speed >= 1025.0f) {
        speed = 1025.0f;
    }
    if (cam_speed >= 925.0f) {
        cam_speed = 925.0f;
    }
    speed = 1225.0f - speed;
    cam_speed = 1225.0f - cam_speed;

    view_car = camera_get_current_view_car();
    camera_mode = camera_get_mode();
    if (view_car == id && (s8)camera_mode != 9) {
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
    bend = base * (cam_speed / (speed * scale));
    bend = (bend - base) / 1.0594631;
    bend = 0.01f * bend;
    bend = sound_doppler_clamp(bend, -3.0f, 32.0f);
    if (closer | (sound_car_slots[index].flags & 1)) {
        sound_car_slots[index].pitch = bend;
    } else {
        bend = sound_car_slots[index].pitch;
        bend -= 1.0f;
        bend = sound_doppler_clamp(bend, -3.0f, 32.0f);
        sound_car_slots[index].pitch = bend;
    }
    *pitch = __OSf32tos8(bend);
    bend = (bend - __OSs8tof32(pitch)) / 0.015625f;
    *fine = __OSf32tos8(bend);
    *pitch = (*pitch < -3) ? -3 : ((*pitch > 32) ? 32 : *pitch);
    *fine = (*fine < -64) ? -64 : ((*fine > 63) ? 63 : *fine);
}

typedef struct {
    u8 pad[0x10C];
    s32 is_reverse;
    s32 reverse_changed;
} SoundCarProgress;

void sound_play_reverse_and_lap_se(u32 car, u8 unused_value, SoundCarProgress *state) {
    u32 flags;

    flags = car_get_flags(car);
    car_get_body(car);

    if (!(flags & 0x00010880)) {
        if (state->is_reverse && state->reverse_changed &&
            !(sound_is_paused) && sound_active_voice_count <= 0x2D) {
            SndSendCommand(0xA9061800);
        }

        if ((flags & 0x00040000) &&
            !(sound_is_paused) && sound_active_voice_count <= 0x2D) {
            SndSendCommand(0xA9092000);
        }
    }
}

void sound_play_result_se(s32 index, u8 value) {
    s32 car;

    car = camera_get_current_view_car();
    if (value == sound_prev_result_values[index * 2]) {
        return;
    }

    SndSendControlChange(1, 2, 0xB0270000, 0x7F);

    switch (value) {
    case 2:
        sound_play_course_out_se(car);
        sound_prev_result_values[index * 2] = value;
        break;
    case 1:
        sound_prev_result_values[index * 2] = value;
        break;
    case 3:
        if ((game_get_race_mode() & 0xFF) == 2 && ghost_get_count() != 0) {
            if (ghost_get_result() == 1) {
                if (sound_active_voice_count <= 0x2D) {
                    SndSendCommand(0xA9064E00);
                }
                sound_prev_result_values[index * 2] = value;
            } else if (ghost_get_result() == 3) {
                if (sound_active_voice_count <= 0x2D) {
                    SndSendCommand(0xA9064F00);
                }
                sound_prev_result_values[index * 2] = value;
            }
        } else {
            if (sound_active_voice_count <= 0x2D) {
                SndSendCommand(0xA9062200);
            }
            sound_prev_result_values[index * 2] = value;
        }
        break;
    }
}

void sound_stop_car_loop_sounds(void) {
    u32 out_off_se;
    u32 brake_pad_off_se;
    u32 roll_off_se;
    u32 restart_off_se;
    u32 fifth_off_se;
    u32 recharge_off_se;
    if (sound_is_paused == 0 && sound_active_voice_count <= 45) {
    out_off_se = 0xA9090000;
    out_off_se += 4608;
    SndSendCommand(out_off_se);
    }
    if (sound_is_paused == 0 && sound_active_voice_count <= 45) {
    brake_pad_off_se = 0xA9090000;
    brake_pad_off_se += 5632;
    SndSendCommand(brake_pad_off_se);
    }
    if (sound_is_paused == 0 && sound_active_voice_count <= 45) {
    roll_off_se = 0xA9090000;
    roll_off_se += 7168;
    SndSendCommand(roll_off_se);
    }
    if (sound_is_paused == 0 && sound_active_voice_count <= 45) {
    restart_off_se = 0xA9090000;
    restart_off_se += 9216;
    SndSendCommand(restart_off_se);
    }
    if (sound_is_paused == 0 && sound_active_voice_count <= 45) {
    fifth_off_se = 0xA9090000;
    fifth_off_se += 11776;
    SndSendCommand(fifth_off_se);
    }
    if (sound_is_paused == 0 && sound_active_voice_count <= 45) {
    recharge_off_se = 0xA9090000;
    recharge_off_se += 3328;
    SndSendCommand(recharge_off_se);
    }
}

void sound_countdown_play(s32 value) {
    if (sound_prev_countdown_value != (u8)value) {
        SndSendControlChange(1, 0x10, 0xB0270000, 0x7F);

        switch ((u8)value) {
        case 3:
            if (!sound_is_paused && sound_active_voice_count <= 0x2D) {
                SndSendCommand(0xA9091A00);
            }
            if (!sound_is_paused && sound_active_voice_count <= 0x2D) {
                SndSendCommand(0xA9060000);
            }
            break;
        case 2:
            if (!sound_is_paused && sound_active_voice_count <= 0x2D) {
                SndSendCommand(0xA9091A00);
            }
            if (!sound_is_paused && sound_active_voice_count <= 0x2D) {
                SndSendCommand(0xA9060100);
            }
            break;
        case 1:
            if (!sound_is_paused && sound_active_voice_count <= 0x2D) {
                SndSendCommand(0xA9091A00);
            }
            if (!sound_is_paused && sound_active_voice_count <= 0x2D) {
                SndSendCommand(0xA9060200);
            }
            break;
        case 0:
            if (!sound_is_paused && sound_active_voice_count <= 0x2D) {
                SndSendCommand(0xA9091A00);
            }
            if (!sound_is_paused && sound_active_voice_count <= 0x2D) {
                SndSendCommand(0xA9060300);
            }
            break;
        }
    }

    sound_prev_countdown_value = value;
}

const u32 sound_car_select_and_exchange_se[] __attribute__((aligned(8))) = {
    0xA9130F00U, 0xA9141A00U, 0xA9131000U, 0xA9141100U, 0xA9130100U, 0xA9140200U, 0xA9131100U, 0xA9141300U, 0xA9130300U, 0xA9140F00U, 0xA9130200U, 0xA9140300U, 0xA9130000U, 0xA9140000U, 0xA9131200U, 0xA9141400U, 0xA9131300U, 0xA9141600U, 0xA9131400U, 0xA9141D00U, 0xA9131500U, 0xA9142400U, 0xA9131600U, 0xA9141C00U, 0xA9131700U, 0xA9141E00U, 0xA9131800U, 0xA9142600U, 0xA9131900U, 0xA9141700U, 0xA9131A00U, 0xA9142700U, 0xA9131B00U, 0xA9141000U, 0xA9131C00U, 0xA9141800U, 0xA9131D00U, 0xA9142300U, 0xA9131E00U, 0xA9141F00U, 0xA9131F00U, 0xA9142000U, 0xA9132000U, 0xA9141900U, 0xA9132100U, 0xA9141B00U, 0xA9132200U, 0xA9142500U, 0xA9132300U, 0xA9140100U, 0xA9132400U, 0xA9141200U, 0xA9132500U, 0xA9142200U, 0xA9132600U, 0xA9142100U, 0xA9132700U, 0xA9141500U, 0xA9132800U, 0xA9142800U, 0xA9130E00U, 0xA9140E00U, 0xA9130D00U, 0xA9140A00U, 0xA9130700U, 0xA9140800U, 0xA9130900U, 0xA9140900U, 0xA9130B00U, 0xA9140B00U, 0xA9130800U, 0xA9140700U, 0xA9130500U, 0xA9140500U, 0xA9130A00U, 0xA9140D00U, 0xA9130C00U, 0xA9140C00U, 0xA9130600U, 0xA9140600U, 0xA9130400U, 0xA9140400U
};
void sound_play_car_select_se(s32 index) {
    u32 value;

    if (index > 0x28) {
        value = 0xA9100700;
    } else {
        value = sound_car_select_and_exchange_se[index * 2];
    }

    SndSendControlChange(SOUND_BANK(2), 0xF, 0xB0270000, 0x7F);

    if (!sound_is_paused && sound_active_voice_count <= 0x2D) {
        SndSendCommand(value);
    }
}

void sound_play_pilot_exchange_se(s32 index) {
    u32 value;

    if (index <= 0x28) {
        value = sound_car_select_and_exchange_se[index * 2 + 1];
        SndSendControlChange(SOUND_BANK(2), 0xf, 0xb0270000, 0x7f);
        if (sound_is_paused == 0 && sound_active_voice_count <= 0x2d) {
            SndSendCommand(value);
        }
    }
}

const u32 sound_course_select_se[] __attribute__((aligned(8))) = {
    0xA9020000U, 0xA9020200U, 0xA9020500U, 0xA9020700U, 0xA9020A00U, 0xA9020800U
};
void sound_play_course_select_se(s16 index) {
    u32 value;

    if (index <= 6) {
        value = sound_course_select_se[index];
        SndSendControlChange(SOUND_BANK(2), 0xF, 0xB0270000, 0x7F);

        if (!sound_is_paused && sound_active_voice_count <= 0x2D) {
            SndSendCommand(value);
        }
    }
}

const u32 sound_place_se[] __attribute__((aligned(8))) = {
    0xA9062300U, 0xA9062400U, 0xA9062500U, 0xA9062600U, 0xA9062700U, 0xA9062800U, 0xA9062900U, 0xA9062A00U, 0xA9062B00U, 0xA9062C00U, 0xA9062D00U, 0xA9062E00U, 0xA9062F00U, 0xA9063000U, 0xA9063100U, 0xA9063200U, 0xA9063300U, 0xA9063400U, 0xA9063500U, 0xA9063600U, 0xA9063700U, 0xA9063800U, 0xA9063900U, 0xA9063A00U, 0xA9063B00U, 0xA9063C00U, 0xA9063D00U, 0xA9063E00U, 0xA9063F00U, 0xA9064000U
};
void sound_play_place_se(u8 index) {
    u32 value;

    if (index <= 0x1D) {
        value = sound_place_se[index];
        SndSendControlChange(1, 2, 0xB0270000, 0x7F);

        if (sound_active_voice_count <= 0x2D) {
            SndSendCommand(value);
        }
    }
}

const u32 sound_time_attack_place_se[] __attribute__((aligned(8))) = {
    0xA9070100U, 0xA9070200U, 0xA9070300U, 0xA9070400U, 0xA9070500U, 0xA9070600U, 0xA9070700U, 0xA9070800U, 0xA9070900U, 0xA9070A00U, 0xA9070B00U, 0xA9070C00U, 0xA9070D00U, 0xA9070E00U, 0xA9070F00U, 0xA9071000U, 0xA9071100U, 0xA9071200U, 0xA9071300U, 0xA9071400U, 0xA9071500U, 0xA9071600U, 0xA9071700U, 0xA9071800U, 0xA9071900U, 0xA9071A00U, 0xA9071B00U, 0xA9071C00U, 0xA9071D00U, 0xA9071E00U
};
void sound_play_time_attack_place_se(s32 index) {
    u32 value;

    if ((u8)index > 0x1E) {
        return;
    }

    value = sound_time_attack_place_se[(u8)index - 1];

    SndSendControlChange(1, 0xF, 0xB0270000, 0x7F);

    if (!sound_is_paused && sound_active_voice_count <= 0x2D) {
        SndSendCommand(value);
    }
}

void sound_counter_set(u8 value, s16 index) {
    sound_counter_values[index] = value;
}

void sound_counter_tick(u8 value, s16 index) {
    s32 i;

    if (sound_counter_values[index] > value) {
        for (i = 0; i < (sound_counter_values[index] - value); i++) {
            if ((value - i) % 10 == 0 && sound_is_paused == 0 && sound_active_voice_count <= 0x2d) {
                SndSendCommand(0xa9010300);
            }
        }
    } else if (sound_counter_values[index] < value) {
        for (i = 0; i < (value - sound_counter_values[index]); i++) {
            if ((value - i) % 10 == 0 && sound_is_paused == 0 && sound_active_voice_count <= 0x2d) {
                SndSendCommand(0xa9010300);
            }
        }
    }

    sound_counter_values[index] = value;
}

// Starts the requested sound and suppresses playback when the channel limit is reached.
const u32 sound_course_out_se_by_car[41] __attribute__((aligned(8))) = {
    0xA9091E00U, 0xA9091F00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091F00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091F00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U, 0xA9091F00U, 0xA9091F00U, 0xA9091E00U, 0xA9091E00U, 0xA9091E00U
};
void sound_play_course_out_se(s32 value) {
    s32 car;
    u32 sound_resource;

    if (value == -1) {
        return;
    }

    car = (s8)value;
    car = car_get_kind(car);
    sound_resource = sound_course_out_se_by_car[(s8)car];

    SndSendControlChange(1, 0x10, 0xB0270000, 0x7F);
    if (sound_resource != 0 && sound_is_paused == 0 &&
        sound_active_voice_count <= 0x2D) {
        SndSendCommand(sound_resource);
    }
}

void sound_update_retire_se(void) {
    if ((sound_pending_flags & 1) == 0
#if VERSION != VERSION_JPN
        || sound_is_paused != 0
#endif
        ) {
        return;
    }

    sound_retire_se_timer++;
    if (sound_retire_se_timer == 0x78) {
        if (sound_is_paused == 0 &&
            sound_active_voice_count <= 0x2d) {
            SndSendCommand(0xA9065100);
        }
        sound_pending_flags &= ~1;
        sound_retire_se_timer = 0;
    }
}

// sound_update_noop: empty in retail (single blr).
void sound_update_noop(void) {
}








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

void sound_play_se_at_pos(u32 sound_id, TfVec3 *pos)
{
    TfVec3 rel;
    f32 listener[3];
    s16 pitch_angle;
    s16 angle;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist_sq;
    f32 scaled;
    f32 t;
    u8 vol;
    s8 raw;
    s8 pan;

    camera_get_view_pos((u8)camera_get_current_view(), (u32 *)listener);
    dx = listener[0];
    dx = dx - pos->x;
    dy = listener[1] - pos->y;
    dz = listener[2] - pos->z;
    dist_sq = dx * dx;
    dist_sq += dy * dy;
    dist_sq += dz * dz;
    if (dist_sq > 250000.0f) {
        return;
    }
    mathutil_mtxA_from_mtxB();
    mathutil_mtxA_tf_point(pos, &rel);
    mathutil_vec_to_pitch_yaw(&rel, &pitch_angle, &angle);
    t = clamp_value(1.0f - dist_sq / 250000.0f, 1.0f, 0.0f);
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
    SndSendControlChange(1, 16, 0xB0270000, vol);
    SndSendControlChange(1, 16, 0xB02A0000, pan);
    if (sound_is_paused == 0 && sound_active_voice_count <= 45) {
        SndSendCommand(sound_id);
    }
    SndSendControlChange(1, 16, 0xB02A0000, 0);
}

u8 sound_is_command_received(void) {
    return sound_command_received;
}

void sound_set_command_received(u8 value) {
    sound_command_received = value;
}

void sound_streams_pause(void) {
    if (sound_streams != 0) {
        if (sound_streams->bgm != 0 &&
            ADXT_GetStat(sound_streams->bgm) == 3) {
            if (ADXT_GetStatPause(sound_streams->bgm) == 0) {
                ADXT_Pause(sound_streams->bgm, 1);
            }
        }

        if (sound_streams->voice != 0 &&
            ADXT_GetStat(sound_streams->voice) == 3) {
            if (ADXT_GetStatPause(sound_streams->voice) == 0) {
                ADXT_Pause(sound_streams->voice, 1);
            }
        }

        if (game_is_initialized() != 0) {
            if (sound_scene_is_active != 0) {
                SndSendSystemCommand(0x10, 0xA0000300, 0);
            }
            if (sound_scene_is_active != 0) {
                SndSendSystemCommand(0x10, 0xA0000400, 0);
            }
            if (sound_scene_is_active != 0) {
                SndSendSystemCommand(0, 0xA0020000, 0);
            }
        }
    }
}

typedef struct SoundStreamPair {
    ADXTHandle *bgm;
    ADXTHandle *voice;
} SoundStreamPair;

typedef struct SoundResumeState {
    u8 pad_00[0x2E];
    u8 scene_is_active;              /* 0x2E */
    u8 pad_2F[0x9];
    SoundStreamPair *pair;  /* 0x38 */
    u8 pad_3C[0x70D];
    u8 final_lap_bgm_is_pending;      /* 0x749 */
} SoundResumeState;

// Updates active sound handles and emits the sound-system notification when enabled.
void sound_streams_resume(void) {
    SoundResumeState *sound = (SoundResumeState *)&sound_cleared_first_word;

    if (sound->pair != NULL) {
        if (sound->pair->bgm != NULL &&
            ADXT_GetStat(sound->pair->bgm) == 3 &&
            ADXT_GetStatPause(sound->pair->bgm) != 0) {
            ADXT_Pause(sound->pair->bgm, 0);
        }

        if (game_is_initialized() == 0 || sound->final_lap_bgm_is_pending == 0) {
            if (sound->pair->voice != NULL &&
                ADXT_GetStat(sound->pair->voice) == 3 &&
                ADXT_GetStatPause(sound->pair->voice) != 0) {
                ADXT_Pause(sound->pair->voice, 0);
            }
        }

        if (game_is_initialized() != 0 && sound->scene_is_active != 0) {
            SndSendSystemCommand(0, 0xA0030000, 0);
        }
    }
}

typedef struct RelModuleHeader {
    u8 pad_0[0x20];
    u32 bss_size;
    u8 pad_24[0x10];
    void (*prolog)(void);
    u8 pad_38[0x10];
    u32 fix_size;
} RelModuleHeader;

typedef struct RelModuleHandle {
    void *module;
    void *bss;
} RelModuleHandle;

void rel_load_module(const char *path, RelModuleHandle *handle) {
    u8 *p = (u8 *)&rel_load_module_strings;
    AvFile file;
    u32 count;
    intptr_t size_or_result;
    uintptr_t avail;
    uintptr_t bss;
    RelModuleHeader *s;
    u32 sz;
    void *b;

    if ((s32)rel_loaded_count >= 10) {
        OSReport((const char *)(p + 0x148), path);
        OSPanic((const char *)(p + 0x150), 0x3b, (const char *)(p + 0x160));
    }

    count = rel_loaded_count;
    rel_loaded_count = count + 1;
    rel_loaded_modules[count] = handle;
    handle->module = 0;
    handle->bss = 0;

    if (av_file_open(path, &file) != 0) {
        avail = (av_file_get_size(&file) + 0x1f) & ~0x1f;
        size_or_result = avail;
        handle->module = alloc_from_heap(__OSCurrHeap, (u32)avail, (const char *)(p + 0x150), 0x48);
        size_or_result = av_file_read(&file, handle->module, (s32)size_or_result, 0);
        av_file_close(&file);

        if (size_or_result != 0) {
            s = (RelModuleHeader *)handle->module;
            bss = ((((0x1f) + ((uintptr_t)s)) + s->fix_size)) & ~0x1f;
            sz = (u32)((bss + s->bss_size) - (uintptr_t)s);

            if (sz > avail) {
                size_or_result = ((s32)OSResizeAllocFileLine(s, sz, (const char *)(p + 0x150), 0x55));
                if (size_or_result == 0) {
                    b = alloc_from_heap(__OSCurrHeap, ((RelModuleHeader *)handle->module)->bss_size, (const char *)(p + 0x150), 0x58);
                    handle->bss = b;
                    bss = (uintptr_t)b;
                }
            }

            if (size_or_result != 0) {
                OSLinkFixed(handle->module, (void *)bss);
            } else {
                OSLink(handle->module, (void *)bss);
            }

            ((RelModuleHeader *)handle->module)->prolog();
        } else {
            OSReport((const char *)(p + 0x148), path);
            OSPanic((const char *)(p + 0x150), 0x64, (const char *)(p + 0x17c));
        }
    } else {
        OSReport((const char *)(p + 0x148), path);
        OSPanic((const char *)(p + 0x150), 0x69, (const char *)(p + 0x190));
    }
}
