#ifndef GAME_MAIN_REL_BACKGROUND_NAME_RULE_H
#define GAME_MAIN_REL_BACKGROUND_NAME_RULE_H

#include "types.h"

/* Which course objects a background handler takes: how the name is compared, and the name. */
typedef struct BackgroundNameRule {
    s32 type;
    const char *name;
} BackgroundNameRule;

#endif
