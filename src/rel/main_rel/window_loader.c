#include "version.h"
#include "msl/string.h"
#include "dolphin/os/OSError.h"
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/face.h"

/* Loads the debug window module (fze.window.rel) and calls its hooks. A translation unit of its own: retail addresses
 * its strings from their own .data base, not from face.c's. No retail name is known for the file. */

FaceWindowModule window_loader_module;
void (*window_hook_0)(void);
void (*window_hook_1)(void);
void (*window_hook_2[7])(void);
void (*window_hook_3[9])(void);
extern u32 av_system_flags;
extern uintptr_t av_system_extra_mem_bottom;
extern void* alloc_from_extra_mem_bottom(u32, u32);
extern void OSLink(void*, void*);
/* fzgx:begin window_load */
typedef struct LocalData {
    u8 command_block_and_start[0x34];
    u32 size;
} LocalData;

typedef struct Allocated {
    u8 module_info[0x20];
    u32 bss_size;
    u8 reloc_and_import_info[0x10];
    void (*init)(void);
} Allocated;

extern int DVDOpen(void*, LocalData*);
extern int disc_read_sync(LocalData*, void*, u32, u32);
extern void DVDClose(LocalData*);
void window_load_rel(void* path, FaceWindowModule* output);

void window_load(void) {
    struct {
        u32 a[16];
    } path;

    strcpy((char *)&path, VERSION_SELECT("fze.", "fzp.", "fz."));
    strcat((char *)&path, "window");
    strcat((char *)&path, ".rel");
    window_load_rel(&path, &window_loader_module);
}
/* fzgx:end window_load */

/* fzgx:begin window_load_rel */
void window_load_rel(void* path, FaceWindowModule* output) {
    LocalData local;
    Allocated* object;
    s32 size;

    if ((av_system_flags & 0x8) == 0) {
        return;
    }
    output->data = 0;
    output->aux = 0;
    if (DVDOpen(path, &local) == 0) {
        return;
    }
    size = (local.size + 0x1f) & ~0x1f;
    if (av_system_extra_mem_bottom < 0x82000000) {
        object = alloc_from_extra_mem_bottom(size, 0x20);
        output->data = object;
    } else {
        OSReport("Caution : Debug Window can't use. (Arena problem)\n");
        return;
    }
    if (disc_read_sync(&local, output->data, size, 0) != 0) {
        object = output->data;
        size = 0x20;
        if (object->bss_size != 0) {
            size = object->bss_size;
        }
        output->aux = alloc_from_extra_mem_bottom(size, 0x20);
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
    void (*fn_ptr)(void) = window_hook_0;
    if (fn_ptr != 0) {
        fn_ptr();
    }
}
/* fzgx:end window_call_hook_0 */

/* fzgx:begin window_call_hook_1 */
void window_call_hook_1(void) {
    void (*fn_ptr)(void) = window_hook_1;
    if (fn_ptr != 0) {
        fn_ptr();
    }
}
/* fzgx:end window_call_hook_1 */

/* fzgx:begin window_call_hook_2 */
void window_call_hook_2(void) {
    void (*fn_ptr)(void) = window_hook_2[0];
    if (fn_ptr != 0) {
        fn_ptr();
    }
}
/* fzgx:end window_call_hook_2 */

/* fzgx:begin window_call_hook_3 */
void window_call_hook_3(void) {
    void (*fn_ptr)(void) = window_hook_3[0];
    if (fn_ptr != 0) {
        fn_ptr();
    }
}
/* fzgx:end window_call_hook_3 */
