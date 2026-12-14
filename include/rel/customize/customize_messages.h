#ifndef REL_CUSTOMIZE_MESSAGES_H
#define REL_CUSTOMIZE_MESSAGES_H

#include "types.h"
#include "version.h"

typedef struct {
    char *text[6];
} CustomizeMessage;

extern CustomizeMessage lbl_3_data_4648[VERSION_SELECT(55, 55, 51)];

char *fn_3_2B750(s16 message, s16 language);

#endif
