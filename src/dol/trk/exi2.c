#include "dol/trk/exi2_driver.h"
#include "sdk_addresses.h"
#include "dolphin/hw_regs.h"

extern int printf(const char *format, ...);

static u8 exi2InputPending;
static BOOL exi2ReadStarted;
static void (*exi2Notify)(s32);
static u8 *exi2InputPendingPtr = &exi2InputPending;

void fn_8008EDB0(s32 chan, void *context) {
    *exi2InputPendingPtr = 1;
    if (exi2Notify != 0) {
        exi2Notify(0);
    }
}

BOOL fn_8008EDF0(u8 **flag, void (*callback)(s32)) {
    BOOL status;
    u32 zero;
    u32 id;
    u32 cmd[3];

    *flag = exi2InputPendingPtr;
    status = OSDisableInterrupts();
    exi2Notify = callback;
    OSRestoreInterrupts(status);
    fn_8008ED70();
    zero = 0;
    id = 0x1000003;
    status = FALSE;
    while (!status) {
        status = fn_8008EBF8(5);
    }
    cmd[0] = 0x80000000;
    fn_8008E770(cmd, 2, EXI_WRITE, 0);
    fn_8008E9B4();
    fn_8008E770(&id, 4, EXI_WRITE, 0);
    fn_8008E9B4();
    fn_8008E770(&zero, 4, EXI_WRITE, 0);
    fn_8008E9B4();
    return fn_8008EC78();
}

void fn_8008EEAC(void) {
    fn_8008EB8C(fn_8008EDB0);
    fn_8008ED30();
}

u32 fn_8008EED8(void) {
    u32 length;
    u32 reply;
    u32 cmd[3];
    BOOL selected;

    if ((__PIRegs[0] & 0x1000) == 0 && *exi2InputPendingPtr == 0) {
        length = 0;
    } else {
        if (exi2ReadStarted == 0) {
            selected = FALSE;
            while (!selected) {
                selected = fn_8008EBF8(5);
            }
            if (!selected) {
                printf("Can't select EXI2 port!\n");
            } else {
                exi2ReadStarted = 1;
                cmd[0] = 0;
                fn_8008E770(cmd, 2, EXI_WRITE, 0);
                fn_8008E9B4();
                fn_8008E770(&reply, 2, EXI_READ, 0);
                fn_8008E9B4();
            }
        }
        fn_8008E770(&length, 4, EXI_READ, 0);
        fn_8008E9B4();
        if (*exi2InputPendingPtr == 0) {
            u16 pi = __PIRegs[0];
            *exi2InputPendingPtr = 1;
            __PIRegs[0] = pi & 0x1000;
        }
    }
    return length;
}

s32 fn_8008EFE0(u8 *buffer, u32 byteCount) {
    u32 data;
    u32 reply;
    /* Never referenced: retail's frame still holds its 8-byte home (MWCC 1.2.5 keeps homes for
     * unreferenced locals) above data, and it numbers the registers of the locals after it. */
    u32 last;
    u32 idx;
    u32 odd;
    s32 rem;
    u32 off;
    s32 status;
    u32 size;
    s32 i;
    s32 n;
    u32 count;

    if (exi2ReadStarted != 0) {
        status = 1;
    } else {
        BOOL selected = FALSE;
        while (!selected) {
            selected = fn_8008EBF8(5);
        }
        status = selected;
        if (!selected) {
            printf("Can't select EXI2 port!\n");
            status = 0;
        } else {
            u32 cmd;

            exi2ReadStarted = 1;
            cmd = 0;
            fn_8008E770(&cmd, 2, EXI_WRITE, 0);
            fn_8008E9B4();
            fn_8008E770(&reply, 2, EXI_READ, 0);
            fn_8008E9B4();
        }
    }
    if (status == 0) {
        return 1;
    }
    count = (byteCount >> 2) + ((byteCount & 3) ? 1 : 0);
    odd = (byteCount & 3) + (byteCount & 1);
    rem = (s32)byteCount % 4;
    for (off = 0, idx = 0; off < byteCount; idx++, off += 4) {
        if (idx < count - 1) size = 4;
        else if (odd == 2) size = 2;
        else size = 4;
        fn_8008E770(&data, size, EXI_READ, 0);
        fn_8008E9B4();
        if (byteCount - off >= 4) n = 4;
        else n = rem;
        for (i = 0; i < n; i++) {
            (buffer + off)[i] = data >> ((3 - i) * 8);
        }
    }
    fn_8008EC78();
    exi2ReadStarted = 0;
    *exi2InputPendingPtr = 0;
    return 0;
}

s32 fn_8008F29C(u8 *buffer, u32 byteCount) {
    u32 length;
    u32 reply;
    u32 cmd[3];
    u32 cmd2[2];
    u32 idx;
    u32 *p;
    u32 count;
    u32 size;
    BOOL selected;

    length = byteCount;
    p = (u32 *)buffer;
    selected = FALSE;
    while (!selected) {
        selected = fn_8008EBF8(5);
    }
    if (!selected) {
        return 1;
    }
    cmd[0] = 0x80000000;
    fn_8008E770(cmd, 2, EXI_WRITE, 0);
    fn_8008E9B4();
    fn_8008E770(&length, 4, EXI_WRITE, 0);
    fn_8008E9B4();
    count = (length >> 2) + ((length & 3) ? 1 : 0);
    for (idx = 0; idx < count; idx++) {
        if (idx < count - 1) size = 4;
        else if ((length & 3) + (length & 1) == 2) size = 2;
        else size = 4;
        fn_8008E770(p++, size, EXI_WRITE, 0);
        fn_8008E9B4();
    }
    fn_8008EC78();
    selected = FALSE;
    while (!selected) {
        selected = fn_8008EBF8(5);
    }
    if (!selected) {
        return 1;
    }
    cmd2[0] = 0x10000;
    fn_8008E770(cmd2, 2, EXI_WRITE, 0);
    fn_8008E9B4();
    fn_8008E770(&reply, 2, EXI_READ, 0);
    fn_8008E9B4();
    do {
        fn_8008E770(&reply, 2, EXI_READ, 0);
        fn_8008E9B4();
    } while (((reply >> 16) & 1) == 0);
    fn_8008EC78();
    return 0;
}

void fn_8008F44C(void) {
}

void fn_8008F450(void) {
}
