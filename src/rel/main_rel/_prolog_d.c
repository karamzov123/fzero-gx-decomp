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
#include "rel/main_rel/heap.h"

extern void timer_slot_start(u32 timer_index);
extern u32 timer_slot_elapsed_us(s32);
extern void event_free_current_node(void);
extern void event_level_separator(void *context);
extern void event_free_node(TaskManager *manager, TaskNode *node);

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

TaskStrings event_strings __attribute__((aligned(8))) = {
    " -- Level Separator --",
    event_strings.separator,
    "Event: init : event number is zero.\n",
    "**not initialized**",
    "Event: Warning : no set event.\n",
    "\nEvent: regist function list\n",
    "Event: Func<%s>\n",
    " -------- Level %02d --------\n",
    " Event Used: %d/%d\n",
    "%10.10s:%5d\n",
};

void *event_running_manager = 0;        /* the manager that is running its tasks */
void *event_manager;            /* the manager the functions below work on */
u32 event_create_mask[2] __attribute__((aligned(8)));

void event_init(TaskManager *buf, u32 count) {
    TaskStrings *data = &event_strings;
    TaskNode *e;
    TaskManager *mgr;
    TaskNode *prev;
    TaskNode *nodes;
    u32 i;

    if (count == 0) {
        OSReport(data->no_tasks);
    }
    event_manager = buf;
    mgr = event_manager;
    buf->current = NULL;
    nodes = buf->nodes;
    if (count == 0) {
        buf->free_list = NULL;
    } else {
        buf->free_list = &nodes[32];
    }
    mgr->base = nodes;
    mgr->count = count;
    mgr->level_skip_mask = 0;
    mgr->run_mask = 0;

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
        nodes[i].func = event_level_separator;
        nodes[i].on_free = NULL;
        nodes[i].next = NULL;
        nodes[i].prev = NULL;
        nodes[i].id = i;
        nodes[i].mask = 0;
        nodes[i].name = data->separator_name;
    }
}

// Retrieves an entry from the free list and links it into the indexed list.
s32 event_set(const char *name, TaskCallback callback, void *context, u32 priority) {
    TaskManager *manager = event_manager;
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
    entry->mask = event_create_mask[0];

    if (entry->next != 0) {
        entry->next->prev = entry;
    }

    link = manager->lists[priority];
    link->next = entry;
    return entry->id;
}

// Sets the function called when the task goes away.
TaskNode *event_set_free_func(u32 id, void (*on_free)(void *, u32)) {
    TaskManager *manager = event_manager;
    TaskNode *entry = &manager->base[id];

    entry->on_free = on_free;
    return entry;
}

// Changes the running task's function, unless the task has ended.
TaskCallback event_set_current_func(TaskCallback func) {
    TaskNode *task = ((TaskManager *)event_running_manager)->current;
    TaskCallback old = task->func;

    if (old == NULL) {
        return NULL;
    }
    task->func = func;
    return old;
}

// Ends the running task.
TaskNode *event_finish_current(void) {
    TaskNode *task = ((TaskManager *)event_running_manager)->current;

    task->func = NULL;
    return task;
}

void event_exec(void) {
    TaskManager *manager;
    s32 skip;
    u8 flags;
    s32 i;
    TaskNode *task;
    TaskCallback func;

    manager = event_manager;
    skip = manager->level_skip_mask;
    flags = manager->run_mask;
    for (i = 0; i < 32; i++) {
        if (!(skip & (1 << i))) {
            task = manager->lists[i]->next;
            while (task != NULL) {
                func = task->func;
                manager->current = task;
                event_manager = manager;
                event_running_manager = manager;
                if (((flags == 0) || ((u8)(flags & task->mask) != 0)) && (func != NULL)) {
                    timer_slot_start(5U);
                    func(task->arg);
                    task->time = task->time + timer_slot_elapsed_us(5);
                }
                event_manager = manager;
                event_running_manager = manager;
                if (manager->current == task) {
                    task = task->next;
                    if (func == NULL) {
                        event_free_current_node();
                    }
                } else {
                    task = NULL;
                }
            }
        }
    }
    manager->current = NULL;
    event_manager = manager;
    event_running_manager = NULL;
}

void event_exit(void) {
    TaskManager *manager;
    int i;
    TaskNode *node;
    void (*on_free)(void *, u32);

    manager = event_manager;
    if (manager != 0) {
        for (i = 0; i < 32; i++) {
            node = manager->lists[i]->next;
            while (node != 0) {
                on_free = node->on_free;
                manager->current = node;
                event_manager = manager;
                event_running_manager = manager;
                if (on_free != 0) {
                    on_free(node->arg, 1);
                }
                event_manager = manager;
                event_running_manager = manager;
                node = node->next;
                event_free_current_node();
            }
        }
        manager->current = 0;
        event_manager = manager;
        event_running_manager = 0;
    }
}

void event_remove(u32 id) {
    TaskManager *manager = event_manager;
    TaskNode *node = &manager->base[id];
    void (*on_free)(void *, u32);

    if (id < 32 || node->func == NULL) {
        return;
    }

    on_free = node->on_free;
    if (on_free != NULL) {
        TaskManager *saved = event_running_manager;
        event_running_manager = manager;
        on_free(node->arg, 1);
        event_manager = manager;
        event_running_manager = saved;
    }
    event_free_node(manager, node);
}

// Sets the priorities that do not run.
void event_set_level_skip_mask(u32 mask) {
    ((TaskManager *)event_manager)->level_skip_mask = mask;
}

void event_set_run_mask(u32 mask) {
    ((TaskManager *)event_manager)->run_mask = mask;
}

u32 event_get_run_mask(void) {
    return ((TaskManager *)event_manager)->run_mask;
}

// Gives the current manager.
TaskManager *event_get_manager(void) {
    return event_manager;
}

// Changes the current manager and gives the old one.
TaskManager *event_set_manager(TaskManager *manager) {
    TaskManager *old = event_manager;
    event_manager = manager;
    return old;
}

// event_level_separator: empty in retail (single blr).
void event_level_separator(void *context) {
}

// Unlinks a task and puts it on the free list.
void event_free_node(TaskManager *manager, TaskNode *node) {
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
void event_free_current_node(void) {
    TaskNode *next;
    TaskNode *prev;
    TaskManager *manager = event_running_manager;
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
void event_set_create_mask(u32 mask) {
    event_create_mask[0] = mask;
}

// Clear the first startup word used by the main REL state.
void event_clear_create_mask(void) {
    event_create_mask[0] = 0;
}
