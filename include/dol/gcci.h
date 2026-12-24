#ifndef DOL_GCCI_H
#define DOL_GCCI_H

#include "dol/cri_cvfs.h"

typedef struct GcCiReadMode {
    s32 synchronous;
    u32 reserved;
} GcCiReadMode;

extern GcCiReadMode gcci_read_mode;
void gcCiSetRdMode(u32 unused0, u32 unused1, u32 unused2, s32 synchronous);

CvFsInterface* gcCiGetInterface(void);
void gcCiExecServer(void);
void gcCiEntryErrFunc(CvFsErrorCallback callback, void* object);
int gcCiGetFileSize(const char* filename);
void* gcCiOpen(const char* filename, void* parameter, int mode);
void gcCiClose(void* object);
int gcCiSeek(void* object, int offset, int origin);
int gcCiTell(void* object);
int gcCiReqRd(void* object, int sectors, void* buffer);
void gcCiStopTr(void* object);
CvFsStatus gcCiGetStat(void* object);
int gcCiGetSctLen(void* object);
void gcCiSetSctLen(void* object, int sector_length);
int gcCiGetNumTr(void* object);

#endif
