#include "types.h"
#include "dolphin/os/OSThread.h"

typedef struct ADXMThreadParams {
    s32 lock_priority;
    s32 safe_priority;
    s32 vsync_priority;
    s32 fs_priority;
    s32 field_10;
    s32 mwidle_priority;
} ADXMThreadParams;

typedef struct ADXMThread {
    u8 data[0x318];
} ADXMThread;

typedef void (*SVMCallbackFunction)(void *object);
typedef void (*AdxmIdleCallback)(u32);

typedef struct AdxmState {
    void (*err_func)(void);      /* 0x000 */
    s32 init_level;              /* 0x004 */
    s32 lock_count;     /* 0x008 */
    s32 unk_C;                   /* 0x00C */
    s32 count_10;                /* 0x010 */
    s32 count_14;                /* 0x014 */
    s32 count_18;                /* 0x018 */
    s32 unk_1C;                  /* 0x01C */
    u32 pad_20;                  /* 0x020 */
    OSThread thread_28;          /* 0x028 (size 0x318 -> 0x340) */
    OSThread thread_340;         /* 0x340 (size 0x318 -> 0x658) */
    OSThread thread_658;         /* 0x658 (size 0x318 -> 0x970) */
    OSThread thread_970;         /* 0x970 (size 0x318 -> 0xC88) */
    u32 unk_C88;                 /* 0xC88 */
    u32 unk_C8C;                 /* 0xC8C */
    s32 field_C90;               /* 0xC90 */
    s32 field_C94;               /* 0xC94 */
    s32 field_C98;               /* 0xC98 */
    s32 field_C9C;               /* 0xC9C */
    s32 field_CA0;               /* 0xCA0 */
    s32 field_CA4;               /* 0xCA4 */
    s32 field_CA8;               /* 0xCA8 */
    s32 field_CAC;               /* 0xCAC */
} AdxmState;

typedef struct AdxmCallbackPair {
    AdxmIdleCallback callback_0;
    u32 unk_4;
} AdxmCallbackPair;

typedef struct AdxmVsyncCounter {
    u32 unk_0;
} AdxmVsyncCounter;

extern void SVM_Finish(void);
extern void SVM_Init(const char *build);
extern void SVM_SetCbLock(SVMCallbackFunction function, void *object);
extern void SVM_SetCbUnlock(SVMCallbackFunction function, void *object);
extern void SVM_SetCbBdr(int server_id, SVMCallbackFunction function, void *object);
extern ADXMThread *fn_800102AC(void);
extern u32 OSGetThreadPriority(void);
extern u32 SVM_SetCbErr(void);
extern s32 SVM_ExecSvrMwIdle(void);
extern void SVM_ExecSvrFs(void);
extern void SVM_ExecSvrVsync(void);
extern void SVM_CallErr1(const char *message);
extern void VIWaitForRetrace(void);
extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32);
extern void OSDisableScheduler(void);
extern void OSEnableScheduler(void);
extern u32 SVM_Unlock(void);
extern u32 SVM_Lock(void);
extern u32 SVM_ExecSvrMain(void);

const char *const lbl_8009115C = "\nADXGC Ver.1.21 Build:May  9 2003 17:11:17\n";
ADXMThreadParams lbl_8012B918 = {0};
AdxmCallbackPair lbl_8012B930 = {0};
extern AdxmVsyncCounter lbl_80178CB8;

