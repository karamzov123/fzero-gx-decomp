#include "types.h"
#include "msl/string.h"
#include "sofdec/adxt.h"


/* --- dol/ADXERR_Init.c --- */
/* --- dol/ADXERR_Init.c --- */
void ADXERR_Init(void);

/* --- dol/ADXT_ExecFsSvr.c --- */
struct fn_80047608_lbl_8017B158 {
    u32 unk_0;
};
extern struct fn_80047608_lbl_8017B158 lbl_8017B158[];
extern void ADXCRS_Lock(void);
extern void ADXCRS_Unlock(void);
extern void ADXSTM_ExecServer(void);
extern void cvFsExecServer(void);
extern void ADXF_ExecServer(void);


void ADXT_ExecFsSvr(void);

/* --- dol/ADXT_InsertHdrSfa.c --- */

typedef struct AdxSjeHandle AdxSjeHandle;

SJ *SJRBF_Create(void *buffer, int buffer_size, int extra_size);

SJ *SJMEM_Create(void *buffer, int buffer_size);

void *memcpy(void *destination, const void *source, unsigned long size);

extern void ADXSJE_Init(void);

extern void ADXSJE_Finish(void);

extern AdxSjeHandle *ADXSJE_Create(int count, SJ **inputs, SJ *output);

extern void ADXSJE_Destroy(AdxSjeHandle *encoder);

extern void ADXSJE_SetConfigSfa(AdxSjeHandle *encoder, int channels, int sample_rate, int sample_count);

extern void ADXSJE_Start(AdxSjeHandle *encoder);

extern void ADXSJE_Stop(AdxSjeHandle *encoder);

extern void ADXSJE_ExecServer(void);

extern unsigned char lbl_8017B160[0x40];

extern unsigned char lbl_8017B1A0[0x400];

void ADXT_InsertHdrSfa(ADXTHandle *decoder, int channels, int sample_rate, int sample_count) {
    SJ *inputs[2];
    SJCK header;
    SJCK destination;
    SJ *header_stream;
    SJ *destination_stream;
    AdxSjeHandle *encoder;
    ADXSJE_Init();
    header_stream = SJRBF_Create(lbl_8017B1A0, sizeof(lbl_8017B1A0), 0);
    inputs[0] = SJMEM_Create(lbl_8017B160, 0x20);
    inputs[1] = SJMEM_Create(lbl_8017B160 + 0x20, 0x20);
    destination_stream = decoder->input_sj;
    encoder = ADXSJE_Create(2, inputs, header_stream);
    ADXSJE_SetConfigSfa(encoder, channels, sample_rate, sample_count);
    ADXSJE_Start(encoder);
    ADXSJE_ExecServer();
    header_stream->interface->get_chunk(header_stream, 1, sizeof(lbl_8017B1A0), &header);
    if (header.len == 0) {
        for (;;) {
        }
    }
    destination_stream->interface->get_chunk(destination_stream, 0, header.len, &destination);
    if (destination.len < header.len) {
        for (;;) {
        }
    }
    memcpy(destination.data, header.data, header.len);
    header_stream->interface->put_chunk(header_stream, 0, &header);
    destination_stream->interface->put_chunk(destination_stream, 1, &destination);
    ADXSJE_Stop(encoder);
    ADXSJE_Destroy(encoder);
    header_stream->interface->destroy(header_stream);
    inputs[1]->interface->destroy(inputs[1]);
    inputs[0]->interface->destroy(inputs[0]);
    ADXSJE_Finish();
}

unsigned char lbl_8017B1A0[0x400];
unsigned char lbl_8017B160[0x40];
