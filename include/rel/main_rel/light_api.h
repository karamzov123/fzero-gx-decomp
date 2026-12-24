#ifndef REL_MAIN_REL_LIGHT_API_H
#define REL_MAIN_REL_LIGHT_API_H

#include "types.h"

/* rel/main_rel/light.c */
u32 light_calc_buf_size(u16 maxLights, u16 maxSpecs, u16 maxSets);
void light_init_buf(u8 *buf);
void LightMain(void *context);
u32 light_set_mask(s32 mask);
u16 light_get_cur_set(void);
void light_apply_set(u16 index);

#endif
