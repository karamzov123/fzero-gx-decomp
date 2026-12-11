/* Previously matched Japan/PAL units of _prolog_b.c, retained until that TU matches those releases as one unit. */
#include "types.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
#include "dolphin/hw_regs.h"



typedef struct {
    s8 x;
    s8 y;
} StickPoint;

typedef struct InputAxes {
    s8 stickX;
    s8 stickY;
    s8 substickX;
    s8 substickY;
    u8 triggerLeft;
    u8 triggerRight;
    u8 analogA;
    u8 analogB;
} InputAxes;

typedef struct InputPortAxes {
    InputAxes unk_0;
    InputAxes unk_8;
} InputPortAxes;

typedef struct InputPad {
    u16 button;
    s8 stickX;
    s8 stickY;
    s8 substickX;
    s8 substickY;
    u8 triggerLeft;
    u8 triggerRight;
    u8 analogA;
    u8 analogB;
    s8 err;
} InputPad;

typedef struct InputButtons {
    u16 button;
    u16 unk_2;
} InputButtons;

typedef struct InputPortButtons {
    InputButtons unk_0;
    InputButtons unk_4;
    InputButtons unk_8;
    InputButtons unk_C;
    InputButtons unk_10;
} InputPortButtons;

typedef struct InputControl {
    u8 unk_0;
    s8 unk_1;
    s8 unk_2;
    s8 unk_3;
    u8 unk_4;
    u8 unk_5;
} InputControl;

typedef struct Sig_fn_8001CF80_PADStatus {
    u16 button;
    s8 stickX;
    s8 stickY;
    s8 substickX;
    s8 substickY;
    u8 triggerLeft;
    u8 triggerRight;
    u8 analogA;
    u8 analogB;
    s8 err;
} Sig_fn_8001CF80_PADStatus;

typedef struct fn_1_426C_Node {
    u32 field_0;
    u32 field_4;
    u8 pad_8[0x10];
    void (*callback)(u32, u32);
    u8 pad_1c[0x8];
} fn_1_426C_Node;

typedef struct fn_1_426C_Manager {
    u32 field_0;
    fn_1_426C_Node *nodes;
} fn_1_426C_Manager;

typedef struct fn_1_3CF0_Node fn_1_3CF0_Node;

struct fn_1_3CF0_Node {
    void (*func)(void);
    u32 unk_4;
    struct fn_1_3CF0_Node *next;
    struct fn_1_3CF0_Node *prev;
    u32 id;
    u32 unk_14;
    u32 unk_18;
    u32 unk_1C;
    void *data;
};

struct fn_1_3CF0_Mgr {
    struct fn_1_3CF0_Node *free_list;
    struct fn_1_3CF0_Node *fixed;
    u32 unk_8;
    u32 count;
    u32 unk_10;
    u32 unk_14;
    struct fn_1_3CF0_Node *slots[32];
    struct fn_1_3CF0_Node nodes[32];
};

struct fn_1_3C98_lbl_1_bss_DA5 {
    u8 unk_0;
};

struct fn_1_48B0_lbl_801A6CF8 {
    u32 unk_0;
};

struct fn_1_44B4_lbl_1_bss_DB8 {
    u8 pad_0[0x8];
    u32 unk_8;
    u32 unk_C;
    u32 unk_10;
};

struct fn_1_451C_lbl_1_bss_DB8 {
    u8 pad_0[0x8];
    u32 unk_8;
    u32 unk_C;
    u32 unk_10;
};

struct fn_1_4438_lbl_1_bss_DC4 {
    u32 unk_0;
};

struct fn_1_1FE8_Arg1 {
    s8 unk_0; s8 unk_1; s8 unk_2; s8 unk_3;
    u8 unk_4; u8 unk_5; u8 unk_6; u8 unk_7;
};

struct fn_1_3CF0_lbl_1_data_2B80 {
    u8 pad_0[0x18];
    void *unk_18;
    char message[0x28];
    u8 unk_44[0xAC];
};

typedef struct fn_1_4374_Node fn_1_4374_Node;

struct fn_1_4374_Node {
    u32 field_0;
    u32 field_4;
    fn_1_4374_Node *next;
    fn_1_4374_Node *prev;
};

struct fn_1_4404_lbl_1_bss_DC0 {
    u32 unk_0;
};

typedef struct {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
} Fn1_4730Entry;
extern void fn_1_15665C(void *owner, s32 index);
extern void fn_1_156730(s32 index);
extern void fn_1_D332C(u16 *data);
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern void PADRead(void *);
extern u32 SIProbe(s32 chan);
extern s32 fn_8006B294(s32 index, u32 *out);
extern void fn_8006B470(void *);
extern void fn_80008BEC(void *dest, int value, u32 size);
extern BOOL PADRecalibrate(u32 mask);
extern int PADReset(u32 mask);
extern void *OSGetArenaLo(void);
extern void *OSGetArenaHi(void);
extern void OSSetArenaLo(void *addr);
extern u16 lbl_1_bss_990[28];
extern u8 lbl_1_bss_D78;
extern u8 lbl_1_bss_DA6;
extern u32 lbl_1_bss_DB0[2];
extern u32 lbl_1_bss_DA8;
extern void fn_1_43A4(void);
extern u32 lbl_1_data_2C70;
extern int fn_80008E84();
#include "rel/main_rel/task_manager.h"
extern void fn_8006FFC4(u32 arg0);
extern void fn_1_48780(void);
extern u32 lbl_801A66B4;
extern u32 lbl_801A66BC;
extern u16 lbl_1_bss_96A;
extern void fn_1_37E98(void);
extern u32 lbl_1_bss_96C;
extern void camera_set_state_flag(u8 value);
extern void fn_1_D31E0(void);
extern u32 lbl_1_data_2A20;
extern u32 lbl_1_data_7C0;
extern void fn_1_15659C();
extern u8 lbl_1_bss_978[];
extern u32 lbl_1_data_2B78;
extern u32 OSGetTick();
extern u32 lbl_1_bss_D7C;
extern u8 lbl_1_bss_DA4;
extern char lbl_1_data_2C9C[20];
extern char lbl_1_data_2CB0[31];
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern void fn_80009AA8(int heap, void *ptr, const char *file, int line);
extern void fn_1_156754(s32 index);
extern void fn_1_A5864(void);
extern void fn_1_F7578(void);
extern struct fn_1_3C98_lbl_1_bss_DA5 lbl_1_bss_DA5;
extern void *fn_80008EC8(void *arenaStart, void *arenaEnd, int maxHeaps);
extern u32 fn_800793D4(u8 *arg0, u32 arg1, u32 arg2);
extern struct fn_1_48B0_lbl_801A6CF8 lbl_801A6CF8;
extern u32 lbl_801A6CFC;
extern struct fn_1_44B4_lbl_1_bss_DB8 lbl_1_bss_DB8;
extern struct fn_1_4438_lbl_1_bss_DC4 lbl_1_bss_DC4;
extern u8 lbl_1_bss_8E6B0[308];
extern void fn_1_14FCE4(u32 arg0, s16 arg1);
extern u8 lbl_1_bss_AA0[336];
extern u8 lbl_1_rodata_108[88];
extern void fn_1_3BDC(u32 arg0);
extern u32 fn_1_3C18(s32);
extern u8 lbl_1_rodata_C4[60];
extern s32 fn_1_3EFA8(void);
extern u8 fn_1_3BB0(u32);
extern u32 fn_1_1DF0(u16 *, s8 *, u32);
extern s8 fn_1_1FE8(u16 *, struct fn_1_1FE8_Arg1 *, u32, s8);
extern void fn_1_1304(Sig_fn_8001CF80_PADStatus *pads);
extern void PADClamp(InputPad *pads);
extern void fn_1_1C00(const u8 *values, u32 flags, u16 *result);
extern u32 fn_1_3FC28(void);
extern void fn_1_21E4(InputAxes *axes);
extern void fn_1_F2820(InputControl *controls, u8 *newly, u8 *previous);
extern void fn_1_2F04(void);
extern u32 lbl_1_data_2B68[4];
extern u8 lbl_1_data_2B64;
extern u8 fn_1_D357C(void);
extern struct fn_1_3CF0_lbl_1_data_2B80 lbl_1_data_2B80;
extern void OSReport(const char *msg, ...);
extern void fn_1_4370(void);
extern void fn_1_4374(fn_1_4374_Node **list, fn_1_4374_Node *node);
extern struct fn_1_4404_lbl_1_bss_DC0 lbl_1_bss_DC0;
extern int fn_80008F60(void *start, void *end);
extern void fn_1_481E8(int arg0);
extern u32 fn_1_566DC(void);
extern void fn_80009064(int heap);
extern long fn_80009FA4(int heap);
extern void fn_80077848(void);
extern u32 fn_8007785C(u32 count, s32 useArena);
extern long fn_800090A4(int heap);
extern void * fn_80009830();
extern u32 lbl_1_data_2C74;
extern Fn1_4730Entry lbl_1_bss_DCC[32];

