#include <dolphin/card/CARDPriv.h>
#include "sdk_addresses.h"
#include "types.h"

OSTime OSGetTime(void);
CARDDir *__CARDGetDirBlock(CARDControl *card);

AT_EXTERN u32 __OSBusClock AT_ADDRESS(FZGX_ADDR___OSBusClock);

s32 CARDRenameAsync(s32 chan, const char *old, const char *new, CARDCallback callback) {
    CARDControl *card;
    CARDDir *dir;
    CARDDir *ent;
    s32 result;
    int fileNo;
    int newNo;
    int oldNo;
    if (*old == 0xff || *new == 0xff || *old == 0x00 || *new == 0x00) {
        return -128;
    }
    if (32 < (u32)strlen(old) || 32 < (u32)strlen(new)) {
        return -12;
    }
    result = __CARDGetControlBlock(chan, &card);
    if (result < 0) {
        return result;
    }
    newNo = oldNo = -1;
    dir = __CARDGetDirBlock(card);
    for (fileNo = 0; fileNo < 127; fileNo++) {
        ent = &dir[fileNo];
        if (ent->gameName[0] == 0xff) {
            continue;
        }
        if (memcmp(ent->gameName, card->diskID->gameName, sizeof(ent->gameName)) != 0 ||
            memcmp(ent->company, card->diskID->company, sizeof(ent->company)) != 0) {
            continue;
        }
        if (__CARDCompareFileName(ent, old)) {
            oldNo = fileNo;
        }
        if (__CARDCompareFileName(ent, new)) {
            newNo = fileNo;
        }
    }
    if (oldNo == -1) {
        return __CARDPutControlBlock(card, -4);
    }
    if (newNo != -1) {
        return __CARDPutControlBlock(card, -7);
    }
    ent = &dir[oldNo];
#if VERSION == VERSION_PAL
    result = __CARDIsWritable(card, ent);
#else
    result = __CARDAccess(card, ent);
#endif
    if (result < 0) {
        return __CARDPutControlBlock(card, result);
    }
    strncpy((char *)ent->fileName, new, 32);
    ent->time = (u32)((OSGetTime()) / ((u32)__OSBusClock / 4));
    result = __CARDUpdateDir(chan, callback);
    if (result < 0) {
        __CARDPutControlBlock(card, result);
    }
    return result;
}

s32 CARDRename(s32 chan, const char *oldName, const char *newName) {
    s32 status;

    status = CARDRenameAsync(chan, oldName, newName, __CARDSyncCallback);
    if (status < 0) {
        return status;
    }
    status = __CARDSync(chan);
    return status;
}
