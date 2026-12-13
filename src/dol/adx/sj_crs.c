#include "types.h"

typedef struct SJ SJ;
typedef struct ADXStream ADXStream;

typedef struct LSCStreamInfo {
    s32 id;
    const char *filename;
    u32 filename_checksum;
    void *directory;
    s32 offset;
    s32 sector_count;
    s32 state;
    s32 read_sectors;
} LSCStreamInfo;

typedef struct LSCObject {
    s8 used;
    s8 state;
    s8 reading;
    s8 loop;
    s8 paused;
    u8 reserved_05[3];
    SJ *sj;
    s32 reserved_0C;
    s32 reserved_10;
    s32 minimum_buffer_size;
    s32 buffer_size;
    s32 write_position;
    s32 read_position;
    s32 stream_count;
    ADXStream *stream;
    s32 file_sectors;
    s32 reserved_30;
    s32 reserved_34;
    LSCStreamInfo stream_info[16];
} LSCObject;

/* read through a volatile lvalue so the access is not optimised away */
extern volatile u32 lbl_800922C0[];
s32 lbl_8018AE10[1];
s32 lbl_8018AE14;

extern void LSC_LockCrs(void *);
extern void LSC_Destroy(void *);
extern void *memset(void *, int, u32);
extern void LSC_EntryErrFunc(int, int);
extern void LSC_UnlockCrs();
extern void LSC_CallErrFunc(const char *format, ...);
extern void LSC_CallStatFunc(void);
extern s32 LSC_EntryFileRange(LSCObject *lsc, const char *filename, void *directory, s32 offset, s32 sector_count);
extern s32 ADXSTM_GetStat(ADXStream *stream);
extern s32 ADXSTM_Tell(ADXStream *stream);
extern void ADXSTM_StopNw(ADXStream *stream);
extern void ADXSTM_ReleaseFileNw(ADXStream *stream);
extern void ADXSTM_BindFileNw(ADXStream *stream, const char *filename, void *directory, s32 offset, s32 sector_count);
extern void ADXSTM_SetEos(ADXStream *stream, s32 sector_count);
extern s32 fn_8004A550(ADXStream *stream, s32 minimum_size, s32 buffer_size);
extern void ADXSTM_Seek(ADXStream *stream, s32 position);
extern void ADXSTM_Start(ADXStream *stream);
extern u32 OSRestoreInterrupts(u32);
extern u32 OSDisableInterrupts(void);

void LSC_Finish(void);

void LSC_Init(void);

static inline void lsc_StatRead(LSCObject *lsc) {
    LSCStreamInfo *info;
    s32 state;

    if (lsc->stream == 0) {
        LSC_CallErrFunc("E0007: lsc->fp=NULL\n");
        return;
    }

    info = &lsc->stream_info[lsc->read_position];
    state = ADXSTM_GetStat(lsc->stream);
    if (state == 4) {
        lsc->state = 3;
    } else if (state == 2) {
        info->read_sectors = ADXSTM_Tell(lsc->stream);
    } else if (state == 3) {
        info->read_sectors = lsc->file_sectors;
        info->state = 2;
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
            lsc->state = 1;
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
        fn_8004A550(lsc->stream, lsc->minimum_buffer_size, lsc->buffer_size);
        ADXSTM_Seek(lsc->stream, 0);
        ADXSTM_Start(lsc->stream);
        lsc->reading = 1;
    }

    info->state = 1;
}

void lsc_ExecHndl(LSCObject *lsc);

void SJCRS_Unlock(void) {
    /* refcount is decremented from interrupt context; the test must re-read it */
    volatile s32 *counter = (volatile s32 *)&lbl_8018AE10;
    *counter = *counter - 1;
    if (*counter == 0) {
        OSRestoreInterrupts(lbl_8018AE14);
    }
}

u32 SJCRS_Lock(void) {
    u32 v1;
    u32 t0;
    if ((s32)lbl_8018AE10[0] == 0) {
        t0 = OSDisableInterrupts();
        lbl_8018AE14 = t0;
    }
    v1 = lbl_8018AE10[0];
    lbl_8018AE10[0] = v1 + 1;
    return v1;
}
