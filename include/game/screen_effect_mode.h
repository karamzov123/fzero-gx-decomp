#ifndef GAME_SCREEN_EFFECT_MODE_H
#define GAME_SCREEN_EFFECT_MODE_H

/* modes of ScrefcSetMode (1 to 37) that retail asks for or tests by name; the others are never started */
#define SCREEN_EFFECT_GLOW_RANDOM 17  /* one of the five presets */
#define SCREEN_EFFECT_GLOW_PRESET 18  /* 18 to 22: that preset */
#define SCREEN_EFFECT_GLOW 23
#define SCREEN_EFFECT_GLOW_SMALL 24  /* drawn at 0.95 of its size */
#define SCREEN_EFFECT_DISTORT 29  /* the heat over the sand courses */
#define SCREEN_EFFECT_DICE 35  /* the picture on the dice of Casino Palace */
#define SCREEN_EFFECT_CAPTURE_ONCE 37  /* takes one picture and ends */
#define SCREEN_EFFECT_MODES 38

#endif
