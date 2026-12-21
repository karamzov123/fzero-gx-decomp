#include "types.h"
#include "sofdec/sfx.h"
#include "sofdec/sj.h"

typedef struct SFXZWork {
    s32 active_count;
    s32 use_direct_conversion;
    s32 capacity;
    SFXZObject objects[8];
} SFXZWork;

void *memset(void *dst, int value, u32 size);
s32 sscanf(const char *text, const char *format, ...);
unsigned char *SJ_SearchTag(const SJCK *source, const char *tag, const char *terminator, SJCK *result);
void SFX_ReportError(void *handle, void *frame, const char *message);
s32 SFX_GetCcirFx(void);

SFXZWork lbl_12_bss_568;

void SFXZ_MakeOrgZ32Table(SFXZObject *object, u32 near_z, u32 far_z, u32 *table);
void sfxzmv_MakeOrgZ32TblByDirect(SFXZObject *object, u32 near_z, u32 far_z, u32 *table);

/* fzgx:begin SFXZ_IsClipRangeValid */
s32 SFXZ_IsClipRangeValid(const SFXZObject *object) {
    f32 near_clip = object->near_clip;
    f32 far_clip = object->far_clip;
    s32 result = 1;

    if (near_clip == 0.0f && far_clip == 0.0f) {
        result = 0;
    }
    return result;
}
/* fzgx:end SFXZ_IsClipRangeValid */

/* fzgx:begin SFXZ_GetClipRange */
void SFXZ_GetClipRange(SFXZObject *object, f32 *near_clip, f32 *far_clip) {
    *near_clip = object->near_clip;
    *far_clip = object->far_clip;
}
/* fzgx:end SFXZ_GetClipRange */

/* fzgx:begin SFXZ_SetClipRange */
void SFXZ_SetClipRange(SFXZObject *object, f32 near_clip, f32 far_clip) {
    s32 valid = 1;

    if (far_clip <= near_clip) {
        valid = 0;
    }
    if (far_clip - near_clip < -14.0f) {
        valid = 0;
    }
    if (valid != 1) {
        SFX_ReportError(0, 0, "E201314: SFXZ_SetZclip : zclip is invalid.");
    }
    object->near_clip = near_clip;
    object->far_clip = far_clip;
}
/* fzgx:end SFXZ_SetClipRange */

/* fzgx:begin SFXZ_MakeZ32Table */
static void sfxz_MakeZ32Tbl(SFXZObject *object, u32 near_z, u32 far_z, u32 *table) {
    u32 *z_table;
    f64 near_clip;
    f64 far_clip;
    f64 scale;
    f64 base;
    f64 range;
    s32 i;

    z_table = table + 0x100;
    if (SFX_GetCcirFx() == 1) {
        SFXZ_MakeOrgZ32Table(object, near_z, far_z, z_table);
    } else {
        sfxzmv_MakeOrgZ32TblByDirect(object, near_z, far_z, z_table);
    }
    near_clip = object->near_clip;
    far_clip = object->far_clip;
    if (lbl_12_bss_568.use_direct_conversion == 1) {
        for (i = 0; i < 0x100; i++) {
            table[i] = z_table[i] & 0x7FFFFF80;
            table[i] <<= 1;
        }
    } else {
        scale = 1.0 / (far_clip - near_clip);
        base = 16777215.0 * far_clip * scale;
        range = far_clip * (16777215.0 * scale * near_clip);
        for (i = 0; i < 0x100; i++) {
            if (z_table[i] == 0) {
                z_table[i] = 1;
            }
            table[i] = (u32)(base - range / (far_clip * z_table[i] / 2147483647.0));
        }
    }
}

static inline unsigned char *sfxz_SearchTag(SFXZObject *object, const char *tag) {
    SJCK source;
    SJCK found;

    if (object->frame_info_set != 1 || object->frame_data == NULL) {
        return NULL;
    }
    source.data = object->frame_data;
    source.len = object->frame_size;
    SJ_SearchTag(&source, tag, "SFXINFE", &found);
    return found.data;
}

