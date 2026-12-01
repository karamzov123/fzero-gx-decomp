#include "sofdec/sfd_handle.h"

/* sfd_set.c (CRI SFD): conditions and information. The library is compiled with deferred inlining, so
 * this file is in the opposite order of the retail code. */

void fn_12_2D7DC(SfdHandle *handle, int condition, int value);

/* SFD_GetHnStat */
int fn_12_2DA6C(SfdHandle *handle) {
    if (fn_12_24990(handle) != 0) {
        fn_12_24A88(0, 0xFF000111);
    }
    return handle->playback_state;
}

static int sfset_CanSet(SfdHandle *handle, int condition, int value) {
    if (condition == 6 && value == 1 && fn_12_2F1B4(handle, 3) == 0) {
        return 0;
    }
    if (condition == 5 && value == 1 && fn_12_2F1B4(handle, 2) == 0) {
        return 0;
    }
    return 1;
}

static void sfset_SetCondDef(SfdHandle *handle, int condition, int value) {
    if (sfset_CanSet(handle, condition, value) != 0) {
        handle->conditions_secondary[condition] = value;
    }
}

static void sfset_SetCondAll(int condition, int value) {
    SfdHandle **slot;
    int i;
    SfdHandle *handle;

    slot = lbl_12_bss_7C64.handles;
    for (i = 0; i < 8; i++, slot++) {
        handle = *slot;
        if (handle != 0) {
            fn_12_2D7DC(handle, condition, value);
        }
    }
    lbl_12_bss_7C64.default_conditions[condition] = value;
}

/* SFD_SetCond */
int fn_12_2D888(SfdHandle *handle, int condition, int value) {
    if (handle == 0) {
        sfset_SetCondAll(condition, value);
    } else {
        if (fn_12_24990(handle) != 0) {
            return fn_12_24A88(0, 0xFF000112);
        }
        fn_12_2D7DC(handle, condition, value);
        sfset_SetCondDef(handle, condition, value);
    }
    return 0;
}

/* SFSET_SetCond */
void fn_12_2D7DC(SfdHandle *handle, int condition, int value) {
    if (sfset_CanSet(handle, condition, value) != 0) {
        handle->conditions_primary[condition] = value;
    }
}

/* SFD_GetCond */
int fn_12_2D74C(SfdHandle *handle, int condition, int *value) {
    if (handle == 0) {
        *value = lbl_12_bss_7C64.default_conditions[condition];
    } else {
        if (fn_12_24990(handle) != 0) {
            return fn_12_24A88(0, 0xFF000113);
        }
        *value = handle->conditions_primary[condition];
    }
    return 0;
}

/* SFSET_GetCond */
int fn_12_2D73C(SfdHandle *handle, int condition) {
    return handle->conditions_primary[condition];
}

/* SFD_GetHdrInf */
int fn_12_2D664(SfdHandle *handle, SfdPlaybackSettings *output) {
    if (fn_12_24990(handle) != 0) {
        return fn_12_24A88(0, 0xFF000114);
    }
    *output = handle->playback_settings;
    return 0;
}

/* SFD_GetPlyInf */
int fn_12_2D58C(SfdHandle *handle, SfdPlaybackRuntime *output) {
    if (fn_12_24990(handle) != 0) {
        return fn_12_24A88(0, 0xFF000119);
    }
    *output = handle->playback_runtime;
    return 0;
}

/* SFD_GetTrHn */
int fn_12_2D500(SfdHandle *handle, int transport, void **output) {
    void *context;

    if (fn_12_24990(handle) != 0) {
        return fn_12_24A88(0, 0xFF000117);
    }
    context = handle->transports[transport].context;
    if (context == 0) {
        *output = 0;
    } else {
        *output = *(void **)context;
    }
    return 0;
}

/* Takes the raw bytes of the Sofdec header. */
int fn_12_2D470(SfdHandle *handle, u8 **data, int *size) {
    if (fn_12_24990(handle) != 0) {
        return fn_12_24A88(0, 0xFF00011C);
    }
    if (handle->header_state.processed != 0) {
        *data = handle->header_state.raw_header;
        *size = handle->header_state.raw_header_size;
    } else {
        *data = 0;
        *size = 0;
    }
    return 0;
}
