#include "sofdec/mwply.h"
#include "sofdec/sfd_header_inf.h"
#include "sofdec/uty_ppc.h"

/* mwsfdcre.c (CRI MWPLY): creation and destruction of a player. The library is compiled with deferred
 * inlining, so this file is in the opposite order of the retail code. The calls that retail does not
 * keep are marked; their messages are in the retail .rodata of this file. */

typedef struct SfdTransportInterface SfdTransportInterface;

typedef struct SfdTransportSetup {
    const SfdTransportInterface *entries[9];
} SfdTransportSetup;

typedef struct SfdBufferCreateConfig {
    const SfdTransportSetup *transport_setup;
    void *memory;
    int buffer_sizes[7];
    int field_24;
    int ring_alignment;
} SfdBufferCreateConfig;

typedef struct SfdCreateConfig {
    SfdBufferCreateConfig buffer;
    int picture_user_buffer_minimum;
    int maximum_width;
    int maximum_height;
    int video_output_format;
    void *handle_memory;
    int handle_memory_size;
} SfdCreateConfig;

typedef struct SfdMpvParameters {
    int chroma_width;
    int chroma_height;
    int width;
    int height;
    int reference_buffer;
    int maximum_width;
    int maximum_height;
    int frame_count;
    int frame_buffer;
} SfdMpvParameters;

typedef struct SfdAdxtParameters {
    int stream_buffer_size;
    int stream_buffer_extra_size;
    void *stream_buffer;
    int maximum_channels;
    int decoder_work_size;
    int decoder_buffer_size;
    void *decoder_buffer;
} SfdAdxtParameters;

typedef struct SfdBufferSupply {
    int kind;
    SJ *stream_joint;
    void *buffer;
    int buffer_size;
    int extra_size;
    int field_14;
} SfdBufferSupply;

typedef struct MwsPictureUserWork {
    u8 header[0x40];
    u8 element_buffer[0x7C0];
} MwsPictureUserWork;

extern const SfdTransportInterface lbl_12_rodata_B58; /* SFD_tr_in_mem */
extern const SfdTransportInterface lbl_12_rodata_B90; /* SFD_tr_sd_mps */
extern const SfdTransportInterface lbl_12_rodata_BD8; /* SFD_tr_vd_mpv */
extern const SfdTransportInterface lbl_12_rodata_EC8; /* SFD_tr_vo_manu */
extern const SfdTransportInterface lbl_12_rodata_A18; /* SFD_tr_ad_adxt */
extern const SfdTransportInterface lbl_12_rodata_A80; /* SFD_tr_ao_auto_p */
extern const SfdTransportInterface lbl_12_rodata_E90; /* SFD_tr_uo */

