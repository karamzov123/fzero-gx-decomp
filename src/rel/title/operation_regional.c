/* Previously matched Japan/PAL units of operation.c, retained until that TU matches those releases as one unit. */
#include "types.h"
#include "rel/title/globals.h"
#include "rel/title/operation.h"
extern u8 lbl_1_bss_38460[0x54];
extern u8 lbl_1_data_1E5C0[0x34];
extern u32 lbl_801A6410;
extern s32 lbl_801A66A0;
extern s32 lbl_801A66B4;
extern f32 lbl_8_rodata_160[10];
extern f32 lbl_8_rodata_198;
extern u32 fn_1_412A0(u32);
extern u32 fn_1_3EB78(u32, u32, u32, u32);
extern u32 fn_1_3ED8C(u32, u32, u32, u32, u32, u32, u32);
extern void fn_8_663C(void);
extern void fn_1_3EF08(u8);
extern void fn_1_3EF8C(u8);
extern void fn_1_3EFF0(u32, u8);
extern void fn_1_3F02C(u32);
extern f32 lbl_8006D0B4(f32);
extern u8 lbl_8_data_9AB8[0x18];
extern void fn_8_C9A8(s32, s32, f32);
extern void GXGetProjectionv(f32 *);
extern void C_MTXOrtho(f32 (*)[4], f32, f32, f32, f32, f32, f32);
extern void fn_800737E4(f32 (*)[4], s32);
extern void fn_80072270(f32 *);
extern void fn_1_56000(s32, s32, s32);
extern void fn_1_14DE80(void *, void **, void **, s32, f32);
extern void lbl_8006DAEC(void);
extern void fn_1_14E054(void *, void *, s32, f32);
extern void lbl_8006DBE4(void);
extern void fn_1_14E198(void *, void *, s32, f32);
extern void lbl_8006DC20(void);
extern f32 lbl_8_rodata_2FC[27];
extern u32 fn_800371F8(u32, void *);
extern void fn_8003462C(u32, u32, u32);
extern void fn_8007245C(u32);
extern void fn_80072864(u32);
extern void fn_800728A8(s32, s32, s32, s32);
extern void fn_80072AB0(s32, s32, s32);
extern void fn_80072C24(s32, s32, s32, s32, s32);
extern void fn_80072CC4(u32, u32, u32, u32, u32);
extern void fn_80072D64(u32, u32, u32, u32, u32, u32);
extern void fn_80072E20(s32, s32, s32, s32, u8, s32);
extern void fn_800734A8(u32, s32, s32, s32);
extern void fn_80073678(u32);
extern void fn_80073C6C(s32);
extern void fn_80074660(u32);
extern void fn_80074788(u32);
extern void fn_800747D0(u32, u32, u32, u32, u32, u32, u32);
extern void fn_80074918(u8, s32, u8);
extern void fn_1_4965C(u8);
extern f32 lbl_8006D188(u32);
extern void fn_1_55FF0(f32);
extern u32 fn_1_D0790(void);
extern int fn_8_CF58(void);
extern int fn_8_CF60(void);
extern int fn_8_CF68(void);
extern s32 fn_8_CF70(void);
extern void fn_8_D020(void);

/* fzgx:begin fn_8_988C */
extern int sprintf(char *, const char *, ...);

struct fn_8_988C_ctx {
    u8 pad_0[0x8];
    u32 unk_8;
    u8 pad_C[0x130];
    u32 unk_13C[9];
    u32 unk_160[9];
    u32 unk_184[9];
    u32 unk_1A8[9];
    u32 unk_1CC[9][4];
    u32 unk_25C[9];
};

struct fn_8_988C_lbl_801A6410 {
    u32 unk_0;
};






extern u32 lbl_1_bss_970;
extern const f32 lbl_8_rodata_194;

