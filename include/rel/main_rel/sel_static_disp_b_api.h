#ifndef REL_MAIN_REL_SEL_STATIC_DISP_B_API_H
#define REL_MAIN_REL_SEL_STATIC_DISP_B_API_H

#include "types.h"

/* rel/main_rel/sel_static_disp_b.c */
/* list_kind */
#define RESULT_LIST_RACE 0  /* "RESULTS" */
#define RESULT_LIST_GP_TOTAL 1  /* "TOTAL RANKING" */
#define RESULT_LIST_VS_RACE 2  /* "VS RESULTS" */
#define RESULT_LIST_VS_TOTAL 3  /* "VS TOTAL RANKING" */
#define RESULT_LIST_TIME_ATTACK 4
#define RESULT_LIST_TIME_ATTACK_INPUT 5  /* the name of a new record is entered */
#define RESULT_LIST_RECORDS 6  /* the records screen of the machine selection */
#define RESULT_LIST_PRACTICE 7
#define RESULT_LIST_UNUSED_RACE 8  /* nothing draws this one and the next */
#define RESULT_LIST_UNUSED_TIMES 9
#define RESULT_LIST_TITLE_RANKING 10  /* the ranking of the title demo */
void result_draw_list(s32 list_kind, u8 *course);
void result_draw_title(s32 list_kind, u32 index);
u32 result_get_rank(s32 index);

#endif
