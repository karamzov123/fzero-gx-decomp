#include "types.h"
#include "version.h"

/* replay data loaded from or saved to the memory card, 0x4C bytes */
typedef struct {
    u32 unk_0;
    u8 unk_4;
    u8 pad_5[0x3];
    u32 unk_8;
    u32 unk_C;
    u32 unk_10;
    s8 unk_14;
    u8 pad_15[0x37];
} RepMemcardReplay;

/* message text state, 0x130 bytes (0x12C in Japan) */
typedef struct {
    u32 unk_0;
    u32 unk_4;
    u32 unk_8;
    u32 unk_C;
    u8 *unk_10;
    u32 unk_14;
    u32 unk_18;
    u32 unk_1C;
    u32 unk_20;
    u32 unk_24;
    f32 unk_28;
#if VERSION != VERSION_JPN
    f32 unk_2C; /* share of the text width the lines are centred by: always half in Japan */
#endif
    u32 unk_30;
    u8 text[0xFC];
} RepMemcardText;

typedef struct {
    u8 pad_0[0x134];
    u8 *unk_134;
} RepMemcardSource;

extern void *lbl_801A6410;
extern s16 lbl_1_bss_960;

extern void *memset(void *dest, int value, u32 size);
extern s32 atoi(u8 *text);
#if VERSION == VERSION_PAL
extern s32 fn_80008E30(u32); /* GFZP01: frame-rate conversion; the USA build has an empty stub */
#endif
extern void fn_80008BA8(void *dest, void *src, u32 size);
extern f64 atof(u8 *text);
extern s32 fn_1_3F8C(void *name, void (*func)(void), s32 arg2, s32 arg3);
extern void fn_1_426C(s32 id);
extern void fn_1_435C(u32 arg0);
extern void *fn_1_4630(void *heap, u32 size, char *file, s32 line);
extern void fn_1_46B4(void *heap, void *ptr, char *file, s32 line);
extern void fn_1_48418(s32 arg0);
extern void fn_1_484CC(s32 arg0);
extern void fn_1_4955C(f32 x, f32 y);
extern void fn_1_495FC(void);
extern void fn_1_49614(void);
extern void fn_1_4966C(f32 x, f32 y);
extern void fn_1_496FC(f32 x, f32 y);
extern void fn_1_4AF64(void *text, ...);
extern f32 fn_1_4B090(void *text);
extern s32 fn_1_4B16C(void *text);
extern void fn_1_A8EB0(s32 x, s32 y);
extern u8 fn_1_B7C00(void);
extern void fn_1_B9BE0(void);
extern void fn_1_B9C0C(void);
extern void fn_1_B9DE8(RepMemcardReplay *replay);
extern s32 fn_1_BA144(RepMemcardReplay *replay);
extern void fn_1_BC29C(RepMemcardReplay *replay);
extern void fn_1_BC310(RepMemcardReplay *replay);
extern void fn_1_C0510(void *arg0, u32 arg1, u32 arg2);
extern void fn_1_C1394(RepMemcardReplay *replay);
extern s32 fn_1_FA638(void);
extern void fn_1_159440(s32 arg0, s32 arg1);
extern void fn_1_1596DC(s32 arg0);

void RepMemcardEvent(void);
void fn_1_1548A8(void);
void fn_1_154930(void);
void fn_1_1549B8(void);
void fn_1_154A08(void);
void fn_1_154BE4(void);
void fn_1_154F1C(void);
void fn_1_154FA8(void);
void fn_1_155120(void);
u8 *fn_1_15530C(u8 *text);

/* state handlers and their names */
void (*lbl_1_data_49A18[5])(void) = {fn_1_1548A8, fn_1_154930, fn_1_1549B8, fn_1_154A08, fn_1_154BE4};
char *lbl_1_data_49A94[5] = {"REP_MEMCARD_INIT", "REP_MEMCARD_WAIT", "REP_MEMCARD_ACTION_INIT", "REP_MEMCARD_ACTION",
                             "REP_MEMCARD_FINISH"};
