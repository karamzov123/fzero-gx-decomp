/* Imported data, string literals restored by tools/consolidate/data_strings.py; provenance in state/dataimports/. */
#include "types.h"
#include "version.h"


char lbl_1_data_46300[5] __attribute__((aligned(8))) = "Body";
#if VERSION == VERSION_PAL
char part_body_german[10] = "Panzerung";
char part_body_french[12] = "Carrosserie";
char part_body_spanish[8] = "Armaz\363n";
char part_body_italian[7] = "Scocca";
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46308[8] __attribute__((aligned(8))) = "\203{\203f\203B\000";
#pragma explicit_zero_data reset

char lbl_1_data_46310[8] __attribute__((aligned(8))) = "CockPit";
#if VERSION == VERSION_PAL
char part_cockpit_german[8] = "Cockpit"; /* French too */
char part_cockpit_spanish[7] = "Cabina";
char part_cockpit_italian[10] = "Abitacolo";
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46318[16] __attribute__((aligned(VERSION_SELECT(8, 4, 8)))) = "\203R\203b\203N\203s\203b\203g\000\000\000";
#pragma explicit_zero_data reset

char lbl_1_data_46328[6] __attribute__((aligned(VERSION_SELECT(8, 4, 8)))) = "Boost";
#if VERSION == VERSION_PAL
char part_boost_french[6] = "Turbo"; /* Spanish and Italian too */
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46330[28] __attribute__((aligned(VERSION_SELECT(8, 4, 8)))) = "\203u\201[\203X\203g\000\000\000\000parts_%s.tpl\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_1_data_4634C[VERSION_SELECT(0x7C, 0x78, 0x7C)] __attribute__((aligned(4))) = {
    0x43U, 0x75U, 0x73U, 0x74U, 0x6FU, 0x6DU, 0x69U, 0x7AU, 0x65U, 0x00U, 0x00U, 0x00U, 0x25U, 0x73U, 0x20U, 0x25U, 0x73U, 0x25U, 0x73U, 0x00U, 0x70U, 0x61U, 0x72U, 0x74U, 0x73U, 0x5FU, 0x25U, 0x73U, 0x5FU, 0x30U, 0x25U, 0x64U, 0x65U, 0x6DU, 0x62U, 0x2EU, 0x67U, 0x6DU, 0x61U, 0x00U, 0x70U, 0x61U, 0x72U, 0x74U, 0x73U, 0x5FU, 0x25U, 0x73U, 0x5FU, 0x65U, 0x6DU, 0x62U, 0x2EU, 0x67U, 0x6DU, 0x61U, 0x00U, 0x00U, 0x00U, 0x00U, 0x50U, 0x5BU, 0x25U, 0x64U, 0x5DU, 0x3AU, 0x20U, 0x25U, 0x73U, 0x20U, 0x2CU, 0x20U, 0x25U, 0x73U, 0x20U, 0x2CU, 0x20U, 0x25U, 0x73U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x50U, 0x5BU, 0x25U, 0x64U, 0x5DU, 0x20U, 0x49U, 0x6EU, 0x76U, 0x61U, 0x6CU, 0x69U, 0x64U, 0x20U, 0x2EU, 0x2EU, 0x2EU, 0x0AU, 0x00U, 0x00U, 0x25U, 0x33U, 0x64U, 0x20U, 0x00U, 0x00U, 0x00U, 0x00U, 0x25U, 0x33U, 0x64U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U
#if VERSION != VERSION_PAL
    , 0x00U, 0x00U, 0x00U, 0x00U
#endif
};
#pragma explicit_zero_data reset
