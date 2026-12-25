#ifndef GAME_MAIN_REL_BACKGROUND_NAME_RULE_H
#define GAME_MAIN_REL_BACKGROUND_NAME_RULE_H

#include "types.h"

/* BackgroundNameRule.type */
#define NAME_BEGINS_WITH 0
#define NAME_IS 1
#define NAME_ENDS_WITH 2
#define NAME_RULES_END 3

/* Which course objects a background handler takes: how the name is compared, and the name. */
typedef struct BackgroundNameRule {
    s32 type;
    const char *name;
} BackgroundNameRule;

#endif
