#ifndef DOL_GCCI_H
#define DOL_GCCI_H

#include "dol/cri_cvfs.h"

typedef struct GcCiReadMode {
    s32 synchronous;
    u32 reserved;
} GcCiReadMode;

extern GcCiReadMode lbl_801322C8;
void fn_800565F0(u32 unused0, u32 unused1, u32 unused2, s32 synchronous);

CvFsInterface* fn_80056584(void);
void fn_8005640C(void);
void fn_800563F8(CvFsErrorCallback callback, void* object);
int fn_80056294(const char* filename);
void* fn_80056084(const char* filename, void* parameter, int mode);
void fn_80055EC0(void* object);
int fn_80055DF4(void* object, int offset, int origin);
int fn_80055D94(void* object);
int fn_8005596C(void* object, int sectors, void* buffer);
void fn_800557CC(void* object);
CvFsStatus fn_80055768(void* object);
int fn_80055708(void* object);
void fn_80055624(void* object, int sector_length);
int fn_800555C4(void* object);

#endif
