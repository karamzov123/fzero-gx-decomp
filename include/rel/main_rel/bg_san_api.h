#ifndef REL_MAIN_REL_BG_SAN_API_H
#define REL_MAIN_REL_BG_SAN_API_H

#include "types.h"
#include "dol/av_model_archive.h"
#include "dol/av_model.h"
#include "game/course_data.h"
#include "game/vec3.h"

/* rel/main_rel/bg_san.c */
void bg_san_load(void);
void bg_san_init(void);
void bg_san_start(void);
void bg_san_update(void);
void bg_san_exit(void);
void bg_san_draw(void);
void bg_san_noop(void);
void bg_san_set_creature_prev_pos(Vec3 *src, s16 index);
void bg_san_get_creature_prev_pos(Vec3 *dst, s16 index);
s32 bg_san_register_model(s32 index, AvModelEntry *entry);
s32 bg_san_register_entry(s32 rule, CourseObject *object);

void bg_san_spawn_dust(Vec3 *pos, f32 scale);

#endif
