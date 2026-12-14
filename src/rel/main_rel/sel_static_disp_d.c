#include "types.h"
#include "version.h"
#include "rel/main_rel/archive_load.h"
#include "game/main_rel/parts.h"
#include "rel/main_rel/part_display.h"
#include "ppc_intrinsics.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
#include "game/pad.h"
#include "rel/main_rel/sel_static_disp.h"
#include "font.h"
#include "rel/main_rel/game.h"
#include "rel/main_rel/car_test.h"

typedef float f32;

typedef unsigned char u8;

typedef struct {
    u8 data[4];
    f32 value;
    u8 tail[8];
} Fn1_14E9E4Entry;

typedef unsigned short u16;

/* The three part records have stride 0x360. Each model slot points to
 * a reference with the model handle at offset 8. */
typedef struct {
    void *model;
} PartModelHandle;

typedef struct {
    u8 pad[8];
    PartModelHandle *handle;
} PartModelRef;

typedef struct {
    u8 pad[0x344];
    PartModelRef *ref;
} PartModelSlot;

typedef struct CompareEntry {
    s16 index;
    f32 value;
} CompareEntry;
extern u32 lbl_801A66A4;
extern void fn_1_14A1AC(u8 arg);
extern void fn_1_A2D84(u32 arg0);
extern f64 lbl_1_rodata_99B0;
extern int fn_1_8623C(void);
extern u32 lbl_801A66B4;
extern void fn_1_14E9E4(s16 arg0, void *arg1);
extern int sprintf(char *s, const char *format, ...);
extern char *strcpy(char *dst, const char *src);
extern void fn_1_14A9D0(u8 arg0, s32 arg1, u32 arg2, u32 arg3, s32 arg4, s32 arg5);
extern void fn_1_14BFD8(s16 port, u8 *sel, s32 arg2);
extern void fn_1_14CA4C(void);
extern void fn_1_8019C(void *arg0);
extern u8 __lower_map[];
extern size_t strlen(const char *str);
extern void fn_1_12AB38(void *arg0);
extern void *fn_1_D3884(void *name);
extern void fn_80071718(void *arg0);
extern void fn_800711A8(void *arg0);
extern s16 fn_1_14F344(s16);
extern u8 *fn_1_14F608(s16 arg0);
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern s32 fn_1_14FE48(void *arg0, void *arg1);
extern void *fn_1_14FDAC(void *arg0, void *arg1, s16 arg2, void *arg3);
extern s16 fn_1_14F090(s16, s16);
extern s16 fn_1_14F01C(s16);
extern s32 fn_1_465D0(char *path, s32 arg1);
extern void fn_1_14BFB8(void);
extern u32 lbl_801A63C0;
extern u32 fn_1_14D6D8(s16 index);
extern void fn_1_14DEC8(void *arg0, void **arg1, void **arg2, s16 arg3, int mode, f32 alpha);
extern void fn_1_14E09C(void *arg0, void *arg1, s16 arg2, int mode, f32 alpha);
extern void fn_1_14E1E0(void *arg0, void *arg1, s16 arg2, int mode, f32 alpha);
extern void fn_1_3F2A0(void);
extern void fn_1_1556B4(u8 arg0, u8 arg1);
extern u32 fn_1_155F8C(void);
extern s32 fn_1_14CEB8(u8 *name);
extern void fn_1_155FB4(char *arg);
extern char *strncpy(char *dst, const char *src, size_t n);
extern void fn_80008BEC(void *dest, int value, u32 size);
extern u8 *strstr(const u8 *str, const u8 *needle);
extern const u8 lbl_1_rodata_9828[172];
extern const u8 lbl_1_rodata_98D4[208];
extern void fn_1_55FF0(f32 scale);
extern void fn_80072558(void);
extern void fn_1_151C3C(s16 index, s16 row);
extern void fn_1_556B8(void *value);
extern void fn_1_55210(void *value);
extern void fn_1_151C78(void);
extern void lbl_8006E0A4(void *);
extern void lbl_8006DAEC(void);
extern void lbl_8006DBE4(void);
extern void lbl_8006DC20(void);
extern char * fn_1_14EBF8(s16, char *, s16);
extern char * fn_1_14EA74(s16, char *, s16);
extern s32 fn_1_14ED00(s16 arg0, void *arg1, s16 arg2);
extern u8 lbl_1_bss_718E0[];
extern u32 fn_1_155F7C(void);


#include "rel/main_rel/data/lbl_1_data_45214.h"
#include "rel/main_rel/data/lbl_1_rodata_9B04.h"
#include "rel/main_rel/data/lbl_1_rodata_9C30.h"
#include "rel/main_rel/data/lbl_1_rodata_A18C.h"
#include "rel/main_rel/data/lbl_1_rodata_A894.h"
#include "rel/main_rel/data/lbl_1_rodata_AF9C.h"
#include "rel/main_rel/data/lbl_1_rodata_B794.h"
#include "rel/main_rel/data/lbl_1_rodata_B884.h"
#include "rel/main_rel/data/lbl_1_rodata_CE10.h"





extern const u8 lbl_1_rodata_B8D8[1200];
extern const u8 lbl_1_rodata_BD88[2400];
extern const u8 lbl_1_rodata_C6E8[1200];
extern const u8 *const lbl_1_rodata_CB98[75];

extern char lbl_1_data_462B8[3];
extern char lbl_1_data_462BC[2];
extern char lbl_1_data_462C0[3];
extern char lbl_1_data_462C4[2];
extern char lbl_1_data_462C8[3];
extern char lbl_1_data_462CC[3];
extern char lbl_1_data_462D0[2];
extern char lbl_1_data_462D4[3];
extern char lbl_1_data_462D8[2];
extern char lbl_1_data_46300[5];
extern char lbl_1_data_46308[8];
extern char lbl_1_data_46310[8];
extern char lbl_1_data_46318[16];
extern char lbl_1_data_46328[6];
extern char lbl_1_data_46330[28];

u8 lbl_1_bss_8E62C[132] __attribute__((aligned(4)));
u8 lbl_1_bss_8E598[148] __attribute__((aligned(8)));


char lbl_1_data_43E78[10] __attribute__((aligned(8))) = "Gladiator";

