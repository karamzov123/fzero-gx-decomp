#include "sofdec/sfd_handle.h"

/* sfd_vom.c (CRI SFD): the transport of video frames that the game takes. The library is compiled with deferred
 * inlining, so this file is in the opposite order of the retail code. */

typedef struct SfdFrameTime SfdFrameTime;

extern int SFBUF_VfrmAddRead(SfdHandle *handle, int buffer, intptr_t amount);            /* SFBUF_VfrmAddRead */
extern int SFBUF_VfrmGetRead(SfdHandle *handle, int buffer, SfdFrameTime **frame); /* SFBUF_VfrmGetRead */
extern int SFTIM_IsVideoTerm(SfdHandle *handle);                                   /* SFTIM_IsVideoTerm */
extern int SFTIM_IsGetFrmTime(SfdHandle *handle, const SfdFrameTime *frame);        /* SFTIM_IsGetFrmTime */

int SFVOM_Init(SfdHandle *handle);
int SFVOM_Finish(SfdHandle *handle);
int SFVOM_ExecServer(SfdHandle *handle);
int SFVOM_Create(SfdHandle *handle);
int SFVOM_Destroy(SfdHandle *handle);
int SFVOM_Standby(SfdHandle *handle);
int SFVOM_Start(SfdHandle *handle);
int SFVOM_Stop(SfdHandle *handle);
int SFVOM_Pause(SfdHandle *handle, int state);
int SFVOM_GetWrite(SfdHandle *handle, void *transfer);
int SFVOM_AddWrite(SfdHandle *handle, intptr_t parameter, int value);
int SFVOM_GetRead(SfdHandle *handle, SfdFrameTime **frame);
int SFVOM_AddRead(SfdHandle *handle, intptr_t parameter, int value);
int SFVOM_Seek(SfdHandle *handle, intptr_t parameter, int value);

const SfdTransportInterface lbl_12_rodata_EC8 = { /* SFD_tr_vo_manu */
    SFVOM_Init, SFVOM_Finish, SFVOM_ExecServer, SFVOM_Create, SFVOM_Destroy,
    SFVOM_Standby, SFVOM_Start, SFVOM_Stop, SFVOM_Pause, SFVOM_GetWrite,
    SFVOM_AddWrite, (SfdTransportBufferFn)SFVOM_GetRead, SFVOM_AddRead, SFVOM_Seek
};

int SFVOM_Init(SfdHandle *handle) {
    return 0;
}

int SFVOM_Finish(SfdHandle *handle) {
    return 0;
}

int SFVOM_ExecServer(SfdHandle *handle) {
    int terminated;

    if (SFSET_GetCond(handle, 5) == 0) {
        return 0;
    }
    if (SFTRN_GetTermFlg(handle, 6) != 1 && SFBUF_GetTermFlg(handle, handle->transports[6].parameter_10) == 1) {
        if (SFSET_GetCond(handle, 15) == 0) {
            terminated = 1;
        } else if (SFTIM_IsVideoTerm(handle) == 0) {
            terminated = 0;
        } else {
            terminated = 1;
        }
        if (terminated != 0) {
            SFTRN_SetTermFlg(handle, 6, 1);
        }
    }
    if (SFTRN_GetPrepFlg(handle, 6) != 1 && SFBUF_GetPrepFlg(handle, handle->transports[6].parameter_10) == 1) {
        SFTRN_SetPrepFlg(handle, 6, 1);
    }
    return 0;
}

int SFVOM_Create(SfdHandle *handle) {
    return 0;
}

int SFVOM_Destroy(SfdHandle *handle) {
    return 0;
}

int SFVOM_Standby(SfdHandle *handle) {
    return 0;
}

int SFVOM_Start(SfdHandle *handle) {
    return 0;
}

int SFVOM_Stop(SfdHandle *handle) {
    return 0;
}

int SFVOM_Pause(SfdHandle *handle, int state) {
    return 0;
}

int SFVOM_GetWrite(SfdHandle *handle, void *transfer) {
    return sflib_RecordError(handle, 0xFF000701);
}

int SFVOM_AddWrite(SfdHandle *handle, intptr_t parameter, int value) {
    return sflib_RecordError(handle, 0xFF000701);
}

int SFVOM_GetRead(SfdHandle *handle, SfdFrameTime **frame) {
    u32 state;
    int result;

    state = handle->playback_state;
    if (state - 3 > 1) {
        *frame = 0;
        return 0;
    }
    result = SFBUF_VfrmGetRead(handle, handle->transports[6].parameter_10, frame);
    if (result != 0) {
        return result;
    }
    if (SFTIM_IsGetFrmTime(handle, *frame) == 0) {
        *frame = 0;
        return 0;
    }
    return 0;
}

int SFVOM_AddRead(SfdHandle *handle, intptr_t parameter, int value) {
    return SFBUF_VfrmAddRead(handle, handle->transports[6].parameter_10, parameter);
}

int SFVOM_Seek(SfdHandle *handle, intptr_t parameter, int value) {
    return 0;
}
