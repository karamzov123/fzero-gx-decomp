#include "types.h"
#include "dolphin/vi.h"
#include "dolphin/os/OSInterrupt.h"
#include "dolphin/os/OSThread.h"

typedef struct ADXMThreadParams {
    s32 lock_priority;
    s32 safe_priority;
    s32 vsync_priority;
    s32 fs_priority;
    s32 unread_word;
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
    s32 goto_border_flag;                   /* 0x00C */
    s32 safe_count;                /* 0x010 */
    s32 vsync_count;                /* 0x014 */
    s32 fs_count;                /* 0x018 */
    s32 mwidle_count;                  /* 0x01C */
    u32 pad_20;                  /* 0x020 */
    OSThread mwidle_thread;          /* 0x028 (size 0x318 -> 0x340) */
    OSThread vsync_thread;         /* 0x340 (size 0x318 -> 0x658) */
    OSThread fs_thread;         /* 0x658 (size 0x318 -> 0x970) */
    OSThread safe_thread;         /* 0x970 (size 0x318 -> 0xC88) */
    u32 saved_priority;                 /* 0xC88 */
    u32 set_prio;                 /* 0xC8C */
    s32 fs_end;               /* 0xC90 */
    s32 fs_act;               /* 0xC94 */
    s32 vsync_end;               /* 0xC98 */
    s32 vsync_act;               /* 0xC9C */
    s32 mwidle_end;               /* 0xCA0 */
    s32 mwidle_act;               /* 0xCA4 */
    s32 safe_end;               /* 0xCA8 */
    s32 safe_act;               /* 0xCAC */
} AdxmState;

typedef struct AdxmCallbackPair {
    AdxmIdleCallback function;
    u32 object;
} AdxmCallbackPair;

extern void SVM_Finish(void);
#ifdef __MWERKS__
extern void SVM_Init(const char *build);
#else
extern void SVM_Init(void);
#define SVM_Init(build) ((void)(build), (SVM_Init)())
#endif
extern void SVM_SetCbLock(SVMCallbackFunction function, void *object);
extern void SVM_SetCbUnlock(SVMCallbackFunction function, void *object);
extern void SVM_SetCbBdr(int server_id, SVMCallbackFunction function, void *object);
extern ADXMThread *OSGetCurrentThread(void);
extern OSPriority OSGetThreadPriority(OSThread *thread);
extern BOOL OSSetThreadPriority(OSThread *thread, OSPriority priority);
extern s32 OSResumeThread(void *thread);
extern s32 OSSuspendThread(void *thread);
extern BOOL OSCreateThread(void *thread, void *(*func)(void *), void *param, void *stack, u32 stackSize, s32 priority, u16 attr);
extern void OSCancelThread(void *thread);
extern void SVM_SetCbErr(void (*)(void *, const char *), void *);
extern s32 SVM_ExecSvrMwIdle(void);
extern void SVM_ExecSvrFs(void);
extern void SVM_ExecSvrVsync(void);
extern void SVM_CallErr1(const char *message);
extern void OSDisableScheduler(void);
extern void OSEnableScheduler(void);
extern void SVM_Unlock(void);
extern void SVM_Lock(void);
extern u32 SVM_ExecSvrMain(void);

const char *const adxm_build = "\nADXGC Ver.1.21 Build:May  9 2003 17:11:17\n";
ADXMThreadParams adxm_save_tprm = {0};
AdxmCallbackPair adxm_mwidle_callback = {0};
extern s32 adxt_vsync_cnt;

void adxm_mwidle_proc(void);
void adxm_fs_proc(void);
void adxm_vsync_proc(void);
void adxm_safe_proc(void);
void adxm_goto_mwidle_border(void);
void adxm_unlock(void);
void adxm_lock(void);

/* GC/1.3.2 under -inline deferred lays these out in reverse definition order, as in adx_fini.c */
unsigned char adxm_stack_safe[0x1000];
unsigned char adxm_stack_vsync[0x2000];
unsigned char adxm_stack_fs[0x2000];
unsigned char adxm_stack_mwidle[0x2000];
volatile int adxm_safe_act; /* shared with async ADX server threads */
volatile int adxm_safe_end; /* shared with async ADX server threads */
volatile int adxm_mwidle_act; /* shared with async ADX server threads */
volatile int adxm_mwidle_end; /* shared with async ADX server threads */
volatile int adxm_vsync_act; /* shared with async ADX server threads */
volatile int adxm_vsync_end; /* shared with async ADX server threads */
volatile int adxm_fs_act; /* shared with async ADX server threads */
/* Shared with the ADX server threads, which run asynchronously. */
volatile int adxm_fs_end; /* shared with async ADX server threads */
int adxm_set_prio;
int adxm_saved_priority;
ADXMThread adxm_safe_thread;
ADXMThread adxm_fs_thread;
ADXMThread adxm_vsync_thread;
ADXMThread adxm_mwidle_thread;
ADXMThread *adxm_main_thread;
int adx_mgc_unused_int;
int adxm_mwidle_count;
int adxm_fs_count;
int adxm_vsync_count;
int adxm_safe_count;
int adxm_goto_border_flag;
/* Shared with the ADX server threads, which run asynchronously. */
volatile int adxm_lock_count;
int adxm_init_level;
void (*adxm_err_func)(void);