#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_1_data_43E84[4] __attribute__((aligned(4))) = {
    0x00U, 0x00U, 0x00U, 0x00U
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") struct {
    u8 *entries[462];
    u32 sentinel[2];
} lbl_1_data_44818 __attribute__((aligned(8))) = {
    {
    (u8 *)&lbl_1_data_43E78,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203O\203\211\203f\203B\203G\201[\203^\201[\000\000\000",
    (u8 *)"Jabberwock",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203W\203\203\203o\203E\203H\203b\203N\000",
    (u8 *)"Final Evolution",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203t\203@\203C\203i\203\213\201@\203G\203{\203\212\203\205\201[\203V\203\207\203\223\000\000" "\000",
    (u8 *)"Super Nova",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203X\201[\203p\201[\201@\203m\203\224\203@\000\000\000",
    (u8 *)"Satellite Orb",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203T\203e\203\211\203C\203g \203I\201[\203u\000\000",
    (u8 *)"Hard Banger",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203n\201[\203h\201@\203o\203\223\203K\201[\000\000\000",
    (u8 *)"Big Ace",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203r\203b\203O\201@\203G\201[\203X\000",
    (u8 *)"Hippopotamus",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203q\203|\203p\203^\203}\203X\000\000\000",
    (u8 *)"Don Quixote",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203h\203\223\201@\203L\203z\201[\203e\000",
    (u8 *)"Red Salamander",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203\214\203b\203h\201@\203T\203\211\203}\203\223\203_\201[\000\000\000",
    (u8 *)"Queen Sapphire",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203N\203C\201[\203\223 \203T\203t\203@\203C\203A",
    (u8 *)"Centaurus",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203P\203\223\203^\203E\203\213\203X\000\000\000",
    (u8 *)"Grand Elephant",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203O\203\211\203\223\203h \203G\203\214\203t\203@\203\223\203g\000\000",
    (u8 *)"Triumph",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203g\203\211\203C\203A\203\223\203t\000\000\000",
    (u8 *)"Scorcher",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203X\203R\203b\203`\203\203\201[\000\000\000",
    (u8 *)"Blue Streak",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203u\203\213\201[\203X\201@\203g\203\212\201[\203N\000",
    (u8 *)"White Sylph",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203z\203\217\203C\203g\201@\203V\203\213\203t\000\000\000",
    (u8 *)"Carbuncle",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203J\201[\203o\203\223\203N\203\213\000\000\000",
    (u8 *)"Pleiades",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203v\203\214\203A\203f\203B\201[\203Y\000",
    (u8 *)"Chrono Symphony",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203N\203\215\203m \203V\203\223\203t\203H\203j\201[",
    (u8 *)"Icarus Wing",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203C\203J\203\215\203X \203E\203C\203\223\203O\000\000",
    (u8 *)"Gargoyle",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203K\201[\203S\203C\203\213\000",
    (u8 *)"Out Rider",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203A\203E\203g\203\211\203C\203_\201[\000",
    (u8 *)"Liberator",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203\212\203x\203\214\203C\203^\201[\000\000\000",
    (u8 *)"Trickster",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203g\203\212\203b\203N\203X\203^\201[\000",
    (u8 *)"Savanna Buggy",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203T\203o\203\223\203i \203o\203M\201[",
    (u8 *)"Blue Undine",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203u\203\213\201[\201@\203E\203\223\203f\203B\201[\203l\000\000\000",
    (u8 *)"Valkyrie",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203\224\203@\203\213\203L\203\212\201[\000\000\000",
    (u8 *)"Fortissimo",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203t\203H\203\213\203e\203B\203b\203V\203\202\000\000\000",
    (u8 *)"Bird Of Paradise",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203o\201[\203h\201@\203I\203u\201@\203p\203\211\203_\203C\203X\000\000\000",
    (u8 *)"Bahamut",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203o\203n\203\200\201[\203g\000",
    (u8 *)"Southern Cross",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203T\203U\203\223\201@\203N\203\215\203X\000",
    (u8 *)"Sockdolager",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203\\\203b\203N\203h\203\214\203C\203K\201[\000\000\000",
    (u8 *)"High Roller",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203n\203C \203\215\201[\203\211\201[\000\000",
    (u8 *)"Strong Gustav",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203X\203g\203\215\203\223\203O \203O\203X\203^\203t",
    (u8 *)"Desert Camel",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203f\203U\201[\203g\201@\203L\203\203\203\201\203\213\000",
    (u8 *)"Mammoth Impact",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203}\203\223\203\202\203X\201@\203C\203\223\203p\203N\203g\000\000\000",
    (u8 *)"Curio Rider",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203N\203\212\203I\201@\203\211\203C\203_\201[\000\000\000",
    (u8 *)"Muscle Empress",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203}\203b\203X\203\213 \203G\203\223\203v\203\214\203X",
    (u8 *)"Nightmare",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203i\203C\203g\203\201\203A\000",
    (u8 *)"Almagest",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203A\203\213\203}\203Q\203X\203g\000\000\000",
    (u8 *)"King Neptune",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203L\203\223\203O \203l\203v\203`\203\205\201[\203\223",
    (u8 *)"Bandersnatch",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203o\203\223\203_\201[\203X\203i\203b\203`\000\000\000",
    (u8 *)"Beat The Beast",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203r\201[\203g \203U \203r\201[\203X\203g\000",
    (u8 *)"Liberty Triton",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203\212\203o\203e\203B \203g\203\212\203g\203\223\000\000",
    (u8 *)"Fire Ball",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203t\203@\203C\203A\201[\201@\203{\201[\203\213\000",
    (u8 *)"Poseidon",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203|\203Z\203C\203h\203\223\000",
    (u8 *)"Leviathan",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203\212\203o\203C\203A\203T\203\223\000\000\000",
    (u8 *)"Final Revolution",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203t\203@\203C\203i\203\213\201@\203\214\203{\203\212\203\205\201[\203V\203\207\203\223\000\000" "\000",
    (u8 *)"Notorious Gear",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203m\201[\203g\203\212\203A\203X\201@\203M\203A\000",
    (u8 *)"Trailblazer",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203g\203\214\203C\203\213\203u\203\214\203C\203U\201[\000",
    (u8 *)"Enigma",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203G\203j\203O\203}\000\000\000",
    (u8 *)"Alexander",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203A\203\214\203N\203T\203\223\203_\201[\000",
    (u8 *)"Excalibur",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203G\203N\203X\203J\203\212\203o\201[\000",
    (u8 *)"Hermes Star",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203w\203\213\203\201\203X \203X\203^\201[",
    (u8 *)"Thunder Storm",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203T\203\223\203_\201[\201@\203X\203g\201[\203\200\000",
    (u8 *)"Crazy Minotaur",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203N\203\214\203C\203W\201[\201@\203~\203m\203^\203E\203\211\203X\000\000\000",
    (u8 *)"Kaleidoscope",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203J\203\214\203C\203h\203X\203R\201[\203v\000\000\000",
    (u8 *)"Eliminator",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203G\203\212\203~\203l\203C\203^\201[\000",
    (u8 *)"Long Shot",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203\215\203\223\203O\201@\203V\203\207\203b\203g\000\000\000",
    (u8 *)"Salvation",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203T\203\213\203x\203C\203V\203\207\203\223\000",
    (u8 *)"Sleipnir",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203X\203\214\203C\203v\203j\203\213\000\000\000",
    (u8 *)"Emerald Pegasus",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203G\203\201\203\211\203\213\203h \203y\203K\203T\203X",
    (u8 *)"Master Work",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203}\203X\203^\201[\201@\203\217\201[\203N\000\000\000",
    (u8 *)"Van Guard",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203\224\203@\203\223\201@\203K\201[\203h\000",
    (u8 *)"Splash Mermaid",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203X\203v\203\211\203b\203V\203\205 \203}\201[\203\201\203C\203h",
    (u8 *)"Aqua Griffin",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203A\203N\203A\201@\203O\203\212\203t\203B\203\223\000",
    (u8 *)"Turbulence",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203^\201[\203r\203\205\203\211\203\223\203X\000",
    (u8 *)"Hermit Crab",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203n\201[\203~\203b\203g \203N\203\211\203u\000\000",
    (u8 *)"Astro Scorpion",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203A\203X\203g\203\215\201@\203X\203R\201[\203s\203I\203\223\000",
    (u8 *)"Prominence",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203v\203\215\203~\203l\203\223\203X\000\000\000",
    (u8 *)"El Dorado",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203G\203\213 \203h\203\211\201[\203h\000\000",
    (u8 *)"Paper Craft",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203y\201[\203p\201[\201@\203N\203\211\203t\203g\000",
    (u8 *)"Dragoon",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203h\203\211\203O\201[\203\223\000",
    (u8 *)"Junk Rider",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203W\203\203\203\223\203N\201@\203\211\203C\203_\201[\000",
    (u8 *)"Ground Wave",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203O\203\211\203\223\203h\201@\203E\203F\203C\203u\000",
    (u8 *)"Fantasista",
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)&lbl_1_data_43E84,
    (u8 *)"\203t\203@\203\223\203^\203W\203X\203^"
    },
    { 0xFFFFFFFFU, 0xFFFFFFFFU }
};
#pragma explicit_zero_data reset

char lbl_1_data_44F58[6] __attribute__((aligned(8))) = "BDY01";

char lbl_1_data_44F60[6] __attribute__((aligned(8))) = "BDY02";

char lbl_1_data_44F68[6] __attribute__((aligned(8))) = "BDY03";

char lbl_1_data_44F70[6] __attribute__((aligned(8))) = "BDY04";

char lbl_1_data_44F78[6] __attribute__((aligned(8))) = "BDY05";

char lbl_1_data_44F80[6] __attribute__((aligned(8))) = "BDY06";

char lbl_1_data_44F88[6] __attribute__((aligned(8))) = "BDY07";

char lbl_1_data_44F90[6] __attribute__((aligned(8))) = "BDY08";

char lbl_1_data_44F98[6] __attribute__((aligned(8))) = "BDY09";

char lbl_1_data_44FA0[6] __attribute__((aligned(8))) = "BDY10";

char lbl_1_data_44FA8[6] __attribute__((aligned(8))) = "BDY11";

char lbl_1_data_44FB0[6] __attribute__((aligned(8))) = "BDY12";

char lbl_1_data_44FB8[6] __attribute__((aligned(8))) = "BDY13";

char lbl_1_data_44FC0[6] __attribute__((aligned(8))) = "BDY14";

char lbl_1_data_44FC8[6] __attribute__((aligned(8))) = "BDY15";

char lbl_1_data_44FD0[6] __attribute__((aligned(8))) = "BDY16";

char lbl_1_data_44FD8[6] __attribute__((aligned(8))) = "BDY17";

char lbl_1_data_44FE0[6] __attribute__((aligned(8))) = "BDY18";

char lbl_1_data_44FE8[6] __attribute__((aligned(8))) = "BDY19";

char lbl_1_data_44FF0[6] __attribute__((aligned(8))) = "BDY20";

char lbl_1_data_44FF8[6] __attribute__((aligned(8))) = "BDY21";

char lbl_1_data_45000[6] __attribute__((aligned(8))) = "BDY22";

char lbl_1_data_45008[6] __attribute__((aligned(8))) = "BDY23";

char lbl_1_data_45010[6] __attribute__((aligned(8))) = "BDY24";

char lbl_1_data_45018[6] __attribute__((aligned(8))) = "BDY25";

char lbl_1_data_45020[6] __attribute__((aligned(8))) = "CPT01";

char lbl_1_data_45028[6] __attribute__((aligned(8))) = "CPT02";

char lbl_1_data_45030[6] __attribute__((aligned(8))) = "CPT03";

char lbl_1_data_45038[6] __attribute__((aligned(8))) = "CPT04";

char lbl_1_data_45040[6] __attribute__((aligned(8))) = "CPT05";

char lbl_1_data_45048[6] __attribute__((aligned(8))) = "CPT06";

char lbl_1_data_45050[6] __attribute__((aligned(8))) = "CPT07";

char lbl_1_data_45058[6] __attribute__((aligned(8))) = "CPT08";

char lbl_1_data_45060[6] __attribute__((aligned(8))) = "CPT09";

char lbl_1_data_45068[6] __attribute__((aligned(8))) = "CPT10";

char lbl_1_data_45070[6] __attribute__((aligned(8))) = "CPT11";

char lbl_1_data_45078[6] __attribute__((aligned(8))) = "CPT12";

char lbl_1_data_45080[6] __attribute__((aligned(8))) = "CPT13";

char lbl_1_data_45088[6] __attribute__((aligned(8))) = "CPT14";

char lbl_1_data_45090[6] __attribute__((aligned(8))) = "CPT15";

char lbl_1_data_45098[6] __attribute__((aligned(8))) = "CPT16";

char lbl_1_data_450A0[6] __attribute__((aligned(8))) = "CPT17";

char lbl_1_data_450A8[6] __attribute__((aligned(8))) = "CPT18";

char lbl_1_data_450B0[6] __attribute__((aligned(8))) = "CPT19";

char lbl_1_data_450B8[6] __attribute__((aligned(8))) = "CPT20";

char lbl_1_data_450C0[6] __attribute__((aligned(8))) = "CPT21";

char lbl_1_data_450C8[6] __attribute__((aligned(8))) = "CPT22";

char lbl_1_data_450D0[6] __attribute__((aligned(8))) = "CPT23";

char lbl_1_data_450D8[6] __attribute__((aligned(8))) = "CPT24";

char lbl_1_data_450E0[6] __attribute__((aligned(8))) = "CPT25";

char lbl_1_data_450E8[6] __attribute__((aligned(8))) = "BST01";

char lbl_1_data_450F0[6] __attribute__((aligned(8))) = "BST02";

char lbl_1_data_450F8[6] __attribute__((aligned(8))) = "BST03";

char lbl_1_data_45100[6] __attribute__((aligned(8))) = "BST04";

char lbl_1_data_45108[6] __attribute__((aligned(8))) = "BST05";

char lbl_1_data_45110[6] __attribute__((aligned(8))) = "BST06";

char lbl_1_data_45118[6] __attribute__((aligned(8))) = "BST07";

char lbl_1_data_45120[6] __attribute__((aligned(8))) = "BST08";

char lbl_1_data_45128[6] __attribute__((aligned(8))) = "BST09";

char lbl_1_data_45130[6] __attribute__((aligned(8))) = "BST10";

char lbl_1_data_45138[6] __attribute__((aligned(8))) = "BST11";

char lbl_1_data_45140[6] __attribute__((aligned(8))) = "BST12";

char lbl_1_data_45148[6] __attribute__((aligned(8))) = "BST13";

char lbl_1_data_45150[6] __attribute__((aligned(8))) = "BST14";

char lbl_1_data_45158[6] __attribute__((aligned(8))) = "BST15";

char lbl_1_data_45160[6] __attribute__((aligned(8))) = "BST16";

char lbl_1_data_45168[6] __attribute__((aligned(8))) = "BST17";

char lbl_1_data_45170[6] __attribute__((aligned(8))) = "BST18";

char lbl_1_data_45178[6] __attribute__((aligned(8))) = "BST19";

char lbl_1_data_45180[6] __attribute__((aligned(8))) = "BST20";

char lbl_1_data_45188[6] __attribute__((aligned(8))) = "BST21";

char lbl_1_data_45190[6] __attribute__((aligned(8))) = "BST22";

char lbl_1_data_45198[6] __attribute__((aligned(8))) = "BST23";

char lbl_1_data_451A0[6] __attribute__((aligned(8))) = "BST24";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_451A8[88] __attribute__((aligned(8))) = "BST25\000\000\000parts_%s.gma\000\000\000\000parts_%s_0%d.gma\000\000\000\000parts_%s.fmi\000"
    "\000\000\000vehicle/\000\000\000\000carcmntex.tpl\000\000";
#pragma explicit_zero_data reset

char lbl_1_data_45200[3] __attribute__((aligned(8))) = "..";

char lbl_1_data_45204[15] __attribute__((aligned(4))) = "vehicle_parts/";

extern int fn_1_14E8A4();
extern int fn_1_14E8CC();
extern int fn_1_14E8F4();
extern int fn_1_14E91C();
extern int fn_1_14E944();
extern s32 fn_1_14E96C();
extern s32 fn_1_14E9A8();

#pragma explicit_zero_data on
__declspec(section ".data") Data_lbl_1_data_45214 lbl_1_data_45214 __attribute__((aligned(4))) = {
    (void (*)(void))fn_1_14E8A4,
    (void (*)(void))fn_1_14E8CC,
    (void (*)(void))fn_1_14E8F4,
    (void (*)(void))fn_1_14E91C,
    (void (*)(void))fn_1_14E944,
    (void (*)(void))fn_1_14E96C,
    (void (*)(void))fn_1_14E9A8
};
#pragma explicit_zero_data reset

char lbl_1_data_45230[2] __attribute__((aligned(8))) = "C";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_45234[16] __attribute__((aligned(4))) = "\203f\203t\203H\203\213\203g\217\207\000\000\000";
#pragma explicit_zero_data reset

char lbl_1_data_45244[2] __attribute__((aligned(4))) = "P";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_45248[12] __attribute__((aligned(8))) = "\203|\203C\203\223\203g\217\207\000";
#pragma explicit_zero_data reset

char lbl_1_data_45254[3] __attribute__((aligned(4))) = "RP";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_45258[16] __attribute__((aligned(8))) = "\203|\203C\203\223\203g\213t\217\207\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_45268[8] __attribute__((aligned(8))) = "\220\253\224\\\217\207\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_45270[12] __attribute__((aligned(8))) = "\220\253\224\\\213t\217\207\000\000\000";
#pragma explicit_zero_data reset

char lbl_1_data_4527C[2] __attribute__((aligned(4))) = "W";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_45280[12] __attribute__((aligned(8))) = "\203E\203G\203C\203g\217\207\000";
#pragma explicit_zero_data reset

char lbl_1_data_4528C[3] __attribute__((aligned(4))) = "RW";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_45290[16] __attribute__((aligned(8))) = "\203E\203G\203C\203g\213t\217\207\000\000\000";
#pragma explicit_zero_data reset

char lbl_1_data_452A0[26] __attribute__((aligned(8))) = "Brave Eagle Strike Condor";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_452BC[40] __attribute__((aligned(4))) = "\203u\203\214\203C\203u \203C\201[\203O\203\213 \203X\203g\203\211\203C\203N \203R\203\223\203h"
    "\203\213\000\000";
#pragma explicit_zero_data reset

char lbl_1_data_452E4[27] __attribute__((aligned(4))) = "Galaxy Falcon Cosmo Tercel";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_45300[40] __attribute__((aligned(8))) = "\203M\203\203\203\211\203N\203V\201[ \203t\203@\203\213\203R\203\223 \203R\203X\203\202 \203^"
    "\201[\203Z\203\213";
#pragma explicit_zero_data reset

char lbl_1_data_45328[27] __attribute__((aligned(8))) = "Giant Planet Cosmic Circle";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_45344[44] __attribute__((aligned(4))) = "\203W\203\203\203C\203A\203\223\203g \203v\203\211\203l\203b\203g \203R\203Y\203~\203b\203N \203"
    "T\201[\203N\203\213";
#pragma explicit_zero_data reset

char lbl_1_data_45370[29] __attribute__((aligned(8))) = "Megalo Cruiser Heavy Bruiser";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_45390[36] __attribute__((aligned(8))) = "\203\201\203K\203\215 \203N\203\213\201[\203U\201[ \203w\203r\201[ \203u\203\213\201[\203U\201[";
#pragma explicit_zero_data reset

char lbl_1_data_453B4[27] __attribute__((aligned(4))) = "Splash Whale Flush Grampus";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_453D0[44] __attribute__((aligned(8))) = "\203X\203v\203\211\203b\203V\203\205 \203z\203G\201[\203\213 \203t\203\211\203b\203V\203\205 "
    "\203O\203\211\203\223\203p\203X";
#pragma explicit_zero_data reset

char lbl_1_data_453FC[25] __attribute__((aligned(4))) = "Wild Chariot Strong Tank";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_45418[40] __attribute__((aligned(8))) = "\203\217\203C\203\213\203h \203`\203\203\203\212\203I\203b\203g \203X\203g\203\215\203\223\203O "
    "\203^\203\223\203N";
#pragma explicit_zero_data reset

char lbl_1_data_45440[31] __attribute__((aligned(8))) = "Valiant Jaguar Berserk Panther";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_45460[40] __attribute__((aligned(8))) = "\203o\203\212\203A\203\223\203g \203W\203\203\203K\201[ \203o\201[\203T\203N \203p\203\223\203T"
    "\201[\000\000";
#pragma explicit_zero_data reset

char lbl_1_data_45488[26] __attribute__((aligned(8))) = "Holy Spider Sacred Glider";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_454A4[44] __attribute__((aligned(4))) = "\203z\201[\203\212\201[ \203X\203p\203C\203_\201[ \203Z\203C\203N\203\212\203b\203h \203O\203"
    "\211\203C\203_\201[";
#pragma explicit_zero_data reset

char lbl_1_data_454D0[23] __attribute__((aligned(8))) = "Blood Raven Slash Crow";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_454E8[36] __attribute__((aligned(8))) = "\203u\203\211\203b\203h \203\214\203C\203u\203\223 \203X\203\211\203b\203V\203\205 \203N\203\215"
    "\203E";
#pragma explicit_zero_data reset

char lbl_1_data_4550C[28] __attribute__((aligned(4))) = "Funny Swallow Pretty Pigeon";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_45528[40] __attribute__((aligned(8))) = "\203t\203@\203j\201[ \203X\203\217\203\215\201[ \203v\203\212\203e\203B\201[ \203s\203W\203\207"
    "\203\223\000\000";
#pragma explicit_zero_data reset

char lbl_1_data_45550[26] __attribute__((aligned(8))) = "Optical Wing Photon Blade";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4556C[40] __attribute__((aligned(4))) = "\203I\203v\203e\203B\203J\203\213 \203E\203B\203\223\203O \203t\203H\203g\203\223 \203u\203\214"
    "\201[\203h";
#pragma explicit_zero_data reset

char lbl_1_data_45594[22] __attribute__((aligned(4))) = "Mad Bull Rowdy Beetle";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_455AC[32] __attribute__((aligned(4))) = "\203}\203b\203h \203u\203\213 \203\211\203E\203f\203B \203r\201[\203g\203\213\000\000";
#pragma explicit_zero_data reset

char lbl_1_data_455CC[25] __attribute__((aligned(4))) = "Big Tyrant Jumbo Emperor";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_455E8[40] __attribute__((aligned(8))) = "\203r\203b\203O \203^\203C\203\211\203\223\203g \203W\203\203\203\223\203{ \203G\203\223\203y"
    "\203\211\201[\000\000";
#pragma explicit_zero_data reset

char lbl_1_data_45610[25] __attribute__((aligned(8))) = "Grand Base Great General";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4562C[36] __attribute__((aligned(4))) = "\203O\203\211\203\223\203h \203x\201[\203X \203O\203\214\201[\203g \203W\203F\203l\203\211\203"
    "\213";
#pragma explicit_zero_data reset

char lbl_1_data_45650[25] __attribute__((aligned(8))) = "Fire Wolf Burning Coyote";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4566C[40] __attribute__((aligned(4))) = "\203t\203@\203C\203\204\201[ \203E\203\213\203t \203o\201[\203j\203\223\203O \203R\203\210\201["
    "\203e\000\000";
#pragma explicit_zero_data reset

char lbl_1_data_45694[29] __attribute__((aligned(4))) = "Dread Hammer Gallant Gantlet";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_456B4[44] __attribute__((aligned(4))) = "\203h\203\214\203b\203h \203n\203\223\203}\201[ \203K\201[\203\211\203\223\203g \203K\203\223"
    "\203g\203\214\203b\203g\000\000";
#pragma explicit_zero_data reset

char lbl_1_data_456E0[26] __attribute__((aligned(8))) = "Silver Sword Arch Javelin";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_456FC[36] __attribute__((aligned(4))) = "\203V\203\213\203o\201[ \203\\\201[\203h \203A\201[\203N \203W\203\203\203x\203\212\203\223\000"
    "\000";
#pragma explicit_zero_data reset

char lbl_1_data_45720[27] __attribute__((aligned(8))) = "Rage Knight Stormy Bouncer";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4573C[36] __attribute__((aligned(4))) = "\203\214\203C\203W \203i\203C\203g \203X\203g\201[\203~\201[ \203o\203E\203\223\203T\201[";
#pragma explicit_zero_data reset

char lbl_1_data_45760[26] __attribute__((aligned(8))) = "Rapid Barrel Shock Magnum";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4577C[36] __attribute__((aligned(4))) = "\203\211\203s\203b\203h \203o\203\214\203\213 \203V\203\207\203b\203N \203}\203O\203i\203\200"
    "\000\000";
#pragma explicit_zero_data reset

char lbl_1_data_457A0[23] __attribute__((aligned(8))) = "Sky Horse Acro Mustang";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_457B8[32] __attribute__((aligned(8))) = "\203X\203J\203C \203z\201[\203X \203A\203N\203\215 \203\200\203X\203^\203\223\203O";
#pragma explicit_zero_data reset

char lbl_1_data_457D8[23] __attribute__((aligned(8))) = "Aqua Goose Frost Drake";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_457F0[32] __attribute__((aligned(8))) = "\203A\203N\203A \203O\201[\203X \203t\203\215\203X\203g \203h\203\214\203C\203N";
#pragma explicit_zero_data reset

char lbl_1_data_45810[24] __attribute__((aligned(8))) = "Space Cancer Astro Crab";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_45828[36] __attribute__((aligned(8))) = "\203X\203y\201[\203X \203L\203\203\203\223\203T\201[ \203A\203X\203g\203\215 \203N\203\211\203u";
#pragma explicit_zero_data reset

char lbl_1_data_4584C[25] __attribute__((aligned(4))) = "Metal Shell Steel Turtle";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_45868[36] __attribute__((aligned(8))) = "\203\201\203^\203\213 \203V\203F\203\213 \203X\203e\203B\201[\203\213 \203^\201[\203g\203\213"
    "\000\000";
#pragma explicit_zero_data reset

char lbl_1_data_4588C[27] __attribute__((aligned(4))) = "Speedy Dragon Quick Wyvern";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_458A8[44] __attribute__((aligned(8))) = "\203X\203s\201[\203f\203B\201[ \203h\203\211\203S\203\223 \203N\203C\203b\203N \203\217\203C\203"
    "o\201[\203\223\000\000";
#pragma explicit_zero_data reset

char lbl_1_data_458D4[27] __attribute__((aligned(4))) = "Liberty Manta Flying Squid";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_458F0[36] __attribute__((aligned(8))) = "\203\212\203o\203e\203B \203}\203\223\203^ \203t\203\211\203C\203\223\203O \203X\203N\203C\203h";
#pragma explicit_zero_data reset

char lbl_1_data_45914[27] __attribute__((aligned(4))) = "Wonder Worm Miracle Insect";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_45930[36] __attribute__((aligned(8))) = "\203\217\203\223\203_\201[ \203\217\201[\203\200 \203~\203\211\203N\203\213 \203C\203\223\203Z"
    "\203N\203g";
#pragma explicit_zero_data reset

char lbl_1_data_45954[26] __attribute__((aligned(4))) = "Rush Cyclone Dash Twister";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_45970[40] __attribute__((aligned(8))) = "\203\211\203b\203V\203\205 \203T\203C\203N\203\215\203\223 \203_\203b\203V\203\205 \203c\203C"
    "\203X\203^\201[";
#pragma explicit_zero_data reset

char lbl_1_data_45998[29] __attribute__((aligned(8))) = "Combat Cannon Tornado Master";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_459B8[40] __attribute__((aligned(8))) = "\203R\203\223\203o\203b\203g \203L\203\203\203m\203\223 \203g\203\213\203l\201[\203h \203}\203X"
    "\203^\201[";
#pragma explicit_zero_data reset

char lbl_1_data_459E0[26] __attribute__((aligned(8))) = "Muscle Gorilla Spicy Tusk";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_459FC[36] __attribute__((aligned(4))) = "\203}\203b\203X\203\213 \203S\203\212\203\211 \203X\203p\203C\203V\201[ \203^\203X\203N\000\000";
#pragma explicit_zero_data reset

char lbl_1_data_45A20[20] __attribute__((aligned(8))) = "Cyber Fox Jet Vixen";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_45A34[40] __attribute__((aligned(4))) = "\203T\203C\203o\201[ \203t\203H\203b\203N\203X \203W\203F\203b\203g \203r\203N\203Z\203\223\000"
    "\000";
#pragma explicit_zero_data reset

char lbl_1_data_45A5C[24] __attribute__((aligned(4))) = "Heat Snake Flame Lizard";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_45A74[36] __attribute__((aligned(4))) = "\203q\201[\203g \203X\203l\201[\203N \203t\203\214\203C\203\200 \203\212\203U\201[\203h\000\000";
#pragma explicit_zero_data reset

char lbl_1_data_45A98[28] __attribute__((aligned(8))) = "Rave Drifter Active Gambler";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_45AB4[44] __attribute__((aligned(4))) = "\203\214\203C\203u \203h\203\212\203t\203^\201[ \203A\203N\203e\203B\203u \203M\203\203\203\223"
    "\203u\203\211\201[\000\000";
#pragma explicit_zero_data reset

char lbl_1_data_45AE0[23] __attribute__((aligned(8))) = "Aerial Bullet Air Shot";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_45AF8[36] __attribute__((aligned(8))) = "\203G\203A\203\212\203A\203\213 \203o\203\214\203b\203g \203G\203A\201[ \203V\203\207\203b\203g";
#pragma explicit_zero_data reset

char lbl_1_data_45B1C[23] __attribute__((aligned(4))) = "Spark Bird Plasma Kite";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_45B34[32] __attribute__((aligned(4))) = "\203X\203p\201[\203N \203o\201[\203h \203v\203\211\203Y\203} \203J\203C\203g";
#pragma explicit_zero_data reset

char lbl_1_data_45B54[26] __attribute__((aligned(4))) = "Blast Camel Blaze Giraffe";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_45B70[36] __attribute__((aligned(8))) = "\203u\203\211\203X\203g \203L\203\203\203\201\203\213 \203u\203\214\203C\203Y \203W\203\211\203t"
    "\000\000";
#pragma explicit_zero_data reset

char lbl_1_data_45B94[26] __attribute__((aligned(4))) = "Dark Chaser Shadow Sniper";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_45BB0[40] __attribute__((aligned(8))) = "\203_\201[\203N \203`\203F\203C\203T\201[ \203V\203\203\203h\203E \203X\203i\203C\203p\201[\000"
    "\000";
#pragma explicit_zero_data reset

char lbl_1_data_45BD8[28] __attribute__((aligned(8))) = "Garnet Phantom Jewel Mirage";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_45BF4[44] __attribute__((aligned(4))) = "\203K\201[\203l\203b\203g \203t\203@\203\223\203g\203\200 \203W\203\205\203G\203\213 \203~\203"
    "\211\201[\203W\203\205\000\000";
#pragma explicit_zero_data reset

char lbl_1_data_45C20[28] __attribute__((aligned(8))) = "Bright Spear Shining Lancer";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_45C3C[40] __attribute__((aligned(4))) = "\203u\203\211\203C\203g \203X\203s\203A\201[ \203V\203\203\203C\203j\203\223\203O \203\211\203"
    "\223\203T\201[";
#pragma explicit_zero_data reset

char lbl_1_data_45C64[27] __attribute__((aligned(4))) = "Hyper Stream Battle Vortex";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_45C80[40] __attribute__((aligned(8))) = "\203n\203C\203p\201[ \203X\203g\203\212\201[\203\200 \203o\203g\203\213 \203{\203\213\203e\203b"
    "\203N\203X";
#pragma explicit_zero_data reset

char lbl_1_data_45CA8[24] __attribute__((aligned(8))) = "Super Lynx Ultra Legion";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_45CC0[36] __attribute__((aligned(8))) = "\203X\201[\203p\201[ \203\212\203\223\203N\203X \203E\203\213\203g\203\211 \203\214\203M\203I"
    "\203\223";
#pragma explicit_zero_data reset

char lbl_1_data_45CE4[24] __attribute__((aligned(4))) = "Crystal Egg Royal Rider";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_45CFC[36] __attribute__((aligned(4))) = "\203N\203\212\203X\203^\203\213 \203G\203b\203O \203\215\203C\203\204\203\213 \203\211\203C\203_"
    "\201[";
#pragma explicit_zero_data reset

char lbl_1_data_45D20[26] __attribute__((aligned(8))) = "Windy Shark Slash Typhoon";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_45D3C[44] __attribute__((aligned(4))) = "\203E\203C\203\223\203f\203B \203V\203\203\201[\203N \203X\203\211\203b\203V\203\205 \203^\203C"
    "\203t\201[\203\223\000\000";
#pragma explicit_zero_data reset

char lbl_1_data_45D68[21] __attribute__((aligned(8))) = "Red Rex Crimson King";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_45D80[36] __attribute__((aligned(8))) = "\203\214\203b\203h \203\214\203b\203N\203X \203N\203\212\203\200\203]\203\223 \203L\203\223\203O"
    "\000\000";
#pragma explicit_zero_data reset

char lbl_1_data_45DA4[30] __attribute__((aligned(4))) = "Sonic Soldier Highway Fighter";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_45DC4[44] __attribute__((aligned(4))) = "\203\\\203j\203b\203N \203\\\203\213\203W\203\203\201[ \203n\203C\203E\203F\203C \203t\203@\203C"
    "\203^\201[\000\000";
#pragma explicit_zero_data reset

char lbl_1_data_45DF0[26] __attribute__((aligned(8))) = "Maximum Star Omega Wizard";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_45E0C[36] __attribute__((aligned(4))) = "\203}\203L\203V\203}\203\200 \203X\203^\201[ \203I\203\201\203K \203E\203B\203U\201[\203h";
#pragma explicit_zero_data reset

char lbl_1_data_45E30[25] __attribute__((aligned(8))) = "Moon Snail Lunar Lobster";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_45E4C[36] __attribute__((aligned(4))) = "\203\200\201[\203\223 \203X\203l\203C\203\213 \203\213\203i\201[ \203\215\203u\203X\203^\201["
    "\000\000";
#pragma explicit_zero_data reset

char lbl_1_data_45E70[27] __attribute__((aligned(8))) = "Crazy Buffalo Mighty Bison";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_45E8C[44] __attribute__((aligned(4))) = "\203N\203\214\203C\203W\201[ \203o\203b\203t\203@\203\215\201[ \203}\203C\203e\203B\201[ \203o"
    "\203C\203\\\203\223";
#pragma explicit_zero_data reset

char lbl_1_data_45EB8[25] __attribute__((aligned(8))) = "Scud Viper Misty Serpent";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_45ED4[40] __attribute__((aligned(4))) = "\203X\203J\203b\203h \203o\203C\203p\201[ \203~\203X\203e\203B \203T\201[\203y\203\223\203g\000"
    "\000";
#pragma explicit_zero_data reset

char lbl_1_data_45EFC[23] __attribute__((aligned(4))) = "Round Disk Flat Saucer";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_45F14[36] __attribute__((aligned(4))) = "\203\211\203E\203\223\203h \203f\203B\203X\203N \203t\203\211\203b\203g \203\\\201[\203T\201[";
#pragma explicit_zero_data reset

char lbl_1_data_45F38[27] __attribute__((aligned(8))) = "Energy Crest Fever Unicorn";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_45F54[40] __attribute__((aligned(4))) = "\203G\203i\203W\201[ \203N\203\214\203X\203g \203t\203B\201[\203o\201[ \203\206\203j\203R\201["
    "\203\223";
#pragma explicit_zero_data reset

char lbl_1_data_45F7C[10] __attribute__((aligned(4))) = "Euros -01";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_45F88[12] __attribute__((aligned(8))) = "\203G\203E\203\215\203X-01";
#pragma explicit_zero_data reset

char lbl_1_data_45F94[17] __attribute__((aligned(4))) = "Triangle -GT -GT";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_45FA8[24] __attribute__((aligned(8))) = "\203g\203\211\203C\203A\203\223\203O\203\213 GT GT\000\000\000";
#pragma explicit_zero_data reset

char lbl_1_data_45FC0[15] __attribute__((aligned(8))) = "Velocity -J -J";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_45FD0[16] __attribute__((aligned(8))) = "\203x\203\215\203V\203e\203B J J\000";
#pragma explicit_zero_data reset

char lbl_1_data_45FE0[12] __attribute__((aligned(8))) = "Sunrise 140";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_45FEC[16] __attribute__((aligned(4))) = "\203T\203\223\203\211\203C\203Y 140\000";
#pragma explicit_zero_data reset

char lbl_1_data_45FFC[11] __attribute__((aligned(4))) = "Saturn -SG";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46008[12] __attribute__((aligned(8))) = "\203T\203^\201[\203\223 SG";
#pragma explicit_zero_data reset

char lbl_1_data_46014[14] __attribute__((aligned(4))) = "Bluster -X -X";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46024[16] __attribute__((aligned(4))) = "\203u\203\211\203X\203^\201[ X X\000";
#pragma explicit_zero_data reset

char lbl_1_data_46034[18] __attribute__((aligned(4))) = "Devilfish -RX -RX";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46048[24] __attribute__((aligned(8))) = "\203f\203r\203\213\203t\203B\203b\203V\203\205 RX RX\000";
#pragma explicit_zero_data reset

char lbl_1_data_46060[13] __attribute__((aligned(8))) = "Mars -EX -EX";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46070[16] __attribute__((aligned(8))) = "\203}\201[\203Y EX EX\000\000\000";
#pragma explicit_zero_data reset

char lbl_1_data_46080[14] __attribute__((aligned(8))) = "Titan -G4 -G4";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46090[16] __attribute__((aligned(8))) = "\203^\203C\203^\203\223 G4 G4\000";
#pragma explicit_zero_data reset

char lbl_1_data_460A0[16] __attribute__((aligned(8))) = "Extreme -ZZ -ZZ";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_460B0[24] __attribute__((aligned(8))) = "\203G\203N\203X\203g\203\212\201[\203\200 ZZ ZZ\000\000\000";
#pragma explicit_zero_data reset

char lbl_1_data_460C8[20] __attribute__((aligned(8))) = "Thunderbolt -V2 -V2";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_460DC[24] __attribute__((aligned(4))) = "\203T\203\223\203_\201[\203{\203\213\203g V2 V2\000\000\000";
#pragma explicit_zero_data reset

char lbl_1_data_460F4[10] __attribute__((aligned(4))) = "Boxer -2C";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46100[12] __attribute__((aligned(8))) = "\203{\203N\203T\201[ 2C";
#pragma explicit_zero_data reset

char lbl_1_data_4610C[16] __attribute__((aligned(4))) = "Shuttle -M2 -M2";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4611C[16] __attribute__((aligned(4))) = "\203V\203\203\203g\203\213 M2 M2\000";
#pragma explicit_zero_data reset

char lbl_1_data_4612C[17] __attribute__((aligned(4))) = "Punisher -4X -4X";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46140[20] __attribute__((aligned(8))) = "\203p\203j\203V\203\203\201[ 4X 4X\000\000\000";
#pragma explicit_zero_data reset

char lbl_1_data_46154[15] __attribute__((aligned(4))) = "Scorpion -R -R";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46164[20] __attribute__((aligned(4))) = "\203X\203R\201[\203s\203I\203\223 R R\000\000\000";
#pragma explicit_zero_data reset

char lbl_1_data_46178[15] __attribute__((aligned(8))) = "Raiden -88 -88";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46188[16] __attribute__((aligned(8))) = "\203\211\203C\203f\203\223 88 88\000";
#pragma explicit_zero_data reset

char lbl_1_data_46198[12] __attribute__((aligned(8))) = "Impulse 220";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_461A4[16] __attribute__((aligned(4))) = "\203C\203\223\203p\203\213\203X 220\000";
#pragma explicit_zero_data reset

char lbl_1_data_461B4[12] __attribute__((aligned(4))) = "Bazooka -YS";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_461C0[12] __attribute__((aligned(8))) = "\203o\203Y\201[\203J YS";
#pragma explicit_zero_data reset

char lbl_1_data_461CC[15] __attribute__((aligned(4))) = "Meteor -RR -RR";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_461DC[16] __attribute__((aligned(4))) = "\203\201\203e\203I RR RR\000\000\000";
#pragma explicit_zero_data reset

char lbl_1_data_461EC[10] __attribute__((aligned(4))) = "Tiger -RZ";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_461F8[12] __attribute__((aligned(8))) = "\203^\203C\203K\201[ RZ";
#pragma explicit_zero_data reset

char lbl_1_data_46204[15] __attribute__((aligned(4))) = "Hornet -FX -FX";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46214[20] __attribute__((aligned(4))) = "\203z\201[\203l\203b\203g FX FX\000\000\000";
#pragma explicit_zero_data reset

char lbl_1_data_46228[11] __attribute__((aligned(8))) = "Jupiter -Q";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46234[16] __attribute__((aligned(4))) = "\203W\203\205\203s\203^\201[ Q\000\000\000";
#pragma explicit_zero_data reset

char lbl_1_data_46244[12] __attribute__((aligned(4))) = "Comet -V -V";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46250[16] __attribute__((aligned(8))) = "\203R\203\201\203b\203g V V\000\000\000";
#pragma explicit_zero_data reset

char lbl_1_data_46260[14] __attribute__((aligned(8))) = "Crown -77 -77";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46270[16] __attribute__((aligned(8))) = "\203N\203\211\203E\203\223 77 77\000";
#pragma explicit_zero_data reset

char lbl_1_data_46280[13] __attribute__((aligned(8))) = "Triple -Z -Z";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46290[16] __attribute__((aligned(8))) = "\203g\203\212\203v\203\213 Z Z\000\000\000";
#pragma explicit_zero_data reset

char lbl_1_data_462A0[2] __attribute__((aligned(8))) = " ";

#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_1_data_462A4[0x14] __attribute__((aligned(4))) = {
    0x25U, 0x73U, 0x00U, 0x00U, 0x25U, 0x73U, 0x25U, 0x73U, 0x00U, 0x00U, 0x00U, 0x00U, 0x25U, 0x73U, 0x20U, 0x25U, 0x73U, 0x00U, 0x00U, 0x00U
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const f32 lbl_1_rodata_99D8[75] __attribute__((aligned(4))) = {
    -0.0f, 2.5243549e-29f, -0.0f, -0.0f, -0.0f, -0.0f, 0.0f, -0.0f, 2.5243549e-29f, 3.68934881e+19f, -0.0f, -2.5243549e-29f, 0.0f, 1.08420217e-19f, 1.08420217e-19f, -0.0f, -0.0f, 2.5243549e-29f, 0.0f, 1.08420217e-19f, 1.08420217e-19f, -0.0f, -2.5243549e-29f, 0.0f, 0.0f, -0.0f, 2.5243549e-29f, -0.0f, 0.0f, -0.0f, -0.0f, -0.0f, 1.08420217e-19f, -0.0f, 3.68934881e+19f, -0.0f, 0.0f, 1.08420217e-19f, 2.5243549e-29f, 0.0f, -0.0f, 0.0f, -0.0f, -0.0f, 2.5243549e-29f, 1.08420217e-19f, -2.5243549e-29f, 0.0f, -2.5243549e-29f, 1.08420217e-19f, -1.26116862e-44f, -3.64337601e-44f, 2.5243555e-29f, 3.68934925e+19f, 3.36311631e-44f, -1.40129846e-44f, -2.80259693e-45f, -2.5243558e-29f, 1.40129846e-44f, -1.54142831e-44f, 3.78350585e-44f, 1.08420424e-19f, -2.5243555e-29f, -2.66246708e-44f, 1.08420553e-19f, 1.54142831e-44f, -3.50324616e-44f, 1.08420217e-19f, -3.78350585e-44f, 1.08420437e-19f, 2.52436031e-29f, -1.12103877e-44f, -2.52233724e-44f, 2.5243558e-29f, 4.20389539e-45f
};
#pragma explicit_zero_data reset


#pragma explicit_zero_data on
__declspec(section ".rodata") const Data_lbl_1_rodata_9B04 lbl_1_rodata_9B04 __attribute__((aligned(4))) = {
    (u8 *)&lbl_1_data_44F58,
    (u8 *)&lbl_1_data_44F60,
    (u8 *)&lbl_1_data_44F68,
    (u8 *)&lbl_1_data_44F70,
    (u8 *)&lbl_1_data_44F78,
    (u8 *)&lbl_1_data_44F80,
    (u8 *)&lbl_1_data_44F88,
    (u8 *)&lbl_1_data_44F90,
    (u8 *)&lbl_1_data_44F98,
    (u8 *)&lbl_1_data_44FA0,
    (u8 *)&lbl_1_data_44FA8,
    (u8 *)&lbl_1_data_44FB0,
    (u8 *)&lbl_1_data_44FB8,
    (u8 *)&lbl_1_data_44FC0,
    (u8 *)&lbl_1_data_44FC8,
    (u8 *)&lbl_1_data_44FD0,
    (u8 *)&lbl_1_data_44FD8,
    (u8 *)&lbl_1_data_44FE0,
    (u8 *)&lbl_1_data_44FE8,
    (u8 *)&lbl_1_data_44FF0,
    (u8 *)&lbl_1_data_44FF8,
    (u8 *)&lbl_1_data_45000,
    (u8 *)&lbl_1_data_45008,
    (u8 *)&lbl_1_data_45010,
    (u8 *)&lbl_1_data_45018,
    (u8 *)&lbl_1_data_45020,
    (u8 *)&lbl_1_data_45028,
    (u8 *)&lbl_1_data_45030,
    (u8 *)&lbl_1_data_45038,
    (u8 *)&lbl_1_data_45040,
    (u8 *)&lbl_1_data_45048,
    (u8 *)&lbl_1_data_45050,
    (u8 *)&lbl_1_data_45058,
    (u8 *)&lbl_1_data_45060,
    (u8 *)&lbl_1_data_45068,
    (u8 *)&lbl_1_data_45070,
    (u8 *)&lbl_1_data_45078,
    (u8 *)&lbl_1_data_45080,
    (u8 *)&lbl_1_data_45088,
    (u8 *)&lbl_1_data_45090,
    (u8 *)&lbl_1_data_45098,
    (u8 *)&lbl_1_data_450A0,
    (u8 *)&lbl_1_data_450A8,
    (u8 *)&lbl_1_data_450B0,
    (u8 *)&lbl_1_data_450B8,
    (u8 *)&lbl_1_data_450C0,
    (u8 *)&lbl_1_data_450C8,
    (u8 *)&lbl_1_data_450D0,
    (u8 *)&lbl_1_data_450D8,
    (u8 *)&lbl_1_data_450E0,
    (u8 *)&lbl_1_data_450E8,
    (u8 *)&lbl_1_data_450F0,
    (u8 *)&lbl_1_data_450F8,
    (u8 *)&lbl_1_data_45100,
    (u8 *)&lbl_1_data_45108,
    (u8 *)&lbl_1_data_45110,
    (u8 *)&lbl_1_data_45118,
    (u8 *)&lbl_1_data_45120,
    (u8 *)&lbl_1_data_45128,
    (u8 *)&lbl_1_data_45130,
    (u8 *)&lbl_1_data_45138,
    (u8 *)&lbl_1_data_45140,
    (u8 *)&lbl_1_data_45148,
    (u8 *)&lbl_1_data_45150,
    (u8 *)&lbl_1_data_45158,
    (u8 *)&lbl_1_data_45160,
    (u8 *)&lbl_1_data_45168,
    (u8 *)&lbl_1_data_45170,
    (u8 *)&lbl_1_data_45178,
    (u8 *)&lbl_1_data_45180,
    (u8 *)&lbl_1_data_45188,
    (u8 *)&lbl_1_data_45190,
    (u8 *)&lbl_1_data_45198,
    (u8 *)&lbl_1_data_451A0,
    (u8 *)&lbl_1_data_451A8
};
#pragma explicit_zero_data reset


#pragma explicit_zero_data on
__declspec(section ".rodata") const Data_lbl_1_rodata_9C30 lbl_1_rodata_9C30 __attribute__((aligned(4))) = {
    0x3F800000U,
    (u8 *)&lbl_1_data_45230,
    (u8 *)&lbl_1_data_45230,
    (u8 *)&lbl_1_data_45230,
    (u8 *)&lbl_1_data_45230,
    (u8 *)&lbl_1_data_45230,
    (u8 *)&lbl_1_data_45234,
    (u8 *)&lbl_1_data_45244,
    (u8 *)&lbl_1_data_45244,
    (u8 *)&lbl_1_data_45244,
    (u8 *)&lbl_1_data_45244,
    (u8 *)&lbl_1_data_45244,
    (u8 *)&lbl_1_data_45248,
    (u8 *)&lbl_1_data_45254,
    (u8 *)&lbl_1_data_45254,
    (u8 *)&lbl_1_data_45254,
    (u8 *)&lbl_1_data_45254,
    (u8 *)&lbl_1_data_45254,
    (u8 *)&lbl_1_data_45258,
    (u8 *)&lbl_1_data_45244,
    (u8 *)&lbl_1_data_45244,
    (u8 *)&lbl_1_data_45244,
    (u8 *)&lbl_1_data_45244,
    (u8 *)&lbl_1_data_45244,
    (u8 *)&lbl_1_data_45268,
    (u8 *)&lbl_1_data_45254,
    (u8 *)&lbl_1_data_45254,
    (u8 *)&lbl_1_data_45254,
    (u8 *)&lbl_1_data_45254,
    (u8 *)&lbl_1_data_45254,
    (u8 *)&lbl_1_data_45270,
    (u8 *)&lbl_1_data_4527C,
    (u8 *)&lbl_1_data_4527C,
    (u8 *)&lbl_1_data_4527C,
    (u8 *)&lbl_1_data_4527C,
    (u8 *)&lbl_1_data_4527C,
    (u8 *)&lbl_1_data_45280,
    (u8 *)&lbl_1_data_4528C,
    (u8 *)&lbl_1_data_4528C,
    (u8 *)&lbl_1_data_4528C,
    (u8 *)&lbl_1_data_4528C,
    (u8 *)&lbl_1_data_4528C,
    (u8 *)&lbl_1_data_45290
};
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".rodata") const u8 lbl_1_rodata_9CDC[1200] __attribute__((aligned(4))) = {
    0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x08U, 0x80U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x0FU, 0x10U, 0x00U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x08U, 0x80U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x08U, 0x80U, 0x00U, 0x00U, 0x00U, 0x00U, 0x04U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x08U, 0x80U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x08U, 0x80U, 0x00U, 0x00U, 0x00U, 0x00U, 0x06U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x04U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x08U, 0x80U, 0x00U, 0x00U, 0x00U, 0x00U, 0x08U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x0FU, 0x10U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x63U, 0x60U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x08U, 0x80U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0BU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x0FU, 0x90U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0CU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0DU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x05U, 0x20U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0EU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x03U, 0x20U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0FU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x08U, 0x80U, 0x00U, 0x00U, 0x00U, 0x00U, 0x10U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x08U, 0x80U, 0x00U, 0x00U, 0x00U, 0x00U, 0x11U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x0FU, 0x10U, 0x00U, 0x00U, 0x00U, 0x00U, 0x12U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x13U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x04U, 0x20U, 0x00U, 0x00U, 0x00U, 0x00U, 0x14U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x04U, 0x20U, 0x00U, 0x00U, 0x00U, 0x00U, 0x15U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x08U, 0x80U, 0x00U, 0x00U, 0x00U, 0x00U, 0x16U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x0FU, 0x90U, 0x00U, 0x00U, 0x00U, 0x00U, 0x17U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x18U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x19U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x08U, 0x80U, 0x00U, 0x00U, 0x00U, 0x00U, 0x1AU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x0FU, 0x10U, 0x00U, 0x00U, 0x00U, 0x00U, 0x1BU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x08U, 0x80U, 0x00U, 0x00U, 0x00U, 0x00U, 0x1CU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x04U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x1DU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x08U, 0x80U, 0x00U, 0x00U, 0x00U, 0x00U, 0x1EU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x08U, 0x80U, 0x00U, 0x00U, 0x00U, 0x00U, 0x1FU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x08U, 0x80U, 0x00U, 0x00U, 0x00U, 0x00U, 0x20U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x03U, 0x20U, 0x00U, 0x00U, 0x00U, 0x00U, 0x21U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x08U, 0x80U, 0x00U, 0x00U, 0x00U, 0x00U, 0x22U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x63U, 0x60U, 0x00U, 0x00U, 0x00U, 0x00U, 0x23U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x08U, 0x80U, 0x00U, 0x00U, 0x00U, 0x00U, 0x24U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x25U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x04U, 0x20U, 0x00U, 0x00U, 0x00U, 0x00U, 0x26U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x0FU, 0x10U, 0x00U, 0x00U, 0x00U, 0x00U, 0x27U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x28U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x08U, 0x80U, 0x00U, 0x00U, 0x00U, 0x00U, 0x29U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x2AU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x08U, 0x80U, 0x00U, 0x00U, 0x00U, 0x00U, 0x2BU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x08U, 0x80U, 0x00U, 0x00U, 0x00U, 0x00U, 0x2CU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x0FU, 0x10U, 0x00U, 0x00U, 0x00U, 0x00U, 0x2DU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x04U, 0x20U, 0x00U, 0x00U, 0x00U, 0x00U, 0x2EU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x0FU, 0x90U, 0x00U, 0x00U, 0x00U, 0x00U, 0x2FU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x30U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x0FU, 0x90U, 0x00U, 0x00U, 0x00U, 0x00U, 0x31U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x05U, 0x20U, 0x00U, 0x00U, 0x00U, 0x00U, 0x32U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x08U, 0x80U, 0x00U, 0x00U, 0x09U, 0x00U, 0x33U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x08U, 0x80U, 0x00U, 0x00U, 0x1AU, 0x00U, 0x34U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x0FU, 0x10U, 0x00U, 0x00U, 0x02U, 0x00U, 0x35U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x63U, 0x60U, 0x00U, 0x00U, 0x01U, 0x00U, 0x36U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x04U, 0x00U, 0x00U, 0x00U, 0x18U, 0x00U, 0x37U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x08U, 0x80U, 0x00U, 0x00U, 0x0AU, 0x00U, 0x38U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x08U, 0x80U, 0x00U, 0x00U, 0x02U, 0x00U, 0x39U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x0FU, 0x90U, 0x00U, 0x00U, 0x03U, 0x00U, 0x3AU, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x0AU, 0x00U, 0x3BU, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x08U, 0x80U, 0x00U, 0x00U, 0x0BU, 0x00U, 0x3CU, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x1BU, 0x00U, 0x3DU, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x05U, 0x20U, 0x00U, 0x00U, 0x10U, 0x00U, 0x3EU, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x0FU, 0x90U, 0x00U, 0x00U, 0x02U, 0x00U, 0x3FU, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x08U, 0x80U, 0x00U, 0x00U, 0x13U, 0x00U, 0x40U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x04U, 0x20U, 0x00U, 0x00U, 0x1AU, 0x00U, 0x41U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x0BU, 0x00U, 0x42U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x08U, 0x80U, 0x00U, 0x00U, 0x19U, 0x00U, 0x43U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x03U, 0x20U, 0x00U, 0x00U, 0x00U, 0x00U, 0x44U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x08U, 0x80U, 0x00U, 0x00U, 0x1BU, 0x00U, 0x45U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x04U, 0x20U, 0x00U, 0x00U, 0x11U, 0x00U, 0x46U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x0FU, 0x10U, 0x00U, 0x00U, 0x12U, 0x00U, 0x47U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x08U, 0x80U, 0x00U, 0x00U, 0x08U, 0x00U, 0x48U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x08U, 0x80U, 0x00U, 0x00U, 0x12U, 0x00U, 0x49U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x0FU, 0x10U, 0x00U, 0x00U, 0x03U, 0x00U, 0x4AU, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x03U
};
#pragma explicit_zero_data reset


#pragma explicit_zero_data on
__declspec(section ".rodata") const Data_lbl_1_rodata_A18C lbl_1_rodata_A18C __attribute__((aligned(4))) = {
    (u8 *)&lbl_1_data_452A0,
    (u8 *)&lbl_1_data_452A0,
    (u8 *)&lbl_1_data_452A0,
    (u8 *)&lbl_1_data_452A0,
    (u8 *)&lbl_1_data_452A0,
    (u8 *)&lbl_1_data_452BC,
    (u8 *)&lbl_1_data_452E4,
    (u8 *)&lbl_1_data_452E4,
    (u8 *)&lbl_1_data_452E4,
    (u8 *)&lbl_1_data_452E4,
    (u8 *)&lbl_1_data_452E4,
    (u8 *)&lbl_1_data_45300,
    (u8 *)&lbl_1_data_45328,
    (u8 *)&lbl_1_data_45328,
    (u8 *)&lbl_1_data_45328,
    (u8 *)&lbl_1_data_45328,
    (u8 *)&lbl_1_data_45328,
    (u8 *)&lbl_1_data_45344,
    (u8 *)&lbl_1_data_45370,
    (u8 *)&lbl_1_data_45370,
    (u8 *)&lbl_1_data_45370,
    (u8 *)&lbl_1_data_45370,
    (u8 *)&lbl_1_data_45370,
    (u8 *)&lbl_1_data_45390,
    (u8 *)&lbl_1_data_453B4,
    (u8 *)&lbl_1_data_453B4,
    (u8 *)&lbl_1_data_453B4,
    (u8 *)&lbl_1_data_453B4,
    (u8 *)&lbl_1_data_453B4,
    (u8 *)&lbl_1_data_453D0,
    (u8 *)&lbl_1_data_453FC,
    (u8 *)&lbl_1_data_453FC,
    (u8 *)&lbl_1_data_453FC,
    (u8 *)&lbl_1_data_453FC,
    (u8 *)&lbl_1_data_453FC,
    (u8 *)&lbl_1_data_45418,
    (u8 *)&lbl_1_data_45440,
    (u8 *)&lbl_1_data_45440,
    (u8 *)&lbl_1_data_45440,
    (u8 *)&lbl_1_data_45440,
    (u8 *)&lbl_1_data_45440,
    (u8 *)&lbl_1_data_45460,
    (u8 *)&lbl_1_data_45488,
    (u8 *)&lbl_1_data_45488,
    (u8 *)&lbl_1_data_45488,
    (u8 *)&lbl_1_data_45488,
    (u8 *)&lbl_1_data_45488,
    (u8 *)&lbl_1_data_454A4,
    (u8 *)&lbl_1_data_454D0,
    (u8 *)&lbl_1_data_454D0,
    (u8 *)&lbl_1_data_454D0,
    (u8 *)&lbl_1_data_454D0,
    (u8 *)&lbl_1_data_454D0,
    (u8 *)&lbl_1_data_454E8,
    (u8 *)&lbl_1_data_4550C,
    (u8 *)&lbl_1_data_4550C,
    (u8 *)&lbl_1_data_4550C,
    (u8 *)&lbl_1_data_4550C,
    (u8 *)&lbl_1_data_4550C,
    (u8 *)&lbl_1_data_45528,
    (u8 *)&lbl_1_data_45550,
    (u8 *)&lbl_1_data_45550,
    (u8 *)&lbl_1_data_45550,
    (u8 *)&lbl_1_data_45550,
    (u8 *)&lbl_1_data_45550,
    (u8 *)&lbl_1_data_4556C,
    (u8 *)&lbl_1_data_45594,
    (u8 *)&lbl_1_data_45594,
    (u8 *)&lbl_1_data_45594,
    (u8 *)&lbl_1_data_45594,
    (u8 *)&lbl_1_data_45594,
    (u8 *)&lbl_1_data_455AC,
    (u8 *)&lbl_1_data_455CC,
    (u8 *)&lbl_1_data_455CC,
    (u8 *)&lbl_1_data_455CC,
    (u8 *)&lbl_1_data_455CC,
    (u8 *)&lbl_1_data_455CC,
    (u8 *)&lbl_1_data_455E8,
    (u8 *)&lbl_1_data_45610,
    (u8 *)&lbl_1_data_45610,
    (u8 *)&lbl_1_data_45610,
    (u8 *)&lbl_1_data_45610,
    (u8 *)&lbl_1_data_45610,
    (u8 *)&lbl_1_data_4562C,
    (u8 *)&lbl_1_data_45650,
    (u8 *)&lbl_1_data_45650,
    (u8 *)&lbl_1_data_45650,
    (u8 *)&lbl_1_data_45650,
    (u8 *)&lbl_1_data_45650,
    (u8 *)&lbl_1_data_4566C,
    (u8 *)&lbl_1_data_45694,
    (u8 *)&lbl_1_data_45694,
    (u8 *)&lbl_1_data_45694,
    (u8 *)&lbl_1_data_45694,
    (u8 *)&lbl_1_data_45694,
    (u8 *)&lbl_1_data_456B4,
    (u8 *)&lbl_1_data_456E0,
    (u8 *)&lbl_1_data_456E0,
    (u8 *)&lbl_1_data_456E0,
    (u8 *)&lbl_1_data_456E0,
    (u8 *)&lbl_1_data_456E0,
    (u8 *)&lbl_1_data_456FC,
    (u8 *)&lbl_1_data_45720,
    (u8 *)&lbl_1_data_45720,
    (u8 *)&lbl_1_data_45720,
    (u8 *)&lbl_1_data_45720,
    (u8 *)&lbl_1_data_45720,
    (u8 *)&lbl_1_data_4573C,
    (u8 *)&lbl_1_data_45760,
    (u8 *)&lbl_1_data_45760,
    (u8 *)&lbl_1_data_45760,
    (u8 *)&lbl_1_data_45760,
    (u8 *)&lbl_1_data_45760,
    (u8 *)&lbl_1_data_4577C,
    (u8 *)&lbl_1_data_457A0,
    (u8 *)&lbl_1_data_457A0,
    (u8 *)&lbl_1_data_457A0,
    (u8 *)&lbl_1_data_457A0,
    (u8 *)&lbl_1_data_457A0,
    (u8 *)&lbl_1_data_457B8,
    (u8 *)&lbl_1_data_457D8,
    (u8 *)&lbl_1_data_457D8,
    (u8 *)&lbl_1_data_457D8,
    (u8 *)&lbl_1_data_457D8,
    (u8 *)&lbl_1_data_457D8,
    (u8 *)&lbl_1_data_457F0,
    (u8 *)&lbl_1_data_45810,
    (u8 *)&lbl_1_data_45810,
    (u8 *)&lbl_1_data_45810,
    (u8 *)&lbl_1_data_45810,
    (u8 *)&lbl_1_data_45810,
    (u8 *)&lbl_1_data_45828,
    (u8 *)&lbl_1_data_4584C,
    (u8 *)&lbl_1_data_4584C,
    (u8 *)&lbl_1_data_4584C,
    (u8 *)&lbl_1_data_4584C,
    (u8 *)&lbl_1_data_4584C,
    (u8 *)&lbl_1_data_45868,
    (u8 *)&lbl_1_data_4588C,
    (u8 *)&lbl_1_data_4588C,
    (u8 *)&lbl_1_data_4588C,
    (u8 *)&lbl_1_data_4588C,
    (u8 *)&lbl_1_data_4588C,
    (u8 *)&lbl_1_data_458A8,
    (u8 *)&lbl_1_data_458D4,
    (u8 *)&lbl_1_data_458D4,
    (u8 *)&lbl_1_data_458D4,
    (u8 *)&lbl_1_data_458D4,
    (u8 *)&lbl_1_data_458D4,
    (u8 *)&lbl_1_data_458F0,
    (u8 *)&lbl_1_data_45914,
    (u8 *)&lbl_1_data_45914,
    (u8 *)&lbl_1_data_45914,
    (u8 *)&lbl_1_data_45914,
    (u8 *)&lbl_1_data_45914,
    (u8 *)&lbl_1_data_45930,
    (u8 *)&lbl_1_data_45954,
    (u8 *)&lbl_1_data_45954,
    (u8 *)&lbl_1_data_45954,
    (u8 *)&lbl_1_data_45954,
    (u8 *)&lbl_1_data_45954,
    (u8 *)&lbl_1_data_45970,
    (u8 *)&lbl_1_data_45998,
    (u8 *)&lbl_1_data_45998,
    (u8 *)&lbl_1_data_45998,
    (u8 *)&lbl_1_data_45998,
    (u8 *)&lbl_1_data_45998,
    (u8 *)&lbl_1_data_459B8,
    (u8 *)&lbl_1_data_459E0,
    (u8 *)&lbl_1_data_459E0,
    (u8 *)&lbl_1_data_459E0,
    (u8 *)&lbl_1_data_459E0,
    (u8 *)&lbl_1_data_459E0,
    (u8 *)&lbl_1_data_459FC,
    (u8 *)&lbl_1_data_45A20,
    (u8 *)&lbl_1_data_45A20,
    (u8 *)&lbl_1_data_45A20,
    (u8 *)&lbl_1_data_45A20,
    (u8 *)&lbl_1_data_45A20,
    (u8 *)&lbl_1_data_45A34,
    (u8 *)&lbl_1_data_45A5C,
    (u8 *)&lbl_1_data_45A5C,
    (u8 *)&lbl_1_data_45A5C,
    (u8 *)&lbl_1_data_45A5C,
    (u8 *)&lbl_1_data_45A5C,
    (u8 *)&lbl_1_data_45A74,
    (u8 *)&lbl_1_data_45A98,
    (u8 *)&lbl_1_data_45A98,
    (u8 *)&lbl_1_data_45A98,
    (u8 *)&lbl_1_data_45A98,
    (u8 *)&lbl_1_data_45A98,
    (u8 *)&lbl_1_data_45AB4,
    (u8 *)&lbl_1_data_45AE0,
    (u8 *)&lbl_1_data_45AE0,
    (u8 *)&lbl_1_data_45AE0,
    (u8 *)&lbl_1_data_45AE0,
    (u8 *)&lbl_1_data_45AE0,
    (u8 *)&lbl_1_data_45AF8,
    (u8 *)&lbl_1_data_45B1C,
    (u8 *)&lbl_1_data_45B1C,
    (u8 *)&lbl_1_data_45B1C,
    (u8 *)&lbl_1_data_45B1C,
    (u8 *)&lbl_1_data_45B1C,
    (u8 *)&lbl_1_data_45B34,
    (u8 *)&lbl_1_data_45B54,
    (u8 *)&lbl_1_data_45B54,
    (u8 *)&lbl_1_data_45B54,
    (u8 *)&lbl_1_data_45B54,
    (u8 *)&lbl_1_data_45B54,
    (u8 *)&lbl_1_data_45B70,
    (u8 *)&lbl_1_data_45B94,
    (u8 *)&lbl_1_data_45B94,
    (u8 *)&lbl_1_data_45B94,
    (u8 *)&lbl_1_data_45B94,
    (u8 *)&lbl_1_data_45B94,
    (u8 *)&lbl_1_data_45BB0,
    (u8 *)&lbl_1_data_45BD8,
    (u8 *)&lbl_1_data_45BD8,
    (u8 *)&lbl_1_data_45BD8,
    (u8 *)&lbl_1_data_45BD8,
    (u8 *)&lbl_1_data_45BD8,
    (u8 *)&lbl_1_data_45BF4,
    (u8 *)&lbl_1_data_45C20,
    (u8 *)&lbl_1_data_45C20,
    (u8 *)&lbl_1_data_45C20,
    (u8 *)&lbl_1_data_45C20,
    (u8 *)&lbl_1_data_45C20,
    (u8 *)&lbl_1_data_45C3C,
    (u8 *)&lbl_1_data_45C64,
    (u8 *)&lbl_1_data_45C64,
    (u8 *)&lbl_1_data_45C64,
    (u8 *)&lbl_1_data_45C64,
    (u8 *)&lbl_1_data_45C64,
    (u8 *)&lbl_1_data_45C80,
    (u8 *)&lbl_1_data_45CA8,
    (u8 *)&lbl_1_data_45CA8,
    (u8 *)&lbl_1_data_45CA8,
    (u8 *)&lbl_1_data_45CA8,
    (u8 *)&lbl_1_data_45CA8,
    (u8 *)&lbl_1_data_45CC0,
    (u8 *)&lbl_1_data_45CE4,
    (u8 *)&lbl_1_data_45CE4,
    (u8 *)&lbl_1_data_45CE4,
    (u8 *)&lbl_1_data_45CE4,
    (u8 *)&lbl_1_data_45CE4,
    (u8 *)&lbl_1_data_45CFC,
    (u8 *)&lbl_1_data_45D20,
    (u8 *)&lbl_1_data_45D20,
    (u8 *)&lbl_1_data_45D20,
    (u8 *)&lbl_1_data_45D20,
    (u8 *)&lbl_1_data_45D20,
    (u8 *)&lbl_1_data_45D3C,
    (u8 *)&lbl_1_data_45D68,
    (u8 *)&lbl_1_data_45D68,
    (u8 *)&lbl_1_data_45D68,
    (u8 *)&lbl_1_data_45D68,
    (u8 *)&lbl_1_data_45D68,
    (u8 *)&lbl_1_data_45D80,
    (u8 *)&lbl_1_data_45DA4,
    (u8 *)&lbl_1_data_45DA4,
    (u8 *)&lbl_1_data_45DA4,
    (u8 *)&lbl_1_data_45DA4,
    (u8 *)&lbl_1_data_45DA4,
    (u8 *)&lbl_1_data_45DC4,
    (u8 *)&lbl_1_data_45DF0,
    (u8 *)&lbl_1_data_45DF0,
    (u8 *)&lbl_1_data_45DF0,
    (u8 *)&lbl_1_data_45DF0,
    (u8 *)&lbl_1_data_45DF0,
    (u8 *)&lbl_1_data_45E0C,
    (u8 *)&lbl_1_data_45E30,
    (u8 *)&lbl_1_data_45E30,
    (u8 *)&lbl_1_data_45E30,
    (u8 *)&lbl_1_data_45E30,
    (u8 *)&lbl_1_data_45E30,
    (u8 *)&lbl_1_data_45E4C,
    (u8 *)&lbl_1_data_45E70,
    (u8 *)&lbl_1_data_45E70,
    (u8 *)&lbl_1_data_45E70,
    (u8 *)&lbl_1_data_45E70,
    (u8 *)&lbl_1_data_45E70,
    (u8 *)&lbl_1_data_45E8C,
    (u8 *)&lbl_1_data_45EB8,
    (u8 *)&lbl_1_data_45EB8,
    (u8 *)&lbl_1_data_45EB8,
    (u8 *)&lbl_1_data_45EB8,
    (u8 *)&lbl_1_data_45EB8,
    (u8 *)&lbl_1_data_45ED4,
    (u8 *)&lbl_1_data_45EFC,
    (u8 *)&lbl_1_data_45EFC,
    (u8 *)&lbl_1_data_45EFC,
    (u8 *)&lbl_1_data_45EFC,
    (u8 *)&lbl_1_data_45EFC,
    (u8 *)&lbl_1_data_45F14,
    (u8 *)&lbl_1_data_45F38,
    (u8 *)&lbl_1_data_45F38,
    (u8 *)&lbl_1_data_45F38,
    (u8 *)&lbl_1_data_45F38,
    (u8 *)&lbl_1_data_45F38,
    (u8 *)&lbl_1_data_45F54,
    (u8 *)&lbl_1_data_45F7C,
    (u8 *)&lbl_1_data_45F7C,
    (u8 *)&lbl_1_data_45F7C,
    (u8 *)&lbl_1_data_45F7C,
    (u8 *)&lbl_1_data_45F7C,
    (u8 *)&lbl_1_data_45F88,
    (u8 *)&lbl_1_data_45F94,
    (u8 *)&lbl_1_data_45F94,
    (u8 *)&lbl_1_data_45F94,
    (u8 *)&lbl_1_data_45F94,
    (u8 *)&lbl_1_data_45F94,
    (u8 *)&lbl_1_data_45FA8,
    (u8 *)&lbl_1_data_45FC0,
    (u8 *)&lbl_1_data_45FC0,
    (u8 *)&lbl_1_data_45FC0,
    (u8 *)&lbl_1_data_45FC0,
    (u8 *)&lbl_1_data_45FC0,
    (u8 *)&lbl_1_data_45FD0,
    (u8 *)&lbl_1_data_45FE0,
    (u8 *)&lbl_1_data_45FE0,
    (u8 *)&lbl_1_data_45FE0,
    (u8 *)&lbl_1_data_45FE0,
    (u8 *)&lbl_1_data_45FE0,
    (u8 *)&lbl_1_data_45FEC,
    (u8 *)&lbl_1_data_45FFC,
    (u8 *)&lbl_1_data_45FFC,
    (u8 *)&lbl_1_data_45FFC,
    (u8 *)&lbl_1_data_45FFC,
    (u8 *)&lbl_1_data_45FFC,
    (u8 *)&lbl_1_data_46008,
    (u8 *)&lbl_1_data_46014,
    (u8 *)&lbl_1_data_46014,
    (u8 *)&lbl_1_data_46014,
    (u8 *)&lbl_1_data_46014,
    (u8 *)&lbl_1_data_46014,
    (u8 *)&lbl_1_data_46024,
    (u8 *)&lbl_1_data_46034,
    (u8 *)&lbl_1_data_46034,
    (u8 *)&lbl_1_data_46034,
    (u8 *)&lbl_1_data_46034,
    (u8 *)&lbl_1_data_46034,
    (u8 *)&lbl_1_data_46048,
    (u8 *)&lbl_1_data_46060,
    (u8 *)&lbl_1_data_46060,
    (u8 *)&lbl_1_data_46060,
    (u8 *)&lbl_1_data_46060,
    (u8 *)&lbl_1_data_46060,
    (u8 *)&lbl_1_data_46070,
    (u8 *)&lbl_1_data_46080,
    (u8 *)&lbl_1_data_46080,
    (u8 *)&lbl_1_data_46080,
    (u8 *)&lbl_1_data_46080,
    (u8 *)&lbl_1_data_46080,
    (u8 *)&lbl_1_data_46090,
    (u8 *)&lbl_1_data_460A0,
    (u8 *)&lbl_1_data_460A0,
    (u8 *)&lbl_1_data_460A0,
    (u8 *)&lbl_1_data_460A0,
    (u8 *)&lbl_1_data_460A0,
    (u8 *)&lbl_1_data_460B0,
    (u8 *)&lbl_1_data_460C8,
    (u8 *)&lbl_1_data_460C8,
    (u8 *)&lbl_1_data_460C8,
    (u8 *)&lbl_1_data_460C8,
    (u8 *)&lbl_1_data_460C8,
    (u8 *)&lbl_1_data_460DC,
    (u8 *)&lbl_1_data_460F4,
    (u8 *)&lbl_1_data_460F4,
    (u8 *)&lbl_1_data_460F4,
    (u8 *)&lbl_1_data_460F4,
    (u8 *)&lbl_1_data_460F4,
    (u8 *)&lbl_1_data_46100,
    (u8 *)&lbl_1_data_4610C,
    (u8 *)&lbl_1_data_4610C,
    (u8 *)&lbl_1_data_4610C,
    (u8 *)&lbl_1_data_4610C,
    (u8 *)&lbl_1_data_4610C,
    (u8 *)&lbl_1_data_4611C,
    (u8 *)&lbl_1_data_4612C,
    (u8 *)&lbl_1_data_4612C,
    (u8 *)&lbl_1_data_4612C,
    (u8 *)&lbl_1_data_4612C,
    (u8 *)&lbl_1_data_4612C,
    (u8 *)&lbl_1_data_46140,
    (u8 *)&lbl_1_data_46154,
    (u8 *)&lbl_1_data_46154,
    (u8 *)&lbl_1_data_46154,
    (u8 *)&lbl_1_data_46154,
    (u8 *)&lbl_1_data_46154,
    (u8 *)&lbl_1_data_46164,
    (u8 *)&lbl_1_data_46178,
    (u8 *)&lbl_1_data_46178,
    (u8 *)&lbl_1_data_46178,
    (u8 *)&lbl_1_data_46178,
    (u8 *)&lbl_1_data_46178,
    (u8 *)&lbl_1_data_46188,
    (u8 *)&lbl_1_data_46198,
    (u8 *)&lbl_1_data_46198,
    (u8 *)&lbl_1_data_46198,
    (u8 *)&lbl_1_data_46198,
    (u8 *)&lbl_1_data_46198,
    (u8 *)&lbl_1_data_461A4,
    (u8 *)&lbl_1_data_461B4,
    (u8 *)&lbl_1_data_461B4,
    (u8 *)&lbl_1_data_461B4,
    (u8 *)&lbl_1_data_461B4,
    (u8 *)&lbl_1_data_461B4,
    (u8 *)&lbl_1_data_461C0,
    (u8 *)&lbl_1_data_461CC,
    (u8 *)&lbl_1_data_461CC,
    (u8 *)&lbl_1_data_461CC,
    (u8 *)&lbl_1_data_461CC,
    (u8 *)&lbl_1_data_461CC,
    (u8 *)&lbl_1_data_461DC,
    (u8 *)&lbl_1_data_461EC,
    (u8 *)&lbl_1_data_461EC,
    (u8 *)&lbl_1_data_461EC,
    (u8 *)&lbl_1_data_461EC,
    (u8 *)&lbl_1_data_461EC,
    (u8 *)&lbl_1_data_461F8,
    (u8 *)&lbl_1_data_46204,
    (u8 *)&lbl_1_data_46204,
    (u8 *)&lbl_1_data_46204,
    (u8 *)&lbl_1_data_46204,
    (u8 *)&lbl_1_data_46204,
    (u8 *)&lbl_1_data_46214,
    (u8 *)&lbl_1_data_46228,
    (u8 *)&lbl_1_data_46228,
    (u8 *)&lbl_1_data_46228,
    (u8 *)&lbl_1_data_46228,
    (u8 *)&lbl_1_data_46228,
    (u8 *)&lbl_1_data_46234,
    (u8 *)&lbl_1_data_46244,
    (u8 *)&lbl_1_data_46244,
    (u8 *)&lbl_1_data_46244,
    (u8 *)&lbl_1_data_46244,
    (u8 *)&lbl_1_data_46244,
    (u8 *)&lbl_1_data_46250,
    (u8 *)&lbl_1_data_46260,
    (u8 *)&lbl_1_data_46260,
    (u8 *)&lbl_1_data_46260,
    (u8 *)&lbl_1_data_46260,
    (u8 *)&lbl_1_data_46260,
    (u8 *)&lbl_1_data_46270,
    (u8 *)&lbl_1_data_46280,
    (u8 *)&lbl_1_data_46280,
    (u8 *)&lbl_1_data_46280,
    (u8 *)&lbl_1_data_46280,
    (u8 *)&lbl_1_data_46280,
    (u8 *)&lbl_1_data_46290
};
#pragma explicit_zero_data reset


#pragma explicit_zero_data on
__declspec(section ".rodata") const Data_lbl_1_rodata_A894 lbl_1_rodata_A894 __attribute__((aligned(4))) = {
    (u8 *)&lbl_1_data_452A0,
    (u8 *)&lbl_1_data_452A0,
    (u8 *)&lbl_1_data_452A0,
    (u8 *)&lbl_1_data_452A0,
    (u8 *)&lbl_1_data_452A0,
    (u8 *)&lbl_1_data_452BC,
    (u8 *)&lbl_1_data_452E4,
    (u8 *)&lbl_1_data_452E4,
    (u8 *)&lbl_1_data_452E4,
    (u8 *)&lbl_1_data_452E4,
    (u8 *)&lbl_1_data_452E4,
    (u8 *)&lbl_1_data_45300,
    (u8 *)&lbl_1_data_45328,
    (u8 *)&lbl_1_data_45328,
    (u8 *)&lbl_1_data_45328,
    (u8 *)&lbl_1_data_45328,
    (u8 *)&lbl_1_data_45328,
    (u8 *)&lbl_1_data_45344,
    (u8 *)&lbl_1_data_45370,
    (u8 *)&lbl_1_data_45370,
    (u8 *)&lbl_1_data_45370,
    (u8 *)&lbl_1_data_45370,
    (u8 *)&lbl_1_data_45370,
    (u8 *)&lbl_1_data_45390,
    (u8 *)&lbl_1_data_453B4,
    (u8 *)&lbl_1_data_453B4,
    (u8 *)&lbl_1_data_453B4,
    (u8 *)&lbl_1_data_453B4,
    (u8 *)&lbl_1_data_453B4,
    (u8 *)&lbl_1_data_453D0,
    (u8 *)&lbl_1_data_453FC,
    (u8 *)&lbl_1_data_453FC,
    (u8 *)&lbl_1_data_453FC,
    (u8 *)&lbl_1_data_453FC,
    (u8 *)&lbl_1_data_453FC,
    (u8 *)&lbl_1_data_45418,
    (u8 *)&lbl_1_data_45440,
    (u8 *)&lbl_1_data_45440,
    (u8 *)&lbl_1_data_45440,
    (u8 *)&lbl_1_data_45440,
    (u8 *)&lbl_1_data_45440,
    (u8 *)&lbl_1_data_45460,
    (u8 *)&lbl_1_data_45488,
    (u8 *)&lbl_1_data_45488,
    (u8 *)&lbl_1_data_45488,
    (u8 *)&lbl_1_data_45488,
    (u8 *)&lbl_1_data_45488,
    (u8 *)&lbl_1_data_454A4,
    (u8 *)&lbl_1_data_454D0,
    (u8 *)&lbl_1_data_454D0,
    (u8 *)&lbl_1_data_454D0,
    (u8 *)&lbl_1_data_454D0,
    (u8 *)&lbl_1_data_454D0,
    (u8 *)&lbl_1_data_454E8,
    (u8 *)&lbl_1_data_4550C,
    (u8 *)&lbl_1_data_4550C,
    (u8 *)&lbl_1_data_4550C,
    (u8 *)&lbl_1_data_4550C,
    (u8 *)&lbl_1_data_4550C,
    (u8 *)&lbl_1_data_45528,
    (u8 *)&lbl_1_data_45550,
    (u8 *)&lbl_1_data_45550,
    (u8 *)&lbl_1_data_45550,
    (u8 *)&lbl_1_data_45550,
    (u8 *)&lbl_1_data_45550,
    (u8 *)&lbl_1_data_4556C,
    (u8 *)&lbl_1_data_45594,
    (u8 *)&lbl_1_data_45594,
    (u8 *)&lbl_1_data_45594,
    (u8 *)&lbl_1_data_45594,
    (u8 *)&lbl_1_data_45594,
    (u8 *)&lbl_1_data_455AC,
    (u8 *)&lbl_1_data_455CC,
    (u8 *)&lbl_1_data_455CC,
    (u8 *)&lbl_1_data_455CC,
    (u8 *)&lbl_1_data_455CC,
    (u8 *)&lbl_1_data_455CC,
    (u8 *)&lbl_1_data_455E8,
    (u8 *)&lbl_1_data_45610,
    (u8 *)&lbl_1_data_45610,
    (u8 *)&lbl_1_data_45610,
    (u8 *)&lbl_1_data_45610,
    (u8 *)&lbl_1_data_45610,
    (u8 *)&lbl_1_data_4562C,
    (u8 *)&lbl_1_data_45650,
    (u8 *)&lbl_1_data_45650,
    (u8 *)&lbl_1_data_45650,
    (u8 *)&lbl_1_data_45650,
    (u8 *)&lbl_1_data_45650,
    (u8 *)&lbl_1_data_4566C,
    (u8 *)&lbl_1_data_45694,
    (u8 *)&lbl_1_data_45694,
    (u8 *)&lbl_1_data_45694,
    (u8 *)&lbl_1_data_45694,
    (u8 *)&lbl_1_data_45694,
    (u8 *)&lbl_1_data_456B4,
    (u8 *)&lbl_1_data_456E0,
    (u8 *)&lbl_1_data_456E0,
    (u8 *)&lbl_1_data_456E0,
    (u8 *)&lbl_1_data_456E0,
    (u8 *)&lbl_1_data_456E0,
    (u8 *)&lbl_1_data_456FC,
    (u8 *)&lbl_1_data_45720,
    (u8 *)&lbl_1_data_45720,
    (u8 *)&lbl_1_data_45720,
    (u8 *)&lbl_1_data_45720,
    (u8 *)&lbl_1_data_45720,
    (u8 *)&lbl_1_data_4573C,
    (u8 *)&lbl_1_data_45760,
    (u8 *)&lbl_1_data_45760,
    (u8 *)&lbl_1_data_45760,
    (u8 *)&lbl_1_data_45760,
    (u8 *)&lbl_1_data_45760,
    (u8 *)&lbl_1_data_4577C,
    (u8 *)&lbl_1_data_457A0,
    (u8 *)&lbl_1_data_457A0,
    (u8 *)&lbl_1_data_457A0,
    (u8 *)&lbl_1_data_457A0,
    (u8 *)&lbl_1_data_457A0,
    (u8 *)&lbl_1_data_457B8,
    (u8 *)&lbl_1_data_457D8,
    (u8 *)&lbl_1_data_457D8,
    (u8 *)&lbl_1_data_457D8,
    (u8 *)&lbl_1_data_457D8,
    (u8 *)&lbl_1_data_457D8,
    (u8 *)&lbl_1_data_457F0,
    (u8 *)&lbl_1_data_45810,
    (u8 *)&lbl_1_data_45810,
    (u8 *)&lbl_1_data_45810,
    (u8 *)&lbl_1_data_45810,
    (u8 *)&lbl_1_data_45810,
    (u8 *)&lbl_1_data_45828,
    (u8 *)&lbl_1_data_4584C,
    (u8 *)&lbl_1_data_4584C,
    (u8 *)&lbl_1_data_4584C,
    (u8 *)&lbl_1_data_4584C,
    (u8 *)&lbl_1_data_4584C,
    (u8 *)&lbl_1_data_45868,
    (u8 *)&lbl_1_data_4588C,
    (u8 *)&lbl_1_data_4588C,
    (u8 *)&lbl_1_data_4588C,
    (u8 *)&lbl_1_data_4588C,
    (u8 *)&lbl_1_data_4588C,
    (u8 *)&lbl_1_data_458A8,
    (u8 *)&lbl_1_data_458D4,
    (u8 *)&lbl_1_data_458D4,
    (u8 *)&lbl_1_data_458D4,
    (u8 *)&lbl_1_data_458D4,
    (u8 *)&lbl_1_data_458D4,
    (u8 *)&lbl_1_data_458F0,
    (u8 *)&lbl_1_data_45914,
    (u8 *)&lbl_1_data_45914,
    (u8 *)&lbl_1_data_45914,
    (u8 *)&lbl_1_data_45914,
    (u8 *)&lbl_1_data_45914,
    (u8 *)&lbl_1_data_45930,
    (u8 *)&lbl_1_data_45954,
    (u8 *)&lbl_1_data_45954,
    (u8 *)&lbl_1_data_45954,
    (u8 *)&lbl_1_data_45954,
    (u8 *)&lbl_1_data_45954,
    (u8 *)&lbl_1_data_45970,
    (u8 *)&lbl_1_data_45998,
    (u8 *)&lbl_1_data_45998,
    (u8 *)&lbl_1_data_45998,
    (u8 *)&lbl_1_data_45998,
    (u8 *)&lbl_1_data_45998,
    (u8 *)&lbl_1_data_459B8,
    (u8 *)&lbl_1_data_459E0,
    (u8 *)&lbl_1_data_459E0,
    (u8 *)&lbl_1_data_459E0,
    (u8 *)&lbl_1_data_459E0,
    (u8 *)&lbl_1_data_459E0,
    (u8 *)&lbl_1_data_459FC,
    (u8 *)&lbl_1_data_45A20,
    (u8 *)&lbl_1_data_45A20,
    (u8 *)&lbl_1_data_45A20,
    (u8 *)&lbl_1_data_45A20,
    (u8 *)&lbl_1_data_45A20,
    (u8 *)&lbl_1_data_45A34,
    (u8 *)&lbl_1_data_45A5C,
    (u8 *)&lbl_1_data_45A5C,
    (u8 *)&lbl_1_data_45A5C,
    (u8 *)&lbl_1_data_45A5C,
    (u8 *)&lbl_1_data_45A5C,
    (u8 *)&lbl_1_data_45A74,
    (u8 *)&lbl_1_data_45A98,
    (u8 *)&lbl_1_data_45A98,
    (u8 *)&lbl_1_data_45A98,
    (u8 *)&lbl_1_data_45A98,
    (u8 *)&lbl_1_data_45A98,
    (u8 *)&lbl_1_data_45AB4,
    (u8 *)&lbl_1_data_45AE0,
    (u8 *)&lbl_1_data_45AE0,
    (u8 *)&lbl_1_data_45AE0,
    (u8 *)&lbl_1_data_45AE0,
    (u8 *)&lbl_1_data_45AE0,
    (u8 *)&lbl_1_data_45AF8,
    (u8 *)&lbl_1_data_45B1C,
    (u8 *)&lbl_1_data_45B1C,
    (u8 *)&lbl_1_data_45B1C,
    (u8 *)&lbl_1_data_45B1C,
    (u8 *)&lbl_1_data_45B1C,
    (u8 *)&lbl_1_data_45B34,
    (u8 *)&lbl_1_data_45B54,
    (u8 *)&lbl_1_data_45B54,
    (u8 *)&lbl_1_data_45B54,
    (u8 *)&lbl_1_data_45B54,
    (u8 *)&lbl_1_data_45B54,
    (u8 *)&lbl_1_data_45B70,
    (u8 *)&lbl_1_data_45B94,
    (u8 *)&lbl_1_data_45B94,
    (u8 *)&lbl_1_data_45B94,
    (u8 *)&lbl_1_data_45B94,
    (u8 *)&lbl_1_data_45B94,
    (u8 *)&lbl_1_data_45BB0,
    (u8 *)&lbl_1_data_45BD8,
    (u8 *)&lbl_1_data_45BD8,
    (u8 *)&lbl_1_data_45BD8,
    (u8 *)&lbl_1_data_45BD8,
    (u8 *)&lbl_1_data_45BD8,
    (u8 *)&lbl_1_data_45BF4,
    (u8 *)&lbl_1_data_45C20,
    (u8 *)&lbl_1_data_45C20,
    (u8 *)&lbl_1_data_45C20,
    (u8 *)&lbl_1_data_45C20,
    (u8 *)&lbl_1_data_45C20,
    (u8 *)&lbl_1_data_45C3C,
    (u8 *)&lbl_1_data_45C64,
    (u8 *)&lbl_1_data_45C64,
    (u8 *)&lbl_1_data_45C64,
    (u8 *)&lbl_1_data_45C64,
    (u8 *)&lbl_1_data_45C64,
    (u8 *)&lbl_1_data_45C80,
    (u8 *)&lbl_1_data_45CA8,
    (u8 *)&lbl_1_data_45CA8,
    (u8 *)&lbl_1_data_45CA8,
    (u8 *)&lbl_1_data_45CA8,
    (u8 *)&lbl_1_data_45CA8,
    (u8 *)&lbl_1_data_45CC0,
    (u8 *)&lbl_1_data_45CE4,
    (u8 *)&lbl_1_data_45CE4,
    (u8 *)&lbl_1_data_45CE4,
    (u8 *)&lbl_1_data_45CE4,
    (u8 *)&lbl_1_data_45CE4,
    (u8 *)&lbl_1_data_45CFC,
    (u8 *)&lbl_1_data_45D20,
    (u8 *)&lbl_1_data_45D20,
    (u8 *)&lbl_1_data_45D20,
    (u8 *)&lbl_1_data_45D20,
    (u8 *)&lbl_1_data_45D20,
    (u8 *)&lbl_1_data_45D3C,
    (u8 *)&lbl_1_data_45D68,
    (u8 *)&lbl_1_data_45D68,
    (u8 *)&lbl_1_data_45D68,
    (u8 *)&lbl_1_data_45D68,
    (u8 *)&lbl_1_data_45D68,
    (u8 *)&lbl_1_data_45D80,
    (u8 *)&lbl_1_data_45DA4,
    (u8 *)&lbl_1_data_45DA4,
    (u8 *)&lbl_1_data_45DA4,
    (u8 *)&lbl_1_data_45DA4,
    (u8 *)&lbl_1_data_45DA4,
    (u8 *)&lbl_1_data_45DC4,
    (u8 *)&lbl_1_data_45DF0,
    (u8 *)&lbl_1_data_45DF0,
    (u8 *)&lbl_1_data_45DF0,
    (u8 *)&lbl_1_data_45DF0,
    (u8 *)&lbl_1_data_45DF0,
    (u8 *)&lbl_1_data_45E0C,
    (u8 *)&lbl_1_data_45E30,
    (u8 *)&lbl_1_data_45E30,
    (u8 *)&lbl_1_data_45E30,
    (u8 *)&lbl_1_data_45E30,
    (u8 *)&lbl_1_data_45E30,
    (u8 *)&lbl_1_data_45E4C,
    (u8 *)&lbl_1_data_45E70,
    (u8 *)&lbl_1_data_45E70,
    (u8 *)&lbl_1_data_45E70,
    (u8 *)&lbl_1_data_45E70,
    (u8 *)&lbl_1_data_45E70,
    (u8 *)&lbl_1_data_45E8C,
    (u8 *)&lbl_1_data_45EB8,
    (u8 *)&lbl_1_data_45EB8,
    (u8 *)&lbl_1_data_45EB8,
    (u8 *)&lbl_1_data_45EB8,
    (u8 *)&lbl_1_data_45EB8,
    (u8 *)&lbl_1_data_45ED4,
    (u8 *)&lbl_1_data_45EFC,
    (u8 *)&lbl_1_data_45EFC,
    (u8 *)&lbl_1_data_45EFC,
    (u8 *)&lbl_1_data_45EFC,
    (u8 *)&lbl_1_data_45EFC,
    (u8 *)&lbl_1_data_45F14,
    (u8 *)&lbl_1_data_45F38,
    (u8 *)&lbl_1_data_45F38,
    (u8 *)&lbl_1_data_45F38,
    (u8 *)&lbl_1_data_45F38,
    (u8 *)&lbl_1_data_45F38,
    (u8 *)&lbl_1_data_45F54,
    (u8 *)&lbl_1_data_45F7C,
    (u8 *)&lbl_1_data_45F7C,
    (u8 *)&lbl_1_data_45F7C,
    (u8 *)&lbl_1_data_45F7C,
    (u8 *)&lbl_1_data_45F7C,
    (u8 *)&lbl_1_data_45F88,
    (u8 *)&lbl_1_data_45F94,
    (u8 *)&lbl_1_data_45F94,
    (u8 *)&lbl_1_data_45F94,
    (u8 *)&lbl_1_data_45F94,
    (u8 *)&lbl_1_data_45F94,
    (u8 *)&lbl_1_data_45FA8,
    (u8 *)&lbl_1_data_45FC0,
    (u8 *)&lbl_1_data_45FC0,
    (u8 *)&lbl_1_data_45FC0,
    (u8 *)&lbl_1_data_45FC0,
    (u8 *)&lbl_1_data_45FC0,
    (u8 *)&lbl_1_data_45FD0,
    (u8 *)&lbl_1_data_45FE0,
    (u8 *)&lbl_1_data_45FE0,
    (u8 *)&lbl_1_data_45FE0,
    (u8 *)&lbl_1_data_45FE0,
    (u8 *)&lbl_1_data_45FE0,
    (u8 *)&lbl_1_data_45FEC,
    (u8 *)&lbl_1_data_45FFC,
    (u8 *)&lbl_1_data_45FFC,
    (u8 *)&lbl_1_data_45FFC,
    (u8 *)&lbl_1_data_45FFC,
    (u8 *)&lbl_1_data_45FFC,
    (u8 *)&lbl_1_data_46008,
    (u8 *)&lbl_1_data_46014,
    (u8 *)&lbl_1_data_46014,
    (u8 *)&lbl_1_data_46014,
    (u8 *)&lbl_1_data_46014,
    (u8 *)&lbl_1_data_46014,
    (u8 *)&lbl_1_data_46024,
    (u8 *)&lbl_1_data_46034,
    (u8 *)&lbl_1_data_46034,
    (u8 *)&lbl_1_data_46034,
    (u8 *)&lbl_1_data_46034,
    (u8 *)&lbl_1_data_46034,
    (u8 *)&lbl_1_data_46048,
    (u8 *)&lbl_1_data_46060,
    (u8 *)&lbl_1_data_46060,
    (u8 *)&lbl_1_data_46060,
    (u8 *)&lbl_1_data_46060,
    (u8 *)&lbl_1_data_46060,
    (u8 *)&lbl_1_data_46070,
    (u8 *)&lbl_1_data_46080,
    (u8 *)&lbl_1_data_46080,
    (u8 *)&lbl_1_data_46080,
    (u8 *)&lbl_1_data_46080,
    (u8 *)&lbl_1_data_46080,
    (u8 *)&lbl_1_data_46090,
    (u8 *)&lbl_1_data_460A0,
    (u8 *)&lbl_1_data_460A0,
    (u8 *)&lbl_1_data_460A0,
    (u8 *)&lbl_1_data_460A0,
    (u8 *)&lbl_1_data_460A0,
    (u8 *)&lbl_1_data_460B0,
    (u8 *)&lbl_1_data_460C8,
    (u8 *)&lbl_1_data_460C8,
    (u8 *)&lbl_1_data_460C8,
    (u8 *)&lbl_1_data_460C8,
    (u8 *)&lbl_1_data_460C8,
    (u8 *)&lbl_1_data_460DC,
    (u8 *)&lbl_1_data_460F4,
    (u8 *)&lbl_1_data_460F4,
    (u8 *)&lbl_1_data_460F4,
    (u8 *)&lbl_1_data_460F4,
    (u8 *)&lbl_1_data_460F4,
    (u8 *)&lbl_1_data_46100,
    (u8 *)&lbl_1_data_4610C,
    (u8 *)&lbl_1_data_4610C,
    (u8 *)&lbl_1_data_4610C,
    (u8 *)&lbl_1_data_4610C,
    (u8 *)&lbl_1_data_4610C,
    (u8 *)&lbl_1_data_4611C,
    (u8 *)&lbl_1_data_4612C,
    (u8 *)&lbl_1_data_4612C,
    (u8 *)&lbl_1_data_4612C,
    (u8 *)&lbl_1_data_4612C,
    (u8 *)&lbl_1_data_4612C,
    (u8 *)&lbl_1_data_46140,
    (u8 *)&lbl_1_data_46154,
    (u8 *)&lbl_1_data_46154,
    (u8 *)&lbl_1_data_46154,
    (u8 *)&lbl_1_data_46154,
    (u8 *)&lbl_1_data_46154,
    (u8 *)&lbl_1_data_46164,
    (u8 *)&lbl_1_data_46178,
    (u8 *)&lbl_1_data_46178,
    (u8 *)&lbl_1_data_46178,
    (u8 *)&lbl_1_data_46178,
    (u8 *)&lbl_1_data_46178,
    (u8 *)&lbl_1_data_46188,
    (u8 *)&lbl_1_data_46198,
    (u8 *)&lbl_1_data_46198,
    (u8 *)&lbl_1_data_46198,
    (u8 *)&lbl_1_data_46198,
    (u8 *)&lbl_1_data_46198,
    (u8 *)&lbl_1_data_461A4,
    (u8 *)&lbl_1_data_461B4,
    (u8 *)&lbl_1_data_461B4,
    (u8 *)&lbl_1_data_461B4,
    (u8 *)&lbl_1_data_461B4,
    (u8 *)&lbl_1_data_461B4,
    (u8 *)&lbl_1_data_461C0,
    (u8 *)&lbl_1_data_461CC,
    (u8 *)&lbl_1_data_461CC,
    (u8 *)&lbl_1_data_461CC,
    (u8 *)&lbl_1_data_461CC,
    (u8 *)&lbl_1_data_461CC,
    (u8 *)&lbl_1_data_461DC,
    (u8 *)&lbl_1_data_461EC,
    (u8 *)&lbl_1_data_461EC,
    (u8 *)&lbl_1_data_461EC,
    (u8 *)&lbl_1_data_461EC,
    (u8 *)&lbl_1_data_461EC,
    (u8 *)&lbl_1_data_461F8,
    (u8 *)&lbl_1_data_46204,
    (u8 *)&lbl_1_data_46204,
    (u8 *)&lbl_1_data_46204,
    (u8 *)&lbl_1_data_46204,
    (u8 *)&lbl_1_data_46204,
    (u8 *)&lbl_1_data_46214,
    (u8 *)&lbl_1_data_46228,
    (u8 *)&lbl_1_data_46228,
    (u8 *)&lbl_1_data_46228,
    (u8 *)&lbl_1_data_46228,
    (u8 *)&lbl_1_data_46228,
    (u8 *)&lbl_1_data_46234,
    (u8 *)&lbl_1_data_46244,
    (u8 *)&lbl_1_data_46244,
    (u8 *)&lbl_1_data_46244,
    (u8 *)&lbl_1_data_46244,
    (u8 *)&lbl_1_data_46244,
    (u8 *)&lbl_1_data_46250,
    (u8 *)&lbl_1_data_46260,
    (u8 *)&lbl_1_data_46260,
    (u8 *)&lbl_1_data_46260,
    (u8 *)&lbl_1_data_46260,
    (u8 *)&lbl_1_data_46260,
    (u8 *)&lbl_1_data_46270,
    (u8 *)&lbl_1_data_46280,
    (u8 *)&lbl_1_data_46280,
    (u8 *)&lbl_1_data_46280,
    (u8 *)&lbl_1_data_46280,
    (u8 *)&lbl_1_data_46280,
    (u8 *)&lbl_1_data_46290
};
#pragma explicit_zero_data reset


#pragma explicit_zero_data on
__declspec(section ".rodata") const Data_lbl_1_rodata_AF9C lbl_1_rodata_AF9C __attribute__((aligned(4))) = {
    (u8 *)&lbl_1_data_452A0,
    (u8 *)&lbl_1_data_452A0,
    (u8 *)&lbl_1_data_452A0,
    (u8 *)&lbl_1_data_452A0,
    (u8 *)&lbl_1_data_452A0,
    (u8 *)&lbl_1_data_452BC,
    (u8 *)&lbl_1_data_452E4,
    (u8 *)&lbl_1_data_452E4,
    (u8 *)&lbl_1_data_452E4,
    (u8 *)&lbl_1_data_452E4,
    (u8 *)&lbl_1_data_452E4,
    (u8 *)&lbl_1_data_45300,
    (u8 *)&lbl_1_data_45328,
    (u8 *)&lbl_1_data_45328,
    (u8 *)&lbl_1_data_45328,
    (u8 *)&lbl_1_data_45328,
    (u8 *)&lbl_1_data_45328,
    (u8 *)&lbl_1_data_45344,
    (u8 *)&lbl_1_data_45370,
    (u8 *)&lbl_1_data_45370,
    (u8 *)&lbl_1_data_45370,
    (u8 *)&lbl_1_data_45370,
    (u8 *)&lbl_1_data_45370,
    (u8 *)&lbl_1_data_45390,
    (u8 *)&lbl_1_data_453B4,
    (u8 *)&lbl_1_data_453B4,
    (u8 *)&lbl_1_data_453B4,
    (u8 *)&lbl_1_data_453B4,
    (u8 *)&lbl_1_data_453B4,
    (u8 *)&lbl_1_data_453D0,
    (u8 *)&lbl_1_data_453FC,
    (u8 *)&lbl_1_data_453FC,
    (u8 *)&lbl_1_data_453FC,
    (u8 *)&lbl_1_data_453FC,
    (u8 *)&lbl_1_data_453FC,
    (u8 *)&lbl_1_data_45418,
    (u8 *)&lbl_1_data_45440,
    (u8 *)&lbl_1_data_45440,
    (u8 *)&lbl_1_data_45440,
    (u8 *)&lbl_1_data_45440,
    (u8 *)&lbl_1_data_45440,
    (u8 *)&lbl_1_data_45460,
    (u8 *)&lbl_1_data_45488,
    (u8 *)&lbl_1_data_45488,
    (u8 *)&lbl_1_data_45488,
    (u8 *)&lbl_1_data_45488,
    (u8 *)&lbl_1_data_45488,
    (u8 *)&lbl_1_data_454A4,
    (u8 *)&lbl_1_data_454D0,
    (u8 *)&lbl_1_data_454D0,
    (u8 *)&lbl_1_data_454D0,
    (u8 *)&lbl_1_data_454D0,
    (u8 *)&lbl_1_data_454D0,
    (u8 *)&lbl_1_data_454E8,
    (u8 *)&lbl_1_data_4550C,
    (u8 *)&lbl_1_data_4550C,
    (u8 *)&lbl_1_data_4550C,
    (u8 *)&lbl_1_data_4550C,
    (u8 *)&lbl_1_data_4550C,
    (u8 *)&lbl_1_data_45528,
    (u8 *)&lbl_1_data_45550,
    (u8 *)&lbl_1_data_45550,
    (u8 *)&lbl_1_data_45550,
    (u8 *)&lbl_1_data_45550,
    (u8 *)&lbl_1_data_45550,
    (u8 *)&lbl_1_data_4556C,
    (u8 *)&lbl_1_data_45594,
    (u8 *)&lbl_1_data_45594,
    (u8 *)&lbl_1_data_45594,
    (u8 *)&lbl_1_data_45594,
    (u8 *)&lbl_1_data_45594,
    (u8 *)&lbl_1_data_455AC,
    (u8 *)&lbl_1_data_455CC,
    (u8 *)&lbl_1_data_455CC,
    (u8 *)&lbl_1_data_455CC,
    (u8 *)&lbl_1_data_455CC,
    (u8 *)&lbl_1_data_455CC,
    (u8 *)&lbl_1_data_455E8,
    (u8 *)&lbl_1_data_45610,
    (u8 *)&lbl_1_data_45610,
    (u8 *)&lbl_1_data_45610,
    (u8 *)&lbl_1_data_45610,
    (u8 *)&lbl_1_data_45610,
    (u8 *)&lbl_1_data_4562C,
    (u8 *)&lbl_1_data_45650,
    (u8 *)&lbl_1_data_45650,
    (u8 *)&lbl_1_data_45650,
    (u8 *)&lbl_1_data_45650,
    (u8 *)&lbl_1_data_45650,
    (u8 *)&lbl_1_data_4566C,
    (u8 *)&lbl_1_data_45694,
    (u8 *)&lbl_1_data_45694,
    (u8 *)&lbl_1_data_45694,
    (u8 *)&lbl_1_data_45694,
    (u8 *)&lbl_1_data_45694,
    (u8 *)&lbl_1_data_456B4,
    (u8 *)&lbl_1_data_456E0,
    (u8 *)&lbl_1_data_456E0,
    (u8 *)&lbl_1_data_456E0,
    (u8 *)&lbl_1_data_456E0,
    (u8 *)&lbl_1_data_456E0,
    (u8 *)&lbl_1_data_456FC,
    (u8 *)&lbl_1_data_45720,
    (u8 *)&lbl_1_data_45720,
    (u8 *)&lbl_1_data_45720,
    (u8 *)&lbl_1_data_45720,
    (u8 *)&lbl_1_data_45720,
    (u8 *)&lbl_1_data_4573C,
    (u8 *)&lbl_1_data_45760,
    (u8 *)&lbl_1_data_45760,
    (u8 *)&lbl_1_data_45760,
    (u8 *)&lbl_1_data_45760,
    (u8 *)&lbl_1_data_45760,
    (u8 *)&lbl_1_data_4577C,
    (u8 *)&lbl_1_data_457A0,
    (u8 *)&lbl_1_data_457A0,
    (u8 *)&lbl_1_data_457A0,
    (u8 *)&lbl_1_data_457A0,
    (u8 *)&lbl_1_data_457A0,
    (u8 *)&lbl_1_data_457B8,
    (u8 *)&lbl_1_data_457D8,
    (u8 *)&lbl_1_data_457D8,
    (u8 *)&lbl_1_data_457D8,
    (u8 *)&lbl_1_data_457D8,
    (u8 *)&lbl_1_data_457D8,
    (u8 *)&lbl_1_data_457F0,
    (u8 *)&lbl_1_data_45810,
    (u8 *)&lbl_1_data_45810,
    (u8 *)&lbl_1_data_45810,
    (u8 *)&lbl_1_data_45810,
    (u8 *)&lbl_1_data_45810,
    (u8 *)&lbl_1_data_45828,
    (u8 *)&lbl_1_data_4584C,
    (u8 *)&lbl_1_data_4584C,
    (u8 *)&lbl_1_data_4584C,
    (u8 *)&lbl_1_data_4584C,
    (u8 *)&lbl_1_data_4584C,
    (u8 *)&lbl_1_data_45868,
    (u8 *)&lbl_1_data_4588C,
    (u8 *)&lbl_1_data_4588C,
    (u8 *)&lbl_1_data_4588C,
    (u8 *)&lbl_1_data_4588C,
    (u8 *)&lbl_1_data_4588C,
    (u8 *)&lbl_1_data_458A8,
    (u8 *)&lbl_1_data_458D4,
    (u8 *)&lbl_1_data_458D4,
    (u8 *)&lbl_1_data_458D4,
    (u8 *)&lbl_1_data_458D4,
    (u8 *)&lbl_1_data_458D4,
    (u8 *)&lbl_1_data_458F0,
    (u8 *)&lbl_1_data_45914,
    (u8 *)&lbl_1_data_45914,
    (u8 *)&lbl_1_data_45914,
    (u8 *)&lbl_1_data_45914,
    (u8 *)&lbl_1_data_45914,
    (u8 *)&lbl_1_data_45930,
    (u8 *)&lbl_1_data_45954,
    (u8 *)&lbl_1_data_45954,
    (u8 *)&lbl_1_data_45954,
    (u8 *)&lbl_1_data_45954,
    (u8 *)&lbl_1_data_45954,
    (u8 *)&lbl_1_data_45970,
    (u8 *)&lbl_1_data_45998,
    (u8 *)&lbl_1_data_45998,
    (u8 *)&lbl_1_data_45998,
    (u8 *)&lbl_1_data_45998,
    (u8 *)&lbl_1_data_45998,
    (u8 *)&lbl_1_data_459B8,
    (u8 *)&lbl_1_data_459E0,
    (u8 *)&lbl_1_data_459E0,
    (u8 *)&lbl_1_data_459E0,
    (u8 *)&lbl_1_data_459E0,
    (u8 *)&lbl_1_data_459E0,
    (u8 *)&lbl_1_data_459FC,
    (u8 *)&lbl_1_data_45A20,
    (u8 *)&lbl_1_data_45A20,
    (u8 *)&lbl_1_data_45A20,
    (u8 *)&lbl_1_data_45A20,
    (u8 *)&lbl_1_data_45A20,
    (u8 *)&lbl_1_data_45A34,
    (u8 *)&lbl_1_data_45A5C,
    (u8 *)&lbl_1_data_45A5C,
    (u8 *)&lbl_1_data_45A5C,
    (u8 *)&lbl_1_data_45A5C,
    (u8 *)&lbl_1_data_45A5C,
    (u8 *)&lbl_1_data_45A74,
    (u8 *)&lbl_1_data_45A98,
    (u8 *)&lbl_1_data_45A98,
    (u8 *)&lbl_1_data_45A98,
    (u8 *)&lbl_1_data_45A98,
    (u8 *)&lbl_1_data_45A98,
    (u8 *)&lbl_1_data_45AB4,
    (u8 *)&lbl_1_data_45AE0,
    (u8 *)&lbl_1_data_45AE0,
    (u8 *)&lbl_1_data_45AE0,
    (u8 *)&lbl_1_data_45AE0,
    (u8 *)&lbl_1_data_45AE0,
    (u8 *)&lbl_1_data_45AF8,
    (u8 *)&lbl_1_data_45B1C,
    (u8 *)&lbl_1_data_45B1C,
    (u8 *)&lbl_1_data_45B1C,
    (u8 *)&lbl_1_data_45B1C,
    (u8 *)&lbl_1_data_45B1C,
    (u8 *)&lbl_1_data_45B34,
    (u8 *)&lbl_1_data_45B54,
    (u8 *)&lbl_1_data_45B54,
    (u8 *)&lbl_1_data_45B54,
    (u8 *)&lbl_1_data_45B54,
    (u8 *)&lbl_1_data_45B54,
    (u8 *)&lbl_1_data_45B70,
    (u8 *)&lbl_1_data_45B94,
    (u8 *)&lbl_1_data_45B94,
    (u8 *)&lbl_1_data_45B94,
    (u8 *)&lbl_1_data_45B94,
    (u8 *)&lbl_1_data_45B94,
    (u8 *)&lbl_1_data_45BB0,
    (u8 *)&lbl_1_data_45BD8,
    (u8 *)&lbl_1_data_45BD8,
    (u8 *)&lbl_1_data_45BD8,
    (u8 *)&lbl_1_data_45BD8,
    (u8 *)&lbl_1_data_45BD8,
    (u8 *)&lbl_1_data_45BF4,
    (u8 *)&lbl_1_data_45C20,
    (u8 *)&lbl_1_data_45C20,
    (u8 *)&lbl_1_data_45C20,
    (u8 *)&lbl_1_data_45C20,
    (u8 *)&lbl_1_data_45C20,
    (u8 *)&lbl_1_data_45C3C,
    (u8 *)&lbl_1_data_45C64,
    (u8 *)&lbl_1_data_45C64,
    (u8 *)&lbl_1_data_45C64,
    (u8 *)&lbl_1_data_45C64,
    (u8 *)&lbl_1_data_45C64,
    (u8 *)&lbl_1_data_45C80,
    (u8 *)&lbl_1_data_45CA8,
    (u8 *)&lbl_1_data_45CA8,
    (u8 *)&lbl_1_data_45CA8,
    (u8 *)&lbl_1_data_45CA8,
    (u8 *)&lbl_1_data_45CA8,
    (u8 *)&lbl_1_data_45CC0,
    (u8 *)&lbl_1_data_45CE4,
    (u8 *)&lbl_1_data_45CE4,
    (u8 *)&lbl_1_data_45CE4,
    (u8 *)&lbl_1_data_45CE4,
    (u8 *)&lbl_1_data_45CE4,
    (u8 *)&lbl_1_data_45CFC,
    (u8 *)&lbl_1_data_45D20,
    (u8 *)&lbl_1_data_45D20,
    (u8 *)&lbl_1_data_45D20,
    (u8 *)&lbl_1_data_45D20,
    (u8 *)&lbl_1_data_45D20,
    (u8 *)&lbl_1_data_45D3C,
    (u8 *)&lbl_1_data_45D68,
    (u8 *)&lbl_1_data_45D68,
    (u8 *)&lbl_1_data_45D68,
    (u8 *)&lbl_1_data_45D68,
    (u8 *)&lbl_1_data_45D68,
    (u8 *)&lbl_1_data_45D80,
    (u8 *)&lbl_1_data_45DA4,
    (u8 *)&lbl_1_data_45DA4,
    (u8 *)&lbl_1_data_45DA4,
    (u8 *)&lbl_1_data_45DA4,
    (u8 *)&lbl_1_data_45DA4,
    (u8 *)&lbl_1_data_45DC4,
    (u8 *)&lbl_1_data_45DF0,
    (u8 *)&lbl_1_data_45DF0,
    (u8 *)&lbl_1_data_45DF0,
    (u8 *)&lbl_1_data_45DF0,
    (u8 *)&lbl_1_data_45DF0,
    (u8 *)&lbl_1_data_45E0C,
    (u8 *)&lbl_1_data_45E30,
    (u8 *)&lbl_1_data_45E30,
    (u8 *)&lbl_1_data_45E30,
    (u8 *)&lbl_1_data_45E30,
    (u8 *)&lbl_1_data_45E30,
    (u8 *)&lbl_1_data_45E4C,
    (u8 *)&lbl_1_data_45E70,
    (u8 *)&lbl_1_data_45E70,
    (u8 *)&lbl_1_data_45E70,
    (u8 *)&lbl_1_data_45E70,
    (u8 *)&lbl_1_data_45E70,
    (u8 *)&lbl_1_data_45E8C,
    (u8 *)&lbl_1_data_45EB8,
    (u8 *)&lbl_1_data_45EB8,
    (u8 *)&lbl_1_data_45EB8,
    (u8 *)&lbl_1_data_45EB8,
    (u8 *)&lbl_1_data_45EB8,
    (u8 *)&lbl_1_data_45ED4,
    (u8 *)&lbl_1_data_45EFC,
    (u8 *)&lbl_1_data_45EFC,
    (u8 *)&lbl_1_data_45EFC,
    (u8 *)&lbl_1_data_45EFC,
    (u8 *)&lbl_1_data_45EFC,
    (u8 *)&lbl_1_data_45F14,
    (u8 *)&lbl_1_data_45F38,
    (u8 *)&lbl_1_data_45F38,
    (u8 *)&lbl_1_data_45F38,
    (u8 *)&lbl_1_data_45F38,
    (u8 *)&lbl_1_data_45F38,
    (u8 *)&lbl_1_data_45F54,
    (u8 *)&lbl_1_data_45F7C,
    (u8 *)&lbl_1_data_45F7C,
    (u8 *)&lbl_1_data_45F7C,
    (u8 *)&lbl_1_data_45F7C,
    (u8 *)&lbl_1_data_45F7C,
    (u8 *)&lbl_1_data_45F88,
    (u8 *)&lbl_1_data_45F94,
    (u8 *)&lbl_1_data_45F94,
    (u8 *)&lbl_1_data_45F94,
    (u8 *)&lbl_1_data_45F94,
    (u8 *)&lbl_1_data_45F94,
    (u8 *)&lbl_1_data_45FA8,
    (u8 *)&lbl_1_data_45FC0,
    (u8 *)&lbl_1_data_45FC0,
    (u8 *)&lbl_1_data_45FC0,
    (u8 *)&lbl_1_data_45FC0,
    (u8 *)&lbl_1_data_45FC0,
    (u8 *)&lbl_1_data_45FD0,
    (u8 *)&lbl_1_data_45FE0,
    (u8 *)&lbl_1_data_45FE0,
    (u8 *)&lbl_1_data_45FE0,
    (u8 *)&lbl_1_data_45FE0,
    (u8 *)&lbl_1_data_45FE0,
    (u8 *)&lbl_1_data_45FEC,
    (u8 *)&lbl_1_data_45FFC,
    (u8 *)&lbl_1_data_45FFC,
    (u8 *)&lbl_1_data_45FFC,
    (u8 *)&lbl_1_data_45FFC,
    (u8 *)&lbl_1_data_45FFC,
    (u8 *)&lbl_1_data_46008,
    (u8 *)&lbl_1_data_46014,
    (u8 *)&lbl_1_data_46014,
    (u8 *)&lbl_1_data_46014,
    (u8 *)&lbl_1_data_46014,
    (u8 *)&lbl_1_data_46014,
    (u8 *)&lbl_1_data_46024,
    (u8 *)&lbl_1_data_46034,
    (u8 *)&lbl_1_data_46034,
    (u8 *)&lbl_1_data_46034,
    (u8 *)&lbl_1_data_46034,
    (u8 *)&lbl_1_data_46034,
    (u8 *)&lbl_1_data_46048,
    (u8 *)&lbl_1_data_46060,
    (u8 *)&lbl_1_data_46060,
    (u8 *)&lbl_1_data_46060,
    (u8 *)&lbl_1_data_46060,
    (u8 *)&lbl_1_data_46060,
    (u8 *)&lbl_1_data_46070,
    (u8 *)&lbl_1_data_46080,
    (u8 *)&lbl_1_data_46080,
    (u8 *)&lbl_1_data_46080,
    (u8 *)&lbl_1_data_46080,
    (u8 *)&lbl_1_data_46080,
    (u8 *)&lbl_1_data_46090,
    (u8 *)&lbl_1_data_460A0,
    (u8 *)&lbl_1_data_460A0,
    (u8 *)&lbl_1_data_460A0,
    (u8 *)&lbl_1_data_460A0,
    (u8 *)&lbl_1_data_460A0,
    (u8 *)&lbl_1_data_460B0,
    (u8 *)&lbl_1_data_460C8,
    (u8 *)&lbl_1_data_460C8,
    (u8 *)&lbl_1_data_460C8,
    (u8 *)&lbl_1_data_460C8,
    (u8 *)&lbl_1_data_460C8,
    (u8 *)&lbl_1_data_460DC,
    (u8 *)&lbl_1_data_460F4,
    (u8 *)&lbl_1_data_460F4,
    (u8 *)&lbl_1_data_460F4,
    (u8 *)&lbl_1_data_460F4,
    (u8 *)&lbl_1_data_460F4,
    (u8 *)&lbl_1_data_46100,
    (u8 *)&lbl_1_data_4610C,
    (u8 *)&lbl_1_data_4610C,
    (u8 *)&lbl_1_data_4610C,
    (u8 *)&lbl_1_data_4610C,
    (u8 *)&lbl_1_data_4610C,
    (u8 *)&lbl_1_data_4611C,
    (u8 *)&lbl_1_data_4612C,
    (u8 *)&lbl_1_data_4612C,
    (u8 *)&lbl_1_data_4612C,
    (u8 *)&lbl_1_data_4612C,
    (u8 *)&lbl_1_data_4612C,
    (u8 *)&lbl_1_data_46140,
    (u8 *)&lbl_1_data_46154,
    (u8 *)&lbl_1_data_46154,
    (u8 *)&lbl_1_data_46154,
    (u8 *)&lbl_1_data_46154,
    (u8 *)&lbl_1_data_46154,
    (u8 *)&lbl_1_data_46164,
    (u8 *)&lbl_1_data_46178,
    (u8 *)&lbl_1_data_46178,
    (u8 *)&lbl_1_data_46178,
    (u8 *)&lbl_1_data_46178,
    (u8 *)&lbl_1_data_46178,
    (u8 *)&lbl_1_data_46188,
    (u8 *)&lbl_1_data_46198,
    (u8 *)&lbl_1_data_46198,
    (u8 *)&lbl_1_data_46198,
    (u8 *)&lbl_1_data_46198,
    (u8 *)&lbl_1_data_46198,
    (u8 *)&lbl_1_data_461A4,
    (u8 *)&lbl_1_data_461B4,
    (u8 *)&lbl_1_data_461B4,
    (u8 *)&lbl_1_data_461B4,
    (u8 *)&lbl_1_data_461B4,
    (u8 *)&lbl_1_data_461B4,
    (u8 *)&lbl_1_data_461C0,
    (u8 *)&lbl_1_data_461CC,
    (u8 *)&lbl_1_data_461CC,
    (u8 *)&lbl_1_data_461CC,
    (u8 *)&lbl_1_data_461CC,
    (u8 *)&lbl_1_data_461CC,
    (u8 *)&lbl_1_data_461DC,
    (u8 *)&lbl_1_data_461EC,
    (u8 *)&lbl_1_data_461EC,
    (u8 *)&lbl_1_data_461EC,
    (u8 *)&lbl_1_data_461EC,
    (u8 *)&lbl_1_data_461EC,
    (u8 *)&lbl_1_data_461F8,
    (u8 *)&lbl_1_data_46204,
    (u8 *)&lbl_1_data_46204,
    (u8 *)&lbl_1_data_46204,
    (u8 *)&lbl_1_data_46204,
    (u8 *)&lbl_1_data_46204,
    (u8 *)&lbl_1_data_46214,
    (u8 *)&lbl_1_data_46228,
    (u8 *)&lbl_1_data_46228,
    (u8 *)&lbl_1_data_46228,
    (u8 *)&lbl_1_data_46228,
    (u8 *)&lbl_1_data_46228,
    (u8 *)&lbl_1_data_46234,
    (u8 *)&lbl_1_data_46244,
    (u8 *)&lbl_1_data_46244,
    (u8 *)&lbl_1_data_46244,
    (u8 *)&lbl_1_data_46244,
    (u8 *)&lbl_1_data_46244,
    (u8 *)&lbl_1_data_46250,
    (u8 *)&lbl_1_data_46260,
    (u8 *)&lbl_1_data_46260,
    (u8 *)&lbl_1_data_46260,
    (u8 *)&lbl_1_data_46260,
    (u8 *)&lbl_1_data_46260,
    (u8 *)&lbl_1_data_46270,
    (u8 *)&lbl_1_data_46280,
    (u8 *)&lbl_1_data_46280,
    (u8 *)&lbl_1_data_46280,
    (u8 *)&lbl_1_data_46280,
    (u8 *)&lbl_1_data_46280,
    (u8 *)&lbl_1_data_46290,
    (u8 *)&lbl_1_data_462B8,
    (u8 *)&lbl_1_data_462B8,
    (u8 *)&lbl_1_data_462B8,
    (u8 *)&lbl_1_data_462B8,
    (u8 *)&lbl_1_data_462B8,
    (u8 *)&lbl_1_data_462B8,
    (u8 *)&lbl_1_data_462BC,
    (u8 *)&lbl_1_data_462BC,
    (u8 *)&lbl_1_data_462BC,
    (u8 *)&lbl_1_data_462BC,
    (u8 *)&lbl_1_data_462BC,
    (u8 *)&lbl_1_data_462BC,
    (u8 *)&lbl_1_data_462C0,
    (u8 *)&lbl_1_data_462C0,
    (u8 *)&lbl_1_data_462C0,
    (u8 *)&lbl_1_data_462C0,
    (u8 *)&lbl_1_data_462C0,
    (u8 *)&lbl_1_data_462C0,
    (u8 *)&lbl_1_data_462C4,
    (u8 *)&lbl_1_data_462C4,
    (u8 *)&lbl_1_data_462C4,
    (u8 *)&lbl_1_data_462C4,
    (u8 *)&lbl_1_data_462C4,
    (u8 *)&lbl_1_data_462C4,
    (u8 *)&lbl_1_data_462C8,
    (u8 *)&lbl_1_data_462C8,
    (u8 *)&lbl_1_data_462C8,
    (u8 *)&lbl_1_data_462C8,
    (u8 *)&lbl_1_data_462C8,
    (u8 *)&lbl_1_data_462C8,
    (u8 *)&lbl_1_data_45230,
    (u8 *)&lbl_1_data_45230,
    (u8 *)&lbl_1_data_45230,
    (u8 *)&lbl_1_data_45230,
    (u8 *)&lbl_1_data_45230,
    (u8 *)&lbl_1_data_45230,
    (u8 *)&lbl_1_data_462CC,
    (u8 *)&lbl_1_data_462CC,
    (u8 *)&lbl_1_data_462CC,
    (u8 *)&lbl_1_data_462CC,
    (u8 *)&lbl_1_data_462CC,
    (u8 *)&lbl_1_data_462CC,
    (u8 *)&lbl_1_data_462D0,
    (u8 *)&lbl_1_data_462D0,
    (u8 *)&lbl_1_data_462D0,
    (u8 *)&lbl_1_data_462D0,
    (u8 *)&lbl_1_data_462D0,
    (u8 *)&lbl_1_data_462D0,
    (u8 *)&lbl_1_data_462D4,
    (u8 *)&lbl_1_data_462D4,
    (u8 *)&lbl_1_data_462D4,
    (u8 *)&lbl_1_data_462D4,
    (u8 *)&lbl_1_data_462D4,
    (u8 *)&lbl_1_data_462D4,
    (u8 *)&lbl_1_data_462D8,
    (u8 *)&lbl_1_data_462D8,
    (u8 *)&lbl_1_data_462D8,
    (u8 *)&lbl_1_data_462D8,
    (u8 *)&lbl_1_data_462D8,
    (u8 *)&lbl_1_data_462D8
};
#pragma explicit_zero_data reset


#pragma explicit_zero_data on
__declspec(section ".rodata") const Data_lbl_1_rodata_B794 lbl_1_rodata_B794 __attribute__((aligned(4))) = {
    (u8 *)&lbl_1_data_462B8,
    (u8 *)&lbl_1_data_462B8,
    (u8 *)&lbl_1_data_462B8,
    (u8 *)&lbl_1_data_462B8,
    (u8 *)&lbl_1_data_462B8,
    (u8 *)&lbl_1_data_462B8,
    (u8 *)&lbl_1_data_462BC,
    (u8 *)&lbl_1_data_462BC,
    (u8 *)&lbl_1_data_462BC,
    (u8 *)&lbl_1_data_462BC,
    (u8 *)&lbl_1_data_462BC,
    (u8 *)&lbl_1_data_462BC,
    (u8 *)&lbl_1_data_462C0,
    (u8 *)&lbl_1_data_462C0,
    (u8 *)&lbl_1_data_462C0,
    (u8 *)&lbl_1_data_462C0,
    (u8 *)&lbl_1_data_462C0,
    (u8 *)&lbl_1_data_462C0,
    (u8 *)&lbl_1_data_462C4,
    (u8 *)&lbl_1_data_462C4,
    (u8 *)&lbl_1_data_462C4,
    (u8 *)&lbl_1_data_462C4,
    (u8 *)&lbl_1_data_462C4,
    (u8 *)&lbl_1_data_462C4,
    (u8 *)&lbl_1_data_462C8,
    (u8 *)&lbl_1_data_462C8,
    (u8 *)&lbl_1_data_462C8,
    (u8 *)&lbl_1_data_462C8,
    (u8 *)&lbl_1_data_462C8,
    (u8 *)&lbl_1_data_462C8,
    (u8 *)&lbl_1_data_45230,
    (u8 *)&lbl_1_data_45230,
    (u8 *)&lbl_1_data_45230,
    (u8 *)&lbl_1_data_45230,
    (u8 *)&lbl_1_data_45230,
    (u8 *)&lbl_1_data_45230,
    (u8 *)&lbl_1_data_462CC,
    (u8 *)&lbl_1_data_462CC,
    (u8 *)&lbl_1_data_462CC,
    (u8 *)&lbl_1_data_462CC,
    (u8 *)&lbl_1_data_462CC,
    (u8 *)&lbl_1_data_462CC,
    (u8 *)&lbl_1_data_462D0,
    (u8 *)&lbl_1_data_462D0,
    (u8 *)&lbl_1_data_462D0,
    (u8 *)&lbl_1_data_462D0,
    (u8 *)&lbl_1_data_462D0,
    (u8 *)&lbl_1_data_462D0,
    (u8 *)&lbl_1_data_462D4,
    (u8 *)&lbl_1_data_462D4,
    (u8 *)&lbl_1_data_462D4,
    (u8 *)&lbl_1_data_462D4,
    (u8 *)&lbl_1_data_462D4,
    (u8 *)&lbl_1_data_462D4,
    (u8 *)&lbl_1_data_462D8,
    (u8 *)&lbl_1_data_462D8,
    (u8 *)&lbl_1_data_462D8,
    (u8 *)&lbl_1_data_462D8,
    (u8 *)&lbl_1_data_462D8,
    (u8 *)&lbl_1_data_462D8
};
#pragma explicit_zero_data reset


#if VERSION == VERSION_PAL
extern char part_body_german[];
extern char part_body_french[];
extern char part_body_spanish[];
extern char part_body_italian[];
extern char part_cockpit_german[];
extern char part_cockpit_spanish[];
extern char part_cockpit_italian[];
extern char part_boost_french[];
#endif
#pragma explicit_zero_data on
__declspec(section ".rodata") const Data_lbl_1_rodata_B884 lbl_1_rodata_B884 __attribute__((aligned(4))) = {
#if VERSION == VERSION_PAL /* English, German, French, Spanish, Italian, Japanese */
    (u8 *)&lbl_1_data_46300,
    (u8 *)&part_body_german,
    (u8 *)&part_body_french,
    (u8 *)&part_body_spanish,
    (u8 *)&part_body_italian,
    (u8 *)&lbl_1_data_46308,
    (u8 *)&lbl_1_data_46310,
    (u8 *)&part_cockpit_german,
    (u8 *)&part_cockpit_german,
    (u8 *)&part_cockpit_spanish,
    (u8 *)&part_cockpit_italian,
    (u8 *)&lbl_1_data_46318,
    (u8 *)&lbl_1_data_46328,
    (u8 *)&part_boost_french,
    (u8 *)&lbl_1_data_46328,
    (u8 *)&part_boost_french,
    (u8 *)&part_boost_french,
    (u8 *)&lbl_1_data_46330,
#else
    (u8 *)&lbl_1_data_46300,
    (u8 *)&lbl_1_data_46300,
    (u8 *)&lbl_1_data_46300,
    (u8 *)&lbl_1_data_46300,
    (u8 *)&lbl_1_data_46300,
    (u8 *)&lbl_1_data_46308,
    (u8 *)&lbl_1_data_46310,
    (u8 *)&lbl_1_data_46310,
    (u8 *)&lbl_1_data_46310,
    (u8 *)&lbl_1_data_46310,
    (u8 *)&lbl_1_data_46310,
    (u8 *)&lbl_1_data_46318,
    (u8 *)&lbl_1_data_46328,
    (u8 *)&lbl_1_data_46328,
    (u8 *)&lbl_1_data_46328,
    (u8 *)&lbl_1_data_46328,
    (u8 *)&lbl_1_data_46328,
    (u8 *)&lbl_1_data_46330,
#endif
    0x00000000U
};
#pragma explicit_zero_data reset






























// Keep sampling candidates until one satisfies the required and forbidden flags.
s16 fn_1_14D5CC(s16 arg0, u32 required_mask, u32 forbidden_mask) {
    s16 candidate_index;
    s32 random_value;

    do {
        lbl_801A63C0 = lbl_801A63C0 * 0x676a4b6b + 0x33cb;
        random_value = (lbl_801A63C0 >> 16) & 0x7fff;
        candidate_index =
            fn_1_14F090(arg0, (random_value % fn_1_14F01C(arg0)));
        random_value = fn_1_14D6D8(candidate_index);
    } while ((required_mask & random_value) == 0 ||
             (forbidden_mask & fn_1_14D6D8(candidate_index)) != 0);

    return candidate_index;
}

s16 fn_1_14D670(void) {
    u32 value;
    s32 sample;
    s16 result;

    do {
        value = lbl_801A63C0 * 0x676a4b6b + 0x33cb;
        lbl_801A63C0 = value;
        sample = (value >> 16) & 0x7fff;
        result = sample % 30;
    } while (result == 2 || (u16)(result - 4) <= 2);

    return result;
}

typedef struct {
    u32 values[75];
} Table75;

u32 fn_1_14D6D8(s16 index) {
    Table75 values = *(Table75 *)lbl_1_rodata_99D8;

    return values.values[index];
}

typedef struct { char *names[75]; } InitTable;

void fn_1_14D728(PartSelection *source, CarPart *displays) {
    char *data = (char *)lbl_1_data_43E78;
    InitTable table;
    struct { CarPart * value; } current;
    PartSelection * base;
    struct { s16 * value; } index_ptr;
    s16 group;

    table = *(InitTable *)&lbl_1_rodata_9B04;
    base = source;
    index_ptr.value = source->indices;
    current.value = displays;

    for (group = 0; group < 3u; group++) {
        s16 index = *index_ptr.value;
        current.value->index = index;
        if (index != -1) {
            s16 slot;
            s16 pos;
            for (pos = 0; pos < strlen(table.names[index]); pos++) {
                u8 *p = (u8 *)table.names[index];
                u8 c = p[pos];
                p[pos] = c == -1 ? -1 : __lower_map[c];
            }
            for (slot = 0; slot < 4; slot++) {
                if (current.value->unk_344[slot] == 0 && (base->lod_mask & (1 << slot)) != 0) {
                    char buffer[0x20];
                    if (slot == 0)
                        sprintf(buffer, data + 0x1338, table.names[index], slot);
                    else
                        sprintf(buffer, data + 0x1348, table.names[index], slot + 1);
                    current.value->unk_344[slot] = fn_1_12ADA0(buffer, current.value->unk_340);
                    fn_1_8019C(current.value->unk_344[slot]);
                }
            }
            {
                char buffer[0x20];
                sprintf(buffer, data + 0x135c, table.names[index]);
                fn_1_12A7C4(buffer, current.value->data, sizeof(current.value->data));
            }
        }
        index_ptr.value++;
        current.value++;
    }
}

void fn_1_14D8DC(PartSelection *arg0, CarPart *arg1, s16 arg2) {
    u8 *data;
    CarPart *p1;
    PartSelection *p0;
    s16 i;

    data = (u8 *)lbl_1_data_43E78;
    if (lbl_1_bss_6D82C.unk_0 == 0) {
        fn_1_12AB38(data + 0x136c);
        lbl_1_bss_6D82C.unk_0 = (u32)fn_1_D3884(data + 0x1378);
        fn_1_12AB38(data + 0x1388);
    }

    fn_1_12AB38(data + 0x138c);

    p1 = arg1;
    p0 = arg0;
    for (i = 0; i < arg2; i++) {
        fn_1_14D728(p0, p1);
        p1 += 3;
        p0++;
    }

    fn_1_12AB38(data + 0x1388);
}

static inline void init_14D994(PartSelection *e, u32 v, s32 i)
{
    e->lod_mask = v;
    e->indices[0] = i;
    e->indices[1] = i + 25;
    e->indices[2] = i + 50;
}

void fn_1_14D994(CarPart *arg0, u32 arg1, int flag)
{
    PartSelection ents[25];
    PartSelection *p = ents;
    u8 *d = (u8 *)lbl_1_data_43E78;
    struct { s16 value; } j;
    s16 k;
    CarPart *q_else;
    struct { CarPart *ptr; } q;
    struct { PartSelection *ptr; } e;
    s16 i;
    e.ptr = p;
    for (i = 0; i < 25; i++) {
        init_14D994(e.ptr, arg1, i);
        e.ptr++;
    }
    if (flag) {
        if (lbl_1_bss_6D82C.unk_0 == 0) {
            fn_1_12AB38(d + 0x136c);
            lbl_1_bss_6D82C.unk_0 = (u32)fn_1_D3884(d + 0x1378);
            fn_1_12AB38(d + 0x1388);
        }
        fn_1_12AB38(d + 0x138c);
        j.value = 0;
        q.ptr = arg0;
        for (; j.value < 25; j.value++) {
            fn_1_14D728(p, q.ptr);
            q.ptr += 3;
            p++;
        }
        fn_1_12AB38(d + 0x1388);
    } else {
        fn_1_12AB38(d + 0x138c);
        q_else = arg0;
        for (k = 0; k < 25; k++) {
            fn_1_14D728(p, q_else);
            q_else += 3;
            p++;
        }
        fn_1_12AB38(d + 0x1388);
    }
}

void fn_1_14DB48(u32 *state, void *arg1, u32 arg2) {
    u32 flags = *state;

    if ((flags & (1u << 31)) == 0 || (flags & (1u << 30)) == 0) {
        return;
    }

    {
        u8 *base = (u8 *)state + 0x10000;
        PartSelection packet;

        packet.lod_mask = arg2;
        packet.indices[0] = base[0x81a4 - 0x10000];
        packet.indices[1] = base[0x81ac - 0x10000];
        packet.indices[2] = base[0x81b4 - 0x10000];
        fn_1_12AB38(lbl_1_data_45204);
        fn_1_14D728(&packet, arg1);
        fn_1_12AB38(&lbl_1_data_45200);
    }
}

void fn_1_14DBCC(CarPart *arg0) {
    CarPart *base;
    s16 i;
    s16 j;
    CarPart *item;

    base = arg0;
    for (i = 0; (u32)i < 3; i++) {
        item = base;
        for (j = 0; j < 4; j++) {
            if (item->unk_344[j] != 0) {
                fn_800711A8(item->unk_344[j]);
                item->unk_344[j] = 0;
            }
        }
        if (base->unk_340 != 0) {
            fn_80071718(base->unk_340);
            base->unk_340 = 0;
        }
        base++;
    }
}

typedef struct {
    u8 pad_0[0x340];
    void *unk_340;
    void *unk_344;
    u8 pad_348[0x18];
} fn_1_14DC68_StaticDispEntry;

void fn_1_14DC68(fn_1_14DC68_StaticDispEntry *arg0, s16 arg1) {
    struct { s16 value; } k;
    s16 j;
    fn_1_14DC68_StaticDispEntry *cursor;
    fn_1_14DC68_StaticDispEntry *base;
    fn_1_14DC68_StaticDispEntry *p;
    s16 i;

    if (lbl_1_bss_6D82C.unk_0 != 0) {
        fn_80071718((void *)lbl_1_bss_6D82C.unk_0);
        lbl_1_bss_6D82C.unk_0 = 0;
    }

    p = arg0;

    fn_1_12AB38(lbl_1_data_45204);

    for (i = 0; i < arg1; i++) {
        base = p;
        for (j = 0; j < 3u; j++) {
            cursor = base;
            for (k.value = 0; k.value < 4; k.value++) {
                if (cursor->unk_344 != 0) {
                    fn_800711A8(cursor->unk_344);
                    cursor->unk_344 = 0;
                }
                cursor = (fn_1_14DC68_StaticDispEntry *)((u8 *)cursor + 4);
            }
            if (base->unk_340 != 0) {
                fn_80071718(base->unk_340);
                base->unk_340 = 0;
            }
            base = (fn_1_14DC68_StaticDispEntry *)((u8 *)base + 0x360);
        }
        p = (fn_1_14DC68_StaticDispEntry *)((u8 *)p + 0xa20);
    }

    fn_1_12AB38(&lbl_1_data_45200);
}

static inline u8 *fn_1_14DD68_find(u8 *base) {
    u8 *p;
    u8 *result;
    s16 i;

    result = 0;
    i = 0;
    p = base;

    for (; (u32)i < 3; i++) {
        if (((s16)fn_1_14F344( (s16)((void *)(s16)(*(s16 *)p)))) == 0) {
            result = base + i * 0x360 + 0x23c;
            break;
        }
        p += 0x360;
    }
    return result;
}

void *fn_1_14DD68(void *arg0) {
    return fn_1_14DD68_find(arg0);
}

static inline u8 *fn_1_14DDF4_find(u8 *base) {
    u8 *p;
    u8 *result;
    s16 i;

    result = 0;
    i = 0;
    p = base;

    for (; (u32)i < 3; i++) {
        if (((s16)fn_1_14F344( (s16)((void *)(s16)(*(s16 *)p)))) == 0) {
            result = base + i * 0x360 + 0x228;
            break;
        }
        p += 0x360;
    }
    return result;
}

void *fn_1_14DDF4(void *arg0) {
    return fn_1_14DDF4_find(arg0);
}

void fn_1_14DE80(void *arg0, void **arg1, void **arg2, s16 arg3, f32 alpha) {
    fn_1_14DEC8(arg0, arg1, arg2, arg3, 0, alpha);
}

void fn_1_14DEA4(void *arg0, void **arg1, void **arg2, s16 arg3, f32 alpha) {
    fn_1_14DEC8(arg0, arg1, arg2, arg3, 1, alpha);
}

static inline void *find(void *base, int off) {
s16 *entry = base;
void *r = 0;
s16 i;
for (i = 0; (u32)i < 3; i++) {
if (fn_1_14F344(*entry) == 0) {
r = (u8 *)base + i * 0x360 + off;
break;
}
entry = (s16 *)((u8 *)entry + 0x360);
}
return r;
}
static inline void *find2(void *base, int off) {
void *r = 0;
s16 i;
s16 *entry;
i = 0;
entry = base;
for (; (u32)i < 3; i++) {
if (fn_1_14F344(*entry) == 0) {
r = (u8 *)base + i * 0x360 + off;
break;
}
entry = (s16 *)((u8 *)entry + 0x360);
}
return r;
}
void fn_1_14DEC8(void *arg0, void **arg1, void **arg2, s16 arg3, int arg4, f32 arg5) {
s16 *entry;
PartModelSlot *obj;
s16 i;
int same;
void *value;
same = (*(const f32 *)&lbl_1_rodata_9C30) == arg5;
if (!same) {
fn_1_55FF0(arg5);
}
i = 0;
entry = arg0;
obj = (PartModelSlot *)((u8 *)arg0 + (arg3 << 2));
for (; (u32)i < 3; i++) {
if (fn_1_14F344(*entry) == 0) {
value = obj->ref->handle->model;
if (value != 0) {
fn_80072558();
fn_1_151C3C(0, *(s16 *)((u8 *)arg0 + i * 0x360));
if (same || arg4 != 0) {
fn_1_556B8(value);
} else {
fn_1_55210(value);
}
fn_1_151C78();
*arg1 = find(arg0, 0x23c);
*arg2 = find2(arg0, 0x228);
break;
}
}
entry = (s16 *)((u8 *)entry + 0x360);
obj = (PartModelSlot *)((u8 *)obj + 0x360);
}
}

void fn_1_14E054(void *arg0, void *arg1, s16 arg2, f32 alpha) {
    fn_1_14E09C(arg0, arg1, arg2, 0, alpha);
}

void fn_1_14E078(void *arg0, void *arg1, s16 arg2, f32 alpha) {
    fn_1_14E09C(arg0, arg1, arg2, 1, alpha);
}

void fn_1_14E09C(void *arg0, void *arg1, s16 arg2, int arg3, f32 arg4) {
    s16 *entry;
    PartModelSlot *obj;
    s16 i;
    int same;
    void *value;

    same = (*(const f32 *)&lbl_1_rodata_9C30) == arg4;
    if (arg1 != 0) {
        if (!same) {
            fn_1_55FF0(arg4);
        }

        entry = (s16 *)arg0;
        obj = (PartModelSlot *)((u8 *)arg0 + (arg2 << 2));
        for (i = 0; (u32)i < 3; i++) {
            if (fn_1_14F344(*entry) == 1) {
                value = obj->ref->handle->model;
                if (value != 0) {
                    lbl_8006E0A4(arg1);
                    fn_80072558();
                    fn_1_151C3C(1, *entry);
                    if (same || arg3 != 0) {
                        fn_1_556B8(value);
                    } else {
                        fn_1_55210(value);
                    }
                    fn_1_151C78();
                }
            }
            entry = (s16 *)((u8 *)entry + 0x360);
            obj = (PartModelSlot *)((u8 *)obj + 0x360);
        }
    }
}

void fn_1_14E198(void *arg0, void *arg1, s16 arg2, f32 alpha) {
    fn_1_14E1E0(arg0, arg1, arg2, 0, alpha);
}

void fn_1_14E1BC(void *arg0, void *arg1, s16 arg2, f32 alpha) {
    fn_1_14E1E0(arg0, arg1, arg2, 1, alpha);
}

void fn_1_14E1E0(void *arg0, void *arg1, s16 arg2, int arg3, f32 arg4) {
    unsigned char *p;
    PartModelSlot *q;
    s16 i;
    int same;
    void *value;

    same = ((*(const f32 *)&lbl_1_rodata_9C30) == arg4);
    if (arg1 != 0) {
        if (same == 0) {
            fn_1_55FF0(arg4);
        }

        p = (unsigned char *)arg0;
        q = (PartModelSlot *)(p + arg2 * 4);
        i = 0;
        while ((u32)i < 3) {
            if (fn_1_14F344(*(s16 *)p) == 2) {
                value = q->ref->handle->model;
                if (value != 0) {
                    lbl_8006E0A4(arg1);
                    fn_80072558();
                    fn_1_151C3C(2, *(s16 *)p);
                    if (same != 0 || arg3 != 0) {
                        fn_1_556B8(value);
                    } else {
                        fn_1_55210(value);
                    }
                    fn_1_151C78();
                }
            }
            p += 0x360;
            q = (PartModelSlot *)((unsigned char *)q + 0x360);
            i++;
        }
    }
}

/* fn_1_14DEC8 (the body), inlined with arg4 = 0, its two searches for the record + 0x23C / + 0x228 written out */
static inline void fn_1_14E2DC_body(void *arg0, void **arg1, void **arg2, s16 arg3, f32 arg5) {
    PartModelSlot *obj;
    s16 *entry;
    void *r;
    s16 *p;
    s16 *p1;
    s16 j;
    s16 i;
    void *r1;
    int same;
    void *value;

    same = (*(const f32 *)&lbl_1_rodata_9C30) == arg5;
    if (!same) {
        fn_1_55FF0(arg5);
    }
    entry = arg0;
    obj = (PartModelSlot *)((u8 *)arg0 + (arg3 << 2));
    for (i = 0; (u32)i < 3; i++) {
        if (fn_1_14F344(*entry) == 0) {
            value = obj->ref->handle->model;
            if (value != 0) {
                fn_80072558();
                fn_1_151C3C(0, *(s16 *)((u8 *)arg0 + i * 0x360));
                if (same) {
                    fn_1_556B8(value);
                } else {
                    fn_1_55210(value);
                }
                fn_1_151C78();
                r1 = 0;
                p1 = arg0;
                for (j = 0; (u32)j < 3; j++) {
                    if (fn_1_14F344(*p1) == 0) {
                        r1 = (u8 *)arg0 + j * 0x360 + 0x23C;
                        break;
                    }
                    p1 = (s16 *)((u8 *)p1 + 0x360);
                }
                *arg1 = r1;
                r = 0;
                j = 0;
                p = arg0;
                for (; (u32)j < 3; j++) {
                    if (fn_1_14F344(*p) == 0) {
                        r = (u8 *)arg0 + j * 0x360 + 0x228;
                        break;
                    }
                    p = (s16 *)((u8 *)p + 0x360);
                }
                *arg2 = r;
                break;
            }
        }
        entry = (s16 *)((u8 *)entry + 0x360);
        obj = (PartModelSlot *)((u8 *)obj + 0x360);
    }
}

/* opt_lifetimes off (as fn_1_13A460 and fn_1_13D460 in this file): retail reuses the body loop's registers in the
 * two searches. The cockpit (kind 1) and booster (kind 2) draws of fn_1_14E09C and fn_1_14E1E0 are written out;
 * the booster loop steps slot itself, as retail steps r31 */
#pragma opt_lifetimes off
void fn_1_14E2DC(void *parts, s16 index, f32 alpha) {
    void *cockpit_point = 0;
    void *booster_point = 0;
    s16 *entry;
    PartModelSlot *slot;
    PartModelSlot *obj;
    void *value;
    int same;
    s16 i;

    fn_1_14E2DC_body(parts, &cockpit_point, &booster_point, index, alpha);
    slot = (PartModelSlot *)((u8 *)parts + (index << 2));
    lbl_8006DAEC();
    same = (*(const f32 *)&lbl_1_rodata_9C30) == alpha;
    if (cockpit_point != 0) {
        if (!same) {
            fn_1_55FF0(alpha);
        }
        entry = parts;
        obj = slot;
        for (i = 0; (u32)i < 3; i++) {
            if (fn_1_14F344(*entry) == 1) {
                value = obj->ref->handle->model;
                if (value != 0) {
                    lbl_8006E0A4(cockpit_point);
                    fn_80072558();
                    fn_1_151C3C(1, *entry);
                    if (same) {
                        fn_1_556B8(value);
                    } else {
                        fn_1_55210(value);
                    }
                    fn_1_151C78();
                }
            }
            entry = (s16 *)((u8 *)entry + 0x360);
            obj = (PartModelSlot *)((u8 *)obj + 0x360);
        }
    }
    lbl_8006DBE4();
    same = (*(const f32 *)&lbl_1_rodata_9C30) == alpha;
    if (booster_point != 0) {
        if (!same) {
            fn_1_55FF0(alpha);
        }
        entry = parts;
        for (i = 0; (u32)i < 3; i++) {
            if (fn_1_14F344(*entry) == 2) {
                value = slot->ref->handle->model;
                if (value != 0) {
                    lbl_8006E0A4(booster_point);
                    fn_80072558();
                    fn_1_151C3C(2, *entry);
                    if (same) {
                        fn_1_556B8(value);
                    } else {
                        fn_1_55210(value);
                    }
                    fn_1_151C78();
                }
            }
            entry = (s16 *)((u8 *)entry + 0x360);
            slot = (PartModelSlot *)((u8 *)slot + 0x360);
        }
    }
    lbl_8006DC20();
}
#pragma opt_lifetimes reset





#pragma opt_lifetimes off

/* Returns base + i * 0x360 + off for the first of three entries whose kind is 0. */
static inline void *fn_1_14E5E4_find(void *base, int off) {
    s16 i;
    s16 *entry = base;
    void *r = 0;
    for (i = 0; i < 3; i++) {
        if (fn_1_14F344(*entry) == 0) {
            r = (u8 *)base + i * 0x360 + off;
            break;
        }
        entry = (entry + 0x360);
    }
    return r;
}

static inline void *fn_1_14E5E4_find2(void *base, int off) {
    s16 i;
    s16 *entry;
    void *r = 0;
    i = 0;
    entry = base;
    for (; i < 3; i++) {
        if (fn_1_14F344(*entry) == 0) {
            r = (u8 *)base + i * 0x360 + off;
            break;
        }
        entry = (entry + 0x360);
    }
    return r;
}

/* Same-TU siblings fn_1_14DEC8 / fn_1_14E09C (and its kind-2 twin), inlined here by retail. */
static inline void drawKind0(void *arg0, void **arg1, void **argB, s16 arg3, int arg4, f32 arg5) {
    PartModelSlot *obj;
    s16 *entry;
    s16 i;
    int same;
    void *value;
    void *second;

    second = *argB;
    same = (*(const f32 *)&lbl_1_rodata_9C30) == arg5;
    if (!same) {
        fn_1_55FF0(arg5);
    }

    i = 0;
    entry = arg0;
    obj = (PartModelSlot *)((u8 *)arg0 + (arg3 << 2));
    for (; (u32)i < 3; i++) {
        if (fn_1_14F344(*entry) == 0) {
            value = obj->ref->handle->model;
            if (value != 0) {
                fn_80072558();
                fn_1_151C3C(0, *(s16 *)((u8 *)arg0 + i * 0x360));
                if (same || arg4 != 0) {
                    fn_1_556B8(value);
                } else {
                    fn_1_55210(value);
                }
                fn_1_151C78();
                value = 0;
                second = arg0;
                for (i = 0; (u32)i < 3; i++) {
                    if (fn_1_14F344(*(s16 *)second) == 0) {
                        value = (u8 *)arg0 + i * 0x360 + 0x23c;
                        break;
                    }
                    second = (u8 *)second + 0x360;
                }
                second = 0;
                *arg1 = value;
                i = 0;
                value = arg0;
                for (; (u32)i < 3; i++) {
                    if (fn_1_14F344(*(s16 *)value) == 0) {
                        second = (u8 *)arg0 + i * 0x360 + 0x228;
                        break;
                    }
                    value = (u8 *)value + 0x360;
                }
                break;
            }
        }
        entry = (s16 *)((u8 *)entry + 0x360);
        obj = (PartModelSlot *)((u8 *)obj + 0x360);
    }
    *argB = second;
}

static inline void drawKinds(void *arg0, void *arg1, void *argB, s16 arg2, int arg3, f32 arg4) {
    s16 i;
    void *value;
    PartModelSlot *obj;
    PartModelSlot *obj2;
    s16 *entry;
    int same;

    same = (*(const f32 *)&lbl_1_rodata_9C30) == arg4;
    if (arg1 != 0) {
        if (!same) {
            fn_1_55FF0(arg4);
        }

        entry = arg0;
        obj = (PartModelSlot *)((u8 *)arg0 + (arg2 << 2));
        for (i = 0; (u32)i < 3; i++) {
            if (fn_1_14F344(*entry) == 1) {
                value = obj->ref->handle->model;
                if (value != 0) {
                    lbl_8006E0A4(arg1);
                    fn_80072558();
                    fn_1_151C3C(1, *entry);
                    if (same || arg3 != 0) {
                        fn_1_556B8(value);
                    } else {
                        fn_1_55210(value);
                    }
                    fn_1_151C78();
                }
            }
            entry = (s16 *)((u8 *)entry + 0x360);
            obj = (PartModelSlot *)((u8 *)obj + 0x360);
        }
    }
    lbl_8006DBE4();
    same = (*(const f32 *)&lbl_1_rodata_9C30) == arg4;
    if (argB != 0) {
        if (!same) {
            fn_1_55FF0(arg4);
        }

        entry = arg0;
        obj2 = (PartModelSlot *)((u8 *)arg0 + (arg2 << 2));
        for (i = 0; (u32)i < 3; i++) {
            if (fn_1_14F344(*entry) == 2) {
                value = obj2->ref->handle->model;
                if (value != 0) {
                    lbl_8006E0A4(argB);
                    fn_80072558();
                    fn_1_151C3C(2, *entry);
                    if (same || arg3 != 0) {
                        fn_1_556B8(value);
                    } else {
                        fn_1_55210(value);
                    }
                    fn_1_151C78();
                }
            }
            entry = (s16 *)((u8 *)entry + 0x360);
            obj2 = (PartModelSlot *)((u8 *)obj2 + 0x360);
        }
    }
}

void fn_1_14E5E4(void *arg0, s16 arg1, f32 arg2) {
    void *a;
    void *b;

    a = 0;
    b = 0;
    drawKind0(arg0, &a, &b, arg1, 1, arg2);
    lbl_8006DAEC();
    drawKinds(arg0, a, b, arg1, 1, arg2);
    lbl_8006DC20();
}
#pragma opt_lifetimes reset

typedef struct {
    s16 value;
    s16 sort_key;
} Fn1_14E8A4Entry;

int fn_1_14E8A4(const Fn1_14E8A4Entry *arg0, const Fn1_14E8A4Entry *arg1) {
    if (arg0->sort_key == arg1->sort_key) {
        return arg0->value - arg1->value;
    }
    return arg0->sort_key - arg1->sort_key;
}

typedef struct {
    s16 value;
    u8 pad[8];
    s16 sort_key;
} Fn1_14E8CCEntry;

int fn_1_14E8CC(const Fn1_14E8CCEntry *arg0, const Fn1_14E8CCEntry *arg1) {
    if (arg0->sort_key == arg1->sort_key) {
        return arg0->value - arg1->value;
    }
    return arg0->sort_key - arg1->sort_key;
}

typedef struct {
    s16 value;
    u8 padding[8];
    s16 sort_key;
} Fn1_14E8F4Entry;

int fn_1_14E8F4(const Fn1_14E8F4Entry *arg0, const Fn1_14E8F4Entry *arg1) {
    if (arg0->sort_key == arg1->sort_key) {
        return arg0->value - arg1->value;
    }
    return arg1->sort_key - arg0->sort_key;
}

typedef struct {
    s16 value;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 sort_key;
} Fn1_14E91CEntry;

int fn_1_14E91C(const Fn1_14E91CEntry *arg0, const Fn1_14E91CEntry *arg1) {
    if (arg0->sort_key == arg1->sort_key) {
        return arg0->value - arg1->value;
    }
    return arg0->sort_key - arg1->sort_key;
}

typedef struct {
    s16 value;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 sort_key;
} Fn1_14E944Entry;

int fn_1_14E944(const Fn1_14E944Entry *arg0, const Fn1_14E944Entry *arg1) {
    if (arg0->sort_key == arg1->sort_key) {
        return arg0->value - arg1->value;
    }
    return arg1->sort_key - arg0->sort_key;
}

s32 fn_1_14E96C(const CompareEntry *a, const CompareEntry *b)
{
    if (a->value == b->value) {
        return a->index - b->index;
    }
    return (a->value - b->value);
}




























s32 fn_1_14E9A8(const CompareEntry *a, const CompareEntry *b)
{
    if (a->value == b->value) {
        return a->index - b->index;
    }
    return (b->value - a->value);
}

typedef struct {
    Fn1_14E9E4Entry entries[75];
} Fn1_14E9E4Blob;


void fn_1_14E9E4(s16 arg0, void *arg1) {
    Fn1_14E9E4Blob buf;

    buf = *(Fn1_14E9E4Blob *)lbl_1_rodata_9CDC;
    buf.entries[(s16)arg0].value = ((Fn1_14E9E4Entry *)fn_1_14F608(arg0))->value;
    fn_80008BA8( (void *)((u32)(arg1)), (void *)((u32)(&buf.entries[(s16)arg0])), 16);
}

typedef struct {
    u8 bytes[0x708];
} Fn1_14EA74Blob;


char * fn_1_14EA74(s16 arg0, char *arg1, s16 arg2) {
    char first[0x40];
    u8 second[0x40];
    Fn1_14EA74Blob local;
    const char *data;
    u8 *base;
    s32 index;

    data = (((char *)&lbl_1_data_43E78));
    local = *(const Fn1_14EA74Blob *)&lbl_1_rodata_A18C;
    base = local.bytes;
    index = arg0 * 0x18 + arg2 * 4;
    if ((s16)fn_1_14FE48(*(void **)(base + index), (void *)(data + 0x2428)) < 2) {
        sprintf(arg1, data + 0x242c,
                fn_1_14FDAC(*(void **)(base + index), (void *)(data + 0x2428), 0, first));
    } else {
        if (fn_1_14F344(arg0) == 0) {
            fn_1_14FDAC(*(void **)(base + index), (void *)(data + 0x2428), 0, first);
            fn_1_14FDAC(*(void **)(base + index), (void *)(data + 0x2428), 1, second);
            if (second[0] == 0x2d) {
                sprintf(arg1, data + 0x2430, first, second);
            } else {
                sprintf(arg1, data + 0x2438, first, second);
            }
        }
        sprintf(arg1, data + 0x2438,
                fn_1_14FDAC(*(void **)(base + index), (void *)(data + 0x2428), 0, first),
                fn_1_14FDAC(*(void **)(base + index), (void *)(data + 0x2428), 1, second));
    }
    return arg1;
}

typedef struct {
    void *word[75][6];
} Table1800;

char * fn_1_14EBF8(s16 arg0, char *arg1, s16 arg2) {
    char *data = (char *)lbl_1_data_43E78;
    char buf0[64];
    Table1800 table;
    char buf3[64];

    table = *(Table1800 *)&lbl_1_rodata_A894;

    if (((s16)fn_1_14FE48(table.word[arg0][arg2], data + 0x2428)) < 2) {
        sprintf((char *)arg1, data + 0x242c,
                fn_1_14FDAC(table.word[arg0][arg2], data + 0x2428, 0, buf0));
    } else {
        sprintf((char *)arg1, data + 0x2438,
                fn_1_14FDAC(table.word[arg0][arg2], data + 0x2428, 2, buf0),
                fn_1_14FDAC(table.word[arg0][arg2], data + 0x2428, 3, buf3));
    }
    return (char *)(arg1);
}



























typedef struct {
    u32 values[5];
    u32 unk0;
} Fn1_14ED00Row;

typedef struct {
    Fn1_14ED00Row rows[75];
} Fn1_14ED00Blob;


s32 fn_1_14ED00(s16 arg0, void *arg1, s16 arg2) {
    u8 buffer[64];
    Fn1_14ED00Blob blob = *(const Fn1_14ED00Blob *)&lbl_1_rodata_AF9C;
    s16 type;

    type = fn_1_14FE48( (void *)(blob.rows[(s16)arg0].values[(s16)arg2]), &lbl_1_data_462A0);
    if (type < 2) {
        sprintf(arg1, (const char *)(&lbl_1_data_462A4),
                    fn_1_14FDAC( (void *)(blob.rows[(s16)arg0].values[(s16)arg2]), &lbl_1_data_462A0, 0, buffer));
    } else {
        sprintf(arg1, (const char *)(&lbl_1_data_462A4),
                    fn_1_14FDAC( (void *)(blob.rows[(s16)arg0].values[(s16)arg2]), &lbl_1_data_462A0, 2, buffer));
    }
    return (s32)arg1;
}

#include "rel/main_rel/selection_text.h"
typedef struct {
    u32 word[60];
} Table240;

char lbl_1_data_462B8[3] = "A+";
char lbl_1_data_462BC[2] = "A";
char lbl_1_data_462C0[3] = "B+";
char lbl_1_data_462C4[2] = "B";
char lbl_1_data_462C8[3] = "C+";
char lbl_1_data_462CC[3] = "D+";
char lbl_1_data_462D0[2] = "D";
char lbl_1_data_462D4[3] = "E+";
char lbl_1_data_462D8[2] = "E";

char *fn_1_14EE00(s16 arg0, char *arg1, s16 arg2) {
    u32 table[60];

    *(Table240 *)table = *(Table240 *)&lbl_1_rodata_B794;

    switch (arg0) {
    case 0:
        arg0 = 1;
        break;
    case 2:
        arg0 = 3;
        break;
    case 4:
        arg0 = 5;
        break;
    case 6:
        arg0 = 7;
        break;
    case 8:
        arg0 = 9;
        break;
    default:
        break;
    }

    strcpy( arg1, ((void *)*(u32 *)((u8 *)table + arg0 * 24 + arg2 * 4)));
    return arg1;
}

#include "rel/main_rel/selection_text.h"
typedef struct {
    u32 values[3][6];
} StaticDispTable;

char *fn_1_14EEC4(s16 index, char *obj, s16 subindex) {
    StaticDispTable table;

    table = *(StaticDispTable *)&lbl_1_rodata_B884;
    strcpy( obj, (const char *)(table.values[index][subindex]));
    return obj;
}

#pragma opt_lifetimes off
typedef struct {
    u8 pad[4];
    f32 value;
    u8 tail[8];
} Fn1_14EF40Value;


s16 fn_1_14EF40(s16 arg0, s16 arg1, s16 arg2) {
    Fn1_14EF40Value value;
    s16 accum;

    fn_1_14E9E4(arg0, (Fn1_14EF40Value *)(&value));
    accum = value.value;
    fn_1_14E9E4(arg1, (Fn1_14EF40Value *)(&value));
    accum = (accum + value.value);
    fn_1_14E9E4(arg2, (Fn1_14EF40Value *)(&value));
    return (accum + value.value);
}
#pragma opt_lifetimes reset

// fn_1_14F014: returns a constant.
int fn_1_14F014(void) {
    return 75;
}

typedef struct {
    u8 unk0[2];
    s16 value;
    u8 unk4[12];
} fn_1_14F01C_Entry;

typedef struct {
    fn_1_14F01C_Entry entries[75];
} fn_1_14F01C_Table;

// Count entries in the static display table whose value matches the argument.
s16 fn_1_14F01C(s16 value) {
    fn_1_14F01C_Table table;
    s16 count;
    s16 i;

    table = *(fn_1_14F01C_Table *)lbl_1_rodata_B8D8;
    i = 0;
    count = 0;
    while (i < 75) {
        if (table.entries[i].value == value) {
            count++;
        }
        i++;
    }
    return count;
}

typedef struct {
    u8 unk0[2];
    s16 value;
    u8 unk4[12];
} fn_1_14F090_Entry;

typedef struct {
    fn_1_14F090_Entry entries[75];
} fn_1_14F090_Table;

// Finds the index of the requested occurrence of a value in the static table.
s16 fn_1_14F090(s16 value, s16 occurrence) {
    fn_1_14F090_Table table;
    s16 i;
    s16 count;

    table = *(fn_1_14F090_Table *)lbl_1_rodata_BD88;
    i = 0;
    count = 0;
    while (i < 75) {
        if (table.entries[i].value == value) {
            if (count == occurrence) {
                return i;
            }
            count++;
        }
        i++;
    }
    return -1;
}

// Returns the index of the first table entry matching the requested value.
s16 fn_1_14F118(s16 value, s16 table) {
    s16 index;

    for (index = 0; index < fn_1_14F01C(table); index++) {
        if (fn_1_14F090(table, index) == value) {
            return index;
        }
    }
    return -1;
}



























typedef struct {
    u32 values[75];
} FlagTable;

// Returns the ordinal among enabled entries for the requested value, or -1 if absent.
s16 fn_1_14F19C(s16 wanted, s16 arg, u32 mask) {
    FlagTable table;
    s16 entry_index;
    s16 enabled_ordinal;

    entry_index = 0;
    enabled_ordinal = 0;
    for (; entry_index < fn_1_14F01C(arg); entry_index++) {
        s16 value;

        value = fn_1_14F090(arg, entry_index);
        table = *(FlagTable *)lbl_1_rodata_99D8;
        if (mask & table.values[value]) {
            if (value == wanted) {
                return enabled_ordinal;
            }
            enabled_ordinal++;
        }
    }
    return -1;
}


typedef struct {
    u32 values[75];
} MaskTable;

s16 fn_1_14F270(s16 wanted, s16 arg, u32 mask) {
    MaskTable table;
    const MaskTable *source;
    s16 i;
    s16 count;
    s16 index;

    source = (const MaskTable *)lbl_1_rodata_99D8;
    i = 0;
    count = 0;
    for (; i < fn_1_14F01C(arg); i++) {
        index = fn_1_14F090(arg, i);
        table = *source;
        if (mask & table.values[index]) {
            if (count == wanted) {
                return index;
            }
            count++;
        }
    }
    return -1;
}



























typedef struct {
    u8 unk0[2];
    s16 value;
    u8 unk4[12];
} fn_1_14F344_Entry;

typedef struct {
    fn_1_14F344_Entry entries[75];
} fn_1_14F344_Table;

s16 fn_1_14F344(s16 index) {
    fn_1_14F344_Table table;

    table = *(fn_1_14F344_Table *)lbl_1_rodata_C6E8;
    return table.entries[index].value;
}

typedef struct {
    u8 unk0[2];
    s16 unk2;
    u8 unk4[6];
    u32 flags;
    s16 value;
} fn_1_14F38C_StaticDisp;


static inline s16 find_index(s16 value, s16 table) {
    s16 index;

    for (index = 0; index < fn_1_14F01C(table); index++) {
        if (value == fn_1_14F090(table, index)) {
            return index;
        }
    }
    return -1;
}

void fn_1_14F38C(fn_1_14F38C_StaticDisp *disp, u8 *table) {
    s16 j;
    s16 value;
    u8 *p;
    u8 *cur;
    s16 i;

    if (disp->unk2 > 0x28) {
        p = table;
        cur = (u8 *)disp;
        for (i = 0; i < 3u; i++) {
            *(s16 *)(cur + 0x10) = p[0x81a4];
            value = *(s16 *)(cur + 0x10);
            j = find_index(value, i);
            if (j == -1) {
                *(s16 *)(cur + 0x10) = fn_1_14F090(i, 0);
            }
            p += 8;
            cur += 2;
        }
        disp->flags |= 0x04000000;
    }
}

typedef struct {
    char *entries[75];
} StaticDisplayStrings;

typedef struct {
    u8 unk0[8];
    u32 flags;
} DisplayState;

void fn_1_14F46C(DisplayState *state) {
    StaticDisplayStrings strings;
    char buffer0[32];
    char buffer1[32];
    char buffer2[32];
    char *data;
    s16 entry;
    s16 i;
    s16 j;

    data = (((char *)&lbl_1_data_43E78));
    strings = *(StaticDisplayStrings *)lbl_1_rodata_CB98;

    entry = 0;
    while ((u32)entry < 3) {
        s16 index;
        char *string;
        s16 i;

        index = ((s16 *)state)[entry];
        string = strings.entries[index];
        i = 0;
        while (i < strlen(string)) {
            u8 *p = (u8 *)strings.entries[index];
            int c = p[i];
            if (c == -1) {
                c = -1;
            } else {
                c = __lower_map[c];
            }
            p[i] = c;
            i++;
        }

        sprintf(buffer1, data + VERSION_SELECT(0x24C4, 0x2510, 0x24C4), strings.entries[index]);
        fn_1_465D0(buffer1, 1);

        j = 0;
        while (j < 4) {
            if (state->flags & (1 << j)) {
                if (j == 0) {
                    sprintf(buffer0, data + 0x1338, strings.entries[index]);
                } else {
                    sprintf(buffer0, data + 0x1348, strings.entries[index], j + 1);
                }
                fn_1_465D0(buffer0, 1);
            }
            j++;
        }

        sprintf(buffer2, data + 0x135c, strings.entries[index]);
        fn_1_465D0(buffer2, 1);
        entry++;
    }
}




char lbl_1_data_46300[5] __attribute__((aligned(8))) = "Body";
#if VERSION == VERSION_PAL
char part_body_german[10] = "Panzerung";
char part_body_french[12] = "Carrosserie";
char part_body_spanish[8] = "Armaz\363n";
char part_body_italian[7] = "Scocca";
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46308[8] __attribute__((aligned(8))) = "\203{\203f\203B\000";
#pragma explicit_zero_data reset

char lbl_1_data_46310[8] __attribute__((aligned(8))) = "CockPit";
#if VERSION == VERSION_PAL
char part_cockpit_german[8] = "Cockpit"; /* French too */
char part_cockpit_spanish[7] = "Cabina";
char part_cockpit_italian[10] = "Abitacolo";
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46318[16] __attribute__((aligned(VERSION_SELECT(8, 4, 8)))) = "\203R\203b\203N\203s\203b\203g\000\000\000";
#pragma explicit_zero_data reset

char lbl_1_data_46328[6] __attribute__((aligned(VERSION_SELECT(8, 4, 8)))) = "Boost";
#if VERSION == VERSION_PAL
char part_boost_french[6] = "Turbo"; /* Spanish and Italian too */
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_46330[28] __attribute__((aligned(VERSION_SELECT(8, 4, 8)))) = "\203u\201[\203X\203g\000\000\000\000parts_%s.tpl\000\000\000";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4634C[12] __attribute__((aligned(4))) = "Customize\0\0";
__declspec(section ".data") char lbl_1_data_46358[8] __attribute__((aligned(4))) = "%s %s%s";
__declspec(section ".data") u8 lbl_1_data_46360[VERSION_SELECT(0x68, 0x64, 0x68)] __attribute__((aligned(4))) = {
    0x70U, 0x61U, 0x72U, 0x74U, 0x73U, 0x5FU, 0x25U, 0x73U, 0x5FU, 0x30U, 0x25U, 0x64U, 0x65U, 0x6DU, 0x62U, 0x2EU, 0x67U, 0x6DU, 0x61U, 0x00U, 0x70U, 0x61U, 0x72U, 0x74U, 0x73U, 0x5FU, 0x25U, 0x73U, 0x5FU, 0x65U, 0x6DU, 0x62U, 0x2EU, 0x67U, 0x6DU, 0x61U, 0x00U, 0x00U, 0x00U, 0x00U, 0x50U, 0x5BU, 0x25U, 0x64U, 0x5DU, 0x3AU, 0x20U, 0x25U, 0x73U, 0x20U, 0x2CU, 0x20U, 0x25U, 0x73U, 0x20U, 0x2CU, 0x20U, 0x25U, 0x73U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x50U, 0x5BU, 0x25U, 0x64U, 0x5DU, 0x20U, 0x49U, 0x6EU, 0x76U, 0x61U, 0x6CU, 0x69U, 0x64U, 0x20U, 0x2EU, 0x2EU, 0x2EU, 0x0AU, 0x00U, 0x00U, 0x25U, 0x33U, 0x64U, 0x20U, 0x00U, 0x00U, 0x00U, 0x00U, 0x25U, 0x33U, 0x64U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U
#if VERSION != VERSION_PAL
    , 0x00U, 0x00U, 0x00U, 0x00U
#endif
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".rodata") const u8 lbl_1_rodata_B8D8[1200] __attribute__((aligned(8))) = {
    0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x04U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x06U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x08U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0BU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0CU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0DU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0EU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0FU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x10U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x11U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x12U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x13U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x14U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x15U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x16U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x17U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x18U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x19U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x1AU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x1BU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x1CU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x1DU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x1EU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x1FU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x20U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x21U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x22U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x23U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x24U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x25U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x26U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x27U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x28U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x29U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x2AU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x2BU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x2CU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x2DU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x2EU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x2FU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x30U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x31U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x32U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x09U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x33U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x1AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x34U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x35U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x36U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x18U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x37U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x38U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x39U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3AU, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3BU, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x0BU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3CU, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x1BU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3DU, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x10U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3EU, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3FU, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x13U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x40U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x1AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x41U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x0BU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x42U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x19U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x43U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x44U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x1BU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x45U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x11U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x12U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x47U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x08U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x48U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x12U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x49U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x4AU, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U
};
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".rodata") const u8 lbl_1_rodata_BD88[2400] __attribute__((aligned(8))) = {
    0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x04U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x06U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x08U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0BU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0CU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0DU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0EU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0FU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x10U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x11U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x12U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x13U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x14U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x15U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x16U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x17U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x18U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x19U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x1AU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x1BU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x1CU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x1DU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x1EU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x1FU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x20U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x21U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x22U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x23U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x24U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x25U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x26U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x27U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x28U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x29U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x2AU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x2BU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x2CU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x2DU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x2EU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x2FU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x30U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x31U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x32U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x09U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x33U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x1AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x34U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x35U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x36U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x18U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x37U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x38U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x39U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3AU, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3BU, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x0BU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3CU, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x1BU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3DU, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x10U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3EU, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3FU, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x13U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x40U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x1AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x41U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x0BU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x42U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x19U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x43U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x44U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x1BU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x45U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x11U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x12U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x47U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x08U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x48U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x12U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x49U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x4AU, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x04U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x06U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x08U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0BU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0CU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0DU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0EU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0FU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x10U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x11U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x12U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x13U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x14U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x15U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x16U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x17U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x18U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x19U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x1AU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x1BU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x1CU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x1DU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x1EU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x1FU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x20U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x21U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x22U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x23U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x24U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x25U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x26U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x27U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x28U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x29U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x2AU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x2BU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x2CU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x2DU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x2EU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x2FU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x30U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x31U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x32U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x09U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x33U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x1AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x34U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x35U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x36U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x18U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x37U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x38U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x39U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3AU, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3BU, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x0BU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3CU, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x1BU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3DU, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x10U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3EU, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3FU, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x13U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x40U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x1AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x41U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x0BU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x42U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x19U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x43U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x44U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x1BU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x45U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x11U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x12U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x47U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x08U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x48U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x12U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x49U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x4AU, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U
};
#pragma explicit_zero_data reset



#pragma explicit_zero_data on
__declspec(section ".rodata") const u8 lbl_1_rodata_C6E8[1200] __attribute__((aligned(8))) = {
    0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x04U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x06U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x08U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0BU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0CU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0DU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0EU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x0FU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x10U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x11U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x12U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x13U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x14U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x15U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x16U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x17U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x18U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x19U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x1AU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x1BU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x1CU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x1DU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x1EU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x1FU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x20U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x21U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x22U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x23U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x24U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x25U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x26U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x27U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x28U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x29U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x2AU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x2BU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x2CU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x2DU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x2EU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x2FU, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x30U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x31U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x32U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x09U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x33U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x1AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x34U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x35U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x09U, 0x00U, 0x01U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x36U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x18U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x37U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x38U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x39U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3AU, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x0AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3BU, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x0BU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3CU, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x1BU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3DU, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x10U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3EU, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x3FU, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x13U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x40U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x1AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x41U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x0BU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x42U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x19U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x43U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x44U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x1BU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x45U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x11U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x46U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x12U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x47U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x08U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x48U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x12U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x49U, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x07U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x4AU, 0x00U, 0x02U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x01U, 0x00U, 0x03U, 0x00U, 0x00U, 0x00U, 0x00U
};
#pragma explicit_zero_data reset


#pragma explicit_zero_data on
__declspec(section ".rodata") const u8 *const lbl_1_rodata_CB98[75] __attribute__((aligned(8))) = {
    (u8 *)&lbl_1_data_44F58,
    (u8 *)&lbl_1_data_44F60,
    (u8 *)&lbl_1_data_44F68,
    (u8 *)&lbl_1_data_44F70,
    (u8 *)&lbl_1_data_44F78,
    (u8 *)&lbl_1_data_44F80,
    (u8 *)&lbl_1_data_44F88,
    (u8 *)&lbl_1_data_44F90,
    (u8 *)&lbl_1_data_44F98,
    (u8 *)&lbl_1_data_44FA0,
    (u8 *)&lbl_1_data_44FA8,
    (u8 *)&lbl_1_data_44FB0,
    (u8 *)&lbl_1_data_44FB8,
    (u8 *)&lbl_1_data_44FC0,
    (u8 *)&lbl_1_data_44FC8,
    (u8 *)&lbl_1_data_44FD0,
    (u8 *)&lbl_1_data_44FD8,
    (u8 *)&lbl_1_data_44FE0,
    (u8 *)&lbl_1_data_44FE8,
    (u8 *)&lbl_1_data_44FF0,
    (u8 *)&lbl_1_data_44FF8,
    (u8 *)&lbl_1_data_45000,
    (u8 *)&lbl_1_data_45008,
    (u8 *)&lbl_1_data_45010,
    (u8 *)&lbl_1_data_45018,
    (u8 *)&lbl_1_data_45020,
    (u8 *)&lbl_1_data_45028,
    (u8 *)&lbl_1_data_45030,
    (u8 *)&lbl_1_data_45038,
    (u8 *)&lbl_1_data_45040,
    (u8 *)&lbl_1_data_45048,
    (u8 *)&lbl_1_data_45050,
    (u8 *)&lbl_1_data_45058,
    (u8 *)&lbl_1_data_45060,
    (u8 *)&lbl_1_data_45068,
    (u8 *)&lbl_1_data_45070,
    (u8 *)&lbl_1_data_45078,
    (u8 *)&lbl_1_data_45080,
    (u8 *)&lbl_1_data_45088,
    (u8 *)&lbl_1_data_45090,
    (u8 *)&lbl_1_data_45098,
    (u8 *)&lbl_1_data_450A0,
    (u8 *)&lbl_1_data_450A8,
    (u8 *)&lbl_1_data_450B0,
    (u8 *)&lbl_1_data_450B8,
    (u8 *)&lbl_1_data_450C0,
    (u8 *)&lbl_1_data_450C8,
    (u8 *)&lbl_1_data_450D0,
    (u8 *)&lbl_1_data_450D8,
    (u8 *)&lbl_1_data_450E0,
    (u8 *)&lbl_1_data_450E8,
    (u8 *)&lbl_1_data_450F0,
    (u8 *)&lbl_1_data_450F8,
    (u8 *)&lbl_1_data_45100,
    (u8 *)&lbl_1_data_45108,
    (u8 *)&lbl_1_data_45110,
    (u8 *)&lbl_1_data_45118,
    (u8 *)&lbl_1_data_45120,
    (u8 *)&lbl_1_data_45128,
    (u8 *)&lbl_1_data_45130,
    (u8 *)&lbl_1_data_45138,
    (u8 *)&lbl_1_data_45140,
    (u8 *)&lbl_1_data_45148,
    (u8 *)&lbl_1_data_45150,
    (u8 *)&lbl_1_data_45158,
    (u8 *)&lbl_1_data_45160,
    (u8 *)&lbl_1_data_45168,
    (u8 *)&lbl_1_data_45170,
    (u8 *)&lbl_1_data_45178,
    (u8 *)&lbl_1_data_45180,
    (u8 *)&lbl_1_data_45188,
    (u8 *)&lbl_1_data_45190,
    (u8 *)&lbl_1_data_45198,
    (u8 *)&lbl_1_data_451A0,
    (u8 *)&lbl_1_data_451A8
};
#pragma explicit_zero_data reset







typedef struct {
    u32 words[3];
} Blend3;

typedef struct {
    u8 *kind;        /* 0x00: descriptor pointer, byte 3 is the blend key */
    f32 f04;
    f32 f08;
    f32 f0C;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
    f32 f28;
    f32 f2C;
    f32 f30;
    f32 f34;
    f32 f38;
    f32 f3C;
    f32 f40;
    f32 f44;
    u8 b48;
    u8 b49;
    u8 pad4A[2];
    f32 f4C;
    f32 f50;
    Blend3 tail[8];  /* 0x54..0xB4 */
} DispEntry;
extern void *fn_1_36AD0(s16 arg0, u32 arg1);
extern void *fn_1_14F6F8(s16 arg0, s16 arg1, s16 arg2, DispEntry *out);
extern void fn_1_14FD7C(u32 *, u32);
extern s32 fn_1_14FD6C(s32 *arg0, s32 *arg1);
extern u8 *fn_1_14F608(s16 arg0);
extern void fn_80008BA8(void *dst, void *src, u32 size);

// Index of the first table entry matching value, or -1 when absent.
static inline s16 find_ordinal(s16 table, s16 value) {
    s16 index;

    for (index = 0; index < fn_1_14F01C(table); index++) {
        if (fn_1_14F090(table, index) == value) {
            return index;
        }
    }
    return -1;
}

u8 *fn_1_14F608(s16 arg0) {
    u8 *base;
    s16 table;

    table = fn_1_14F344(arg0);

    switch (table) {
    case 0:
        base = (u8 *)0x23801F04; /* fzgx-allow: A2 table base literal matches retail */
        break;
    case 1:
        base = (u8 *)0x23803098; /* fzgx-allow: A2 table base literal matches retail */
        break;
    case 2:
        base = (u8 *)0x2380422C; /* fzgx-allow: A2 table base literal matches retail */
        break;
    default:
        base = (u8 *)0x23801F04; /* fzgx-allow: A2 table base literal matches retail */
        break;
    }

    return base + find_ordinal(table, arg0) * 0xb4;
}




static inline s16 find_ordinal_1_14F6F8(s16 table, s16 value) {
    s16 index;

    for (index = 0; index < fn_1_14F01C(table); index++) {
        if (fn_1_14F090(table, index) == value) {
            return index;
        }
    }
    return -1;
}

static inline s16 ordinal_via_1_14F6F8(s16 table, s16 value) {
    return find_ordinal_1_14F6F8(table, value);
}

static inline u8 *select_entry_1_14F6F8(s16 key) {
    u8 *base;
    s16 table;

    table = fn_1_14F344(key);

    switch (table) {
    case 0:
        base = (u8 *)0x23801F04; /* fzgx-allow: A2 table base literal matches retail */
        break;
    case 1:
        base = (u8 *)0x23803098; /* fzgx-allow: A2 table base literal matches retail */
        break;
    case 2:
        base = (u8 *)0x2380422C; /* fzgx-allow: A2 table base literal matches retail */
        break;
    default:
        base = (u8 *)0x23801F04; /* fzgx-allow: A2 table base literal matches retail */
        break;
    }

    return base + find_ordinal_1_14F6F8(table, key) * 0xb4;
}

// Blends three static display entries into one output record.
void *fn_1_14F6F8(s16 arg0, s16 arg1, s16 arg2, DispEntry *out) {
    DispEntry *x = (DispEntry *)select_entry_1_14F6F8(arg0);
    DispEntry *y = (DispEntry *)select_entry_1_14F6F8(arg1);
    DispEntry *z;
    s16 t3;
    u8 *b3;
    f32 blend;
    s32 i;
    s32 delta;
    f32 rate;

    t3 = fn_1_14F344(arg2);
    switch (t3) {
    case 0:
        b3 = (u8 *)0x23801F04; /* fzgx-allow: A2 table base literal matches retail */
        break;
    case 1:
        b3 = (u8 *)0x23803098; /* fzgx-allow: A2 table base literal matches retail */
        break;
    case 2:
        b3 = (u8 *)0x2380422C; /* fzgx-allow: A2 table base literal matches retail */
        break;
    default:
        b3 = (u8 *)0x23801F04; /* fzgx-allow: A2 table base literal matches retail */
        break;
    }
    z = (DispEntry *)(b3 + ordinal_via_1_14F6F8(t3, arg2) * 0xb4);
    delta = x->kind[3] - y->kind[3];
    rate = delta;
    rate /= 8.0f;

    out->kind = (((u8 *)&lbl_1_data_4634C));
    out->f04 = x->f04 + y->f04 + z->f04;

    blend = out->f04;
    blend -= 1200.0f;
    if (blend > 0.0f) {
        blend *= 0.00022222222469281405f;
    } else {
        blend *= 0.0002142857265425846f;
    }
    blend += *(const f32 *)&lbl_1_rodata_9C30;

    out->f08 = x->f08 + y->f08 + z->f08;
    out->f0C = x->f0C + y->f0C + z->f0C;
    out->f1C = x->f1C + y->f1C + z->f1C;
    out->f18 = x->f18 + y->f18 + z->f18;
    {
        f32 adjust = 0.30000001192092896f * out->f18 * rate;
        out->f18 += adjust;
    }
    out->f20 = x->f20 + y->f20 + z->f20;
    {
        f32 adjust = 0.30000001192092896f * out->f20 * rate;
        out->f20 -= adjust;
    }
    out->f24 = x->f24 + y->f24 + z->f24;
    out->f28 = x->f28 + y->f28 + z->f28;
    out->f2C = x->f2C + y->f2C + z->f2C;
    out->f30 = x->f30 + y->f30 + z->f30;
    out->f34 = (x->f34 + y->f34 + z->f34) * blend;
    out->f38 = x->f38 + y->f38 + z->f38;
    out->f3C = x->f3C + y->f3C + z->f3C;
    out->f40 = x->f40 + y->f40 + z->f40;
    out->f44 = x->f44 * y->f44;
    out->b48 = x->b48 + y->b48 + z->b48;

    {
        f32 scaled = x->f10 * rate;
        out->f10 = x->f10 + scaled;
    }
    {
        f32 scaled = x->f14 * rate;
        out->f14 = x->f14 + scaled;
    }

    out->f4C = y->f4C;
    out->f50 = y->f50;
    out->b49 = x->b49 | y->b49 | z->b49;

    for (i = 0; i < 4; i++) {
        out->tail[i] = x->tail[i];
        out->tail[i + 4] = x->tail[i + 4];
    }

    return out;
}

#pragma explicit_zero_data on
__declspec(section ".rodata") const u8 lbl_1_rodata_CCDC[308] __attribute__((aligned(4))) = {
    0x00U, 0x00U, 0x04U, 0x34U, 0x00U, 0x00U, 0x05U, 0xC9U, 0x00U, 0x00U, 0x06U, 0xACU, 0x00U, 0x00U, 0x08U, 0xC5U, 0x00U, 0x00U, 0x0AU, 0xEDU, 0x00U, 0x00U, 0x0CU, 0x4AU, 0x00U, 0x00U, 0x0CU, 0xD2U, 0x00U, 0x00U, 0x0DU, 0xE4U, 0x00U, 0x00U, 0x0FU, 0x15U, 0x00U, 0x00U, 0x10U, 0xA1U, 0x00U, 0x00U, 0x11U, 0xF6U, 0x00U, 0x00U, 0x15U, 0x00U, 0x00U, 0x00U, 0x18U, 0xC9U, 0x00U, 0x00U, 0x19U, 0x00U, 0x00U, 0x00U, 0x19U, 0x63U, 0x00U, 0x00U, 0x1CU, 0x01U, 0x00U, 0x00U, 0x1CU, 0x23U, 0x00U, 0x00U, 0x1CU, 0xA0U, 0x00U, 0x00U, 0x1EU, 0x75U, 0x00U, 0x00U, 0x22U, 0x77U, 0x00U, 0x00U, 0x25U, 0x44U, 0x00U, 0x00U, 0x25U, 0x8BU, 0x00U, 0x00U, 0x26U, 0x11U, 0x00U, 0x00U, 0x26U, 0xC5U, 0x00U, 0x00U, 0x28U, 0x90U, 0x00U, 0x00U, 0x28U, 0xA0U, 0x00U, 0x00U, 0x28U, 0xCCU, 0x00U, 0x00U, 0x29U, 0x75U, 0x00U, 0x00U, 0x2AU, 0x35U, 0x00U, 0x00U, 0x2AU, 0x90U, 0x00U, 0x00U, 0x2EU, 0xA7U, 0x00U, 0x00U, 0x2EU, 0xF4U, 0x00U, 0x00U, 0x30U, 0x6BU, 0x00U, 0x00U, 0x30U, 0xD1U, 0x00U, 0x00U, 0x31U, 0x22U, 0x00U, 0x00U, 0x31U, 0x31U, 0x00U, 0x00U, 0x31U, 0xA3U, 0x00U, 0x00U, 0x32U, 0x71U, 0x00U, 0x00U, 0x32U, 0xF7U, 0x00U, 0x00U, 0x34U, 0xEAU, 0x00U, 0x00U, 0x35U, 0x09U, 0x00U, 0x00U, 0x35U, 0xC8U, 0x00U, 0x00U, 0x36U, 0x52U, 0x00U, 0x00U, 0x38U, 0x68U, 0x00U, 0x00U, 0x38U, 0xB0U, 0x00U, 0x00U, 0x39U, 0x6BU, 0x00U, 0x00U, 0x3CU, 0xD2U, 0x00U, 0x00U, 0x3DU, 0x43U, 0x00U, 0x00U, 0x3EU, 0xADU, 0x00U, 0x00U, 0x3EU, 0xB0U, 0x00U, 0x00U, 0x3FU, 0x03U, 0x00U, 0x00U, 0x40U, 0x01U, 0x00U, 0x00U, 0x41U, 0x8DU, 0x00U, 0x00U, 0x42U, 0x6DU, 0x00U, 0x00U, 0x44U, 0x23U, 0x00U, 0x00U, 0x45U, 0xA2U, 0x00U, 0x00U, 0x46U, 0xB7U, 0x00U, 0x00U, 0x48U, 0x24U, 0x00U, 0x00U, 0x48U, 0x46U, 0x00U, 0x00U, 0x48U, 0xEEU, 0x00U, 0x00U, 0x49U, 0x2FU, 0x00U, 0x00U, 0x4CU, 0x25U, 0x00U, 0x00U, 0x4DU, 0x10U, 0x00U, 0x00U, 0x4EU, 0x88U, 0x00U, 0x00U, 0x50U, 0x4AU, 0x00U, 0x00U, 0x50U, 0x90U, 0x00U, 0x00U, 0x52U, 0x46U, 0x00U, 0x00U, 0x53U, 0x17U, 0x00U, 0x00U, 0x54U, 0xD2U, 0x00U, 0x00U, 0x55U, 0x4EU, 0x00U, 0x00U, 0x59U, 0xA7U, 0x00U, 0x00U, 0x5AU, 0xECU, 0x00U, 0x00U, 0x5DU, 0x60U, 0x00U, 0x00U, 0x5DU, 0x8FU, 0x00U, 0x00U, 0x5EU, 0x71U, 0x00U, 0x00U, 0x62U, 0x55U, 0x00U, 0x00U, 0x62U, 0xD8U
};
#pragma explicit_zero_data reset


#pragma explicit_zero_data on
__declspec(section ".rodata") const Data_lbl_1_rodata_CE10 lbl_1_rodata_CE10 __attribute__((aligned(8))) = {
    (u8 *)&lbl_1_data_44F58,
    (u8 *)&lbl_1_data_44F60,
    (u8 *)&lbl_1_data_44F68,
    (u8 *)&lbl_1_data_44F70,
    (u8 *)&lbl_1_data_44F78,
    (u8 *)&lbl_1_data_44F80,
    (u8 *)&lbl_1_data_44F88,
    (u8 *)&lbl_1_data_44F90,
    (u8 *)&lbl_1_data_44F98,
    (u8 *)&lbl_1_data_44FA0,
    (u8 *)&lbl_1_data_44FA8,
    (u8 *)&lbl_1_data_44FB0,
    (u8 *)&lbl_1_data_44FB8,
    (u8 *)&lbl_1_data_44FC0,
    (u8 *)&lbl_1_data_44FC8,
    (u8 *)&lbl_1_data_44FD0,
    (u8 *)&lbl_1_data_44FD8,
    (u8 *)&lbl_1_data_44FE0,
    (u8 *)&lbl_1_data_44FE8,
    (u8 *)&lbl_1_data_44FF0,
    (u8 *)&lbl_1_data_44FF8,
    (u8 *)&lbl_1_data_45000,
    (u8 *)&lbl_1_data_45008,
    (u8 *)&lbl_1_data_45010,
    (u8 *)&lbl_1_data_45018,
    (u8 *)&lbl_1_data_45020,
    (u8 *)&lbl_1_data_45028,
    (u8 *)&lbl_1_data_45030,
    (u8 *)&lbl_1_data_45038,
    (u8 *)&lbl_1_data_45040,
    (u8 *)&lbl_1_data_45048,
    (u8 *)&lbl_1_data_45050,
    (u8 *)&lbl_1_data_45058,
    (u8 *)&lbl_1_data_45060,
    (u8 *)&lbl_1_data_45068,
    (u8 *)&lbl_1_data_45070,
    (u8 *)&lbl_1_data_45078,
    (u8 *)&lbl_1_data_45080,
    (u8 *)&lbl_1_data_45088,
    (u8 *)&lbl_1_data_45090,
    (u8 *)&lbl_1_data_45098,
    (u8 *)&lbl_1_data_450A0,
    (u8 *)&lbl_1_data_450A8,
    (u8 *)&lbl_1_data_450B0,
    (u8 *)&lbl_1_data_450B8,
    (u8 *)&lbl_1_data_450C0,
    (u8 *)&lbl_1_data_450C8,
    (u8 *)&lbl_1_data_450D0,
    (u8 *)&lbl_1_data_450D8,
    (u8 *)&lbl_1_data_450E0,
    (u8 *)&lbl_1_data_450E8,
    (u8 *)&lbl_1_data_450F0,
    (u8 *)&lbl_1_data_450F8,
    (u8 *)&lbl_1_data_45100,
    (u8 *)&lbl_1_data_45108,
    (u8 *)&lbl_1_data_45110,
    (u8 *)&lbl_1_data_45118,
    (u8 *)&lbl_1_data_45120,
    (u8 *)&lbl_1_data_45128,
    (u8 *)&lbl_1_data_45130,
    (u8 *)&lbl_1_data_45138,
    (u8 *)&lbl_1_data_45140,
    (u8 *)&lbl_1_data_45148,
    (u8 *)&lbl_1_data_45150,
    (u8 *)&lbl_1_data_45158,
    (u8 *)&lbl_1_data_45160,
    (u8 *)&lbl_1_data_45168,
    (u8 *)&lbl_1_data_45170,
    (u8 *)&lbl_1_data_45178,
    (u8 *)&lbl_1_data_45180,
    (u8 *)&lbl_1_data_45188,
    (u8 *)&lbl_1_data_45190,
    (u8 *)&lbl_1_data_45198,
    (u8 *)&lbl_1_data_451A0,
    (u8 *)&lbl_1_data_451A8,
    0x00000000U
};
#pragma explicit_zero_data reset


void fn_1_14FC80(s16 arg0, u32 arg1) {
    u8 *data;

    data = (u8 *)fn_1_36AD0(arg0, arg1) + arg0 * 0x81C0;
    fn_1_14F6F8((u8)(data[0x81A4]), (u8)(data[0x81AC]), (u8)(data[0x81B4]), (DispEntry *)(u32)(arg1));
}

typedef struct {
    u32 words[77];
} Data;

void fn_1_14FCE4(u32 arg0, s16 arg1) {
    Data data;

    data = *(Data *)lbl_1_rodata_CCDC;
    fn_1_14FD7C(data.words, 77);
    fn_80008BA8( (void *)(u32)(arg0), (void *)((u32)(data.words)), arg1 << 2);
}

s32 fn_1_14FD6C(s32 *arg0, s32 *arg1) {
    return *arg0 - *arg1;
}

extern void fn_1_14FD7C(u32 *data, u32 count);

extern void qsort(void *arg0, u32 arg1, s32 arg2, void *callback);

// Forward a callback and its selector to the dispatch helper.
void fn_1_14FD7C(u32 *arg0, u32 arg1) {
    s16 selector = arg1;
    void (*callback)(void) = (void (*)(void))fn_1_14FD6C;

    qsort(arg0, selector, 4, callback);
}


struct Sig_fn_80071718_fn_80071718_Arg0 {
    u8 pad_0[0xC];
    u32 unk_C;
};

struct Sig_fn_800711A8_fn_800711A8_Entry {
    u8 pad_00[0x24];
    void *field_24;
};

struct Sig_fn_800711A8_fn_800711A8_Arg0 {
    s32 count;
    u8 pad_04[4];
    struct Sig_fn_800711A8_fn_800711A8_Entry **entries;
    u8 pad_0C[4];
    u32 field_10;
    void *field_14;
};
extern int sprintf(char *s, const char *format, ...);
extern char *strcpy(char *dst, const char *src);

extern void fn_1_8019C(void *arg0);
extern u8 __lower_map[];
extern size_t strlen(const char *str);
extern void fn_1_12AB38(void *arg0);
extern void fn_80071718(void *arg0);
extern void fn_800711A8(void *arg0);
extern s32 fn_1_14FE48(void *arg0, void *arg1);
extern void *fn_1_14FDAC(void *arg0, void *arg1, s16 arg2, void *arg3);
extern s32 fn_1_14FD6C(s32 *arg0, s32 *arg1);
extern char *strtok(char *string, const char *delimiters);

void *fn_1_14FDAC(void *arg0, void *arg1, s16 arg2, void *arg3) {
    u8 local[0x40];
    void *value;
    s16 index;
    void *entry;

    strcpy( (char *)(local), arg0);
    value = local;
    index = 0;
    while ((entry = strtok( value, arg1)) != NULL) {
        if (index == arg2) {
            strcpy( arg3, entry);
            return arg3;
        }
        value = 0;
        index++;
    }
    strcpy( arg3, arg0);
    return arg3;
}

s32 fn_1_14FE48(void *arg0, void *arg1) {
    u8 data[64];
    void *value;
    s32 count;

    strcpy( (char *)(data), arg0);
    value = data;
    count = 0;
    while (strtok( value, arg1) != 0) {
        value = 0;
        count += 1;
    }
    return count;
}

typedef s32 (*Sig_fn_8007E96C_fn_8007E96C_Compare)(u32, u32);

extern u8 lbl_1_bss_8E6B0[308];
extern u16 lbl_1_bss_8E7E4[722];
extern char *fn_1_14EBF8(s16, char *, s16);
extern u32 bsearch(const void *, const void *, u32, u32, Sig_fn_8007E96C_fn_8007E96C_Compare);
extern int sprintf(char *, const char *, ...);

typedef struct {
    s16 id;
    u32 key;
    char str[0x40];
} NameCacheEntry;

typedef struct {
    s16 next;
    NameCacheEntry entries[20];
} NameCache;

typedef struct {
    u32 flags[75];
} NameFlags;

/* The TU's string literals are addressed off one data base in retail; keep each
   base + offset address recomputed at its use instead of CSE'd into a register. */
extern u8 fn_1_14E8A4__fzgx_offset_0[];
extern u8 fn_1_14E8CC__fzgx_offset_0[];
extern u8 fn_1_14E8F4__fzgx_offset_0[];
extern u8 fn_1_14E91C__fzgx_offset_0[];
extern u8 fn_1_14E944__fzgx_offset_0[];
extern u8 fn_1_14E96C__fzgx_offset_0[];
extern u8 fn_1_14E9A8__fzgx_offset_0[];
extern u8 fn_1_14EE00__fzgx_offset_64[];
extern u8 fn_1_14EE00__fzgx_offset_6C[];
extern u8 fn_1_14EE00__fzgx_offset_74[];
extern u8 fn_1_14EE00__fzgx_offset_7C[];
extern u8 fn_1_14EE00__fzgx_offset_84[];
extern u8 fn_1_14EE00__fzgx_offset_88[];

char *fn_1_14FEAC(s16 arg0, s16 arg1, s16 arg2, char *out, s16 arg4) {
    s16 i;
    NameCache *cache;
    s16 k;
    char *p0;
    char *p1;
    char *p2;
    u32 code;
    u32 flags;
    s32 n;
    s16 j;
    char *tok;
    char *str;
    char *s2;
    char *s1;
    u32 found;
    s16 idx;
    NameFlags table;
    char part2[2][0x20];
    char part1[2][0x20];
    char part0[2][0x20];
    char name2[0x40];
    char name1[0x40];
    char name0[0x40];
    char tok0[0x40];
    char tok1[0x40];
    char tok2[0x40];
    s32 key;

    code = (arg0 << 10) | ((arg1 - 25) << 5) | (arg2 - 50);
    key = (s16)code;
    
    found = bsearch(&key, lbl_1_bss_8E6B0, 77, 4, (Sig_fn_8007E96C_fn_8007E96C_Compare)fn_1_14FD6C);
    if (found == 0) {
        idx = -1;
    } else {
        idx = ((s32)found - (s32)lbl_1_bss_8E6B0) / 4;
    }
    if (idx != -1) {
        strcpy(out, ((char *(*)[6])lbl_1_data_44818.entries)[idx][arg4]);
        goto done; /* share the final output return with the cache update path */
    }
    cache = (NameCache *)lbl_1_bss_8E7E4;
    for (i = 0; i < 20; i++) {
        if (cache->entries[i].key == code && arg4 == cache->entries[i].id) {
            strcpy(out, cache->entries[i].str);
            return out;
        }
    }
    n = 0;
    table = *(NameFlags *)lbl_1_rodata_99D8;
    flags = table.flags[arg2];
    if (flags & 8) {
        fn_1_14EBF8(arg0, name0, arg4);
    } else {
        fn_1_14EA74(arg0, name0, arg4);
    }
    if (flags & 4) {
        fn_1_14EBF8(arg2, name2, arg4);
    } else {
        fn_1_14EA74(arg2, name2, arg4);
    }
    if (flags & 0x10) {
        fn_1_14EBF8(arg1, name1, arg4);
    } else {
        fn_1_14EA74(arg1, name1, arg4);
    }
    p0 = part0[0];
    p1 = part1[0];
    p2 = part2[0];
    for (k = 0; k < 2; k++) {
        /* take the k-th token of each name, or the whole name if it has fewer */
        strcpy(tok0, name0);
        str = tok0;
        for (j = 0; (tok = strtok(str, (char *)((u8 *)lbl_1_data_462A0))) != NULL; j++) {
            if (j == k) {
                strcpy(p0, tok);
                goto found0; /* token found: skip the whole-name fallback */
            }
            str = NULL;
        }
        strcpy(p0, name0);
found0:
        strcpy(tok1, name1);
        str = tok1;
        for (j = 0; (tok = strtok(str, (char *)((u8 *)lbl_1_data_462A0))) != NULL; j++) {
            if (j == k) {
                strcpy(p1, tok);
                goto found1; /* token found: skip the whole-name fallback */
            }
            str = NULL;
        }
        strcpy(p1, name1);
found1:
        strcpy(tok2, name2);
        str = tok2;
        for (j = 0; (tok = strtok(str, (char *)((u8 *)lbl_1_data_462A0))) != NULL; j++) {
            if (j == k) {
                strcpy(p2, tok);
                goto found2; /* token found: skip the whole-name fallback */
            }
            str = NULL;
        }
        strcpy(p2, name2);
found2:
        p0 += 0x20;
        p1 += 0x20;
        p2 += 0x20;
    }
    s1 = part0[0];
    s2 = part1[1];
    if (flags & 1) {
        s1 = part1[0];
        s2 = part0[1];
    }
    if (flags & 2) {
        n = fn_1_14ED00(arg2, name2, arg4);
    }
    sprintf(out, (char *)((u8 *)lbl_1_data_46358), s1, s2, n);
    strcpy(cache->entries[cache->next].str, out);
    cache->entries[cache->next].key = code;
    cache->entries[cache->next].id = arg4;
    n = cache->next + 1;
    cache->next = (n > 19) ? 0 : ((n < 0) ? 19 : n);
done:
    return out;
}

extern int sprintf(char *s, const char *format, ...);
extern size_t strlen(const char *str);
extern u8 __lower_map[];
extern void fn_1_12AB38(void *arg0);
extern void fn_1_8019C(void *arg0);

struct Entry {
	void *a;
	void *b;
};

struct Group {
	struct Entry e[6];
};

struct Names {
	u8 *p[75];
};


static inline void fn_1_1502BC_load(struct Group *g, s16 v, s16 mask, char *data)
{
	s16 j;
	s16 k;
	struct Names names;
	char buf[64];

	names = *(const struct Names *)&lbl_1_rodata_CE10;

	for (j = 0; j < strlen((const char *)names.p[v]); j++) {
		u8 c = names.p[v][j];

		names.p[v][j] = (c == -1) ? -1 : __lower_map[c];
	}

	for (k = 0; k < 3; k++) {
		if ((mask & (1 << k)) != 0 && g->e[k].a == 0) {
			if (k != 0) {
				sprintf(buf, data + VERSION_SELECT(0x24E8, 0x2534, 0x24E8), names.p[v], k + 1);
			} else {
				sprintf(buf, data + VERSION_SELECT(0x24FC, 0x2548, 0x24FC), names.p[v]);
			}
			g->e[k].b = 0;
			g->e[k].a = fn_1_12ADA0(buf, g->e[k].b);
			fn_1_8019C(g->e[k].a);
		}
	}
}

struct Group *fn_1_1502BC(struct Group *arg0, s16 *arg1, s16 arg2)
{
	char *data = (char *)lbl_1_data_43E78;
	s16 i;

	fn_1_12AB38(data + 5004);

	for (i = 0; i < 3; i++) {
		fn_1_1502BC_load(&arg0[i], arg1[i], arg2, data);
	}

	fn_1_12AB38(data + 5000);
	return arg0;
}

void fn_1_150464(u32 arg0) {
    u32 v2;
    u32 v1;
    s32 v0;
    struct { s32 value; } v3;
    u32 v4;
    u32 v5;
    v0 = 0;
    v1 = arg0;
    while ((s16)v0 < 3) {
    v2 = v1;
    v3.value = 0;
    while ((s16)v3.value < 3) {
    v4 = *(u32 *)(v2);
    if (v4 != 0) {
    fn_800711A8( ((struct Sig_fn_800711A8_fn_800711A8_Arg0 *)v4));
    *(u32 *)((u8 *)v2 + 0) = 0;
    }
    v5 = *(u32 *)((u8 *)v2 + 4);
    if (v5 != 0) {
    fn_80071718( ((struct Sig_fn_80071718_fn_80071718_Arg0 *)v5));
    *(u32 *)((u8 *)v2 + 4) = 0;
    }
    v2 += 8;
    v3.value++;
    }
    v1 += 48;
    v0++;
    }
}