/* fzgx:begin fn_1_3B34 */
void fn_1_3B34(void) {
    u32 i;

    fn_80008BEC(lbl_1_bss_AA0, 0, 0x150);
    i = 0;
    do {
        fn_80008BA8(lbl_1_bss_AA0 + i * 0x54, lbl_1_rodata_108, 0x54);
        i++;
    } while (i < 4);
}
/* fzgx:end fn_1_3B34 */

/* fzgx:begin fn_1_3BB0 */
u8 fn_1_3BB0(u32 arg0) {
    return *((u8 *)&lbl_1_data_2B78 + arg0);
}
/* fzgx:end fn_1_3BB0 */

/* fzgx:begin fn_1_3BC0 */
void fn_1_3BC0(void) {
    lbl_1_bss_990[0] = 0;
    lbl_1_bss_990[1] = 0;
    lbl_1_bss_990[2] = 0;
    lbl_1_bss_990[3] = 0;
}
/* fzgx:end fn_1_3BC0 */

/* fzgx:begin fn_1_3BDC */
void fn_1_3BDC(u32 arg0) {
    u32 t0;
    t0 = OSGetTick(arg0);
    *(u32 *)((u8 *)&lbl_1_bss_D7C + (arg0 << 2)) = t0;
}
/* fzgx:end fn_1_3BDC */

/* fzgx:begin fn_1_3C18 */
/* Milliseconds elapsed since the tick stored in slot arg0. */
u32 fn_1_3C18(volatile s32 arg0) /* volatile: retail spills the slot index to the frame across OSGetTick */
{
    return ((OSGetTick() - ((u32 *)(((u8 *)&lbl_1_bss_D7C)))[arg0]) * 8) / (OS_TIMER_CLOCK / 125000);
}
/* fzgx:end fn_1_3C18 */

/* fzgx:begin fn_1_3C78 */
void fn_1_3C78(void) {
    if (lbl_1_bss_D78 == 0) { return; }
    lbl_1_bss_DA4 = 0;
}
/* fzgx:end fn_1_3C78 */

/* fzgx:begin fn_1_3C98 */
void fn_1_3C98(void) {
    if (lbl_1_bss_D78 == 0) { return; }
    if (lbl_1_bss_DA5.unk_0 != 0) { return; }
    lbl_1_bss_DA5.unk_0 = 1;
}
/* fzgx:end fn_1_3C98 */

/* fzgx:begin fn_1_3CC4 */
void fn_1_3CC4(void) {
    if (lbl_1_bss_D78 == 0) {
        return;
    }
    if (lbl_1_bss_DA6 == 0) {
        lbl_1_bss_DA6 = 1;
    }
}
/* fzgx:end fn_1_3CC4 */

/* fzgx:begin fn_1_3CF0 */
#include "rel/main_rel/task_manager.h"
/* 0x24-byte work node: 32 fixed nodes follow the manager, then `count` extra nodes */




static inline void fn_1_3CF0_init_fixed(struct fn_1_3CF0_Mgr *mgr, struct fn_1_3CF0_Node *nodes, struct fn_1_3CF0_lbl_1_data_2B80 *data, u32 j) {
    struct fn_1_3CF0_Node *fixed_e;
    for (fixed_e = nodes; j < 32; j++, fixed_e++) {
        mgr->slots[0] = fixed_e;
        mgr = (struct fn_1_3CF0_Mgr *)((u8 *)mgr + 4);
        fixed_e->func = fn_1_4370;
        fixed_e->unk_18 = 0;
        fixed_e->next = NULL;
        fixed_e->prev = NULL;
        fixed_e->id = j;
        fixed_e->unk_14 = 0;
        fixed_e->data = data->unk_18;
    }
}
void fn_1_3CF0(struct fn_1_3CF0_Mgr *buf, u32 count) {
    struct fn_1_3CF0_lbl_1_data_2B80 *data = &lbl_1_data_2B80;
    struct fn_1_3CF0_Node *e;
    struct fn_1_3CF0_Mgr *mgr;
    struct fn_1_3CF0_Node *prev;
    struct fn_1_3CF0_Node *nodes;
    u32 i;

    if (count == 0) {
        OSReport(data->message);
    }
    lbl_1_bss_DAC = buf;
    mgr = lbl_1_bss_DAC;
    buf->unk_8 = 0;
    nodes = buf->nodes;
    if (count == 0) {
        buf->free_list = NULL;
    } else {
        buf->free_list = &nodes[32];
    }
    mgr->fixed = nodes;
    mgr->count = count;
    mgr->unk_10 = 0;
    mgr->unk_14 = 0;

    /* extra nodes: a doubly linked free list */
    prev = NULL;
    for (i = 32, e = &nodes[32]; i < count + 32; i++, e++) {
        e->func = NULL;
        e->unk_18 = 0;
        e->unk_4 = 0;
        e->id = i;
        e->prev = prev;
        e->next = e + 1;
        e->unk_14 = 0;
        e->data = data->unk_44;
        prev = e;
    }
    nodes[count + 31].next = NULL;

    /* fixed nodes */
    fn_1_3CF0_init_fixed(mgr, nodes, data, 0);
}
/* fzgx:end fn_1_3CF0 */

/* fzgx:begin fn_1_3F8C */
#include "rel/main_rel/task.h"

typedef struct Fn1_3F8C_Entry Fn1_3F8C_Entry;

struct Fn1_3F8C_Entry {
    TaskCallback func;
    void *arg;
    Fn1_3F8C_Entry *next;
    Fn1_3F8C_Entry *prev;
    s32 result;
    u32 stamp;
    u32 reserved18;
    u32 reserved1c;
    const char *name;
};

typedef struct Fn1_3F8C_Table {
    Fn1_3F8C_Entry *head;
    u8 entries[0x14];
} Fn1_3F8C_Table;

// Retrieves an entry from the free list and links it into the indexed list.
s32 fn_1_3F8C(const char *name, TaskCallback callback, void *context, u32 priority) {
    Fn1_3F8C_Table *table = (Fn1_3F8C_Table *)lbl_1_bss_DAC;
    Fn1_3F8C_Entry *entry = table->head;
    u8 *slot;
    Fn1_3F8C_Entry *link;

    if (entry == 0) {
        return -1;
    }

    table->head = entry->next;
    slot = (u8 *)table + priority * 4;
    link = *(Fn1_3F8C_Entry **)(slot + 0x18);
    entry->next = link->next;
    entry->prev = *(Fn1_3F8C_Entry **)(slot + 0x18);
    entry->arg = context;
    entry->func = callback;
    entry->reserved18 = 0;
    entry->reserved1c = 0;
    entry->name = name;
    entry->stamp = lbl_1_bss_DB0[0];

    if (entry->next != 0) {
        entry->next->prev = entry;
    }

    link = *(Fn1_3F8C_Entry **)(slot + 0x18);
    link->next = entry;
    return entry->result;
}
/* fzgx:end fn_1_3F8C */

/* fzgx:begin fn_1_4010 */
// Store a value in the indexed entry of the active table.
u32 fn_1_4010(u32 arg0, u32 arg1) {
    u32 *table = (u32 *)lbl_1_bss_DAC;
    u8 *entry = (u8 *)table[1] + arg0 * 36;

    *(u32 *)(entry + 24) = arg1;
    return (u32)entry;
}
/* fzgx:end fn_1_4010 */

/* fzgx:begin fn_1_4030 */
struct fn_1_4030_lbl_1_bss_DA8 {
    u32 unk_0;
};

u32 fn_1_4030(u32 arg0) {
    u32 v0;
    u32 v1;
    u32 v2;
    v0 = *(u32 *)((*(struct fn_1_4030_lbl_1_bss_DA8 *)&lbl_1_bss_DA8).unk_0 + 8);
    v1 = *(u32 *)(v0);
    v2 = arg0;
    if (v1 == 0) {
    v2 = 0;
    return v2;
    }
    *(u32 *)((u8 *)v0 + 0) = v2;
    v2 = v1;
    return v2;
}
/* fzgx:end fn_1_4030 */

/* fzgx:begin fn_1_4060 */
u32 fn_1_4060(void) {
    u32 *base;
    u32 *slot;

    base = (u32 *)lbl_1_bss_DA8;
    slot = *(u32 **)((u8 *)base + 8);
    *slot = 0;
    return (u32)slot;
}
/* fzgx:end fn_1_4060 */

/* fzgx:begin fn_1_407C */
#include "rel/main_rel/task.h"

struct fn_1_407C_lbl_1_bss_DAC {
    s32 unk_0;
};
struct fn_1_407C_lbl_1_bss_DA8 {
    u32 unk_0;
};


