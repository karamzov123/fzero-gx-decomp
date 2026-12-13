#include "types.h"

typedef struct MkVaListState {
    signed char gpr;
    signed char fpr;
    unsigned short reserved;
    char *input_arg_area;
    char *reg_save_area;
} __va_list[1];

int fn_8008077C(char *output, const char *format, __va_list args);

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
volatile int lbl_8018FEB0 = 0;
// Hardware or OS state can change asynchronously.
volatile int lbl_8018FEB4 = 0;
// Hardware or OS state can change asynchronously.
volatile int lbl_8018FEB8 = 0;
char lbl_8018FEBC[16];
struct SVMCallback lbl_8018FECC;
struct SVMCallback lbl_8018FED4;
int (*lbl_8018FEDC)(int *value);
char lbl_8018FEE0[128];
struct SVMErrorCallback lbl_8018FF60;
struct SVMCallback lbl_8018FF68;
struct SVMCallback lbl_8018FF70;
struct SVMCallback lbl_8018FF78[8];
struct SVMServerCallback lbl_8018FFB8[8][6];
int lbl_80190138[8];
int lbl_80190158[8];

const char *const lbl_80092380 = "\nSVM/GC Ver.1.51 Build:May  9 2003 17:10:11\n";
static const char lbl_80092384[] = "2103102:SVM:svm_unlock:lock type miss match.(type org=%d, type now=%d)";
static const char lbl_800923CC[] = "1071301:SVM_ExecSvrFuncId:illegal id";
static const char lbl_800923F4[] = "1071302:SVM_ExecSvrFuncId:illegal svtype";
extern void SVM_CallErr(const char *message, ...);
extern void *memset(void *destination, int value, unsigned long size);
extern char *strncpy(char *destination, const char *source, unsigned long size);
extern unsigned long strlen(const char *string);




/* svm_itoa, SVM_SetCbWaitVsync and SVM_SetCbTestAndSet as in CRI's svm.c (MK Deception decomp, CC0). Nothing in
 * this build calls them, so the link strips them; with the plain static helpers below (inlined at their callers, their
 * out-of-line copies stripped too) they are the first references that give .bss its retail order. */
static void svm_itoa(int value, char *string, int length) {
    int index;
    int digit_count;
    int copy_count;

    for (index = 0; index < (int)sizeof(lbl_8018FEBC); index++) {
        lbl_8018FEBC[index] = value % 10;
        value /= 10;
        if (value == 0) {
            lbl_8018FEBC[index] = '\0';
            break;
        }
    }
    digit_count = strlen(lbl_8018FEBC);
    copy_count = length - 1;
    if (digit_count < copy_count) {
        copy_count = digit_count;
    }
    for (index = 0; index < copy_count; index++) {
        string[index] = lbl_8018FEBC[copy_count - 1 - index];
    }
    string[index] = '\0';
}

void SVM_SetCbWaitVsync(SVMCallbackFunction pre_function, void *pre_object, SVMCallbackFunction post_function,
                        void *post_object) {
    lbl_8018FECC.function = post_function;
    lbl_8018FECC.object = post_object;
    lbl_8018FED4.function = pre_function;
    lbl_8018FED4.object = pre_object;
}

void SVM_SetCbTestAndSet(int (*function)(int *value)) {
    lbl_8018FEDC = function;
}

static void svm_call_err1(const char *message) {
    strncpy(lbl_8018FEE0, message, sizeof(lbl_8018FEE0) - 1);
    if (lbl_8018FF60.function != 0) {
        lbl_8018FF60.function(lbl_8018FF60.object, lbl_8018FEE0);
    }
}

static void svm_unlock(int type) {
    if (lbl_8018FF68.function != 0) {
        lbl_8018FEB4 = lbl_8018FEB4 - 1;
        if (lbl_8018FEB4 == 0) {
            if (lbl_8018FEB8 != type) {
                SVM_CallErr(lbl_80092384, lbl_8018FEB8, type);
            }
            lbl_8018FEB8 = 0;
        }
        lbl_8018FF68.function(lbl_8018FF68.object);
    }
}

static void svm_lock(int type) {
    if (lbl_8018FF70.function != 0) {
        lbl_8018FF70.function(lbl_8018FF70.object);
        if (lbl_8018FEB4 == 0) {
            lbl_8018FEB8 = type;
        }
        lbl_8018FEB4 = lbl_8018FEB4 + 1;
    }
}


void SVM_SetCbGotoSvrBorder(int server_type, SVMCallbackFunction function, void *object) {
    lbl_8018FF78[server_type].function = function;
    lbl_8018FF78[server_type].object = object;
}

