#ifndef GAME_STORY_STORY_MODE_TYPES_H
#define GAME_STORY_STORY_MODE_TYPES_H

#include "types.h"
#include "version.h"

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

/* the Japanese version has no translated texts */
#define STORY_LANGUAGES VERSION_SELECT(5, 5, 1)

/* one chapter of the story mode (0x84 bytes, .rodata 0) */
typedef struct StoryChapter {
    u8 id;
    s8 course;
    u8 unread_byte_02;
    u8 unread_byte_03;
    char *title[STORY_LANGUAGES];
    char *movie[2];
    StoryTrigger *triggers[4];
    char *course_name;
    char *mission[STORY_LANGUAGES][3];
    char *story[STORY_LANGUAGES];
} StoryChapter;

/* scenario state for the trigger functions (.bss 0x48) */
typedef struct StoryContext {
    u32 done[0x80];
    s32 timers[8];
    s32 counters[8];
    u32 flags240;
    u32 flags244;
    s16 difficulty;
    u32 unused_word;
} StoryContext;

/* one entry of the submode table: name, then the init, main and exit functions */
typedef struct StoryModeEntry {
    char name[0x20];
    void (*init)(void);
    void (*main)(void);
    void (*exit)(void);
} StoryModeEntry;

#endif
