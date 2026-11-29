/* Imported data, string literals restored by tools/consolidate/data_strings.py; provenance in state/dataimports/. */
#include "types.h"
#include "rel/main_rel/data/lbl_1_data_32F0.h"
#include "rel/main_rel/data/lbl_1_data_3310.h"

extern u32 lbl_1_bss_7ADE8[];

#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_1_data_32A8[0xC] __attribute__((aligned(8))) = {
    0x4FU, 0x56U, 0x45U, 0x52U, 0x54U, 0x41U, 0x4BU, 0x45U, 0x00U, 0x00U, 0x00U, 0x00U
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") Data_lbl_1_data_32F0 lbl_1_data_32F0 __attribute__((aligned(8))) = {
    (u8 *)&lbl_1_data_32A8,
    (u8 *)"JUMP",
    (u8 *)"ENEMYHIT",
    (u8 *)"WALLHIT",
    (u8 *)"SIDEBYSIDE",
    (u8 *)"START",
    (u8 *)"GOAL",
    (u8 *)"LAP"
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") Data_lbl_1_data_3310 lbl_1_data_3310 __attribute__((aligned(8))) = {
    (u8 *)&lbl_1_bss_7ADE8
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_1_data_3314 __attribute__((aligned(4))) = 0x03U;
#pragma explicit_zero_data reset
