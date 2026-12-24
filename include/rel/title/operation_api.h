#ifndef REL_TITLE_OPERATION_API_H
#define REL_TITLE_OPERATION_API_H

#include "types.h"

/* rel/title/operation.c */
void operation_init(void);
void operation_update(void);
void operation_exit(void);
void license_card_init(void);
void license_card_update(void);
void license_card_exit(void);
void OperationCardDisp(void *context);

#endif
