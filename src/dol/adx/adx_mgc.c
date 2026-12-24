#include "types.h"
#include "dolphin/vi.h"
#include "dolphin/os/OSInterrupt.h"
#include "dolphin/os/OSThread.h"

typedef struct ADXMThreadParams {
    s32 lock_priority;
    s32 safe_priority;
    s32 vsync_priority;
    s32 fs_priority;
    s32 main_priority;
    s32 mwidle_priority;
} ADXMThreadParams;

typedef void (*SVMCallbackFunction)(void *object);
typedef void (*AdxmIdleCallback)(u32);

typedef struct AdxmCallbackPair {
    AdxmIdleCallback function;
    u32 object;
} AdxmCallbackPair;

extern void SVM_Finish(void);
extern void SVM_Init(void);
extern void SVM_SetCbLock(SVMCallbackFunction function, void *object);
extern void SVM_SetCbUnlock(SVMCallbackFunction function, void *object);
extern void SVM_SetCbBdr(int server_id, SVMCallbackFunction function, void *object);
extern OSThread *OSGetCurrentThread(void);
extern OSPriority OSGetThreadPriority(OSThread *thread);
extern BOOL OSSetThreadPriority(OSThread *thread, OSPriority priority);
extern s32 OSResumeThread(OSThread *thread);
extern s32 OSSuspendThread(OSThread *thread);
extern BOOL OSCreateThread(OSThread *thread, void *(*func)(void *), void *param, void *stack, u32 stackSize, OSPriority priority, u16 attr);
extern void OSCancelThread(OSThread *thread);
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

/* volatile: ADXM_SetupThrd reads the pointer without using it, so that the linker keeps the string */
const char *const volatile adxm_build = "\nADXGC Ver.1.21 Build:May  9 2003 17:11:17\n";
ADXMThreadParams adxm_save_tprm = {0};
AdxmCallbackPair adxm_mwidle_callback = {0};
extern s32 adxt_vsync_cnt;

void adxm_mwidle_proc(void);
void adxm_fs_proc(void);
void adxm_vsync_proc(void);
void adxm_safe_proc(void);
void adxm_goto_mwidle_border(void *object);
void adxm_unlock(void *object);
void adxm_lock(void *object);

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
OSThread adxm_safe_thread;
OSThread adxm_fs_thread;
OSThread adxm_vsync_thread;
OSThread adxm_mwidle_thread;
OSThread *adxm_main_thread;
int adx_mgc_unused_int;
int adxm_mwidle_count;
int adxm_fs_count;
int adxm_vsync_count;
volatile int adxm_safe_count; /* counted in a loop that must not be optimized away */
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

void adxm_lock(void *object) {
    u32 interrupts;
    OSThread *value;
    u32 result;

    if (adxm_lock_count == 0) {
        interrupts = OSDisableInterrupts();
        OSDisableScheduler();
        adxm_set_prio = 1;
        value = OSGetCurrentThread();
        result = OSGetThreadPriority(value);
        OSSetThreadPriority(value, adxm_save_tprm.lock_priority);
        adxm_saved_priority = result;
        adxm_set_prio = 0;
        OSEnableScheduler();
        OSRestoreInterrupts(interrupts);
        OSResumeThread(&adxm_safe_thread);
    }
    adxm_lock_count++;
}

void adxm_unlock(void *object) {
    OSThread *value;

    adxm_lock_count--;
    if (adxm_lock_count == 0) {
        value = OSGetCurrentThread();
        OSSuspendThread(&adxm_safe_thread);
        OSSetThreadPriority(value, adxm_saved_priority);
    }
}

/* attempts to get the mwidle thread to its border */
#define ADXM_BORDER_RETRIES 200000000

void adxm_goto_mwidle_border(void *object) {
    s32 i;

    if (adxm_mwidle_end != 1) {
        adxm_goto_border_flag = 1;
        OSSetThreadPriority(&adxm_mwidle_thread, adxm_save_tprm.lock_priority);

        for (i = 0; i < ADXM_BORDER_RETRIES; i++) {
            OSResumeThread(&adxm_mwidle_thread);
            if (adxm_goto_border_flag == 0) {
                break;
            }
        }
        if (i == ADXM_BORDER_RETRIES) {
            SVM_CallErr1("1060102: Internal Error: adxm_goto_mwidle_border");
        }
        OSSetThreadPriority(&adxm_mwidle_thread, adxm_save_tprm.mwidle_priority);
    }
}

void adxm_safe_proc(void) {
    while (adxm_safe_act == 1) {
        adxm_safe_count++;
    }
    adxm_safe_end = 1;
}

