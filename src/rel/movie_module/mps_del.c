#include "sofdec/mps.h"

s32 MPS_ClassifyStartCode(const u8 *data) {
    s32 value = (data[0] << 8) | data[1];

    value <<= 8;
    value |= data[2];
    value <<= 8;
    value |= data[3];

    switch (value - 0x1b9) {
    case 1:
        return MPS_DELIM_PACK;
    case 2:
        return MPS_DELIM_SYSHD;
    case 0:
        return MPS_DELIM_END;
    case 4:
        return MPS_DELIM_PKET;
    case 6:
        return MPS_DELIM_PKET;
    case 5:
        return MPS_DELIM_PKET;
    default:
        if (value >= 0x1c0 && value <= 0x1ef)
            return MPS_DELIM_PKET;
        return 0;
    }
}

int MPS_ClassifyStartCodeExact(const u8 *data) {
    s32 value = (data[0] << 8) | data[1];

    value <<= 8;
    value |= data[2];
    value <<= 8;
    value |= data[3];

    switch (value) {
    case 0x1ba:
        return MPS_DELIM_PACK;
    case 0x1bb:
        return MPS_DELIM_SYSHD;
    case 0x1b9:
        return MPS_DELIM_END;
    case 0x1bd:
        return MPS_DELIM_PKET;
    case 0x1bf:
        return MPS_DELIM_PKET;
    case 0x1be:
        return MPS_DELIM_PKET;
    default:
        if (value >= 0x1c0 && value <= 0x1ef)
            return MPS_DELIM_PKET;
        return 0;
    }
}