void fn_1_407C(void) {
    u32 var_r31;
    u32 temp_r30;
    s32 temp_r29;
    u8 temp_r28;
    s32 var_r27;
    void *var_r24;
    TaskCallback temp_r23;

    var_r27 = 0;
    temp_r30 = (*(struct fn_1_407C_lbl_1_bss_DAC *)&lbl_1_bss_DAC).unk_0;
    var_r31 = temp_r30;
    temp_r29 = *(s32 *)((temp_r30) + 16);
    temp_r28 = (*(s32 *)((temp_r30) + 20));
    do {
        if (!(temp_r29 & (1 << var_r27))) {
            var_r24 = (*(void **)((u8 *)((*(void **)((var_r31) + 24))) + 8));
            while (var_r24 != NULL) {
                temp_r23 = *(TaskCallback *)var_r24;
                (*(void **)((temp_r30) + 8)) = var_r24;
                (*(struct fn_1_407C_lbl_1_bss_DAC *)&lbl_1_bss_DAC).unk_0 = temp_r30;
                (*(struct fn_1_407C_lbl_1_bss_DA8 *)&lbl_1_bss_DA8).unk_0 = temp_r30;
                if (((temp_r28 == 0) || ((u8) (temp_r28 & (*(s32 *)((u8 *)(var_r24) + 20))) != 0)) && (temp_r23 != NULL)) {
                    fn_1_3BDC(5U);
                    temp_r23(*(void **)((u8 *)var_r24 + 4));
                    (*(s32 *)((u8 *)(var_r24) + 28)) = ((*(s32 *)((u8 *)(var_r24) + 28)) + fn_1_3C18(5));
                }
                (*(struct fn_1_407C_lbl_1_bss_DAC *)&lbl_1_bss_DAC).unk_0 = temp_r30;
                (*(struct fn_1_407C_lbl_1_bss_DA8 *)&lbl_1_bss_DA8).unk_0 = temp_r30;
                if ((*(void **)((temp_r30) + 8)) == var_r24) {
                    var_r24 = (*(void **)((u8 *)(var_r24) + 8));
                    if (temp_r23 == NULL) {
                        fn_1_43A4();
                    }
                } else {
                    var_r24 = NULL;
                }
                            }
        }
        var_r27 += 1;
        var_r31 += 4;
    } while (var_r27 < 0x20);
    (*(void **)((temp_r30) + 8)) = NULL;
    (*(struct fn_1_407C_lbl_1_bss_DAC *)&lbl_1_bss_DAC).unk_0 = temp_r30;
    (*(struct fn_1_407C_lbl_1_bss_DA8 *)&lbl_1_bss_DA8).unk_0 = 0;
}
/* fzgx:end fn_1_407C */

/* fzgx:begin fn_1_41A8 */
typedef struct fn_1_41A8_Node fn_1_41A8_Node;
struct fn_1_41A8_Node {
    u32 field_0;
    void *field_4;
    fn_1_41A8_Node *next;
    u32 field_c;
    u32 field_10;
    u32 field_14;
    void (*callback)(void *, u32);
};

typedef struct List List;
struct List {
    u32 field_0;
    u32 field_4;
    fn_1_41A8_Node *head;
};

typedef struct fn_1_41A8_Manager fn_1_41A8_Manager;
struct fn_1_41A8_Manager {
    u32 field_0;
    u32 field_4;
    fn_1_41A8_Node *head;
};

void fn_1_41A8(void) {
    fn_1_41A8_Manager *entry;
    fn_1_41A8_Manager *manager;
    void **dac;
    u32 *da8;
    int i;
    fn_1_41A8_Node *node;
    void (*callback)(void *, u32);

    dac = &lbl_1_bss_DAC;
    manager = (fn_1_41A8_Manager *)*dac;
    if (manager != 0) {
        da8 = &lbl_1_bss_DA8;
        entry = manager;
        i = 0;
        while (i < 32) {
            node = (*(List **)((u8 *)entry + 0x18))->head;
            while (node != 0) {
                callback = node->callback;
                manager->head = node;
                *dac = manager;
                *da8 = (u32)manager;
                if (callback != 0) {
                    callback(node->field_4, 1);
                }
                *dac = manager;
                *da8 = (u32)manager;
                node = node->next;
                fn_1_43A4();
            }
            i++;
            entry = (fn_1_41A8_Manager *)((u8 *)entry + 4);
        }
        manager->head = 0;
        lbl_1_bss_DAC = manager;
        lbl_1_bss_DA8 = 0;
    }
}
/* fzgx:end fn_1_41A8 */

/* fzgx:begin fn_1_426C */
void fn_1_426C(u32 arg0) {
    fn_1_426C_Manager *mgr = (*((fn_1_426C_Manager * *)&lbl_1_bss_DAC));
    fn_1_426C_Node *node = &mgr->nodes[arg0];
    void (*callback)(u32, u32);

    if (arg0 < 32 || node->field_0 == 0) {
        return;
    }

    callback = node->callback;
    if (callback != NULL) {
        fn_1_426C_Manager *saved = (*((fn_1_426C_Manager * *)&lbl_1_bss_DA8));
        (*((fn_1_426C_Manager * *)&lbl_1_bss_DA8)) = mgr;
        callback(node->field_4, 1);
        (*((fn_1_426C_Manager * *)&lbl_1_bss_DAC)) = mgr;
        (*((fn_1_426C_Manager * *)&lbl_1_bss_DA8)) = saved;
    }
    fn_1_4374( (fn_1_4374_Node **)(fn_1_426C_Manager *)(mgr), (fn_1_4374_Node *)(fn_1_426C_Node *)(node));
}
/* fzgx:end fn_1_426C */

/* fzgx:begin fn_1_4404 */
void fn_1_4404(void) {
    u32 t0;
    t0 = ((u32)fn_80008E84(lbl_1_bss_DC0.unk_0));
    lbl_1_data_2C70 = t0;
}
/* fzgx:end fn_1_4404 */

/* fzgx:begin fn_1_4438 */
void fn_1_4438(void) {
    u32 t0;
    t0 = ((u32)fn_80008E84(lbl_1_bss_DC4.unk_0));
    lbl_1_data_2C70 = t0;
}
/* fzgx:end fn_1_4438 */

/* fzgx:begin fn_1_446C */
void fn_1_446C(void) {
    fn_80008E84(lbl_1_data_2C70);
    lbl_1_data_2C70 = (u32)-1;
}
/* fzgx:end fn_1_446C */

/* fzgx:begin fn_1_44A4 */
struct fn_1_44A4_lbl_1_bss_DC4 {
    u32 unk_0;
};

u32 fn_1_44A4(void) {
    return (*(struct fn_1_44A4_lbl_1_bss_DC4 *)&lbl_1_bss_DC4).unk_0;
}
/* fzgx:end fn_1_44A4 */

/* fzgx:begin fn_1_44B4 */
void fn_1_44B4(void) {
    struct fn_1_44B4_lbl_1_bss_DB8 *p_lbl_1_bss_DB8;
    u32 t0, t1, t2, t3;
    p_lbl_1_bss_DB8 = (struct fn_1_44B4_lbl_1_bss_DB8 *)&lbl_1_bss_DB8;
    t0 = ((u32)OSGetArenaHi());
    t1 = ((u32)OSGetArenaLo());
    t2 = ((u32)fn_80008EC8( (void *)(u32)(t1), (void *)(u32)(t0), 8));
    p_lbl_1_bss_DB8->unk_10 = t2;
    t3 = ((u32)fn_80008F60( (void *)(u32)(t2), (void *)(u32)(((t2 + 0xE0000) - 2848))));
    p_lbl_1_bss_DB8->unk_C = t3;
    p_lbl_1_bss_DB8->unk_8 = -1;
}
/* fzgx:end fn_1_44B4 */

/* fzgx:begin fn_1_17C8 noprologue */
#include "types.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
#include "ppc_intrinsics.h"
#include "dolphin/hw_regs.h"
#include "rel/main_rel/task_manager.h"
#include "rel/main_rel/pad_analog.h"
#include "rel/main_rel/task.h"
#include "rel/main_rel/heap.h"




typedef struct {
    s8 x;
    s8 y;
} StickPoint;

typedef struct InputAxes {
    s8 stickX;
    s8 stickY;
    s8 substickX;
    s8 substickY;
    u8 triggerLeft;
    u8 triggerRight;
    u8 analogA;
    u8 analogB;
} InputAxes;

typedef struct InputPortAxes {
    InputAxes unk_0;
    InputAxes unk_8;
} InputPortAxes;

typedef struct InputPad {
    u16 button;
    s8 stickX;
    s8 stickY;
    s8 substickX;
    s8 substickY;
    u8 triggerLeft;
    u8 triggerRight;
    u8 analogA;
    u8 analogB;
    s8 err;
} InputPad;

typedef struct InputButtons {
    u16 button;
    u16 unk_2;
} InputButtons;

typedef struct InputPortButtons {
    InputButtons unk_0;
    InputButtons unk_4;
    InputButtons unk_8;
    InputButtons unk_C;
    InputButtons unk_10;
} InputPortButtons;

typedef struct InputControl {
    u8 unk_0;
    s8 unk_1;
    s8 unk_2;
    s8 unk_3;
    u8 unk_4;
    u8 unk_5;
} InputControl;

typedef struct Sig_fn_8001CF80_PADStatus {
    u16 button;
    s8 stickX;
    s8 stickY;
    s8 substickX;
    s8 substickY;
    u8 triggerLeft;
    u8 triggerRight;
    u8 analogA;
    u8 analogB;
    s8 err;
} Sig_fn_8001CF80_PADStatus;

typedef struct fn_1_426C_Node {
    u32 field_0;
    u32 field_4;
    u8 pad_8[0x10];
    void (*callback)(u32, u32);
    u8 pad_1c[0x8];
} fn_1_426C_Node;

