#ifndef DOLPHIN_DVD_H
#define DOLPHIN_DVD_H

#include "dolphin/dvd/DVDPriv.h"
#include "dolphin/os/OSThread.h"
#include "dolphin/os/OSContext.h"
#include "dolphin/os/OSInterrupt.h"
#include "dolphin/os/OSAlarm.h"
#include "types.h"
#include <dolphin/types.h>

typedef struct DVDDiskID {
    char gameName[4];
    char company[2];
    u8 diskNumber;
    u8 gameVersion;
    u8 streaming;
    u8 streamingBufSize;
    u8 padding[22];
} DVDDiskID;

typedef struct DVDCommandBlock DVDCommandBlock;

typedef void (*DVDCBCallback)(s32 result, DVDCommandBlock *block);

struct DVDCommandBlock {
    DVDCommandBlock *next;
    DVDCommandBlock *prev;
    u32 command;
    s32 state;
    u32 offset;
    u32 length;
    void *addr;
    u32 currTransferSize;
    u32 transferredSize;
    DVDDiskID *id;
    DVDCBCallback callback;
    void *userData;
};

typedef struct DVDFileInfo DVDFileInfo;
typedef void (*DVDCallback)(s32 result, DVDFileInfo *fileInfo);

struct DVDFileInfo {
    DVDCommandBlock cb;
    u32 startAddr;
    u32 length;
    DVDCallback callback;
};
/* dol/dvd/dvd.c */
void DVDReset(void);
s32 DVDGetCommandBlockStatus(const DVDCommandBlock *block);
s32 DVDGetDriveStatus(void);
BOOL DVDSetAutoInvalidation(BOOL autoInval);
void DVDResume(void);
BOOL DVDCancelAsync(DVDCommandBlock *block, DVDCBCallback callback);
s32 DVDCancel(DVDCommandBlock *block);
BOOL DVDCheckDisk(void);
void __DVDPrepareResetAsync(DVDCBCallback callback);
BOOL __DVDTestAlarm(OSAlarm *alarm);
/* dol/dvd/dvdFatal.c */
void __DVDPrintFatalMessage(void);
/* dol/dvd/dvderror.c */
void __DVDStoreErrorCode(u32 error);
/* dol/dvd/dvdfs.c */
void __DVDFSInit(void);
BOOL DVDFastOpen(s32 entrynum, DVDFileInfo *fileInfo);
BOOL DVDChangeDir(char *dirName);
s32 DVDReadPrio(DVDFileInfo *fileInfo, void *addr, s32 length, s32 offset, s32 prio);
/* dol/dvd/dvdlow.c */
void __DVDInitWA(void);
void __DVDInterruptHandler(__OSInterrupt interrupt, OSContext *context);
typedef void (*DVDLowCallback)(u32 intType);
BOOL __DVDLowTestAlarm(OSAlarm *alarm);
/* dol/dvd/dvdqueue.c */
void __DVDClearWaitingQueue(void);
BOOL __DVDPushWaitingQueue(s32 prio, DVDCommandBlock *block);
DVDCommandBlock *__DVDPopWaitingQueue(void);
BOOL __DVDCheckWaitingQueue(void);
BOOL __DVDDequeueWaitingQueue(DVDCommandBlock *block);

/* dol/dvd/dvderror.c */
u8 ErrorCode2Num(u32 errorCode);
/* dol/dvd/dvdfs.c */
extern u32 __DVDLongFileNameFlag;
extern OSThreadQueue __DVDThreadQueue;
s32 DVDClose(DVDFileInfo *fileInfo);
s32 DVDConvertPathToEntrynum(const char *pathPtr);

/* dol/dvd/dvd.c */
u32 DVDReadDiskID(DVDCommandBlock *block, void *addr, void *callback);
u32 DVDCancelStreamAsync(DVDCommandBlock *block, void *callback);
/* dol/dvd/dvdlow.c */
s32 DVDLowBreak(void);

/* dol/dvd/dvd.c */
u32 DVDInquiryAsync(DVDCommandBlock *block, void *addr, void *callback);

/* dol/dvd/dvd.c */
DVDDiskID *DVDGetCurrentDiskID(void);
/* dol/dvd/dvdlow.c */
BOOL DVDLowRead(void *addr, u32 length, u32 offset, DVDLowCallback callback);
BOOL DVDLowSeek(u32 offset, DVDLowCallback callback);
BOOL DVDLowWaitCoverClose(DVDLowCallback callback);
BOOL DVDLowReadDiskID(DVDDiskID *diskID, DVDLowCallback callback);
BOOL DVDLowStopMotor(DVDLowCallback callback);
BOOL DVDLowRequestError(DVDLowCallback callback);
BOOL DVDLowInquiry(DVDDriveInfo *info, DVDLowCallback callback);
BOOL DVDLowAudioStream(u32 subcmd, u32 length, u32 offset, DVDLowCallback callback);
BOOL DVDLowRequestAudioStatus(u32 subcmd, DVDLowCallback callback);
BOOL DVDLowAudioBufferConfig(BOOL enable, u32 size, DVDLowCallback callback);

/* dol/dvd/dvd.c */
void DVDInit(void);
/* dol/dvd/dvdfs.c */
u32 DVDGetTransferredSize(DVDCommandBlock *block);
BOOL DVDReadAsyncPrio(DVDFileInfo *fileInfo, void *addr, int length, int offset, DVDCallback callback, s32 prio);
/* dol/dvd/dvdlow.c */
void DVDLowReset(void);
DVDLowCallback DVDLowClearCallback(void);

#endif