int SVM_GetNumCbSvr(int server_type) {
    int index;
    int count = 0;

    for (index = 0; index < 6; index++) {
        if (lbl_8018FFB8[server_type][index].function != 0) {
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
    callback = lbl_8018FFB8[server_type];
    for (index = 0; index < 6; index++) {
        if (callback->function != 0) {
            lbl_80190138[server_type] = 1;
            result |= callback->function(callback->object);
            lbl_80190138[server_type] = 0;
        }
        callback++;
    }
    lbl_80190158[server_type]++;
    return result;
}


unsigned int SVM_TestAndSet(int *value) {
    unsigned int result;
    int previous;
    if (lbl_8018FEDC != 0) {
        result = lbl_8018FEDC(value);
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

    memset(lbl_80190138, 0, sizeof(lbl_80190138));
    memset(&lbl_8018FF70, 0, sizeof(lbl_8018FF70));
    memset(&lbl_8018FF68, 0, sizeof(lbl_8018FF68));
    counter = lbl_80190158;
    for (index = 0; index < 6; index++) {
        *counter++ = 0;
    }
    lbl_8018FEDC = 0;
}

void SVM_Finish(void) {
    lbl_8018FEB0--;
    if (lbl_8018FEB0 == 0) {
        svm_clear();
        memset(&lbl_8018FF60, 0, sizeof(lbl_8018FF60));
    }
}





void SVM_Init(void) {
    if (lbl_8018FEB0 == 0) {
        svm_clear();
    }
    lbl_8018FEB0++;
}




int SVM_ExecSvrMwIdle(void) { return svm_exec_svr(6); }




int SVM_ExecSvrMain(void) { return svm_exec_svr(5); }




int SVM_ExecSvrFs(void) { return svm_exec_svr(4); }




int SVM_ExecSvrVsync(void) { return svm_exec_svr(2); }

void SVM_SetCbUnlock(SVMCallbackFunction func, void *obj) {
    lbl_8018FF68.function = func;
    lbl_8018FF68.object = obj;
}

void SVM_SetCbLock(SVMCallbackFunction func, void *obj) {
    lbl_8018FF70.function = func;
    lbl_8018FF70.object = obj;
}




void SVM_SetCbErr(SVMErrorFunction function, void *object) {
    svm_lock(1);
    lbl_8018FF60.function = function;
    lbl_8018FF60.object = object;
    svm_unlock(1);
}

void SVM_GotoSvrBorder(int idx) {
    if (lbl_8018FF78[idx].function != 0) {
        lbl_8018FF78[idx].function(lbl_8018FF78[idx].object);
    }
}




void SVM_SetCbBdr(int server_id, SVMCallbackFunction function, void *object) {
    svm_lock(1);
    lbl_8018FF78[server_id].function = function;
    lbl_8018FF78[server_id].object = object;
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
    callback = &lbl_8018FFB8[server_type][id];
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
    lbl_8018FFB8[server_type][id].function = 0;
    lbl_8018FFB8[server_type][id].object = 0;
    svm_unlock(1);
}




int SVM_SetCbSvr(int server_type, SVMServerFunction function, void *object) {
    int id;
    struct SVMServerCallback *callback;

    svm_lock(1);
    callback = lbl_8018FFB8[server_type];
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
    strncpy(lbl_8018FEE0, msg, 127);
    if (lbl_8018FF60.function != 0) {
        lbl_8018FF60.function(lbl_8018FF60.object, lbl_8018FEE0);
    }
}

void SVM_CallErr(const char *message, ...) {
    __va_list arguments;
    memset(lbl_8018FEE0, 0, sizeof(lbl_8018FEE0));
    ((void)(message), __builtin_va_info(&(arguments)));
    fn_8008077C(lbl_8018FEE0, message, arguments);
    if (lbl_8018FF60.function != 0) {
        lbl_8018FF60.function(lbl_8018FF60.object, lbl_8018FEE0);
    }
    ((void)0);
}




void fn_800596D4(void) { svm_unlock(5); }




void fn_80059764(void) { svm_unlock(4); }




void fn_800597F4(void) { svm_unlock(3); }




void fn_80059884(void) { svm_unlock(2); }




void fn_80059914(void) { svm_lock(5); }




void fn_8005997C(void) { svm_lock(4); }




void fn_800599E4(void) { svm_lock(3); }




void fn_80059A4C(void) { svm_lock(2); }




void SVM_Unlock(void) { svm_unlock(1); }




void SVM_Lock(void) { svm_lock(1); }

const char lbl_800924F4[] = " ";
