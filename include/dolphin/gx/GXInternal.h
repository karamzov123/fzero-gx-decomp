#ifndef DOLPHIN_GX_GXINTERNAL_H
#define DOLPHIN_GX_GXINTERNAL_H

#include "dolphin/gx/GXStruct.h"
#include "types.h"
#include "dolphin/gx/GXPriv.h"

/* dol/gx/GXAttr.c */
void GXSetVtxDesc(GXAttr attr, GXAttrType type);
void GXSetVtxDescv(const GXVtxDescList *attrPtr);
void __GXSetVCD(void);
void __GXCalculateVLim(void);
void GXGetVtxDesc(GXAttr attr, GXAttrType* type);
void GXGetVtxDescv(GXVtxDescList *vcd);
void GXClearVtxDesc(void);
void GXSetVtxAttrFmt(GXVtxFmt vtxfmt, GXAttr attr, GXCompCnt cnt, GXCompType type, u8 frac);
void GXSetVtxAttrFmtv(GXVtxFmt vtxfmt, const GXVtxAttrFmtList* list);
void __GXSetVAT(void);
void GXGetVtxAttrFmtv(GXVtxFmt vat, GXVtxAttrFmtList *fmt);
void GXSetArray(GXAttr attr, void *base_ptr, u8 stride);
void GXSetTexCoordGen2(GXTexCoordID dst_coord, GXTexGenType func, GXTexGenSrc src_param, u32 mtx, GXBool normalize, u32 pt_texmtx);
void GXSetNumTexGens(u8 nTexGens);
/* dol/gx/GXBump.c */
void GXSetTevIndirect(GXTevStageID tev_stage, GXIndTexStageID ind_stage, GXIndTexFormat format, GXIndTexBiasSel bias_sel,
    GXIndTexMtxID matrix_sel, GXIndTexWrap wrap_s, GXIndTexWrap wrap_t, GXBool add_prev, GXBool utc_lod,
    GXIndTexAlphaSel alpha_sel);
void GXSetIndTexMtx(GXIndTexMtxID mtx_id, const f32 offset[2][3], s8 scale_exp);
void GXSetIndTexCoordScale(GXIndTexStageID ind_state, GXIndTexScale scale_s, GXIndTexScale scale_t);
void GXSetIndTexOrder(GXIndTexStageID ind_stage, GXTexCoordID tex_coord, GXTexMapID tex_map);
void GXSetNumIndStages(u8 nIndStages);
void GXSetTevDirect(GXTevStageID tevStage);
void __GXUpdateBPMask(void);
void __GXSetIndirectMask(u32 mask);
void __GXFlushTextureState(void);
/* dol/gx/GXDisplayList.c */
void GXBeginDisplayList(void *start, u32 size);
u32 GXEndDisplayList(void);
/* dol/gx/GXDraw.c */
void GXDrawCylinder(u8 numEdges);
void GXDrawSphere(u8 numMajor, u8 numMinor);
/* dol/gx/GXFifo.c */
void GXInitFifoBase(GXFifoObj* fifo, void* base, u32 size);
void GXInitFifoPtrs(GXFifoObj* fifo, void* readPtr, void* writePtr);
void GXSetCPUFifo(GXFifoObj* fifo);
void GXSetGPFifo(GXFifoObj* fifo);
void GXSaveCPUFifo(GXFifoObj* fifo);
void __GXSaveCPUFifoAux(__GXFifoObj *realFifo);
void GXGetGPStatus(GXBool* overhi, GXBool* underlow, GXBool* readIdle, GXBool* cmdIdle, GXBool* brkpt);
void GXGetFifoPtrs(GXFifoObj* fifo, void** readPtr, void** writePtr);
GXBreakPtCallback GXSetBreakPtCallback(GXBreakPtCallback callback);
void __GXFifoInit(void);
GXFifoObj* GXGetCPUFifo(void);
GXFifoObj* GXGetGPFifo(void);
/* dol/gx/GXFrameBuf.c */
void GXSetDispCopySrc(u16 left, u16 top, u16 wd, u16 ht);
void GXSetTexCopySrc(u16 left, u16 top, u16 wd, u16 ht);
void GXSetDispCopyDst(u16 wd, u16 ht);
void GXSetTexCopyDst(u16 wd, u16 ht, GXTexFmt fmt, GXBool mipmap);
void GXSetDispCopyFrame2Field(GXCopyMode mode);
void GXSetCopyClamp(GXFBClamp clamp);
u32 GXSetDispCopyYScale(f32 vscale);
void GXSetCopyClear(GXColor clear_clr, u32 clear_z);
void GXSetDispCopyGamma(GXGamma gamma);
void GXCopyDisp(void* dest, GXBool clear);
void GXCopyTex(void* dest, GXBool clear);
void GXClearBoundingBox(void);
/* dol/gx/GXGeometry.c */
void __GXSetDirtyState(void);
void __GXSendFlushPrim(void);
void GXSetLineWidth(u8 width, GXTexOffset texOffsets);
void GXSetPointSize(u8 pointSize, GXTexOffset texOffsets);
void GXEnableTexOffsets(GXTexCoordID coord, u8 line_enable, u8 point_enable);
void GXSetCullMode(GXCullMode mode);
void GXSetCoPlanar(GXBool enable);
void __GXSetGenMode(void);
/* dol/gx/GXInit.c */
GXFifoObj *GXInit(void *base, u32 size);
/* dol/gx/GXLight.c */
void GXLoadLightObjImm(void *light_obj, u32 light_id);
void GXSetChanAmbColor(GXChannelID chan, GXColor amb_color);
void GXSetChanMatColor(GXChannelID chan, GXColor mat_color);
void GXSetNumChans(u8 nChans);
void GXSetChanCtrl(GXChannelID chan, GXBool enable, GXColorSrc amb_src, GXColorSrc mat_src, u32 light_mask, GXDiffuseFn diff_fn,
    GXAttnFn attn_fn);
