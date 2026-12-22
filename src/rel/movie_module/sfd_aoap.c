#include "sofdec/sfd_handle.h"

/* sfd_aoap.c (CRI SFD): the transport of audio output. The library is compiled with deferred
 * inlining, so this file is in the opposite order of the retail code. */

int SFAOAP_Init(SfdHandle *handle);
int SFAOAP_Finish(SfdHandle *handle);
int SFAOAP_ExecServer(SfdHandle *handle);
int SFAOAP_Create(SfdHandle *handle);
int SFAOAP_Destroy(SfdHandle *handle);
int SFAOAP_Standby(SfdHandle *handle);
int SFAOAP_Start(SfdHandle *handle);
int SFAOAP_Stop(SfdHandle *handle);
int SFAOAP_Pause(SfdHandle *handle, int state);
int SFAOAP_GetWrite(SfdHandle *handle, void *transfer);
int SFAOAP_AddWrite(SfdHandle *handle, intptr_t parameter, int value);
int SFAOAP_GetRead(SfdHandle *handle, void *transfer);
int SFAOAP_AddRead(SfdHandle *handle, intptr_t parameter, int value);
int SFAOAP_Seek(SfdHandle *handle, intptr_t parameter, int value);

const SfdTransportInterface lbl_12_rodata_A80 = { /* SFD_tr_ao_auto_p */
    SFAOAP_Init, SFAOAP_Finish, SFAOAP_ExecServer, SFAOAP_Create, SFAOAP_Destroy,
    SFAOAP_Standby, SFAOAP_Start, SFAOAP_Stop, SFAOAP_Pause, SFAOAP_GetWrite,
    SFAOAP_AddWrite, SFAOAP_GetRead, SFAOAP_AddRead, SFAOAP_Seek
};

void SFD_SetOutPan(SfdHandle *handle, int channel, int pan) {
    SfdAudioOutput *output;

    if (sflib_CheckHandle(handle) != 0) {
        sflib_RecordError(0, 0xFF0001A1);
        return;
    }
    if (SFSET_GetCond(handle, 6) != 0) {
        output = handle->transports[7].context;
        output->set_pan(handle, channel, pan, output);
    }
}

int SFD_GetOutPan(SfdHandle *handle, int channel) {
    SfdAudioOutput *output;

    if (sflib_CheckHandle(handle) != 0) {
        sflib_RecordError(0, 0xFF0001A2);
        return 0;
    }
    if (SFSET_GetCond(handle, 6) == 0) {
        return 0;
    }
    output = handle->transports[7].context;
    return output->get_pan(handle, channel, output);
}

void SFD_SetOutVol(SfdHandle *handle, int volume) {
    SfdAudioOutput *output;

    if (sflib_CheckHandle(handle) != 0) {
        sflib_RecordError(0, 0xFF0001A3);
        return;
    }
    if (SFSET_GetCond(handle, 6) != 0) {
        output = handle->transports[7].context;
        output->set_volume(handle, volume, output);
    }
}

int SFD_GetOutVol(SfdHandle *handle) {
    SfdAudioOutput *output;

    if (sflib_CheckHandle(handle) != 0) {
        sflib_RecordError(0, 0xFF0001A4);
        return 0;
    }
    if (SFSET_GetCond(handle, 6) == 0) {
        return 0;
    }
    output = handle->transports[7].context;
    return output->get_volume(handle, output);
}

static int sfaoap_ChkRet(int value);

int SFAOAP_Init(SfdHandle *handle) {
    return 0;
}

int SFAOAP_Finish(SfdHandle *handle) {
    return 0;
}

int SFAOAP_ExecServer(SfdHandle *handle) {
    if (SFSET_GetCond(handle, 6) == 0) {
        return 0;
    }
    if (SFTRN_GetPrepFlg(handle, 7) != 1) {
        if (SFBUF_GetPrepFlg(handle, handle->transports[7].parameter_10) == 1) {
            SFTRN_SetPrepFlg(handle, 7, 1);
        }
    }
    if (SFTRN_GetTermFlg(handle, 7) != 1) {
        if (SFBUF_GetTermFlg(handle, handle->transports[7].parameter_10) == 1) {
            SFTRN_SetTermFlg(handle, 7, 1);
        }
    }
    return 0;
}

int SFAOAP_Create(SfdHandle *handle) {
    if (SFSET_GetCond(handle, 6) == 0) {
        return 0;
    }
    handle->transports[7].context = &handle->audio_output;
    return 0;
}

int SFAOAP_Destroy(SfdHandle *handle) {
    return 0;
}

int SFAOAP_Standby(SfdHandle *handle) {
    if (SFSET_GetCond(handle, 6) == 0) {
        return 0;
    }
    return sfaoap_ChkRet(SFTRN_CallTrtTrif(handle, 3, 5, 0, 0));
}

int SFAOAP_Start(SfdHandle *handle) {
    if (SFSET_GetCond(handle, 6) == 0) {
        return 0;
    }
    return sfaoap_ChkRet(SFTRN_CallTrtTrif(handle, 3, 6, 0, 0));
}

int SFAOAP_Stop(SfdHandle *handle) {
    if (SFSET_GetCond(handle, 6) == 0) {
        return 0;
    }
    return sfaoap_ChkRet(SFTRN_CallTrtTrif(handle, 3, 7, 0, 0));
}

int SFAOAP_Pause(SfdHandle *handle, int state) {
    if (SFSET_GetCond(handle, 6) == 0) {
        return 0;
    }
    return sfaoap_ChkRet(SFTRN_CallTrtTrif(handle, 3, 8, state, 0));
}

static int sfaoap_ChkRet(int value) {
    int result = 0;

    if (value != 0) {
        result = value;
    }
    return result;
}

int SFAOAP_GetWrite(SfdHandle *handle, void *transfer) {
    return sflib_RecordError(handle, 0xFF000A01);
}

int SFAOAP_AddWrite(SfdHandle *handle, intptr_t parameter, int value) {
    return sflib_RecordError(handle, 0xFF000A01);
}

int SFAOAP_GetRead(SfdHandle *handle, void *transfer) {
    return sflib_RecordError(handle, 0xFF000A01);
}

int SFAOAP_AddRead(SfdHandle *handle, intptr_t parameter, int value) {
    return sflib_RecordError(handle, 0xFF000A01);
}

int SFAOAP_Seek(SfdHandle *handle, intptr_t parameter, int value) {
    return 0;
}
