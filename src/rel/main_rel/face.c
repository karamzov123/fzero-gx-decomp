#include "version.h"
#include "types.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/face.h"

/* the face windows: entries, the two per-racer texture lists, racer count, window count, split-screen flag */
Obj_1_bss_7ACD8_Target *lbl_1_bss_7ACD8 = 0;
void **lbl_1_bss_7ACDC = 0;
void **lbl_1_bss_7ACE0 = 0;
u8 lbl_1_bss_7ACE4 = 0;
u8 lbl_1_bss_7ACE5 = 0;
u32 lbl_1_bss_7ACE8 = 0;
u32 lbl_1_bss_7ACEC;
u32 lbl_1_bss_7ACF0;

extern u32 lbl_801A6410;
extern u8 lbl_1_data_3D670[];
extern u32 lbl_1_data_20D1C[];
extern u32 fn_1_45D0(u32, u32, void*, u32);
extern u32 fn_80008F88(void*, u32);
extern void OSDestroyHeap(u32);
extern void fn_1_46B4(u32, u32, u8*, int);
extern void fn_1_D2F50(void);
extern void fn_80071718(u32);
extern void fn_800711A8(u32);
extern void fn_1_D2F84(void);
extern s16 fn_1_3F0C8();
extern u32 fn_1_864E8(s32 value);
extern void OSPanic(char*, ...);
extern u8 fn_1_86810(u32);
extern void qsort(void*, u32, u32, void*);
extern s32 fn_1_D2E18(u8*, u8*);
extern u32 lbl_1_bss_7AD00;
extern u32 lbl_1_bss_7AD04;
extern u32 lbl_1_bss_7AD08[7];
extern u32 lbl_1_bss_7AD24[9];
extern u32 lbl_801A6CE0;
extern u32 lbl_801A6CFC;
extern void* fn_1_48E8(u32, u32);
extern void OSLink(void*, void*);
extern void OSReport(const char*, ...);
extern u32 OSSetCurrentHeap(u32);
extern void strcpy(void *, const void *);
extern void strcat(void *, const void *);


/* fzgx:begin fn_1_D1780 */
/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
void fn_1_D1780(void) {
    u32 result;

    lbl_1_bss_7ACEC = 0x40000;
    result = fn_1_45D0(lbl_801A6410, 0x40000, lbl_1_data_3DA2C, 0x14a);
    lbl_1_bss_7ACF0 = result;
    lbl_1_data_3D924 = fn_80008F88((void*)result, result + lbl_1_bss_7ACEC);
}
/* fzgx:end fn_1_D1780 */

/* fzgx:begin fn_1_D17E8 */
void fn_1_D17E8(void) {
    OSDestroyHeap(lbl_1_data_3D924);
    fn_1_46B4(lbl_801A6410, lbl_1_bss_7ACF0, lbl_1_data_3DA2C, 0x152);
    lbl_1_data_3D924 = -1;
}
/* fzgx:end fn_1_D17E8 */

/* fzgx:begin fn_1_D1848 */
extern u32 fn_1_4630(u32, u32, u8 *, u32);
extern u8 fn_1_86624(void);
extern void *memset(void *, int, u32);
typedef u8 Sig_GXGetTexBufferSize_GXBool;
typedef union {
    u32 w;
    struct { u32 lo : 2; u32 rest : 30; } f;
} FlagU;
extern u32 GXGetTexBufferSize(u16, u16, u32, Sig_GXGetTexBufferSize_GXBool, u8);

extern void OSReport(const char *, ...);

typedef struct { f32 x, y, z; } FaceInit;

void fn_1_D1848(void) {
    u32 texsize;
    s32 i;
    Obj_1_bss_7ACD8_Target *obj;
    u8 idx;

    
    fn_1_D2F50();
    lbl_1_bss_7ACD8 = (Obj_1_bss_7ACD8_Target *)fn_1_4630(lbl_801A6410, 6 * sizeof(*obj), lbl_1_data_3DA2C, 0x15F);
    lbl_1_bss_7ACE8 = 0;
    idx = fn_1_86624();
    lbl_1_bss_7ACE4 = idx;
    lbl_1_bss_7ACDC = (void **)fn_1_4630(lbl_801A6410, idx * sizeof(void *), lbl_1_data_3DA2C, 0x173);
    lbl_1_bss_7ACE0 = (void **)fn_1_4630(lbl_801A6410, lbl_1_bss_7ACE4 * sizeof(void *), lbl_1_data_3DA2C, 0x174);
    texsize = GXGetTexBufferSize(0x40, 0x40, 5, 0, 0);
    obj = lbl_1_bss_7ACD8;
    for (i = 0; i < 6; i++) {
        FaceInit init = { 0.0f, 0.0f, 1.8f };
        *(FaceInit *)&obj->unk_2C = init;
        obj->unk_1C = 0;
        obj->unk_4 = 0xFF;
        obj->unk_0 &= 0x7FFFFFFFu;
        obj->unk_0 &= ~0x40000000;
        obj->texture = (void *)fn_1_45D0(lbl_801A6410, texsize, lbl_1_data_3DA2C, 0x18A);
        memset(obj->texture, 0, 4);
        obj++;
    }
    fn_1_D2F84();
}
/* fzgx:end fn_1_D1848 */

