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
extern u32 TRKWriteUARTN(uintptr_t, u32);
extern int TRKReleaseMutex(void);
extern int TRKAcquireMutex(void);
extern void usr_puts_serial(const char *);

s32 TRKMessageSend(TRKBuffer *arg0) {
    u32 t0;
    t0 = TRKWriteUARTN((uintptr_t)arg0->data, arg0->length);
    MWTRACE(1, (u32)"MessageSend : cc_write returned %ld\n", t0);
    return 0;
}
