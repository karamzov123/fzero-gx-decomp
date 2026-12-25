#ifndef SOFDEC_SJ_H
#define SOFDEC_SJ_H

#include "types.h"

typedef struct SJCK {
    unsigned char *data;
    s32 len;
} SJCK;

typedef struct SJ SJ;

typedef struct SJInterface SJInterface;

typedef void (*SJErrorCallback)(void *object, int error);

struct SJInterface {
    void *reserved[3];
    void (*destroy)(SJ *sj);
    const void *(*get_uuid)(SJ *sj);
    void (*reset)(SJ *sj);
    void (*get_chunk)(SJ *sj, int channel, int max_size, SJCK *chunk);
    void (*unget_chunk)(SJ *sj, int channel, SJCK *chunk);
    void (*put_chunk)(SJ *sj, int channel, SJCK *chunk);
    int (*get_num_data)(SJ *sj, int channel);
    int (*is_get_chunk)(SJ *sj, int channel, int size, int *available);
    void (*entry_error_func)(SJ *sj, SJErrorCallback callback, void *object);
};

struct SJ {
    const SJInterface *interface;
};
/* dol/adx/sj_crs.c */
void SJCRS_Unlock(void);
void SJCRS_Lock(void);
/* dol/adx/sj_err.c */
void SJERR_CallErr(const char *message);
/* dol/adx/sj_mem.c */
void SJMEM_Finish(void);
void SJMEM_Init(void);
/* dol/adx/sj_rbf.c */
u8 *SJRBF_GetBufPtr(SJ *sj);
void SJRBF_Finish(void);
void SJRBF_Init(void);
/* dol/adx/sj_uni.c */
void SJUNI_Finish(void);
void SJUNI_Init(void);
/* dol/adx/sj_utl.c */
unsigned char *SJ_SearchTag(const SJCK *source, const char *tag, const char *terminator, SJCK *result);

/* dol/adx/sj_crs.c */
extern s32 sjcrs_saved_interrupts;
/* dol/adx/sj_rbf.c */
int SJRBF_GetBufSize(SJ *sj);
int SJRBF_GetXtrSize(SJ *sj);
int SJRBF_GetFlowCnt(SJ *sj, int channel, int counter);

/* dol/adx/sj_mem.c */
SJ *SJMEM_Create(void *buffer, int buffer_size);
/* dol/adx/sj_rbf.c */
SJ *SJRBF_Create(void *buffer, int buffer_size, int extra_size);

/* dol/adx/sj_utl.c */
void SJ_SplitChunk(const SJCK *source, int nbyte, SJCK *first, SJCK *remainder);

#endif
