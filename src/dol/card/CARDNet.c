#include "dolphin/card/CARDPriv.h"
#include <dolphin/card/CARDPriv.h>

/* --- dol/__CARDSetStatusExAsync.c --- */
typedef struct fn_8003043C_Entry {
    u8 name[4];
    u8 company[2];
    u8 unk_6;
    u8 gameVersion;
    u8 fileName[0x20];
    u32 unk_28;
    u32 unk_2c;
    u16 unk_30;
    u16 unk_32;
    u8 unk_34;
    u8 unk_35;
    u8 pad_36[6];
    u32 unk_3c;
} fn_8003043C_Entry;

extern s32 __CARDGetControlBlock(s32 chan, CARDControl **card);
extern u32 __CARDPutControlBlock(CARDControl *card, u32 result);

s32 __CARDSetStatusExAsync(s32 chan, s32 fileNo, fn_8003043C_Entry *src, CARDCallback callback);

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
    id = (CARDID *)card->workArea;
    for (code = 0, i = 0; i < sizeof(id->serial) / sizeof(u64); ++i) {
        code ^= *(u64 *)&id->serial[sizeof(u64) * i];
    }
    *serialNo = code;
    return __CARDPutControlBlock(card, 0);
}

struct fn_80030754_Local {
    u8 pad_0[0x34];
    u8 unk_34;
    u8 pad_35[0x0B];
};
extern s32 __CARDGetStatusEx(s32 chan, s32 fileNo, void *stat);

#if VERSION == VERSION_PAL
#define CARDCheckAttr(attr, flag) ((u32)((attr) & (flag)) != 0)
#endif

s32 CARDSetAttributesAsync(s32 chan, s32 fileNo, u8 attr, CARDCallback callback) {
    struct fn_80030754_Local local;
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
    if ((CARDCheckAttr(local.unk_34, 0x20) && !CARDCheckAttr(attr, 0x20)) ||
        (CARDCheckAttr(local.unk_34, 0x40) && !CARDCheckAttr(attr, 0x40))) {
        return -10;
    }
    if ((CARDCheckAttr(attr, 0x20) && CARDCheckAttr(attr, 0x40)) ||
        (CARDCheckAttr(attr, 0x20) && CARDCheckAttr(local.unk_34, 0x40)) ||
        (CARDCheckAttr(attr, 0x40) && CARDCheckAttr(local.unk_34, 0x20))) {
        return -10;
    }
#endif
    local.unk_34 = attr;
    return __CARDSetStatusExAsync(chan, fileNo, (fn_8003043C_Entry *)&local, callback);
}
