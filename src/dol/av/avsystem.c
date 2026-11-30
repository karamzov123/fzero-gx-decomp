/* AV system: locked-cache blocks, arenas, video mode and GX start-up. */
#include "types.h"
#include "dolphin/os/OSTime.h"
#include "dol/av_vertex_format.h"
#include "dol/globals.h"

typedef struct AvSysRenderMode {
    u32 unk_0;
    u16 unk_4;
    u16 unk_6;
    u16 unk_8;
    u8 pad_A[0xF];
    u8 unk_19;
    u8 unk_1A[0x18];
    u8 unk_32[0xA];
} AvSysRenderMode;

typedef struct AvSysState {
    u8 unk_0[0x90];
    u32 unk_90;
    u32 unk_94;
    u8 unk_98[0x100];
    f32 unk_198;
    f32 unk_19c;
    f32 unk_1a0;
    f32 unk_1a4;
    s32 unk_1a8;
    u8 unk_1ac;
    u8 unk_1ad;
    u8 unk_1ae;
    u8 unk_1af;
} AvSysState;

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

extern u8 lbl_8012AFB8[60];
extern u8 lbl_8012AFF4[60];
extern u32 lbl_8012B030[];
extern u32 lbl_8012B06C[];
extern u32 lbl_8012B0A8[];
extern u32 *lbl_801A6D30;

extern void VISetNextFrameBuffer(u32);
extern void VIFlush(void);
extern void VIWaitForRetrace(void);
extern s32 VIGetTvFormat(void);
extern s32 VIConfigure(void *);
extern s32 GXAdjustForOverscan(void *, void *, s32, s32);
extern void *GXInit(u32, u32);
extern u32 GXSetDispCopyYScale(f32);
extern void GXInitFifoBase(void *, u32, u32);
extern void GXInitFifoPtrs(void *, u32, u32);
extern void GXSetDispCopyGamma(u32);
extern void fn_80035110(void *, u8);
extern void OSPanic(const char *, int, const char *, ...);
extern void *OSGetArenaLo(void);
extern void *OSGetArenaHi(void);
extern void OSSetArenaLo(void *);
extern void OSSetArenaHi(void *);
extern u32 LCEnable(void);
extern void DCFlushRange(void *, u32);
extern u32 OSGetConsoleSimulatedMemSize(void);
extern u32 OSGetPhysicalMemSize(void);
extern void fn_80034ECC(u8, u8 *, u32, u8 *);
extern u32 fn_80037D40(u32, u32);
extern u32 fn_80038EEC(f32, f32, f32, f32, f32, f32);
extern void fn_80071D30(void);
extern void fn_80074188(u32, u32, u32, u32);
extern void fn_8007423C(u32, u32, u32, u32);
extern void fn_800743C4(s32, u32);
typedef struct GXColor {
    u8 r, g, b, a;
} GXColor;

extern void fn_800744F8(GXColor, u32);
extern void fn_80037C2C(AvSysPixelFmt, AvSysZFmt16);
extern void fn_80037D14(u8);
extern void lbl_8006D758(void);
extern void lbl_8006DCDC(void);

void fn_80070A58(void);
void *fn_80070CF8(u32 size);

u8 lbl_801A6620 = 1;
u8 lbl_801A6621 = 1;

AvSysState *lbl_801A6D00;
u32 lbl_801A6CFC;
u32 lbl_801A6CF8;
AvSysRenderMode *lbl_801A6CF4;
u32 lbl_801A6CF0;
u32 lbl_801A6CEC;
u8 lbl_801A6CEA;
u8 lbl_801A6CE9;
u8 lbl_801A6CE8;
u32 lbl_801A6CE4;
u32 lbl_801A6CE0;

u8 lbl_8019E140[16];
AvSysRenderMode lbl_8019E150;
u8 lbl_8019E18C[0x80]; /* GXFifoObj */

void fn_80070158(s32 useLC) {
    /* WARNING: compiler-diff device, not original code: one-field carriers offset/first: plain u32 offset and first give 43 instructions of diff in fn_80070158 (zero propagated into r0, register order); plain first alone gives 24 */
    struct { u32 value; } offset;
    struct { u32 value; } first;
    u32 base;
    u32 second;
    s32 i;
    if (useLC) {
        LCEnable();
        lbl_801A6CF0 = 0xE0000000;
        lbl_801A6CE0 |= 2;
    } else {
        lbl_801A6CF0 = (u32)fn_80070CF8(0x4000);
    }
    base = lbl_801A6CF0;
    first.value = base + 0x1C0;
    offset.value = 0;
    lbl_801A6CEC = offset.value;
    lbl_801A6D00 = (AvSysState *)(base + lbl_801A6CEC);
    lbl_801A6CEC += 0x1C0;
    first.value = base + lbl_801A6CEC;
    lbl_801A6CEC += 0x1C;
    lbl_801A6CEC = (((lbl_801A6CEC - 1) >> 5) + 1) << 5;
    second = base + lbl_801A6CEC;
    lbl_801A6CEC += 0xCA0;
    lbl_801A6D30 = (u32 *)first.value;
    lbl_801A6D38 = second;
    lbl_801A6CEC = (lbl_801A6CEC + 0x3FF) & ~0x3FF;
    for (i = 0; i < 16; i++) {
        u8 value;
        if (i < 14) {
            if (offset.value <= lbl_801A6CEC) value = 0xFF;
            else value = 0;
        } else value = 1;
        lbl_8019E140[i] = value;
        offset.value += 0x400;
    }
}

