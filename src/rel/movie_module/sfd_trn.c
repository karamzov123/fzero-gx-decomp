#include "sofdec/sfd_handle.h"

/* sfd_trn.c (CRI SFD): the transports of a handle. The library is compiled with deferred inlining, so
 * this file is in the opposite order of the retail code. */

/* A slot of SfdTransportInterface, called by its index: always four arguments. */
typedef int (*SfdTransportCallback)(SfdHandle *handle, intptr_t parameter, int value, int reserved);

static int sftrn_CallInit(const SfdTransportInterface **entry) {
    int i;
    int result = 0;

    for (i = 0; i < 15; i++, entry++) {
        if (*entry == 0) {
            break;
        }
        result = ((SfdTransportCallback *)*entry)[0](0, 0, 0, 0);
        if (result != 0) {
            break;
        }
    }
    return result;
}

int SFTRN_Init(SfdTransportRegistry *registry, SfdTransportRegistry *source) {
    *registry = *source;
    return sftrn_CallInit(source->entries);
}

static int sftrn_CallFinish(const SfdTransportInterface **entry) {
    int i;
    int result = 0;

    for (i = 0; i < 15; i++, entry++) {
        if (*entry == 0) {
            break;
        }
        result = ((SfdTransportCallback *)*entry)[1](0, 0, 0, 0);
        if (result != 0) {
            break;
        }
    }
    return result;
}

int SFTRN_Finish(SfdTransportRegistry *registry) {
    return sftrn_CallFinish(registry->entries);
}

int sftrn_BuildAll(SfdHandle *handle, SfdTransportSetup *setup);

int SFTRN_InitHn(SfdHandle *handle, SfdTransportState *transports, SfdBufferCreateConfig *create, const void *buffer_setup) {
    const SfdTransportInterface *const *entry;
    const SfdTransportSetup *setup;
    SfdTransportState *state;
    int i;
    const SfdTransportInterface *transport;

    setup = create->transport_setup;
    entry = setup->entries;
    state = transports;
    for (i = 0; i < 9; i++, state++, entry++) {
        state->context = 0;
        transport = *entry;
        state->terminated = 0;
        state->prepared = 0;
        state->interface = transport;
        state->input_buffer = 8;
        state->output_buffer = 8;
        state->audio_output_buffer = 8;
        state->user_output_buffer = 8;
        state->end_position = -1;
    }
    /* The set-up tables are const objects in .rodata, but CRI's sftrn_BuildAll takes a plain pointer (a const
     * parameter changes MW 2.4.7 scheduling); the MK Deception decomp also passes a non-const one here. */
    if (sftrn_BuildAll(handle, (SfdTransportSetup *)setup) != 0) {
        return SFLIB_SetErr(handle, 0xFF000302);
    }
    return 0;
}

void sftrn_BuildSystem(SfdHandle *handle, SfdTransportSetup *setup);

int sftrn_BuildAll(SfdHandle *handle, SfdTransportSetup *setup) {
    if (setup->entries[1] != 0) {
        handle->transports[0].output_buffer = 0;
        handle->buffers[0].input_transport = 0;
        sftrn_BuildSystem(handle, setup);
    } else if (setup->entries[2] != 0) {
        handle->transports[0].output_buffer = 1;
        handle->buffers[1].input_transport = 0;
        handle->buffers[1].output_transport = 2;
        handle->transports[2].input_buffer = 1;
        handle->transports[2].output_buffer = 3;
        handle->buffers[3].input_transport = 2;
        if (setup->entries[4] != 0) {
            handle->buffers[3].output_transport = 4;
            handle->transports[4].input_buffer = 3;
            handle->transports[4].output_buffer = 5;
            handle->buffers[5].input_transport = 4;
            handle->buffers[5].output_transport = 6;
            handle->transports[6].input_buffer = 5;
        } else {
            handle->buffers[3].output_transport = 6;
            handle->transports[6].input_buffer = 3;
        }
        SFSET_SetCond(handle, 6, 0);
        handle->default_conditions[6] = 0;
    } else if (setup->entries[3] != 0) {
        handle->transports[0].output_buffer = 2;
        handle->buffers[2].input_transport = 0;
        handle->buffers[2].output_transport = 3;
        handle->transports[3].input_buffer = 2;
        handle->transports[3].output_buffer = 4;
        handle->buffers[4].input_transport = 3;
        if (setup->entries[5] != 0) {
            handle->buffers[4].output_transport = 5;
            handle->transports[5].input_buffer = 4;
            handle->transports[5].output_buffer = 6;
            handle->buffers[6].input_transport = 5;
            handle->buffers[6].output_transport = 7;
            handle->transports[7].input_buffer = 6;
        } else {
            handle->buffers[4].output_transport = 7;
            handle->transports[7].input_buffer = 4;
        }
        SFSET_SetCond(handle, 5, 0);
        handle->default_conditions[5] = 0;
    } else if (setup->entries[8] != 0) {
        handle->transports[0].output_buffer = 7;
        handle->buffers[7].input_transport = 0;
        handle->buffers[7].output_transport = 8;
        handle->transports[8].input_buffer = 7;
        SFSET_SetCond(handle, 6, 0);
        SFSET_SetCond(handle, 5, 0);
        handle->default_conditions[6] = 0;
        handle->default_conditions[5] = 0;
    } else {
        return -1;
    }
    return 0;
}

