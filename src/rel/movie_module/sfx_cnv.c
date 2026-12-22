#include "sofdec/sfx.h"
#include "types.h"

typedef struct Sig_fn_12_748_MovieModule {
    u8 pad_00[0x4];
    s32 mode;           /* 0x04 */
    u8 pad_08[0x28];
    int value;          /* 0x30 */
    s32 state;          /* 0x34 */
    void *handle;       /* 0x38 */
} Sig_fn_12_748_MovieModule;

typedef struct MovieState {
    int pad0;
    int value;
    s32 stride;
    u8 padC[0x20];
    SFXAObject *alpha_obj;
    u8 pad30[0x4];
    u32 table_mode;
    u8 *table;
} MovieState;

typedef struct MovieData {
    int mode;
    int value;
    u32 unk_08;
    unsigned char pad[0x38];
    int field44;
    int field48;
    s32 unk_4C;
} MovieData;

typedef struct Fn12_A5C_3 {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0C;
    s32 f10;
    s32 f14;
    s32 f18;
} Fn12_A5C_3;

typedef struct Fn12_A5C_2 {
    u32 f00;
    s32 f04;
    s32 f08;
    s32 f0C;
    s32 f10;
    s32 f14;
} Fn12_A5C_2;


typedef struct fn_12_D88_Arg1 {
    s32 unk_0;
    s32 unk_4;
    s32 unk_8;
    s32 unk_C;
    u8 pad_10[0x4];
    s32 unk_14;
    s32 unk_18;
    u8 pad_1C[0x8];
    s32 unk_24;
    s32 unk_28;
} fn_12_D88_Arg1;

typedef struct Fn12_A5C_0 {
    u8 pad0[8];
    s32 field_08;
    s32 field_0C;
    u8 pad10[0x10];
    s32 field_20;
    u8 pad24[0x10];
    s32 field_34;
    s32 field_38;
} Fn12_A5C_0;

typedef struct Fn12_A5C_1 {
    u8 pad0[4];
    s32 field_04;
    s32 field_08;
    s32 field_0C;
    u8 pad10[4];
    s32 field_14;
    s32 field_18;
    u8 pad1C[8];
    s32 field_24;
    s32 field_28;
    u8 pad2C[0x20];
    s32 field_4C;
} Fn12_A5C_1;

typedef struct Fn12_8E4_Self {
    u32 unk_00;
    u32 unk_04;
    s32 field_08;
    s32 field_0c;
    u32 unk_10;
    u32 unk_14;
    u32 unk_18;
    u32 unk_1c;
    u32 field_20;
    u32 unk_24;
    u32 unk_28;
    u32 unk_2c;
    u32 unk_30;
    s32 field_34;
    u32 field_38;
} Fn12_8E4_Self;

typedef struct Fn12_8E4_Arg1 {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
    s32 unk_0c;
    u32 unk_10[15];
    u32 unk_4c;
} Fn12_8E4_Arg1;

typedef struct MovieModule {
    u8 unk0[4];
    s32 field4;
    u8 unk8[0x18];
    u32 field20;
} MovieModule;

typedef struct MovieArg {
    s32 value;
} MovieArg;

typedef struct {
    s32 a[10];
} fn_12_D88_Loc;

struct fn_12_F70_Arg0 {
    u8 pad_0[0x4];
    s32 unk_4;
    s32 unk_8;
    s32 unk_C;
    u8 pad_10[0x28];
    u32 unk_38;
};

typedef struct Sig_fn_12_740_MovieModule {
    u8 pad[0x60];
    int value;
} Sig_fn_12_740_MovieModule;




struct fn_12_F70_Arg1 {
    u8 pad_0[0x4];
    s32 unk_4;
    s32 unk_8;
    s32 unk_C;
    u8 pad_10[0x4];
    s32 unk_14;
    s32 unk_18;
    u8 pad_1C[0x8];
    s32 unk_24;
    s32 unk_28;
    u8 pad_2C[0x18];
    s32 unk_44;
    s32 unk_48;
};

struct fn_12_13D0_Arg1 {
    u8 pad_0[0x48];
    u32 unk_48;
};

typedef struct SFXFrameInfo {
    s32 format;
    SFXPlaneBuffer y;
    SFXPlaneBuffer cb;
    SFXPlaneBuffer cr;
    u8 reserved_34[0x10];
    s32 field_44;
    s32 field_48;
    s32 color_adjustment;
    u8 reserved_50[0x24];
    s32 field_74;
} SFXFrameInfo;

typedef MovieState Sig_fn_12_1578_MovieState;
typedef MovieData Sig_fn_12_1578_MovieData;

typedef struct MovieArgs {
    int a;
    int b;
    int c;
    int pad[3];
} MovieArgs;
extern void SFX_ReportError(void *handle, void *frame, const char *message);
extern void SFXZ_MakeZ32Table(uintptr_t, u32, uintptr_t);
extern void CFTFX_NoopB();
extern void CFTFX_NoopA();
extern void CFTFX_Ycc420ToRgba8Tile(Fn12_A5C_3 *, Fn12_A5C_2 *, intptr_t);
extern void SFXZ_MakeZ16Table(intptr_t, s32, intptr_t);
extern int SFX_GetCompoType();
extern s32 SFXZ_IsClipRangeValid(const MovieData *movie);
extern void sfxcnv_CnvZbitToCft32(Fn12_A5C_0 *param0, Fn12_A5C_1 *param1, s32 type, intptr_t param3);
extern void sfxcnv_CnvZbitToCft16(Fn12_8E4_Self *self, Fn12_8E4_Arg1 *arg1, s32 arg2, void *arg3);
extern void sfxcnv_CnvFrmZcmnImpl(MovieModule *module, MovieArg *arg1, s32 arg2, void *arg3);
extern void CFT_Ycc420plnToY84C44(fn_12_D88_Loc *, intptr_t, intptr_t, s32, s32);
extern void CFT_Ycc420plnToYcc422Tbl(void *, void *, uintptr_t);
extern void CFT_Ycc420plnToYcc422(void *, void *);
extern int fn_12_740(MovieModule *self);
extern int SFX_SUD_IsSet(MovieState *state);
extern int SFX_SUD_IsTypeD(struct fn_12_F70_Arg0 *);
extern int fn_12_738(struct MovieData *movie);
extern int fn_12_748(Sig_fn_12_748_MovieModule *);
extern void sfxcnv_CnvToYuv422();
extern void CFTFX_MakeYcc422ColAdjTbl(void* table);
extern void CFT_MakeYcc422DefaultTbl(void* buffer);
extern void sfxcnv_DispatchYuv422(Sig_fn_12_748_MovieModule *arg0, void *arg1, void *arg2);
extern void sfxcnv_CnvFrmYUV422(void *arg0, void *arg1, void *arg2);
extern u32 fn_12_68C(uintptr_t, u32);
extern u32 fn_12_6B8(uintptr_t, u32);
extern void fn_12_8B4(void *, void *, void *);
extern u32 SFX_GetStatus(void);
extern void sfxcnv_CnvFrmYUV422Field(uintptr_t arg0, struct fn_12_13D0_Arg1 *arg1, uintptr_t arg2);
extern void CFTFX_NoopF();
extern void CFTFX_NoopE();
extern void CFTFX_NoopC();
extern u32 SFX_GetCcirFx(void);
extern u32 CFTFX_Ycc420ToArgb8888Tbl(const CFTYcc420Planar *source, const CFTArgb8888Output *destination, const u8 *table);
extern void CFTFX_Ycc420ToArgb8888(const CFTYcc420Planar *source, const CFTArgb8888Output *destination);
extern void CFTFX_Ycc420ToYuyv(const void *source, void *destination, s32 width, s32 height);
extern void sfxcnv_CnvNormalYcc420ToArgb8888(SFXHandle *handle, SFXFrameInfo *frame, void *output);
extern void sfxcnv_CnvToArgb8888(SFXHandle *handle, SFXFrameInfo *frame, void *output);
extern void sfxcnv_CnvToArgb8888Legacy(MovieState *state, MovieData *data, int arg);
extern void CFTFX_NoopD();
extern void fn_12_2F04();