extern s32 fn_1_45730(const char *, void *);
extern u32 fn_1_45B2C(void *);
extern u32 fn_1_4630(u32, u32, const char *, int);
extern void DCFlushRange(void *, u32);
extern void fn_1_458A0(void *, u32, u32, u32);
extern void fn_1_45850(void *);
extern void fn_80008BA8(u32, u32, u32);
extern void fn_1_A8F78(void);
extern void fn_1_4BB0(void);
extern void fn_8006CE1C(f32);

void fn_8_988C(void) {
    u32 data;
    u8 *ctx;
    u32 *src;
    u32 *v25C;
    u32 *v13C;
    u32 *v160;
    u32 *v184;
    u32 *v1A8;
    u32 *v1CC;
    u8 res[0x5c];
    u8 buf[0xfc];
    s32 i;
    u32 base;
    s32 j;
    u32 dest;

    data = (u32)(*(u8 (*)[])&lbl_8_data_7E50);
    ctx = (u8 *)&(*(struct fn_8_988C_ctx *)&lbl_8_bss_2A8);
    fn_1_A8F78();
    fn_1_4BB0();
    fn_8006CE1C(lbl_8_rodata_194);
    lbl_1_bss_970 = 1200;
    src = (u32 *)(data + 0xe14);
    v25C = (u32 *)(ctx + 0x25c);
    v13C = (u32 *)(ctx + 0x13c);
    v160 = (u32 *)(ctx + 0x160);
    v184 = (u32 *)(ctx + 0x184);
    v1A8 = (u32 *)(ctx + 0x1a8);
    v1CC = (u32 *)(ctx + 0x1cc);
    for (i = 0; i < 9; i++) {
        sprintf((char *)buf, (const char *)(data + 0xe78), src[0]);
        if (fn_1_45730((const char *)buf, res) != 0) {
            v25C[0] = fn_1_45B2C(res);
            v13C[0] = fn_1_4630((*(struct fn_8_988C_lbl_801A6410 *)&lbl_801A6410).unk_0, v25C[0], (const char *)(data + 0xc84), 2454);
            DCFlushRange((void *)v13C[0], v25C[0] + 32);
            fn_1_458A0(res, v13C[0], (v25C[0] + 31) & ~31, 0);
            fn_1_45850(res);
        }
        sprintf((char *)buf, (const char *)(data + 0xe90), src[0]);
        if (fn_1_45730((const char *)buf, res) != 0) {
            v160[0] = fn_1_4630((*(struct fn_8_988C_lbl_801A6410 *)&lbl_801A6410).unk_0, 0x620, (const char *)(data + 0xc84), 2472);
            v184[0] = fn_1_4630((*(struct fn_8_988C_lbl_801A6410 *)&lbl_801A6410).unk_0, 0x1fc, (const char *)(data + 0xc84), 2473);
            v1A8[0] = fn_1_4630((*(struct fn_8_988C_lbl_801A6410 *)&lbl_801A6410).unk_0, 0x194, (const char *)(data + 0xc84), 2474);
            for (j = 0; j < 4; j++) {
                v1CC[j] = fn_1_4630((*(struct fn_8_988C_lbl_801A6410 *)&lbl_801A6410).unk_0, 0xc0, (const char *)(data + 0xc84), 2476);
            }
            fn_1_458A0(res, *(u32 *)(ctx + 0x8), (fn_1_45B2C(res) + 31) & ~31, 0);
            fn_1_45850(res);
            base = *(u32 *)(ctx + 0x8);
            fn_80008BA8(v160[0], base, 0x5a0);
            fn_80008BA8(v184[0], base + 0x5a0, 0x1fc);
            dest = base + 0x79c;
            for (j = 0; j < 4; j++) {
                fn_80008BA8(v1CC[j], dest, 0xc0);
                dest += 0xc0;
            }
            fn_80008BA8(v1A8[0], dest, 0x194);
        }
        src += 2;
        v25C++;
        v13C++;
        v160++;
        v184++;
        v1A8++;
        v1CC += 4;
    }
}
/* fzgx:end fn_8_988C */
