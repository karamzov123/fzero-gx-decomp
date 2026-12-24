#ifndef REL_MAIN_REL_BG_TOW_API_H
#define REL_MAIN_REL_BG_TOW_API_H

#include "types.h"
#include "dol/av_model_archive.h"
#include "game/course_data.h"

/* rel/main_rel/bg_tow.c */
void bg_tow_load(void);
void bg_tow_init(void);
void bg_tow_start(void);
void bg_tow_update(void);
void bg_tow_exit(void);
void bg_tow_draw(void);
void bg_tow_noop(void);
s32 bg_tow_register_model(s32 kind, AvModelEntry *entry);
s32 bg_tow_register_entry(s32 kind, CourseObject *obj);

#endif
