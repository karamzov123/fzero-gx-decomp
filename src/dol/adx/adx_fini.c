#include "types.h"
#include "msl/string.h"
#include "dol/adx_fs.h"

extern void ADXF_CloseAll(void);

s32 adxf_init_cnt;
s32 adx_fini_unread_minus_one;
s32 adx_fini_cleared_s32_a;
s32 adx_fini_cleared_s32_b;
s32 adxf_history_next;
u16 adxf_command_counts[16];
ADXFCommandRecord adxf_history[16];
s32 adxf_ocbi_flag;
AdxfPartitionEntry *adxf_partitions[256];
ADXFFile adxf_obj[16];

/* CRI build stamp: volatile keeps the pointer and its string in the image (ADXF_Init reads it). */
const char *const volatile adxf_build = "\nADXF/GC Ver.7.07 Build:May  9 2003 17:10:05\n";

/* LOST CODE (docs/LOST_CODE.md): STRIPPED-FUNCTION STAND-IN, not original code. Its first references give the .bss
 * order. Name and body follow the MK Deception decomp (CC0; provenance: state/sdkimports/stripped.json). */
s32 ADXF_GetNumCmd(s32 *calls) {
    s32 index;
    s32 total;

    if (adxf_init_cnt == 0) {
        return 0;
    }
    adx_fini_unread_minus_one = -1;
    adx_fini_cleared_s32_a = 0;
    adx_fini_cleared_s32_b = 0;
    adxf_history_next = 0;
    total = 0;
    for (index = 0; index < 8; index++) {
        calls[index] = adxf_command_counts[index];
        total += adxf_history[index].command;
    }
    adxf_ocbi_flag = 0;
    adxf_partitions[0] = NULL;
    total += adxf_obj[0].state;
    return total;
}

void ADXF_Finish(void) {
    if (--adxf_init_cnt == 0) {
        ADXF_CloseAll();
        adx_fini_unread_minus_one = -1;
        adx_fini_cleared_s32_a = 0;
        adx_fini_cleared_s32_b = 0;
        adxf_ocbi_flag = 0;
        adxf_history_next = 0;
        memset(adxf_command_counts, 0, sizeof(adxf_command_counts));
        memset(adxf_history, 0xff, sizeof(adxf_history));
        memset(adxf_partitions, 0, sizeof(adxf_partitions));
        memset(adxf_obj, 0, sizeof(adxf_obj));
    }
}

void ADXF_Init(void) {
    adxf_build;
    if (adxf_init_cnt == 0) {
        memset(adxf_obj, 0, sizeof(adxf_obj));
        memset(adxf_partitions, 0, sizeof(adxf_partitions));
        memset(adxf_history, 0xff, sizeof(adxf_history));
        memset(adxf_command_counts, 0, sizeof(adxf_command_counts));
        adxf_history_next = 0;
        adxf_ocbi_flag = 0;
        adx_fini_cleared_s32_b = 0;
        adx_fini_cleared_s32_a = 0;
        adx_fini_unread_minus_one = -1;
    }
    adxf_init_cnt++;
}
