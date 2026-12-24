#include "types.h"
#include "sofdec/sj.h"
#include "sofdec/uty_ppc.h"
#include "sofdec/mpv_context.h"

extern int MPV_GoNextDelimSj(SJ *sj);
extern int MPV_MoveChunk(SJ *sj, int channel, int size);

int MPV_SkipToFrame(void *handle, SJ *sj) {
    MPVContext *mpv = handle;
    u32 error;

    if (MPV_CheckHandle(mpv)) {
        return MPV_ReportError(0, 0xFF03020A);
    }

    error = 0xFF030305;
    for (;;) {
        int r = MPV_GoNextDelimSj(sj);

        if (r == 0) {
            break;
        }
        if (r & 0xcc) {
            error = 0;
            break;
        }
        if (MPV_MoveChunk(sj, 1, 4) != 4) {
            break;
        }
    }

    return MPV_ReportError(mpv, error);
}

extern int MPVHDEC_DecPicture(MPVContext *context, SJ *stream);

extern int MPVM2V_DecFrame(MPVContext *context, SJ *stream, MPVFrameBuffers *buffers);

extern void MPVUMC_SetGqr(void);

extern void DCT_FsriSetGqr(void);

extern void MPVUMC_InitOutRfb(MPVContext *context);

extern void MPVCMC_SetOutputStrides(MPVContext *context);

extern void MPVCMC_SetBlockCounts(MPVContext *context);

extern void MPVUMC_Noop(MPVContext *context);

int MPV_DecFrame(void *handle, SJ *stream, MPVFrameBuffers *buffers) {
    MPVContext *context = handle;
    u32 saved_gqr[8];
    int result;
    int initial_error_count;
    int initial_recovered_count;

    if (MPV_CheckHandle(context) != 0) {
        return MPV_ReportError(0, 0xFF030209);
    }
    UTY_SaveGqr(saved_gqr);
    MPVUMC_SetGqr();
    DCT_FsriSetGqr();
    if (context->stream_type == 2) {
        return MPVM2V_DecFrame(context, stream, buffers);
    }
    initial_error_count = context->error_info.error_count;
    initial_recovered_count = context->error_info.recovered_count;
    context->frame_buffers = *buffers;
    MPVUMC_InitOutRfb(context);
    MPVCMC_SetOutputStrides(context);
    MPVCMC_SetBlockCounts(context);

    result = MPVHDEC_DecPicture(context, stream);
    MPVUMC_Noop(context);
    *buffers->picture_info = context->condition_state.picture;
    buffers->error_count = context->error_info.error_count - initial_error_count;
    buffers->recovered_count = context->error_info.recovered_count - initial_recovered_count;
    UTY_RestoreGqr(saved_gqr);
    return result;
}

// MPV_FrmStub: empty in retail (single blr).
void MPV_FrmStub(void) {
}
