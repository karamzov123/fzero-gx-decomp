#ifndef REL_MAIN_REL_BG_AUR_API_H
#define REL_MAIN_REL_BG_AUR_API_H

#include "types.h"
#include "dol/av_model_archive.h"
#include "game/course_data.h"

/* rel/main_rel/bg_aur.c */
void bg_aur_load(void);
void bg_aur_init(void);
void bg_aur_start(void);
void bg_aur_exit(void);
void bg_aur_update(void);
void bg_aur_draw(void);
void bg_aur_noop(void);
s32 bg_aur_register_model(s32 kind, AvModelEntry *entry);
s32 bg_aur_register_entry(s32 type, CourseObject *obj);

#endif
