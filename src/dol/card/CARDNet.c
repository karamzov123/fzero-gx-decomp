#include "dolphin/card/CARDPriv.h"
#include <dolphin/card/CARDPriv.h>

extern s32 __CARDGetControlBlock(s32 chan, CARDControl **card);

s32 __CARDSetStatusExAsync(s32 chan, s32 fileNo, CARDDir *src, CARDCallback callback);

/* --- dol/CARDNet.c --- */
u16 __CARDVendorID = 0xFFFF;
#if VERSION == VERSION_PAL
u8 __CARDPermMask = 0x1C;
#endif

s32 CARDGetSerialNo(s32 chan, u64 *serialNo) {
    CARDControl *card;
    CARDID *id;
    int i;
    u64 code;
    s32 result;
    if (!(0 <= chan && chan < 2)) {
        return -128;
    }
    result = __CARDGetControlBlock(chan, &card);
    if (result < 0) {
        return result;
    }
    id = card->workArea;
    for (code = 0, i = 0; i < sizeof(id->serial) / sizeof(u64); ++i) {
        code ^= *(u64 *)&id->serial[sizeof(u64) * i];
    }
    *serialNo = code;
    return __CARDPutControlBlock(card, 0);
}

extern s32 __CARDGetStatusEx(s32 chan, s32 fileNo, void *stat);

#if VERSION == VERSION_PAL
#define CARDCheckAttr(attr, flag) ((u32)((attr) & (flag)) != 0)
#endif

s32 CARDSetAttributesAsync(s32 chan, s32 fileNo, u8 attr, CARDCallback callback) {
    CARDDir local;
    s32 result;
#if VERSION == VERSION_PAL
    if (attr & ~__CARDPermMask) {
        return -10;
    }
#endif
    result = __CARDGetStatusEx(chan, fileNo, &local);
    if (result < 0) {
        return result;
    }
#if VERSION == VERSION_PAL
    if ((CARDCheckAttr(local.permission, 0x20) && !CARDCheckAttr(attr, 0x20)) ||
        (CARDCheckAttr(local.permission, 0x40) && !CARDCheckAttr(attr, 0x40))) {
        return -10;
    }
    if ((CARDCheckAttr(attr, 0x20) && CARDCheckAttr(attr, 0x40)) ||
        (CARDCheckAttr(attr, 0x20) && CARDCheckAttr(local.permission, 0x40)) ||
        (CARDCheckAttr(attr, 0x40) && CARDCheckAttr(local.permission, 0x20))) {
        return -10;
    }
#endif
    local.permission = attr;
    return __CARDSetStatusExAsync(chan, fileNo, (CARDDir *)&local, callback);
}