s32 lbl_1_data_49AA8 = -1;  /* event id */
s32 lbl_1_data_49AAC = -1;  /* previous state */
s32 lbl_1_data_49AB0 = -1;  /* current state */
s32 lbl_1_data_49AB4 = -1;  /* next state */

void *lbl_1_bss_8ED90 = 0;  /* saved replay data */
u32 lbl_1_bss_8ED94 = 0;    /* its size */
void *lbl_1_bss_8ED98 = 0;
u32 lbl_1_bss_8ED9C = 0;
u8 lbl_1_bss_8EDA0 = 0;
RepMemcardReplay lbl_1_bss_8EDA4;
RepMemcardText lbl_1_bss_8EDF0;

void fn_1_154708(u32 arg0) {
    lbl_1_bss_8ED9C = arg0;
    lbl_1_data_49AA8 = -1;
    fn_1_435C(arg0);
    lbl_1_data_49AA8 = fn_1_3F8C("RepMemcardEvent", RepMemcardEvent, 0, 18);
    lbl_1_data_49AAC = -1;
    lbl_1_data_49AB0 = -1;
    lbl_1_data_49AB4 = -1;
    lbl_1_bss_8EDA0 = 0;
    lbl_1_bss_8ED98 = 0;
    lbl_1_bss_8ED90 = 0;
    lbl_1_bss_8ED94 = 0;
    fn_1_B9BE0();
}

void RepMemcardEvent(void) {
    if (lbl_1_data_49AB4 >= 0) {
        lbl_1_data_49AAC = lbl_1_data_49AB0;
        lbl_1_data_49AB0 = lbl_1_data_49AB4;
        lbl_1_data_49AB4 = -1;
    }
    if (lbl_1_data_49AB0 >= 0) {
        lbl_1_data_49A18[lbl_1_data_49AB0]();
    }
}

void fn_1_1547FC(void) {
    fn_1_B9C0C();
    if (lbl_1_bss_8ED90 != 0) {
        fn_1_46B4(lbl_801A6410, lbl_1_bss_8ED90, "rep_memcard.c", 0x73);
        lbl_1_bss_8ED90 = 0;
        lbl_1_bss_8ED94 = 0;
    }
    lbl_1_data_49AAC = -1;
    lbl_1_data_49AB0 = -1;
    lbl_1_data_49AB4 = -1;
    if (lbl_1_data_49AA8 != -1) {
        fn_1_435C(lbl_1_bss_8ED9C);
        fn_1_426C(lbl_1_data_49AA8);
        lbl_1_bss_8ED9C = 0;
        lbl_1_data_49AA8 = -1;
    }
}

// Initialize the tow settings and select the mode-dependent input value.
void fn_1_1548A8(void) {
    s16 mode;
    RepMemcardReplay *replay;

    fn_1_B9BE0();
    fn_1_B9DE8(&lbl_1_bss_8EDA4);
    replay = &lbl_1_bss_8EDA4;
    mode = lbl_1_bss_960;
    replay->unk_0 = 0x20;
    if (mode == 0xc) {
        replay->unk_4 = 0xa;
    } else {
        replay->unk_4 = 9;
    }
    if (mode != 2) {
        fn_1_48418(2);
        fn_1_159440(2, 0);
    }
    lbl_1_data_49AB4 = 1;
}

void fn_1_154930(void) {
    s8 result;

    result = fn_1_BA144(&lbl_1_bss_8EDA4);
    if (result == 0) {
        lbl_1_data_49AB4 = 2;
    } else if (result == 1) {
        lbl_1_data_49AB4 = 4;
        lbl_1_bss_8EDA0 = 1;
        fn_1_1596DC(2);
        fn_1_484CC(2);
    } else {
        fn_1_BC310(&lbl_1_bss_8EDA4);
    }
}

// Copy the tow state into the active settings and advance the tow mode.
void fn_1_1549B8(void) {
    lbl_1_bss_8EDA4.unk_8 = (u32)lbl_1_bss_8ED90;
    lbl_1_bss_8EDA4.unk_C = lbl_1_bss_8ED94;
    lbl_1_bss_8EDA4.unk_10 = 5;
    fn_1_C0510(&lbl_1_bss_8EDA4, lbl_1_bss_8ED94, (u32)lbl_1_bss_8ED90);
    lbl_1_data_49AB4 = 3;
}

