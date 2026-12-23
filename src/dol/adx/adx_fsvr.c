#include "types.h"
#include "msl/string.h"


/* --- dol/ADXERR_Init.c --- */
/* --- dol/ADXERR_Init.c --- */
void ADXERR_Init(void);

/* --- dol/ADXT_ExecFsSvr.c --- */
struct fn_80047608_lbl_8017B158 {
    u32 unk_0;
};
struct fn_80047608_lbl_8017B158 lbl_8017B158[2];
extern void ADXCRS_Lock(void);
extern void ADXCRS_Unlock(void);
extern void ADXSTM_ExecServer(void);
extern void cvFsExecServer(void);
extern void ADXF_ExecServer(void);


void ADXT_ExecFsSvr(void) {
    ADXCRS_Lock();
    if ((s32) lbl_8017B158->unk_0 != 0) {
        ADXCRS_Unlock();
        return;
    }
    lbl_8017B158->unk_0 = 1;
    ADXCRS_Unlock();
    ADXSTM_ExecServer();
    lbl_8017B158->unk_0 = 2;
    cvFsExecServer();
    lbl_8017B158->unk_0 = 5;
    ADXSTM_ExecServer();
    lbl_8017B158->unk_0 = 6;
    ADXF_ExecServer();
    lbl_8017B158->unk_0 = 0;
}