/* dol/gx/GXMisc.c */
void GXSetMisc(GXMiscToken token, u32 val);
void GXResetWriteGatherPipe(void);
void __GXAbort(void);
void GXSetDrawSync(u16 token);
void GXSetDrawDone(void);
void GXPokeAlphaMode(GXCompare func, u8 threshold);
void GXPokeAlphaRead(GXAlphaReadMode mode);
void GXPokeAlphaUpdate(GXBool update_enable);
void GXPokeBlendMode(GXBlendMode type, GXBlendFactor src_factor, GXBlendFactor dst_factor, GXLogicOp op);
void GXPokeColorUpdate(GXBool update_enable);
void GXPokeDstAlpha(GXBool enable, u8 alpha);
void GXPokeDither(GXBool dither);
void GXPokeZMode(GXBool compare_enable, GXCompare func, GXBool update_enable);
void GXPeekARGB(u16 x, u16 y, u32* color);
void GXPeekZ(u16 x, u16 y, u32* z);
GXDrawSyncCallback GXSetDrawSyncCallback(GXDrawSyncCallback callback);
GXDrawDoneCallback GXSetDrawDoneCallback(GXDrawDoneCallback callback);
void __GXPEInit(void);
/* dol/gx/GXPerf.c */
void GXSetGPMetric(GXPerf0 perf0, GXPerf1 perf1);
void GXReadGPMetric(u32* cnt0, u32* cnt1);
void GXClearGPMetric(void);
void GXInitXfRasMetric(void);
void GXReadXfRasMetric(u32 *xf_wait_in, u32 *xf_wait_out, u32 *ras_busy, u32 *clocks);
/* dol/gx/GXPixel.c */
void GXSetFog(GXFogType type, f32 startz, f32 endz, f32 nearz, f32 farz, GXColor color);
void GXSetFogRangeAdj(GXBool enable, u16 center, const GXFogAdjTable *table);
void GXSetBlendMode(s32 type, s32 src_factor, s32 dst_factor, s32 op);
void GXSetColorUpdate(u8 enable);
void GXSetAlphaUpdate(u8 enable);
void GXSetZMode(u8 compare_enable, s32 func, u8 update_enable);
void GXSetZCompLoc(GXBool before_tex);
void GXSetPixelFmt(GXPixelFmt pix_fmt, GXZFmt16 z_fmt);
void GXSetDither(u8 enable);
void GXSetDstAlpha(u8 enable, u8 alpha);
void GXSetFieldMask(GXBool odd_mask, GXBool even_mask);
void GXSetFieldMode(GXBool field_mode, GXBool half_aspect_ratio);
/* dol/gx/GXStubs.c */
void __GXSetRange(f32 near_z, f32 side_x);
/* dol/gx/GXTev.c */
void GXSetTevOp(GXTevStageID stage, GXTevMode mode);
void GXSetTevColorIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
void GXSetTevAlphaIn(s32 stage, s32 a, s32 b, s32 c, s32 d);
void GXSetTevColorOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out_reg);
void GXSetTevAlphaOp(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out_reg);
void GXSetTevColor(s32 id, GXColor color);
void GXSetTevColorS10(s32 id, GXColorS10 color);
void GXSetTevKColor(s32 id, GXColor color);
void GXSetTevKColorSel(GXTevStageID stage, GXTevKColorSel sel);
void GXSetTevKAlphaSel(GXTevStageID stage, GXTevKAlphaSel sel);
void GXSetTevSwapMode(GXTevStageID stage, GXTevSwapSel ras_sel, GXTevSwapSel tex_sel);
void GXSetTevSwapModeTable(GXTevSwapSel table, GXTevColorChan red, GXTevColorChan green, GXTevColorChan blue, GXTevColorChan alpha);
void GXSetAlphaCompare(GXCompare comp0, u8 ref0, GXAlphaOp op, GXCompare comp1, u8 ref1);
void GXSetZTexture(GXZTexOp op, GXTexFmt fmt, u32 bias);
void GXSetTevOrder(GXTevStageID stage, GXTexCoordID coord, GXTexMapID map, GXChannelID color);
void GXSetNumTevStages(u8 nStages);
/* dol/gx/GXTexture.c */
u32 GXGetTexBufferSize(u16 width, u16 height, u32 format, GXBool mipmap, u8 max_lod);
void __GetImageTileCount(GXTexFmt format, u16 width, u16 height, u32 *a, u32 *b, u32 *c);
void GXInitTexObj(GXTexObj *obj, void *image_ptr, u16 width, u16 height, GXTexFmt format, GXTexWrapMode wrap_s,
    GXTexWrapMode wrap_t, GXBool mipmap);
