#include "sofdec/mwply.h"
#include "msl/string.h"
#include "msl/stdio.h"

/* mwsfdlib.c (CRI MWPLY): library start, end and error report. The library is compiled with
 * deferred inlining, so this file is in the opposite order of the retail code. */

typedef struct SfdTransportInterface SfdTransportInterface;

typedef struct SfdTransportRegistry {
    const SfdTransportInterface *entries[15];
} SfdTransportRegistry;

typedef struct SfdLibraryConfig {
    const SfdTransportRegistry *transport_registry;
    int vsync_frequency;
} SfdLibraryConfig;

extern const SfdTransportInterface SFD_tr_in_mem; /* SFD_tr_in_mem */
extern const SfdTransportInterface SFD_tr_sd_mps; /* SFD_tr_sd_mps */
extern const SfdTransportInterface SFD_tr_vd_mpv; /* SFD_tr_vd_mpv */
extern const SfdTransportInterface SFD_tr_vo_manu; /* SFD_tr_vo_manu */
extern const SfdTransportInterface SFD_tr_ad_adxt; /* SFD_tr_ad_adxt */
extern const SfdTransportInterface SFD_tr_ao_auto_p; /* SFD_tr_ao_auto_p */
extern const SfdTransportInterface SFD_tr_uo; /* SFD_tr_uo */

extern int mwg_vcnt; /* mwg_vcnt */

extern void ADXT_Init(void);               /* ADXT_Init */
extern void ADXT_Finish(void);
extern void LSC_Init(void);               /* LSC_Init */
extern void LSC_Finish(void);               /* LSC_Finish */
extern void LSC_EntryErrFunc(void (*callback)(void *object, const char *message), void *object); /* LSC_EntryErrFunc */
extern void SJMEM_Init(void);               /* SJMEM_Init */
extern void SJMEM_Finish(void);               /* SJMEM_Finish */
extern void SJRBF_Init(void);               /* SJRBF_Init */
extern void SJRBF_Finish(void);               /* SJRBF_Finish */
extern void SJUNI_Init(void);               /* SJUNI_Init */
extern void SJUNI_Finish(void);               /* SJUNI_Finish */
extern int SFD_IsVersionCompatible(const char *version, int handle_size);                   /* SFD_IsVersionCompatible */
extern int SFD_Init(SfdLibraryConfig *config);                               /* SFD_Init */
extern int SFD_Finish(void);                                                   /* SFD_Finish */
extern int SFD_SetErrFn(SfdHandle *handle, void (*callback)(MwsPlayer *object, int error), MwsPlayer *object); /* SFD_SetErrFn */
extern void MWSFSVM_Init(void);               /* MWSFSVM_Init */
extern void MWSFSVM_Finish(void);               /* MWSFSVM_Finish */
extern void MWSFSVM_EntryIdVfunc(int id, int (*function)(void *object), void *object); /* MWSFSVM_EntryIdVfunc */
extern void MWSFSVM_DeleteVfunc(void);               /* MWSFSVM_DeleteVfunc */
extern void MWSFSVM_EntryMainFunc(int (*function)(void *object), void *object);         /* MWSFSVM_EntryMainFunc */
extern void MWSFSVM_DeleteMainFunc(void);               /* MWSFSVM_DeleteMainFunc */
extern void MWSFSVM_EntryIdleFunc(int (*function)(void *object), void *object);         /* MWSFSVM_EntryIdleFunc */
extern void MWSFSVM_DeleteIdleFunc(void);               /* MWSFSVM_DeleteIdleFunc */
extern int MWSTM_InitStatic(void);                /* MWSTM_InitStatic */
extern int MWSTM_FinishStatic(void);                /* MWSTM_FinishStatic */
extern void MWSFSFX_Init(void);               /* MWSFSFX_Init */
extern void MWSFSFX_Finish(void);               /* MWSFSFX_Finish */
extern void MWSFSVR_SetMwsfdSvrFlg(int enabled);        /* MWSFSVR_SetMwsfdSvrFlg */
extern int MWSFSVR_VsyncThrdProc(void *object);        /* MWSFSVR_VsyncThrdProc */
extern int MWSFSVR_MainThrdProc(void *object);        /* MWSFSVR_MainThrdProc */
extern int MWSFSVR_IdleThrdProc(void *object);        /* MWSFSVR_IdleThrdProc */

