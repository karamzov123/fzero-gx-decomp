#include "types.h"

#include "dol/adx_fs.h"

typedef struct {
    u8 pad0[8];
    u32 count;
    u8 padC[3];
    s8 type;
    u8 pad10[0x100];
    u32 field_110;
    u32 field_114;
} AdxfPartitionEntry;


extern void ADXCRS_Lock(void);
extern void ADXCRS_Unlock(void);
extern s32 ADXSTM_GetStat(ADXStream *stream);
extern s32 ADXSTM_Tell(ADXStream *stream);

extern void ADXERR_CallErrFunc1(const char *message);
extern char *strncpy(char *, const char *, size_t);

void ADXF_Ocbi(void *address, s32 size);

void *memset(void *destination, int value, unsigned long size);
extern void ADXSTM_Stop(ADXStream *stream);
extern void ADXSTM_ReleaseFile(ADXStream *stream);
extern void ADXSTM_Destroy(ADXStream *stream);
void ADXF_Close(ADXFFile *file);

s32 fn_8004F818(s32 arg0, s32 arg1, char *arg2, u32 *arg3, u32 *arg4, u32 *arg5) {
    s32 result;
    u32 *vals;
    s32 i;
    AdxfPartitionEntry *entry;
    u32 sum;

    if (arg0 < 0 || arg0 >= 0x100) {
        ADXERR_CallErrFunc1("E9040828:'ptid' is range outside.");
        result = -3;
    } else if ((AdxfPartitionEntry *)lbl_80186768[arg0] == 0) {
        ADXERR_CallErrFunc1("E9040828:'ptid' is range outside.");
        result = -3;
    } else if (arg1 < 0 || arg1 >= (s32)((AdxfPartitionEntry *)lbl_80186768[arg0])->count) {
        ADXERR_CallErrFunc1("E9040828:'flid' is range outside.");
        result = -3;
    } else {
        result = 0;
    }

    if (result < 0) {
        *arg3 = 0;
        *arg4 = -1;
        *arg5 = -1;
        return result;
    }

    entry = (AdxfPartitionEntry *)lbl_80186768[arg0];
    if (entry->type == 1) {
        vals = (u32 *)((u8 *)entry + 0x11C);
        sum = *(u32 *)((u8 *)entry + 0x118);
        for (i = 0; i < arg1; i++) {
            sum += vals[i];
        }
        *arg5 = vals[arg1];
    } else {
        u16 *vals16 = (u16 *)((u8 *)entry + 0x11A);
        sum = *(u16 *)((u8 *)entry + 0x118);
        for (i = 0; i < arg1; i++) {
            sum += vals16[i];
        }
        *arg5 = vals16[arg1];
    }
    strncpy(arg2, (char *)entry + 0x10, 0x100);
    *arg3 = *(u32 *)((u8 *)entry + 0x110);
    *arg4 = *(u32 *)((u8 *)entry + 0x114) + sum;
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

