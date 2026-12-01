#include "sofdec/mwply.h"

/* mwsfdlib.c (CRI MWPLY): library start, end and error report. The library is compiled with
 * deferred inlining, so this file is in the opposite order of the retail code. */

typedef struct SfdTransportInterface SfdTransportInterface;

typedef struct SfdTransportRegistry {
    const SfdTransportInterface *entries[15];
} SfdTransportRegistry;

typedef struct SfdLibraryConfig {
    const SfdTransportRegistry *transport_registry;
    int timer_source;
} SfdLibraryConfig;

extern const SfdTransportInterface lbl_12_rodata_B58; /* SFD_tr_in_mem */
extern const SfdTransportInterface lbl_12_rodata_B90; /* SFD_tr_sd_mps */
extern const SfdTransportInterface lbl_12_rodata_BD8; /* SFD_tr_vd_mpv */
extern const SfdTransportInterface lbl_12_rodata_EC8; /* SFD_tr_vo_manu */
extern const SfdTransportInterface lbl_12_rodata_A18; /* SFD_tr_ad_adxt */
extern const SfdTransportInterface lbl_12_rodata_A80; /* SFD_tr_ao_auto_p */
extern const SfdTransportInterface lbl_12_rodata_E90; /* SFD_tr_uo */

extern int lbl_12_bss_1CC5C; /* mwg_vcnt */

extern void *memset(void *destination, int value, u32 size);
extern int sprintf(char *buffer, const char *format, ...);
extern void fn_800411F4(void);               /* ADXT_Init */
extern void ADXT_Finish(void);
extern void fn_8005741C(void);               /* LSC_Init */
extern void fn_80057378(void);               /* LSC_Finish */
extern void fn_800566BC(void (*callback)(void *object, const char *message), void *object); /* LSC_EntryErrFunc */
extern void fn_80057D0C(void);               /* SJMEM_Init */
extern void fn_80057CC4(void);               /* SJMEM_Finish */
extern void fn_80058680(void);               /* SJRBF_Init */
extern void fn_80058630(void);               /* SJRBF_Finish */
extern void fn_80058754(void);               /* SJUNI_Init */
extern void fn_8005870C(void);               /* SJUNI_Finish */
extern int fn_12_24D68(const char *version, int handle_size);                   /* SFD_IsVersionCompatible */
extern int fn_12_24C48(SfdLibraryConfig *config);                               /* SFD_Init */
extern int fn_12_24B80(void);                                                   /* SFD_Finish */
extern int fn_12_249BC(SfdHandle *handle, void (*callback)(MwsPlayer *object, int error), MwsPlayer *object); /* SFD_SetErrFn */
extern void fn_12_34E4C(void);               /* MWSFSVM_Init */
extern void fn_12_34E2C(void);               /* MWSFSVM_Finish */
extern void fn_12_34DE4(int id, int (*function)(void *object), void *object); /* MWSFSVM_EntryIdVfunc */
extern void fn_12_34DB4(void);               /* MWSFSVM_DeleteVfunc */
extern void fn_12_34D1C(int (*function)(void *object), void *object);         /* MWSFSVM_EntryMainFunc */
extern void fn_12_34CEC(void);               /* MWSFSVM_DeleteMainFunc */
extern void fn_12_34D80(int (*function)(void *object), void *object);         /* MWSFSVM_EntryIdleFunc */
extern void fn_12_34D50(void);               /* MWSFSVM_DeleteIdleFunc */
extern int fn_12_35004(void);                /* MWSTM_InitStatic */
extern int fn_12_34FFC(void);                /* MWSTM_FinishStatic */
extern void fn_12_35E04(void);               /* MWSFSFX_Init */
extern void fn_12_35DBC(void);               /* MWSFSFX_Finish */
extern void fn_12_3A970(int enabled);        /* MWSFSVR_SetMwsfdSvrFlg */
extern int fn_12_3ADC4(void *object);        /* MWSFSVR_VsyncThrdProc */
extern int fn_12_3ACD0(void *object);        /* MWSFSVR_MainThrdProc */
extern int fn_12_3AC70(void *object);        /* MWSFSVR_IdleThrdProc */

const char lbl_12_rodata_2270[0x54] = /* mwsfd_ver_str */
    "\nMWSFD/GC Ver.2.73 Build:May  9 2003 15:17:37\n\0"
    "Append: MW2407 GC05Sep2002Patch3\n";
static const SfdTransportRegistry mwsfd_trentry = {{
    &lbl_12_rodata_B58, &lbl_12_rodata_B90, &lbl_12_rodata_BD8, &lbl_12_rodata_EC8,
    &lbl_12_rodata_A18, &lbl_12_rodata_A80, &lbl_12_rodata_E90,
    0, 0, 0, 0, 0, 0, 0, 0
}};
static const SfdLibraryConfig mwsfd_initsfdpara = {&mwsfd_trentry, 0xEA24};
const int mwsfd_siz_mwplyhn = sizeof(MwsPlayer);

static const char *cri_verstr_ptr;
MwsLibraryWork lbl_12_bss_1BAAC; /* mwsfd_libwork */
static int mwg_sfd_errcode[16];
static int mwg_sfd_errcnt;
static char mwg_sfd_errstr[0x80];
MwsPlayer *mwsfd_err_mwsfdhn;
SfdHandle *mwsfd_err_sfdhn;
int lbl_12_bss_1B9DC; /* mwsfd_init_flag */
int lbl_12_bss_1B9D8; /* mwsfd_init_cnt */

