#ifndef DOL_DB_H
#define DOL_DB_H

#include "types.h"

/* dol/db/db.c */
void DBInit(void);
BOOL __DBIsExceptionMarked(u8 exception);
void DBPrintf(const char *format, ...);

#endif
