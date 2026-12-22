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

extern void timer_slot_start(u32 arg0);
extern u32 timer_slot_elapsed_us(s32);
extern void fn_1_43A4(void);
extern void fn_1_4370(void *context);
extern void fn_1_4374(TaskManager *manager, TaskNode *node);

/* The strings after not_initialized belong to a listing function that retail does not keep. */
typedef struct TaskStrings {
    char separator[0x18];
    const char *separator_name;
    char no_tasks[0x28];
    char not_initialized[0x14];
    char no_set_event[0x20];
    char list_title[0x20];
    char list_func[0x14];
    char list_level[0x20];
    char list_used[0x14];
    char list_time[0x10];
} TaskStrings;

TaskStrings lbl_1_data_2B80 __attribute__((aligned(8))) = {
    " -- Level Separator --",
    lbl_1_data_2B80.separator,
    "Event: init : event number is zero.\n",
    "**not initialized**",
    "Event: Warning : no set event.\n",
    "\nEvent: regist function list\n",
    "Event: Func<%s>\n",
    " -------- Level %02d --------\n",
    " Event Used: %d/%d\n",
    "%10.10s:%5d\n",
};

void *lbl_1_bss_DA8 = 0;        /* the manager that is running its tasks */
void *lbl_1_bss_DAC;            /* the manager the functions below work on */
u32 lbl_1_bss_DB0[2] __attribute__((aligned(8)));

void fn_1_3CF0(TaskManager *buf, u32 count) {
    TaskStrings *data = &lbl_1_data_2B80;
    TaskNode *e;
    TaskManager *mgr;
    TaskNode *prev;
    TaskNode *nodes;
    u32 i;

    if (count == 0) {
        OSReport(data->no_tasks);
    }
    lbl_1_bss_DAC = buf;
    mgr = lbl_1_bss_DAC;
    buf->current = NULL;
    nodes = buf->nodes;
    if (count == 0) {
        buf->free_list = NULL;
    } else {
        buf->free_list = &nodes[32];
    }
    mgr->base = nodes;
    mgr->count = count;
    mgr->skip_mask = 0;
    mgr->flag_mask = 0;

    /* extra nodes: a doubly linked free list */
    prev = NULL;
    for (i = 32, e = &nodes[32]; i < count + 32; i++, e++) {
        e->func = NULL;
        e->on_free = NULL;
        e->arg = NULL;
        e->id = i;
        e->prev = prev;
        e->next = e + 1;
        e->mask = 0;
        e->name = data->not_initialized;
        prev = e;
    }
    nodes[count + 31].next = NULL;

    /* fixed nodes */
    for (i = 0; i < 32; i++) {
        mgr->lists[i] = &nodes[i];
        nodes[i].func = fn_1_4370;
        nodes[i].on_free = NULL;
        nodes[i].next = NULL;
        nodes[i].prev = NULL;
        nodes[i].id = i;
        nodes[i].mask = 0;
        nodes[i].name = data->separator_name;
    }
}

// Retrieves an entry from the free list and links it into the indexed list.
s32 fn_1_3F8C(const char *name, TaskCallback callback, void *context, u32 priority) {
    TaskManager *manager = lbl_1_bss_DAC;
    TaskNode *entry = manager->free_list;
    TaskNode *link;

    if (entry == 0) {
        return -1;
    }

    manager->free_list = entry->next;
    link = manager->lists[priority];
    entry->next = link->next;
    entry->prev = manager->lists[priority];
    entry->arg = context;
    entry->func = callback;
    entry->on_free = NULL;
    entry->time = 0;
    entry->name = name;
    entry->mask = lbl_1_bss_DB0[0];

    if (entry->next != 0) {
        entry->next->prev = entry;
    }

    link = manager->lists[priority];
    link->next = entry;
    return entry->id;
}

// Sets the function called when the task goes away.
TaskNode *fn_1_4010(u32 arg0, void (*on_free)(void *, u32)) {
    TaskManager *manager = lbl_1_bss_DAC;
    TaskNode *entry = &manager->base[arg0];

    entry->on_free = on_free;
    return entry;
}

// Changes the running task's function, unless the task has ended.
TaskCallback fn_1_4030(TaskCallback func) {
    TaskNode *task = ((TaskManager *)lbl_1_bss_DA8)->current;
    TaskCallback old = task->func;

    if (old == NULL) {
        return NULL;
    }
    task->func = func;
    return old;
}

// Ends the running task.
TaskNode *fn_1_4060(void) {
    TaskNode *task = ((TaskManager *)lbl_1_bss_DA8)->current;

    task->func = NULL;
    return task;
}

