#include "minmax.h"
#include "types.h"
#include "game/game_progress.h"
#include "dol/mem_util.h"
#include "msl/string.h"
#include "rel/main_rel/heap.h"
#include "version.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/ranking.h"
#include "rel/main_rel/rank_entries.h"
#include "rel/main_rel/credit_line.h"

extern void alloc_recreate_main_heap(void);
#include "game/mode.h"
#include "rel/main_rel/sel_static_api.h"
#include "rel/main_rel/sound_api.h"
#include "game/car_id.h"

extern u8 ac_setup_magcard_state[8];
extern void force_effect_start_spring(void *);
extern void force_effect_play_test_pulse();
extern void LGStopForceEffect();
extern s32 LGDestroyForceEffect(u32 handle);

extern void force_effect_start_spring(void *entry);

extern void force_effect_stop_all_but_spring(void *entry);
extern s32 ranking_get_course_records(u32 id, TimeRecord *time, TimeRecord *max_speed, TimeRecord *best_lap);
extern TimeRecord ranking_top_record;


/* --- Owned .data --- */
char ranking_str_file_name[10] __attribute__((aligned(8))) = "ranking.c";
char ranking_str_asterisks[9] __attribute__((aligned(4))) = "********";

u8 ranking_force_effect_table[8] __attribute__((aligned(4))) = {
    0x02U, 0x03U, 0x04U, 0x05U, 0x06U, 0x00U, 0x00U, 0x00U
};

char staff_credit_str_staff_credits[] __attribute__((aligned(4))) = "STAFF CREDITS";
char staff_credit_str_producer[] __attribute__((aligned(4))) = "PRODUCER";
char staff_credit_str_toshihiro_nagoshi[] __attribute__((aligned(4))) = "TOSHIHIRO NAGOSHI";
char staff_credit_str_director[] __attribute__((aligned(4))) = "DIRECTOR";
char staff_credit_str_hiroyuki_sakamoto[] __attribute__((aligned(4))) = "HIROYUKI SAKAMOTO";
char staff_credit_str_program_director[] __attribute__((aligned(4))) = "PROGRAM DIRECTOR";
char staff_credit_str_tetsuya_kaku[] __attribute__((aligned(4))) = "TETSUYA KAKU";
char staff_credit_str_course_design_director[] __attribute__((aligned(4))) = "COURSE DESIGN DIRECTOR";
char staff_credit_str_junichi_yamada[] __attribute__((aligned(4))) = "JUNICHI YAMADA";
char staff_credit_str_stage_design_director[] __attribute__((aligned(4))) = "STAGE DESIGN DIRECTOR";
char staff_credit_str_daisuke_sato[] __attribute__((aligned(4))) = "DAISUKE SATO";
char staff_credit_str_motion_design_director[] __attribute__((aligned(4))) = "MOTION DESIGN DIRECTOR";
char staff_credit_str_manabu_tsukamoto[] __attribute__((aligned(4))) = "MANABU TSUKAMOTO";
char staff_credit_str_character_design_director[] __attribute__((aligned(4))) = "CHARACTER DESIGN DIRECTOR";
char staff_credit_str_sanae_takeda[] __attribute__((aligned(4))) = "SANAE TAKEDA";
char staff_credit_str_programmers[] __attribute__((aligned(4))) = "PROGRAMMERS";
char staff_credit_str_yoshinori_suzuki[] __attribute__((aligned(4))) = "YOSHINORI SUZUKI";
char staff_credit_str_naohiro_hirao[] __attribute__((aligned(4))) = "NAOHIRO HIRAO";
char staff_credit_str_yutaka_ito[] __attribute__((aligned(4))) = "YUTAKA ITO";
char staff_credit_str_kazunori_oyama[] __attribute__((aligned(4))) = "KAZUNORI OYAMA";
char staff_credit_str_norio_haga[] __attribute__((aligned(4))) = "NORIO HAGA";
char staff_credit_str_hirohito_horino[] __attribute__((aligned(4))) = "HIROHITO HORINO";
char staff_credit_str_kouji_tokieda[] __attribute__((aligned(4))) = "KOUJI TOKIEDA";
char staff_credit_str_nobuyuki_miura[] __attribute__((aligned(4))) = "NOBUYUKI MIURA";
char staff_credit_str_shoji_katsuragawa[] __attribute__((aligned(4))) = "SHOJI KATSURAGAWA";
char staff_credit_str_toyo_teramoto[] __attribute__((aligned(4))) = "TOYO TERAMOTO";
char staff_credit_str_character_machine_designers[] __attribute__((aligned(4))) = "CHARACTER & MACHINE DESIGNERS";
char staff_credit_str_toshihiro_fujimaki[] __attribute__((aligned(4))) = "TOSHIHIRO FUJIMAKI";
char staff_credit_str_jun_yukawa[] __attribute__((aligned(4))) = "JUN YUKAWA";
char staff_credit_str_naoki_someya[] __attribute__((aligned(4))) = "NAOKI SOMEYA";
char staff_credit_str_michihiko_hatoyama[] __attribute__((aligned(4))) = "MICHIHIKO HATOYAMA";
char staff_credit_str_stage_designers[] __attribute__((aligned(4))) = "STAGE DESIGNERS";
char staff_credit_str_yukio_oda[] __attribute__((aligned(4))) = "YUKIO ODA";
char staff_credit_str_ken_ichiro_yasutomi[] __attribute__((aligned(4))) = "KEN-ICHIRO YASUTOMI";
char staff_credit_str_nobuaki_mitake[] __attribute__((aligned(4))) = "NOBUAKI MITAKE";
char staff_credit_str_mari_sasaki[] __attribute__((aligned(4))) = "MARI SASAKI";
char staff_credit_str_miho_nakamura[] __attribute__((aligned(4))) = "MIHO NAKAMURA";
char staff_credit_str_hiroki_koike[] __attribute__((aligned(4))) = "HIROKI KOIKE";
char staff_credit_str_avant_inc_note[] __attribute__((aligned(4))) = "    (AVANT Inc.)";
char staff_credit_str_eiko_takahashi[] __attribute__((aligned(4))) = "EIKO TAKAHASHI";
char staff_credit_str_motion_designers[] __attribute__((aligned(4))) = "MOTION DESIGNERS";
char staff_credit_str_michio_shirako[] __attribute__((aligned(4))) = "MICHIO SHIRAKO";
char staff_credit_str_kentaro_nina[] __attribute__((aligned(4))) = "KENTARO NINA";
char staff_credit_str_takayuki_sorimachi[] __attribute__((aligned(4))) = "TAKAYUKI SORIMACHI";
char staff_credit_str_2d_graphics_designers[] __attribute__((aligned(4))) = "2D GRAPHICS DESIGNERS";
char staff_credit_str_chigaku_fukuhara[] __attribute__((aligned(4))) = "CHIGAKU FUKUHARA";
char staff_credit_str_saizo_nagai[] __attribute__((aligned(4))) = "SAIZO NAGAI";
char staff_credit_str_planners[] __attribute__((aligned(4))) = "PLANNERS";
char staff_credit_str_eigo_kasahara[] __attribute__((aligned(4))) = "EIGO KASAHARA";
char staff_credit_str_takeshi_oguchi[] __attribute__((aligned(4))) = "TAKESHI OGUCHI";
char staff_credit_str_music[] __attribute__((aligned(4))) = "MUSIC";
char staff_credit_str_hidenori_shoji[] __attribute__((aligned(4))) = "HIDENORI SHOJI";
char staff_credit_str_music_engineer[] __attribute__((aligned(4))) = "MUSIC ENGINEER";
char staff_credit_str_mixed_by[] __attribute__((aligned(4))) = "MIXED BY";
char staff_credit_str_leftbrown[] __attribute__((aligned(4))) = " LEFTBROWN";
char staff_credit_str_mixed_at[] __attribute__((aligned(4))) = "MIXED AT";
char staff_credit_str_musica_technology_ltd[] __attribute__((aligned(4))) = " MUSICA TECHNOLOGY LTD.";
char staff_credit_str_theme_songs_for_the_characters[] __attribute__((aligned(4))) = "THEME SONGS FOR THE CHARACTERS";
char staff_credit_str_composed_by[] __attribute__((aligned(4))) = "COMPOSED BY";
char staff_credit_str_daiki_kasho[] __attribute__((aligned(4))) = " DAIKI KASHO";
char staff_credit_str_lyrics_by[] __attribute__((aligned(4))) = "LYRICS BY";
char staff_credit_str_alan_bray[] __attribute__((aligned(4))) = " ALAN BRAY";
#if VERSION != VERSION_JPN
char staff_credit_str_sound_effects[] __attribute__((aligned(4))) = "SOUND EFFECTS";
#else
char staff_credit_str_sound_effects[] __attribute__((aligned(4))) = "SOUND EFFECT";
#endif
char staff_credit_str_haruyoshi_tomita[] __attribute__((aligned(4))) = "HARUYOSHI TOMITA";
char staff_credit_str_publicity[] __attribute__((aligned(4))) = "PUBLICITY";
char staff_credit_str_koji_ueda[] __attribute__((aligned(4))) = "KOJI UEDA";
char staff_credit_str_masae_ohtoshi[] __attribute__((aligned(4))) = "MASAE OHTOSHI";
char staff_credit_str_publicity_designers[] __attribute__((aligned(4))) = "PUBLICITY DESIGNERS";
char staff_credit_str_akira_yamanaka[] __attribute__((aligned(4))) = "AKIRA YAMANAKA";
char staff_credit_str_akiko_yoshizawa[] __attribute__((aligned(4))) = "AKIKO YOSHIZAWA";
char staff_credit_str_movie_producer[] __attribute__((aligned(4))) = "MOVIE PRODUCER";
char staff_credit_str_yoshimi_fujii[] __attribute__((aligned(4))) = "YOSHIMI FUJII";
char staff_credit_str_movie_directors[] __attribute__((aligned(4))) = "MOVIE DIRECTORS";
char staff_credit_str_toshihiko_kawai[] __attribute__((aligned(4))) = "TOSHIHIKO KAWAI";
char staff_credit_str_atsushi_abe[] __attribute__((aligned(4))) = "ATSUSHI ABE";
char staff_credit_str_shimmei_kawahara[] __attribute__((aligned(4))) = "SHIMMEI KAWAHARA";
char staff_credit_str_movie_production[] __attribute__((aligned(4))) = "MOVIE PRODUCTION";
char staff_credit_str_avant_inc[] __attribute__((aligned(4))) = "AVANT Inc.";
char staff_credit_str_digital_media_lab_inc[] __attribute__((aligned(4))) = "DIGITAL MEDIA LAB.,Inc.";
char staff_credit_str_wilco_dream_studio_inc[] __attribute__((aligned(4))) = "WILCO DREAM STUDIO Inc.";
char staff_credit_str_nice_day_inc[] __attribute__((aligned(4))) = "NICE+DAY Inc.";
char staff_credit_str_nova_inc[] __attribute__((aligned(4))) = "NOVA Inc.";
char staff_credit_str_thanks_to[] __attribute__((aligned(4))) = "THANKS TO";
char staff_credit_str_kazuhiro_izaki[] __attribute__((aligned(4))) = "KAZUHIRO IZAKI";
char staff_credit_str_yukinobu_arikawa[] __attribute__((aligned(4))) = "YUKINOBU ARIKAWA";
char staff_credit_str_sakae_osumi[] __attribute__((aligned(4))) = "SAKAE OSUMI";
char staff_credit_str_nintendo[] __attribute__((aligned(4))) = "NINTENDO";
char staff_credit_str_shigeru_miyamoto[] __attribute__((aligned(4))) = "SHIGERU MIYAMOTO";
char staff_credit_str_supervisor[] __attribute__((aligned(4))) = "SUPERVISOR";
char staff_credit_str_takaya_imamura[] __attribute__((aligned(4))) = "TAKAYA IMAMURA";
#if VERSION != VERSION_PAL
char staff_credit_str_coordinator[] __attribute__((aligned(4))) = "COORDINATOR";
#else
char staff_credit_str_coordinator[] __attribute__((aligned(4))) = "COORDINATION";
#endif
char staff_credit_str_kenshiro_ueda[] __attribute__((aligned(4))) = "KENSHIRO UEDA";
char staff_credit_str_takeshi_furuta[] __attribute__((aligned(4))) = "TAKESHI FURUTA";
char staff_credit_str_project_management[] __attribute__((aligned(4))) = "PROJECT MANAGEMENT";
char staff_credit_str_kenji_miki[] __attribute__((aligned(4))) = "KENJI MIKI";
char staff_credit_str_technical_support[] __attribute__((aligned(4))) = "TECHNICAL SUPPORT";
char staff_credit_str_hironobu_kakui[] __attribute__((aligned(4))) = "HIRONOBU KAKUI";
#if VERSION != VERSION_PAL
char staff_credit_str_yoshihito_ikebata[] __attribute__((aligned(4))) = "YOSHIHITO IKEBATA";
#endif
#if VERSION == VERSION_USA
char staff_credit_str_north_american_localization[] __attribute__((aligned(4))) = "NORTH AMERICAN LOCALIZATION";
#endif
#if VERSION == VERSION_PAL
char credit_toru_inage[] __attribute__((aligned(4))) = "TORU INAGE";
char credit_european_localization[] __attribute__((aligned(4))) = "EUROPEAN LOCALIZATION";
char credit_product_localization_team[] __attribute__((aligned(4))) = "PRODUCT LOCALIZATION TEAM";
char credit_andy_fey[] __attribute__((aligned(4))) = "ANDY FEY";
char credit_english_text[] __attribute__((aligned(4))) = "ENGLISH TEXT";
#endif
#if VERSION != VERSION_JPN
char staff_credit_str_william_barnes[] __attribute__((aligned(4))) = "WILLIAM BARNES";
char staff_credit_str_nate_bihldorff[] __attribute__((aligned(4))) = "NATE BIHLDORFF";
#endif
#if VERSION == VERSION_USA
char staff_credit_str_localization_management[] __attribute__((aligned(4))) = "LOCALIZATION MANAGEMENT";
char staff_credit_str_jeff_miller[] __attribute__((aligned(4))) = "JEFF MILLER";
char staff_credit_str_leslie_swan[] __attribute__((aligned(4))) = "LESLIE SWAN";
#endif
#if VERSION == VERSION_PAL
char credit_translation[] __attribute__((aligned(4))) = "TRANSLATION";
char credit_german[] __attribute__((aligned(4))) = "GERMAN";
char credit_daniel_schaefers[] __attribute__((aligned(4))) = "DANIEL SCHAEFERS";
char credit_martina_deimel[] __attribute__((aligned(4))) = "MARTINA DEIMEL";
char credit_helge_friedrich[] __attribute__((aligned(4))) = "HELGE FRIEDRICH";
char credit_french[] __attribute__((aligned(4))) = "FRENCH";
char credit_pierre_sanchez[] __attribute__((aligned(4))) = "PIERRE SANCHEZ";
char credit_angelique_blanchemaison[] __attribute__((aligned(4))) = "ANGELIQUE BLANCHEMAISON";
char credit_zadia_messerli[] __attribute__((aligned(4))) = "ZADIA MESSERLI";
char credit_spanish[] __attribute__((aligned(4))) = "SPANISH";
char credit_palma_sanchez_de_moya_rodriguez[] __attribute__((aligned(4))) = "PALMA SANCHEZ DE MOYA RODRIGUEZ";
char credit_miguel_lopez_genicio[] __attribute__((aligned(4))) = "MIGUEL LOPEZ GENICIO";
char credit_ivan_garrido_gonzalez[] __attribute__((aligned(4))) = "IVAN GARRIDO GONZALEZ";
char credit_italian[] __attribute__((aligned(4))) = "ITALIAN";
char credit_christian_massi[] __attribute__((aligned(4))) = "CHRISTIAN MASSI";
char credit_andrea_salvi[] __attribute__((aligned(4))) = "ANDREA SALVI";
char credit_marina_paris[] __attribute__((aligned(4))) = "MARINA PARIS";
char credit_validation_and_testing_team[] __attribute__((aligned(4))) = "VALIDATION AND TESTING TEAM";
#endif
char staff_credit_str_special_thanks[] __attribute__((aligned(4))) = "SPECIAL THANKS";
char staff_credit_str_naruhisa_kawano[] __attribute__((aligned(4))) = "NARUHISA KAWANO";
char staff_credit_str_tadashi_sugiyama[] __attribute__((aligned(4))) = "TADASHI SUGIYAMA";
char staff_credit_str_keizoh_ohta[] __attribute__((aligned(4))) = "KEIZOH OHTA";
#if VERSION == VERSION_USA
char staff_credit_str_tatsumi_kimishima[] __attribute__((aligned(4))) = "TATSUMI KIMISHIMA";
char staff_credit_str_mike_fukuda[] __attribute__((aligned(4))) = "MIKE FUKUDA";
#endif
#if VERSION == VERSION_PAL
char credit_hitomi_naitoh[] __attribute__((aligned(4))) = "HITOMI NAITOH";
#endif
#if VERSION != VERSION_JPN
char staff_credit_str_noa_product_testing[] __attribute__((aligned(4))) = "NOA PRODUCT TESTING";
char staff_credit_str_super_mario_club[] __attribute__((aligned(4))) = "SUPER MARIO CLUB";
#else
char staff_credit_str_super_mario_club[] __attribute__((aligned(4))) = "SUPERMARIO CLUB";
#endif
char staff_credit_str_executive_producer[] __attribute__((aligned(4))) = "EXECUTIVE PRODUCER";
char staff_credit_str_satoru_iwata[] __attribute__((aligned(4))) = "SATORU IWATA";
char staff_credit_str_all_rights_of_original_f_zero[] __attribute__((aligned(4))) = "All Rights of Original \"F-ZERO\" games, including the copyrights of";
char staff_credit_str_game_scenario_music_and_program_reserved[] __attribute__((aligned(4))) = "Game, Scenario, Music and Program, reserved by Nintendo.";
char staff_credit_str_excluding_the_foregoing_copyright_of[] __attribute__((aligned(4))) = "Excluding the foregoing, Copyright of Program newly developed";
char staff_credit_str_by_sega_reserved_by_sega_copyright[] __attribute__((aligned(4))) = "by SEGA reserved by SEGA. Copyright of Music composed by daiki kasho,";
char staff_credit_str_reserved_by_daiki_kasho_f_zero[] __attribute__((aligned(4))) = "reserved by daiki kasho. \"F-ZERO GX\" copyrights of Game, Scenario";
char staff_credit_str_and_music_except_the_above_reserved[] __attribute__((aligned(4))) = "and Music except the above, reserved by Nintendo and SEGA.";

