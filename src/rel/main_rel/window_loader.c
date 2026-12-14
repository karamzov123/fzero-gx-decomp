#include "version.h"
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/face.h"

/* Loads the debug window module (fze.window.rel) and calls its hooks. A translation unit of its own: retail addresses
 * its strings from their own .data base, not from face.c's. No retail name is known for the file. */

FaceWindowModule lbl_1_bss_7ACF8;
u32 lbl_1_bss_7AD00;
u32 lbl_1_bss_7AD04;
u32 lbl_1_bss_7AD08[7];
u32 lbl_1_bss_7AD24[9];
extern u32 lbl_801A6CE0;
extern u32 lbl_801A6CFC;
extern void* fn_1_48E8(u32, u32);
extern void OSLink(void*, void*);
extern void OSReport(const char*, ...);
extern void strcpy(void *, const void *);
extern void strcat(void *, const void *);

/* fzgx:begin fn_1_D2FC0 */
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
void fn_1_D3020(void* unused, FaceWindowModule* output);

void fn_1_D2FC0(void) {
    struct {
        u32 a[16];
    } loc_8;

    strcpy(&loc_8, VERSION_SELECT("fze.", "fzp.", "fz."));
    strcat(&loc_8, "window");
    strcat(&loc_8, ".rel");
    fn_1_D3020(&loc_8, &lbl_1_bss_7ACF8);
}
/* fzgx:end fn_1_D2FC0 */

/* fzgx:begin fn_1_D3020 */
void fn_1_D3020(void* unused, FaceWindowModule* output) {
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
/* fzgx:end fn_1_D3020 */

/* fzgx:begin fn_1_D3144 */
// fn_1_D3144: Conditionally call function pointer from BSS
void fn_1_D3144(void) {
    u32 fn_ptr = lbl_1_bss_7AD00;
    if (fn_ptr != 0) {
        ((void (*)(void))fn_ptr)();
    }
}
/* fzgx:end fn_1_D3144 */

/* fzgx:begin fn_1_D3178 */
void fn_1_D3178(void) {
    u32 fn_ptr = lbl_1_bss_7AD04;
    if (fn_ptr != 0) {
        ((void (*)(void))fn_ptr)();
    }
}
/* fzgx:end fn_1_D3178 */

/* fzgx:begin fn_1_D31AC */
void fn_1_D31AC(void) {
    u32 fn_ptr = lbl_1_bss_7AD08[0];
    if (fn_ptr != 0) {
        ((void (*)(void))fn_ptr)();
    }
}
/* fzgx:end fn_1_D31AC */

/* fzgx:begin fn_1_D31E0 */
void fn_1_D31E0(void) {
    u32 fn_ptr = lbl_1_bss_7AD24[0];
    if (fn_ptr != 0) {
        ((void (*)(void))fn_ptr)();
    }
}
/* fzgx:end fn_1_D31E0 */
