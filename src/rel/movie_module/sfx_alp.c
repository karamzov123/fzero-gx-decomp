#include "sofdec/sfx.h"

typedef struct SFXAWork {
    s32 active_count;
    s32 capacity;
    SFXAObject objects[8];
} SFXAWork;

#include "msl/string.h"

SFXAWork sfxa_work;

void SFXA_Init(void) {
    memset(&sfxa_work, 0, sizeof(sfxa_work));
    sfxa_work.capacity = 8;
}

void SFXA_Finish(void) {
}

static inline SFXAObject *sfxa_FindFreeObject(void) {
    SFXAObject *object = sfxa_work.objects;
    s32 i;

    for (i = 0; i < sfxa_work.capacity; i++) {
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
    sfxa_work.active_count++;
    object->active = 1;
    return object;
}

void SFXA_Destroy(SFXAObject *object) {
    if (object != 0) {
        object->active = 0;
        sfxa_work.active_count--;
    }
}

void SFXA_UpdateLuminanceTable(SFXAObject *object, s32 frame_number, CFTArgbTable *table) {
    CFT_InitAlphaRampArgbTable(object->reverse_luminance, object->luminance_low, object->luminance_high, table);
    object->need_luminance_update = 0;
}

void SFXA_MakeSplitLumaTable(SFXAObject *object, s32 frame_number, CFTArgbTable *table) {
    CFT_InitSplitLumaArgbTable(table);
}

s32 SFXA_NeedLuminanceUpdate(SFXAObject *object) {
    return object->need_luminance_update;
}

void SFXA_SetLuminance(SFXAObject *object, s32 low, s32 high, s32 reverse) {
    object->reverse_luminance = reverse;
    object->luminance_low = low;
    object->luminance_high = high;
    object->need_luminance_update = 1;
}

void SFXA_GetLuminance(SFXAObject *object, s32 *low, s32 *high, s32 *reverse) {
    *reverse = object->reverse_luminance;
    *low = object->luminance_low;
    *high = object->luminance_high;
}