typedef struct fn_1_426C_Manager {
    u32 field_0;
    fn_1_426C_Node *nodes;
} fn_1_426C_Manager;

typedef struct fn_1_3CF0_Node fn_1_3CF0_Node;

struct fn_1_3CF0_Node {
    void (*func)(void);
    u32 unk_4;
    struct fn_1_3CF0_Node *next;
    struct fn_1_3CF0_Node *prev;
    u32 id;
    u32 unk_14;
    u32 unk_18;
    u32 unk_1C;
    void *data;
};

struct fn_1_3CF0_Mgr {
    struct fn_1_3CF0_Node *free_list;
    struct fn_1_3CF0_Node *fixed;
    u32 unk_8;
    u32 count;
    u32 unk_10;
    u32 unk_14;
    struct fn_1_3CF0_Node *slots[32];
    struct fn_1_3CF0_Node nodes[32];
};

struct fn_1_3C98_lbl_1_bss_DA5 {
    u8 unk_0;
};

struct fn_1_48B0_lbl_801A6CF8 {
    u32 unk_0;
};

struct fn_1_44B4_lbl_1_bss_DB8 {
    u8 pad_0[0x8];
    u32 unk_8;
    u32 unk_C;
    u32 unk_10;
};

struct fn_1_451C_lbl_1_bss_DB8 {
    u8 pad_0[0x8];
    u32 unk_8;
    u32 unk_C;
    u32 unk_10;
};

struct fn_1_4438_lbl_1_bss_DC4 {
    u32 unk_0;
};

struct fn_1_1FE8_Arg1 {
    s8 unk_0; s8 unk_1; s8 unk_2; s8 unk_3;
    u8 unk_4; u8 unk_5; u8 unk_6; u8 unk_7;
};

struct fn_1_3CF0_lbl_1_data_2B80 {
    u8 pad_0[0x18];
    void *unk_18;
    char message[0x28];
    u8 unk_44[0xAC];
};

typedef struct fn_1_4374_Node fn_1_4374_Node;

struct fn_1_4374_Node {
    u32 field_0;
    u32 field_4;
    fn_1_4374_Node *next;
    fn_1_4374_Node *prev;
};

struct fn_1_4404_lbl_1_bss_DC0 {
    u32 unk_0;
};

typedef struct {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
} Fn1_4730Entry;

typedef struct {
    u32 unk_00;
    u32 unk_04;
    void *allocation;
} fn_1_4730_Fn1_4730Entry;
extern void fn_1_15665C(void *owner, s32 index);
extern void fn_1_156730(s32 index);
extern void fn_1_D332C(u16 *data);
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern void PADRead(void *);
extern u32 SIProbe(s32 chan);
extern s32 fn_8006B294(s32 index, u32 *out);
extern void fn_8006B470(void *);
extern u32 fn_80008BEC(void *, u32, u32);
extern BOOL PADRecalibrate(u32 mask);
extern int PADReset(u32 mask);
extern s32 fn_1_3EFA8(void);
extern u8 fn_1_3BB0(u32 arg0);
extern u32 fn_1_1DF0(u16 *state, s8 *values, u32 flags);
extern s8 fn_1_1FE8(u16 *arg0, struct fn_1_1FE8_Arg1 *arg1, u32 arg2, s8 arg3);
extern u32 lbl_1_data_2B78;
extern void *OSGetArenaLo(void);
extern void *OSGetArenaHi(void);
extern void OSSetArenaLo(void *addr);
extern u16 lbl_1_bss_990[28];
extern u8 lbl_1_bss_D78;
extern u8 lbl_1_bss_DA6;
extern u32 lbl_1_bss_DB0[2];
extern u32 lbl_1_bss_DA8;
extern void fn_1_43A4(void);
extern u32 lbl_1_data_2C70;
extern int fn_80008E84();
extern void fn_8006FFC4(u32 arg0);
extern void fn_1_48780(void);
extern u32 lbl_801A66B4;
extern u32 lbl_801A66BC;
extern u16 lbl_1_bss_96A;
extern void fn_1_37E98(void);
extern u32 lbl_1_bss_96C;
extern void camera_set_state_flag(u8 value);
extern void fn_1_D31E0(void);
extern u32 lbl_1_data_2A20;
extern u32 lbl_1_data_7C0;
extern void fn_1_15659C();
extern u8 lbl_1_bss_978[];
extern u32 OSGetTick();
extern u32 lbl_1_bss_D7C;
extern u8 lbl_1_bss_DA4;
extern char lbl_1_data_2C9C[20];
extern char lbl_1_data_2CB0[31];
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern void fn_80009AA8(int heap, void *ptr, const char *file, int line);
extern void fn_1_156754(s32 index);
extern void fn_1_A5864(void);
extern void fn_1_F7578(void);
extern struct fn_1_3C98_lbl_1_bss_DA5 lbl_1_bss_DA5;
extern void *fn_80008EC8(void *arenaStart, void *arenaEnd, int maxHeaps);
extern u32 fn_800793D4(u8 *arg0, u32 arg1, u32 arg2);
extern struct fn_1_48B0_lbl_801A6CF8 lbl_801A6CF8;
extern u32 lbl_801A6CFC;
extern struct fn_1_44B4_lbl_1_bss_DB8 lbl_1_bss_DB8;
extern struct fn_1_4438_lbl_1_bss_DC4 lbl_1_bss_DC4;
extern u8 lbl_1_bss_8E6B0[308];
extern void fn_1_14FCE4(u32 arg0, s16 arg1);
extern u8 lbl_1_bss_AA0[336];
extern u8 lbl_1_rodata_108[88];
extern void fn_1_3BDC(u32 arg0);
extern u32 fn_1_3C18(s32);
extern void fn_1_1304(Sig_fn_8001CF80_PADStatus *pads);
extern void PADClamp(InputPad *pads);
extern void fn_1_1C00(const u8 *values, u32 flags, u16 *result);
extern u32 fn_1_3FC28(void);
extern void fn_1_21E4(InputAxes *axes);
extern void fn_1_F2820(InputControl *controls, u8 *newly, u8 *previous);
extern void fn_1_2F04(void);
extern u32 lbl_1_data_2B68[4];
extern u8 lbl_1_data_2B64;
extern u8 fn_1_D357C(void);
extern void fn_1_481E8(int arg0);
extern u32 fn_1_566DC(void);
extern int fn_80008F60(void *start, void *end);
extern void fn_80009064(int heap);
extern long fn_80009FA4(int heap);
extern void fn_80077848(void);
extern u32 fn_8007785C(u32 count, s32 useArena);
extern u32 OSReport(const void *, ...);
extern long fn_800090A4(int heap);
extern void * fn_80009830();
extern u32 lbl_1_data_2C74;
extern Fn1_4730Entry lbl_1_bss_DCC[32];
extern u8 lbl_1_rodata_C4[60];
extern struct fn_1_3CF0_lbl_1_data_2B80 lbl_1_data_2B80;
extern void fn_1_4370(void);
extern void fn_1_4374(fn_1_4374_Node **list, fn_1_4374_Node *node);
extern struct fn_1_4404_lbl_1_bss_DC0 lbl_1_bss_DC0;

extern struct ArenaData lbl_1_data_8;
extern struct fn_1_634_lbl_1_bss_54 lbl_1_bss_54;
extern struct fn_1_904_lbl_1_bss_4 lbl_1_bss_4;
extern struct fn_1_914_lbl_1_bss_0 lbl_1_bss_0;
extern struct fn_1_12B4_lbl_1_bss_962 lbl_1_bss_962;
extern struct fn_1_798_slot lbl_1_bss_8E7E4[];



/* Ideal octagonal gate of the control stick. */
static const StickPoint fn_1_17C8_fzgx_pool_lbl_1_rodata_70[8] = {
    { 108, 0 }, { 108, 108 }, { 0, 108 }, { -108, 108 },
    { -108, 0 }, { -108, -108 }, { 0, -108 }, { 108, -108 },
};
const u8 fzgx_pool_fzgx_rodata_80[0x28] = {
    0x00, 0x10, 0x00, 0x04, 0x00, 0x20, 0x80, 0x00,
    0x00, 0x20, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00,
    0x80, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x08, 0x00, 0x3e, 0xc8, 0xc8, 0xc9,
    0x43, 0x30, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};

