#include <dolphin/gx.h>
#include <dolphin/gx/GXPriv.h>
#include <dolphin/hw_regs.h>
#include <dolphin/os/OSReset.h>
#include <dolphin/os/OSTime.h>

u32 PPCMfhid2(void);
void PPCMthid2(u32 value);
void PPCMtwpar(u32 value);
void PPCSync(void);
OSTime OSGetTime(void);
void OSRegisterResetFunction(OSResetFunctionInfo *info);
void OSRegisterVersion(const char *id);
void GXInitFifoBase(GXFifoObj *fifo, void *base, u32 size);
void GXSetCPUFifo(GXFifoObj *fifo);
void GXSetGPFifo(GXFifoObj *fifo);
GXBreakPtCallback GXSetBreakPtCallback(GXBreakPtCallback callback);
GXDrawSyncCallback GXSetDrawSyncCallback(GXDrawSyncCallback callback);
GXDrawDoneCallback GXSetDrawDoneCallback(GXDrawDoneCallback callback);
void GXInitTexCacheRegion(GXTexRegion *region, u8 is_32b_mipmap, u32 tmem_even, s32 size_even, u32 tmem_odd,
                          s32 size_odd);
void GXInitTlutRegion(GXTlutRegion *region, u32 tmem_addr, u32 tlut_size);
GXTexFmt GXGetTexObjFmt(const GXTexObj *to);
void GXInitTexObj(GXTexObj *obj, void *image_ptr, u16 width, u16 height, GXTexFmt format, GXTexWrapMode wrap_s,
                  GXTexWrapMode wrap_t, GXBool mipmap);
void GXLoadTexObj(GXTexObj *obj, GXTexMapID id);
GXBool GXGetTexObjMipMap(const GXTexObj *to);
void GXSetMisc(u32 token, u32 val);
void __GXFifoInit(void);
void __GXAbort(void);
void __GXFlushTextureState(void);
void __GXPEInit(void);
void __GXSetIndirectMask(u32 mask);
void __GXSetTmemConfig(u32 config);

/* The SDK defines this assembly function at this place (CC0 zeldaret/tp, libs/dolphin/src/gx/GXInit.c). Nothing calls it
 * and the linker strips it. MWCC 1.2.5 leaves the peephole pass off after an assembly function, which is how the rest
 * of this file was compiled. */
#ifdef __MWERKS__
asm BOOL IsWriteGatherBufferEmpty(void) {
    sync
    mfspr r3, WPAR
    andi. r3, r3, 1
}
#else
BOOL IsWriteGatherBufferEmpty(void) {
    return TRUE;
}
#endif
extern void GXSetVtxAttrFmtv(GXVtxFmt vtxfmt, const GXVtxAttrFmtList *list);

#if VERSION == VERSION_PAL
static GXTexRegion *__GXDefaultTexRegionCallback(const GXTexObj *t_obj, GXTexMapID id) {
    GXTexFmt fmt;
    u8 mm;

    fmt = GXGetTexObjFmt(t_obj);
    mm = GXGetTexObjMipMap(t_obj);
    id = (GXTexMapID)(id % GX_MAX_TEXMAP);

    switch (fmt) {
    case GX_TF_RGBA8:
        if (mm) {
            return &gx->TexRegions2[id];
        }
        return &gx->TexRegions1[id];
    case GX_TF_C4:
    case GX_TF_C8:
    case GX_TF_C14X2:
        return &gx->TexRegions0[id];
    default:
        if (mm) {
            return &gx->TexRegions1[id];
        }
        return &gx->TexRegions0[id];
    }
}
#else
static GXTexRegion *__GXDefaultTexRegionCallback(const GXTexObj *t_obj, GXTexMapID unused) {
    GXTexFmt fmt = GXGetTexObjFmt(t_obj);
    if (fmt != GX_TF_C4 && fmt != GX_TF_C8 && fmt != GX_TF_C14X2) {
        return &gx->TexRegions0[gx->nextTexRgn++ & 7];
    } else {
        return &gx->TexRegions1[gx->nextTexRgnCI++ & 3];
    }
}
#endif

static GXTlutRegion *__GXDefaultTlutRegionCallback(u32 idx) {
    if (idx >= 20) {
        return NULL;
    }
    return &gx->TlutRegions[idx];
}

void __GXInitGX(void);
#if VERSION == VERSION_PAL
const char *__GXVersion = "<< Dolphin SDK - GX\trelease build: Jul 23 2003 11:27:39 (0x2301) >>";
#else
const char *__GXVersion = "<< Dolphin SDK - GX\trelease build: Feb  7 2003 04:01:13 (0x2301) >>";
#endif
void *__piReg = 0;
void *__cpReg = 0;
void *__peReg = 0;
void *__memReg = 0;
#if VERSION == VERSION_PAL
static GXFifoObj FifoObj;
static GXData gxData;
#else
static GXData gxData;
static GXFifoObj FifoObj;
#endif
GXData *const gx = &gxData;

