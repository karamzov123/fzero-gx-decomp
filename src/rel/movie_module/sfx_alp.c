#include "sofdec/sfx.h"

typedef struct SFXAWork {
    s32 active_count;
    s32 capacity;
    SFXAObject objects[8];
} SFXAWork;

void *memset(void *dst, int value, u32 size);

SFXAWork lbl_12_bss_4C0;

void SFXA_GetLuminance(SFXAObject *object, s32 *low, s32 *high, s32 *reverse) {
    *reverse = object->reverse_luminance;
    *low = object->luminance_low;
    *high = object->luminance_high;
}

void SFXA_SetLuminance(SFXAObject *object, s32 low, s32 high, s32 reverse) {
    object->reverse_luminance = reverse;
    object->luminance_low = low;
    object->luminance_high = high;
    object->need_luminance_update = 1;
}

s32 SFXA_NeedLuminanceUpdate(SFXAObject *object) {
    return object->need_luminance_update;
}

void SFXA_ApplyDefaultTable(SFXAObject *object, s32 adjustment, CFTArgbTable *table) {
    CFT_InitSplitLumaArgbTable(table);
}

void SFXA_UpdateLuminanceTable(SFXAObject *object, s32 adjustment, CFTArgbTable *table) {
    CFT_InitAlphaRampArgbTable(object->reverse_luminance, object->luminance_low, object->luminance_high, table);
    object->need_luminance_update = 0;
}

void SFXA_Destroy(SFXAObject *object) {
    if (object != 0) {
        object->active = 0;
        lbl_12_bss_4C0.active_count--;
    }
}

static inline SFXAObject *sfxa_FindFreeObject(void) {
    SFXAObject *object = lbl_12_bss_4C0.objects;
    s32 i;

    for (i = 0; i < lbl_12_bss_4C0.capacity; i++) {
        if (object->active == 0) {
            return object;
        }
        object++;
    }
    return 0;
}

SFXAObject *SFXA_Create(void) {
    SFXAObject *object = sfxa_FindFreeObject();

    if (object == 0) {
        return object;
    }
    object->reverse_luminance = 0;
    object->luminance_low = 0x1f;
    object->luminance_high = 0x64;
    object->need_luminance_update = 1;
    lbl_12_bss_4C0.active_count++;
    object->active = 1;
    return object;
}

void SFXA_Finish(void) {
}

void SFXA_Init(void) {
    memset(&lbl_12_bss_4C0, 0, sizeof(lbl_12_bss_4C0));
    lbl_12_bss_4C0.capacity = 8;
}