void sftrn_BuildSystem(SfdHandle *handle, SfdTransportSetup *setup) {
    handle->buffers[0].output_transport = 1;
    handle->transports[1].input_buffer = 0;
    if (setup->entries[2] != 0) {
        handle->transports[1].output_buffer = 1;
        handle->buffers[1].input_transport = 1;
        handle->buffers[1].output_transport = 2;
        handle->transports[2].input_buffer = 1;
        handle->transports[2].output_buffer = 3;
        handle->buffers[3].input_transport = 2;
        if (setup->entries[4] != 0) {
            handle->buffers[3].output_transport = 4;
            handle->transports[4].input_buffer = 3;
            handle->transports[4].output_buffer = 5;
            handle->buffers[5].input_transport = 4;
            handle->buffers[5].output_transport = 6;
            handle->transports[6].input_buffer = 5;
        } else {
            handle->buffers[3].output_transport = 6;
            handle->transports[6].input_buffer = 3;
        }
    } else {
        SFSET_SetCond(handle, 5, 0);
        handle->default_conditions[5] = 0;
    }
    if (setup->entries[3] != 0) {
        handle->transports[1].audio_output_buffer = 2;
        handle->buffers[2].input_transport = 1;
        handle->buffers[2].output_transport = 3;
        handle->transports[3].input_buffer = 2;
        handle->transports[3].output_buffer = 4;
        handle->buffers[4].input_transport = 3;
        if (setup->entries[5] != 0) {
            handle->buffers[4].output_transport = 5;
            handle->transports[5].input_buffer = 4;
            handle->transports[5].output_buffer = 6;
            handle->buffers[6].input_transport = 5;
            handle->buffers[6].output_transport = 7;
            handle->transports[7].input_buffer = 6;
        } else {
            handle->buffers[4].output_transport = 7;
            handle->transports[7].input_buffer = 4;
        }
    } else {
        SFSET_SetCond(handle, 6, 0);
        handle->default_conditions[6] = 0;
    }
    if (setup->entries[8] != 0) {
        handle->transports[1].user_output_buffer = 7;
        handle->buffers[7].input_transport = 1;
        handle->buffers[7].output_transport = 8;
        handle->transports[8].input_buffer = 7;
    }
}

int SFTRN_CallTrSetup(SfdHandle *handle, int callback) {
    int i;
    SfdTransportState *state;
    int result = 0;

    state = handle->transports;
    for (i = 0; i < 9; i++, state++) {
        if (state->interface != 0) {
            result = ((SfdTransportCallback *)state->interface)[callback](handle, 0, 0, 0);
            if (result != 0) {
                break;
            }
        }
    }
    return result;
}

int SFTRN_CallTrtTrif(SfdHandle *handle, int transport, int callback, intptr_t parameter, int value) {
    SfdTransportCallback *callbacks = (SfdTransportCallback *)handle->transports[transport].interface;

    if (callbacks == 0) {
        return 0;
    }
    return callbacks[callback](handle, parameter, value, 0);
}

void SFTRN_SetPrepFlg(SfdHandle *handle, int transport, int prepared) {
    handle->transports[transport].prepared = prepared;
}

int SFTRN_GetPrepFlg(SfdHandle *handle, int transport) {
    return handle->transports[transport].prepared;
}

void SFTRN_SetTermFlg(SfdHandle *handle, int transport, int terminated) {
    handle->transports[transport].terminated = terminated;
}

int SFTRN_GetTermFlg(SfdHandle *handle, int transport) {
    return handle->transports[transport].terminated;
}

int SFTRN_IsSetup(SfdHandle *handle, int transport) {
    return handle->transports[transport].interface != 0;
}