static inline u32 __GXReadMEMCounterU32(u32 regAddrL, u32 regAddrH) {
    u32 ctrH0;
    u32 ctrH1;
    u32 ctrL;

    ctrH0 = GX_GET_MEM_REG(regAddrH);
    do {
        ctrH1 = ctrH0;
        ctrH0 = GX_GET_MEM_REG(regAddrH);
        ctrL = GX_GET_MEM_REG(regAddrL);
    } while (ctrH0 != ctrH1);
    return (ctrH0 << 16) | ctrL;
}

static int __GXShutdown(BOOL final) {
    static u32 peCount;
    static OSTime time;
    static u32 calledOnce;
    u32 reg;
    u32 peCountNew;
    OSTime timeNew;

    if (!final) {
        if (!calledOnce) {
            peCount = __GXReadMEMCounterU32(0x28, 0x27);
            time = OSGetTime();
            calledOnce = 1;
            return 0;
        }

        timeNew = OSGetTime();
        peCountNew = __GXReadMEMCounterU32(0x28, 0x27);

        if (timeNew - time < 10) {
            return 0;
        }

        if (peCountNew != peCount) {
            peCount = peCountNew;
            time = timeNew;
            return 0;
        }

    } else {
        GXSetBreakPtCallback(NULL);
        GXSetDrawSyncCallback(NULL);
        GXSetDrawDoneCallback(NULL);

        GX_WRITE_U32(0);
        GX_WRITE_U32(0);
        GX_WRITE_U32(0);
        GX_WRITE_U32(0);
        GX_WRITE_U32(0);
        GX_WRITE_U32(0);
        GX_WRITE_U32(0);
        GX_WRITE_U32(0);

        PPCSync();

        reg = 0;
        GX_SET_CP_REG(1, reg);

        reg = 3;
        GX_SET_CP_REG(2, reg);

        gx->abtWaitPECopy = 1;

        __GXAbort();
    }

    return 1;
}

#if VERSION == VERSION_PAL
static u16 DefaultTexData[] __attribute__((aligned(32))) = {
    0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
    0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
};
#endif

/* Defined ahead of GXResetFuncInfo: initialized .data is laid out in definition order. */
static GXVtxAttrFmtList lbl_8012AC44[] = {
    {GX_VA_POS, GX_POS_XYZ, GX_F32, 0},
    {GX_VA_NRM, GX_NRM_XYZ, GX_F32, 0},
    {GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0},
    {GX_VA_CLR1, GX_CLR_RGBA, GX_RGBA8, 0},
    {GX_VA_TEX0, GX_TEX_ST, GX_F32, 0},
    {GX_VA_TEX1, GX_TEX_ST, GX_F32, 0},
    {GX_VA_TEX2, GX_TEX_ST, GX_F32, 0},
    {GX_VA_TEX3, GX_TEX_ST, GX_F32, 0},
    {GX_VA_TEX4, GX_TEX_ST, GX_F32, 0},
    {GX_VA_TEX5, GX_TEX_ST, GX_F32, 0},
    {GX_VA_TEX6, GX_TEX_ST, GX_F32, 0},
    {GX_VA_TEX7, GX_TEX_ST, GX_F32, 0},
    {GX_VA_NULL, 0, 0, 0},
};
static f32 lbl_8012AD14[] = {1.0f, 0.0f, 1.0f, 0.0f, -1.0f, -2.0f, 0.0f};
#if VERSION == VERSION_PAL
static u32 GXTexRegionAddrTable[] = {
    0x00000, 0x10000, 0x20000, 0x30000, 0x40000, 0x50000, 0x60000, 0x70000, 0x08000, 0x18000,
    0x28000, 0x38000, 0x48000, 0x58000, 0x68000, 0x78000, 0x00000, 0x90000, 0x20000, 0xB0000,
    0x40000, 0x98000, 0x60000, 0xB8000, 0x80000, 0x10000, 0xA0000, 0x30000, 0x88000, 0x50000,
    0xA8000, 0x70000, 0x00000, 0x90000, 0x20000, 0xB0000, 0x40000, 0x90000, 0x60000, 0xB0000,
    0x80000, 0x10000, 0xA0000, 0x30000, 0x80000, 0x50000, 0xA0000, 0x70000,
};
#endif
static OSResetFunctionInfo GXResetFuncInfo = {(OSResetFunction)__GXShutdown, 127};

static void EnableWriteGatherPipe(void) {
    u32 hid2 = PPCMfhid2();

    PPCMtwpar(OSUncachedToPhysical((void *)GX_FIFO_BASE));
    hid2 |= 0x40000000;
    PPCMthid2(hid2);
}

