/* Built with -use_lmw_stmw on (MetroTRK's library setting, on every C unit in src/dol/trk). */
#include "dol/trk_memory.h"
#include "dol/trk_state.h"
#include "version.h"
#if VERSION == VERSION_PAL
#include "ppc_intrinsics.h"
#include "ppc_ops.h"
#endif

struct gTRKState_t {
    u8 pad_0[0x8C];
    u32 unk_8C;
    u8 pad_90[0x8];
    u32 unk_98;
};

struct lbl_801A5638_t {
    u32 unk_0;
};

extern struct gTRKState_t gTRKState;
struct lbl_801A5638_t lbl_801A5638[2];
/* MetroTRK's TRK_ISR_OFFSETS: the exception vectors TRK installs, zero-terminated. */
u32 lbl_8015B898[16] = {
    0x100, 0x200, 0x300, 0x400, 0x500, 0x600, 0x700, 0x800, 0x900, 0xC00, 0xD00, 0xF00, 0x1300, 0x1400, 0x1700, 0
};
extern u8 gTRKInterruptVectorTable[];

extern u32 __TRK_get_MSR(void);
extern void TRK_flush_cache(uintptr_t, u32);
extern u32 EnableEXI2Interrupts(void);

void TRKSaveExtended1Block(void);
void InitMetroTRKCommTable(int hwId);
void TRK_main(void);
extern u8 _db_stack_addr[];

/* MetroTRK Os/dolphin/dolphin_trk.c: InitMetroTRK and InitMetroTRK_BBA are CodeWarrior asm
 * functions in the original. They save the caller's register file into gTRKCPUState with
 * stmw, disable external interrupts in the MSR, switch r1 to the debugger stack and enter
 * TRK_main, with no compiler frame. The register file is reloaded with `lmw r0`, an invalid
 * form GNU as rejects but CodeWarrior assembles. */
#ifdef __MWERKS__
asm void InitMetroTRK(void) {
    nofralloc
    subi r1, r1, 0x4
    stw r3, 0x0(r1)
    lis r3, gTRKCPUState@h
    ori r3, r3, gTRKCPUState@l
    stmw r0, 0x0(r3)
    lwz r4, 0x0(r1)
    addi r1, r1, 0x4
    stw r1, 0x4(r3)
    stw r4, 0xc(r3)
    mflr r4
    stw r4, 0x84(r3)
    stw r4, 0x80(r3)
    mfcr r4
    stw r4, 0x88(r3)
    mfmsr r4
    ori r3, r4, 0x8000
    xori r3, r3, 0x8000
    mtmsr r3
    mtsrr1 r4
    bl TRKSaveExtended1Block
    lis r3, gTRKCPUState@h
    ori r3, r3, gTRKCPUState@l
    lmw r0, 0x0(r3)
    li r0, 0x0
    mtspr 1010, r0
    mtspr 1013, r0
    lis r1, _db_stack_addr@h
    ori r1, r1, _db_stack_addr@l
    mr r3, r5
    bl InitMetroTRKCommTable
    cmpwi r3, 0x1
    bne L_8008CF40
    lwz r4, 0x84(r3)
    mtlr r4
    lmw r0, 0x0(r3)
    blr
L_8008CF40:
    b TRK_main
    blr
}
#else
void InitMetroTRK(void) {  }
#endif

#ifdef __MWERKS__
FZGX_WEAK asm void InitMetroTRK_BBA(void) {
    nofralloc
    subi r1, r1, 0x4
    stw r3, 0x0(r1)
    lis r3, gTRKCPUState@h
    ori r3, r3, gTRKCPUState@l
    stmw r0, 0x0(r3)
    lwz r4, 0x0(r1)
    addi r1, r1, 0x4
    stw r1, 0x4(r3)
    stw r4, 0xc(r3)
    mflr r4
    stw r4, 0x84(r3)
    stw r4, 0x80(r3)
    mfcr r4
    stw r4, 0x88(r3)
    mfmsr r4
    ori r3, r4, 0x8000
    mtmsr r3
    mtsrr1 r4
    bl TRKSaveExtended1Block
    lis r3, gTRKCPUState@h
    ori r3, r3, gTRKCPUState@l
    lmw r0, 0x0(r3)
    li r0, 0x0
    mtspr 1010, r0
    mtspr 1013, r0
    lis r1, _db_stack_addr@h
    ori r1, r1, _db_stack_addr@l
    li r3, 0x2
    bl InitMetroTRKCommTable
    cmpwi r3, 0x1
    bne L_8008CFD4
    lwz r4, 0x84(r3)
    mtlr r4
    lmw r0, 0x0(r3)
    blr
L_8008CFD4:
    b TRK_main
    blr
}
#else
void InitMetroTRK_BBA(void) {  }
#endif

#if VERSION == VERSION_PAL
extern u32 ARGetDMAStatus(void);
extern u16 __ARGetInterruptStatus(void);
extern void __ARClearInterrupt(void);
extern void ARStartDMA(u32 type, uintptr_t mainmem, u32 aram, u32 length);

