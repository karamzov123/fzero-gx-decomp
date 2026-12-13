#include "dol/trk/exi2_driver.h"
#include "sdk_addresses.h"
#include "dolphin/hw_regs.h"

extern int printf(const char *format, ...);

static u8 exi2InputPending;
static BOOL exi2ReadStarted;
static void (*exi2Notify)(s32);
static u8 *exi2InputPendingPtr = &exi2InputPending;

void EXI2_CallBack(s32 chan, void *context) {
    *exi2InputPendingPtr = 1;
    if (exi2Notify != 0) {
        exi2Notify(0);
    }
}

BOOL EXI2_Init(u8 **flag, void (*callback)(s32)) {
    BOOL status;
    u32 zero;
    u32 id;
    u32 cmd[3];

    *flag = exi2InputPendingPtr;
    status = OSDisableInterrupts();
    exi2Notify = callback;
    OSRestoreInterrupts(status);
    AmcEXIInit();
    zero = 0;
    id = 0x1000003;
    status = FALSE;
    while (!status) {
        status = AmcEXISelect(5);
    }
    cmd[0] = 0x80000000;
    AmcEXIImm(cmd, 2, EXI_WRITE, 0);
    AmcEXISync();
    AmcEXIImm(&id, 4, EXI_WRITE, 0);
    AmcEXISync();
    AmcEXIImm(&zero, 4, EXI_WRITE, 0);
    AmcEXISync();
    return AmcEXIDeselect();
}

void EXI2_EnableInterrupts(void) {
    AmcEXISetExiCallback(EXI2_CallBack);
    AmcEXIEnableInterrupts();
}

u32 EXI2_Poll(void) {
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
                selected = AmcEXISelect(5);
            }
            if (!selected) {
                printf("Can't select EXI2 port!\n");
            } else {
                exi2ReadStarted = 1;
                cmd[0] = 0;
                AmcEXIImm(cmd, 2, EXI_WRITE, 0);
                AmcEXISync();
                AmcEXIImm(&reply, 2, EXI_READ, 0);
                AmcEXISync();
            }
        }
        AmcEXIImm(&length, 4, EXI_READ, 0);
        AmcEXISync();
        if (*exi2InputPendingPtr == 0) {
            u16 pi = __PIRegs[0];
            *exi2InputPendingPtr = 1;
            __PIRegs[0] = pi & 0x1000;
        }
    }
    return length;
}

s32 EXI2_ReadN(u8 *buffer, u32 byteCount) {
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
            selected = AmcEXISelect(5);
        }
        status = selected;
        if (!selected) {
            printf("Can't select EXI2 port!\n");
            status = 0;
        } else {
            u32 cmd;

            exi2ReadStarted = 1;
            cmd = 0;
            AmcEXIImm(&cmd, 2, EXI_WRITE, 0);
            AmcEXISync();
            AmcEXIImm(&reply, 2, EXI_READ, 0);
            AmcEXISync();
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
        AmcEXIImm(&data, size, EXI_READ, 0);
        AmcEXISync();
        if (byteCount - off >= 4) n = 4;
        else n = rem;
        for (i = 0; i < n; i++) {
            (buffer + off)[i] = data >> ((3 - i) * 8);
        }
    }
    AmcEXIDeselect();
    exi2ReadStarted = 0;
    *exi2InputPendingPtr = 0;
    return 0;
}

s32 EXI2_WriteN(u8 *buffer, u32 byteCount) {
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
        selected = AmcEXISelect(5);
    }
    if (!selected) {
        return 1;
    }
    cmd[0] = 0x80000000;
    AmcEXIImm(cmd, 2, EXI_WRITE, 0);
    AmcEXISync();
    AmcEXIImm(&length, 4, EXI_WRITE, 0);
    AmcEXISync();
    count = (length >> 2) + ((length & 3) ? 1 : 0);
    for (idx = 0; idx < count; idx++) {
        if (idx < count - 1) size = 4;
        else if ((length & 3) + (length & 1) == 2) size = 2;
        else size = 4;
        AmcEXIImm(p++, size, EXI_WRITE, 0);
        AmcEXISync();
    }
    AmcEXIDeselect();
    selected = FALSE;
    while (!selected) {
        selected = AmcEXISelect(5);
    }
    if (!selected) {
        return 1;
    }
    cmd2[0] = 0x10000;
    AmcEXIImm(cmd2, 2, EXI_WRITE, 0);
    AmcEXISync();
    AmcEXIImm(&reply, 2, EXI_READ, 0);
    AmcEXISync();
    do {
        AmcEXIImm(&reply, 2, EXI_READ, 0);
        AmcEXISync();
    } while (((reply >> 16) & 1) == 0);
    AmcEXIDeselect();
    return 0;
}

void EXI2_Reserve(void) {
}

void EXI2_Unreserve(void) {
}