void SFXZ_MakeZ32Table(SFXZObject *object, s32 index, u32 *table) {
    u32 z_max;
    u32 z_min;
    u32 first;
    u32 record_size;
    u32 near_z;
    u32 far_z;
    unsigned char *text;

    memset(table, 0, 4);
    text = sfxz_SearchTag(object, "ZMFSIZE");
    if (text == NULL) {
        near_z = 0;
        far_z = 0x7FFFFFFF;
    } else {
        sscanf((char *)text, "%x", &record_size);
        text = sfxz_SearchTag(object, "ZMFDATA");
        if (text == NULL) {
            /* retail sets only near_z on this path */
            near_z = 0x7FFFFFFF;
        } else {
            sscanf((char *)(text + record_size * index), "%x %x %x", &first, &z_min, &z_max);
            near_z = z_min;
            far_z = z_max;
        }
    }
    sfxz_MakeZ32Tbl(object, near_z, far_z, table);
}
/* fzgx:end SFXZ_MakeZ32Table */

/* fzgx:begin SFXZ_MakeZ16Table */
static void sfxz_MakeZ16Tbl(SFXZObject *object, u32 near_z, u32 far_z, u16 *table) {
    u32 *z_table;
    f64 near_clip;
    f64 far_clip;
    f64 scale;
    f64 base;
    f64 range;
    s32 i;

    z_table = (u32 *)(table + 0x100);
    if (SFX_GetCcirFx() == 1) {
        SFXZ_MakeOrgZ32Table(object, near_z, far_z, z_table);
    } else {
        sfxzmv_MakeOrgZ32TblByDirect(object, near_z, far_z, z_table);
    }
    near_clip = object->near_clip;
    far_clip = object->far_clip;
    if (lbl_12_bss_568.use_direct_conversion == 1) {
        for (i = 0; i < 0x100; i++) {
            table[i] = z_table[i] >> 15;
        }
    } else {
        scale = 1.0 / (far_clip - near_clip);
        base = 65535.0 * far_clip * scale;
        range = far_clip * (65535.0 * scale * near_clip);
        for (i = 0; i < 0x100; i++) {
            if (z_table[i] == 0) {
                z_table[i] = 1;
            }
            table[i] = (u16)(base - range / (far_clip * z_table[i] / 2147483647.0));
        }
    }
}

void SFXZ_MakeZ16Table(SFXZObject *object, s32 index, u16 *table) {
    u32 z_max;
    u32 z_min;
    u32 first;
    u32 record_size;
    u32 near_z;
    u32 far_z;
    unsigned char *text;

    memset(table, 0, 2);
    text = sfxz_SearchTag(object, "ZMFSIZE");
    if (text == NULL) {
        near_z = 0;
        far_z = 0x7FFFFFFF;
    } else {
        sscanf((char *)text, "%x", &record_size);
        text = sfxz_SearchTag(object, "ZMFDATA");
        if (text == NULL) {
            /* retail sets only near_z on this path */
            near_z = 0x7FFFFFFF;
        } else {
            sscanf((char *)(text + record_size * index), "%x %x %x", &first, &z_min, &z_max);
            near_z = z_min;
            far_z = z_max;
        }
    }
    sfxz_MakeZ16Tbl(object, near_z, far_z, table);
}
/* fzgx:end SFXZ_MakeZ16Table */

/* fzgx:begin SFXZ_MakeOrgZ32Table */
void SFXZ_MakeOrgZ32Table(SFXZObject *object, u32 near_z, u32 far_z, u32 *table) {
    s32 i, j, k, l, m, n, o, p;
    u8 *ccir_table;
    u32 *z_table;

    z_table = table + 0x100;
    ccir_table = (u8 *)(z_table + 0x100);
    for (k = 0; k <= 15; k++) {
        ccir_table[k] = 0;
    }
    for (j = 16; j <= 235; j++) {
        ccir_table[j] = (u8)(1.164f * (f32)(j - 16));
    }
    for (l = 236; l <= 255; l++) {
        ccir_table[l] = 255;
    }
    if (far_z == 0x80000000U) {
        far_z = 0x7FFFFFFF;
    }
    if (near_z == 0x80000000U) {
        near_z = 0x7FFFFFFF;
    }
    for (m = 0; m < 9; m++) {
        z_table[m] = 0;
    }
    for (i = 9; i < 17; i++) {
        z_table[i] = near_z;
    }
    if (near_z == far_z) {
        for (i = 17; i < 224; i++) {
            z_table[i] = near_z;
        }
    } else {
        for (i = 17; i < 224; i++) {
            z_table[i] = near_z + (i - 17) * ((far_z - near_z) / 207);
        }
    }
    for (n = 224; n < 240; n++) {
        z_table[n] = far_z;
    }
    for (o = 240; o < 256; o++) {
        z_table[o] = 0x7FFFFFFF;
    }
    for (p = 0; p <= 255; p++) {
        table[p] = z_table[ccir_table[p]];
    }
}
/* fzgx:end SFXZ_MakeOrgZ32Table */

