#include "types.h"
#include <dolphin/os.h>

/* Dolphin SDK db/db.c. __DBExceptionDestination is a CodeWarrior asm function in the
 * original (it turns address translation back on with mtmsr and branches to the C handler,
 * no compiler frame); the rest is C. */

typedef struct DBInterface {
    u32 bPresent;
    u32 exceptionMask;
    void (*ExceptionDestination)(void);
    void *exceptionReturn;
} DBInterface;

static DBInterface *__DBInterface;
static BOOL DBVerbose;

void __DBExceptionDestination(void);

void DBInit(void) {
    u32 *base;
    uintptr_t interface_address;

    // fzgx-allow: A1 DB hardware register
    base = (u32 *)0x80000000;  /* fzgx-allow: A2 unnamed OS/hardware memory */
    interface_address = (uintptr_t)base + 0x40;
    __DBInterface = (DBInterface *)interface_address;
    // fzgx-allow: A1 DB hardware register
    base[0x12] = (u32)__DBExceptionDestination + (u32)base;
    DBVerbose = 1;
}

static char db_str_exception_destination[] __attribute__((aligned(16))) = "DBExceptionDestination\n";
extern void PPCHalt(void);
void OSReport(const char *msg, ...);

void __DBExceptionDestinationAux(void) {
    u32 context = *(u32 *)0xc0; /* fzgx-allow: A2 zero-page context pointer */
    void *exception_context = (void *)(context + 0x80000000);
    u8 pad[1] __attribute__((aligned(8)));

    OSReport(db_str_exception_destination, context);
    OSDumpContext(exception_context);
    PPCHalt();
}

#ifdef __MWERKS__
asm void __DBExceptionDestination(void) {
    nofralloc
    mfmsr r3
    ori r3, r3, 0x30
    mtmsr r3
    b __DBExceptionDestinationAux
}
#else
void __DBExceptionDestination(void) {
}
#endif

BOOL __DBIsExceptionMarked(u8 exception) {
    return (__DBInterface->exceptionMask & (1 << (exception & 0xFF)));
}

void DBPrintf(const char *format, ...) {
}
