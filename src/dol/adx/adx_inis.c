#include "types.h"

typedef struct SJCK {
    unsigned char *data;
    int len;
} SJCK;

typedef struct SJ SJ;
typedef struct SJInterface SJInterface;
typedef void (*SJErrorCallback)(void *object, int error);

struct SJInterface {
    void *reserved[3];
    void (*destroy)(SJ *sj);
    const void *(*get_uuid)(SJ *sj);
    void (*reset)(SJ *sj);
    void (*get_chunk)(SJ *sj, int channel, int max_size, SJCK *chunk);
    void (*unget_chunk)(SJ *sj, int channel, SJCK *chunk);
    void (*put_chunk)(SJ *sj, int channel, SJCK *chunk);
    int (*get_num_data)(SJ *sj, int channel);
    int (*is_get_chunk)(SJ *sj, int channel, int size, int *available);
    void (*entry_error_func)(SJ *sj, SJErrorCallback callback, void *object);
};

struct SJ {
    const SJInterface *interface;
};

typedef struct AdxSjdHandle AdxSjdHandle;
typedef struct ADXStream ADXStream;
typedef struct AXRNAHandle AXRNAHandle;
typedef struct LSCObject LSCObject;
typedef struct ADX_AMP ADX_AMP;

typedef struct ADXTHandle {
    s8 used;
    s8 status;
    s8 stream_type;
    s8 maximum_channels;
    AdxSjdHandle *decoder;
    ADXStream *stream;
    AXRNAHandle *rna;
    SJ *stream_sj;
    SJ *input_sj;
    SJ *output_sj[2];
    u8 *input_buffer;
    s32 input_buffer_size;
    s32 input_extra_size;
    u8 *output_buffer;
    s32 output_buffer_size;
    s32 output_buffer_distance;
    s32 server_frequency;
    s16 stream_buffer_sectors;
    s16 minimum_buffer_sectors;
    s16 output_volume;
    s16 output_pan[2];
    s16 field_46;
    s32 maximum_decode_samples;
    s32 loop_count;
    s32 link_data_length;
    s32 field_54;
    s32 field_58;
    s32 field_5C;
    s16 error_code;
    u8 reserved_62[2];
    s32 field_64;
    s16 field_68;
    s16 field_6A;
    s8 stream_loop_enabled;
    s8 auto_receiver;
    u8 reserved_6E[2];
    s8 suppress_playback;
    s8 decoder_ready;
    s8 paused;
    u8 reserved_73;
    ADX_AMP *amplifier;
    SJ *amplifier_input[2];
    SJ *amplifier_output[2];
    s32 time_offset;
    s32 eos_sector;
    s32 loop_sample_count;
    LSCObject *linked_stream_controller;
    s8 link_enabled;
    u8 reserved_99[3];
    u32 playback_time;
    s32 playback_start_vsync;
    s32 linked_decoded_samples;
    s8 pending_stream_start;
    u8 reserved_A9[3];
    u8 *work_end;
    const char *pending_filename;
    void *pending_directory;
    s32 pending_file_offset;
    s32 pending_file_sectors;
} ADXTHandle;

typedef int (*SVMServerFunction)(void *object);
typedef void (*AdxErrorCallback)(void *object, const char *message);

s32 lbl_80178CA8 = 0;          /* ADXT_Init reference count */
s32 lbl_80178CAC = 0;
s32 lbl_80178CB0 = 0;          /* main server id */
s32 lbl_80178CB4 = 0;          /* file system server id */
s32 lbl_80178CB8 = 0;          /* V-sync count */
ADXTHandle lbl_80178CBC[16];   /* ADXT handles */

extern void SJRBF_Finish(void);
extern void SVM_Finish(void);
extern void SVM_DelCbSvr(int server_type, int id);
extern void ADXF_CloseAll(void);
extern void ADXRNA_Finish(void);
extern void ADXF_Finish(void);
extern void ADXSTM_Finish(void);
extern void LSC_Finish(void);
extern void ADXCRS_Lock(void);
extern void ADXCRS_Unlock(void);
extern void ADXSJD_Finish(void);
extern void ADXERR_Finish(void);
extern void SJMEM_Finish(void);
extern void SJUNI_Finish(void);