/* fzgx:begin sfxzmv_MakeOrgZ32TblByDirect */
void sfxzmv_MakeOrgZ32TblByDirect(SFXZObject *object, u32 near_z, u32 far_z, u32 *table) {
    s32 i;
    if (far_z == 0x80000000U) {
        far_z = 0x7FFFFFFF;
    }
    if (near_z == 0x80000000U) {
        near_z = 0x7FFFFFFF;
    }
    for (i = 0; i < 9; i++) {
        table[i] = 0;
    }
    for (i = 9; i < 17; i++) {
        table[i] = near_z;
    }
    if (near_z == far_z) {
        for (i = 17; i < 224; i++) {
            table[i] = near_z;
        }
    } else {
        for (i = 17; i < 224; i++) {
            table[i] = near_z + (i - 17) * ((far_z - near_z) / 207);
        }
    }
    for (i = 224; i < 240; i++) {
        table[i] = far_z;
    }
    for (i = 240; i < 256; i++) {
        table[i] = 0x7FFFFFFF;
    }
}
/* fzgx:end sfxzmv_MakeOrgZ32TblByDirect */

/* fzgx:begin SFXZ_ParseTagInfo */
void SFXZ_ParseTagInfo(SFXZObject *object, u8 *data, s32 size) {
    SJCK result;
    SJCK source;

    object->tag_info_set = 1;
    object->tag_data = data;
    object->tag_size = size;
    if (object->tag_data == 0) {
        object->header_info_set = 1;
        object->header_data = 0;
        object->header_size = 0;
        object->frame_info_set = 1;
        object->frame_data = 0;
        object->frame_size = 0;
        return;
    }
    source.data = object->tag_data;
    source.len = object->tag_size;
    SJ_SearchTag(&source, "ZMHDR", "SFXINFE", &result);
    object->header_info_set = 1;
    object->header_data = result.data;
    object->header_size = result.len;
    SJ_SearchTag(&source, "ZMVFRM", "SFXINFE", &result);
    object->frame_info_set = 1;
    object->frame_data = result.data;
    object->frame_size = result.len;
}
/* fzgx:end SFXZ_ParseTagInfo */

/* fzgx:begin SFXZ_Destroy */
void SFXZ_Destroy(SFXZObject *object) {
    if (object != 0) {
        object->active = 0;
        lbl_12_bss_568.active_count--;
    }
}
/* fzgx:end SFXZ_Destroy */

/* fzgx:begin SFXZ_Create */
static inline SFXZObject *sfxz_FindFreeObject(void) {
    SFXZObject *object = lbl_12_bss_568.objects;
    s32 remaining = lbl_12_bss_568.capacity;

    while (remaining > 0) {
        if (object->active == 0) {
            return object;
        }
        object++;
        remaining--;
    }
    return 0;
}

SFXZObject *SFXZ_Create(void) {
    SFXZObject *object = sfxz_FindFreeObject();

    if (object != 0) {
        object->near_clip = 0.0f;
        object->far_clip = 0.0f;
        lbl_12_bss_568.active_count++;
        object->active = 1;
    }
    return object;
}
/* fzgx:end SFXZ_Create */

/* fzgx:begin SFXZ_StubA */
void SFXZ_StubA(void) {
}
/* fzgx:end SFXZ_StubA */

/* fzgx:begin SFXZ_StubB */
void SFXZ_StubB(void) {
    memset(&lbl_12_bss_568, 0, sizeof(lbl_12_bss_568));
    lbl_12_bss_568.capacity = 8;
    lbl_12_bss_568.use_direct_conversion = 0;
}
/* fzgx:end SFXZ_StubB */
