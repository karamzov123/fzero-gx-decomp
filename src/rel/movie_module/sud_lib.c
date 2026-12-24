#include "types.h"
#include "msl/string.h"
#include "ppc_intrinsics.h"
const char sud_version_string[] __attribute__((aligned(8))) = "\nCRI SUD/GC Ver.0.02 Build:May  9 2003 15:19:52\n";
const char sud_str_type_d[] __attribute__((aligned(4))) = "D";
const char sud_str_type_c[] __attribute__((aligned(4))) = "C";
const char sud_str_tag_open[] __attribute__((aligned(4))) = "<";
const char sud_str_sudps_tag[] __attribute__((aligned(4))) = "<SUDPS_>";

extern s32 sud_init_cnt;
extern const void *sud_version_pointer;



const void *sud_version_pointer __attribute__((aligned(4)));



s32 sud_init_cnt __attribute__((aligned(32)));

/* --- rel/movie_module/SUD_Init.c --- */

void SUD_Init(void) {
    if (sud_init_cnt < 1) {
        sud_version_pointer = &sud_version_string;
        sud_init_cnt = sud_init_cnt + 1;
    }
}

/* --- rel/movie_module/SUD_Finish.c --- */

void SUD_Finish(void) {
    if (sud_init_cnt > 0) {
        sud_init_cnt--;
    }
}

/* --- rel/movie_module/SUD_IsTypeD.c --- */
/* --- rel/movie_module/SUD_IsTypeD.c --- */
/* --- rel/movie_module/SUD_IsTypeD.c --- */

s32 SUD_IsTypeD(void *data, s32 size) {
    if (data == 0 || size < 0) {
        return 0;
    }
    return strncmp((char *)data + 0x12, sud_str_type_d, 1) == 0;
}

/* --- rel/movie_module/SUD_IsTypeC.c --- */

s32 SUD_IsTypeC(void *data, s32 size) {
    if (data == 0 || size < 0) {
        return 0;
    }
    return strncmp( (const char *)(void *)((char *)data + 0x13), sud_str_type_c, 1) == 0;
}

/* --- rel/movie_module/SUD_SearchSudDat.c --- */

void SUD_SearchSudDat(const u8 *data, s32 size, const u8 **sud_data, s32 *sud_size) {
    s32 i;
    const u8 *p;

    p = data;
    *sud_data = 0;
    *sud_size = 0;
    if (data == 0 || size <= 0) {
        return;
    }
    i = 0;
    while (i < size) {
        if (memcmp(p, sud_str_tag_open, 1) == 0 &&
            memcmp(p, sud_str_sudps_tag, 8) == 0) {
            *sud_data = p;
            *sud_size = (*sud_data == 0) ? 0 : 20;
        }
        p++;
        i++;
    }
}