/* Dead-stripped CRI Sofdec SFX library functions whose literals remain in retail .rodata 0x60..0x194 */
void SFX_CnvFrmRgb888(void) {
    SFX_ReportError(0, 0, "E201312: sfxcnv_IsCnvUpHalf : compo is invalid.");
    SFX_ReportError(0, 0, "E301282: CnvToRgb888 : compo is not support.");
    SFX_ReportError(0, 0, "COMPO");
    SFX_ReportError(0, 0, "E301281: SFX_CnvFrmRgb888 : frmfmt is not support.");
}

void SFX_MakeTblZ32(void) {
    SFX_ReportError(0, 0, "E202281: SFX_MakeTblZ32 : zclip is not set.");
}

f32 SFX_MakeTblZ16(s32 value) {
    SFX_ReportError(0, 0, "E202282: SFX_MakeTblZ16 : zclip is not set.");
    return 1.164f * (f32)value;
}

void sfxcnv_MakeTable(void) {
    SFX_ReportError(0, 0, "E201311: sfxcnv_MakeTable : compo is not support.");
}

/* --- rel/movie_module/sfxcnv_CnvZbitToCft16.c --- */



void sfxcnv_CnvZbitToCft16(Fn12_8E4_Self *self, Fn12_8E4_Arg1 *arg1, s32 arg2, void *arg3) {
    struct { u32 v[6]; } vec_a;
    struct { u32 mode; void *dst; u32 v[4]; } vec_b;
    s32 x;
    s32 y;
    u32 mode;
    s32 cond;

    vec_a.v[0] = arg1->unk_04;
    vec_a.v[1] = arg1->unk_08;
    vec_a.v[2] = arg1->unk_0c;
    vec_a.v[3] = 0x40;

    if (self->field_08 == 0) {
        x = (s32)arg1->unk_08;
    } else {
        x = self->field_08;
    }
    if (self->field_0c == 0) {
        y = arg1->unk_0c / 2;
    } else {
        y = self->field_0c;
    }

    switch (arg2) {
    case 0x10:
        mode = 1;
        break;
    case 0x18:
        mode = 2;
        break;
    case 0x20:
        mode = 3;
        break;
    case 0:
    default:
        SFX_ReportError(0, 0, "E201313: sfxcnv_CnvZbitToCft : zbit is invalid.");
        mode = 0;
        break;
    }

    vec_b.mode = mode;
    vec_b.dst = arg3;
    vec_b.v[0] = (u32)x;
    vec_b.v[1] = (u32)y;
    vec_b.v[2] = arg1->unk_08;
    vec_b.v[3] = (u32)(arg1->unk_0c / 2);

    switch (arg2) {
    case 0x10:
        break;
    case 0x20:
        cond = (self->field_34 != 100);
        if (cond == 1) {
            self->field_34 = 13;
            SFXZ_MakeZ32Table(self->field_20, arg1->unk_4c, self->field_38);
        }
        CFTFX_NoopB(&vec_a, &vec_b, self->field_38);
        break;
    }
}

void sfxcnv_CnvZbitToCft32(Fn12_A5C_0 *param0, Fn12_A5C_1 *param1, s32 type, intptr_t param3) {
    Fn12_A5C_3 var3;
    Fn12_A5C_2 var2;
    s32 product;
    s32 half;
    s32 quarter;
    s32 local1;
    s32 local2;
    s32 code;
    product = param1->field_08 * param1->field_0C;
    half = product / 2;

    var3.f00 = param1->field_04 + half;
    var3.f04 = ((quarter = half / 2) + (param1->field_14));
    var3.f08 = param1->field_24 + quarter;
    var3.f0C = param1->field_08;
    var3.f10 = param1->field_18;
    var3.f14 = param1->field_28;
    var3.f18 = 0;

    if (param0->field_08 == 0) {
        local1 = param1->field_08;
    } else {
        local1 = param0->field_08;
    }
    if (param0->field_0C == 0) {
        local2 = param1->field_0C / 2;
    } else {
        local2 = param0->field_0C;
    }

    switch (type) {
    case 0x10:
        code = 1;
        break;
    case 0x18:
        code = 2;
        break;
    case 0x20:
        code = 3;
        break;
    case 0:
    default:
        SFX_ReportError(0, 0, "E201313: sfxcnv_CnvZbitToCft : zbit is invalid.");
        code = 0;
        break;
    }

    var2.f00 = code;
    var2.f04 = param3;
    var2.f08 = local1;
    var2.f0C = local2;
    var2.f10 = param1->field_08;
    var2.f14 = param1->field_0C / 2;

    switch (type) {
    case 0x10: {
        s32 flag = (param0->field_34 != 100);
        if (flag == 1) {
            param0->field_34 = 11;
            SFXZ_MakeZ16Table(param0->field_20, param1->field_4C, param0->field_38);
        }
        CFTFX_NoopA(&var3, &var2, param0->field_38);
        break;
    }
    case 0x20: {
        s32 flag = (param0->field_34 != 100);
        if (flag == 1) {
            param0->field_34 = 13;
            SFXZ_MakeZ32Table(param0->field_20, param1->field_4C, param0->field_38);
        }
        CFTFX_Ycc420ToRgba8Tile(&var3, &var2, param0->field_38);
        break;
    }
    }
}

