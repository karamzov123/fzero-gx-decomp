#ifndef GAME_CONTROLLER_KIND_H
#define GAME_CONTROLLER_KIND_H

/* pad_get_controller_kind() and CarBody.controller_kind */
enum {
    CONTROLLER_NONE = 0,
    CONTROLLER_PAD = 1,
    CONTROLLER_WHEEL = 2, /* a Logitech wheel whose pedals share one axis */
    CONTROLLER_WHEEL_TWO_AXES = 3, /* a wheel with an axis for each pedal */
    CONTROLLER_WHEEL_4 = 4, /* handled as a wheel; nothing returns it */
};

#endif
