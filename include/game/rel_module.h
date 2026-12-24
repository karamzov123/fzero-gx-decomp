#ifndef GAME_REL_MODULE_H
#define GAME_REL_MODULE_H

#include "types.h"
#include "dolphin/os/OSModule.h"

/* A loaded module and its .bss when that is a block of its own (relocation.c). */
typedef struct RelModule {
    OSModuleHeader *module;
    void *bss;
} RelModule;

void rel_load_module(const char *path, RelModule *rel);
void RelDest(RelModule *rel);

/* The entry points the loaded module's prolog installs for rel_loader.c (defined there). Hand-owned. */
extern void (*rel_loader_mode_main)(void); /* called by rel_loader_call_mode_main */
extern void (*rel_loader_mode_draw)(void); /* called by rel_loader_call_mode_draw */
extern void (*rel_loader_submode_init)(void); /* called by rel_loader_call_submode_init */
extern void (*rel_loader_submode_main)(void); /* called by rel_loader_call_submode_main */
extern void (*rel_loader_submode_exit)(void); /* called by rel_loader_call_submode_exit */

#endif