/* Debugger access to audio RAM (MetroTRK dolphin_trk.c; from zeldaret/tp, CC0, dcb97bed). */
void TRK__write_aram(register intptr_t c, register u32 start, u32 *length) {
    u8 buffer[32] __attribute__((aligned(32)));
    u32 busy;
    register intptr_t data = c;
    register uintptr_t block;
    u32 aram;
    u32 size;
    u16 pending;
    register uintptr_t last;
    register s32 counter;
    u32 i;

    if (start < 0x4000 || start + *length > 0x8000000) {
        return;
    }

    aram = start & ~0x1F;
    counter = 0;
    size = *length + (start & 0x1F);
    size = (size + 0x1F) & ~0x1F;

    for (i = 0; i < size; i += 0x20) {
        PPC_DCBF((void *)counter, data);
        counter += 0x20;
    }

    do {
        busy = ARGetDMAStatus();
    } while (busy);

    pending = __ARGetInterruptStatus();
    last = 0x8000000;

    counter = start & 0x1F;
    if (counter) {
        last = aram;
        block = (uintptr_t)buffer;
        ppc_dcbi_line((void *)block);
        __ARClearInterrupt();
        ARStartDMA(1, block, aram, 0x20);
        while (!__ARGetInterruptStatus()) {
        }
        TRK_memcpy((void *)c, buffer, counter);
        PPC_DCBF((void *)c, 0);
    }

    start += *length;
    counter = start & 0x1F;
    if (counter) {
        u32 end = start & ~0x1F;

        if (end != last) {
            block = (uintptr_t)buffer;
            ppc_dcbi_line((void *)block);
            __ARClearInterrupt();
            ARStartDMA(1, block, end, 0x20);
            while (!__ARGetInterruptStatus()) {
            }
        }
        last = c + start;
        TRK_memcpy((void *)last, buffer + counter, 0x20 - counter);
        PPC_DCBF((void *)last, 0);
    }
    PPC_SYNC();
    __ARClearInterrupt();
    ARStartDMA(0, c, aram, size);
    if (!pending) {
        while (!__ARGetInterruptStatus()) {
        }
        __ARClearInterrupt();
    }
}

void TRK__read_aram(register intptr_t c, register u32 start, u32 *length) {
    u32 busy;
    s32 i;
    register s32 counter;
    u16 pending;
    u32 aram;
    u32 size;

    if (start < 0x4000 || start + *length > 0x8000000) {
        return;
    }

    aram = start & ~0x1F;
    size = *length + (start & 0x1F);
    size = (size + 0x1F) & ~0x1F;
    counter = 0;

    for (i = 0; i < size; i += 0x20) {
        ppc_dcbi((void *)counter, c);
        counter += 0x20;
    }

    do {
        busy = ARGetDMAStatus();
    } while (busy);

    pending = __ARGetInterruptStatus();
    __ARClearInterrupt();
    ARStartDMA(1, c, aram, size);
    while (!__ARGetInterruptStatus()) {
    }
    if (!pending) {
        __ARClearInterrupt();
    }
}
#endif

s32 TRKInitializeTarget(void) {
    u32 t0;
    gTRKState.unk_98 = 1;
    t0 = __TRK_get_MSR();
    gTRKState.unk_8C = t0;
    lbl_801A5638[0].unk_0 = 0xE0000000;
    return 0;
}

static inline u32 TRKTargetTranslate(u32 address) {
    if (address >= lbl_801A5638[0].unk_0 && address < lbl_801A5638[0].unk_0 + 0x4000 &&
        (gTRKCPUState.Extended1.DBAT3U & 3) != 0) {
        return address;
    }
    if (address >= 0x7E000000 && address <= 0x80000000) {
        return address;
    }
    return (address & 0x3FFFFFFF) | 0x80000000;
}

static inline void TRK_copy_vector(u32 offset) {
    void *destination = (void *)TRKTargetTranslate(offset);

    TRK_memcpy(destination, gTRKInterruptVectorTable + offset, 0x100);
    TRK_flush_cache((uintptr_t)destination, 0x100);
}

void __TRK_copy_vectors(void) {
    u32 mask_address;
    u32 *offsets;
    s32 index;
    u32 mask;

    if (lbl_801A5638[0].unk_0 <= 0x44 && lbl_801A5638[0].unk_0 + 0x4000 > 0x44 &&
        (gTRKCPUState.Extended1.DBAT3U & 3) != 0) {
        mask_address = 0x44; /* fzgx-allow: A1 low physical word */
    } else {
        mask_address = 0x80000044; /* fzgx-allow: A1 cached alias of the low physical word */
    }

    index = 0;
    mask = *(u32 *)mask_address;
    offsets = lbl_8015B898;

    do {
        if ((mask & (1 << index)) && index != 4) {
            TRK_copy_vector(offsets[index]);
        }
        index++;
    } while (index <= 14);
}

u32 fn_8008D154(u32 arg0) {
    u32 v0;
    uintptr_t v1;
    v0 = lbl_801A5638[0].unk_0;
    v1 = v0;
    if (arg0 >= v0) {
        if (arg0 < (v1 + 16384)) {
            v1 = (uintptr_t)&gTRKCPUState;
            if ((*(u32 *)(v1 + 568) & 0x3) != 0) {
                return arg0;
            }
        }
    }
    if (arg0 >= 0x7E000000) {
        if (arg0 <= 0x80000000) {
            return arg0;
        }
    }
    return ((arg0 & 0x3FFFFFFF) | 0x80000000);
}

void EnableMetroTRKInterrupts(void) {
    EnableEXI2Interrupts();
}

extern void OSResetSystem(int, u32, int);

/* MetroTRK reset entry reached from the .init vector table. */
FZGX_SECTION(".init") void __TRK_reset(void) {
    OSResetSystem(0, 0, 0);
}
