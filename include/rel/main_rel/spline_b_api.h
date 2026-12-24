#ifndef REL_MAIN_REL_SPLINE_B_API_H
#define REL_MAIN_REL_SPLINE_B_API_H

#include "types.h"
#include "dol/av_model_archive.h"
#include "game/course_data.h"

/* rel/main_rel/spline_b.c */
void bg_fir_load(void);
void bg_fir_init(void);
void bg_fir_start(void);
void bg_fir_update(void);
void bg_fir_exit(void);
void bg_fir_draw(void);
void bg_fir_noop(void);
s32 bg_fir_register_model(s32 kind, AvModelEntry *entry);
s32 bg_fir_register_entry(s32 kind, CourseObject *object);

#endif
