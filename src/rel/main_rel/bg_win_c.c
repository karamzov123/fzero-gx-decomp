/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "font.h"
#include "font_color.h"
#include "game/pad.h"
#include "version.h"

/* GFZJ01 lacks one entry of the image table below 0x941E, so its ids from 0x9420 on are one lower. */
#define BG_WIN_IMAGE(usa) VERSION_SELECT(usa, usa, (usa) - 1)

/* Per-player window state, 0x34 bytes. */
typedef struct {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2;
    u8 unk_3;
    u32 unk_4;
    u8 unk_8;
    u8 unk_9;
    u8 unk_A;
    u8 unk_B;
    u32 unk_C;
    u32 unk_10[8];
    f32 unk_30;
} BgWinPlayer;

typedef struct {
    u8 unk_0;
    u8 pad_1[0x2D];
} Obj_1_bss_26B1E;

extern u8 lbl_1_bss_26B18;
extern u8 lbl_1_bss_26B19;
extern u8 lbl_1_bss_26B1A;
extern Obj_1_bss_26B1E lbl_1_bss_26B1E;
extern u16 lbl_1_bss_50EC[10];

typedef struct {
    u32 unk_0;
    f32 unk_4;
    f32 unk_8;
    f32 unk_C;
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24;
    f32 unk_28;
    f32 unk_2C;
    u32 unk_30;
    u32 unk_34[9];
} WinPacket;
typedef struct { u8 m, s; u16 ms; u8 pad[0x14]; u16 valid; } Time;
struct fn_1_15EC40_Arg0 {
    u8 unk_0;
    u8 pad_1[7];
    u8 unk_8;
    u8 unk_9;
    u8 pad_A[2];
    u32 unk_C;
};
typedef struct {
    u8 pad_0[0x54];
    f32 unk_54;
} fn_1_15C4EC_Arg;
typedef struct { s32 x,y,w,h; } Strip;
typedef struct { Strip strips[6]; } Strips;
typedef struct { u8 pad[4]; s16 index; } Player;
typedef struct { u8 pad[0x24]; u32 times[4]; } PlayerRecord;
typedef struct { u32 words[14]; } Rank;
typedef void (*VertexCallback)(const FontDrawPacket *, FontVertex *);
struct fn_1_15E7F4_Copy88 { u32 a[22]; };
typedef s32 (*fn_1_15C36C_F_fn_1_5910)(void);
typedef void (*fn_1_15C36C_F_fn_80038F10)(f32 *values);
typedef void (*fn_1_15C36C_F_fn_1_15DFD4)(s32 index, u32 mask);
typedef s32 (*fn_1_15C36C_F_fn_1_485A8)(s32 value);
typedef void (*fn_1_15C36C_F_fn_1_49728)(s32 value);
typedef void * (*fn_1_15C6C0_F_fn_1_86254)(s32);
typedef s32 (*fn_1_15C6C0_F_fn_1_156218)(s16, void *, void *, void *);
typedef s32 (*fn_1_15C6C0_F_fn_1_F1B94)(void);
typedef s8 (*fn_1_15C6C0_F_fn_1_149FB4)(s32);
typedef void (*fn_1_15C6C0_F_fn_1_51564)(s16, s16, s16, s16, s16, s16);
typedef void (*fn_1_15DFD4_F_fn_1_49728)(int);
typedef void (*fn_1_15DFD4_F_fn_1_495C8)(int);
typedef void (*fn_1_15DFD4_F_fn_1_15DD7C)(u16);
typedef void (*fn_1_15DFD4_F_fn_1_A4C9C)(int, u8);
typedef u32 (*fn_1_15E44C_F_fn_1_435C)(u32 value);
typedef s32 (*fn_1_15E44C_F_fn_1_3F8C)(const void *, void *, void *, u32);
extern FontDrawPacket lbl_1_rodata_26F8;
extern void fn_1_4060(void);
extern void * fn_1_435C(void *);
extern void fn_1_15E220(u8 *value);
extern void fn_1_3F8C(void *, void *, void *, s32);
extern void fn_1_15E1E8(u8 *value);
extern u32 fn_1_5910(void);
extern void GXGetViewportv(void *);
extern void fn_1_15EFEC(s32);
extern void fn_1_15DFD4(int, int);
extern u32 fn_1_485A8(s32);
extern void fn_1_49410(void);
extern void fn_1_49728(u8);
extern void fn_1_1420A4(void);
extern void fn_80074188(u32 left, u32 top, u32 width, u32 height);
extern void * fn_1_86254(int);
extern u16 fn_1_486C4(u32);
extern s32 fn_1_156218(u32, void *, void *, void *);
extern u32 fn_1_F1B94(void);
extern f32 fn_1_51B84(f32);
extern f32 fn_1_51BFC(f32);
extern f32 fn_1_519FC(f32);
extern f32 fn_1_51AC0(f32);
extern void fn_1_15C5A4(const FontDrawPacket *, FontVertex *);
extern void fn_1_12EF80(s16, s16 *, s16 *);
extern void fn_1_128E8C(u32, Time *);
extern s32 fn_1_3F864(void);
extern void fn_1_A2D84(u32);
extern u32 fn_1_149FB4(s32);
extern void fn_1_A5244(u8);
extern void fn_1_51564(u16, u16, u16, u16, u16, u16);
extern void fn_1_5158C(FontDrawPacket *, u32, s16, s16);
extern f32 lbl_8006D21C(s32);
extern f32 lbl_8006D188(s32);
extern void fn_1_496FC(f32, f32);
extern void fn_1_495FC(void);
extern void fn_1_495C8(u8);
extern void fn_1_15DD7C(int);
extern void fn_1_15C6C0(s32, s32);
extern void fn_1_49614(void);
extern void fn_1_A4C9C(s32, u8);
extern u32 fn_1_58C4(void);
extern void fn_1_494DC(s16 index);
extern void fn_1_4955C(f32 value1, f32 value2);
extern void fn_1_495A0(f32 value);
extern void fn_1_495B0(u32 value);
extern f32 lbl_8006D0B4(f32);
extern void fn_1_15E7F4(void *arg0, s32 arg1);
extern void fn_1_15EC40(struct fn_1_15EC40_Arg0 *arg0);

f32 lbl_1_bss_8FD68[4][4];
BgWinPlayer lbl_1_bss_8FDA8[4];
f32 lbl_1_bss_8FE78;
u8 lbl_1_bss_8FE7C;
s32 lbl_1_bss_8FE80[8];
u32 lbl_1_bss_8FEA0;

