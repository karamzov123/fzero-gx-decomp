#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/alloc.h"
#define LiveCamera _cam_LiveCamera
#define live_camera _cam_live_camera
#include "rel/main_rel/camera.h"
#undef LiveCamera
#undef live_camera

extern char lbl_1_data_2C9C[20];
extern void OSPanic(const char *message, int line, const char *file, ...);
extern void fn_80009AA8(u32 value, u32 count, const char *file, int line);
extern u32 fn_1_435C(u32 value);
extern void fn_1_426C(s16 value);
extern u32 lbl_1_bss_F5C;
u32 lbl_1_bss_F60[2];
extern s32 memcmp(Obj_1_bss_7AC20 *, u32 *, u32);
extern u32 lbl_801A6410;
extern Obj_1_bss_F68_Target *fn_1_45D0(u32, u32, u8 *, u32);
extern void fn_800793D4(Obj_1_bss_F68_Target *, u32, u32);
extern void fn_1_6394(void);
extern void fn_1_63D4(void);
extern void fn_1_DF74(void);
extern u8 lbl_1_bss_F76;
s32 fn_1_3FC28(void);
void fn_1_3EF14(u32 *);
extern void fn_8006CE1C(f32);
extern void fn_1_4BB0(void);
extern f32 fn_1_4D14(Obj_1_data_2CDC *);
extern void fn_1_4CD8(void);
extern void fn_1_4E60(Obj_1_data_2CDC *);
extern void fn_1_4DE0(Obj_1_data_2CDC *, u32);
extern void fn_1_4010(s32, void (*)(Obj_1_data_2CDC *, u32));
extern void fn_8006CDFC(u32 *);
extern void fn_1_4060(void);


extern u16 fn_1_3F8C();

/* fzgx:begin fn_1_4928 */
typedef struct {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
} Fn1_4928Entry;

extern Fn1_4928Entry lbl_1_bss_DCC[32];

void fn_1_4928(void) {
    u32 value;
    u32 count;
    s32 remaining;
    Fn1_4928Entry *entry;

    entry = lbl_1_bss_DCC;
    remaining = 0x20;
    while (remaining > 0) {
        if (entry->unk_08 != 0) {
            entry->unk_04--;
            if (entry->unk_04 == 0) {
                count = entry->unk_08;
                value = entry->unk_00;
                if (count == 0) {
                    OSPanic((const char *)&lbl_1_data_2CD0, 0x15b,
                                lbl_1_data_2C9C);
                }
                fn_80009AA8(value, count, (const char *)&lbl_1_data_2CD0,
                            0x15b);
                entry->unk_08 = 0;
            }
        }
        remaining--;
        entry++;
    }
}
/* fzgx:end fn_1_4928 */

/* fzgx:begin fn_1_49F0 */
void fn_1_49F0(u32 *value) {
    lbl_1_data_2CD8 = *value;
}
/* fzgx:end fn_1_49F0 */

/* fzgx:begin fn_1_4A00 */
void fn_1_4A00(s32 enabled, u8 mode, void *value) {
    Obj_1_data_2CDC *data = &lbl_1_data_2CDC;
    void *allocated;

    if (data->unk_6 != -1) {
        fn_1_4BB0();
        lbl_1_data_2CDC.unk_4 = (65535.0f * fn_1_4D14(&lbl_1_data_2CDC));
    } else if (enabled != 0) {
        data->unk_4 = -1;
    } else {
        data->unk_4 = 0;
    }
    lbl_1_data_2CDC.unk_3 = 0;
    if (mode == 0) {
        if (enabled != 0) fn_1_4CD8();
        else fn_8006CE1C(1.0f);
        return;
    }
    if (enabled != 0) {
        lbl_1_data_2CDC.unk_3 |= 2;
        if (lbl_1_data_2CDC.unk_4 < 0x100) {
            fn_1_4CD8();
            lbl_1_data_2CDC.unk_4 = 0;
            return;
        }
    } else {
        lbl_1_data_2CDC.unk_3 |= 4;
        if (lbl_1_data_2CDC.unk_4 > 0xff00) {
            fn_8006CE1C(1.0f);
            lbl_1_data_2CDC.unk_4 = -1;
            return;
        }
    }
    lbl_1_data_2CDC.unk_3 |= 1;
    lbl_1_data_2CDC.unk_1 = 0;
    lbl_1_data_2CDC.unk_2 = 1;
    lbl_1_data_2CDC.unk_0 = mode;
    lbl_1_data_2CDC.unk_C = (u32)value;
    allocated = (void *)fn_1_435C((u32)value);
    data->unk_6 = fn_1_3F8C(lbl_1_data_2CEC, (void (*)(void))fn_1_4E60, &lbl_1_data_2CDC, 0);
    fn_1_4010(data->unk_6, fn_1_4DE0);
    fn_1_435C((u32)allocated);
}
/* fzgx:end fn_1_4A00 */

