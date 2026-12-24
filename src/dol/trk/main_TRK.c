#include "types.h"

extern void MWTRACE(u32 level, ...);
extern int TRKInitializeNub(void);
extern void TRKNubWelcome(void);
extern void TRKNubMainLoop(void);
extern int TRKTerminateNub(void);
int TRK_mainError;

void TRK_main(void) {
    int error;

    MWTRACE(1, "TRK_Main \n");
    error = TRKInitializeNub();
    TRK_mainError = error;
    if (error == 0) {
        TRKNubWelcome();
        TRKNubMainLoop();
    }
    error = TRKTerminateNub();
    TRK_mainError = error;
}