void fn_1_15C36C(void) {
    s32 index;
    u8 mask;
    u8 flags;
    s32 hit;
    f32 values[4];
    f32 *output;

    index = ((fn_1_15C36C_F_fn_1_5910)fn_1_5910)();
    mask = 1 << index;
    if ((lbl_1_bss_3C30.unk_0 & 0x00000800) != 0) {
        return;
    }

    ((fn_1_15C36C_F_fn_80038F10)GXGetViewportv)(values);
    *((f32 *)&lbl_1_bss_8FD68 + ((4) * (index))) = (*((0) + (values)));
    output = (f32 *)&lbl_1_bss_8FD68;
    *(output + ((4) * (index)) + 1) = (*((1) + (values)));
    *(output + ((4) * (index)) + 2) = (*((2) + (values)));
    *(output + ((4) * (index)) + 3) = (*((3) + (values)));

    flags = lbl_1_bss_26B1E.unk_0 |
            lbl_1_bss_26B19 |
            lbl_1_bss_26B1A |
            lbl_1_bss_26B18;
    hit = flags & mask;

    if (hit != 0) {
        ((u32 *)&lbl_1_data_3D544)[index] &= VERSION_SELECT(0x3c2, 0x3c2, 0x3c0);
    }

    if (hit == 0) {
        BgWinPlayer *state = &lbl_1_bss_8FDA8[index];

        if ((state->unk_0 & 0x4) == 0) {
            fn_1_15EFEC(index);
        }
    }

    if ((lbl_1_bss_3C30.unk_0 & 0x8) != 0) {
        return;
    }

    if (hit != 0) {
        ((fn_1_15C36C_F_fn_1_15DFD4)fn_1_15DFD4)(index, mask);
    }

    if ((lbl_1_bss_3C30.unk_0 & 0x1000) == 0) {
        return;
    }
    if (((fn_1_15C36C_F_fn_1_485A8)fn_1_485A8)(0x97) == 0) {
        return;
    }
    if (lbl_1_bss_50EC[index] != 0) {
        return;
    }

    fn_1_49410();
    ((fn_1_15C36C_F_fn_1_49728)fn_1_49728)(1);
    fn_1_1420A4();
    ((fn_1_15C36C_F_fn_1_49728)fn_1_49728)(0);
}

/* the packet is only read: through a const pointer the GC/2.5 scheduler hoists the +0x54 load above the
 * saved-LR store, as retail does */
void fn_1_15C4EC(const fn_1_15C4EC_Arg *arg0) {
    s32 index = arg0->unk_54;

    fn_80074188(lbl_1_bss_8FD68[index][0], lbl_1_bss_8FD68[index][1], lbl_1_bss_8FD68[index][2],
                lbl_1_bss_8FD68[index][3]);
}

/* Vertex callback of the FontDrawPacket family (like fn_1_15C4EC). */
void fn_1_15C5A4(const FontDrawPacket *packet, FontVertex *v) {
    s32 index = packet->unk_54 / 1000000.0f;

    fn_80074188(lbl_1_bss_8FD68[index][0], lbl_1_bss_8FD68[index][1], lbl_1_bss_8FD68[index][2],
                lbl_1_bss_8FD68[index][3]);
    v[0].x += packet->unk_54 - (f32)(index * 1000000);
    v[1].x += packet->unk_54 - (f32)(index * 1000000);
}

/* WARNING: compiler-diff device, not original code: layout stub. Retail .rodata 0xDD68..0xDDBC holds a
   colour and twenty float literals that no function of this TU loads: most likely a stripped static
   helper defined here (it draws: 320x240 screen, 464, 255, 16384/32768 angles). */
static void bg_win_c_layout_rodata_DD68(FontColor *color, f32 *out, f32 x) {
    *color = (FontColor){0xFF, 0xFF, 0xFF, 0x00};
    out[0] = x + 320.0f;
    out[1] = x + 240.0f;
    out[2] = x + 1.0f;
    out[3] = x + 0.8f;
    out[4] = x + 464.0f;
    out[5] = x + 5.0f;
    out[6] = x + 0.7f;
    out[7] = x + 255.0f;
    out[8] = x + 3.3f;
    out[9] = x + 20.0f;
    out[10] = x + 0.5f;
    out[11] = x * 0.0f;
    out[12] = x + 800.0f;
    out[13] = x + 42.0f;
    out[14] = x + 30.0f;
    out[15] = x + 16384.0f;
    out[16] = x + 32768.0f;
    out[17] = x + 0.001f;
    out[18] = x + 3.0f;
    out[19] = x + 8.0f;
}

#define CLAMP(v, lo, hi) ((v) < (lo) ? (lo) : ((v) > (hi) ? (hi) : (v)))

#define CONVERT(p) \
    (p).scale_x = fn_1_51B84((p).scale_x); \
    (p).scale_y = fn_1_51BFC((p).scale_y); \
    (p).x = fn_1_519FC((p).x); \
    (p).y = fn_1_51AC0((p).y)

#define SET_COLOR(p, v) (p).color_add.r = (p).color_add.g = (p).color_add.b = (v)

#define SET_VALUE(p, v) ((p).unk_54 = (v))

static inline s32 fn_1_15C6C0_ordinal(s32 n) {
    s32 teen = 0;
    s32 last;
    n %= 100;
    if (n >= 10 && n <= 20) teen = 1;
    if (teen) return 3;
    teen = 0;
    last = n % 10;
    if (last >= 4 || last == 0) teen = 1;
    return teen ? 3 : last - 1;
}

#pragma opt_lifetimes off

