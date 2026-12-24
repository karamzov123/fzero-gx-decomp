#include "dol/trk_memory.h"
#include "dolphin/os/OSCache.h"
#include "dolphin/os/OSError.h"

typedef u32 (*DBCommInitFn)(u32, u32, u32, u32);
typedef u32 (*DBCommVoidFn)(void);
typedef u32 (*DBCommIOFn)(u32, u32);

typedef struct DBCommTable {
    void *initialize;
    void *initialize_interrupts;
    void *shutdown;
    void *peek;
    void *read;
    void *write;
    void *open;
    void *close;
    void *pre_continue;
    void *post_stop;
} DBCommTable;

DBCommTable gDBCommTable = {0};
const u8 EndofProgramInstruction[4] = {
    0x00U, 0x45U, 0x4EU, 0x44U
};
u8 TRK_Use_BBA;
const u32 trk_board_display_strings[65] = {
    0x25730A00U, 0x4465766BU, 0x69742073U, 0x65742074U, 0x6F203A20U, 0x256C640AU, 0x00000000U, 0x4D657472U, 0x6F54524BU, 0x203A2053U, 0x65742074U, 0x6F204242U, 0x410A0000U, 0x4D657472U, 0x6F54524BU, 0x203A2053U, 0x65742074U, 0x6F204744U, 0x45562068U, 0x61726477U, 0x6172650AU, 0x00000000U, 0x4D657472U, 0x6F54524BU, 0x203A2053U, 0x65742074U, 0x6F20414DU, 0x43204444U, 0x48206861U, 0x72647761U, 0x72650A00U, 0x4D657472U, 0x6F54524BU, 0x203A2053U, 0x65742074U, 0x6F20554EU, 0x4B4E4F57U, 0x4E206861U, 0x72647761U, 0x72652E20U, 0x28256C64U, 0x290A0000U, 0x4D657472U, 0x6F54524BU, 0x203A2049U, 0x6E76616CU, 0x69642068U, 0x61726477U, 0x61726520U, 0x49442070U, 0x61737365U, 0x64206672U, 0x6F6D204FU, 0x530A0000U, 0x4D657472U, 0x6F54524BU, 0x203A2044U, 0x65666175U, 0x6C74696EU, 0x6720746FU, 0x20474445U, 0x56204861U, 0x72647761U, 0x72650A00U, 0x00000000U
};

extern void PPCHalt(void);
extern s32 OSEnableScheduler(void);
void TRKInterruptHandler(void);

extern int Hu_IsStub(void);
extern int AMC_IsStub(void);
extern int udp_cc_initialize(void);
extern int udp_cc_open(void);
extern int udp_cc_close(void);
extern int udp_cc_read(void);
extern int udp_cc_write(void);
extern int udp_cc_shutdown(void);
extern int udp_cc_peek(void);
extern int udp_cc_pre_continue(void);
extern int udp_cc_post_stop(void);
extern s32 gdev_cc_initialize(u32, u32);
extern s32 gdev_cc_open(u32);
extern int gdev_cc_close(void);
extern s32 gdev_cc_read(uintptr_t data, int size);
extern u32 gdev_cc_write(void *, s32);
extern int gdev_cc_shutdown(void);
extern s32 gdev_cc_peek(void);
extern s32 gdev_cc_pre_continue(void);
extern s32 gdev_cc_post_stop(void);
extern s32 gdev_cc_initinterrupts(void);
extern s32 ddh_cc_initialize(u32, u32);
extern s32 ddh_cc_open(u32);
extern int ddh_cc_close(void);
extern s32 ddh_cc_read(uintptr_t, s32);
extern s32 ddh_cc_write(u8 *, s32);
extern int ddh_cc_shutdown(void);
extern s32 ddh_cc_peek(void);
extern s32 ddh_cc_pre_continue(void);
extern s32 ddh_cc_post_stop(void);
extern s32 ddh_cc_initinterrupts(void);

void TRKEXICallBack(u32 chan, u32 context);

// TRKUARTInterruptHandler: empty in retail (single blr).
/* MetroTRK Os/dolphin/dolphin_trk_glue.c: TRKLoadContext is a CodeWarrior asm function in
 * the original. It reloads the saved register file with lmw, restores CR/LR/CTR/XER and the
 * SPRGs, clears MSR[EE|RI] with mtmsr and branches to TRKInterruptHandler, with no compiler
 * frame. */
#ifdef __MWERKS__
asm void TRKLoadContext(register u32 context, register u32 exception) {
    nofralloc
    lwz r0, 0x0(r3)
    lwz r1, 0x4(r3)
    lwz r2, 0x8(r3)
    lhz r5, 0x1a2(r3)
    rlwinm. r6, r5, 0, 30, 30
    beq load_nonvolatile_gprs
    rlwinm r5, r5, 0, 31, 29
    sth r5, 0x1a2(r3)
    lmw r5, 0x14(r3)
    b load_special_regs
load_nonvolatile_gprs:
    lmw r13, 0x34(r3)
load_special_regs:
    mr r31, r3
    mr r3, r4
    lwz r4, 0x80(r31)
    mtcrf 255, r4
    lwz r4, 0x84(r31)
    mtlr r4
    lwz r4, 0x88(r31)
    mtctr r4
    lwz r4, 0x8c(r31)
    mtxer r4
    mfmsr r4
    rlwinm r4, r4, 0, 17, 15
    rlwinm r4, r4, 0, 31, 29
    mtmsr r4
    mtsprg 1, r2
    lwz r4, 0xc(r31)
    mtsprg 2, r4
    lwz r4, 0x10(r31)
    mtsprg 3, r4
    lwz r2, 0x198(r31)
    lwz r4, 0x19c(r31)
    lwz r31, 0x7c(r31)
    b TRKInterruptHandler
}
#else
void TRKLoadContext(u32 context, u32 exception) { (void)context; (void)exception; }
#endif

