#include "types.h"
#include "sdk_addresses.h"
#include "dolphin/hw_regs.h"
#include <dolphin/types.h>


/* --- dol/MWCallback.c --- */
extern u32 db_exi2_mtr_callback;
extern u8 db_exi2_input_pending;

void MWCallback(void);

/* --- dol/DBGReadStatus.c --- */
/* --- dol/DBGReadStatus.c --- */
BOOL DBGReadStatus(u32 *value);

// Hardware or OS state can change asynchronously.

BOOL DBGEXIImm(void *buffer, s32 bytecounter, u32 write);

static inline u32 DBGEXISelect(u32 freq) {
    u32 state = __EXIRegs[10];
    state &= 0x405;
    state |= 0x80 | (freq << 4);
    __EXIRegs[10] = state;
    return 1;
}

static inline BOOL DBGEXIDeselect(void) {
    __EXIRegs[10] &= 0x405;
    return 1;
}

static inline BOOL DBGEXISync(void) {
    while (__EXIRegs[13] & 1) {
    }
    return 1;
}

static inline BOOL _DBGReadStatus(u32 *p1) {
    BOOL failed = 0;
    u32 v;
    DBGEXISelect(4);
    v = 1 << 30;
    failed |= !((DBGEXIImm(&v, 2, 1)) != 0);
    failed |= !((DBGEXISync()) != 0);
    failed |= !((DBGEXIImm(p1, sizeof(*p1), 0)) != 0);
    failed |= !((DBGEXISync()) != 0);
    failed |= !((DBGEXIDeselect()) != 0);
    return !((failed) != 0);
}

BOOL DBGReadStatus(u32 *value);

/* --- dol/DBGWrite.c --- */
BOOL DBGWrite(u32 offset, const void *buffer, s32 size);

// Hardware or OS state can change asynchronously.

BOOL DBGEXIImm(void *buffer, s32 bytecounter, u32 write);




BOOL DBGWrite(u32 offset, const void *buffer, s32 size);

/* --- dol/DBGRead.c --- */
BOOL DBGRead(u32 offset, u32 *buffer, s32 size);

// Hardware or OS state can change asynchronously.

BOOL DBGEXIImm(void *buffer, s32 bytecounter, u32 write);




BOOL DBGRead(u32 offset, u32 *buffer, s32 size);

/* --- dol/DBGReadMailbox.c --- */
BOOL DBGReadMailbox(u32 *value);

// Hardware or OS state can change asynchronously.

BOOL DBGEXIImm(void *buffer, s32 bytecounter, u32 write);




BOOL DBGReadMailbox(u32 *value);

/* --- dol/DBGEXIImm.c --- */
/* --- dol/DBGEXIImm.c --- */

BOOL DBGEXIImm(void *buf, s32 len, u32 type);

/* --- dol/AMC_IsStub.c --- */
/* --- dol/AMC_IsStub.c --- */
// AMC_IsStub: returns a constant.
int AMC_IsStub(void);

/* --- dol/Hu_IsStub.c --- */
// Hu_IsStub: returns a constant.
int Hu_IsStub(void) {
    return 0;
}
