#include "types.h"
#include "dolphin/os/OSError.h"
#include "version.h"
#include "game/system_cursor.h"
#include "game/mode.h"
typedef void (*Fn)(void);
typedef struct { u32 name[8]; Fn init; Fn main; Fn exit; } T28;
typedef struct { u32 name[8]; Fn init; Fn update; Fn draw; Fn exit; } T30;

extern void sels_clear_screen_times(void);
extern void timer_set_main_done(void);
extern void timer_set_main_events_done(void);
extern void camera_set_wide_pers_level(u8 value);
extern void window_call_hook_3(void);
#include "game/game_main.h"

extern void rel_loader_load(void);
extern void rel_loader_call_mode_main(void);
extern void rel_loader_call_mode_draw(void);
extern void rel_loader_unload(void);
extern void game_init(void);
extern void game_mode_main(void);
extern void game_mode_draw(void);
extern void game_exit(void);
extern void ac_setup_init(void);
extern void ac_setup_main(void);
extern void ac_setup_draw(void);
extern void ac_setup_exit(void);
extern void error_disp_init(void);
extern void error_disp_main(void);
extern void error_disp_draw(void);
extern void error_disp_exit(void);
extern void mode_submode_error_init(void);
extern void mode_submode_noop_main(void);
extern void mode_submode_noop_exit(void);
extern void rel_loader_call_submode_init(void);
extern void rel_loader_call_submode_main(void);
extern void rel_loader_call_submode_exit(void);
extern void game_course_intro_init(void);
extern void game_course_intro_main(void);
extern void game_course_intro_exit(void);
extern void game_customize_init(void);
extern void game_customize_main(void);
extern void game_customize_exit(void);
extern void game_course_view_init(void);
extern void game_course_view_main(void);
extern void game_course_view_exit(void);
extern void game_race_start_init(void);
extern void game_race_start_main(void);
extern void game_race_start_exit(void);
extern void game_race_init(void);
extern void game_race_main(void);
extern void game_race_exit(void);
extern void game_race_result_init(void);
extern void game_race_result_main(void);
extern void game_race_result_exit(void);
extern void game_fail_result_init(void);
extern void game_fail_result_main(void);
extern void game_fail_result_exit(void);
extern void game_pilotpoint_init(void);
extern void game_pilotpoint_main(void);
extern void game_pilotpoint_exit(void);
extern void game_over_init(void);
extern void game_over_main(void);
extern void game_over_exit(void);
extern void game_ticket_init(void);
extern void game_ticket_main(void);
extern void game_ticket_exit(void);
extern void ac_setup_motor_init(void);
extern void ac_setup_motor_main(void);
extern void ac_setup_motor_exit(void);
extern void ac_setup_com_init(void);
extern void ac_setup_com_main(void);
extern void ac_setup_com_exit(void);
extern void ac_setup_magcard_init(void);
extern void ac_setup_magcard_main(void);
extern void ac_setup_magcard_exit(void);
extern void ac_setup_dimmclear_init(void);
extern void ac_setup_dimmclear_main(void);
extern void ac_setup_dimmclear_exit(void);
extern void ac_setup_calibration_init(void);
extern void ac_setup_calibration_main(void);
extern void ac_setup_calibration_exit(void);

void mode_reset_camera_window(void);

s16 mode_current = 0;
s16 mode_current_submode = 0;
s16 mode_prev = 0;
s16 mode_prev_submode = 0;
s16 mode_next = 0;
s16 mode_next_submode = 0;
s32 mode_draw_before_exit = 0;