void sfxcnv_CnvFrmZcmnImpl(MovieModule *module, MovieArg *arg1, s32 arg2, void *arg3) {
    if (module->field4 == 0) {
        module->field4 = ((u32)SFX_GetCompoType(arg1, "COMPO"));
    }

    if (SFXZ_IsClipRangeValid( (const MovieData *)(u32)(module->field20)) != 1) {
        SFX_ReportError( (void *)(module), (void *)(arg1), "E201315: sfxcnv_CnvFrmZcmn : zclip is not set.");
    } else {
        switch (arg1->value) {
        case 3:
            sfxcnv_CnvZbitToCft32( (Fn12_A5C_0 *)(void *)(module), (Fn12_A5C_1 *)(void *)(arg1), arg2, (intptr_t)(void *)(arg3));
            break;
        case 2:
            sfxcnv_CnvZbitToCft16( (Fn12_8E4_Self *)(void *)(module), (Fn12_8E4_Arg1 *)(void *)(arg1), arg2, arg3);
            break;
        case 1:
        default:
            SFX_ReportError( (void *)(module), (void *)(arg1), "E201191: SFX_CnvFrmZcmn : frmfmt is not support.");
            break;
        }
    }
}

void sfxcnv_CnvFrmZ32(u32 arg0, u32 arg1, u32 arg2) {
    sfxcnv_CnvFrmZcmnImpl( (MovieModule *)(u32)(arg0), (MovieArg *)(u32)(arg1), 0x20, (void *)(u32)(arg2));
}

/* --- rel/movie_module/sfxcnv_CnvFrmZ16.c --- */

void sfxcnv_CnvFrmZ16(void *arg0, void *arg1, void *arg2) {
    sfxcnv_CnvFrmZcmnImpl( (MovieModule *)(void *)(arg0), (MovieArg *)(void *)(arg1), 16, arg2);
}

/* --- rel/movie_module/sfxcnv_CnvFrmY84C44.c --- */

typedef struct fn_12_D88_Arg0 {
    u8 pad_0[0x4];
    s32 unk_4;
    s32 unk_8;
    s32 unk_C;
} fn_12_D88_Arg0;


/* retail's 0x50 frame holds ten words here; sfxcnv_CnvFrmY84C44 fills the first six */



static inline void cnv_to(fn_12_D88_Arg0 *arg0, fn_12_D88_Arg1 *arg1, s32 arg2, s32 arg3) {
    fn_12_D88_Loc loc;
    s32 width;
    s32 height;
    s32 t;

    switch (arg0->unk_4) {
    case 0x11:
    case 0x101:
        loc.a[0] = arg1->unk_4;
        loc.a[1] = arg1->unk_14;
        loc.a[2] = arg1->unk_24;
        loc.a[3] = arg1->unk_8;
        loc.a[4] = arg1->unk_18;
        loc.a[5] = arg1->unk_28;
        width = (arg0->unk_8 == 0) ? arg1->unk_8 : arg0->unk_8;
        height = arg0->unk_C;
        if (height == 0) {
            height = arg1->unk_C;
        }
        switch (arg0->unk_4) {
        case 0x11:
        case 0x31:
        case 0x41:
        case 0xf1:
        case 0x1001:
            t = 0;
            break;
        case 0x21:
        case 0x101:
            t = 1;
            break;
        default:
            SFX_ReportError( 0, 0, ("E201312: sfxcnv_IsCnvUpHalf : compo is invalid."));
            t = 0;
            break;
        }
        if (t == 1) {
            height /= 2;
        }
        CFT_Ycc420plnToY84C44(&loc, arg2, arg3, width, height);
        break;
    case 0x21:
    case 0x31:
    case 0x41:
    case 0xf1:
    case 0x1001:
    default:
        SFX_ReportError( (void *)(arg0), (void *)(arg1), ("E201192: CnvToY84C44 : compo is not support."));
        break;
    }
}

void sfxcnv_CnvFrmY84C44(fn_12_D88_Arg0 *arg0, fn_12_D88_Arg1 *arg1, s32 arg2, s32 arg3) {
    s32 mode;

    mode = arg1->unk_0;
    if (arg0->unk_4 == 0) {
        arg0->unk_4 = SFX_GetCompoType(arg1, "COMPO");
    }

    switch (mode) {
    case 3:
        cnv_to(arg0, arg1, arg2, arg3);
        break;
    case 1:
    case 2:
    default:
        SFX_ReportError( (void *)(arg0), (void *)(arg1), ("E201193: SFX_CnvFrmY84C44 : frmfmt is not support."));
        break;
    }
}

typedef struct {
    u32 a[6];
} fn_12_F70_Loc24;

typedef struct {
    u32 a[7];
} fn_12_F70_Loc8;


