#include "sofdec/mwply.h"
#include "runtime/va_list.h"

/* mwsfdsvm.c (CRI MWPLY): the player's side of the SVM server manager. The library is compiled with
 * deferred inlining, so this file and its .bss are in the opposite order of the retail code. */

typedef int (*SvmServerFn)(void *object);

extern void *memset(void *destination, int value, u32 size);
extern int fn_8008077C(char *output, const char *format, __va_list arguments); /* vsprintf */
extern int SVM_TestAndSet(int *lock);                                  /* SVM_TestAndSet */
extern void SVM_Finish(void);                                      /* SVM_Finish */
extern void SVM_Init(void);                                      /* SVM_Init */
extern void SVM_GotoSvrBorder(int server_type);                           /* SVM_GotoSvrBorder */
extern void SVM_SetCbSvrId(int server_type, int id, SvmServerFn function, void *object); /* SVM_SetCbSvrId */
extern void SVM_DelCbSvr(int server_type, int id);                   /* SVM_DelCbSvr */
extern int SVM_SetCbSvr(int server_type, SvmServerFn function, void *object); /* SVM_SetCbSvr */
extern void SVM_CallErr1(const char *message);                       /* SVM_CallErr1 */
extern void fn_800596D4(void);
extern void fn_800597F4(void);
extern void fn_80059914(void);
extern void fn_800599E4(void);

static int mwg_vbin_fid;
static int mwg_vsync_fid;
static int mwg_idle_fid;
static int mwg_main_fid;
static char errstr[0x100];

/* MWSFSVM_Init */
void fn_12_34E4C(void) {
    SVM_Init();
    mwg_vbin_fid = 0;
    mwg_vsync_fid = 0;
    mwg_idle_fid = 0;
    mwg_main_fid = 0;
}

/* MWSFSVM_Finish */
void fn_12_34E2C(void) {
    SVM_Finish();
}

/* MWSFSVM_EntryIdVfunc */
void fn_12_34DE4(int id, SvmServerFn function, void *object) {
    SVM_SetCbSvrId(2, id, function, object);
    mwg_vsync_fid = id;
}

/* MWSFSVM_DeleteVfunc */
void fn_12_34DB4(void) {
    SVM_DelCbSvr(2, mwg_vsync_fid);
}

/* MWSFSVM_EntryIdleFunc */
void fn_12_34D80(SvmServerFn function, void *object) {
    mwg_idle_fid = SVM_SetCbSvr(6, function, object);
}

/* MWSFSVM_DeleteIdleFunc */
void fn_12_34D50(void) {
    SVM_DelCbSvr(6, mwg_idle_fid);
}

/* MWSFSVM_EntryMainFunc */
void fn_12_34D1C(SvmServerFn function, void *object) {
    mwg_main_fid = SVM_SetCbSvr(5, function, object);
}

/* MWSFSVM_DeleteMainFunc */
void fn_12_34CEC(void) {
    SVM_DelCbSvr(5, mwg_main_fid);
}

int fn_12_34CC8(void) {
    fn_800599E4();
    return 1;
}

void fn_12_34CA8(int state) {
    fn_800597F4();
}

int fn_12_34C84(void) {
    fn_80059914();
    return 1;
}

void fn_12_34C64(int state) {
    fn_800596D4();
}

/* MWSFSVM_TestAndSet */
int fn_12_34C44(int *lock) {
    return SVM_TestAndSet(lock);
}

void MWSFSVM_Error(const char *format, ...) {
    __va_list arguments;

    memset(errstr, 0, sizeof(errstr));
    ((void)(format), __builtin_va_info(&(arguments)));
    fn_8008077C(errstr, format, arguments);
    SVM_CallErr1(errstr);
    ((void)0);
}

/* MWSFSVM_GotoIdleBorder */
void fn_12_34B64(void) {
    SVM_GotoSvrBorder(6);
}
