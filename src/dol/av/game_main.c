/* Game entry: boot, module loading and the variables every module shares. */
#include "types.h"
#include "version.h"
#include "ppc_intrinsics.h"
#if VERSION == VERSION_PAL
#include "dol/av_display.h"
#endif

typedef struct {
    u8 pad[0x34];
    u32 length;
    u8 tail[0x10];
} DVDFileInfo;

typedef struct Module {
    u8 pad[0x34];
    void *(*entry)(void);
} Module;

typedef struct GXColor {
    u8 r, g, b, a;
} GXColor;

#if VERSION == VERSION_JPN
extern u16 OSGetFontEncode(void);
#endif
extern u32 OSGetResetCode(void);
extern u32 DVDInit(void);
extern u32 OSGetProgressiveMode(void);
extern u32 OSInit(void);
extern u32 VIInit(void);
extern void mathutil_init(void);
extern u32 fn_800063AC(void);
extern u32 fn_80006B30(u32);
extern u32 fn_800071B8(void);
extern u32 fn_8006CCC8(void);
extern f32 fn_8006CD40(f32);
extern u32 fn_80070158(u32);
extern u32 fn_80070538(void);
extern u32 fn_80070620(u32);
extern u32 fn_80070774(u32, u32, u32);
extern u32 fn_80070AC0(u32, u32);
extern s32 fn_80006354(DVDFileInfo *, void *, u32, u32);
extern void fn_80006AFC(void);
extern void fn_8006FCB4(void);
extern void fn_8006FF8C(s32);
extern void fn_8007075C(u32);
extern void fn_800721FC(f32, f32, f32, f32);
extern u32 fn_80072BD0(u32);
extern u32 fn_800728A8(s32, s32, s32, s32);
extern u32 GXSetAlphaCompare(u32, u32, u32, u32, u32);
extern u32 GXSetDstAlpha(u32, u32);
extern void fn_80007A44(void);
extern void fn_8006CDFC(GXColor);
extern void fn_8006CE1C(f32);
extern u8 *fn_800702E4(u32);
extern u32 fn_800791A4(void);
extern void OSGetSavedRegion(void *, void *);
extern void *memset(void *, int, u32);
extern void *memcpy(void *, const void *, u32);
extern s32 DVDOpen(char *, DVDFileInfo *);
extern void *OSAllocFromArenaHi(u32, u32);
extern void OSSetStringTable(void *);
extern s32 DVDClose(DVDFileInfo *);
extern u32 PADInit(void);
extern u32 PADSetAnalogMode(u32);
extern u32 fn_8006B188(void);
extern void *OSGetArenaHi(void);
extern void OSSetArenaHi(void *);
extern u32 OSGetTick(void);
extern void OSLink(void *, u32);
extern s32 OSUnlink(void *);
extern u32 fn_800793D4(void *, u32, u32);
s32 fn_80005E0C(void);

void fn_80005660(void);
void fn_80005738(void);
void fn_800057CC(void);
void fn_800057F8(void);
void fn_80005858(void);
u8 fn_800058D8(void);
void fn_8000591C(void);
void fn_80005A08(void);

#if VERSION == VERSION_PAL
typedef struct RenderMode {
    u32 viTVmode;
    u16 fbWidth;
    u16 efbHeight;
    u16 xfbHeight;
    u16 viXOrigin;
    u16 viYOrigin;
    u16 viWidth;
    u16 viHeight;
    u32 xFBmode;
    u8 field_rendering;
    u8 aa;
    u8 sample_pattern[12][2];
    u8 vfilter[7];
} RenderMode;

extern RenderMode GXNtsc480IntDf;
extern RenderMode GXNtsc480Prog;
extern RenderMode GXMpal480IntDf;
extern RenderMode GXPal528IntDf;
extern RenderMode GXEurgb60Hz480IntDf;
extern RenderMode *lbl_801A6CF4;
extern RenderMode lbl_8019E150;

extern u32 OSGetEuRgb60Mode(void);
extern void OSSetEuRgb60Mode(u32);
extern void OSPanic(const char *, int, const char *, ...);
extern s32 VIGetTvFormat(void);
extern void VIConfigure(RenderMode *);
extern void VIFlush(void);
extern void VIWaitForRetrace(void);
extern void GXAdjustForOverscan(RenderMode *, RenderMode *, u16, u16);
extern f32 GXGetYScaleFactor(u16, u16);
extern u32 GXSetDispCopyYScale(f32);
extern void GXCopyDisp(void *, u8);
extern void GXSetViewport(f32, f32, f32, f32, f32, f32);
extern void GXSetCopyFilter(u8, u8 (*)[2], u8, u8 *);
extern void fn_80074188(u32, u32, u32, u32);
extern void fn_8007423C(u32, u32, u32, u32);
extern void fn_800743C4(s32, u32);

