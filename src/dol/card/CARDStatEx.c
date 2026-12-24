#include "types.h"
#include "msl/string.h"
#include "dolphin/card.h"
#include "dolphin/card/CARDPriv.h"

typedef struct CARDStatExEntry {
    u8 gameName[4];
    u8 company[2];
    u8 unused_byte;
    u8 bannerFormat;
    u8 fileName[0x20];
    u32 time;
    u32 iconAddr;
    u16 iconFormat;
    u16 iconSpeed;
    u8 permission;
    u8 copyTimes;
    u8 pad_36[6];
    u32 commentAddr;
} CARDStatExEntry;

extern CARDDir *__CARDGetDirBlock(CARDControl *card);
s32 __CARDGetStatusEx(s32 chan, s32 fileNo, void *out) {
    CARDControl *card;
    s32 result;
    s32 access;
    CARDDir *entry;

    if (fileNo < 0 || fileNo >= 0x7F) {
        return -0x80;
    }
    result = __CARDGetControlBlock(chan, &card);
    if (result < 0) {
        return result;
    }
    entry = __CARDGetDirBlock(card);
    entry += fileNo;
#if VERSION == VERSION_PAL
    access = __CARDIsReadable(card, entry);
#else
    access = __CARDAccess(card, entry);
    if (access == -0xA) {
        access = __CARDIsPublic(entry);
    }
#endif
    if (access >= 0) {
        memcpy(out, entry, 0x40);
    }
    return __CARDPutControlBlock(card, access);
}

s32 __CARDSetStatusExAsync(s32 chan, s32 fileNo, CARDStatExEntry *src, CARDCallback callback) {
    CARDControl *card;
    CARDStatExEntry *base;
    s32 ret;
    CARDStatExEntry *ent;
    s32 i;
    s32 result;

    if (fileNo < 0 || fileNo >= 0x7f || src->fileName[0] == 0xff || src->fileName[0] == 0) {
        return -0x80;
    }
    result = __CARDGetControlBlock(chan, &card);
    if (result < 0) {
        return result;
    }
    base = (CARDStatExEntry *)__CARDGetDirBlock(card);
    ent = base + fileNo;
#if VERSION == VERSION_PAL
    result = __CARDIsWritable(card, (CARDDir *)ent);
#else
    result = __CARDAccess(card, (CARDDir *)ent);
#endif
    if (result < 0) {
        return __CARDPutControlBlock(card, result);
    }
    {
        u8 *p = src->fileName;
        while (p < src->fileName + 0x20) {
            if (*p == 0) {
                while (++p < src->fileName + 0x20) {
                    *p = 0;
                }
                break;
            }
            p++;
        }
    }
#if VERSION == VERSION_PAL
    if (src->permission & 0x20) {
        memset(src->gameName, 0, sizeof(src->gameName));
        memset(src->company, 0, sizeof(src->company));
    }
    if (src->permission & 0x40) {
        memset(src->gameName, 0, sizeof(src->gameName));
    }
#endif
    if (memcmp(ent->fileName, src->fileName, 0x20) != 0 ||
        memcmp(ent->gameName, src->gameName, 4) != 0 ||
        memcmp(ent->company, src->company, 2) != 0) {
        for (i = 0; i < 0x7f; i++) {
            if (i != fileNo && base->gameName[0] != 0xff &&
                memcmp(base->gameName, src->gameName, 4) == 0 &&
                memcmp(base->company, src->company, 2) == 0 &&
                memcmp(base->fileName, src->fileName, 0x20) == 0) {
                return __CARDPutControlBlock(card, -7);
            }
            base++;
        }
        memcpy(ent->fileName, src->fileName, 0x20);
        memcpy(ent->gameName, src->gameName, 4);
        memcpy(ent->company, src->company, 2);
    }
    ent->time = src->time;
    ent->bannerFormat = src->bannerFormat;
    ent->iconAddr = src->iconAddr;
    ent->iconFormat = src->iconFormat;
    ent->iconSpeed = src->iconSpeed;
    ent->commentAddr = src->commentAddr;
    ent->permission = src->permission;
    ent->copyTimes = src->copyTimes;
    ret = __CARDUpdateDir(chan, callback);
    if (ret < 0) {
        __CARDPutControlBlock(card, ret);
    }
    return ret;
}
