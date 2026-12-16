#include "types.h"
#include "dolphin/os/OSAlloc.h"


/* --- dol/__sys_alloc.c --- */
extern char lbl_80094E48[54];
extern void OSReport(const char *, ...);
extern u32 OSGetArenaLo(void);
extern u32 OSGetArenaHi(void);
extern u32 OSInitAlloc(u32, u32, u32);
extern u32 OSSetArenaLo(u32);
extern u32 OSCreateHeap(u32, u32);
extern u32 OSSetCurrentHeap(void);
extern u32 OSAllocFromHeap(u32, u32);

void __sys_alloc(u32 arg0);

/* --- dol/exit.c --- */
typedef void (*ExitFunction)(void);

void __begin_critical_region(int region);

void __end_critical_region(int region);

void __kill_critical_regions(void);

extern void __destroy_global_chain(void);

extern void _ExitProcess(void);

extern ExitFunction _dtors[];

ExitFunction __atexit_funcs[64] __attribute__((aligned(8)));

/* MWCC lays out these tentative definitions in reverse declaration order. */
ExitFunction __console_exit;
ExitFunction __stdio_exit;
int __atexit_curr_func;
int __aborting __attribute__((aligned(8)));

static void __exit(int status);

void exit(int status) {
    ExitFunction *destructor;

    if (!__aborting) {
        __begin_critical_region(0);
        __end_critical_region(0);
        __destroy_global_chain();

        destructor = _dtors;
        while (*destructor != 0) {
            (*destructor)();
            ++destructor;
        }

        if (__stdio_exit != 0) {
            __stdio_exit();
            __stdio_exit = 0;
        }
    }

    __exit(status);
}

static void __exit(int status) {
    __begin_critical_region(0);

    while (__atexit_curr_func > 0)
        __atexit_funcs[--__atexit_curr_func]();

    __end_critical_region(0);
    __kill_critical_regions();

    if (__console_exit != 0) {
        __console_exit();
        __console_exit = 0;
    }

    _ExitProcess();
}