T30 mode_table[18] = {
    { { 0x4D445F41U, 0x44560000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_load, rel_loader_call_mode_main, rel_loader_call_mode_draw, rel_loader_unload },
    { { 0x4D445F53U, 0x454C0000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_load, rel_loader_call_mode_main, rel_loader_call_mode_draw, rel_loader_unload },
    { { 0x4D445F47U, 0x414D4500U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, game_init, game_mode_main, game_mode_draw, game_exit },
    { { 0x4D445F4FU, 0x5054494FU, 0x4E000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_load, rel_loader_call_mode_main, rel_loader_call_mode_draw, rel_loader_unload },
    { { 0x4D445F54U, 0x45535400U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_load, rel_loader_call_mode_main, rel_loader_call_mode_draw, rel_loader_unload },
    { { 0x4D445F43U, 0x5553544FU, 0x4D495A45U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_load, rel_loader_call_mode_main, rel_loader_call_mode_draw, rel_loader_unload },
    { { 0x4D445F43U, 0x4152434FU, 0x4C434847U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_load, rel_loader_call_mode_main, rel_loader_call_mode_draw, rel_loader_unload },
    { { 0x4D445F41U, 0x43534554U, 0x55500000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, ac_setup_init, ac_setup_main, ac_setup_draw, ac_setup_exit },
    { { 0x4D445F4DU, 0x4F564945U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_load, rel_loader_call_mode_main, rel_loader_call_mode_draw, rel_loader_unload },
    { { 0x4D445F53U, 0x544F5259U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_load, rel_loader_call_mode_main, rel_loader_call_mode_draw, rel_loader_unload },
    { { 0x4D445F54U, 0x49544C45U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_load, rel_loader_call_mode_main, rel_loader_call_mode_draw, rel_loader_unload },
    { { 0x4D445F54U, 0x4553544DU, 0x4F444500U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_load, rel_loader_call_mode_main, rel_loader_call_mode_draw, rel_loader_unload },
    { { 0x4D445F52U, 0x45504C41U, 0x59000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_load, rel_loader_call_mode_main, rel_loader_call_mode_draw, rel_loader_unload },
    { { 0x4D445F50U, 0x494C4F54U, 0x504F494EU, 0x54000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_load, rel_loader_call_mode_main, rel_loader_call_mode_draw, rel_loader_unload },
    { { 0x4D445F57U, 0x494E4E49U, 0x4E470000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_load, rel_loader_call_mode_main, rel_loader_call_mode_draw, rel_loader_unload },
    { { 0x4D445F50U, 0x524F4649U, 0x4C450000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_load, rel_loader_call_mode_main, rel_loader_call_mode_draw, rel_loader_unload },
    { { 0x4D445F49U, 0x4E544552U, 0x56494557U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_load, rel_loader_call_mode_main, rel_loader_call_mode_draw, rel_loader_unload },
    { { 0x4D445F45U, 0x52524F52U, 0x44495350U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, error_disp_init, error_disp_main, error_disp_draw, error_disp_exit },
};

T28 submode_table[VERSION_SELECT(200, 201, 200)] = {
    { { 0x534D445FU, 0x4144565FU, 0x544F5000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x4144565FU, 0x50524F47U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x4144565FU, 0x4C4F474FU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x4144565FU, 0x44454D4FU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x4144565FU, 0x4D454D43U, 0x41524400U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x4144565FU, 0x444D5932U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x4144565FU, 0x444D5933U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x4144565FU, 0x444D5934U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x4144565FU, 0x444D5935U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x4144565FU, 0x444D5936U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x4144565FU, 0x444D5937U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x4144565FU, 0x444D5938U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x4144565FU, 0x424F5454U, 0x4F4D0000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x53454C5FU, 0x544F5000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x53454C5FU, 0x4D4F4445U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x53454C5FU, 0x434F5552U, 0x53450000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x53454C5FU, 0x4D414348U, 0x494E4500U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x53454C5FU, 0x434F4D00U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x53454C5FU, 0x434F4E46U, 0x49470000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x53454C5FU, 0x4D414743U, 0x41524400U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x53454C5FU, 0x43555354U, 0x5F4C4F41U, 0x44000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x53454C5FU, 0x4348414CU, 0x4C454E47U, 0x45525F53U, 0x54414E44U, 0x42590000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x53454C5FU, 0x4348414CU, 0x4C454E47U, 0x45525F57U, 0x41495400U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x53454C5FU, 0x4D414743U, 0x4152445FU, 0x42555900U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x53454C5FU, 0x4D41475FU, 0x4E414D45U, 0x5F494E50U, 0x55540000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x53454C5FU, 0x4D414743U, 0x4152445FU, 0x44415441U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x53454C5FU, 0x43415554U, 0x494F4E00U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x53454C5FU, 0x4D454D43U, 0x4152445FU, 0x43484543U, 0x4B000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x53454C5FU, 0x47414D45U, 0x44415441U, 0x5F4C4F41U, 0x44000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x53454C5FU, 0x43555354U, 0x44415441U, 0x5F4C4F41U, 0x44000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x53454C5FU, 0x4D414743U, 0x4152445FU, 0x53554343U, 0x45454400U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x53454C5FU, 0x43415244U, 0x5F414C4CU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x53454C5FU, 0x53494E47U, 0x4C454348U, 0x45434B00U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x53454C5FU, 0x5245434FU, 0x52440000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x53454C5FU, 0x53544152U, 0x545F594FU, 0x55525F45U, 0x4E47494EU, 0x45000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x53454C5FU, 0x424F5454U, 0x4F4D0000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x47414D45U, 0x5F544F50U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x47414D45U, 0x5F434F55U, 0x5253455FU, 0x494E5452U, 0x4F000000U, 0x00000000U, 0x00000000U }, game_course_intro_init, game_course_intro_main, game_course_intro_exit },
    { { 0x534D445FU, 0x47414D45U, 0x5F435553U, 0x544F4D49U, 0x5A450000U, 0x00000000U, 0x00000000U, 0x00000000U }, game_customize_init, game_customize_main, game_customize_exit },
    { { 0x534D445FU, 0x47414D45U, 0x5F434F55U, 0x5253455FU, 0x56494557U, 0x00000000U, 0x00000000U, 0x00000000U }, game_course_view_init, game_course_view_main, game_course_view_exit },
    { { 0x534D445FU, 0x47414D45U, 0x5F524143U, 0x455F5354U, 0x41525400U, 0x00000000U, 0x00000000U, 0x00000000U }, game_race_start_init, game_race_start_main, game_race_start_exit },
    { { 0x534D445FU, 0x47414D45U, 0x5F524143U, 0x45000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, game_race_init, game_race_main, game_race_exit },
    { { 0x534D445FU, 0x47414D45U, 0x5F524143U, 0x455F5245U, 0x53554C54U, 0x00000000U, 0x00000000U, 0x00000000U }, game_race_result_init, game_race_result_main, game_race_result_exit },
    { { 0x534D445FU, 0x47414D45U, 0x5F464149U, 0x4C5F5245U, 0x53554C54U, 0x00000000U, 0x00000000U, 0x00000000U }, game_fail_result_init, game_fail_result_main, game_fail_result_exit },
    { { 0x534D445FU, 0x47414D45U, 0x5F50494CU, 0x4F54504FU, 0x494E5400U, 0x00000000U, 0x00000000U, 0x00000000U }, game_pilotpoint_init, game_pilotpoint_main, game_pilotpoint_exit },
    { { 0x534D445FU, 0x47414D45U, 0x5F4F5645U, 0x52000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, game_over_init, game_over_main, game_over_exit },
    { { 0x534D445FU, 0x47414D45U, 0x5F544943U, 0x4B455400U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, game_ticket_init, game_ticket_main, game_ticket_exit },
    { { 0x534D445FU, 0x47414D45U, 0x5F444D59U, 0x32000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x47414D45U, 0x5F444D59U, 0x33000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x47414D45U, 0x5F444D59U, 0x34000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x47414D45U, 0x5F424F54U, 0x544F4D00U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x54455354U, 0x5F544F50U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x54455354U, 0x5F4D454EU, 0x55000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x54455354U, 0x5F494E50U, 0x55540000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x54455354U, 0x5F444950U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x54455354U, 0x5F4D4F54U, 0x494F4E00U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x54455354U, 0x5F424954U, 0x4D415000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x54455354U, 0x5F415241U, 0x4D464F4EU, 0x54000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x54455354U, 0x5F535447U, 0x43484B00U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x54455354U, 0x5F434152U, 0x43484B00U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x54455354U, 0x5F4D4F44U, 0x454C0000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x54455354U, 0x5F534F55U, 0x4E440000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x54455354U, 0x5F504859U, 0x53000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x54455354U, 0x5F434C4FU, 0x54480000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x54455354U, 0x5F504152U, 0x54530000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x54455354U, 0x5F4E414DU, 0x455F454EU, 0x54525900U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x54455354U, 0x5F52554EU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x54455354U, 0x5F444D59U, 0x32000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x54455354U, 0x5F444D59U, 0x33000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x54455354U, 0x5F444D59U, 0x34000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x54455354U, 0x5F444D59U, 0x35000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x54455354U, 0x5F444D59U, 0x36000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x54455354U, 0x5F444D59U, 0x37000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x54455354U, 0x5F424F54U, 0x544F4D00U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x4F505449U, 0x4F4E5F54U, 0x4F500000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x4F505449U, 0x4F4E5F4DU, 0x454E5500U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x4F505449U, 0x4F4E5F53U, 0x4156455FU, 0x57414954U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x4F505449U, 0x4F4E5F43U, 0x54524C5FU, 0x4D454E55U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x4F505449U, 0x4F4E5F43U, 0x4152445FU, 0x4D454E55U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x4F505449U, 0x4F4E5F57U, 0x49444500U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
#if VERSION == VERSION_PAL
    { { 0x534D445FU, 0x4F505449U, 0x4F4E5F4CU, 0x414E4755U, 0x41474500U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
#endif
    { { 0x534D445FU, 0x4F505449U, 0x4F4E5F43U, 0x414C4942U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x4F505449U, 0x4F4E5F52U, 0x554D424CU, 0x45000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x4F505449U, 0x4F4E5F50U, 0x43555354U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x4F505449U, 0x4F4E5F43U, 0x4152445FU, 0x4D414E41U, 0x47450000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x4F505449U, 0x4F4E5F43U, 0x4152445FU, 0x47444154U, 0x41000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
#if VERSION != VERSION_PAL
    { { 0x534D445FU, 0x4F505449U, 0x4F4E5F44U, 0x4D593100U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
#endif
    { { 0x534D445FU, 0x4F505449U, 0x4F4E5F44U, 0x4D593200U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x4F505449U, 0x4F4E5F44U, 0x4D593300U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x4F505449U, 0x4F4E5F44U, 0x4D593400U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x4F505449U, 0x4F4E5F44U, 0x4D593500U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x4F505449U, 0x4F4E5F42U, 0x4F54544FU, 0x4D000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x43555354U, 0x5F544F50U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x43555354U, 0x5F4D454EU, 0x55000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x43555354U, 0x5F4D454DU, 0x43415244U, 0x5F534156U, 0x45000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x43555354U, 0x5F4D454DU, 0x43415244U, 0x5F4C4F41U, 0x44000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x43555354U, 0x5F474152U, 0x41474500U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x43555354U, 0x5F465A43U, 0x41525F53U, 0x454C0000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x43555354U, 0x5F474152U, 0x4147455FU, 0x4D454E55U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x43555354U, 0x5F454D42U, 0x5F544F50U, 0x4D454E55U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x43555354U, 0x5F454D42U, 0x5F4D454EU, 0x55000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x43555354U, 0x5F454D42U, 0x5F4D414BU, 0x45520000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x43555354U, 0x5F454D42U, 0x5F50524FU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x43555354U, 0x5F454D42U, 0x5F4D454DU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x43555354U, 0x5F53484FU, 0x505F4D45U, 0x4E550000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x43555354U, 0x5F504153U, 0x54450000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x43555354U, 0x5F4D4143U, 0x48494E45U, 0x5F4E414DU, 0x45000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x43555354U, 0x5F50494CU, 0x4F545F53U, 0x454C0000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x43555354U, 0x5F504152U, 0x54535F43U, 0x55535400U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x43555354U, 0x5F434F4CU, 0x43485F4DU, 0x454E5500U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x43555354U, 0x5F434152U, 0x5F53484FU, 0x505F4D45U, 0x4E550000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x43555354U, 0x5F53484FU, 0x505F544FU, 0x50000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x43555354U, 0x5F495445U, 0x4D5F5348U, 0x4F500000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x43555354U, 0x5F424F54U, 0x544F4D00U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x43415243U, 0x4F4C4348U, 0x475F544FU, 0x50000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x43415243U, 0x4F4C4348U, 0x475F4D45U, 0x4E550000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x43415243U, 0x4F4C4348U, 0x475F5345U, 0x4C434152U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x43415243U, 0x4F4C4348U, 0x475F4C4FU, 0x41440000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x43415243U, 0x4F4C4348U, 0x475F5341U, 0x56450000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x43415243U, 0x4F4C4348U, 0x475F5345U, 0x4C4D4154U, 0x45000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x43415243U, 0x4F4C4348U, 0x475F4348U, 0x47434F4CU, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x43415243U, 0x4F4C4348U, 0x475F455AU, 0x53454C00U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x43415243U, 0x4F4C4348U, 0x475F424FU, 0x54544F4DU, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x41435345U, 0x5455505FU, 0x544F5000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x41435345U, 0x5455505FU, 0x4D4F544FU, 0x52000000U, 0x00000000U, 0x00000000U, 0x00000000U }, ac_setup_motor_init, ac_setup_motor_main, ac_setup_motor_exit },
    { { 0x534D445FU, 0x41435345U, 0x5455505FU, 0x434F4D00U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, ac_setup_com_init, ac_setup_com_main, ac_setup_com_exit },
    { { 0x534D445FU, 0x41435345U, 0x5455505FU, 0x4D414743U, 0x41524400U, 0x00000000U, 0x00000000U, 0x00000000U }, ac_setup_magcard_init, ac_setup_magcard_main, ac_setup_magcard_exit },
    { { 0x534D445FU, 0x41435345U, 0x5455505FU, 0x44494D4DU, 0x434C4541U, 0x52000000U, 0x00000000U, 0x00000000U }, ac_setup_dimmclear_init, ac_setup_dimmclear_main, ac_setup_dimmclear_exit },
    { { 0x534D445FU, 0x41435345U, 0x5455505FU, 0x43414C49U, 0x42524154U, 0x494F4E00U, 0x00000000U, 0x00000000U }, ac_setup_calibration_init, ac_setup_calibration_main, ac_setup_calibration_exit },
    { { 0x534D445FU, 0x41435345U, 0x5455505FU, 0x424F5454U, 0x4F4D0000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x4D4F5649U, 0x455F544FU, 0x50000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x4D4F5649U, 0x455F5445U, 0x53540000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x4D4F5649U, 0x455F4D50U, 0x45470000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x4D4F5649U, 0x455F424FU, 0x54544F4DU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x53544F52U, 0x595F544FU, 0x50000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x53544F52U, 0x595F5354U, 0x41525400U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x53544F52U, 0x595F5345U, 0x4C5F5343U, 0x4E000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x53544F52U, 0x595F4F50U, 0x454E494EU, 0x47000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x53544F52U, 0x595F4D49U, 0x5353494FU, 0x4E000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x53544F52U, 0x595F4341U, 0x525F5345U, 0x5454494EU, 0x47000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x53544F52U, 0x595F5241U, 0x43455F53U, 0x54415254U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x53544F52U, 0x595F5241U, 0x43450000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x53544F52U, 0x595F5241U, 0x43455F52U, 0x4553554CU, 0x54000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x53544F52U, 0x595F5241U, 0x43455F46U, 0x414C4C4FU, 0x55540000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x53544F52U, 0x595F5241U, 0x43455F42U, 0x524F4B45U, 0x4E000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x53544F52U, 0x595F4E45U, 0x58540000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x53544F52U, 0x595F4641U, 0x494C0000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x53544F52U, 0x595F4D4FU, 0x56494500U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x53544F52U, 0x595F454EU, 0x44494E47U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x53544F52U, 0x595F4146U, 0x545F454EU, 0x44494E47U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x53544F52U, 0x595F4741U, 0x4D454F56U, 0x45520000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x53544F52U, 0x595F444DU, 0x59310000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x53544F52U, 0x595F424FU, 0x54544F4DU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x5449544CU, 0x455F544FU, 0x50000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x5449544CU, 0x455F5052U, 0x4F470000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x5449544CU, 0x455F4D45U, 0x4D434152U, 0x44000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x5449544CU, 0x455F4D41U, 0x494E0000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x5449544CU, 0x455F4445U, 0x4D4F0000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x5449544CU, 0x455F4D45U, 0x4E550000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x5449544CU, 0x455F4C4FU, 0x474F0000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x5449544CU, 0x455F5741U, 0x524E494EU, 0x47000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x5449544CU, 0x455F4F50U, 0x45524154U, 0x494F4E00U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x5449544CU, 0x455F5241U, 0x54494E47U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x5449544CU, 0x455F4341U, 0x52440000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x5449544CU, 0x455F5241U, 0x4E4B494EU, 0x47000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x5449544CU, 0x455F4D4FU, 0x56494500U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
#if VERSION == VERSION_PAL
    { { 0x534D445FU, 0x5449544CU, 0x455F5345U, 0x4C35305FU, 0x36300000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
#endif
    { { 0x534D445FU, 0x5449544CU, 0x455F424FU, 0x54544F4DU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x5245504CU, 0x41595F54U, 0x4F500000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x5245504CU, 0x41595F4DU, 0x454E5500U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x5245504CU, 0x41595F57U, 0x41544348U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x5245504CU, 0x41595F57U, 0x41495400U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x5245504CU, 0x41595F42U, 0x4F54544FU, 0x4D000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x50505F54U, 0x4F500000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x50505F50U, 0x52455041U, 0x52450000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x50505F52U, 0x4553554CU, 0x545F504FU, 0x494E5400U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x50505F47U, 0x41524147U, 0x45000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x50505F50U, 0x41535357U, 0x4F524400U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x50505F4DU, 0x41434849U, 0x4E455F47U, 0x45540000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x50505F4DU, 0x454D4341U, 0x52440000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x50505F47U, 0x414D454FU, 0x56455200U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x50505F44U, 0x45535400U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x50505F44U, 0x4D593400U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x50505F42U, 0x4F54544FU, 0x4D000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x57494E5FU, 0x544F5000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x57494E5FU, 0x4D454E55U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x57494E5FU, 0x57494E4EU, 0x494E4700U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x57494E5FU, 0x494E5445U, 0x52564945U, 0x57000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x57494E5FU, 0x52554E4EU, 0x494E4700U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x57494E5FU, 0x504F4449U, 0x554D0000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x57494E5FU, 0x44455354U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x57494E5FU, 0x424F5454U, 0x4F4D0000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x50524F46U, 0x494C455FU, 0x544F5000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x50524F46U, 0x494C455FU, 0x4D454E55U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x44524956U, 0x45525F50U, 0x524F4649U, 0x4C450000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x4D414348U, 0x494E455FU, 0x50524F46U, 0x494C4500U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x4D4F5649U, 0x455F5052U, 0x4F46494CU, 0x45000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x50524F46U, 0x494C455FU, 0x424F5454U, 0x4F4D0000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x494E545FU, 0x544F5000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x494E545FU, 0x4D454E55U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x494E545FU, 0x494E5445U, 0x52564945U, 0x57000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_submode_init, rel_loader_call_submode_main, rel_loader_call_submode_exit },
    { { 0x534D445FU, 0x494E545FU, 0x424F5454U, 0x4F4D0000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
};

SystemCursor system_cursor;

void mode_init(void) {
    mode_current = -1;
    mode_current_submode = -1;
    mode_prev = -1;
    mode_prev_submode = -1;
    mode_next = 0;
    mode_next_submode = -1;
    mode_draw_before_exit = 0;
}

void mode_update(void) {
    
    s16 x;

    if (mode_next != -1) {
        if (mode_current_submode != -1) {
            submode_table[mode_current_submode].exit();
            mode_prev_submode = mode_current_submode;
        }
        if (mode_current != -1) {
            mode_table[mode_current].exit();
            mode_prev = mode_current;
        }
        x = mode_next;
        mode_current = x;
        mode_current_submode = -1;
        mode_next = -1;
        mode_draw_before_exit = 0;
        mode_reset_camera_window();
        mode_table[mode_current].init();
    } else if (mode_next_submode != -1) {
        if (mode_current_submode != -1) {
            submode_table[mode_current_submode].exit();
            mode_prev_submode = mode_current_submode;
        }
        x = mode_next_submode;
        mode_current_submode = x;
        mode_next_submode = -1;
        game_mode_frame_count = 0;
        sels_clear_screen_times();
        submode_table[mode_current_submode].init();
    }

    if (mode_current != -1) {
        mode_table[mode_current].update();
    }

    if (mode_next != -1) {
        if (mode_current_submode != -1) {
            submode_table[mode_current_submode].exit();
            mode_prev_submode = mode_current_submode;
        }
        if (mode_current != -1) {
            mode_table[mode_current].exit();
            mode_prev = mode_current;
        }
        timer_set_main_done();
        timer_set_main_events_done();
        mode_current = -1;
        mode_current_submode = -1;
        return;
    } else if (mode_next_submode != -1) {
        if (mode_current_submode != -1) {
            submode_table[mode_current_submode].exit();
            mode_prev_submode = mode_current_submode;
        }
        x = mode_next_submode;
        mode_current_submode = x;
        mode_next_submode = -1;
        game_mode_frame_count = 0;
        sels_clear_screen_times();
        submode_table[mode_current_submode].init();
    }

    if (mode_current_submode != -1) {
        submode_table[mode_current_submode].main();
    }
    if (mode_draw_before_exit != 0) {
        timer_set_main_done();
        mode_table[mode_current].draw();
    }

    if (mode_current_submode != -1 && (mode_next_submode != -1 || mode_next != -1)) {
        submode_table[mode_current_submode].exit();
        x = mode_next;
        mode_prev_submode = mode_current_submode;
        mode_current_submode = -1;
        if (x != -1 && mode_current != -1) {
            mode_table[mode_current].exit();
            mode_prev = mode_current;
            mode_current = -1;
        }
        if (mode_draw_before_exit == 0) {
            timer_set_main_done();
            timer_set_main_events_done();
            return;
        }
    }
    if (mode_draw_before_exit == 0) {
        timer_set_main_done();
        mode_table[mode_current].draw();
    }
}

void mode_set_draw_before_exit(u32 enable) {
    mode_draw_before_exit = enable;
}

void mode_reset_camera_window(void) {
    camera_set_wide_pers_level(0);
    window_call_hook_3();
}

void mode_submode_error_init(void) {
    s16 submode;
    submode = mode_current_submode;
    OSReport("sub  mode: error %d:%s.\n", submode, ((u8 *)&submode_table + (submode * 44)));
}

void mode_submode_noop_main(void) {
}

void mode_submode_noop_exit(void) {
}

#if VERSION == VERSION_PAL
/* Unknown retail object: 0x18 zero bytes between the error string and _prolog_b's first string in GFZP01. */
u8 mode_unused_pal_zero_block[0x18] = { 0 };
#endif
