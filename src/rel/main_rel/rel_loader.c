#include "version.h"
#include "game/rel_module.h"
#include "msl/stdio.h"
#include "types.h"
#include "rel/main_rel/globals.h"

typedef struct RelModule {
    void *module;
    void *bss;
} RelModule;

extern u32 alloc_recreate_main_heap(void);
extern void rel_load_module(const char *path, RelModule *rel);
extern void RelDest(RelModule *rel);

char *rel_loader_module_names[18] = {
    "advertise", "sel", "", "option", "test", "customize", "car_colchg", "acsetup", "movie",
    "story", "title", "testmode", "replay", "pilotpoint", "winning", "profile", "interview", "",
};

u32 rel_loader_main_heap;
RelModule rel_loader_module;
void (*rel_loader_mode_main)(void);
void (*rel_loader_mode_draw)(void);
void (*rel_loader_submode_init)(void);
void (*rel_loader_submode_main)(void);
void (*rel_loader_submode_exit)(void);

// Initialize the driver state and format its startup data.
void rel_loader_load(void) {
    char buffer[0x48];

    rel_loader_main_heap = alloc_recreate_main_heap();
    sprintf(buffer, VERSION_SELECT("fze.%s.rel", "fzp.%s.rel", "fz.%s.rel"), rel_loader_module_names[mode_current]);
    rel_load_module(buffer, &rel_loader_module);
}

void rel_loader_call_mode_main(void) {
    rel_loader_mode_main();
}

void rel_loader_call_mode_draw(void) {
    rel_loader_mode_draw();
}

void rel_loader_unload(void) {
    RelDest(&rel_loader_module);
}

void rel_loader_call_submode_init(void) {
    rel_loader_submode_init();
}

void rel_loader_call_submode_main(void) {
    rel_loader_submode_main();
}

void rel_loader_call_submode_exit(void) {
    rel_loader_submode_exit();
}
