#ifndef SOFDEC_SVM_H
#define SOFDEC_SVM_H

#include "types.h"

typedef void (*SVMCallbackFunction)(void *object);

typedef void (*SVMErrorFunction)(void *object, const char *message);
typedef int (*SVMServerFunction)(void *object);

/* dol/adx/svm.c */
s32 SVM_TestAndSet(int *value);
void SVM_Finish(void);
void SVM_Init(void);
int SVM_ExecSvrMwIdle(void);
int SVM_ExecSvrMain(void);
int SVM_ExecSvrFs(void);
int SVM_ExecSvrVsync(void);
void SVM_GotoSvrBorder(int server_type);
void SVM_DelCbSvr(int server_type, int id);
void SVM_CallErr1(const char *msg);
void SVM_CallErr(const char *message, ...);
void SVM_UnlockType5(void);
void SVM_UnlockType3(void);
void SVM_LockType5(void);
void SVM_LockType3(void);
void SVM_Unlock(void);
void SVM_Lock(void);

/* dol/adx/svm.c */
void SVM_SetCbErr(SVMErrorFunction function, void *object);

/* dol/adx/svm.c */
void SVM_SetCbLock(SVMCallbackFunction func, void *obj);
void SVM_SetCbUnlock(SVMCallbackFunction func, void *obj);
void SVM_SetCbBdr(int server_type, SVMCallbackFunction function, void *object);

/* dol/adx/svm.c */
int SVM_SetCbSvr(int server_type, SVMServerFunction function, void *object);
void SVM_SetCbSvrId(int server_type, int id, SVMServerFunction function, void *object);

#endif