CreditLine staff_credit_lines_gx[] __attribute__((aligned(4))) = {
    {80, 0, 16, 0, 0, 20, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_staff_credits},
#if VERSION != VERSION_JPN
    {160, 0, 16, 0, 0, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_producer},
#else
    {320, 0, 16, 0, 0, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_producer},
#endif
    {32, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_toshihiro_nagoshi},
#if VERSION != VERSION_JPN
    {120, 0, 16, 0, 0, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_director},
#else
    {160, 0, 16, 0, 0, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_director},
#endif
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_hiroyuki_sakamoto},
    {120, 0, 16, 0, 0, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_program_director},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_tetsuya_kaku},
    {90, 0, 16, 0, 0, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_course_design_director},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_junichi_yamada},
    {90, 0, 16, 0, 0, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_stage_design_director},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_daisuke_sato},
    {90, 0, 16, 0, 0, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_motion_design_director},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_manabu_tsukamoto},
    {90, 0, 16, 0, 0, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_character_design_director},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_sanae_takeda},
    {120, 0, 16, 0, 0, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_programmers},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_yoshinori_suzuki},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_naohiro_hirao},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_yutaka_ito},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_kazunori_oyama},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_norio_haga},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_hirohito_horino},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_kouji_tokieda},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_nobuyuki_miura},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_shoji_katsuragawa},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_toyo_teramoto},
    {120, 0, 16, 0, 0, 14, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_character_machine_designers},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_toshihiro_fujimaki},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_jun_yukawa},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_naoki_someya},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_michihiko_hatoyama},
    {90, 0, 16, 0, 0, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_stage_designers},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_yukio_oda},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_ken_ichiro_yasutomi},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_nobuaki_mitake},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_mari_sasaki},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_miho_nakamura},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_hiroki_koike},
    {22, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_avant_inc_note},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_eiko_takahashi},
    {22, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_avant_inc_note},
    {90, 0, 16, 0, 0, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_motion_designers},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_michio_shirako},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_kentaro_nina},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_takayuki_sorimachi},
    {90, 0, 16, 0, 0, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_2d_graphics_designers},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_chigaku_fukuhara},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_saizo_nagai},
    {120, 0, 16, 0, 0, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_planners},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_eigo_kasahara},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_takeshi_oguchi},
    {120, 0, 16, 0, 0, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_music},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_hidenori_shoji},
    {60, 0, 16, 0, 0, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_music_engineer},
    {24, 0, 32, 0, 0, 14, 14, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_mixed_by},
    {18, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_leftbrown},
    {24, 0, 32, 0, 0, 14, 14, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_mixed_at},
    {18, 0, 32, 0, 0, 14, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_musica_technology_ltd},
    {60, 0, 16, 0, 0, 14, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_theme_songs_for_the_characters},
    {24, 0, 32, 0, 0, 14, 14, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_composed_by},
    {18, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_daiki_kasho},
    {24, 0, 32, 0, 0, 14, 14, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_lyrics_by},
    {18, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_alan_bray},
    {60, 0, 16, 0, 0, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_sound_effects},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_haruyoshi_tomita},
    {120, 0, 16, 0, 0, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_publicity},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_koji_ueda},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_masae_ohtoshi},
    {60, 0, 16, 0, 0, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_publicity_designers},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_akira_yamanaka},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_akiko_yoshizawa},
    {120, 0, 16, 0, 0, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_movie_producer},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_yoshimi_fujii},
    {40, 0, 16, 0, 0, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_movie_directors},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_toshihiko_kawai},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_atsushi_abe},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_shimmei_kawahara},
    {40, 0, 16, 0, 0, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_movie_production},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_avant_inc},
    {24, 0, 32, 0, 0, 15, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_digital_media_lab_inc},
    {24, 0, 32, 0, 0, 15, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_wilco_dream_studio_inc},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_nice_day_inc},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_nova_inc},
    {120, 0, 16, 0, 0, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_thanks_to},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_kazuhiro_izaki},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_yukinobu_arikawa},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_sakae_osumi},
