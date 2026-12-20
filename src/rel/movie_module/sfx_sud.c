#include "types.h"
#include "sofdec/sfx.h"

/* --- rel/movie_module/fn_12_4980.c --- */
extern u32 SUD_IsTypeC(u32, u32);

struct fn_12_4980_Arg0 {
    u8 pad_0[0x58];
    u32 unk_58;
    u32 unk_5C;
};

void fn_12_4980(struct fn_12_4980_Arg0 *arg0) {
    SUD_IsTypeC(arg0->unk_58, arg0->unk_5C);
}

/* --- rel/movie_module/fn_12_49AC.c --- */
extern u32 SUD_IsTypeD(u32, u32);

struct fn_12_49AC_Arg0 {
    u8 pad_0[0x58];
    u32 unk_58;
    u32 unk_5C;
};

void fn_12_49AC(struct fn_12_49AC_Arg0 *arg0) {
    SUD_IsTypeD(arg0->unk_58, arg0->unk_5C);
}

/* --- rel/movie_module/fn_12_49D8.c --- */
typedef struct MovieState {
    u8 pad[0x58];
    s32 value;
} MovieState;

int fn_12_49D8(MovieState *state) {
    return state->value != 0;
}

/* --- rel/movie_module/fn_12_49EC.c --- */
typedef struct Fn1249EC {
    u8 _pad58[0x58];
    u32 field_58;
    u32 field_5c;
} Fn1249EC;

void fn_12_49EC(Fn1249EC *self, u32 value_58, u32 value_5c) {
    self->field_58 = value_58;
    self->field_5c = value_5c;
}

/* --- rel/movie_module/fn_12_49F8.c --- */
extern void SUD_Finish(void);

void fn_12_49F8(void) {
    SUD_Finish();
}

/* --- rel/movie_module/fn_12_4A18.c --- */
extern void SUD_Init(void);

void fn_12_4A18(void) {
    SUD_Init();
}
