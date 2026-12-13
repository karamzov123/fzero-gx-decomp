#ifndef SCENE_ID_H
#define SCENE_ID_H

#include "version.h"

/* Scene id as the GFZE01 build numbers it. GFZP01 inserts one scene ahead of these
   ids, so every id from 0xA7 up is one higher there; GFZJ01 matches GFZE01. */
#define SCENE_ID(usa) VERSION_SELECT(usa, (usa) + 1, usa)

#endif
