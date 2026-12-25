#ifndef GAME_SCENE_MODELS_H
#define GAME_SCENE_MODELS_H

/* The model archives game_b.c loads from init/. Hand-owned. */
#include "types.h"
#include "version.h"
#include "dol/av_model_archive.h"

/* init/<name>.gma: one slot per name in scene_model_names */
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

/* Models of init/efcmdl.gma, named by their USA index. The Japanese file holds them in another order. */
enum {
    EFFECT_MODEL_7 = VERSION_SELECT(7, 7, 59),
    EFFECT_MODEL_9 = VERSION_SELECT(9, 9, 56),
    EFFECT_MODEL_10 = VERSION_SELECT(10, 10, 57),
    EFFECT_MODEL_11 = VERSION_SELECT(11, 11, 63),
    EFFECT_MODEL_14 = VERSION_SELECT(14, 14, 2),
    EFFECT_MODEL_17 = VERSION_SELECT(17, 17, 5),
    EFFECT_MODEL_18 = VERSION_SELECT(18, 18, 6),
    EFFECT_MODEL_20 = VERSION_SELECT(20, 20, 8),
    EFFECT_MODEL_21 = VERSION_SELECT(21, 21, 9),
    EFFECT_MODEL_22 = VERSION_SELECT(22, 22, 44),
    EFFECT_MODEL_23 = VERSION_SELECT(23, 23, 10),
    EFFECT_MODEL_26 = VERSION_SELECT(26, 26, 34),
    EFFECT_MODEL_27 = VERSION_SELECT(27, 27, 28),
    EFFECT_MODEL_29 = VERSION_SELECT(29, 29, 41),
    EFFECT_MODEL_36 = VERSION_SELECT(36, 36, 35),
    EFFECT_MODEL_38 = VERSION_SELECT(38, 38, 45),
    EFFECT_MODEL_41 = VERSION_SELECT(41, 41, 40),
    EFFECT_MODEL_45 = VERSION_SELECT(45, 45, 20),
    EFFECT_MODEL_46 = VERSION_SELECT(46, 46, 25),
    EFFECT_MODEL_56 = VERSION_SELECT(56, 56, 38),
    EFFECT_MODEL_57 = VERSION_SELECT(57, 57, 36),
    EFFECT_MODEL_58 = VERSION_SELECT(58, 58, 37),
    EFFECT_MODEL_59 = VERSION_SELECT(59, 59, 60),
    EFFECT_MODEL_60 = VERSION_SELECT(60, 60, 61),
    EFFECT_MODEL_61 = VERSION_SELECT(61, 61, 62),
    EFFECT_MODEL_62 = VERSION_SELECT(62, 62, 58)
};

extern AvModelArchive *common_models; /* init/common.gma */
extern AvModelArchive *effect_models; /* init/efcmdl.gma, loaded for races */
extern AvModelArchive *scene_models[SCENE_MODELS_COUNT];
extern struct AvTextureList *car_common_textures; /* carcmntex.tpl */

#endif
