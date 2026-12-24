#ifndef REL_STORY_STORY_TRIGGER_H
#define REL_STORY_STORY_TRIGGER_H

#include "types.h"

/* one scenario trigger: type 0..3 are conditions, 4 is an action, 5 ends the list */
typedef struct StoryTrigger {
    u16 type;
    u16 opcode;
    intptr_t first_operand;
    intptr_t second_operand;
    s32 third_operand;
    intptr_t fourth_operand;
    f32 float_operand;
} StoryTrigger;

#endif
