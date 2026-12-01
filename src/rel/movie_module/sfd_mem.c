#include "sofdec/sfd_handle.h"

/* sfd_mem.c (CRI SFD): the transport of input in memory. The library is compiled with deferred
 * inlining, so this file is in the opposite order of the retail code. */

extern int fn_12_22254(SfdHandle *handle, int buffer, int parameter, int value); /* SFBUF_RingAddWrite */
extern int fn_12_224FC(SfdHandle *handle, int buffer, SfdBufferTransfer *transfer); /* SFBUF_RingGetWrite */

int fn_12_24E8C(SfdHandle *handle);
int fn_12_24E84(SfdHandle *handle);
int fn_12_24E58(SfdHandle *handle);
int fn_12_24E50(SfdHandle *handle);
int fn_12_24E48(SfdHandle *handle);
int fn_12_24E40(SfdHandle *handle);
int fn_12_24E38(SfdHandle *handle);
int fn_12_24E30(SfdHandle *handle);
int fn_12_24E28(SfdHandle *handle, int state);
int fn_12_24E00(SfdHandle *handle, void *transfer);
int fn_12_24DD0(SfdHandle *handle, int parameter, int value);
int fn_12_24DA8(SfdHandle *handle, void *transfer);
int fn_12_24D80(SfdHandle *handle, int parameter, int value);
int fn_12_24D78(SfdHandle *handle, int parameter, int value);

const SfdTransportInterface lbl_12_rodata_B58 = { /* SFD_tr_in_mem */
    fn_12_24E8C, fn_12_24E84, fn_12_24E58, fn_12_24E50, fn_12_24E48,
    fn_12_24E40, fn_12_24E38, fn_12_24E30, fn_12_24E28, fn_12_24E00,
    fn_12_24DD0, fn_12_24DA8, fn_12_24D80, fn_12_24D78
};

/* SFMEM_Init */
int fn_12_24E8C(SfdHandle *handle) {
    return 0;
}

/* SFMEM_Finish */
int fn_12_24E84(SfdHandle *handle) {
    return 0;
}

/* SFMEM_ExecServer */
int fn_12_24E58(SfdHandle *handle) {
    fn_12_21D60(handle, handle->transports[0].parameter_14, 1);
    return 0;
}

/* SFMEM_Create */
int fn_12_24E50(SfdHandle *handle) {
    return 0;
}

/* SFMEM_Destroy */
int fn_12_24E48(SfdHandle *handle) {
    return 0;
}

/* SFMEM_Standby */
int fn_12_24E40(SfdHandle *handle) {
    return 0;
}

/* SFMEM_Start */
int fn_12_24E38(SfdHandle *handle) {
    return 0;
}

/* SFMEM_Stop */
int fn_12_24E30(SfdHandle *handle) {
    return 0;
}

/* SFMEM_Pause */
int fn_12_24E28(SfdHandle *handle, int state) {
    return 0;
}

/* SFMEM_GetWrite */
int fn_12_24E00(SfdHandle *handle, void *transfer) {
    return fn_12_224FC(handle, handle->transports[0].parameter_14, transfer);
}

/* SFMEM_AddWrite */
int fn_12_24DD0(SfdHandle *handle, int parameter, int value) {
    return fn_12_22254(handle, handle->transports[0].parameter_14, parameter, value);
}

/* SFMEM_GetRead */
int fn_12_24DA8(SfdHandle *handle, void *transfer) {
    return fn_12_24A88(handle, 0xFF000501);
}

/* SFMEM_AddRead */
int fn_12_24D80(SfdHandle *handle, int parameter, int value) {
    return fn_12_24A88(handle, 0xFF000501);
}

/* SFMEM_Seek */
int fn_12_24D78(SfdHandle *handle, int parameter, int value) {
    return 0;
}
