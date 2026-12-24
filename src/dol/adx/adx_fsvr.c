#include "sofdec/adx_lib.h"
#include "types.h"
#include "msl/string.h"



s32 adxt_fs_server_step[2];


void ADXT_ExecFsSvr(void) {
    ADXCRS_Lock();
    if (adxt_fs_server_step[0] != 0) {
        ADXCRS_Unlock();
        return;
    }
    adxt_fs_server_step[0] = 1;
    ADXCRS_Unlock();
    ADXSTM_ExecServer();
    adxt_fs_server_step[0] = 2;
    cvFsExecServer();
    adxt_fs_server_step[0] = 5;
    ADXSTM_ExecServer();
    adxt_fs_server_step[0] = 6;
    ADXF_ExecServer();
    adxt_fs_server_step[0] = 0;
}
