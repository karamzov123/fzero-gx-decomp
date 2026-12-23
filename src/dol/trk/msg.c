#include "types.h"

typedef struct TRKBuffer {
    u32 mutex;
    BOOL isInUse;
    u32 length;
    u32 position;
    u8 data[(0x800 + 0x80)];
} TRKBuffer;

extern BOOL gTRKBigEndian;
extern char lbl_800956A0[];
extern void MWTRACE(u32 arg0, ...);
extern s32 TRKWriteUARTN(const void *data, u32 size);
extern int TRKReleaseMutex(void *mutex);
extern int TRKAcquireMutex(void *mutex);
extern void usr_puts_serial(const char *);

s32 TRKMessageSend(TRKBuffer *arg0) {
    u32 t0;
    t0 = TRKWriteUARTN(arg0->data, arg0->length);
    MWTRACE(1, (u32)"MessageSend : cc_write returned %ld\n", t0);
    return 0;
}