/* fzgx:begin fn_1_D19B8 */

extern u32 lbl_1_bss_7AC48[5];
extern void fn_1_C489C(void);
extern u32 lbl_1_bss_7AC54[4];
extern u8 lbl_1_bss_7AC90[12];
extern u32 lbl_1_rodata_5D40[7];
extern u32 fn_1_5910(void *);
extern u32 fn_1_3F7E0(void);
extern void fn_1_49410(void);
extern void fn_1_494DC(u32);
extern const f32 lbl_1_rodata_5C3C;
extern const f32 lbl_1_rodata_5D18;
extern void fn_1_496FC(f32, f32);
extern void fn_1_495C8(u32);
extern void fn_1_49728(u32);
extern void fn_1_4AE0C(void *, ...);
extern const f32 lbl_1_rodata_5D5C;
extern const f32 lbl_1_rodata_5D60;
extern f32 lbl_1_rodata_26F8[22];
extern const f32 lbl_1_rodata_5D64;
extern const f32 lbl_1_rodata_5D68;
extern void fn_1_51E60(void *);
extern const f32 lbl_1_rodata_5D6C;
extern void fn_1_C8DC0(void);
extern const f32 lbl_1_rodata_5D88;
extern const f32 lbl_1_rodata_5D8C;
extern void fn_1_4955C(f32, f32);
extern const f32 lbl_1_rodata_5CD4;
extern const f32 lbl_1_rodata_5D90;
extern void fn_1_4966C(f32, f32);
extern const f64 lbl_1_rodata_5C00;
extern const f32 lbl_1_rodata_5CFC;
extern const f32 lbl_1_rodata_5DC8;
extern const f32 lbl_1_rodata_5E0C;
extern int sprintf(char *, const char *, ...);
extern s16 fn_1_12C7B8(s16);
extern s32 fn_1_465D0(char *, s32);
extern s8 fn_1_86690(s8);
extern u32 fn_1_12C930(u32);
extern u8 fn_1_86624(void);
extern u8 lbl_1_bss_9C;
extern void *fn_1_868C0(s8);
extern void fn_80006E10(u32);


void fn_1_D19B8(u8 *arg0) {
    u8 *p_lbl_1_data_3D670;
    s32 v2;
    u32 v1;
    u8 v3;
    s8 v6;
    s32 i;
    char loc_88[0x80];
    char loc_8[0x80];

    /* WARNING: compiler-diff device, not original code. Base-pointer carrier for the retail data section base. */
    p_lbl_1_data_3D670 = (u8 *)&lbl_1_data_3D670;
    fn_80006E10((u32)(p_lbl_1_data_3D670 + 0x2bc));

    fn_1_465D0((char *)(p_lbl_1_data_3D670 + 0x470), 3);
    fn_1_465D0((char *)(p_lbl_1_data_3D670 + 0x480), 3);
    i = 0;
    while (i < (s8)fn_1_86624()) {
        v1 = lbl_1_data_20D1C[(s16)fn_1_12C930((s8)fn_1_12C7B8(fn_1_86690(i)))];
        fn_1_868C0(i);
        v2 = 31 - PPC_CNTLZW((s8)*arg0);
        v3 = v2;
        v3 %= 4;
        if (v3 != 0 && v3 != 4) {
            sprintf(loc_88, (const char *)(p_lbl_1_data_3D670 + 0x2c4), v1, v3);
            fn_1_465D0(loc_88, 1);
        }
        i++;
        arg0++;
    }

    if (lbl_1_bss_960 == 9) {
        v6 = lbl_1_bss_9C;
        switch (v6) {
        case 3:
            sprintf(loc_8, (const char *)(p_lbl_1_data_3D670 + 0x3d0));
            fn_1_465D0(loc_8, 1);
            sprintf(loc_8, (const char *)(p_lbl_1_data_3D670 + 0x318));
            fn_1_465D0(loc_8, 1);
            break;
        case 5:
            sprintf(loc_8, (const char *)(p_lbl_1_data_3D670 + 0x3e4));
            fn_1_465D0(loc_8, 1);
            sprintf(loc_8, (const char *)(p_lbl_1_data_3D670 + 0x32c));
            fn_1_465D0(loc_8, 1);
            break;
        case 4:
            sprintf(loc_8, (const char *)(p_lbl_1_data_3D670 + 0x3f8));
            fn_1_465D0(loc_8, 1);
            sprintf(loc_8, (const char *)(p_lbl_1_data_3D670 + 0x340));
            fn_1_465D0(loc_8, 1);
            sprintf(loc_8, (const char *)(((0x410) + p_lbl_1_data_3D670)));
            fn_1_465D0(loc_8, 1);
            sprintf(loc_8, (const char *)(p_lbl_1_data_3D670 + 0x358));
            fn_1_465D0(loc_8, 1);
            sprintf(loc_8, (const char *)(p_lbl_1_data_3D670 + 0x428));
            fn_1_465D0(loc_8, 1);
            sprintf(loc_8, (const char *)(p_lbl_1_data_3D670 + 0x370));
            fn_1_465D0(loc_8, 1);
            sprintf(loc_8, (const char *)(p_lbl_1_data_3D670 + 0x440));
            fn_1_465D0(loc_8, 1);
            sprintf(loc_8, (const char *)(p_lbl_1_data_3D670 + 0x388));
            fn_1_465D0(loc_8, 1);
            sprintf(loc_8, (const char *)(p_lbl_1_data_3D670 + 0x458));
            fn_1_465D0(loc_8, 1);
            sprintf(loc_8, (const char *)(p_lbl_1_data_3D670 + 0x3a0));
            fn_1_465D0(loc_8, 1);
            break;
        }
    }

    fn_80006E10((u32)(p_lbl_1_data_3D670 + 0x3b8));
}
/* fzgx:end fn_1_D19B8 */

