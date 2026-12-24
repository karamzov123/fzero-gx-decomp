#ifndef GAME_COLI_PROBE_H
#define GAME_COLI_PROBE_H

#include "types.h"
#include "game/vec3.h"

/* The road frame at one point of the course: coli_calc_road_frames fills one per parallel road, and every car's
 * CarProgress starts with the one it drives on. */
typedef struct ColiProbe {
    f32 mtx[3][4];
    Vec3 scale;
    f32 capsule_flat_width;
    f32 capsule_diameter;
    Vec3 pos;
    Vec3 forward;
    Vec3 up;
    f32 road_flat_width;
    f32 hcylin;
    Vec3 floor_pos;
    u32 m_search; /* the road's shape and side flags */
} ColiProbe;

#endif
