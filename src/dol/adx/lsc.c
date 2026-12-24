#include "types.h"
#include "msl/string.h"
#include "sofdec/lsc.h"

#define LSC_MAX_OBJECTS 16
#define LSC_MAX_STREAMS 16

typedef void (*LSCStatFunc)(void *object, void *argument);

struct LSCStatCallback {
    LSCStatFunc func;
    void *object;
    void *argument;
};

struct LSCStatCallback lsc_stat_callback;

extern LSCObject lsc_obj[LSC_MAX_OBJECTS];

extern void LSC_LockCrs(void *);
extern void LSC_UnlockCrs(void *);
extern void LSC_CallErrFunc(const char *fmt, ...);
extern void ADXSTM_Stop(ADXStream *);
extern void lsc_ExecHndl(LSCObject *);

void LSC_SetLpFlg(LSCObject *lsc, s32 loop) {
    if (lsc == NULL) {
        LSC_CallErrFunc("E0003: Illigal parameter lsc=NULL\n");
    } else {
        lsc->loop = loop;
    }
}

void LSC_CallStatFunc(void) {
    if (lsc_stat_callback.func != NULL) {
        lsc_stat_callback.func(lsc_stat_callback.object, lsc_stat_callback.argument);
    }
}

s32 LSC_GetFlowLimit(LSCObject *lsc) {
    if (lsc == NULL) {
        LSC_CallErrFunc("E0003: Illigal parameter lsc=NULL\n");
        return -1;
    }
    return lsc->minimum_buffer_size;
}

void LSC_SetFlowLimit(LSCObject *lsc, s32 limit) {
    if (lsc == NULL) {
        LSC_CallErrFunc("E0003: Illigal parameter lsc=NULL\n");
    } else if (limit < 0 || limit > lsc->buffer_size) {
        LSC_CallErrFunc("E0010: Illigal parameter min=%d\n", limit);
    } else {
        lsc->minimum_buffer_size = limit;
    }
}

s32 LSC_GetStmRdSct(LSCObject *lsc, s32 stream_id) {
    s32 i;

    if (lsc == NULL) {
        LSC_CallErrFunc("E0003: Illigal parameter lsc=NULL\n");
        return 0;
    }
    for (i = 0; i < LSC_MAX_STREAMS; i++) {
        if (lsc->stream_info[i].id == stream_id) {
            break;
        }
    }
    if (i == LSC_MAX_STREAMS) {
        LSC_CallErrFunc("E0012: Can not find stream ID =%d\n", stream_id);
        return 0;
    }
    return lsc->stream_info[i].read_sectors;
}

s32 LSC_GetStmStat(LSCObject *lsc, s32 stream_id) {
    s32 i;

    if (lsc == NULL) {
        LSC_CallErrFunc("E0003: Illigal parameter lsc=NULL\n");
        return -1;
    }
    for (i = 0; i < LSC_MAX_STREAMS; i++) {
        if (lsc->stream_info[i].id == stream_id) {
            break;
        }
    }
    if (i == LSC_MAX_STREAMS) {
        LSC_CallErrFunc("E0012: Can not find stream ID =%d\n", stream_id);
        return -1;
    }
    return lsc->stream_info[i].state;
}

const char *LSC_GetStmFname(LSCObject *lsc, s32 stream_id) {
    s32 i;

    if (lsc == NULL) {
        LSC_CallErrFunc("E0003: Illigal parameter lsc=NULL\n");
        return NULL;
    }
    for (i = 0; i < LSC_MAX_STREAMS; i++) {
        if (lsc->stream_info[i].id == stream_id) {
            break;
        }
    }
    if (i == LSC_MAX_STREAMS) {
        LSC_CallErrFunc("E0012: Can not find stream ID =%d\n", stream_id);
        return NULL;
    }
    return lsc->stream_info[i].filename;
}

s32 LSC_GetStmId(LSCObject *lsc, s32 index) {
    if (lsc == NULL) {
        LSC_CallErrFunc("E0003: Illigal parameter lsc=NULL\n");
        return -1;
    }
    if (index < 0 || index >= lsc->stream_count) {
        LSC_CallErrFunc("E0009: Illigal parameter no=%d\n", index);
        return -1;
    }
    return lsc->stream_info[(lsc->read_position + index) % LSC_MAX_STREAMS].id;
}

s32 LSC_GetNumStm(LSCObject *lsc) {
    if (lsc == NULL) {
        LSC_CallErrFunc("E0003: Illigal parameter lsc=NULL\n");
        return -1;
    }
    return lsc->stream_count;
}

s32 LSC_GetStat(LSCObject *lsc) {
    if (lsc == NULL) {
        LSC_CallErrFunc("E0003: Illigal parameter lsc=NULL\n");
        return -1;
    }
    return lsc->state;
}

void LSC_ExecServer(void) {
    u8 local[16];
    s32 i;

    LSC_LockCrs(local);
    for (i = 0; i < LSC_MAX_OBJECTS; i++) {
        if (lsc_obj[i].used == 1) {
            lsc_ExecHndl(&lsc_obj[i]);
        }
    }
    LSC_UnlockCrs(local);
}

