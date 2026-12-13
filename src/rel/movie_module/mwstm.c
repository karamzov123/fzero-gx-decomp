#include "sofdec/mwply.h"

/* mwstm.c (CRI MWPLY): the file stream of a player. The library is compiled with deferred inlining,
 * so this file is in the opposite order of the retail code. */

extern void fn_8004A550(ADXStream *stream, int minimum, int maximum);  /* ADXSTM_SetBufSize */
extern void ADXSTM_SetEos(ADXStream *stream, int end_position);          /* ADXSTM_SetEos */
extern void ADXSTM_StopNw(ADXStream *stream);                            /* ADXSTM_StopNw */
extern int ADXSTM_Start(ADXStream *stream);                             /* ADXSTM_Start */
extern int ADXSTM_GetStat(ADXStream *stream);                             /* ADXSTM_GetStat */
extern void ADXSTM_ReleaseFileNw(ADXStream *stream);                            /* ADXSTM_ReleaseFileNw */
extern void ADXSTM_BindFileNw(ADXStream *stream, const char *filename, int offset, int length, int end_position); /* ADXSTM_BindFileNw */
extern void ADXSTM_Destroy(ADXStream *stream);                            /* ADXSTM_Destroy */
extern ADXStream *ADXSTM_Create(SJ *sj, int priority);                   /* ADXSTM_Create */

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
    return ADXSTM_GetStat(stream) == 4;
}

/* MWSTM_SetFlowLimit */
void fn_12_34FA8(ADXStream *stream, int minimum, int maximum) {
    if (stream != 0) {
        fn_8004A550(stream, minimum, maximum);
    }
}

/* MWSTM_Create */
ADXStream *fn_12_34F84(SJ *sj) {
    return ADXSTM_Create(sj, 0);
}

/* MWSTM_Destroy */
void fn_12_34F64(ADXStream *stream) {
    ADXSTM_Destroy(stream);
}

/* MWSTM_SetFileRange */
void fn_12_34F04(ADXStream *stream, const char *filename, int offset, int length, int end_position) {
    ADXSTM_ReleaseFileNw(stream);
    ADXSTM_BindFileNw(stream, filename, offset, length, end_position);
    ADXSTM_SetEos(stream, end_position);
}

/* MWSTM_ReqStart */
int fn_12_34EE4(ADXStream *stream) {
    return ADXSTM_Start(stream);
}

/* MWSTM_ReqStop */
void fn_12_34EB0(ADXStream *stream) {
    ADXSTM_StopNw(stream);
    ADXSTM_ReleaseFileNw(stream);
}

/* MWSTM_GetStat */
int fn_12_34E90(ADXStream *stream) {
    return ADXSTM_GetStat(stream);
}
