#include "sofdec/sfd_handle.h"

/* sfd_uo.c (CRI SFD): the transport of user output. The library is compiled with deferred
 * inlining, so this file is in the opposite order of the retail code. */

extern void fn_12_2269C(SfdHandle *handle, int buffer, int channel, SfdBufferChannel *config); /* SFBUF_SetUoch */

int fn_12_2FA88(SfdHandle *handle);
int fn_12_2FA80(SfdHandle *handle);
int fn_12_2F9E8(SfdHandle *handle);
int fn_12_2F970(SfdHandle *handle);
int fn_12_2F968(SfdHandle *handle);
int fn_12_2F960(SfdHandle *handle);
int fn_12_2F958(SfdHandle *handle);
int fn_12_2F950(SfdHandle *handle);
int fn_12_2F948(SfdHandle *handle, int state);
int fn_12_2F920(SfdHandle *handle, void *transfer);
int fn_12_2F8F8(SfdHandle *handle, int parameter, int value);
int fn_12_2F8D0(SfdHandle *handle, void *transfer);
int fn_12_2F8A8(SfdHandle *handle, int parameter, int value);
int fn_12_2F8A0(SfdHandle *handle, int parameter, int value);

const SfdTransportInterface lbl_12_rodata_E90 = { /* SFD_tr_uo */
    fn_12_2FA88, fn_12_2FA80, fn_12_2F9E8, fn_12_2F970, fn_12_2F968,
    fn_12_2F960, fn_12_2F958, fn_12_2F950, fn_12_2F948, fn_12_2F920,
    fn_12_2F8F8, fn_12_2F8D0, fn_12_2F8A8, fn_12_2F8A0
};

/* SFD_SetUsrSj */
int fn_12_2FA90(SfdHandle *handle, int channel, SJ *stream_joint, SfdBufferHandleFn callback) {
    SfdUserOutput *output;
    int buffer;

    if (fn_12_24990(handle) != 0) {
        return fn_12_24A88(0, 0xFF000191);
    }
    buffer = handle->transports[8].parameter_10;
    output = handle->transports[8].context;
    if (buffer == 8) {
        return fn_12_24A88(handle, 0xFF000602);
    }
    output->channels[channel].stream_joint = stream_joint;
    output->channels[channel].handle_callback = callback;
    output->channels[channel].object_callback = 0;
    output->channels[channel].object = 0;
    fn_12_2269C(handle, buffer, channel, &output->channels[channel]);
    return 0;
}

static void sfuo_InitCh(SfdHandle *handle, SfdUserOutput *output, int buffer);

/* SFUO_Init */
int fn_12_2FA88(SfdHandle *handle) {
    return 0;
}

/* SFUO_Finish */
int fn_12_2FA80(SfdHandle *handle) {
    return 0;
}

/* SFUO_ExecServer */
int fn_12_2F9E8(SfdHandle *handle) {
    if (fn_12_2F1D0(handle, 8) != 1 && fn_12_21D30(handle, handle->transports[8].parameter_10) == 1) {
        fn_12_2F1E0(handle, 8, 1);
    }
    if (fn_12_2F1F0(handle, 8) != 1 && fn_12_21D50(handle, handle->transports[8].parameter_10) == 1) {
        fn_12_2F200(handle, 8, 1);
    }
    return 0;
}

/* SFUO_Create */
int fn_12_2F970(SfdHandle *handle) {
    int buffer;

    handle->transports[8].context = &handle->user_output;
    buffer = handle->transports[8].parameter_10;
    handle->user_output.state = 0;
    sfuo_InitCh(handle, &handle->user_output, buffer);
    return 0;
}

static void sfuo_InitCh(SfdHandle *handle, SfdUserOutput *output, int buffer) {
    int i;

    for (i = 0; i < 3; i++) {
        SfdBufferChannel *channel = &output->channels[i];

        channel->stream_joint = 0;
        channel->handle_callback = 0;
        channel->object_callback = 0;
        channel->object = 0;
        fn_12_2269C(handle, buffer, i, channel);
    }
}

/* SFUO_Destroy */
int fn_12_2F968(SfdHandle *handle) {
    return 0;
}

/* SFUO_Standby */
int fn_12_2F960(SfdHandle *handle) {
    return 0;
}

/* SFUO_Start */
int fn_12_2F958(SfdHandle *handle) {
    return 0;
}

/* SFUO_Stop */
int fn_12_2F950(SfdHandle *handle) {
    return 0;
}

/* SFUO_Pause */
int fn_12_2F948(SfdHandle *handle, int state) {
    return 0;
}

/* SFUO_GetWrite */
int fn_12_2F920(SfdHandle *handle, void *transfer) {
    return fn_12_24A88(handle, 0xFF000601);
}

/* SFUO_AddWrite */
int fn_12_2F8F8(SfdHandle *handle, int parameter, int value) {
    return fn_12_24A88(handle, 0xFF000601);
}

/* SFUO_GetRead */
int fn_12_2F8D0(SfdHandle *handle, void *transfer) {
    return fn_12_24A88(handle, 0xFF000601);
}

/* SFUO_AddRead */
int fn_12_2F8A8(SfdHandle *handle, int parameter, int value) {
    return fn_12_24A88(handle, 0xFF000601);
}

/* SFUO_Seek */
int fn_12_2F8A0(SfdHandle *handle, int parameter, int value) {
    return 0;
}
