#include "types.h"
#include "sofdec/sfx.h"

typedef struct SFXAWork {
    s32 active_count;
    s32 capacity;
    SFXAObject objects[8];
} SFXAWork;

void *memset(void *dst, int value, u32 size);
void fn_12_3B65C(void *table);
void fn_12_3BEF0(s32 reverse, s32 low, s32 high, void *table);

SFXAWork lbl_12_bss_4C0;

/* fzgx:begin fn_12_34A8 */
void fn_12_34A8(SFXAObject *object, s32 *low, s32 *high, s32 *reverse) {
    *reverse = object->reverse_luminance;
    *low = object->luminance_low;
    *high = object->luminance_high;
}
/* fzgx:end fn_12_34A8 */

/* fzgx:begin fn_12_34C4 */
void fn_12_34C4(SFXAObject *object, s32 low, s32 high, s32 reverse) {
    object->reverse_luminance = reverse;
    object->luminance_low = low;
    object->luminance_high = high;
    object->need_luminance_update = 1;
}
/* fzgx:end fn_12_34C4 */

/* fzgx:begin fn_12_34DC */
s32 fn_12_34DC(SFXAObject *object) {
    return object->need_luminance_update;
}
/* fzgx:end fn_12_34DC */

/* fzgx:begin fn_12_34E4 */
void fn_12_34E4(SFXAObject *object, void *unused, void *table) {
    fn_12_3B65C(table);
}
/* fzgx:end fn_12_34E4 */

/* fzgx:begin fn_12_3508 */
void fn_12_3508(SFXAObject *object, void *unused, void *table) {
    fn_12_3BEF0(object->reverse_luminance, object->luminance_low, object->luminance_high, table);
    object->need_luminance_update = 0;
}
/* fzgx:end fn_12_3508 */

/* fzgx:begin fn_12_354C */
void fn_12_354C(SFXAObject *object) {
    if (object != 0) {
        object->active = 0;
        lbl_12_bss_4C0.active_count--;
    }
}
/* fzgx:end fn_12_354C */

/* fzgx:begin fn_12_3570 */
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

SFXAObject *fn_12_3570(void) {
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
/* fzgx:end fn_12_3570 */

/* fzgx:begin fn_12_35EC */
void fn_12_35EC(void) {
}
/* fzgx:end fn_12_35EC */

/* fzgx:begin fn_12_35F0 */
void fn_12_35F0(void) {
    memset(&lbl_12_bss_4C0, 0, sizeof(lbl_12_bss_4C0));
    lbl_12_bss_4C0.capacity = 8;
}
/* fzgx:end fn_12_35F0 */