#if VERSION != VERSION_JPN
    {160, 0, 16, 0, 0, 24, 20, 2, {0xFF, 0x00, 0x00, 0xFF}, staff_credit_str_nintendo},
#else
    {240, 0, 16, 0, 0, 24, 20, 2, {0xFF, 0x00, 0x00, 0xFF}, staff_credit_str_nintendo},
#endif
    {48, 0, 16, 0, 0, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_producer},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_shigeru_miyamoto},
    {48, 0, 16, 0, 0, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_supervisor},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_takaya_imamura},
    {48, 0, 16, 0, 0, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_coordinator},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_kenshiro_ueda},
    {48, 0, 16, 0, 0, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_publicity},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_takeshi_furuta},
    {48, 0, 16, 0, 0, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_project_management},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_kenji_miki},
    {48, 0, 16, 0, 0, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_technical_support},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_hironobu_kakui},
#if VERSION != VERSION_PAL
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_yoshihito_ikebata},
#endif
#if VERSION == VERSION_USA
    {48, 0, 16, 0, 0, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_north_american_localization},
#endif
#if VERSION == VERSION_PAL
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, credit_toru_inage},
    {118, 0, 16, 0, 0, 16, 16, 7, {0x80, 0xFF, 0x80, 0xFF}, credit_european_localization},
    {32, 0, 24, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, credit_product_localization_team},
    {32, 0, 24, 0, 0, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_coordinator},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, credit_andy_fey},
    {32, 0, 24, 0, 0, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, credit_english_text},
#endif
#if VERSION != VERSION_JPN
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_william_barnes},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_nate_bihldorff},
#endif
#if VERSION == VERSION_USA
    {48, 0, 16, 0, 0, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_localization_management},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_jeff_miller},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_leslie_swan},
#endif
#if VERSION != VERSION_PAL
    {48, 0, 16, 0, 0, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_special_thanks},
#else
    {32, 0, 24, 0, 0, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, credit_translation},
    {28, 0, 24, 0, 0, 16, 14, 8, {0xFF, 0xFF, 0x80, 0xFF}, credit_german},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, credit_daniel_schaefers},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, credit_martina_deimel},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, credit_helge_friedrich},
    {28, 0, 24, 0, 0, 16, 14, 8, {0xFF, 0xFF, 0x80, 0xFF}, credit_french},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, credit_pierre_sanchez},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, credit_angelique_blanchemaison},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, credit_zadia_messerli},
    {28, 0, 24, 0, 0, 16, 14, 8, {0xFF, 0xFF, 0x80, 0xFF}, credit_spanish},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, credit_palma_sanchez_de_moya_rodriguez},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, credit_miguel_lopez_genicio},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, credit_ivan_garrido_gonzalez},
    {32, 0, 24, 0, 0, 16, 14, 8, {0xFF, 0xFF, 0x80, 0xFF}, credit_italian},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, credit_christian_massi},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, credit_andrea_salvi},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, credit_marina_paris},
    {32, 0, 24, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, credit_validation_and_testing_team},
    {118, 0, 16, 0, 0, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_special_thanks},
#endif
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_naruhisa_kawano},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_tadashi_sugiyama},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_keizoh_ohta},
#if VERSION == VERSION_USA
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_tatsumi_kimishima},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_mike_fukuda},
#endif
#if VERSION == VERSION_PAL
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, credit_hitomi_naitoh},
#endif
#if VERSION != VERSION_JPN
    {32, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_noa_product_testing},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_super_mario_club},
#else
    {32, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_super_mario_club},
#endif
    {120, 0, 16, 0, 0, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_executive_producer},
    {24, 0, 32, 0, 0, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_satoru_iwata},
    {480, 0, 320, 0, 1, 14, 16, 6, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_all_rights_of_original_f_zero},
    {18, 0, 320, 0, 1, 14, 16, 6, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_game_scenario_music_and_program_reserved},
    {18, 0, 320, 0, 1, 14, 16, 6, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_excluding_the_foregoing_copyright_of},
    {18, 0, 320, 0, 1, 14, 16, 6, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_by_sega_reserved_by_sega_copyright},
    {18, 0, 320, 0, 1, 14, 16, 6, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_reserved_by_daiki_kasho_f_zero},
    {18, 0, 320, 0, 1, 14, 16, 6, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_and_music_except_the_above_reserved},
#if VERSION != VERSION_PAL
    {-2, 7590, 0, 0, 0, 0, 0, 0, {0x00, 0xFF, 0xFF, 0xFF}, 0},
#else
    {-2, 8398, 0, 0, 0, 0, 0, 0, {0x00, 0xFF, 0xFF, 0xFF}, 0},
#endif
};

#if VERSION != VERSION_PAL
char staff_credit_str_hiroki_koike_ax[] __attribute__((aligned(4))) = "HIROKI KOIKE              ";
char staff_credit_str_avant_inc_ax[] __attribute__((aligned(4))) = "                     (AVANT Inc.)";
char staff_str_empty[4] __attribute__((aligned(4))) = "";
char staff_credit_str_eiko_takahashi_ax[] __attribute__((aligned(4))) = "EIKO TAKAHASHI          ";
char staff_credit_str_avant_inc_ax_wide[] __attribute__((aligned(4))) = "                                  (AVANT Inc.)";
char staff_credit_str_music_composer_ax[] __attribute__((aligned(4))) = "MUSIC COMPOSER";
char staff_credit_str_product_manager_ax[] __attribute__((aligned(4))) = "PRODUCT MANAGER";
char staff_credit_str_kentaro_nemoto_ax[] __attribute__((aligned(4))) = "KENTARO NEMOTO";
char staff_credit_str_mechanical_engineers_ax[] __attribute__((aligned(4))) = "MECHANICAL ENGINEERS";
char staff_credit_str_motohiko_higashiguchi_ax[] __attribute__((aligned(4))) = "MOTOHIKO HIGASHIGUCHI";
char staff_credit_str_otoh_yashima_ax[] __attribute__((aligned(4))) = "OTOH YASHIMA";
char staff_credit_str_kenji_matsuo_ax[] __attribute__((aligned(4))) = "KENJI MATSUO";
char staff_credit_str_toshiya_yamaguchi_ax[] __attribute__((aligned(4))) = "TOSHIYA YAMAGUCHI";
char staff_credit_str_cabinet_designers_ax[] __attribute__((aligned(4))) = "CABINET DESIGNERS";
char staff_credit_str_satoshi_doi_ax[] __attribute__((aligned(4))) = "SATOSHI DOI";
char staff_credit_str_yasuhiro_wada_ax[] __attribute__((aligned(4))) = "YASUHIRO WADA";
char staff_credit_str_yasuki_haruta_ax[] __attribute__((aligned(4))) = "YASUKI HARUTA";
char staff_credit_str_reserved_by_daiki_kasho_f_zero_ax[] __attribute__((aligned(4))) = "reserved by daiki kasho. \"F-ZERO AX\" copyrights of Game, Scenario";
#endif