s32 fn_800702E4(u32 arg0) {
    s32 k;
    s32 i;
    s32 j;
    u32 n;
    u32 result;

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
    return result;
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
    u32 var_r29;

    temp_r30 = OSGetArenaLo();
    var_r29 = (u32)OSGetArenaHi();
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
extern AvSysRenderMode avPal528Mode;
extern AvSysRenderMode avEuRgb60Mode;
#endif

void fn_80070620(s32 arg0) {
    s32 temp_r3;

    temp_r3 = VIGetTvFormat();
    switch (temp_r3) {
    case 0:
        if (arg0 != 0) {
            lbl_801A6CF4 = (AvSysRenderMode *)lbl_8012B030;
        } else {
            lbl_801A6CF4 = (AvSysRenderMode *)lbl_8012AFB8;
        }
        break;
    case 1:
#ifdef VERSION_GFZP01
    case 5:
        if (OSGetEuRgb60Mode() == 1) {
            lbl_801A6CF4 = &avEuRgb60Mode;
        } else {
            lbl_801A6CF4 = &avPal528Mode;
        }
#else
        lbl_801A6CF4 = (AvSysRenderMode *)lbl_8012B0A8;
#endif
        break;
    case 2:
        lbl_801A6CF4 = (AvSysRenderMode *)lbl_8012B06C;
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
    u8 *table;

    if (arg0 == lbl_801A6CEA) {
        return;
    }
    lbl_801A6CEA = arg0;
    if ((arg0 & 0xff) != 0) {
        table = lbl_8012AFB8;
    } else {
        table = lbl_8012AFF4;
    }
    fn_80034ECC(table[0x19], table + 0x1a, 1, table + 0x32);
}

void fn_8007075C(u32 arg0) {
    if ((s32)arg0 == 0) {
        return;
    }
    lbl_801A6CE0 = (lbl_801A6CE0 | 48);
}

void fn_80070774(u32 arg0, u32 arg1, u32 arg2) {
    void *t5;
    u32 t4;
    u32 t0;
    u32 v2;
    s32 v1;
    u32 v0;

    v0 = (((((lbl_801A6CF4->unk_4 + 15) & 0xFFF0) * 528) << 1));
    t0 = (u32)fn_80070CF8(v0);
    v1 = ((v0 + 31) & ~0x1F);
    DCFlushRange((void *)t0, v1);
    if ((lbl_801A6CE0 & 0x10) == 0) {
        v2 = (u32)fn_80070CF8(v0);
        DCFlushRange((void *)v2, v1);
    }
    t4 = (u32)fn_80070CF8(arg1);
    lbl_801A6CE4 = arg1;
    t5 = GXInit(t4, arg1);
    lbl_801A6D30[5] = (u32)t5;
    if ((s32)arg0 != 0) {
        lbl_801A6CE0 = (lbl_801A6CE0 | 4);
        lbl_801A6D30[6] = (u32)lbl_8019E18C;
        t4 = (u32)fn_80070CF8(arg1);
        GXInitFifoBase(lbl_8019E18C, t4, arg1);
        GXInitFifoPtrs(lbl_8019E18C, t4, t4);
    }
    lbl_801A6D30[1] = t0;
    if ((lbl_801A6CE0 & 0x10) != 0) {
        lbl_801A6D30[2] = t0;
    } else {
        lbl_801A6D30[2] = v2;
    }
    lbl_801A6D30[0] = lbl_801A6D30[2];
    lbl_801A6D30[3] = 0;
    lbl_801A6D30[4] = 0;
    fn_80071D30();
    fn_80038EEC(0.0f, 0.0f, lbl_801A6CF4->unk_4, lbl_801A6CF4->unk_6, 0.0f, 1.0f);
    fn_80074188(0, 0, lbl_801A6CF4->unk_4, lbl_801A6CF4->unk_6);
    fn_8007423C(0, 0, lbl_801A6CF4->unk_4, lbl_801A6CF4->unk_6);
    fn_800743C4(lbl_801A6CF4->unk_4, lbl_801A6CF4->unk_8);
    GXSetDispCopyYScale((f32)lbl_801A6CF4->unk_8 / lbl_801A6CF4->unk_6);
    fn_80034ECC(lbl_801A6CF4->unk_19, lbl_801A6CF4->unk_1A, 1, lbl_801A6CF4->unk_32);
    if ((s32)arg2 != 0) {
        fn_80037C2C(AVSYS_GX_PF_RGBA6_Z24, AVSYS_GX_ZC_LINEAR);
        fn_80037D14(1);
        fn_80037D40(1, 0);
    } else {
        fn_80037C2C(AVSYS_GX_PF_RGB8_Z24, AVSYS_GX_ZC_LINEAR);
        fn_80037D14(0);
    }
    fn_800744F8((GXColor){0, 0, 0, 0}, 0xFFFFFF);
    fn_80035110((void *)lbl_801A6D30[1], 1);
    fn_80035110((void *)lbl_801A6D30[2], 0);
    fn_80035110((void *)lbl_801A6D30[1], 0);
    GXSetDispCopyGamma(0);
    VIConfigure(lbl_801A6CF4);
    VISetNextFrameBuffer(t0);
    VIFlush();
    VIWaitForRetrace();
    if ((lbl_801A6CF4->unk_0 & 0x1) != 0) {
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
static inline u32 alloc_blocks(u32 size) {
    u32 count;
    s32 i;
    u32 n;
    u32 result;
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
        lbl_801A6D00->unk_90 = (u32)fn_80070CF8(count * 0x30);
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
