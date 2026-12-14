/* Boot picture: drawn for a few frames at start-up. */
#include "types.h"
#include "dolphin/gx.h"

typedef struct GXColor {
    u8 r, g, b, a;
} GXColor;

typedef f32 Mtx44[4][4];

extern void *lbl_801A6D00;

extern u32 fn_800728A8(s32, s32, s32, s32);
extern void *OSGetArenaLo(void);
extern void *OSGetArenaHi(void);
extern void OSSetArenaLo(u32);
extern void OSSetArenaHi(void *);
s32 fn_80005E0C(void);
extern void fn_8006FD1C(void);
extern s32 fn_8006FDEC(void);
extern void fn_8006FEFC(void);
extern u32 GXInvalidateTexAll(u32);
extern u32 GXInitTexObj(u32, void *, u32, u32, u32, u32, u32, u32);
extern void fn_800723F8(void);
extern void fn_8007245C(u32);
extern void fn_80074788(u32);
extern void fn_80074660(u32);
extern void fn_80073678(u32);
extern void fn_80073898(u32);
extern void fn_80073C6C(s32);
extern void fn_80072EDC(s32, s32);
extern void fn_800745A4(u32, s32, s32, u32, u32, u32);
extern void fn_800734A8(u32, s32, s32, s32);
extern void fn_80072AB0(s32, s32, s32);
extern void fn_80072C24(s32, s32, s32, s32, s32);
extern void fn_80072D64(s32, s32, s32, s32, u8, s32);
extern void fn_80072CC4(s32, s32, s32, s32, s32);
extern void fn_80072E20(s32, s32, s32, s32, u8, s32);
extern void fn_800747D0(u32, u32, s32, s32, u32, s32, s32);
extern void GXSetTevColor(s32, GXColor);
extern void fn_80074918(u8, s32, u8);
extern void GXSetFog(s32, f32, f32, f32, f32, GXColor);
extern void fn_80072864(u32);
extern void lbl_8006D758(void);
extern void GXLoadPosMtxImm(void *, u32);
extern void C_MTXOrtho(Mtx44, f32, f32, f32, f32, f32, f32);
extern void fn_800737E4(Mtx44, s32);
extern void fn_80073778(void *, s32);
extern void GXBegin(u32, u32, u32);

void fn_80005AD0(u32 arg0);
void fn_80005B10(void *arg0);

/* Boot picture (640x448x2 CMPR-like texture blocks, extracted from the disc at split time). */
#pragma explicit_zero_data on
__declspec(section ".data") u8 lbl_80095EC0[0x8C000] __attribute__((aligned(32))) = {
#include "assets/lbl_80095EC0.inc"
};
#pragma explicit_zero_data reset

u8 *lbl_801A63D0 = lbl_80095EC0;
u8 lbl_8015B920[0x20]; /* GXTexObj */
u8 lbl_801A66D0[8];

void fn_80005A08(void) {
    s32 var_r31;
    s32 var_r30_2;
    s32 var_r30;
    void *temp_r29;
    void *temp_r28;

    temp_r29 = OSGetArenaLo();
    temp_r28 = OSGetArenaHi();
    fn_80005AD0((u32)(lbl_8015B920));
    var_r30 = 0;
    do {
        fn_80005E0C();
        var_r30 += 1;
    } while (var_r30 < 0x14);
    var_r30_2 = 0;
    do {
        fn_8006FD1C();
        fn_80005B10(lbl_8015B920);
        fn_80005E0C();
        fn_80005E0C();
        fn_8006FDEC();
        fn_8006FEFC();
        var_r30_2 += 1;
    } while (var_r30_2 < 5);
    var_r31 = 0;
    do {
        fn_80005E0C();
        var_r31 += 1;
    } while (var_r31 < 0x14);
    OSSetArenaLo((u32)(temp_r29));
    OSSetArenaHi(temp_r28);
}

void fn_80005AD0(u32 arg0) {
    u32 t0;
    t0 = GXInitTexObj(arg0, lbl_801A63D0, 640, 480, 14, 0, 0, 0);
    GXInvalidateTexAll(t0);
}