extern void *memset(void *destination, int value, u32 size);
extern SJ *SJMEM_Create(void *buffer, int size);                              /* SJMEM_Create */
extern SJ *SJRBF_Create(void *buffer, int size, int extra_size);              /* SJRBF_Create */
extern void LSC_SetStmHndl(LSC *loader, ADXStream *stream);                     /* LSC_SetStmHndl */
extern void LSC_Destroy(LSC *loader);                                        /* LSC_Destroy */
extern LSC *LSC_Create(SJ *sj);                                             /* LSC_Create */
extern void SFD_SetAdxtPara(SfdAdxtParameters *parameters);                      /* SFD_SetAdxtPara */
extern void fn_12_23E0C(const void *data, int size, SfdHeaderInf *inf);      /* SFD_GetHdrInf */
extern int fn_12_249BC(SfdHandle *sfd, void (*callback)(MwsPlayer *player, int error), MwsPlayer *player); /* SFD_SetErrFn */
extern int fn_12_2A434(SfdHandle *sfd, void *buffer, int count, int element_size); /* SFD_SetPicUsrBuf */
extern int fn_12_2A5C8(SfdHandle *sfd, int condition, int value);            /* SFD_SetMpvCond */
extern void fn_12_2A6FC(SfdMpvParameters *parameters, void **reference_buffers, void **frame_buffers); /* SFD_SetMpvParaTbl */
extern int SFD_SetSupplySj(SfdHandle *sfd, SfdBufferSupply *supply);             /* SFD_SetSupplySj */
extern int fn_12_2B358(SfdHandle *sfd);                                      /* SFD_Stop */
extern int SFD_Destroy(SfdHandle *sfd);                                      /* SFD_Destroy */
extern SfdHandle *SFD_Create(SfdCreateConfig *config, int value);           /* SFD_Create */
extern int SFD_GetTrHn(SfdHandle *sfd, int transport, void **handle);        /* SFD_GetTrHn */
extern int SFD_SetCond(SfdHandle *sfd, int condition, int value);            /* SFD_SetCond */
extern void MWSTM_Destroy(ADXStream *stream);                                  /* MWSTM_Destroy */
extern ADXStream *MWSTM_Create(SJ *sj);                                       /* MWSTM_Create */
extern void MWSFTAG_InitTagInf(MwsPlayer *player);                                  /* MWSFTAG_InitTagInf */
extern int MWSFTAG_SetAinfSj(MwsPlayer *player);                                   /* MWSFTAG_SetAinfSj */
extern void MWSFTAG_DestroyAinfSj(MwsPlayer *player);                                  /* MWSFTAG_DestroyAinfSj */
extern SJ *MWSFTAG_CreateAinfSj(MwsPlayer *player);                                   /* MWSFTAG_CreateAinfSj */
extern int MWSFTAG_IsUseAinfSj(const MwsCreateParams *create);                       /* MWSFTAG_IsUseAinfSj */
extern void MWSFSFX_SetCompoMode(MwsPlayer *player, int mode);                        /* MWSFSFX_SetCompoMode */
extern void MWSFSFX_Destroy(SFXHandle *sfx);                                     /* MWSFSFX_Destroy */
extern SFXHandle *MWSFSFX_Create(void *buffer, int size, int width, int height); /* MWSFSFX_Create */
extern int MWSFSFX_CalcHnWorkSiz(int width, int height);                               /* MWSFSFX_CalcHnWorkSiz */
extern void MWSFLIB_SfdErrFunc(MwsPlayer *player, int error);                       /* MWSFLIB_SfdErrFunc */
extern int MWSFD_GetUsePicUsr(void);                                                /* MWSFD_GetUsePicUsr */
extern void MWSFPLY_SetFlowLimit(MwsPlayer *player);                                  /* MWSFPLY_SetFlowLimit */
extern void MWSFSVR_SetHnSfdSvrFlg(MwsPlayer *player, int enabled);                     /* MWSFSVR_SetHnSfdSvrFlg */
extern void MWSFSVR_SetHnMwplySvrFlg(MwsPlayer *player, int enabled);                     /* MWSFSVR_SetHnMwplySvrFlg */
extern void MWSST_Destroy(MwsStHandle *sound);                                 /* MWSST_Destroy */
extern void mwSfdVsync(void);
extern int mwSfdExecSvrHndl(MwsPlayer *player);
extern void mwSfdStartFname(MwsPlayer *player, const char *filename);
extern void fn_12_3901C(MwsPlayer *player);
extern int fn_12_3A264(MwsPlayer *player);
extern void fn_12_39F48(MwsPlayer *player, int *value, int *scale);
extern void fn_12_39EF8(MwsPlayer *player, int volume);
extern int fn_12_39EA4(MwsPlayer *player);
extern void fn_12_39E54(MwsPlayer *player, int channel, int pan);
extern int fn_12_39E00(MwsPlayer *player, int channel);
extern void fn_12_3916C(MwsPlayer *player, SJ *sj);
extern void fn_12_393F0(MwsPlayer *player, void *data, int size);

static const SfdTransportSetup mwsfd_mps_trsetup = {{
    &lbl_12_rodata_B58, &lbl_12_rodata_B90, &lbl_12_rodata_BD8, &lbl_12_rodata_A18,
    0, 0, &lbl_12_rodata_EC8, &lbl_12_rodata_A80, &lbl_12_rodata_E90
}};
static const SfdTransportSetup mwsfd_mpv_trsetup = {{
    &lbl_12_rodata_B58, 0, &lbl_12_rodata_BD8, 0, 0, 0, &lbl_12_rodata_EC8, 0, 0
}};
static const SfdTransportSetup mwsfd_vonlysfd_trsetup = {{
    &lbl_12_rodata_B58, &lbl_12_rodata_B90, &lbl_12_rodata_BD8, 0, 0, 0,
    &lbl_12_rodata_EC8, 0, &lbl_12_rodata_E90
}};

MwsPlyInterface lbl_12_data_D38 = { /* mwsfd_if */
    {0, 0, 0}, mwSfdVsync, mwSfdExecSvrHndl, mwSfdDestroy, mwSfdStartFname, fn_12_3901C, fn_12_3A264, fn_12_39F48,
    mwSfdPause, fn_12_39EF8, fn_12_39EA4, fn_12_39E54, fn_12_39E00, fn_12_3916C, fn_12_393F0
};
static SfdCreateConfig mwsfd_sfdmps_crepara = {
    {&mwsfd_mps_trsetup, 0, {0x10000, 0x50800, 0x12000, 0, 0, 0, 0}, 0, 0x800}, 3, 720, 576, 3, 0, 0
};
static SfdCreateConfig mwsfd_sfdmpv_crepara = {
    {&mwsfd_mpv_trsetup, 0, {0x10000, 0x50800, 0x12000, 0, 0, 0, 0}, 0, 0x800}, 3, 720, 576, 3, 0, 0
};
static SfdCreateConfig mwsfd_vonlysfd_crepara = {
    {&mwsfd_vonlysfd_trsetup, 0, {0x10000, 0x50800, 0x12000, 0, 0, 0, 0}, 0, 0x800}, 3, 720, 576, 3, 0, 0
};
static SfdMpvParameters mwsfd_mpvpara = {192, 240, 352, 480, 0, 352, 480, 4, 0};
static SfdAdxtParameters mwsfd_adxtpara = {0x5DCC, 0x120, 0, 2, 0xBB80, 0xC1C0, 0};
static long mwsfd_packsize = 0x800;

