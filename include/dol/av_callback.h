#ifndef DOL_AV_CALLBACK_H
#define DOL_AV_CALLBACK_H

#include "types.h"

/* The callbacks a model draw makes; the structures are in dol/av_material.h. */
typedef struct AvMaterialCall AvMaterialCall;
typedef struct AvDrawCall AvDrawCall;

typedef void (*AvMaterialCallback)(AvMaterialCall *call); /* may append TEV stages */
typedef s32 (*AvDrawCallback)(AvDrawCall *call);          /* nonzero: the material is set up */

#endif