void sfxcnv_CnvToYuv422(arg0, arg1, arg2, arg3)
struct fn_12_F70_Arg0 *arg0;
struct fn_12_F70_Arg1 *arg1;
u32 arg2;
s32 arg3;
{
    fn_12_F70_Loc24 loc24;
    fn_12_F70_Loc8 loc8;
    s32 t;
    s32 flag;
    s32 var;

    flag = 0;
    var = 0;
    loc24.a[0] = arg1->unk_4;
    loc24.a[1] = arg1->unk_14;
    loc24.a[2] = arg1->unk_24;
    loc24.a[3] = arg1->unk_8;
    loc24.a[4] = arg1->unk_18;
    loc24.a[5] = arg1->unk_28;
    loc8.a[0] = arg2;
    loc8.a[1] = arg1->unk_44;

    switch (arg0->unk_4) {
    case 0x11:
    case 0x31:
    case 0x41:
    case 0xf1:
    case 0x1001:
        t = 0;
        break;
    case 0x21:
    case 0x101:
        t = 1;
        break;
    default:
        SFX_ReportError( 0, 0, "E201312: sfxcnv_IsCnvUpHalf : compo is invalid.");
        t = 0;
        break;
    }

    if (t == 1) {
        loc8.a[2] = arg1->unk_48 / 2;
    } else {
        loc8.a[2] = arg1->unk_48;
    }

    if (arg0->unk_8 == 0) {
        loc8.a[3] = arg1->unk_8;
    } else {
        loc8.a[3] = arg0->unk_8;
    }

    if (arg0->unk_C == 0) {
        loc8.a[6] = arg1->unk_C;
    } else {
        loc8.a[6] = arg0->unk_C;
    }

    switch (fn_12_740( (MovieModule *)(struct fn_12_F70_Arg0 *)(arg0))) {
    case -1:
        var = 0;
        if (SFX_SUD_IsSet( (MovieState *)(struct fn_12_F70_Arg0 *)(arg0)) == 1) {
            if (SFX_SUD_IsTypeD(arg0) == 1) {
                if (fn_12_738( (struct MovieData *)(struct fn_12_F70_Arg0 *)(arg0)) == 0) {
                    var = 1;
                }
            }
        }
        break;
    case 0:
        var = 0;
        break;
    case 1:
        var = 1;
        break;
    default:
        var = 0;
        break;
    }

    if (var == 1) {
        loc8.a[4] = 2;
    } else {
        loc8.a[4] = 1;
    }

    if (arg3 == 1) {
        u32 x = arg0->unk_38;
        if (flag != 1) {
            CFT_Ycc420plnToYcc422Tbl(&loc24, &loc8, x);
        }
    } else {
        if (flag != 1) {
            CFT_Ycc420plnToYcc422(&loc24, &loc8);
        }
    }
}

void sfxcnv_DispatchYuv422(Sig_fn_12_748_MovieModule *arg0, void *arg1, void *arg2) {
    s32 temp_r0;
    s32 var_r0;
    s32 temp_r3;
    s32 var_r0_2;
    s32 temp_r3_2;

    temp_r0 = arg0->mode;
    switch (temp_r0) {                              /* irregular */
    case 0x11:
        if (fn_12_748((Sig_fn_12_748_MovieModule *)(arg0)) != 1) {
            sfxcnv_CnvToYuv422((uintptr_t)((uintptr_t)(arg0)), (uintptr_t)(arg1), (void *)(arg2), (u32)(0U));
            return;
        }
        temp_r3 = arg0->state;
        var_r0 = 1;
        if (temp_r3 == 0x64) {
            var_r0 = 0;
        } else if (temp_r3 == 0x16) {
            var_r0 = 0;
        }
        if (var_r0 == 1) {
            arg0->state = 0x16;
            CFTFX_MakeYcc422ColAdjTbl(arg0->handle);
        }
        sfxcnv_CnvToYuv422((uintptr_t)((uintptr_t)(arg0)), (uintptr_t)(arg1), (void *)(arg2), (u32)(1U));
        return;
    case 0x101:
        sfxcnv_CnvToYuv422((uintptr_t)((uintptr_t)(arg0)), (uintptr_t)(arg1), (void *)(arg2), (u32)(0U));
        return;
    case 0x1001:
        temp_r3_2 = arg0->state;
        var_r0_2 = 1;
        if (temp_r3_2 == 0x64) {
            var_r0_2 = 0;
        } else if (temp_r3_2 == 0x15) {
            var_r0_2 = 0;
        }
        if (var_r0_2 == 1) {
            arg0->state = 0x15;
            CFT_MakeYcc422DefaultTbl(arg0->handle);
        }
        sfxcnv_CnvToYuv422((uintptr_t)((uintptr_t)(arg0)), (uintptr_t)(arg1), (void *)(arg2), (u32)(1U));
        return;
    default:
    case 0x41:
    case 0xF1:
    case 0x21:
    case 0x31:
        SFX_ReportError((void *)arg0, arg1, "E201182: CnvToYuv422 : compo is not support.");
        return;
    }
}

void sfxcnv_CnvFrmYUV422(void *arg0, void *arg1, void *arg2) {
    s32 value;
    value = *(s32 *)arg1;
    if (((Sig_fn_12_748_MovieModule *)arg0)->mode == 0) {
        ((Sig_fn_12_748_MovieModule *)arg0)->mode = (s32)SFX_GetCompoType(arg1, "COMPO");
    }
    switch (value) {
    case 3:
        sfxcnv_DispatchYuv422( (Sig_fn_12_748_MovieModule *)(arg0), arg1, arg2);
        break;
    case 2:
    default:
        SFX_ReportError( (void *)(arg0), (void *)(arg1), "E201183: SFX_CnvFrmYUV422 : frmfmt is not support.");
        break;
    }
}

/* Dead-stripped CRI Sofdec SFX macroblock functions whose literals remain in retail .rodata 0x2F0..0x3E0 */
void SFX_CnvFrmARGB8888Mb(void) {
    SFX_ReportError(0, 0, "E212182: CnvToArgb8888mb : compo is not support.");
    SFX_ReportError(0, 0, "E212173: sfxcnv_CnvFrmYcc420mbToArgb8888mb() : compo is not support.");
    SFX_ReportError(0, 0, "E212171: SFX_CnvFrmARGB8888Mb : function is not support.");
}

void SFX_CnvFrmMbARGB8888(void) {
    SFX_ReportError(0, 0, "E212172: SFX_CnvFrmMbARGB8888 : frmfmt is not support.");
}

void sfxcnv_CnvFrmYUV422Field(uintptr_t arg0, struct fn_12_13D0_Arg1 *arg1, uintptr_t arg2) {
    u32 v0;
    u32 v1;
    s32 v2;
    u32 loc_C[1];
    u32 loc_8[1];

    v0 = arg1->unk_48;
    fn_12_8B4((void *)arg0, (void *)&loc_C, (void *)loc_8);
    v1 = arg1->unk_48;
    v2 = ((s32)(((u32)v0 >> 31) + v0) >> 1);
    arg1->unk_48 = ((s32)(((u32)v1 >> 31) + v1) >> 1);
    fn_12_68C((uintptr_t)arg1, v2);
    sfxcnv_CnvFrmYUV422( (void *)(uintptr_t)(arg0), (void *)arg1, (void *)(uintptr_t)(arg2));
    fn_12_68C((uintptr_t)arg1, v0);
    fn_12_6B8((uintptr_t)arg1, v2);
    sfxcnv_CnvFrmYUV422( (void *)(uintptr_t)(arg0), (void *)arg1, (void *)(uintptr_t)((arg2 + (loc_C[0] << 1))));
}