static const char allocationLimitError[] = "E2053001 MWSFD_Malloc: cnt over.";
static const char nullHeaderError[] = "E204161: mwPlyGetHdrInf(): NULL pointer";
static const char headerSizeError[] = "E204162: mwPlyGetHdrInf(): bufsize error";
static const char destroyError[] = "E20010703E MWSFCRE_DestroySfd: ";
static const char unreleasedMemoryError[] = "E2053005: forgot free.";
static const char compositionWorkError[] = "E2053003: not enough work: sfx_wk";
static const char additionalInfoWorkError[] = "E2053004: not enough work: ainfsj_buf";
static const char bufferFormatError[] = "E3012102: Buffer format is invalid.";

static u8 *mwsfd_sisjadr;
static int sjb;
static long sib;
static int vib;
static int aib;
static int rfb;
static int tab;
static int adxwk;
static int adxibuf;

SfdHandle *mwsfcre_CreateSfd(MwsPlayer *player, MwsCreateParams *params);
int mwsfcre_MallocCompoWork(MwsPlayer *player);
int mwsfcre_MallocRfb(MwsPlayer *player, MwsCreateParams *params, void **buffers);
static inline int mwsfcre_IsValidBufFmt(const MwsCreateParams *params);
static inline void *mwsfcre_Malloc(MwsPlayer *player, long size);
static inline void *mwsfcre_ArenaMalloc(MwsPlayer *player, long size);
static inline void mwsfcre_FreeAll(MwsPlayer *player);
static inline void MWSFCRE_DestroySfd(MwsPlayer *player);

static inline int mwsfcre_CalcFrameSize(int source_width, int source_height) {
    int height;
    int width;
    int luma_size;
    int chroma_size;

    width = (source_width + 15) / 16 * 16;
    height = (source_height + 15) / 16 * 16;
    luma_size = height * ((width + 31) / 32 * 32);
    chroma_size = (height / 2) * ((width / 2 + 31) / 32 * 32);
    return luma_size + chroma_size * 2 + 0x20;
}

static inline int mwsfcre_CnvBufFmt(int format) {
    int result;

    switch (format) {
    case 0:
        result = 3;
        break;
    case 1:
        result = 1;
        break;
    case 2:
        result = 2;
        break;
    case 3:
        result = 3;
        break;
    default:
        MWSFSVM_Error("E206011: MwsfdCrePrm: illigal buffmt.");
        result = 3;
        break;
    }
    return result;
}

/* Adds up the sizes that mwsfcre_CreateSfd allocates for these parameters. MWCC folds the constants of a sum only
 * within one type, so the int, long and u32 terms keep retail's three constants (0x20, 0x840, 0x4800). */
int fn_12_38704(MwsCreateParams *params) {
    int frame_count;
    long work_sjb;
    int work_sib;
    int work_aib;
    u32 work_adxibuf;
    u32 work_adxwk;
    int height;
    int width;
    int work_vib;
    int bps;
    int file_type;
    int sector_count;
    long work_tab;
    int work_rfb;

    sector_count = params->decoder_count;
    file_type = params->file_type;
    bps = params->maximum_bps;
    if (sector_count <= 0) {
        sector_count = 1;
    }
    if (file_type == 2) {
        work_sjb = sector_count * (bps / 8 / 0x800 * 0x800);
        work_sib = 0;
        work_vib = 0;
        work_aib = 0;
        work_adxibuf = 0;
        work_adxwk = 0;
    } else if (file_type == 3) {
        work_sjb = sector_count * (bps / 8 / 0x800 * 0x800);
        work_vib = bps / 8 / 0x800 * 0x800 / 2 + 0x800;
        work_sib = 0;
        work_aib = 0;
        work_adxibuf = 0;
        work_adxwk = 0;
    } else {
        work_sjb = sector_count * (bps / 8 / 0x800 * 0x800);
        work_vib = bps / 8 / 0x800 * 0x800 / 2 + 0x800;
        work_sib = 0;
        work_aib = 0x5DCC;
        work_adxibuf = 0x5F0C;
        work_adxwk = 0xC1C0;
    }
    frame_count = params->frame_count;
    width = params->width;
    height = params->height;
    if (params->buffer_format >= 4 || params->buffer_format < 0) {
        MWSFSVM_Error("E206011: MwsfdCrePrm: illigal buffmt.");
    }
    work_tab = mwsfcre_CalcFrameSize(width, height); /* one frame, then frame_count of them */
    work_rfb = work_tab * 2;
    work_tab = frame_count * work_tab;
    return work_sib + work_vib + work_aib + 0x20 + work_sjb + 0x40 + 0x800 + work_rfb + work_tab +
           work_adxibuf + work_adxwk + 0x4000 + 0x700 + 0x100;
}

static inline int mwsfcre_CalcCompoWork(MwsCreateParams *params) {
    int size = MWSFSFX_CalcHnWorkSiz(params->width, params->height);

    if (MWSFTAG_IsUseAinfSj(params) == 1) {
        size += 0x20000;
    }
    return size;
}