/* REP_MEMCARD_ACTION: wait for the memory-card task, then keep (or drop) the loaded replay. */
void fn_1_154A08(void) {
    void *buf;
    s8 state;

    if (fn_1_B7C00()) {
        return;
    }
    if (lbl_1_bss_8ED98 != 0) {
        fn_1_46B4(lbl_801A6410, lbl_1_bss_8ED98, "rep_memcard.c", 0xcd);
    }
    state = lbl_1_bss_8EDA4.unk_14;
    if (state == 1) {
        fn_1_B9C0C();
        fn_1_BC29C(&lbl_1_bss_8EDA4);
        lbl_1_data_49AB4 = 4;
    } else if (state == 2) {
        if (lbl_1_bss_8ED90 != 0) {
            fn_1_46B4(lbl_801A6410, lbl_1_bss_8ED90, "rep_memcard.c", 0xda);
        }
        if ((s32)lbl_1_bss_8EDA4.unk_C != 0) {
            buf = fn_1_4630(lbl_801A6410, lbl_1_bss_8EDA4.unk_C, "rep_memcard.c", 0xdf);
            fn_80008BA8(buf, (void *)lbl_1_bss_8EDA4.unk_8, lbl_1_bss_8EDA4.unk_C);
            fn_1_B9C0C();
            if (lbl_1_bss_8EDA4.unk_8 != 0) {
                fn_1_46B4(lbl_801A6410, (void *)lbl_1_bss_8EDA4.unk_8, "rep_memcard.c", 0xe9);
                lbl_1_bss_8EDA4.unk_8 = 0;
            }
            lbl_1_bss_8ED90 = fn_1_4630(lbl_801A6410, lbl_1_bss_8EDA4.unk_C, "rep_memcard.c", 0xee);
            lbl_1_bss_8ED94 = lbl_1_bss_8EDA4.unk_C;
            lbl_1_bss_8EDA4.unk_C = 0;
            fn_80008BA8(lbl_1_bss_8ED90, buf, lbl_1_bss_8ED94);
            fn_1_46B4(lbl_801A6410, buf, "rep_memcard.c", 0xf9);
        }
        lbl_1_data_49AB4 = 4;
        fn_1_BC29C(&lbl_1_bss_8EDA4);
    } else if (state == 8) {
        fn_1_C1394(&lbl_1_bss_8EDA4);
        lbl_1_data_49AB4 = 1;
    }
}

void fn_1_154BE4(void) {
    if (lbl_1_bss_8EDA4.unk_14 != 2 && lbl_1_bss_8ED90 != 0) {
        fn_1_46B4(lbl_801A6410, lbl_1_bss_8ED90, "rep_memcard.c", 0x10D);
        lbl_1_bss_8ED90 = 0;
        lbl_1_bss_8ED94 = 0;
    }
    fn_1_B9C0C();
    fn_1_1596DC(2);
    fn_1_484CC(2);
    lbl_1_data_49AAC = -1;
    lbl_1_data_49AB0 = -1;
    lbl_1_data_49AB4 = -1;
}

s32 fn_1_154C84(void) {
    if (lbl_1_data_49AB0 == 4) {
        return 0;
    }
    if (lbl_1_data_49AB0 != -1 || lbl_1_data_49AB4 != -1) {
        return 1;
    }
    return 0;
}

void fn_1_154CC4(s32 state) {
    lbl_1_data_49AB4 = state;
}

void fn_1_154CD0(void *data, u32 size) {
    if (lbl_1_bss_8ED90 != 0) {
        fn_1_46B4(lbl_801A6410, lbl_1_bss_8ED90, "rep_memcard.c", 0x12f);
        lbl_1_bss_8ED90 = 0;
        lbl_1_bss_8ED94 = 0;
    }
    lbl_1_bss_8ED90 = fn_1_4630(lbl_801A6410, size, "rep_memcard.c", 0x133);
    fn_80008BA8(lbl_1_bss_8ED90, data, size);
    lbl_1_bss_8ED94 = size;
}

