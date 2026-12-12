/* Retained Japan/PAL compiler inputs pending a verified whole-TU regional build. */
#include "types.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/font.h"
#include "runtime/va_list.h"
#include "font.h"

typedef struct FontParams {
    u8 unk_00[0x30];
    u32 unk_30;
    f32 unk_34;
    u8 unk_38[0x58 - 0x38];
} FontParams;
extern void *lbl_801A6D00;
extern void fn_80072C24(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern void fn_80072CC4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern f32 fn_1_519AC(u32);
extern void DCFlushRange(void *, u32);
extern void GXInitTexObj(void *, void *, u16, u16, u32, u32, u32, u8);
extern void GXInitTexObjLOD(void *, u32, u32, f32, f32, f32, u8, u8, u32);
extern void fn_80073778(void *obj, s32 index);
extern void OSReport(const char *format, ...);
extern u8 *lbl_801A66CC;
extern s32 fn_1_4EC74(FontParams *);
extern u16 fn_1_48690(u32 unused);
extern u16 fn_1_486C4(u32 value);
extern void fn_80038F10(f32* out);
extern u16 fn_1_A5D88(void);
extern u16 fn_1_A5DB0(void);
extern const f32 lbl_1_rodata_2770;
extern const f32 lbl_1_rodata_276C;
extern const f32 lbl_1_rodata_2754;
extern void mathutil_mtxA_rotate_z(s16 arg0);
extern u32 GXLoadTexMtxImm(u32, u32, u32);
extern size_t strlen(const char *str);
extern int sprintf(char *s, const char *format, ...);
extern void C_MTXPerspective(f32 *out, f32 a1, f32 a2, f32 a3, f32 a4);
extern void C_MTXOrtho(void *, f32, f32, f32, f32, f32, f32);
extern void fn_1_50190(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f);
extern s32 fn_1_A5DC4();
extern f32 lbl_1_rodata_2788[6];
extern f32 fn_1_519FC(f32 value);
extern f32 fn_1_51AC0(f32 value);
extern f32 fn_1_51B84(f32 value);
extern f32 fn_1_51BFC(f32 value);
extern const f64 lbl_1_rodata_2758;

/* fzgx:begin fn_1_4DC20 */
typedef struct {
    u32 words[23];
} FontStateCopy;

void fn_1_4DC20(void) {
    *(FontStateCopy *)&lbl_1_bss_4BB40 =
        *(FontStateCopy *)&lbl_1_bss_4B9CC;
    lbl_1_bss_4BB3C = 1;
}
/* fzgx:end fn_1_4DC20 */

/* fzgx:begin fn_1_4DC6C */
void fn_1_4DC6C(void) {
    lbl_1_bss_4B9CC = *(Obj_1_bss_4B9CC *)&lbl_1_bss_4BB40;
    lbl_1_bss_4BB3C = 0;
}
/* fzgx:end fn_1_4DC6C */

/* fzgx:begin fn_1_4DCB8 */
// Replaces the stored font state value and returns its previous value.
u32 fn_1_4DCB8(u32 value) {
    u32 old_value = lbl_1_bss_4B9CC.unk_58;
    lbl_1_bss_4B9CC.unk_58 = value;
    return old_value;
}
/* fzgx:end fn_1_4DCB8 */

/* fzgx:begin fn_1_4EC74 noprologue */
#include "types.h"
#include "rel/main_rel/font.h"
#include "font.h"

extern f32 fn_1_519AC(u32);
extern void DCFlushRange(void *, u32);
extern void GXInitTexObj(void *, void *, u16, u16, u32, u32, u32, u8);
extern void GXInitTexObjLOD(void *, u32, u32, f32, f32, f32, u8, u8, u32);
extern void fn_80073778(void *, s32);

/* the const packet lets MWCC (GC/2.x) load packet->flags ahead of the r31 save, as retail does */
s32 fn_1_4EC74(const FontDrawPacket *packet) {
    if (packet->flags & 0x2000000) {
        return 0;
    }
    DCFlushRange(packet->pixels,
                 (packet->height * (packet->width * fn_1_519AC(packet->format))));
    {
        u32 width = packet->width, height = packet->height;
        GXInitTexObj(lbl_1_bss_4E6B0, packet->pixels, width, height, packet->format, 0, 0, 0);
    }
    GXInitTexObjLOD(lbl_1_bss_4E6B0, 0, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0);
    fn_80073778(lbl_1_bss_4E6B0, 0);
    fn_1_4EDAC((FontDrawPacket *)packet, packet->width, packet->height);
    return 1;
}
/* fzgx:end fn_1_4EC74 */

/* fzgx:begin fn_1_50164 */
void fn_1_50164(f32 a, f32 b, f32 c, f32 d) {
    fn_1_50190(a, b, c, c, d, d);
}
/* fzgx:end fn_1_50164 */

/* fzgx:begin fn_1_50190 noprologue */
#include "types.h"
#include "font.h"

struct Pkt88 { u32 words[22]; };

extern const f64 lbl_1_rodata_2758;
extern u16 fn_1_48690(u32);
extern u16 fn_1_486C4(u32);
extern void fn_1_51678(FontDrawPacket *, u32, s16, s16, s16, s16);
extern int fn_1_4F734(FontDrawPacket *);

void fn_1_50190(void *arg0, f32 farg0, f32 farg1, f32 farg2, f32 farg3, f32 farg4, f32 farg5) {
    struct Pkt88 loc_8;
    f32 temp_f31;
    f32 var_f30;
    f32 temp_f29;
    f32 temp_f28;
    f32 temp_f27;
    f32 temp_f26;
    f32 temp_f25;
    f32 temp_f28_2;
    f32 temp_f30_2;
    f32 half;
    f32 temp_f24;
    f32 temp_f23;
    f32 inner_h;
    f32 var_f22;
    f32 temp_f30;
    u32 temp_r4;
    u32 temp_r0;
    u32 temp_r0_2;

    temp_f23 = fn_1_48690((*(u32 *)(arg0)));
    temp_f24 = (fn_1_486C4((*(u32 *)(arg0))) - farg4) - farg5;
    temp_f25 = (temp_f23 - farg2) - farg3;
    temp_f26 = (farg0 - farg2) - farg3;
    inner_h = (farg1 - farg4) - farg5;
    if (farg0 <= 0.0f || farg1 <= 0.0f || temp_f25 <= 0.0f || temp_f24 <= 0.0f || temp_f26 <= 0.0f || inner_h <= 0.0f || farg2 < 0.0f || farg3 < 0.0f || farg4 < 0.0f || farg5 < 0.0f) {
        return;
    }
    {
        temp_r4 = *(u32 *)((u8 *)(arg0) + 48);
        temp_r0 = temp_r4 & 3;
        switch (temp_r0) {
        case 1:
        default:
            var_f22 = *(f32 *)((u8 *)(arg0) + 4);
            break;
        case 2:
            half = farg0 / 2.0f;
            var_f22 = (*(f32 *)((u8 *)(arg0) + 4)) - half;
            break;
        case 3:
            var_f22 = (*(f32 *)((u8 *)(arg0) + 4)) - farg0;
            break;
        }
        temp_r0_2 = (temp_r4 >> 2U) & 3;
        switch (temp_r0_2) {
        case 1:
        default:
            var_f30 = *(f32 *)((u8 *)(arg0) + 8);
            break;
        case 2:
            half = farg1 / 2.0f;
            var_f30 = (*(f32 *)((u8 *)(arg0) + 8)) - half;
            break;
        case 3:
            var_f30 = (*(f32 *)((u8 *)(arg0) + 8)) - farg1;
            break;
        }
        loc_8 = *(struct Pkt88 *)(arg0);
        fn_1_51678((FontDrawPacket *)((FontDrawPacket *) &loc_8), (*(u32 *)(arg0)), (0), (0), farg2, farg4);
        (*(f32 *)((u8 *)(&loc_8) + 4)) = var_f22;
        (*(f32 *)((u8 *)(&loc_8) + 8)) = var_f30;
        (loc_8.words)[0xC] &= 0xFFFFFFF0;
        fn_1_4F734((FontDrawPacket *)((FontDrawPacket *) &loc_8));
        loc_8 = *(struct Pkt88 *)(arg0);
        fn_1_51678((FontDrawPacket *)((FontDrawPacket *) &loc_8), (*(u32 *)(arg0)), farg2, (0), temp_f25, farg4);
        temp_f29 = temp_f26;
        temp_f29 /= temp_f25;
        (*(f32 *)((u8 *)(&loc_8) + 8)) = var_f30;
        temp_f31 = var_f22 + farg2;
        (loc_8.words)[0xC] &= 0xFFFFFFF0;
        (*(f32 *)((u8 *)(&loc_8) + 4)) = temp_f31;
        (*(f32 *)((u8 *)(&loc_8) + 16)) *= temp_f29;
        fn_1_4F734((FontDrawPacket *)((FontDrawPacket *) &loc_8));
        loc_8 = *(struct Pkt88 *)(arg0);
        temp_f27 = farg2;
        temp_f27 += temp_f25;
        fn_1_51678((FontDrawPacket *)((FontDrawPacket *) &loc_8), (*(u32 *)(arg0)), temp_f27, (0), farg3, farg4);
        temp_f26 = temp_f26 + temp_f31;
        (*(f32 *)((u8 *)(&loc_8) + 8)) = var_f30;
        (*(f32 *)((u8 *)(&loc_8) + 4)) = temp_f26;
        (loc_8.words)[0xC] &= 0xFFFFFFF0;
        fn_1_4F734((FontDrawPacket *)((FontDrawPacket *) &loc_8));
        loc_8 = *(struct Pkt88 *)(arg0);
        fn_1_51678((FontDrawPacket *)((FontDrawPacket *) &loc_8), (*(u32 *)(arg0)), (0), farg4, farg2, temp_f24);
        temp_f28 = inner_h / temp_f24;
        (*(f32 *)((u8 *)(&loc_8) + 4)) = var_f22;
        temp_f30 = var_f30 + farg4;
        (loc_8.words)[0xC] &= 0xFFFFFFF0;
        (*(f32 *)((u8 *)(&loc_8) + 8)) = temp_f30;
        (*(f32 *)((u8 *)(&loc_8) + 20)) *= temp_f28;
        fn_1_4F734((FontDrawPacket *)((FontDrawPacket *) &loc_8));
        loc_8 = *(struct Pkt88 *)(arg0);
        fn_1_51678((FontDrawPacket *)((FontDrawPacket *) &loc_8), (*(u32 *)(arg0)), farg2, farg4, temp_f25, temp_f24);
        (*(f32 *)((u8 *)(&loc_8) + 4)) = temp_f31;
        (*(f32 *)((u8 *)(&loc_8) + 8)) = temp_f30;
        (*(f32 *)((u8 *)(&loc_8) + 16)) *= temp_f29;
        (*(f32 *)((u8 *)(&loc_8) + 20)) *= temp_f28;
        (loc_8.words)[0xC] &= 0xFFFFFFF0;
        fn_1_4F734((FontDrawPacket *)((FontDrawPacket *) &loc_8));
        loc_8 = *(struct Pkt88 *)(arg0);
        fn_1_51678((FontDrawPacket *)((FontDrawPacket *) &loc_8), (*(u32 *)(arg0)), temp_f27, farg4, farg3, temp_f24);
        (*(f32 *)((u8 *)(&loc_8) + 4)) = temp_f26;
        (*(f32 *)((u8 *)(&loc_8) + 8)) = temp_f30;
        (*(f32 *)((u8 *)(&loc_8) + 20)) *= temp_f28;
        (loc_8.words)[0xC] &= 0xFFFFFFF0;
        fn_1_4F734((FontDrawPacket *)((FontDrawPacket *) &loc_8));
        loc_8 = *(struct Pkt88 *)(arg0);
        temp_f28_2 = farg4 + temp_f24;
        fn_1_51678((FontDrawPacket *)((FontDrawPacket *) &loc_8), (*(u32 *)(arg0)), (0), temp_f28_2, farg2, farg5);
        temp_f30_2 = inner_h + temp_f30;
        (*(f32 *)((u8 *)(&loc_8) + 4)) = var_f22;
        (*(f32 *)((u8 *)(&loc_8) + 8)) = temp_f30_2;
        (loc_8.words)[0xC] &= 0xFFFFFFF0;
        fn_1_4F734((FontDrawPacket *)((FontDrawPacket *) &loc_8));
        loc_8 = *(struct Pkt88 *)(arg0);
        fn_1_51678((FontDrawPacket *)((FontDrawPacket *) &loc_8), (*(u32 *)(arg0)), farg2, temp_f28_2, temp_f25, farg5);
        (*(f32 *)((u8 *)(&loc_8) + 4)) = temp_f31;
        (*(f32 *)((u8 *)(&loc_8) + 8)) = temp_f30_2;
        (*(f32 *)((u8 *)(&loc_8) + 16)) *= temp_f29;
        (loc_8.words)[0xC] &= 0xFFFFFFF0;
        fn_1_4F734((FontDrawPacket *)((FontDrawPacket *) &loc_8));
        loc_8 = *(struct Pkt88 *)(arg0);
        fn_1_51678((FontDrawPacket *)((FontDrawPacket *) &loc_8), (*(u32 *)(arg0)), temp_f27, temp_f28_2, farg3, farg5);
        (*(f32 *)((u8 *)(&loc_8) + 4)) = temp_f26;
        (*(f32 *)((u8 *)(&loc_8) + 8)) = temp_f30_2;
        (loc_8.words)[0xC] &= 0xFFFFFFF0;
        fn_1_4F734((FontDrawPacket *)((FontDrawPacket *) &loc_8));
    }
}

/* fzgx:end fn_1_50190 */

/* fzgx:begin fn_1_51990 */
// Copy the font state value and enable the corresponding object flag.
void fn_1_51990(void *obj) {
    *(u32 *)((u8 *)obj + 0x4c) = lbl_1_bss_4C678;
    *(u32 *)((u8 *)obj + 0x30) |= 0x01000000;
}
/* fzgx:end fn_1_51990 */

/* fzgx:begin fn_1_519FC */
typedef struct {
    f32 width;
    u8 pad0[4];
    f32 height;
    u8 pad1[8];
} FontViewport;

f32 fn_1_519FC(f32 value) {
    FontViewport viewport;
    f32 width;
    f32 height;

    fn_80038F10( (f32*)(&viewport));

    width = viewport.width;
    height = viewport.height;

    return value * height / fn_1_A5D88()
         + lbl_1_rodata_2770 * width / fn_1_A5D88();
}
/* fzgx:end fn_1_519FC */

/* fzgx:begin fn_1_51AC0 */
typedef struct {
    u8 unk0[4];
    f32 value0;
    u8 unk10[4];
    f32 value1;
    u8 tail[8];
} FnData;

f32 fn_1_51AC0(f32 value) {
    f32 input = value;
    f32 value0;
    f32 value1;
    f32 part;
    f32 denom;
    f32 result;
    FnData data;

    fn_80038F10( (f32*)(&data));
    value0 = data.value0;
    value1 = data.value1;
    denom = ((u32)fn_1_A5DB0() & 0xffff);
    part = lbl_1_rodata_276C * value0 / denom;
    denom = ((u32)fn_1_A5DB0() & 0xffff);
    result = input * value1 / denom;
    return result + part;
}
/* fzgx:end fn_1_51AC0 */

/* fzgx:begin fn_1_51B84 */
typedef struct Fn151B84Tmp {
    u8 unk[8];
    f32 value;
    u8 rest[12];
} Fn151B84Tmp;

f32 fn_1_51B84(f32 value) {
    Fn151B84Tmp tmp;
    f32 factor;
    f32 input;
    input = value;
    fn_80038F10( (f32*)(&tmp));
    factor = tmp.value;
    return input * factor / fn_1_A5D88();
}
/* fzgx:end fn_1_51B84 */

/* fzgx:begin fn_1_51BFC */
typedef struct {
    u8 pad[0x0c];
    f32 value;
    u8 tail[8];
} Fn51BFCData;

f32 fn_1_51BFC(f32 value) {
    Fn51BFCData data;
    f32 factor;

    fn_80038F10( (f32*)(&data));
    factor = data.value;
    return value * factor / ((u32)fn_1_A5DB0() & 0xffff);
}
/* fzgx:end fn_1_51BFC */

/* fzgx:begin fn_1_51C74 */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec4;

typedef struct {
    Vec4 value;
    u32 pad[2];
} Temp;


typedef struct {
    u8 pad0[0xc];
    f32 x;
    f32 y;
    u8 pad1[4];
    f32 z;
    f32 w;
} fn_1_51C74_FontData;

void fn_1_51C74(fn_1_51C74_FontData *obj) {
    f32 a0;
    f32 fzgx_live;
    f32 fzgx_live_;
    f32 fzgx_live__;
    Temp t0;
    Temp t1;
    Temp t2;
    f32 a1;
    Temp t3;
    f32 x;
    f32 b1;
    f32 w;
    struct { f32 value; } b0;
    f32 fzgx_live___;
    f32 y;
    f32 b2;
    f32 a2;

    fzgx_live___ = obj->x;
    fzgx_live = fzgx_live___;
    x = fzgx_live;
    fn_80038F10( (f32*)(Vec4 *)(&t0.value));
    fzgx_live__ = t0.value.x;
    fzgx_live_ = fzgx_live__;
    a0 = fzgx_live_;
{
    f32 z;
    b0.value = t0.value.z;
    obj->x = (((x) * b0.value)) / ((u32)fn_1_A5D88() & 0xffff)
        + lbl_1_rodata_2770 * a0 / ((u32)fn_1_A5D88() & 0xffff);

    y = obj->y;
    fn_80038F10( (f32*)(Vec4 *)(&t1.value));
    a1 = t1.value.y;
    b1 = t1.value.w;
    obj->y = ((y) * b1) / ((u32)fn_1_A5DB0() & 0xffff)
        + lbl_1_rodata_276C * a1 / ((u32)fn_1_A5DB0() & 0xffff);

    z = obj->z;
    fn_80038F10( (f32*)(Vec4 *)(&t2.value));
    a2 = t2.value.z;
    obj->z = z * a2 / ((u32)fn_1_A5D88() & 0xffff);
}

    w = obj->w;
    fn_80038F10( (f32*)(Vec4 *)(&t3.value));
    b2 = t3.value.w;
    obj->w = w * b2 / ((u32)fn_1_A5DB0() & 0xffff);
}
/* fzgx:end fn_1_51C74 */

/* fzgx:begin fn_1_51E60 */
typedef struct FontParams_fn_1_51E60 {
    u8 unk_00[0x30];
    u32 unk_30;
    f32 unk_34;
    u8 unk_38[0x58 - 0x38];
} FontParams_fn_1_51E60;

typedef struct fn_1_4EB74_FontObject_fn_1_51E60 {
    u32 unk_0;
    u8 pad_4[0x2c];
    u32 unk_30;
} fn_1_4EB74_FontObject_fn_1_51E60;

typedef struct fn_1_54668_node_fn_1_51E60 {
    struct fn_1_54668_node_fn_1_51E60 *next;
    void *data;
} fn_1_54668_node_fn_1_51E60;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3_fn_1_51E60;

typedef struct fn_1_547F8_node_fn_1_51E60 {
    struct fn_1_547F8_node_fn_1_51E60 *next;
    void (*callback)(struct fn_1_547F8_node_fn_1_51E60 *);
} fn_1_547F8_node_fn_1_51E60;

typedef struct fn_1_563E4_FontState_fn_1_51E60 {
    u8 pad_00[8];
    f32 scale;
    u8 pad_0C[6];
    u8 enabled;
    u8 color;
    u32 value;
    f32 x;
    f32 y;
    u8 pad_20[4];
    u32 state;
} fn_1_563E4_FontState_fn_1_51E60;

typedef struct State_fn_1_51E60 {
    FontDrawPacket *current;
    s32 warned;
    u8 unk_8[0x2028];
    s32 override_enabled, override_value;
    u32 texture[8];
} State_fn_1_51E60;

typedef struct Config_fn_1_51E60 {
    u32 capacity;
    FontDrawPacket *packets;
    u8 unk_8[0x44];
    char warning[1];
} Config_fn_1_51E60;

typedef struct ImageInfo_fn_1_51E60 {
    u8 unk_0[8];
    u16 width, height;
    u32 unk_C;
} ImageInfo_fn_1_51E60;

typedef struct Images_fn_1_51E60 {
    u32 unk_0;
    ImageInfo_fn_1_51E60 *info;
    u32 unk_8;
    u32 (*textures)[8];
} Images_fn_1_51E60;

typedef struct Resource_fn_1_51E60 {
    s32 loaded;
    u8 unk_4[0x1c];
    Images_fn_1_51E60 *images;
    u32 unk_24;
} Resource_fn_1_51E60;

struct fn_1_530C8_lbl_1_rodata_282C_fn_1_51E60 {
    f32 unk_0;
};

struct FzgxCopy_88_fn_1_51E60 { u32 words[22]; };
extern void *lbl_801A6D00;
extern void DCFlushRange(void *, u32);
extern void GXInitTexObj(void *, void *, u16, u16, u32, u32, u32, u8);
extern void GXInitTexObjLOD(void *, u32, u32, f32, f32, f32, u8, u8, u32);
extern void OSReport(const char *format, ...);
extern u8 *lbl_801A66CC;
extern void mathutil_mtxA_rotate_z(s16 arg0);
extern u32 GXLoadTexMtxImm(u32, u32, u32);
extern size_t strlen(const char *str);
extern int sprintf(char *s, const char *format, ...);
extern void C_MTXPerspective(f32 *out, f32 a1, f32 a2, f32 a3, f32 a4);
extern void C_MTXOrtho(void *, f32, f32, f32, f32, f32, f32);



static inline f32 fn_1_51E60_x(f32 x) {
    f32 viewport[6];
    f32 left;
    f32 width;

    fn_80038F10(viewport);
    left = viewport[0];
    width = viewport[2];
    return x * width / fn_1_A5D88() + 640.0f * left / fn_1_A5D88();
}

static inline f32 fn_1_51E60_y(f32 y) {
    f32 viewport[6];
    f32 top;
    f32 height;

    fn_80038F10(viewport);
    top = viewport[1];
    height = viewport[3];
    return y * height / fn_1_A5DB0() + 480.0f * top / fn_1_A5DB0();
}

static inline f32 fn_1_51E60_w(f32 w) {
    f32 viewport[6];
    f32 width;

    fn_80038F10(viewport);
    width = viewport[2];
    return w * width / fn_1_A5D88();
}

static inline f32 fn_1_51E60_h(f32 h) {
    f32 viewport[6];
    f32 height;

    fn_80038F10(viewport);
    height = viewport[3];
    return h * height / fn_1_A5DB0();
}

void fn_1_51E60(FontDrawPacket *src) {
    FontDrawPacket packet;

    packet = *src;
    packet.x = fn_1_51E60_x(packet.x);
    packet.y = fn_1_51E60_y(packet.y);
    packet.scale_x = fn_1_51E60_w(packet.scale_x);
    packet.scale_y = fn_1_51E60_h(packet.scale_y);
    fn_1_4F734(&packet);
}
/* fzgx:end fn_1_51E60 */

/* fzgx:begin fn_1_52070 */
void fn_1_52070(u32 value) {
    lbl_1_bss_4E6A8 = 1;
    lbl_1_bss_4E6AC = value;
}
/* fzgx:end fn_1_52070 */

/* fzgx:begin fn_1_52088 */
void fn_1_52088(void) {
    lbl_1_bss_4E6A8 = 0;
    lbl_1_bss_4E6AC = 0;
}
/* fzgx:end fn_1_52088 */

/* fzgx:begin fn_1_520A0 */
void fn_1_520A0(void) {
    u32 value_a;
    u32 value_b;

    value_a = lbl_1_bss_4E6A8;
    value_b = lbl_1_bss_4E6AC;
    lbl_1_bss_646E0 = value_a;
    lbl_1_bss_646E4 = value_b;
}
/* fzgx:end fn_1_520A0 */

/* fzgx:begin fn_1_520CC */
void fn_1_520CC(void) {
    u32 value_a;
    u32 value_b;

    value_a = lbl_1_bss_646E0;
    value_b = lbl_1_bss_646E4;
    lbl_1_bss_4E6A8 = value_a;
    lbl_1_bss_4E6AC = value_b;
}
/* fzgx:end fn_1_520CC */

/* fzgx:begin fn_1_520F8 */
f32 fn_1_520F8(s32 value) {
    s32 base;
    f32 scaled;

    if ((s8)fn_1_A5DC4(value) && (*(s32 *)&lbl_1_bss_4E6A8) != 0) {
        base = lbl_1_bss_4E6AC;
        scaled = (value - base) * lbl_1_rodata_2788[0];
        return base + scaled;
    }
    return value;
}
/* fzgx:end fn_1_520F8 */

/* fzgx:begin fn_1_521B8 */
// Convert a font value to its scaled coordinate when the font system is active.
f32 fn_1_521B8(s32 value) {
    if ((s8)fn_1_A5DC4(value) && (s32)lbl_1_bss_4E6A8 != 0) {
        return lbl_1_rodata_2788[0] * value;
    }

    return value;
}
/* fzgx:end fn_1_521B8 */

/* fzgx:begin fn_1_52250 */
struct fn_1_52250_Arg0 {
    u8 pad_0[0x54];
    f32 unk_54;
};

struct fn_1_52250_Arg1 {
    f32 unk_0;
    u8 pad_4[0x8];
    f32 unk_C;
};

void fn_1_52250(struct fn_1_52250_Arg0 *arg0, struct fn_1_52250_Arg1 *arg1) {
    f32 addend;
    f32 current;

    current = arg1->unk_0;
    addend = arg0->unk_54;
    current = current + addend;
    arg1->unk_0 = current;
    current = arg1->unk_C;
    current = current + addend;
    arg1->unk_C = current;
}
/* fzgx:end fn_1_52250 */

/* fzgx:begin fn_1_52270 */
struct Color {
    u8 r, g, b, a;
};

extern void fn_800371F8(s32 id, struct Color color);

/* the packet is only read: a const parameter lets MWCC load its fields before the LR save, as retail does */
void fn_1_52270(const FontDrawPacket *packet) {
    struct Color add;
    struct Color color;

    color.r = packet->color.r;
    color.g = packet->color.g;
    color.b = packet->color.b;
    color.a = 255.0f * packet->alpha;
    add.r = packet->color_add.r;
    add.g = packet->color_add.g;
    add.b = packet->color_add.b;
    add.a = 0;
    fn_800371F8(1, color);
    fn_800371F8(2, add);
    fn_80072C24(0, 4, 2, 8, 15);
    fn_80072CC4(0, 7, 7, 7, 1);
}
/* fzgx:end fn_1_52270 */

/* fzgx:begin fn_1_539CC */
typedef struct FrameColor {
    u8 r, g, b, a;
} FrameColor;

#pragma fp_contract off
FrameColor fn_1_539CC(const FrameColor *a, const FrameColor *b, f32 t) {
    FrameColor color;
    color.r = a->r * t + b->r * ((lbl_1_rodata_2754) - t);
    color.g = a->g * t + b->g * ((lbl_1_rodata_2754) - t);
    color.b = a->b * t + b->b * ((lbl_1_rodata_2754) - t);
    color.a = a->a * t + b->a * ((lbl_1_rodata_2754) - t);
    return color;
}
#pragma fp_contract reset
/* fzgx:end fn_1_539CC */

/* fzgx:begin fn_1_53FE4 noprologue */
#include "font.h"

extern const struct fn_1_53FE4_lbl_1_rodata_2754_pool {
    f32 unk_0;
} lbl_1_rodata_2754;

extern const struct fn_1_53FE4_lbl_1_rodata_2868_pool {
    f32 unk_0;
} lbl_1_rodata_2868;
extern u16 fn_1_486C4(u32);
extern u16 fn_1_48690(u32);
extern int fn_1_4F734(FontDrawPacket *);

typedef struct {
    u32 p;
    u8 pad[0xC];
    f32 f10, f14, f18, f1c, f20, f24;
} Fn53Obj;

void fn_1_53FE4(void *arg, u8 idx) {
    u32 p;
    s16 h;
    s16 w;
    f32 iw;
    f32 ih;
    s16 x;
    s16 y;
    Fn53Obj *obj;
    obj = (Fn53Obj *)arg;
    p = obj->p;
    x = (idx % 10) * 20;
    y = (idx / 10) * 20;
    w = fn_1_486C4(p);
    h = fn_1_48690(p);
    ih = lbl_1_rodata_2754.unk_0 / h;
    iw = lbl_1_rodata_2754.unk_0 / w;
    obj->f10 = obj->f10 * (lbl_1_rodata_2868.unk_0 * ih);
    obj->f14 = obj->f14 * (lbl_1_rodata_2868.unk_0 * iw);
    obj->f18 = x * ih;
    obj->f1c = y * iw;
    obj->f20 = ih * (x + 20);
    obj->f24 = iw * (y + 20);
    fn_1_4F734((FontDrawPacket *)obj);
}
/* fzgx:end fn_1_53FE4 */
