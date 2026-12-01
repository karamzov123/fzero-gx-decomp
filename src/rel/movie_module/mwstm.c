#include "sofdec/mwply.h"

/* mwstm.c (CRI MWPLY): the file stream of a player. The library is compiled with deferred inlining,
 * so this file is in the opposite order of the retail code. */

extern void fn_8004A550(ADXStream *stream, int minimum, int maximum);  /* ADXSTM_SetBufSize */
extern void fn_8004AC04(ADXStream *stream, int end_position);          /* ADXSTM_SetEos */
extern void fn_8004AD84(ADXStream *stream);                            /* ADXSTM_StopNw */
extern int fn_8004ADF4(ADXStream *stream);                             /* ADXSTM_Start */
extern int fn_8004AEE4(ADXStream *stream);                             /* ADXSTM_GetStat */
extern void fn_8004B0EC(ADXStream *stream);                            /* ADXSTM_ReleaseFileNw */
extern void fn_8004B180(ADXStream *stream, const char *filename, int offset, int length, int end_position); /* ADXSTM_BindFileNw */
extern void fn_8004B1DC(ADXStream *stream);                            /* ADXSTM_Destroy */
extern ADXStream *fn_8004B4E0(SJ *sj, int priority);                   /* ADXSTM_Create */

/* MWSTM_InitStatic */
int fn_12_35004(void) {
    return 0;
}

/* MWSTM_FinishStatic */
int fn_12_34FFC(void) {
    return 0;
}

/* MWSTM_IsFsStatErr */
int fn_12_34FD0(ADXStream *stream) {
    return fn_8004AEE4(stream) == 4;
}

/* MWSTM_SetFlowLimit */
void fn_12_34FA8(ADXStream *stream, int minimum, int maximum) {
    if (stream != 0) {
        fn_8004A550(stream, minimum, maximum);
    }
}

/* MWSTM_Create */
ADXStream *fn_12_34F84(SJ *sj) {
    return fn_8004B4E0(sj, 0);
}

/* MWSTM_Destroy */
void fn_12_34F64(ADXStream *stream) {
    fn_8004B1DC(stream);
}

/* MWSTM_SetFileRange */
void fn_12_34F04(ADXStream *stream, const char *filename, int offset, int length, int end_position) {
    fn_8004B0EC(stream);
    fn_8004B180(stream, filename, offset, length, end_position);
    fn_8004AC04(stream, end_position);
}

/* MWSTM_ReqStart */
int fn_12_34EE4(ADXStream *stream) {
    return fn_8004ADF4(stream);
}

/* MWSTM_ReqStop */
void fn_12_34EB0(ADXStream *stream) {
    fn_8004AD84(stream);
    fn_8004B0EC(stream);
}

/* MWSTM_GetStat */
int fn_12_34E90(ADXStream *stream) {
    return fn_8004AEE4(stream);
}
