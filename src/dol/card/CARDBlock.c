#include <dolphin/card/CARDPriv.h>
#include "types.h"


/* --- dol/EraseCallback.c --- */
/* --- dol/EraseCallback.c --- */

void EraseCallback(s32 chan, s32 result);

extern CARDControl __CARDBlock[2];

void WriteCallback(s32 chan, s32 result) {
    CARDControl *card;
    CARDCallback callback;

    card = &__CARDBlock[chan];
    if (result >= 0) {
        u16 *fat0 = (u16 *)((u8 *)card->workArea + 0x6000);
        u16 *fat1 = (u16 *)((u8 *)card->workArea + 0x8000);
        if (card->currentFat == fat0) {
            card->currentFat = fat1;
            memcpy(fat1, fat0, 0x2000);
        } else {
            card->currentFat = fat0;
            memcpy(fat0, fat1, 0x2000);
        }
    }
    if (!card->apiCallback) {
        __CARDPutControlBlock(card, result);
    }
    callback = card->eraseCallback;
    if (callback) {
        card->eraseCallback = 0;
        callback(chan, result);
    }
}


static inline u16 *__card_get_fat_block_inline(CARDControl *card) { return card->currentFat; }

/* Card address of a system block, from its position in the work area. */
static inline u32 __card_get_block_addr_inline(CARDControl *card, void *block) {
    return ((u32)block - (u32)card->workArea) / (8 * 1024) * card->sectorSize;
}

void EraseCallback(s32 chan, s32 result) {
    CARDControl *card;
    CARDCallback callback;
    u16 *fat;
    u32 addr;
    card = &__CARDBlock[chan];
    if (result < 0) {
        goto error; // fzgx-allow: S1 SDK error cleanup path
    }
    fat = __card_get_fat_block_inline(card);
    addr = __card_get_block_addr_inline(card, fat);
    result = __CARDWrite(chan, addr, (8 * 1024), fat, WriteCallback);
    if (result < 0) {
        goto error; // fzgx-allow: S1 SDK error cleanup path
    }
    return;
error:
    if (card->apiCallback == ((void *)0)) {
        __CARDPutControlBlock(card, result);
    }
    callback = card->eraseCallback;
    if (callback) {
        card->eraseCallback = ((void *)0);
        callback(chan, result);
    }
}

/* --- dol/__CARDAllocBlock.c --- */
s32 __CARDAllocBlock(s32 chan, u32 cBlock, CARDCallback callback) {
    CARDControl *card;
    u16 *fat;
    u16 iBlock;
    u16 startBlock;
    u16 prevBlock;
    u16 count;
    card = &__CARDBlock[chan];
    if (!card->attached) {
        return -3;
    }
    fat = __card_get_fat_block_inline(card);
    if (fat[3] < cBlock) {
        return -9;
    }
    fat[3] -= cBlock;
    startBlock = 0xFFFF;
    iBlock = fat[4];
    count = 0;
    while (0 < cBlock) {
        if (card->cBlock - 5 < ++count) {
            return -6;
        }
        iBlock++;
        if (!(5 <= (iBlock) && (iBlock) < (card)->cBlock)) {
            iBlock = 5;
        }
        if (fat[iBlock] == 0x0000u) {
            if (startBlock == 0xFFFF) {
                startBlock = iBlock;
            } else {
                fat[prevBlock] = iBlock;
            }
            prevBlock = iBlock;
            fat[iBlock] = 0xFFFF;
            --cBlock;
        }
    }
    fat[4] = iBlock;
    card->startBlock = startBlock;
    return __CARDUpdateFatBlock(chan, fat, callback);
}

/* --- dol/__CARDFreeBlock.c --- */
s32 __CARDFreeBlock(s32 chan, u16 nBlock, CARDCallback callback) {
    CARDControl *card;
    u16 *fat;
    u16 nextBlock;
    card = card = &__CARDBlock[chan];
    if (!card->attached) {
        return -3;
    }
    fat = __card_get_fat_block_inline(card);
    while (nBlock != 0xFFFF) {
        if (!(5 <= (nBlock) && (nBlock) < (card)->cBlock)) {
            return -6;
        }
        nextBlock = fat[nBlock];
        fat[nBlock] = 0;
        nBlock = nextBlock;
        ++fat[3];
    }
    return __CARDUpdateFatBlock(chan, fat, callback);
}

/* --- dol/__CARDUpdateFatBlock.c --- */
void DCStoreRange(void *addr, u32 nBytes);

void EraseCallback(s32 chan, s32 result);


s32 __CARDUpdateFatBlock(s32 chan, u16 *fat, CARDCallback callback) {
    CARDControl *card;
    card = &__CARDBlock[chan];
    ++fat[2];
    __CARDCheckSum(fat + 2, 0x1FFC, fat, fat + 1);
    DCStoreRange(fat, 0x2000);
    card->eraseCallback = callback;
    return __CARDEraseSector(chan, __card_get_block_addr_inline(card, fat), EraseCallback);
}

CARDDir *__CARDGetDirBlock(CARDControl *card) {
    return card->currentDir;
}