void adxm_mwidle_proc(void);
void adxm_fs_proc(void);
void adxm_vsync_proc(void);
void adxm_safe_proc(void);
void adxm_goto_mwidle_border(void);
void adxm_unlock(void);
void adxm_lock(void);

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */
void (*lbl_8017E980)(void);
int lbl_8017E984;
/* Shared with the ADX server threads, which run asynchronously. */
volatile int lbl_8017E988;
int lbl_8017E98C;
int lbl_8017E990;
int lbl_8017E994;
int lbl_8017E998;
int lbl_8017E99C;
int lbl_8017E9A0;
ADXMThread *lbl_8017E9A4;
ADXMThread lbl_8017E9A8;
ADXMThread lbl_8017ECC0;
ADXMThread lbl_8017EFD8;
ADXMThread lbl_8017F2F0;
int lbl_8017F608;
int lbl_8017F60C;
/* Shared with the ADX server threads, which run asynchronously. */
volatile int lbl_8017F610; /* shared with async ADX server threads */
volatile int lbl_8017F614; /* shared with async ADX server threads */
volatile int lbl_8017F618; /* shared with async ADX server threads */
volatile int lbl_8017F61C; /* shared with async ADX server threads */
volatile int lbl_8017F620; /* shared with async ADX server threads */
volatile int lbl_8017F624; /* shared with async ADX server threads */
volatile int lbl_8017F628; /* shared with async ADX server threads */
volatile int lbl_8017F62C; /* shared with async ADX server threads */
unsigned char lbl_8017F630[0x2000];
unsigned char lbl_80181630[0x2000];
unsigned char lbl_80183630[0x2000];
unsigned char lbl_80185630[0x1000];

#define adxm_init_level lbl_8017E984
#define adxm_main_thread lbl_8017E9A4
#define adxm_mwidle_thread lbl_8017E9A8
#define adxm_vsync_thread lbl_8017ECC0
#define adxm_fs_thread lbl_8017EFD8
#define adxm_safe_thread lbl_8017F2F0
#define adxm_set_prio lbl_8017F60C
#define adxm_fs_end lbl_8017F610
#define adxm_fs_act lbl_8017F614
#define adxm_vsync_end lbl_8017F618
#define adxm_vsync_act lbl_8017F61C
#define adxm_mwidle_end lbl_8017F620
#define adxm_mwidle_act lbl_8017F624
#define adxm_safe_end lbl_8017F628
#define adxm_safe_act lbl_8017F62C
#define adxm_stack_mwidle lbl_8017F630
#define adxm_stack_fs lbl_80181630
#define adxm_stack_vsync lbl_80183630
#define adxm_stack_safe lbl_80185630
#define adxm_save_tprm lbl_8012B918

/* WARNING: compiler-diff device, not original code: this .fzgxpool primer (discarded at link) orders .bss
 * (GC/1.3.2 lays out .bss by TU-wide first reference). Without it 26 .bss objects move and 54 .text words differ.
 * Honest form: the code that first referenced them, which this TU does not have.
 */
#pragma section code_type ".fzgxpool"
static void fzgx_bss_layout(void) {
    volatile u8 s; /* fzgx-allow: S2 BSS primer ordering */
    s = *(u8 *)&lbl_8017E980;
    s = *(u8 *)&lbl_8017E984;
    s = *(u8 *)&lbl_8017E988;
    s = *(u8 *)&lbl_8017E98C;
    s = *(u8 *)&lbl_8017E990;
    s = *(u8 *)&lbl_8017E994;
    s = *(u8 *)&lbl_8017E998;
    s = *(u8 *)&lbl_8017E99C;
    s = *(u8 *)&lbl_8017E9A0;
    s = *(u8 *)&lbl_8017E9A4;
    s = *(u8 *)&lbl_8017E9A8;
    s = *(u8 *)&lbl_8017ECC0;
    s = *(u8 *)&lbl_8017EFD8;
    s = *(u8 *)&lbl_8017F2F0;
    s = *(u8 *)&lbl_8017F608;
    s = *(u8 *)&lbl_8017F60C;
    s = *(u8 *)&lbl_8017F610;
    s = *(u8 *)&lbl_8017F614;
    s = *(u8 *)&lbl_8017F618;
    s = *(u8 *)&lbl_8017F61C;
    s = *(u8 *)&lbl_8017F620;
    s = *(u8 *)&lbl_8017F624;
    s = *(u8 *)&lbl_8017F628;
    s = *(u8 *)&lbl_8017F62C;
    s = *(u8 *)&lbl_8017F630;
    s = *(u8 *)&lbl_80181630;
    s = *(u8 *)&lbl_80183630;
    s = *(u8 *)&lbl_80185630;
}
#pragma section code_type ".text"

