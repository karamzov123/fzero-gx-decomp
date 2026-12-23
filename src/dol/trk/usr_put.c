#include "types.h"

typedef struct TRKBuffer {
    u32 mutex;
    BOOL isInUse;
    u32 length;
    u32 position;
    u8 data[(0x800 + 0x80)];
} TRKBuffer;

extern TRKBuffer lbl_801A36E8[3];
extern u32 lbl_801A5098[6];
extern u8 lbl_800956C0[400];
extern char lbl_80095850[];
extern char lbl_8009586C[];

extern void MWTRACE(u32, ...);
extern void *TRKGetBuffer(s32 arg0);
extern s32 TRKPollUART(void);
extern u32 TRKGetFreeBuffer(u32 *id, TRKBuffer **buffer);
extern s32 TRKSetBufferPosition(void *value, u32 arg1);
extern s32 TRKReadUARTN(void *data, u32 size);
extern u32 TRKAppendBuffer_ui8(void *buffer, const u8 *data, int count);
extern uintptr_t TRKReleaseBuffer(u32 arg0);
extern u32 GetTRKConnected(void);
/* MetroTRK declares OSReport non-variadically so MWCC omits crclr 6 at the call site. */
extern void OSReport(const char *);
extern void SetTRKConnected(u32);
extern s32 TRKDoConnect(void);
extern s32 TRKDoDisconnect(void);
extern int TRKDoReset(void);
extern int TRKDoOverride(void);
extern int TRKDoVersions(void);
extern int TRKDoSupportMask(void);
extern s32 TRKDoReadMemory(TRKBuffer *);
extern s32 TRKDoWriteMemory(TRKBuffer *);
extern s32 TRKDoReadRegisters(TRKBuffer *);
extern s32 TRKDoWriteRegisters(TRKBuffer *);
extern s32 TRKDoContinue(void);
extern s32 TRKDoStep(TRKBuffer *);
extern s32 TRKDoStop(void);
extern u32 TRKDoSetOption(void *message);

s32 TRKTestForPacket(void);

static inline void TRKSetBufferUsed(TRKBuffer *msg, BOOL state);
int TRKTerminateSerialHandler(void);
s32 TRKInitializeSerialHandler(void);
void TRKProcessInput(u32 value);
void TRKGetInput(void);
s32 TRKTestForPacket(void);

void usr_put_initialize(void) {
}

s32 usr_puts_serial(const char *arg0) {
    s32 rc = 0;
    s8 ch;
    s32 r;
    struct {
        u8 a[2];
    } loc_8;

    while (rc == 0 && (ch = *arg0++) != 0) {
        r = GetTRKConnected();
        loc_8.a[0] = ch;
        loc_8.a[1] = '\0';
        SetTRKConnected(0);
        OSReport((const char *)&loc_8);
        SetTRKConnected(r);
        rc = 0;
    }
    return rc;
}
s32 TRKDispatchMessage(TRKBuffer *arg0);