GXFifoObj *GXInit(void *base, u32 size) {
    u32 i;
    u32 reg;
    u32 freqBase;
    static u32 resetFuncRegistered;

    OSRegisterVersion(__GXVersion);

    gx->inDispList = FALSE;
    gx->dlSaveContext = TRUE;
    gx->abtWaitPECopy = 1;
    gx->tcsManEnab = FALSE;
    gx->tevTcEnab = FALSE;

    GXSetMisc(GX_MT_XF_FLUSH, 0);

    __piReg = OSPhysicalToUncached(0xC003000);
    __cpReg = OSPhysicalToUncached(0xC000000);
    __peReg = OSPhysicalToUncached(0xC001000);
    __memReg = OSPhysicalToUncached(0xC004000);
    __GXFifoInit();
    GXInitFifoBase(&FifoObj, base, size);
    GXSetCPUFifo(&FifoObj);
    GXSetGPFifo(&FifoObj);

    if (!resetFuncRegistered) {
        OSRegisterResetFunction(&GXResetFuncInfo);
        resetFuncRegistered = 1;
    }

    __GXPEInit();
    EnableWriteGatherPipe();

    gx->genMode = 0;
    SET_REG_FIELD(gx->genMode, 8, 24, 0);
    gx->bpMask = 255;
    SET_REG_FIELD(gx->bpMask, 8, 24, 0x0F);
    gx->lpSize = 0;
    SET_REG_FIELD(gx->lpSize, 8, 24, 0x22);

    for (i = 0; i < 16; ++i) {
        gx->tevc[i] = 0;
        gx->teva[i] = 0;
        gx->tref[i / 2] = 0;
        gx->texmapId[i] = GX_TEXMAP_NULL;
        SET_REG_FIELD(gx->tevc[i], 8, 24, 0xC0 + i * 2);
        SET_REG_FIELD(gx->teva[i], 8, 24, 0xC1 + i * 2);
        SET_REG_FIELD(gx->tevKsel[i / 2], 8, 24, 0xF6 + i / 2);
        SET_REG_FIELD(gx->tref[i / 2], 8, 24, 0x28 + i / 2);
    }

    gx->iref = 0;
    SET_REG_FIELD(gx->iref, 8, 24, 0x27);

    for (i = 0; i < 8; ++i) {
        gx->suTs0[i] = 0;
        gx->suTs1[i] = 0;
        SET_REG_FIELD(gx->suTs0[i], 8, 24, 0x30 + i * 2);
        SET_REG_FIELD(gx->suTs1[i], 8, 24, 0x31 + i * 2);
    }

    SET_REG_FIELD(gx->suScis0, 8, 24, 0x20);
    SET_REG_FIELD(gx->suScis1, 8, 24, 0x21);
    SET_REG_FIELD(gx->cmode0, 8, 24, 0x41);
    SET_REG_FIELD(gx->cmode1, 8, 24, 0x42);
    SET_REG_FIELD(gx->zmode, 8, 24, 0x40);
    SET_REG_FIELD(gx->peCtrl, 8, 24, 0x43);
    SET_REG_FIELD(gx->cpTex, 2, 7, 0);

#if VERSION == VERSION_PAL
    gx->zScale = 1.6777216E7f;
    gx->zOffset = 0.0f;
#endif
    gx->dirtyState = 0;
    gx->dirtyVAT = FALSE;

    freqBase = __OSBusClock / 500;
    __GXFlushTextureState();
    reg = (freqBase >> 11) | 0x400 | 0x69000000;
    GX_WRITE_RAS_REG(reg);

    __GXFlushTextureState();
    reg = (freqBase / 0x1080) | 0x200 | 0x46000000;
    GX_WRITE_RAS_REG(reg);

    for (i = 0; i < 8; i++) {
        SET_REG_FIELD(gx->vatA[i], 1, 30, 1);
        SET_REG_FIELD(gx->vatB[i], 1, 31, 1);

        GX_WRITE_CP_REG(CP_VAT_B, i, gx->vatB[i]);
    }

    {
        u32 reg1 = 0;
        u32 reg2 = 0;

        SET_REG_FIELD(reg1, 1, 0, 1);
        SET_REG_FIELD(reg1, 1, 1, 1);
        SET_REG_FIELD(reg1, 1, 2, 1);
        SET_REG_FIELD(reg1, 1, 3, 1);
        SET_REG_FIELD(reg1, 1, 4, 1);
        SET_REG_FIELD(reg1, 1, 5, 1);
        GX_WRITE_XF_REG(0, reg1);

        SET_REG_FIELD(reg2, 1, 0, 1);
        GX_WRITE_XF_REG(0x12, reg2);
    }

    {
        u32 reg = 0;
        SET_REG_FIELD(reg, 1, 0, 1);
        SET_REG_FIELD(reg, 1, 1, 1);
        SET_REG_FIELD(reg, 1, 2, 1);
        SET_REG_FIELD(reg, 1, 3, 1);
        SET_REG_FIELD(reg, 8, 24, 0x58);
        GX_WRITE_RAS_REG(reg);
    }

#if VERSION == VERSION_PAL
    for (i = 0; i < 8; i++) {
        GXInitTexCacheRegion(&gx->TexRegions0[i], FALSE, GXTexRegionAddrTable[i],
                             GX_TEXCACHE_32K, GXTexRegionAddrTable[i + 8], GX_TEXCACHE_32K);
        GXInitTexCacheRegion(&gx->TexRegions1[i], FALSE, GXTexRegionAddrTable[i + 16],
                             GX_TEXCACHE_32K, GXTexRegionAddrTable[i + 24], GX_TEXCACHE_32K);
        GXInitTexCacheRegion(&gx->TexRegions2[i], TRUE, GXTexRegionAddrTable[i + 32],
                             GX_TEXCACHE_32K, GXTexRegionAddrTable[i + 40], GX_TEXCACHE_32K);
    }
#else
    for (i = 0; i < 8; i++) {
        GXInitTexCacheRegion(&gx->TexRegions0[i], FALSE, 0x8000 * i, GX_TEXCACHE_32K, 0x80000 + 0x8000 * i,
                             GX_TEXCACHE_32K);
    }

    for (i = 0; i < 4; i++) {
        GXInitTexCacheRegion(&gx->TexRegions1[i], FALSE, 0x8000 * (i * 2 + 8), GX_TEXCACHE_32K,
                             0x8000 * (i * 2 + 9), GX_TEXCACHE_32K);
    }
#endif

    for (i = 0; i < 16; i++) {
        GXInitTlutRegion(&gx->TlutRegions[i], 0xC0000 + 0x2000 * i, GX_TLUT_256);
    }

    for (i = 0; i < 4; i++) {
        GXInitTlutRegion(&gx->TlutRegions[i + 16], 0xE0000 + 0x8000 * i, GX_TLUT_1K);
    }

    {
        u32 reg = 0;
        GX_SET_CP_REG(3, reg);

        SET_REG_FIELD(gx->perfSel, 4, 4, 0);
        GX_WRITE_CP_REG(CP_PERF_SEL, 0, gx->perfSel);

        reg = 0;
        GX_WRITE_XF_REG(6, reg);

        reg = 0x23000000;
        GX_WRITE_RAS_REG(reg);

        reg = 0x24000000;
        GX_WRITE_RAS_REG(reg);

        reg = 0x67000000;
        GX_WRITE_RAS_REG(reg);
    }

#if VERSION == VERSION_PAL
    __GXSetIndirectMask(0);
    __GXSetTmemConfig(2);
#else
    __GXSetTmemConfig(0);
#endif
    __GXInitGX();

    return &FifoObj;
}

