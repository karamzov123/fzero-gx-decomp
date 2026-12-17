#ifndef GAME_SCENE_MODELS_H
#define GAME_SCENE_MODELS_H

/* The model archives game_b.c loads from init/<name>.gma, one slot per name in lbl_1_data_66A0. Hand-owned. */
#include "types.h"
#include "dol/av_model_archive.h"

enum {
    SCENE_MODELS_PTNFZ,
    SCENE_MODELS_SEL,
    SCENE_MODELS_RACE,
    SCENE_MODELS_CUSTOM,
    SCENE_MODELS_OPERATION,
    SCENE_MODELS_OPERATION_US,
    SCENE_MODELS_STORY,
    SCENE_MODELS_COUNT
};

extern AvModelArchive *lbl_1_bss_38460[SCENE_MODELS_COUNT];

#endif