extern void SJRBF_Init(void);
extern void SVM_Init(void);
extern int SVM_SetCbSvr(int server_type, SVMServerFunction function, void *object);
extern void SVM_SetCbSvrId(int server_type, int id, SVMServerFunction function, void *object);
extern void *memset(void *destination, int value, unsigned long size);
extern void ADXCRS_Init(void);
extern void SJUNI_Init(void);
extern void SJMEM_Init(void);
extern void ADXERR_Init(void);
extern void ADXSTM_Init(void);
extern void ADXSJD_Init(void);
extern void ADXF_Init(void);
extern void ADXRNA_Init(void);
extern void LSC_Init(void);
extern void ADXRNA_EntryErrFunc(AdxErrorCallback callback, void *object);
extern void LSC_EntryErrFunc(AdxErrorCallback callback, void *object);
extern int ADXM_IsSetupThrd(void);
int lbl_8012B6E8 = 1;
/* CRI's build banner; ADXT_Init reads the pointer once (retail keeps the load). */
static const char *const volatile adxt_build = "\nADXT/GC Ver.8.84 Build:May  9 2003 17:11:01\n";
extern u32 ADXT_ExecFsSvr(void);
extern u32 ADXT_ExecServer(void);
extern u32 LSC_ExecServer(void);
extern u32 ADXERR_CallErrFunc1(const char *, const char *);

int adxt_exec_fssvr(void *object);
int adxt_exec_tsvr(void *object);
int adxt_exec_main_nothrd(void *object);
int adxt_exec_main_thrd(void *object);
void adxini_lscerr_cbfn(void *object, const char *message);
void adxini_rnaerr_cbfn(void *object, const char *message);

void ADXT_Finish(void) {
    lbl_80178CA8--;
    if (lbl_80178CA8 == 0) {
        ADXRNA_Finish();
        ADXF_Finish();
        ADXSTM_Finish();
        LSC_Finish();
        ADXCRS_Lock();
        SVM_DelCbSvr(2, 1);
        SVM_DelCbSvr(4, lbl_80178CB4);
        SVM_DelCbSvr(5, lbl_80178CB0);
        SVM_Finish();
        ADXSJD_Finish();
        ADXERR_Finish();
        SJMEM_Finish();
        SJRBF_Finish();
        SJUNI_Finish();
        ADXCRS_Unlock();
    }
}

void ADXT_Init(void) {
    adxt_build;
    if (lbl_80178CA8 == 0) {
        ADXCRS_Init();
        ADXCRS_Lock();
        SJUNI_Init();
        SJRBF_Init();
        SJMEM_Init();
        ADXERR_Init();
        ADXSTM_Init();
        ADXSJD_Init();
        ADXF_Init();
        ADXRNA_Init();
        LSC_Init();
        SVM_Init();
        ADXRNA_EntryErrFunc(adxini_rnaerr_cbfn, 0);
        LSC_EntryErrFunc(adxini_lscerr_cbfn, 0);
        memset(lbl_80178CBC, 0, sizeof(lbl_80178CBC));
        if (ADXM_IsSetupThrd() == 1 && lbl_8012B6E8 == 1) {
            SVM_SetCbSvrId(2, 1, adxt_exec_tsvr, 0);
            lbl_80178CB4 = SVM_SetCbSvr(4, adxt_exec_fssvr, 0);
            lbl_80178CB0 = SVM_SetCbSvr(5, adxt_exec_main_thrd, 0);
        } else {
            lbl_80178CB0 = SVM_SetCbSvr(5, adxt_exec_main_nothrd, 0);
        }
        lbl_80178CB8 = 0;

        ADXCRS_Unlock();
    }
    lbl_80178CA8++;
}

int adxt_exec_fssvr(void *object) {
    ADXT_ExecFsSvr();
    return 0;
}

int adxt_exec_tsvr(void *object) {
    ADXT_ExecServer();
    return 0;
}

int adxt_exec_main_nothrd(void *object) {
    ADXT_ExecServer();
    ADXT_ExecFsSvr();
    LSC_ExecServer();
    return 0;
}

int adxt_exec_main_thrd(void *object) {
    LSC_ExecServer();
    return 0;
}

void adxini_lscerr_cbfn(void *object, const char *message) {
    ADXERR_CallErrFunc1(message, message);
}

void adxini_rnaerr_cbfn(void *object, const char *message) {
    ADXERR_CallErrFunc1(message, message);
}
