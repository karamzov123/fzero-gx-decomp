#ifndef REL_MAIN_REL_TASK_TYPES_H
#define REL_MAIN_REL_TASK_TYPES_H

#include "types.h"
#include "layout_check.h"

typedef void (*TaskCallback)(void *context);

/* A task, linked into the list of its priority or into the manager's free list. */
typedef struct TaskNode {
    TaskCallback func;               /* 0x00: NULL removes the task when it is next reached */
    void *arg;                       /* 0x04 */
    struct TaskNode *next;           /* 0x08 */
    struct TaskNode *prev;           /* 0x0C */
    u32 id;                          /* 0x10: index in the manager's nodes */
    u32 mask;                        /* 0x14: tested against the manager's run_mask */
    void (*on_free)(void *, u32);    /* 0x18 */
    u32 time;                        /* 0x1C: run time in microseconds */
    const char *name;                /* 0x20 */
} TaskNode;

/* A priority in TaskManager.level_skip_mask. The race calculates its machines in 7 and 9. */
#define TASK_LEVEL(n) (1 << (n))

/* A task manager. The caller allocates TASK_MANAGER_SIZE(count) bytes for `count` tasks. */
typedef struct TaskManager {
    TaskNode *free_list;  /* 0x00 */
    TaskNode *base;       /* 0x04: nodes */
    TaskNode *current;    /* 0x08: the running task */
    u32 count;            /* 0x0C */
    u32 level_skip_mask;        /* 0x10: one bit for each priority not to run */
    u32 run_mask;        /* 0x14 */
    TaskNode *lists[32];  /* 0x18: head node of each priority */
    TaskNode nodes[32];   /* 0x98: the head nodes; the tasks follow */
} TaskManager;

#define TASK_MANAGER_SIZE(count) (sizeof(TaskManager) + ((count) + 1) * sizeof(TaskNode))

CHECK_SIZE(TaskNode, 0x24);
CHECK_SIZE(TaskManager, 0x518);

#endif
