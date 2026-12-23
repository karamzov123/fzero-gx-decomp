#include "version.h"
#include "msl/string.h"
#include "dolphin/os/OSError.h"
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/face.h"

/* Loads the debug window module (fze.window.rel) and calls its hooks. A translation unit of its own: retail addresses
 * its strings from their own .data base, not from face.c's. No retail name is known for the file. */

FaceWindowModule lbl_1_bss_7ACF8;
void (*lbl_1_bss_7AD00)(void);
void (*lbl_1_bss_7AD04)(void);
void (*lbl_1_bss_7AD08[7])(void);
void (*lbl_1_bss_7AD24[9])(void);
extern u32 lbl_801A6CE0;
extern uintptr_t lbl_801A6CFC;
extern void* fn_1_48E8(u32, u32);
extern void OSLink(void*, void*);
/* fzgx:begin window_load */
typedef struct LocalData {
    u8 unk_0[0x34];
    u32 size;
} LocalData;

typedef struct Allocated {
    u8 unk_0[0x20];
    u32 size;
    u8 unk_24[0x10];
    void (*init)(void);
} Allocated;

extern int DVDOpen(void*, LocalData*);
extern int fn_80006354(LocalData*, void*, u32, u32);
extern void DVDClose(LocalData*);
void window_load_rel(void* unused, FaceWindowModule* output);

void window_load(void) {
    struct {
        u32 a[16];
    } loc_8;

    strcpy((char *)&loc_8, VERSION_SELECT("fze.", "fzp.", "fz."));
    strcat((char *)&loc_8, "window");
    strcat((char *)&loc_8, ".rel");
    window_load_rel(&loc_8, &lbl_1_bss_7ACF8);
}
/* fzgx:end window_load */

/* fzgx:begin window_load_rel */
void window_load_rel(void* unused, FaceWindowModule* output) {
    LocalData local;
    Allocated* object;
    s32 size;

    if ((lbl_801A6CE0 & 0x8) == 0) {
        return;
    }
    output->data = 0;
    output->aux = 0;
    if (DVDOpen(unused, &local) == 0) {
        return;
    }
    size = (local.size + 0x1f) & ~0x1f;
    if (lbl_801A6CFC < 0x82000000) {
        object = fn_1_48E8(size, 0x20);
        output->data = object;
    } else {
        OSReport("Caution : Debug Window can't use. (Arena problem)\n");
        return;
    }
    if (fn_80006354(&local, output->data, size, 0) != 0) {
        object = output->data;
        size = 0x20;
        if (object->size != 0) {
            size = object->size;
        }
        output->aux = fn_1_48E8(size, 0x20);
        OSLink(output->data, output->aux);
        object = output->data;
        object->init();
    } else {
        OSReport("Caution : Debug Window can't use. (Cant read DVD)\n");
        output->data = 0;
    }
    DVDClose(&local);
}
/* fzgx:end window_load_rel */

/* fzgx:begin window_call_hook_0 */
// window_call_hook_0: Conditionally call function pointer from BSS
void window_call_hook_0(void) {
    void (*fn_ptr)(void) = lbl_1_bss_7AD00;
    if (fn_ptr != 0) {
        fn_ptr();
    }
}
/* fzgx:end window_call_hook_0 */

/* fzgx:begin window_call_hook_1 */
void window_call_hook_1(void) {
    void (*fn_ptr)(void) = lbl_1_bss_7AD04;
    if (fn_ptr != 0) {
        fn_ptr();
    }
}
/* fzgx:end window_call_hook_1 */

/* fzgx:begin window_call_hook_2 */
void window_call_hook_2(void) {
    void (*fn_ptr)(void) = lbl_1_bss_7AD08[0];
    if (fn_ptr != 0) {
        fn_ptr();
    }
}
/* fzgx:end window_call_hook_2 */

/* fzgx:begin window_call_hook_3 */
void window_call_hook_3(void) {
    void (*fn_ptr)(void) = lbl_1_bss_7AD24[0];
    if (fn_ptr != 0) {
        fn_ptr();
    }
}
/* fzgx:end window_call_hook_3 */
