#ifndef SOFDEC_UTY_TMR_H
#define SOFDEC_UTY_TMR_H

#include "types.h"

/* rel/movie_module/uty_tmr.c */
void UTY_InitTmr(s32 mode);
s64 UTY_GetTmr(void);
s64 UTY_GetTmrUnit(void);

#endif
