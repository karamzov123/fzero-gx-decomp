#include "dolphin/dsp.h"
#include <types.h>
#include <dolphin/dsp.h>
#include <dolphin/os.h>
#include <dolphin/os/OSContext.h>
#include <dolphin/os/OSInterrupt.h>
#include <dolphin/types.h>
#include "dolphin/hw_regs.h"





void __DSP_exec_task(DSPTaskInfo *, DSPTaskInfo *);

void __DSP_remove_task(DSPTaskInfo *task);


void __DSP_exec_task(DSPTaskInfo *curr, DSPTaskInfo *next);

DSPTaskInfo *__DSP_curr_task;
DSPTaskInfo *__DSP_first_task;
DSPTaskInfo *__DSP_last_task;
DSPTaskInfo *dsp_cleared_task_pointer;
DSPTaskInfo *dsp_asserted_task;
BOOL dsp_asserted_task_pending;

void __DSPHandler(__OSInterrupt, OSContext *context) {
    DSPTaskInfo *unused_task;
    OSContext exceptionContext;
    u16 dsp_control;
    u32 mail;
    dsp_control = __DSPRegs[5];
    dsp_control = (u16)(dsp_control & ~0x28) | 0x80;
    __DSPRegs[5] = dsp_control;
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);
    while (!DSPCheckMailFromDSP())
        ;
    mail = DSPReadMailFromDSP();
    if ((__DSP_curr_task->flags & DSP_TASK_FLAG_CANCEL) && (mail == DSP_MAIL_YIELD)) {
        mail = DSP_MAIL_DONE;
    }
    switch (mail) {
    case DSP_MAIL_INIT:
        __DSP_curr_task->state = DSP_TASK_STATE_RUN;
        if (__DSP_curr_task->init_cb) {
            (*(__DSP_curr_task->init_cb))(__DSP_curr_task);
        }
        break;
    case DSP_MAIL_RESUME:
        __DSP_curr_task->state = DSP_TASK_STATE_RUN;
        if (__DSP_curr_task->res_cb) {
            (*(__DSP_curr_task->res_cb))(__DSP_curr_task);
        }
        break;
    case DSP_MAIL_YIELD:
        if (dsp_asserted_task_pending) {
            if (__DSP_curr_task == dsp_asserted_task) {
                DSPSendMailToDSP(DSP_MAIL_CONTINUE);
                while (DSPCheckMailToDSP()) {
                }
                dsp_asserted_task = 0;
                dsp_asserted_task_pending = 0;
                if (__DSP_curr_task->res_cb) {
                    (*(__DSP_curr_task->res_cb))(__DSP_curr_task);
                }
                break;
            } else {
                DSPSendMailToDSP(DSP_MAIL_NEXT_TASK);
                while (DSPCheckMailToDSP())
                    ;
                __DSP_exec_task(__DSP_curr_task, dsp_asserted_task);
                __DSP_curr_task->state = DSP_TASK_STATE_YIELD;
                __DSP_curr_task = dsp_asserted_task;
                dsp_asserted_task = 0;
                dsp_asserted_task_pending = 0;
                break;
            }
        }
        if (__DSP_curr_task->next == 0) {
            if (__DSP_curr_task == __DSP_first_task) {
                DSPSendMailToDSP(DSP_MAIL_CONTINUE);
                while (DSPCheckMailToDSP())
                    ;
                if (__DSP_curr_task->res_cb) {
                    (*(__DSP_curr_task->res_cb))(__DSP_curr_task);
                }
            } else {
                DSPSendMailToDSP(DSP_MAIL_NEXT_TASK);
                while (DSPCheckMailToDSP()) {
                }
                __DSP_exec_task(__DSP_curr_task, __DSP_first_task);
                __DSP_curr_task->state = DSP_TASK_STATE_YIELD;
                __DSP_curr_task = __DSP_first_task;
            }
        } else {
            DSPSendMailToDSP(DSP_MAIL_NEXT_TASK);
            while (DSPCheckMailToDSP()) {
            }
            __DSP_exec_task(__DSP_curr_task, __DSP_curr_task->next);
            __DSP_curr_task->state = DSP_TASK_STATE_YIELD;
            __DSP_curr_task = __DSP_curr_task->next;
        }
        break;
    case DSP_MAIL_DONE:
        if (dsp_asserted_task_pending) {
            if (__DSP_curr_task->done_cb) {
                (*(__DSP_curr_task->done_cb))(__DSP_curr_task);
            }
            DSPSendMailToDSP(DSP_MAIL_NEXT_TASK);
            while (DSPCheckMailToDSP())
                ;
            __DSP_exec_task(0, dsp_asserted_task);
            __DSP_remove_task(__DSP_curr_task);
            __DSP_curr_task = dsp_asserted_task;
            dsp_asserted_task = 0;
            dsp_asserted_task_pending = 0;
            break;
        }
        if (__DSP_curr_task->next == 0) {
            if (__DSP_curr_task == __DSP_first_task) {
                if (__DSP_curr_task->done_cb) {
                    (*(__DSP_curr_task->done_cb))(__DSP_curr_task);
                }
                DSPSendMailToDSP(DSP_MAIL_NO_TASK);
                while (DSPCheckMailToDSP())
                    ;
                __DSP_curr_task->state = DSP_TASK_STATE_DONE;
                __DSP_remove_task(__DSP_curr_task);
            } else {
                if (__DSP_curr_task->done_cb) {
                    (*(__DSP_curr_task->done_cb))(__DSP_curr_task);
                }
                DSPSendMailToDSP(DSP_MAIL_NEXT_TASK);
                while (DSPCheckMailToDSP())
                    ;
                __DSP_curr_task->state = DSP_TASK_STATE_DONE;
                __DSP_exec_task(0, __DSP_first_task);
                __DSP_curr_task = __DSP_first_task;
                __DSP_remove_task(__DSP_last_task);
            }
        } else {
            if (__DSP_curr_task->done_cb) {
                (*(__DSP_curr_task->done_cb))(__DSP_curr_task);
            }
            DSPSendMailToDSP(DSP_MAIL_NEXT_TASK);
            while (DSPCheckMailToDSP())
                ;
            __DSP_curr_task->state = DSP_TASK_STATE_DONE;
            __DSP_exec_task(0, __DSP_curr_task->next);
            __DSP_curr_task = __DSP_curr_task->next;
            __DSP_remove_task(__DSP_curr_task->prev);
        }
        break;
    case DSP_MAIL_REQUEST:
        if (__DSP_curr_task->req_cb) {
            (*(__DSP_curr_task->req_cb))(__DSP_curr_task);
        }
        break;
    default:
        break;
    }
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(context);
}