void ADXM_ShutdownThrd(void) {
    AdxmState *state = (AdxmState *)&lbl_8017E980;

    if (--state->init_level == 0) {
        state->field_CA4 = 0;
        OSSetThreadPriority(&state->thread_28, 1);
        while (state->field_CA0 == 0) {
            OSResumeThread(&state->thread_28);
        }
        OSCancelThread(&state->thread_340);
        OSCancelThread(&state->thread_658);
        state->field_CAC = 0;
        OSResumeThread(&state->thread_970);
        while (state->field_CA8 == 0) {
            OSResumeThread(&state->thread_970);
        }
        SVM_Finish();
    }
}

u32 ADXM_IsSetupThrd(void) {
    return (u32)(((-adxm_init_level) | adxm_init_level)) >> 31;
}

void ADXM_SetupThrd(ADXMThreadParams *params) {
    const char *build = lbl_8009115C;

    if (adxm_init_level == 0) {
        SVM_Init(build);
        SVM_SetCbLock((SVMCallbackFunction)adxm_lock, 0);
        SVM_SetCbUnlock((SVMCallbackFunction)adxm_unlock, 0);

        if (params == 0) {
            adxm_save_tprm.field_10 = 16;
            adxm_save_tprm.lock_priority = 1;
            adxm_save_tprm.safe_priority = 8;
            adxm_save_tprm.vsync_priority = 12;
            adxm_save_tprm.fs_priority = 14;
            adxm_save_tprm.mwidle_priority = 24;
        } else {
            adxm_save_tprm = *params;
        }

        OSCreateThread((OSThread *)&adxm_safe_thread, (void *(*)(void *))adxm_safe_proc, 0,
                       adxm_stack_safe + sizeof(adxm_stack_safe),
                       sizeof(adxm_stack_safe),
                       adxm_save_tprm.safe_priority, 1);
        OSCreateThread((OSThread *)&adxm_vsync_thread, (void *(*)(void *))adxm_vsync_proc, 0,
                       adxm_stack_vsync + sizeof(adxm_stack_vsync),
                       sizeof(adxm_stack_vsync),
                       adxm_save_tprm.vsync_priority, 1);
        OSCreateThread((OSThread *)&adxm_fs_thread, (void *(*)(void *))adxm_fs_proc, 0,
                       adxm_stack_fs + sizeof(adxm_stack_fs),
                       sizeof(adxm_stack_fs),
                       adxm_save_tprm.fs_priority, 1);
        OSCreateThread((OSThread *)&adxm_mwidle_thread, (void *(*)(void *))adxm_mwidle_proc, 0,
                       adxm_stack_mwidle + sizeof(adxm_stack_mwidle),
                       sizeof(adxm_stack_mwidle),
                       adxm_save_tprm.mwidle_priority, 1);

        adxm_main_thread = fn_800102AC();
        adxm_fs_act = 1;
        adxm_mwidle_act = 1;
        adxm_vsync_act = 1;
        adxm_safe_act = 1;
        adxm_fs_end = 0;
        adxm_mwidle_end = 0;
        adxm_vsync_end = 0;
        adxm_safe_end = 0;
        adxm_set_prio = 0;

        OSResumeThread((OSThread *)&adxm_vsync_thread);
        OSResumeThread((OSThread *)&adxm_fs_thread);
        OSResumeThread((OSThread *)&adxm_mwidle_thread);
        SVM_SetCbBdr(6, (SVMCallbackFunction)adxm_goto_mwidle_border, 0);
    }
    adxm_init_level++;
}

void ADXM_SetCbErr(void) {
    SVM_SetCbErr();
}

