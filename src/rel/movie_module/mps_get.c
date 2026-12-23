#include "types.h"

typedef struct fn_12_68D4_MovieValues {
    u32 value_00;
    u32 value_04;
    u32 value_08;
    u32 value_0c;
    u32 value_10;
    u32 value_14;
    u32 value_18;
    u32 value_1c;
} fn_12_68D4_MovieValues;

typedef struct fn_12_68D4_MovieModule {
    u8 _pad00[0x20];
    fn_12_68D4_MovieValues values;
} fn_12_68D4_MovieModule;

typedef struct fn_12_696C_MovieValues {
    u32 value_00;
    u32 value_04;
    u32 value_08;
    u32 value_0c;
    u32 value_10;
    u32 value_14;
    u32 value_18;
    u32 value_1c;
} fn_12_696C_MovieValues;

typedef struct fn_12_696C_MovieModule {
    u8 _pad00[0x40];
    fn_12_696C_MovieValues values[1];
} fn_12_696C_MovieModule;

typedef struct fn_12_6A18_MovieValues {
    u32 value_14;
    u32 value_18;
    u32 value_1c;
} fn_12_6A18_MovieValues;

typedef struct fn_12_6A18_MovieModule {
    u8 pad[0x14];
    fn_12_6A18_MovieValues values;
} fn_12_6A18_MovieModule;
extern intptr_t mps_check_handle_invalid(uintptr_t arg0);
extern s32 mps_set_error(void *movie, s32 value);

typedef struct {
    u8 pad_00[0xa0];
    fn_12_68D4_MovieValues values;
} fn_12_683C_MovieModule;

int MPS_GetValuesAtA0(fn_12_683C_MovieModule *module, fn_12_68D4_MovieValues *result) {
    if (mps_check_handle_invalid((uintptr_t)module)) {
        return mps_set_error(0, 0xff020203);
    }
    *result = module->values;
    return 0;
}


int MPS_GetValuesAt20(fn_12_68D4_MovieModule *module, fn_12_68D4_MovieValues *result) {
    if (mps_check_handle_invalid( (uintptr_t)(fn_12_68D4_MovieModule *)(module))) {
        return mps_set_error(0, 0xff020202);
    }
    *result = module->values;
    return 0;
}




int MPS_GetValuesAt40Indexed(fn_12_696C_MovieModule *module, fn_12_696C_MovieValues *result, int index) {
    if (mps_check_handle_invalid( (uintptr_t)(fn_12_696C_MovieModule *)(module))) {
        return mps_set_error(0, 0xff020202);
    }
    *result = module->values[index];
    return 0;
}

/* --- rel/movie_module/MPS_GetValuesAt14.c --- */
/* --- rel/movie_module/MPS_GetValuesAt14.c --- */



int MPS_GetValuesAt14(fn_12_6A18_MovieModule *module, fn_12_6A18_MovieValues *result) {
    if (mps_check_handle_invalid( (uintptr_t)(fn_12_6A18_MovieModule *)(module))) {
        return mps_set_error(0, 0xff020201);
    }
    *result = module->values;
    return 0;
}

/* --- rel/movie_module/MPS_Noop6A88.c --- */
// MPS_Noop6A88: empty in retail (single blr).
void MPS_Noop6A88(void) {
}

/* --- rel/movie_module/MPS_Noop6A8C.c --- */
// MPS_Noop6A8C: empty in retail (single blr).
void MPS_Noop6A8C(void) {
}