void __DSP_exec_task(DSPTaskInfo *task, DSPTaskInfo *next) {
    if (task != 0) {
        DSPSendMailToDSP((u32)task->dram_mmem_addr);
        while (DSPCheckMailToDSP() != 0) {
        }
        DSPSendMailToDSP(task->dram_length);
        while (DSPCheckMailToDSP() != 0) {
        }
        DSPSendMailToDSP(task->dram_addr);
        while (DSPCheckMailToDSP() != 0) {
        }
    } else {
        DSPSendMailToDSP(0);
        while (DSPCheckMailToDSP() != 0) {
        }
        DSPSendMailToDSP(0);
        while (DSPCheckMailToDSP() != 0) {
        }
        DSPSendMailToDSP(0);
        while (DSPCheckMailToDSP() != 0) {
        }
    }

    DSPSendMailToDSP((u32)next->iram_mmem_addr);
    while (DSPCheckMailToDSP() != 0) {
    }
    DSPSendMailToDSP(next->iram_length);
    while (DSPCheckMailToDSP() != 0) {
    }
    DSPSendMailToDSP(next->iram_addr);
    while (DSPCheckMailToDSP() != 0) {
    }

    if (next->state == DSP_TASK_STATE_INIT) {
        DSPSendMailToDSP(next->dsp_init_vector);
        while (DSPCheckMailToDSP() != 0) {
        }
        DSPSendMailToDSP(0);
        while (DSPCheckMailToDSP() != 0) {
        }
        DSPSendMailToDSP(0);
        while (DSPCheckMailToDSP() != 0) {
        }
        DSPSendMailToDSP(0);
        while (DSPCheckMailToDSP() != 0) {
        }
    } else {
        DSPSendMailToDSP(next->dsp_resume_vector);
        while (DSPCheckMailToDSP() != 0) {
        }
        DSPSendMailToDSP((u32)next->dram_mmem_addr);
        while (DSPCheckMailToDSP() != 0) {
        }
        DSPSendMailToDSP(next->dram_length);
        while (DSPCheckMailToDSP() != 0) {
        }
        DSPSendMailToDSP(next->dram_addr);
        while (DSPCheckMailToDSP() != 0) {
        }
    }
}

// Hardware or OS state can change asynchronously.
typedef volatile u32 vu32;

typedef s64 OSTime;







struct DSPTaskMessages {
    char booting[32];
    char iramMemoryAddress[48];
    char iramDspAddress[48];
    char iramLength[48];
    char dramMemoryAddress[48];
    char startVector[48];
    char addedTask[48];
};