const char mwsfd_ver_str[0x54] = /* mwsfd_ver_str */
    "\nMWSFD/GC Ver.2.73 Build:May  9 2003 15:17:37\n\0"
    "Append: MW2407 GC05Sep2002Patch3\n";
static const SfdTransportRegistry mwsfd_trentry = {{
    &SFD_tr_in_mem, &SFD_tr_sd_mps, &SFD_tr_vd_mpv, &SFD_tr_vo_manu,
    &SFD_tr_ad_adxt, &SFD_tr_ao_auto_p, &SFD_tr_uo,
    0, 0, 0, 0, 0, 0, 0, 0
}};
static const SfdLibraryConfig mwsfd_initsfdpara = {&mwsfd_trentry, 0xEA24};
const int mwsfd_siz_mwplyhn = sizeof(MwsPlayer);

static const char *cri_verstr_ptr;
MwsLibraryWork mwsfd_libwork; /* mwsfd_libwork */
static int mwg_sfd_errcode[16];
static int mwg_sfd_errcnt;
static char mwg_sfd_errstr[0x80];
MwsPlayer *mwsfd_err_mwsfdhn;
SfdHandle *mwsfd_err_sfdhn;
int mwsfd_init_flag; /* mwsfd_init_flag */
int mwsfd_init_cnt; /* mwsfd_init_cnt */

void MWSFLIB_SfdErrFunc(MwsPlayer *player, int error);
static void mwsflib_InitLibWork(MwsInitParam *parameter);
static int mwPlySfdInit(int vsync_frequency);

MwsLibraryWork *MWSFLIB_GetLibWorkPtr(void) {
    return &mwsfd_libwork;
}

void mwsflib_LscErrFunc(void *object, const char *message) {
    MWSFSVM_Error(message);
}

void mwPlyInitSfdFx(MwsInitParam *parameter) {
    if (parameter == 0) {
        MWSFSVM_Error("E1122611 mwPlyInitSfdFx: iprm is NULL.");
        return;
    }
    cri_verstr_ptr = mwsfd_ver_str;
    MWSFSVM_Init();
    parameter->display_latency -= 2;
    if (parameter->display_latency < 0) {
        parameter->display_latency = 0;
    }
    if (mwsfd_init_cnt == 0) {
        ADXT_Init();
        SJRBF_Init();
        SJMEM_Init();
        SJUNI_Init();
        if (MWSTM_InitStatic() != 0) {
            MWSFLIB_SetErrCode(-0x65);
            MWSFSVM_Error("E2005 mwPlyInitSfdFx: can't init GSC");
        }
        mwsflib_InitLibWork(parameter);
        mwg_vcnt = 0;
        if (mwPlySfdInit((int)(0.5 + parameter->frame_rate * 1000.0f)) != 0) {
            MWSFSVM_Error("ERR20010421A : mwPlyInitSfdFx");
        }
        mwsfd_init_flag = 1;
        MWSFD_SetCond(0, 0x1B, parameter->frame_rate);
        MWSFD_SetCond(0, 7, 1);
        LSC_Init();
        LSC_EntryErrFunc(mwsflib_LscErrFunc, 0);
        MWSFSFX_Init();
        MWSFSVM_EntryIdVfunc(2, MWSFSVR_VsyncThrdProc, 0);
        MWSFSVM_EntryMainFunc(MWSFSVR_MainThrdProc, 0);
        MWSFSVM_EntryIdleFunc(MWSFSVR_IdleThrdProc, 0);
    }
    mwsfd_init_cnt++;
}

