#include "types.h"
#include "dol/mem_util.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/spline.h"

extern void PADControlAllMotors(u32 *);
extern void PADControlMotor(int index, int value);
#include "game/game_main.h"
#ifdef __MWERKS__
extern int fn_1_866B4(s8);
#else
extern int fn_1_866B4(u32);
#endif
#ifdef __MWERKS__
extern int fn_1_864FC(s8);
#else
extern u32 fn_1_864FC(u32);
#endif

void RumbleSet(s32 idx, intptr_t kind, intptr_t val);
void RumbleStopAll(void);

u8 lbl_1_data_3E8F0 = 0x0F;

u8 lbl_1_bss_7F028 = 0;
Obj_1_bss_7F02C lbl_1_bss_7F02C;
Obj_1_bss_7F03C lbl_1_bss_7F03C;
u32 lbl_1_bss_7F04C;

void RumbleInit(void) {
    fn_80008BEC(&lbl_1_bss_7F02C, 0, 0x10);
    fn_80008BEC(&lbl_1_bss_7F03C, 0, 0x10);
    lbl_1_bss_7F028 |= 1;
}

void RumbleMain(void) {
    int i;
    Obj_1_bss_7F03C *dst;
    Obj_1_bss_7F02C *src;

    dst = &lbl_1_bss_7F03C;
    src = &lbl_1_bss_7F02C;
    for (i = 0; i < 4; i++) {
        if (src->unk_0 != 0) {
            dst->unk_0 = src->unk_0;
            if (src->unk_0 == 6 || src->unk_0 == 5) {
                dst->unk_2 = 0;
            } else if ((u8)(src->unk_0 - 1) <= 2 || src->unk_0 == 4) {
                PADControlMotor(i, 1);
                dst->unk_2 = src->unk_2;
            }
            src->unk_0 = 0;
        }
        dst = (Obj_1_bss_7F03C *)((u8 *)dst + 4);
        src = (Obj_1_bss_7F02C *)((u8 *)src + 4);
    }

    dst = &lbl_1_bss_7F03C;
    for (i = 0; i < 4; i++) {
        if (dst->unk_0 == 6) {
            PADControlMotor(i, 0);
            dst->unk_0 = 0;
        } else if (dst->unk_0 == 5) {
            PADControlMotor(i, 2);
            dst->unk_0 = 0;
        } else {
            if (dst->unk_0 == 3) {
                if (lbl_801A66A0 & 1) {
                    PADControlMotor(i, 0);
                } else {
                    PADControlMotor(i, 1);
                }
            }
            if (dst->unk_0 == 4) {
                if (lbl_801A66A0 & 1) {
                    PADControlMotor(i, 2);
                } else {
                    PADControlMotor(i, 1);
                }
            }
            if (dst->unk_2 != 0) {
                dst->unk_2--;
            }
            if (dst->unk_2 == 1) {
                PADControlMotor(i, dst->unk_0 == 1 ? 2 : 0);
                dst->unk_0 = 0;
                dst->unk_2 = 0;
            }
        }
        dst = (Obj_1_bss_7F03C *)((u8 *)dst + 4);
    }
}

void RumbleEnd(void) {
    RumbleStopAll();
    lbl_1_bss_7F028 &= 0xFE;
}

void RumbleSetIfEnabled(int arg0, void *arg1, void *arg2) {
    s8 value;

    value = fn_1_866B4(arg0);
    if (value >= 0) {
        switch (fn_1_864FC(value) & 0x10) {
        case 0:
            RumbleSet(arg0, (intptr_t)arg1, (intptr_t)arg2);
            break;
        default:
            break;
        }
    }
}

void RumbleSet(s32 idx, intptr_t kind, intptr_t val) {
    Obj_1_bss_7F02C *p;
    if ((lbl_1_bss_7F028 & 1) == 0) return;
    if (kind == 0) return;
    if (idx < 0 || idx >= 4) return;
    {
        if (val > 180) return;
        if ((lbl_1_data_3E8F0 & (1 << idx)) == 0) return;
        if (kind == 6 || kind == 5) val = 0;
        p = (Obj_1_bss_7F02C *)((u8 *)&lbl_1_bss_7F02C + (idx << 2));
        switch (p->unk_0) {
        case 6:
            if (kind == 5) p->unk_0 = kind;
            break;
        case 1:
            switch (kind) {
            case 5:
            case 6:
                p->unk_0 = kind;
                break;
            case 1:
                if (p->unk_2 < val) {
                    p->unk_0 = kind;
                    p->unk_2 = val;
                }
                break;
            }
            break;
        case 2:
            switch (kind) {
            case 5:
            case 6:
                p->unk_0 = kind;
                break;
            case 2:
            case 3:
            case 4:
                if (p->unk_2 < val) break;
            case 1:
                p->unk_0 = kind;
                p->unk_2 = val;
                break;
            }
            break;
        case 3:
            switch (kind) {
            case 5:
            case 6:
                p->unk_0 = kind;
                break;
            case 3:
            case 4:
                if (p->unk_2 < val) break;
            case 1:
            case 2:
                p->unk_0 = kind;
                p->unk_2 = val;
                break;
            }
            break;
        case 4:
            switch (kind) {
            case 5:
            case 6:
                p->unk_0 = kind;
                break;
            case 4:
                if (p->unk_2 < val) break;
            case 1:
            case 2:
            case 3:
                p->unk_0 = kind;
                p->unk_2 = val;
                break;
            }
            break;
        case 0:
            p->unk_0 = kind;
            p->unk_2 = val;
            break;
        }
    }
}

void RumbleSetEnableMask(u8 value) {
    lbl_1_data_3E8F0 = value;
}

u8 RumbleGetEnableMask(void) {
    return lbl_1_data_3E8F0;
}

void RumbleStopAll(void) {
    u32 values[4];

    values[0] = 2;
    values[1] = 2;
    values[2] = 2;
    values[3] = 2;
    PADControlAllMotors(values);
    fn_80008BEC(&lbl_1_bss_7F02C, 0, 0x10);
    fn_80008BEC(&lbl_1_bss_7F03C, 0, 0x10);
}