CreditLine staff_credit_lines_ax[] __attribute__((aligned(4))) = {
#if VERSION != VERSION_PAL
    {355, 320, 320, 192, 1, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_producer},
    {-1, 0, 0, 32, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_toshihiro_nagoshi},
    {700, 320, 320, 32, 1, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_director},
    {-1, 0, 0, 24, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_hiroyuki_sakamoto},
    {-1, 0, 0, 48, 1, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_program_director},
    {-1, 0, 0, 24, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_tetsuya_kaku},
    {-1, 0, 0, 48, 1, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_course_design_director},
    {-1, 0, 0, 24, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_junichi_yamada},
    {-1, 0, 0, 48, 1, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_stage_design_director},
    {-1, 0, 0, 24, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_daisuke_sato},
    {-1, 0, 0, 48, 1, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_motion_design_director},
    {-1, 0, 0, 24, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_manabu_tsukamoto},
    {-1, 0, 0, 48, 1, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_character_design_director},
    {-1, 0, 0, 24, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_sanae_takeda},
    {1045, 320, 320, 96, 1, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_programmers},
    {1045, 320, 180, 128, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_yoshinori_suzuki},
    {-1, 0, 0, 24, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_yutaka_ito},
    {-1, 0, 0, 24, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_norio_haga},
    {-1, 0, 0, 24, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_kouji_tokieda},
    {-1, 0, 0, 24, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_shoji_katsuragawa},
    {1045, 320, 460, 128, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_naohiro_hirao},
    {-1, 0, 0, 24, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_kazunori_oyama},
    {-1, 0, 0, 24, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_hirohito_horino},
    {-1, 0, 0, 24, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_nobuyuki_miura},
    {-1, 0, 0, 24, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_toyo_teramoto},
    {1045, 320, 320, 288, 1, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_planners},
    {1045, 320, 180, 320, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_eigo_kasahara},
    {1045, 320, 460, 320, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_takeshi_oguchi},
    {1390, 320, 320, 72, 1, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_character_machine_designers},
    {1390, 320, 180, 96, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_toshihiro_fujimaki},
    {-1, 0, 0, 24, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_naoki_someya},
    {1390, 320, 460, 96, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_jun_yukawa},
    {-1, 0, 0, 24, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_michihiko_hatoyama},
    {1390, 320, 320, 152, 1, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_stage_designers},
    {1390, 320, 180, 176, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_yukio_oda},
    {-1, 0, 0, 24, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_nobuaki_mitake},
    {-1, 0, 0, 24, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_miho_nakamura},
    {-1, 0, 0, 24, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_hiroki_koike_ax},
    {-1, 0, 0, 0, 1, 12, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_avant_inc_ax},
    {1390, 320, 460, 176, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_ken_ichiro_yasutomi},
    {-1, 0, 0, 24, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_mari_sasaki},
    {-1, 0, 0, 24, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_str_empty},
    {-1, 0, 0, 24, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_eiko_takahashi_ax},
    {-1, 0, 0, 0, 1, 12, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_avant_inc_ax_wide},
    {1390, 320, 320, 288, 1, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_motion_designers},
    {1390, 320, 180, 312, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_michio_shirako},
    {-1, 0, 0, 24, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_takayuki_sorimachi},
    {1390, 320, 460, 312, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_kentaro_nina},
    {1390, 320, 320, 368, 1, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_2d_graphics_designers},
    {1390, 320, 180, 392, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_chigaku_fukuhara},
    {1390, 320, 460, 392, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_saizo_nagai},
    {1735, 320, 320, 72, 1, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_music_composer_ax},
    {-1, 0, 0, 24, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_hidenori_shoji},
    {1735, 320, 320, 144, 1, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_sound_effects},
    {-1, 0, 0, 24, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_haruyoshi_tomita},
    {1735, 320, 320, 224, 1, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_publicity},
    {1735, 320, 180, 248, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_koji_ueda},
    {1735, 320, 460, 248, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_masae_ohtoshi},
    {1735, 320, 320, 296, 1, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_publicity_designers},
    {1735, 320, 180, 320, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_akira_yamanaka},
    {1735, 320, 460, 320, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_akiko_yoshizawa},
    {1735, 320, 320, 372, 1, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_product_manager_ax},
    {-1, 0, 0, 24, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_kentaro_nemoto_ax},
    {2080, 320, 320, 72, 1, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_mechanical_engineers_ax},
    {2080, 320, 180, 96, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_motohiko_higashiguchi_ax},
    {-1, 0, 0, 24, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_otoh_yashima_ax},
    {2080, 320, 460, 96, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_kenji_matsuo_ax},
    {-1, 0, 0, 24, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_toshiya_yamaguchi_ax},
    {2080, 320, 320, 168, 1, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_cabinet_designers_ax},
    {2080, 320, 180, 192, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_satoshi_doi_ax},
    {-1, 0, 0, 24, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_yasuhiro_wada_ax},
    {2080, 320, 460, 192, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_yasuki_haruta_ax},
    {2080, 320, 320, 288, 1, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_thanks_to},
    {2080, 320, 180, 312, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_kazuhiro_izaki},
    {-1, 0, 0, 24, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_sakae_osumi},
    {2080, 320, 460, 312, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_yukinobu_arikawa},
    {2080, 320, 320, 380, 1, 18, 18, 5, {0x00, 0xFF, 0xFF, 0xFF}, staff_str_empty},
    {2435, 320, 320, 48, 1, 24, 20, 2, {0xFF, 0x00, 0x00, 0xFF}, staff_credit_str_nintendo},
    {-1, 0, 0, 48, 1, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_producer},
    {-1, 0, 0, 24, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_shigeru_miyamoto},
    {-1, 0, 0, 48, 1, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_supervisor},
    {-1, 0, 0, 24, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_takaya_imamura},
    {-1, 0, 0, 48, 1, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_coordinator},
    {-1, 0, 0, 24, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_kenshiro_ueda},
    {-1, 0, 0, 48, 1, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_publicity},
    {-1, 0, 0, 24, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_takeshi_furuta},
    {-1, 0, 0, 48, 1, 16, 16, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_project_management},
    {-1, 0, 0, 24, 1, 18, 18, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_kenji_miki},
    {4700, 500, 320, 170, 1, 14, 16, 6, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_all_rights_of_original_f_zero},
    {-1, 0, 0, 24, 1, 14, 16, 6, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_game_scenario_music_and_program_reserved},
    {-1, 0, 0, 24, 1, 14, 16, 6, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_excluding_the_foregoing_copyright_of},
    {-1, 0, 0, 24, 1, 14, 16, 6, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_by_sega_reserved_by_sega_copyright},
    {-1, 0, 0, 24, 1, 14, 16, 6, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_reserved_by_daiki_kasho_f_zero_ax},
    {-1, 0, 0, 24, 1, 14, 16, 6, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_and_music_except_the_above_reserved},
#endif
    {-2, 5100, 0, 0, 0, 0, 0, 0, {0x00, 0xFF, 0xFF, 0xFF}, 0},
};

#if VERSION != VERSION_PAL /* ranking_b.c defines it for PAL */
CreditLine staff_credit_lines_extra[] __attribute__((aligned(4))) = {
    {420, 160, 320, 192, 1, 16, 18, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_producer},
    {-1, 0, 0, 30, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_toshihiro_nagoshi},
    {580, 160, 320, 30, 1, 16, 18, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_director},
    {-1, 0, 0, 20, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_hiroyuki_sakamoto},
    {-1, 0, 0, 40, 1, 16, 18, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_program_director},
    {-1, 0, 0, 20, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_tetsuya_kaku},
    {-1, 0, 0, 40, 1, 16, 18, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_course_design_director},
    {-1, 0, 0, 20, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_junichi_yamada},
    {-1, 0, 0, 40, 1, 16, 18, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_stage_design_director},
    {-1, 0, 0, 20, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_daisuke_sato},
    {-1, 0, 0, 40, 1, 16, 18, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_motion_design_director},
    {-1, 0, 0, 20, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_manabu_tsukamoto},
    {-1, 0, 0, 40, 1, 16, 18, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_character_design_director},
    {-1, 0, 0, 20, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_sanae_takeda},
    {740, 160, 320, 96, 1, 16, 18, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_programmers},
    {740, 160, 180, 118, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_yoshinori_suzuki},
    {-1, 0, 0, 22, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_yutaka_ito},
    {-1, 0, 0, 22, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_norio_haga},
    {-1, 0, 0, 22, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_kouji_tokieda},
    {-1, 0, 0, 22, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_shoji_katsuragawa},
    {740, 160, 460, 118, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_naohiro_hirao},
    {-1, 0, 0, 22, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_kazunori_oyama},
    {-1, 0, 0, 22, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_hirohito_horino},
    {-1, 0, 0, 22, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_nobuyuki_miura},
    {-1, 0, 0, 22, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_toyo_teramoto},
    {740, 160, 320, 264, 1, 16, 18, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_planners},
    {740, 160, 180, 286, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_eigo_kasahara},
    {740, 160, 460, 286, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_takeshi_oguchi},
    {900, 160, 320, 42, 1, 16, 18, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_character_machine_designers},
    {900, 160, 180, 64, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_toshihiro_fujimaki},
    {-1, 0, 0, 22, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_naoki_someya},
    {900, 160, 460, 64, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_jun_yukawa},
    {-1, 0, 0, 22, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_michihiko_hatoyama},
    {900, 160, 320, 120, 1, 16, 18, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_stage_designers},
    {900, 160, 180, 142, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_yukio_oda},
    {-1, 0, 0, 22, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_nobuaki_mitake},
    {-1, 0, 0, 22, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_miho_nakamura},
    {-1, 0, 0, 22, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_hiroki_koike_ax},
    {-1, 0, 0, 0, 1, 12, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_avant_inc_ax},
    {900, 160, 460, 142, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_ken_ichiro_yasutomi},
    {-1, 0, 0, 22, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_mari_sasaki},
    {-1, 0, 0, 22, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_str_empty},
    {-1, 0, 0, 22, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_eiko_takahashi_ax},
    {-1, 0, 0, 0, 1, 12, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_avant_inc_ax_wide},
    {900, 160, 320, 242, 1, 16, 18, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_motion_designers},
    {900, 160, 180, 264, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_michio_shirako},
    {-1, 0, 0, 22, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_takayuki_sorimachi},
    {900, 160, 460, 264, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_kentaro_nina},
    {900, 160, 320, 320, 1, 16, 18, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_2d_graphics_designers},
    {900, 160, 180, 342, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_chigaku_fukuhara},
    {900, 160, 460, 342, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_saizo_nagai},
    {1060, 160, 320, 72, 1, 16, 18, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_music_composer_ax},
    {-1, 0, 0, 22, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_hidenori_shoji},
    {1060, 160, 320, 128, 1, 16, 18, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_sound_effects},
    {-1, 0, 0, 22, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_haruyoshi_tomita},
    {1060, 160, 320, 200, 1, 16, 18, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_publicity},
    {1060, 160, 180, 222, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_koji_ueda},
    {1060, 160, 460, 222, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_masae_ohtoshi},
    {1060, 160, 320, 260, 1, 16, 18, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_publicity_designers},
    {1060, 160, 180, 282, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_akira_yamanaka},
    {1060, 160, 460, 282, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_akiko_yoshizawa},
    {1060, 160, 320, 336, 1, 16, 18, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_product_manager_ax},
    {-1, 0, 0, 22, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_kentaro_nemoto_ax},
    {1220, 160, 320, 42, 1, 16, 18, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_mechanical_engineers_ax},
    {1220, 160, 180, 64, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_motohiko_higashiguchi_ax},
    {-1, 0, 0, 22, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_otoh_yashima_ax},
    {1220, 160, 460, 64, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_kenji_matsuo_ax},
    {-1, 0, 0, 22, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_toshiya_yamaguchi_ax},
    {1220, 160, 320, 132, 1, 16, 18, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_cabinet_designers_ax},
    {1220, 160, 180, 154, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_satoshi_doi_ax},
    {-1, 0, 0, 22, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_yasuhiro_wada_ax},
    {1220, 160, 460, 154, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_yasuki_haruta_ax},
    {1220, 160, 320, 240, 1, 16, 18, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_thanks_to},
    {1220, 160, 180, 264, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_kazuhiro_izaki},
    {-1, 0, 0, 22, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_sakae_osumi},
    {1220, 160, 460, 264, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_yukinobu_arikawa},
    {1220, 160, 320, 340, 1, 18, 20, 5, {0x00, 0xFF, 0xFF, 0xFF}, staff_str_empty},
    {1380, 160, 320, 42, 1, 24, 20, 2, {0xFF, 0x00, 0x00, 0xFF}, staff_credit_str_nintendo},
    {-1, 0, 0, 42, 1, 16, 18, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_producer},
    {-1, 0, 0, 20, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_shigeru_miyamoto},
    {-1, 0, 0, 40, 1, 16, 18, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_supervisor},
    {-1, 0, 0, 20, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_takaya_imamura},
    {-1, 0, 0, 40, 1, 16, 18, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_coordinator},
    {-1, 0, 0, 20, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_kenshiro_ueda},
    {-1, 0, 0, 40, 1, 16, 18, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_publicity},
    {-1, 0, 0, 20, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_takeshi_furuta},
    {-1, 0, 0, 40, 1, 16, 18, 0, {0x00, 0xFF, 0xFF, 0xFF}, staff_credit_str_project_management},
    {-1, 0, 0, 20, 1, 18, 20, 1, {0xFF, 0xFF, 0xFF, 0xFF}, staff_credit_str_kenji_miki},
    {-2, 1820, 0, 0, 0, 0, 0, 0, {0x00, 0xFF, 0xFF, 0xFF}, 0},
};
#endif

