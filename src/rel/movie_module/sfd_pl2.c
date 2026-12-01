#include "sofdec/sfd_handle.h"

/* sfd_pl2.c (CRI SFD): standby, pause and channels. The library is compiled with deferred inlining, so
 * this file is in the opposite order of the retail code. */

extern void fn_12_2DFF0(SfdHandle *handle, int state); /* SFTIM_Pause */

int fn_12_2ADDC(SfdHandle *handle, int state);

/* SFD_GetPaStat */
int fn_12_2B138(SfdHandle *handle) {
    if (fn_12_24990(handle) != 0) {
        fn_12_24A88(0, 0xFF000141);
        return 0;
    }
    return handle->paused;
}

/* SFD_Pause */
int fn_12_2AF5C(SfdHandle *handle, int pause) {
    int paused;
    int transition;
    int result;

    if (fn_12_24990(handle) != 0) {
        return fn_12_24A88(0, 0xFF000142);
    }
    paused = handle->paused;
    if (pause == 0) {
        if (paused == 0) {
            return 0;
        }
        transition = 0;
    } else {
        if (paused == 0) {
            transition = 1;
        } else {
            transition = 2;
        }
    }
    handle->paused = pause;
    result = fn_12_2ADDC(handle, transition);
    handle->server_request = 1;
    return result;
}

static int sfpl2_PauseSub(SfdHandle *handle, int state) {
    int result;
    int error;

    if (handle->requested_state != 3 && handle->requested_state != 4) {
        result = 0;
    } else {
        fn_12_2DFF0(handle, state);
        error = fn_12_2F210(handle, 7, 8, state, 0);
        result = 0;
        if (error != 0) {
            result = error;
        }
    }
    return result;
}

/* SFPL2_Pause */
int fn_12_2ADDC(SfdHandle *handle, int state) {
    int result = 0;

    switch (state) {
    case 2:
        if (handle->playback_state == 4) {
            result = sfpl2_PauseSub(handle, 2);
        }
        break;
    case 1:
        if (handle->pause_count++ == 0) {
            result = sfpl2_PauseSub(handle, 1);
        }
        break;
    case 0:
        if (--handle->pause_count == 0) {
            result = sfpl2_PauseSub(handle, 0);
        }
        break;
    }
    return result;
}

/* SFD_Standby */
int fn_12_2AD88(SfdHandle *handle) {
    if (fn_12_24990(handle) != 0) {
        return fn_12_24A88(0, 0xFF000143);
    }
    handle->requested_state = 3;
    return 0;
}

/* SFPL2_Standby */
int fn_12_2AD78(SfdHandle *handle) {
    handle->requested_state = 3;
    return 0;
}

/* SFD_SetAudioCh */
int fn_12_2AD10(SfdHandle *handle, int channel) {
    if (fn_12_24990(handle) != 0) {
        return fn_12_24A88(0, 0xFF000145);
    }
    fn_12_2D7DC(handle, 0x1E, channel);
    return 0;
}

/* SFD_SetVideoCh */
int fn_12_2ACA8(SfdHandle *handle, int channel) {
    if (fn_12_24990(handle) != 0) {
        return fn_12_24A88(0, 0xFF000146);
    }
    fn_12_2D7DC(handle, 0x1D, channel);
    return 0;
}
