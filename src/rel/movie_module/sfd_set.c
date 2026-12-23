#include "sofdec/sfd_handle.h"

/* sfd_set.c (CRI SFD): conditions and information. The library is compiled with deferred inlining, so
 * this file is in the opposite order of the retail code. */

void SFSET_SetCond(SfdHandle *handle, int condition, int value);

int SFD_GetHnStat(SfdHandle *handle) {
    if (sflib_CheckHandle(handle) != 0) {
        sflib_RecordError(0, 0xFF000111);
    }
    return handle->playback_state;
}

static int sfset_CanSet(SfdHandle *handle, int condition, int value) {
    if (condition == 6 && value == 1 && SFTRN_IsSetup(handle, 3) == 0) {
        return 0;
    }
    if (condition == 5 && value == 1 && SFTRN_IsSetup(handle, 2) == 0) {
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
            SFSET_SetCond(handle, condition, value);
        }
    }
    lbl_12_bss_7C64.default_conditions[condition] = value;
}

int SFD_SetCond(SfdHandle *handle, int condition, int value) {
    if (handle == 0) {
        sfset_SetCondAll(condition, value);
    } else {
        if (sflib_CheckHandle(handle) != 0) {
            return sflib_RecordError(0, 0xFF000112);
        }
        SFSET_SetCond(handle, condition, value);
        sfset_SetCondDef(handle, condition, value);
    }
    return 0;
}

void SFSET_SetCond(SfdHandle *handle, int condition, int value) {
    if (sfset_CanSet(handle, condition, value) != 0) {
        handle->conditions_primary[condition] = value;
    }
}

int SFD_GetCond(SfdHandle *handle, int condition, int *value) {
    if (handle == 0) {
        *value = lbl_12_bss_7C64.default_conditions[condition];
    } else {
        if (sflib_CheckHandle(handle) != 0) {
            return sflib_RecordError(0, 0xFF000113);
        }
        *value = handle->conditions_primary[condition];
    }
    return 0;
}

int SFSET_GetCond(SfdHandle *handle, int condition) {
    return handle->conditions_primary[condition];
}

/* SFD_GetHdrInf */
int SFD_GetPlaybackSettings(SfdHandle *handle, SfdPlaybackSettings *output) {
    if (sflib_CheckHandle(handle) != 0) {
        return sflib_RecordError(0, 0xFF000114);
    }
    *output = handle->playback_settings;
    return 0;
}

int SFD_GetPlyInf(SfdHandle *handle, SfdPlaybackRuntime *output) {
    if (sflib_CheckHandle(handle) != 0) {
        return sflib_RecordError(0, 0xFF000119);
    }
    *output = handle->playback_runtime;
    return 0;
}

int SFD_GetTrHn(SfdHandle *handle, int transport, void **output) {
    void *context;

    if (sflib_CheckHandle(handle) != 0) {
        return sflib_RecordError(0, 0xFF000117);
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
int SFD_GetRawHeader(SfdHandle *handle, void **data, u32 *size) {
    if (sflib_CheckHandle(handle) != 0) {
        return sflib_RecordError(0, 0xFF00011C);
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