/* fzgx:begin fn_1_D1C94 */

extern u32 lbl_1_data_3D924;

typedef struct {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    u8 pad_C[0x4];
    u32 unk_10;
    u32 unk_14;
    u32 unk_18;
    u32 unk_1C;
    u8 pad_20[0x18];
    u32 unk_38;
    u32 unk_3C;
    u8 pad_40[0x24];
} Ent;

extern u8 fn_1_D2E44(u32);
extern s8 fn_1_86690(s8);
extern s16 fn_1_12C7B8(s16);
extern s32 fn_1_D123C(u8);
extern u32 fn_1_3F440(u8);
extern void fn_1_D2F50(void);
extern void fn_1_D2F84(void);
extern void fn_80071718(u32);
extern void fn_800711A8(u32);

void fn_1_D1C94(void) {
    Ent *obj;
    s32 count;
    u32 mask;
    s32 i;
    s32 n;

    if ((s32)lbl_1_data_3D924 != -1) {
        fn_1_D2F50();
        if ((s32)lbl_1_bss_7ACE8 != 0) {
            u8 c = lbl_1_bss_7ACE4;
            lbl_1_bss_7ACE5 = c;
            if (c > 4) {
                lbl_1_bss_7ACE5 = 4;
            }
        } else {
            lbl_1_bss_7ACE5 = 0;
            mask = 0x20000880;
            n = 0;
            while ((u32)n < lbl_1_bss_7ACE4) {
                if ((fn_1_864E8(n) & mask) == 0) {
                    lbl_1_bss_7ACE5++;
                }
                n++;
            }
            if (lbl_1_bss_7ACE5 > 6) {
                lbl_1_bss_7ACE5 = 6;
            }
        }

        obj = (Ent *)lbl_1_bss_7ACD8;
        i = 0;
        while ((u32)i < lbl_1_bss_7ACE5) {
            if (obj == 0) {
                fn_1_D2F84();
                return;
            }
            if (obj->unk_4 != 0xff) {
                u32 off = obj->unk_4 & 0xFF;
                if (lbl_1_bss_7ACE0[off] != NULL) {
                    fn_80071718((u32)lbl_1_bss_7ACE0[off]);
                    lbl_1_bss_7ACE0[off] = NULL;
                }
                if (lbl_1_bss_7ACDC[off] != NULL) {
                    fn_800711A8((u32)lbl_1_bss_7ACDC[off]);
                    lbl_1_bss_7ACDC[off] = NULL;
                }
            }
            i++;
            obj++;
        }

        count = 0;
        if ((s32)lbl_1_bss_7ACE8 != 0) {
            i = 0;
            obj = (Ent *)lbl_1_bss_7ACD8;
            while ((u32)i < lbl_1_bss_7ACE5) {
                u8 res = fn_1_D2E44(i);
                if (obj == 0) {
                    fn_1_D2F84();
                    return;
                }
                if ((u32)count <= (lbl_1_bss_7ACE5 - 1)) {
                    u32 v = res;
                    obj->unk_10 = v;
                    obj->unk_14 = v;
                    obj->unk_18 = i;
                    obj->unk_4 = i;
                    obj->unk_8 = fn_1_12C7B8(fn_1_86690(i));
                    obj->unk_3C = 0;
                    obj->unk_38 = 0;
                    obj->unk_1C = 20;
                    if (fn_1_D123C(obj->unk_4) != 0) {
                        obj->unk_0 &= 0x7FFFFFFF;
                    } else {
                        obj->unk_0 |= 0x80000000;
                    }
                    count++;
                    obj++;
                }
                i++;
            }
        } else {
            obj = (Ent *)lbl_1_bss_7ACD8;
            n = 0;
            while ((u32)n < lbl_1_bss_7ACE4) {
                u8 res = fn_1_D2E44(n);
                s32 lim;
                if (obj == 0) {
                    fn_1_D2F84();
                    return;
                }
                lim = lbl_1_bss_7ACE5 - 1;
                if ((s32)(res & 0xFF) <= lim && (u32)count <= lim) {
                    u32 v = res;
                    obj->unk_10 = v;
                    obj->unk_14 = v;
                    obj->unk_18 = fn_1_3F440(res);
                    obj->unk_4 = n;
                    obj->unk_8 = fn_1_12C7B8(fn_1_86690(n));
                    obj->unk_3C = 0;
                    obj->unk_38 = 0;
                    obj->unk_1C = 20;
                    if (fn_1_D123C(obj->unk_4) != 0) {
                        obj->unk_0 &= 0x7FFFFFFF;
                    } else {
                        obj->unk_0 |= 0x80000000;
                    }
                    count++;
                    obj++;
                }
                n++;
            }
        }
        fn_1_D2F84();
    }
}
/* fzgx:end fn_1_D1C94 */

