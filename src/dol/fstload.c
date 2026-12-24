#include "dolphin/os_address.h"
#include <types.h>
#include <dolphin/dvd.h>
#include <dolphin/os.h>

typedef struct DVDBB2 {
    u32 bootFilePosition;
    u32 FSTPosition;
    u32 FSTLength;
    u32 FSTMaxLength;
    void *FSTAddress;
    u32 userPosition;
    u32 userLength;
    u32 padding0;
} DVDBB2;

typedef struct OSBootInfo {
    DVDDiskID DVDDiskID;
    u32 magic;
    u32 version;
    u32 memorySize;
    u32 consoleType;
    void *arenaLo;
    void *arenaHi;
    void *FSTLocation;
    u32 FSTMaxLength;
} OSBootInfo;

void DVDReset();

BOOL DVDReadDiskID(DVDCommandBlock *block, DVDDiskID *diskID, DVDCBCallback callback);

s32 DVDGetDriveStatus();

BOOL DVDReadAbsAsyncForBS(DVDCommandBlock *block, void *addr, s32 length, s32 offset,
                 DVDCBCallback callback);

void OSSetArenaHi(void *newHi);

void OSReport(const char *msg, ...);

void OSSetArenaHi(void *addr);

#include "msl/string.h"


static u8 bb2Buf[(OSRoundUp32B(sizeof(DVDBB2))) + 31];


DVDDiskID *idTmp;
DVDBB2 *bb2;
s32 fst_load_step;

void cb(s32 result, DVDCommandBlock *block);

void __fstLoad();

void cb(s32 result, DVDCommandBlock *block) {
    if (result > 0) {
        switch (fst_load_step) {
        case 0:
            fst_load_step = 1;
            DVDReadAbsAsyncForBS(block, bb2, OSRoundUp32B(sizeof(bb2)), 0x420, cb);
            break;
        case 1:
            fst_load_step = 2;
            DVDReadAbsAsyncForBS(block, bb2->FSTAddress,
                        OSRoundUp32B(bb2->FSTLength), bb2->FSTPosition,
                        cb);
        }
    } else if (result == -1) {
    } else if (result == -4) {
        fst_load_step = 0;
        DVDReset();
        DVDReadDiskID(block, idTmp, cb);
    }
}

void __fstLoad() {
    OSBootInfo *bootInfo;
    DVDDiskID *id;
    u8 idTmpBuf[sizeof(DVDDiskID) + 31];
    static DVDCommandBlock block;
    void *arenaHi;
    arenaHi = OSGetArenaHi();
    bootInfo = (OSBootInfo *)OSPhysicalToCached(0);
    idTmp = (DVDDiskID *)OSRoundUp32B(idTmpBuf);
    bb2 = (DVDBB2 *)OSRoundUp32B(bb2Buf);
    DVDReset();
    DVDReadDiskID(&block, idTmp, cb);
    while (DVDGetDriveStatus() != 0)
        ;
    bootInfo->FSTLocation = bb2->FSTAddress;
    bootInfo->FSTMaxLength = bb2->FSTMaxLength;
    id = &bootInfo->DVDDiskID;
    memcpy(id, idTmp, sizeof(DVDDiskID));
    OSReport("\n");
    OSReport("  Game Name ... %c%c%c%c\n", id->gameName[0], id->gameName[1], id->gameName[2],
             id->gameName[3]);
    OSReport("  Company ..... %c%c\n", id->company[0], id->company[1]);
    OSReport("  Disk # ...... %d\n", id->diskNumber);
    OSReport("  Game ver .... %d\n", id->gameVersion);
    OSReport("  Streaming ... %s\n", (id->streaming == 0) ? "OFF" : "ON");
    OSReport("\n");
    OSSetArenaHi(bb2->FSTAddress);
}