void fn_1_407C(void) {
    TaskManager *manager;
    s32 skip;
    u8 flags;
    s32 i;
    TaskNode *task;
    TaskCallback func;

    manager = lbl_1_bss_DAC;
    skip = manager->skip_mask;
    flags = manager->flag_mask;
    for (i = 0; i < 32; i++) {
        if (!(skip & (1 << i))) {
            task = manager->lists[i]->next;
            while (task != NULL) {
                func = task->func;
                manager->current = task;
                lbl_1_bss_DAC = manager;
                lbl_1_bss_DA8 = manager;
                if (((flags == 0) || ((u8)(flags & task->mask) != 0)) && (func != NULL)) {
                    timer_slot_start(5U);
                    func(task->arg);
                    task->time = task->time + timer_slot_elapsed_us(5);
                }
                lbl_1_bss_DAC = manager;
                lbl_1_bss_DA8 = manager;
                if (manager->current == task) {
                    task = task->next;
                    if (func == NULL) {
                        fn_1_43A4();
                    }
                } else {
                    task = NULL;
                }
            }
        }
    }
    manager->current = NULL;
    lbl_1_bss_DAC = manager;
    lbl_1_bss_DA8 = NULL;
}

void fn_1_41A8(void) {
    TaskManager *manager;
    int i;
    TaskNode *node;
    void (*on_free)(void *, u32);

    manager = lbl_1_bss_DAC;
    if (manager != 0) {
        for (i = 0; i < 32; i++) {
            node = manager->lists[i]->next;
            while (node != 0) {
                on_free = node->on_free;
                manager->current = node;
                lbl_1_bss_DAC = manager;
                lbl_1_bss_DA8 = manager;
                if (on_free != 0) {
                    on_free(node->arg, 1);
                }
                lbl_1_bss_DAC = manager;
                lbl_1_bss_DA8 = manager;
                node = node->next;
                fn_1_43A4();
            }
        }
        manager->current = 0;
        lbl_1_bss_DAC = manager;
        lbl_1_bss_DA8 = 0;
    }
}

void fn_1_426C(u32 arg0) {
    TaskManager *manager = lbl_1_bss_DAC;
    TaskNode *node = &manager->base[arg0];
    void (*on_free)(void *, u32);

    if (arg0 < 32 || node->func == NULL) {
        return;
    }

    on_free = node->on_free;
    if (on_free != NULL) {
        TaskManager *saved = lbl_1_bss_DA8;
        lbl_1_bss_DA8 = manager;
        on_free(node->arg, 1);
        lbl_1_bss_DAC = manager;
        lbl_1_bss_DA8 = saved;
    }
    fn_1_4374(manager, node);
}

// Sets the priorities that do not run.
void fn_1_4310(u32 arg0) {
    ((TaskManager *)lbl_1_bss_DAC)->skip_mask = arg0;
}

void fn_1_4324(u32 arg0) {
    ((TaskManager *)lbl_1_bss_DAC)->flag_mask = arg0;
}

u32 fn_1_4338(void) {
    return ((TaskManager *)lbl_1_bss_DAC)->flag_mask;
}

// Gives the current manager.
TaskManager *fn_1_434C(void) {
    return lbl_1_bss_DAC;
}

// Changes the current manager and gives the old one.
TaskManager *fn_1_435C(TaskManager *manager) {
    TaskManager *old = lbl_1_bss_DAC;
    lbl_1_bss_DAC = manager;
    return old;
}

// fn_1_4370: empty in retail (single blr).
void fn_1_4370(void *context) {
}

// Unlinks a task and puts it on the free list.
void fn_1_4374(TaskManager *manager, TaskNode *node) {
    TaskNode *prev;
    TaskNode *next;

    next = node->next;
    prev = node->prev;
    prev->next = next;
    if (next != 0) {
        next->prev = prev;
    }
    node->next = manager->free_list;
    node->func = NULL;
    manager->free_list = node;
}

// Likewise for the running task.
void fn_1_43A4(void) {
    TaskNode *next;
    TaskNode *prev;
    TaskManager *manager = lbl_1_bss_DA8;
    TaskNode *node = manager->current;
    TaskNode *head;

    if (node == 0) {
        return;
    }

    next = node->next;
    prev = node->prev;
    prev->next = next;
    if (next != 0) {
        next->prev = prev;
    }

    head = manager->free_list;
    node->next = head;
    node->func = NULL;
    manager->free_list = node;
}

// Store the incoming value in the shared startup state.
void fn_1_43E8(u32 arg0) {
    lbl_1_bss_DB0[0] = arg0;
}

// Clear the first startup word used by the main REL state.
void fn_1_43F4(void) {
    lbl_1_bss_DB0[0] = 0;
}