/* fzgx:begin fn_1_D1F88 */
void fn_1_D1F88(void) {
    s32 i;
    Obj_1_bss_7ACD8_Target* obj;
    u32 index;

    if ((s32)lbl_1_data_3D924 != -1) {
        fn_1_D2F50();
        i = 0;
        obj = lbl_1_bss_7ACD8;
        for (; i < 6; i++, obj++) {
            if (obj->texture != NULL) {
                fn_1_46B4(lbl_801A6410, (u32)obj->texture, lbl_1_data_3DA2C, 0x271);
                obj->texture = NULL;
            }
            if (i < lbl_1_bss_7ACE5) {
                index = obj->unk_4 & 0xFF;
                if (lbl_1_bss_7ACE0[index] != NULL) {
                    fn_80071718((u32)lbl_1_bss_7ACE0[index]);
                    lbl_1_bss_7ACE0[index] = NULL;
                }
                if (lbl_1_bss_7ACDC[index] != NULL) {
                    fn_800711A8((u32)lbl_1_bss_7ACDC[index]);
                    lbl_1_bss_7ACDC[index] = NULL;
                }
            }
        }
        if (lbl_1_bss_7ACDC != 0) {
            fn_1_46B4(lbl_801A6410, (u32)lbl_1_bss_7ACDC, lbl_1_data_3DA2C, 0x277);
            lbl_1_bss_7ACDC = 0;
        }
        if (lbl_1_bss_7ACE0 != 0) {
            fn_1_46B4(lbl_801A6410, (u32)lbl_1_bss_7ACE0, lbl_1_data_3DA2C, 0x278);
            lbl_1_bss_7ACE0 = 0;
        }
        if (lbl_1_bss_7ACD8 != 0) {
            fn_1_46B4(lbl_801A6410, (u32)lbl_1_bss_7ACD8, lbl_1_data_3DA2C, 0x27B);
            lbl_1_bss_7ACD8 = 0;
        }
        fn_1_D2F84();
    }
}
/* fzgx:end fn_1_D1F88 */

/* fzgx:begin fn_1_D2110 */
extern u32 lbl_801A6410;
extern u32 fn_1_45D0(u32, u32, void*, u32);
extern u32 fn_80008F88(void*, u32);
extern void OSDestroyHeap(u32);
extern void fn_1_46B4(u32, u32, u8*, int);
extern void fn_1_D2F50(void);
extern void fn_80071718(u32);
extern void fn_800711A8(u32);
extern void fn_1_D2F84(void);
extern s16 fn_1_3F0C8();
extern u32 fn_1_864E8(s32 value);
extern void OSPanic(char*, ...);
extern u8 fn_1_86810(u32);
extern void qsort(void*, u32, u32, void*);
extern s32 fn_1_D2E18(u8*, u8*);
extern u32 lbl_1_bss_7AD00;
extern u32 lbl_1_bss_7AD04;
extern u32 lbl_1_bss_7AD08[7];
extern u32 lbl_1_bss_7AD24[9];
extern u32 lbl_801A6CE0;
extern u32 lbl_801A6CFC;
extern void* fn_1_48E8(u32, u32);
extern void OSLink(void*, void*);
extern void OSReport(const char*, ...);
extern u32 OSSetCurrentHeap(u32);
extern void strcpy(void *, const void *);
extern void strcat(void *, const void *);

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} FaceVec;

typedef struct {
    u8 pad_0[0x20];
    FaceVec prev;  /* 0x20 */
    FaceVec pos;   /* 0x2C */
    u32 timer;     /* 0x38 */
    u32 state;     /* 0x3C */
} FaceObj;

extern u32 fn_1_584AC(void);

void fn_1_D2110(FaceObj *o) {
    FaceVec d = { 0.0f, 0.0f, 0.0f };
    f32 tz;
    f32 tx;
    f32 ty;
    f32 s;
    u32 lab_v;

    lab_v = o->state;
    if (lab_v != 0) {
        if (lab_v > 35 && lab_v < 40) {
            d.y = 0.08f;
        }
        if (lab_v > 25 && lab_v < 30) {
            d.y = 0.08f;
        }
        if (lab_v < 20) {
            d.y = 0.08f;
        }
    }
    o->pos.x += d.x;
    o->pos.y -= d.y;
    o->pos.z -= d.z;
    if (o->state != 0) {
        o->pos.x += 0.1 * -o->pos.x;
        o->pos.y += 0.1 * -o->pos.y;
        o->pos.z += 0.1 * (1.8f - o->pos.z);
    } else if (o->timer != 0) {
        s = o->timer / 10.0f;
        tx = 0.5 * (s * ((u16)fn_1_584AC() / 32767.0f - 0.5));
        ty = s * ((u16)fn_1_584AC() / 32767.0f - 0.5);
        tz = 1.8f + s * ((u16)fn_1_584AC() / 32767.0f - 0.5);
        o->pos.x += 0.2 * (tx - o->pos.x);
        o->pos.y += 0.2 * (ty - o->pos.y);
        o->pos.z += 0.2 * (tz - o->pos.z);
    } else {
        o->pos.x += 0.1 * -o->pos.x;
        o->pos.y += 0.1 * -o->pos.y;
        o->pos.z += 0.1 * (1.8f - o->pos.z);
    }
    o->prev = o->pos;
}
/* fzgx:end fn_1_D2110 */

