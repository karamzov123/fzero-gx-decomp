#include "types.h"
#include "dolphin/os/OSError.h"
#include "version.h"
#include "game/system_cursor.h"
#include "game/mode.h"
typedef void (*Fn)(void);
typedef struct { u32 name[8]; Fn f20; Fn f24; Fn f28; } T28;
typedef struct { u32 name[8]; Fn f20; Fn f24; Fn f28; Fn f2c; } T30;

extern void fn_1_12F194(void);
extern void timer_set_flag_da5(void);
extern void timer_set_flag_da6(void);
extern u32 camera_set_state_flag(u32);
extern u32 window_call_hook_3(u32);
#include "game/game_main.h"

extern void rel_loader_load(void);
extern void rel_loader_call_hook_0(void);
extern void rel_loader_call_hook_1(void);
extern void rel_loader_unload(void);
extern void fn_1_36330(void);
extern void fn_1_36B10(void);
extern void fn_1_37AA8(void);
extern void fn_1_37E98(void);
extern void fn_1_1564D0(void);
extern void fn_1_156510(void);
extern void fn_1_156530(void);
extern void fn_1_156534(void);
extern void fn_1_924(void);
extern void fn_1_950(void);
extern void fn_1_958(void);
extern void fn_1_954(void);
extern void mode_submode_error_init(void);
extern void mode_submode_noop_main(void);
extern void mode_submode_noop_exit(void);
extern void rel_loader_call_hook_2(void);
extern void rel_loader_scene_main(void);
extern void rel_loader_call_hook_3(void);
extern void fn_1_382C4(void);
extern void fn_1_384E8(void);
extern void fn_1_385A4(void);
extern void fn_1_3867C(void);
extern void fn_1_38BBC(void);
extern void fn_1_38CF4(void);
extern void fn_1_3908C(void);
extern void fn_1_391F0(void);
extern void fn_1_39420(void);
extern void fn_1_395CC(void);
extern void fn_1_39C60(void);
extern void fn_1_3A044(void);
extern void fn_1_3A2C4(void);
extern void fn_1_3A330(void);
extern void fn_1_3AEC4(void);
extern void fn_1_3B11C(void);
extern void fn_1_3B7D4(void);
extern void fn_1_3C880(void);
extern void fn_1_3CDB0(void);
extern void fn_1_3CE94(void);
extern void fn_1_3DB9C(void);
extern void fn_1_3E628(void);
extern void fn_1_3E62C(void);
extern void fn_1_3E66C(void);
extern void fn_1_3DDAC(void);
extern void fn_1_3DE80(void);
extern void fn_1_3E5D0(void);
extern void fn_1_3E670(void);
extern void fn_1_3E6D8(void);
extern void fn_1_3EA70(void);
extern void fn_1_156554(void);
extern void fn_1_156558(void);
extern void fn_1_15655C(void);
extern void fn_1_156560(void);
extern void fn_1_156564(void);
extern void fn_1_156568(void);
extern void fn_1_15656C(void);
extern void fn_1_15657C(void);
extern void fn_1_156580(void);
extern void fn_1_156584(void);
extern void fn_1_156588(void);
extern void fn_1_15658C(void);
extern void fn_1_156590(void);
extern void fn_1_156594(void);
extern void fn_1_156598(void);

u32 mode_reset_camera_window(void);

s16 lbl_1_bss_960 = 0;
s16 lbl_1_bss_962 = 0;
s16 lbl_1_bss_964 = 0;
s16 lbl_1_bss_966 = 0;
s16 lbl_1_bss_968 = 0;
s16 lbl_1_bss_96A = 0;
s32 lbl_1_bss_96C = 0;