void fn_1_15C6C0(s32 arg0, s32 arg1) {
    FontDrawPacket p;
    Strips strips = {{{0, 0, 75, 100}, {76, 0, 35, 100}, {152, 0, 75, 100}, {76, 0, 35, 100}, {228, 0, 75, 100}, {304, 0, 75, 100}}};
    Rank rank1, rank2, rank3;
    Rank rank4, rank5, rank6;
    Time time;
    s16 a, b;
    u8 digit;
    s32 number;
    u8 suffix;
    u32 record;
    s32 i;
    s32 height;
    s32 width;
    s32 x;
    s32 other;
    PlayerRecord *entry2;
    PlayerRecord *entry;
    s32 bad;
    s32 current;
    s32 work;
    s32 total;
    s32 best;
    u8 place;
    f32 fade, fade5, scale, stretch;
    u32 record2;
    s32 clamped;
    f32 fade4, stretch3, stretch4, stretch5;
    s32 start;
    s32 y;
    s32 otherY;
    s32 id;

    if (lbl_1_bss_3C30.unk_0 & 0x1000) return;
    if (lbl_1_bss_3C30.unk_5 == 2) start = 0;
    else if (lbl_1_bss_3C30.unk_0 & 0x4000000) start = 0;
    else start = 300;

    entry = (PlayerRecord *)((u8 *)&lbl_1_bss_3C30 + ((Player *)((fn_1_15C6C0_F_fn_1_86254)fn_1_86254)(arg1))->index * 0xA0 + 0xD4);
    height = (fn_1_486C4(0x941D) >> 1) & 0x7FFF;
    width = fn_1_486C4(0x941D);
    ((fn_1_15C6C0_F_fn_1_156218)fn_1_156218)(lbl_1_bss_3C30.unk_6, &rank1, &rank2, &rank3);
    if (rank1.words[0] > (record = entry->times[lbl_1_bss_3C30.unk_A7]) || record < lbl_1_bss_3C30.unk_1464) {
        if (lbl_1_bss_3C30.unk_5 == 2 && ((fn_1_15C6C0_F_fn_1_F1B94)fn_1_F1B94)()) {
            other = fn_1_486C4(BG_WIN_IMAGE(0x9420));
            y = (240.0f - (height / 2) - (width / 2));
            otherY = (240.0f + (height / 2) + (other / 2));
        } else {
            other = fn_1_486C4(0x941B);
            y = (240.0f - (height / 2) - (width / 2));
            otherY = (240.0f + (height / 2) + (other / 2));
        }
    } else {
        if (lbl_1_bss_3C30.unk_5 == 2 && ((fn_1_15C6C0_F_fn_1_F1B94)fn_1_F1B94)()) { y = 240; otherY = 0; }
        else { y = 240; otherY = 0; }
    }

    if (lbl_1_bss_3C30.unk_5 == 2 && ((fn_1_15C6C0_F_fn_1_F1B94)fn_1_F1B94)()) {
        work = 480 - arg0;
        fade = CLAMP(work / 120.0f, 0.0f, 1.0f);
        if (((fn_1_15C6C0_F_fn_1_F1B94)fn_1_F1B94)() == 1) {
            f32 amount = CLAMP(work / 10.0f, 0.0f, 1.0f);
            f32 growth;
            p = lbl_1_rodata_26F8;
            growth = 20.0f * (1.0f - amount);
            p.image = BG_WIN_IMAGE(0x9434);
            p.x = 320.0f;
            p.y = y;
            p.flags = 10;
            p.alpha = amount;
            stretch = 1.0f + growth;
            p.scale_x *= stretch;
            p.scale_y /= stretch;
            SET_COLOR(p, ((255.0f * growth) / 10.0f));
            CONVERT(p);
            fn_1_4F734(&p);
        } else {
            p = lbl_1_rodata_26F8;
            p.image = BG_WIN_IMAGE(0x9420);
            p.x = 320.0f;
            p.y = y;
            p.flags = 10;
            CONVERT(p);
            p.alpha = fade;
            fn_1_4F734(&p);
        }
    } else {
        total = 0;
        for (i = 0; i < 5; i++) {
            total += strips.strips[i].w;
            total++;
        }
        total += strips.strips[5].w;
        total += strips.strips[0].h * lbl_8006D21C(0xAAA);
        x = 320.0f - (total / 2);
        for (i = 0; i < 6; i++) {
            if (arg0 <= 480 - i * 5 && arg0 >= start) {
                f32 zoom;
                zoom = (f32)arg0 - (480 - (i + 1) * 5);
                if (zoom < 1.0f) {
                    if (zoom < 0.0f && zoom > -10.0f) {
                        zoom = 1.0f + (0.25f * lbl_8006D188(((32768.0f * -zoom) / 10.0f)));
                    } else {
                        zoom = 1.0f;
                    }
                }
                p = lbl_1_rodata_26F8;
                p.image = 0x941B;
                fn_1_51678(&p, p.image, strips.strips[i].x, strips.strips[i].y,
                           strips.strips[i].w, strips.strips[i].h);
                p.x = (x + strips.strips[i].w / 2);
                p.y = y;
                p.z = 100.0f - zoom;
                p.alpha = 1.0f - (0.5f * (zoom - 1.0f)) / 5.0f;
                if (arg0 < start + 10) {
                    stretch3 = 2.0f * (start + 10 - arg0);
                    p.scale_x *= stretch3;
                    p.scale_y /= stretch3;
                    SET_COLOR(p, ((255.0f * stretch3) / 10.0f));
                    p.alpha = 1.0f - stretch3 / 20.0f;
                }
                p.scale_x *= zoom;
                p.scale_y *= zoom;
                CONVERT(p);
                p.vertex_callback = (VertexCallback)fn_1_15C5A4;
                SET_VALUE(p, fn_1_51B84(strips.strips[i].h * lbl_8006D21C(0xAAA)) + (arg1 * 1000000));
                p.flags = 0x400000A;
                fn_1_4F734(&p);
                x += strips.strips[i].w;
                x++;
            }
        }
    }

    if (lbl_1_bss_3C30.unk_5 == 2) {
        entry2 = (PlayerRecord *)((u8 *)&lbl_1_bss_3C30 + ((Player *)((fn_1_15C6C0_F_fn_1_86254)fn_1_86254)(arg1))->index * 0xA0 + 0xD4);
        bad = 0;
        fn_1_12EF80(lbl_1_bss_3C30.unk_6, &a, &b);
        best = lbl_1_bss_3C30.unk_1464;
        fn_1_128E8C((u8)b, &time);
        current = time.s * 1000 + time.m * 60000 + time.ms;
        if (time.valid == 0 || current == 0x7FFFF) bad = 1;
        if (current > best) bad = 1;
        ((fn_1_15C6C0_F_fn_1_156218)fn_1_156218)(lbl_1_bss_3C30.unk_6, &rank4, &rank5, &rank6);
        if (rank4.words[0] > (record2 = entry2->times[lbl_1_bss_3C30.unk_A7])) {
            work = 1;
            id = 0x941D;
            if (fn_1_3F864()) {
                if (arg0 == 420) fn_1_A2D84(0xA9064900);
                if (arg0 == 360) fn_1_A2D84(0xA9064A00);
            }
        } else if (bad && record2 < lbl_1_bss_3C30.unk_1464) {
            work = 0;
        } else if (current > record2) {
            work = 0;
            if (fn_1_3F864() && arg0 == 420) fn_1_A2D84(0xA9072A00);
        } else {
            work = 0;
        }
        if (work && arg0 > start && arg0 < 480) {
            p = lbl_1_rodata_26F8;
            p.image = id;
            p.x = 320.0f;
            p.y = otherY;
            p.flags = 0x400000A;
            clamped = arg0 < 420 ? 420 : arg0 > 480 ? 480 : arg0;
            fade4 = (480 - clamped) / 60.0f;
            p.alpha = fade4;
            if (work == 1 && fade4 < 1.0f) {
                f32 amount = 1.0f - fade4;
                f32 growth = 1.0f + (10.0f * amount);
                p.x = 320.0f + (5120.0f * amount);
                p.scale_x *= growth;
                p.scale_y /= growth;
                p.alpha = fade4 / 1.5f;
            }
            if (arg0 < start + 10) {
                stretch4 = 2.0f * (start + 10 - arg0);
                p.scale_x *= stretch4;
                p.scale_y /= stretch4;
                SET_COLOR(p, ((255.0f * stretch4) / 10.0f));
                p.alpha = 1.0f - stretch4 / 20.0f;
            }
            CONVERT(p);
            p.vertex_callback = (VertexCallback)fn_1_15C4EC;
            SET_VALUE(p, arg1);
            fn_1_4F734(&p);
            if (work == 1 && p.alpha < 1.0f) {
                p.x = 320.0f - (5120.0f * (1.0f - p.alpha));
                p.x = fn_1_519FC(p.x);
                fn_1_4F734(&p);
            }
        }
    } else if (arg0 <= start) {
        place = ((fn_1_15C6C0_F_fn_1_149FB4)fn_1_149FB4)(arg1);
        number = place + 1;
        suffix = fn_1_15C6C0_ordinal(number);
        scale = 20.0f - (start - arg0);
        if (scale < 1.0f) scale = 1.0f;
        fade5 = 1.0f - (0.5f * (scale - 1.0f)) / 20.0f;
        if (arg0 == start - 5) fn_1_A5244(place);
        if (place < 3) {
            p = lbl_1_rodata_26F8;
            p.image = BG_WIN_IMAGE(0x9459);
            ((fn_1_15C6C0_F_fn_1_51564)fn_1_51564)(0, 0, 112, fn_1_486C4(p.image), 3, 1);
            fn_1_5158C(&p, p.image, place, 0);
            p.x = 320.0f;
            p.y = (((fn_1_486C4(p.image) >> 1) & 0x7FFF) + 144);
            p.scale_x *= scale;
            p.scale_y *= scale;
            p.alpha = fade5;
            p.flags = 0x400000B;
            CONVERT(p);
            p.vertex_callback = (VertexCallback)fn_1_15C4EC;
            SET_VALUE(p, arg1);
            fn_1_4F734(&p);

            p = lbl_1_rodata_26F8;
            p.image = BG_WIN_IMAGE(0x9424);
            ((fn_1_15C6C0_F_fn_1_51564)fn_1_51564)(0, 0, 120, fn_1_486C4(p.image), 3, 1);
            fn_1_5158C(&p, p.image, suffix, 0);
            p.x = 320.0f;
            p.y = 208.0f;
            p.scale_x *= scale;
            p.scale_y *= scale;
            p.alpha = fade5;
            p.flags = 0x4000005;
            CONVERT(p);
            p.vertex_callback = (VertexCallback)fn_1_15C4EC;
            SET_VALUE(p, arg1);
            fn_1_4F734(&p);
        } else if (place < 9) {
            p = lbl_1_rodata_26F8;
            p.image = BG_WIN_IMAGE(0x945A);
            ((fn_1_15C6C0_F_fn_1_51564)fn_1_51564)(0, 0, 112, (fn_1_486C4(p.image) >> 1) & 0x7FFF, 5, 2);
            fn_1_5158C(&p, p.image, number % 5, number / 5);
            p.x = 320.0f;
            p.y = (((fn_1_486C4(p.image) >> 1) & 0x7FFF) / 2 + 144);
            p.scale_x *= scale;
            p.scale_y *= scale;
            p.alpha = fade5;
            p.flags = 0x400000B;
            CONVERT(p);
            p.vertex_callback = (VertexCallback)fn_1_15C4EC;
            SET_VALUE(p, arg1);
            fn_1_4F734(&p);

            p = lbl_1_rodata_26F8;
            p.image = BG_WIN_IMAGE(0x9426);
            ((fn_1_15C6C0_F_fn_1_51564)fn_1_51564)(0, 0, 120, fn_1_486C4(p.image), 4, 1);
            fn_1_5158C(&p, p.image, suffix, 0);
            p.x = 320.0f;
            p.y = 208.0f;
            p.scale_x *= scale;
            p.scale_y *= scale;
            p.alpha = fade5;
            p.flags = 0x4000005;
            CONVERT(p);
            p.vertex_callback = (VertexCallback)fn_1_15C4EC;
            SET_VALUE(p, arg1);
            fn_1_4F734(&p);
        } else {
            p = lbl_1_rodata_26F8;
            p.image = BG_WIN_IMAGE(0x945A);
            ((fn_1_15C6C0_F_fn_1_51564)fn_1_51564)(0, 0, 112, (fn_1_486C4(p.image) >> 1) & 0x7FFF, 5, 2);
            digit = number % 10;
            fn_1_5158C(&p, p.image, digit % 5, digit / 5);
            p.x = 320.0f;
            p.y = (((fn_1_486C4(p.image) >> 1) & 0x7FFF) / 2 + 144);
            stretch5 = 0.9f * scale;
            p.scale_x *= stretch5;
            p.scale_y *= scale;
            p.flags = 0x400000A;
            CONVERT(p);
            p.vertex_callback = (VertexCallback)fn_1_15C4EC;
            SET_VALUE(p, arg1);
            fn_1_4F734(&p);

            p = lbl_1_rodata_26F8;
            p.image = BG_WIN_IMAGE(0x945A);
            ((fn_1_15C6C0_F_fn_1_51564)fn_1_51564)(0, 0, 112, (fn_1_486C4(p.image) >> 1) & 0x7FFF, 5, 2);
            digit = number / 10;
            fn_1_5158C(&p, p.image, digit % 5, digit / 5);
            p.x = 320.0f - (50.0f * scale);
            p.y = (((fn_1_486C4(p.image) >> 1) & 0x7FFF) / 2 + 144);
            p.scale_x *= stretch5;
            p.scale_y *= scale;
            p.flags = 0x400000B;
            CONVERT(p);
            p.vertex_callback = (VertexCallback)fn_1_15C4EC;
            SET_VALUE(p, arg1);
            fn_1_4F734(&p);

            p = lbl_1_rodata_26F8;
            p.image = BG_WIN_IMAGE(0x9426);
            ((fn_1_15C6C0_F_fn_1_51564)fn_1_51564)(0, 0, 120, fn_1_486C4(p.image), 4, 1);
            fn_1_5158C(&p, p.image, suffix, 0);
            p.x = 370.0f;
            p.y = 208.0f;
            p.scale_x *= scale;
            p.scale_y *= scale;
            p.alpha = fade5;
            p.flags = 0x4000005;
            CONVERT(p);
            p.vertex_callback = (VertexCallback)fn_1_15C4EC;
            SET_VALUE(p, arg1);
            fn_1_4F734(&p);
        }
    }
}