/* --- Owned .bss --- */
RankEntry *ranking_entries[16] __attribute__((aligned(32)));
u32 ranking_course_id;
SortedRankEntries ranking_sorted_entries __attribute__((aligned(8)));
u32 ranking_new_record_found __attribute__((aligned(32)));
s32 ranking_new_record_index;
char ranking_player_name[0x11];
TimeRecord ranking_top_record;
u8 ac_setup_magcard_state[8] __attribute__((aligned(32)));
ForceEffectWheels force_effect_wheels;

// Free the old work array, then allocate and clear a new one.
void ranking_alloc(void) {
    RankEntriesView *obj = (RankEntriesView *)ranking_entries[0];

    if (obj != 0) {
        alloc_free_to_heap(__OSCurrHeap, obj, ranking_str_file_name, 0xD50);
        ranking_entries[0] = 0;
    }

    if (ranking_entries[0] == 0) {
        ranking_entries[0] =
            (RankEntry *)alloc_zeroed_from_heap(__OSCurrHeap, 0x230, ranking_str_file_name, 0xD55);
    }
}

void ranking_free(void) {
    RankEntriesView *obj = (RankEntriesView *)ranking_entries[0];
    if (obj != 0) {
        alloc_free_to_heap(__OSCurrHeap, obj, ranking_str_file_name, 0xD63);
        ranking_entries[0] = 0;
    }
}

s32 ranking_load_course(s32 value) {
    s16 cup_index;
    s16 course_in_cup;
    s32 index;
    u32 i;
    s32 j;

    if (ranking_entries[0] == 0) {
        return 0;
    }

    ranking_course_id = value;
    sels_find_cup_course(value, &cup_index, &course_in_cup);
    index = course_in_cup + cup_index * 6;

    for (i = 0; i < 10; i++) {
        mem_util_copy(&ranking_entries[0][i], &game_progress.courses[0][index].ranking[i], sizeof(TimeRecord));
    }

    mem_util_set(ranking_sorted_entries.entries, 0, 0x230);
    for (j = 0; j < 10; j++) {
        mem_util_copy(&ranking_sorted_entries.entries[j], &ranking_entries[0][j], 0x38);
    }

    return 1;
}

extern void game_get_race_state(RaceState *);

static inline s32 ranking_clamp_count(s32 n) {
    return CLAMP_LOW_FIRST(n, 0, 10);
}

static inline void ranking_fill_blank_entries(s32 count, u8 car_filter, RankEntry *dst) {
    s32 i;
        for (i = ranking_clamp_count(count); i < 10; i++) {
            dst[i].total_time = 0x0633B3E7;
            dst[i].best_lap_time = 0x0633B3E7;
            strncpy(dst[i].name, (char *)ranking_str_asterisks, strlen((char *)ranking_str_asterisks));
            dst[i].max_speed = 0;
            if (car_filter == 0x29) {
                dst[i].car = 0x29;
            } else if (car_filter == 0x2A) {
                dst[i].car = CAR_BFALCON;
            } else {
                dst[i].car = car_filter;
            }
            dst[i].stock_car = dst[i].car;
            dst[i].balance = 0x32;
            dst[i].body = 0;
            dst[i].cockpit = 0;
            dst[i].booster = 0;
            dst[i].copied_byte = 0xFF;
        }
}

void ranking_filter_and_sort(u8 car_filter, u8 sort_key) {
    RankEntry t;
    RankEntry partitioned[10];
    RaceState buf;
    u8 arg0_local = car_filter;
    s32 i;
    RankEntry *e;
    s32 count;
    s32 front;
    s32 back;
    u32 x;
    RankEntry *list;
    u32 y;
    s32 j;
    TimeRecord *r;

    if (ranking_entries[0] == 0) {
        return;
    }

    ranking_load_course(ranking_course_id);

    e = ranking_entries[0];
    count = 0;
    for (i = 0; i < 10; i++, e++) {
        if (arg0_local == 0x2A && e->total_time != 0) {
            e->flag = 1;
            count++;
        } else {
            e->flag = 0;
        }
    }

    if (arg0_local != 0x2A) {
        e = ranking_entries[0];
        count = 0;
        for (i = 0; i < 10; i++, e++) {
            if (arg0_local == 0x29) {
                if (e->car > 0x29) {
                    e->flag = 1;
                    count++;
                }
            } else if (e->car == arg0_local && e->total_time != 0) {
                e->flag = 1;
                count++;
            }
        }
    }

    e = ranking_entries[0];
    front = 0;
    back = 9;
    for (i = 0; i < 10; i++, e++) {
        if (e->flag == 1) {
            partitioned[front] = *e;
            front++;
        } else {
            partitioned[back] = *e;
            back--;
        }
    }
    mem_util_copy(ranking_entries[0], partitioned, 0x230);

    list = ranking_entries[0];
    switch (sort_key) {
    case 0:
    default:
        {
            s32 i;
            s32 j;

            for (i = 0; i < count - 1; i++) {
                for (j = i + 1; j < count; j++) {
                    x = list[i].total_time;
                    y = list[j].total_time;
                    if (x > y || (x == 0 && y != 0)) {
                        t = list[i];
                        list[i] = list[j];
                        list[j] = t;
                    }
                }
            }
        }
        break;
    case 1:
        {
            s32 i;
            s32 j;

            for (i = 0; i < count - 1; i++) {
                for (j = i + 1; j < count; j++) {
                    x = list[i].max_speed;
                    y = list[j].max_speed;
                    if (x < y || (x == 0 && y != 0)) {
                        t = list[i];
                        list[i] = list[j];
                        list[j] = t;
                    }
                }
            }
        }
        break;
    case 2:
        {
            s32 i;
            s32 j;

            for (i = 0; i < count - 1; i++) {
                for (j = i + 1; j < count; j++) {
                    x = list[i].best_lap_time;
                    y = list[j].best_lap_time;
                    if (x > y || (x == 0 && y != 0)) {
                        t = list[i];
                        list[i] = list[j];
                        list[j] = t;
                    }
                }
            }
        }
        break;
    }

    mem_util_set(ranking_sorted_entries.entries, 0, 0x230);
    {
        RankEntry *list;
        for (i = 0; i < ranking_clamp_count(count); i++) {
            list = ranking_entries[0];
            ranking_sorted_entries.entries[i].total_time = list[i].total_time;
            ranking_sorted_entries.entries[i].best_lap_time = list[i].best_lap_time;
            ranking_sorted_entries.entries[i].max_speed = list[i].max_speed;
            ranking_sorted_entries.entries[i].car = list[i].car;
            ranking_sorted_entries.entries[i].stock_car = list[i].stock_car;
            ranking_sorted_entries.entries[i].balance = list[i].balance;
            ranking_sorted_entries.entries[i].body = list[i].body;
            ranking_sorted_entries.entries[i].cockpit = list[i].cockpit;
            ranking_sorted_entries.entries[i].booster = list[i].booster;
            ranking_sorted_entries.entries[i].copied_byte = list[i].copied_byte;
            strncpy(ranking_sorted_entries.entries[i].name, list[i].name, 0x10);
        }

        ranking_fill_blank_entries(count, arg0_local, ranking_sorted_entries.entries);
    }

    ranking_new_record_found = 0;
    ranking_new_record_index = -1;
    game_get_race_state(&buf);
    if (buf.flags & 0x1000) {
        r = &buf.new_record;
        e = ranking_entries[0];
        for (i = 9; i >= 0; i--) {
            if (r->time == e[i].total_time && r->speed == e[i].max_speed && r->car == e[i].car
                && r->stock_car == e[i].stock_car && r->balance == e[i].balance && r->body == e[i].body
                && r->cockpit == e[i].cockpit && r->booster == e[i].booster) {
                ranking_new_record_index = i;
                ranking_new_record_found = 1;
                break;
            }
        }
    }
}

u32 ranking_has_new_record(void) {
    return ranking_new_record_found;
}

u32 ranking_get_new_record_index(void) {
    return ranking_new_record_index;
}

void ranking_set_has_new_record(u32 value) {
    ranking_new_record_found = value;
}

void ranking_set_new_record_index(u32 value) {
    ranking_new_record_index = value;
}


typedef unsigned char u8;
typedef unsigned short u16;

typedef float f32;
typedef double f64;