/* fzgx:begin fn_1_D2404 */

typedef struct FaceEntry {
    u32 flags;
    u32 id;
    s32 unk8;
    u8 padC[4];
    u32 unk10;
    u32 unk14;
    u32 unk18;
    u32 unk1C;
    u8 pad20[0x18];
    u32 unk38;
    u32 unk3C;
    u8 pad40[0x20];
    void *texture;
} FaceEntry;

typedef struct FaceManager {
    FaceEntry *entries;
    void **list4;
    void **list8;
    u8 countC;
    u8 countD;
    u8 padE[2];
    s32 unk10;
} FaceManager;


extern u32 fn_1_58C4(void);
extern void fn_1_D2F50(void);
extern void fn_1_D2F84(void);
extern s8 fn_1_86690(s8);
extern s16 fn_1_12C7B8(s16);

void fn_1_D2404(void) {
    s8 player;
    s32 id;
    u8 j;
    FaceEntry *e_2;
    FaceEntry *g;
    u32 idx;
    u8 m;
    FaceEntry *f;
    FaceEntry *e;
    u8 i;
    u8 n;
    u8 slot;
    s32 found;
    s32 pending;
    u8 q;
    u8 k;

    if (fn_1_58C4() <= 1 && (s32)lbl_1_data_3D924 != -1) {
        fn_1_D2F50();
        e = (FaceEntry *)lbl_1_bss_7ACD8;
        for (i = 0; i < lbl_1_bss_7ACE5; i++, e++) {
            e->unk14 = fn_1_D2E44((u8)e->id);
        }
        e_2 = (FaceEntry *)lbl_1_bss_7ACD8;
        for (j = 0; j < lbl_1_bss_7ACE5; j++, e_2++) {
            fn_1_D2110((void *)e_2);
            if (e_2->unk3C != 0) {
                e_2->unk3C--;
            }
            if (e_2->unk38 != 0) {
                e_2->unk38--;
            }
            if ((fn_1_864E8(e_2->id) & 0x2800000) && fn_1_3F0C8() == 41) {
                e_2->unk38 = 10;
            }
            if (e_2->unk10 != e_2->unk14) {
                e_2->unk1C--;
            } else {
                e_2->unk1C = 20;
            }
            if (e_2->unk1C != 0) {
                continue;
            }
            f = (FaceEntry *)lbl_1_bss_7ACD8;
            for (k = 0; k < lbl_1_bss_7ACE5; k++, f++) {
                if ((s32)lbl_1_bss_7ACE8 == 0 && f->unk10 < 6 && f->unk14 >= 6) {
                    idx = (u8)f->id;
                    if (lbl_1_bss_7ACE0[idx] != NULL) {
                        fn_80071718((u32)lbl_1_bss_7ACE0[idx]);
                        lbl_1_bss_7ACE0[idx] = NULL;
                    }
                    if (lbl_1_bss_7ACDC[idx] != NULL) {
                        fn_800711A8((u32)lbl_1_bss_7ACDC[idx]);
                        lbl_1_bss_7ACDC[idx] = NULL;
                    }
                }
                if (f->unk10 != 0 && f->unk14 == 0 && fn_1_3F0C8() == 41) {
                    f->unk3C = 70;
                } else {
                    f->unk3C = 0;
                }
                f->unk10 = f->unk14;
                if ((s32)lbl_1_bss_7ACE8 != 0) {
                    f->unk18 = f->id;
                } else {
                    f->unk18 = fn_1_3F440(f->unk14);
                }
            }
            if ((s32)lbl_1_bss_7ACE8 != 0) {
                continue;
            }
            player = j;
            for (m = 0; m < lbl_1_bss_7ACE4; m++) {
                id = m;
                slot = fn_1_D2E44((u8)id);
                if (slot >= 6) {
                    continue;
                }
                g = (FaceEntry *)lbl_1_bss_7ACD8;
                found = 1;
                f = g;
                for (n = 0; n < lbl_1_bss_7ACE5; n++, f++) {
                    if (f->unk10 < 6 && found && m == f->id) {
                        found = 0;
                    }
                }
                if (!found) {
                    continue;
                }
                pending = 1;
                for (q = 0; q < lbl_1_bss_7ACE5; q++, g++) {
                    if (g->unk10 >= 6 && pending) {
                        g->unk10 = slot;
                        g->unk14 = slot;
                        g->id = id;
                        g->unk8 = fn_1_12C7B8(fn_1_86690(player));
                        if ((s32)lbl_1_bss_7ACE8 != 0) {
                            g->unk18 = m;
                        } else {
                            g->unk18 = fn_1_3F440(g->unk14);
                        }
                        if (fn_1_D123C(m)) {
                            g->flags &= ~0x80000000;
                        } else {
                            g->flags |= 0x80000000;
                        }
                        if (g->unk14 == 0) {
                            g->unk3C = 70;
                        } else {
                            g->unk3C = 0;
                        }
                        pending = 0;
                    }
                }
            }
        }
        fn_1_D2F84();
    }
}
/* fzgx:end fn_1_D2404 */

