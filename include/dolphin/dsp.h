#ifndef DOLPHIN_DSP_H
#define DOLPHIN_DSP_H

#include "dolphin/os/OSContext.h"
#include "dolphin/os/OSInterrupt.h"
#include "types.h"
#include <dolphin/os/OSTime.h>
#include "dolphin/os/OSTime.h"
#include "dolphin/types.h"

typedef void (*DSPCallback)(void *task);

/* DSPTaskInfo.state */
enum {
    DSP_TASK_STATE_INIT = 0,
    DSP_TASK_STATE_RUN = 1,
    DSP_TASK_STATE_YIELD = 2,
    DSP_TASK_STATE_DONE = 3,
};

/* DSPTaskInfo.flags */
#define DSP_TASK_FLAG_ATTACHED 0x1 /* in the list of tasks */
#define DSP_TASK_FLAG_CANCEL 0x2 /* ends at its next yield */

/* the mails between the task scheduler and the DSP */
#define DSP_MAIL_INIT 0xDCD10000 /* from the DSP: the task has started */
#define DSP_MAIL_RESUME 0xDCD10001
#define DSP_MAIL_YIELD 0xDCD10002
#define DSP_MAIL_DONE 0xDCD10003
#define DSP_MAIL_REQUEST 0xDCD10004
#define DSP_MAIL_CONTINUE 0xCDD10003 /* to the DSP: go on with the same task */
#define DSP_MAIL_NEXT_TASK 0xCDD10001 /* the addresses of another task follow */
#define DSP_MAIL_NO_TASK 0xCDD10002

typedef struct STRUCT_DSP_TASK {
    vu32 state;
    vu32 priority;
    vu32 flags;
    u16 *iram_mmem_addr;
    u32 iram_length;
    u32 iram_addr;
    u16 *dram_mmem_addr;
    u32 dram_length;
    u32 dram_addr;
    u16 dsp_init_vector;
    u16 dsp_resume_vector;
    DSPCallback init_cb;
    DSPCallback res_cb;
    DSPCallback done_cb;
    DSPCallback req_cb;
    struct STRUCT_DSP_TASK *next;
    struct STRUCT_DSP_TASK *prev;
    OSTime t_context;
    OSTime t_task;
} DSPTaskInfo;
/* dol/dsp/dsp.c */
u32 DSPCheckMailToDSP(void);
u32 DSPCheckMailFromDSP(void);
void DSPSendMailToDSP(u32 mail);
void DSPInit(void);
/* dol/dsp/dsp_debug.c */
void __DSP_debug_printf(const char *fmt, ...);
/* dol/dsp/dsp_task.c */
void __DSPHandler(__OSInterrupt, OSContext *context);
void __DSP_insert_task(DSPTaskInfo *task);
void __CARDDefaultApiCallback(s32 chan, s32 result);

/* dol/dsp/dsp.c */
DSPTaskInfo *DSPAddTask(DSPTaskInfo *task);
DSPTaskInfo *DSPAssertTask(DSPTaskInfo *task);
DSPTaskInfo *DSPCancelTask(DSPTaskInfo *task);
/* dol/dsp/dsp_task.c */
extern DSPTaskInfo *__DSP_curr_task;
extern DSPTaskInfo *__DSP_first_task;
extern DSPTaskInfo *__DSP_last_task;
extern DSPTaskInfo *dsp_cleared_task_pointer;
extern DSPTaskInfo *dsp_asserted_task;
extern BOOL dsp_asserted_task_pending;

/* dol/dsp/dsp_task.c */
void __DSP_boot_task(DSPTaskInfo *task);

/* dol/dsp/dsp.c */
u32 DSPReadMailFromDSP(void);
s32 DSPCheckInit(void);

#endif
