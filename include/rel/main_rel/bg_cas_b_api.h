#ifndef REL_MAIN_REL_BG_CAS_B_API_H
#define REL_MAIN_REL_BG_CAS_B_API_H

#include "dol/av_callback.h"
#include "types.h"

/* rel/main_rel/bg_cas_b.c */
s32 *bg_big_get_noops_enabled_ptr(void);
void bg_big_init_waters(void **values, u8 count);
void bg_big_activate_water(u8 index);
void bg_big_deactivate_water(u8 index);
void bg_big_update_waters(void);
void bg_big_first_gated_noop(void);
void bg_big_second_gated_noop(void);

void bg_big_setup_water_tev(AvMaterialCall *state);

#endif