#pragma opt_lifetimes reset

#undef CLAMP
#undef CONVERT
#undef SET_COLOR
#undef SET_VALUE

void fn_1_15DD7C(int arg0) {
    WinPacket s;

    s = (*((WinPacket *)&lbl_1_rodata_26F8));

    if (lbl_1_bss_3C30.unk_0 & 0x8000) {
        return;
    }

    s.unk_4 = 320.0f;
    s.unk_8 = 240.0f;
    s.unk_0 = BG_WIN_IMAGE(0x942B);
    s.unk_30 = 10;

    if (fn_1_58C4() > 1 || lbl_1_bss_3C30.unk_13F6 == 0) {
        if (240.0f < arg0) {
            s.unk_2C = (arg0 - 240.0f) / 60.0f * 2.0f;
            if (s.unk_2C > 1.0f) {
                s.unk_2C = 1.0f;
            }
            s.unk_2C = 1.0f - s.unk_2C;
        } else {
            s.unk_2C = 1.0f;
        }
    } else {
        if (240.0f < arg0) {
            f32 u = (arg0 - 240.0f) / 60.0f;
            if (u > 1.0f) {
                u = 1.0f;
            }
            s.unk_2C = 1.0f - u;
        } else if (arg0 < 60.0f) {
            s.unk_2C = arg0 / 60.0f;
        } else {
            s.unk_2C = 1.0f;
        }
    }

    s.unk_14 = 1.0f;
    s.unk_10 = 1.0f;
    s.unk_4 = fn_1_519FC(s.unk_4);
    s.unk_8 = fn_1_51AC0(s.unk_8);
    s.unk_C = 2.0f;
    s.unk_10 = s.unk_10 * (fn_1_58C4() == 1 ? 1.0f : 0.8f);
    s.unk_14 = s.unk_14 * (fn_1_58C4() == 1 ? 1.0f : 0.8f);
    fn_1_4F734((FontDrawPacket *)&s);
}