void fn_1_17C8(s8 *outX, s8 *outY, StickPoint *gate, u8 *dz) {
    s32 i;
    for (i = 0; i < 8; i++) {
        f32 inv;
        f32 s;
        f32 t;
        s32 j = (i == 7) ? 0 : i + 1;
        f32 x0 = gate[i].x;
        f32 y0 = gate[i].y;
        f32 x1 = gate[j].x;
        f32 y1 = gate[j].y;
        f32 det = (f32)(x0 * y1) - (f32)(x1 * y0);
        s32 n;
        s32 neg;
        s32 q;
        s32 c;
        s32 sign;
        if (PPC_FABS(det) < 1.1920928955078125e-07) {
            continue;
        }
        inv = 1.0f / det;
        s = inv * ((f32)(y1 * *outX) - (f32)(x1 * *outY));
        t = inv * ((f32)(-y0 * *outX) + (f32)(x0 * *outY));
        if (s < 0.0f || t < 0.0f) {
            continue;
        }
        n = (f32)(s * fn_1_17C8_fzgx_pool_lbl_1_rodata_70[i].x) + (f32)(t * fn_1_17C8_fzgx_pool_lbl_1_rodata_70[j].x);
        neg = (u32)n >> 31;
        q = ((PPC_ABS(n) - dz[0]) * 100) / (100 - dz[0]);
        c = q < 0 ? 0 : (q > 100 ? 100 : q);
        sign = neg ? -1 : 1;
        *outX = sign * c;
        n = (f32)(s * fn_1_17C8_fzgx_pool_lbl_1_rodata_70[i].y) + (f32)(t * fn_1_17C8_fzgx_pool_lbl_1_rodata_70[j].y);
        neg = (u32)n >> 31;
        q = ((PPC_ABS(n) - dz[1]) * 100) / (100 - dz[1]);
        c = q < 0 ? 0 : (q > 100 ? 100 : q);
        sign = neg ? -1 : 1;
        *outY = sign * c;
        return;
    }
}
/* fzgx:end fn_1_17C8 */

/* fzgx:begin fn_1_1ACC noprologue */
#define CLAMP(x, l, h) (((x) < (l)) ? (l) : (((x) > (h)) ? (h) : (x)))

s8 fn_1_1ACC(s8 arg0, u8 *arg1, u8 *arg2) {
    s32 val;
    s32 diff;
    BOOL is_neg;
    u32 total;
    s32 res;

    if (arg0 == 0) {
        return 0;
    }

    if (arg0 < 0) {
        val = CLAMP(arg0, -arg1[1], 0);
        if (val >= -arg2[1]) {
            return 0;
        }
        diff = PPC_ABS(val) - arg2[1];
        is_neg = TRUE;
        total = arg1[1] - arg2[1];
    } else {
        val = CLAMP(arg0, 0, arg1[0]);
        if (val <= arg2[0]) {
            return 0;
        }
        diff = val - arg2[0];
        is_neg = FALSE;
        total = arg1[0] - arg2[0];
    }

    res = (s8)((diff * 100.0f) / total);
    if (is_neg) {
        res = -res;
    }
    return res;
}
/* fzgx:end fn_1_1ACC */

/* fzgx:begin fn_1_1C00 noprologue */
void fn_1_1C00(const u8 *values, u32 flags, u16 *result) {
    u8 value0;
    u8 value1;
    s32 value2;
    s32 value3;
    u32 mask;
    s32 limit;

    *result = 0;
    mask = flags & 0xffff;

    value0 = values[2];
    value1 = values[3];
    limit = (flags & 1) ? -15 : -20;
    if ((s8)value0 < limit) {
        *result |= 1;
    }

    limit = ((mask >> 1) & 1) ? 15 : 20;
    if ((s8)value0 > limit) {
        *result |= 2;
    }

    limit = ((mask >> 2) & 1) ? -15 : -20;
    if ((s8)value1 < limit) {
        *result |= 4;
    }

    limit = ((mask >> 3) & 1) ? 15 : 20;
    if ((s8)value1 > limit) {
        *result |= 8;
    }

    value0 = values[4];
    value1 = values[5];
    limit = ((mask >> 4) & 1) ? -15 : -20;
    if ((s8)value0 < limit) {
        *result |= 16;
    }

    limit = ((mask >> 5) & 1) ? 15 : 20;
    if ((s8)value0 > limit) {
        *result |= 32;
    }

    limit = ((mask >> 6) & 1) ? -15 : -20;
    if ((s8)value1 < limit) {
        *result |= 64;
    }

    limit = ((mask >> 7) & 1) ? 15 : 20;
    if ((s8)value1 > limit) {
        *result |= 128;
    }

    value2 = values[6];
    value3 = values[7];
    limit = ((mask >> 8) & 1) ? 40 : 80;
    if (value2 > limit) {
        *result |= 256;
    }

    limit = ((mask >> 9) & 1) ? 40 : 80;
    if (value3 > limit) {
        *result |= 512;
    }

    value2 = values[8];
    value3 = values[9];
    limit = ((mask >> 10) & 1) ? 70 : 90;
    if (value2 > limit) {
        *result |= 1024;
    }

    limit = ((mask >> 11) & 1) ? 70 : 90;
    if (value3 > limit) {
        *result |= 2048;
    }
}
/* fzgx:end fn_1_1C00 */

/* fzgx:begin fn_1_1DF0 noprologue */
u32 fn_1_1DF0(u16 *state, s8 *values, u32 flags) {
    u32 result;
    u32 selected;

    if (flags >> 31) {
        return 0;
    }
    if ((*state & flags & 0xf7f) != 0) {
        return 100;
    }
    selected = flags & 0x00fff000;
    if (selected == 0) {
        return 0;
    }

    result = 0;
    if ((selected >> 12) & 1) {
        if (values[0] < 0 && (u8)result < -values[0]) {
            result = (u8)-values[0];
        }
    }
    if ((selected >> 13) & 1) {
        if (values[0] > 0 && (u8)result < values[0]) {
            result = (u8)values[0];
        }
    }
    if ((selected >> 14) & 1) {
        if (values[1] < 0 && (u8)result < -values[1]) {
            result = (u8)-values[1];
        }
    }
    if ((selected >> 15) & 1) {
        if (values[1] > 0 && (u8)result < values[1]) {
            result = (u8)values[1];
        }
    }
    if ((selected >> 16) & 1) {
        if (values[2] < 0 && (u8)result < -values[2]) {
            result = (u8)-values[2];
        }
    }
    if ((selected >> 17) & 1) {
        if (values[2] > 0 && (u8)result < values[2]) {
            result = (u8)values[2];
        }
    }
    if ((selected >> 18) & 1) {
        if (values[3] < 0 && (u8)result < -values[3]) {
            result = (u8)-values[3];
        }
    }
    if ((selected >> 19) & 1) {
        if (values[3] > 0 && (u8)result < values[3]) {
            result = (u8)values[3];
        }
    }
    if ((selected >> 20) & 1) {
        u32 value = (u8)values[4];
        if ((u8)result < value) {
            result = value;
        }
    }
    if ((selected >> 21) & 1) {
        u32 value = (u8)values[5];
        if ((u8)result < value) {
            result = value;
        }
    }
    if ((selected >> 22) & 1) {
        u32 value = (u8)values[6];
        if ((u8)result < value) {
            result = value;
        }
    }
    if ((selected >> 23) & 1) {
        u32 value = (u8)values[7];
        if ((u8)result < value) {
            result = value;
        }
    }
    return result;
}
/* fzgx:end fn_1_1DF0 */

/* fzgx:begin fn_1_1FE8 noprologue */
#ifndef GAME_MAIN_REL__PROLOG_TYPES_H
#define GAME_MAIN_REL__PROLOG_TYPES_H

#endif  // GAME_MAIN_REL__PROLOG_TYPES_H


s8 fn_1_1FE8(u16 *arg0, struct fn_1_1FE8_Arg1 *arg1, u32 arg2, s8 arg3) {
    u32 v1 = (u16)arg2;
    s8 v5 = 0;
    u8 *v7;
    u16 v2;
    u32 v6;
    u32 v3;
    s32 v0;
    if ((arg2 >> 15) & 1) return 0;
    v6 = v1 & 15;
    if (v6) {
        v2 = *arg0;
        v3 = PPC_CNTLZW(v6);
        while (v6 != 0) {
            v7 = &lbl_1_rodata_C4[(31-v3)*2];
            if (PPC_RLWNM(v2, (v7[0]+1)&31, 31, 31)) v5 -= 25;
            if (PPC_RLWNM(v2, (v7[1]+1)&31, 31, 31)) v5 += 25;
            v6 &= ~(0x80000000U >> v3);
            v3 = PPC_CNTLZW(v6);
        }
    }
    if (v5 != 0) {
        v0 = arg3 + v5;
        v5 = (v0 < -100) ? -100 : ((v0 > 100) ? 100 : v0);
    }
    v1 = arg2 & 0x3f0;
    if (!v1) return v5;
    if ((v1 >> 4) & 1) { if (v5 < PPC_ABS(arg1->unk_0)) v5 = arg1->unk_0; }
    if ((v1 >> 5) & 1) { if (v5 < PPC_ABS(arg1->unk_1)) v5 = arg1->unk_1; }
    if ((v1 >> 6) & 1) { if (v5 < PPC_ABS(arg1->unk_2)) v5 = arg1->unk_2; }
    if ((v1 >> 7) & 1) { if (v5 < PPC_ABS(arg1->unk_3)) v5 = arg1->unk_3; }
    if ((v1 >> 8) & 1) { if (v5 < PPC_ABS(arg1->unk_5 - arg1->unk_4)) v5 = arg1->unk_5 - arg1->unk_4; }
    if ((v1 >> 9) & 1) { s32 v27 = arg1->unk_6 - arg1->unk_7; if (v5 < PPC_ABS(v27)) v5 = v27; }
    return v5;
}
/* fzgx:end fn_1_1FE8 */

