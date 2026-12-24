#include "dol/trk.h"
#include "types.h"

#include "dol/trk/trk_buffer.h"

extern TRKBuffer gTRKMsgBufs[3];
extern u32 gTRKFramingState[6];
extern char trk_str_dispatch_command[];
extern char trk_str_dispatch_complete[];

extern u32 TRKAppendBuffer_ui8(void *buffer, const u8 *data, int count);
#ifdef __MWERKS__
/* MetroTRK declares OSReport non-variadically so MWCC omits crclr 6 at the call site. */
extern void OSReport(const char *);
#else
extern void OSReport(const char *, ...);
#endif
extern u32 TRKDoSetOption(void *message);


static inline void TRKSetBufferUsed(TRKBuffer *msg, BOOL state);

s32 usr_puts_serial(const char *str) {
    s32 rc = 0;
    s8 ch;
    s32 r;
    u8 charString[2];

    while (rc == 0 && (ch = *str++) != 0) {
        r = GetTRKConnected();
        charString[0] = ch;
        charString[1] = '\0';
        SetTRKConnected(0);
        OSReport((const char *)charString);
        SetTRKConnected(r);
        rc = 0;
    }
    return rc;
}

void usr_put_initialize(void) {
}
