#ifndef GAME_RUMBLE_H
#define GAME_RUMBLE_H

/* kinds of RumbleSet, the strongest first */
#define RUMBLE_ON_BRAKE 1  /* steady, and the motor is braked at the end */
#define RUMBLE_ON 2  /* steady */
#define RUMBLE_HALF 3  /* on in every second frame */
#define RUMBLE_HALF_BRAKE 4  /* on in every second frame and braked in between */
#define RUMBLE_STOP_HARD 5
#define RUMBLE_STOP 6

#endif
