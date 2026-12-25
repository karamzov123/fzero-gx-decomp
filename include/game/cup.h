#ifndef GAME_CUP_H
#define GAME_CUP_H

/* RaceState.cup and RaceSelect.cup */
enum {
    CUP_NONE, /* the course menu: all courses in one list */
    CUP_RUBY,
    CUP_SAPPHIRE,
    CUP_EMERALD,
    CUP_DIAMOND,
    CUP_AX,
};

/* The difficulty classes: class_id in RaceState, RaceSelect and the CPU driver level */
enum {
    CLASS_NOVICE,
    CLASS_STANDARD,
    CLASS_EXPERT,
    CLASS_MASTER,
    CLASS_COUNT
};

#endif
