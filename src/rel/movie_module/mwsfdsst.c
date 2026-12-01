#include "sofdec/mwply.h"

/* mwsfdsst.c (CRI MWPLY): the sound stream of a player. The library is compiled with deferred
 * inlining, so this file is in the opposite order of the retail code. */

extern int fn_12_26734(SfdHandle *sfd, int element_id, SJ *stream, int channel, int flags); /* SFD_SetElementOutSj */

MwsStManager lbl_12_data_E90 = {0, 0}; /* mwsstmng */

static int mwsst_IsValid(MwsStHandle *handle) {
    if (lbl_12_data_E90.interface == 0) {
        return 0;
    }
    if (handle->active != 1) {
        return 0;
    }
    if (handle->backend == 0) {
        return 0;
    }
    return 1;
}

void MWSST_StartSj(MwsStHandle *handle) {
    if (mwsst_IsValid(handle) == 1) {
        void *backend = handle->backend;
        SJ *stream = handle->stream;

        if (lbl_12_data_E90.interface != 0 && lbl_12_data_E90.interface->start_sj != 0) {
            lbl_12_data_E90.interface->start_sj(backend, stream);
        }
    }
}

static void mwsst_StopBackend(void *backend) {
    if (lbl_12_data_E90.interface != 0 && lbl_12_data_E90.interface->stop != 0) {
        lbl_12_data_E90.interface->stop(backend);
    }
}

/* MWSST_Stop */
void fn_12_3B540(MwsStHandle *handle) {
    if (mwsst_IsValid(handle) == 1) {
        mwsst_StopBackend(handle->backend);
    }
}

int MWSST_GetStat(MwsStHandle *handle) {
    int status = 0;
    void *backend;

    if (mwsst_IsValid(handle) != 1) {
        return 0;
    }
    backend = handle->backend;
    if (lbl_12_data_E90.interface != 0 && lbl_12_data_E90.interface->get_status != 0) {
        status = lbl_12_data_E90.interface->get_status(backend);
    }
    return status;
}

void MWSST_Pause(MwsStHandle *handle, int paused) {
    if (mwsst_IsValid(handle) == 1) {
        void *backend = handle->backend;

        if (lbl_12_data_E90.interface != 0 && lbl_12_data_E90.interface->pause != 0) {
            lbl_12_data_E90.interface->pause(backend, paused);
        }
    }
}

/* MWSST_Reset */
void fn_12_3B2EC(MwsPlayer *player) {
    MwsStHandle *sound = &player->sound;
    SfdHandle *sfd = player->sfd;
    MwsStHandle *backend = sound->backend;
    SJ *stream = sound->stream;
    int element_id = sound->element_id;

    if (mwsst_IsValid(sound) != 1) {
        return;
    }
    if (backend != 0) {
        fn_12_3B540(backend);
    }
    stream->interface->reset(stream);
    fn_12_26734(sfd, element_id + 0xC0, stream, 0, 0);
}

static void mwsst_DestroyHn(MwsStHandle *sound) {
    MwsStManagerInterface *interface = lbl_12_data_E90.interface;

    if (sound != 0 && interface != 0 && interface->destroy != 0) {
        interface->destroy(sound);
    }
}

static void mwsst_ReleaseLib(void) {
    MwsStManagerInterface *interface = lbl_12_data_E90.interface;

    if (interface != 0 && lbl_12_data_E90.active_count != 0) {
        lbl_12_data_E90.active_count--;
        if (lbl_12_data_E90.active_count == 0 && interface->finish != 0) {
            interface->finish();
        }
    }
}

/* MWSST_Destroy */
void fn_12_3B15C(MwsStHandle *handle) {
    MwsStHandle *sound;
    SJ *stream;

    if (mwsst_IsValid(handle) != 1) {
        return;
    }
    sound = handle->backend;
    stream = handle->stream;
    if (sound == 0) {
        return;
    }
    fn_12_3B540(sound);
    handle->active = 0;
    mwsst_DestroyHn(sound);
    stream->interface->destroy(stream);
    handle->backend = 0;
    mwsst_ReleaseLib();
}
