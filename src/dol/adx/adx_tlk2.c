/* ADXT_StartFname. In retail it calls ADXT_Stop, which every adx_tlk.c caller inlines under the library's -inline
 * auto: so it was compiled in a translation unit of its own, after adx_tlk.c (its message is the last string of the
 * adx_tlk .rodata range, and it owns no data). */
#include "types.h"
#include "msl/string.h"
#include "sofdec/adxt.h"

extern void ADXERR_CallErrFunc1(const char *message);
void ADXT_Stop(ADXTHandle *handle);

void ADXT_StartFname(ADXTHandle *arg0, char *arg1) {
    if (arg0 == 0 || arg1 == 0) {
        ADXERR_CallErrFunc1("E02080807 ADXT_StartFname: parameter error");
    } else {
        ADXT_Stop(arg0);
        strcpy((char *)arg0->work_end, (const char *)arg1);
        arg0->pending_filename = (const char *)arg0->work_end;
        arg0->pending_directory = 0;
        arg0->pending_file_offset = 0;
        arg0->pending_file_sectors = 0xFFFFF;
        arg0->status = 1;
        arg0->pending_stream_start = 1;
        arg0->stream_type = 0;
        arg0->link_enabled = 0;
    }
}
