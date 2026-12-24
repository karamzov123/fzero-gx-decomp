#include "sofdec/sfd_handle.h"

/* sfd_mpvf.c (CRI SFD): the frames of the video transport. The library is compiled with deferred
 * inlining, so this file is in the opposite order of the retail code. */

#define SFMPVF_WORK(handle) ((SfdMpvFrameWork *)(handle)->transports[2].context)

void SFMPVF_TermDec(SfdHandle *handle) {
    SFMPVF_WORK(handle)->decoder_terminated = 1;
}

int SFMPVF_IsTermDec(SfdHandle *handle) {
    return SFMPVF_WORK(handle)->decoder_terminated;
}

void SFMPVF_SetGopStat(SfdHandle *handle, int state) {
    SFMPVF_WORK(handle)->gop_state = state;
}

int SFMPVF_GetNumFrm(SfdHandle *handle) {
    SfdMpvFrameWork *work;
    SfdMpvFrame *frame;
    int count;
    int i;
    int token;

    SFLIB_LockCs(&token);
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
    SFLIB_UnlockCs(&token);
    return count;
}

SfdMpvFrame *SFMPVF_AllocFrm(SfdHandle *handle) {
    int i;
    SfdMpvFrameWork *work;
    SfdMpvFrame *frame;
    int frame_count;
    int token;

    SFLIB_LockCs(&token);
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
    SFLIB_UnlockCs(&token);
    return frame;
}

void SFMPVF_FreeFrm(SfdMpvFrame *frame) {
    if (frame != 0) {
        frame->state = 0;
    }
}

void SFMPVF_StbyFrm(SfdMpvFrame *frame) {
    if (frame != 0) {
        frame->state = 2;
    }
}

void SFMPVF_RefStbyFrm(SfdMpvFrame *frame) {
    if (frame != 0) {
        frame->state = 4;
    }
}

void SFMPVF_EndDrawFrm(SfdMpvFrame *frame) {
    if (frame != 0) {
        if (frame->state == 4) {
            frame->state = 3;
        } else {
            frame->state = 0;
        }
    }
}

void SFMPVF_EndRefFrm(SfdMpvFrame *frame) {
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

SfdMpvFrame *SFMPVF_HoldFrm(SfdHandle *handle, int *last_frame) {
    SfdMpvFrame *selected;
    int ready_count;
    SfdMpvFrame *frame;
    SfdMpvFrameWork *work;
    int frame_count;
    int i;
    int token;

    SFLIB_LockCs(&token);
    work = SFMPVF_WORK(handle);
    selected = 0;
    ready_count = 0;
    frame_count = work->frame_count;
    frame = work->frames;
    *last_frame = 0;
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
            *last_frame = 1;
        } else if (work->gop_state == 0) {
            selected = 0;
        }
    }
    SFLIB_UnlockCs(&token);
    return selected;
}

int SFTIM_IsGetFrmTimeTunit(SfdHandle *handle, int value, int scale); /* SFTIM_IsGetFrmTimeTunit */

int SFMPVF_IsNextFrmReady(SfdHandle *handle) {
    SfdMpvFrame *second;
    int frame_count;
    int ready_count;
    SfdMpvFrame *frame;
    int token;
    SfdMpvFrame *first;
    SfdMpvFrameWork *work;
    int result;

    SFLIB_LockCs(&token);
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
    } else if (SFSET_GetCond(handle, 15) == 0) {
        result = 1;
    } else if (SFTIM_IsGetFrmTimeTunit(handle, second->time_value, second->time_scale) != 0) {
        result = 1;
    } else {
        result = 0;
    }
    SFLIB_UnlockCs(&token);
    return result;
}