T30 lbl_1_data_460[18] = {
    { { 0x4D445F41U, 0x44560000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_load, rel_loader_call_hook_0, rel_loader_call_hook_1, rel_loader_unload },
    { { 0x4D445F53U, 0x454C0000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_load, rel_loader_call_hook_0, rel_loader_call_hook_1, rel_loader_unload },
    { { 0x4D445F47U, 0x414D4500U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, fn_1_36330, fn_1_36B10, fn_1_37AA8, fn_1_37E98 },
    { { 0x4D445F4FU, 0x5054494FU, 0x4E000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_load, rel_loader_call_hook_0, rel_loader_call_hook_1, rel_loader_unload },
    { { 0x4D445F54U, 0x45535400U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_load, rel_loader_call_hook_0, rel_loader_call_hook_1, rel_loader_unload },
    { { 0x4D445F43U, 0x5553544FU, 0x4D495A45U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_load, rel_loader_call_hook_0, rel_loader_call_hook_1, rel_loader_unload },
    { { 0x4D445F43U, 0x4152434FU, 0x4C434847U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_load, rel_loader_call_hook_0, rel_loader_call_hook_1, rel_loader_unload },
    { { 0x4D445F41U, 0x43534554U, 0x55500000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, fn_1_1564D0, fn_1_156510, fn_1_156530, fn_1_156534 },
    { { 0x4D445F4DU, 0x4F564945U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_load, rel_loader_call_hook_0, rel_loader_call_hook_1, rel_loader_unload },
    { { 0x4D445F53U, 0x544F5259U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_load, rel_loader_call_hook_0, rel_loader_call_hook_1, rel_loader_unload },
    { { 0x4D445F54U, 0x49544C45U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_load, rel_loader_call_hook_0, rel_loader_call_hook_1, rel_loader_unload },
    { { 0x4D445F54U, 0x4553544DU, 0x4F444500U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_load, rel_loader_call_hook_0, rel_loader_call_hook_1, rel_loader_unload },
    { { 0x4D445F52U, 0x45504C41U, 0x59000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_load, rel_loader_call_hook_0, rel_loader_call_hook_1, rel_loader_unload },
    { { 0x4D445F50U, 0x494C4F54U, 0x504F494EU, 0x54000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_load, rel_loader_call_hook_0, rel_loader_call_hook_1, rel_loader_unload },
    { { 0x4D445F57U, 0x494E4E49U, 0x4E470000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_load, rel_loader_call_hook_0, rel_loader_call_hook_1, rel_loader_unload },
    { { 0x4D445F50U, 0x524F4649U, 0x4C450000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_load, rel_loader_call_hook_0, rel_loader_call_hook_1, rel_loader_unload },
    { { 0x4D445F49U, 0x4E544552U, 0x56494557U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_load, rel_loader_call_hook_0, rel_loader_call_hook_1, rel_loader_unload },
    { { 0x4D445F45U, 0x52524F52U, 0x44495350U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, fn_1_924, fn_1_950, fn_1_958, fn_1_954 },
};

T28 lbl_1_data_7C0[VERSION_SELECT(200, 201, 200)] = {
    { { 0x534D445FU, 0x4144565FU, 0x544F5000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x4144565FU, 0x50524F47U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x4144565FU, 0x4C4F474FU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x4144565FU, 0x44454D4FU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x4144565FU, 0x4D454D43U, 0x41524400U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x4144565FU, 0x444D5932U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x4144565FU, 0x444D5933U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x4144565FU, 0x444D5934U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x4144565FU, 0x444D5935U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x4144565FU, 0x444D5936U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x4144565FU, 0x444D5937U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x4144565FU, 0x444D5938U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x4144565FU, 0x424F5454U, 0x4F4D0000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x53454C5FU, 0x544F5000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x53454C5FU, 0x4D4F4445U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x53454C5FU, 0x434F5552U, 0x53450000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x53454C5FU, 0x4D414348U, 0x494E4500U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x53454C5FU, 0x434F4D00U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x53454C5FU, 0x434F4E46U, 0x49470000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x53454C5FU, 0x4D414743U, 0x41524400U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x53454C5FU, 0x43555354U, 0x5F4C4F41U, 0x44000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x53454C5FU, 0x4348414CU, 0x4C454E47U, 0x45525F53U, 0x54414E44U, 0x42590000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x53454C5FU, 0x4348414CU, 0x4C454E47U, 0x45525F57U, 0x41495400U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x53454C5FU, 0x4D414743U, 0x4152445FU, 0x42555900U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x53454C5FU, 0x4D41475FU, 0x4E414D45U, 0x5F494E50U, 0x55540000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x53454C5FU, 0x4D414743U, 0x4152445FU, 0x44415441U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x53454C5FU, 0x43415554U, 0x494F4E00U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x53454C5FU, 0x4D454D43U, 0x4152445FU, 0x43484543U, 0x4B000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x53454C5FU, 0x47414D45U, 0x44415441U, 0x5F4C4F41U, 0x44000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x53454C5FU, 0x43555354U, 0x44415441U, 0x5F4C4F41U, 0x44000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x53454C5FU, 0x4D414743U, 0x4152445FU, 0x53554343U, 0x45454400U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x53454C5FU, 0x43415244U, 0x5F414C4CU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x53454C5FU, 0x53494E47U, 0x4C454348U, 0x45434B00U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x53454C5FU, 0x5245434FU, 0x52440000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x53454C5FU, 0x53544152U, 0x545F594FU, 0x55525F45U, 0x4E47494EU, 0x45000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x53454C5FU, 0x424F5454U, 0x4F4D0000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x47414D45U, 0x5F544F50U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x47414D45U, 0x5F434F55U, 0x5253455FU, 0x494E5452U, 0x4F000000U, 0x00000000U, 0x00000000U }, fn_1_382C4, fn_1_384E8, fn_1_385A4 },
    { { 0x534D445FU, 0x47414D45U, 0x5F435553U, 0x544F4D49U, 0x5A450000U, 0x00000000U, 0x00000000U, 0x00000000U }, fn_1_3867C, fn_1_38BBC, fn_1_38CF4 },
    { { 0x534D445FU, 0x47414D45U, 0x5F434F55U, 0x5253455FU, 0x56494557U, 0x00000000U, 0x00000000U, 0x00000000U }, fn_1_3908C, fn_1_391F0, fn_1_39420 },
    { { 0x534D445FU, 0x47414D45U, 0x5F524143U, 0x455F5354U, 0x41525400U, 0x00000000U, 0x00000000U, 0x00000000U }, fn_1_395CC, fn_1_39C60, fn_1_3A044 },
    { { 0x534D445FU, 0x47414D45U, 0x5F524143U, 0x45000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, fn_1_3A2C4, fn_1_3A330, fn_1_3AEC4 },
    { { 0x534D445FU, 0x47414D45U, 0x5F524143U, 0x455F5245U, 0x53554C54U, 0x00000000U, 0x00000000U, 0x00000000U }, fn_1_3B11C, fn_1_3B7D4, fn_1_3C880 },
    { { 0x534D445FU, 0x47414D45U, 0x5F464149U, 0x4C5F5245U, 0x53554C54U, 0x00000000U, 0x00000000U, 0x00000000U }, fn_1_3CDB0, fn_1_3CE94, fn_1_3DB9C },
    { { 0x534D445FU, 0x47414D45U, 0x5F50494CU, 0x4F54504FU, 0x494E5400U, 0x00000000U, 0x00000000U, 0x00000000U }, fn_1_3E628, fn_1_3E62C, fn_1_3E66C },
    { { 0x534D445FU, 0x47414D45U, 0x5F4F5645U, 0x52000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, fn_1_3DDAC, fn_1_3DE80, fn_1_3E5D0 },
    { { 0x534D445FU, 0x47414D45U, 0x5F544943U, 0x4B455400U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, fn_1_3E670, fn_1_3E6D8, fn_1_3EA70 },
    { { 0x534D445FU, 0x47414D45U, 0x5F444D59U, 0x32000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x47414D45U, 0x5F444D59U, 0x33000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x47414D45U, 0x5F444D59U, 0x34000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x47414D45U, 0x5F424F54U, 0x544F4D00U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x54455354U, 0x5F544F50U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x54455354U, 0x5F4D454EU, 0x55000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x54455354U, 0x5F494E50U, 0x55540000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x54455354U, 0x5F444950U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x54455354U, 0x5F4D4F54U, 0x494F4E00U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x54455354U, 0x5F424954U, 0x4D415000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x54455354U, 0x5F415241U, 0x4D464F4EU, 0x54000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x54455354U, 0x5F535447U, 0x43484B00U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x54455354U, 0x5F434152U, 0x43484B00U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x54455354U, 0x5F4D4F44U, 0x454C0000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x54455354U, 0x5F534F55U, 0x4E440000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x54455354U, 0x5F504859U, 0x53000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x54455354U, 0x5F434C4FU, 0x54480000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x54455354U, 0x5F504152U, 0x54530000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x54455354U, 0x5F4E414DU, 0x455F454EU, 0x54525900U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x54455354U, 0x5F52554EU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x54455354U, 0x5F444D59U, 0x32000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x54455354U, 0x5F444D59U, 0x33000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x54455354U, 0x5F444D59U, 0x34000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x54455354U, 0x5F444D59U, 0x35000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x54455354U, 0x5F444D59U, 0x36000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x54455354U, 0x5F444D59U, 0x37000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x54455354U, 0x5F424F54U, 0x544F4D00U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x4F505449U, 0x4F4E5F54U, 0x4F500000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x4F505449U, 0x4F4E5F4DU, 0x454E5500U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x4F505449U, 0x4F4E5F53U, 0x4156455FU, 0x57414954U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x4F505449U, 0x4F4E5F43U, 0x54524C5FU, 0x4D454E55U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x4F505449U, 0x4F4E5F43U, 0x4152445FU, 0x4D454E55U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x4F505449U, 0x4F4E5F57U, 0x49444500U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
#if VERSION == VERSION_PAL
    { { 0x534D445FU, 0x4F505449U, 0x4F4E5F4CU, 0x414E4755U, 0x41474500U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
#endif
    { { 0x534D445FU, 0x4F505449U, 0x4F4E5F43U, 0x414C4942U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x4F505449U, 0x4F4E5F52U, 0x554D424CU, 0x45000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x4F505449U, 0x4F4E5F50U, 0x43555354U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x4F505449U, 0x4F4E5F43U, 0x4152445FU, 0x4D414E41U, 0x47450000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x4F505449U, 0x4F4E5F43U, 0x4152445FU, 0x47444154U, 0x41000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
#if VERSION != VERSION_PAL
    { { 0x534D445FU, 0x4F505449U, 0x4F4E5F44U, 0x4D593100U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
#endif
    { { 0x534D445FU, 0x4F505449U, 0x4F4E5F44U, 0x4D593200U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x4F505449U, 0x4F4E5F44U, 0x4D593300U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x4F505449U, 0x4F4E5F44U, 0x4D593400U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x4F505449U, 0x4F4E5F44U, 0x4D593500U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x4F505449U, 0x4F4E5F42U, 0x4F54544FU, 0x4D000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x43555354U, 0x5F544F50U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x43555354U, 0x5F4D454EU, 0x55000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x43555354U, 0x5F4D454DU, 0x43415244U, 0x5F534156U, 0x45000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x43555354U, 0x5F4D454DU, 0x43415244U, 0x5F4C4F41U, 0x44000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x43555354U, 0x5F474152U, 0x41474500U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x43555354U, 0x5F465A43U, 0x41525F53U, 0x454C0000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x43555354U, 0x5F474152U, 0x4147455FU, 0x4D454E55U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x43555354U, 0x5F454D42U, 0x5F544F50U, 0x4D454E55U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x43555354U, 0x5F454D42U, 0x5F4D454EU, 0x55000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x43555354U, 0x5F454D42U, 0x5F4D414BU, 0x45520000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x43555354U, 0x5F454D42U, 0x5F50524FU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x43555354U, 0x5F454D42U, 0x5F4D454DU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x43555354U, 0x5F53484FU, 0x505F4D45U, 0x4E550000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x43555354U, 0x5F504153U, 0x54450000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x43555354U, 0x5F4D4143U, 0x48494E45U, 0x5F4E414DU, 0x45000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x43555354U, 0x5F50494CU, 0x4F545F53U, 0x454C0000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x43555354U, 0x5F504152U, 0x54535F43U, 0x55535400U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x43555354U, 0x5F434F4CU, 0x43485F4DU, 0x454E5500U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x43555354U, 0x5F434152U, 0x5F53484FU, 0x505F4D45U, 0x4E550000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x43555354U, 0x5F53484FU, 0x505F544FU, 0x50000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x43555354U, 0x5F495445U, 0x4D5F5348U, 0x4F500000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x43555354U, 0x5F424F54U, 0x544F4D00U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x43415243U, 0x4F4C4348U, 0x475F544FU, 0x50000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x43415243U, 0x4F4C4348U, 0x475F4D45U, 0x4E550000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x43415243U, 0x4F4C4348U, 0x475F5345U, 0x4C434152U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x43415243U, 0x4F4C4348U, 0x475F4C4FU, 0x41440000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x43415243U, 0x4F4C4348U, 0x475F5341U, 0x56450000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x43415243U, 0x4F4C4348U, 0x475F5345U, 0x4C4D4154U, 0x45000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x43415243U, 0x4F4C4348U, 0x475F4348U, 0x47434F4CU, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x43415243U, 0x4F4C4348U, 0x475F455AU, 0x53454C00U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x43415243U, 0x4F4C4348U, 0x475F424FU, 0x54544F4DU, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x41435345U, 0x5455505FU, 0x544F5000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x41435345U, 0x5455505FU, 0x4D4F544FU, 0x52000000U, 0x00000000U, 0x00000000U, 0x00000000U }, fn_1_156554, fn_1_156558, fn_1_15655C },
    { { 0x534D445FU, 0x41435345U, 0x5455505FU, 0x434F4D00U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, fn_1_156560, fn_1_156564, fn_1_156568 },
    { { 0x534D445FU, 0x41435345U, 0x5455505FU, 0x4D414743U, 0x41524400U, 0x00000000U, 0x00000000U, 0x00000000U }, fn_1_15656C, fn_1_15657C, fn_1_156580 },
    { { 0x534D445FU, 0x41435345U, 0x5455505FU, 0x44494D4DU, 0x434C4541U, 0x52000000U, 0x00000000U, 0x00000000U }, fn_1_156584, fn_1_156588, fn_1_15658C },
    { { 0x534D445FU, 0x41435345U, 0x5455505FU, 0x43414C49U, 0x42524154U, 0x494F4E00U, 0x00000000U, 0x00000000U }, fn_1_156590, fn_1_156594, fn_1_156598 },
    { { 0x534D445FU, 0x41435345U, 0x5455505FU, 0x424F5454U, 0x4F4D0000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x4D4F5649U, 0x455F544FU, 0x50000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x4D4F5649U, 0x455F5445U, 0x53540000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x4D4F5649U, 0x455F4D50U, 0x45470000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x4D4F5649U, 0x455F424FU, 0x54544F4DU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x53544F52U, 0x595F544FU, 0x50000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x53544F52U, 0x595F5354U, 0x41525400U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x53544F52U, 0x595F5345U, 0x4C5F5343U, 0x4E000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x53544F52U, 0x595F4F50U, 0x454E494EU, 0x47000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x53544F52U, 0x595F4D49U, 0x5353494FU, 0x4E000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x53544F52U, 0x595F4341U, 0x525F5345U, 0x5454494EU, 0x47000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x53544F52U, 0x595F5241U, 0x43455F53U, 0x54415254U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x53544F52U, 0x595F5241U, 0x43450000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x53544F52U, 0x595F5241U, 0x43455F52U, 0x4553554CU, 0x54000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x53544F52U, 0x595F5241U, 0x43455F46U, 0x414C4C4FU, 0x55540000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x53544F52U, 0x595F5241U, 0x43455F42U, 0x524F4B45U, 0x4E000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x53544F52U, 0x595F4E45U, 0x58540000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x53544F52U, 0x595F4641U, 0x494C0000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x53544F52U, 0x595F4D4FU, 0x56494500U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x53544F52U, 0x595F454EU, 0x44494E47U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x53544F52U, 0x595F4146U, 0x545F454EU, 0x44494E47U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x53544F52U, 0x595F4741U, 0x4D454F56U, 0x45520000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x53544F52U, 0x595F444DU, 0x59310000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x53544F52U, 0x595F424FU, 0x54544F4DU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x5449544CU, 0x455F544FU, 0x50000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x5449544CU, 0x455F5052U, 0x4F470000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x5449544CU, 0x455F4D45U, 0x4D434152U, 0x44000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x5449544CU, 0x455F4D41U, 0x494E0000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x5449544CU, 0x455F4445U, 0x4D4F0000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x5449544CU, 0x455F4D45U, 0x4E550000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x5449544CU, 0x455F4C4FU, 0x474F0000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x5449544CU, 0x455F5741U, 0x524E494EU, 0x47000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x5449544CU, 0x455F4F50U, 0x45524154U, 0x494F4E00U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x5449544CU, 0x455F5241U, 0x54494E47U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x5449544CU, 0x455F4341U, 0x52440000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x5449544CU, 0x455F5241U, 0x4E4B494EU, 0x47000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x5449544CU, 0x455F4D4FU, 0x56494500U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
#if VERSION == VERSION_PAL
    { { 0x534D445FU, 0x5449544CU, 0x455F5345U, 0x4C35305FU, 0x36300000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
#endif
    { { 0x534D445FU, 0x5449544CU, 0x455F424FU, 0x54544F4DU, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x5245504CU, 0x41595F54U, 0x4F500000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x5245504CU, 0x41595F4DU, 0x454E5500U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x5245504CU, 0x41595F57U, 0x41544348U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x5245504CU, 0x41595F57U, 0x41495400U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x5245504CU, 0x41595F42U, 0x4F54544FU, 0x4D000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x50505F54U, 0x4F500000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x50505F50U, 0x52455041U, 0x52450000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x50505F52U, 0x4553554CU, 0x545F504FU, 0x494E5400U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x50505F47U, 0x41524147U, 0x45000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x50505F50U, 0x41535357U, 0x4F524400U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x50505F4DU, 0x41434849U, 0x4E455F47U, 0x45540000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x50505F4DU, 0x454D4341U, 0x52440000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x50505F47U, 0x414D454FU, 0x56455200U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x50505F44U, 0x45535400U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x50505F44U, 0x4D593400U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x50505F42U, 0x4F54544FU, 0x4D000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x57494E5FU, 0x544F5000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x57494E5FU, 0x4D454E55U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x57494E5FU, 0x57494E4EU, 0x494E4700U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x57494E5FU, 0x494E5445U, 0x52564945U, 0x57000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x57494E5FU, 0x52554E4EU, 0x494E4700U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x57494E5FU, 0x504F4449U, 0x554D0000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x57494E5FU, 0x44455354U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x57494E5FU, 0x424F5454U, 0x4F4D0000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x50524F46U, 0x494C455FU, 0x544F5000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x50524F46U, 0x494C455FU, 0x4D454E55U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x44524956U, 0x45525F50U, 0x524F4649U, 0x4C450000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x4D414348U, 0x494E455FU, 0x50524F46U, 0x494C4500U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x4D4F5649U, 0x455F5052U, 0x4F46494CU, 0x45000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x50524F46U, 0x494C455FU, 0x424F5454U, 0x4F4D0000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x494E545FU, 0x544F5000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
    { { 0x534D445FU, 0x494E545FU, 0x4D454E55U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x494E545FU, 0x494E5445U, 0x52564945U, 0x57000000U, 0x00000000U, 0x00000000U, 0x00000000U }, rel_loader_call_hook_2, rel_loader_scene_main, rel_loader_call_hook_3 },
    { { 0x534D445FU, 0x494E545FU, 0x424F5454U, 0x4F4D0000U, 0x00000000U, 0x00000000U, 0x00000000U, 0x00000000U }, mode_submode_error_init, mode_submode_noop_main, mode_submode_noop_exit },
};

SystemCursor lbl_1_bss_970;

void mode_init(void) {
    lbl_1_bss_960 = -1;
    lbl_1_bss_962 = -1;
    lbl_1_bss_964 = -1;
    lbl_1_bss_966 = -1;
    lbl_1_bss_968 = 0;
    lbl_1_bss_96A = -1;
    lbl_1_bss_96C = 0;
}

void mode_update(void) {
    
    s16 x;

    if (lbl_1_bss_968 != -1) {
        if (lbl_1_bss_962 != -1) {
            lbl_1_data_7C0[lbl_1_bss_962].f28();
            lbl_1_bss_966 = lbl_1_bss_962;
        }
        if (lbl_1_bss_960 != -1) {
            lbl_1_data_460[lbl_1_bss_960].f2c();
            lbl_1_bss_964 = lbl_1_bss_960;
        }
        x = lbl_1_bss_968;
        lbl_1_bss_960 = x;
        lbl_1_bss_962 = -1;
        lbl_1_bss_968 = -1;
        lbl_1_bss_96C = 0;
        mode_reset_camera_window();
        lbl_1_data_460[lbl_1_bss_960].f20();
    } else if (lbl_1_bss_96A != -1) {
        if (lbl_1_bss_962 != -1) {
            lbl_1_data_7C0[lbl_1_bss_962].f28();
            lbl_1_bss_966 = lbl_1_bss_962;
        }
        x = lbl_1_bss_96A;
        lbl_1_bss_962 = x;
        lbl_1_bss_96A = -1;
        lbl_801A66C0 = 0;
        fn_1_12F194();
        lbl_1_data_7C0[lbl_1_bss_962].f20();
    }

    if (lbl_1_bss_960 != -1) {
        lbl_1_data_460[lbl_1_bss_960].f24();
    }

    if (lbl_1_bss_968 != -1) {
        if (lbl_1_bss_962 != -1) {
            lbl_1_data_7C0[lbl_1_bss_962].f28();
            lbl_1_bss_966 = lbl_1_bss_962;
        }
        if (lbl_1_bss_960 != -1) {
            lbl_1_data_460[lbl_1_bss_960].f2c();
            lbl_1_bss_964 = lbl_1_bss_960;
        }
        timer_set_flag_da5();
        timer_set_flag_da6();
        lbl_1_bss_960 = -1;
        lbl_1_bss_962 = -1;
        return;
    } else if (lbl_1_bss_96A != -1) {
        if (lbl_1_bss_962 != -1) {
            lbl_1_data_7C0[lbl_1_bss_962].f28();
            lbl_1_bss_966 = lbl_1_bss_962;
        }
        x = lbl_1_bss_96A;
        lbl_1_bss_962 = x;
        lbl_1_bss_96A = -1;
        lbl_801A66C0 = 0;
        fn_1_12F194();
        lbl_1_data_7C0[lbl_1_bss_962].f20();
    }

    if (lbl_1_bss_962 != -1) {
        lbl_1_data_7C0[lbl_1_bss_962].f24();
    }
    if (lbl_1_bss_96C != 0) {
        timer_set_flag_da5();
        lbl_1_data_460[lbl_1_bss_960].f28();
    }

    if (lbl_1_bss_962 != -1 && (lbl_1_bss_96A != -1 || lbl_1_bss_968 != -1)) {
        lbl_1_data_7C0[lbl_1_bss_962].f28();
        x = lbl_1_bss_968;
        lbl_1_bss_966 = lbl_1_bss_962;
        lbl_1_bss_962 = -1;
        if (x != -1 && lbl_1_bss_960 != -1) {
            lbl_1_data_460[lbl_1_bss_960].f2c();
            lbl_1_bss_964 = lbl_1_bss_960;
            lbl_1_bss_960 = -1;
        }
        if (lbl_1_bss_96C == 0) {
            timer_set_flag_da5();
            timer_set_flag_da6();
            return;
        }
    }
    if (lbl_1_bss_96C == 0) {
        timer_set_flag_da5();
        lbl_1_data_460[lbl_1_bss_960].f28();
    }
}

void mode_set_draw_flag(u32 arg0) {
    lbl_1_bss_96C = arg0;
}

u32 mode_reset_camera_window(void) {
    u32 t0;
    t0 = camera_set_state_flag(0);
    return window_call_hook_3(t0);
}

void mode_submode_error_init(void) {
    s16 v0;
    v0 = lbl_1_bss_962;
    OSReport("sub  mode: error %d:%s.\n", v0, ((u8 *)&lbl_1_data_7C0 + (v0 * 44)));
}

void mode_submode_noop_main(void) {
}

void mode_submode_noop_exit(void) {
}

#if VERSION == VERSION_PAL
/* Unknown retail object: 0x18 zero bytes between the error string and _prolog_b's first string in GFZP01. */
u8 mode_unknown_2AC8[0x18] = { 0 };
#endif
