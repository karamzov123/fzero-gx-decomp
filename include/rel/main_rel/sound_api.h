#ifndef REL_MAIN_REL_SOUND_API_H
#define REL_MAIN_REL_SOUND_API_H

#include "sofdec/adxt.h"
#include "game/main_rel/car_progress.h"
#include "types.h"

void *sound_axfx_alloc(u32 size);
void sound_axfx_free(void *ptr);
void sound_adx_error_callback(void);
void sound_snd_error_callback(void);
void sound_ax_frame_callback(void);
void sound_aram_init(void);
void sound_system_init(void);
void sound_system_update(void);
void sound_system_shutdown(void);
void sound_command_callback(void);
void sound_system_restart(void);
void sound_scene_begin(void);
void sound_update_race(void);
void sound_scene_end(void);
void sound_stop_race_sounds(void);
void sound_enable_car_sounds(void);
void sound_load_mode_bank(void);
void sound_unload_mode_bank(void);
void sound_reset_race(void);
void sound_mode_init(void);
void sound_mode_main(void);
void sound_mode_exit(void);
void sound_bgm_play(ADXTHandle *adxt, u8 track);
void sound_bgm_play_new(ADXTHandle *adxt, s32 track);
void sound_play_pilot_theme(u8 pilot);
void sound_play_bgm_sequence(u32 sequence);
void sound_play_course_bgm(u8 course_id);
void sound_prepare_final_lap_bgm(u8 course_id);
void sound_update_final_lap_bgm(void);
void sound_stream_fade_update(void);
void sound_stream_fade(u32 flags, s32 frames);
void sound_se_play_always(u32 sound_id);
void sound_send_track_command(s32 track, u32 command, s32 command_value);
void sound_send_system_command(u32 bank, u32 command, s32 command_value);
void sound_play_car_boost_se(s32 car, s32 use_common_se);
void sound_play_car_wall_hit_se(s32 car, f32 power);
void sound_update_car_pit_and_brake_sounds(void);
void sound_play_car_hit_se(s32 car, f32 intensity);
void sound_play_car_engine_start_se(u32 car);
void sound_play_car_event_se(u32 car_index, u32 slot);
void sound_update_car_landing_se(void);
void sound_play_car_slot_se(s32 index, u32 value);
void sound_play_car_low_energy_se(s32 car, s32 counter);
u8 sound_calc_car_volume_and_pan(u32 index, s8 *pan, s8 *span, u8 *vol);
void sound_update_car_air_and_drift_sounds(s32 car_index, u32 flags, u32 slot, u32 volume);
void sound_calc_car_doppler_pitch(s32 index, u8 engine_pitch, u8 view, s8 *pitch, s8 *fine);
void sound_play_result_se(s32 index, u8 value);
void sound_stop_car_loop_sounds(void);
void sound_countdown_play(s32 value);
void sound_play_car_select_se(s32 index);
void sound_play_pilot_exchange_se(s32 index);
void sound_play_course_select_se(s16 index);
void sound_play_place_se(u8 index);
void sound_play_time_attack_place_se(s32 index);
void sound_counter_set(u8 value, s16 index);
void sound_counter_tick(u8 value, s16 index);
void sound_play_course_out_se(s32 value);
void sound_update_retire_se(void);
void sound_update_noop(void);
u8 sound_is_command_received(void);
void sound_set_command_received(u8 value);
void sound_streams_pause(void);
void sound_streams_resume(void);
void sound_play_reverse_and_lap_se(u32 car, u8 unused_value, CarProgress *state);

extern u8 sound_car_sounds_enabled;
extern s8 sound_car_slot_count;
extern u32 sound_prev_car_flags[4];
extern u8 sound_prev_car_laps[4];
extern u8 sound_cars_by_distance[36];
extern u32 sound_pending_flags;
extern u8 sound_race_bgm_pending;
extern u8 sound_fail_bgm_pending;
extern u8 sound_streams_disabled;
extern u8 sound_starter_se_played;
void sound_play_se_at_pos(u32 sound_id, Vec3 *pos);

#endif
