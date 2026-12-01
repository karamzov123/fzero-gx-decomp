#include "sofdec/sfd_handle.h"

/* sfd_vom.c (CRI SFD): the transport of video frames that the game takes. The library is compiled with deferred
 * inlining, so this file is in the opposite order of the retail code. */

typedef struct SfdFrameTime SfdFrameTime;

extern int fn_12_21D70(SfdHandle *handle, int buffer, int amount);            /* SFBUF_VfrmAddRead */
extern int fn_12_21DD4(SfdHandle *handle, int buffer, SfdFrameTime **frame); /* SFBUF_VfrmGetRead */
extern int fn_12_2DABC(SfdHandle *handle);                                   /* SFTIM_IsVideoTerm */
extern int fn_12_2DEF0(SfdHandle *handle, const SfdFrameTime *frame);        /* SFTIM_IsGetFrmTime */

int fn_12_2FD94(SfdHandle *handle);
int fn_12_2FD8C(SfdHandle *handle);
int fn_12_2FC98(SfdHandle *handle);
int fn_12_2FC90(SfdHandle *handle);
int fn_12_2FC88(SfdHandle *handle);
int fn_12_2FC80(SfdHandle *handle);
int fn_12_2FC78(SfdHandle *handle);
int fn_12_2FC70(SfdHandle *handle);
int fn_12_2FC68(SfdHandle *handle, int state);
int fn_12_2FC40(SfdHandle *handle, void *transfer);
int fn_12_2FC18(SfdHandle *handle, int parameter, int value);
int fn_12_2FB84(SfdHandle *handle, SfdFrameTime **frame);
int fn_12_2FB5C(SfdHandle *handle, int parameter, int value);
int fn_12_2FB54(SfdHandle *handle, int parameter, int value);

const SfdTransportInterface lbl_12_rodata_EC8 = { /* SFD_tr_vo_manu */
    fn_12_2FD94, fn_12_2FD8C, fn_12_2FC98, fn_12_2FC90, fn_12_2FC88,
    fn_12_2FC80, fn_12_2FC78, fn_12_2FC70, fn_12_2FC68, fn_12_2FC40,
    fn_12_2FC18, (SfdTransportBufferFn)fn_12_2FB84, fn_12_2FB5C, fn_12_2FB54
};

/* SFVOM_Init */
int fn_12_2FD94(SfdHandle *handle) {
    return 0;
}

/* SFVOM_Finish */
int fn_12_2FD8C(SfdHandle *handle) {
    return 0;
}

/* SFVOM_ExecServer */
int fn_12_2FC98(SfdHandle *handle) {
    int terminated;

    if (fn_12_2D73C(handle, 5) == 0) {
        return 0;
    }
    if (fn_12_2F1D0(handle, 6) != 1 && fn_12_21D30(handle, handle->transports[6].parameter_10) == 1) {
        if (fn_12_2D73C(handle, 15) == 0) {
            terminated = 1;
        } else if (fn_12_2DABC(handle) == 0) {
            terminated = 0;
        } else {
            terminated = 1;
        }
        if (terminated != 0) {
            fn_12_2F1E0(handle, 6, 1);
        }
    }
    if (fn_12_2F1F0(handle, 6) != 1 && fn_12_21D50(handle, handle->transports[6].parameter_10) == 1) {
        fn_12_2F200(handle, 6, 1);
    }
    return 0;
}

/* SFVOM_Create */
int fn_12_2FC90(SfdHandle *handle) {
    return 0;
}

/* SFVOM_Destroy */
int fn_12_2FC88(SfdHandle *handle) {
    return 0;
}

/* SFVOM_Standby */
int fn_12_2FC80(SfdHandle *handle) {
    return 0;
}

/* SFVOM_Start */
int fn_12_2FC78(SfdHandle *handle) {
    return 0;
}

/* SFVOM_Stop */
int fn_12_2FC70(SfdHandle *handle) {
    return 0;
}

/* SFVOM_Pause */
int fn_12_2FC68(SfdHandle *handle, int state) {
    return 0;
}

/* SFVOM_GetWrite */
int fn_12_2FC40(SfdHandle *handle, void *transfer) {
    return fn_12_24A88(handle, 0xFF000701);
}

/* SFVOM_AddWrite */
int fn_12_2FC18(SfdHandle *handle, int parameter, int value) {
    return fn_12_24A88(handle, 0xFF000701);
}

/* SFVOM_GetRead */
int fn_12_2FB84(SfdHandle *handle, SfdFrameTime **frame) {
    u32 state;
    int result;

    state = handle->playback_state;
    if (state - 3 > 1) {
        *frame = 0;
        return 0;
    }
    result = fn_12_21DD4(handle, handle->transports[6].parameter_10, frame);
    if (result != 0) {
        return result;
    }
    if (fn_12_2DEF0(handle, *frame) == 0) {
        *frame = 0;
        return 0;
    }
    return 0;
}

/* SFVOM_AddRead */
int fn_12_2FB5C(SfdHandle *handle, int parameter, int value) {
    return fn_12_21D70(handle, handle->transports[6].parameter_10, parameter);
}

/* SFVOM_Seek */
int fn_12_2FB54(SfdHandle *handle, int parameter, int value) {
    return 0;
}
