#include "sofdec/sfd_handle.h"

/* sfd_uo.c (CRI SFD): the transport of user output. The library is compiled with deferred
 * inlining, so this file is in the opposite order of the retail code. */

extern void SFBUF_SetUoch(SfdHandle *handle, int buffer, int channel, SfdBufferChannel *config); /* SFBUF_SetUoch */

int SFUO_Init(SfdHandle *handle);
int SFUO_Finish(SfdHandle *handle);
int SFUO_ExecServer(SfdHandle *handle);
int SFUO_Create(SfdHandle *handle);
int SFUO_Destroy(SfdHandle *handle);
int SFUO_Standby(SfdHandle *handle);
int SFUO_Start(SfdHandle *handle);
int SFUO_Stop(SfdHandle *handle);
int SFUO_Pause(SfdHandle *handle, int state);
int SFUO_GetWrite(SfdHandle *handle, void *transfer);
int SFUO_AddWrite(SfdHandle *handle, intptr_t parameter, int value);
int SFUO_GetRead(SfdHandle *handle, void *transfer);
int SFUO_AddRead(SfdHandle *handle, intptr_t parameter, int value);
int SFUO_Seek(SfdHandle *handle, intptr_t parameter, int value);

const SfdTransportInterface lbl_12_rodata_E90 = { /* SFD_tr_uo */
    SFUO_Init, SFUO_Finish, SFUO_ExecServer, SFUO_Create, SFUO_Destroy,
    SFUO_Standby, SFUO_Start, SFUO_Stop, SFUO_Pause, SFUO_GetWrite,
    SFUO_AddWrite, SFUO_GetRead, SFUO_AddRead, SFUO_Seek
};

int SFD_SetUsrSj(SfdHandle *handle, int channel, SJ *stream_joint, SfdBufferHandleFn callback) {
    SfdUserOutput *output;
    int buffer;

    if (sflib_CheckHandle(handle) != 0) {
        return sflib_RecordError(0, 0xFF000191);
    }
    buffer = handle->transports[8].parameter_10;
    output = handle->transports[8].context;
    if (buffer == 8) {
        return sflib_RecordError(handle, 0xFF000602);
    }
    output->channels[channel].stream_joint = stream_joint;
    output->channels[channel].handle_callback = callback;
    output->channels[channel].object_callback = 0;
    output->channels[channel].object = 0;
    SFBUF_SetUoch(handle, buffer, channel, &output->channels[channel]);
    return 0;
}

static void sfuo_InitCh(SfdHandle *handle, SfdUserOutput *output, int buffer);

int SFUO_Init(SfdHandle *handle) {
    return 0;
}

int SFUO_Finish(SfdHandle *handle) {
    return 0;
}

int SFUO_ExecServer(SfdHandle *handle) {
    if (SFTRN_GetTermFlg(handle, 8) != 1 && SFBUF_GetTermFlg(handle, handle->transports[8].parameter_10) == 1) {
        SFTRN_SetTermFlg(handle, 8, 1);
    }
    if (SFTRN_GetPrepFlg(handle, 8) != 1 && SFBUF_GetPrepFlg(handle, handle->transports[8].parameter_10) == 1) {
        SFTRN_SetPrepFlg(handle, 8, 1);
    }
    return 0;
}

int SFUO_Create(SfdHandle *handle) {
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
        SFBUF_SetUoch(handle, buffer, i, channel);
    }
}

int SFUO_Destroy(SfdHandle *handle) {
    return 0;
}

int SFUO_Standby(SfdHandle *handle) {
    return 0;
}

int SFUO_Start(SfdHandle *handle) {
    return 0;
}

int SFUO_Stop(SfdHandle *handle) {
    return 0;
}

int SFUO_Pause(SfdHandle *handle, int state) {
    return 0;
}

int SFUO_GetWrite(SfdHandle *handle, void *transfer) {
    return sflib_RecordError(handle, 0xFF000601);
}

int SFUO_AddWrite(SfdHandle *handle, intptr_t parameter, int value) {
    return sflib_RecordError(handle, 0xFF000601);
}

int SFUO_GetRead(SfdHandle *handle, void *transfer) {
    return sflib_RecordError(handle, 0xFF000601);
}

int SFUO_AddRead(SfdHandle *handle, intptr_t parameter, int value) {
    return sflib_RecordError(handle, 0xFF000601);
}

int SFUO_Seek(SfdHandle *handle, intptr_t parameter, int value) {
    return 0;
}
