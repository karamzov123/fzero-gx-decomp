#include "types.h"
#include "sofdec/sj.h"
#include "sofdec/uty_ppc.h"
#include "sofdec/mpv_context.h"

extern int MPV_GoNextDelimSj(SJ *sj);
extern int MPV_MoveChunk(SJ *sj, int count, int size);

void MPV_SkipToFrame(void *handle, SJ *sj) {
    MPVContext *mpv = handle;
    u32 state;

    if (MPV_CheckHandle(mpv)) {
        MPV_ReportError(0, 0xFF03020A);
        return;
    }

    state = 0xFF030305;
    for (;;) {
        int r = MPV_GoNextDelimSj(sj);

        if (r == 0) {
            break;
        }
        if (r & 0xcc) {
            state = 0;
            break;
        }
        if (MPV_MoveChunk(sj, 1, 4) != 4) {
            break;
        }
    }

    MPV_ReportError(mpv, state);
}

extern int MPVHDEC_DecPicture(MPVContext *context, SJ *stream);

extern int MPVM2V_DecFrame(MPVContext *context, SJ *stream, MPVFrameBuffers *buffers);

extern void fn_12_12564(void);

extern void fn_12_52E8(void);

extern void MPVUMC_InitOutRfb(MPVContext *context);

extern void MPV_CMC_SetOutputStrides(MPVContext *context);

extern void MPV_CMC_SetBlockCounts(MPVContext *context);

extern void MPVUMC_Noop(MPVContext *context);

int MPV_DecFrame(void *handle, SJ *stream, MPVFrameBuffers *buffers) {
    MPVContext *context = handle;
    u32 saved_gqr[8];
    int result;
    int initial_decoded;
    int initial_skipped;

    if (MPV_CheckHandle(context) != 0) {
        return MPV_ReportError(0, 0xFF030209);
    }
    fn_12_33698(saved_gqr);
    fn_12_12564();
    fn_12_52E8();
    if (context->field_12D4 == 2) {
        return MPVM2V_DecFrame(context, stream, buffers);
    }
    initial_decoded = context->error_info.decoded_count;
    initial_skipped = context->error_info.skipped_count;
    context->frame_buffers = *buffers;
    MPVUMC_InitOutRfb(context);
    MPV_CMC_SetOutputStrides(context);
    MPV_CMC_SetBlockCounts(context);

    result = MPVHDEC_DecPicture(context, stream);
    MPVUMC_Noop(context);
    *buffers->picture_info = context->condition_state.picture;
    buffers->decoded_dct_count = context->error_info.decoded_count - initial_decoded;
    buffers->skipped_dct_count = context->error_info.skipped_count - initial_skipped;
    fn_12_33664(saved_gqr);
    return result;
}

// MPV_FrmStub: empty in retail (single blr).
void MPV_FrmStub(void) {
}
