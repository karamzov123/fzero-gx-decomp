#ifndef REL_MAIN_REL_PAD_ANALOG_H
#define REL_MAIN_REL_PAD_ANALOG_H

#include "types.h"

/* Normalized driving input for one controller port. */
typedef struct PadAnalog {
    f32 steer;
    f32 pitch;
    f32 slide;
    f32 accel;
    f32 brake;
} PadAnalog;

extern PadAnalog pad_analog[4];

#endif
