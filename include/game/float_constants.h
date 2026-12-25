#ifndef GAME_FLOAT_CONSTANTS_H
#define GAME_FLOAT_CONSTANTS_H

/* Constants the game code repeats. REVIEW NOTE: the two angle names are ours. */

#ifndef FLT_EPSILON
#define FLT_EPSILON 1.1920929e-7f /* the smallest step above 1 */
#endif

/* An angle is 16 bits wide: 0x10000 is a full turn. */
#define ANGLE_PER_DEGREE (65536.0f / 360.0f)
#define RADIANS_PER_ANGLE 9.58738e-5f

#endif
