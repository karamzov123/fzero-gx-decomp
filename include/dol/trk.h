#ifndef DOL_TRK_H
#define DOL_TRK_H

#include "dol/trk/nub_event.h"
#include "dol/trk/ds_error.h"
#include "dol/trk/circle_buffer.h"
#include "msl/file.h"
#include "dol/trk/trk_buffer.h"
#include "types.h"

typedef int DSIOResult;

/* dol/trk/MWCriticalSection_gc.c */
void MWInitializeCriticalSection(void *section);
/* dol/trk/MWTrace.c */
void MWTRACE(u32 level, ...);
/* dol/trk/UDP_Stubs.c */
int udp_cc_initialize(void);
int udp_cc_shutdown(void);
int udp_cc_open(void);
int udp_cc_close(void);
int udp_cc_read(void);
int udp_cc_write(void);
int udp_cc_peek(void);
int udp_cc_pre_continue(void);
int udp_cc_post_stop(void);
/* dol/trk/ddh/main.c */
s32 ddh_cc_initialize(u32 inputPendingPtr, u32 callback);
int ddh_cc_shutdown(void);
s32 ddh_cc_open(u32 overwritten_value);
int ddh_cc_close(void);
s32 ddh_cc_read(uintptr_t dest, s32 length);
s32 ddh_cc_write(u8 *dst, s32 size);
s32 ddh_cc_pre_continue(void);
s32 ddh_cc_post_stop(void);
s32 ddh_cc_peek(void);
s32 ddh_cc_initinterrupts(void);
/* dol/trk/dispatch.c */
int TRKInitializeDispatcher(void);
BOOL TRKDispatchMessage(TRKBuffer *buffer);
/* dol/trk/dolphin_trk.c */
void InitMetroTRK(void);
void InitMetroTRK_BBA(void);
void EnableMetroTRKInterrupts(void);
u32 TRKTargetTranslate(u32 address);
void __TRK_copy_vectors(void);
s32 TRKInitializeTarget(void);
void TRK__read_aram(intptr_t c, u32 start, u32 *length);
void TRK__write_aram(intptr_t c, u32 start, u32 *length);
/* dol/trk/dolphin_trk_glue.c */
void TRKLoadContext(u32 context, u32 exception);
void TRKEXICallBack(u32 chan, u32 context);
s32 InitMetroTRKCommTable(s32 transport);
s32 TRKInitializeIntDrivenUART(u32 baudRate, u32 unused_second_arg, u32 init_third_arg, void **inputPendingPtr);
void EnableEXI2Interrupts(void);
s32 TRKPollUART(void);
s32 TRKReadUARTN(void *data, u32 size);
s32 TRKWriteUARTN(const void *data, u32 size);
void ReserveEXI2Port(void);
void UnreserveEXI2Port(void);
void TRK_board_display(const char *message);
void InitializeProgramEndTrap(void);
void TRKUARTInterruptHandler(void);
/* dol/trk/exi2.c */
BOOL EXI2_Init(u8 **flag, void (*callback)(s32));
void EXI2_EnableInterrupts(void);
u32 EXI2_Poll(void);
s32 EXI2_ReadN(u8 *buffer, u32 byteCount);
s32 EXI2_WriteN(u8 *buffer, u32 byteCount);
void EXI2_Reserve(void);
void EXI2_Unreserve(void);
/* dol/trk/flush_cache.c */
void TRK_flush_cache(void *address, u32 size);
/* dol/trk/gdev/main.c */
s32 gdev_cc_initialize(u32 inputPendingPtr, u32 callback);
int gdev_cc_shutdown(void);
s32 gdev_cc_open(u32 overwritten_value);
int gdev_cc_close(void);
s32 gdev_cc_read(uintptr_t data, int size);
u32 gdev_cc_write(void *buffer, s32 size);
s32 gdev_cc_pre_continue(void);
s32 gdev_cc_post_stop(void);
s32 gdev_cc_peek(void);
s32 gdev_cc_initinterrupts(void);
/* dol/trk/main_TRK.c */
void TRK_main(void);
/* dol/trk/mainloop.c */
void TRKNubMainLoop(void);
/* dol/trk/mpc_7xx_603e.c */
void TRKSaveExtended1Block(void);
void TRKRestoreExtended1Block(void);
/* dol/trk/msg.c */
s32 TRKMessageSend(TRKBuffer *buffer);
/* dol/trk/msgbuf.c */
int TRKGetFreeBuffer(int *id, TRKBuffer **buffer);
void *TRKGetBuffer(int index);
void TRKReleaseBuffer(s32 index);
uintptr_t TRKResetBuffer(TRKBuffer *buffer, u32 keepData);
s32 TRKSetBufferPosition(TRKBuffer *buffer, u32 position);
/* dol/trk/msghndlr.c */
void OutputData(const u8 *data, u32 length);
s32 GetTRKConnected(void);
void SetTRKConnected(u32 connected);
s32 TRKDoConnect(TRKBuffer *message);
s32 TRKDoDisconnect(TRKBuffer *message);
s32 TRKDoReset(TRKBuffer *message);
s32 TRKDoOverride(TRKBuffer *message);
s32 TRKDoVersions(TRKBuffer *message);
s32 TRKDoSupportMask(TRKBuffer *message);
s32 TRKDoReadMemory(TRKBuffer *buffer);
s32 TRKDoWriteMemory(TRKBuffer *buffer);
s32 TRKDoReadRegisters(TRKBuffer *buffer);
s32 TRKDoWriteRegisters(TRKBuffer *buffer);
s32 TRKDoContinue(TRKBuffer *message);
s32 TRKDoStep(TRKBuffer *buffer);
s32 TRKDoStop(TRKBuffer *message);
/* dol/trk/mslsupp.c */
s32 __TRK_write_console(void *handle, void *buffer, size_t *count, void *idle);
int __open_file(const char *name, FileMode *mode, FILE *file);
/* dol/trk/mutex_TRK.c */
int TRKInitializeMutex(void *mutex);
int TRKAcquireMutex(void *mutex);
int TRKReleaseMutex(void *mutex);
/* dol/trk/notify.c */
s32 TRKDoNotifyStopped(s32 command);
/* dol/trk/serpoll.c */
s32 TRKTestForPacket(void);
void TRKGetInput(void);
void TRKProcessInput(u32 value);
s32 TRKInitializeSerialHandler(void);
int TRKTerminateSerialHandler(void);
/* dol/trk/support.c */
u32 HandleOpenFileSupportRequest(const char *name, u8 type, u32 *new_handle, DSIOResult *io_result);
s32 HandleCloseFileSupportRequest(void *handle, DSIOResult *io_result);
u32 HandlePositionFileSupportRequest(u32 handle, s32 *position, u8 mode, DSIOResult *io_result);
/* dol/trk/targcont.c */
s32 TRKTargetContinue(void);
/* dol/trk/target_options.c */
void SetUseSerialIO(u32 serialIO);
u8 GetUseSerialIO(void);
/* dol/trk/targimpl.c */
u32 __TRK_get_MSR(void);
void TRKInterruptHandler(void);
void TRKSwapAndGo(void);
s32 TRKTargetAccessMemory(uintptr_t buffer, u32 start, u32 *lengthPtr, u32 unused_value, s32 read);
s32 TRKTargetAccessFP(u32 firstRegister, u32 lastRegister, TRKBuffer *buffer, size_t *registersLengthPtr, s32 read);
s32 TRKTargetAccessExtended2(u32 firstRegister, u32 lastRegister, TRKBuffer *buffer, size_t *bytesReadOrWritten, BOOL readRegisters);
void TRKTargetAddStopInfo(TRKBuffer *buffer);
void TRKTargetAddExceptionInfo(TRKBuffer *buffer);
s32 TRKTargetSingleStep(u32 count, BOOL stepOver);
s32 TRKTargetStepOutOfRange(u32 rangeStart, u32 rangeEnd, BOOL stepOver);
u32 TRKTargetGetPC(void);
s32 TRKTargetSupportRequest(void);
BOOL TRKTargetStopped(void);
void TRKTargetSetStopped(u32 stopped);
s32 TRKTargetStop(void);
void TRKTargetSetInputPendingPtr(void *ptr);
/* dol/trk/usr_put.c */
s32 usr_puts_serial(const char *str);
void usr_put_initialize(void);

