#ifndef REL_CUSTOMIZE_EMB_MEMCARD_API_H
#define REL_CUSTOMIZE_EMB_MEMCARD_API_H

#include "types.h"

/* rel/customize/emb_memcard.c */
void emb_memcard_init_save(void);
void emb_memcard_init_load(void);
void emb_memcard_update(void);
void emb_memcard_cleanup(void);
void emb_memcard_draw(void);

#endif
