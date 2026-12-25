#ifndef REL_MAIN_REL__PROLOG_API_H
#define REL_MAIN_REL__PROLOG_API_H

#include "types.h"

/* rel/main_rel/_prolog.c */
void main_set_language(s32 language);
u32 main_get_frame_wait_usec(void);
u32 main_get_frame_retrace_count(void);
void error_disp_init(void);
void error_disp_main(void);
void error_disp_exit(void);
void error_disp_draw(void);

extern const u32 game_chapter_first_sub_heap_extra[10];
extern const u32 game_chapter_race_heap_extra[10];
extern u16 story_seen_chapters;
extern uintptr_t main_load_stream_buffer[2];

#endif