/* mwPlyCalcWorkCprmSfd */
int fn_12_38680(MwsCreateParams *params) {
    int size;

    if (params == 0) {
        MWSFSVM_Error("E1122613 mwPlyCalcWorkCprmSfd: cprm is NULL.");
        return 0;
    }
    size = fn_12_38704(params);
    return size + mwsfcre_CalcCompoWork(params);
}

/* MWSFCRE_SetSupplySj */
void fn_12_3858C(MwsPlayer *player) {
    SfdBufferSupply supply;
    SJ *stream = player->supply_sj;
    SfdHandle *sfd = player->sfd;

    if (stream == 0) {
        return;
    }
    if (stream == player->memory_sj) {
        supply.kind = 1;
        supply.stream_joint = stream;
        supply.buffer = player->memory_buffer;
        supply.buffer_size = player->memory_buffer_size;
        supply.extra_size = 0;
        supply.field_14 = 0;
    } else if (stream == player->input_sj) {
        supply.kind = 0;
        supply.stream_joint = stream;
        supply.buffer = player->input_buffer;
        supply.buffer_size = player->input_buffer_size;
        supply.extra_size = player->input_buffer_extra_size;
        supply.field_14 = 0;
    } else {
        supply.kind = player->supply_mode;
        supply.stream_joint = stream;
        supply.buffer = player->supply_buffer;
        supply.buffer_size = player->supply_buffer_size;
        supply.extra_size = player->supply_buffer_extra_size;
        supply.field_14 = 0;
    }
    if (SFD_SetSupplySj(sfd, &supply) != 0) {
        MWSFLIB_SetErrCode(-0x138);
        MWSFSVM_Error("E20010703B MWSFCRE_SetSupplySj: ");
    }
}

int mwsfcre_MallocRfb(MwsPlayer *player, MwsCreateParams *params, void **buffers) {
    int result = 0;
    int frame_size = mwsfcre_CalcFrameSize(params->width, params->height);

    buffers[0] = mwsfcre_Malloc(player, frame_size);
    buffers[1] = mwsfcre_Malloc(player, frame_size);
    if (buffers[0] == 0 || buffers[1] == 0) {
        result = -1;
    }
    return result;
}

static inline int mwsfcre_MallocFrmTbl(MwsPlayer *player, const MwsCreateParams *params, void **frame_buffers) {
    int result = 0;
    int frame_count = params->frame_count;
    long frame_size;
    int index;
    int width;
    int height;

    width = params->width;
    height = params->height;
    if (params->buffer_format >= 4 || params->buffer_format < 0) {
        MWSFSVM_Error("E206011: MwsfdCrePrm: illigal buffmt.");
    }
    frame_size = mwsfcre_CalcFrameSize(width, height);
    for (index = 0; index < frame_count; index++) {
        frame_buffers[index] = mwsfcre_Malloc(player, frame_size);
        if (frame_buffers[index] == 0) {
            result = -1;
        }
    }
    return result;
}

static inline void *mwsfcre_MallocWk(MwsPlayer *player, long work_size) {
    long size = work_size;

    return mwsfcre_Malloc(player, size);
}

static inline void *mwsfcre_MallocX(MwsPlayer *player, int size) {
    return mwsfcre_Malloc(player, size);
}

