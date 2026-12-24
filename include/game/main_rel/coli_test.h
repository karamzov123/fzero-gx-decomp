#ifndef GAME_MAIN_REL_COLI_TEST_H
#define GAME_MAIN_REL_COLI_TEST_H

#include "types.h"

/* Tests a point against one kind of track cross-section (coli_test_funcs). */
typedef void (*ColiTestFn)(void *, void *, u32, void *, void *, void *, void *, s32, f32);

#endif
