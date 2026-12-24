#ifndef REL_MAIN_REL_BG_WIN_API_H
#define REL_MAIN_REL_BG_WIN_API_H

#include "types.h"
#include "game/course_data.h"
#include "rel/main_rel/bg_win.h"

/* rel/main_rel/bg_win.c */
s32 bg_win_gx_register_entry(s32 kind, CourseObject *entry);
void bg_win_set_string_table(BgWinStringTable *obj);
char *bg_win_translate_string(char *name);

#endif