struct DSPTaskMessages dsp_task_messages __attribute__((aligned(8))) = {
    "DSP is booting task: 0x%08X\n",
    "__DSP_boot_task()  : IRAM MMEM ADDR: 0x%08X\n",
    "__DSP_boot_task()  : IRAM DSP ADDR : 0x%08X\n",
    "__DSP_boot_task()  : IRAM LENGTH   : 0x%08X\n",
    "__DSP_boot_task()  : DRAM MMEM ADDR: 0x%08X\n",
    "__DSP_boot_task()  : Start Vector  : 0x%08X\n",
    "__DSP_add_task() : Added task    : 0x%08X\n",
};


void __DSP_boot_task(DSPTaskInfo *task) {
// Hardware or OS state can change asynchronously.
    volatile u32 mail;
    while (!DSPCheckMailFromDSP())
        ;
    mail = DSPReadMailFromDSP();
    DSPSendMailToDSP(0x80F30000 | 0xA001); // fzgx-allow: A1 DSP mailbox command, not an address
    while (DSPCheckMailToDSP()) {
    }
    DSPSendMailToDSP((u32)(task->iram_mmem_addr));
    while (DSPCheckMailToDSP()) {
    }
    DSPSendMailToDSP(0x80F30000 | 0xC002); // fzgx-allow: A1 DSP mailbox command, not an address
    while (DSPCheckMailToDSP()) {
    }
    DSPSendMailToDSP((u32)(task->iram_addr & 0xffff));
    while (DSPCheckMailToDSP()) {
    }
    DSPSendMailToDSP(0x80F30000 | 0xA002); // fzgx-allow: A1 DSP mailbox command, not an address
    while (DSPCheckMailToDSP()) {
    }
    DSPSendMailToDSP(task->iram_length);
    while (DSPCheckMailToDSP()) {
    }
    DSPSendMailToDSP(0x80F30000 | 0xB002); // fzgx-allow: A1 DSP mailbox command, not an address
    while (DSPCheckMailToDSP()) {
    }
    DSPSendMailToDSP(0x00000000);
    while (DSPCheckMailToDSP()) {
    }
    DSPSendMailToDSP(0x80F30000 | 0xD001); // fzgx-allow: A1 DSP mailbox command, not an address
    while (DSPCheckMailToDSP()) {
    }
    DSPSendMailToDSP((u32)(0xffff & task->dsp_init_vector));
    while (DSPCheckMailToDSP()) {
    }
    __DSP_debug_printf(dsp_task_messages.booting, task);
    __DSP_debug_printf(dsp_task_messages.iramMemoryAddress, (u32)(task->iram_mmem_addr));
    __DSP_debug_printf(dsp_task_messages.iramDspAddress, (u32)(task->iram_addr));
    __DSP_debug_printf(dsp_task_messages.iramLength, (u32)(task->iram_length));
    __DSP_debug_printf(dsp_task_messages.dramMemoryAddress, (u32)(task->dram_length));
    __DSP_debug_printf(dsp_task_messages.startVector, (u32)(task->dsp_init_vector));
}

void __DSP_insert_task(DSPTaskInfo *task) {
    DSPTaskInfo *iter;
    if (__DSP_first_task == 0) {
        __DSP_first_task = __DSP_last_task = __DSP_curr_task = task;
        task->next = task->prev = 0;
    } else {
        iter = __DSP_first_task;
        while (iter) {
            if (task->priority < iter->priority) {
                task->prev = iter->prev;
                iter->prev = task;
                task->next = iter;
                if (task->prev == 0) {
                    __DSP_first_task = task;
                } else {
                    (task->prev)->next = task;
                }
                break;
            }
            iter = iter->next;
        }
        if (iter == 0) {
            __DSP_last_task->next = task;
            task->next = 0;
            task->prev = __DSP_last_task;
            __DSP_last_task = task;
        }
    }
}

void __DSP_remove_task(DSPTaskInfo *task) {
    task->flags = 0x00000000;
    task->state = DSP_TASK_STATE_DONE;
    if (__DSP_first_task == task) {
        if (task->next) {
            __DSP_first_task = (task->next);
            task->next->prev = 0;
        } else {
            __DSP_first_task = __DSP_last_task = __DSP_curr_task = 0;
        }
    } else if (__DSP_last_task == task) {
        __DSP_last_task = (task->prev);
        task->prev->next = 0;
        __DSP_curr_task = __DSP_first_task;
    } else {
        __DSP_curr_task = task->next;
        task->prev->next = task->next;
        task->next->prev = task->prev;
    }
}

// __CARDDefaultApiCallback: empty in retail (single blr).
void __CARDDefaultApiCallback(s32 chan, s32 result) {
}
