/* mpv_m2v.c (CRI MPV): the MPEG-2 part of the decoder, which this version of the library does not have. */

int MPVM2V_DecFrame(void *context, void *stream, void *buffers) {
    return -1;
}

int MPVM2V_DecHeader(void *context, void *stream) {
    return -1;
}

void MPVM2V_Destroy(void *context) {
}

void *MPVM2V_Create(void) {
    return 0;
}

void MPVM2V_Finish(void) {
}

void MPVM2V_Init(void) {
}
