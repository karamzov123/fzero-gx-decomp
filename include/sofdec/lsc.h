#ifndef SOFDEC_LSC_H
#define SOFDEC_LSC_H

#include "types.h"
#include "sofdec/sj.h"
#include "layout_check.h"

/* CRI LSC (linked stream controller): feeds one ADXSTM stream from a ring of sixteen queued file ranges. */
typedef struct ADXStream ADXStream;
typedef void (*LscErrFn)(void *object, const char *message);

typedef struct LSCStreamInfo {
    /* 0x00 */ s32 id;
    /* 0x04 */ const char *filename;
    /* 0x08 */ u32 filename_checksum;
    /* 0x0C */ void *directory;
    /* 0x10 */ s32 offset;
    /* 0x14 */ s32 sector_count;
    /* 0x18 */ s32 state;
    /* 0x1C */ s32 read_sectors;
} LSCStreamInfo;

typedef struct LSCObject {
    /* 0x00 */ s8 used;
    /* 0x01 */ s8 state;
    /* 0x02 */ s8 reading;
    /* 0x03 */ s8 loop;
    /* 0x04 */ s8 paused;
    /* 0x05 */ u8 reserved_05[3];
    /* 0x08 */ SJ *sj;
    /* 0x0C */ SJCK chunk;
    /* 0x14 */ s32 minimum_buffer_size;
    /* 0x18 */ s32 buffer_size;
    /* 0x1C */ s32 write_position;
    /* 0x20 */ s32 read_position;
    /* 0x24 */ s32 stream_count;
    /* 0x28 */ ADXStream *stream;
    /* 0x2C */ s32 file_sectors;
    /* 0x30 */ s32 requested_sectors;
    /* 0x34 */ s32 error_count;
    /* 0x38 */ LSCStreamInfo stream_info[16];
} LSCObject; /* 0x238 */

#ifdef __MWERKS__
CHECK_SIZE(LSCObject, 0x238);
#endif
/* dol/adx/lsc.c */
void LSC_SetLpFlg(LSCObject *lsc, s32 loop);
void LSC_CallStatFunc(void);
void LSC_SetFlowLimit(LSCObject *lsc, s32 limit);
const char *LSC_GetStmFname(LSCObject *lsc, s32 stream_id);
s32 LSC_GetStmId(LSCObject *lsc, s32 index);
s32 LSC_GetNumStm(LSCObject *lsc);
s32 LSC_GetStat(LSCObject *lsc);
void LSC_ExecServer(void);
void LSC_Stop(LSCObject *lsc);
void LSC_Start(LSCObject *lsc);
s32 LSC_EntryFileRange(LSCObject *lsc, const char *filename, void *directory, s32 offset, s32 sector_count);
s32 LSC_EntryFname(LSCObject *lsc, const char *filename);
void LSC_SetStmHndl(LSCObject *lsc, ADXStream *stream);
LSCObject *LSC_Create(SJ *sj);
/* dol/adx/lsc_crs.c */
void LSC_UnlockCrs(void *lock);
void LSC_LockCrs(void *lock);
/* dol/adx/lsc_err.c */
void LSC_CallErrFunc(const char *fmt, ...);
/* dol/adx/lsc_ini.c */
void LSC_Finish(void);
void LSC_Init(void);
/* dol/adx/lsc_svr.c */
void lsc_ExecHndl(LSCObject *lsc);

/* dol/adx/lsc_ini.c */
extern LSCObject lsc_obj[16];
extern const char *const volatile lsc_build;

/* dol/adx/lsc_err.c */
void LSC_EntryErrFunc(LscErrFn callback, void *object);

/* dol/adx/lsc.c */
void LSC_Destroy(LSCObject *lsc);

#endif