/* fzgx:begin fn_1_D27B8 */
#include "dolphin/hw_regs.h"
#include "mathutil_mtxA_translate_col.h"

typedef struct FaceVec_2 {
    f32 x;
    f32 y;
    f32 z;
} FaceVec_2;

typedef struct FaceColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} FaceColor;

typedef struct FaceEntry_2 {
    u32 flags;
    u32 id;
    s32 unk8;
    u8 padC[4];
    u32 unk10;
    u32 unk14;
    u32 unk18;
    u32 unk1C;
    FaceVec_2 prev;
    FaceVec_2 pos;
    u32 unk38;
    u32 unk3C;
    u8 pad40[0x20];
    void *unk60;
} FaceEntry_2;

typedef struct FaceManager_2 {
    FaceEntry_2 *entries;
    void **list4;
    void **list8;
    u8 countC;
    u8 countD;
} FaceManager_2;

typedef struct FaceRacer {
    u8 pad0[0x94];
    u32 unk94;
    u32 unk98;
    u32 unk9C;
    u32 unkA0;
    u32 unkA4;
    u8 padA8[0x190 - 0xA8];
    u32 unk190;
    u8 pad194[2];
    u8 unk196;
    u8 pad197[0x478 - 0x197];
    f32 unk478;
} FaceRacer;

extern u8 lbl_1_data_3DB00[0x2C];
typedef struct { f32 m[12]; } FaceMtx;
extern FaceMtx *lbl_801A6D00;
extern u32 lbl_801A66A0;

extern u32 fn_1_58C4(void);
extern void fn_1_D2F50(void);
extern void fn_1_D2F84(void);
extern void fn_1_550A8(void);
extern void fn_1_550E0(void);
extern void fn_1_56298(f32, f32, f32, f32);
extern f32 fn_1_867F8(u32);
extern FaceRacer *fn_1_86254(u32);
extern void fn_1_556B8(void *);
extern void lbl_8006DD14(void *, void *);
extern void GXGetViewportv(f32 *);
extern void GXGetScissor(u32 *, u32 *, u32 *, u32 *);
extern void GXGetProjectionv(f32 *);
extern void fn_80074918(u8, s32, u8);
extern void C_MTXPerspective(f32 (*)[4], f32, f32, f32, f32);
extern void fn_800737E4(f32 (*)[4], s32);
extern void GXSetViewport(f32, f32, f32, f32, f32, f32);
extern void fn_80074188(u32, u32, u32, u32);
extern void fn_8006F120(FaceVec_2 *, FaceVec_2 *);
extern void lbl_8006DB74(void *);
extern void fn_80074CF4(f32, f32, f32);
extern void lbl_8006D758(void);
extern void fn_80074300(u32, u32, u32, u32);
extern void fn_80074438(s32, s32, s32, s32);
extern void fn_800744F8(FaceColor, u32);
extern void GXCopyTex(void *, u8);
extern void fn_80007C2C(void);
extern void fn_80077A18(void);
extern void *fn_80071268(void *, void *);
extern void lbl_8006DFE8(void *);
extern void mathutil_mtxA_rotate_x(s16);
extern void mathutil_mtxA_rotate_y(s16);
extern void mathutil_mtxA_rotate_z(s16);
extern void fn_80072558(void);
extern void GXInvalidateTexAll(void);
extern void fn_80072270(f32 *);


/* REVIEW NOTE: face_set_projection and face_draw_model are inferred. Retail inlines both; the order of this unit's float
   literals (5, 0.1, 90000, 0, 1, then -0.02, 4e-5, 65536, 10430.378) is the order of their bodies. */
static void face_set_projection(u32 x, u32 y, u32 width, u32 height) {
    f32 persp[4][4];

    C_MTXPerspective(persp, 5.0f, (f32)width / (f32)height, 0.1f, 90000.0f);
    fn_800737E4(persp, 0);
    GXSetViewport(x, y, width, height, 0.0f, 1.0f);
    fn_80074188(x, y, width, height);
}

static void face_draw_model(void *model, u32 id) {
    f32 view[3][4];

    fn_80077A18();
    lbl_8006DB74(view);
    model = fn_80071268(model, lbl_1_data_3DB00);
    if (model != NULL) {
        lbl_8006DFE8(view);
        mathutil_mtxA_rotate_x(-0x4000);
        mathutil_mtxA_rotate_z(-0x4000);
        mathutil_mtxA_translate_z(-0.02f);
        if (fn_1_3F0C8() == 41) {
            FaceRacer *racer = fn_1_86254(id);
            u32 seed;
            f32 a;
            f32 b;
            f32 k;
            f32 rx;
            f32 ry;

            if (racer->unk190 != 0) {
                if (racer->unk196 != 0) {
                    mathutil_mtxA_rotate_z(-racer->unk190);
                } else {
                    mathutil_mtxA_rotate_z(racer->unk190);
                }
            }
            seed = racer->unk94 ^ racer->unk98 ^ racer->unk9C;
            k = 4e-5f * racer->unk478;
            a = ((seed ^ racer->unkA4) & 0xFFFF) / 65536.0f;
            b = ((seed ^ racer->unkA0) & 0xFFFF) / 65536.0f;
            rx = k * a;
            ry = k * b;
            mathutil_mtxA_rotate_x((s16)(10430.378f * rx) * 2);
            mathutil_mtxA_rotate_y((s16)(10430.378f * ry) * 2);
        }
        fn_80072558();
        fn_1_556B8(model);
    }
}

