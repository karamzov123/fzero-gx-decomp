#include "sofdec/mwply.h"
#include "msl/string.h"
#include "runtime/va_list.h"

/* mwsfdsvm.c (CRI MWPLY): the player's side of the SVM server manager. The library is compiled with
 * deferred inlining, so this file and its .bss are in the opposite order of the retail code. */

typedef int (*SvmServerFn)(void *object);

extern int vsprintf(char *output, const char *format, __va_list arguments); /* vsprintf */
extern int SVM_TestAndSet(int *lock);                                  /* SVM_TestAndSet */
extern void SVM_Finish(void);                                      /* SVM_Finish */
extern void SVM_Init(void);                                      /* SVM_Init */
extern void SVM_GotoSvrBorder(int server_type);                           /* SVM_GotoSvrBorder */
extern void SVM_SetCbSvrId(int server_type, int id, SvmServerFn function, void *object); /* SVM_SetCbSvrId */
extern void SVM_DelCbSvr(int server_type, int id);                   /* SVM_DelCbSvr */
extern int SVM_SetCbSvr(int server_type, SvmServerFn function, void *object); /* SVM_SetCbSvr */
extern void SVM_CallErr1(const char *message);                       /* SVM_CallErr1 */
extern void SVM_UnlockType5(void);
extern void SVM_UnlockType3(void);
extern void SVM_LockType5(void);
extern void SVM_LockType3(void);

static int mwg_vbin_fid;
static int mwg_vsync_fid;
static int mwg_idle_fid;
static int mwg_main_fid;
static char errstr[0x100];

void MWSFSVM_Init(void) {
    SVM_Init();
    mwg_vbin_fid = 0;
    mwg_vsync_fid = 0;
    mwg_idle_fid = 0;
    mwg_main_fid = 0;
}

void MWSFSVM_Finish(void) {
    SVM_Finish();
}

void MWSFSVM_EntryIdVfunc(int id, SvmServerFn function, void *object) {
    SVM_SetCbSvrId(2, id, function, object);
    mwg_vsync_fid = id;
}

void MWSFSVM_DeleteVfunc(void) {
    SVM_DelCbSvr(2, mwg_vsync_fid);
}

void MWSFSVM_EntryIdleFunc(SvmServerFn function, void *object) {
    mwg_idle_fid = SVM_SetCbSvr(6, function, object);
}

void MWSFSVM_DeleteIdleFunc(void) {
    SVM_DelCbSvr(6, mwg_idle_fid);
}

void MWSFSVM_EntryMainFunc(SvmServerFn function, void *object) {
    mwg_main_fid = SVM_SetCbSvr(5, function, object);
}

void MWSFSVM_DeleteMainFunc(void) {
    SVM_DelCbSvr(5, mwg_main_fid);
}

int MWSFSVM_LockType3(void) {
    SVM_LockType3();
    return 1;
}

void MWSFSVM_UnlockType3(int state) {
    SVM_UnlockType3();
}

int MWSFSVM_LockType5(void) {
    SVM_LockType5();
    return 1;
}

void MWSFSVM_UnlockType5(int state) {
    SVM_UnlockType5();
}

int MWSFSVM_TestAndSet(int *lock) {
    return SVM_TestAndSet(lock);
}

void MWSFSVM_Error(const char *format, ...) {
    __va_list arguments;

    memset(errstr, 0, sizeof(errstr));
    ((void)(format), PPC_VA_START(arguments, format));
    vsprintf(errstr, format, arguments);
    PPC_VA_END(arguments);
    SVM_CallErr1(errstr);
    ((void)0);
}

void MWSFSVM_GotoIdleBorder(void) {
    SVM_GotoSvrBorder(6);
}