/* Saves the pending memory-card data and clears the pending state. */
u32 fn_1_154D84(void *dest) {
    if (lbl_1_bss_8ED90 == 0) {
        return 0;
    }
    if (dest == 0) {
        return 0;
    }
    fn_80008BA8(dest, lbl_1_bss_8ED90, lbl_1_bss_8ED94);
    fn_1_46B4(lbl_801A6410, lbl_1_bss_8ED90, "rep_memcard.c", 0x13f);
    lbl_1_bss_8ED90 = 0;
    lbl_1_bss_8ED94 = 0;
    return 1;
}

u8 fn_1_154E24(void) {
    return lbl_1_bss_8EDA0;
}

void *fn_1_154E34(u32 *size) {
    *size = lbl_1_bss_8ED94;
    return lbl_1_bss_8ED90;
}

void fn_1_154E4C(void) {
    memset(&lbl_1_bss_8EDF0, 0, sizeof(lbl_1_bss_8EDF0));
    lbl_1_bss_8EDF0.unk_C = 0;
    lbl_1_bss_8EDF0.unk_28 = 1.0f;
    lbl_1_bss_8EDF0.unk_30 = 2;
    lbl_1_bss_8EDF0.unk_8 &= ~2;
    lbl_1_bss_8EDF0.unk_10 = 0;
    lbl_1_bss_8EDF0.unk_20 = 80;
    lbl_1_bss_8EDF0.unk_24 = 385;
#if VERSION != VERSION_JPN
    lbl_1_bss_8EDF0.unk_2C = 0.5f;
    fn_1_154FA8();
#endif
}

void fn_1_154ED0(RepMemcardSource *src) {
    fn_1_154F1C();
    lbl_1_bss_8EDF0.unk_C = (u32)src;
    lbl_1_bss_8EDF0.unk_10 = src->unk_134;
    lbl_1_bss_8EDF0.unk_0 = 0;
    lbl_1_bss_8EDF0.unk_4 = 0;
}

/* Reset the message state and clear its text buffer. */
// Reset the memory-card state and clear its backing buffer.
void fn_1_154F1C(void) {
    lbl_1_bss_8EDF0.unk_1C = 0;
    lbl_1_bss_8EDF0.unk_14 = 0;
    lbl_1_bss_8EDF0.unk_18 = 0;
    memset(lbl_1_bss_8EDF0.text, 0, 250);
    lbl_1_bss_8EDF0.text[0] = 0;
}

// Stores the two memory-card state values used by the replication subsystem.
void fn_1_154F74(u32 x, u32 y) {
    lbl_1_bss_8EDF0.unk_20 = x;
    lbl_1_bss_8EDF0.unk_24 = y;
}

#if VERSION != VERSION_JPN
// Stores the current float value in the memory-card state.
void fn_1_154F88(f32 value) {
    lbl_1_bss_8EDF0.unk_2C = value;
}

void fn_1_154F98(u32 value) {
    lbl_1_bss_8EDF0.unk_30 = value;
}

void fn_1_154FA8(void) {
    lbl_1_bss_8EDF0.unk_8 |= 4;
}

void fn_1_154FC0(void) {
    lbl_1_bss_8EDF0.unk_8 &= ~4;
}
#endif

void fn_1_154FD8(void) {
    RepMemcardText *obj;
    f32 value;
    f32 ratio;

    obj = &lbl_1_bss_8EDF0;
    if ((obj->unk_8 & 1) == 0) {
        obj->unk_0++;
        if ((s32)obj->unk_4 != 0) {
            obj->unk_4--;
        }
    }
    if ((s32)obj->unk_4 <= 0) {
        if (((s32)obj->unk_0 % (s32)obj->unk_30) == 0) {
            fn_1_155120();
        }
    }
    fn_1_496FC((s32)obj->unk_20, (s32)obj->unk_24);
    fn_1_4955C(obj->unk_28, obj->unk_28);
    fn_1_495FC();
    value = fn_1_4B090(obj->text);
    ratio = value / (fn_1_4B16C(obj->text));
#if VERSION != VERSION_JPN
    fn_1_4966C(0.0f, ratio * obj->unk_2C);
    if (fn_1_FA638() != 0) {
        fn_1_4AF64(obj->text);
    }
#else
    fn_1_4966C(0.0f, 0.5f * ratio);
    fn_1_4AF64(obj->text);
#endif
    fn_1_49614();
}