void adxm_mwidle_proc(void) {
    while (adxm_mwidle_act == 1) {
        lbl_8017E99C += 1;
        if (SVM_ExecSvrMwIdle() == 0 || lbl_8017E98C == 1) {
            if (lbl_8017E98C == 1) {
                lbl_8017E98C = 0;
                OSSetThreadPriority((OSThread *)&adxm_mwidle_thread, adxm_save_tprm.mwidle_priority);
            }
            if (lbl_8012B930.callback_0 != 0) {
                lbl_8012B930.callback_0(lbl_8012B930.unk_4);
            }
            OSSuspendThread((OSThread *)&adxm_mwidle_thread);
        }
    }
    adxm_mwidle_end = 1;
}

void adxm_fs_proc(void) {
    AdxmState *state = (AdxmState *)&lbl_8017E980;

    while (state->field_C94 == 1) {
        VIWaitForRetrace();
        state->count_18 += 1;
        SVM_ExecSvrFs();
    }
    state->field_C90 = 1;
}

void adxm_vsync_proc(void) {
    while (adxm_vsync_act == 1) {
        VIWaitForRetrace();
        lbl_8017E994 += 1;
        lbl_80178CB8.unk_0 += 1;
        SVM_ExecSvrVsync();
        if (adxm_mwidle_end == 0) {
            OSResumeThread((OSThread *)&adxm_mwidle_thread);
            if (lbl_8012B930.callback_0 != 0) {
                lbl_8012B930.callback_0(lbl_8012B930.unk_4);
            }
        }
    }
    adxm_vsync_end = 1;
}

void adxm_safe_proc(void) {
    AdxmState *state = (AdxmState *)&lbl_8017E980;

    while (state->field_CAC == 1) {
        state->count_10 += 1;
    }
    state->field_CA8 = 1;
}

void adxm_goto_mwidle_border(void) {
    s32 i;
    s32 limit;

    if (adxm_mwidle_end != 1) {
        lbl_8017E98C = 1;
        OSSetThreadPriority((OSThread *)&adxm_mwidle_thread, adxm_save_tprm.lock_priority);

        i = 0;
        limit = (s32)0x0bebc200;
        while (i < limit) {
            OSResumeThread((OSThread *)&adxm_mwidle_thread);
            if (lbl_8017E98C == 0) {
                break;
            }
            i += 1;
        }
        if (i == limit) {
            SVM_CallErr1("1060102: Internal Error: adxm_goto_mwidle_border");
        }
        OSSetThreadPriority((OSThread *)&adxm_mwidle_thread, adxm_save_tprm.mwidle_priority);
    }
}

void adxm_unlock(void) {
    OSThread *value;

    lbl_8017E988--;
    if (lbl_8017E988 == 0) {
        value = (OSThread *)fn_800102AC();
        OSSuspendThread((OSThread *)&adxm_safe_thread);
        OSSetThreadPriority(value, lbl_8017F608);
    }
}

void adxm_lock(void) {
    u32 interrupts;
    OSThread *value;
    u32 result;

    if (lbl_8017E988 == 0) {
        interrupts = OSDisableInterrupts();
        OSDisableScheduler();
        adxm_set_prio = 1;
        value = (OSThread *)fn_800102AC();
        result = OSGetThreadPriority();
        OSSetThreadPriority(value, adxm_save_tprm.lock_priority);
        lbl_8017F608 = result;
        adxm_set_prio = 0;
        OSEnableScheduler();
        OSRestoreInterrupts(interrupts);
        OSResumeThread((OSThread *)&adxm_safe_thread);
    }
    lbl_8017E988++;
}

void fn_8004EBB4(void) {
    SVM_Unlock();
}

void fn_8004EBD4(void) {
    SVM_Lock();
}

void ADXM_ExecMain(void) {
    SVM_ExecSvrMain();
}

void ADXM_WaitVsync(void) {
    VIWaitForRetrace();
}