/* Build setting, not a device: this unit is built with -use_lmw_stmw on, like every other C unit of movie_module
 * (79 units). Retail evidence (2026-12-04, all movie_module objects): all 113 functions that save 5 or more GPRs use
 * stmw/lmw and none saves them with individual stw or _savegpr; functions saving 1-4 GPRs use stw (MWCC's threshold
 * under this flag). In this file: 8 stmw functions (5-7 registers) and 5 four-or-fewer register functions with stw.
 * So the CRI Sofdec objects were built with lmw/stmw on. */

/* --- rel/movie_module/sfxcnv_CnvFrmYUV422Dispatch.c --- */
struct Sig_fn_12_13D0_fn_12_13D0_Arg1 {
    u8 pad_0[0x48];
    u32 unk_48;
};

void sfxcnv_CnvFrmYUV422Dispatch(Sig_fn_12_740_MovieModule *arg0, struct Sig_fn_12_13D0_fn_12_13D0_Arg1 *arg1, void *arg2) {
    s32 temp_r3;
    s32 var_r31;

    if ((s32)SFX_GetStatus() == 0) {
        temp_r3 = fn_12_740((MovieModule *)(arg0));
        switch (temp_r3) {                          /* irregular */
        case -1:
            var_r31 = 0;
            if ((SFX_SUD_IsSet((MovieState *)arg0) == 1) && (SFX_SUD_IsTypeD((struct fn_12_F70_Arg0 *)arg0) == 1) && (fn_12_738((struct MovieData *)arg0) == 0)) {
                var_r31 = 1;
            }
            break;
        case 0:
            var_r31 = 0;
            break;
        case 1:
            var_r31 = 1;
            break;
        default:
            var_r31 = 0;
            break;
        }
        if (var_r31 == 1) {
            sfxcnv_CnvFrmYUV422Field((uintptr_t)(arg0), (struct fn_12_13D0_Arg1 *)(arg1), (uintptr_t)(arg2));
            return;
        }
        goto block_16; /* Preserves the retail branch. */
    }
block_16:
    sfxcnv_CnvFrmYUV422((void *)(arg0), (void *)(arg1), (void *)(arg2));
}

/* --- rel/movie_module/sfxcnv_CnvToArgb8888Legacy.c --- */
extern void SFX_ReportError(void *handle, void *frame, const char *message);


static inline void fn_12_1578_MakeTable(u8 *v30) {
    s32 v23;
    for (v23 = 0; v23 <= 15; v23++) {
        v30[v23] = 0;
    }
    for (v23 = 16; v23 <= 235; v23++) {
        v30[v23] = (u8)(1.164f * (f32)(v23 - 16));
    }
    for (v23 = 236; v23 <= 255; v23++) {
        v30[v23] = 255;
    }
}

