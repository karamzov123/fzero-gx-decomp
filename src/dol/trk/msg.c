#include "dol/trk.h"
#include "types.h"

#include "dol/trk/trk_buffer.h"

extern BOOL gTRKBigEndian;
extern char trk_str_no_buffer_available[];

s32 TRKMessageSend(TRKBuffer *buffer) {
    u32 write_result;
    write_result = TRKWriteUARTN(buffer->data, buffer->length);
    MWTRACE(1, (u32)"MessageSend : cc_write returned %ld\n", write_result);
    return 0;
}