SfdHandle *mwsfcre_CreateSfd(MwsPlayer *player, MwsCreateParams *params) {
    int frame_height;
    int frame_width;
    int table_frames;
    void *shared_work;
    void *stream_work;
    int frame_result;
    MwsPictureUserWork *picture_user_work;
    void *decoder_work;
    void *video_work;
    void *filename_work;
    int file_type;
    void *audio_stream_buffer;
    void *audio_decoder_work;
    int frame_count;
    int width;
    int height;
    void *reference_buffers[2];
    void *frame_buffers[16];
    SfdCreateConfig create;
    SfdHandle *sfd;
    int frame_size;
    int rfb_result;
    int output_format;
    int allocation_size;
    MwsPictureUserConfig *picture_user;
    int current_height;
    int current_width;
    int sector_count;
    int bps;

    file_type = params->file_type;
    frame_count = params->frame_count;
    width = params->width;
    height = params->height;
    sector_count = params->decoder_count;

    bps = params->maximum_bps;
    if (sector_count <= 0) {
        sector_count = 1;
    }
    if (file_type == 2) {
        sjb = sector_count * (bps / 8 / 0x800 * 0x800);
        sib = 0;
        vib = 0;
        aib = 0;
        adxibuf = 0;
        adxwk = 0;
    } else if (file_type == 3) {
        sjb = sector_count * (bps / 8 / 0x800 * 0x800);
        vib = bps / 8 / 0x800 * 0x800 / 2 + 0x800;
        sib = 0;
        aib = 0;
        adxibuf = 0;
        adxwk = 0;
    } else {
        sjb = sector_count * (bps / 8 / 0x800 * 0x800);
        vib = bps / 8 / 0x800 * 0x800 / 2 + 0x800;
        sib = 0;
        aib = 0x5DCC;
        adxibuf = 0x5F0C;
        adxwk = 0xC1C0;
    }

    table_frames = params->frame_count;
    frame_width = params->width;
    frame_height = params->height;
    if (params->buffer_format >= 4 || params->buffer_format < 0) {
        MWSFSVM_Error("E206011: MwsfdCrePrm: illigal buffmt.");
    }
    frame_size = mwsfcre_CalcFrameSize(frame_width, frame_height);
    rfb = frame_size * 2;
    tab = table_frames * frame_size;

    allocation_size = sib + vib + aib + 0x20;
    shared_work = mwsfcre_Malloc(player, allocation_size);
    allocation_size = sjb + 0x40;
    stream_work = mwsfcre_Malloc(player, allocation_size);
    rfb_result = mwsfcre_MallocRfb(player, params, reference_buffers);
    frame_result = mwsfcre_MallocFrmTbl(player, params, frame_buffers);

    allocation_size = adxibuf;
    audio_stream_buffer = mwsfcre_Malloc(player, allocation_size);
    allocation_size = adxwk;
    audio_decoder_work = mwsfcre_Malloc(player, allocation_size);
    picture_user_work = mwsfcre_MallocX(player, sizeof(*picture_user_work));
    decoder_work = mwsfcre_MallocWk(player, 0x4000);
    video_work = mwsfcre_MallocWk(player, 0x700);
    filename_work = mwsfcre_MallocX(player, 0x100);
    if (shared_work == 0 || stream_work == 0 || rfb_result != 0 || frame_result != 0 ||
        audio_stream_buffer == 0 || audio_decoder_work == 0 || picture_user_work == 0 ||
        decoder_work == 0 || filename_work == 0 || video_work == 0) {
        MWSFSVM_Error("E2053002: not enough work");
        mwsfcre_FreeAll(player);
        return 0;
    }

    mwsfd_sisjadr = (u8 *)(((u32)stream_work + 0x3F) & ~0x3F);
    current_width = params->width;
    current_height = params->height;
    mwsfd_mpvpara.chroma_width = (((current_width / 2) + 31) / 32) * 32;
    mwsfd_mpvpara.chroma_height = current_height / 2;
    mwsfd_mpvpara.width = current_width;
    mwsfd_mpvpara.height = current_height;
    mwsfd_mpvpara.reference_buffer = 0;
    mwsfd_mpvpara.maximum_width = current_width;
    mwsfd_mpvpara.maximum_height = current_height;
    mwsfd_mpvpara.frame_count = frame_count;
    mwsfd_mpvpara.frame_buffer = 0;
    mwsfd_adxtpara.stream_buffer = audio_stream_buffer;
    mwsfd_adxtpara.decoder_buffer = audio_decoder_work;

    switch (file_type) {
    case 1:
        create = mwsfd_sfdmps_crepara;
        player->input_buffer = mwsfd_sisjadr;
        player->input_buffer_size = sjb - 0x800;
        player->input_buffer_extra_size = 0x800;
        break;
    case 2:
        create = mwsfd_sfdmpv_crepara;
        player->input_buffer = mwsfd_sisjadr;
        player->input_buffer_size = sjb - 0x800;
        player->input_buffer_extra_size = 0x800;
        break;
    case 3:
        create = mwsfd_vonlysfd_crepara;
        player->input_buffer = mwsfd_sisjadr;
        player->input_buffer_size = sjb - 0x800;
        player->input_buffer_extra_size = 0x800;
        break;
    }
    create.buffer.ring_alignment = mwsfd_packsize;
    if (sib != 0) {
        sib = sib - sib % mwsfd_packsize;
    }

    output_format = mwsfcre_CnvBufFmt(params->buffer_format);
    create.buffer.memory = shared_work;
    create.buffer.buffer_sizes[0] = sib;
    create.buffer.buffer_sizes[1] = vib;
    create.buffer.buffer_sizes[2] = aib;
    create.picture_user_buffer_minimum = frame_count;
    create.maximum_width = width;
    create.maximum_height = height;
    create.video_output_format = output_format;
    create.handle_memory = decoder_work;
    create.handle_memory_size = 0x4000;
    fn_12_2A6FC(&mwsfd_mpvpara, reference_buffers, frame_buffers);
    switch (file_type) {
    case 1:
        SFD_SetAdxtPara(&mwsfd_adxtpara);
        break;
    case 2:
    case 3:
        break;
    }
    sfd = SFD_Create(&create, 0);
    if (sfd == 0) {
        MWSFLIB_SetErrCode(-0x131);
        MWSFSVM_Error("E20010703C mwPlyCreateSofdec: create error");
        return 0;
    }
    if (fn_12_249BC(sfd, MWSFLIB_SfdErrFunc, player) != 0) {
        MWSFLIB_SetErrCode(-0x12F);
        MWSFSVM_Error("E20010703D mwPlyCreateSofdec: set errcb");
        return 0;
    }
    player->filename = filename_work;
    player->filename_capacity = 0x100;
    player->picture_user_buffer = picture_user_work;
    player->picture_user_capacity = sizeof(picture_user_work->header);
    player->picture_user_data = 0;
    player->picture_user_size = 0;
    picture_user = &player->internal_picture_user;
    picture_user->buffer = picture_user_work->element_buffer;
    picture_user->buffer_size = sizeof(picture_user_work->element_buffer);
    picture_user->element_size = 0x40;
    player->picture_user = picture_user;
    return sfd;
}