void fn_1_15DFD4(int index, int flags) {
    int state;

    flags &= 0xff;
    if (lbl_1_bss_26B18 & flags) {
        state = 4;
    } else if (lbl_1_bss_26B1A & flags) {
        state = 2;
    } else if (lbl_1_bss_26B19 & flags) {
        state = 1;
    } else if (lbl_1_bss_26B1E.unk_0 & flags) {
        state = 3;
    } else {
        return;
    }

    if (lbl_1_bss_3C30.unk_0 & 0x1000) {
        lbl_1_bss_8FDA8[index].unk_B = 0;
    } else {
        lbl_1_bss_8FDA8[index].unk_B = 1;
    }

    fn_1_496FC(320.0f, 128.0f);
    fn_1_49410();
    ((fn_1_15DFD4_F_fn_1_49728)fn_1_49728)(1);
    fn_1_495FC();
    ((fn_1_15DFD4_F_fn_1_495C8)fn_1_495C8)(9);

    switch (state) {
    case 1: {
        u16 v = lbl_1_bss_50EC[index];
        if (lbl_1_bss_8FDA8[index].unk_B != 0) {
            ((fn_1_15DFD4_F_fn_1_15DD7C)fn_1_15DD7C)(v);
        }
        break;
    }
    case 2: {
        u16 v = lbl_1_bss_50EC[index];
        if (lbl_1_bss_8FDA8[index].unk_B != 0) {
            ((fn_1_15DFD4_F_fn_1_15DD7C)fn_1_15DD7C)(v);
        }
        break;
    }
    case 3:
        fn_1_15C6C0(lbl_1_bss_50EC[index], index);
        break;
    case 4: {
        u16 v = lbl_1_bss_50EC[index];
        if (lbl_1_bss_8FDA8[index].unk_B != 0) {
            ((fn_1_15DFD4_F_fn_1_15DD7C)fn_1_15DD7C)(v);
        }
        break;
    }
    }

    fn_1_49614();
    ((fn_1_15DFD4_F_fn_1_49728)fn_1_49728)(0);
    ((fn_1_15DFD4_F_fn_1_A4C9C)fn_1_A4C9C)(index, state);
}

f32 fn_1_15E1D0(u32 arg0) {
    return lbl_1_bss_8FDA8[arg0].unk_30;
}

void fn_1_15E1E8(u8 *value) {
    u8 state = *value;

    if (state == 0) {
        fn_1_4060();
    } else {
        *value = state - 1;
    }
}

void fn_1_15E220(u8 *value) {
    u8 state = *value;

    if (state == 0) {
        fn_1_4060();
    } else if (state != 0xff) {
        *value = state - 1;
    }
}

// Marks the indexed background-window entry as active.

void fn_1_15E260(s32 index) {
    lbl_1_bss_8FDA8[index].unk_0 |= 4;
}





void fn_1_15E27C(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        lbl_1_bss_8FDA8[i].unk_0 = 0;
        lbl_1_bss_8FDA8[i].unk_1 = 0;
        lbl_1_bss_8FDA8[i].unk_2 = 0;
        lbl_1_bss_8FDA8[i].unk_3 = 0;
        lbl_1_bss_8FDA8[i].unk_8 = 0;
        lbl_1_bss_8FDA8[i].unk_9 = 0;
        lbl_1_bss_8FDA8[i].unk_B = 0;
        lbl_1_bss_8FDA8[i].unk_A = 0;
        lbl_1_bss_8FDA8[i].unk_30 = 0.0f;
    }
    lbl_1_bss_8FE78 = 0.0f;
    lbl_1_bss_8FE7C = 0;
}

void fn_1_15E330(s32 index, u32 value, void *arg) {
    if (lbl_1_bss_3C30.unk_13F4 - lbl_1_bss_8FDA8[index].unk_8 < 4) {
        void *result;

        lbl_1_bss_8FDA8[index].unk_0 |= 8;
        lbl_1_bss_8FDA8[index].unk_C = value;
        result = ((void *)fn_1_435C( (void *)((u32)(void *)(arg))));
        fn_1_3F8C( "count_down_event", fn_1_15E1E8, (void *)(u8 *)(&lbl_1_bss_8FDA8[index].unk_9), 13);
        lbl_1_bss_8FDA8[index].unk_9 = 0x3c;
        fn_1_435C( (void *)((u32)(void *)(result)));
    }
}

// Records the selected window index and updates its value when the index is valid.

void fn_1_15E3E0(s32 index, u32 value) {
    s32 slot = (lbl_1_bss_3C30.unk_13F4 - 1) % 4;

    lbl_1_bss_8FE80[slot] = index;
    if (index != -1) {
        lbl_1_bss_8FDA8[index].unk_C = value;
    }
}

void fn_1_15E434(u32 value) {
    lbl_1_bss_8FE7C = 1;
    lbl_1_bss_8FEA0 = value;
}

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */









void fn_1_15E44C(void) {
    
    u8 state = lbl_1_bss_3C30.unk_13F5;
    s32 index = lbl_1_bss_8FE80[(state - 1) % 4];
    u32 value = lbl_1_bss_8FEA0;
    void *result;

    if (lbl_1_bss_8FE7C) {
        s32 count = lbl_1_bss_3C30.unk_13F4;
        lbl_1_bss_8FE7C = 0;
        if (count - state < 4 && index != -1) {
            s32 offset = index * 0x34;
            BgWinPlayer *entry = (BgWinPlayer *)((u8 *)lbl_1_bss_8FDA8 + offset);
            entry->unk_0 |= 0x10;
            result = (void *)((fn_1_15E44C_F_fn_1_435C)fn_1_435C)(value);
            ((fn_1_15E44C_F_fn_1_3F8C)fn_1_3F8C)("count_down_event", (void *)fn_1_15E1E8, &entry->unk_9, 13);
            (&lbl_1_bss_8FDA8[0].unk_9)[offset] = 0x3c;
            ((fn_1_15E44C_F_fn_1_435C)fn_1_435C)((u32)result);
        }
    }
}

// Initializes a background-window entry once, then marks it ready for reuse.

void fn_1_15E540(s32 index, void *arg) {
    if (!(lbl_1_bss_8FDA8[index].unk_0 & 1)) {
        void *value = ((void *)fn_1_435C( (void *)((u32)(void *)(arg))));

        fn_1_3F8C( "ex_time_cnt", fn_1_15E220, (void *)(u8 *)&lbl_1_bss_8FDA8[index].unk_1, 13);
        lbl_1_bss_8FDA8[index].unk_1 = 0xff;
        fn_1_435C( (void *)((u32)(void *)(value)));
        lbl_1_bss_8FDA8[index].unk_0 |= 1;
    }
}

// Initializes a background-window entry once, then marks it ready for reuse.

void fn_1_15E5E4(s32 index, void *arg) {
    BgWinPlayer *obj;
    s32 offset = index * 0x34;

    obj = (BgWinPlayer *)((u8 *)lbl_1_bss_8FDA8 + offset);
    if (!(obj->unk_0 & 2)) {
        void *value = fn_1_435C(arg);

        fn_1_3F8C("ex_time_cnt", fn_1_15E220, &obj->unk_2, 13);
        (&lbl_1_bss_8FDA8[0].unk_2)[offset] = 0xff;
        fn_1_435C(value);
        obj->unk_0 |= 2;
    }
}

void fn_1_15E688(s32 index, u32 value, u8 state, void *arg) {
    void *obj;
    BgWinPlayer *entry;

    obj = ((void *)fn_1_435C( (void *)((u32)(void *)(arg))));
    fn_1_3F8C("count_down_event", fn_1_15E1E8, &(&lbl_1_bss_8FDA8[0].unk_0)[index * 0x34] + 3, 13);
    (&lbl_1_bss_8FDA8[0].unk_0)[index * 0x34 + 3] = 0x5a;
    fn_1_435C( (void *)((u32)(void *)(obj)));
    entry = (BgWinPlayer *)((u8 *)lbl_1_bss_8FDA8 + index * 0x34);
    entry->unk_10[(state - 1) % 8] = value;
    entry->unk_4 = value;
    entry->unk_8 = state;
}

// Initializes the entry's 13-byte block, then marks it ready for reuse.

void fn_1_15E764(s32 index, void *arg) {
    void *value = ((void *)fn_1_435C( (void *)((u32)(void *)(arg))));

    fn_1_3F8C( "ex_time_cnt", fn_1_15E220, (void *)(u8 *)&lbl_1_bss_8FDA8[index].unk_A, 13);
    lbl_1_bss_8FDA8[index].unk_A = 0xff;
    fn_1_435C( (void *)((u32)(void *)(value)));
    lbl_1_bss_8FDA8[index].unk_A = 0xff;
}

/* WARNING: compiler-diff device, not original code: layout stub. Retail .rodata 0xDE54..0xDE64 (150.0f,
   0.125f, the unsigned int-to-float bias) precedes fn_1_15E7F4's templates though only fn_1_15EFEC's second
   banner uses them: most likely a stripped static helper (the banner fade) defined here. */
static void bg_win_c_layout_rodata_DE54(u8 t, f32 *out) {
    out[0] = 150.0f + 0.125f * t;
}

