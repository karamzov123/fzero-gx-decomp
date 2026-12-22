#include "types.h"
#include "msl/string.h"

#include "dol/adx_fs.h"

extern void ADXCRS_Lock(void);
extern void ADXCRS_Unlock(void);
extern s32 ADXSTM_GetStat(ADXStream *stream);
extern s32 ADXSTM_Tell(ADXStream *stream);

extern void ADXERR_CallErrFunc1(const char *message);
void ADXF_Ocbi(void *address, s32 size);

void *memset(void *destination, int value, unsigned long size);
extern void ADXSTM_Stop(ADXStream *stream);
extern void ADXSTM_ReleaseFile(ADXStream *stream);
extern void ADXSTM_Destroy(ADXStream *stream);
void ADXF_Close(ADXFFile *file);

/* ADXF_GetFnameRangeEx: the archive, directory and sector range that hold file `flid` of partition `ptid` */
s32 fn_8004F818(s32 ptid, s32 flid, char *filename, void **directory, s32 *offset, s32 *sector_count) {
    s32 result;
    u32 *vals;
    s32 i;
    AdxfPartitionEntry *entry;
    u32 sum;

    if (ptid < 0 || ptid >= 0x100) {
        ADXERR_CallErrFunc1("E9040828:'ptid' is range outside.");
        result = -3;
    } else if (lbl_80186768[ptid] == 0) {
        ADXERR_CallErrFunc1("E9040828:'ptid' is range outside.");
        result = -3;
    } else if (flid < 0 || flid >= lbl_80186768[ptid]->count) {
        ADXERR_CallErrFunc1("E9040828:'flid' is range outside.");
        result = -3;
    } else {
        result = 0;
    }

    if (result < 0) {
        *directory = NULL;
        *offset = -1;
        *sector_count = -1;
        return result;
    }

    entry = lbl_80186768[ptid];
    if (entry->type == 1) {
        vals = entry->files.wide.sectors;
        sum = entry->files.wide.first;
        for (i = 0; i < flid; i++) {
            sum += vals[i];
        }
        *sector_count = vals[flid];
    } else {
        u16 *vals16 = entry->files.narrow.sectors;
        sum = entry->files.narrow.first;
        for (i = 0; i < flid; i++) {
            sum += vals16[i];
        }
        *sector_count = vals16[flid];
    }
    strncpy(filename, entry->filename, 0x100);
    *directory = entry->directory;
    *offset = entry->offset + sum;
    return result;
}

static inline void adxf_SetCmdHstry(s32 command, s32 phase, ADXFFile *file, s32 position,
                                    s32 length) {
    ADXFCommandRecord *history;
    lbl_80186640 %= 16;
    history = &lbl_80186664[lbl_80186640];
    if (phase == 0) {
        lbl_80186644[command]++;
    }
    history->command = command;
    history->phase = phase;
    history->sequence = lbl_80186644[command];
    history->file = file;
    history->position = position;
    history->length = length;
    lbl_80186640++;
}

static inline void adxf_CloseSjStm(ADXFFile *file) {
    SJ *stream;
    if (file->sj != 0 && file->sjflag == 0) {
        if (lbl_80186764 == 1) {
            ADXF_Ocbi(file->buf, file->bsize);
        }
        stream = file->sj;
        file->sj = 0;
        stream->interface->destroy(stream);
    }
}

static inline void adxf_ExecOne(ADXFFile *file) {
    if (file->state == 2) {
        file->state = ADXSTM_GetStat(file->stm);
        file->rdsct = ADXSTM_Tell(file->stm) - file->skpos;
        if (file->state == 3 || file->state == 4) {
            file->skpos += file->rdsct;
            adxf_CloseSjStm(file);
        }
    }
    if (file->stop_requested == 1 && ADXSTM_GetStat(file->stm) == 1) {
        file->rdsct = ADXSTM_Tell(file->stm) - file->skpos;
        adxf_CloseSjStm(file);
        file->state = 1;
        file->stop_requested = 0;
    }
}

void ADXF_ExecServer(void) {
    s32 index;
    ADXCRS_Lock();
    for (index = 0; index < 16; index++) {
        if (lbl_80186B68[index].used == 1) {
            adxf_ExecOne(&lbl_80186B68[index]);
        }
    }
    ADXCRS_Unlock();
}

static inline s32 adxf_Stop(ADXFFile *file) {
    adxf_SetCmdHstry(5, 0, file, -1, -1);
    if (file == 0) {
        ADXERR_CallErrFunc1("E9040822:'adxf' is NULL.(ADXF_Stop)");
        return -1;
    }
    if (file->state == 1) {
        return file->skpos;
    }
    if (file->state == 3) {
        file->state = 1;
        return file->skpos;
    }
    if (file->stm == 0) {
        ADXERR_CallErrFunc1("E9040823:'adxf->stm' is NULL.(ADXF_Stop)");
        return -1;
    }
    ADXSTM_Stop(file->stm);
    ADXCRS_Lock();
    file->rdsct = ADXSTM_Tell(file->stm) - file->skpos;
    adxf_CloseSjStm(file);
    file->state = 1;
    ADXCRS_Unlock();
    adxf_SetCmdHstry(5, 1, file, -1, -1);
    return file->skpos;
}

void ADXF_CloseAll(void) {
    s32 index;

    for (index = 0; index < 16; index++) {
        if (lbl_80186B68[index].used == 1) {
            ADXF_Close(&lbl_80186B68[index]);
        }
    }
}

void ADXF_Close(ADXFFile *file) {
    ADXStream *stream;
    adxf_SetCmdHstry(3, 0, file, -1, -1);
    if (file != 0) {
        if (file->state == 2) {
            adxf_Stop(file);
        }
        if (file->stm != 0) {
            stream = file->stm;
            file->stm = 0;
            ADXSTM_ReleaseFile(stream);
            ADXSTM_Destroy(stream);
        }
        memset(file, 0, sizeof(*file));
        adxf_SetCmdHstry(3, 1, file, -1, -1);
    }
}

