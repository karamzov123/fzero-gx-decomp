#ifndef REL_MAIN_REL_BG_COMMON_API_H
#define REL_MAIN_REL_BG_COMMON_API_H

#include "types.h"

/* rel/main_rel/bg_common.c */
void bg_common_init(void);
void bg_common_start(void);
void bg_common_update(void);
void bg_common_exit(void);
void bg_common_draw(void);
void starter_init(void);
void Starter(void *countdown);
void StarterDisp(void *context);
void starter_exit(void);
void bg_noise_set_level(f32 level);

extern u32 bg_common_marker_object_ids[2];

#endif
