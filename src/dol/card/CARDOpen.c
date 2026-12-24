#include <dolphin/card/CARDPriv.h>
#include "types.h"


/* --- dol/CARDOpen.c --- */
extern DVDDiskID __CARDDiskNone;

extern CARDDir *__CARDGetDirBlock(CARDControl *card);

BOOL __CARDCompareFileName(CARDDir *ent, const char *fileName) {
    char *entName = (char *)ent->fileName;
    char entry_char;
    char name_char;
    int n = 32;
    while (--n >= 0) {
        if ((entry_char = *entName++) != (name_char = *fileName++))
            return 0;
        else if (name_char == '\0')
            return 1;
    }
    if (*fileName == '\0')
        return 1;
    return 0;
}

s32 __CARDAccess(CARDControl *card, CARDDir *ent) {
#if VERSION == VERSION_PAL
    const DVDDiskID *diskID = card->diskID;

    if (ent->gameName[0] == 0xFF)
        return -4;
    if (diskID == &__CARDDiskNone ||
        (memcmp(ent->gameName, diskID->gameName, sizeof(ent->gameName)) == 0 &&
         memcmp(ent->company, diskID->company, sizeof(ent->company)) == 0))
        return 0;
#else
    if (ent->gameName[0] == 0xFF)
        return -4;
    if (card->diskID == &__CARDDiskNone ||
        (memcmp(ent->gameName, card->diskID->gameName, sizeof(ent->gameName)) == 0 &&
         memcmp(ent->company, card->diskID->company, sizeof(ent->company)) == 0))
        return 0;
#endif
    return -10;
}

#if VERSION == VERSION_PAL
s32 __CARDIsWritable(CARDControl *card, CARDDir *ent) {
    const DVDDiskID *diskID = card->diskID;
    s32 result;
    u8 perm;

    result = __CARDAccess(card, ent);
    if (result == -10) {
        perm = ent->permission & __CARDPermMask;
        if ((perm & 0x20) &&
            (memcmp(ent->gameName, __CARDDiskNone.gameName, sizeof(ent->gameName)) == 0 &&
             memcmp(ent->company, __CARDDiskNone.company, sizeof(ent->company)) == 0)) {
            return 0;
        } else if ((perm & 0x40) &&
                   (memcmp(ent->gameName, __CARDDiskNone.gameName, sizeof(ent->gameName)) == 0 &&
                    memcmp(ent->company, diskID->company, sizeof(ent->company)) == 0)) {
            return 0;
        }
    }
    return result;
}

s32 __CARDIsReadable(CARDControl *card, CARDDir *ent) {
    s32 result = __CARDIsWritable(card, ent);
    if (result == -10 && (ent->permission & 4)) {
        return 0;
    }
    return result;
}
#else
s32 __CARDIsPublic(CARDDir *ent) {
    if (ent->gameName[0] == 0xFF)
        return -4;
    if (ent->permission & 4)
        return 0;
    return -10;
}
#endif

s32 __CARDGetFileNo(CARDControl *card, const char *fileName, s32 *pfileNo) {
    CARDDir *dir;
    CARDDir *ent;
    s32 fileNo;
    s32 result;
    if (!card->attached)
        return -3;
    dir = __CARDGetDirBlock(card);
    for (fileNo = 0; fileNo < 127; fileNo++) {
        ent = &dir[fileNo];
        result = __CARDAccess(card, ent);
        if (result < 0)
            continue;
        if (__CARDCompareFileName(ent, fileName)) {
            *pfileNo = fileNo;
            return 0;
        }
    }
    return -4;
}

s32 CARDOpen(s32 chan, const char *fileName, CARDFileInfo *fileInfo) {
    CARDControl *card;
    s32 fileNo;
    s32 result;
    CARDDir *dir;
    CARDDir *ent;
    (void)0;
    fileInfo->chan = -1;
    result = __CARDGetControlBlock(chan, &card);
    if (result < 0)
        return result;
    result = __CARDGetFileNo(card, fileName, &fileNo);
    if (result >= 0) {
        dir = __CARDGetDirBlock(card);
        ent = &dir[fileNo];
        if (!((ent->startBlock) >= 5 && (ent->startBlock) < (card)->cBlock))
            result = -6;
        else {
            fileInfo->chan = chan;
            fileInfo->fileNo = fileNo;
            fileInfo->offset = 0;
            fileInfo->iBlock = ent->startBlock;
        }
    }
    return __CARDPutControlBlock(card, result);
}

s32 CARDClose(CARDFileInfo *fileInfo) {
    CARDControl *card;
    s32 result;
    (void)0;
    (void)0;
    result = __CARDGetControlBlock(fileInfo->chan, &card);
    if (result < 0)
        return result;
    fileInfo->chan = -1;
    return __CARDPutControlBlock(card, 0);
}

/* --- dol/__CARDIsOpened.c --- */
// __CARDIsOpened: returns a constant.
int __CARDIsOpened(void) {
    return 0;
}
