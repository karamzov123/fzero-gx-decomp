#include "types.h"
#include "msl/string.h"
#include "runtime/va_list.h"

int vsprintf(char *output, const char *format, __va_list args);

typedef void (*SVMCallbackFunction)(void *object);
typedef void (*SVMErrorFunction)(void *object, const char *message);
typedef int (*SVMServerFunction)(void *object);

struct SVMServerCallback {
    SVMServerFunction function;
    void *object;
};

struct SVMCallback {
    SVMCallbackFunction function;
    void *object;
};

struct SVMErrorCallback {
    SVMErrorFunction function;
    void *object;
};

/* Zero-initialized as in CRI's svm.c, so MWCC places the three lock words first in .bss. */
// Hardware or OS state can change asynchronously.
volatile int svm_init_cnt = 0;
// Hardware or OS state can change asynchronously.
volatile int svm_lock_level = 0;
// Hardware or OS state can change asynchronously.
volatile int svm_lock_type = 0;
char svm_itoa_buffer[16];
struct SVMCallback svm_wait_vsync_post_callback;
struct SVMCallback svm_wait_vsync_pre_callback;
int (*svm_test_and_set)(int *value);
char svm_error_message[128];
struct SVMErrorCallback svm_error_callback;
struct SVMCallback svm_unlock_callback;
struct SVMCallback svm_lock_callback;
struct SVMCallback svm_border_callbacks[8];
struct SVMServerCallback svm_server_callbacks[8][6];
int svm_server_running[8];
int svm_server_exec_counts[8];

const char *const svm_build = "\nSVM/GC Ver.1.51 Build:May  9 2003 17:10:11\n";
static const char svm_str_unlock_type_mismatch[] = "2103102:SVM:svm_unlock:lock type miss match.(type org=%d, type now=%d)";
static const char svm_str_exec_svr_func_illegal_id[] = "1071301:SVM_ExecSvrFuncId:illegal id";
static const char svm_str_exec_svr_func_illegal_svtype[] = "1071302:SVM_ExecSvrFuncId:illegal svtype";
extern void SVM_CallErr(const char *message, ...);
/* svm_itoa, SVM_SetCbWaitVsync and SVM_SetCbTestAndSet as in CRI's svm.c (MK Deception decomp, CC0). Nothing in
 * this build calls them, so the link strips them; with the plain static helpers below (inlined at their callers, their
 * out-of-line copies stripped too) they are the first references that give .bss its retail order. */
static void svm_itoa(int value, char *string, int length) {
    int index;
    int digit_count;
    int copy_count;

    for (index = 0; index < (int)sizeof(svm_itoa_buffer); index++) {
        svm_itoa_buffer[index] = value % 10;
        value /= 10;
        if (value == 0) {
            svm_itoa_buffer[index] = '\0';
            break;
        }
    }
    digit_count = strlen(svm_itoa_buffer);
    copy_count = length - 1;
    if (digit_count < copy_count) {
        copy_count = digit_count;
    }
    for (index = 0; index < copy_count; index++) {
        string[index] = svm_itoa_buffer[copy_count - 1 - index];
    }
    string[index] = '\0';
}

void SVM_SetCbWaitVsync(SVMCallbackFunction pre_function, void *pre_object, SVMCallbackFunction post_function,
                        void *post_object) {
    svm_wait_vsync_post_callback.function = post_function;
    svm_wait_vsync_post_callback.object = post_object;
    svm_wait_vsync_pre_callback.function = pre_function;
    svm_wait_vsync_pre_callback.object = pre_object;
}

void SVM_SetCbTestAndSet(int (*function)(int *value)) {
    svm_test_and_set = function;
}

static void svm_call_err1(const char *message) {
    strncpy(svm_error_message, message, sizeof(svm_error_message) - 1);
    if (svm_error_callback.function != 0) {
        svm_error_callback.function(svm_error_callback.object, svm_error_message);
    }
}

static void svm_unlock(int type) {
    if (svm_unlock_callback.function != 0) {
        svm_lock_level = svm_lock_level - 1;
        if (svm_lock_level == 0) {
            if (svm_lock_type != type) {
                SVM_CallErr(svm_str_unlock_type_mismatch, svm_lock_type, type);
            }
            svm_lock_type = 0;
        }
        svm_unlock_callback.function(svm_unlock_callback.object);
    }
}

static void svm_lock(int type) {
    if (svm_lock_callback.function != 0) {
        svm_lock_callback.function(svm_lock_callback.object);
        if (svm_lock_level == 0) {
            svm_lock_type = type;
        }
        svm_lock_level = svm_lock_level + 1;
    }
}


void SVM_SetCbGotoSvrBorder(int server_type, SVMCallbackFunction function, void *object) {
    svm_border_callbacks[server_type].function = function;
    svm_border_callbacks[server_type].object = object;
}

int SVM_GetNumCbSvr(int server_type) {
    int index;
    int count = 0;

    for (index = 0; index < 6; index++) {
        if (svm_server_callbacks[server_type][index].function != 0) {
            count++;
        }
    }
    return count;
}

static int svm_exec_svr(int server_type) {
    struct SVMServerCallback *callback;
    int index;
    int result;

    result = 0;
    callback = svm_server_callbacks[server_type];
    for (index = 0; index < 6; index++) {
        if (callback->function != 0) {
            svm_server_running[server_type] = 1;
            result |= callback->function(callback->object);
            svm_server_running[server_type] = 0;
        }
        callback++;
    }
    svm_server_exec_counts[server_type]++;
    return result;
}


