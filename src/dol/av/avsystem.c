/* AV system: locked-cache blocks, arenas, video mode and GX start-up. */
#include "dolphin/gx/GXStruct.h"
#include "types.h"
#include "dolphin/gx/GXFunc.h"
#include "dolphin/vi.h"
#include "dolphin/os/OSArena.h"
#include "dol/gxutil.h"
#include "dol/gx_tables.h"
#include "dolphin/os/OSCache.h"
#include "dol/mathutil.h"
#include "dolphin/os/OSError.h"
#include "dol/av_display.h"
#include "dolphin/os/OSTime.h"
#include "dol/av_vertex_format.h"
#include "dol/globals.h"

#include "mathutil_data.h"















typedef enum AvSysPixelFmt {
    AVSYS_GX_PF_RGB8_Z24,
    AVSYS_GX_PF_RGBA6_Z24,
    AVSYS_GX_PF_RGB565_Z16,
    AVSYS_GX_PF_Z24,
    AVSYS_GX_PF_Y8,
    AVSYS_GX_PF_U8,
    AVSYS_GX_PF_V8,
    AVSYS_GX_PF_YUV420,
} AvSysPixelFmt;

typedef enum AvSysZFmt16 {
    AVSYS_GX_ZC_LINEAR,
    AVSYS_GX_ZC_NEAR,
    AVSYS_GX_ZC_MID,
    AVSYS_GX_ZC_FAR,
} AvSysZFmt16;


extern void VISetNextFrameBuffer(void *);
extern void *GXInit(void *, u32);
extern u32 GXSetDispCopyYScale(f32);
extern void GXInitFifoBase(void *, void *, u32);
extern void GXInitFifoPtrs(void *, void *, void *);
extern void GXSetDispCopyGamma(u32 gamma);
extern void GXCopyDisp(void* dest, u8 clear);
extern void LCEnable(void);
extern u32 OSGetConsoleSimulatedMemSize(void);
extern u32 OSGetPhysicalMemSize(void);
extern void GXSetDstAlpha(u8 enable, u8 alpha);
extern void fn_80071D30(void);
#ifdef __MWERKS__
extern void fn_8007423C(u16, u32, u32, u32);
#else
extern void fn_8007423C(u16, u16, u16, u16);
#endif
#ifdef __MWERKS__
extern void fn_800743C4(u16, u32);
#else
extern void fn_800743C4(u16, u16);
#endif

extern void fn_800744F8(GXColor color, u32 z);
extern void GXSetPixelFmt(u32 pix_fmt, u32 z_fmt);
extern void GXSetDither(u8);
void fn_80070A58(void);
void *fn_80070CF8(u32 size);

u8 lbl_801A6620 = 1;
u8 lbl_801A6621 = 1;

MathutilData *lbl_801A6D00;
uintptr_t lbl_801A6CFC;
uintptr_t lbl_801A6CF8;
GXRenderModeObj *lbl_801A6CF4;
uintptr_t lbl_801A6CF0;
u32 lbl_801A6CEC;
u8 lbl_801A6CEA;
u8 lbl_801A6CE9;
u8 lbl_801A6CE8;
u32 lbl_801A6CE4;
u32 lbl_801A6CE0;

u8 lbl_8019E140[16];
GXRenderModeObj lbl_8019E150;
u8 lbl_8019E18C[0x80]; /* GXFifoObj */

static inline uintptr_t LCAlloc(u32 size) {
    uintptr_t p = lbl_801A6CF0 + lbl_801A6CEC;

    lbl_801A6CEC += size;
    return p;
}

