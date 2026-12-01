#include "sofdec/mwply.h"
#include "runtime/va_list.h"

/* mwsfdsvm.c (CRI MWPLY): the player's side of the SVM server manager. The library is compiled with
 * deferred inlining, so this file and its .bss are in the opposite order of the retail code. */

typedef int (*SvmServerFn)(void *object);

extern void *memset(void *destination, int value, u32 size);
extern int fn_8008077C(char *output, const char *format, __va_list arguments); /* vsprintf */
extern int fn_80058A40(int *lock);                                  /* SVM_TestAndSet */
extern void fn_80058B54(void);                                      /* SVM_Finish */
extern void fn_80058BFC(void);                                      /* SVM_Init */
extern void fn_80058FE4(int server_type);                           /* SVM_GotoSvrBorder */
extern void fn_8005912C(int server_type, int id, SvmServerFn function, void *object); /* SVM_SetCbSvrId */
extern void fn_800592E0(int server_type, int id);                   /* SVM_DelCbSvr */
extern int fn_80059428(int server_type, SvmServerFn function, void *object); /* SVM_SetCbSvr */
extern void fn_800595A4(const char *message);                       /* SVM_CallErr1 */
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
    fn_80058BFC();
    mwg_vbin_fid = 0;
    mwg_vsync_fid = 0;
    mwg_idle_fid = 0;
    mwg_main_fid = 0;
}

/* MWSFSVM_Finish */
void fn_12_34E2C(void) {
    fn_80058B54();
}

/* MWSFSVM_EntryIdVfunc */
void fn_12_34DE4(int id, SvmServerFn function, void *object) {
    fn_8005912C(2, id, function, object);
    mwg_vsync_fid = id;
}

/* MWSFSVM_DeleteVfunc */
void fn_12_34DB4(void) {
    fn_800592E0(2, mwg_vsync_fid);
}

/* MWSFSVM_EntryIdleFunc */
void fn_12_34D80(SvmServerFn function, void *object) {
    mwg_idle_fid = fn_80059428(6, function, object);
}

/* MWSFSVM_DeleteIdleFunc */
void fn_12_34D50(void) {
    fn_800592E0(6, mwg_idle_fid);
}

/* MWSFSVM_EntryMainFunc */
void fn_12_34D1C(SvmServerFn function, void *object) {
    mwg_main_fid = fn_80059428(5, function, object);
}

/* MWSFSVM_DeleteMainFunc */
void fn_12_34CEC(void) {
    fn_800592E0(5, mwg_main_fid);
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
    return fn_80058A40(lock);
}

void MWSFSVM_Error(const char *format, ...) {
    __va_list arguments;

    memset(errstr, 0, sizeof(errstr));
    ((void)(format), __builtin_va_info(&(arguments)));
    fn_8008077C(errstr, format, arguments);
    fn_800595A4(errstr);
    ((void)0);
}

/* MWSFSVM_GotoIdleBorder */
void fn_12_34B64(void) {
    fn_80058FE4(6);
}