typedef struct OSContext {
    u32 gpr[32];
    u32 cr;
    u32 lr;
    u32 ctr;
    u32 xer;
    f64 fpr[32];
    u32 fpscr_pad;
    u32 fpscr;
    u32 srr0;
    u32 srr1;
    u16 mode;
    u16 state;
    u32 gqr[8];
    f64 psf[32];
} OSContext;

typedef s32 OSPriority;

struct OSThread;

struct OSMutex;

struct OSMutexQueue;

typedef struct OSThreadQueue {
    struct OSThread *head;
    struct OSThread *tail;
} OSThreadQueue;

typedef struct OSThreadLink {
    struct OSThread *next;
    struct OSThread *prev;
} OSThreadLink;

typedef struct OSMutexQueue {
    struct OSMutex *head;
    struct OSMutex *tail;
} OSMutexQueue;

typedef struct OSMutexLink {
    struct OSMutex *next;
    struct OSMutex *prev;
} OSMutexLink;

typedef struct OSThread {
    struct OSContext context;
    u16 state;
    u16 attr;
    s32 suspend;
    OSPriority priority;
    OSPriority base;
    void *val;
    struct OSThreadQueue *queue;
    struct OSThreadLink link;
    struct OSThreadQueue queueJoin;
    struct OSMutex *mutex;
    struct OSMutexQueue queueMutex;
    struct OSThreadLink linkActive;
    u8 *stackBase;
    u32 *stackEnd;
} OSThread;

typedef struct OSMutex {
    OSThreadQueue queue;
    OSThread *thread;
    s32 count;
    OSMutexLink link;
} OSMutex;

struct OSContext;

void __GXInitGX();

void GXSetIndTexCoordScale(GXIndTexStageID ind_state, GXIndTexScale scale_s, GXIndTexScale scale_t);