void fn_80070158(s32 useLC) {
    s32 i;

    if (useLC) {
        LCEnable();
        lbl_801A6CF0 = LC_BASE;
        lbl_801A6CE0 |= 2;
    } else {
        lbl_801A6CF0 = (uintptr_t)fn_80070CF8(0x4000);
    }
    lbl_801A6CEC = 0;
    lbl_801A6D00 = (MathutilData *)LCAlloc(sizeof(MathutilData));
    lbl_801A6D30 = (AvDisplay *)LCAlloc(sizeof(AvDisplay));
    lbl_801A6CEC = (((lbl_801A6CEC - 1) >> 5) + 1) << 5;
    lbl_801A6D38 = (struct GXStateCache *)LCAlloc(0xCA0);
    lbl_801A6CEC = (lbl_801A6CEC + 0x3FF) & ~0x3FF;
    for (i = 0; i < 16; i++) {
        u8 value;
        if (i < 14) {
            if (i * 0x400 <= lbl_801A6CEC) value = 0xFF;
            else value = 0;
        } else value = 1;
        lbl_8019E140[i] = value;
    }
}

u8 *fn_800702E4(u32 arg0) {
    s32 k;
    s32 i;
    s32 j;
    u32 n;
    uintptr_t result;

    result = 0;
    for (i = 0; i < 16; i++) {
        if (lbl_8019E140[i] == 0) {
            n = arg0 - 1;
            j = i + 1;
            while (n != 0 && j < 16) {
                if (lbl_8019E140[j] != 0) {
                    break;
                }
                n--;
                j++;
            }
            if (n == 0) {
                result = lbl_801A6CF0 + (i << 10);
                for (k = 0; k < arg0; k++) {
                    lbl_8019E140[i + k] = arg0 - k;
                }
                break;
            }
        }
    }
    if (result == 0) {
        OSPanic("avsystem.c", 158, "\n\n... Not enough Locked Cache.\n");
    }
    return (u8 *)result;
}

/* Messages of functions the linker removed. */
char lbl_8015AAA4[] = "ArenaAllocateDirection: no effect this call.\n";
char lbl_8015AAD4[] = "SetSimulate24MB: no effect this call.\n";
char lbl_8015AAFC[] = "SetAbsolute24MB: no effect this call.\n";

s32 fn_8007048C(void) {
    s32 i;
    s32 count;

    count = 0;
    for (i = 0; i < 16; i++) {
        if (lbl_8019E140[i] != 0) {
            count++;
        }
    }
    return 16 - count;
}

void fn_80070538(void) {
    u32 temp_r4;
    u32 var_r3;
    u32 temp_r31;
    void *temp_r30;
    uintptr_t var_r29;

    temp_r30 = OSGetArenaLo();
    var_r29 = (uintptr_t)OSGetArenaHi();
    lbl_801A6CF8 = 0;
    lbl_801A6CFC = 0;
    temp_r31 = OSGetConsoleSimulatedMemSize();
    if (((lbl_801A6CE9) != 0) || (temp_r31 <= 0x01800000U)) {
        var_r3 = 0x01800000;
    } else {
        var_r3 = OSGetPhysicalMemSize();
    }
    if (var_r3 > 0x01800000U) {
        temp_r4 = lbl_801A6CE0 | 8;
        lbl_801A6CE0 = temp_r4;
        if (lbl_801A6CE8 == 0) {
            lbl_801A6CF8 = var_r29;
            lbl_801A6CE0 = temp_r4 | 1;
            var_r29 -= temp_r31 + 0xFE800000;
            lbl_801A6CFC = var_r29;
        } else {
            lbl_801A6CFC = var_r29;
            lbl_801A6CF8 = var_r29 + (var_r3 - temp_r31);
        }
    }
    lbl_801A6621 = 0;
    OSSetArenaLo(temp_r30);
    OSSetArenaHi((void *)var_r29);
    fn_80070A58();
}

#ifdef VERSION_GFZP01
extern u32 OSGetEuRgb60Mode(void);
#endif