/* fzgx:begin fn_1_4BB0 */
void fn_1_4BB0(void) {
    if (lbl_1_data_2CDC.unk_3 & 1) {
        u32 value = fn_1_435C(lbl_1_data_2CDC.unk_C);
        fn_1_426C(lbl_1_data_2CDC.unk_6);
        fn_1_435C(value);
    }
}
/* fzgx:end fn_1_4BB0 */

/* fzgx:begin fn_1_4C10 */
int fn_1_4C10(void) {
    u8 value = lbl_1_data_2CDC.unk_3;
    return value & 1;
}
/* fzgx:end fn_1_4C10 */

/* fzgx:begin fn_1_4C24 */
f32 fn_1_4C24(void) {
    f32 ratio;

    if ((lbl_1_data_2CDC.unk_3 & 1) == 0) {
        return (-1.0f);
    }

    ratio = (f32)lbl_1_data_2CDC.unk_1 / lbl_1_data_2CDC.unk_0;
    if (ratio < (0.0f)) {
        return (0.0f);
    }
    if (ratio > (1.0f)) {
        return (1.0f);
    }
    return ratio;
}
/* fzgx:end fn_1_4C24 */

/* fzgx:begin fn_1_4CAC */
u32 fn_1_4CAC(void) {
    return (lbl_1_data_2CDC.unk_3 >> 1) & 1;
}
/* fzgx:end fn_1_4CAC */

/* fzgx:begin fn_1_4CC0 */
void fn_1_4CC0(void) {
    lbl_1_data_2CDC.unk_3 &= 0xfe;
}
/* fzgx:end fn_1_4CC0 */

/* fzgx:begin fn_1_4CD8 */
struct fn_1_4CD8_lbl_1_data_2CDC {
    u8 pad_0[0x8];
    u32 unk_8;
};

#pragma opt_dead_assignments off
void fn_1_4CD8(void) {
    u32 *fzgx_value;
    fn_8006CE1C((0.0f));
    fzgx_value = &((*(struct fn_1_4CD8_lbl_1_data_2CDC *)&lbl_1_data_2CDC).unk_8);
    *fzgx_value = lbl_1_data_2CD8;
}
#pragma opt_dead_assignments reset
/* fzgx:end fn_1_4CD8 */

/* fzgx:begin fn_1_4D14 */
f32 fn_1_4D14(Obj_1_data_2CDC *obj) {
    f32 value3;
    u8 value;
    f32 value1;
    f32 temp;

    value3 = obj->unk_4 / 65535.0f;
    value = 0x0f;
    if (obj->unk_0 != 0x3c) {
        value = obj->unk_0;
    }
    if (obj->unk_1 > value) {
        value1 = 1.0f;
    } else {
        value1 = ((f32)obj->unk_1) / value;
    }

    if (obj->unk_3 & 2) {
        value1 = value3 * (1.0f - value1);
    } else {
        temp = 1.0f - value3;
        temp = temp * value1;
        value1 = value3 + temp;
    }
    return value1;
}
/* fzgx:end fn_1_4D14 */