/* fzgx:begin fn_1_3238 noprologue */
#include "types.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
#include "ppc_intrinsics.h"
#include "dolphin/hw_regs.h"
#include "rel/main_rel/task_manager.h"
#include "rel/main_rel/pad_analog.h"
#include "rel/main_rel/task.h"
#include "rel/main_rel/heap.h"




typedef struct {
    s8 x;
    s8 y;
} StickPoint;

typedef struct InputAxes {
    s8 stickX;
    s8 stickY;
    s8 substickX;
    s8 substickY;
    u8 triggerLeft;
    u8 triggerRight;
    u8 analogA;
    u8 analogB;
} InputAxes;

typedef struct InputPortAxes {
    InputAxes unk_0;
    InputAxes unk_8;
} InputPortAxes;

typedef struct InputPad {
    u16 button;
    s8 stickX;
    s8 stickY;
    s8 substickX;
    s8 substickY;
    u8 triggerLeft;
    u8 triggerRight;
    u8 analogA;
    u8 analogB;
    s8 err;
} InputPad;

typedef struct InputButtons {
    u16 button;
    u16 unk_2;
} InputButtons;

typedef struct InputPortButtons {
    InputButtons unk_0;
    InputButtons unk_4;
    InputButtons unk_8;
    InputButtons unk_C;
    InputButtons unk_10;
} InputPortButtons;

typedef struct InputControl {
    u8 unk_0;
    s8 unk_1;
    s8 unk_2;
    s8 unk_3;
    u8 unk_4;
    u8 unk_5;
} InputControl;

typedef struct Sig_fn_8001CF80_PADStatus {
    u16 button;
    s8 stickX;
    s8 stickY;
    s8 substickX;
    s8 substickY;
    u8 triggerLeft;
    u8 triggerRight;
    u8 analogA;
    u8 analogB;
    s8 err;
} Sig_fn_8001CF80_PADStatus;

typedef struct fn_1_426C_Node {
    u32 field_0;
    u32 field_4;
    u8 pad_8[0x10];
    void (*callback)(u32, u32);
    u8 pad_1c[0x8];
} fn_1_426C_Node;

typedef struct fn_1_426C_Manager {
    u32 field_0;
    fn_1_426C_Node *nodes;
} fn_1_426C_Manager;

typedef struct fn_1_3CF0_Node fn_1_3CF0_Node;

struct fn_1_3CF0_Node {
    void (*func)(void);
    u32 unk_4;
    struct fn_1_3CF0_Node *next;
    struct fn_1_3CF0_Node *prev;
    u32 id;
    u32 unk_14;
    u32 unk_18;
    u32 unk_1C;
    void *data;
};

struct fn_1_3CF0_Mgr {
    struct fn_1_3CF0_Node *free_list;
    struct fn_1_3CF0_Node *fixed;
    u32 unk_8;
    u32 count;
    u32 unk_10;
    u32 unk_14;
    struct fn_1_3CF0_Node *slots[32];
    struct fn_1_3CF0_Node nodes[32];
};

struct fn_1_3C98_lbl_1_bss_DA5 {
    u8 unk_0;
};

struct fn_1_48B0_lbl_801A6CF8 {
    u32 unk_0;
};

struct fn_1_44B4_lbl_1_bss_DB8 {
    u8 pad_0[0x8];
    u32 unk_8;
    u32 unk_C;
    u32 unk_10;
};

struct fn_1_451C_lbl_1_bss_DB8 {
    u8 pad_0[0x8];
    u32 unk_8;
    u32 unk_C;
    u32 unk_10;
};

struct fn_1_4438_lbl_1_bss_DC4 {
    u32 unk_0;
};

struct fn_1_1FE8_Arg1 {
    s8 unk_0; s8 unk_1; s8 unk_2; s8 unk_3;
    u8 unk_4; u8 unk_5; u8 unk_6; u8 unk_7;
};

struct fn_1_3CF0_lbl_1_data_2B80 {
    u8 pad_0[0x18];
    void *unk_18;
    char message[0x28];
    u8 unk_44[0xAC];
};

typedef struct fn_1_4374_Node fn_1_4374_Node;

struct fn_1_4374_Node {
    u32 field_0;
    u32 field_4;
    fn_1_4374_Node *next;
    fn_1_4374_Node *prev;
};

struct fn_1_4404_lbl_1_bss_DC0 {
    u32 unk_0;
};

typedef struct {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
} Fn1_4730Entry;

typedef struct {
    u32 unk_00;
    u32 unk_04;
    void *allocation;
} fn_1_4730_Fn1_4730Entry;
extern void fn_1_15665C(void *owner, s32 index);
extern void fn_1_156730(s32 index);
extern void fn_1_D332C(u16 *data);
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern void PADRead(void *);
extern u32 SIProbe(s32 chan);
extern s32 fn_8006B294(s32 index, u32 *out);
extern void fn_8006B470(void *);
extern u32 fn_80008BEC(void *, u32, u32);
extern BOOL PADRecalibrate(u32 mask);
extern int PADReset(u32 mask);
extern s32 fn_1_3EFA8(void);
extern u8 fn_1_3BB0(u32 arg0);
extern u32 fn_1_1DF0(u16 *state, s8 *values, u32 flags);
extern s8 fn_1_1FE8(u16 *arg0, struct fn_1_1FE8_Arg1 *arg1, u32 arg2, s8 arg3);
extern u32 lbl_1_data_2B78;
extern void *OSGetArenaLo(void);
extern void *OSGetArenaHi(void);
extern void OSSetArenaLo(void *addr);
extern u16 lbl_1_bss_990[28];
extern u8 lbl_1_bss_D78;
extern u8 lbl_1_bss_DA6;
extern u32 lbl_1_bss_DB0[2];
extern u32 lbl_1_bss_DA8;
extern void fn_1_43A4(void);
extern u32 lbl_1_data_2C70;
extern int fn_80008E84();
extern void fn_8006FFC4(u32 arg0);
extern void fn_1_48780(void);
extern u32 lbl_801A66B4;
extern u32 lbl_801A66BC;
extern u16 lbl_1_bss_96A;
extern void fn_1_37E98(void);
extern u32 lbl_1_bss_96C;
extern void camera_set_state_flag(u8 value);
extern void fn_1_D31E0(void);
extern u32 lbl_1_data_2A20;
extern u32 lbl_1_data_7C0;
extern void fn_1_15659C();
extern u8 lbl_1_bss_978[];
extern u32 OSGetTick();
extern u32 lbl_1_bss_D7C;
extern u8 lbl_1_bss_DA4;
extern char lbl_1_data_2C9C[20];
extern char lbl_1_data_2CB0[31];
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern void fn_80009AA8(int heap, void *ptr, const char *file, int line);
extern void fn_1_156754(s32 index);
extern void fn_1_A5864(void);
extern void fn_1_F7578(void);
extern struct fn_1_3C98_lbl_1_bss_DA5 lbl_1_bss_DA5;
extern void *fn_80008EC8(void *arenaStart, void *arenaEnd, int maxHeaps);
extern u32 fn_800793D4(u8 *arg0, u32 arg1, u32 arg2);
extern struct fn_1_48B0_lbl_801A6CF8 lbl_801A6CF8;
extern u32 lbl_801A6CFC;
extern struct fn_1_44B4_lbl_1_bss_DB8 lbl_1_bss_DB8;
extern struct fn_1_4438_lbl_1_bss_DC4 lbl_1_bss_DC4;
extern u8 lbl_1_bss_8E6B0[308];
extern void fn_1_14FCE4(u32 arg0, s16 arg1);
extern u8 lbl_1_bss_AA0[336];
extern u8 lbl_1_rodata_108[88];
extern void fn_1_3BDC(u32 arg0);
extern u32 fn_1_3C18(s32);
extern void fn_1_1304(Sig_fn_8001CF80_PADStatus *pads);
extern void PADClamp(InputPad *pads);
extern void fn_1_1C00(const u8 *values, u32 flags, u16 *result);
extern u32 fn_1_3FC28(void);
extern void fn_1_21E4(InputAxes *axes);
extern void fn_1_F2820(InputControl *controls, u8 *newly, u8 *previous);
extern void fn_1_2F04(void);
extern u32 lbl_1_data_2B68[4];
extern u8 lbl_1_data_2B64;
extern u8 fn_1_D357C(void);
extern void fn_1_481E8(int arg0);
extern u32 fn_1_566DC(void);
extern int fn_80008F60(void *start, void *end);
extern void fn_80009064(int heap);
extern long fn_80009FA4(int heap);
extern void fn_80077848(void);
extern u32 fn_8007785C(u32 count, s32 useArena);
extern u32 OSReport(const void *, ...);
extern long fn_800090A4(int heap);
extern void * fn_80009830();
extern u32 lbl_1_data_2C74;
extern Fn1_4730Entry lbl_1_bss_DCC[32];
extern u8 lbl_1_rodata_C4[60];
extern struct fn_1_3CF0_lbl_1_data_2B80 lbl_1_data_2B80;
extern void fn_1_4370(void);
extern void fn_1_4374(fn_1_4374_Node **list, fn_1_4374_Node *node);
extern struct fn_1_4404_lbl_1_bss_DC0 lbl_1_bss_DC0;

