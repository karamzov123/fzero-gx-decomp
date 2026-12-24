#ifndef REL_SEL_RECORD_API_H
#define REL_SEL_RECORD_API_H

#include "types.h"

/* rel/sel/record.c */
void record_init(void);
u8 record_update(void);
void record_exit(void);
void record_draw(void);

#endif
