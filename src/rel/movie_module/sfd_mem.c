#include "sofdec/sfd_handle.h"

/* sfd_mem.c (CRI SFD): the transport of input in memory. The library is compiled with deferred
 * inlining, so this file is in the opposite order of the retail code. */

extern int SFBUF_RingAddWrite(SfdHandle *handle, int buffer, intptr_t parameter, int value); /* SFBUF_RingAddWrite */
extern int SFBUF_RingGetWrite(SfdHandle *handle, int buffer, SfdBufferTransfer *transfer); /* SFBUF_RingGetWrite */

int SFMEM_Init(SfdHandle *handle);
int SFMEM_Finish(SfdHandle *handle);
int SFMEM_ExecServer(SfdHandle *handle);
int SFMEM_Create(SfdHandle *handle);
int SFMEM_Destroy(SfdHandle *handle);
int SFMEM_Standby(SfdHandle *handle);
int SFMEM_Start(SfdHandle *handle);
int SFMEM_Stop(SfdHandle *handle);
int SFMEM_Pause(SfdHandle *handle, int state);
int SFMEM_GetWrite(SfdHandle *handle, void *transfer);
int SFMEM_AddWrite(SfdHandle *handle, intptr_t parameter, int value);
int SFMEM_GetRead(SfdHandle *handle, void *transfer);
int SFMEM_AddRead(SfdHandle *handle, intptr_t parameter, int value);
int SFMEM_Seek(SfdHandle *handle, intptr_t parameter, int value);

const SfdTransportInterface lbl_12_rodata_B58 = { /* SFD_tr_in_mem */
    SFMEM_Init, SFMEM_Finish, SFMEM_ExecServer, SFMEM_Create, SFMEM_Destroy,
    SFMEM_Standby, SFMEM_Start, SFMEM_Stop, SFMEM_Pause, SFMEM_GetWrite,
    SFMEM_AddWrite, SFMEM_GetRead, SFMEM_AddRead, SFMEM_Seek
};

int SFMEM_Init(SfdHandle *handle) {
    return 0;
}

int SFMEM_Finish(SfdHandle *handle) {
    return 0;
}

int SFMEM_ExecServer(SfdHandle *handle) {
    SFBUF_SetPrepFlg(handle, handle->transports[0].parameter_14, 1);
    return 0;
}

int SFMEM_Create(SfdHandle *handle) {
    return 0;
}

int SFMEM_Destroy(SfdHandle *handle) {
    return 0;
}

int SFMEM_Standby(SfdHandle *handle) {
    return 0;
}

int SFMEM_Start(SfdHandle *handle) {
    return 0;
}

int SFMEM_Stop(SfdHandle *handle) {
    return 0;
}

int SFMEM_Pause(SfdHandle *handle, int state) {
    return 0;
}

int SFMEM_GetWrite(SfdHandle *handle, void *transfer) {
    return SFBUF_RingGetWrite(handle, handle->transports[0].parameter_14, transfer);
}

int SFMEM_AddWrite(SfdHandle *handle, intptr_t parameter, int value) {
    return SFBUF_RingAddWrite(handle, handle->transports[0].parameter_14, parameter, value);
}

int SFMEM_GetRead(SfdHandle *handle, void *transfer) {
    return sflib_RecordError(handle, 0xFF000501);
}

int SFMEM_AddRead(SfdHandle *handle, intptr_t parameter, int value) {
    return sflib_RecordError(handle, 0xFF000501);
}

int SFMEM_Seek(SfdHandle *handle, intptr_t parameter, int value) {
    return 0;
}
