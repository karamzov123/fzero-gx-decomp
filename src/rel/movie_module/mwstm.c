#include "sofdec/mwply.h"

/* mwstm.c (CRI MWPLY): the file stream of a player. The library is compiled with deferred inlining,
 * so this file is in the opposite order of the retail code. */

extern void ADXSTM_SetBufSize(ADXStream *stream, int minimum, int maximum);
extern void ADXSTM_SetEos(ADXStream *stream, int sector_count);
extern void ADXSTM_StopNw(ADXStream *stream);
extern int ADXSTM_Start(ADXStream *stream);
extern int ADXSTM_GetStat(ADXStream *stream);
extern void ADXSTM_ReleaseFileNw(ADXStream *stream);
extern void ADXSTM_BindFileNw(ADXStream *stream, const char *filename, void *directory, int offset, int sector_count);
extern void ADXSTM_Destroy(ADXStream *stream);
extern ADXStream *ADXSTM_Create(SJ *sj, int priority);

int MWSTM_InitStatic(void) {
    return 0;
}

int MWSTM_FinishStatic(void) {
    return 0;
}

int MWSTM_IsFsStatErr(ADXStream *stream) {
    return ADXSTM_GetStat(stream) == 4;
}

void MWSTM_SetFlowLimit(ADXStream *stream, int minimum, int maximum) {
    if (stream != 0) {
        ADXSTM_SetBufSize(stream, minimum, maximum);
    }
}

ADXStream *MWSTM_Create(SJ *sj) {
    return ADXSTM_Create(sj, 0);
}

void MWSTM_Destroy(ADXStream *stream) {
    ADXSTM_Destroy(stream);
}

void MWSTM_SetFileRange(ADXStream *stream, const char *filename, void *directory, int offset, int sector_count) {
    ADXSTM_ReleaseFileNw(stream);
    ADXSTM_BindFileNw(stream, filename, directory, offset, sector_count);
    ADXSTM_SetEos(stream, sector_count);
}

int MWSTM_ReqStart(ADXStream *stream) {
    return ADXSTM_Start(stream);
}

void MWSTM_ReqStop(ADXStream *stream) {
    ADXSTM_StopNw(stream);
    ADXSTM_ReleaseFileNw(stream);
}

int MWSTM_GetStat(ADXStream *stream) {
    return ADXSTM_GetStat(stream);
}