void GXSetNumIndStages(u8 nIndStages);

void GXSetTevDirect(GXTevStageID tev_stage);

void GXPokeAlphaMode(GXCompare func, u8 threshold);

void GXPokeAlphaRead(GXAlphaReadMode mode);

void GXPokeAlphaUpdate(GXBool update_enable);

void GXPokeBlendMode(GXBlendMode type, GXBlendFactor src_factor, GXBlendFactor dst_factor,
                     GXLogicOp op);

void GXPokeColorUpdate(GXBool update_enable);

void GXPokeDstAlpha(GXBool enable, u8 alpha);

void GXPokeDither(GXBool dither);

void GXPokeZMode(GXBool compare_enable, GXCompare func, GXBool update_enable);

void GXSetScissor(u32 left, u32 top, u32 wd, u32 ht);

void GXSetCullMode(GXCullMode mode);

void GXSetCoPlanar(GXBool enable);

extern int OSCreateThread(OSThread *thread, void *(*func)(void *), void *param, void *stack,
                          u32 stackSize, s32 priority, u16 attr);

extern GXRenderModeObj GXNtsc480IntDf;
extern void GXSetProjectionv(f32 *);

extern GXRenderModeObj GXMpal480IntDf;

extern GXRenderModeObj GXPal528IntDf;

extern GXRenderModeObj GXEurgb60Hz480IntDf;

void GXSetDispCopySrc(u16 left, u16 top, u16 wd, u16 ht);

void GXSetDispCopyDst(u16 wd, u16 ht);

void GXSetDispCopyFrame2Field(GXCopyMode mode);

void GXSetCopyClamp(GXFBClamp clamp);

u32 GXSetDispCopyYScale(f32 vscale);

void GXSetCopyClear(GXColor clear_clr, u32 clear_z);

void GXSetCopyFilter(GXBool aa, const u8 sample_pattern[12][2], GXBool vf, const u8 vfilter[7]);

void GXSetDispCopyGamma(GXGamma gamma);

void GXClearBoundingBox(void);

void GXClearVtxDesc(void);

void GXSetArray(GXAttr attr, const void *base_ptr, u8 stride);

void GXInvalidateVtxCache(void);

void GXSetTexCoordGen2(GXTexCoordID dst_coord, GXTexGenType func, GXTexGenSrc src_param, u32 mtx,
                       GXBool normalize, u32 pt_texmtx);

void GXSetNumTexGens(u8 nTexGens);

static inline void GXSetTexCoordGen(GXTexCoordID dst_coord, GXTexGenType func,
                                    GXTexGenSrc src_param, u32 mtx) {
    GXSetTexCoordGen2(dst_coord, func, src_param, mtx, ((GXBool)0), GX_PTIDENTITY);
}

void GXSetLineWidth(u8 width, GXTexOffset texOffsets);

void GXSetPointSize(u8 pointSize, GXTexOffset texOffsets);

void GXEnableTexOffsets(GXTexCoordID coord, u8 line_enable, u8 point_enable);

void GXSetChanAmbColor(GXChannelID chan, GXColor amb_color);

void GXSetChanMatColor(GXChannelID chan, GXColor mat_color);

void GXSetNumChans(u8 nChans);

void GXSetChanCtrl(GXChannelID chan, GXBool enable, GXColorSrc amb_src, GXColorSrc mat_src,
                 u32 light_mask, GXDiffuseFn diff_fn, GXAttnFn attn_fn);

void GXSetGPMetric(GXPerf0 perf0, GXPerf1 perf1);

void GXClearGPMetric(void);

void GXSetFog(GXFogType type, f32 startz, f32 endz, f32 nearz, f32 farz, GXColor color);

void GXSetFogRangeAdj(GXBool enable, u16 center, GXFogAdjTable *table);

void GXSetBlendMode(GXBlendMode type, GXBlendFactor src_factor, GXBlendFactor dst_factor,
                 GXLogicOp op);

void GXSetColorUpdate(GXBool update_enable);

void GXSetAlphaUpdate(GXBool update_enable);

void GXSetZMode(GXBool compare_enable, GXCompare func, GXBool update_enable);

void GXSetZCompLoc(GXBool before_tex);

void GXSetPixelFmt(GXPixelFmt pix_fmt, GXZFmt16 z_fmt);

void GXSetDither(GXBool dither);

void GXSetDstAlpha(GXBool enable, u8 alpha);

void GXSetFieldMask(GXBool odd_mask, GXBool even_mask);

void GXSetFieldMode(GXBool field_mode, GXBool half_aspect_ratio);

void GXSetTevOp(GXTevStageID id, GXTevMode mode);

void GXSetTevKColorSel(GXTevStageID stage, GXTevKColorSel sel);

void GXSetTevKAlphaSel(GXTevStageID stage, GXTevKAlphaSel sel);

