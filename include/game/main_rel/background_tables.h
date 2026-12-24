#ifndef GAME_MAIN_REL_BACKGROUND_TABLES_H
#define GAME_MAIN_REL_BACKGROUND_TABLES_H

#include "types.h"
#include "game/course_data.h"

/* one background's callbacks, indexed by background number (row 0 is empty) */
typedef struct {
    void (*load)(void);
    void (*init)(void);
    void (*start)(void);
    void (*update)(void);
    void (*exit)(void);
    void (*draw)(void);
    void (*noop)(void);
    s32 (*register_model)(u32, void *); /* name filter, see background_for_each_named_model */
    s32 (*register_entry)(s32, CourseObject *);
} BackgroundHandlers;

#endif