void initVideoMode(void);
void adjustFor60Hz(void);
void adjustFor50Hz(void);
#endif

u32 lbl_801A63C0 = 1;

u8 *lbl_801A66CC;
u32 lbl_801A66C8;
u32 lbl_801A66C4;
u32 lbl_801A66C0;
u32 lbl_801A66BC;
u8 lbl_801A66BB;
u8 lbl_801A66BA;
u8 lbl_801A66B9;
u8 lbl_801A66B8;
u32 lbl_801A66B4;
#if VERSION == VERSION_PAL
u32 savedEuRgb60Mode; /* the console's setting, read before the game turns it off */
#endif
u8 lbl_801A66B0[4];
u8 lbl_801A66AC;
u32 lbl_801A66A8;
u32 lbl_801A66A4;
u32 lbl_801A66A0;

void main(int argc, char **argv) {
    u32 reset_code;
    u32 reset_match;
    u32 *base;
    u32 value;

    reset_code = OSGetResetCode();
    reset_match = (u32)PPC_CNTLZW(((u32)1 << 31) - reset_code) >> 5;
    if (reset_match) {
        fn_800057F8();
    }

    value = 0x4C000064;
    base = (u32 *)((u32)0x40000000 << 1);
    base[0x200 / 4] = value;
    base[0x300 / 4] = value;
    base[0x400 / 4] = value;
    base[0x600 / 4] = value;
    base[0x700 / 4] = value;
    base[0xC00 / 4] = value;
    base[0xD00 / 4] = value;
    base[0x1000 / 4] = value;
    base[0x1100 / 4] = value;
    base[0x1200 / 4] = value;
    base[0x1300 / 4] = value;
#if VERSION == VERSION_JPN
    lbl_801A66B4 = OSGetFontEncode() == 0 ? 0 : 5;
#else
    lbl_801A66B4 = 0;
#endif
    fn_80005660();
    fn_8000591C();
}

void fn_80005660(void) {
    u32 reset_code;
    u32 reset_match;
    u32 v1;
    u32 t12, t13;

    OSInit();
    DVDInit();
    fn_80006AFC();
    fn_80006B30((u32)fn_80006354);
    VIInit();
    mathutil_init();
    fn_80070158(1);
    fn_8007075C(1);
    fn_8006FF8C(1);
    fn_80070538();
    fn_800071B8();
    reset_code = OSGetResetCode();
    reset_match = (u32)PPC_CNTLZW(((u32)1 << 31) - reset_code) >> 5;
    if (reset_match && OSGetProgressiveMode() != 0) {
        v1 = 1;
        t12 = fn_80070620(v1);
        v1 = t12;
    } else {
        v1 = 0;
        t13 = fn_80070620(v1);
        v1 = t13;
    }
    fn_80070774(1, 0xC0000, 1);
    fn_8006FCB4();
    fn_8006CCC8();
    fn_8006CD40(480.0f);
    fn_80070AC0(32, 1);
    fn_80005738();
    fn_800057CC();
    fn_800058D8();
    fn_800063AC();
    fn_80005A08();
    fn_80005858();
}

void fn_80005738(void) {
    GXColor color = {0, 0, 0, 0};

    fn_800721FC(55.0f, (4.0f / 3.0f), 0.1f, 90000.0f);
    fn_80072BD0(1);
    fn_800728A8(1, 4, 5, 0);
    GXSetAlphaCompare(4, 0, 0, 4, 0);
    GXSetDstAlpha(0, 0);
    fn_80007A44();
    fn_8006CDFC(color);
    fn_8006CE1C(0.0f);
#if VERSION == VERSION_PAL
    savedEuRgb60Mode = OSGetEuRgb60Mode();
    OSSetEuRgb60Mode(0);
    initVideoMode();
#endif
}

void fn_800057CC(void) {
    lbl_801A66CC = fn_800702E4(3);
    fn_800791A4();
}

void fn_800057F8(void) {
    void *src;
    void *dst;

    OSGetSavedRegion(&src, &dst);
    if (src == 0 || dst == 0) {
        memset(lbl_801A66B0, 0, 4);
    } else {
        memcpy(lbl_801A66B0, src, 4);
    }
}

