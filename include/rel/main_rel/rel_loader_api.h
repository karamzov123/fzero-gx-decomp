#ifndef REL_MAIN_REL_REL_LOADER_API_H
#define REL_MAIN_REL_REL_LOADER_API_H

#include "types.h"

/* rel/main_rel/rel_loader.c */
void rel_loader_load(void);
void rel_loader_call_mode_main(void);
void rel_loader_call_mode_draw(void);
void rel_loader_unload(void);
void rel_loader_call_submode_init(void);
void rel_loader_call_submode_main(void);
void rel_loader_call_submode_exit(void);

#endif
