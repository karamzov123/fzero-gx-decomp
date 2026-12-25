#ifndef REL_MAIN_REL_TASK_MANAGER_H
#define REL_MAIN_REL_TASK_MANAGER_H

#include "rel/main_rel/task_types.h"

extern void *event_manager; /* the current manager */

/* main.rel's task scheduler (_prolog_d.c). Tasks are created in the current manager. */
void event_init(TaskManager *manager, u32 count);          /* set up a manager of TASK_MANAGER_SIZE(count) bytes */
s32 event_set(const char *name, TaskCallback callback, void *context, u32 priority); /* create a task; its id */
void event_remove(u32 id);                                    /* remove a task */
void event_set_level_skip_mask(u32 mask);                                /* the priorities that do not run */
void event_set_run_mask(u32 mask);
u32 event_get_run_mask(void);
TaskManager *event_get_manager(void);                              /* the current manager */
TaskManager *event_set_manager(TaskManager *manager);              /* make `manager` current; the previous one */
void event_free_current_node(void);
void event_set_create_mask(u32 mask);
void event_clear_create_mask(void);

#define SCREEN_FADE_OUT 0
#define SCREEN_FADE_IN 1
void fade_begin(s32 fade_in, u8 duration, TaskManager *manager); /* alloc.c: screen fade in frames, run as a task of `manager` */
void camera_manager_create(TaskManager *main, TaskManager *disp);       /* camera.c: start the camera manager */

#endif