void GXInitTexObjLOD(GXTexObj *obj, GXTexFilter min_filt, GXTexFilter mag_filt, f32 min_lod, f32 max_lod, f32 lod_bias,
    u8 bias_clamp, u8 do_edge_lod, GXAnisotropy max_aniso);
void GXInitTexObjData(GXTexObj* obj, void* image_ptr);
void GXGetTexObjAll(const GXTexObjAllView *data, u32 *out_image, u16 *out_width, u16 *out_height, u32 *out_value,
    u32 *out_flags_low, u32 *out_flags_high, u8 *out_mipmap);
GXBool GXGetTexObjMipMap(const GXTexObj *to);
void GXLoadTexObj(GXTexObj* obj, GXTexMapID id);
void GXInitTexCacheRegion(
    GXTexRegion *region, u8 is_32b_mipmap, u32 tmem_even, GXTexCacheSize size_even, u32 tmem_odd, GXTexCacheSize size_odd);
void GXInitTlutRegion(GXTlutRegion* region, u32 tmem_addr, GXTlutSize tlut_size);
GXTexRegionCallback GXSetTexRegionCallback(GXTexRegionCallback f);
GXTlutRegionCallback GXSetTlutRegionCallback(GXTlutRegionCallback f);
void __GXSetSUTexRegs(void);
void __GXSetTmemConfig(u32 config);
/* dol/gx/GXTransform.c */
void GXSetProjectionv(f32* values);
void GXLoadNrmMtxImm(const f32 mtx[3][4], u32 id);
void GXSetCurrentMtx(u32 value);
void GXSetScissor(u32 left, u32 top, u32 width, u32 height);
void GXSetScissorBoxOffset(s32 x, s32 y);
void GXSetClipMode(GXClipMode mode);
void __GXSetMatrixIndex(GXAttr index);

/* dol/gx/GXFifo.c */
extern __GXFifoObj *gx_cpu_fifo;
extern __GXFifoObj *gx_gp_fifo;
/* dol/gx/GXTransform.c */
void GXSetProjection(const Mtx44 proj, GXProjectionType type);

/* dol/gx/GXLight.c */
void GXInitLightColor(GXLightObj *lt_obj, GXColor color);
void GXInitLightPos(GXLightObj *lt_obj, f32 x, f32 y, f32 z);
void GXInitLightDir(GXLightObj *lt_obj, f32 nx, f32 ny, f32 nz);
void GXInitLightSpot(GXLightObj *lt_obj, f32 cutoff, GXSpotFn spot_func);
void GXInitLightDistAttn(GXLightObj *lt_obj, f32 ref_dist, f32 ref_br, GXDistAttnFn dist_func);
/* dol/gx/GXTexture.c */
u16 GXGetTexObjHeight(const GXTexObj *obj);
u16 GXGetTexObjWidth(const GXTexObj *obj);
u32 GXGetTexObjFmt(const GXTexObj *obj);
u32 GXGetTexObjData(const GXTexObj *obj);

#endif