static inline void face_set_color(void) {
    FaceColor c = { 0, 0, 0, 0 };
    fn_800744F8(c, 0xFFFFFF);
}

void fn_1_D27B8(void) {
    f32 saved[3][4];
    f32 viewport[6];
    f32 proj[7];
    u32 sx;
    u32 sy;
    u32 sw;
    u32 sh;
    void *model;
    s32 i;
    FaceEntry_2 *e;
    f32 energy;
    s32 period;
    f32 t;
    f64 size;

    if (fn_1_58C4() <= 1 && (s32)lbl_1_data_3D924 != -1) {
        fn_1_D2F50();
        lbl_8006DD14(&lbl_801A6D00[1], saved);
        GXGetViewportv(viewport);
        GXGetScissor(&sx, &sy, &sw, &sh);
        GXGetProjectionv(proj);
        fn_1_550A8();
        fn_80074918(1, 7, 0);
        face_set_projection(512, 352, 128, 128);
        e = (FaceEntry_2 *)lbl_1_bss_7ACD8;
        for (i = 0; i < lbl_1_bss_7ACE5; i++, e++) {
            if (e->unk10 < 6) {
                if (fn_1_3F0C8() == 42) {
                    e->unk38 = e->unk3C = 0;
                }
                {
                    FaceVec_2 zero = { 0.0f, 0.0f, 0.0f };
                    fn_8006F120(&e->prev, &zero);
                }
                lbl_8006DB74(&lbl_801A6D00[1]);
                if (e->unk38 != 0 && fn_1_3F0C8() == 41) {
                    if (e->unk38 % 3 == 0) {
                        fn_1_56298(0.5f, 0.5f, 0.5f, 0.5f);
                    } else {
                        fn_1_56298(0.1f, 0.1f, 0.1f, 0.5f);
                    }
                } else {
                    fn_1_56298(0.0f, 0.0f, 0.0f, 0.0f);
                }
                energy = fn_1_867F8(e->id);
                if (energy < 25.0f && fn_1_3F0C8() == 41) {
                    period = 30;
                    if (energy < 15.0f) {
                        period = 15;
                    }
                    t = (lbl_801A66A0 % period) / (f32)period;
                    t = t < 0.1f ? 0.1f : (t > 1.0f ? 1.0f : t);
                    fn_80074CF4(1.0f, t, t);
                } else {
                    fn_80074CF4(1.0f, 1.0f, 1.0f);
                }
                model = lbl_1_bss_7ACDC[e->id];
                lbl_8006D758();
                fn_80074300(512, 352, 128, 128);
                size = 64.0;
                fn_80074438(size, size, 5, 1);
                face_set_color();
                GXCopyTex(e->unk60, 1);
                fn_80007C2C();
                if (model != NULL) {
                    face_draw_model(model, e->id);
                    GXCopyTex(e->unk60, 1);
                }
                GXInvalidateTexAll();
                fn_1_56298(0.0f, 0.0f, 0.0f, 0.0f);
            }
        }
        fn_80074918(1, 3, 1);
        fn_1_550E0();
        lbl_8006DD14(saved, &lbl_801A6D00[1]);
        GXSetViewport(viewport[0], viewport[1], viewport[2], viewport[3], viewport[4], viewport[5]);
        fn_80074188(sx, sy, sw, sh);
        fn_80072270(proj);
        fn_1_D2F84();
    }
}
/* fzgx:end fn_1_D27B8 */

/* fzgx:begin fn_1_D2D24 */
Obj_1_bss_7ACD8_Target *fn_1_D2D24(s32 index) {
    return &lbl_1_bss_7ACD8[index];
}
/* fzgx:end fn_1_D2D24 */

/* fzgx:begin fn_1_D2D38 */
u32 fn_1_D2D38(void) {
    return lbl_1_bss_7ACE8;
}
/* fzgx:end fn_1_D2D38 */

/* fzgx:begin fn_1_D2D48 */
u8 fn_1_D2D48(void) {
    return lbl_1_bss_7ACE5;
}
/* fzgx:end fn_1_D2D48 */

/* fzgx:begin fn_1_D2D58 */
Obj_1_bss_7ACD8_Target *fn_1_D2D58(void *obj) {
    s32 i;

    for (i = 0; i < lbl_1_bss_7ACE5; i++) {
        if ((u32)obj == lbl_1_bss_7ACD8[i].unk_10) {
            if (fn_1_3F0C8(obj) == 0x29 &&
                (fn_1_864E8(lbl_1_bss_7ACD8[i].unk_4) & 0x20000880) != 0) {
                return 0;
            }
            return &lbl_1_bss_7ACD8[i];
        }
    }
    return 0;
}
/* fzgx:end fn_1_D2D58 */

/* fzgx:begin fn_1_D2E18 */
// fn_1_D2E18: 3-way byte comparison (a > b returns 1, a < b returns -1, a == b returns 0)
s32 fn_1_D2E18(u8* a, u8* b) {
    u8 va = *a;
    u8 vb = *b;
    s32 d1;
    s32 d2;
    if (va > vb) {
        return 1;
    }
    d1 = va - vb;
    d2 = vb - va;
    return (d1 | d2) >> 31;
}
/* fzgx:end fn_1_D2E18 */

