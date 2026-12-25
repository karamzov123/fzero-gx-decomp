#ifndef DOL_PERF_H
#define DOL_PERF_H

#include "dolphin/perf_event.h"
#include "types.h"

/* dol/perf/perfdraw.c */
void __PERFDrawInit(void (*callback)(void));

/* dol/perf/perf.c */
extern u32 perf_current_frame;
extern PerfFrame *perf_frames;
extern u32 perf_num_events;

#endif