/* REVIEW NOTE: put_rep_text is inferred: the code in it is in fn_1_155120 twice, with the same statements in the same
 * order. F-Zero AX has the same two copies (main.dol 8017b360 and 8017b44c) and the same statement order in the
 * rest of the function; nothing is copied from it. */
/* add a character to the text and move past it; a character with the top bit set is two bytes long */
static inline void put_rep_text(RepMemcardText *state, u8 ch) {
    u8 next;

    if (!(ch & 0x80)) {
        state->unk_10++;
        state->unk_14++;
        state->text[state->unk_1C] = ch;
    } else {
        next = state->unk_10[1];
        state->unk_10 += 2;
        state->unk_14 += 2;
        state->text[state->unk_1C] = ch;
        state->text[state->unk_1C + 1] = next;
    }
}

/* Type the next character of the message: an escape sequence, a run in brackets (all at once), or one character. */
void fn_1_155120(void) {
    RepMemcardText *state = &lbl_1_bss_8EDF0;
    u8 ch = *state->unk_10;

    if (ch == 0) {
        return;
    }
    switch (ch) {
    case 0:
        break;
    case '\\':
        state->unk_10 = fn_1_15530C(state->unk_10 + 1);
        break;
    case '[':
        fn_1_A8EB0(20, 20);
        while ((ch = *state->unk_10) != ']') {
            /* WARNING: compiler-diff device, not original code (circumstantial evidence below; owner may downgrade). The character is read through the object's name here and through
             * `state` everywhere else. Retail loads the cursor and the character again at the top of the loop
             * body, right after the loop test loaded them, and then still uses the test's copy of the cursor for
             * the second byte. MWCC merges two reads of one expression when nothing is stored between them, so
             * retail's second load means the original named the object in two different ways (through a pointer
             * and by name). That is the original's habit elsewhere: game.c fn_1_2E268 holds `state =
             * &lbl_1_bss_3C30` and still writes `lbl_1_bss_3C30.unk_1394[id] = i` beside `state->unk_D4[i]`, and
             * its retail code materialises the object's address a second time (lis/addi) for the named store
             * (sel.c fn_10_834 and print.c fn_1_A948C mix the two the same way). Which site used
             * which spelling is not known; this one is the only assignment found that gives 0 lines (the
             * inline function's second-byte read goes through `state` and merges with the test's load).
             * Measured: `*state->unk_10` or `ch` here 36 and 10 lines; the object named in the test and
             * `state` here 2 (second-byte base register); the object named in the test and `ch` here 10, and in the test and here 10; a macro
             * pair for the test and the read, or a local holding the character, is the same code as written. */
            put_rep_text(state, *lbl_1_bss_8EDF0.unk_10);
            state->unk_1C = state->unk_14 + state->unk_18 * 30;
        }
        state->unk_10++;
        state->unk_14++;
        state->text[state->unk_1C] = ch;
        state->unk_1C = state->unk_14 + state->unk_18 * 30;
        break;
    case '\n':
        state->unk_14++;
        state->unk_10++;
        state->text[state->unk_1C] = '\n';
        break;
    default:
        put_rep_text(state, ch);
        break;
    }
    state->unk_1C = state->unk_14 + state->unk_18 * 30;
}