/* Not in the retail code. */
void mwPlyAttachPicUsrBuf(MwsPlayer *player, MwsPictureUserConfig *config) {
    if (config->buffer_size < (player->create.frame_count + 3) * config->element_size) {
        MWSFSVM_Error("E02120503: mwPlyAttachPicUsrBuf(): bufsize is short.");
        return;
    }
    player->picture_user = config;
}

static inline void mwsfcre_AttachPicUsrBuf(MwsPlayer *player) {
    MwsPictureUserConfig *config = player->picture_user;
    void *buffer;
    int element_size;
    int frame_count;

    if (config == 0) {
        MWSFSVM_Error("E02120501: Internal Error: mwsfcre_AttachPicUsrBuf().");
        return;
    }
    frame_count = player->create.frame_count;
    element_size = config->element_size;
    buffer = config->buffer;
    if (config->buffer_size < (frame_count + 3) * element_size) {
        MWSFSVM_Error("E02120502: mwsfcre_AttachPicUsrBuf(): usrdatbuf is short.");
        return;
    }
    if (MWSFD_GetUsePicUsr() == 1) {
        fn_12_2A434(player->sfd, buffer, frame_count + 3, element_size);
    }
}

int MWSFCRE_ResetSfdHn(MwsPlayer *player) {
    SfdHandle *sfd = player->sfd;

    if (fn_12_2B358(sfd) != 0) {
        MWSFSVM_Error("E0203261: MWSFCRE_ResetSfdHn: SFD_Stop() failed.");
        return -1;
    }
    if (fn_12_249BC(sfd, MWSFLIB_SfdErrFunc, player) != 0) {
        MWSFLIB_SetErrCode(-0x12F);
        MWSFSVM_Error("E0203262: MWSFCRE_ResetSfdHn: SFD_SetErrFn() failed.");
        return -1;
    }
    mwsfcre_AttachPicUsrBuf(player);
    return 0;
}

static inline void mwsfcre_SetSfdCond(MwsPlayer *player, MwsLibraryWork *work) {
    double frame_time;
    int frames;
    int pool;
    int frequency;
    SfdHandle *sfd;

    sfd = player->sfd;
    pool = work->frame_pool;
    frequency = work->video_frequency;
    SFD_SetCond(sfd, 8, 0);
    SFD_SetCond(sfd, 1, 1);
    SFD_SetCond(sfd, 0, 0);
    SFD_SetCond(sfd, 0x17, 4);
    frame_time = 0.5 + (double)(frequency * pool * 1000);
    if ((double)(int)frame_time > frame_time) {
        frames = (int)frame_time - 1;
    } else {
        frames = (int)frame_time;
    }
    SFD_SetCond(sfd, 0x2D, frames);
    SFD_SetCond(sfd, 0x2C, frames);
    SFD_SetCond(sfd, 0x2A, frames);
    SFD_SetCond(sfd, 0xF, 2);
    SFD_SetCond(sfd, 0x33, 0);
    SFD_SetCond(sfd, 0xE, 0);
    SFD_SetCond(sfd, 0x1C, 0);
    fn_12_2A5C8(sfd, 5, 0);
}

static inline int mwsfcre_ChkMallocFn(const MwsCreateParams *params) {
    MwsLibraryWork *work = MWSFLIB_GetLibWorkPtr();
    int result = 0;

    if (params->work == 0) {
        if (work->malloc_fn == 0) {
            result = -1;
        }
        if (work->free_fn == 0) {
            result = -1;
        }
    }
    return result;
}

static inline void mwsfcre_InitCompoWork(MwsPlayer *player, const MwsCreateParams *params) {
    long index;

    player->arena = params->work;
    player->arena_size = params->work_size;
    player->arena_cursor = params->work;
    player->arena_used = 0;
    player->allocation_count = 0;
    for (index = 0; index < 32; index++) {
        player->allocations[index] = 0;
    }
}

