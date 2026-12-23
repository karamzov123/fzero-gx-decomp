#include "types.h"
#include "sofdec/sfx.h"

/* --- rel/movie_module/SFX_SUD_IsTypeC.c --- */
extern s32 SUD_IsTypeC(void *, s32);

struct fn_12_4980_Arg0 {
    u8 pad_0[0x58];
    void *unk_58;
    s32 unk_5C;
};

s32 SFX_SUD_IsTypeC(struct fn_12_4980_Arg0 *arg0) {
    return SUD_IsTypeC(arg0->unk_58, arg0->unk_5C);
}

/* --- rel/movie_module/SFX_SUD_IsTypeD.c --- */
extern s32 SUD_IsTypeD(void *, s32);

struct fn_12_49AC_Arg0 {
    u8 pad_0[0x58];
    void *unk_58;
    s32 unk_5C;
};

s32 SFX_SUD_IsTypeD(struct fn_12_49AC_Arg0 *arg0) {
    return SUD_IsTypeD(arg0->unk_58, arg0->unk_5C);
}

/* --- rel/movie_module/SFX_SUD_IsSet.c --- */
typedef struct MovieState {
    u8 pad[0x58];
    s32 value;
} MovieState;

int SFX_SUD_IsSet(MovieState *state) {
    return state->value != 0;
}

/* --- rel/movie_module/SFX_SUD_SetData.c --- */
typedef struct Fn1249EC {
    u8 _pad58[0x58];
    u32 field_58;
    u32 field_5c;
} Fn1249EC;

void SFX_SUD_SetData(Fn1249EC *self, u32 value_58, u32 value_5c) {
    self->field_58 = value_58;
    self->field_5c = value_5c;
}

/* --- rel/movie_module/SFX_SUD_Finish.c --- */
extern void SUD_Finish(void);

void SFX_SUD_Finish(void) {
    SUD_Finish();
}

/* --- rel/movie_module/SFX_SUD_Init.c --- */
extern void SUD_Init(void);

void SFX_SUD_Init(void) {
    SUD_Init();
}
