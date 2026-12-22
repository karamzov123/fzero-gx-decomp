#ifndef REL_PROFILE_PROFILE_STATE_H
#define REL_PROFILE_PROFILE_STATE_H

#include "types.h"
#include "version.h"

typedef struct {
    u32 count;
    char *strings;
} StringTable;

typedef struct Course {
    u8 pad0[0x24];
    StringTable *table;
} Course;

typedef struct {
    u8 pad0[0x8];
    struct Course *field_8;
    void *field_c;
} Slot;

typedef struct {
    u8 obj[0x148];
    Slot slot;
    u8 pad[0x4E0 - 0x148 - sizeof(Slot)];
} Car;

/* one 0x4E8-byte record per player panel: a handle and task id, then the car's data (0x74 into the state) */
struct ProfileSub {
    u8 *handle;
    s16 id;
    u8 pad6[2];
    Car car;
};

/* a machine's engine and maker names, per language (English, German, French, Spanish, Italian, Japanese) */
typedef struct {
    char engine[6][0x40];
    char maker[6][VERSION_SELECT(0x40, 0x80, 0x40)];
} ProfileMachineText;

/* one machine of the machine page */
typedef struct {
    u8 pad_0[0x324];
    s32 handle;
    u8 pad_328[0x10];
    void *objects[5][3];
    u8 pad_374[8];
    u32 items[49];
} ProfileMachine;

/* The profile screen state (lbl_1_bss_8B614, owned by main.rel). Each module function sees it
 * through one type; fields whose signedness differs between functions share an offset in a union. */
struct ProfileState {
    union {
        u32 unk_0w;
        struct {
            union { s16 unk_0; u16 unk_0u; };
            u16 unk_2;
        };
    };
    u32 unk_4;
    s16 unk_8;
    union { s16 unk_A; u16 unk_Au; };
    s16 unk_C;
    union { s16 unk_E; u16 unk_Eu; };
    f32 unk_10, unk_14, unk_18, unk_1C, unk_20, unk_24;
    s16 unk_28;
    s16 unk_2A;
    s32 unk_2C;
    union { s16 unk_30; u16 unk_30u; };
    u8 pad_32[2];
    f32 unk_34, unk_38, unk_3C, unk_40, unk_44, unk_48;
    u32 unk_4C;
    union { s16 unk_50; u16 unk_50u; };
    union { s16 unk_52; u16 unk_52u; };
    union { s16 unk_54; u16 unk_54u; };
    u8 pad_56[2];
    union { s16 busy; u16 unk_58u; };
    s16 cursor;
    union { u32 unk_5C; s32 unk_5Cs; };
    u32 unk_60;
    union { void *(*unk_64)(void); uintptr_t unk_64u; };
    u32 unk_68;
    struct ProfileSub pilot;       /* the selected pilot */
    struct ProfileSub partners[3]; /* the other members of a group pilot */
};

extern struct ProfileState lbl_1_bss_8B614;
void fn_16_96C(void);

#endif