/* mwPlyCreateSofdec */
MwsPlayer *fn_12_364CC(MwsCreateParams *params) {
    MwsLibraryWork *work;
    MwsPlayer *player;
    SfdHandle *sfd;
    SFXHandle *sfx;
    int flow_limit;
    int index;
    int sector_count;
    int maximum_bps;
    int file_type;

    if (params == 0) {
        MWSFSVM_Error("E1122612 mwPlyCreateSofdec : cprm is NULL.");
        return 0;
    }
    if (mwsfcre_IsValidBufFmt(params) != 1) {
        return 0;
    }
    work = MWSFLIB_GetLibWorkPtr();
    for (index = 0; index < 8; index++) {
        player = &work->players[index];
        if (player->used == 0) {
            break;
        }
    }
    if (index == 8) {
        MWSFLIB_SetErrCode(-0xB);
        MWSFSVM_Error("W2000 mwPlyCreateSofdec:can't create handle");
        return 0;
    }
    if (mwsfcre_ChkMallocFn(params) == -1) {
        MWSFSVM_Error("E2053006 mwPlyCreateSofdec: Didn't set malloc/free func.");
        return 0;
    }

    if (player != 0) {
        memset(player, 0, sizeof(*player));
    }
    mwsfcre_InitCompoWork(player, params);

    sfd = mwsfcre_CreateSfd(player, params);
    player->sfd = sfd;
    if (player->sfd == 0) {
        MWSFSVM_Error("E2012 mwPlyCreate:can't create SFD");
        mwSfdDestroy(player);
        return 0;
    }
    mwsfcre_AttachPicUsrBuf(player);

    sector_count = params->decoder_count;
    file_type = params->file_type;
    maximum_bps = params->maximum_bps;
    if (sector_count <= 0) {
        sector_count = 1;
    }
    if (file_type == 2) {
        flow_limit = sector_count * (maximum_bps / 8 / 0x800 * 0x800);
    } else if (file_type == 3) {
        flow_limit = sector_count * (maximum_bps / 8 / 0x800 * 0x800);
    } else {
        flow_limit = sector_count * (maximum_bps / 8 / 0x800 * 0x800);
    }
    mwsfcre_SetSfdCond(player, work);

    player->input_sj = SJRBF_Create(player->input_buffer, player->input_buffer_size,
                                   player->input_buffer_extra_size);
    if (player->input_sj == 0) {
        MWSFSVM_Error("E2013 mwPlyCreate:can't create SJ");
        mwSfdDestroy(player);
        return 0;
    }
    player->memory_sj = SJMEM_Create(0, 0);
    if (player->memory_sj == 0) {
        MWSFSVM_Error("E2020 mwPlyCreate:can't create SJ");
        mwSfdDestroy(player);
        return 0;
    }
    player->interface = &lbl_12_data_D38;
    player->flow_limit = flow_limit;
    player->create = *params;
    player->playback_mode = 1;
    player->decoder_server_active = 0;
    player->status = 0;
    player->field_050 = params->composition_mode;
    if (SFD_GetTrHn(sfd, 3, &player->adxt) != 0) {
        player->adxt = 0;
    }
    player->field_06C = 1;
    player->concat_play = 0;
    player->terminating_supply = 0;
    player->paused = 0;
    player->field_073 = 0;
    player->sleeping_server = 0;
    MWSFSVR_SetHnMwplySvrFlg(player, 0);
    MWSFSVR_SetHnSfdSvrFlg(player, 0);
    player->frame_sync = 0;
    player->frames_skipped_display = 0;

    player->stream = MWSTM_Create(player->input_sj);
    if (player->stream == 0) {
        mwSfdDestroy(player);
        return 0;
    }
    MWSFPLY_SetFlowLimit(player);
    player->loader = LSC_Create(player->input_sj);
    player->entry_count = 0;
    LSC_SetStmHndl(player->loader, player->stream);
    if (mwsfcre_MallocCompoWork(player) == -1) {
        mwSfdDestroy(player);
        return 0;
    }
    sfx = MWSFSFX_Create(player->composition_work, player->composition_work_size, params->width, params->height);
    if (sfx == 0) {
        MWSFSVM_Error("E201185: can't create SfxHn");
        mwSfdDestroy(player);
        return 0;
    }
    player->sfx = sfx;
    MWSFSFX_SetCompoMode(player, player->create.composition_mode);
    player->additional_info_sj = MWSFTAG_CreateAinfSj(player);
    if (MWSFTAG_SetAinfSj(player) != 0) {
        MWSFSVM_Error("E201212 mwPlyCreate: can't set AddInfSJ");
        mwSfdDestroy(player);
        return 0;
    }
    MWSFTAG_InitTagInf(player);
    player->used = 1;
    return player;
}

static inline int mwsfcre_IsValidBufFmt(const MwsCreateParams *params) {
    int valid = 1;

    if (params->buffer_format != 0 && params->buffer_format != 3) {
        MWSFSVM_Error(bufferFormatError);
        valid = 0;
    }
    return valid;
}

int mwsfcre_MallocCompoWork(MwsPlayer *player) {
    const MwsCreateParams *create;
    long size;
    void *memory;

    create = &player->create;
    size = MWSFSFX_CalcHnWorkSiz(player->create.width, player->create.height);
    memory = mwsfcre_Malloc(player, size);
    if (memory == 0) {
        MWSFSVM_Error(compositionWorkError);
        mwsfcre_FreeAll(player);
        return -1;
    }
    player->composition_work = memory;
    player->composition_work_size = size;
    if (MWSFTAG_IsUseAinfSj(create) == 1) {
        memory = mwsfcre_Malloc(player, 0x20000);
        if (memory == 0) {
            MWSFSVM_Error(additionalInfoWorkError);
            mwsfcre_FreeAll(player);
            return -1;
        }
        player->additional_info_buffer = memory;
        player->additional_info_buffer_size = 0x20000;
    } else {
        player->additional_info_buffer = 0;
        player->additional_info_buffer_size = 0;
    }
    return 0;
}

