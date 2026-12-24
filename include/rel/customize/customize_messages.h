#ifndef REL_CUSTOMIZE_MESSAGES_H
#define REL_CUSTOMIZE_MESSAGES_H

#include "types.h"
#include "version.h"

typedef struct {
    char *text[6];
} CustomizeMessage;

extern CustomizeMessage customize_messages[VERSION_SELECT(55, 55, 51)];

char *customize_get_message(s16 message, s16 language);

#endif
