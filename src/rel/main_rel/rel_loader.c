#include "version.h"
#include "types.h"
#include "rel/main_rel/globals.h"

typedef struct RelModule {
    void *module;
    void *bss;
} RelModule;

extern u32 fn_1_451C(void);
extern int sprintf(char *buffer, const char *format, ...);
extern void fn_1_A5AA0(const char *path, RelModule *rel);
extern void fn_1_A5C98(RelModule *rel);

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
void fn_1_A96FC(void) {
    char buffer[0x48];

    lbl_1_bss_71670 = fn_1_451C();
    sprintf(buffer, VERSION_SELECT("fze.%s.rel", "fzp.%s.rel", "fz.%s.rel"), lbl_1_data_35A70[lbl_1_bss_960]);
    fn_1_A5AA0(buffer, &lbl_1_bss_71674);
}

void fn_1_A9764(void) {
    lbl_1_bss_7167C();
}

void fn_1_A9790(void) {
    lbl_1_bss_71680();
}

void fn_1_A97BC(void) {
    fn_1_A5C98(&lbl_1_bss_71674);
}

void fn_1_A97E4(void) {
    lbl_1_bss_71684();
}

void fn_1_A9810(void) {
    lbl_1_bss_71688();
}

void fn_1_A983C(void) {
    lbl_1_bss_7168C();
}
