/* Loads and unloads the relocatable modules (.rel files). */
#include "types.h"
#include "dolphin/os/OSError.h"
#include "dolphin/os.h"
#include "dolphin/os_address.h"
#include "dol/avfile.h"
#include "game/rel_module.h"
#include "rel/main_rel/heap.h"

extern s32 OSResizeAllocFileLine(void *ptr, u32 size, const char *file, int line);
extern void OSLink(OSModuleHeader *module, void *bss);
extern void OSLinkFixed(OSModuleHeader *module, void *bss);
extern u32 rel_loaded_count;
extern RelModule *rel_loaded_modules[11];

/* LOST CODE (docs/LOST_CODE.md): STRIPPED-FUNCTION STAND-IN, not original code. Nothing in retail calls the function that
 * printed a module's header, so the linker removed it; its format strings are still at the start of this file's .data
 * and name the header's fields in order. */
static void relocation_stripped_print_header(OSModuleHeader *module) {
    OSReport("id                %d\n", module->info.id);
    OSReport("numSections       %d\n", module->info.numSections);
    OSReport("sectionInfoOffset %08xh\n", module->info.sectionInfoOffset);
    OSReport("nameOffset        %08xh [%s]\n", module->info.nameOffset, module->info.nameOffset);
    OSReport("nameSize          %d\n", module->info.nameSize);
    OSReport("\n");
    OSReport("bssSize           %d\n", module->bssSize);
    OSReport("relOffset         %08xh\n", module->relOffset);
    OSReport("impOffset         %08xh\n", module->impOffset);
    OSReport("impSize           %08xh\n", module->impSize);
    OSReport("prolog            %08xh\n", module->prolog);
    OSReport("epilog            %08xh\n", module->epilog);
    OSReport("unresolved        %08xh\n", module->unresolved);
}

void rel_load_module(const char *path, RelModule *rel) {
    AvFile file;
    s32 result;
    u32 file_size;
    void *bss;
    OSModuleHeader *module;
    u32 size;

    if ((s32)rel_loaded_count >= 10) {
        OSReport("%s: ", path);
        OSPanic("relocation.c", 0x3B, "No more relocation module.\n");
    }

    rel_loaded_modules[rel_loaded_count++] = rel;
    rel->module = NULL;
    rel->bss = NULL;

    if (av_file_open(path, &file)) {
        result = file_size = OSRoundUp32B(av_file_get_size(&file));
        rel->module = alloc_from_heap(__OSCurrHeap, file_size, "relocation.c", 0x48);
        result = av_file_read(&file, rel->module, result, 0);
        av_file_close(&file);

        if (result != 0) {
            module = rel->module;
            bss = (u8 *)module + module->fixSize;
            bss = (void *)OSRoundUp32B(bss);
            size = (uintptr_t)bss + module->bssSize - (uintptr_t)module;

            if (size > file_size) {
                result = OSResizeAllocFileLine(module, size, "relocation.c", 0x55);
                if (result == 0) {
                    bss = rel->bss = alloc_from_heap(__OSCurrHeap, rel->module->bssSize, "relocation.c", 0x58);
                }
            }

            /* when the block holds the .bss as well, OSLinkFixed lets it overwrite the relocations */
            if (result != 0) {
                OSLinkFixed(rel->module, bss);
            } else {
                OSLink(rel->module, bss);
            }

            ((void (*)(void))rel->module->prolog)();
        } else {
            OSReport("%s: ", path);
            OSPanic("relocation.c", 0x64, "Cant read module.\n");
        }
    } else {
        OSReport("%s: ", path);
        OSPanic("relocation.c", 0x69, "Cant open module.\n");
    }
}

void RelDest(RelModule *rel) {
    if (rel->module != NULL) {
        ((void (*)(void))rel->module->epilog)();
        OSUnlink(&rel->module->info);

        if (rel_loaded_modules[rel_loaded_count - 1] != rel) {
            OSPanic("relocation.c", 0x78, "RelDest: illeagal purge order\n");
        }

        rel_loaded_count--;

        if (rel->bss != NULL) {
            alloc_free_to_heap(__OSCurrHeap, rel->bss, "relocation.c", 0x7B);
        }
        alloc_free_to_heap(__OSCurrHeap, rel->module, "relocation.c", 0x7C);

        rel->module = NULL;
        rel->bss = NULL;
    }
}

/* MWCC emits .bss objects defined after code in reverse definition order. */
RelModule *rel_loaded_modules[11] __attribute__((aligned(4)));
u32 rel_loaded_count __attribute__((aligned(32)));