void GXSetTevSwapMode(GXTevStageID stage, GXTevSwapSel ras_sel, GXTevSwapSel tex_sel);

void GXSetTevSwapModeTable(GXTevSwapSel table, GXTevColorChan red, GXTevColorChan green,
                           GXTevColorChan blue, GXTevColorChan alpha);

void GXSetAlphaCompare(GXCompare comp0, u8 ref0, GXAlphaOp op, GXCompare comp1, u8 ref1);

void GXSetZTexture(GXZTexOp op, GXTexFmt fmt, u32 bias);

void GXSetTevOrder(GXTevStageID stage, GXTexCoordID coord, GXTexMapID map, GXChannelID color);

void GXSetNumTevStages(u8 nStages);

void GXInvalidateTexAll(void);

GXTexRegionCallback GXSetTexRegionCallback(GXTexRegionCallback f);

GXTlutRegionCallback GXSetTlutRegionCallback(GXTlutRegionCallback f);

void GXLoadPosMtxImm(f32 mtx[3][4], u32 id);

void GXLoadNrmMtxImm(f32 mtx[3][4], u32 id);

void GXSetCurrentMtx(u32 id);

void GXLoadTexMtxImm(f32 mtx[][4], u32 id, GXTexMtxType type);

void GXSetViewport(f32 left, f32 top, f32 wd, f32 ht, f32 nearz, f32 farz);

void GXSetScissorBoxOffset(s32 x_off, s32 y_off);

void GXSetClipMode(GXClipMode mode);

void (*DVDLowClearCallback())(u32);

u32 VIGetTvFormat(void);

GXTlutRegion *__GXDefaultTlutRegionCallback(u32 idx);

/* VIGetTvFormat results */
#define VI_NTSC 0
#define VI_PAL 1
#define VI_MPAL 2
#define VI_EURGB60 5

