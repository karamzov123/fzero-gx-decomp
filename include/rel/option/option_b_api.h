#ifndef REL_OPTION_OPTION_B_API_H
#define REL_OPTION_OPTION_B_API_H

#include "types.h"

/* rel/option/option_b.c */
void option_card_files_init(void);
void option_card_files_exit(void);
u32 option_card_files_update(void);
void OptionGhostDisp(void *context);

#endif