void fn_1_15E7F4(void *arg0, s32 arg1) {
    f32 v0;
    f32 v1;
    f32 v3;
    f32 v4;
    f32 v6;
    u32 v5;
    u32 v7;
    u32 v8;
    u32 v9;
    u32 v10;
    u32 v11;
    u32 v12;
    u32 v5_2;
    u32 v13;
    f32 v26;
    f32 d;
    void *v16, *v15;
    f32 v19;
    f32 v20;
    f32 v21;
    s32 v22;
    f32 v23;
    f32 v24;
    f32 v25;
    f32 offset;
    struct fn_1_15E7F4_Copy88 loc_58;
    if (*((u8 *)arg0 + 2) == 255) {
        if (fn_1_3F864() != 0) fn_1_A2D84(0xA9061700);
        *(u8 *)((u8 *)arg0 + 2) = 120;
    }
    loc_58 = *(struct fn_1_15E7F4_Copy88 *)&(*((u32 *)&lbl_1_rodata_26F8));
    (loc_58.a)[0] = 0x941A;
    *(f32 *)((u8 *)&loc_58 + 4) = fn_1_519FC((320.0f));
    *(f32 *)((u8 *)&loc_58 + 8) = fn_1_51AC0((150.0f));
    *(f32 *)((u8 *)&loc_58 + 12) = (0.00100000005f);
    v0 = fn_1_58C4() == 1 ? (1.0f) : (0.800000012f);
    *(f32 *)((u8 *)&loc_58 + 16) *= v0;
    v1 = fn_1_58C4() == 1 ? (1.0f) : (0.800000012f);
    v3 = *(f32 *)((u8 *)&loc_58 + 20) * v1;
    (loc_58.a)[12] = 0x400000A;
    *(f32 *)((u8 *)&loc_58 + 20) = v3;
    *(f32 *)((u8 *)&loc_58 + 84) = (f32)arg1;
    (loc_58.a)[20] = (u32)fn_1_15C4EC;
    if (*((u8 *)arg0 + 2) > 110) {
        u32 colors[4] = {15, 7, 13, 5};
        f32 uvs[16] = {0.0f, 0.0f, 0.5f, 0.5f, 0.0f, 0.5f, 0.5f, 1.0f, 0.5f, 0.0f, 1.0f, 0.5f, 0.5f, 0.5f, 1.0f, 1.0f};

        v4 = (0.5f);
        v6 = v3 * v4;
        v4 = *(f32 *)((u8 *)&loc_58 + 16) * v4;
        *(f32 *)((u8 *)&loc_58 + 16) = v4;
        *(f32 *)((u8 *)&loc_58 + 20) = v6;
{
    s32 v14;
        v16 = uvs;
        v15 = colors;
        for (v14 = 0; v14 < 4; v14++) {
            f32 a;
            v5 = *(u32 *)v15;
            *(f32 *)((u8 *)&loc_58 + 24) = *(f32 *)v16;
            *(f32 *)((u8 *)&loc_58 + 28) = *(f32 *)((u8 *)v16 + 4);
            *(f32 *)((u8 *)&loc_58 + 32) = *(f32 *)((u8 *)v16 + 8);
            *(f32 *)((u8 *)&loc_58 + 36) = *(f32 *)((u8 *)v16 + 12);
            (loc_58.a)[12] = v5 | 0x4000000;
            v19 = (1.0f) - (120 - *((u8 *)arg0 + 2)) / (10.0f);
            v20 = (40.0f) * v19;
            offset = (350.0f) * v19;
            if (v14 & 1) v20 = -v20;
            if (v14 & 2) offset = -offset;
            *(f32 *)((u8 *)&loc_58 + 4) = fn_1_519FC((320.0f) - offset);
            *(f32 *)((u8 *)&loc_58 + 8) = fn_1_51AC0((150.0f) - v20);
            fn_1_4F734((FontDrawPacket *)&loc_58);
            v16 = (u8 *)v16 + 16;
            v15 = (u8 *)v15 + 4;
        }
}
    } else {
        if (*((u8 *)arg0 + 2) < 16) {
            v4 = lbl_8006D188((s16)((16 - *((u8 *)arg0 + 2)) << 11));
            v21 = (1.0f);
            v4 = (1.39999998f) * v4;
            if (v4 > v21) v4 = v21;
            v22 = ((255.0f) * v4);
            *(u8 *)((u8 *)&loc_58 + 62) = v22;
            *(u8 *)((u8 *)&loc_58 + 61) = v22;
            *(u8 *)((u8 *)&loc_58 + 60) = v22;
        }
        v5_2 = *((u8 *)arg0 + 2);
        if (v5_2 < 10) {
            v23 = (1.0f);
            v24 = v5_2 / (10.0f);
            *(f32 *)((u8 *)&loc_58 + 44) = v24;
            v25 = (v23 - v24) * (v23 - v24);
            v4 = ((90.0f) * v25);
            *(f32 *)((u8 *)&loc_58 + 8) -= v4;
            v26 = v23 + (f32)((2.0f) * v25);
            v4 = fn_1_58C4() == 1 ? (1.0f) : (0.800000012f);
            *(f32 *)((u8 *)&loc_58 + 16) = (f32)((1.5f) * v26) * v4;
            v4 = fn_1_58C4() == 1 ? (1.0f) : (0.800000012f);
            *(f32 *)((u8 *)&loc_58 + 20) = v26 * v4;
        }
        fn_1_4F734((FontDrawPacket *)&loc_58);
    }
}





















/* WARNING: compiler-diff device, not original code: layout stub. Retail .rodata 0xDEC8 (15.0f), 0xDECC
   (300.0f) and .data 0x4C9A0 ("%02d<%02d=%03d") precede fn_1_15EC40's literals though only fn_1_15EFEC's
   time display uses them: most likely a stripped static helper (the time display) defined here. */
static void bg_win_c_layout_rodata_DEC8(f32 *out, f32 x) {
    out[0] = x / 15.0f;
    out[1] = x + 300.0f;
    fn_1_4AE0C("%02d<%02d=%03d");
}

static inline u32 time_difference(u32 a, u32 b) {
    u32 am = (a >> 20) & 0xFF;
    u32 bm = (b >> 20) & 0xFF;
    u32 as = (a >> 12) & 0xFF;
    u32 bs = (b >> 12) & 0xFF;
    u32 diff;
    u32 at = as + am * 60;
    u32 bt = bs + bm * 60;

    at = (a & 0xFFF) + at * 1000;
    bt = (b & 0xFFF) + bt * 1000;
    diff = at - bt;
    if (bt > at) diff = bt - at;
    return ((diff / 60000) << 20) | (((diff / 1000) % 60) << 12) | (diff % 1000);
}

void fn_1_15EC40(struct fn_1_15EC40_Arg0 *arg0) {
    u32 tmp_fn_1_58C4;
    u8 v0;
    f32 v3;
    u32 v12;
    s32 positive;
    u32 v9;
    f32 v2;
    s32 v7;
    u32 v6;
    u32 v29;
    f32 v30;
    f32 v31;
    v0 = arg0->unk_9;
    
    positive = 1;
    if (v0 > 45) {
        v2 = (f32)(s32)(60 - v0) / 15.0f;
        v3 = 0.5f * v2;
    } else if (v0 < 15) {
        v2 = (f32)(u32)v0 / 15.0f;
        v3 = 0.5f * v2;
    } else {
        v3 = 0.5f;
        v2 = 1.0f;
    }
    if (arg0->unk_0 & 8) {
        v7 = (arg0->unk_8 - 1) % 4;
        v9 = (&lbl_1_bss_3C30.unk_13B4)[v7];
#if VERSION == VERSION_JPN
        v12 = arg0->unk_C;
#else
        if (!v9 || !(v12 = arg0->unk_C)) return;
#endif
        v6 = time_difference(v9, v12);
        if (v9 < v12) positive = 0;
    } else {
        v7 = (lbl_1_bss_3C30.unk_13F5 - 1) % 4;
        v9 = (&lbl_1_bss_3C30.unk_13B4)[v7];
        v12 = (&lbl_1_bss_3C30.unk_13D4)[v7];
#if VERSION != VERSION_JPN
        if (!v9 || !v12) return;
#endif
        v6 = time_difference(v9, v12);
        if (v9 > v12) positive = 0;
    }
    if (positive) {
        FontColor green = {0x00, 0xFF, 0x00, 0x00};
        fn_1_49514(&green);
        v29 = 59;
    } else {
        FontColor red = {0xE6, 0x00, 0x00, 0xFF};
        fn_1_49514(&red);
        v29 = 58;
    }
    fn_1_494DC(10);
    fn_1_495B0(0x80000000);
    fn_1_495A0(v3);
    tmp_fn_1_58C4 = fn_1_58C4();
    if (tmp_fn_1_58C4 == 1) v30 = 1.0f;
    else v30 = 0.8f;
    tmp_fn_1_58C4 = fn_1_58C4();
    if (tmp_fn_1_58C4 == 1) v31 = 1.0f;
    else v31 = 0.8f;
    {
        f32 intensity = 0.885f * v2;
        intensity *= v31;
        fn_1_4955C(intensity, 0.9f * v30);
    }
    fn_1_496FC(fn_1_519FC(315.0f), fn_1_51AC0(250.0f));
    fn_1_4AE0C("%c%02d<%02d=%03d", v29 & 0xFF, (v6 >> 20) & 0xFF, (v6 >> 12) & 0xFF, v6 & 0xFFF);
    {
        FontColor white = {0xFF, 0xFF, 0xFF, 0x00};
        fn_1_49514(&white);
    }
}