extern struct ArenaData lbl_1_data_8;
extern struct fn_1_634_lbl_1_bss_54 lbl_1_bss_54;
extern struct fn_1_904_lbl_1_bss_4 lbl_1_bss_4;
extern struct fn_1_914_lbl_1_bss_0 lbl_1_bss_0;
extern struct fn_1_12B4_lbl_1_bss_962 lbl_1_bss_962;
extern struct fn_1_798_slot lbl_1_bss_8E7E4[];

void fn_1_3238(void) {
    u8 *p_lbl_1_bss_978;
    u32 t9;
    p_lbl_1_bss_978 = (u8 *)&lbl_1_bss_978;
    fn_80008BEC((p_lbl_1_bss_978 + 80), 0, 48);
    fn_80008BEC((p_lbl_1_bss_978 + 32), 0, 48);
    fn_80008BEC((p_lbl_1_bss_978 + 128), 0, 80);
    fn_80008BEC((p_lbl_1_bss_978 + 208), 0, 64);
    fn_80008BEC((p_lbl_1_bss_978 + 272), 0, 24);
    fn_80008BEC((p_lbl_1_bss_978 + 840), 0, 4);
    fn_80008BEC((p_lbl_1_bss_978 + 844), 0, 52);
    fn_80008BEC((p_lbl_1_bss_978 + 896), 0, 48);
    fn_80008BEC((p_lbl_1_bss_978 + 944), 0, 48);
    t9 = fn_80008BEC((p_lbl_1_bss_978 + 24), 0, 8);
    fn_1_15659C(t9);
}
/* fzgx:end fn_1_3238 */

/* fzgx:begin fn_1_451C noprologue */
#include "types.h"

struct fn_1_451C_lbl_1_bss_DB8 {
    u8 pad_0[0x8];
    u32 unk_8;
    u32 unk_C;
    u32 unk_10;
};

extern struct fn_1_451C_lbl_1_bss_DB8 lbl_1_bss_DB8;
extern u32 OSGetArenaHi(void);
extern u32 OSGetArenaLo(void);
extern u32 fn_1_481E8(u32);
extern u32 fn_1_566DC(void);
extern u32 fn_80008E84(void);
extern u32 fn_80008F60(u32, u32);
extern u32 fn_80009064(u32);
extern u32 fn_80009FA4(u32);
extern u32 fn_80077848(void);
extern u32 fn_8007785C(u32, u32);

u32 fn_1_451C(void) {
    u32 t9;
    u32 t8;
    u32 t7;
    u32 t6;
    u32 t5;
    u32 t4;
    u32 t3;
    u32 t0;
    u32 v2;
    u32 v1;
    u32 v0;
    struct fn_1_451C_lbl_1_bss_DB8 *p_lbl_1_bss_DB8;
    p_lbl_1_bss_DB8 = (struct fn_1_451C_lbl_1_bss_DB8 *)&lbl_1_bss_DB8;
    t0 = OSGetArenaHi();
    OSGetArenaLo();
    fn_1_481E8(188);
    v0 = (p_lbl_1_bss_DB8->unk_C + 1);
    v1 = v0;
    while ((s32)v1 < 8) {
    t3 = fn_80009FA4(v1);
    v2 = t3;
    if ((t3 + 0x10000) != 65535) {
    v2 = v1;
    t4 = fn_80009064(v2);
    v2 = t4;
    }
    v1++;
    }
    v2 = p_lbl_1_bss_DB8->unk_10;
    v2 = (v2 + 0xE0000);
    v2 -= 2848;
    t5 = fn_80008F60(v2, t0);
    v2 = t5;
    p_lbl_1_bss_DB8->unk_8 = v2;
    t6 = fn_80008E84();
    v2 = t6;
    t7 = fn_80077848();
    v2 = t7;
    t8 = fn_1_566DC();
    v2 = t8;
    t9 = fn_8007785C(v2, 0);
    v2 = t9;
    v2 = p_lbl_1_bss_DB8->unk_8;
    return v2;
}
/* fzgx:end fn_1_451C */

/* fzgx:begin fn_1_45D0 noprologue */
#include "types.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
#include "ppc_intrinsics.h"
#include "dolphin/hw_regs.h"
#include "rel/main_rel/task_manager.h"
#include "rel/main_rel/pad_analog.h"
#include "rel/main_rel/task.h"
#include "rel/main_rel/heap.h"




typedef struct {
    s8 x;
    s8 y;
} StickPoint;

typedef struct InputAxes {
    s8 stickX;
    s8 stickY;
    s8 substickX;
    s8 substickY;
    u8 triggerLeft;
    u8 triggerRight;
    u8 analogA;
    u8 analogB;
} InputAxes;

typedef struct InputPortAxes {
    InputAxes unk_0;
    InputAxes unk_8;
} InputPortAxes;

typedef struct InputPad {
    u16 button;
    s8 stickX;
    s8 stickY;
    s8 substickX;
    s8 substickY;
    u8 triggerLeft;
    u8 triggerRight;
    u8 analogA;
    u8 analogB;
    s8 err;
} InputPad;

typedef struct InputButtons {
    u16 button;
    u16 unk_2;
} InputButtons;

typedef struct InputPortButtons {
    InputButtons unk_0;
    InputButtons unk_4;
    InputButtons unk_8;
    InputButtons unk_C;
    InputButtons unk_10;
} InputPortButtons;

typedef struct InputControl {
    u8 unk_0;
    s8 unk_1;
    s8 unk_2;
    s8 unk_3;
    u8 unk_4;
    u8 unk_5;
} InputControl;

typedef struct Sig_fn_8001CF80_PADStatus {
    u16 button;
    s8 stickX;
    s8 stickY;
    s8 substickX;
    s8 substickY;
    u8 triggerLeft;
    u8 triggerRight;
    u8 analogA;
    u8 analogB;
    s8 err;
} Sig_fn_8001CF80_PADStatus;

typedef struct fn_1_426C_Node {
    u32 field_0;
    u32 field_4;
    u8 pad_8[0x10];
    void (*callback)(u32, u32);
    u8 pad_1c[0x8];
} fn_1_426C_Node;

typedef struct fn_1_426C_Manager {
    u32 field_0;
    fn_1_426C_Node *nodes;
} fn_1_426C_Manager;

typedef struct fn_1_3CF0_Node fn_1_3CF0_Node;

struct fn_1_3CF0_Node {
    void (*func)(void);
    u32 unk_4;
    struct fn_1_3CF0_Node *next;
    struct fn_1_3CF0_Node *prev;
    u32 id;
    u32 unk_14;
    u32 unk_18;
    u32 unk_1C;
    void *data;
};

struct fn_1_3CF0_Mgr {
    struct fn_1_3CF0_Node *free_list;
    struct fn_1_3CF0_Node *fixed;
    u32 unk_8;
    u32 count;
    u32 unk_10;
    u32 unk_14;
    struct fn_1_3CF0_Node *slots[32];
    struct fn_1_3CF0_Node nodes[32];
};

struct fn_1_3C98_lbl_1_bss_DA5 {
    u8 unk_0;
};

struct fn_1_48B0_lbl_801A6CF8 {
    u32 unk_0;
};

struct fn_1_44B4_lbl_1_bss_DB8 {
    u8 pad_0[0x8];
    u32 unk_8;
    u32 unk_C;
    u32 unk_10;
};

struct fn_1_451C_lbl_1_bss_DB8 {
    u8 pad_0[0x8];
    u32 unk_8;
    u32 unk_C;
    u32 unk_10;
};

struct fn_1_4438_lbl_1_bss_DC4 {
    u32 unk_0;
};

struct fn_1_1FE8_Arg1 {
    s8 unk_0; s8 unk_1; s8 unk_2; s8 unk_3;
    u8 unk_4; u8 unk_5; u8 unk_6; u8 unk_7;
};

struct fn_1_3CF0_lbl_1_data_2B80 {
    u8 pad_0[0x18];
    void *unk_18;
    char message[0x28];
    u8 unk_44[0xAC];
};

typedef struct fn_1_4374_Node fn_1_4374_Node;

struct fn_1_4374_Node {
    u32 field_0;
    u32 field_4;
    fn_1_4374_Node *next;
    fn_1_4374_Node *prev;
};

struct fn_1_4404_lbl_1_bss_DC0 {
    u32 unk_0;
};

typedef struct {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
} Fn1_4730Entry;

