#ifndef REL_MAIN_REL_RANKING_C_API_H
#define REL_MAIN_REL_RANKING_C_API_H

#include "types.h"
#include "dol/av_model_archive.h"
#include "game/course_data.h"

/* rel/main_rel/ranking_c.c */
void bg_rai_load(void);
void bg_rai_init(void);
void bg_rai_start(void);
void bg_rai_update(void);
void bg_rai_exit(void);
void bg_rai_draw(void);
void bg_rai_noop(void);
s32 bg_rai_register_model(s32 kind, AvModelEntry *entry);
s32 bg_rai_register_entry(s32 kind, CourseObject *object);

#endif
