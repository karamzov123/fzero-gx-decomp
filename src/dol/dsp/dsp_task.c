#include <types.h>
#include <dolphin/dsp.h>
#include <dolphin/os.h>
#include <dolphin/os/OSContext.h>
#include <dolphin/os/OSInterrupt.h>
#include <dolphin/types.h>
#include "dolphin/hw_regs.h"

u32 DSPCheckMailToDSP(void);

u32 DSPCheckMailFromDSP(void);

u32 DSPReadMailFromDSP(void);

void DSPSendMailToDSP(u32 mail);

void __DSP_exec_task(DSPTaskInfo *, DSPTaskInfo *);

void __DSP_remove_task(DSPTaskInfo *__AXDSPTask);


void __DSP_exec_task(DSPTaskInfo *curr, DSPTaskInfo *next);

DSPTaskInfo *lbl_801A6BBC;
DSPTaskInfo *lbl_801A6BB8;
DSPTaskInfo *lbl_801A6BB4;
u32 lbl_801A6BB0;
DSPTaskInfo *lbl_801A6BAC;
BOOL lbl_801A6BA8;

void __DSPHandler(__OSInterrupt, OSContext *context) {
    DSPTaskInfo *tmp_task;
    OSContext exceptionContext;
    u16 tmp;
    u32 mail;
    tmp = __DSPRegs[5];
    tmp = (u16)(tmp & ~0x28) | 0x80;
    __DSPRegs[5] = tmp;
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);
    while (!DSPCheckMailFromDSP())
        ;
    mail = DSPReadMailFromDSP();
    if ((lbl_801A6BBC->flags & 0x00000002) && (mail == 0xDCD10002)) {
        mail = 0xDCD10003;
    }
    switch (mail) {
    case 0xDCD10000:
        lbl_801A6BBC->state = 1;
        if (lbl_801A6BBC->init_cb) {
            (*(lbl_801A6BBC->init_cb))((void *)(lbl_801A6BBC));
        }
        break;
    case 0xDCD10001:
        lbl_801A6BBC->state = 1;
        if (lbl_801A6BBC->res_cb) {
            (*(lbl_801A6BBC->res_cb))((void *)(lbl_801A6BBC));
        }
        break;
    case 0xDCD10002:
        if (lbl_801A6BA8) {
            if (lbl_801A6BBC == lbl_801A6BAC) {
                DSPSendMailToDSP(0xCDD10003);
                while (DSPCheckMailToDSP()) {
                }
                lbl_801A6BAC = 0;
                lbl_801A6BA8 = 0;
                if (lbl_801A6BBC->res_cb) {
                    (*(lbl_801A6BBC->res_cb))((void *)(lbl_801A6BBC));
                }
                break;
            } else {
                DSPSendMailToDSP(0xCDD10001);
                while (DSPCheckMailToDSP())
                    ;
                __DSP_exec_task(lbl_801A6BBC, lbl_801A6BAC);
                lbl_801A6BBC->state = 2;
                lbl_801A6BBC = lbl_801A6BAC;
                lbl_801A6BAC = 0;
                lbl_801A6BA8 = 0;
                break;
            }
        }
        if (lbl_801A6BBC->next == 0) {
            if (lbl_801A6BBC == lbl_801A6BB8) {
                DSPSendMailToDSP(0xCDD10003);
                while (DSPCheckMailToDSP())
                    ;
                if (lbl_801A6BBC->res_cb) {
                    (*(lbl_801A6BBC->res_cb))((void *)(lbl_801A6BBC));
                }
            } else {
                DSPSendMailToDSP(0xCDD10001);
                while (DSPCheckMailToDSP()) {
                }
                __DSP_exec_task(lbl_801A6BBC, lbl_801A6BB8);
                lbl_801A6BBC->state = 2;
                lbl_801A6BBC = lbl_801A6BB8;
            }
        } else {
            DSPSendMailToDSP(0xCDD10001);
            while (DSPCheckMailToDSP()) {
            }
            __DSP_exec_task(lbl_801A6BBC, lbl_801A6BBC->next);
            lbl_801A6BBC->state = 2;
            lbl_801A6BBC = lbl_801A6BBC->next;
        }
        break;
    case 0xDCD10003:
        if (lbl_801A6BA8) {
            if (lbl_801A6BBC->done_cb) {
                (*(lbl_801A6BBC->done_cb))((void *)(lbl_801A6BBC));
            }
            DSPSendMailToDSP(0xCDD10001);
            while (DSPCheckMailToDSP())
                ;
            __DSP_exec_task(0, lbl_801A6BAC);
            __DSP_remove_task(lbl_801A6BBC);
            lbl_801A6BBC = lbl_801A6BAC;
            lbl_801A6BAC = 0;
            lbl_801A6BA8 = 0;
            break;
        }
        if (lbl_801A6BBC->next == 0) {
            if (lbl_801A6BBC == lbl_801A6BB8) {
                if (lbl_801A6BBC->done_cb) {
                    (*(lbl_801A6BBC->done_cb))((void *)(lbl_801A6BBC));
                }
                DSPSendMailToDSP(0xCDD10002);
                while (DSPCheckMailToDSP())
                    ;
                lbl_801A6BBC->state = 3;
                __DSP_remove_task(lbl_801A6BBC);
            } else {
                if (lbl_801A6BBC->done_cb) {
                    (*(lbl_801A6BBC->done_cb))((void *)(lbl_801A6BBC));
                }
                DSPSendMailToDSP(0xCDD10001);
                while (DSPCheckMailToDSP())
                    ;
                lbl_801A6BBC->state = 3;
                __DSP_exec_task(0, lbl_801A6BB8);
                lbl_801A6BBC = lbl_801A6BB8;
                __DSP_remove_task(lbl_801A6BB4);
            }
        } else {
            if (lbl_801A6BBC->done_cb) {
                (*(lbl_801A6BBC->done_cb))((void *)(lbl_801A6BBC));
            }
            DSPSendMailToDSP(0xCDD10001);
            while (DSPCheckMailToDSP())
                ;
            lbl_801A6BBC->state = 3;
            __DSP_exec_task(0, lbl_801A6BBC->next);
            lbl_801A6BBC = lbl_801A6BBC->next;
            __DSP_remove_task(lbl_801A6BBC->prev);
        }
        break;
    case 0xDCD10004:
        if (lbl_801A6BBC->req_cb) {
            (*(lbl_801A6BBC->req_cb))((void *)(lbl_801A6BBC));
        }
        break;
    default:
        break;
    }
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(context);
}

