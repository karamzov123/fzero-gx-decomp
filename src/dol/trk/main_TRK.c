#include "dol/trk.h"
#include "dol/nubinit.h"
#include "types.h"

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
