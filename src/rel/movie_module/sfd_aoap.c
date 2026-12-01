#include "sofdec/sfd_handle.h"

/* sfd_aoap.c (CRI SFD): the transport of audio output. The library is compiled with deferred
 * inlining, so this file is in the opposite order of the retail code. */

int fn_12_219E0(SfdHandle *handle);
int fn_12_219D8(SfdHandle *handle);
int fn_12_21924(SfdHandle *handle);
int fn_12_218D8(SfdHandle *handle);
int fn_12_218D0(SfdHandle *handle);
int fn_12_21864(SfdHandle *handle);
int fn_12_217F8(SfdHandle *handle);
int fn_12_2178C(SfdHandle *handle);
int fn_12_21714(SfdHandle *handle, int state);
int fn_12_216EC(SfdHandle *handle, void *transfer);
int fn_12_216C4(SfdHandle *handle, int parameter, int value);
int fn_12_2169C(SfdHandle *handle, void *transfer);
int fn_12_21674(SfdHandle *handle, int parameter, int value);
int fn_12_2166C(SfdHandle *handle, int parameter, int value);

const SfdTransportInterface lbl_12_rodata_A80 = { /* SFD_tr_ao_auto_p */
    fn_12_219E0, fn_12_219D8, fn_12_21924, fn_12_218D8, fn_12_218D0,
    fn_12_21864, fn_12_217F8, fn_12_2178C, fn_12_21714, fn_12_216EC,
    fn_12_216C4, fn_12_2169C, fn_12_21674, fn_12_2166C
};

/* SFD_SetOutPan */
void fn_12_21B70(SfdHandle *handle, int channel, int pan) {
    SfdAudioOutput *output;

    if (fn_12_24990(handle) != 0) {
        fn_12_24A88(0, 0xFF0001A1);
        return;
    }
    if (fn_12_2D73C(handle, 6) != 0) {
        output = handle->transports[7].context;
        output->set_pan(handle, channel, pan, output);
    }
}

/* SFD_GetOutPan */
int fn_12_21AE4(SfdHandle *handle, int channel) {
    SfdAudioOutput *output;

    if (fn_12_24990(handle) != 0) {
        fn_12_24A88(0, 0xFF0001A2);
        return 0;
    }
    if (fn_12_2D73C(handle, 6) == 0) {
        return 0;
    }
    output = handle->transports[7].context;
    return output->get_pan(handle, channel, output);
}

/* SFD_SetOutVol */
void fn_12_21A64(SfdHandle *handle, int volume) {
    SfdAudioOutput *output;

    if (fn_12_24990(handle) != 0) {
        fn_12_24A88(0, 0xFF0001A3);
        return;
    }
    if (fn_12_2D73C(handle, 6) != 0) {
        output = handle->transports[7].context;
        output->set_volume(handle, volume, output);
    }
}

/* SFD_GetOutVol */
int fn_12_219E8(SfdHandle *handle) {
    SfdAudioOutput *output;

    if (fn_12_24990(handle) != 0) {
        fn_12_24A88(0, 0xFF0001A4);
        return 0;
    }
    if (fn_12_2D73C(handle, 6) == 0) {
        return 0;
    }
    output = handle->transports[7].context;
    return output->get_volume(handle, output);
}

static int sfaoap_ChkRet(int value);

/* SFAOAP_Init */
int fn_12_219E0(SfdHandle *handle) {
    return 0;
}

/* SFAOAP_Finish */
int fn_12_219D8(SfdHandle *handle) {
    return 0;
}

/* SFAOAP_ExecServer */
int fn_12_21924(SfdHandle *handle) {
    if (fn_12_2D73C(handle, 6) == 0) {
        return 0;
    }
    if (fn_12_2F1F0(handle, 7) != 1) {
        if (fn_12_21D50(handle, handle->transports[7].parameter_10) == 1) {
            fn_12_2F200(handle, 7, 1);
        }
    }
    if (fn_12_2F1D0(handle, 7) != 1) {
        if (fn_12_21D30(handle, handle->transports[7].parameter_10) == 1) {
            fn_12_2F1E0(handle, 7, 1);
        }
    }
    return 0;
}

/* SFAOAP_Create */
int fn_12_218D8(SfdHandle *handle) {
    if (fn_12_2D73C(handle, 6) == 0) {
        return 0;
    }
    handle->transports[7].context = &handle->audio_output;
    return 0;
}

/* SFAOAP_Destroy */
int fn_12_218D0(SfdHandle *handle) {
    return 0;
}

/* SFAOAP_Standby */
int fn_12_21864(SfdHandle *handle) {
    if (fn_12_2D73C(handle, 6) == 0) {
        return 0;
    }
    return sfaoap_ChkRet(fn_12_2F210(handle, 3, 5, 0, 0));
}

/* SFAOAP_Start */
int fn_12_217F8(SfdHandle *handle) {
    if (fn_12_2D73C(handle, 6) == 0) {
        return 0;
    }
    return sfaoap_ChkRet(fn_12_2F210(handle, 3, 6, 0, 0));
}

/* SFAOAP_Stop */
int fn_12_2178C(SfdHandle *handle) {
    if (fn_12_2D73C(handle, 6) == 0) {
        return 0;
    }
    return sfaoap_ChkRet(fn_12_2F210(handle, 3, 7, 0, 0));
}

/* SFAOAP_Pause */
int fn_12_21714(SfdHandle *handle, int state) {
    if (fn_12_2D73C(handle, 6) == 0) {
        return 0;
    }
    return sfaoap_ChkRet(fn_12_2F210(handle, 3, 8, state, 0));
}

static int sfaoap_ChkRet(int value) {
    int result = 0;

    if (value != 0) {
        result = value;
    }
    return result;
}

/* SFAOAP_GetWrite */
int fn_12_216EC(SfdHandle *handle, void *transfer) {
    return fn_12_24A88(handle, 0xFF000A01);
}

/* SFAOAP_AddWrite */
int fn_12_216C4(SfdHandle *handle, int parameter, int value) {
    return fn_12_24A88(handle, 0xFF000A01);
}

/* SFAOAP_GetRead */
int fn_12_2169C(SfdHandle *handle, void *transfer) {
    return fn_12_24A88(handle, 0xFF000A01);
}

/* SFAOAP_AddRead */
int fn_12_21674(SfdHandle *handle, int parameter, int value) {
    return fn_12_24A88(handle, 0xFF000A01);
}

/* SFAOAP_Seek */
int fn_12_2166C(SfdHandle *handle, int parameter, int value) {
    return 0;
}
