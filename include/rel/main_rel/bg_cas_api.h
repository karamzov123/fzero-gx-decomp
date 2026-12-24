#ifndef REL_MAIN_REL_BG_CAS_API_H
#define REL_MAIN_REL_BG_CAS_API_H

#include "types.h"
#include "game/course_data.h"
#include "rel/main_rel/spline.h"

/* rel/main_rel/bg_cas.c */
void bg_cas_load(void);
void bg_cas_init(void);
void bg_cas_start(void);
void bg_cas_update(void);
void bg_cas_exit(void);
void bg_cas_draw(void);
void bg_cas_noop(void);
BgCasCoinSpawner *bg_cas_get_coin_spawner(void);
int bg_cas_register_model(int rule, void **value);
int bg_cas_register_entry(int rule, CourseObject *value);

#endif
