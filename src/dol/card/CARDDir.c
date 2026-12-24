#include <dolphin/card/CARDPriv.h>
#include "types.h"

extern CARDControl __CARDBlock[2];

/* --- dol/__CARDUpdateFatBlock.c --- */
void DCStoreRange(void *addr, u32 nBytes);

/* --- dol/WriteCallback_CARDDir.c --- */
/* --- dol/WriteCallback_CARDDir.c --- */
void WriteCallback_CARDDir(s32 chan, s32 result);

void WriteCallback_CARDDir(s32 chan, s32 result) {
    CARDControl *card;
    CARDCallback callback;
    card = &__CARDBlock[chan];
    if (0 <= result) {
        CARDDir *dir0 = (CARDDir *)((u8 *)card->workArea + 0x2000);
        CARDDir *dir1 = (CARDDir *)((u8 *)card->workArea + 0x4000);
        if (card->currentDir == dir0) {
            card->currentDir = dir1;
            memcpy(dir1, dir0, 0x2000);
        } else {
            card->currentDir = dir0;
            memcpy(dir0, dir1, 0x2000);
        }
    }
error:
    if (card->apiCallback == 0) {
        __CARDPutControlBlock(card, result);
    }
    callback = card->eraseCallback;
    if (callback) {
        card->eraseCallback = 0;
        callback(chan, result);
    }
}

/* --- dol/EraseCallback_CARDDir.c --- */
void WriteCallback_CARDDir(s32 chan, s32 result);

void EraseCallback_CARDDir(s32 chan, s32 result);

static inline CARDDir *__card_get_dir_block_inline(CARDControl *card) { return card->currentDir; }

/* Card address of a system block, from its position in the work area. */
static inline u32 __card_get_block_addr_inline(CARDControl *card, void *block) {
    return ((u32)block - (u32)card->workArea) / (8 * 1024) * card->sectorSize;
}

void EraseCallback_CARDDir(s32 chan, s32 result) {
    CARDControl *card;
    CARDCallback callback;
    CARDDir *dir;
    u32 addr;
    card = &__CARDBlock[chan];
    if (result < 0) {
        goto error; // fzgx-allow: S1 SDK error cleanup path
    }
    dir = __card_get_dir_block_inline(card);
    addr = __card_get_block_addr_inline(card, dir);
    result = __CARDWrite(chan, addr, 0x2000, dir, WriteCallback_CARDDir);
    if (result < 0) {
        goto error; // fzgx-allow: S1 SDK error cleanup path
    }
    return;
error:
    if (card->apiCallback == 0) {
        __CARDPutControlBlock(card, result);
    }
    callback = card->eraseCallback;
    if (callback) {
        card->eraseCallback = 0;
        callback(chan, result);
    }
}

/* --- dol/__CARDUpdateDir.c --- */
void DCStoreRange(void *addr, u32 nBytes);

void EraseCallback_CARDDir(s32 chan, s32 result);

s32 __CARDUpdateDir(s32 chan, CARDCallback callback) {
    CARDControl *card;
    CARDDirCheck *check;
    u32 addr;
    CARDDir *dir;
    card = &__CARDBlock[chan];
    if (!card->attached) {
        return -3;
    }
    dir = __card_get_dir_block_inline(card);
    check = ((CARDDirCheck *)&(dir)[127]);
    ++check->checkCode;
    __CARDCheckSum(dir, 0x2000 - sizeof(u32), &check->checkSum, &check->checkSumInv);
    DCStoreRange(dir, 0x2000);
    card->eraseCallback = callback;
    addr = __card_get_block_addr_inline(card, dir);
    return __CARDEraseSector(chan, addr, EraseCallback_CARDDir);
}
