#include "types.h"
#include "dolphin/hw_regs.h"


/* --- dol/DSPCheckInit.c --- */
extern u32 lbl_801A6BA0;

u32 DSPCheckInit(void);

/* --- dol/DSPAddTask.c --- */
/* --- dol/DSPAddTask.c --- */
extern u32 OSDisableInterrupts(void);
extern void __DSP_insert_task(void *);
extern void OSRestoreInterrupts(u32);
extern u32 lbl_801A6BB8;
extern void __DSP_boot_task(void *);

typedef struct {
    u32 field0;
    u8 pad04[4];
    u32 field8;
} Fn80028DD8Data;

void *DSPAddTask(Fn80028DD8Data *data);

/* --- dol/DSPCancelTask.c --- */
/* --- dol/DSPCancelTask.c --- */

typedef struct {
    u8 pad0[8];
    u32 field8;
} Fn80028E48Data;

Fn80028E48Data *DSPCancelTask(Fn80028E48Data *data);

/* --- dol/DSPAssertTask.c --- */
/* Hardware state can change asynchronously. */

typedef struct Fn80028E88Data {
    u32 field0;
    u32 field4;
} Fn80028E88Data;

extern Fn80028E88Data *lbl_801A6BBC;
extern Fn80028E88Data *lbl_801A6BAC;
extern u32 lbl_801A6BA8;

Fn80028E88Data *DSPAssertTask(Fn80028E88Data *data);

/* --- dol/__DSP_debug_printf.c --- */
void __DSP_debug_printf(u32 arg, ...) {
}
