#include "sofdec/adx_status.h"
#include "sofdec/adx_lib.h"
#include "types.h"
#include "dolphin/os/OSInterrupt.h"
#include "msl/string.h"
#include "sofdec/lsc.h"

/* read through a volatile lvalue so the access is not optimised away */



static inline void lsc_StatRead(LSCObject *lsc) {
    LSCStreamInfo *info;
    s32 state;

    if (lsc->stream == 0) {
        LSC_CallErrFunc("E0007: lsc->fp=NULL\n");
        return;
    }

    info = &lsc->stream_info[lsc->read_position];
    state = ADXSTM_GetStat(lsc->stream);
    if (state == ADXSTM_STATUS_ERROR) {
        lsc->state = LSC_STATUS_ERROR;
    } else if (state == ADXSTM_STATUS_READING) {
        info->read_sectors = ADXSTM_Tell(lsc->stream);
    } else if (state == ADXSTM_STATUS_END) {
        info->read_sectors = lsc->file_sectors;
        info->state = LSC_STREAM_END;
    }
}

static inline void lsc_StatEnd(LSCObject *lsc) {
    const char *filename = 0;
    void *directory = 0;
    s32 offset = 0;
    s32 sector_count = 0;
    LSCStreamInfo *info;

    if (lsc->stream != 0) {
        if (lsc->loop == 1) {
            info = &lsc->stream_info[lsc->read_position];
            filename = info->filename;
            directory = info->directory;
            offset = info->offset;
            sector_count = info->sector_count;
        }

        lsc->stream_count--;
        lsc->read_position = (lsc->read_position + 1) % 16;

        if (lsc->stream_count <= 0) {
            LSC_CallStatFunc();
            lsc->state = LSC_STATUS_WAIT;
        }

        if (lsc->loop == 1) {
            LSC_EntryFileRange(lsc, filename, directory, offset, sector_count);
        }
    }
}

static inline void lsc_StatWait(LSCObject *lsc) {
    LSCStreamInfo *info;

    info = &lsc->stream_info[lsc->read_position];
    if (lsc->stream_count <= 0) {
        return;
    }

    ADXSTM_StopNw(lsc->stream);
    ADXSTM_ReleaseFileNw(lsc->stream);
    ADXSTM_BindFileNw(lsc->stream, info->filename, info->directory, info->offset, info->sector_count);
    ADXSTM_SetEos(lsc->stream, info->sector_count);
    lsc->file_sectors = info->sector_count;
    info->read_sectors = 0;
    lsc->reading = 0;

    if (lsc->reading == 0) {
        ADXSTM_SetBufSize(lsc->stream, lsc->minimum_buffer_size, lsc->buffer_size);
        ADXSTM_Seek(lsc->stream, 0);
        ADXSTM_Start(lsc->stream);
        lsc->reading = 1;
    }

    info->state = LSC_STREAM_READING;
}

void lsc_ExecHndl(LSCObject *lsc) {
    if (lsc->paused == 1) {
        return;
    }
    if (lsc->state != LSC_STATUS_READING) {
        return;
    }
    if (lsc->stream_count <= 0) {
        return;
    }

    if (lsc->stream_info[lsc->read_position].state == ADXSTM_STATUS_STOP) {
        lsc_StatRead(lsc);
    }

    if (lsc->stream_info[lsc->read_position].state == ADXSTM_STATUS_READING) {
        lsc_StatEnd(lsc);
    }

    if (lsc->stream_info[lsc->read_position].state != 0) {
        return;
    }

    lsc_StatWait(lsc);
}