extern void game_get_race_state(RaceState *);
void ranking_set_new_record_name(char *name) {
    RaceState buf;
    TimeRecord *r;
    RankEntry *list;
    s32 i;

    strncpy(ranking_player_name, name, 0x10);
    ranking_player_name[0x10] = 0;
    game_get_race_state(&buf);
    if (buf.flags & 0x1000) {
        r = &buf.new_record;
        list = ranking_entries[0];
        for (i = 9; i >= 0; i--) {
            if (list[i].total_time == r->time && list[i].max_speed == r->speed && list[i].car == r->car
                && list[i].stock_car == r->stock_car && list[i].balance == r->balance && list[i].body == r->body
                && list[i].cockpit == r->cockpit && list[i].booster == r->booster) {
                strncpy(list[i].name, name, 0x10);
                break;
            }
        }
        for (i = 9; i >= 0; i--) {
            if (ranking_sorted_entries.entries[i].total_time == r->time && ranking_sorted_entries.entries[i].max_speed == r->speed
                && ranking_sorted_entries.entries[i].car == r->car
                && ranking_sorted_entries.entries[i].stock_car == r->stock_car && ranking_sorted_entries.entries[i].balance == r->balance
                && ranking_sorted_entries.entries[i].body == r->body
                && ranking_sorted_entries.entries[i].cockpit == r->cockpit && ranking_sorted_entries.entries[i].booster == r->booster) {
                strncpy(ranking_sorted_entries.entries[i].name, name, 0x10);
                break;
            }
        }
    }
}

TimeRecord *ranking_get_top_record(u32 course_id) {
    RankedTime best;
    RankedTime max_speed;
    RankedTime best_lap;

    if (ranking_get_course_records(course_id, &best.record, &max_speed.record, &best_lap.record) == 0) {
        return NULL;
    }
    ranking_top_record = best.record;
    return &ranking_top_record;
}

s32 ranking_get_course_records(u32 id, TimeRecord *time, TimeRecord *max_speed, TimeRecord *best_lap)
{
    s16 row;
    s16 column;
    s32 index;
    s32 i;

    sels_find_cup_course(id, &row, &column);
    index = column + row * 6;
    for (i = 0; i < 10; i++) {
        if (game_progress.courses[0][index].ranking[i].speed != 0) {
            *time = game_progress.courses[0][index].ranking[i];
            *best_lap = game_progress.courses[0][index].best_lap;
            max_speed->speed = game_progress.courses[0][index].max_speed;
            return 1;
        }
    }
    *time = game_progress.courses[0][index].ranking[0];
    *best_lap = game_progress.courses[0][index].best_lap;
    max_speed->speed = game_progress.courses[0][index].max_speed;
    return 0;
}

u16 memcard_calc_crc16(u8 *data, s32 len) {
    u16 table[256];
    u32 i;
    u32 j;
    u16 crc;

    for (i = 0; i <= 0xff; i++) {
        crc = i;
        for (j = 0; j < 8; j++) {
            crc = (crc & 1) ? ((crc >> 1) ^ 0x8408) : (crc >> 1);
        }
        table[i] = crc;
    }

    crc = 0xFFFF;
    while (--len >= 0) {
        crc = (crc >> 8) ^ table[(crc & 0xff) ^ *data++];
    }

    return (crc ^ 0xFFFF) & 0xFFFF;
}

void ac_setup_init(void) {
    alloc_recreate_main_heap();
    sound_mode_init();
    if (mode_current_submode != SMD_ACSETUP_MAGCARD) {
        mode_next_submode = SMD_ACSETUP_MAGCARD;
    }
}

void ac_setup_main(void) {
    sound_mode_main();
}

void ac_setup_draw(void) {
}

void ac_setup_exit(void) {
    sound_mode_exit();
}

void ac_setup_motor_init(void) {
}

void ac_setup_motor_main(void) {
}

void ac_setup_motor_exit(void) {
}

void ac_setup_com_init(void) {
}

void ac_setup_com_main(void) {
}

void ac_setup_com_exit(void) {
}

void ac_setup_magcard_init(void) {
    ac_setup_magcard_state[0] = 0;
}

void ac_setup_magcard_main(void) {
}

void ac_setup_magcard_exit(void) {
}

void ac_setup_dimmclear_init(void) {
}

void ac_setup_dimmclear_main(void) {
}

void ac_setup_dimmclear_exit(void) {
}

void ac_setup_calibration_init(void) {
}

void ac_setup_calibration_main(void) {
}

void ac_setup_calibration_exit(void) {
}

typedef struct {
    u32 flags;
    u32 device;
    u32 spring_effect;
    u32 cornering_effect;
    u32 landing_effect;
    u32 boost_effect;
    u32 engine_effect;
    u32 hit_effect;
    u32 dirt_effect;
    u32 test_effect;
    u32 crash_effect;
    u32 explosion_effect;
    u8 dirt_level;
    u8 pad_31[3];
    f32 mass;
    u8 pad_38[0x1c];
    u32 device2;
    u32 spring_effect2;
    u32 cornering_effect2;
    u32 landing_effect2;
    u32 boost_effect2;
    u32 engine_effect2;
    u32 hit_effect2;
    u32 dirt_effect2;
    u32 test_effect2;
    u32 crash_effect2;
    u32 explosion_effect2;
    u8 dirt_level2;
    u8 pad_81[3];
    f32 mass2;
    u8 pad_88[0x18];
} ForceEffectWheelPair;

// Reset both wheels: no owner, no effect handles.
void force_effect_init(void) {
    ForceEffectWheelPair *obj;
    f32 value;
    int i;

    mem_util_set(&force_effect_wheels, 0, 0x140);
    obj = (ForceEffectWheelPair *)&force_effect_wheels;
    value = 0.0f;
    for (i = 0; i < 2; i++) {
        obj->device = -1;
        obj->cornering_effect = -1;
        obj->landing_effect = -1;
        obj->boost_effect = -1;
        obj->hit_effect = -1;
        obj->dirt_effect = -1;
        obj->engine_effect = -1;
        obj->spring_effect = -1;
        obj->test_effect = -1;
        obj->crash_effect = -1;
        obj->explosion_effect = -1;
        obj->mass = value;
        obj->dirt_level = 0;
        obj->device2 = -1;
        obj->cornering_effect2 = -1;
        obj->landing_effect2 = -1;
        obj->boost_effect2 = -1;
        obj->hit_effect2 = -1;
        obj->dirt_effect2 = -1;
        obj->engine_effect2 = -1;
        obj->spring_effect2 = -1;
        obj->test_effect2 = -1;
        obj->crash_effect2 = -1;
        obj->explosion_effect2 = -1;
        obj->mass2 = value;
        obj->dirt_level2 = 0;
        obj++;
    }
}

typedef ForceEffectWheels ForceEffectWheel;

// Initializes one ranking entry and registers it with the ranking system.
void force_effect_init_wheel(s32 id, s32 index) {
    ForceEffectWheel *entry;

    entry = (ForceEffectWheel *)((u8 *)&force_effect_wheels + index * 0x50);
    mem_util_set(entry, 0, 0x50);
    entry->flags = 0;
    entry->device = id;
    entry->spring_effect = -1;
    entry->cornering_effect = -1;
    entry->landing_effect = -1;
    entry->boost_effect = -1;
    entry->hit_effect = -1;
    entry->dirt_effect = -1;
    entry->engine_effect = -1;
    entry->test_effect = -1;
    entry->crash_effect = -1;
    entry->explosion_effect = -1;
    entry->mass = 0.0f;
    force_effect_start_spring(entry);
}

// Copy the state of the car that drives the effects of this wheel.
void force_effect_set_car_state(s32 index, void *status) {
    mem_util_copy(&force_effect_wheels.mass + index * 0x14, status, 0x1c);
}

// Forget the wheel: no effects, no handle.
void force_effect_remove_wheel(s32 index) {
    u32 *entry = &force_effect_wheels.flags + index * 0x14;

    entry[0] = 0;
    entry[1] = -1;
}

// Stop all effects of this wheel and start the spring again, if there is a wheel.
void force_effect_reset(s32 index) {
    u32 *entry = &force_effect_wheels.flags + index * 0x14;

    if (entry[1] + 0x10000 != 0xffff) {
        force_effect_stop_all_but_spring(entry);
        force_effect_start_spring(entry);
    }
}

extern void force_effect_stop_spring(void *);
extern void force_effect_stop_driving(void *);

typedef struct {
    u8 pad_0[0x4];
    u32 device;
    u8 pad_8[0x2c];
    f32 mass;
    u8 pad_38[0x14];
    u8 car_flags;
} ForceEffectUpdateState;

extern void force_effect_update_cornering(void *);
extern void force_effect_update_engine(void *);
extern void force_effect_update_landing();
extern void force_effect_update_boost();
extern void force_effect_update_hit();
extern void force_effect_update_dirt();
extern void force_effect_update_explosion();
extern void force_effect_update_crash();

void force_effect_update(s32 index) {
    ForceEffectUpdateState *entry;
    u32 value;
    f32 field_value;

    entry = (ForceEffectUpdateState *)&force_effect_wheels + index;
    value = entry->device;
    if (entry->device + 0x10000 != 0xffff) {
        field_value = entry->mass;
        if (0.0f == field_value) {
            if (entry->device + 0x10000 == 0xffff) {
                return;
            } else {
                force_effect_stop_all_but_spring(entry);
                force_effect_start_spring(entry);
                return;
            }
        } else if (entry->car_flags & 0x80) {
            force_effect_stop_driving(entry);
            force_effect_start_spring(entry);
        } else {
            force_effect_stop_spring(entry);
            force_effect_update_cornering(entry);
            force_effect_update_engine(entry);
            force_effect_update_landing(entry);
            force_effect_update_boost(entry);
            force_effect_update_hit(entry);
            force_effect_update_dirt(entry);
        }
        force_effect_update_explosion(entry);
        force_effect_update_crash(entry);
    }
}

// Play the test pulse if there is a wheel.
void force_effect_play_test(s32 index) {
    ForceEffectWheels *entry;
    u32 value;

    entry = (ForceEffectWheels *)((u8 *)&force_effect_wheels + index * 0x50);
    value = entry->device;
    if (value + 0x10000 != 0xffff) {
        force_effect_play_test_pulse(entry, value);
    }
}

typedef struct {
    u32 flags;
    u32 value;
    u32 spring_effect;
} SpringWheelState;

typedef struct {
    u8 type;
    u8 _pad9[3];
    s32 duration;
    s32 start_delay;
    u8 center;
    u8 width;
    u8 negative_saturation;
    u8 positive_saturation;
    u16 negative_coefficient;
    u16 positive_coefficient;
    u8 _pad1C[0x14];
} SpringForceParams;