void sfxcnv_CnvToArgb8888Legacy(MovieState *arg0, MovieData *arg1, int arg2) {
    int v0;
    uintptr_t v1;
    f32 v2;
    u32 unk_1;
    int v4;
    u32 v5;
    u32 unk_2;
    int v7;
    u32 v8;
    u32 unk_3;
    int v10;
    u32 v11;
    u32 v12;
    s32 v13;
    u32 unk_4;
    int v15;
    u32 v16;
    u32 unk_5;
    int v18;
    u32 v19;
    int v20;
    u32 v21;
    f64 v22;
    s32 v23;
    f64 v24;
    u32 v25;
    int v26;
    u32 v27;
    int v28;
    int v29;
    u8 *v30;
    int v31;
    int v32;
    f32 v33;
    s32 v34;
    s32 v35;
    f32 v36;
    s32 v37;
    f32 v38;
    u32 v39;
    s32 v40;
    f64 v41;
    int v42;
    u32 v43;
    u32 unk_6;
    int v45;
    u32 v46;
    u32 loc_C8[6];
    u32 loc_B0[6];
    u32 loc_98[6];
    u32 loc_80[6];
    u32 loc_68[6];
    u32 loc_50[6];
    u32 loc_44[3];
    u32 loc_38[3];
    u32 loc_2C[3];
    u32 loc_20[3];
    u32 loc_14[3];
    u32 loc_8[3];
    /* frame */
    int t0;

    int t9;
    /* 6 instruction(s) not lifted: see the ??? markers */
    v0 = ((Sig_fn_12_1578_MovieState *)(arg0))->value;
    switch ((s32)v0) {
    case 17:
    t0 = fn_12_748((Sig_fn_12_748_MovieModule *)arg0);
    v1 = t0;
    if ((intptr_t)v1 != 1) {
    loc_44[0] = ((Sig_fn_12_1578_MovieData *)(arg1))->value;
    v1 = arg1->field44;
    loc_44[1] = v1;
    loc_44[2] = ((Sig_fn_12_1578_MovieData *)(arg1))->field48;
    loc_C8[0] = arg2;
    loc_C8[1] = v1;
    v4 = ((Sig_fn_12_1578_MovieState *)(arg0))->value;
    switch ((s32)v4) {
    case 17:
case 49:
case 65:
case 241:
case 4097:
    v4 = 0;
    break;
    case 33:
case 257:
    v4 = 1;
    break;
    default:
    v1 = 0;
    SFX_ReportError((void *)v1, 0, "E201312: sfxcnv_IsCnvUpHalf : compo is invalid.");
    v4 = 0;
    }
    if (v4 == 1) {
    v1 = ((Sig_fn_12_1578_MovieData *)(arg1))->field48;
    loc_C8[2] = ((s32)(((u32)v1 >> 31) + v1) >> 1);
    } else {
    loc_C8[2] = ((Sig_fn_12_1578_MovieData *)(arg1))->field48;
    }
    if (arg0->stride == 0) {
    v5 = (arg1->unk_08 << 2);
    loc_C8[3] = v5;
    } else {
    loc_C8[3] = arg0->stride;
    }
    CFTFX_NoopF(loc_44, loc_C8);
    } else {
    v1 = *(u32 *)((u8 *)arg0 + 52);
    v0 = 1;
    if ((intptr_t)v1 == 100) {
    v0 = 0;
    } else if ((intptr_t)v1 == 21) {
    v0 = 0;
    }
    if (v0 == 1) {
    *(u32 *)((u8 *)arg0 + 52) = 21;
    v1 = (uintptr_t)arg0->table;
    CFT_MakeYcc422DefaultTbl((void *)v1);
    }
    loc_38[0] = ((Sig_fn_12_1578_MovieData *)(arg1))->value;
    v1 = arg1->field44;
    loc_38[1] = v1;
    loc_38[2] = ((Sig_fn_12_1578_MovieData *)(arg1))->field48;
    loc_B0[0] = arg2;
    loc_B0[1] = v1;
    v7 = ((Sig_fn_12_1578_MovieState *)(arg0))->value;
    switch ((s32)v7) {
    case 17:
case 49:
case 65:
case 241:
case 4097:
    v7 = 0;
    break;
    case 33:
case 257:
    v7 = 1;
    break;
    default:
    v1 = 0;
    SFX_ReportError((void *)v1, 0, "E201312: sfxcnv_IsCnvUpHalf : compo is invalid.");
    v7 = 0;
    }
    if (v7 == 1) {
    v1 = ((Sig_fn_12_1578_MovieData *)(arg1))->field48;
    loc_B0[2] = ((s32)(((u32)v1 >> 31) + v1) >> 1);
    } else {
    loc_B0[2] = ((Sig_fn_12_1578_MovieData *)(arg1))->field48;
    }
    if (arg0->stride == 0) {
    v8 = (arg1->unk_08 << 2);
    loc_B0[3] = v8;
    } else {
    loc_B0[3] = arg0->stride;
    }
    CFTFX_NoopC(loc_38, loc_B0, (void *)arg0->table);
    break;
    case 4097:
    v1 = *(u32 *)((u8 *)arg0 + 52);
    v0 = 1;
    if ((intptr_t)v1 == 100) {
    v0 = 0;
    } else if ((intptr_t)v1 == 21) {
    v0 = 0;
    }
    if (v0 == 1) {
    *(u32 *)((u8 *)arg0 + 52) = 21;
    v1 = (uintptr_t)arg0->table;
    CFT_MakeYcc422DefaultTbl((void *)v1);
    }
    loc_2C[0] = ((Sig_fn_12_1578_MovieData *)(arg1))->value;
    v1 = arg1->field44;
    loc_2C[1] = v1;
    loc_2C[2] = ((Sig_fn_12_1578_MovieData *)(arg1))->field48;
    loc_98[0] = arg2;
    loc_98[1] = v1;
    v10 = ((Sig_fn_12_1578_MovieState *)(arg0))->value;
    switch ((s32)v10) {
    case 17:
case 49:
case 65:
case 241:
case 4097:
    v10 = 0;
    break;
    case 33:
case 257:
    v10 = 1;
    break;
    default:
    v1 = 0;
    SFX_ReportError((void *)v1, 0, "E201312: sfxcnv_IsCnvUpHalf : compo is invalid.");
    v10 = 0;
    }
    if (v10 == 1) {
    v1 = ((Sig_fn_12_1578_MovieData *)(arg1))->field48;
    loc_98[2] = ((s32)(((u32)v1 >> 31) + v1) >> 1);
    } else {
    loc_98[2] = ((Sig_fn_12_1578_MovieData *)(arg1))->field48;
    }
    if (arg0->stride == 0) {
    v11 = (arg1->unk_08 << 2);
    loc_98[3] = v11;
    } else {
    loc_98[3] = arg0->stride;
    }
    CFTFX_NoopC(loc_2C, loc_98, (void *)arg0->table);
    break;
    case 49:
    v12 = arg0->table_mode;
    v13 = 1;
    if ((s32)v12 == 100) {
    v13 = 0;
    } else if ((s32)v12 == 2) {
    v1 = (uintptr_t)arg0->alpha_obj;
    t9 = SFXA_NeedLuminanceUpdate((SFXAObject *)v1);
    v1 = t9;
    if ((intptr_t)v1 != 1) {
    v13 = 0;
    }
    }
    if (v13 == 1) {
    arg0->table_mode = 2;
    v1 = (uintptr_t)arg0->alpha_obj;
    SFXA_UpdateLuminanceTable((SFXAObject *)v1, arg1->unk_4C, (void *)arg0->table);
    }
    loc_20[0] = ((Sig_fn_12_1578_MovieData *)(arg1))->value;
    v1 = arg1->field44;
    loc_20[1] = v1;
    loc_20[2] = ((Sig_fn_12_1578_MovieData *)(arg1))->field48;
    loc_80[0] = arg2;
    loc_80[1] = v1;
    v15 = ((Sig_fn_12_1578_MovieState *)(arg0))->value;
    switch ((s32)v15) {
    case 17:
case 49:
case 65:
case 241:
case 4097:
    v15 = 0;
    break;
    case 33:
case 257:
    v15 = 1;
    break;
    default:
    v1 = 0;
    SFX_ReportError((void *)v1, 0, "E201312: sfxcnv_IsCnvUpHalf : compo is invalid.");
    v15 = 0;
    }
    if (v15 == 1) {
    v1 = ((Sig_fn_12_1578_MovieData *)(arg1))->field48;
    loc_80[2] = ((s32)(((u32)v1 >> 31) + v1) >> 1);
    } else {
    loc_80[2] = ((Sig_fn_12_1578_MovieData *)(arg1))->field48;
    }
    if (arg0->stride == 0) {
    v16 = (arg1->unk_08 << 2);
    loc_80[3] = v16;
    } else {
    loc_80[3] = arg0->stride;
    }
    CFTFX_NoopC(loc_20, loc_80, (void *)arg0->table);
    break;
    case 65:
    v1 = *(u32 *)((u8 *)arg0 + 52);
    v0 = 1;
    if ((intptr_t)v1 == 100) {
    v0 = 0;
    } else if ((intptr_t)v1 == 3) {
    v0 = 0;
    }
    if (v0 == 1) {
    *(u32 *)((u8 *)arg0 + 52) = 3;
    v1 = (uintptr_t)arg0->alpha_obj;
    SFXA_ApplyDefaultTable((SFXAObject *)v1, arg1->unk_4C, (void *)arg0->table);
    }
    loc_14[0] = ((Sig_fn_12_1578_MovieData *)(arg1))->value;
    v1 = arg1->field44;
    loc_14[1] = v1;
    loc_14[2] = ((Sig_fn_12_1578_MovieData *)(arg1))->field48;
    loc_68[0] = arg2;
    loc_68[1] = v1;
    v18 = ((Sig_fn_12_1578_MovieState *)(arg0))->value;
    switch ((s32)v18) {
    case 17:
case 49:
case 65:
case 241:
case 4097:
    v18 = 0;
    break;
    case 33:
case 257:
    v18 = 1;
    break;
    default:
    v1 = 0;
    SFX_ReportError((void *)v1, 0, "E201312: sfxcnv_IsCnvUpHalf : compo is invalid.");
    v18 = 0;
    }
    if (v18 == 1) {
    v1 = ((Sig_fn_12_1578_MovieData *)(arg1))->field48;
    loc_68[2] = ((s32)(((u32)v1 >> 31) + v1) >> 1);
    } else {
    loc_68[2] = ((Sig_fn_12_1578_MovieData *)(arg1))->field48;
    }
    if (arg0->stride == 0) {
    v19 = (arg1->unk_08 << 2);
    loc_68[3] = v19;
    } else {
    loc_68[3] = arg0->stride;
    }
    CFTFX_NoopC(loc_14, loc_68, (void *)arg0->table);
    break;
    case 33:
    v1 = *(u32 *)((u8 *)arg0 + 52);
    v0 = 1;
    if ((intptr_t)v1 == 100) {
    v0 = 0;
    } else if ((intptr_t)v1 == 1) {
    v0 = 0;
    }
    if (v0 == 1) {
    *(u32 *)((u8 *)arg0 + 52) = 1;
    fn_12_1578_MakeTable(arg0->table);
    }
    loc_8[0] = ((Sig_fn_12_1578_MovieData *)(arg1))->value;
    loc_8[1] = arg1->field44;
    loc_8[2] = arg1->field48;
    loc_50[0] = arg2;
    loc_50[1] = arg1->field44;
    loc_50[2] = arg1->field48 / 2;
    if (arg0->stride == 0) {
    v43 = (arg1->unk_08 << 2);
    loc_50[3] = v43;
    } else {
    loc_50[3] = arg0->stride;
    }
    CFTFX_NoopF(loc_8, loc_50);
    loc_8[0] = ((Sig_fn_12_1578_MovieData *)(arg1))->value;
    v1 = arg1->field44;
    loc_8[1] = v1;
    v45 = ((Sig_fn_12_1578_MovieData *)(arg1))->field48;
    loc_8[2] = v45;
    loc_50[0] = arg2;
    loc_50[1] = v1;
    loc_50[2] = v45;
    if (arg0->stride == 0) {
    v46 = (arg1->unk_08 << 2);
    loc_50[3] = v46;
    } else {
    loc_50[3] = arg0->stride;
    }
    CFTFX_NoopE(loc_8, loc_50, (void *)arg0->table);
    break;
    default:
    case 241:
    case 257:
    v1 = (uintptr_t)(arg0);
    SFX_ReportError((void *)v1, (void *)arg1, "E201182: CnvToArgb8888 : compo is not support.");
    }
    }
}

