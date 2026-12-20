#include "sofdec/sfd_handle.h"

/* sfd_pl2.c (CRI SFD): standby, pause and channels. The library is compiled with deferred inlining, so
 * this file is in the opposite order of the retail code. */

extern void SFTIM_Pause(SfdHandle *handle, int state); /* SFTIM_Pause */

int SFPL2_Pause(SfdHandle *handle, int state);

int SFD_GetPaStat(SfdHandle *handle) {
    if (sflib_CheckHandle(handle) != 0) {
        sflib_RecordError(0, 0xFF000141);
        return 0;
    }
    return handle->paused;
}

int SFD_Pause(SfdHandle *handle, int pause) {
    int paused;
    int transition;
    int result;

    if (sflib_CheckHandle(handle) != 0) {
        return sflib_RecordError(0, 0xFF000142);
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
    result = SFPL2_Pause(handle, transition);
    handle->server_request = 1;
    return result;
}

static int sfpl2_PauseSub(SfdHandle *handle, int state) {
    int result;
    int error;

    if (handle->requested_state != 3 && handle->requested_state != 4) {
        result = 0;
    } else {
        SFTIM_Pause(handle, state);
        error = SFTRN_CallTrtTrif(handle, 7, 8, state, 0);
        result = 0;
        if (error != 0) {
            result = error;
        }
    }
    return result;
}

int SFPL2_Pause(SfdHandle *handle, int state) {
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

int SFD_Standby(SfdHandle *handle) {
    if (sflib_CheckHandle(handle) != 0) {
        return sflib_RecordError(0, 0xFF000143);
    }
    handle->requested_state = 3;
    return 0;
}

int SFPL2_Standby(SfdHandle *handle) {
    handle->requested_state = 3;
    return 0;
}

int SFD_SetAudioCh(SfdHandle *handle, int channel) {
    if (sflib_CheckHandle(handle) != 0) {
        return sflib_RecordError(0, 0xFF000145);
    }
    SFSET_SetCond(handle, 0x1E, channel);
    return 0;
}

int SFD_SetVideoCh(SfdHandle *handle, int channel) {
    if (sflib_CheckHandle(handle) != 0) {
        return sflib_RecordError(0, 0xFF000146);
    }
    SFSET_SetCond(handle, 0x1D, channel);
    return 0;
}