void fn_80005B10(void *arg0) {
    Mtx44 mtx;
    GXColor color = {0, 255, 0, 255};
    f32 cx = 320.0f;
    f32 cy = 240.0f;
    f64 l, t, r, b;

    fn_800723F8();
    fn_8007245C(0x2200);
    fn_800723F8();
    fn_80074788(0);
    fn_80074660(1);
    fn_80073678(1);
    fn_80073898(0);
    fn_80073C6C(0);
    fn_80072EDC(0, 0);
    fn_800745A4(0, 1, 4, 60, 0, 125);
    fn_800734A8(0, 0, 0, 255);
    fn_80072AB0(0, 0, 0);
    fn_80072C24(0, 15, 2, 8, 4);
    fn_80072D64(0, 0, 0, 0, 1, 0);
    fn_80072CC4(0, 7, 1, 4, 2);
    fn_80072E20(0, 0, 0, 0, 1, 0);
    fn_800747D0(4, 0, 0, 0, 0, 2, 2);
    GXSetTevColor(1, color);
    fn_80074918(1, 1, 1);
    fn_800728A8(1, 4, 5, 0);
    {
        GXColor fog = {0, 0, 0, 0};

        GXSetFog(0, 0.0f, 100.0f, 0.0f, 100.0f, fog);
    }
    fn_80072864(2);
    lbl_8006D758();
    GXLoadPosMtxImm(lbl_801A6D00, 0);
    C_MTXOrtho(mtx, 0.0f, 480.0f, 0.0f, 640.0f, 0.0f, 20000.0f);
    fn_800737E4(mtx, 1);
    color.r = 255;
    color.g = 255;
    color.b = 255;
    color.a = 255;
    GXSetTevColor(1, color);
    color.r = 0;
    color.g = 0;
    color.b = 0;
    color.a = 0;
    GXSetTevColor(2, color);
    fn_80073778(arg0, 0);
    GXBegin(128, 7, 4);

    l = cx - 320.0;
    r = 320.0 + cx;
    t = cy - 240.0;
    b = 240.0 + cy;

    GX_WRITE_F32(l);
    GX_WRITE_F32(t);
    GX_WRITE_F32(-0.5f);
    GX_WRITE_F32(0.0f);
    GX_WRITE_F32(0.0f);
    GX_WRITE_F32(r);
    GX_WRITE_F32(t);
    GX_WRITE_F32(-0.5f);
    GX_WRITE_F32(1.0f);
    GX_WRITE_F32(0.0f);
    GX_WRITE_F32(r);
    GX_WRITE_F32(b);
    GX_WRITE_F32(-0.5f);
    GX_WRITE_F32(1.0f);
    GX_WRITE_F32(1.0f);
    GX_WRITE_F32(l);
    GX_WRITE_F32(b);
    GX_WRITE_F32(-0.5f);
    GX_WRITE_F32(0.0f);
    GX_WRITE_F32(1.0f);
}

/* The cache/paired-single timing loop is a CodeWarrior asm function in the original
 * (mfibatu and ps_sub in counted loops over a small-data buffer, no compiler frame). */
asm s32 fn_80005E0C(void) {
    nofralloc
    la r3, lbl_801A66D0(r13)
    li r0, 0x32
    addis r3, r3, 0x4000
    li r4, 0x0
    mtctr r0
L_80005E20:
    mr r0, r3
    li r5, 0xc8
L_80005E28:
    stw r5, 0x0(r3)
    subic. r5, r5, 0x1
    bne L_80005E28
    li r5, 0x76c
L_80005E38:
    add r0, r0, r0
    add r0, r0, r0
    add r0, r0, r0
    add r0, r0, r0
    add r0, r0, r0
    add r0, r0, r0
    add r0, r0, r0
    subic. r5, r5, 0x1
    bne L_80005E38
    li r5, 0x76c
L_80005E60:
    mfibatu r0, 0
    ps_sub f0, f0, f0
    mfibatu r0, 0
    ps_sub f1, f1, f1
    subic. r5, r5, 0x1
    bne- L_80005E60
    mr r0, r3
    li r5, 0xc8
L_80005E80:
    stw r5, 0x0(r3)
    subic. r5, r5, 0x1
    bne L_80005E80
    li r5, 0x76c
L_80005E90:
    add r0, r0, r0
    add r0, r0, r0
    add r0, r0, r0
    add r0, r0, r0
    add r0, r0, r0
    add r0, r0, r0
    add r0, r0, r0
    subic. r5, r5, 0x1
    bne L_80005E90
    li r5, 0x76c
L_80005EB8:
    mfibatu r0, 0
    ps_sub f0, f0, f0
    mfibatu r0, 0
    ps_sub f1, f1, f1
    subic. r5, r5, 0x1
    bne- L_80005EB8
    addi r4, r4, 0x1
    bdnz L_80005E20
    blr
}