void fn_12_388C4(MwsPlayer *player, int error);
static void mwsflib_InitLibWork(MwsInitParam *parameter);
static int mwPlySfdInit(int timer_source);

/* MWSFLIB_GetLibWorkPtr */
MwsLibraryWork *fn_12_38DBC(void) {
    return &lbl_12_bss_1BAAC;
}

/* mwsflib_LscErrFunc */
void fn_12_38D94(void *object, const char *message) {
    MWSFSVM_Error(message);
}

/* mwPlyInitSfdFx */
void fn_12_38AF0(MwsInitParam *parameter) {
    if (parameter == 0) {
        MWSFSVM_Error("E1122611 mwPlyInitSfdFx: iprm is NULL.");
        return;
    }
    cri_verstr_ptr = lbl_12_rodata_2270;
    fn_12_34E4C();
    parameter->frame_pool -= 2;
    if (parameter->frame_pool < 0) {
        parameter->frame_pool = 0;
    }
    if (lbl_12_bss_1B9D8 == 0) {
        fn_800411F4();
        fn_80058680();
        fn_80057D0C();
        fn_80058754();
        if (fn_12_35004() != 0) {
            fn_12_38A0C(-0x65);
            MWSFSVM_Error("E2005 mwPlyInitSfdFx: can't init GSC");
        }
        mwsflib_InitLibWork(parameter);
        lbl_12_bss_1CC5C = 0;
        if (mwPlySfdInit((int)(0.5 + parameter->frame_rate * 1000.0f)) != 0) {
            MWSFSVM_Error("ERR20010421A : mwPlyInitSfdFx");
        }
        lbl_12_bss_1B9DC = 1;
        fn_12_3A3CC(0, 0x1B, parameter->frame_rate);
        fn_12_3A3CC(0, 7, 1);
        fn_8005741C();
        fn_800566BC(fn_12_38D94, 0);
        fn_12_35E04();
        fn_12_34DE4(2, fn_12_3ADC4, 0);
        fn_12_34D1C(fn_12_3ACD0, 0);
        fn_12_34D80(fn_12_3AC70, 0);
    }
    lbl_12_bss_1B9D8++;
}

static void mwsflib_SetLibPrm(void *library, MwsInitParam *parameter) {
    MwsLibraryWork *work = library;

    if (parameter != 0) {
        work->frame_rate = parameter->frame_rate;
        work->video_frequency = parameter->video_frequency;
        work->frame_pool = parameter->frame_pool;
        work->server_mode = parameter->server_mode;
    } else {
        work->frame_rate = 59.94f;
        work->video_frequency = 1;
        work->frame_pool = 1;
        work->server_mode = 0;
    }
}

static void mwsflib_InitLibWork(MwsInitParam *parameter) {
    MwsLibraryWork *work = &lbl_12_bss_1BAAC;

    memset(work, 0, sizeof(lbl_12_bss_1BAAC));
    fn_12_3A970(0);
    work->vsync_lock = 0;
    mwsflib_SetLibPrm(work, parameter);
    work->use_picture_user_data = 1;
    work->pause_border = 1;
}

static int mwPlySfdInit(int timer_source) {
    SfdLibraryConfig config = mwsfd_initsfdpara;
    int result;

    config.timer_source = timer_source;
    if (fn_12_24D68("1.852", 0x29D8) != 1) {
        MWSFSVM_Error("E011081 mwPlySfdInit: Not compatible SFD Version.");
        return -1;
    }
    if (fn_12_24C48(&config) != 0) {
        return fn_12_38A0C(-0x12D);
    }
    if (fn_12_249BC(0, fn_12_388C4, 0) != 0) {
        return fn_12_38A0C(-0x12F);
    }
    return 0;
}

/* MWSFD_GetUsePicUsr */
int fn_12_38AE0(void) {
    return lbl_12_bss_1BAAC.use_picture_user_data;
}

/* MWSFD_GetPauseBdr */
int fn_12_38AD0(void) {
    return lbl_12_bss_1BAAC.pause_border;
}

/* mwPlyFinishSfdFx */
void fn_12_38A2C(void) {
    MwsLibraryWork *work = &lbl_12_bss_1BAAC;
    int i;

    if (--lbl_12_bss_1B9D8 == 0) {
        for (i = 0; i < 8; i++) {
            MwsPlayer *player = &work->players[i];
            if (player->used == 1) {
                mwSfdDestroy(player);
            }
        }
        fn_12_34DB4();
        fn_12_34CEC();
        fn_12_34D50();
        fn_12_35DBC();
        fn_80057378();
        fn_12_24B80();
        ADXT_Finish();
        fn_12_34FFC();
        fn_8005870C();
        fn_80057CC4();
        fn_80058630();
        fn_12_34E2C();
    }
}

/* MWSFLIB_SetErrCode */
int fn_12_38A0C(int error) {
    lbl_12_bss_1BAAC.error_code = error;
    if (error == 0) {
        return 0;
    }
    return error;
}

/* MWSFLIB_SfdErrFunc */
void fn_12_388C4(MwsPlayer *player, int error) {
    if (player != 0) {
        SfdHandle *sfd = fn_12_3A7D8(player);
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
