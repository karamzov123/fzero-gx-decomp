/* Event (task) manager: the level lists behind .bss 0xDAC. A unit of its own: .data starts at 0x2B80 and .bss at 0xDA8,
   both 8-aligned. */
#include "types.h"
#include "dolphin/os/OSError.h"
#include "version.h"
#include "dolphin/types.h"
#include "rel/main_rel/globals.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/task_manager.h"
#include "rel/main_rel/pad_analog.h"
#include "rel/main_rel/task.h"
#include "rel/main_rel/heap.h"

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

extern void timer_slot_start(u32 arg0);
extern u32 timer_slot_elapsed_us(s32);
extern void fn_1_43A4(void);
extern void fn_1_4370(void);
extern void fn_1_4374(fn_1_4374_Node **list, fn_1_4374_Node *node);

typedef struct {
    u32 head[6];
    u8 *self_label;
    u32 tail[53];
} PrologEventStrings;

extern PrologEventStrings lbl_1_data_2B80;
PrologEventStrings lbl_1_data_2B80 __attribute__((aligned(8))) = {
    {
    0x202D2D20U,
    0x4C657665U,
    0x6C205365U,
    0x70617261U,
    0x746F7220U,
    0x2D2D0000U,
    },
    (u8 *)&lbl_1_data_2B80,
    {
    0x4576656EU,
    0x743A2069U,
    0x6E697420U,
    0x3A206576U,
    0x656E7420U,
    0x6E756D62U,
    0x65722069U,
    0x73207A65U,
    0x726F2E0AU,
    0x00000000U,
    0x2A2A6E6FU,
    0x7420696EU,
    0x69746961U,
    0x6C697A65U,
    0x642A2A00U,
    0x4576656EU,
    0x743A2057U,
    0x61726E69U,
    0x6E67203AU,
    0x206E6F20U,
    0x73657420U,
    0x6576656EU,
    0x742E0A00U,
    0x0A457665U,
    0x6E743A20U,
    0x72656769U,
    0x73742066U,
    0x756E6374U,
    0x696F6E20U,
    0x6C697374U,
    0x0A000000U,
    0x4576656EU,
    0x743A2046U,
    0x756E633CU,
    0x25733E0AU,
    0x00000000U,
    0x202D2D2DU,
    0x2D2D2D2DU,
    0x2D204C65U,
    0x76656C20U,
    0x25303264U,
    0x202D2D2DU,
    0x2D2D2D2DU,
    0x2D0A0000U,
    0x20457665U,
    0x6E742055U,
    0x7365643AU,
    0x2025642FU,
    0x25640A00U,
    0x2531302EU,
    0x3130733AU,
    0x2535640AU,
    0x00000000U
    },
};

u32 lbl_1_bss_DA8 = 0;
void *lbl_1_bss_DAC;
u32 lbl_1_bss_DB0[2] __attribute__((aligned(8)));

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
    struct fn_1_3CF0_lbl_1_data_2B80 *data = (struct fn_1_3CF0_lbl_1_data_2B80 *)&lbl_1_data_2B80;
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
    Fn1_3F8C_Entry *lists[0x20];
} Fn1_3F8C_Table;

// Retrieves an entry from the free list and links it into the indexed list.
s32 fn_1_3F8C(const char *name, TaskCallback callback, void *context, u32 priority) {
    Fn1_3F8C_Table *table = (Fn1_3F8C_Table *)lbl_1_bss_DAC;
    Fn1_3F8C_Entry *entry = table->head;
    Fn1_3F8C_Table *slot;
    Fn1_3F8C_Entry *link;

    if (entry == 0) {
        return -1;
    }

    table->head = entry->next;
    slot = (Fn1_3F8C_Table *)((u8 *)table + priority * 4);
    link = slot->lists[0];
    entry->next = link->next;
    entry->prev = slot->lists[0];
    entry->arg = context;
    entry->func = callback;
    entry->reserved18 = 0;
    entry->reserved1c = 0;
    entry->name = name;
    entry->stamp = lbl_1_bss_DB0[0];

    if (entry->next != 0) {
        entry->next->prev = entry;
    }

    link = slot->lists[0];
    link->next = entry;
    return entry->result;
}

// Store a value in the indexed entry of the active table.
uintptr_t fn_1_4010(u32 arg0, u32 arg1) {
    struct fn_1_3CF0_Mgr *table = (struct fn_1_3CF0_Mgr *)lbl_1_bss_DAC;
    struct fn_1_3CF0_Node *entry = &table->fixed[arg0];

    entry->unk_18 = arg1;
    return (uintptr_t)entry;
}

struct fn_1_4030_lbl_1_bss_DA8 {
    u32 unk_0;
};

u32 fn_1_4030(u32 arg0) {
    u32 *v0;
    u32 v1;
    u32 v2;
    v0 = *(u32 **)((*(struct fn_1_4030_lbl_1_bss_DA8 *)&lbl_1_bss_DA8).unk_0 + 8);
    v1 = *v0;
    v2 = arg0;
    if (v1 == 0) {
    v2 = 0;
    return v2;
    }
    *v0 = v2;
    v2 = v1;
    return v2;
}

typedef struct Fn1_4060Base {
    u8 pad_00[0x8];
    u32 *slot_08;
} Fn1_4060Base;

uintptr_t fn_1_4060(void) {
    Fn1_4060Base *base;
    u32 *slot;

    base = (Fn1_4060Base *)lbl_1_bss_DA8;
    slot = base->slot_08;
    *slot = 0;
    return (uintptr_t)slot;
}

struct fn_1_407C_lbl_1_bss_DAC {
    s32 unk_0;
};
struct fn_1_407C_lbl_1_bss_DA8 {
    u32 unk_0;
};