/* fzgx:begin fn_1_D2E44 */
u8 fn_1_D2E44(u32 index) {
    u8 values[4];
    u8 j;
    u32 i;

    if ((s32)lbl_1_bss_7ACE8 != 0) {
        if (index >= 4) {
            OSPanic((char*)lbl_1_data_3DA2C, 0x4f3, lbl_1_data_3DB2C);
        }
        for (i = 0; (u8)i < lbl_1_bss_7ACE5; i++) {
            values[(u8)i] = fn_1_86810((u8)i);
        }
        qsort(values, lbl_1_bss_7ACE5, 1, fn_1_D2E18);
        for (j = 0; j < lbl_1_bss_7ACE5; j++) {
            if (values[j] == fn_1_86810(index)) {
                return j;
            }
        }
        return values[index];
    }
    return fn_1_86810(index);
}
/* fzgx:end fn_1_D2E44 */

/* fzgx:begin fn_1_D2F50 */
// Stores the initialized enemy-control handle for later subsystem updates.
extern struct { u32 unk_0; } lbl_1_data_3D928;
void fn_1_D2F50(void) {
    lbl_1_data_3D928.unk_0 = OSSetCurrentHeap(lbl_1_data_3D924);
}
/* fzgx:end fn_1_D2F50 */

/* fzgx:begin fn_1_D2F84 */
void fn_1_D2F84(void) {
    OSSetCurrentHeap(lbl_1_data_3D928.unk_0);
}
/* fzgx:end fn_1_D2F84 */

/* fzgx:begin fn_1_D2FB0 */
u32 fn_1_D2FB0(void) {
    return lbl_1_data_3D924;
}
/* fzgx:end fn_1_D2FB0 */

/* fzgx:begin fn_1_D2FC0 */
typedef struct LocalData {
    u8 unk_0[0x34];
    u32 size;
} LocalData;

typedef struct Allocated {
    u8 unk_0[0x20];
    u32 size;
    u8 unk_24[0x10];
    void (*init)(void);
} Allocated;

extern int DVDOpen(void*, LocalData*);
extern int fn_80006354(LocalData*, void*, u32, u32);
extern void DVDClose(LocalData*);
void fn_1_D3020(void* unused, FaceWindowModule* output);

void fn_1_D2FC0(void) {
    struct {
        u32 a[16];
    } loc_8;

    strcpy(&loc_8, VERSION_SELECT("fze.", "fzp.", "fz."));
    strcat(&loc_8, "window");
    strcat(&loc_8, ".rel");
    fn_1_D3020(&loc_8, &lbl_1_bss_7ACF8);
}
/* fzgx:end fn_1_D2FC0 */

/* fzgx:begin fn_1_D3020 */
void fn_1_D3020(void* unused, FaceWindowModule* output) {
    LocalData local;
    Allocated* object;
    s32 size;

    if ((lbl_801A6CE0 & 0x8) == 0) {
        return;
    }
    output->data = 0;
    output->aux = 0;
    if (DVDOpen(unused, &local) == 0) {
        return;
    }
    size = (local.size + 0x1f) & ~0x1f;
    if (lbl_801A6CFC < 0x82000000) {
        object = fn_1_48E8(size, 0x20);
        output->data = object;
    } else {
        OSReport("Caution : Debug Window can't use. (Arena problem)\n");
        return;
    }
    if (fn_80006354(&local, output->data, size, 0) != 0) {
        object = output->data;
        size = 0x20;
        if (object->size != 0) {
            size = object->size;
        }
        output->aux = fn_1_48E8(size, 0x20);
        OSLink(output->data, output->aux);
        object = output->data;
        object->init();
    } else {
        OSReport("Caution : Debug Window can't use. (Cant read DVD)\n");
        output->data = 0;
    }
    DVDClose(&local);
}
/* fzgx:end fn_1_D3020 */

/* fzgx:begin fn_1_D3144 */
// fn_1_D3144: Conditionally call function pointer from BSS
void fn_1_D3144(void) {
    u32 fn_ptr = lbl_1_bss_7AD00;
    if (fn_ptr != 0) {
        ((void (*)(void))fn_ptr)();
    }
}
/* fzgx:end fn_1_D3144 */

/* fzgx:begin fn_1_D3178 */
void fn_1_D3178(void) {
    u32 fn_ptr = lbl_1_bss_7AD04;
    if (fn_ptr != 0) {
        ((void (*)(void))fn_ptr)();
    }
}
/* fzgx:end fn_1_D3178 */

/* fzgx:begin fn_1_D31AC */
void fn_1_D31AC(void) {
    u32 fn_ptr = lbl_1_bss_7AD08[0];
    if (fn_ptr != 0) {
        ((void (*)(void))fn_ptr)();
    }
}
/* fzgx:end fn_1_D31AC */

/* fzgx:begin fn_1_D31E0 */
void fn_1_D31E0(void) {
    u32 fn_ptr = lbl_1_bss_7AD24[0];
    if (fn_ptr != 0) {
        ((void (*)(void))fn_ptr)();
    }
}
/* fzgx:end fn_1_D31E0 */
