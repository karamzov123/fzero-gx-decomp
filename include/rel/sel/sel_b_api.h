#ifndef REL_SEL_SEL_B_API_H
#define REL_SEL_SEL_B_API_H

#include "types.h"

/* rel/sel/sel_b.c */
void SelModeDisp(void *context);
void SelCourseDisp(void *context);
void SelCarMapDisp(void *context);
void SelComDisp(void *task);
void SelSinglecheckDisp(void *context);
void SelMagCardDataDisp(void *context);
void SelCautionDisp(void *context);
void SelMagCardCheckDisp(void *context);
void SelMagCardBuyDisp(void *context);
void SelMagCardSucceedDisp(void *context);
void SelMagNameInputDisp(void *context);
void SelChallengerStandbyDisp(void *context);
void SelChallengerWaitDisp(void *context);
void SelCardAllDisp(void *context);
void SelStartYourEngineDisp(void *context);
void SelRecordDisp(void *context);
void sel_hide_custom_car_models(void);
void sel_show_custom_car_models(void);

#endif