u8 *fn_1_15530C(u8 *text) {
    RepMemcardText *obj = &lbl_1_bss_8EDF0;

    switch (*text) {
    case 'l':
    {
        u8 *dest;
        obj->unk_1C = 0;
        dest = obj->text;
        obj->unk_14 = 0;
        text++;
        obj->unk_18 = 0;
        memset(dest, 0, 0xFA);
        *dest = 0;
        break;
    }
    case 'w':
    {
        f32 value;
        text++;
        value = atof(text);
        while ((*text >= '0' && *text <= '9') || *text == '.') {
            text++;
        }
#if VERSION == VERSION_PAL
        obj->unk_4 = (s16)fn_80008E30((s32)(60.0f * value));
#else
        obj->unk_4 = (s16)(60.0f * value);
#endif
        break;
    }
    case 't':
    {
        s32 value;
        text++;
#if VERSION == VERSION_PAL
        value = fn_80008E30(atoi(text));
#else
        value = atoi(text);
#endif
        while ((*text >= '0' && *text <= '9') || *text == '.') {
            text++;
        }
        value = value - obj->unk_0;
        if (value >= 0) {
            obj->unk_4 = value;
        } else {
            obj->unk_4 = 0;
        }
        break;
    }
    case 'p':
    {
        s32 value = 0;
        text++;
        while ((*text >= '0') && (*text <= '9')) {
            if (value != 0) {
                value *= 10;
            }
            value = *text + value;
            text++;
            value -= 0x30;
        }
        break;
    }
    case 's':
    {
        f32 value;
        text++;
        value = atof(text);
        while ((*text >= '0' && *text <= '9') || *text == '.') {
            text++;
        }
        obj->unk_28 = value;
        break;
    }
    default:
        text++;
        break;
    }
    return text;
}

extern const u8 lbl_1_rodata_D5B8[];
typedef struct {
    u8 pad_0[44];
    struct {
        u16 unk_0;
        u8 pad_2[10];
        u16 unk_C;
        u16 unk_E;
        u16 unk_10;
        u16 unk_12;
        u16 unk_14;
    } window;
    u8 pad_42[44];
} RepMemcardWindowSpec;
extern const RepMemcardWindowSpec lbl_1_rodata_D5DC[6];
extern const u32 lbl_1_rodata_D870[];
typedef struct {
    u32 unk_0;
    u32 unk_4;
} RepMemcardPair;
extern const RepMemcardPair lbl_1_rodata_D888[6];
extern const u16 lbl_1_rodata_D8B8[];

const u8 lbl_1_rodata_D5B8[] __attribute__((aligned(8))) = {
    0x08U, 0x0AU, 0x0FU, 0x14U, 0x1EU, 0x28U, 0x06U, 0x08U, 0x0AU, 0x0FU, 0x14U, 0x1EU, 0x04U, 0x06U, 0x08U, 0x0AU, 0x0FU, 0x14U, 0x03U, 0x05U, 0x07U, 0x09U, 0x0AU, 0x0FU, 0x03U, 0x05U, 0x07U, 0x09U, 0x0AU, 0x0FU, 0x03U, 0x05U, 0x07U, 0x09U, 0x0AU, 0x0FU
};

