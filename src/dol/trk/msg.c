#include "types.h"

#include "dol/trk/trk_buffer.h"

extern BOOL gTRKBigEndian;
extern char trk_str_no_buffer_available[];
extern void MWTRACE(u32 buffer, ...);
extern s32 TRKWriteUARTN(const void *data, u32 size);
extern int TRKReleaseMutex(void *mutex);
extern int TRKAcquireMutex(void *mutex);
extern void usr_puts_serial(const char *);

s32 TRKMessageSend(TRKBuffer *buffer) {
    u32 write_result;
    write_result = TRKWriteUARTN(buffer->data, buffer->length);
    MWTRACE(1, (u32)"MessageSend : cc_write returned %ld\n", write_result);
    return 0;
}
