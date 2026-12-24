#ifndef REL_MAIN_REL_BG_SAN_B_API_H
#define REL_MAIN_REL_BG_SAN_B_API_H

#include "types.h"
#include "dol/av_model_archive.h"
#include "dol/av_model.h"
#include "game/course_data.h"

/* rel/main_rel/bg_san_b.c */
void bg_big_load(void);
void bg_big_init(void);
void bg_big_start(void);
void bg_big_update(void);
void bg_big_exit(void);
void bg_big_draw(void);
void bg_big_noop(void);
s32 bg_big_register_model(s32 mode, AvModelEntry *entry);
s32 bg_big_register_entry(s32 mode, CourseObject *object);

#endif
