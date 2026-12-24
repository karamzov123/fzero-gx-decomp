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

#endif
