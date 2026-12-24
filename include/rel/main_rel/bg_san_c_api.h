#ifndef REL_MAIN_REL_BG_SAN_C_API_H
#define REL_MAIN_REL_BG_SAN_C_API_H

#include "types.h"
#include "dol/av_model_archive.h"
#include "game/course_data.h"

/* rel/main_rel/bg_san_c.c */
void bg_por_load(void);
void bg_por_init(void);
void bg_por_start(void);
void bg_por_update(void);
void bg_por_exit(void);
void bg_por_draw(void);
void bg_por_noop(void);
s32 bg_por_register_model(s32 kind, AvModelEntry *entry);
s32 bg_por_register_entry(s32 kind, CourseObject *source);

#endif