// 0x00001F84..0x000023CC






void sfxcnv_CnvNormalYcc420ToArgb8888(SFXHandle *handle, SFXFrameInfo *frame, void *output)
{
    s32 guard;
    CFTYcc420Planar second_source;
    CFTArgb8888Output second_destination;
    CFTArgb8888Output destination;
    CFTYcc420Planar source;
    s32 flag;
    s32 half;
    s32 quarter;

    source.y = frame->y.pixels;
    source.cb = frame->cb.pixels;
    source.cr = frame->cr.pixels;
    source.y_stride = frame->y.width;
    source.cb_stride = frame->cb.width;
    source.cr_stride = frame->cr.width;

    destination.plane.pixels = output;
    destination.plane.width = frame->field_44;

    switch (handle->composition_mode) {
    case 0x11:
    case 0x31:
    case 0x41:
    case 0xF1:
    case 0x1001:
        flag = 0;
        break;
    case 0x21:
    case 0x101:
        flag = 1;
        break;
    default:
        SFX_ReportError(0, 0, "E201312: sfxcnv_IsCnvUpHalf : compo is invalid.");
        flag = 0;
        break;
    }

    if (flag == 1) {
        destination.plane.height = frame->field_48 / 2;
    }
    else {
        destination.plane.height = frame->field_48;
    }

    if (handle->output_pitch == 0) {
        destination.plane.pitch = frame->y.width * 4;
    }
    else {
        destination.plane.pitch = handle->output_pitch;
    }

    guard = 0;
    (void) guard;  /* fzgx: keeps the web at its definition */
    if (frame->field_74 == 1) {
        if (guard != 1) {
            fn_12_3D144(&source, &destination);
        }
    }
    else {
        if (guard != 1) {
            fn_12_3D144(&source, &destination);
        }
    }

    half = (frame->y.width * frame->y.height) / 2;
    quarter = half;
    quarter /= 2;
    second_source.y = (const u8 *)frame->y.pixels + half;
    second_source.cb = (const u8 *)frame->cb.pixels + quarter;
    second_source.cr = (const u8 *)frame->cr.pixels + quarter;
    second_source.y_stride = frame->y.width;
    second_source.cb_stride = frame->cb.width;
    second_source.cr_stride = frame->cr.width;

    second_destination.plane.pixels = output;
    second_destination.plane.width = frame->field_44;
    second_destination.plane.height = frame->field_48 / 2;
    if (!(handle->output_pitch)) {
        second_destination.plane.pitch = frame->y.width * 4;
    }
    else {
        second_destination.plane.pitch = handle->output_pitch;
    }

    if (((s32)SFX_GetCcirFx()) == 1) {
        CFTFX_Ycc420ToArgb8888Tbl(&second_source, &second_destination, handle->work_buffers[0]);
    }
    else {
        CFTFX_Ycc420ToArgb8888(&second_source, &second_destination);
    }
}









static inline s32 sfxcnv_IsCnvUpHalf(SFXHandle *handle)
{
    switch (handle->composition_mode) {
    case 0x11:
    case 0x31:
    case 0x41:
    case 0xF1:
    case 0x1001:
        return 0;
    case 0x21:
    case 0x101:
        return 1;
    default:
        SFX_ReportError( 0, 0, ("E201312: sfxcnv_IsCnvUpHalf : compo is invalid."));
        return 0;
    }
}