/* dol/trk/CircleBuffer.c */
s32 CircleBufferReadBytes(CircleBuffer *cb, uintptr_t dest, u32 length);
s32 CircleBufferWriteBytes(CircleBuffer *cb, void *src, u32 length);
void CircleBufferInitialize(CircleBuffer *cb, uintptr_t buffer, u32 size);
u32 CBGetBytesAvailableForRead(CircleBuffer *cb);
/* dol/trk/dolphin_trk_glue.c */
extern const u8 EndofProgramInstruction[4];
extern u8 TRK_Use_BBA;
/* dol/trk/msgbuf.c */
extern TRKBuffer gTRKMsgBufs[3];
extern const char trk_str_no_buffer_available[29];
/* dol/trk/serpoll.c */
extern void *gTRKInputPendingPtr;
extern u32 gTRKFramingState[6];
/* dol/trk/targimpl.c */
extern u8 gTRKRestoreFlags[9];

/* dol/trk/msgbuf.c */
DSError TRKInitializeMessageBuffers(void);
DSError TRKAppendBuffer_ui8(TRKBuffer *buffer, const u8 *data, int count);
DSError TRKAppendBuffer(TRKBuffer *msg, const void *data, size_t length);
DSError TRKReadBuffer(TRKBuffer *msg, void *data, size_t length);
DSError TRKReadBuffer_ui8(TRKBuffer *buffer, u8 *data, int count);
DSError TRKAppendBuffer1_ui64(TRKBuffer *buffer, const u64 data);
DSError TRKReadBuffer1_ui64(TRKBuffer *buffer, u64 *data);
DSError TRKAppendBuffer_ui32(TRKBuffer *buffer, const u32 *data, int count);
DSError TRKReadBuffer_ui32(TRKBuffer *buffer, u32 *data, int count);
/* dol/trk/msghndlr.c */
DSError TRKDoSetOption(TRKBuffer *message);
/* dol/trk/nubevent.c */
DSError TRKInitializeEventQueue(void);
/* dol/trk/targimpl.c */
DSError TRKTargetAccessDefault(u32 firstRegister, u32 lastRegister, TRKBuffer *b, size_t *registersLengthPtr, BOOL read);
DSError TRKTargetAccessExtended1(u32 firstRegister, u32 lastRegister, TRKBuffer *b, size_t *registersLengthPtr, BOOL read);
DSError TRKTargetAccessARAM(uintptr_t data, u32 start, u32 *length, BOOL read);

/* dol/trk/nubevent.c */
void TRKDestructEvent(TRKEvent *event);
/* dol/trk/targimpl.c */
s32 TRKTargetInterrupt(TRKEvent *event);

/* dol/trk/nubevent.c */
void TRKConstructEvent(TRKEvent *event, NubEventType type);
DSError TRKPostEvent(TRKEvent *event);

/* dol/trk/MWCriticalSection_gc.c */
void MWEnterCriticalSection(struct MWCriticalSection *cs);
void MWExitCriticalSection(struct MWCriticalSection *cs);
/* dol/trk/support.c */
DSError TRKRequestSend(TRKBuffer *request, MessageBufferID *reply_id, int timeout, int retries, BOOL useTimeout);
DSError TRKSuppAccessFile(u32 file_handle, u8 *data, u32 *count, DSIOResult *io_result, BOOL need_reply, BOOL read);

#endif
