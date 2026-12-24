#ifndef GAME_MAIN_REL_BACKGROUND_TABLES_H
#define GAME_MAIN_REL_BACKGROUND_TABLES_H

#include "types.h"
#include "dol/av_model_archive.h"
#include "game/course_data.h"

/* Called for each model of the background's archive whose name fits one of its rules (background_for_each_named_model).
 * Returns 0 to stop. */
typedef s32 (*NamedModelCallback)(s32 rule, AvModelEntry *entry);

/* one background's callbacks, indexed by background number (row 0 is empty) */
typedef struct {
    void (*load)(void);
    void (*init)(void);
    void (*start)(void);
    void (*update)(void);
    void (*exit)(void);
    void (*draw)(void);
    void (*noop)(void);
    NamedModelCallback register_model;
    s32 (*register_entry)(s32, CourseObject *);
} BackgroundHandlers;

#endif