static inline void lsc_ResetEntries(LSCObject *lsc) {
    if (lsc == NULL) {
        LSC_CallErrFunc("E0003: Illigal parameter lsc=NULL\n");
    } else if (lsc->state == 0) {
        lsc->write_position = 0;
        lsc->read_position = 0;
        lsc->stream_count = 0;
    }
}

void LSC_Stop(LSCObject *lsc) {
    if (lsc == NULL) {
        LSC_CallErrFunc("E0003: Illigal parameter lsc=NULL\n");
        return;
    }
    if (lsc->state != 0) {
        lsc->state = 0;
        if (lsc->stream != NULL && lsc->reading == 1) {
            ADXSTM_Stop(lsc->stream);
            lsc->reading = 0;
        }
        lsc->file_sectors = 0;
        lsc_ResetEntries(lsc);
        lsc->error_count = 0;
    }
}

void LSC_Start(LSCObject *lsc) {
    s32 critical_state;

    if (lsc == NULL) {
        LSC_CallErrFunc("E0003: Illigal parameter lsc=NULL\n");
        return;
    }
    LSC_LockCrs(&critical_state);
    if (lsc->state != 0) {
        LSC_Stop(lsc);
    }
    if (lsc->stream_count > 0) {
        lsc->state = 2;
    } else {
        lsc->state = 1;
    }
    LSC_UnlockCrs(&critical_state);
}

static inline LSCStreamInfo *lsc_GetWriteEntry(LSCObject *lsc) {
    return &lsc->stream_info[lsc->write_position];
}

s32 LSC_EntryFileRange(LSCObject *lsc, const char *filename, void *directory, s32 offset, s32 sector_count) {
    LSCStreamInfo *info;
    s32 stream_id;
    u32 *words;
    unsigned long i;
    unsigned long filename_length;

    if (lsc == 0) {
        LSC_CallErrFunc("E0003: Illigal parameter lsc=NULL\n");
        return -1;
    }
    if (lsc->stream_count >= 16) {
        return -1;
    }
    if (filename == 0) {
        LSC_CallErrFunc("E0011: Illigal parameter fname=%s\n", filename);
        return -1;
    }

    words = (u32 *)filename;
    stream_id = lsc->stream_info[(lsc->write_position + 15) % 16].id;
    info = lsc_GetWriteEntry(lsc);
    stream_id = (stream_id == 0x7FFFFFFF) ? 0 : stream_id + 1;
    info->id = stream_id;
    info->filename = filename;
    filename_length = strlen(filename) / 4;
    info->filename_checksum = 0;
    for (i = 0; i < filename_length; i++) {
        info->filename_checksum += words[i];
    }
    info->offset = offset;
    info->sector_count = sector_count;
    info->directory = directory;
    info->state = 0;
    info->read_sectors = 0;

    lsc->stream_count++;
    lsc->write_position = (lsc->write_position + 1) % 16;
    if (lsc->state == 1) {
        lsc->state = 2;
    }
    return stream_id;
}

s32 LSC_EntryFname(LSCObject *lsc, const char *filename) {
    return LSC_EntryFileRange(lsc, filename, NULL, 0, 0xFFFFF);
}

void LSC_SetStmHndl(LSCObject *lsc, ADXStream *stream) {
    lsc->stream = stream;
}

void LSC_Destroy(LSCObject *lsc) {
    if (lsc != NULL) {
        LSC_Stop(lsc);
        lsc->used = 0;
        memset(lsc, 0, sizeof(LSCObject));
    }
}

static inline LSCObject *lsc_FindFree(void) {
    LSCObject *lsc = NULL;
    s32 i;

    for (i = 0; i < LSC_MAX_OBJECTS; i++) {
        if (lsc_obj[i].used == 0) {
            lsc = &lsc_obj[i];
            break;
        }
    }
    return lsc;
}

LSCObject *LSC_Create(SJ *sj) {
    u8 lock[8];
    LSCObject *lsc;
    s32 i;

    if (sj == NULL) {
        LSC_CallErrFunc("E0001: Illigal parameter=sj (LSC_Create)\n");
        return NULL;
    }

    LSC_LockCrs(lock);
    lsc = lsc_FindFree();

    if (lsc == NULL) {
        LSC_CallErrFunc("E0002: Not enough instance (LSC_Create)\n");
    } else {
        lsc->sj = sj;
        lsc->state = 0;
        lsc->buffer_size = sj->interface->get_num_data(sj, 0) + sj->interface->get_num_data(sj, 1);
        lsc->minimum_buffer_size = lsc->buffer_size * 8 / 10;
        for (i = 0; i < LSC_MAX_STREAMS; i++) {
            lsc->stream_info[i].state = 0;
        }
        lsc->used = 1;
    }
    LSC_UnlockCrs(lock);
    return lsc;
}