void __DSP_exec_task(DSPTaskInfo *__AXDSPTask, DSPTaskInfo *next) {
    if (__AXDSPTask != 0) {
        DSPSendMailToDSP((u32)__AXDSPTask->dram_mmem_addr);
        while (DSPCheckMailToDSP() != 0) {
        }
        DSPSendMailToDSP(__AXDSPTask->dram_length);
        while (DSPCheckMailToDSP() != 0) {
        }
        DSPSendMailToDSP(__AXDSPTask->dram_addr);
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

    if (next->state == 0) {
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

typedef void (*DSPCallback)(void *__AXDSPTask);

typedef struct STRUCT_DSP_TASK_u1 {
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
    struct STRUCT_DSP_TASK_u1 *next;
    struct STRUCT_DSP_TASK_u1 *prev;
    OSTime t_context;
    OSTime t_task;
} DSPTaskInfo_u1;

u32 DSPCheckMailToDSP(void);

u32 DSPCheckMailFromDSP(void);

u32 DSPReadMailFromDSP(void);

void DSPSendMailToDSP(u32 mail);

struct DSPTaskMessages {
    char booting[32];
    char iramMemoryAddress[48];
    char iramDspAddress[48];
    char iramLength[48];
    char dramMemoryAddress[48];
    char startVector[48];
    char addedTask[48];
};

struct DSPTaskMessages lbl_8012A8C8 __attribute__((aligned(8))) = {
    "DSP is booting __AXDSPTask: 0x%08X\n",
    "__DSP_boot_task()  : IRAM MMEM ADDR: 0x%08X\n",
    "__DSP_boot_task()  : IRAM DSP ADDR : 0x%08X\n",
    "__DSP_boot_task()  : IRAM LENGTH   : 0x%08X\n",
    "__DSP_boot_task()  : DRAM MMEM ADDR: 0x%08X\n",
    "__DSP_boot_task()  : Start Vector  : 0x%08X\n",
    "__DSP_add_task() : Added __AXDSPTask    : 0x%08X\n",
};

void __DSP_debug_printf(const char *fmt, ...);

void __DSP_boot_task(DSPTaskInfo_u1 *__AXDSPTask) {
// Hardware or OS state can change asynchronously.
    volatile u32 mail;
    while (!DSPCheckMailFromDSP())
        ;
    mail = DSPReadMailFromDSP();
    DSPSendMailToDSP(0x80F30000 | 0xA001); // fzgx-allow: A1 DSP mailbox command, not an address
    while (DSPCheckMailToDSP()) {
    }
    DSPSendMailToDSP((u32)(__AXDSPTask->iram_mmem_addr));
    while (DSPCheckMailToDSP()) {
    }
    DSPSendMailToDSP(0x80F30000 | 0xC002); // fzgx-allow: A1 DSP mailbox command, not an address
    while (DSPCheckMailToDSP()) {
    }
    DSPSendMailToDSP((u32)(__AXDSPTask->iram_addr & 0xffff));
    while (DSPCheckMailToDSP()) {
    }
    DSPSendMailToDSP(0x80F30000 | 0xA002); // fzgx-allow: A1 DSP mailbox command, not an address
    while (DSPCheckMailToDSP()) {
    }
    DSPSendMailToDSP(__AXDSPTask->iram_length);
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
    DSPSendMailToDSP((u32)(0xffff & __AXDSPTask->dsp_init_vector));
    while (DSPCheckMailToDSP()) {
    }
    __DSP_debug_printf(lbl_8012A8C8.booting, __AXDSPTask);
    __DSP_debug_printf(lbl_8012A8C8.iramMemoryAddress, (u32)(__AXDSPTask->iram_mmem_addr));
    __DSP_debug_printf(lbl_8012A8C8.iramDspAddress, (u32)(__AXDSPTask->iram_addr));
    __DSP_debug_printf(lbl_8012A8C8.iramLength, (u32)(__AXDSPTask->iram_length));
    __DSP_debug_printf(lbl_8012A8C8.dramMemoryAddress, (u32)(__AXDSPTask->dram_length));
    __DSP_debug_printf(lbl_8012A8C8.startVector, (u32)(__AXDSPTask->dsp_init_vector));
}

void __DSP_insert_task(DSPTaskInfo *__AXDSPTask) {
    DSPTaskInfo *temp;
    if (lbl_801A6BB8 == 0) {
        lbl_801A6BB8 = lbl_801A6BB4 = lbl_801A6BBC = __AXDSPTask;
        __AXDSPTask->next = __AXDSPTask->prev = 0;
    } else {
        temp = lbl_801A6BB8;
        while (temp) {
            if (__AXDSPTask->priority < temp->priority) {
                __AXDSPTask->prev = temp->prev;
                temp->prev = __AXDSPTask;
                __AXDSPTask->next = temp;
                if (__AXDSPTask->prev == 0) {
                    lbl_801A6BB8 = __AXDSPTask;
                } else {
                    (__AXDSPTask->prev)->next = __AXDSPTask;
                }
                break;
            }
            temp = temp->next;
        }
        if (temp == 0) {
            lbl_801A6BB4->next = __AXDSPTask;
            __AXDSPTask->next = 0;
            __AXDSPTask->prev = lbl_801A6BB4;
            lbl_801A6BB4 = __AXDSPTask;
        }
    }
}

void __DSP_remove_task(DSPTaskInfo *__AXDSPTask) {
    __AXDSPTask->flags = 0x00000000;
    __AXDSPTask->state = 3;
    if (lbl_801A6BB8 == __AXDSPTask) {
        if (__AXDSPTask->next) {
            lbl_801A6BB8 = (__AXDSPTask->next);
            __AXDSPTask->next->prev = 0;
        } else {
            lbl_801A6BB8 = lbl_801A6BB4 = lbl_801A6BBC = 0;
        }
    } else if (lbl_801A6BB4 == __AXDSPTask) {
        lbl_801A6BB4 = (__AXDSPTask->prev);
        __AXDSPTask->prev->next = 0;
        lbl_801A6BBC = lbl_801A6BB8;
    } else {
        lbl_801A6BBC = __AXDSPTask->next;
        __AXDSPTask->prev->next = __AXDSPTask->next;
        __AXDSPTask->next->prev = __AXDSPTask->prev;
    }
}

// __CARDDefaultApiCallback: empty in retail (single blr).
void __CARDDefaultApiCallback(void) {
}