extern s32 LGDownloadForceEffect();
extern s32 LGUpdateForceEffect();
extern s32 LGStartForceEffect();

void force_effect_start_spring(void *wheel) {
    SpringWheelState *state = (SpringWheelState *)wheel;
    u32 value;
    s32 success;
    SpringForceParams config;
    u32 key;

    config.type = 7;
    config.duration = -1;
    config.width = config.center = config.start_delay = success = 0;
    config.negative_saturation = config.positive_saturation = 0x55;
    config.negative_coefficient = config.positive_coefficient = 0x55;

    value = state->value;
    key = state->spring_effect;
    if (((0x10000) + key) == 0xffff) {
        if (LGDownloadForceEffect(value, &state->spring_effect, &config) >= 0) {
            success = 1;
        }
    } else {
        if (LGUpdateForceEffect(key, &config) >= 0) {
            success = 1;
        }
    }

    if (success != 0 && (state->flags & 1) == 0 &&
        LGStartForceEffect(state->spring_effect) >= 0) {
        state->flags |= 1;
    }
}

typedef struct {
    u32 flags;
    u8 _pad04[4];
    void *data;
} SpringStopState;

void force_effect_stop_spring(void *wheel) {
    SpringStopState *state = (SpringStopState *)wheel;
    if (state->flags & 1) {
        LGStopForceEffect(state->data);
        state->flags &= ~1;
    }
}

typedef struct {
    u32 flags;
    u8 _pad04[8];
    void *cornering_effect;
    void *landing_effect;
    void *boost_effect;
    s32 engine_effect;
    void *hit_effect;
    void *dirt_effect;
    u8 _pad24[4];
    void *crash_effect;
    void *explosion_effect;
} StopAllWheelState;

/* Stop every running effect of the wheel except the spring. */
void force_effect_stop_all_but_spring(void *entry) {
    StopAllWheelState *state = (StopAllWheelState *)entry;

    if (state->flags & 4) {
        LGStopForceEffect(state->landing_effect);
        state->flags &= ~4;
    }
    if (state->flags & 2) {
        LGStopForceEffect(state->cornering_effect);
        state->flags &= ~2;
    }
    if (state->flags & 8) {
        LGStopForceEffect(state->boost_effect);
        state->flags &= ~8;
    }
    if (state->flags & 0x20) {
        LGStopForceEffect(state->hit_effect);
        state->flags &= ~0x20;
    }
    if (state->flags & 0x40) {
        LGStopForceEffect(state->dirt_effect);
        state->flags &= ~0x40;
    }
    if ((u32)(state->engine_effect + 0x10000) != 0xffff) {
        LGDestroyForceEffect(state->engine_effect);
        state->engine_effect = -1;
    }
    state->flags &= ~0x10;
    if (state->flags & 0x80) {
        LGStopForceEffect(state->crash_effect);
        state->flags &= ~0x80;
    }
    if (state->flags & 0x100) {
        LGStopForceEffect(state->explosion_effect);
        state->flags &= ~0x100;
    }
}

typedef struct {
    u32 flags;
    u8 _pad04[8];
    void *cornering_effect;
    void *landing_effect;
    void *boost_effect;
    s32 engine_effect;
    void *hit_effect;
    void *dirt_effect;
} StopDrivingWheelState;

void force_effect_stop_driving(void *wheel) {
    StopDrivingWheelState *state = (StopDrivingWheelState *)wheel;
    if (state->flags & 4) {
        LGStopForceEffect(state->landing_effect);
        state->flags &= ~4;
    }
    if (state->flags & 2) {
        LGStopForceEffect(state->cornering_effect);
        state->flags &= ~2;
    }
    if (state->flags & 8) {
        LGStopForceEffect(state->boost_effect);
        state->flags &= ~8;
    }
    if (state->flags & 32) {
        LGStopForceEffect(state->hit_effect);
        state->flags &= ~32;
    }
    if (state->flags & 64) {
        LGStopForceEffect(state->dirt_effect);
        state->flags &= ~64;
    }
    if ((u32)(state->engine_effect + 0x10000) != 0xffff) {
        LGDestroyForceEffect(state->engine_effect);
        state->engine_effect = -1;
    }
    state->flags &= ~0x10;
}

typedef struct LGFlagsView { u8 open:1; u8 disconnected:1; u8 rest:6; } LGFlagsView;
typedef struct LGDeviceView {
    u8 flags_pad[4]; LGFlagsView flags; u8 _pad0[3];
    u16 value; u8 _pad1[0x44]; u8 payload[1];
} LGDeviceView;
typedef struct {
    u32 flags; LGDeviceView *data; u32 pad8; u32 handle;
    u8 pad10[0x28]; f32 lateral_force; f32 angular_momentum_y;
} CorneringWheelState;
/* Starts the request on a handle (opening the handle first if it is unset); nonzero on success. */
static inline int force_effect_download_or_update(u32 *handle, void *device, void *request) {
    int success = 0;
    u32 h = *handle;

    if (h + 0x10000 == 0xffff) {
        if (LGDownloadForceEffect(device, handle, request) >= 0) {
            success = 1;
        }
    } else {
        if (LGUpdateForceEffect(h, request) >= 0) {
            success = 1;
        }
    }
    return success;
}

typedef struct {
    u8 type;
    u8 _pad01[3];
    s32 duration;
    s32 start_delay;
    u16 magnitude;
    u16 direction;
    s32 attack_time;
    s32 fade_time;
    u8 attack_level;
    u8 fade_level;
    u8 _pad1a[10];
} ConstantForceParams;

void force_effect_update_cornering(void *arg0_p) {
    CorneringWheelState *wheel = (CorneringWheelState *)arg0_p;
    f32 force; f32 unused_float; s32 v13_2; f32 magnitude; s32 negative;
    ConstantForceParams params;
    force = -1.9f * wheel->angular_momentum_y;
    if (force > 25.0f) force = 25.0f;
    else if (force < -25.0f) force = -25.0f;
    force += wheel->lateral_force;
    negative = force < 0.0f;
    magnitude = PPC_FABS(force);
    if (magnitude > 30.0f) {
        magnitude = (f32)(1.5f * (magnitude - 30.0f)) + 30.0f;
        if (magnitude > 170.0f) {
            magnitude = (f32)(0.5f * (magnitude - 170.0f)) + 170.0f;
            if (magnitude > 248.0f) magnitude = 248.0f;
        }
    }
    if (negative) magnitude = -magnitude;
    params.type = 0;
    params.duration = -1;
    params.start_delay = 0;
    params.magnitude = (s32)magnitude;
    params.direction = 90;
    params.attack_time = 0;
    params.fade_time = 0;
    params.attack_level = 0;
    params.fade_level = 190;
    if (force_effect_download_or_update(&wheel->handle, wheel->data, &params) && (wheel->flags & 2) == 0) {
        if (LGStartForceEffect(wheel->handle) >= 0) wheel->flags |= 2;
    }
}

typedef struct {
    s32 flags;
    void *device;
    u8 _pad_08[0x10];
    u32 engine_effect;
    u8 _pad_1c[0x24];
    f32 speed;
    f32 engine_speed;
    u8 _pad_48[4];
    u8 car_flags;
    u8 engine_wave_index;
} EngineWheelState;

typedef struct {
    s8 type;
    u8 _pad_01[3];
    u32 duration;
    u32 start_delay;
    u8 magnitude;
    u8 _pad_0d;
    u16 direction;
    s16 period;
    s16 phase;
    u16 offset;
    s32 attack_time;
    s32 fade_time;
    s8 attack_level;
    s8 fade_level;
} EngineForceParams;


void force_effect_update_engine(void *slot_p)
{
    EngineWheelState *slot = (EngineWheelState *)slot_p;
    u32 digit;
    s32 idx;
    EngineForceParams entry;

    if (slot->car_flags & 1) {
        f32 v = 10.0f * slot->engine_speed;
        if (v > 60.0f) {
            v = 60.0f;
        }
        idx = ((s32)v + 10) & 0xff;
    } else {
        f32 c = 1.0f - (slot->speed / 1000.0f);
        f32 v;
        if (c < 0.1f) {
            c = 0.1f;
        }
        if ((v = 10.0f * slot->engine_speed) > 60.0f) {
            v = 60.0f;
        }
        idx = ((10.0f + v) * c);
    }

    digit = (u8)(*((u8 *)&ranking_force_effect_table + slot->engine_wave_index % 5));

    entry.duration = -1;
    entry.direction = 0x5a;
    entry.start_delay = 0;
    entry.magnitude = idx;
    entry.period = 0x3c;
    entry.type = digit;
    entry.phase = 0;
    entry.offset = 0;
    entry.attack_time = 0;
    entry.fade_time = 0;
    entry.attack_level = 0;
    entry.fade_level = 0;

    if (force_effect_download_or_update(&slot->engine_effect, slot->device, &entry) && !(slot->flags & 0x10)) {
        if (LGStartForceEffect(slot->engine_effect) >= 0) {
            slot->flags |= 0x10;
        }
    }
}

typedef struct {
    u32 flags;
    void *device;
    u8 _pad08[0xc];
    u32 boost_effect;
    u8 _pad18[0x34];
    u8 car_flags;
} BoostWheelState;

typedef struct {
    u8 kind;
    u8 _pad01[3];
    u32 duration;
    u32 start_delay;
    u8 magnitude;
    u8 _pad0d;
    u16 direction;
    u16 period;
    u16 phase;
    u16 offset;
    u32 attack_time;
    u32 fade_time;
    u8 attack_level;
    u8 fade_level;
} Request;

extern s32 LGDownloadForceEffect();
extern s32 LGUpdateForceEffect();
extern s32 LGStartForceEffect();


void force_effect_update_boost(BoostWheelState *state) {
    Request request;

    if (state->car_flags & 8) {
        request.kind = 4;
        request.duration = 0x17c;
        request.start_delay = 0;
        request.magnitude = 0xa0;
        request.direction = 0x5a;
        request.period = 0x1e;
        request.phase = 0;
        request.offset = 0;
        request.attack_time = 5;
        request.fade_time = 100;
        request.attack_level = 0;
        request.fade_level = 0;

        if (!(state->flags & 8)) {
            if (force_effect_download_or_update(&state->boost_effect, state->device, &request) && !(state->flags & 8)) {
                if (LGStartForceEffect(state->boost_effect) >= 0) {
                    state->flags |= 8;
                }
            }
        } else {
            LGStartForceEffect(state->boost_effect);
        }
    }
}