void fn_80070620(s32 arg0) {
    s32 temp_r3;

    temp_r3 = VIGetTvFormat();
    switch (temp_r3) {
    case 0:
        if (arg0 != 0) {
            lbl_801A6CF4 = &GXNtsc480Prog;
        } else {
            lbl_801A6CF4 = &GXNtsc480IntDf;
        }
        break;
    case 1:
#ifdef VERSION_GFZP01
    case 5:
        if (OSGetEuRgb60Mode() == 1) {
            lbl_801A6CF4 = &GXEurgb60Hz480IntDf;
        } else {
            lbl_801A6CF4 = &GXPal528IntDf;
        }
#else
        lbl_801A6CF4 = &GXPal528IntDf;
#endif
        break;
    case 2:
        lbl_801A6CF4 = &GXMpal480IntDf;
        break;
    default:
#ifdef VERSION_GFZP01
        OSPanic("avsystem.c", 0x15D, "init_system: invalid TV format\n");
#else
        OSPanic("avsystem.c", 0x157, "init_system: invalid TV format\n");
#endif
        break;
    }
    GXAdjustForOverscan(lbl_801A6CF4, &lbl_8019E150, 0, 0x10);
    lbl_801A6CF4 = &lbl_8019E150;
    VIConfigure(&lbl_8019E150);
    lbl_801A6CEA = 1;
}

void fn_80070704(s32 arg0) {
    GXRenderModeObj *mode;

    if (arg0 == lbl_801A6CEA) {
        return;
    }
    lbl_801A6CEA = arg0;
    if ((arg0 & 0xff) != 0) {
        mode = &GXNtsc480IntDf;
    } else {
        mode = &GXNtsc480Int;
    }
    GXSetCopyFilter(mode->aa, mode->sample_pattern, 1, mode->vfilter);
}

void fn_8007075C(u32 arg0) {
    if ((s32)arg0 == 0) {
        return;
    }
    lbl_801A6CE0 = (lbl_801A6CE0 | 48);
}

void fn_80070774(u32 arg0, u32 arg1, u32 arg2) {
    void *t5;
    void *t4;
    void *t0;
    void *v2;
    s32 v1;
    u32 v0;

    v0 = (((((lbl_801A6CF4->fbWidth + 15) & 0xFFF0) * 528) << 1));
    t0 = fn_80070CF8(v0);
    v1 = ((v0 + 31) & ~0x1F);
    DCFlushRange(t0, v1);
    if ((lbl_801A6CE0 & 0x10) == 0) {
        v2 = fn_80070CF8(v0);
        DCFlushRange(v2, v1);
    }
    t4 = fn_80070CF8(arg1);
    lbl_801A6CE4 = arg1;
    t5 = GXInit(t4, arg1);
    lbl_801A6D30->fifos[0] = t5;
    if ((s32)arg0 != 0) {
        lbl_801A6CE0 = (lbl_801A6CE0 | 4);
        lbl_801A6D30->fifos[1] = lbl_8019E18C;
        t4 = fn_80070CF8(arg1);
        GXInitFifoBase(lbl_8019E18C, t4, arg1);
        GXInitFifoPtrs(lbl_8019E18C, t4, t4);
    }
    lbl_801A6D30->frameBuffers[0] = t0;
    if ((lbl_801A6CE0 & 0x10) != 0) {
        lbl_801A6D30->frameBuffers[1] = t0;
    } else {
        lbl_801A6D30->frameBuffers[1] = v2;
    }
    lbl_801A6D30->currentBuffer = lbl_801A6D30->frameBuffers[1];
    lbl_801A6D30->frameCount = 0;
    lbl_801A6D30->nextBuffer = 0;
    fn_80071D30();
    GXSetViewport(0.0f, 0.0f, lbl_801A6CF4->fbWidth, lbl_801A6CF4->efbHeight, 0.0f, 1.0f);
    fn_80074188(0, 0, lbl_801A6CF4->fbWidth, lbl_801A6CF4->efbHeight);
    fn_8007423C(0, 0, lbl_801A6CF4->fbWidth, lbl_801A6CF4->efbHeight);
    fn_800743C4(lbl_801A6CF4->fbWidth, lbl_801A6CF4->xfbHeight);
    GXSetDispCopyYScale((f32)lbl_801A6CF4->xfbHeight / lbl_801A6CF4->efbHeight);
    GXSetCopyFilter(lbl_801A6CF4->aa, lbl_801A6CF4->sample_pattern, 1, lbl_801A6CF4->vfilter);
    if ((s32)arg2 != 0) {
        GXSetPixelFmt(AVSYS_GX_PF_RGBA6_Z24, AVSYS_GX_ZC_LINEAR);
        GXSetDither(1);
        GXSetDstAlpha(1, 0);
    } else {
        GXSetPixelFmt(AVSYS_GX_PF_RGB8_Z24, AVSYS_GX_ZC_LINEAR);
        GXSetDither(0);
    }
    fn_800744F8((GXColor){0, 0, 0, 0}, 0xFFFFFF);
    GXCopyDisp(lbl_801A6D30->frameBuffers[0], 1);
    GXCopyDisp(lbl_801A6D30->frameBuffers[1], 0);
    GXCopyDisp(lbl_801A6D30->frameBuffers[0], 0);
    GXSetDispCopyGamma(0);
    VIConfigure(lbl_801A6CF4);
    VISetNextFrameBuffer(t0);
    VIFlush();
    VIWaitForRetrace();
    if ((lbl_801A6CF4->viTVmode & 0x1) != 0) {
        VIWaitForRetrace();
    }
}

