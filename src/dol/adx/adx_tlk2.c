/* ADXT_StartFname. In retail it calls ADXT_Stop, which every adx_tlk.c caller inlines under the library's -inline
 * auto: so it was compiled in a translation unit of its own, after adx_tlk.c (its message is the last string of the
 * adx_tlk .rodata range, and it owns no data). */
#include "sofdec/adx_status.h"
#include "sofdec/adx_lib.h"
#include "types.h"
#include "msl/string.h"
#include "sofdec/adxt.h"


void ADXT_StartFname(ADXTHandle *adxt, const char *filename) {
    if (adxt == 0 || filename == 0) {
        ADXERR_CallErrFunc1("E02080807 ADXT_StartFname: parameter error");
    } else {
        ADXT_Stop(adxt);
        strcpy((char *)adxt->filename_buffer, filename);
        adxt->pending_filename = (const char *)adxt->filename_buffer;
        adxt->pending_directory = 0;
        adxt->pending_offset_sectors = 0;
        adxt->pending_file_sectors = 0xFFFFF;
        adxt->status = ADXT_STATUS_DECODING_HEADER;
        adxt->pending_stream_start = 1;
        adxt->stream_type = 0;
        adxt->link_enabled = 0;
    }
}
