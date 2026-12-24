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
#include "rel/main_rel/ranking_api.h"
#include "rel/main_rel/rank_entries.h"
#include "rel/main_rel/credit_line.h"

extern void alloc_recreate_main_heap(void);
#include "game/mode.h"
#include "rel/main_rel/sel_static_api.h"
#include "rel/main_rel/sound_api.h"
#include "game/car_id.h"

extern u8 ac_setup_magcard_state[8];


extern s32 ranking_get_course_records(u32 id, TimeRecord *time, TimeRecord *max_speed, TimeRecord *best_lap);
extern TimeRecord ranking_top_record;


/* --- Owned .data --- */
char ranking_str_file_name[10] __attribute__((aligned(8))) = "ranking.c";
char ranking_str_asterisks[9] __attribute__((aligned(4))) = "********";

/* the engine effect's wave, by machine */
u8 ranking_force_effect_table[8] __attribute__((aligned(4))) = {
    LG_FORCE_SINE, LG_FORCE_SQUARE, LG_FORCE_TRIANGLE, LG_FORCE_SAW_UP, LG_FORCE_SAW_DOWN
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
ForceEffectWheel force_effect_wheels[4];

// Free the old work array, then allocate and clear a new one.
void ranking_alloc(void) {
    RankEntriesView *obj = (RankEntriesView *)ranking_entries[0];

    if (obj != 0) {
        alloc_free_to_heap(__OSCurrHeap, obj, ranking_str_file_name, 0xD50);
        ranking_entries[0] = 0;
    }

    if (ranking_entries[0] == 0) {
        ranking_entries[0] =
            alloc_zeroed_from_heap(__OSCurrHeap, 0x230, ranking_str_file_name, 0xD55);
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
            strncpy(dst[i].name, ranking_str_asterisks, strlen(ranking_str_asterisks));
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


// Forget all wheels and effects.
void force_effect_init(void) {
    s32 i;

    mem_util_set(force_effect_wheels, 0, sizeof(force_effect_wheels));
    for (i = 0; i < 4; i++) {
        force_effect_wheels[i].device = LG_INVALID_HANDLE;
        force_effect_wheels[i].cornering_effect = LG_INVALID_EFFECT;
        force_effect_wheels[i].landing_effect = LG_INVALID_EFFECT;
        force_effect_wheels[i].boost_effect = LG_INVALID_EFFECT;
        force_effect_wheels[i].hit_effect = LG_INVALID_EFFECT;
        force_effect_wheels[i].dirt_effect = LG_INVALID_EFFECT;
        force_effect_wheels[i].engine_effect = LG_INVALID_EFFECT;
        force_effect_wheels[i].spring_effect = LG_INVALID_EFFECT;
        force_effect_wheels[i].test_effect = LG_INVALID_EFFECT;
        force_effect_wheels[i].crash_effect = LG_INVALID_EFFECT;
        force_effect_wheels[i].explosion_effect = LG_INVALID_EFFECT;
        force_effect_wheels[i].car.mass = 0.0f;
        force_effect_wheels[i].dirt_level = 0;
    }
}

// A wheel was plugged in: start with the spring that centers it.
void force_effect_init_wheel(LGHandle device, s32 index) {
    ForceEffectWheel *wheel = &force_effect_wheels[index];

    mem_util_set(wheel, 0, sizeof(*wheel));
    wheel->flags = 0;
    wheel->device = device;
    wheel->spring_effect = LG_INVALID_EFFECT;
    wheel->cornering_effect = LG_INVALID_EFFECT;
    wheel->landing_effect = LG_INVALID_EFFECT;
    wheel->boost_effect = LG_INVALID_EFFECT;
    wheel->hit_effect = LG_INVALID_EFFECT;
    wheel->dirt_effect = LG_INVALID_EFFECT;
    wheel->engine_effect = LG_INVALID_EFFECT;
    wheel->test_effect = LG_INVALID_EFFECT;
    wheel->crash_effect = LG_INVALID_EFFECT;
    wheel->explosion_effect = LG_INVALID_EFFECT;
    wheel->car.mass = 0.0f;
    force_effect_start_spring(wheel);
}

// Copy the state of the car that drives the effects of this wheel.
void force_effect_set_car_state(s32 index, const ForceEffectCarState *car) {
    mem_util_copy(&force_effect_wheels[index].car, car, sizeof(ForceEffectCarState));
}

// Forget the wheel: no effects, no handle.
void force_effect_remove_wheel(s32 index) {
    ForceEffectWheel *wheel = &force_effect_wheels[index];

    wheel->flags = 0;
    wheel->device = LG_INVALID_HANDLE;
}

// Stop all effects of this wheel and start the spring again, if there is a wheel.
void force_effect_reset(s32 index) {
    ForceEffectWheel *wheel = &force_effect_wheels[index];

    if (wheel->device != LG_INVALID_HANDLE) {
        force_effect_stop_all_but_spring(wheel);
        force_effect_start_spring(wheel);
    }
}

void force_effect_update(s32 index) {
    ForceEffectWheel *wheel = &force_effect_wheels[index];

    if (wheel->device != LG_INVALID_HANDLE) {
        if (0.0f == wheel->car.mass) {
            force_effect_reset(index);
            return;
        }
        if (wheel->car.flags & FORCE_CAR_WRECKED) {
            force_effect_stop_driving(wheel);
            force_effect_start_spring(wheel);
        } else {
            force_effect_stop_spring(wheel);
            force_effect_update_cornering(wheel);
            force_effect_update_engine(wheel);
            force_effect_update_landing(wheel);
            force_effect_update_boost(wheel);
            force_effect_update_hit(wheel);
            force_effect_update_dirt(wheel);
        }
        force_effect_update_explosion(wheel);
        force_effect_update_crash(wheel);
    }
}

// Play the test pulse if there is a wheel.
void force_effect_play_test(s32 index) {
    ForceEffectWheel *wheel = &force_effect_wheels[index];

    if (wheel->device != LG_INVALID_HANDLE) {
        force_effect_play_test_pulse(wheel);
    }
}

/* Creates the effect the first time and changes its parameters after that. */
static inline BOOL force_effect_download_or_update(u32 *effect, LGHandle device, const LGForceEffect *params) {
    BOOL success = FALSE;
    u32 id = *effect;

    if (id == LG_INVALID_EFFECT) {
        if (LGDownloadForceEffect(device, effect, params) >= 0) {
            success = TRUE;
        }
    } else {
        if (LGUpdateForceEffect(id, params) >= 0) {
            success = TRUE;
        }
    }
    return success;
}

void force_effect_start_spring(ForceEffectWheel *wheel) {
    LGForceEffect params;

    params.type = LG_FORCE_SPRING;
    params.duration = -1;
    params.start_delay = 0;
    params.u.condition.center = 0;
    params.u.condition.width = 0;
    params.u.condition.negative_saturation = params.u.condition.positive_saturation = 0x55;
    params.u.condition.negative_coefficient = params.u.condition.positive_coefficient = 0x55;

    if (force_effect_download_or_update(&wheel->spring_effect, wheel->device, &params) &&
        (wheel->flags & FORCE_PLAYING_SPRING) == 0 && LGStartForceEffect(wheel->spring_effect) >= 0) {
        wheel->flags |= FORCE_PLAYING_SPRING;
    }
}

void force_effect_stop_spring(ForceEffectWheel *wheel) {
    if (wheel->flags & FORCE_PLAYING_SPRING) {
        LGStopForceEffect(wheel->spring_effect);
        wheel->flags &= ~FORCE_PLAYING_SPRING;
    }
}

/* Stop every running effect of the wheel except the spring. */
void force_effect_stop_all_but_spring(ForceEffectWheel *wheel) {
    if (wheel->flags & FORCE_PLAYING_LANDING) {
        LGStopForceEffect(wheel->landing_effect);
        wheel->flags &= ~FORCE_PLAYING_LANDING;
    }
    if (wheel->flags & FORCE_PLAYING_CORNERING) {
        LGStopForceEffect(wheel->cornering_effect);
        wheel->flags &= ~FORCE_PLAYING_CORNERING;
    }
    if (wheel->flags & FORCE_PLAYING_BOOST) {
        LGStopForceEffect(wheel->boost_effect);
        wheel->flags &= ~FORCE_PLAYING_BOOST;
    }
    if (wheel->flags & FORCE_PLAYING_HIT) {
        LGStopForceEffect(wheel->hit_effect);
        wheel->flags &= ~FORCE_PLAYING_HIT;
    }
    if (wheel->flags & FORCE_PLAYING_DIRT) {
        LGStopForceEffect(wheel->dirt_effect);
        wheel->flags &= ~FORCE_PLAYING_DIRT;
    }
    if (wheel->engine_effect != LG_INVALID_EFFECT) {
        LGDestroyForceEffect(wheel->engine_effect);
        wheel->engine_effect = LG_INVALID_EFFECT;
    }
    wheel->flags &= ~FORCE_PLAYING_ENGINE;
    if (wheel->flags & FORCE_PLAYING_CRASH) {
        LGStopForceEffect(wheel->crash_effect);
        wheel->flags &= ~FORCE_PLAYING_CRASH;
    }
    if (wheel->flags & FORCE_PLAYING_EXPLOSION) {
        LGStopForceEffect(wheel->explosion_effect);
        wheel->flags &= ~FORCE_PLAYING_EXPLOSION;
    }
}

void force_effect_stop_driving(ForceEffectWheel *wheel) {
    if (wheel->flags & FORCE_PLAYING_LANDING) {
        LGStopForceEffect(wheel->landing_effect);
        wheel->flags &= ~FORCE_PLAYING_LANDING;
    }
    if (wheel->flags & FORCE_PLAYING_CORNERING) {
        LGStopForceEffect(wheel->cornering_effect);
        wheel->flags &= ~FORCE_PLAYING_CORNERING;
    }
    if (wheel->flags & FORCE_PLAYING_BOOST) {
        LGStopForceEffect(wheel->boost_effect);
        wheel->flags &= ~FORCE_PLAYING_BOOST;
    }
    if (wheel->flags & FORCE_PLAYING_HIT) {
        LGStopForceEffect(wheel->hit_effect);
        wheel->flags &= ~FORCE_PLAYING_HIT;
    }
    if (wheel->flags & FORCE_PLAYING_DIRT) {
        LGStopForceEffect(wheel->dirt_effect);
        wheel->flags &= ~FORCE_PLAYING_DIRT;
    }
    if (wheel->engine_effect != LG_INVALID_EFFECT) {
        LGDestroyForceEffect(wheel->engine_effect);
        wheel->engine_effect = LG_INVALID_EFFECT;
    }
    wheel->flags &= ~FORCE_PLAYING_ENGINE;
}

void force_effect_update_cornering(ForceEffectWheel *wheel) {
    f32 force;   f32 magnitude; s32 negative;
    LGForceEffect params;
    force = -1.9f * wheel->car.angular_momentum_y;
    if (force > 25.0f) force = 25.0f;
    else if (force < -25.0f) force = -25.0f;
    force += wheel->car.lateral_force;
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
    params.type = LG_FORCE_CONSTANT;
    params.duration = -1;
    params.start_delay = 0;
    params.u.constant.level = (s32)magnitude;
    params.u.constant.angle = 90;
    params.u.constant.attack_time = 0;
    params.u.constant.fade_time = 0;
    params.u.constant.attack_level = 0;
    params.u.constant.fade_level = 190;
    if (force_effect_download_or_update(&wheel->cornering_effect, wheel->device, &params) && (wheel->flags & FORCE_PLAYING_CORNERING) == 0) {
        if (LGStartForceEffect(wheel->cornering_effect) >= 0) wheel->flags |= FORCE_PLAYING_CORNERING;
    }
}

void force_effect_update_engine(ForceEffectWheel *wheel)
{
    u8 wave;
    s32 idx;
    LGForceEffect params;

    if (wheel->car.flags & FORCE_CAR_FULL_ENGINE) {
        f32 v = 10.0f * wheel->car.engine_speed;
        if (v > 60.0f) {
            v = 60.0f;
        }
        idx = ((s32)v + 10) & 0xff;
    } else {
        f32 c = 1.0f - (wheel->car.speed / 1000.0f);
        f32 v;
        if (c < 0.1f) {
            c = 0.1f;
        }
        if ((v = 10.0f * wheel->car.engine_speed) > 60.0f) {
            v = 60.0f;
        }
        idx = ((10.0f + v) * c);
    }

    wave = ranking_force_effect_table[wheel->car.engine_wave_index % 5];

    params.duration = -1;
    params.u.periodic.angle = 0x5a;
    params.start_delay = 0;
    params.u.periodic.level = idx;
    params.u.periodic.period = 0x3c;
    params.type = wave;
    params.u.periodic.phase = 0;
    params.u.periodic.offset = 0;
    params.u.periodic.attack_time = 0;
    params.u.periodic.fade_time = 0;
    params.u.periodic.attack_level = 0;
    params.u.periodic.fade_level = 0;

    if (force_effect_download_or_update(&wheel->engine_effect, wheel->device, &params) && !(wheel->flags & FORCE_PLAYING_ENGINE)) {
        if (LGStartForceEffect(wheel->engine_effect) >= 0) {
            wheel->flags |= FORCE_PLAYING_ENGINE;
        }
    }
}

void force_effect_update_boost(ForceEffectWheel *wheel) {
    LGForceEffect params;

    if (wheel->car.flags & FORCE_CAR_BOOSTED) {
        params.type = LG_FORCE_TRIANGLE;
        params.duration = 0x17c;
        params.start_delay = 0;
        params.u.periodic.level = 0xa0;
        params.u.periodic.angle = 0x5a;
        params.u.periodic.period = 0x1e;
        params.u.periodic.phase = 0;
        params.u.periodic.offset = 0;
        params.u.periodic.attack_time = 5;
        params.u.periodic.fade_time = 100;
        params.u.periodic.attack_level = 0;
        params.u.periodic.fade_level = 0;

        if (!(wheel->flags & FORCE_PLAYING_BOOST)) {
            if (force_effect_download_or_update(&wheel->boost_effect, wheel->device, &params) && !(wheel->flags & FORCE_PLAYING_BOOST)) {
                if (LGStartForceEffect(wheel->boost_effect) >= 0) {
                    wheel->flags |= FORCE_PLAYING_BOOST;
                }
            }
        } else {
            LGStartForceEffect(wheel->boost_effect);
        }
    }
}

void force_effect_update_landing(ForceEffectWheel *wheel) {
    LGForceEffect params;
    f32 amount;

    if (wheel->car.flags & FORCE_CAR_LANDED) {
        amount = -wheel->car.local_momentum_y / wheel->car.mass;
        amount = (amount - 2.0f) / 2.8000002f;
        if (amount > 1.0f) {
            amount = 1.0f;
        } else if (amount < 0.0f) {
            amount = 0.0f;
        }

        params.type = LG_FORCE_SINE;
        params.duration = (s32)(600.0f * amount) + 300;
        params.start_delay = 0;
        params.u.periodic.level = (s32)(140.0f * amount) + 80;
        params.u.periodic.angle = 90;
        params.u.periodic.period = 100;
        params.u.periodic.phase = 0;
        params.u.periodic.offset = 0;
        params.u.periodic.attack_time = 5;
        params.u.periodic.fade_time = 200;
        params.u.periodic.attack_level = 0;
        params.u.periodic.fade_level = 0;

        if (!(wheel->flags & FORCE_PLAYING_LANDING)) {
            if (force_effect_download_or_update(&wheel->landing_effect, wheel->device, &params) && !(wheel->flags & FORCE_PLAYING_LANDING)) {
                if (LGStartForceEffect(wheel->landing_effect) >= 0) {
                    wheel->flags |= FORCE_PLAYING_LANDING;
                }
            }
        } else {
            LGStartForceEffect(wheel->landing_effect);
        }
    }
}

void force_effect_update_hit(ForceEffectWheel *wheel) {
    if (wheel->car.flags & FORCE_CAR_HIT) {
        LGForceEffect params;

        params.type = LG_FORCE_SAW_UP;
        params.duration = 330;
        params.start_delay = 0;
        params.u.periodic.level = 240;
#if VERSION == VERSION_JPN
        params.u.periodic.angle = 90;
#else
        if (wheel->car.lateral_force > 5.0f) {
            params.u.periodic.angle = 90;
        } else if (wheel->car.lateral_force < -5.0f) {
            params.u.periodic.angle = 270;
        } else {
            params.u.periodic.angle = 0;
        }
#endif

        params.u.periodic.period = 40;
        params.u.periodic.phase = 0;
        params.u.periodic.offset = 0;
        params.u.periodic.attack_time = 2;
        params.u.periodic.fade_time = 10;
        params.u.periodic.attack_level = 0;
        params.u.periodic.fade_level = 0;

        if (!(wheel->flags & FORCE_PLAYING_HIT)) {
            if (force_effect_download_or_update(&wheel->hit_effect, wheel->device, &params) && !(wheel->flags & FORCE_PLAYING_HIT) &&
                LGStartForceEffect(wheel->hit_effect) >= 0) {
                wheel->flags |= FORCE_PLAYING_HIT;
            }
        } else {
            LGStartForceEffect(wheel->hit_effect);
        }
    }
}

void force_effect_update_dirt(ForceEffectWheel *wheel) {
    f32 value;
    LGForceEffect params;

    if (wheel->car.flags & FORCE_CAR_ON_DIRT) {
        value = wheel->car.speed / 700.0f;
        if (value > 1.0f) {
            value = 1.0f;
        }
        value *= 150.0f;

        if (wheel->flags & FORCE_PLAYING_DIRT) {
            u8 converted = value;
            if (converted == wheel->dirt_level) {
                return;
            }
        }
        wheel->dirt_level = value;
    } else {
        if (!(wheel->flags & FORCE_PLAYING_DIRT)) {
            return;
        }
        LGStopForceEffect(wheel->dirt_effect);
        wheel->flags &= ~FORCE_PLAYING_DIRT;
        return;
    }

    params.type = LG_FORCE_SINE;
    params.duration = -1;
    params.start_delay = 0;
    params.u.periodic.level = wheel->dirt_level;
    params.u.periodic.angle = 0x5a;
    params.u.periodic.period = 0x28;
    params.u.periodic.phase = 0;
    params.u.periodic.offset = 0;
    params.u.periodic.attack_time = 0;
    params.u.periodic.fade_time = 0;
    params.u.periodic.attack_level = 0;
    params.u.periodic.fade_level = 0;

    if (force_effect_download_or_update(&wheel->dirt_effect, wheel->device, &params) && !(wheel->flags & FORCE_PLAYING_DIRT)) {
        if (LGStartForceEffect(wheel->dirt_effect) >= 0) {
            wheel->flags |= FORCE_PLAYING_DIRT;
        }
    }
}

void force_effect_play_test_pulse(ForceEffectWheel *wheel) {
    u32 value = wheel->test_effect;

    if (value == LG_INVALID_EFFECT) {
        LGForceEffect params;

        params.type = LG_FORCE_SINE;
        params.duration = 300;
        params.start_delay = 0;
        params.u.periodic.level = 100;
        params.u.periodic.angle = 90;
        params.u.periodic.period = 15;
        params.u.periodic.phase = 0;
        params.u.periodic.offset = 0;
        params.u.periodic.attack_time = 0;
        params.u.periodic.fade_time = 0;
        params.u.periodic.attack_level = 0;
        params.u.periodic.fade_level = 0;

        force_effect_download_or_update(&wheel->test_effect, wheel->device, &params);
    } else {
        LGStopForceEffect(value);
    }

    LGStartForceEffect(wheel->test_effect);
}

void force_effect_update_crash(ForceEffectWheel *wheel) {
    LGForceEffect params;

    if (!(wheel->car.flags & FORCE_CAR_CRASHED)) {
        return;
    }

    params.type = LG_FORCE_TRIANGLE;
    params.duration = 700;
    params.start_delay = 0;
    params.u.periodic.level = 250;
    params.u.periodic.angle = 90;
    params.u.periodic.period = 100;
    params.u.periodic.phase = 0;
    params.u.periodic.offset = 0;
    params.u.periodic.attack_time = 20;
    params.u.periodic.fade_time = 200;
    params.u.periodic.attack_level = 0;
    params.u.periodic.fade_level = 0;

    if (!(wheel->flags & FORCE_PLAYING_CRASH)) {
        if (force_effect_download_or_update(&wheel->crash_effect, wheel->device, &params)) {
            if (!(wheel->flags & FORCE_PLAYING_CRASH)) {
                if (LGStartForceEffect(wheel->crash_effect) >= 0) {
                    wheel->flags |= FORCE_PLAYING_CRASH;
                }
            }
        }
    } else {
        LGStartForceEffect(wheel->crash_effect);
    }
}

void force_effect_update_explosion(ForceEffectWheel *wheel) {
    LGForceEffect params;

    if (wheel->car.flags & FORCE_CAR_EXPLODED) {
        params.type = LG_FORCE_TRIANGLE;
        params.duration = 0x258;
        params.start_delay = 0;
        params.u.periodic.level = 0xfa;
        params.u.periodic.angle = 0x32;
        params.u.periodic.period = 0x96;
        params.u.periodic.phase = 0;
        params.u.periodic.offset = 0;
        params.u.periodic.attack_time = 0x14;
        params.u.periodic.fade_time = 0x64;
        params.u.periodic.attack_level = 0;
        params.u.periodic.fade_level = 0;

        if (!(wheel->flags & FORCE_PLAYING_EXPLOSION)) {
            if (force_effect_download_or_update(&wheel->explosion_effect, wheel->device, &params) && !(wheel->flags & FORCE_PLAYING_EXPLOSION) &&
                LGStartForceEffect(wheel->explosion_effect) >= 0) {
                wheel->flags |= FORCE_PLAYING_EXPLOSION;
            }
        } else {
            LGStartForceEffect(wheel->explosion_effect);
        }
    }
}