extern s32 LGDownloadForceEffect();
extern s32 LGUpdateForceEffect();
extern s32 LGStartForceEffect();

typedef struct {
    u32 flags;
    void *device;
    u8 spring_and_cornering_effects[8];
    u32 handle10;
    u8 later_effects_and_dirt_level[0x20];
    f32 mass;
    u8 lateral_force_to_engine_speed[0x10];
    f32 local_momentum_y;
    u8 flags4c;
} State;

typedef struct {
    u8 type;
    u8 pad1[3];
    u32 duration;
    u32 start_delay;
    u8 magnitude;
    u8 padd;
    u16 direction;
    u16 period;
    u16 phase;
    u16 offset;
    u8 pad16[2];
    u32 attack_time;
    u32 fade_time;
    u8 attack_level;
    u8 fade_level;
} LandingForceParams;

void force_effect_update_landing(State *state) {
    LandingForceParams request;
    f32 amount;

    if (state->flags4c & 4) {
        amount = -state->local_momentum_y / state->mass;
        amount = (amount - 2.0f) / 2.8000002f;
        if (amount > 1.0f) {
            amount = 1.0f;
        } else if (amount < 0.0f) {
            amount = 0.0f;
        }

        request.type = 2;
        request.duration = (s32)(600.0f * amount) + 300;
        request.start_delay = 0;
        request.magnitude = (s32)(140.0f * amount) + 80;
        request.direction = 90;
        request.period = 100;
        request.phase = 0;
        request.offset = 0;
        request.attack_time = 5;
        request.fade_time = 200;
        request.attack_level = 0;
        request.fade_level = 0;

        if (!(state->flags & 4)) {
            if (force_effect_download_or_update(&state->handle10, state->device, &request) && !(state->flags & 4)) {
                if (LGStartForceEffect(state->handle10) >= 0) {
                    state->flags |= 4;
                }
            }
        } else {
            LGStartForceEffect(state->handle10);
        }
    }
}


extern s32 LGDownloadForceEffect();
extern s32 LGUpdateForceEffect();
extern s32 LGStartForceEffect();

typedef struct {
    u32 flags;
    void *device;
    u8 _pad08[0x14];
    u32 hit_effect;
    u8 _pad20[0x18];
    f32 lateral_force;
    u8 _pad3c[0x10];
    u8 car_flags;
} HitWheelState;

typedef struct {
    u8 kind;
    u8 _pad01[3];
    s32 duration;
    s32 start_delay;
    u8 magnitude;
    u16 direction;
    u16 period;
    u16 phase;
    u16 offset;
    s32 attack_time;
    s32 fade_time;
    u8 attack_level;
    u8 fade_level;
} ForceEffectParams;

void force_effect_update_hit(HitWheelState *state) {
    if (state->car_flags & 0x10) {
        ForceEffectParams request;

        request.kind = 5;
        request.duration = 330;
        request.start_delay = 0;
        request.magnitude = 240;
#if VERSION == VERSION_JPN
        request.direction = 90;
#else
        if (state->lateral_force > 5.0f) {
            request.direction = 90;
        } else if (state->lateral_force < -5.0f) {
            request.direction = 270;
        } else {
            request.direction = 0;
        }
#endif

        request.period = 40;
        request.phase = 0;
        request.offset = 0;
        request.attack_time = 2;
        request.fade_time = 10;
        request.attack_level = 0;
        request.fade_level = 0;

        if (!(state->flags & 0x20)) {
            if (force_effect_download_or_update(&state->hit_effect, state->device, &request) && !(state->flags & 0x20) &&
                LGStartForceEffect(state->hit_effect) >= 0) {
                state->flags |= 0x20;
            }
        } else {
            LGStartForceEffect(state->hit_effect);
        }
    }
}

extern void LGStopForceEffect();
extern s32 LGDownloadForceEffect();
extern s32 LGUpdateForceEffect();
extern s32 LGStartForceEffect();

typedef struct {
    u32 flags;
    void *device;
    u8 _pad08[0x18];
    u32 data;
    u8 _pad24[0x0c];
    u8 dirt_level;
    u8 _pad31[0x0f];
    f32 speed;
    u8 _pad44[8];
    u8 enabled4c;
} DirtWheelState;

typedef struct {
    u8 type;
    u8 _pad01[3];
    s32 duration;
    s32 start_delay;
    u8 magnitude;
    u8 _pad0d;
    s16 direction;
    s16 period;
    s16 phase;
    s16 offset;
    s32 attack_time;
    s32 fade_time;
    u8 attack_level;
    u8 fade_level;
} Packet;

void force_effect_update_dirt(DirtWheelState *state) {
    f32 value;
    Packet packet;

    if (state->enabled4c & 0x20) {
        value = state->speed / 700.0f;
        if (value > 1.0f) {
            value = 1.0f;
        }
        value *= 150.0f;

        if (state->flags & 0x40) {
            u8 converted = value;
            if (converted == state->dirt_level) {
                return;
            }
        }
        state->dirt_level = value;
    } else {
        if (!(state->flags & 0x40)) {
            return;
        }
        LGStopForceEffect(state->data);
        state->flags &= ~0x40;
        return;
    }

    packet.type = 2;
    packet.duration = -1;
    packet.start_delay = 0;
    packet.magnitude = state->dirt_level;
    packet.direction = 0x5a;
    packet.period = 0x28;
    packet.phase = 0;
    packet.offset = 0;
    packet.attack_time = 0;
    packet.fade_time = 0;
    packet.attack_level = 0;
    packet.fade_level = 0;

    if (force_effect_download_or_update(&state->data, state->device, &packet) && !(state->flags & 0x40)) {
        if (LGStartForceEffect(state->data) >= 0) {
            state->flags |= 0x40;
        }
    }
}

#include "types.h"

extern s32 LGDownloadForceEffect();
extern s32 LGUpdateForceEffect();
extern void LGStopForceEffect();
extern s32 LGStartForceEffect();

typedef struct {
    u8 _pad00[4];
    void *device;
    u8 _pad08[0x1c];
    u32 value;
} TestPulseWheelState;

typedef struct {
    u8 type;
    u8 _pad01[3];
    u32 duration;
    u32 start_delay;
    u8 strength;
    u8 _pad0d;
    s16 angle;
    s16 period;
    s16 phase;
    s16 offset;
    u32 attack_time;
    u32 fade_time;
    u8 attack_level;
    u8 fade_level;
} TestPulseParams;

void force_effect_play_test_pulse(TestPulseWheelState *state) {
    u32 value = state->value;

    if (value + 0x10000u == 0xffffu) {
        TestPulseParams config;
        void *device;

        config.type = 2;
        config.duration = 300;
        config.start_delay = 0;
        config.strength = 100;
        config.angle = 90;
        config.period = 15;
        config.phase = 0;
        config.offset = 0;
        config.attack_time = 0;
        config.fade_time = 0;
        config.attack_level = 0;
        config.fade_level = 0;

        device = state->device;
        if (value + 0x10000u == 0xffffu) {
            LGDownloadForceEffect(device, &state->value, &config);
        } else {
            LGUpdateForceEffect(value, &config);
        }
    } else {
        LGStopForceEffect(value);
    }

    LGStartForceEffect(state->value);
}

extern s32 LGDownloadForceEffect();
extern s32 LGUpdateForceEffect();
extern s32 LGStartForceEffect();

typedef struct {
    u32 flags;
    void *device;
    u8 _pad08[0x20];
    u32 value;
    u8 _pad2c[0x20];
    u8 car_flags;
} CrashWheelState;

typedef struct {
    u8 type;
    u8 _pad01[3];
    u32 duration;
    u32 start_delay;
    u8 strength;
    u8 _pad0d;
    s16 angle;
    s16 period;
    s16 phase;
    s16 offset;
    u32 attack_time;
    u32 fade_time;
    u8 attack_level;
    u8 fade_level;
} CrashForceParams;

void force_effect_update_crash(CrashWheelState *state) {
    CrashForceParams config;

    if (!(state->car_flags & 0x40)) {
        return;
    }

    config.type = 4;
    config.duration = 700;
    config.start_delay = 0;
    config.strength = 250;
    config.angle = 90;
    config.period = 100;
    config.phase = 0;
    config.offset = 0;
    config.attack_time = 20;
    config.fade_time = 200;
    config.attack_level = 0;
    config.fade_level = 0;

    if (!(((0x80) & state->flags))) {
        if (force_effect_download_or_update(&state->value, state->device, &config)) {
            if (!(((0x80) & state->flags))) {
                if (LGStartForceEffect(state->value) >= 0) {
                    state->flags |= 0x80;
                }
            }
        }
    } else {
        LGStartForceEffect(state->value);
    }
}

extern s32 LGDownloadForceEffect();
extern s32 LGUpdateForceEffect();
extern s32 LGStartForceEffect();

typedef struct {
    u8 type;
    u8 _pad01[3];
    u32 duration;
    u32 start_delay;
    u8 level;
    u8 _pad0d[1];
    u16 angle;
    u16 period;
    u16 phase;
    u16 offset;
    u32 attack_time;
    u32 fade_time;
    u8 attack_level;
    u8 fade_level;
} ExplosionForceParams;

typedef struct {
    u32 flags;
    void *device;
    u8 _pad08[0x24];
    u32 data;
    u8 _pad30[0x1c];
    u8 car_flags;
} ExplosionWheelState;


void force_effect_update_explosion(ExplosionWheelState *state) {
    ExplosionForceParams config;

    if (state->car_flags & 2) {
        config.type = 4;
        config.duration = 0x258;
        config.start_delay = 0;
        config.level = 0xfa;
        config.angle = 0x32;
        config.period = 0x96;
        config.phase = 0;
        config.offset = 0;
        config.attack_time = 0x14;
        config.fade_time = 0x64;
        config.attack_level = 0;
        config.fade_level = 0;

        if (!(((0x100) & state->flags))) {
            if (force_effect_download_or_update(&state->data, state->device, &config) && !(((0x100) & state->flags)) &&
                LGStartForceEffect(state->data) >= 0) {
                state->flags |= 0x100;
            }
        } else {
            LGStartForceEffect(state->data);
        }
    }
}