void __GXInitGX(void) {
    GXRenderModeObj *rmode;
#if VERSION == VERSION_PAL
    GXTexObj tex_obj;
#endif
    f32 identity_mtx[3][4];
    GXColor clear = {64, 64, 64, 255};
    GXColor black = {0, 0, 0, 0};
    GXColor white = {255, 255, 255, 255};
    u32 i;

    switch (VIGetTvFormat()) {
    case VI_NTSC:    rmode = &GXNtsc480IntDf; break;
    case VI_PAL:     rmode = &GXPal528IntDf;  break;
    case VI_EURGB60: rmode = &GXEurgb60Hz480IntDf; break;
    case VI_MPAL:    rmode = &GXMpal480IntDf; break;
    default:
        rmode = &GXNtsc480IntDf;
        break;
    }

    GXSetCopyClear(clear, 0xFFFFFF);
    GXSetTexCoordGen(GX_TEXCOORD0, GX_TG_MTX2x4, GX_TG_TEX0, 0x3C);
    GXSetTexCoordGen(GX_TEXCOORD1, GX_TG_MTX2x4, GX_TG_TEX1, 0x3C);
    GXSetTexCoordGen(GX_TEXCOORD2, GX_TG_MTX2x4, GX_TG_TEX2, 0x3C);
    GXSetTexCoordGen(GX_TEXCOORD3, GX_TG_MTX2x4, GX_TG_TEX3, 0x3C);
    GXSetTexCoordGen(GX_TEXCOORD4, GX_TG_MTX2x4, GX_TG_TEX4, 0x3C);
    GXSetTexCoordGen(GX_TEXCOORD5, GX_TG_MTX2x4, GX_TG_TEX5, 0x3C);
    GXSetTexCoordGen(GX_TEXCOORD6, GX_TG_MTX2x4, GX_TG_TEX6, 0x3C);
    GXSetTexCoordGen(GX_TEXCOORD7, GX_TG_MTX2x4, GX_TG_TEX7, 0x3C);
    GXSetNumTexGens(1);
    GXClearVtxDesc();
    GXInvalidateVtxCache();

    for (i = GX_VA_POS; i <= GX_LIGHT_ARRAY; i++) {
        GXSetArray(i, gx, 0);
    }

    for (i = GX_VTXFMT0; i < GX_MAX_VTXFMT; i++) {
        GXSetVtxAttrFmtv(i, lbl_8012AC44);
    }

    GXSetLineWidth(6, GX_TO_ZERO);
    GXSetPointSize(6, GX_TO_ZERO);
    GXEnableTexOffsets(GX_TEXCOORD0, 0, 0);
    GXEnableTexOffsets(GX_TEXCOORD1, 0, 0);
    GXEnableTexOffsets(GX_TEXCOORD2, 0, 0);
    GXEnableTexOffsets(GX_TEXCOORD3, 0, 0);
    GXEnableTexOffsets(GX_TEXCOORD4, 0, 0);
    GXEnableTexOffsets(GX_TEXCOORD5, 0, 0);
    GXEnableTexOffsets(GX_TEXCOORD6, 0, 0);
    GXEnableTexOffsets(GX_TEXCOORD7, 0, 0);
    identity_mtx[0][0] = 1.0f;
    identity_mtx[0][1] = 0.0f;
    identity_mtx[0][2] = 0.0f;
    identity_mtx[0][3] = 0.0f;
    identity_mtx[1][0] = 0.0f;
    identity_mtx[1][1] = 1.0f;
    identity_mtx[1][2] = 0.0f;
    identity_mtx[1][3] = 0.0f;
    identity_mtx[2][0] = 0.0f;
    identity_mtx[2][1] = 0.0f;
    identity_mtx[2][2] = 1.0f;
    identity_mtx[2][3] = 0.0f;
    GXLoadPosMtxImm(identity_mtx, GX_PNMTX0);
    GXLoadNrmMtxImm(identity_mtx, GX_PNMTX0);
    GXSetCurrentMtx(GX_PNMTX0);
    GXLoadTexMtxImm(identity_mtx, GX_IDENTITY, GX_MTX3x4);
    GXLoadTexMtxImm(identity_mtx, GX_PTIDENTITY, GX_MTX3x4);
    GXSetViewport(0.0f, 0.0f, rmode->fbWidth, rmode->xfbHeight, 0.0f, 1.0f);
    GXSetProjectionv(lbl_8012AD14);
    GXSetCoPlanar(FALSE);
    GXSetCullMode(GX_CULL_BACK);
    GXSetClipMode(GX_CLIP_ENABLE);
    GXSetScissor(0, 0, rmode->fbWidth, rmode->efbHeight);
    GXSetScissorBoxOffset(0, 0);
    GXSetNumChans(0);
    GXSetChanCtrl(GX_COLOR0A0, FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetChanAmbColor(GX_COLOR0A0, black);
    GXSetChanMatColor(GX_COLOR0A0, white);
    GXSetChanCtrl(GX_COLOR1A1, FALSE, GX_SRC_REG, GX_SRC_VTX, GX_LIGHT_NULL, GX_DF_NONE, GX_AF_NONE);
    GXSetChanAmbColor(GX_COLOR1A1, black);
    GXSetChanMatColor(GX_COLOR1A1, white);
    GXInvalidateTexAll();
#if VERSION != VERSION_PAL
    gx->nextTexRgn = 0;
    gx->nextTexRgnCI = 0;
#endif
    GXSetTexRegionCallback(__GXDefaultTexRegionCallback);
    GXSetTlutRegionCallback(__GXDefaultTlutRegionCallback);

#if VERSION == VERSION_PAL
    GXInitTexObj(&tex_obj, DefaultTexData, 4, 4, GX_TF_IA8, GX_CLAMP, GX_CLAMP, 0);
    GXLoadTexObj(&tex_obj, GX_TEXMAP0);
    GXLoadTexObj(&tex_obj, GX_TEXMAP1);
    GXLoadTexObj(&tex_obj, GX_TEXMAP2);
    GXLoadTexObj(&tex_obj, GX_TEXMAP3);
    GXLoadTexObj(&tex_obj, GX_TEXMAP4);
    GXLoadTexObj(&tex_obj, GX_TEXMAP5);
    GXLoadTexObj(&tex_obj, GX_TEXMAP6);
    GXLoadTexObj(&tex_obj, GX_TEXMAP7);
#endif

    GXSetTevOrder(GX_TEVSTAGE0, GX_TEXCOORD0, GX_TEXMAP0, GX_COLOR0A0);
    GXSetTevOrder(GX_TEVSTAGE1, GX_TEXCOORD1, GX_TEXMAP1, GX_COLOR0A0);
    GXSetTevOrder(GX_TEVSTAGE2, GX_TEXCOORD2, GX_TEXMAP2, GX_COLOR0A0);
    GXSetTevOrder(GX_TEVSTAGE3, GX_TEXCOORD3, GX_TEXMAP3, GX_COLOR0A0);
    GXSetTevOrder(GX_TEVSTAGE4, GX_TEXCOORD4, GX_TEXMAP4, GX_COLOR0A0);
    GXSetTevOrder(GX_TEVSTAGE5, GX_TEXCOORD5, GX_TEXMAP5, GX_COLOR0A0);
    GXSetTevOrder(GX_TEVSTAGE6, GX_TEXCOORD6, GX_TEXMAP6, GX_COLOR0A0);
    GXSetTevOrder(GX_TEVSTAGE7, GX_TEXCOORD7, GX_TEXMAP7, GX_COLOR0A0);
    GXSetTevOrder(GX_TEVSTAGE8, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevOrder(GX_TEVSTAGE9, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevOrder(GX_TEVSTAGE10, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevOrder(GX_TEVSTAGE11, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevOrder(GX_TEVSTAGE12, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevOrder(GX_TEVSTAGE13, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevOrder(GX_TEVSTAGE14, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);
    GXSetTevOrder(GX_TEVSTAGE15, GX_TEXCOORD_NULL, GX_TEXMAP_NULL, GX_COLOR_NULL);

    GXSetNumTevStages(1);
    GXSetTevOp(GX_TEVSTAGE0, GX_REPLACE);
    GXSetAlphaCompare(GX_ALWAYS, 0, GX_AOP_AND, GX_ALWAYS, 0);
    GXSetZTexture(GX_ZT_DISABLE, GX_TF_Z8, 0);

    for (i = GX_TEVSTAGE0; i < GX_MAX_TEVSTAGE; i++) {
        GXSetTevKColorSel((GXTevStageID)i, GX_TEV_KCSEL_1_4);
        GXSetTevKAlphaSel((GXTevStageID)i, GX_TEV_KASEL_1);
        GXSetTevSwapMode((GXTevStageID)i, GX_TEV_SWAP0, GX_TEV_SWAP0);
    }

    GXSetTevSwapModeTable(GX_TEV_SWAP0, GX_CH_RED, GX_CH_GREEN, GX_CH_BLUE, GX_CH_ALPHA);
    GXSetTevSwapModeTable(GX_TEV_SWAP1, GX_CH_RED, GX_CH_RED, GX_CH_RED, GX_CH_ALPHA);
    GXSetTevSwapModeTable(GX_TEV_SWAP2, GX_CH_GREEN, GX_CH_GREEN, GX_CH_GREEN, GX_CH_ALPHA);
    GXSetTevSwapModeTable(GX_TEV_SWAP3, GX_CH_BLUE, GX_CH_BLUE, GX_CH_BLUE, GX_CH_ALPHA);

    for (i = GX_TEVSTAGE0; i < GX_MAX_TEVSTAGE; i++)
        GXSetTevDirect((GXTevStageID)i);

    GXSetNumIndStages(0);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE0, GX_ITS_1, GX_ITS_1);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE1, GX_ITS_1, GX_ITS_1);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE2, GX_ITS_1, GX_ITS_1);
    GXSetIndTexCoordScale(GX_INDTEXSTAGE3, GX_ITS_1, GX_ITS_1);

    GXSetFog(GX_FOG_NONE, 0.0f, 1.0f, 0.1f, 1.0f, black);
    GXSetFogRangeAdj(FALSE, 0, NULL);
    GXSetBlendMode(GX_BM_NONE, GX_BL_SRCALPHA, GX_BL_INVSRCALPHA, GX_LO_CLEAR);
    GXSetColorUpdate(TRUE);
    GXSetAlphaUpdate(TRUE);
    GXSetZMode(TRUE, GX_LEQUAL, TRUE);
    GXSetZCompLoc(TRUE);
    GXSetDither(TRUE);
    GXSetDstAlpha(FALSE, 0);
    GXSetPixelFmt(GX_PF_RGB8_Z24, GX_ZC_LINEAR);
    GXSetFieldMask(TRUE, TRUE);
    GXSetFieldMode(rmode->field_rendering,
                   ((rmode->viHeight == 2 * rmode->xfbHeight) ? (GXBool)1 : (GXBool)0));

    GXSetDispCopySrc(0, 0, rmode->fbWidth, rmode->efbHeight);
    GXSetDispCopyDst(rmode->fbWidth, rmode->efbHeight);
    GXSetDispCopyYScale((f32)(rmode->xfbHeight) / (f32)(rmode->efbHeight));
    GXSetCopyClamp((GXFBClamp)(GX_CLAMP_TOP | GX_CLAMP_BOTTOM));
    GXSetCopyFilter(rmode->aa, rmode->sample_pattern, TRUE, rmode->vfilter);
    GXSetDispCopyGamma(GX_GM_1_0);
    GXSetDispCopyFrame2Field(GX_COPY_PROGRESSIVE);
    GXClearBoundingBox();

    GXPokeColorUpdate(TRUE);
    GXPokeAlphaUpdate(TRUE);
    GXPokeDither(FALSE);
    GXPokeBlendMode(GX_BM_NONE, GX_BL_ZERO, GX_BL_ONE, GX_LO_SET);
    GXPokeAlphaMode(GX_ALWAYS, 0);
    GXPokeAlphaRead(GX_READ_FF);
    GXPokeDstAlpha(FALSE, 0);
    GXPokeZMode(TRUE, GX_ALWAYS, TRUE);

    GXSetGPMetric(GX_PERF0_NONE, GX_PERF1_NONE);
    GXClearGPMetric();
}