void adxm_vsync_proc(void) {
    while (adxm_vsync_act == 1) {
        VIWaitForRetrace();
        adxm_vsync_count++;
        adxt_vsync_cnt++;
        SVM_ExecSvrVsync();
        if (adxm_mwidle_end == 0) {
            OSResumeThread(&adxm_mwidle_thread);
            if (adxm_mwidle_callback.function != 0) {
                adxm_mwidle_callback.function(adxm_mwidle_callback.object);
            }
        }
    }
    adxm_vsync_end = 1;
}

void adxm_fs_proc(void) {
    while (adxm_fs_act == 1) {
        VIWaitForRetrace();
        adxm_fs_count++;
        SVM_ExecSvrFs();
    }
    adxm_fs_end = 1;
}

void adxm_mwidle_proc(void) {
    while (adxm_mwidle_act == 1) {
        adxm_mwidle_count++;
        if (SVM_ExecSvrMwIdle() == 0 || adxm_goto_border_flag == 1) {
            if (adxm_goto_border_flag == 1) {
                adxm_goto_border_flag = 0;
                OSSetThreadPriority(&adxm_mwidle_thread, adxm_save_tprm.mwidle_priority);
            }
            if (adxm_mwidle_callback.function != 0) {
                adxm_mwidle_callback.function(adxm_mwidle_callback.object);
            }
            OSSuspendThread(&adxm_mwidle_thread);
        }
    }
    adxm_mwidle_end = 1;
}

void ADXM_SetCbErr(void (*callback)(void *object, const char *message), void *object) {
    SVM_SetCbErr(callback, object);
}

void ADXM_SetupThrd(ADXMThreadParams *params) {
    adxm_build;
    if (adxm_init_level == 0) {
        SVM_Init();
        SVM_SetCbLock(adxm_lock, 0);
        SVM_SetCbUnlock(adxm_unlock, 0);

        if (params == 0) {
            adxm_save_tprm.main_priority = 16;
            adxm_save_tprm.lock_priority = 1;
            adxm_save_tprm.safe_priority = 8;
            adxm_save_tprm.vsync_priority = 12;
            adxm_save_tprm.fs_priority = 14;
            adxm_save_tprm.mwidle_priority = 24;
        } else {
            adxm_save_tprm = *params;
        }

        OSCreateThread(&adxm_safe_thread, (void *(*)(void *))adxm_safe_proc, 0,
                       adxm_stack_safe + sizeof(adxm_stack_safe),
                       sizeof(adxm_stack_safe),
                       adxm_save_tprm.safe_priority, 1);
        OSCreateThread(&adxm_vsync_thread, (void *(*)(void *))adxm_vsync_proc, 0,
                       adxm_stack_vsync + sizeof(adxm_stack_vsync),
                       sizeof(adxm_stack_vsync),
                       adxm_save_tprm.vsync_priority, 1);
        OSCreateThread(&adxm_fs_thread, (void *(*)(void *))adxm_fs_proc, 0,
                       adxm_stack_fs + sizeof(adxm_stack_fs),
                       sizeof(adxm_stack_fs),
                       adxm_save_tprm.fs_priority, 1);
        OSCreateThread(&adxm_mwidle_thread, (void *(*)(void *))adxm_mwidle_proc, 0,
                       adxm_stack_mwidle + sizeof(adxm_stack_mwidle),
                       sizeof(adxm_stack_mwidle),
                       adxm_save_tprm.mwidle_priority, 1);

        adxm_main_thread = OSGetCurrentThread();
        adxm_safe_act = adxm_vsync_act = adxm_mwidle_act = adxm_fs_act = 1;
        adxm_safe_end = adxm_vsync_end = adxm_mwidle_end = adxm_fs_end = 0;
        adxm_set_prio = 0;

        OSResumeThread(&adxm_vsync_thread);
        OSResumeThread(&adxm_fs_thread);
        OSResumeThread(&adxm_mwidle_thread);
        SVM_SetCbBdr(6, adxm_goto_mwidle_border, 0);
    }
    adxm_init_level++;
}

u32 ADXM_IsSetupThrd(void) {
    return adxm_init_level != 0;
}

void ADXM_ShutdownThrd(void) {
    if (--adxm_init_level == 0) {
        adxm_mwidle_act = 0;
        OSSetThreadPriority(&adxm_mwidle_thread, 1);
        while (adxm_mwidle_end == 0) {
            OSResumeThread(&adxm_mwidle_thread);
        }
        OSCancelThread(&adxm_vsync_thread);
        OSCancelThread(&adxm_fs_thread);
        adxm_safe_act = 0;
        OSResumeThread(&adxm_safe_thread);
        while (adxm_safe_end == 0) {
            OSResumeThread(&adxm_safe_thread);
        }
        SVM_Finish();
    }
}
