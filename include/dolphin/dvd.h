#ifndef DOLPHIN_DVD_H
#define DOLPHIN_DVD_H

#include "dolphin/dvd/DVDPriv.h"
#include "dolphin/os/OSThread.h"
#include "dolphin/os/OSContext.h"
#include "dolphin/os/OSInterrupt.h"
#include "dolphin/os/OSAlarm.h"
#include "types.h"
#include <dolphin/types.h>

/* DVDCommandBlock.state */
#define DVD_STATE_FATAL_ERROR (-1)
#define DVD_STATE_END 0
#define DVD_STATE_BUSY 1
#define DVD_STATE_WAITING 2
#define DVD_STATE_COVER_CLOSED 3
#define DVD_STATE_NO_DISK 4
#define DVD_STATE_COVER_OPEN 5
#define DVD_STATE_WRONG_DISK 6
#define DVD_STATE_MOTOR_STOPPED 7
#define DVD_STATE_PAUSING 8
#define DVD_STATE_IGNORED 9
#define DVD_STATE_CANCELED 10
#define DVD_STATE_RETRY 11

/* DVDCommandBlock.command */
#define DVD_COMMAND_READ 1
#define DVD_COMMAND_SEEK 2
#define DVD_COMMAND_CHANGE_DISK 3
#define DVD_COMMAND_BSREAD 4
#define DVD_COMMAND_READID 5
#define DVD_COMMAND_INITSTREAM 6
#define DVD_COMMAND_CANCELSTREAM 7
#define DVD_COMMAND_STOP_STREAM_AT_END 8
#define DVD_COMMAND_REQUEST_AUDIO_ERROR 9
#define DVD_COMMAND_REQUEST_PLAY_ADDR 10
#define DVD_COMMAND_REQUEST_START_ADDR 11
#define DVD_COMMAND_REQUEST_LENGTH 12
#define DVD_COMMAND_AUDIO_BUFFER_CONFIG 13
#define DVD_COMMAND_INQUIRY 14
#define DVD_COMMAND_BS_CHANGE_DISK 15

/* what a DVDLowCallback is told */
#define DVD_INTTYPE_TC 0x1  /* transfer complete */
#define DVD_INTTYPE_DE 0x2  /* drive error */
#define DVD_INTTYPE_CVR 0x4  /* cover */
#define DVD_INTTYPE_BR 0x8  /* break */
#define DVD_INTTYPE_TIMEOUT 0x10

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
