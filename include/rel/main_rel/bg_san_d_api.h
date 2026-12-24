#ifndef REL_MAIN_REL_BG_SAN_D_API_H
#define REL_MAIN_REL_BG_SAN_D_API_H

#include "types.h"
#include "dol/av_model_archive.h"

/* rel/main_rel/bg_san_d.c */
void bg_for_load(void);
void bg_for_init(void);
void bg_for_start(void);
void bg_for_update(void);
void bg_for_exit(void);
void bg_for_draw(void);
void bg_for_noop(void);
s32 bg_for_register_model(s32 value, AvModelEntry *entry);

#endif