inline void mwSfdDestroy(void *handle) {
    MwsPlayer *player = handle;

    if (player == 0) {
        return;
    }
    mwSfdStopDec(player);
    player->used = 0;
    MWSFTAG_DestroyAinfSj(player);
    if (player->sfx != 0) {
        MWSFSFX_Destroy(player->sfx);
    }
    MWSFCRE_DestroySfd(player);
}

/* Not in the retail code. */
static inline void MWSFCRE_DestroySfd(MwsPlayer *player) {
    if (player->loader != 0) {
        LSC_Destroy(player->loader);
    }
    if (player->stream != 0) {
        MWSTM_Destroy(player->stream);
    }
    if (player->input_sj != 0) {
        player->input_sj->interface->destroy(player->input_sj);
    }
    if (player->memory_sj != 0) {
        player->memory_sj->interface->destroy(player->memory_sj);
    }
    if (player->sfd != 0) {
        if (SFD_Destroy(player->sfd) != 0) {
            MWSFLIB_SetErrCode(-0x132);
            MWSFSVM_Error(destroyError);
        }
    }
    MWSST_Destroy(&player->sound);
    mwsfcre_FreeAll(player);
    if (player->allocation_count != 0) {
        MWSFSVM_Error(unreleasedMemoryError);
    }
    memset(player, 0, sizeof(*player));
    player->used = 0;
    player->interface = &lbl_12_data_D38;
}

/* mwPlyGetHdrInf */
void fn_12_35E84(const void *data, int size, MwsHeaderInf *output) {
    MwsHeaderInf inf;
    SfdHeaderInf header;
    int file_type;
    int playable;

    if (data == 0 || output == 0) {
        MWSFSVM_Error(nullHeaderError);
        return;
    }
    if (size <= 0) {
        MWSFSVM_Error(headerSizeError);
        return;
    }
    memset(&inf, 0, sizeof(inf));
    fn_12_23E0C(data, size, &header);
    if (header.is_sofdec == 0 || header.is_valid == 0) {
        *output = inf;
        output->is_playable = 0;
        return;
    }
    file_type = 0;
    if (header.system == 0) {
        if (header.video != 0) {
            if (header.audio == 0) {
                file_type = 2;
            }
        }
    } else {
        if (header.audio == 0) {
            file_type = 3;
        } else {
            file_type = 1;
        }
    }
    inf.file_type = file_type;
    inf.width = header.width;
    inf.height = header.height;
    inf.field_10 = header.frame_rate;
    inf.field_14 = header.sample_rate;
    inf.field_18 = header.channel_count;
    fn_12_336CC(data, size, &inf);
    if (inf.file_type == 0) {
        playable = 0;
    } else if (inf.width * inf.height > 0x65400) {
        playable = 0;
    } else {
        playable = 1;
    }
    inf.is_playable = playable;
    *output = inf;
}

static inline void *mwsfcre_Malloc(MwsPlayer *player, long size) {
    MwsLibraryWork *work;
    void *memory;

    if (player->allocation_count >= 32) {
        MWSFSVM_Error(allocationLimitError);
        return 0;
    }
    if (size < 0) {
        return 0;
    }
    if (player->arena != 0) {
        memory = mwsfcre_ArenaMalloc(player, size);
    } else {
        work = MWSFLIB_GetLibWorkPtr();
        memory = work->malloc_fn(work->allocator_object, size);
    }
    if (memory != 0) {
        player->allocations[player->allocation_count] = memory;
        player->allocation_count++;
    }
    return memory;
}

static inline void *mwsfcre_ArenaMalloc(MwsPlayer *player, long size) {
    void *memory;

    if (player->arena_used + size > player->arena_size) {
        return 0;
    }
    memory = player->arena_cursor;
    player->arena_cursor += size;
    player->arena_used += size;
    return memory;
}

static inline void mwsfcre_FreeAll(MwsPlayer *player) {
    MwsLibraryWork *work;
    int index;
    void *memory;

    for (index = 0; index < 32; index++) {
        int reverse_index = 31 - index;

        memory = player->allocations[reverse_index];
        if (memory != 0) {
            if (player->arena == 0) {
                work = MWSFLIB_GetLibWorkPtr();
                work->free_fn(work->allocator_object, memory);
            }
            player->allocation_count--;
            player->allocations[reverse_index] = 0;
        }
    }
}

void mwPlySetMallocFn(MwsMallocFn malloc_fn, MwsFreeFn free_fn, void *object) {
    MwsLibraryWork *work = MWSFLIB_GetLibWorkPtr();

    work->malloc_fn = malloc_fn;
    work->free_fn = free_fn;
    work->allocator_object = object;
}