typedef struct Fn1407CTask {
    TaskCallback cb;
    void *arg;
    struct Fn1407CTask *next;
    u8 pad_0C[0x8];
    s32 mask_14;
    u8 pad_18[0x4];
    s32 time_1C;
} Fn1407CTask;

typedef struct Fn1407CList {
    u8 pad_00[0x8];
    Fn1407CTask *head;
} Fn1407CList;

typedef struct Fn1407CMgr {
    u8 pad_00[0x8];
    Fn1407CTask *cur_08;
    u8 pad_0C[0x4];
    s32 skip_mask_10;
    s32 flag_mask_14;
    Fn1407CList *lists_18[0x20];
} Fn1407CMgr;

void fn_1_407C(void) {
    uintptr_t var_r31;
    Fn1407CMgr *temp_r30;
    s32 temp_r29;
    u8 temp_r28;
    s32 var_r27;
    Fn1407CTask *var_r24;
    TaskCallback temp_r23;

    var_r27 = 0;
    temp_r30 = (Fn1407CMgr *)(*(struct fn_1_407C_lbl_1_bss_DAC *)&lbl_1_bss_DAC).unk_0;
    var_r31 = (uintptr_t)temp_r30;
    temp_r29 = temp_r30->skip_mask_10;
    temp_r28 = temp_r30->flag_mask_14;
    do {
        if (!(temp_r29 & (1 << var_r27))) {
            var_r24 = ((Fn1407CMgr *)var_r31)->lists_18[0]->head;
            while (var_r24 != NULL) {
                temp_r23 = var_r24->cb;
                temp_r30->cur_08 = var_r24;
                (*(struct fn_1_407C_lbl_1_bss_DAC *)&lbl_1_bss_DAC).unk_0 = (s32)temp_r30;
                (*(struct fn_1_407C_lbl_1_bss_DA8 *)&lbl_1_bss_DA8).unk_0 = (u32)temp_r30;
                if (((temp_r28 == 0) || ((u8)(temp_r28 & var_r24->mask_14) != 0)) && (temp_r23 != NULL)) {
                    timer_slot_start(5U);
                    temp_r23(var_r24->arg);
                    var_r24->time_1C = var_r24->time_1C + timer_slot_elapsed_us(5);
                }
                (*(struct fn_1_407C_lbl_1_bss_DAC *)&lbl_1_bss_DAC).unk_0 = (s32)temp_r30;
                (*(struct fn_1_407C_lbl_1_bss_DA8 *)&lbl_1_bss_DA8).unk_0 = (u32)temp_r30;
                if (temp_r30->cur_08 == var_r24) {
                    var_r24 = var_r24->next;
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
    temp_r30->cur_08 = NULL;
    (*(struct fn_1_407C_lbl_1_bss_DAC *)&lbl_1_bss_DAC).unk_0 = (s32)temp_r30;
    (*(struct fn_1_407C_lbl_1_bss_DA8 *)&lbl_1_bss_DA8).unk_0 = 0;
}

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
    u8 pad_0c[0xC];
    List *list_18;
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
            node = entry->list_18->head;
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

// Store the value in the shared state object's field.
void fn_1_4310(u32 arg0) {
    ((struct fn_1_3CF0_Mgr *)lbl_1_bss_DAC)->unk_10 = arg0;
}

// Store the current value in the shared state block.
void fn_1_4324(u32 arg0) {
    ((struct fn_1_3CF0_Mgr *)lbl_1_bss_DAC)->unk_14 = arg0;
}

struct fn_1_4338_target {
    u8 unk_0[20];
    u32 unk_14;
};

struct fn_1_4338_root {
    struct fn_1_4338_target *unk_0;
};

// Return the value stored in the pointed-to object's field at offset 0x14.
u32 fn_1_4338(void) {
    return ((struct fn_1_4338_root *)&lbl_1_bss_DAC)->unk_0->unk_14;
}

// fn_1_434C returns the current main-rel state value.
void *fn_1_434C(void) {
    return lbl_1_bss_DAC;
}

void *fn_1_435C(void *manager) {
    void *old = lbl_1_bss_DAC;
    lbl_1_bss_DAC = manager;
    return old;
}

// fn_1_4370: empty in retail (single blr).
void fn_1_4370(void) {
}

void fn_1_4374(fn_1_4374_Node **list, fn_1_4374_Node *node) {
    fn_1_4374_Node *prev;
    fn_1_4374_Node *next;

    next = node->next;
    prev = node->prev;
    prev->next = next;
    if (next != 0) {
        next->prev = prev;
    }
    node->next = *list;
    node->field_0 = 0;
    *list = node;
}

typedef struct ListNode ListNode;

struct ListNode {
    u32 reserved;
    u32 reserved2;
    ListNode *next;
    ListNode *prev;
};

typedef struct ListManager {
    ListNode *head;
    u32 reserved;
    ListNode *current;
} ListManager;

void fn_1_43A4(void) {
    ListNode *next;
    ListNode *prev;
    ListManager *manager = (*(ListManager * *)&lbl_1_bss_DA8);
    ListNode *node = manager->current;
    ListNode *head;

    if (node == 0) {
        return;
    }

    next = node->next;
    prev = node->prev;
    prev->next = next;
    if (next != 0) {
        next->prev = prev;
    }

    head = manager->head;
    node->next = head;
    node->reserved = 0;
    manager->head = node;
}

// Store the incoming value in the shared startup state.
void fn_1_43E8(u32 arg0) {
    lbl_1_bss_DB0[0] = arg0;
}

// Clear the first startup word used by the main REL state.
void fn_1_43F4(void) {
    lbl_1_bss_DB0[0] = 0;
}