void ADXM_WaitVsync(void) {
    VIWaitForRetrace();
}

void ADXM_ExecMain(void) {
    SVM_ExecSvrMain();
}

void ADXM_Lock(void) {
    SVM_Lock();
}

void ADXM_Unlock(void) {
    SVM_Unlock();
}

void adxm_lock(void) {
    u32 interrupts;
    OSThread *value;
    u32 result;

    if (adxm_lock_count == 0) {
        interrupts = OSDisableInterrupts();
        OSDisableScheduler();
        adxm_set_prio = 1;
        value = (OSThread *)OSGetCurrentThread();
        result = OSGetThreadPriority(value);
        OSSetThreadPriority(value, adxm_save_tprm.lock_priority);
        adxm_saved_priority = result;
        adxm_set_prio = 0;
        OSEnableScheduler();
        OSRestoreInterrupts(interrupts);
        OSResumeThread((OSThread *)&adxm_safe_thread);
    }
    adxm_lock_count++;
}

void adxm_unlock(void) {
    OSThread *value;

    adxm_lock_count--;
    if (adxm_lock_count == 0) {
        value = (OSThread *)OSGetCurrentThread();
        OSSuspendThread((OSThread *)&adxm_safe_thread);
        OSSetThreadPriority(value, adxm_saved_priority);
    }
}

void adxm_goto_mwidle_border(void) {
    s32 i;
    s32 limit;

    if (adxm_mwidle_end != 1) {
        adxm_goto_border_flag = 1;
        OSSetThreadPriority((OSThread *)&adxm_mwidle_thread, adxm_save_tprm.lock_priority);

        i = 0;
        limit = (s32)0x0bebc200;
        while (i < limit) {
            OSResumeThread((OSThread *)&adxm_mwidle_thread);
            if (adxm_goto_border_flag == 0) {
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

void adxm_safe_proc(void) {
    AdxmState *state = (AdxmState *)&adxm_err_func;

    while (state->safe_act == 1) {
        state->safe_count += 1;
    }
    state->safe_end = 1;
}

void adxm_vsync_proc(void) {
    while (adxm_vsync_act == 1) {
        VIWaitForRetrace();
        adxm_vsync_count += 1;
        adxt_vsync_cnt += 1;
        SVM_ExecSvrVsync();
        if (adxm_mwidle_end == 0) {
            OSResumeThread((OSThread *)&adxm_mwidle_thread);
            if (adxm_mwidle_callback.function != 0) {
                adxm_mwidle_callback.function(adxm_mwidle_callback.object);
            }
        }
    }
    adxm_vsync_end = 1;
}

void adxm_fs_proc(void) {
    AdxmState *state = (AdxmState *)&adxm_err_func;

    while (state->fs_act == 1) {
        VIWaitForRetrace();
        state->fs_count += 1;
        SVM_ExecSvrFs();
    }
    state->fs_end = 1;
}

void adxm_mwidle_proc(void) {
    while (adxm_mwidle_act == 1) {
        adxm_mwidle_count += 1;
        if (SVM_ExecSvrMwIdle() == 0 || adxm_goto_border_flag == 1) {
            if (adxm_goto_border_flag == 1) {
                adxm_goto_border_flag = 0;
                OSSetThreadPriority((OSThread *)&adxm_mwidle_thread, adxm_save_tprm.mwidle_priority);
            }
            if (adxm_mwidle_callback.function != 0) {
                adxm_mwidle_callback.function(adxm_mwidle_callback.object);
            }
            OSSuspendThread((OSThread *)&adxm_mwidle_thread);
        }
    }
    adxm_mwidle_end = 1;
}

void ADXM_SetCbErr(void (*callback)(void *object, const char *message), void *object) {
    SVM_SetCbErr(callback, object);
}

void ADXM_SetupThrd(ADXMThreadParams *params) {
    const char *build = adxm_build;

    if (adxm_init_level == 0) {
        SVM_Init(build);
        SVM_SetCbLock((SVMCallbackFunction)adxm_lock, 0);
        SVM_SetCbUnlock((SVMCallbackFunction)adxm_unlock, 0);

        if (params == 0) {
            adxm_save_tprm.unread_word = 16;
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

        adxm_main_thread = OSGetCurrentThread();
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

u32 ADXM_IsSetupThrd(void) {
    return (u32)(((-adxm_init_level) | adxm_init_level)) >> 31;
}

void ADXM_ShutdownThrd(void) {
    AdxmState *state = (AdxmState *)&adxm_err_func;

    if (--state->init_level == 0) {
        state->mwidle_act = 0;
        OSSetThreadPriority(&state->mwidle_thread, 1);
        while (state->mwidle_end == 0) {
            OSResumeThread(&state->mwidle_thread);
        }
        OSCancelThread(&state->vsync_thread);
        OSCancelThread(&state->fs_thread);
        state->safe_act = 0;
        OSResumeThread(&state->safe_thread);
        while (state->safe_end == 0) {
            OSResumeThread(&state->safe_thread);
        }
        SVM_Finish();
    }
}
