#ifndef REL_MAIN_REL_TASK_MANAGER_H
#define REL_MAIN_REL_TASK_MANAGER_H

#include "rel/main_rel/task_types.h"

extern void *lbl_1_bss_DAC; /* the current manager */

/* main.rel's task scheduler (_prolog_d.c). Tasks are created in the current manager. */
void fn_1_3CF0(TaskManager *manager, u32 count);          /* set up a manager of TASK_MANAGER_SIZE(count) bytes */
s32 fn_1_3F8C(const char *name, TaskCallback callback, void *context, u32 priority); /* create a task; its id */
void fn_1_426C(u32 id);                                    /* remove a task */
void fn_1_4310(u32 mask);                                /* the priorities that do not run */
void fn_1_4324(u32 mask);
u32 fn_1_4338(void);
TaskManager *fn_1_434C(void);                              /* the current manager */
TaskManager *fn_1_435C(TaskManager *manager);              /* make `manager` current; the previous one */
void fn_1_43A4(void);
void fn_1_43E8(u32 mask);
void fn_1_43F4(void);

void fn_1_4A00(s32 enabled, u8 mode, TaskManager *manager); /* alloc.c: screen fade, run as a task of `manager` */
void fn_1_5124(TaskManager *main, TaskManager *disp);       /* camera.c: start the camera manager */

#endif