unsigned int SVM_TestAndSet(int *value) {
    unsigned int result;
    int previous;
    if (svm_test_and_set != 0) {
        result = svm_test_and_set(value);
    } else {
        svm_lock(1);
        previous = *value;
        *value = 1;
        result = (unsigned int)((1 - previous) | (previous - 1)) >> 31;
        svm_unlock(1);
    }
    return result;
}



static void svm_clear(void) {
    int index;
    int *counter;

    memset(svm_server_running, 0, sizeof(svm_server_running));
    memset(&svm_lock_callback, 0, sizeof(svm_lock_callback));
    memset(&svm_unlock_callback, 0, sizeof(svm_unlock_callback));
    counter = svm_server_exec_counts;
    for (index = 0; index < 6; index++) {
        *counter++ = 0;
    }
    svm_test_and_set = 0;
}

void SVM_Finish(void) {
    svm_init_cnt--;
    if (svm_init_cnt == 0) {
        svm_clear();
        memset(&svm_error_callback, 0, sizeof(svm_error_callback));
    }
}





void SVM_Init(const char *build) {
    if (svm_init_cnt == 0) {
        svm_clear();
    }
    svm_init_cnt++;
}




int SVM_ExecSvrMwIdle(void) { return svm_exec_svr(6); }




int SVM_ExecSvrMain(void) { return svm_exec_svr(5); }




int SVM_ExecSvrFs(void) { return svm_exec_svr(4); }




int SVM_ExecSvrVsync(void) { return svm_exec_svr(2); }

void SVM_SetCbUnlock(SVMCallbackFunction func, void *obj) {
    svm_unlock_callback.function = func;
    svm_unlock_callback.object = obj;
}

void SVM_SetCbLock(SVMCallbackFunction func, void *obj) {
    svm_lock_callback.function = func;
    svm_lock_callback.object = obj;
}




void SVM_SetCbErr(SVMErrorFunction function, void *object) {
    svm_lock(1);
    svm_error_callback.function = function;
    svm_error_callback.object = object;
    svm_unlock(1);
}

void SVM_GotoSvrBorder(int server_type) {
    if (svm_border_callbacks[server_type].function != 0) {
        svm_border_callbacks[server_type].function(svm_border_callbacks[server_type].object);
    }
}




void SVM_SetCbBdr(int server_type, SVMCallbackFunction function, void *object) {
    svm_lock(1);
    svm_border_callbacks[server_type].function = function;
    svm_border_callbacks[server_type].object = object;
    svm_unlock(1);
}




void SVM_SetCbSvrId(int server_type, int id, SVMServerFunction function, void *object) {
    struct SVMServerCallback *callback;

    if (id < 0 || id >= 6) {
        svm_call_err1("1071201:SVM_SetCbSvrId:illegal id");
    }
    if (server_type < 0 || id >= 8) {
        svm_call_err1("1071202:SVM_SetCbSvrId:illegal svtype");
    }
    svm_lock(1);
    callback = &svm_server_callbacks[server_type][id];
    if (callback->function != 0) {
        svm_call_err1("2100801:SVM_SetCbSvrId:over write callback function.");
    }
    callback->function = function;
    callback->object = object;
    svm_unlock(1);
}




void SVM_DelCbSvr(int server_type, int id) {
    if (id < 0 || id >= 6) {
        svm_call_err1("1051002:SVM_DelCbSvr:illegal id");
    }
    svm_lock(1);
    svm_server_callbacks[server_type][id].function = 0;
    svm_server_callbacks[server_type][id].object = 0;
    svm_unlock(1);
}




int SVM_SetCbSvr(int server_type, SVMServerFunction function, void *object) {
    int id;
    struct SVMServerCallback *callback;

    svm_lock(1);
    callback = svm_server_callbacks[server_type];
    for (id = 0; id < 6; callback++, id++) {
        if (callback->function == 0) {
            callback->function = function;
            callback->object = object;
            break;
        }
    }
    if (id == 6) {
        svm_call_err1("1051001:SVM_SetCbSvr:too many server function");
    }
    svm_unlock(1);
    if (id == 6) {
        return -1;
    }
    return id;
}

void SVM_CallErr1(const char *msg) {
    strncpy(svm_error_message, msg, 127);
    if (svm_error_callback.function != 0) {
        svm_error_callback.function(svm_error_callback.object, svm_error_message);
    }
}

void SVM_CallErr(const char *message, ...) {
    __va_list arguments;
    memset(svm_error_message, 0, sizeof(svm_error_message));
    ((void)(message), PPC_VA_START(arguments, message));
    vsprintf(svm_error_message, message, arguments);
    PPC_VA_END(arguments);
    if (svm_error_callback.function != 0) {
        svm_error_callback.function(svm_error_callback.object, svm_error_message);
    }
    ((void)0);
}




void SVM_UnlockType5(void) { svm_unlock(5); }




void SVM_UnlockType4(void) { svm_unlock(4); }




void SVM_UnlockType3(void) { svm_unlock(3); }




void SVM_UnlockType2(void) { svm_unlock(2); }




void SVM_LockType5(void) { svm_lock(5); }




void SVM_LockType4(void) { svm_lock(4); }




void SVM_LockType3(void) { svm_lock(3); }




void SVM_LockType2(void) { svm_lock(2); }




void SVM_Unlock(void) { svm_unlock(1); }




void SVM_Lock(void) { svm_lock(1); }

const char svm_str_space[] = " ";