void fn_80070A58(void) {
    lbl_801A6D00->unk_198 = 0.0f;
    lbl_801A6D00->unk_19c = 1.0f;
    lbl_801A6D00->unk_1a0 = 0.5f;
    lbl_801A6D00->unk_1a4 = 1.5f;
    lbl_801A6D00->unk_1a8 = -1;
    lbl_801A6D00->unk_1ac = 0;
    lbl_801A6D00->unk_1ad = 1;
    lbl_801A6D00->unk_1ae = 1;
    lbl_801A6D00->unk_1af = 0;
}

/* the body of fn_800702E4 (same TU), which retail inlines here with the block count computed from a byte size */
static inline uintptr_t alloc_blocks(u32 size) {
    u32 count;
    s32 i;
    u32 n;
    uintptr_t result;
    s32 j;

    result = 0;
    for (i = 0; i < 16; i++) {
        if (lbl_8019E140[i] == 0) {
            count = (size + 0x3FF) >> 10;
            n = count - 1;
            j = i + 1;
            while (n != 0 && j < 16) {
                if (lbl_8019E140[j] != 0) {
                    break;
                }
                n--;
                j++;
            }
            if (n == 0) {
                result = lbl_801A6CF0 + (i << 10);
                for (j = 0; j < count; j++) {
                    lbl_8019E140[i + j] = count - j;
                }
                break;
            }
        }
    }
    if (result == 0) {
        OSPanic("avsystem.c", 158, "\n\n... Not enough Locked Cache.\n");
    }
    return result;
}

void fn_80070AC0(u32 count, s32 locked) {
    if (count == 0) {
#ifdef VERSION_GFZP01
        OSPanic("avsystem.c", 520, "Matrix Stack is 0.\nnot support system.\n");
#else
        OSPanic("avsystem.c", 514, "Matrix Stack is 0.\nnot support system.\n");
#endif
    }
    lbl_8006D758();
    lbl_8006DCDC();
    if (locked != 0 && !(lbl_801A6CE0 & 2)) {
        locked = 0;
    }
    if (locked != 0) {
        lbl_801A6D00->unk_90 = alloc_blocks(count * 0x30);
    } else {
        lbl_801A6D00->unk_90 = (uintptr_t)fn_80070CF8(count * 0x30);
    }
    lbl_801A6D00->unk_94 = lbl_801A6D00->unk_90 + count * 0x30;
}

void *fn_80070CF8(u32 size) {
    u8 *memory;

    size = (size + 31) & ~31u;
    if (lbl_801A6620 != 0) {
        memory = OSGetArenaHi();
        memory -= size;
        OSSetArenaHi(memory);
    } else {
        memory = OSGetArenaLo();
        OSSetArenaLo(memory + size);
    }
    return memory;
}
