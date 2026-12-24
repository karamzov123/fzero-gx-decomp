#ifndef REL_MAIN_REL_BG_CAS_D_API_H
#define REL_MAIN_REL_BG_CAS_D_API_H

#include "types.h"
#include "game/course_data.h"

/* rel/main_rel/bg_cas_d.c */
void bg_met_load(void);
void bg_met_init(void);
void bg_met_start(void);
void bg_met_update(void);
void bg_met_exit(void);
void bg_met_draw(void);
void bg_met_noop(void);
int bg_met_register_model(int index, void **value);
s32 bg_met_register_entry(s32 rule, CourseObject *object);
void bg_mut_load(void);
void bg_mut_init(void);
void bg_mut_start(void);
void bg_mut_update(void);
void bg_mut_exit(void);
void bg_mut_draw(void);
void bg_mut_noop(void);
s32 bg_mut_register_model(u32 kind, void *model);
s32 bg_mut_register_entry(s32 rule, CourseObject *object);

#endif
