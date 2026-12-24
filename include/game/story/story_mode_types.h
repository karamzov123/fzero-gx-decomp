#ifndef GAME_STORY_STORY_MODE_TYPES_H
#define GAME_STORY_STORY_MODE_TYPES_H

#include "types.h"

/* one entry of the submode table: name, then the init, main and exit functions */
typedef struct StoryModeEntry {
    char name[0x20];
    void (*init)(void);
    void (*main)(void);
    void (*exit)(void);
} StoryModeEntry;

#endif
