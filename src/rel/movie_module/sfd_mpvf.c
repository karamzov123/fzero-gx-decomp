#include "sofdec/sfd_mpv.h"

/* sfd_mpvf.c (CRI SFD): the frames of the video transport. The library is compiled with deferred
 * inlining, so this file is in the opposite order of the retail code. */

#define SFMPVF_WORK(handle) ((SfdMpvFrameWork *)(handle)->transports[2].context)

/* SFMPVF_TermDec */
void fn_12_2AC98(SfdHandle *handle) {
    SFMPVF_WORK(handle)->decoder_terminated = 1;
}

/* SFMPVF_IsTermDec */
int fn_12_2AC8C(SfdHandle *handle) {
    return SFMPVF_WORK(handle)->decoder_terminated;
}

/* SFMPVF_SetGopStat */
void fn_12_2AC80(SfdHandle *handle, int state) {
    SFMPVF_WORK(handle)->gop_state = state;
}

/* SFMPVF_GetNumFrm */
int fn_12_2ABF0(SfdHandle *handle) {
    SfdMpvFrameWork *work;
    SfdMpvFrame *frame;
    int count;
    int i;
    int token;

    fn_12_24970(&token);
    work = SFMPVF_WORK(handle);
    count = 0;
    frame = work->frames;
    for (i = 0; i < work->frame_count; i++, frame++) {
        if (frame->state == 2 || frame->state == 4) {
            count++;
        }
    }
    if (work->decoder_terminated == 1 && count == 0) {
        count = -1;
    }
    fn_12_24950(&token);
    return count;
}

/* SFMPVF_AllocFrm */
SfdMpvFrame *fn_12_2AB68(SfdHandle *handle) {
    int i;
    SfdMpvFrameWork *work;
    SfdMpvFrame *frame;
    int frame_count;
    int token;

    fn_12_24970(&token);
    work = SFMPVF_WORK(handle);
    frame_count = work->frame_count;
    frame = work->frames;
    for (i = 0; i < frame_count; i++, frame++) {
        if (frame->state == 0) {
            frame->state = 1;
            break;
        }
    }
    if (i == frame_count) {
        frame = 0;
    }
    fn_12_24950(&token);
    return frame;
}

/* SFMPVF_FreeFrm */
void fn_12_2AB54(SfdMpvFrame *frame) {
    if (frame != 0) {
        frame->state = 0;
    }
}

/* SFMPVF_StbyFrm */
void fn_12_2AB40(SfdMpvFrame *frame) {
    if (frame != 0) {
        frame->state = 2;
    }
}

/* SFMPVF_RefStbyFrm */
void fn_12_2AB2C(SfdMpvFrame *frame) {
    if (frame != 0) {
        frame->state = 4;
    }
}

/* SFMPVF_EndDrawFrm */
void fn_12_2AB00(SfdMpvFrame *frame) {
    if (frame != 0) {
        if (frame->state == 4) {
            frame->state = 3;
        } else {
            frame->state = 0;
        }
    }
}

/* SFMPVF_EndRefFrm */
void fn_12_2AAD4(SfdMpvFrame *frame) {
    if (frame != 0) {
        if (frame->state == 4) {
            frame->state = 2;
        } else {
            frame->state = 0;
        }
    }
}

static int sfmpvf_IsEarlier(SfdMpvFrame *frame, SfdMpvFrame *current) {
    if (current == 0) {
        return 1;
    }
    if (current->time_value > frame->time_value) {
        return 1;
    }
    return 0;
}

/* SFMPVF_HoldFrm */
SfdMpvFrame *fn_12_2A9DC(SfdHandle *handle, int *sole_frame) {
    SfdMpvFrame *selected;
    int ready_count;
    SfdMpvFrame *frame;
    SfdMpvFrameWork *work;
    int frame_count;
    int i;
    int token;

    fn_12_24970(&token);
    work = SFMPVF_WORK(handle);
    selected = 0;
    ready_count = 0;
    frame_count = work->frame_count;
    frame = work->frames;
    *sole_frame = 0;
    for (i = 0; i < frame_count; i++, frame++) {
        if (frame->state == 2 || frame->state == 4) {
            ready_count++;
            if (sfmpvf_IsEarlier(frame, selected)) {
                selected = frame;
            }
        }
    }
    if (ready_count == 1) {
        if (work->decoder_terminated != 0) {
            *sole_frame = 1;
        } else if (work->gop_state == 0) {
            selected = 0;
        }
    }
    fn_12_24950(&token);
    return selected;
}

int fn_12_2DEB0(SfdHandle *handle, int value, int scale); /* SFTIM_IsGetFrmTimeTunit */

/* SFMPVF_IsNextFrmReady */
int fn_12_2A85C(SfdHandle *handle) {
    SfdMpvFrame *second;
    int frame_count;
    int ready_count;
    SfdMpvFrame *frame;
    int token;
    SfdMpvFrame *first;
    SfdMpvFrameWork *work;
    int result;

    fn_12_24970(&token);
    work = SFMPVF_WORK(handle);
    second = 0;
    first = 0;
    ready_count = 0;
    frame_count = work->frame_count;
    frame = work->frames;
    for (; frame_count > 0; frame_count--, frame++) {
        if (frame->state == 2 || frame->state == 4) {
            ready_count++;
            if (sfmpvf_IsEarlier(frame, first)) {
                second = first;
                first = frame;
            } else if (sfmpvf_IsEarlier(frame, second)) {
                second = frame;
            }
        }
    }
    if (handle->playback_state != 4) {
        result = 0;
    } else if (ready_count <= 1) {
        result = 0;
    } else if (ready_count == 2 && work->decoder_terminated == 0) {
        result = 0;
    } else if (fn_12_2D73C(handle, 15) == 0) {
        result = 1;
    } else if (fn_12_2DEB0(handle, second->time_value, second->time_scale) != 0) {
        result = 1;
    } else {
        result = 0;
    }
    fn_12_24950(&token);
    return result;
}