typedef struct {
    u32 unk_00;
    u32 unk_04;
    void *allocation;
} fn_1_4730_Fn1_4730Entry;
extern void fn_1_15665C(void *owner, s32 index);
extern void fn_1_156730(s32 index);
extern void fn_1_D332C(u16 *data);
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern void PADRead(void *);
extern u32 SIProbe(s32 chan);
extern s32 fn_8006B294(s32 index, u32 *out);
extern void fn_8006B470(void *);
extern u32 fn_80008BEC(void *, u32, u32);
extern BOOL PADRecalibrate(u32 mask);
extern int PADReset(u32 mask);
extern s32 fn_1_3EFA8(void);
extern u8 fn_1_3BB0(u32 arg0);
extern u32 fn_1_1DF0(u16 *state, s8 *values, u32 flags);
extern s8 fn_1_1FE8(u16 *arg0, struct fn_1_1FE8_Arg1 *arg1, u32 arg2, s8 arg3);
extern u32 lbl_1_data_2B78;
extern void *OSGetArenaLo(void);
extern void *OSGetArenaHi(void);
extern void OSSetArenaLo(void *addr);
extern u16 lbl_1_bss_990[28];
extern u8 lbl_1_bss_D78;
extern u8 lbl_1_bss_DA6;
extern u32 lbl_1_bss_DB0[2];
extern u32 lbl_1_bss_DA8;
extern void fn_1_43A4(void);
extern u32 lbl_1_data_2C70;
extern int fn_80008E84();
extern void fn_8006FFC4(u32 arg0);
extern void fn_1_48780(void);
extern u32 lbl_801A66B4;
extern u32 lbl_801A66BC;
extern u16 lbl_1_bss_96A;
extern void fn_1_37E98(void);
extern u32 lbl_1_bss_96C;
extern void camera_set_state_flag(u8 value);
extern void fn_1_D31E0(void);
extern u32 lbl_1_data_2A20;
extern u32 lbl_1_data_7C0;
extern void fn_1_15659C();
extern u8 lbl_1_bss_978[];
extern u32 OSGetTick();
extern u32 lbl_1_bss_D7C;
extern u8 lbl_1_bss_DA4;
extern char lbl_1_data_2C9C[20];
extern char lbl_1_data_2CB0[31];
extern void OSPanic(const char *file, int line, const char *msg, ...);
extern void fn_80009AA8(int heap, void *ptr, const char *file, int line);
extern void fn_1_156754(s32 index);
extern void fn_1_A5864(void);
extern void fn_1_F7578(void);
extern struct fn_1_3C98_lbl_1_bss_DA5 lbl_1_bss_DA5;
extern void *fn_80008EC8(void *arenaStart, void *arenaEnd, int maxHeaps);
extern u32 fn_800793D4(u8 *arg0, u32 arg1, u32 arg2);
extern struct fn_1_48B0_lbl_801A6CF8 lbl_801A6CF8;
extern u32 lbl_801A6CFC;
extern struct fn_1_44B4_lbl_1_bss_DB8 lbl_1_bss_DB8;
extern struct fn_1_4438_lbl_1_bss_DC4 lbl_1_bss_DC4;
extern u8 lbl_1_bss_8E6B0[308];
extern void fn_1_14FCE4(u32 arg0, s16 arg1);
extern u8 lbl_1_bss_AA0[336];
extern u8 lbl_1_rodata_108[88];
extern void fn_1_3BDC(u32 arg0);
extern u32 fn_1_3C18(s32);
extern void fn_1_1304(Sig_fn_8001CF80_PADStatus *pads);
extern void PADClamp(InputPad *pads);
extern void fn_1_1C00(const u8 *values, u32 flags, u16 *result);
extern u32 fn_1_3FC28(void);
extern void fn_1_21E4(InputAxes *axes);
extern void fn_1_F2820(InputControl *controls, u8 *newly, u8 *previous);
extern void fn_1_2F04(void);
extern u32 lbl_1_data_2B68[4];
extern u8 lbl_1_data_2B64;
extern u8 fn_1_D357C(void);
extern void fn_1_481E8(int arg0);
extern u32 fn_1_566DC(void);
extern int fn_80008F60(void *start, void *end);
extern void fn_80009064(int heap);
extern long fn_80009FA4(int heap);
extern void fn_80077848(void);
extern u32 fn_8007785C(u32 count, s32 useArena);
extern u32 OSReport(const void *, ...);
extern long fn_800090A4(int heap);
extern void * fn_80009830();
extern u32 lbl_1_data_2C74;
extern Fn1_4730Entry lbl_1_bss_DCC[32];
extern u8 lbl_1_rodata_C4[60];
extern struct fn_1_3CF0_lbl_1_data_2B80 lbl_1_data_2B80;
extern void fn_1_4370(void);
extern void fn_1_4374(fn_1_4374_Node **list, fn_1_4374_Node *node);
extern struct fn_1_4404_lbl_1_bss_DC0 lbl_1_bss_DC0;

extern struct ArenaData lbl_1_data_8;
extern struct fn_1_634_lbl_1_bss_54 lbl_1_bss_54;
extern struct fn_1_904_lbl_1_bss_4 lbl_1_bss_4;
extern struct fn_1_914_lbl_1_bss_0 lbl_1_bss_0;
extern struct fn_1_12B4_lbl_1_bss_962 lbl_1_bss_962;
extern struct fn_1_798_slot lbl_1_bss_8E7E4[];


void *fn_1_45D0(int heap, s32 size, const char *file, int line) {
    void *allocation;

    if (size == 0) {
        OSReport((((char *)&lbl_1_data_2C74)));
        allocation = NULL;
    } else {
        allocation = fn_80009830(heap, size, file, line);
        if (allocation == NULL) {
            fn_800090A4(heap);
            allocation = NULL;
        }
    }
    return allocation;
}
/* fzgx:end fn_1_45D0 */

/* fzgx:begin fn_1_4630 noprologue */
extern struct ArenaData lbl_1_data_8;
extern struct fn_1_634_lbl_1_bss_54 lbl_1_bss_54;
extern struct fn_1_904_lbl_1_bss_4 lbl_1_bss_4;
extern struct fn_1_914_lbl_1_bss_0 lbl_1_bss_0;
extern struct fn_1_12B4_lbl_1_bss_962 lbl_1_bss_962;
extern struct fn_1_798_slot lbl_1_bss_8E7E4[];


u32 fn_1_4630(u32 arg0, u32 arg1) {
    u32 v0;
    u32 v1;
    u32 t0, t1, t2, t3;
    v0 = arg0;
    v1 = arg0;
    if (arg1 == 0) {
    t0 = OSReport(&lbl_1_data_2C74, arg1);
    v0 = t0;
    v1 = 0;
    } else {
    t1 = ((u32)fn_80009830());
    v0 = t1;
    if (v0 == 0) {
    v0 = v1;
    t2 = ((u32)fn_800090A4(v0));
    v0 = t2;
    v1 = 0;
    } else {
    v1 = v0;
    }
    }
    v0 = v1;
    t3 = fn_800793D4( (u8 *)(u32)(v0), 0, arg1);
    v0 = t3;
    v0 = v1;
    return v0;
}
/* fzgx:end fn_1_4630 */

/* fzgx:begin fn_1_46B4 noprologue */
void fn_1_46B4(int heap, void *allocation, const char *file, int line) {
    if (allocation == NULL) {
        OSPanic(file, line, lbl_1_data_2C9C);
    }
    fn_80009AA8(heap, allocation, file, line);
}
/* fzgx:end fn_1_46B4 */

/* fzgx:begin fn_1_4730 noprologue */
void fn_1_4730(int heap, void *allocation, u32 size, const char *file, int line) {
    s32 remaining;
    fn_1_4730_Fn1_4730Entry *entry;

    if (allocation == NULL) {
        OSPanic(file, line, lbl_1_data_2C9C);
    }
    if (size == 0) {
        if (allocation == NULL) {
            OSPanic(file, line, lbl_1_data_2C9C);
        }
        fn_80009AA8(heap, allocation, file, line);
    }

    entry = (((fn_1_4730_Fn1_4730Entry *)&lbl_1_bss_DCC));
    remaining = 0x20;
    while (remaining > 0) {
        if (entry->allocation == NULL) {
            break;
        }
        remaining--;
        entry++;
    }
    if (remaining == 0) {
        OSPanic(file, line, lbl_1_data_2CB0);
    }
    entry->unk_00 = heap;
    entry->unk_04 = size;
    entry->allocation = allocation;
}
/* fzgx:end fn_1_4730 */

/* fzgx:begin fn_1_48B0 noprologue */
s32 fn_1_48B0(u32 arg0, u32 arg1) {
    s32 v0;
    v0 = (arg1 * ((lbl_801A6CF8.unk_0 - arg0) / arg1));
    if ((arg1 * ((lbl_801A6CF8.unk_0 - arg0) / arg1)) < lbl_801A6CFC) {
    v0 = 0;
    return v0;
    }
    lbl_801A6CF8.unk_0 = v0;
    return v0;
}
/* fzgx:end fn_1_48B0 */

/* fzgx:begin fn_1_48E8 noprologue */
#pragma opt_propagation off
s32 fn_1_48E8(u32 arg0, u32 arg1) {
    u32 step;
    u32 *counter;
    u32 value;
    s32 result;
    u32 total;

    counter = &lbl_801A6CFC;
    value = *counter;
    step = ((value - 1) / arg1) + 1;
    result = arg1 * step;
    total = result + arg0;
    if (total > (*(u32 *)&lbl_801A6CF8)) {
        return 0;
    }
    *counter = total;
    return result;
}
#pragma opt_propagation reset
/* fzgx:end fn_1_48E8 */
