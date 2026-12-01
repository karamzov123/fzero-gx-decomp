#include "sofdec/sfd_handle.h"

/* sfd_trn.c (CRI SFD): the transports of a handle. The library is compiled with deferred inlining, so
 * this file is in the opposite order of the retail code. */

/* A slot of SfdTransportInterface, called by its index: always four arguments. */
typedef int (*SfdTransportCallback)(SfdHandle *handle, int parameter, int value, int reserved);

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

/* SFTRN_Init */
int fn_12_2F7AC(SfdTransportRegistry *registry, SfdTransportRegistry *source) {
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

/* SFTRN_Finish */
int fn_12_2F730(SfdTransportRegistry *registry) {
    return sftrn_CallFinish(registry->entries);
}

int fn_12_2F474(SfdHandle *handle, const SfdTransportSetup *setup);

/* SFTRN_InitHn */
int fn_12_2F63C(SfdHandle *handle, SfdTransportState *transports, SfdBufferCreateConfig *create, void *buffer_setup) {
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
        state->parameter_10 = 8;
        state->parameter_14 = 8;
        state->parameter_18 = 8;
        state->parameter_1C = 8;
        state->state = -1;
    }
    if (fn_12_2F474(handle, setup) != 0) {
        return fn_12_24A88(handle, 0xFF000302);
    }
    return 0;
}

void fn_12_2F2F4(SfdHandle *handle, const SfdTransportSetup *setup);

/* sftrn_BuildAll */
int fn_12_2F474(SfdHandle *handle, const SfdTransportSetup *setup) {
    if (setup->entries[1] != 0) {
        handle->transports[0].parameter_14 = 0;
        handle->buffers[0].input_transport = 0;
        fn_12_2F2F4(handle, setup);
    } else if (setup->entries[2] != 0) {
        handle->transports[0].parameter_14 = 1;
        handle->buffers[1].input_transport = 0;
        handle->buffers[1].output_transport = 2;
        handle->transports[2].parameter_10 = 1;
        handle->transports[2].parameter_14 = 3;
        handle->buffers[3].input_transport = 2;
        if (setup->entries[4] != 0) {
            handle->buffers[3].output_transport = 4;
            handle->transports[4].parameter_10 = 3;
            handle->transports[4].parameter_14 = 5;
            handle->buffers[5].input_transport = 4;
            handle->buffers[5].output_transport = 6;
            handle->transports[6].parameter_10 = 5;
        } else {
            handle->buffers[3].output_transport = 6;
            handle->transports[6].parameter_10 = 3;
        }
        fn_12_2D7DC(handle, 6, 0);
        handle->conditions_secondary[6] = 0;
    } else if (setup->entries[3] != 0) {
        handle->transports[0].parameter_14 = 2;
        handle->buffers[2].input_transport = 0;
        handle->buffers[2].output_transport = 3;
        handle->transports[3].parameter_10 = 2;
        handle->transports[3].parameter_14 = 4;
        handle->buffers[4].input_transport = 3;
        if (setup->entries[5] != 0) {
            handle->buffers[4].output_transport = 5;
            handle->transports[5].parameter_10 = 4;
            handle->transports[5].parameter_14 = 6;
            handle->buffers[6].input_transport = 5;
            handle->buffers[6].output_transport = 7;
            handle->transports[7].parameter_10 = 6;
        } else {
            handle->buffers[4].output_transport = 7;
            handle->transports[7].parameter_10 = 4;
        }
        fn_12_2D7DC(handle, 5, 0);
        handle->conditions_secondary[5] = 0;
    } else if (setup->entries[8] != 0) {
        handle->transports[0].parameter_14 = 7;
        handle->buffers[7].input_transport = 0;
        handle->buffers[7].output_transport = 8;
        handle->transports[8].parameter_10 = 7;
        fn_12_2D7DC(handle, 6, 0);
        fn_12_2D7DC(handle, 5, 0);
        handle->conditions_secondary[6] = 0;
        handle->conditions_secondary[5] = 0;
    } else {
        return -1;
    }
    return 0;
}

/* sftrn_BuildSystem */
void fn_12_2F2F4(SfdHandle *handle, const SfdTransportSetup *setup) {
    handle->buffers[0].output_transport = 1;
    handle->transports[1].parameter_10 = 0;
    if (setup->entries[2] != 0) {
        handle->transports[1].parameter_14 = 1;
        handle->buffers[1].input_transport = 1;
        handle->buffers[1].output_transport = 2;
        handle->transports[2].parameter_10 = 1;
        handle->transports[2].parameter_14 = 3;
        handle->buffers[3].input_transport = 2;
        if (setup->entries[4] != 0) {
            handle->buffers[3].output_transport = 4;
            handle->transports[4].parameter_10 = 3;
            handle->transports[4].parameter_14 = 5;
            handle->buffers[5].input_transport = 4;
            handle->buffers[5].output_transport = 6;
            handle->transports[6].parameter_10 = 5;
        } else {
            handle->buffers[3].output_transport = 6;
            handle->transports[6].parameter_10 = 3;
        }
    } else {
        fn_12_2D7DC(handle, 5, 0);
        handle->conditions_secondary[5] = 0;
    }
    if (setup->entries[3] != 0) {
        handle->transports[1].parameter_18 = 2;
        handle->buffers[2].input_transport = 1;
        handle->buffers[2].output_transport = 3;
        handle->transports[3].parameter_10 = 2;
        handle->transports[3].parameter_14 = 4;
        handle->buffers[4].input_transport = 3;
        if (setup->entries[5] != 0) {
            handle->buffers[4].output_transport = 5;
            handle->transports[5].parameter_10 = 4;
            handle->transports[5].parameter_14 = 6;
            handle->buffers[6].input_transport = 5;
            handle->buffers[6].output_transport = 7;
            handle->transports[7].parameter_10 = 6;
        } else {
            handle->buffers[4].output_transport = 7;
            handle->transports[7].parameter_10 = 4;
        }
    } else {
        fn_12_2D7DC(handle, 6, 0);
        handle->conditions_secondary[6] = 0;
    }
    if (setup->entries[8] != 0) {
        handle->transports[1].parameter_1C = 7;
        handle->buffers[7].input_transport = 1;
        handle->buffers[7].output_transport = 8;
        handle->transports[8].parameter_10 = 7;
    }
}

/* SFTRN_CallTrSetup */
int fn_12_2F264(SfdHandle *handle, int callback) {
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

/* SFTRN_CallTrtTrif */
int fn_12_2F210(SfdHandle *handle, int transport, int callback, int parameter, int value) {
    SfdTransportCallback *callbacks = (SfdTransportCallback *)handle->transports[transport].interface;

    if (callbacks == 0) {
        return 0;
    }
    return callbacks[callback](handle, parameter, value, 0);
}

/* SFTRN_SetPrepFlg */
void fn_12_2F200(SfdHandle *handle, int transport, int prepared) {
    handle->transports[transport].prepared = prepared;
}

/* SFTRN_GetPrepFlg */
int fn_12_2F1F0(SfdHandle *handle, int transport) {
    return handle->transports[transport].prepared;
}

/* SFTRN_SetTermFlg */
void fn_12_2F1E0(SfdHandle *handle, int transport, int terminated) {
    handle->transports[transport].terminated = terminated;
}

/* SFTRN_GetTermFlg */
int fn_12_2F1D0(SfdHandle *handle, int transport) {
    return handle->transports[transport].terminated;
}

/* SFTRN_IsSetup */
int fn_12_2F1B4(SfdHandle *handle, int transport) {
    return handle->transports[transport].interface != 0;
}