void fn_80005858(void) {
    struct {
        u8 pad[0x34];
        u32 size;
    } info;
    void *buffer;
    u32 size;

    if (DVDOpen(VERSION_SELECT("fze.str", "fzp.str", "fz.str"), (DVDFileInfo *)&info)) {
        size = (info.size + 0x1f) & ~0x1f;
        buffer = OSAllocFromArenaHi(size, 0x20);
        if (fn_80006354((DVDFileInfo *)&info, buffer, size, 0)) {
            OSSetStringTable(buffer);
        }
        DVDClose((DVDFileInfo *)&info);
    }
}

u8 fn_800058D8(void) {
    u32 v0;
    u32 t0, t1, t2;
    if (lbl_801A66AC == 0) {
        t0 = PADInit();
        v0 = t0;
        v0 = 3;
        t1 = PADSetAnalogMode(v0);
        v0 = t1;
        t2 = fn_8006B188();
        v0 = t2;
        v0 = lbl_801A66AC;
        lbl_801A66AC = (v0 + 1);
    }
    return v0;
}

void fn_8000591C(void) {
    u32 total;
    DVDFileInfo file_info;
    void *module;
    u32 module_size;
    void *arena_hi;
    u32 size;
    void *(*entry)(void);

    arena_hi = OSGetArenaHi();
    module_size = ((OSGetTick() & 0x1Fu) + 1) << 5;
    DVDOpen(VERSION_SELECT("fze.sample.rel", "fzp.sample.rel", "fz.sample.rel"), &file_info);
    size = (file_info.length + 0x1F) & ~0x1Fu;
    total = size + module_size;
    module = OSAllocFromArenaHi(total, 0x20);
    fn_80006354(&file_info, module, size, 0);
    DVDClose(&file_info);
    OSLink(module, 0);
    entry = ((Module *)module)->entry();
    OSUnlink(module);
    fn_800793D4(module, total & 0xFF, 0);
    OSSetArenaHi(arena_hi);
    entry();
}

#if VERSION == VERSION_PAL
void initVideoMode(void) {
    switch (VIGetTvFormat()) {
    case 0:
        lbl_801A6CF4 = OSGetProgressiveMode() ? &GXNtsc480Prog : &GXNtsc480IntDf;
        adjustFor60Hz();
        break;
    case 2:
        lbl_801A6CF4 = &GXMpal480IntDf;
        adjustFor60Hz();
        break;
    case 1:
    case 5:
        if (OSGetEuRgb60Mode() == 1) {
            lbl_801A6CF4 = &GXEurgb60Hz480IntDf;
            adjustFor60Hz();
        } else {
            lbl_801A6CF4 = &GXPal528IntDf;
            adjustFor50Hz();
        }
        break;
    default:
        OSPanic("mainmain.c", 414, "init_system: invalid TV format\n");
        break;
    }

    lbl_801A6CF4 = &lbl_8019E150;
    fn_8007423C(0, 0, lbl_801A6CF4->fbWidth, lbl_801A6CF4->efbHeight);
    fn_800743C4(lbl_801A6CF4->fbWidth, lbl_801A6CF4->xfbHeight);
    GXSetDispCopyYScale(GXGetYScaleFactor(lbl_801A6CF4->efbHeight, lbl_801A6CF4->xfbHeight));
    GXCopyDisp((void *)lbl_801A6D30->frameBuffers[0], 1);
    GXCopyDisp((void *)lbl_801A6D30->frameBuffers[1], 0);
    GXCopyDisp((void *)lbl_801A6D30->frameBuffers[0], 0);
    VIConfigure(lbl_801A6CF4);
    VIWaitForRetrace();
    VIWaitForRetrace();
    VIFlush();
    GXSetViewport(0.0f, 0.0f, lbl_801A6CF4->fbWidth, lbl_801A6CF4->efbHeight, 0.0f, 1.0f);
    fn_80074188(0, 0, lbl_801A6CF4->fbWidth, lbl_801A6CF4->efbHeight);
    GXSetCopyFilter(lbl_801A6CF4->aa, lbl_801A6CF4->sample_pattern, 1, lbl_801A6CF4->vfilter);
}

void adjustFor60Hz(void) {
    GXAdjustForOverscan(lbl_801A6CF4, &lbl_8019E150, 0, 16);
}

void adjustFor50Hz(void) {
    GXAdjustForOverscan(lbl_801A6CF4, &lbl_8019E150, 0, 0);
    lbl_8019E150.efbHeight = 448;
}
#endif
