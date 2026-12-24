#ifndef REL_MAIN_REL_SPLINE_C_API_H
#define REL_MAIN_REL_SPLINE_C_API_H

#include "types.h"

/* rel/main_rel/spline_c.c */
void CalcSingleLight(void *light);
void GameCalcLight(void *lights);
void CarCalcLight(void *lights);
s32 is_game_progress_dirty(void);
s32 sync_game_progress_save(void);
void load_game_progress_from_save(void);

#endif