static inline void SFX_MakeTable(SFXHandle *handle, SFXFrameInfo *frame, s32 compo)
{
    s32 cur = handle->table_type;
    s32 make_table = 1;
    s32 i;
    u8 *table;

    if (cur == 100) {
        make_table = 0;
    } else if (cur == compo) {
        switch (compo) {
        case 2:
            if (SFXA_NeedLuminanceUpdate(handle->alpha) != 1) {
                make_table = 0;
            }
            break;
        default:
            make_table = 0;
            break;
        }
    }

    if (make_table != 1) {
        return;
    }

    handle->table_type = compo;
    switch (compo) {
    case 2:
        SFXA_UpdateLuminanceTable(handle->alpha, frame->color_adjustment, (CFTArgbTable *)handle->work_buffers[0]);
        break;
    case 3:
        SFXA_ApplyDefaultTable(handle->alpha, frame->color_adjustment, (CFTArgbTable *)handle->work_buffers[0]);
        break;
    case 0x15:
        CFT_MakeYcc422DefaultTbl(handle->work_buffers[0]);
        break;
    case 1:
        table = handle->work_buffers[0];
        for (i = 0; i <= 15; i++) {
            table[i] = 0;
        }
        for (i = 16; i <= 235; i++) {
            table[i] = 1.164f * (i - 16);
        }
        for (i = 236; i <= 255; i++) {
            table[i] = 255;
        }
        break;
    }
}

static inline void sfxcnv_CnvNormalYcc420plnToArgb8888(SFXHandle *handle, SFXFrameInfo *frame, void *output, s32 use_table)
{
    CFTYcc420Planar source;
    CFTArgb8888Output destination;
    const CFTArgbTable *table;
    s32 err;

    source.y = frame->y.pixels;
    source.cb = frame->cb.pixels;
    source.cr = frame->cr.pixels;
    source.y_stride = frame->y.width;
    source.cb_stride = frame->cb.width;
    source.cr_stride = frame->cr.width;

    destination.plane.pixels = output;
    destination.plane.width = frame->field_44;
    if (sfxcnv_IsCnvUpHalf(handle) == 1) {
        destination.plane.height = frame->field_48 / 2;
    } else {
        destination.plane.height = frame->field_48;
    }

    if (handle->output_pitch == 0) {
        destination.plane.pitch = frame->y.width * 4;
    } else {
        destination.plane.pitch = handle->output_pitch;
    }

    err = 0;
    if (use_table == 1) {
        table = (const CFTArgbTable *)handle->work_buffers[0];
    } else {
        table = 0;
    }

    if (frame->field_74 == 1) {
        if (table != 0) {
            if (err != 1) {
                fn_12_3CB74(&source, &destination, table);
            }
        } else {
            if (err != 1) {
                fn_12_3D144(&source, &destination);
            }
        }
    } else {
        if (table != 0) {
            if (err != 1) {
                fn_12_3CB74(&source, &destination, table);
            }
        } else {
            if (err != 1) {
                fn_12_3D144(&source, &destination);
            }
        }
    }
}

void sfxcnv_CnvToArgb8888(SFXHandle *handle, SFXFrameInfo *frame, void *output)
{
    switch (handle->composition_mode) {
    case 0x11:
        if (fn_12_748( (Sig_fn_12_748_MovieModule *)(SFXHandle *)(handle)) != 1) {
            sfxcnv_CnvNormalYcc420plnToArgb8888(handle, frame, output, 0);
            break;
        }
        SFX_MakeTable(handle, frame, 0x15);
        sfxcnv_CnvNormalYcc420plnToArgb8888(handle, frame, output, 1);
        break;
    case 0x101:
        sfxcnv_CnvNormalYcc420plnToArgb8888(handle, frame, output, 0);
        break;
    case 0xF1:
        CFTFX_Ycc420ToYuyv(frame->y.pixels, output, frame->y.width, frame->y.height);
        break;
    case 0x21:
        SFX_MakeTable(handle, frame, 1);
        sfxcnv_CnvNormalYcc420ToArgb8888(handle, frame, output);
        break;
    case 0x31:
        SFX_MakeTable(handle, frame, 2);
        sfxcnv_CnvNormalYcc420plnToArgb8888(handle, frame, output, 1);
        break;
    case 0x41:
        SFX_MakeTable(handle, frame, 3);
        sfxcnv_CnvNormalYcc420plnToArgb8888(handle, frame, output, 1);
        break;
    case 0x1001:
        SFX_MakeTable(handle, frame, 0x15);
        sfxcnv_CnvNormalYcc420plnToArgb8888(handle, frame, output, 1);
        break;
    default:
        SFX_ReportError( (void *)(handle), (void *)(frame), ("E201182: CnvToArgb8888 : compo is not support."));
        break;
    }
}

void fn_12_2F04(state, data, arg)
MovieState *state;
MovieData *data;
int arg;
{
    int value;
    MovieArgs local1;
    MovieArgs local0;

    value = data->mode;
    if (state->value == 0) {
        state->value = SFX_GetCompoType(data, "COMPO");
    }

    switch (value) {
    case 3:
        sfxcnv_CnvToArgb8888( (SFXHandle *)(MovieState *)(state), (SFXFrameInfo *)(MovieData *)(data), (void *)(int)(arg));
        break;
    case 1:
        sfxcnv_CnvToArgb8888Legacy(state, data, arg);
        break;
    case 2:
        switch (state->value) {
        case 0x11:
            break;
        case 0x21:
            local0.a = data->value;
            local0.b = data->field44;
            local0.c = data->field48;
            local1.a = arg;
            local1.b = data->field44;
            local1.c = data->field48;
            CFTFX_NoopD(&local0, &local1);
            break;
        case 0x31:
        case 0x41:
        case 0xf1:
        case 0x101:
        case 0x1001:
        default:
            SFX_ReportError(state, data, "E201182: CnvToArgb8888 : compo is not support.");
            break;
        }
        break;
    default:
        SFX_ReportError(state, data, "E201181: SFX_CnvFrmArgb8888 : frmfmt is not support.");
        break;
    }
}

/* --- rel/movie_module/sfxcnv_Cleanup.c --- */
/* --- rel/movie_module/sfxcnv_Cleanup.c --- */

void sfxcnv_Cleanup(MovieState *state, MovieData *data, int arg) {
    fn_12_2F04(state, data, arg);
}