static void mwsflib_SetLibPrm(void *library, MwsInitParam *parameter) {
    MwsLibraryWork *work = library;

    if (parameter != 0) {
        work->frame_rate = parameter->frame_rate;
        work->display_cycle = parameter->display_cycle;
        work->display_latency = parameter->display_latency;
        work->server_mode = parameter->server_mode;
    } else {
        work->frame_rate = 59.94f;
        work->display_cycle = 1;
        work->display_latency = 1;
        work->server_mode = 0;
    }
}

static void mwsflib_InitLibWork(MwsInitParam *parameter) {
    MwsLibraryWork *work = &mwsfd_libwork;

    memset(work, 0, sizeof(mwsfd_libwork));
    MWSFSVR_SetMwsfdSvrFlg(0);
    work->vsync_lock = 0;
    mwsflib_SetLibPrm(work, parameter);
    work->use_picture_user_data = 1;
    work->pause_border = 1;
}

static int mwPlySfdInit(int vsync_frequency) {
    SfdLibraryConfig config = mwsfd_initsfdpara;

    config.vsync_frequency = vsync_frequency;
    if (SFD_IsVersionCompatible("1.852", 0x29D8) != 1) {
        MWSFSVM_Error("E011081 mwPlySfdInit: Not compatible SFD Version.");
        return -1;
    }
    if (SFD_Init(&config) != 0) {
        return MWSFLIB_SetErrCode(-0x12D);
    }
    if (SFD_SetErrFn(0, MWSFLIB_SfdErrFunc, 0) != 0) {
        return MWSFLIB_SetErrCode(-0x12F);
    }
    return 0;
}

int MWSFD_GetUsePicUsr(void) {
    return mwsfd_libwork.use_picture_user_data;
}

int MWSFD_GetPauseBdr(void) {
    return mwsfd_libwork.pause_border;
}

void mwPlyFinishSfdFx(void) {
    MwsLibraryWork *work = &mwsfd_libwork;
    int i;

    if (--mwsfd_init_cnt == 0) {
        for (i = 0; i < 8; i++) {
            MwsPlayer *player = &work->players[i];
            if (player->used == 1) {
                mwSfdDestroy(player);
            }
        }
        MWSFSVM_DeleteVfunc();
        MWSFSVM_DeleteMainFunc();
        MWSFSVM_DeleteIdleFunc();
        MWSFSFX_Finish();
        LSC_Finish();
        SFD_Finish();
        ADXT_Finish();
        MWSTM_FinishStatic();
        SJUNI_Finish();
        SJMEM_Finish();
        SJRBF_Finish();
        MWSFSVM_Finish();
    }
}

int MWSFLIB_SetErrCode(int error) {
    mwsfd_libwork.error_code = error;
    if (error == 0) {
        return 0;
    }
    return error;
}

void MWSFLIB_SfdErrFunc(MwsPlayer *player, int error) {
    if (player != 0) {
        SfdHandle *sfd = mwPlyGetSfdHn(player);
        mwsfd_err_mwsfdhn = player;
        mwsfd_err_sfdhn = sfd;
    } else {
        mwsfd_err_mwsfdhn = 0;
        mwsfd_err_sfdhn = 0;
    }
    if (error != 0) {
        mwg_sfd_errcode[mwg_sfd_errcnt] = error;
        if (mwg_sfd_errcnt < 15) {
            mwg_sfd_errcnt++;
        }
    }
    switch (error) {
    case 0xFFFFFFFD:
    case 0xFFFFFFFE:
        sprintf(mwg_sfd_errstr, "DATA ERROR(%08X)", error);
        break;
    case 0xFF000F17:
    case 0xFF000F18:
        sprintf(mwg_sfd_errstr, "SFD ERROR(%08X): width, height of cprm is short.", error);
        break;
    case 0xFF000F1C:
        sprintf(mwg_sfd_errstr,
                "SFD ERROR(%08X): Picture data size is large. Please increase MAXBPS of creation parameter.", error);
        break;
    default:
        sprintf(mwg_sfd_errstr, "SFD ERROR(%08X)", error);
        break;
    }
    MWSFSVM_Error(mwg_sfd_errstr);
}
