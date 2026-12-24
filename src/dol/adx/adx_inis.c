#include "types.h"
#include "msl/string.h"
#include "sofdec/adxt.h"

typedef int (*SVMServerFunction)(void *object);
typedef void (*AdxErrorCallback)(void *object, const char *message);

s32 adxt_init_cnt = 0;          /* ADXT_Init reference count */
s32 adx_inis_unused_s32 = 0;
s32 adxt_main_server_id = 0;          /* main server id */
s32 adxt_fs_server_id = 0;          /* file system server id */
s32 adxt_vsync_cnt = 0;          /* V-sync count */
ADXTHandle adxt_obj[16];   /* ADXT handles */

extern void SJRBF_Finish(void);
extern void SVM_Finish(void);
extern void SVM_DelCbSvr(int server_type, int id);
extern void ADXF_CloseAll(void);
extern void ADXRNA_Finish(void);
extern void ADXF_Finish(void);
extern void ADXSTM_Finish(void);
extern void LSC_Finish(void);
extern void ADXCRS_Lock(void);
extern void ADXCRS_Unlock(void);
extern void ADXSJD_Finish(void);
extern void ADXERR_Finish(void);
extern void SJMEM_Finish(void);
extern void SJUNI_Finish(void);

extern void SJRBF_Init(void);
extern void SVM_Init(void);
extern int SVM_SetCbSvr(int server_type, SVMServerFunction function, void *object);
extern void SVM_SetCbSvrId(int server_type, int id, SVMServerFunction function, void *object);
extern void ADXCRS_Init(void);
extern void SJUNI_Init(void);
extern void SJMEM_Init(void);
extern void ADXERR_Init(void);
extern void ADXSTM_Init(void);
extern void ADXSJD_Init(void);
extern void ADXF_Init(void);
extern void ADXRNA_Init(void);
extern void LSC_Init(void);
extern void ADXRNA_EntryErrFunc(AdxErrorCallback callback, void *object);
extern void LSC_EntryErrFunc(AdxErrorCallback callback, void *object);
extern int ADXM_IsSetupThrd(void);
int adxt_use_thread_servers = 1;
/* CRI's build banner; ADXT_Init reads the pointer once (retail keeps the load). */
static const char *const volatile adxt_build = "\nADXT/GC Ver.8.84 Build:May  9 2003 17:11:01\n";
extern void ADXT_ExecFsSvr(void);
extern void ADXT_ExecServer(void);
extern void LSC_ExecServer(void);
extern void ADXERR_CallErrFunc1(const char *message);

int adxt_exec_fssvr(void *object);
int adxt_exec_tsvr(void *object);
int adxt_exec_main_nothrd(void *object);
int adxt_exec_main_thrd(void *object);
void adxini_lscerr_cbfn(void *object, const char *message);
void adxini_rnaerr_cbfn(void *object, const char *message);

void ADXT_Finish(void) {
    adxt_init_cnt--;
    if (adxt_init_cnt == 0) {
        ADXRNA_Finish();
        ADXF_Finish();
        ADXSTM_Finish();
        LSC_Finish();
        ADXCRS_Lock();
        SVM_DelCbSvr(2, 1);
        SVM_DelCbSvr(4, adxt_fs_server_id);
        SVM_DelCbSvr(5, adxt_main_server_id);
        SVM_Finish();
        ADXSJD_Finish();
        ADXERR_Finish();
        SJMEM_Finish();
        SJRBF_Finish();
        SJUNI_Finish();
        ADXCRS_Unlock();
    }
}

void ADXT_Init(void) {
    adxt_build;
    if (adxt_init_cnt == 0) {
        ADXCRS_Init();
        ADXCRS_Lock();
        SJUNI_Init();
        SJRBF_Init();
        SJMEM_Init();
        ADXERR_Init();
        ADXSTM_Init();
        ADXSJD_Init();
        ADXF_Init();
        ADXRNA_Init();
        LSC_Init();
        SVM_Init();
        ADXRNA_EntryErrFunc(adxini_rnaerr_cbfn, 0);
        LSC_EntryErrFunc(adxini_lscerr_cbfn, 0);
        memset(adxt_obj, 0, sizeof(adxt_obj));
        if (ADXM_IsSetupThrd() == 1 && adxt_use_thread_servers == 1) {
            SVM_SetCbSvrId(2, 1, adxt_exec_tsvr, 0);
            adxt_fs_server_id = SVM_SetCbSvr(4, adxt_exec_fssvr, 0);
            adxt_main_server_id = SVM_SetCbSvr(5, adxt_exec_main_thrd, 0);
        } else {
            adxt_main_server_id = SVM_SetCbSvr(5, adxt_exec_main_nothrd, 0);
        }
        adxt_vsync_cnt = 0;

        ADXCRS_Unlock();
    }
    adxt_init_cnt++;
}

int adxt_exec_fssvr(void *object) {
    ADXT_ExecFsSvr();
    return 0;
}

int adxt_exec_tsvr(void *object) {
    ADXT_ExecServer();
    return 0;
}

int adxt_exec_main_nothrd(void *object) {
    ADXT_ExecServer();
    ADXT_ExecFsSvr();
    LSC_ExecServer();
    return 0;
}

int adxt_exec_main_thrd(void *object) {
    LSC_ExecServer();
    return 0;
}

void adxini_lscerr_cbfn(void *object, const char *message) {
    ADXERR_CallErrFunc1(message);
}

void adxini_rnaerr_cbfn(void *object, const char *message) {
    ADXERR_CallErrFunc1(message);
}