/* fzgx:begin fn_1_4DE0 */
#pragma opt_dead_assignments off
void fn_1_4DE0(Obj_1_data_2CDC *obj, u32 arg1) {
    if (arg1 == 1) {
        obj->unk_3 &= 0xFE;
        if (obj->unk_3 & 2) {
            Obj_1_data_2CDC *p;
            fn_8006CE1C(0.0f);
            p = &lbl_1_data_2CDC;
            p->unk_8 = lbl_1_data_2CD8;
        } else {
            fn_8006CE1C(1.0f);
        }
        obj->unk_6 = -1;
    }
}
#pragma opt_dead_assignments reset
/* fzgx:end fn_1_4DE0 */

/* fzgx:begin fn_1_4E60 */
#pragma opt_dead_assignments off
void fn_1_4E60(Obj_1_data_2CDC *obj) {
    f32 base;
    u8 max;
    u8 c1;
    f32 ratio;
    f32 value;
    u32 unk8;
    Obj_1_data_2CDC *dst;

    base = obj->unk_4 / 65535.0f;
    max = (obj->unk_0 == 0x3c) ? 0xf : obj->unk_0;
    c1 = obj->unk_1;
    if (c1 > max) {
        ratio = 1.0f;
    } else {
        ratio = (f32)c1 / max;
    }
    if (obj->unk_3 & 2) {
        value = base * (1.0f - ratio);
    } else {
{
    f32 delta;
        delta = 1.0f - base;
        delta = delta * ratio;
        value = base + delta;
}
    }
    if (0.0f == value) {
        fn_8006CE1C(0.0f);
        dst = &lbl_1_data_2CDC;
        dst->unk_8 = lbl_1_data_2CD8;
    } else {
        unk8 = obj->unk_8;
        fn_8006CDFC(&unk8);
        fn_8006CE1C(value);
    }
    obj->unk_1 = obj->unk_1 + obj->unk_2;
    if (obj->unk_1 > obj->unk_0) {
        obj->unk_3 &= 0xfe;
    }
    if ((obj->unk_3 & 1) == 0) {
        obj->unk_6 = -1;
        obj->unk_4 = (65535.0f * value);
        fn_1_4060();
    }
}
#pragma opt_dead_assignments reset
/* fzgx:end fn_1_4E60 */

/* fzgx:begin fn_1_4FEC */
void fn_1_4FEC(void) {
    lbl_1_bss_F58 = 0;
}
/* fzgx:end fn_1_4FEC */

/* fzgx:begin fn_1_4FFC */
void fn_1_4FFC(void) {
    u8 value[0x14ac];
    u32 result;

    lbl_1_bss_F5C &= ~0x20000000;
    lbl_1_bss_F5C &= ~0x08000000;
    lbl_1_bss_F5C &= 0x3fffffff;

    if (lbl_1_bss_F60[0] != 0) {
        lbl_1_bss_F60[0]--;
    }

    if (fn_1_3FC28() != 0) {
        fn_1_3EF14((u32 *)value);
        result = *(u32 *)value;
        if ((result & 0x2) != 0) {
            lbl_1_bss_7EFD8.unk_19 = 1;
        } else {
            lbl_1_bss_7EFD8.unk_19 = 0;
        }
    }
}
/* fzgx:end fn_1_4FFC */

/* fzgx:begin fn_1_509C */
// Initialize the allocation state and report whether initialization succeeded.
s32 fn_1_509C(void) {
    lbl_1_bss_7AC40 = lbl_1_bss_F58;
    if (memcmp(&lbl_1_bss_7AC20, &lbl_1_bss_7AC40, 4) == 0) {
        return 0;
    }

    lbl_1_bss_7AC20.unk_0 = lbl_1_bss_7AC40;
    return 1;
}
/* fzgx:end fn_1_509C */

/* fzgx:begin fn_1_5104 */
void fn_1_5104(void) {
    lbl_1_bss_F58 = lbl_1_bss_7AC40;
    lbl_1_bss_7AC20.unk_0 = lbl_1_bss_7AC40;
}
/* fzgx:end fn_1_5104 */