void TRKUARTInterruptHandler(void) {
}

void InitializeProgramEndTrap(void) {
    u8 *trap = (u8 *)PPCHalt;

    TRK_memcpy(trap + 4, EndofProgramInstruction, 4);
    ICInvalidateRange(trap + 4, 4);
    DCFlushRange(trap + 4, 4);
}

void TRK_board_display(const char *message) {
    OSReport((const char *)&trk_board_display_strings, message);
}

void UnreserveEXI2Port(void) {
    ((DBCommVoidFn)gDBCommTable.pre_continue)();
}

void ReserveEXI2Port(void) {
    ((DBCommVoidFn)gDBCommTable.post_stop)();
}

s32 TRKWriteUARTN(const void *data, u32 size) {
    u32 transfer_result;
    transfer_result = ((DBCommIOFn)gDBCommTable.write)((uintptr_t)data, size);
    return ((s32)((-transfer_result) | transfer_result) >> 31);
}

s32 TRKReadUARTN(void *data, u32 size) {
    u32 transfer_result;
    transfer_result = ((DBCommIOFn)gDBCommTable.read)((uintptr_t)data, size);
    return ((s32)((-transfer_result) | transfer_result) >> 31);
}

s32 TRKPollUART(void) {
    return ((s32 (*)(void))gDBCommTable.peek)();
}

void EnableEXI2Interrupts(void) {
    if (TRK_Use_BBA == 0 && gDBCommTable.initialize_interrupts != 0) {
        ((DBCommVoidFn)gDBCommTable.initialize_interrupts)();
    }
}

s32 TRKInitializeIntDrivenUART(u32 baudRate, u32 unused_second_arg, u32 init_third_arg, void **inputPendingPtr) {
    ((DBCommInitFn)gDBCommTable.initialize)((u32)inputPendingPtr, (u32)TRKEXICallBack, init_third_arg, (u32)inputPendingPtr);
    ((DBCommVoidFn)gDBCommTable.open)();
    return 0;
}

s32 InitMetroTRKCommTable(s32 transport) {
    s32 result = 1;
    u8 *str = (u8 *)EndofProgramInstruction;

    OSReport((const char *)(str + 8), transport);
    TRK_Use_BBA = 0;
    if (transport == 2) {
        OSReport((const char *)(str + 0x20));
        TRK_Use_BBA = 1;
        gDBCommTable.initialize = udp_cc_initialize;
        gDBCommTable.open = udp_cc_open;
        gDBCommTable.close = udp_cc_close;
        gDBCommTable.read = udp_cc_read;
        gDBCommTable.write = udp_cc_write;
        gDBCommTable.shutdown = udp_cc_shutdown;
        gDBCommTable.peek = udp_cc_peek;
        gDBCommTable.pre_continue = udp_cc_pre_continue;
        gDBCommTable.post_stop = udp_cc_post_stop;
        gDBCommTable.initialize_interrupts = 0;
        /* BBA setup succeeds directly; stub status only applies to the other transports. */
        return 0;
    } else if (transport == 1) {
        OSReport((const char *)(str + 0x38));
        result = Hu_IsStub();
        gDBCommTable.initialize = gdev_cc_initialize;
        gDBCommTable.open = gdev_cc_open;
        gDBCommTable.close = gdev_cc_close;
        gDBCommTable.read = gdev_cc_read;
        gDBCommTable.write = gdev_cc_write;
        gDBCommTable.shutdown = gdev_cc_shutdown;
        gDBCommTable.peek = gdev_cc_peek;
        gDBCommTable.pre_continue = gdev_cc_pre_continue;
        gDBCommTable.post_stop = gdev_cc_post_stop;
        gDBCommTable.initialize_interrupts = gdev_cc_initinterrupts;
    } else if (transport == 0) {
        OSReport((const char *)(str + 0x5c));
        result = AMC_IsStub();
        gDBCommTable.initialize = ddh_cc_initialize;
        gDBCommTable.open = ddh_cc_open;
        gDBCommTable.close = ddh_cc_close;
        gDBCommTable.read = ddh_cc_read;
        gDBCommTable.write = ddh_cc_write;
        gDBCommTable.shutdown = ddh_cc_shutdown;
        gDBCommTable.peek = ddh_cc_peek;
        gDBCommTable.pre_continue = ddh_cc_pre_continue;
        gDBCommTable.post_stop = ddh_cc_post_stop;
        gDBCommTable.initialize_interrupts = ddh_cc_initinterrupts;
    } else {
        OSReport((const char *)(str + 0x80), transport);
        OSReport((const char *)(str + 0xac));
        OSReport((const char *)(str + 0xdc));
    }
    return result;
}

void TRKEXICallBack(u32 chan, u32 context) {
    OSEnableScheduler();
    TRKLoadContext(context, 1280);
}
