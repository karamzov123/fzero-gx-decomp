#include "types.h"

u8 ddh_use_serial_io[8];

void SetUseSerialIO(u32 serialIO) {
    ddh_use_serial_io[0] = serialIO;
}

u8 GetUseSerialIO(void) {
    return ddh_use_serial_io[0];
}
