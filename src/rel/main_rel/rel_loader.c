#include "version.h"
#include "game/rel_module.h"
#include "msl/stdio.h"
#include "types.h"
#include "rel/main_rel/globals.h"

typedef struct RelModule {
    void *module;
    void *bss;
} RelModule;

extern u32 fn_1_451C(void);
extern void fn_1_A5AA0(const char *path, RelModule *rel);
extern void rel_unlink_module(RelModule *rel);

char *lbl_1_data_35A70[18] = {
    "advertise", "sel", "", "option", "test", "customize", "car_colchg", "acsetup", "movie",
    "story", "title", "testmode", "replay", "pilotpoint", "winning", "profile", "interview", "",
};

u32 lbl_1_bss_71670;
RelModule lbl_1_bss_71674;
void (*lbl_1_bss_7167C)(void);
void (*lbl_1_bss_71680)(void);
void (*lbl_1_bss_71684)(void);
void (*lbl_1_bss_71688)(void);
void (*lbl_1_bss_7168C)(void);

// Initialize the driver state and format its startup data.
void rel_loader_load(void) {
    char buffer[0x48];

    lbl_1_bss_71670 = fn_1_451C();
    sprintf(buffer, VERSION_SELECT("fze.%s.rel", "fzp.%s.rel", "fz.%s.rel"), lbl_1_data_35A70[lbl_1_bss_960]);
    fn_1_A5AA0(buffer, &lbl_1_bss_71674);
}

void rel_loader_call_hook_0(void) {
    lbl_1_bss_7167C();
}

void rel_loader_call_hook_1(void) {
    lbl_1_bss_71680();
}

void rel_loader_unload(void) {
    rel_unlink_module(&lbl_1_bss_71674);
}

void rel_loader_call_hook_2(void) {
    lbl_1_bss_71684();
}

void rel_loader_scene_main(void) {
    lbl_1_bss_71688();
}

void rel_loader_call_hook_3(void) {
    lbl_1_bss_7168C();
}