void fn_1_15EFEC(s32 arg0) {
 u32 *p_lbl_1_data_3D544;
 s32 v4 = 1;
 BgWinPlayer *player;
 s32 index;
 u32 v2;
 f32 v9,v10,v12,v14,v15,v16,v17,v23,v24,v25,v26,v29,v30,v31,v32,v39,v46;
 f32 v35;
 f32 v34;
 f32 sy;
 u8 v11,v27,v33;
 s32 v13,v28;
 f32 t10,t11,t21,t30;
 u32 v40;
 FontDrawPacket loc_60;
 FontDrawPacket loc_8;
 index = arg0;
 player = &lbl_1_bss_8FDA8[index];
 fn_1_49410();
 fn_1_495FC();
 fn_1_495C8(9);
 v2 = index;
 p_lbl_1_data_3D544 = (u32 *)&lbl_1_data_3D544;
 if (p_lbl_1_data_3D544[v2] & 4) {
 if (player->unk_A != 0) {
 if (player->unk_A == 255) {
 if (fn_1_3F864()) { fn_1_A2D84(0xA9061A00); fn_1_A2D84(0xA9092800); }
 player->unk_A = 120;
 }
 loc_60 = lbl_1_rodata_26F8;
 loc_60.x = fn_1_519FC(320.0f);
 loc_60.y = fn_1_51AC0(150.0f);
 loc_60.z = 0.01f;
 loc_60.image = BG_WIN_IMAGE(0x9431);
 loc_60.flags = 0x400000A;
 loc_60.vertex_callback = (void (*)(const FontDrawPacket*,FontVertex*))fn_1_15C4EC;
 *(f32*)((u8*)&loc_60+84) = (f32)index;
 v9 = fn_1_58C4() == 1 ? 1.0f : 0.8f;
 loc_60.scale_x *= v9;
 v10 = fn_1_58C4() == 1 ? 1.0f : 0.8f;
 v11 = player->unk_A;
 v12 = loc_60.scale_y * v10;
 loc_60.scale_y = v12;
 if (v11 > 90) {
 t10 = lbl_8006D188((s16)((120-v11)*1092));
 t11 = lbl_8006D0B4(1.0f - (f32)(t10*t10));
 loc_60.scale_y *= t11;
 v13 = (255.0f * t10);
 loc_60.color_add.b = v13; loc_60.color_add.g = v13; loc_60.color_add.r = v13;
 } else if (v11 < 8) {
 v14 = 0.125f;
 v15 = 3.0f;
 v16 = v11*v14;
 loc_60.alpha = v16;
 v17 = v12*v16;
 loc_60.scale_y = v17;
 loc_60.scale_x *= v15 - (f32)(1.5f*v16);
 }
 fn_1_4F734(&loc_60);
 v4=0;
 }
 if (v4) {
 if (player->unk_2) { fn_1_15E7F4(player,index); }
 else if (player->unk_1) {
 if (player->unk_1==255) {
 if (fn_1_3F864()) fn_1_A2D84(0xA9061600);
 player->unk_1=120;
 }
 loc_8 = lbl_1_rodata_26F8;
 loc_8.x = fn_1_519FC(320.0f);
 loc_8.y = fn_1_51AC0(150.0f);
 loc_8.z = 0.001f;
 loc_8.image = 0x940B;
 loc_8.flags = 0x400000A;
 loc_8.vertex_callback = (void (*)(const FontDrawPacket*,FontVertex*))fn_1_15C4EC;
 *(f32*)((u8*)&loc_8+84) = (f32)index;
 v23 = fn_1_58C4()==1 ? 1.0f : 0.8f;
 loc_8.scale_x *= (0.9f*v23);
 v24 = fn_1_58C4()==1 ? 1.0f : 0.8f;
 loc_8.scale_y *= (0.9f*v24);
 if (fn_1_58C4()>1) {
 v25 = 0.8f;
 v26 = loc_8.scale_x*v25;
 loc_8.scale_x = v26;
 loc_8.scale_y *= v25;
 }
 v27 = player->unk_1;
 if (v27>90) {
 t21 = lbl_8006D188((s16)((120-v27)*1092));
 v28 = (255.0f*t21);
 loc_8.color_add.b=v28; loc_8.color_add.g=v28; loc_8.color_add.r=v28;
 } else if (v27<8) {
 v29=0.125f;
 v30=3.0f;
 v31=v27*v29;
 loc_8.alpha=v31;
 v32=loc_8.scale_y*v31;
 loc_8.scale_y=v32;
 loc_8.scale_x *= v30-(f32)(1.5f*v31);
 }
 fn_1_4F734(&loc_8);
 }
 }
 }
 v33=player->unk_3;
 if (v33 && (p_lbl_1_data_3D544[v2]&0x1000000)) {
 if (v33>75) {
 v34=(90-v33)/15.0f;
 v35=0.5f*v34;
 } else if (v33<15) {
 v34=v33/15.0f;
 v35=0.5f*v34;
 } else { v35=0.5f; v34=1.0f; }
 fn_1_494DC(10);
 fn_1_495B0(0x80000000);
 /* if/else (not ?:) keeps the y scale a declared web below v35/v34 (f29). */
 if (fn_1_58C4()==1) { sy = 1.0f; } else { sy = 0.8f; }
 fn_1_4955C(v34*(fn_1_58C4()==1 ? 1.0f : 0.8f),sy);
 fn_1_495A0(v35);
 v35=fn_1_51AC0(300.0f);
 t30=fn_1_519FC(320.0f);
 fn_1_496FC(t30,v35);
 v40=player->unk_4;
 fn_1_4AE0C("%02d<%02d=%03d",(v40>>20)&255,(v40>>12)&255,v40&4095);
 }
 if (player->unk_9 && (p_lbl_1_data_3D544[v2]&0x400000)) fn_1_15EC40( (struct fn_1_15EC40_Arg0 *)(void*)(player));
 else player->unk_0 &= ~0x18;
 v34=player->unk_3/15.0f;
 if (v34>1.0f) v34=1.0f;
 player->unk_30 = player->unk_8-v34;
 fn_1_49728(0);
}


void *fn_1_15F618(s32 index) {
    return &lbl_1_bss_8FDA8[index];
}