const RepMemcardWindowSpec lbl_1_rodata_D5DC[6] __attribute__((aligned(4))) = {
    {
        {0x00U, 0x46U, 0x00U, 0x4BU, 0x00U, 0x7DU, 0x00U, 0xAFU, 0x01U, 0x13U, 0x01U, 0x77U, 0x00U, 0x16U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x46U, 0x00U, 0x4BU, 0x00U, 0x7DU, 0x00U, 0xAFU, 0x01U, 0x13U, 0x01U, 0x77U, 0x00U, 0x15U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x02U},
        {
        0x0046U,
        {0x00U, 0x4BU, 0x00U, 0x7DU, 0x00U, 0xAFU, 0x01U, 0x13U, 0x01U, 0x77U},
        0x0014U,
        0x0000U,
        0x0000U,
        0x0000U,
        0x0002U
    },
        {0x00U, 0x46U, 0x00U, 0x4BU, 0x00U, 0x7DU, 0x00U, 0xAFU, 0x01U, 0x13U, 0x01U, 0x77U, 0x00U, 0x13U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x46U, 0x00U, 0x4BU, 0x00U, 0x7DU, 0x00U, 0xAFU, 0x01U, 0x13U, 0x01U, 0x77U, 0x00U, 0x12U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x02U}
    },
    {
        {0x00U, 0x46U, 0x00U, 0x55U, 0x00U, 0x64U, 0x00U, 0x96U, 0x00U, 0xC8U, 0x01U, 0x2CU, 0x00U, 0x19U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x46U, 0x00U, 0x55U, 0x00U, 0x64U, 0x00U, 0x96U, 0x00U, 0xC8U, 0x01U, 0x2CU, 0x00U, 0x18U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x02U},
        {
        0x0046U,
        {0x00U, 0x55U, 0x00U, 0x64U, 0x00U, 0x96U, 0x00U, 0xC8U, 0x01U, 0x2CU},
        0x0017U,
        0x0000U,
        0x0000U,
        0x0000U,
        0x0002U
    },
        {0x00U, 0x46U, 0x00U, 0x55U, 0x00U, 0x64U, 0x00U, 0x96U, 0x00U, 0xC8U, 0x01U, 0x2CU, 0x00U, 0x16U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x46U, 0x00U, 0x55U, 0x00U, 0x64U, 0x00U, 0x96U, 0x00U, 0xC8U, 0x01U, 0x2CU, 0x00U, 0x14U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x02U}
    },
    {
        {0x00U, 0x3CU, 0x00U, 0x46U, 0x00U, 0x5AU, 0x00U, 0x64U, 0x00U, 0x78U, 0x00U, 0x96U, 0x00U, 0x2CU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x3CU, 0x00U, 0x46U, 0x00U, 0x5AU, 0x00U, 0x64U, 0x00U, 0x78U, 0x00U, 0x96U, 0x00U, 0x2AU, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x02U},
        {
        0x003CU,
        {0x00U, 0x46U, 0x00U, 0x5AU, 0x00U, 0x64U, 0x00U, 0x78U, 0x00U, 0x96U},
        0x0028U,
        0x0000U,
        0x0000U,
        0x0000U,
        0x0002U
    },
        {0x00U, 0x3CU, 0x00U, 0x46U, 0x00U, 0x5AU, 0x00U, 0x64U, 0x00U, 0x78U, 0x00U, 0x96U, 0x00U, 0x26U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x02U, 0x00U, 0x3CU, 0x00U, 0x46U, 0x00U, 0x5AU, 0x00U, 0x64U, 0x00U, 0x78U, 0x00U, 0x96U, 0x00U, 0x24U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x02U}
    },
    {
        {0x00U, 0x3CU, 0x00U, 0x55U, 0x00U, 0x6EU, 0x00U, 0x87U, 0x00U, 0x96U, 0x00U, 0xD7U, 0x00U, 0x1EU, 0x00U, 0x15U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x3CU, 0x00U, 0x55U, 0x00U, 0x6EU, 0x00U, 0x87U, 0x00U, 0x96U, 0x00U, 0xD7U, 0x00U, 0x1DU, 0x00U, 0x14U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U},
        {
        0x003CU,
        {0x00U, 0x55U, 0x00U, 0x6EU, 0x00U, 0x87U, 0x00U, 0x96U, 0x00U, 0xD7U},
        0x001CU,
        0x0013U,
        0x0000U,
        0x0000U,
        0x0003U
    },
        {0x00U, 0x3CU, 0x00U, 0x55U, 0x00U, 0x6EU, 0x00U, 0x87U, 0x00U, 0x96U, 0x00U, 0xD7U, 0x00U, 0x1BU, 0x00U, 0x12U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U, 0x00U, 0x3CU, 0x00U, 0x55U, 0x00U, 0x6EU, 0x00U, 0x87U, 0x00U, 0x96U, 0x00U, 0xD7U, 0x00U, 0x1AU, 0x00U, 0x11U, 0x00U, 0x00U, 0x00U, 0x00U, 0x00U, 0x03U}
    },
    {
        {0x00U, 0x3CU, 0x00U, 0x78U, 0x00U, 0xA5U, 0x00U, 0xD2U, 0x00U, 0xEBU, 0x01U, 0x5EU, 0x00U, 0x1CU, 0x00U, 0x1EU, 0x00U, 0x19U, 0x00U, 0x00U, 0x00U, 0x04U, 0x00U, 0x3CU, 0x00U, 0x78U, 0x00U, 0xA5U, 0x00U, 0xD2U, 0x00U, 0xEBU, 0x01U, 0x5EU, 0x00U, 0x1BU, 0x00U, 0x1DU, 0x00U, 0x18U, 0x00U, 0x00U, 0x00U, 0x04U},
        {
        0x003CU,
        {0x00U, 0x78U, 0x00U, 0xA5U, 0x00U, 0xD2U, 0x00U, 0xEBU, 0x01U, 0x5EU},
        0x001AU,
        0x001CU,
        0x0017U,
        0x0000U,
        0x0004U
    },
        {0x00U, 0x3CU, 0x00U, 0x78U, 0x00U, 0xA5U, 0x00U, 0xD2U, 0x00U, 0xEBU, 0x01U, 0x5EU, 0x00U, 0x19U, 0x00U, 0x1BU, 0x00U, 0x16U, 0x00U, 0x00U, 0x00U, 0x04U, 0x00U, 0x3CU, 0x00U, 0x78U, 0x00U, 0xA5U, 0x00U, 0xD2U, 0x00U, 0xEBU, 0x01U, 0x5EU, 0x00U, 0x18U, 0x00U, 0x1AU, 0x00U, 0x15U, 0x00U, 0x00U, 0x00U, 0x04U}
    },
    {
        {0x00U, 0x3CU, 0x00U, 0x83U, 0x00U, 0xBFU, 0x00U, 0xFBU, 0x01U, 0x19U, 0x01U, 0xAFU, 0x00U, 0x22U, 0x00U, 0x22U, 0x00U, 0x1CU, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x3CU, 0x00U, 0x83U, 0x00U, 0xBFU, 0x00U, 0xFBU, 0x01U, 0x19U, 0x01U, 0xAFU, 0x00U, 0x21U, 0x00U, 0x21U, 0x00U, 0x1BU, 0x00U, 0x00U, 0x00U, 0x05U},
        {
        0x003CU,
        {0x00U, 0x83U, 0x00U, 0xBFU, 0x00U, 0xFBU, 0x01U, 0x19U, 0x01U, 0xAFU},
        0x0020U,
        0x0020U,
        0x001AU,
        0x0000U,
        0x0005U
    },
        {0x00U, 0x3CU, 0x00U, 0x83U, 0x00U, 0xBFU, 0x00U, 0xFBU, 0x01U, 0x19U, 0x01U, 0xAFU, 0x00U, 0x1FU, 0x00U, 0x1FU, 0x00U, 0x19U, 0x00U, 0x00U, 0x00U, 0x05U, 0x00U, 0x3CU, 0x00U, 0x83U, 0x00U, 0xBFU, 0x00U, 0xFBU, 0x01U, 0x19U, 0x01U, 0xAFU, 0x00U, 0x1EU, 0x00U, 0x1EU, 0x00U, 0x18U, 0x00U, 0x00U, 0x00U, 0x05U}
    }
};

const u32 lbl_1_rodata_D870[] __attribute__((aligned(8))) = {
    0x0020C000U, 0x00219000U, 0x0021C000U, 0x0021A000U, 0x0032A000U, 0x0040D000U
};

const RepMemcardPair lbl_1_rodata_D888[6] __attribute__((aligned(8))) = {
    {
        0x0000001EU,
        0x0000000AU
    },
    {
        0x00000019U,
        0x0000000AU
    },
    {
        0x0000000FU,
        0x0000000AU
    },
    {
        0x0000000FU,
        0x0000000AU
    },
    {
        0x00000014U,
        0x0000000AU
    },
    {
        0x00000019U,
        0x0000000AU
    }
};

const u16 lbl_1_rodata_D8B8[] __attribute__((aligned(8))) = {
    0x06A4U, 0x0640U, 0x0640U, 0x05DCU, 0x05DCU, 0x0000U, 0x0000U, 0x0000U
};
