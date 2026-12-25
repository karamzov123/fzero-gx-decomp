#include "dolphin/gx/GXEnum.h"
#include "game/course_id.h"
#include "game/float_constants.h"
#include "game/inline_math.h"
#include "game/float_check.h"
#include "rel/main_rel/coli_api.h"
#include "rel/main_rel/stcoli_api.h"
#include "rel/main_rel/coli_b_api.h"
#include "minmax.h"
#include "game/vec3.h"
#include "game/main_rel/car_progress.h"
#include "game/course_data.h"
#include "dolphin/gx/GXStruct.h"
#include "game/machine_parameters.h"
#include "version.h"
#include "dolphin/gx/GXFunc.h"
#include "dol/gxutil.h"
#include "dol/mathutil.h"
#include "dol/mem_util.h"
#include "dolphin/os/OSError.h"
#include "types.h"
#include "game/main_rel/car_types.h"
#include "ppc_intrinsics.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/background_curve.h"
#include "dolphin/types.h"
#include "dolphin/hw_regs.h"
#include "game/flag_bit.h"
#include "psvec.h"
#include "psvec_sub_vec3.h"
#include "mathutil.h"
#include "mathutil_vec_cross_prod.h"
#include "mathutil_mtxA_get_translate_vec.h"
#include "mathutil_mtxA_translate_col.h"
#include "mathutil_dot_3.h"
#include "mathutil_mtxA_translate_y.h"
#include "mathutil_vec_dot_prod.h"
#include "psvec_set_xyz.h"
#include "mathutil_vec_distance_sq.h"
#include "mathutil_mtxA_set_translate.h"
#include "fpscr_floorf.h"
#include "rel/main_rel/camera.h"
#include "rel/main_rel/car_test.h"
#include "rel/main_rel/background_api.h"
#include "rel/main_rel/screen_effect_api.h"

/* side_mask: the sides of a road segment that are tested; hit, seen: those that were passed */
#define SIDE_LEFT_WALL 0x80000000  /* also 0x80000000 >> wall_index */
#define SIDE_RIGHT_WALL 0x40000000
#define SIDE_ROAD 0x20000000
#define SIDE_ROAD_BACK 0x02000000  /* passed through the road from below */

/* stcoli_unload */



extern CourseCellState *stcoli_cell_states;
extern f32 main_float_max;
#ifdef __MWERKS__
extern f32 mathutil_sin(s16);
#else
extern f32 mathutil_sin(s32);
#endif
extern void mathutil_sin_cos_split(s32, f32 *, f32 *);
extern s32 mathutil_atan2(f32, f32);
extern s16 mathutil_atan(f32);
#include "game/scene_work.h"
#include "mathutil_data.h"
extern void mathutil_mtxA_rotate_x(s32 angle);
extern void mathutil_mtxA_rotate_y(s32 angle);
#ifdef __MWERKS__
extern void mathutil_mtxA_rotate_z(s16);
#else
extern void mathutil_mtxA_rotate_z(s32);
#endif
/* rotation by (sin, cos): entry 0xC bytes into mathutil_mtxA_rotate_z */

s32 coli_sweep_sphere_poly(Vec3 *pos, Vec3 *start, Vec3 *dir, f32 *outT, CoursePoly *poly, s32 count, u32 flags, f32 radius);
s32 coli_path_touches_poly(Vec3 *pos, Vec3 *start, CoursePoly *poly, s32 n, f32 radius);
s32 coli_sweep_course(Vec3 *end, Vec3 *start, f32 *outT, Vec3 *outNrm, u32 flags, s32 *sects, s32 branch_record_count, TrackQuery *ctx, CurveCache *curve_cache, CarBody *racer);
s32 coli_touch_surfaces(Vec3 *end_pos, Vec3 *start_pos, s32 mask, s32 sect);
s32 coli_walk_to_sect(Vec3 *pos, f32 *ratio, s32 idx, s32 *branch, s32 strict);
f32 coli_get_sect_ratio(Vec3 *pos, s32 idx, s32 branch);
u32 coli_sweep_road(Vec3 *end, Vec3 *start, u32 flags, s32 *sects, u32 branch_record_count, TrackQuery *ctx, CurveCache *curve_cache);
void coli_calc_road_frames(f32 ratio, s32 index, CurveCache *curve_cache);
s32 coli_find_nearest_branch(Vec3 *pos);
int coli_is_sect_range_joined_within(int a, int b, int count, f32 threshold);
int coli_is_sect_range_joined(int current, int next, int limit);
void coli_collect_node_flags(CourseTrackNode *node, u32 *acc);
int coli_is_sect_range_without_cylinder_change(int a, int b, int sect_count);
int coli_is_branch_count_monotonic(int first, int second, int count, int no_rise);
int coli_is_sect_range_without_split(int a, int b, int c);
int coli_is_sect_range_without_merge(int a, int b, int c);
void coli_apply_node_curves(CourseTrackNode *node, f32 *node_scale, CurveCache *curve_cache, f32 t);
void coli_enter_node(u32 flags, CourseTrackNode *a, Vec3 *b, CurveCache *c, f32 d);
void coli_test_child_nodes(void * end, void * start, u32 flags, CourseTrackNode *node, Vec3 *node_scale, int branch, void * ctx, void * curve_cache, f32 time, s32 sect);
void coli_calc_child_frames(CourseTrackNode *node, Vec3 *vec, CurveCache *curve_cache, f32 value);
void coli_test_no_road(Vec3 *end, Vec3 *start, u32 flags, CourseTrackNode *node, Vec3 *node_scale, void *ctx, CurveCache *curve_cache, s32 sect, f32 time);
void coli_calc_node_frames(CourseTrackNode *root, Vec3 *vec, CurveCache *curve_cache, f32 value);
int coli_test_road_wall(Vec3 *end, Vec3 *start, Vec3 *end_local, Vec3 *start_local, CourseTrackNode *wall, f32 *scale_x, TrackQuery *ctx, int sect, u32 *arg9_input, int arg10_input, f32 side);
void coli_test_flat_road(Vec3 *end, Vec3 *start, u32 search_flags, CourseTrackNode *seg, Vec3 *scale, TrackQuery *ctx, CurveCache *curve_cache, s32 id, f32 time);
void coli_test_roadside_slope(Vec3 *end, Vec3 *start, CourseTrackNode *node, f32 *scale_x, f32 local_x);
void coli_test_surface_strip(Vec3 *end, Vec3 *pos, u32 flags, CourseTrackNode *entity, f32 *out, TrackQuery *ctx, CurveCache *work, s32 index, f32 value);
void coli_test_modulated_road(Vec3 *end, Vec3 *start, u32 search_flags, CourseTrackNode *seg, Vec3 *scale, TrackQuery *ctx, CurveCache *curve_cache, s32 id, f32 time);
void coli_test_modulated_road_tilted_walls(Vec3 *a, Vec3 *b, u32 flags, CourseTrackNode *wall, f32 *scale, TrackQuery *ctx, CurveCache *curve_cache, int id, f32 time);
void coli_test_cylinder_road(Vec3 *end, Vec3 *start, u32 flags, CourseTrackNode *node, Vec3 *node_scale, TrackQuery *ctx, CurveCache *curve_cache, s32 sect, f32 time);
void coli_test_open_cylinder_road(Vec3 *end, Vec3 *start, u32 flags, CourseTrackNode *node, Vec3 *node_scale, TrackQuery *ctx, CurveCache *curve_cache, s32 sect, f32 time);
void coli_test_capsule_road(Vec3 *end, Vec3 *start, u32 flags, CourseTrackNode *seg, Vec3 *scale, TrackQuery *ctx, CurveCache *curve_cache, int id, f32 time);
u32 coli_get_trigger_area_flags(void *pos, u32 mask);
u32 coli_get_draw_area_flags(Vec3 *pos, u32 mask);
f32 coli_calc_point_lineseg_distance(Vec3 *point, Vec3 *start, Vec3 *end, Vec3 *closest);
f32 coli_calc_lineseg_lineseg_distance_sq(Vec3 *p1, Vec3 *p2, Vec3 *p3, Vec3 *p4, Vec3 *outA, Vec3 *outB);
int coli_find_sect_near_start(Vec3 *pos, f32 *out);
s32 coli_find_nearest_sect(Vec3 *pos, f32 *out_ratio);
s32 coli_find_sect_on_branch(Vec3 *pos, f32 *out_ratio, s32 index, s32 branch, Vec3 *out_pos);
s32 coli_find_sect_at_distance(f32 *out, f32 x, s32 start);
s32 coli_follow_sect_or_keep(Vec3 *point, f32 *ratio, s32 index);
s32 coli_follow_sect(Vec3 *pos, f32 *ratio, intptr_t index);
s32 coli_check_in_sect(Vec3 *pos, s32 idx, s32 branch);
void coli_draw_no_road(CourseTrackNode *self, f32 *frame, f32 t);
void coli_draw_road_line(uintptr_t road_scale, f32 left, f32 right);
void coli_draw_flat_road(CourseTrackNode *self, f32 *frame, f32 t);
void coli_draw_surface_strip(CourseTrackNode *self, f32 *frame, f32 t);
void coli_draw_modulated_road(CourseTrackNode *self, void *frame);
void coli_draw_cylinder_road(CourseTrackNode *entity, Vec3 *scale, f32 t);
void coli_draw_open_cylinder_road(CourseTrackNode *entity, f32 *scale, f32 time);
void coli_draw_capsule_road(CourseTrackNode *obj, Vec3 *scale, f32 t);
s32 coli_pass_time_extension_gate(Vec3 *start, Vec3 *end, u32 *mask);

/* ---- coli.c file-scope data */
#include "game/main_rel/coli_test.h"
typedef void (*ColiDrawFn)(void *, void *, f32);

ColiTestFn coli_test_funcs[33] = {
    (ColiTestFn)coli_test_no_road, (ColiTestFn)coli_test_no_road, (ColiTestFn)coli_test_no_road, (ColiTestFn)coli_test_no_road,
    (ColiTestFn)coli_test_no_road, (ColiTestFn)coli_test_no_road, (ColiTestFn)coli_test_flat_road, (ColiTestFn)coli_test_cylinder_road,
    (ColiTestFn)coli_test_open_cylinder_road, (ColiTestFn)coli_test_capsule_road, (ColiTestFn)coli_test_modulated_road, (ColiTestFn)coli_test_surface_strip,
    (ColiTestFn)coli_test_surface_strip, (ColiTestFn)coli_test_surface_strip, (ColiTestFn)coli_test_surface_strip, (ColiTestFn)coli_test_no_road,
    (ColiTestFn)coli_test_no_road, (ColiTestFn)coli_test_no_road, (ColiTestFn)coli_test_no_road, (ColiTestFn)coli_test_no_road,
    (ColiTestFn)coli_test_no_road, (ColiTestFn)coli_test_no_road, (ColiTestFn)coli_test_no_road, (ColiTestFn)coli_test_no_road,
    (ColiTestFn)coli_test_no_road, (ColiTestFn)coli_test_no_road, (ColiTestFn)coli_test_no_road, (ColiTestFn)coli_test_no_road,
    (ColiTestFn)coli_test_no_road, (ColiTestFn)coli_test_no_road, (ColiTestFn)coli_test_no_road, (ColiTestFn)coli_test_no_road,
    (ColiTestFn)coli_test_no_road,
};

/* Unknown retail object: draw handler table, no retail function reads it. */
ColiDrawFn coli_draw_funcs[33] = {
    (ColiDrawFn)coli_draw_no_road, (ColiDrawFn)coli_draw_no_road, (ColiDrawFn)coli_draw_no_road, (ColiDrawFn)coli_draw_no_road,
    (ColiDrawFn)coli_draw_no_road, (ColiDrawFn)coli_draw_no_road, (ColiDrawFn)coli_draw_flat_road, (ColiDrawFn)coli_draw_cylinder_road,
    (ColiDrawFn)coli_draw_open_cylinder_road, (ColiDrawFn)coli_draw_capsule_road, (ColiDrawFn)coli_draw_modulated_road, (ColiDrawFn)coli_draw_surface_strip,
    (ColiDrawFn)coli_draw_surface_strip, (ColiDrawFn)coli_draw_surface_strip, (ColiDrawFn)coli_draw_surface_strip, (ColiDrawFn)coli_draw_no_road,
    (ColiDrawFn)coli_draw_no_road, (ColiDrawFn)coli_draw_no_road, (ColiDrawFn)coli_draw_no_road, (ColiDrawFn)coli_draw_no_road,
    (ColiDrawFn)coli_draw_no_road, (ColiDrawFn)coli_draw_no_road, (ColiDrawFn)coli_draw_no_road, (ColiDrawFn)coli_draw_no_road,
    (ColiDrawFn)coli_draw_no_road, (ColiDrawFn)coli_draw_no_road, (ColiDrawFn)coli_draw_no_road, (ColiDrawFn)coli_draw_no_road,
    (ColiDrawFn)coli_draw_no_road, (ColiDrawFn)coli_draw_no_road, (ColiDrawFn)coli_draw_no_road, (ColiDrawFn)coli_draw_no_road,
    (ColiDrawFn)coli_draw_no_road,
};

static inline f32 coli_dot(register f32 ax, register f32 ay, register f32 az, register f32 bx, register f32 by, register f32 bz)
{
    register f32 dot;

    MATHUTIL_DOT_3(dot, ax, ay, az, bx, by, bz);
    return dot;
}

static inline f32 coli_vec_dot(const Vec3 *a, const Vec3 *b)
{
    f32 ax = a->x, ay = a->y, az = a->z;
    f32 bx = b->x, by = b->y, bz = b->z;

    return coli_dot(ax, ay, az, bx, by, bz);
}

/* fzgx:begin coli_get_state */
ColiState *coli_get_state(void) {
    return &game_scene_work->coli;
}
/* fzgx:end coli_get_state */

/* fzgx:begin coli_sweep_sphere_poly */
/* Grid cell of the point (x, z), -1 outside the grid. */
static s32 cell_index(CourseCell *cell, f32 x, f32 z) {
    s32 ix;
    s32 iz;
    s32 idx;

    ix = fpscr_floorf((x - cell->grid_x) / cell->grid_width);
    iz = fpscr_floorf((z - cell->grid_z) / cell->grid_depth);
    if (ix < 0 || ix >= cell->columns) {
        idx = -1;
    } else if (iz < 0 || iz >= cell->rows) {
        idx = -1;
    } else {
        idx = ix + iz * cell->columns;
    }
    return idx;
}

/* Plane d, normal, then `count` vertices followed by `count` edge normals. */

s32 coli_sweep_sphere_poly(Vec3 *pos, Vec3 *start, Vec3 *dir, f32 *outT,
    CoursePoly *poly, s32 count, u32 flags, f32 radius) {
    Vec3 *edges[5];
    Vec3 hit;
    Vec3 closest_on_path;
    Vec3 closest_on_edge;
    Vec3 **e;
    s32 i;
    Vec3 *v;
    Vec3 **initE;
    Vec3 *n;
    Vec3 *d;
    f32 tIn;
    f32 tOut;
    f32 denom;
    f32 dist;
    s32 j;
    Vec3 *verts;

    denom = coli_vec_dot(&poly->normal, dir);
    if (denom > 0.0f && !(flags & COLI_BOTH_SIDES)) {
        return 0;
    }
    n = &poly->normal;
    dist = coli_vec_dot(n, pos);
    dist += poly->distance;
    tIn = dist / denom;
    if (1.0f < tIn || float_is_nonfinite(tIn)) {
        return 0;
    }
    tOut = (dist - radius) / denom;
    if (tOut < 0.0f || float_is_nonfinite(tOut)) {
        return 0;
    }
    if (tIn < 0.0f) {
        tIn = 0.0f;
    }
    psvec_scale_add(pos, dir, -tIn, &hit);

    v = poly->vertices;
    initE = &edges[1];
    for (j = count; j > 1; j--) {
        *initE++ = v++;
    }

    verts = poly->vertices;
    e = edges;
    e[count] = verts;
    n = verts + count;
    v = verts;
    for (i = 0; i < count;) {
        psvec_sub_vec3(&hit, v, &game_scene_work->scratchVec);
        d = &game_scene_work->scratchVec;
        if (mathutil_vec_dot_prod(d, n) < 0.0f) {
            if (coli_calc_lineseg_lineseg_distance_sq(pos, start, v, e[1], &closest_on_path, &closest_on_edge) > radius * radius) {
                return 0;
            }
        }
        e++;
        i++;
        v++;
        n++;
    }

    if (tOut > 1.0f) {
        tOut = 1.0f;
    }
    psvec_scale_add(pos, dir, -tOut, pos);
    *outT = 1.0f - tOut;
    return 1;
}
/* fzgx:end coli_sweep_sphere_poly */

/* fzgx:begin coli_path_touches_poly */
s32 coli_path_touches_poly(Vec3 *pos, Vec3 *start, CoursePoly *poly, s32 n, f32 radius)
{
    Vec3 local[4];
    Vec3 edge;
    Vec3 side;
    Vec3 origin;
    Vec3 point;
    Vec3 closest_on_path;
    Vec3 closest_on_edge;
    s32 count;
    Vec3 *nrm;
    s32 j;
    s32 i;
    Vec3 *verts;
    s32 found;
    f32 *mtx;
    s32 next;
    f32 high;
    f32 low;
    f32 y;
    f32 zero;
    f32 radius_sq;

    if (n > 4) {
        return 0;
    }

    psvec_sub_vec3(&poly->vertices[1], &poly->vertices[0], &edge);
    mathutil_vec_cross_prod(&edge, &poly->normal, &side);
    mathutil_vec_cross_prod(&poly->normal, &side, &edge);
    mathutil_vec_normalize_len(&edge);
    mathutil_vec_normalize_len(&side);

    mtx = av_system_mathutil_data->mtxA[0];
    mtx[0] = edge.x;
    mtx[1] = poly->normal.x;
    mtx[2] = side.x;
    mtx[3] = pos->x;
    mtx[4] = edge.y;
    mtx[5] = poly->normal.y;
    mtx[6] = side.y;
    mtx[7] = pos->y;
    mtx[8] = edge.z;
    mtx[9] = poly->normal.z;
    mtx[10] = side.z;
    mtx[11] = pos->z;
    mathutil_mtxA_rigid_invert();

    low = -5.0f;
    high = 10.0f;
    verts = poly->vertices;
    found = 0;
    for (i = 0; i < n; i++, verts++) {
        mathutil_mtxA_tf_point(verts, &local[i]);
        y = -local[i].y;
        if (low <= y && y <= high) {
            found = 1;
        }
    }
    if (found == 0) {
        return 0;
    }

    verts = poly->vertices;
    nrm = &verts[n];
    zero = 0.0f;
    count = 0;
    for (i = 0; i < n; i++, verts++, nrm++) {
        Vec3 *delta;
        f32 along_normal;
        psvec_sub_vec3(pos, verts, &game_scene_work->scratchVec);
        delta = &game_scene_work->scratchVec;
        along_normal = mathutil_vec_dot_prod(delta, nrm);
        if (along_normal < zero) {
            break;
        }
        count++;
    }
    if (count == n) {
        return 1;
    }

    zero = 0.0f;
    origin.x = zero;
    origin.y = zero;
    origin.z = zero;
    mathutil_mtxA_tf_point(start, &point);
    zero = 0.0f;
    radius_sq = radius * radius;
    point.y = zero;
    local[0].y = zero;
    for (j = 0; j < n; j++) {
        next = (j == n - 1) ? 0 : j + 1;
        local[next].y = zero;
        if (coli_calc_lineseg_lineseg_distance_sq(&origin, &point, &local[j], &local[next], &closest_on_path, &closest_on_edge) < radius_sq) {
            return 1;
        }
    }
    return 0;
}

/* fzgx:end coli_path_touches_poly */

/* fzgx:begin coli_sweep_course */
/* Move a segment's end, direction and start into a moving collision object's space. Any of them may be NULL: retail keeps
 * the branch over the direction call and the start block where a caller passes none. */
static inline void coli_world_to_object(s32 cell, Vec3 *end, Vec3 *dir, Vec3 *start) {
    if (cell > 0) {
        CourseCellState *cm = &stcoli_cell_states[cell];
        mathutil_mtxA_from_mtx(cm->matrix);
        if (end) {
            mathutil_mtxA_rigid_inv_tf_point(end, end);
        }
        if (dir) {
            mathutil_mtxA_rigid_inv_tf_vec(dir, dir);
        }
        if (start) {
            mathutil_mtxA_from_mtx(cm->previous_matrix);
            mathutil_mtxA_rigid_inv_tf_point(start, start);
        }
    }
}

/* The inverse of coli_world_to_object. */
static inline void coli_object_to_world(s32 cell, Vec3 *end, Vec3 *dir, Vec3 *start) {
    if (cell > 0) {
        CourseCellState *cm = &stcoli_cell_states[cell];
        mathutil_mtxA_from_mtx(cm->matrix);
        if (end) {
            mathutil_mtxA_tf_point(end, end);
        }
        if (dir) {
            mathutil_mtxA_tf_vec(dir, dir);
        }
        if (start) {
            mathutil_mtxA_from_mtx(cm->previous_matrix);
            mathutil_mtxA_tf_point(start, start);
        }
    }
}

static inline void hit_reset(ColiContact *h) {
    h->flags = 0;
    h->t = -1.0f;
}

static inline s32 ray_poly(Vec3 *pos, Vec3 *dir, CoursePoly *poly, s32 count, f32 *outT) {
    Vec3 hit;
    f32 dist;
    f32 denom;
    f32 px, py, pz;
    f32 nx, ny, nz;
    f32 dx, dy, dz;
    f32 t;
    Vec3 *v;
    Vec3 *n;
    s32 i;

    nx = poly->normal.x;
    ny = poly->normal.y;
    nz = poly->normal.z;
    dx = dir->x;
    dy = dir->y;
    dz = dir->z;
    denom = coli_dot(nx, ny, nz, dx, dy, dz);
    if (denom > 0.0f) {
        return 0;
    }
    px = pos->x;
    py = pos->y;
    pz = pos->z;
    dist = coli_dot(nx, ny, nz, px, py, pz);
    t = (poly->distance + dist) / denom;
    if (t < 0.0f || 1.0f < t || float_is_nonfinite(t)) {
        return 0;
    }
    psvec_scale_add(pos, dir, -t, &hit);
    v = poly->vertices;
    n = v + count;
    for (i = 0; i < count; i++, v++, n++) {
        psvec_sub_vec3(&hit, v, &game_scene_work->scratchVec);
        if (mathutil_vec_dot_prod(&game_scene_work->scratchVec, n) < 0.0f) {
            return 0;
        }
    }
    *pos = hit;
    *outT = 1.0f - t;
    return 1;
}

static inline s32 coli_set_object_matrix(CourseObject *obj) {
    s32 scaled;

    scaled = 1.0f != obj->scale.x || 1.0f != obj->scale.y || 1.0f != obj->scale.z;
    if (obj->matrix) {
        mathutil_mtxA_from_mtx(obj->matrix);
    } else {
        mathutil_mtxA_from_translate(&obj->pos);
        if (obj->rot_z != 0) {
            mathutil_mtxA_rotate_z(obj->rot_z);
        }
        if (obj->rot_y != 0) {
            mathutil_mtxA_rotate_y(obj->rot_y);
        }
        if (obj->rot_x != 0) {
            mathutil_mtxA_rotate_x(obj->rot_x);
        }
        if (scaled) {
            mathutil_mtxA_scale(&obj->scale);
        }
    }
    return scaled;
}

static inline s32 coli_set_object_motion_matrix(CourseObject *obj, CourseObjectMotion *xf) {
    s32 scaled;

    scaled = 1.0f != xf->scale.x || 1.0f != xf->scale.y || 1.0f != xf->scale.z;
    if (obj->matrix) {
        mathutil_mtxA_from_mtx(obj->matrix);
    } else {
        mathutil_mtxA_from_translate(&xf->pos);
        if (xf->rot_z != 0) {
            mathutil_mtxA_rotate_z(xf->rot_z);
        }
        if (xf->rot_y != 0) {
            mathutil_mtxA_rotate_y(xf->rot_y);
        }
        if (xf->rot_x != 0) {
            mathutil_mtxA_rotate_x(xf->rot_x);
        }
        if (scaled) {
            mathutil_mtxA_scale(&xf->scale);
        }
    }
    return scaled;
}

s32 coli_sweep_course(Vec3 *end, Vec3 *start, f32 *outT, Vec3 *outNrm, u32 flags, s32 *sects, s32 branch_record_count, TrackQuery *ctx, CurveCache *curve_cache, CarBody *racer) {
    Vec3 end_local;
    Vec3 start_local;
    Vec3 end_copy;
    Vec3 end_saved;
    Vec3 move;
    Vec3 end_object_saved;
    Vec3 object_move;
    f32 t;
    f32 quad_t;
    f32 triangle_t;
    u32 view_mask;
    ColiContact *best_hit;
    s32 idx;
    CourseCell *cell;
    s32 i;
    s32 shape;
    s32 best;
    Vec3 *hitPos;
    Vec3 *hitNrm;
    s32 bit;
    s32 corner_num;
    s16 ***lists;
    s16 *poly_index;
    CoursePoly *poly;
    s32 slot;
    CourseObject *obj;
    CourseObjectMotion *motion;
    CourseMesh *model;
    s32 scaled;
    s32 j;
    CourseTriangle *triangle;
    CourseQuad *quad;
    f32 largest_scale;
    f32 radius;
    f32 scale;
    ColiContact *hit;

    best_hit = &game_scene_work->coli.hits[4];
    hitPos = &best_hit->point;
    hitNrm = &best_hit->normal;
    best = -1;
    view_mask = background_get_view_count_mask();
    game_scene_work->coli.node_flags = 0;
    game_scene_work->coli.branch_record_count = 0;
    game_scene_work->coli.num_volumes = 0;
    game_scene_work->coli.surface_flags = 0;
    game_scene_work->coli.probes[0].m_search = 0;
    game_scene_work->coli.num_contacts = 0;
    hit_reset(&game_scene_work->coli.hits[0]);
    hit_reset(&game_scene_work->coli.hits[1]);
    hit_reset(&game_scene_work->coli.hits[2]);
    hit_reset(&game_scene_work->coli.hits[3]);
    hit_reset(&game_scene_work->coli.hits[4]);
    if (racer) {
        game_scene_work->coli.radius = racer->bound_radius;
        game_scene_work->coli.half_width = racer->half_width;
    } else {
        game_scene_work->coli.radius = 2.0f;
        game_scene_work->coli.half_width = 0.0f;
        game_scene_work->coli.ctx = 0;
    }
    best_hit->t = 10.0f;
    end_copy = *end;
    cell = stcoli_data->cells;
    if (flags & (COLI_ROAD | COLI_WALLS)) {
        coli_sweep_road(end, start, flags, sects, branch_record_count, ctx, curve_cache);
    }
    if ((flags & COLI_START_ON_ROAD_SIDE) && stage_get_course_id() == COURSE_CYLINDER_KNOT) {
        flags &= ~COLI_WALLS;
    }
    if (flags & (COLI_ROAD | COLI_WALLS | COLI_OUT_OF_COURSE | COLI_CRASH | COLI_CRASH_IN_VIEW)) {
        for (i = 0; i < stcoli_data->cell_count; i++, cell++) {
            end_local = end_copy;
            start_local = *start;
            if (i != 0) {
                coli_world_to_object(i, &end_local, NULL, &start_local);
            }
            idx = cell_index(cell, start_local.x, start_local.z);
            if (idx >= 0) {
                for (shape = 0; shape < 2; shape++) {
                    if (shape == 0) {
                        lists = cell->quad_grids;
                        corner_num = 4;
                    } else {
                        corner_num = 3;
                        lists = cell->triangle_grids;
                    }
                    if (lists && best < 0) {
                        end_saved = end_local;
                        psvec_sub_vec3(&end_local, &start_local, &move);
                        for (bit = 0; bit < 11; bit++) {
                            if (flags & (1 << bit)) {
                                slot = bit;
                                if (bit == 10) {
                                    if (view_mask == 2) {
                                        slot = bit + 1;
                                    } else if (view_mask == 4) {
                                        slot = bit + 2;
                                    } else if (view_mask == 8) {
                                        slot = bit + 3;
                                    }
                                }
                                poly_index = lists[slot][idx];
                                if (poly_index) {
                                    for (; *poly_index >= 0; poly_index++) {
                                        if (corner_num == 4) {
                                            poly = (CoursePoly *)&cell->quads[*poly_index];
                                        } else {
                                            poly = (CoursePoly *)&cell->triangles[*poly_index];
                                        }
                                        if ((1 << bit) & 0x700) {
                                            if (!coli_sweep_sphere_poly(&end_local, &start_local, &move, &t, poly, corner_num, flags, game_scene_work->coli.radius)) {
                                                continue;
                                            }
                                        } else if (!ray_poly(&end_local, &move, poly, corner_num, &t)) {
                                            continue;
                                        }
                                        {
                                            if (t <= best_hit->t) {
                                                *hitPos = end_local;
                                                if (corner_num == 4) {
                                                    *hitNrm = poly->normal;
                                                } else {
                                                    *hitNrm = poly->normal;
                                                }
                                                best_hit->t = t;
                                                best = i;
                                                best_hit->flags = 1 << bit;
                                                end_local = end_saved;
                                            }
                                        }
                                    }
                                    if (best >= 0) {
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if ((flags & (COLI_AIR_OBJECTS | COLI_OBJECTS)) && (stage_get_course_id() != COURSE_INTERSECTION || (*sects > 0x7E && *sects < 0x8F))) {
        i = stcoli_data->first_solid_object;
        obj = stcoli_data->objects + i;
        for (; i < stcoli_data->object_count; i++, obj++) {
            model = obj->models->mesh;
            if (!model) {
                break;
            }
            if (!(obj->flags & view_mask)) {
                continue;
            }
            if (!(model->flags & flags & (COLI_AIR_OBJECTS | COLI_OBJECTS))) {
                continue;
            }
            motion = obj->motion;
            scaled = coli_set_object_matrix(obj);
            mathutil_mtxA_tf_point(&model->center, &end_local);
            if (scaled) {
                largest_scale = MAX(obj->scale.x, obj->scale.y);
                largest_scale = MAX(obj->scale.z, largest_scale);
                if (mathutil_vec_distance_sq(&end_local, &end_copy) > (model->radius * largest_scale) * (model->radius * largest_scale)) {
                    continue;
                }
                largest_scale = MIN(obj->scale.x, obj->scale.y);
                largest_scale = MIN(obj->scale.z, largest_scale);
                radius = game_scene_work->coli.radius / largest_scale;
                mathutil_mtxA_push();
                mathutil_mtxA_invert();
                mathutil_mtxA_tf_point(&end_copy, &end_local);
                mathutil_mtxA_pop();
            } else {
                Vec3 *end_world = &end_copy;
                Vec3 *end_object = &end_local;
                if (mathutil_vec_distance_sq(&end_local, &end_copy) > model->radius * model->radius) {
                    continue;
                }
                radius = game_scene_work->coli.radius;
                mathutil_mtxA_rigid_inv_tf_point(end_world, end_object);
            }
            mathutil_mtxA_push();
            scaled = coli_set_object_motion_matrix(obj, motion);
            if (scaled) {
                mathutil_mtxA_invert();
                mathutil_mtxA_tf_point(start, &start_local);
            } else {
                mathutil_mtxA_rigid_inv_tf_point(start, &start_local);
            }
            mathutil_mtxA_pop();
            psvec_sub_vec3(&end_local, &start_local, &object_move);
            end_object_saved = end_local;
            quad = model->quads;
            for (j = 0; j < model->quad_count; j++, quad++) {
                if (coli_sweep_sphere_poly(&end_local, &start_local, &object_move, &quad_t, (CoursePoly *)quad, 4, flags, radius) && quad_t <= best_hit->t) {
                    mathutil_mtxA_tf_point(&end_local, hitPos);
                    mathutil_mtxA_tf_vec(&quad->normal, hitNrm);
                    best = 0;
                    best_hit->t = quad_t;
                    best_hit->flags = model->flags & COLI_ALL_OBJECTS;
                    end_local = end_object_saved;
                }
            }
            triangle = model->triangles;
            for (j = 0; j < model->triangle_count; j++, triangle++) {
                if (coli_sweep_sphere_poly(&end_local, &start_local, &object_move, &triangle_t, (CoursePoly *)triangle, 3, flags, radius) && triangle_t <= best_hit->t) {
                    mathutil_mtxA_tf_point(&end_local, hitPos);
                    mathutil_mtxA_tf_vec(&triangle->normal, hitNrm);
                    best = 0;
                    best_hit->t = triangle_t;
                    best_hit->flags = model->flags & COLI_ALL_OBJECTS;
                    end_local = end_object_saved;
                }
            }
        }
    }
    if (best > 0) {
        coli_object_to_world(best, hitPos, hitNrm, NULL);
    }
    if (best_hit->flags) {
        psvec_sub_vec3(&end_copy, hitPos, &game_scene_work->scratchVec);
        scale = mathutil_vec_cos_between_unchecked(&game_scene_work->scratchVec, hitNrm);
        if (!float_is_nonfinite(scale)) {
            psvec_scale(&game_scene_work->scratchVec, scale, &game_scene_work->scratchVec);
        }
        if (best_hit->flags & (COLI_ALL_OBJECTS | COLI_WALLS)) {
            scale = vec3_len(&game_scene_work->scratchVec) + 0.5f;
        } else {
            scale = vec3_len(&game_scene_work->scratchVec);
        }
        psvec_scale(hitNrm, scale, &game_scene_work->coli.hits[4].correction);
    }
    if (game_scene_work->coli.hits[3].flags || game_scene_work->coli.hits[4].flags || game_scene_work->coli.hits[0].flags) {
        SceneWork *scene = game_scene_work;
        if (!scene->coli.hits[3].flags) {
            hit = &scene->coli.hits[4];
        } else if (!scene->coli.hits[4].flags) {
            hit = &scene->coli.hits[3];
        } else if (scene->coli.hits[3].t < scene->coli.hits[4].t) {
            hit = &scene->coli.hits[3];
            scene->coli.hits[4].flags = 0;
        } else {
            hit = &scene->coli.hits[4];
        }
        *end = hit->point;
        *outNrm = hit->normal;
        *outT = hit->t;
        return 1;
    }
    return 0;
}
/* fzgx:end coli_sweep_course */

/* fzgx:begin coli_touch_surfaces */

s32 coli_touch_surfaces(Vec3 *end_pos, Vec3 *start_pos, s32 mask, s32 sect) {
    Vec3 end_local;
    Vec3 start_local;
    Vec3 pos;
    Vec3 save;
    Vec3 save2;
    Vec3 delta;
    s32 idx;
    s32 i;
    CourseCell *cell;
    s32 result;
    s32 k;
    s32 bit;
    s32 corner_num;
    s16 ***lists;
    s16 *poly_index;
    CoursePoly *poly;
    u32 vis;
    CourseObject *obj;
    CourseMesh *model;
    CourseObjectMotion *motion;
    s32 scaled;
    f32 largest_scale;
    Vec3 *dst;
    Vec3 *src;
    s32 j;
    CourseTriangle *triangle;
    CourseQuad *quad;
    s32 start;

    result = 0;
    /* Retail keeps this bounds check although its result is unused. */
    if (stcoli_data->segment_count != 0 && sect >= 0 && sect < stcoli_data->segment_count) {
        start = sect;
    }
    pos = *end_pos;
    /* REVIEW NOTE: inferred (owner accepted 2026-12-14): an initial value of the scale that is never read; m is set
     * again in the object loop before each use.
     * Inferred from: retail's entry block was scheduled with the load of a float constant in it that register
     * colouring deleted afterwards. The load took a place in the first schedule, so the stcoli_data reload lands
     * after the pos stores (retail stores pos.x from r4 before reusing r4 for the reload; without the load ours
     * takes r5, 10 rows). No pragma is needed for the unread value to be compiled: cell_index inlines the floor
     * kernel, and MWCC does no source-level optimization at all in a function that contains an mtfsf or mtfsb
     * instruction, so every unread assignment of this function reaches the back end (the unused bounds check above
     * is the same case).
     * Measured: only the load of a float constant does this (0.0f does not, nor does any integer or pointer local
     * set to 0), placed between the bounds check and the cell loop (before the bounds check: 239 rows). 1.0f and
     * 2.5f both fit the bytes; m is the only float scalar of the function and 1.0f the usual neutral scale, so
     * 1.0f is written here. See docs/MWCC_IDIOMS.md, "No source-level optimization in a function that contains
     * mtfsf". */
    largest_scale = 1.0f;
    cell = stcoli_data->cells;
    for (i = 0; i < stcoli_data->cell_count; i++, cell++) {
        end_local = pos;
        start_local = *start_pos;
        if (i != 0) {
            coli_world_to_object(i, &end_local, NULL, &start_local);
        }
        idx = cell_index(cell, start_local.x, start_local.z);
        if (idx >= 0) {
            for (k = 0; k < 2; k++) {
                if (k == 0) {
                    lists = cell->quad_grids;
                    corner_num = 4;
                } else {
                    corner_num = 3;
                    lists = cell->triangle_grids;
                }
                if (lists) {
                    save = end_local;
                    for (bit = 0; bit < 11; bit++) {
                        if (mask & (1 << bit)) {
                            poly_index = lists[bit][idx];
                            if (poly_index) {
                                for (; *poly_index >= 0; poly_index++) {
                                    if (corner_num == 4) {
                                        poly = (CoursePoly *)&cell->quads[*poly_index];
                                    } else {
                                        poly = (CoursePoly *)&cell->triangles[*poly_index];
                                    }
                                    if (coli_path_touches_poly(&end_local, &start_local, poly, corner_num, 2.5f)) {
                                        result |= 1 << bit;
                                        end_local = save;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    if (mask & (COLI_LAVA | COLI_MINES)) {
        vis = background_get_view_count_mask();
        i = stcoli_data->first_trigger_object;
        obj = stcoli_data->objects + i;
        for (; i < stcoli_data->object_count; i++, obj++) {
            model = obj->models->mesh;
            if (!model) {
                break;
            }
            if (!(model->flags & COLI_MINES)) {
                break;
            }
            if (!(obj->flags & vis)) {
                continue;
            }
            if (!(obj->anim_flags & current_background.difficulty_mask)) {
                continue;
            }
            if (obj->flags & OBJECT_MINE_SPENT) {
                if (!(mask & COLI_LAVA)) {
                    continue;
                }
            } else if (!(mask & COLI_MINES)) {
                continue;
            }
            motion = obj->motion;
            scaled = coli_set_object_matrix(obj);
            mathutil_mtxA_tf_point(&model->center, &end_local);
            if (scaled) {
                largest_scale = MAX(obj->scale.x, obj->scale.y);
                largest_scale = MAX(obj->scale.z, largest_scale);
                if (mathutil_vec_distance_sq(&end_local, &pos) > (model->radius * largest_scale) * (model->radius * largest_scale)) {
                    continue;
                }
                mathutil_mtxA_push();
                mathutil_mtxA_invert();
                mathutil_mtxA_tf_point(&pos, &end_local);
                mathutil_mtxA_pop();
            } else {
                src = &pos;
                dst = &end_local;
                if (mathutil_vec_distance_sq(dst, src) > model->radius * model->radius) {
                    continue;
                }
                mathutil_mtxA_rigid_inv_tf_point(src, dst);
            }
            mathutil_mtxA_push();
            scaled = coli_set_object_motion_matrix(obj, motion);
            if (scaled) {
                mathutil_mtxA_invert();
                mathutil_mtxA_tf_point(start_pos, &start_local);
            } else {
                mathutil_mtxA_rigid_inv_tf_point(start_pos, &start_local);
            }
            mathutil_mtxA_pop();
            save2 = end_local;
            psvec_sub_vec3(&end_local, &start_local, &delta);
            quad = model->quads;
            for (j = 0; j < model->quad_count; j++, quad++) {
                if (coli_path_touches_poly(&end_local, &start_local, (CoursePoly *)quad, 4, 2.5f)) {
                    if (obj->flags & OBJECT_MINE_SPENT) {
                        result |= COLI_LAVA;
                    } else {
                        result |= COLI_MINES;
                        *end_pos = obj->pos;
                        obj->flags |= OBJECT_MINE_HIT;
                    }
                    end_local = save2;
                }
            }
            triangle = model->triangles;
            for (j = 0; j < model->triangle_count; j++, triangle++) {
                if (coli_path_touches_poly(&end_local, &start_local, (CoursePoly *)triangle, 3, 2.5f)) {
                    if (obj->flags & OBJECT_MINE_SPENT) {
                        result |= COLI_LAVA;
                    } else {
                        result |= COLI_MINES;
                        *end_pos = obj->pos;
                        obj->flags |= OBJECT_MINE_HIT;
                    }
                    end_local = save2;
                }
            }
        }
    }
    return result;
}
/* fzgx:end coli_touch_surfaces */

/* fzgx:begin coli_walk_to_sect */

s32 coli_walk_to_sect(Vec3 *pos, f32 *ratio, s32 next_sect, s32 *branch, s32 strict) {
    f32 margin;
    f32 min_dist;
    f32 start_dist;
    f32 end_dist;
    register f32 z;
    register f32 bz;
    register f32 az;
    register f32 ay;
    register f32 y;
    register f32 by;
    register f32 ax;
    register f32 x;
    register f32 bx;
    register f32 end_dot;
    register f32 start_dot;
    s32 result;
    s32 is_open;
    s32 step;
    s32 count;
    s32 wanted_branch;
    s32 max_steps;
    s32 first_count;
    CourseSegment *segments;
    CourseCheckpoint *checkpoint;
    s32 sect;
    s32 branch_index;
    s32 after_start;
    s32 before_end;

    if (stage_get_course_id() == COURSE_LATERAL_SHIFT) {
        margin = 1.7f;
    } else {
        margin = 0.001f;
    }
    *ratio = 0.0f;
    count = stcoli_data->segment_count;
    segments = stcoli_data->segments;
    if (next_sect < 0 || count <= next_sect) {
        next_sect = 0;
    }
    result = -1;
    wanted_branch = *branch;
    is_open = stcoli_data->is_open;
    if (wanted_branch == 0) {
        wanted_branch = 1;
    }
    max_steps = 10;
    if (count < 10) {
        max_steps = count;
    }
    min_dist = -margin;
    first_count = segments[next_sect].checkpoint_count;
    for (step = 0; step < max_steps; step++) {
        sect = (next_sect + count) % count;
        if (strict != 0 && first_count != segments[sect].checkpoint_count) {
            break;
        }
        if (wanted_branch != 0 && segments[sect].checkpoint_count <= wanted_branch) {
            branch_index = segments[sect].checkpoint_count - 1;
        } else {
            branch_index = wanted_branch;
        }
        checkpoint = &segments[sect].checkpoints[branch_index];
        x = pos->x;
        y = pos->y;
        z = pos->z;
        ax = checkpoint->start_normal.x;
        ay = checkpoint->start_normal.y;
        az = checkpoint->start_normal.z;
        bx = checkpoint->end_normal.x;
        by = checkpoint->end_normal.y;
        bz = checkpoint->end_normal.z;
        MATHUTIL_DOT_3(start_dot, x, y, z, ax, ay, az);
        MATHUTIL_DOT_3(end_dot, x, y, z, bx, by, bz);
        start_dist = checkpoint->start_distance + start_dot;
        end_dist = checkpoint->end_distance + end_dot;
        if (sect == 0) {
            before_end = min_dist <= end_dist;
            after_start = z < 0.0f;
            if (is_open != 0) {
                after_start = 1;
            }
        } else if (sect == count - 1) {
            before_end = z >= 0.0f;
            after_start = min_dist <= start_dist;
            if (is_open != 0 && stage_get_course_id() != COURSE_STORY_5) {
                before_end = 1;
            }
        } else {
            before_end = min_dist <= end_dist;
            after_start = min_dist <= start_dist;
        }
        if (before_end == 0) {
            if (strict != 0 && checkpoint->joins_next == 0) {
                break;
            }
            next_sect++;
        } else if (after_start == 0) {
            if (strict != 0 && checkpoint->joins_previous == 0) {
                break;
            }
            next_sect--;
        } else {
            *branch = branch_index;
            result = sect;
            *ratio = start_dist / (start_dist + end_dist);
            break;
        }
    }
    return result;
}

/* fzgx:end coli_walk_to_sect */

/* fzgx:begin coli_get_sect_ratio */
/* Where the point lies between the sect's two boundary planes, 0 to 1. The first and last sects test the
 * sign of z in place of one plane; each case loads its own components (_s first, _e last, _m middle). */

f32 coli_get_sect_ratio(Vec3 *pos, s32 idx, s32 branch) {
    f32 thresh;
    s32 count;
    CourseCheckpoint *checkpoint;
    CourseSegment *seg;
    register f32 n2z_s;
    register f32 n2y_s;
    register f32 z_s;
    register f32 y_s;
    register f32 x_s;
    register f32 dot2_s;
    register f32 n2x_s;
    register f32 n1z_s;
    register f32 n1y_s;
    register f32 dot1_s;
    register f32 n1x_s;
    register f32 n1z_e;
    register f32 n1y_e;
    register f32 z_e;
    register f32 y_e;
    register f32 x_e;
    register f32 dot1_e;
    register f32 n1x_e;
    register f32 n2z_e;
    register f32 n2y_e;
    register f32 dot2_e;
    register f32 n2x_e;
    register f32 n2z_m;
    register f32 n2y_m;
    register f32 z_m;
    register f32 y_m;
    register f32 x_m;
    register f32 dot2_m;
    register f32 n2x_m;
    f32 negThresh;
    register f32 n1z_m;
    register f32 n1y_m;
    register f32 dot1_m;
    register f32 n1x_m;
    f32 a;
    f32 b;

    if (stage_get_course_id() == COURSE_LATERAL_SHIFT) {
        thresh = 1.7f;
    } else {
        thresh = 0.001f;
    }
    count = stcoli_data->segment_count;
    if (idx < 0 || count <= idx) {
        idx = 0;
    }
    seg = stcoli_data->segments;
    checkpoint = seg[idx].checkpoints + branch;

    if (idx == 0) {
        if (!(pos->z < 0.0f)) {
            return 0.0f;
        }
        x_s = pos->x;
        y_s = pos->y;
        z_s = pos->z;
        n2x_s = checkpoint->end_normal.x;
        n2y_s = checkpoint->end_normal.y;
        n2z_s = checkpoint->end_normal.z;
        MATHUTIL_DOT_3(dot2_s, x_s, y_s, z_s, n2x_s, n2y_s, n2z_s);
        b = checkpoint->end_distance + dot2_s;
        if (!(-thresh <= b)) {
            return 1.0f;
        }
        n1x_s = checkpoint->start_normal.x;
        n1y_s = checkpoint->start_normal.y;
        n1z_s = checkpoint->start_normal.z;
        MATHUTIL_DOT_3(dot1_s, x_s, y_s, z_s, n1x_s, n1y_s, n1z_s);
        a = checkpoint->start_distance + dot1_s;
    } else if (idx == count - 1) {
        if (!(pos->z >= 0.0f)) {
            return 1.0f;
        }
        x_e = pos->x;
        y_e = pos->y;
        z_e = pos->z;
        n1x_e = checkpoint->start_normal.x;
        n1y_e = checkpoint->start_normal.y;
        n1z_e = checkpoint->start_normal.z;
        MATHUTIL_DOT_3(dot1_e, x_e, y_e, z_e, n1x_e, n1y_e, n1z_e);
        a = checkpoint->start_distance + dot1_e;
        if (!(-thresh <= a)) {
            return 0.0f;
        }
        n2x_e = checkpoint->end_normal.x;
        n2y_e = checkpoint->end_normal.y;
        n2z_e = checkpoint->end_normal.z;
        MATHUTIL_DOT_3(dot2_e, x_e, y_e, z_e, n2x_e, n2y_e, n2z_e);
        b = checkpoint->end_distance + dot2_e;
    } else {
        x_m = pos->x;
        y_m = pos->y;
        z_m = pos->z;
        negThresh = -thresh;
        n2x_m = checkpoint->end_normal.x;
        n2y_m = checkpoint->end_normal.y;
        n2z_m = checkpoint->end_normal.z;
        MATHUTIL_DOT_3(dot2_m, x_m, y_m, z_m, n2x_m, n2y_m, n2z_m);
        b = checkpoint->end_distance + dot2_m;
        if (!(negThresh <= b)) {
            return 1.0f;
        }
        n1x_m = checkpoint->start_normal.x;
        n1y_m = checkpoint->start_normal.y;
        n1z_m = checkpoint->start_normal.z;
        MATHUTIL_DOT_3(dot1_m, x_m, y_m, z_m, n1x_m, n1y_m, n1z_m);
        a = checkpoint->start_distance + dot1_m;
        if (!(negThresh <= a)) {
            return 0.0f;
        }
    }
    return a / (a + b);
}

/* fzgx:end coli_get_sect_ratio */

/* fzgx:begin coli_sweep_road */

/* FILE-SCOPE */
/* MWCC intrinsic __rlwnm: no C form emits retail's rlwnm (measured; owner 2026-12-04). A macro like
 * coli_b.c's BIT: a constant bit folds in the front end, as coli_sweep_road's BIT_TEST_MSB(v1, 0) needs; as an
 * inline function the folded amount is created after inlining and takes r0 (7 words). */

static inline void coli_dispatch(Vec3 *end, Vec3 *start, u32 flags, CourseTrackNode *obj, Vec3 *vector, TrackQuery *ctx, CurveCache *curve_cache, s32 index, f32 t) {
    vector->x = 1.0f;
    vector->y = 1.0f;
    vector->z = 1.0f;
    coli_test_funcs[PPC_CNTLZW(obj->flags & (ROAD_MARK_LAVA | ROAD_MARK_DIRT | ROAD_MARK_ICE | ROAD_MARK_PIT | ROAD_MODULATED | ROAD_CAPSULE | ROAD_OPEN_CYLINDER | ROAD_CYLINDER | ROAD_FLAT))](end, start, flags, obj, vector, ctx, curve_cache, index, t);
}

static inline s32 coli_selective(u32 flags) {
    s32 enabled = 0;
    if (flags & (COLI_KEEP_FRAMES | COLI_ROADSIDE)) {
        if (flags & COLI_BRANCH_FLAGS) enabled = 1;
    }
    return enabled;
}

static inline void coli_skip(TrackQuery *ctx) {
    f32 width = 1.0f;
    ctx->cur->segments[ctx->cur->count] = 0;
    ctx->cur->widths[ctx->cur->count] = width;
    ctx->cur->masks[ctx->cur->count] = 0;
    ctx->cur->ids[ctx->cur->count] = -1;
    if (ctx->cur->count < 3) ctx->cur->count++;
}

u32 coli_sweep_road(Vec3 *end, Vec3 *start, u32 flags, s32 *sects, u32 branch_record_count, TrackQuery *ctx, CurveCache *curve_cache) {
    s32 use_branch_bits;
    s32 i;
    s32 last;
    s32 first;
    s32 missed = 0;
    s32 index;
    Vec3 *point;
    CourseTrackNode *obj;
    s32 *list = sects;
    f32 ratio;
    f32 t;
    s32 item;
    f32 tmpRatio;
    s32 tmpItem;
    f32 vector[3];
    Vec3 mid;
    s32 branch;
    CourseSegment *entry;
    CourseCheckpoint *range;
    ColiContact *best;
    ColiContact *rec;
    s32 result;
    if (ctx != 0) {
        ctx->cur->count = 0;
        ctx->cur->flags = 0;
        ctx->cur->any = 0;
    }
    if (curve_cache != 0) curve_cache->count = 0;
    use_branch_bits = coli_selective(flags);
    if (use_branch_bits != 0) {
        u32 bit = BIT_TEST_MSB(flags, 0) != 0;
        flags |= 0x80000000U >> bit;
    }
    if ((s32)branch_record_count > 1) {
        last = branch_record_count - 1;
        first = 1;
        game_scene_work->coli.branch_count = last;
    } else {
        first = 0;
        last = 0;
        game_scene_work->coli.branch_count = 1;
    }
    for (i = first; i <= last; i++) {
        item = i;
        index = list[i];
        if (use_branch_bits && !BIT_TEST_MSB(flags, i)) index = -1;
        if (index < 0) {
            if (ctx) coli_skip(ctx);
            missed++;
            continue;
        }
        if (flags & COLI_SECT_OF_MIDDLE) {
            mathutil_vec_lerp(end, start, &mid, 0.5f);
            point = &mid;
        } else if (flags & COLI_SECT_OF_START) {
            point = start;
        } else {
            point = end;
        }
        if (flags & COLI_SECT_GIVEN) {
            tmpItem = item;
            result = coli_walk_to_sect(point, &tmpRatio, index, &tmpItem, 1);
            if (result < 0) {
                ratio = coli_get_sect_ratio(point, index, item);
            } else {
                index = result;
                ratio = tmpRatio;
                item = tmpItem;
            }
        } else {
            index = coli_walk_to_sect(point, &ratio, index, &item, 0);
        }
        if (index < 0) {
            if (ctx) coli_skip(ctx);
            missed++;
            continue;
        }
        branch = item;
        entry = &stcoli_data->segments[index];
        range = entry->checkpoints;
        obj = entry->track;
        t = range->curve_start + (ratio * (range->curve_end - range->curve_start));
        if (branch != 0 && obj->branch != 0 && obj->branch != branch) continue;
        if (obj->flags & ROAD_NO_COLLISION) continue;
        game_scene_work->coli.branch = branch;
        game_scene_work->coli.sect = index;
        game_scene_work->coli.ratio = ratio;
        result = 0;
        if (range[item].joins_previous && range[item].joins_next) result = 1;
        game_scene_work->coli.match_any_branch = result;
        if (ctx && game_scene_work->coli.branch_count == ctx->prev->count) {
            if (stage_get_course_id() == COURSE_TRIDENT) {
                if ((index >= 2 && index <= 0x1c) ||
                    (index >= 0x1f && index <= 0x33) ||
                    (index >= 0x3a && index <= 0xa3) ||
                    (index >= 0xa7 && index <= 0xb7)) {
                    game_scene_work->coli.match_any_branch = 0;
                }
            } else if (stage_get_course_id() != COURSE_LOOP_CROSS) {
                game_scene_work->coli.match_any_branch = 0;
            }
        }
        mathutil_mtxA_from_identity();
        {
            Vec3 * output;
            output = (Vec3 *)vector;
            coli_dispatch(end, start, flags, obj, output, ctx, curve_cache, index, t);
        }
        coli_test_child_nodes(end, start, flags, obj, (void *)(vector), item, ctx, curve_cache, t, index);
        game_scene_work->coli.branch_record_count++;
    }
    game_scene_work->coli.branch_record_count += missed;
    if (ctx) {
        if (ctx->cur->any) {
            for (i = 0; i < ctx->cur->count; i++) {
                if (ctx->cur->masks[i] & (ROAD_FLAT | ROAD_MODULATED)) ctx->cur->masks[i] |= SIDE_ROAD;
            }
        }
        for (i = 0; i < ctx->cur->count; i++) {
            if (ctx->cur->masks[i] & COLI_BRANCHES) ctx->cur->flags |= ctx->cur->masks[i];
        }
        if (use_branch_bits && (ctx->cur->flags & COLI_BRANCHES) != COLI_BRANCHES) {
            return coli_sweep_road(end, start, flags & ~COLI_BRANCH_FLAGS, sects, branch_record_count, ctx, curve_cache);
        }
    }
    best = 0;
    rec = game_scene_work->coli.contacts;
    for (i = 0; i < game_scene_work->coli.num_contacts; i++, rec++) {
        if (rec->flags && (!best || rec->t < best->t)) best = rec;
    }
    if (best) {
        game_scene_work->coli.hits[2] = *best;
        if (ctx) {
            rec = game_scene_work->coli.contacts;
            for (i = 0; i < game_scene_work->coli.num_contacts; i++, rec++) {
                if (rec->flags && rec != best) {
                    ctx->cur->masks[game_scene_work->coli.contact_ids[i]] &= 0xFFFFFFF;
                }
            }
        }
    }
    result = 0;
    if ((flags & (COLI_ROAD | COLI_WALLS)) == (COLI_ROAD | COLI_WALLS)) {
        if (game_scene_work->coli.hits[1].flags || game_scene_work->coli.hits[2].flags) {
            rec = &game_scene_work->coli.hits[1];
            i = 0;
            if (!rec->flags) {
                i = 1;
                rec++;
                if (!rec->flags) {
                    i = 2;
                    rec++;
                }
            }
            best = rec;
            for (; i < 2; i++, rec++) {
                if (rec->flags && rec->t < best->t) best = rec;
            }
            game_scene_work->coli.hits[3] = *best;
            result = 1;
        }
    } else if ((flags & COLI_ROAD) && game_scene_work->coli.hits[1].flags) {
        game_scene_work->coli.hits[3] = game_scene_work->coli.hits[1];
        result = 1;
    } else if ((flags & COLI_WALLS) && game_scene_work->coli.hits[2].flags) {
        game_scene_work->coli.hits[3] = game_scene_work->coli.hits[2];
        result = 1;
    }
    return result;
}
/* fzgx:end coli_sweep_road */

/* fzgx:begin coli_calc_road_frames */
void coli_calc_road_frames(f32 ratio, s32 index, CurveCache *curve_cache) {
    CourseSegment *table;
    CourseCheckpoint *rec;
    CourseTrackNode *node;
    f32 pos;
    f32 *p;
    Vec3 scale;
    s32 i;

    table = stcoli_data->segments;
    rec = table[index].checkpoints;
    node = table[index].track;
    pos = rec->curve_start + (ratio * (rec->curve_end - rec->curve_start));
    game_scene_work->coli.node_flags = 0;
    game_scene_work->coli.branch_record_count = 0;
    game_scene_work->coli.num_volumes = 0;
    game_scene_work->coli.surface_flags = 0;
    game_scene_work->coli.probes[0].m_search = 0;
    game_scene_work->coli.num_contacts = 0;
    for (i = 0; i < 5; i++) {
        ColiContact *contact = &game_scene_work->coli.hits[i];
        contact->flags = 0;
        contact->t = -1.0f;
    }
    game_scene_work->coli.radius = 2.0f;
    game_scene_work->coli.half_width = 0.0f;
    mathutil_mtxA_from_identity();
    /* filled through a pointer: retail computes &scale before the call's other arguments */
    p = &scale.x;
    for (i = 0; i < 3; i++) {
        p[i] = 1.0f;
    }
    game_scene_work->coli.branch = 1;
    coli_calc_node_frames(node, &scale, curve_cache, pos);
    game_scene_work->coli.branch_record_count++;
    game_scene_work->coli.branch_count = game_scene_work->coli.branch_record_count > 1 ? game_scene_work->coli.branch_record_count - 1 : game_scene_work->coli.branch_record_count;
}
/* fzgx:end coli_calc_road_frames */

/* fzgx:begin coli_find_nearest_branch */
s32 coli_find_nearest_branch(Vec3 *pos)
{
    ColiState *obj = &game_scene_work->coli;
    s32 best;
    f32 bd, d;
    s32 i;

    if (obj->branch_record_count <= 1) {
        best = 0;
    } else {
        bd = mathutil_vec_distance_sq(pos, &obj->probes[1].pos);
        best = 1;
        for (i = 2; i < obj->branch_record_count; i++) {
            d = mathutil_vec_distance_sq(pos, &obj->probes[i].pos);
            if (bd > d) {
                best = i;
                bd = d;
            }
        }
    }
    return best;
}
/* fzgx:end coli_find_nearest_branch */

/* fzgx:begin coli_is_sect_range_joined_within */
int coli_is_sect_range_joined_within(int a, int b, int count, f32 threshold) {
    int end;
    int span;
    int j;
    int found;
    int result;
    CourseSegment *first;
    CourseSegment *last;
    f32 delta;

    if (a == b) {
        return 1;
    }
    if (a > b) {
        int swap_index = a;
        a = b;
        b = swap_index;
    }

    span = b - a;
    {
        int diff = count - span;
        if (diff < span) {
            int swap_index = a;
            a = b;
            b = swap_index;
            span = diff;
        }
    }

    first = &stcoli_data->segments[a];
    last = &stcoli_data->segments[b];
    if (threshold > 0.0f) {
        delta = last->checkpoints->track_start - first->checkpoints->track_end;
        if (delta < 0.0f) {
            delta += *stcoli_data->length;
        }
        if (delta > threshold) {
            return 0;
        }
    }

    b = a + 1;
    end = count - 1;
    found = 0;
    for (j = 0; j < span; j++) {
        if (b > end) {
            b = 0;
        }
        if (!stcoli_data->segments[a].checkpoints->joins_next) {
            break;
        }
        a = b;
        found++;
        b++;
    }

    result = 0;
    if (span == 0 || found >= span) {
        result = 1;
    }
    return result;
}
/* fzgx:end coli_is_sect_range_joined_within */

/* fzgx:begin coli_is_sect_range_joined */
#if VERSION == VERSION_JPN
/* GFZJ01 has no 0x8b special case here: this slot is a thin wrapper over coli_is_sect_range_joined_within. */
int coli_is_sect_range_joined(int current, int next, int limit) {
    return coli_is_sect_range_joined_within(current, next, limit, 0.0f);
}
#else
int coli_is_sect_range_joined(int current, int next, int limit) {
    int end;
    int count;
    int span;
    int result;

    if (current == next) {
        return 1;
    }

    if (current > next) {
        int swap_index = current;
        current = next;
        next = swap_index;
    }

    span = next - current;
    {
        int diff = limit - span;
        if (diff < span) {
            current = next;
            span = diff;
        }
    }

    next = current + 1;
    count = 0;
    end = limit - 1;

    while (count < span) {
        if (next > end) {
            next = 0;
        }

        if (!stcoli_data->segments[current].checkpoints->joins_next) {
            break;
        }
        if (current == 0x8b && stage_get_course_id() == COURSE_SERIAL_GAPS) {
            break;
        }
        current = next;
        count++;
        next++;
    }

    result = 0;
    if (span == 0 || count >= span) {
        result = 1;
    }
    return result;
}
#endif
/* fzgx:end coli_is_sect_range_joined */

/* fzgx:begin coli_collect_node_flags */
void coli_collect_node_flags(CourseTrackNode *node, u32 *flags) {
    s32 i;
    CourseTrackNode *child;

    *flags |= node->flags;
    if (node->child_count > 0) {
        for (child = node->children, i = 0; i < node->child_count; i++, child++) {
            coli_collect_node_flags(child, flags);
        }
    }
}
/* fzgx:end coli_collect_node_flags */

/* fzgx:begin coli_is_sect_range_without_cylinder_change */
int coli_is_sect_range_without_cylinder_change(int a, int b, int sect_count) {
    int count;
    int i;
    int last_sect;
    CourseSegment *last;
    CourseSegment *entry;
    u32 last_flags;
    u32 entry_flags;
    int result;

    if (a == b) {
        return 1;
    }
    if (a > b) {
        int swap_index = a;
        a = b;
        b = swap_index;
    }
    count = b - a;
    i = sect_count - count;
    if (i < count) {
        a = b;
        count = i;
    }
    b = a + 1;
    last_sect = sect_count;
    last_sect -= 1;
    last = stcoli_data->segments + a;
    for (i = 0; i < count; i++, b++) {
        if (b > last_sect) {
            b = 0;
        }
        entry = stcoli_data->segments + b;
        entry_flags = 0;
        last_flags = 0;
        coli_collect_node_flags(last->track, &last_flags);
        coli_collect_node_flags(entry->track, &entry_flags);
        if ((last_flags & ROAD_CYLINDER) != 0 && (entry_flags & ROAD_OPEN_CYLINDER) != 0) {
            break;
        }
        if ((entry_flags & ROAD_CYLINDER) != 0 && (last_flags & ROAD_OPEN_CYLINDER) != 0) {
            break;
        }
        last = entry;
    }
    result = 0;
    if (count == 0 || i >= count) {
        result = 1;
    }
    return result;
}
/* fzgx:end coli_is_sect_range_without_cylinder_change */

/* fzgx:begin coli_is_branch_count_monotonic */
int coli_is_branch_count_monotonic(int first, int second, int count, int no_rise) {
    int steps;
    int span;
    int limit;
    int j;
    int swap_index;
    CourseSegment *current_entry;
    CourseSegment *candidate;
    int result;

    if (first == second) {
        return 1;
    }

    if (first > second) {
        swap_index = first;
        first = second;
        second = swap_index;
    }

    span = second - first;
    limit = count - span;
    if (limit < span) {
        first = second;
        span = limit;
    }

    current_entry = &stcoli_data->segments[first];
    steps = 0;
    second = first + 1;
    limit = count;
    limit -= 1;
    j = span;

    while (j > 0) {
        if (second > limit) {
            second = 0;
        }

        candidate = &stcoli_data->segments[second];
        if (no_rise) {
            if (current_entry->checkpoint_count < candidate->checkpoint_count) {
                break;
            }
        } else if (current_entry->checkpoint_count > candidate->checkpoint_count) {
            break;
        }

        current_entry = candidate;
        steps++;
        second++;
        j--;
    }

    result = 0;
    if (span == 0 || steps >= span) {
        result = 1;
    }
    return result;
}
/* fzgx:end coli_is_branch_count_monotonic */

/* fzgx:begin coli_is_sect_range_without_split */
// coli_is_sect_range_without_split: main_rel .text:0x000181CC size 0x24

// Wrapper function that passes first three arguments through and sets fourth to 1

int coli_is_sect_range_without_split(int a, int b, int c) {
    return coli_is_branch_count_monotonic(a, b, c, 1);
}
/* fzgx:end coli_is_sect_range_without_split */

/* fzgx:begin coli_is_sect_range_without_merge */
int coli_is_sect_range_without_merge(int a, int b, int c) {
    return coli_is_branch_count_monotonic(a, b, c, 0);
}
/* fzgx:end coli_is_sect_range_without_merge */

/* fzgx:begin coli_apply_node_curves */
void coli_apply_node_curves(CourseTrackNode *node, f32 *node_scale, CurveCache *curve_cache, f32 t) {
    CourseTrackCurves *curves = node->curves;
    s32 *slot;
    f32 offset_x;
    f32 offset_y;
    f32 offset_z;
    f32 curve_value;

    if (curve_cache != 0) {
        slot = curve_cache->cursors[curve_cache->count];
        if (curve_cache->nodes[curve_cache->count] != node) {
            mem_util_set(curve_cache->cursors[curve_cache->count], 0, sizeof(curve_cache->cursors[0]));
        }
        if (curves->keys[TRACK_POS_X] != NULL) {
            offset_x = bg_curve_eval_cursor(curves->counts[TRACK_POS_X], curves->keys[TRACK_POS_X], slot, t);
        } else {
            offset_x = node->pos.x;
        }
        if (curves->keys[TRACK_POS_Y] != NULL) {
            offset_y = bg_curve_eval_cursor(curves->counts[TRACK_POS_Y], curves->keys[TRACK_POS_Y], slot + 1, t);
        } else {
            offset_y = node->pos.y;
        }
        if (curves->keys[TRACK_POS_Z] != NULL) {
            offset_z = bg_curve_eval_cursor(curves->counts[TRACK_POS_Z], curves->keys[TRACK_POS_Z], slot + 2, t);
        } else {
            offset_z = node->pos.z;
        }
        if (0.0f != offset_x || 0.0f != offset_y || 0.0f != offset_z) {
            mathutil_mtxA_translate_xyz(node_scale[0] * offset_x, node_scale[1] * offset_y, node_scale[2] * offset_z);
        }
        if (curves->keys[TRACK_ROT_X] != NULL) {
            offset_x = bg_curve_eval_cursor(curves->counts[TRACK_ROT_X], curves->keys[TRACK_ROT_X], slot + 3, t);
        } else {
            offset_x = node->rot.x;
        }
        if (curves->keys[TRACK_ROT_Y] != NULL) {
            offset_y = bg_curve_eval_cursor(curves->counts[TRACK_ROT_Y], curves->keys[TRACK_ROT_Y], slot + 4, t);
        } else {
            offset_y = node->rot.y;
        }
        if (curves->keys[TRACK_ROT_Z] != NULL) {
            offset_z = bg_curve_eval_cursor(curves->counts[TRACK_ROT_Z], curves->keys[TRACK_ROT_Z], slot + 5, t);
        } else {
            offset_z = node->rot.z;
        }
        if (0.0f != offset_z) {
            if (((s32)(ANGLE_PER_DEGREE * offset_z) & 0xFFFF) != 0) {
                mathutil_mtxA_rotate_z((s16)(u16)(s32)(ANGLE_PER_DEGREE * offset_z));
            }
        }
        if (0.0f != offset_y) {
            if (((s32)(ANGLE_PER_DEGREE * offset_y) & 0xFFFF) != 0) {
                mathutil_mtxA_rotate_y((s16)(u16)(s32)(ANGLE_PER_DEGREE * offset_y));
            }
        }
        if (0.0f != offset_x) {
            if (((s32)(ANGLE_PER_DEGREE * offset_x) & 0xFFFF) != 0) {
                mathutil_mtxA_rotate_x((s16)(u16)(s32)(ANGLE_PER_DEGREE * offset_x));
            }
        }
        if (curves->keys[TRACK_SCALE_X] != NULL) {
            curve_value = bg_curve_eval_cursor(curves->counts[TRACK_SCALE_X], curves->keys[TRACK_SCALE_X], slot + 6, t);
        } else {
            curve_value = node->scale.x;
        }
        node_scale[0] = node_scale[0] * curve_value;
        if (curves->keys[TRACK_SCALE_Y] != NULL) {
            curve_value = bg_curve_eval_cursor(curves->counts[TRACK_SCALE_Y], curves->keys[TRACK_SCALE_Y], slot + 7, t);
        } else {
            curve_value = node->scale.y;
        }
        node_scale[1] = node_scale[1] * curve_value;
        if (curves->keys[TRACK_SCALE_Z] != NULL) {
            curve_value = bg_curve_eval_cursor(curves->counts[TRACK_SCALE_Z], curves->keys[TRACK_SCALE_Z], slot + 8, t);
        } else {
            curve_value = node->scale.z;
        }
        node_scale[2] = node_scale[2] * curve_value;
    } else {
        if (curves->keys[TRACK_POS_X] != NULL) {
            offset_x = bg_curve_eval(t, curves->counts[TRACK_POS_X], curves->keys[TRACK_POS_X]);
        } else {
            offset_x = node->pos.x;
        }
        if (curves->keys[TRACK_POS_Y] != NULL) {
            offset_y = bg_curve_eval(t, curves->counts[TRACK_POS_Y], curves->keys[TRACK_POS_Y]);
        } else {
            offset_y = node->pos.y;
        }
        if (curves->keys[TRACK_POS_Z] != NULL) {
            offset_z = bg_curve_eval(t, curves->counts[TRACK_POS_Z], curves->keys[TRACK_POS_Z]);
        } else {
            offset_z = node->pos.z;
        }
        if (0.0f != offset_x || 0.0f != offset_y || 0.0f != offset_z) {
            mathutil_mtxA_translate_xyz(node_scale[0] * offset_x, node_scale[1] * offset_y, node_scale[2] * offset_z);
        }
        if (curves->keys[TRACK_ROT_X] != NULL) {
            offset_y = bg_curve_eval(t, curves->counts[TRACK_ROT_X], curves->keys[TRACK_ROT_X]);
        } else {
            offset_y = node->rot.x;
        }
        if (curves->keys[TRACK_ROT_Y] != NULL) {
            offset_x = bg_curve_eval(t, curves->counts[TRACK_ROT_Y], curves->keys[TRACK_ROT_Y]);
        } else {
            offset_x = node->rot.y;
        }
        if (curves->keys[TRACK_ROT_Z] != NULL) {
            offset_z = bg_curve_eval(t, curves->counts[TRACK_ROT_Z], curves->keys[TRACK_ROT_Z]);
        } else {
            offset_z = node->rot.z;
        }
        if (0.0f != offset_z) {
            if (((s32)(ANGLE_PER_DEGREE * offset_z) & 0xFFFF) != 0) {
                mathutil_mtxA_rotate_z((s16)(u16)(s32)(ANGLE_PER_DEGREE * offset_z));
            }
        }
        if (0.0f != offset_x) {
            if (((s32)(ANGLE_PER_DEGREE * offset_x) & 0xFFFF) != 0) {
                mathutil_mtxA_rotate_y((s16)(u16)(s32)(ANGLE_PER_DEGREE * offset_x));
            }
        }
        if (0.0f != offset_y) {
            if (((s32)(ANGLE_PER_DEGREE * offset_y) & 0xFFFF) != 0) {
                mathutil_mtxA_rotate_x((s16)(u16)(s32)(ANGLE_PER_DEGREE * offset_y));
            }
        }
        if (curves->keys[TRACK_SCALE_X] != NULL) {
            curve_value = bg_curve_eval(t, curves->counts[TRACK_SCALE_X], curves->keys[TRACK_SCALE_X]);
        } else {
            curve_value = node->scale.x;
        }
        node_scale[0] = node_scale[0] * curve_value;
        if (curves->keys[TRACK_SCALE_Y] != NULL) {
            curve_value = bg_curve_eval(t, curves->counts[TRACK_SCALE_Y], curves->keys[TRACK_SCALE_Y]);
        } else {
            curve_value = node->scale.y;
        }
        node_scale[1] = node_scale[1] * curve_value;
        if (curves->keys[TRACK_SCALE_Z] != NULL) {
            curve_value = bg_curve_eval(t, curves->counts[TRACK_SCALE_Z], curves->keys[TRACK_SCALE_Z]);
        } else {
            curve_value = node->scale.z;
        }
        node_scale[2] = node_scale[2] * curve_value;
    }
    if (curve_cache != 0) {
        curve_cache->nodes[curve_cache->count] = node;
        if ((s32)curve_cache->count < 9) {
            curve_cache->count += 1;
        }
    }
}
/* fzgx:end coli_apply_node_curves */

/* fzgx:begin coli_enter_node */
#include "mathutil_lc.h"
void coli_enter_node(u32 flags, CourseTrackNode *node, Vec3 *scale, CurveCache *curve_cache, f32 time)
{
    ColiProbe *probe;
    u32 mask;
    CourseTrackCurves *curves;
    f64 magnitude;
    f32 flat_scale;
    f32 height_scale;
    f32 flat_width;
    f32 diameter;
    f32 outer_scale;
    f32 capsule_width;

    probe = (flags & COLI_KEEP_FRAMES) ? &game_scene_work->coli.probes[game_scene_work->coli.branch_record_count] : NULL;
    mask = node->flags & (ROAD_OUTSIDE | ROAD_LEFT_WALL | ROAD_RIGHT_WALL | ROAD_MODULATED | ROAD_CAPSULE | ROAD_OPEN_CYLINDER | ROAD_CYLINDER | ROAD_FLAT | ROAD_BRANCH);
    game_scene_work->coli.node_flags |= mask;
    if ((node->flags & ROAD_BRANCH) != 0) {
        SceneWork *scene = game_scene_work;
        if (scene->coli.branch == 1 || (scene->coli.branch > 1 && scene->coli.branch_record_count == 0)) {
            if (scene->coli.branch_record_count < 3) {
                scene->coli.branch_record_count += 1;
                if (probe != 0) {
                    probe[1].m_search = 0;
                    probe++;
                }
            }
        }
    }
    if ((node->flags & (ROAD_MODULATED | ROAD_CAPSULE)) == 0) {
        coli_apply_node_curves(node, (void *)scale, curve_cache, time);
        if (probe != 0) {
            mathutil_mtxA_to_mtx(probe->mtx);
            probe->scale = *scale;
            /* Locked cache: the current matrix at LC_BASE is not a data symbol. */
            mathutil_mtxA_get_translate_vec(&mathutilData->mtxA[0][0], &probe->pos);
            probe->forward.x = -av_system_mathutil_data->mtxA[0][2];
            probe->forward.y = -av_system_mathutil_data->mtxA[1][2];
            probe->forward.z = -av_system_mathutil_data->mtxA[2][2];
            probe->up.x = av_system_mathutil_data->mtxA[0][1];
            probe->up.y = av_system_mathutil_data->mtxA[1][1];
            probe->up.z = av_system_mathutil_data->mtxA[2][1];
        }
    }
    if ((node->flags & ROAD_CAPSULE) != 0) {
        curves = node->curves;
        flat_scale = (curves->keys[TRACK_POS_X] != NULL) ? bg_curve_eval(time, curves->counts[TRACK_POS_X], curves->keys[TRACK_POS_X]) : node->pos.x;
        flat_scale = 2.0f * flat_scale;
        height_scale = (curves->keys[TRACK_SCALE_Y] != NULL) ? bg_curve_eval(time, curves->counts[TRACK_SCALE_Y], curves->keys[TRACK_SCALE_Y]) : node->scale.y;
        {
            f32 scale_x = scale->x;

            outer_scale = flat_scale + height_scale;
            flat_scale *= scale_x;
            magnitude = PPC_FABS(flat_scale);
            flat_width = magnitude;
            magnitude = PPC_FABS(height_scale * scale->y);
            diameter = magnitude;
            capsule_width = scale_x * outer_scale;
        }
        game_scene_work->coli.capsule_flat_width = flat_width;
        game_scene_work->coli.capsule_diameter = diameter;
        if (probe != 0) {
            probe->capsule_flat_width = flat_width;
            probe->capsule_diameter = diameter;
        }
    }
    if (probe != 0) {
        probe->m_search |= mask;
        if ((node->flags & ROAD_OPEN_CYLINDER) != 0 && node->child_count == 1) {
            CourseTrackCurves *child_curves = node->children->curves;
            probe->road_flat_width = scale->x;
            probe->hcylin = (child_curves->keys[TRACK_SCALE_Y] != NULL) ? bg_curve_eval(time, child_curves->counts[TRACK_SCALE_Y], child_curves->keys[TRACK_SCALE_Y]) : node->children->scale.y;
        } else if ((node->flags & ROAD_MODULATED) == 0) {
            probe->road_flat_width = (node->flags & ROAD_CAPSULE) ? capsule_width : scale->x;
            probe->hcylin = 1.0f;
        }
        if ((node->flags & ROAD_CAPSULE) != 0) {
            psvec_scale_add(&probe->pos.x, &probe->up.x, -0.5f * probe->capsule_diameter, &probe->floor_pos.x);
        } else if ((node->flags & (ROAD_OPEN_CYLINDER | ROAD_CYLINDER)) != 0) {
            psvec_scale_add(&probe->pos.x, &probe->up.x, -0.5f * scale->y, &probe->floor_pos.x);
        } else {
            probe->floor_pos = probe->pos;
        }
    }
}

/* fzgx:end coli_enter_node */

/* fzgx:begin coli_test_child_nodes */
void coli_test_child_nodes(void * end, void * start, u32 flags, CourseTrackNode *node, Vec3 *node_scale, int branch, void * ctx, void * curve_cache, f32 time, s32 sect) {
    Vec3 saved;
    int i;
    CourseTrackNode *entry;

    if (node->child_count > 0) {
        mathutil_mtxA_push();
        entry = node->children;
        for (i = 0; i < node->child_count; i++, entry++) {
            if (branch == 0 || entry->branch == 0 || entry->branch == branch) {
                if ((entry->flags & ROAD_NO_COLLISION) == 0) {
                    saved = *node_scale;
                    mathutil_mtxA_peek();
                    coli_test_funcs[PPC_CNTLZW(entry->flags & (ROAD_MARK_LAVA | ROAD_MARK_DIRT | ROAD_MARK_ICE | ROAD_MARK_PIT | ROAD_MODULATED | ROAD_CAPSULE | ROAD_OPEN_CYLINDER | ROAD_CYLINDER | ROAD_FLAT))](end, start, flags, entry, node_scale, ctx, curve_cache, sect, time);
                    coli_test_child_nodes(end, start, flags, entry, node_scale, branch, ctx, curve_cache, time, sect);
                    *node_scale = saved;
                }
            }
        }
        mathutil_mtxA_pop();
    }
}
/* fzgx:end coli_test_child_nodes */

/* fzgx:begin coli_calc_child_frames */
void coli_calc_child_frames(CourseTrackNode *node, Vec3 *vec, CurveCache *curve_cache, f32 value) {
    Vec3 saved;
    s32 i;
    CourseTrackNode *child;

    if (node->child_count > 0) {
        mathutil_mtxA_push();
        child = node->children;
        for (i = 0; i < node->child_count; i++, child++) {
            if ((child->flags & (ROAD_NO_COLLISION | ROAD_MARK_LAVA | ROAD_MARK_DIRT | ROAD_MARK_ICE | ROAD_MARK_PIT)) == 0) {
                saved = *vec;
                mathutil_mtxA_peek();
                coli_calc_node_frames(child, vec, curve_cache, value);
                *vec = saved;
            }
        }
        mathutil_mtxA_pop();
    }
}
/* fzgx:end coli_calc_child_frames */

/* fzgx:begin coli_test_no_road */
void coli_test_no_road(Vec3 *end, Vec3 *start, u32 flags, CourseTrackNode *node, Vec3 *node_scale, void *ctx, CurveCache *curve_cache, s32 sect, f32 time) {
    coli_enter_node(flags, node, node_scale, curve_cache, time);
}
/* fzgx:end coli_test_no_road */

/* fzgx:begin coli_calc_node_frames */
void coli_calc_node_frames(CourseTrackNode *node, Vec3 *vec, CurveCache *curve_cache, f32 value) {
    coli_enter_node(COLI_KEEP_FRAMES, node, vec, NULL, value);
    coli_calc_child_frames(node, vec, curve_cache, value);
}
/* fzgx:end coli_calc_node_frames */

/* fzgx:begin coli_test_road_wall */

#define fabsf(x) PPC_FABSF(x)

/* Does the contact with this surface of the road count for a car that comes from the road of the last test? The surface is
 * its bit in the masks: 0 and 1 are the side walls, 2 and 29 the faces of the road. At the forks of courses 0x10 and 0x1C the
 * wall towards the other branch does not count. */
static inline int coli_counts_surface(TrackQuery *ctx, CourseTrackNode *node, int id, int side)
{
    s32 index;
    s32 count;
    u32 needed;
    u32 flags;
    u32 mask;
    s32 other;
    s32 branch;
    if (ctx == NULL) return 0;
    index = ctx->cur->count;
    count = ctx->prev->count;
    flags = ctx->prev->masks[index];
    if (count <= index) return 0;
    if (!BIT_TEST_MSB(flags, side)) return 0;
    mask = ROAD_MODULATED | ROAD_CAPSULE | ROAD_OPEN_CYLINDER | ROAD_CYLINDER | ROAD_FLAT;
    if (game_scene_work->coli.branch_count == count) mask |= ROAD_LEFT_WALL | ROAD_RIGHT_WALL;
    other = ctx->prev->ids[index];
    needed = node->flags & mask;
    if (needed == (needed & flags)) {
        if (ctx->prev->segments[index] == node || coli_is_sect_range_joined_within(other, id, stcoli_data->segment_count, 200.0f)) {
            if (stage_get_course_id() == COURSE_SPLIT_OVAL) {
                if (id >= 0x5F && id <= 0x79 && !(other >= 0x5F && other <= 0x79)) {
                    branch = game_scene_work->coli.branch;
                    if ((branch == 1 && side == 0) || (branch == 2 && side == 1)) return 0;
                }
                return 1;
            } else if (stage_get_course_id() == COURSE_SLIM_LINE_SLITS) {
                if (id >= 0x74 && id <= 0x90) {
                    if (other < 0x74) {
                        branch = game_scene_work->coli.branch;
                        if ((branch == 1 && side == 1) || (branch == 2 && side == 0)) return 0;
                    }
                    if (other > 0x90) {
                        branch = game_scene_work->coli.branch;
                        if ((branch == 1 && side == 0) || (branch == 2 && side == 1)) return 0;
                    }
                    return 1;
                } else if (id >= 0xA8 && id <= 0xC6) {
                    if (other < 0xA8) {
                        branch = game_scene_work->coli.branch;
                        if ((branch == 1 && side == 0) || (branch == 2 && side == 1)) return 0;
                    }
                    if (other > 0xC6) {
                        branch = game_scene_work->coli.branch;
                        if ((branch == 1 && side == 1) || (branch == 2 && side == 0)) return 0;
                    }
                    return 1;
                }
                return 1;
            }
            return 1;
        }
    }
    return 0;
}

static inline void coli_road_wall_axis_x(Vec3 *out, f32 scale)
{
    f32 x, y, z;
    x = mathutilData->mtxA[0][0];
    y = mathutilData->mtxA[1][0];
    z = mathutilData->mtxA[2][0];
    x *= scale;
    y *= scale;
    z *= scale;
    out->x = x;
    out->y = y;
    out->z = z;
}

int coli_test_road_wall(Vec3 *end, Vec3 *start, Vec3 *end_local, Vec3 *start_local,
    CourseTrackNode *wall, f32 *scale_x, TrackQuery *ctx,
    int sect, u32 *arg9_input, int arg10_input, f32 side) {
    f32 half_side;
    f32 wall_x;
    int hit;
    u32 wall_index;
    u32 contact_flag;
    int check_height = arg10_input;
    u32 *side_mask = arg9_input;
    int end_beyond;
    f32 t;
    f32 limit;
    Vec3 position;
    Vec3 normal;
    s32 i;
    f32 half;
    f32 height;
    f32 width;
    ColiContact *contact;
    s32 *index_ptr;
    f32 depth;
    f32 scale;
    half_side = 0.5f * side;
    wall_x = 0.5f;
    if (side > 0.0f) {
        wall_x = -0.5f;
        wall_index = 0;
        contact_flag = ROAD_LEFT_WALL;
        limit = wall->left_height;
        end_beyond = wall_x >= end_local->x;
        hit = end_beyond && start_local->x >= wall_x;
    } else {
        wall_index = 1;
        contact_flag = ROAD_RIGHT_WALL;
        limit = wall->right_height;
        end_beyond = wall_x <= end_local->x;
        hit = end_beyond && start_local->x <= wall_x;
    }
    if (hit) {
        t = (start_local->x + half_side) / (start_local->x - end_local->x);
        if (float_is_finite(t) &&
            (!check_height || fabsf(start_local->y + (t * (end_local->y - start_local->y))) <= limit)) {
            hit = 1;
        } else {
            hit = 0;
        }
        *side_mask |= SIDE_LEFT_WALL >> wall_index;
    }
    if (!hit && end_beyond && coli_counts_surface(ctx, wall, sect, wall_index)) {
        if (!check_height || fabsf(end_local->y) <= limit || fabsf(start_local->y) <= limit) {
            *side_mask |= SIDE_LEFT_WALL >> wall_index;
            t = 0.0f;
            hit = 1;
        }
    }
    if (hit) {
        mathutil_mtxA_tf_point_xyz(&position, *scale_x * (0.5f * -side),
            0.0f, 0.0f);
        if (game_scene_work->coli.num_volumes > 0) {
            mathutil_mtxA_push();
            half = 0.5f;
            for (i = 0; i < game_scene_work->coli.num_volumes; i++) {
                mathutil_mtxA_from_mtx(game_scene_work->coli.volumes[i].mtx);
                width = half * game_scene_work->coli.volumes[i].scale.x;
                height = game_scene_work->coli.volumes[i].height;
                mathutil_mtxA_tf_point((&position), (&game_scene_work->scratchVec));
                if (fabsf(game_scene_work->scratchVec.x) <= width - 0.1f &&
                    fabsf(game_scene_work->scratchVec.y) <= height) {
                    if (ctx != 0) ctx->cur->any = 1;
                    *side_mask &= ~(SIDE_LEFT_WALL >> wall_index);
                    hit = 0;
                    break;
                }
            }
            mathutil_mtxA_pop();
        }
        if (hit) {
            coli_road_wall_axis_x(&normal, side);
            if (ctx != 0) {
                if (mathutil_vec_dot_prod(&ctx->prev->center_push, &normal) < 0.0f) {
                    *side_mask &= ~(SIDE_LEFT_WALL >> wall_index);
                    hit = 0;
                }
            }
        }
        if (hit) {
            f32 zero;
            contact = &game_scene_work->coli.contacts[game_scene_work->coli.num_contacts];
            contact->flags = 0;
            contact->t = -1.0f;
            zero = 0.0f;
            index_ptr = &game_scene_work->coli.contact_ids[game_scene_work->coli.num_contacts++];
            contact->position = position;
            psvec_sub_scale_add(end, start, t, &position, &contact->point);
            contact->normal = normal;
            depth = (*scale_x * (side * (half_side + end_local->x))) - 0.5f;
            if (depth < zero) {
                scale = side * -depth;
                coli_road_wall_axis_x(&contact->correction, scale);
            } else {
                contact->correction.x = zero;
                contact->correction.y = zero;
                contact->correction.z = zero;
            }
            contact->t = t;
            contact->flags = contact_flag;
            contact->branch = game_scene_work->coli.branch;
            contact->sect = game_scene_work->coli.sect;
            contact->ratio = game_scene_work->coli.ratio;
            contact->link = ctx != 0 ? &ctx->cur->masks[ctx->cur->count] : 0;
            *index_ptr = ctx != 0 ? ctx->cur->count : 0;
        }
    }
    return hit;
}
#undef fabsf
/* fzgx:end coli_test_road_wall */

/* fzgx:begin coli_test_flat_road */

#define LC ((f32 *)LC_BASE)

/* Does the road count for a car that comes from the road of the last test: was the car on this road or on one next to it?
 * With match_any_branch any road of the last test will do. */
static inline int coli_counts_road(TrackQuery *ctx, CourseTrackNode *seg, s32 id)
{
    s32 index;
    s32 count;
    u32 flags;
    u32 needed;
    if (ctx == NULL) return 0;
    index = ctx->cur->count;
    count = ctx->prev->count;
    flags = ctx->prev->masks[index];
    if (count <= index || !BIT_TEST_MSB(flags, 2)) {
        if (game_scene_work->coli.match_any_branch == 0) return 0;
        for (index = 0; index < count; index++) {
            flags = ctx->prev->masks[index];
            if (BIT_TEST_MSB(flags, 2)) break;
        }
        if (index >= count) return 0;
    }
    if (flags & (COLI_ROAD_MARKS | COLI_KEEP_FRAMES | COLI_ROAD_FROM_BEHIND)) flags |= COLI_ROAD_MARKS | COLI_KEEP_FRAMES | COLI_ROAD_FROM_BEHIND;
    needed = seg->flags & (ROAD_MODULATED | ROAD_CAPSULE | ROAD_OPEN_CYLINDER | ROAD_CYLINDER | ROAD_FLAT);
    if (needed == (needed & flags)) {
        if (ctx->prev->segments[index] == seg ||
            coli_is_sect_range_joined_within(ctx->prev->ids[index], id, stcoli_data->segment_count, 200.0f)) {
            return 1;
        }
    }
    return 0;
}

static inline void coli_get_axis_y(Vec3 *out, f32 scale)
{
    f32 x, y, z;
    x = LC[1];
    y = LC[5];
    z = LC[9];
    x *= scale;
    y *= scale;
    z *= scale;
    out->x = x;
    out->y = y;
    out->z = z;
}

void coli_test_flat_road(Vec3 *end, Vec3 *start, u32 search_flags, CourseTrackNode *seg, Vec3 *scale, TrackQuery *ctx, CurveCache *curve_cache, s32 id, f32 time) {
    int has_ctx;
    u32 hit;
    u32 seen;
    Vec3 local_end;
    Vec3 local_start;
    Vec3 delta;
    Vec3 hit_point;
    Vec3 left_saved_end;
    Vec3 left_saved_start;
    Vec3 right_saved_end;
    Vec3 right_saved_start;
    Vec3 v;
    Vec3 delta2;
    u32 side_mask;
    ColiVolume *vol;
    ColiContact *front_hit;
    ColiContact *back_hit;
    s32 i;
    f32 half;
    f32 half_road;
    f32 t;
    f32 depth;
    f32 left_x;
    f32 right_x;
    f32 plane_t;
    f32 y;
    int sub;
    int sub2;
    s32 test_left_wall;
    s32 test_right_wall;
    int below;
    int on_this_road;
    int allowed;
    ColiContact *contact;

    side_mask = SIDE_LEFT_WALL | SIDE_RIGHT_WALL | SIDE_ROAD;
    half_road = 0.5f;
    hit = 0;
    seen = 0;
    coli_enter_node(search_flags, seg, scale, curve_cache, time);
    has_ctx = 0;
    if (ctx != NULL && stage_get_course_id() != COURSE_LOOP_CROSS) has_ctx = 1;
    mathutil_mtxA_push();
    mathutil_mtxA_rigid_invert();
    vol = &game_scene_work->coli.volumes[game_scene_work->coli.num_volumes];
    vol->height = MAX(seg->left_height, seg->right_height);
    vol->scale = *scale;
    mathutil_mtxA_to_mtx(vol->mtx);
    mathutil_mtxA_tf_point(end, &local_end);
    if (game_scene_work->coli.num_contacts > 0) {
        half = 0.5f * scale->x;
        contact = game_scene_work->coli.contacts;
        for (i = 0; i < game_scene_work->coli.num_contacts; i++, contact++) {
            if (contact->flags != 0) {
                mathutil_mtxA_tf_point(&contact->position, &game_scene_work->scratchVec);
                if (PPC_FABSF(game_scene_work->scratchVec.x) <= half - 0.1f) {
                    y = PPC_FABSF(game_scene_work->scratchVec.y);
                    if (y <= seg->left_height || y <= seg->right_height) {
                        if (ctx != NULL) {
                            ctx->cur->masks[game_scene_work->coli.contact_ids[i]] &= 0x3FFF3FFF;
                            if (contact->flags & (ROAD_LEFT_WALL | ROAD_RIGHT_WALL)) ctx->cur->any = 1;
                        }
                        contact->flags = 0;
                    }
                }
            }
        }
    }
    local_end.x /= scale->x;
    mathutil_mtxA_tf_point(start, &local_start);
    local_start.x /= scale->x;
    mathutil_mtxA_pop();
    test_right_wall = search_flags & COLI_WALLS;
    test_left_wall = test_right_wall;
    front_hit = &game_scene_work->coli.hits[1];
    back_hit = &game_scene_work->coli.hits[0];
    if (ctx != NULL) {
        u32 flags = ctx->prev->wall_side_flags;
        if (flags & SIDE_HIT_LEFT_WALL) test_right_wall = 0;
        if (flags & SIDE_HIT_RIGHT_WALL) test_left_wall = 0;
    }
    if (!(seg->flags & ROAD_LEFT_WALL) && !(seg->flags & ROAD_RIGHT_WALL)) {
        half_road = 0.5f + game_scene_work->coli.half_width / scale->x;
        if ((-half_road > local_start.x && -half_road > local_end.x) || (half_road < local_start.x && half_road < local_end.x)) side_mask = 0;
        if (game_scene_work->coli.branch_count > 1 && local_end.y > 5.0f && local_start.y > 5.0f) side_mask &= ~SIDE_ROAD;
    }
    if (stage_get_course_id() == COURSE_SERIAL_GAPS && game_scene_work->coli.sect >= 0x7C && game_scene_work->coli.sect <= 0x8B &&
        local_end.y > 50.0f && local_start.y > 50.0f) {
        side_mask &= ~SIDE_ROAD;
    }
    if (local_end.x > 0.0f) test_left_wall = 0;
    /* retail reloads local_end.x here */
    if (!(*(f32 *)&local_end > 0.0f)) test_right_wall = 0;
    below = 0.0f >= local_end.y;
    if (below) side_mask &= ~SIDE_ROAD;
    on_this_road = coli_counts_road(ctx, seg, id);
    if (!((-half_road > local_start.x && -half_road > local_end.x) || (half_road < local_start.x && half_road < local_end.x))) {
        t = local_start.y / (local_start.y - local_end.y);
        if (local_start.y >= 0.0f && below && float_is_finite(t)) {
            seen |= SIDE_ROAD;
            if (front_hit->flags == 0 || t < front_hit->t) hit = SIDE_ROAD;
        } else if (local_start.y >= local_end.y) {
            if (t <= 1.0f && 0.0f <= t && float_is_finite(t)) {
                seen |= SIDE_ROAD;
                if (front_hit->flags == 0 || t < front_hit->t) hit = SIDE_ROAD;
            }
        } else if (has_ctx && !on_this_road) {
            if (t <= 1.0f && 0.0f <= t && float_is_finite(t)) {
                seen |= SIDE_ROAD_BACK;
                if (back_hit->flags == 0 || t < back_hit->t) hit = SIDE_ROAD_BACK;
            }
        }
    }
    if (on_this_road && below && !FLAG_BIT(hit, 29 /* SIDE_ROAD */)) {
        seen |= SIDE_ROAD;
        if (front_hit->flags == 0) {
            hit = SIDE_ROAD;
            t = 0.0f;
        }
    }
    if (has_ctx && hit == 0) {
        allowed = on_this_road;
        if (!allowed) allowed = !(0.0f >= local_start.y);
        if (!allowed || coli_counts_surface(ctx, seg, id, 29)) {
            if (!below) {
                seen |= SIDE_ROAD_BACK;
                if (back_hit->flags == 0) {
                    hit = SIDE_ROAD_BACK;
                    t = 0.0f;
                }
            }
        }
    }
    if (hit != 0) {
        if (FLAG_BIT(hit, 25 /* SIDE_ROAD_BACK */)) {
            contact = back_hit;
        } else {
            contact = front_hit;
        }
        psvec_sub_scale_add(&local_end, &local_start, t, &delta, &hit_point);
        if (PPC_FABSF(hit_point.x) <= half_road ||
            (!FLAG_BIT(hit, 25 /* SIDE_ROAD_BACK */) && (search_flags & COLI_ROAD_FROM_BEHIND) && on_this_road &&
                ((hit_point.x > 0.0f && (seg->flags & ROAD_RIGHT_WALL) &&
                     BIT_TEST_MSB(ctx->prev->masks[ctx->cur->count], 1)) ||
                    (hit_point.x <= 0.0f && (seg->flags & ROAD_LEFT_WALL) &&
                        BIT_TEST_MSB(ctx->prev->masks[ctx->cur->count], 0))))) {
            psvec_sub_scale_add(end, start, t, &delta, &contact->point);
            if (FLAG_BIT(hit, 25 /* SIDE_ROAD_BACK */)) {
                contact->normal.x = -av_system_mathutil_data->mtxA[0][1];
                contact->normal.y = -av_system_mathutil_data->mtxA[1][1];
                contact->normal.z = -av_system_mathutil_data->mtxA[2][1];
                depth = -local_end.y;
                if (depth < 0.0f) {
                    coli_get_axis_y(&contact->correction, depth);
                } else {
                    contact->correction.x = 0.0f;
                    contact->correction.y = 0.0f;
                    contact->correction.z = 0.0f;
                }
            } else {
                contact->normal.x = av_system_mathutil_data->mtxA[0][1];
                contact->normal.y = av_system_mathutil_data->mtxA[1][1];
                contact->normal.z = av_system_mathutil_data->mtxA[2][1];
                depth = -local_end.y;
                if (depth > 0.0f) {
                    coli_get_axis_y(&contact->correction, depth);
                } else {
                    contact->correction.x = 0.0f;
                    contact->correction.y = 0.0f;
                    contact->correction.z = 0.0f;
                }
            }
            contact->t = t;
            contact->flags = ROAD_FLAT;
            contact->branch = game_scene_work->coli.branch;
            contact->sect = game_scene_work->coli.sect;
            contact->ratio = game_scene_work->coli.ratio;
            contact->link = ctx != NULL ? &ctx->cur->masks[ctx->cur->count] : NULL;
        } else {
            hit = 0;
            seen = 0;
        }
        if (FLAG_BIT(hit, 25 /* SIDE_ROAD_BACK */)) {
            hit = 0;
            side_mask = 0;
        }
    }
    if (seg->flags & ROAD_LEFT_WALL) {
        sub = seg->flags & ROAD_LEFT_WALL_FRAME;
        if (sub) {
            left_saved_end = local_end;
            left_saved_start = local_start;
            left_x = scale->x;
            mathutil_mtxA_push();
            mathutil_mtxA_from_mtx(seg->wall_frame->mtx);
            mathutil_mtxA_push();
            mathutil_mtxA_rigid_invert();
            scale->x = seg->wall_frame->width;
            mathutil_mtxA_tf_point(end, &local_end);
            local_end.x /= scale->x;
            mathutil_mtxA_tf_point(start, &local_start);
            local_start.x /= scale->x;
            mathutil_mtxA_pop();
        }
        if (-half_road >= local_end.x) side_mask &= ~SIDE_LEFT_WALL;
        if (test_left_wall) {
            if (coli_test_road_wall(end, start, &local_end, &local_start, seg, &scale->x, ctx, id, &side_mask, !FLAG_BIT(hit, 29 /* SIDE_ROAD */), 1.0f)) {
                hit |= 0x80000000;
            }
        }
        if (sub) {
            mathutil_mtxA_pop();
            local_end = left_saved_end;
            local_start = left_saved_start;
            scale->x = left_x;
        }
    }
    if (seg->flags & ROAD_RIGHT_WALL) {
        sub2 = seg->flags & ROAD_RIGHT_WALL_FRAME;
        if (sub2) {
            right_saved_end = local_end;
            right_saved_start = local_start;
            right_x = scale->x;
            mathutil_mtxA_push();
            mathutil_mtxA_from_mtx(seg->wall_frame->mtx);
            mathutil_mtxA_push();
            mathutil_mtxA_rigid_invert();
            scale->x = seg->wall_frame->width;
            mathutil_mtxA_tf_point(end, &local_end);
            local_end.x /= scale->x;
            mathutil_mtxA_tf_point(start, &local_start);
            local_start.x /= scale->x;
            mathutil_mtxA_pop();
        }
        if (half_road <= local_end.x) side_mask &= ~SIDE_RIGHT_WALL;
        if (test_right_wall) {
            if (coli_test_road_wall(end, start, &local_end, &local_start, seg, &scale->x, ctx, id, &side_mask, !FLAG_BIT(hit, 29 /* SIDE_ROAD */), -1.0f)) {
                hit |= 0x40000000;
            }
        }
        if (sub2) {
            mathutil_mtxA_pop();
            local_end = right_saved_end;
            local_start = right_saved_start;
            scale->x = right_x;
        }
    }
    if ((search_flags & COLI_ROADSIDE) && stage_get_course_id() == COURSE_STORY_2 && hit == 0) {
        if (!FLAG_BIT(side_mask, 29) && local_end.x > 0.0f) coli_test_roadside_slope(end, start, seg, (void *)scale, local_end.x);
        if (!FLAG_BIT(side_mask, 31) && local_end.x <= 0.0f) coli_test_roadside_slope(end, start, seg, (void *)scale, local_end.x);
    }
    if (((side_mask | hit) & ~0x1FFFFFFFU) == ~0x1FFFFFFFU && (search_flags & (COLI_WALLS | COLI_ROADSIDE)) == (COLI_WALLS | COLI_ROADSIDE) &&
        game_scene_work->coli.sect == 0x6B && stage_get_course_id() == COURSE_TWIST_ROAD) {
        v = stcoli_data->segments[107].checkpoints->start;
        v.x -= 0.5f;
        if (end->x >= v.x) {
            plane_t = (start->x - v.x) / (start->x - end->x);
            if (!float_is_finite(plane_t)) plane_t = 0.0f;
            if (PPC_FABSF(start->y + (plane_t * (end->y - start->y)) - v.y) <= seg->left_height) {
                contact = &game_scene_work->coli.contacts[game_scene_work->coli.num_contacts];
                contact->flags = 0;
                contact->t = -1.0f;
                game_scene_work->coli.num_contacts++;
                contact->position = v;
                psvec_sub_scale_add(end, start, plane_t, &delta2, &contact->point);
                vec_set_xyz(&contact->normal, -1.0f, 0.0f, 0.0f);
                depth = end->x - v.x;
                if (depth > 0.0f) {
                    vec_set_xyz(&contact->correction, -depth - 0.5f, 0.0f, 0.0f);
                } else {
                    vec_set_xyz(&contact->correction, 0.0f, 0.0f, 0.0f);
                }
                contact->t = plane_t;
                contact->flags = ROAD_LEFT_WALL;
                contact->branch = game_scene_work->coli.branch;
                contact->sect = game_scene_work->coli.sect;
                contact->ratio = game_scene_work->coli.ratio;
                contact->link = ctx != NULL ? &ctx->cur->masks[ctx->cur->count] : NULL;
            }
        }
    }
    if (game_scene_work->coli.num_volumes < 3) game_scene_work->coli.num_volumes++;
    if (ctx != NULL) {
        u32 hit2 = hit & ~0x02000000;
        u32 seen2 = seen & ~0x02000000;
        ctx->cur->segments[ctx->cur->count] = seg;
        ctx->cur->widths[ctx->cur->count] = scale->x;
        ctx->cur->masks[ctx->cur->count] = seg->flags | (FLAG_BIT(hit, 25 /* SIDE_ROAD_BACK */) ? 4 : 0);
        if (side_mask != 0 || hit2 != 0 || seen2 != 0) {
            ctx->cur->masks[ctx->cur->count] |= seen2 | (side_mask | hit2) | 0x10000000;
        }
        if (FLAG_BIT(hit2, 31)) {
            ctx->cur->masks[ctx->cur->count] &= ~SIDE_HIT_WALLS;
            ctx->cur->masks[ctx->cur->count] |= SIDE_HIT_LEFT_WALL;
        } else if (FLAG_BIT(hit2, 30)) {
            ctx->cur->masks[ctx->cur->count] &= ~SIDE_HIT_WALLS;
            ctx->cur->masks[ctx->cur->count] |= SIDE_HIT_RIGHT_WALL;
        }
        ctx->cur->ids[ctx->cur->count] = id;
        if (ctx->cur->count < 3) ctx->cur->count++;
    }
}

#undef LC
/* fzgx:end coli_test_flat_road */

/* fzgx:begin coli_test_roadside_slope */

#define LC ((f32 *)LC_BASE)

void coli_test_roadside_slope(Vec3 *end, Vec3 *start, CourseTrackNode *node, f32 *scale_x, f32 local_x)
{
    ColiContact *contact = &game_scene_work->coli.hits[4];
    s32 is_right = local_x > 0.0f;
    f32 height = end->y - av_system_mathutil_data->mtxA[1][3];
    Vec3 end_local;
    Vec3 start_local;
    Vec3 move;
    Vec3 out;
    f32 t;
    f32 y;
    u32 flags;

    mathutil_mtxA_push();
    if (is_right) {
        mathutil_mtxA_translate_x(0.5f * *scale_x);
        mathutil_mtxA_rotate_z(-0x31C7);
    } else {
        mathutil_mtxA_translate_xyz(-0.5f * *scale_x, node->left_height, 0.0f);
        mathutil_mtxA_rotate_z(-0xCCC);
    }
    mathutil_mtxA_push();
    mathutil_mtxA_rigid_invert();
    mathutil_mtxA_tf_point(end, &end_local);
    mathutil_mtxA_tf_point(start, &start_local);
    mathutil_mtxA_pop();
    if (height < -5.0f) {
        contact->point = *start;
        contact->normal.x = av_system_mathutil_data->mtxA[0][1];
        contact->normal.y = av_system_mathutil_data->mtxA[1][1];
        contact->normal.z = av_system_mathutil_data->mtxA[2][1];
        vec_set_xyz(&contact->correction, 0.0f, 0.0f, 0.0f);
        contact->t = 0.0f;
        contact->flags |= COLI_OUT_OF_COURSE;
        contact->branch = game_scene_work->coli.branch;
        contact->sect = game_scene_work->coli.sect;
        contact->ratio = game_scene_work->coli.ratio;
        contact->link = NULL;
    }
    if (0.0f >= end_local.y) {
        t = start_local.y / (start_local.y - end_local.y);
        if (!float_is_finite(t)) {
            t = 0.0f;
        }
        psvec_sub_vec3(&end_local, &start_local, &move);
        psvec_scale_add(&start_local, &move, t, &out);
        psvec_sub_vec3(end, start, &move);
        psvec_scale_add(start, &move, t, &contact->point);
        contact->normal.x = av_system_mathutil_data->mtxA[0][1];
        contact->normal.y = av_system_mathutil_data->mtxA[1][1];
        contact->normal.z = av_system_mathutil_data->mtxA[2][1];
        y = -end_local.y;
        if (y > 0.0f) {
            coli_get_axis_y(&contact->correction, y);
        } else {
            contact->correction.x = 0.0f;
            contact->correction.y = 0.0f;
            contact->correction.z = 0.0f;
        }
        contact->t = t;
        if (is_right) {
            if (height < -50.0f) {
                flags = COLI_CRASH;
            } else {
                flags = COLI_SOLID;
            }
        } else {
            flags = COLI_CRASH_IN_VIEW;
        }
        contact->flags = flags;
        contact->branch = game_scene_work->coli.branch;
        contact->sect = game_scene_work->coli.sect;
        contact->ratio = game_scene_work->coli.ratio;
        contact->link = NULL;
    }
    mathutil_mtxA_pop();
}

#undef LC
/* fzgx:end coli_test_roadside_slope */

/* fzgx:begin coli_test_surface_strip */
typedef struct SurfaceCurveKey {
    u8 type[0x4];
    f32 time;
    u8 value_and_tangents[0xC];
} SurfaceCurveKey;

#define CURVE_OFFSET(field) ((u32)offsetof(CourseTrackCurves, field))

void coli_test_surface_strip(Vec3 *end, Vec3 *pos, u32 flags, CourseTrackNode *entity, f32 *out, TrackQuery *ctx, CurveCache *work, s32 index, f32 value) {
    u32 shapes[9] = {
        CURVE_OFFSET(keys[TRACK_SCALE_X]),
        CURVE_OFFSET(keys[TRACK_SCALE_Y]),
        CURVE_OFFSET(keys[TRACK_SCALE_Z]),
        CURVE_OFFSET(keys[TRACK_ROT_X]),
        CURVE_OFFSET(keys[TRACK_ROT_Y]),
        CURVE_OFFSET(keys[TRACK_ROT_Z]),
        CURVE_OFFSET(keys[TRACK_POS_X]),
        CURVE_OFFSET(keys[TRACK_POS_Y]),
        CURVE_OFFSET(keys[TRACK_POS_Z]),
    };
    u32 counts[9] = {
        CURVE_OFFSET(counts[TRACK_SCALE_X]),
        CURVE_OFFSET(counts[TRACK_SCALE_Y]),
        CURVE_OFFSET(counts[TRACK_SCALE_Z]),
        CURVE_OFFSET(counts[TRACK_ROT_X]),
        CURVE_OFFSET(counts[TRACK_ROT_Y]),
        CURVE_OFFSET(counts[TRACK_ROT_Z]),
        CURVE_OFFSET(counts[TRACK_POS_X]),
        CURVE_OFFSET(counts[TRACK_POS_Y]),
        CURVE_OFFSET(counts[TRACK_POS_Z]),
    };
    Vec3 local;
    CourseTrackCurves *cfg;
    s32 i;
    SurfaceCurveKey *shape;
    f32 minV;
    f32 maxV;
    f32 t;
    f32 width;
    u32 n;
    s32 empty;
    if ((flags & COLI_ROAD_MARKS) != 0) {
        empty = 1;
        minV = main_float_max;
        maxV = 0.0f;
        cfg = entity->curves;
        for (i = 0; i < 9; i++) {
            shape = *(SurfaceCurveKey **)((u8 *)cfg + shapes[i]);
            if (shape != NULL) {
                t = shape->time;
                n = *(u32 *)((u8 *)cfg + counts[i]);
                if (minV > t) {
                    minV = t;
                }
                t = shape[n - 1].time;
                if (maxV < t) {
                    maxV = t;
                }
                empty = 0;
            }
        }
        if (empty || (minV < value && value < maxV)) {
            coli_apply_node_curves(entity, out, work, value);
            t = *out;
            if (t < 0.0f) {
                t = -t;
            }
            width = 2.5f + (0.5f * t);
            mathutil_mtxA_rigid_inv_tf_point(pos, &local);
            if (-5.0f < local.y && local.y < 10.0f) {
                if (-width < local.x && local.x < width) {
                    game_scene_work->coli.surface_flags |= entity->flags & ROAD_MARKS;
                }
            }
        }
    }
}
#undef CURVE_OFFSET
/* fzgx:end coli_test_surface_strip */

/* fzgx:begin coli_test_modulated_road */

#define LC ((f32 *)LC_BASE)

void coli_test_modulated_road(Vec3 *end, Vec3 *start, u32 search_flags, CourseTrackNode *seg, Vec3 *scale, TrackQuery *ctx, CurveCache *curve_cache, s32 id, f32 time) {
    u32 hit;
    u32 seen;
    Vec3 local_end;
    Vec3 local_start;
    Vec3 delta;
    Vec3 hit_point;
    u32 side_mask;
    ColiVolume *vol;
    ColiContact *front_hit;
    ColiContact *back_hit;
    f32 lift2;
    s32 i;
    f32 half;
    f32 h;
    f32 first;
    f32 span;
    f32 place;
    f32 t;
    f32 depth;
    f32 zero;
    f32 lift;
    f32 saved_end_y;
    f32 saved_start_y;
    f32 y;
    s32 test_left_wall;
    s32 test_right_wall;
    int below;
    int on_this_road;
    int has_ctx;
    int allowed;

    if (stage_get_course_id() == COURSE_SONIC_OVAL || stage_get_course_id() == COURSE_STORY_1) {
        coli_test_modulated_road_tilted_walls(end, start, search_flags, seg, (void *)scale, ctx, curve_cache, id, time);
        return;
    }
    side_mask = SIDE_LEFT_WALL | SIDE_RIGHT_WALL | SIDE_ROAD;
    hit = 0;
    seen = 0;
    coli_enter_node(search_flags, seg, scale, curve_cache, time);
    has_ctx = ctx != NULL;
    mathutil_mtxA_push();
    mathutil_mtxA_rigid_invert();
    vol = &game_scene_work->coli.volumes[game_scene_work->coli.num_volumes];
    vol->height = MAX(seg->left_height, seg->right_height);
    vol->scale = *scale;
    mathutil_mtxA_to_mtx(vol->mtx);
    mathutil_mtxA_tf_point(end, &local_end);
    if (game_scene_work->coli.num_contacts > 0) {
        ColiContact *c;

        half = 0.5f * scale->x;
        c = game_scene_work->coli.contacts;
        for (i = 0; i < game_scene_work->coli.num_contacts; i++, c++) {
            if (c->flags != 0) {
                mathutil_mtxA_tf_point(&c->position, &game_scene_work->scratchVec);
                if (PPC_FABSF(game_scene_work->scratchVec.x) <= half - 0.1f) {
                    y = PPC_FABSF(game_scene_work->scratchVec.y);
                    if (y <= seg->left_height || y <= seg->right_height) {
                        if (ctx != NULL) {
                            ctx->cur->masks[game_scene_work->coli.contact_ids[i]] &= 0x3FFF3FFF;
                            if (c->flags & (ROAD_LEFT_WALL | ROAD_RIGHT_WALL)) ctx->cur->any = 1;
                        }
                        c->flags = 0;
                    }
                }
            }
        }
    }
    local_end.x /= scale->x;
    mathutil_mtxA_tf_point(start, &local_start);
    local_start.x /= scale->x;
    mathutil_mtxA_pop();
    {
        CourseTrackCurves *child = seg->curves;
        BackgroundCurveKey *keys = child->keys[7];
        if (keys != NULL) {
            first = keys[0].time;
            span = keys[child->counts[7] - 1].time - first;
            if (search_flags & COLI_SECT_OF_MIDDLE) {
                place = 0.5f * (local_start.x + local_end.x);
            } else if (search_flags & COLI_SECT_OF_START) {
                place = local_start.x;
            } else {
                place = local_end.x;
            }
            h = bg_curve_eval(first + ((0.5f + place) * span), child->counts[7], keys);
        } else {
            h = seg->pos.y;
        }
    }
    h *= scale->y;
    test_right_wall = search_flags & COLI_WALLS;
    test_left_wall = test_right_wall;
    front_hit = &game_scene_work->coli.hits[1];
    back_hit = &game_scene_work->coli.hits[0];
    if (ctx != NULL) {
        u32 flags = ctx->prev->wall_side_flags;
        if (flags & SIDE_HIT_LEFT_WALL) test_right_wall = 0;
        if (flags & SIDE_HIT_RIGHT_WALL) test_left_wall = 0;
    }
    if (local_end.x > 0.0f) test_left_wall = 0;
    /* retail reloads local_end.x here */
    if (!(*(f32 *)&local_end > 0.0f)) test_right_wall = 0;
    below = h >= local_end.y;
    if (below) side_mask &= ~SIDE_ROAD;
    on_this_road = coli_counts_road(ctx, seg, id);
    if (!((-0.5f > local_start.x && -0.5f > local_end.x) || (0.5f < local_start.x && 0.5f < local_end.x))) {
        t = (local_start.y - h) / (local_start.y - local_end.y);
        if (local_start.y >= h && below && float_is_finite(t)) {
            seen |= SIDE_ROAD;
            if (front_hit->flags == 0 || t < front_hit->t) hit = SIDE_ROAD;
        } else if (local_start.y >= local_end.y) {
            if (t <= 1.0f && 0.0f <= t && float_is_finite(t)) {
                seen |= SIDE_ROAD;
                if (front_hit->flags == 0 || t < front_hit->t) hit = SIDE_ROAD;
            }
        } else if (has_ctx && !on_this_road) {
            if (t <= 1.0f && 0.0f <= t && float_is_finite(t)) {
                seen |= SIDE_ROAD_BACK;
                if (back_hit->flags == 0 || t < back_hit->t) hit = SIDE_ROAD_BACK;
            }
        }
    }
    if (on_this_road && below && !FLAG_BIT(hit, 29 /* SIDE_ROAD */)) {
        seen |= SIDE_ROAD;
        if (front_hit->flags == 0) {
            hit = SIDE_ROAD;
            t = 0.0f;
        }
    }
    if (has_ctx && hit == 0) {
        allowed = on_this_road;
        if (!allowed) allowed = !(h >= local_start.y);
        if (!allowed || coli_counts_surface(ctx, seg, id, 29)) {
            if (!below) {
                seen |= SIDE_ROAD_BACK;
                if (back_hit->flags == 0) {
                    hit = SIDE_ROAD_BACK;
                    t = 0.0f;
                }
            }
        }
    }
    if (hit != 0) {
        ColiContact *c;

        if (FLAG_BIT(hit, 25 /* SIDE_ROAD_BACK */)) {
            c = back_hit;
        } else {
            c = front_hit;
        }
        psvec_sub_scale_add(&local_end, &local_start, t, &delta, &hit_point);
        if (PPC_FABS(hit_point.x) <= 0.5 ||
            (!FLAG_BIT(hit, 25 /* SIDE_ROAD_BACK */) && (search_flags & COLI_ROAD_FROM_BEHIND) && on_this_road &&
                ((hit_point.x > 0.0f && (seg->flags & ROAD_RIGHT_WALL) &&
                     BIT_TEST_MSB(ctx->prev->masks[ctx->cur->count], 1)) ||
                    (hit_point.x <= 0.0f && (seg->flags & ROAD_LEFT_WALL) &&
                        BIT_TEST_MSB(ctx->prev->masks[ctx->cur->count], 0))))) {
            psvec_sub_scale_add(end, start, t, &delta, &c->point);
            if (FLAG_BIT(hit, 25 /* SIDE_ROAD_BACK */)) {
                zero = 0.0f;
                c->normal.x = -av_system_mathutil_data->mtxA[0][1];
                c->normal.y = -av_system_mathutil_data->mtxA[1][1];
                c->normal.z = -av_system_mathutil_data->mtxA[2][1];
                depth = -(local_end.y - h);
                if (depth < zero) {
                    coli_get_axis_y(&c->correction, depth);
                } else {
                    c->correction.x = zero;
                    c->correction.y = zero;
                    c->correction.z = zero;
                }
            } else {
                zero = 0.0f;
                c->normal.x = av_system_mathutil_data->mtxA[0][1];
                c->normal.y = av_system_mathutil_data->mtxA[1][1];
                c->normal.z = av_system_mathutil_data->mtxA[2][1];
                depth = -(local_end.y - h);
                if (depth > zero) {
                    coli_get_axis_y(&c->correction, depth);
                } else {
                    c->correction.x = zero;
                    c->correction.y = zero;
                    c->correction.z = zero;
                }
            }
            c->t = t;
            c->flags = ROAD_MODULATED;
            c->branch = game_scene_work->coli.branch;
            c->sect = game_scene_work->coli.sect;
            c->ratio = game_scene_work->coli.ratio;
            c->link = ctx != NULL ? &ctx->cur->masks[ctx->cur->count] : NULL;
        } else {
            hit = 0;
            seen = 0;
        }
        if (FLAG_BIT(hit, 25 /* SIDE_ROAD_BACK */)) {
            hit = 0;
            side_mask = 0;
        }
    }
    if (seg->flags & ROAD_LEFT_WALL) {
        CourseTrackCurves *child = seg->curves;
        mathutil_mtxA_push();
        saved_end_y = local_end.y;
        saved_start_y = local_start.y;
        lift = child->keys[7] != NULL ? child->keys[7]->value : seg->pos.y;
        lift *= scale->y;
        mathutil_mtxA_translate_y(lift);
        local_end.y -= lift;
        local_start.y -= lift;
        if (-0.5f >= local_end.x) side_mask &= ~SIDE_LEFT_WALL;
        if (test_left_wall) {
            if (coli_test_road_wall(end, start, &local_end, &local_start, seg, &scale->x, ctx, id, &side_mask, !FLAG_BIT(hit, 29 /* SIDE_ROAD */), 1.0f)) {
                hit |= 0x80000000;
            }
        }
        mathutil_mtxA_pop();
        local_end.y = saved_end_y;
        local_start.y = saved_start_y;
    }
    if (seg->flags & ROAD_RIGHT_WALL) {
        CourseTrackCurves *child = seg->curves;
        lift2 = child->keys[7] != NULL ? child->keys[7][child->counts[7] - 1].value : seg->pos.y;
        lift2 *= scale->y;
        mathutil_mtxA_translate_y(lift2);
        local_end.y -= lift2;
        local_start.y -= lift2;
        if (0.5f <= local_end.x) side_mask &= ~SIDE_RIGHT_WALL;
        if (test_right_wall) {
            if (coli_test_road_wall(end, start, &local_end, &local_start, seg, &scale->x, ctx, id, &side_mask, !FLAG_BIT(hit, 29 /* SIDE_ROAD */), -1.0f)) {
                hit |= 0x40000000;
            }
        }
    }
    if (game_scene_work->coli.num_volumes < 3) game_scene_work->coli.num_volumes++;
    if (ctx != NULL) {
        u32 hit2 = hit & ~0x02000000;
        u32 seen2 = seen & ~0x02000000;
        ctx->cur->segments[ctx->cur->count] = seg;
        ctx->cur->widths[ctx->cur->count] = scale->x;
        ctx->cur->masks[ctx->cur->count] = seg->flags | (FLAG_BIT(hit, 25 /* SIDE_ROAD_BACK */) ? 4 : 0);
        if (side_mask != 0 || hit2 != 0 || seen2 != 0) {
            ctx->cur->masks[ctx->cur->count] |= seen2 | (side_mask | hit2) | 0x10000000;
        }
        if (FLAG_BIT(hit2, 31)) {
            ctx->cur->masks[ctx->cur->count] &= ~SIDE_HIT_WALLS;
            ctx->cur->masks[ctx->cur->count] |= SIDE_HIT_LEFT_WALL;
        } else if (FLAG_BIT(hit2, 30)) {
            ctx->cur->masks[ctx->cur->count] &= ~SIDE_HIT_WALLS;
            ctx->cur->masks[ctx->cur->count] |= SIDE_HIT_RIGHT_WALL;
        }
        ctx->cur->ids[ctx->cur->count] = id;
        if (ctx->cur->count < 3) ctx->cur->count++;
    }
}

#undef LC
/* fzgx:end coli_test_modulated_road */

/* fzgx:begin coli_test_modulated_road_tilted_walls */
/* the current matrix (mtxA) lives in the locked cache */

/* retail evaluates the float argument first; the definition passes it through unnamed */

/* both points in the current frame, x divided by scale[0] */

static inline void coli_tilted_walls_to_local(Vec3 *a, Vec3 *b, Vec3 *pa,
    Vec3 *pb, f32 *scale)
{
    mathutil_mtxA_push();
    mathutil_mtxA_rigid_invert();
    mathutil_mtxA_tf_point(a, pa);
    pa->x = pa->x / scale[0];
    mathutil_mtxA_tf_point(b, pb);
    pb->x = pb->x / scale[0];
    mathutil_mtxA_pop();
}

static inline s16 coli_tilted_walls_slope_angle(CourseTrackCurves *cfg, f32 at, f32 *scale, f32 span)
{
    if (cfg->keys[TRACK_POS_Y] != NULL) {
        f32 k = bg_curve_eval_slope(at, cfg->counts[TRACK_POS_Y], cfg->keys[TRACK_POS_Y]);
        return mathutil_atan(k * (scale[1] * span / scale[0]));
    }
    return 0;
}

static inline int coli_tilted_walls_match(TrackQuery *ctx, CourseTrackNode *wall, int id)
{
    s32 index;
    s32 count;
    u32 flags;
    u32 needed;

    if (ctx == NULL) {
        return 0;
    }
    index = ctx->cur->count;
    count = ctx->prev->count;
    flags = ctx->prev->masks[index];
    if (count <= index || !BIT_TEST_MSB(flags, 2)) {
        if (game_scene_work->coli.match_any_branch == 0) {
            return 0;
        }
        for (index = 0; index < count; index++) {
            flags = ctx->prev->masks[index];
            if (BIT_TEST_MSB(flags, 2)) {
                break;
            }
        }
        if (index >= count) {
            return 0;
        }
    }
    if (flags & (COLI_ROAD_MARKS | COLI_KEEP_FRAMES | COLI_ROAD_FROM_BEHIND)) {
        flags |= COLI_ROAD_MARKS | COLI_KEEP_FRAMES | COLI_ROAD_FROM_BEHIND;
    }
    needed = wall->flags & (ROAD_MODULATED | ROAD_CAPSULE | ROAD_OPEN_CYLINDER | ROAD_CYLINDER | ROAD_FLAT);
    if (needed == (needed & flags)) {
        if (ctx->prev->segments[index] == wall ||
            coli_is_sect_range_joined_within(ctx->prev->ids[index], id, stcoli_data->segment_count, 200.0f)) {
            return 1;
        }
    }
    return 0;
}

static inline void coli_tilted_walls_axis_y(Vec3 *out, f32 depth)
{
    f32 x, y, z;
    x = LC_MTXA[0][1];
    y = LC_MTXA[1][1];
    z = LC_MTXA[2][1];
    x *= depth;
    y *= depth;
    z *= depth;
    out->x = x;
    out->y = y;
    out->z = z;
}

static inline f32 coli_tilted_walls_first_pos_y(CourseTrackNode *wall)
{
    if (wall->curves->keys[TRACK_POS_Y] != NULL) {
        return wall->curves->keys[TRACK_POS_Y][0].value;
    }
    return wall->pos.y;
}

static inline f32 coli_tilted_walls_last_pos_y(CourseTrackNode *wall)
{
    CourseTrackCurves *cfg = wall->curves;

    if (cfg->keys[TRACK_POS_Y] != NULL) {
        return cfg->keys[TRACK_POS_Y][cfg->counts[TRACK_POS_Y] - 1].value;
    }
    return wall->pos.y;
}

void coli_test_modulated_road_tilted_walls(Vec3 *end_pos, Vec3 *start_pos, u32 flags, CourseTrackNode *wall, f32 *scale,
    TrackQuery *ctx, CurveCache *curve_cache, int id, f32 time) {
    int on_this_road;
    s32 use_own;
    u32 hit;
    u32 seen;
    ColiContact *contact1;
    ColiContact *contact0;
    s32 left;
    s32 right;
    s32 below;
    SceneWork *mgr;
    CourseTrackCurves *cfg;
    BackgroundCurveKey *keys;
    ColiContact *contact;
    Vec3 end_local;
    Vec3 start_local;
    Vec3 move;
    Vec3 hit_point;
    s32 has_ctx;
    s32 inside;
    s32 side;
    s32 done_left;
    s32 done_right;
    u32 mask;
    s16 angle_left;
    s16 angle_right;
    f32 h;
    f32 key_time;
    f32 span;
    f32 start;
    f32 end;
    f32 t;
    f32 depth;
    u32 hit_rest;
    u32 seen_rest;

    use_own = 0;
    if (game_scene_work->coli.ctx != NULL && (flags & (COLI_KEEP_FRAMES | COLI_ROADSIDE)) == 0) {
        use_own = 1;
    }
    mask = ~0x1FFFFFFFU;
    hit = 0;
    seen = 0;
    coli_enter_node(flags, wall, (void *)scale, curve_cache, time);
    has_ctx = ctx != NULL;
    if (wall->curves->keys[TRACK_POS_Y] != NULL) {
        keys = wall->curves->keys[TRACK_POS_Y];
        start = keys[0].time;
        end = keys[wall->curves->counts[TRACK_POS_Y] - 1].time;
        span = end - start;
    }
    done_right = 0;
    mgr = game_scene_work;
    done_left = 0;
    angle_left = 0;
    contact1 = &mgr->coli.hits[1];
    angle_right = 0;
    contact0 = &mgr->coli.hits[0];
    coli_tilted_walls_to_local(end_pos, start_pos, &end_local, &start_local, scale);

    left = (flags & COLI_WALLS) && (wall->flags & ROAD_LEFT_WALL);
    right = (flags & COLI_WALLS) && (wall->flags & ROAD_RIGHT_WALL);
    side = end_local.x > 0.0f;
    if (side) {
        left = 0;
    }
    if (!side) {
        right = 0;
    }

    cfg = wall->curves;
    keys = cfg->keys[TRACK_POS_Y];
    if (keys != NULL) {
        if (flags & COLI_SECT_OF_MIDDLE) {
            key_time = 0.5f * (start_local.x + end_local.x);
        } else if (flags & COLI_SECT_OF_START) {
            key_time = start_local.x;
        } else {
            key_time = end_local.x;
        }
        key_time = start + ((0.5f + key_time) * span);
        if (end < key_time) {
            h = keys[cfg->counts[TRACK_POS_Y] - 1].value + (keys[cfg->counts[TRACK_POS_Y] - 1].tanIn * (key_time - end));
        } else {
            h = bg_curve_eval(key_time, cfg->counts[TRACK_POS_Y], keys);
        }
    } else {
        h = wall->pos.y;
    }
    h *= scale[1];
    below = h >= end_local.y;
    if (below) {
        mask &= ~SIDE_ROAD;
    }

    on_this_road = coli_tilted_walls_match(use_own ? game_scene_work->coli.ctx : ctx, wall, id);

    if (!((-0.5f > start_local.x && -0.5f > end_local.x) || (0.5f < start_local.x && 0.5f < end_local.x))) {
        t = (start_local.y - h) / (start_local.y - end_local.y);
        if (start_local.y >= h && below && float_is_finite(t)) {
            seen |= SIDE_ROAD;
            if (contact1->flags == 0 || t < contact1->t) {
                hit = SIDE_ROAD;
            }
        } else if (start_local.y >= end_local.y) {
            if (t <= 1.0f && 0.0f <= t && float_is_finite(t)) {
                seen |= SIDE_ROAD;
                if (contact1->flags == 0 || t < contact1->t) {
                    hit = SIDE_ROAD;
                }
            }
        } else if (has_ctx && !on_this_road && t <= 1.0f && 0.0f <= t && float_is_finite(t)) {
            seen |= SIDE_ROAD_BACK;
            if (contact0->flags == 0 || t < contact0->t) {
                hit = SIDE_ROAD_BACK;
            }
        }
    }

    if (on_this_road && below && !FLAG_BIT(hit, 29 /* SIDE_ROAD */)) {
        seen |= SIDE_ROAD;
        if (contact1->flags == 0) {
            hit = SIDE_ROAD;
            t = 0.0f;
        }
    }
    if (has_ctx && hit == 0) {
        s32 blocked = on_this_road;
        if (!blocked) {
            blocked = !(h >= start_local.y);
        }
        if (!blocked || coli_counts_surface(ctx, wall, id, 29)) {
            if (!below) {
                seen |= SIDE_ROAD_BACK;
                if (contact0->flags == 0) {
                    hit = SIDE_ROAD_BACK;
                    t = 0.0f;
                }
            }
        }
    }

    if (hit != 0) {
        if (FLAG_BIT(hit, 25 /* SIDE_ROAD_BACK */)) {
            contact = contact0;
        } else {
            contact = contact1;
        }
        psvec_sub_scale_add(&end_local, &start_local, t, &move, &hit_point);
        inside = PPC_FABS(hit_point.x) <= 0.5;
        if (inside ||
            (on_this_road &&
                ((!use_own && !FLAG_BIT(hit, 25 /* SIDE_ROAD_BACK */) && (flags & COLI_ROAD_FROM_BEHIND) &&
                     ((hit_point.x > 0.0f && right && BIT_TEST_MSB(ctx->prev->masks[ctx->cur->count], 1)) ||
                         (hit_point.x <= 0.0f && left && BIT_TEST_MSB(ctx->prev->masks[ctx->cur->count], 0)))) ||
                    (use_own &&
                        ((hit_point.x > 0.0f && right && BIT_TEST_MSB(game_scene_work->coli.ctx->cur->masks[0], 1)) ||
                            (hit_point.x <= 0.0f && left && BIT_TEST_MSB(game_scene_work->coli.ctx->cur->masks[0], 0))))))) {
            psvec_sub_scale_add(end_pos, start_pos, t, &move, &contact->point);
            if (!inside) {
                mathutil_mtxA_push();
                if (hit_point.x > 0.0f) {
                    done_right = 1;
                    angle_right = coli_tilted_walls_slope_angle(wall->curves, main_float_max, scale, span);
                    if (angle_right != 0) {
                        mathutil_mtxA_rotate_z(angle_right);
                    }
                } else {
                    done_left = 1;
                    angle_left = coli_tilted_walls_slope_angle(wall->curves, 0.0f, scale, span);
                    if (angle_left != 0) {
                        mathutil_mtxA_rotate_z(angle_left);
                    }
                }
            }
            if (FLAG_BIT(hit, 25 /* SIDE_ROAD_BACK */)) {
                contact->normal.x = -av_system_mathutil_data->mtxA[0][1];
                contact->normal.y = -av_system_mathutil_data->mtxA[1][1];
                contact->normal.z = -av_system_mathutil_data->mtxA[2][1];
                depth = -(end_local.y - h);
                if (depth < 0.0f) {
                    coli_tilted_walls_axis_y(&contact->correction, depth);
                } else {
                    contact->correction.x = 0.0f;
                    contact->correction.y = 0.0f;
                    contact->correction.z = 0.0f;
                }
            } else {
                contact->normal.x = av_system_mathutil_data->mtxA[0][1];
                contact->normal.y = av_system_mathutil_data->mtxA[1][1];
                contact->normal.z = av_system_mathutil_data->mtxA[2][1];
                depth = -(end_local.y - h);
                if (depth > 0.0f) {
                    coli_tilted_walls_axis_y(&contact->correction, depth);
                } else {
                    contact->correction.x = 0.0f;
                    contact->correction.y = 0.0f;
                    contact->correction.z = 0.0f;
                }
            }
            if (!inside) {
                mathutil_mtxA_pop();
            }
            contact->t = t;
            contact->flags = ROAD_MODULATED;
            contact->branch = game_scene_work->coli.branch;
            contact->sect = game_scene_work->coli.sect;
            contact->ratio = game_scene_work->coli.ratio;
            contact->link = ctx != NULL ? &ctx->cur->masks[ctx->cur->count] : NULL;
            if (use_own) {
                right = 0;
                left = 0;
            }
        } else {
            hit = 0;
            seen = 0;
        }
        if (FLAG_BIT(hit, 25 /* SIDE_ROAD_BACK */)) {
            hit = 0;
            mask = 0;
        }
    }

    if (left) {
        f32 dy;
        f32 dx0;
        f32 dx1;

        t = coli_tilted_walls_first_pos_y(wall);
        if (!done_left) {
            angle_left = coli_tilted_walls_slope_angle(wall->curves, 0.0f, scale, span);
        }
        mathutil_mtxA_push();
        dy = t * scale[1];
        mathutil_mtxA_translate_y(dy);
        dx0 = -0.5f * scale[0];
        mathutil_mtxA_translate_x(dx0);
        if (angle_left != 0) {
            mathutil_mtxA_rotate_z(angle_left);
        }
        dx1 = 0.5f * scale[0];
        mathutil_mtxA_translate_x(dx1);
        coli_tilted_walls_to_local(end_pos, start_pos, &end_local, &start_local, scale);
        if (-0.5f >= end_local.x) {
            mask &= ~SIDE_LEFT_WALL;
        }
        if (coli_test_road_wall(end_pos, start_pos, &end_local, &start_local, wall, scale, ctx, id, &mask, !FLAG_BIT(hit, 29 /* SIDE_ROAD */), 1.0f)) {
            hit |= 0x80000000;
        }
        mathutil_mtxA_pop();
    }

    if (right) {
        f32 dy;
        f32 dx0;
        f32 dx1;

        t = coli_tilted_walls_last_pos_y(wall);
        if (!done_right) {
            angle_right = coli_tilted_walls_slope_angle(wall->curves, main_float_max, scale, span);
        }
        mathutil_mtxA_push();
        dy = t * scale[1];
        mathutil_mtxA_translate_y(dy);
        dx0 = 0.5f * scale[0];
        mathutil_mtxA_translate_x(dx0);
        if (angle_right != 0) {
            mathutil_mtxA_rotate_z(angle_right);
        }
        dx1 = -0.5f * scale[0];
        mathutil_mtxA_translate_x(dx1);
        coli_tilted_walls_to_local(end_pos, start_pos, &end_local, &start_local, scale);
        if (0.5f <= end_local.x) {
            mask &= ~SIDE_RIGHT_WALL;
        }
        if (coli_test_road_wall(end_pos, start_pos, &end_local, &start_local, wall, scale, ctx, id, &mask, !FLAG_BIT(hit, 29 /* SIDE_ROAD */), -1.0f)) {
            hit |= 0x40000000;
        }
        mathutil_mtxA_pop();
    }

    if (ctx != NULL) {
        hit_rest = hit & ~0x02000000;
        seen_rest = seen & ~0x02000000;
        ctx->cur->segments[ctx->cur->count] = wall;
        ctx->cur->widths[ctx->cur->count] = scale[0];
        ctx->cur->masks[ctx->cur->count] = wall->flags | (FLAG_BIT(hit, 25 /* SIDE_ROAD_BACK */) ? 4 : 0);
        if (mask != 0 || hit_rest != 0 || seen_rest != 0) {
            ctx->cur->masks[ctx->cur->count] |= seen_rest | (mask | hit_rest) | 0x10000000;
        }
        ctx->cur->ids[ctx->cur->count] = id;
        if (ctx->cur->count < 3) {
            ctx->cur->count++;
        }
    }
}

/* fzgx:end coli_test_modulated_road_tilted_walls */

/* fzgx:begin coli_test_cylinder_road */
static inline f32 coli_dot_xy(Vec3 *a, Vec3 *b)
{
    return (a->x * b->x) + (a->y * b->y);
}

void coli_test_cylinder_road(Vec3 *end, Vec3 *start, u32 flags, CourseTrackNode *node, Vec3 *node_scale, TrackQuery *ctx, CurveCache *curve_cache,
    s32 sect, f32 time) {
    Vec3 end_local;
    s32 test2;
    Vec3 start_local;
    Vec3 end_unscaled;
    Vec3 move;
    Vec3 hit_point;
    u32 found;
    Vec3 push_dir;
    u32 crossed;
    s32 radial;
    s32 bit0;
    ColiContact *second;
    s32 circle;
    ColiContact *contact;
    s32 behind;
    s32 allowed[2];
    s32 out;
    s16 angle;
    s16 course;
    u32 bit21;
    SceneWork *scene;
    u32 mask;
    f32 sign;
    f32 t;
    f32 a;
    f32 b;
    f32 c;
    f32 root;
    f32 len2;
    f32 depth;
    f32 dist;

    mask = SIDE_ROAD;
    found = 0;
    crossed = 0;
    coli_enter_node(flags, node, node_scale, curve_cache, time);
    bit0 = node->flags & ROAD_OUTSIDE;
    test2 = 0;
    if (ctx != 0 && bit0 == 0) test2 = 1;
    bit21 = flags & COLI_ROAD_MARKS;
    circle = 0;
    if (bit21 != 0 && PPC_FABS(node_scale->y / node_scale->x - 1.0f) < 0.01f) circle = 1;
    radial = circle;
    mathutil_mtxA_push();
    mathutil_mtxA_rigid_invert();
    mathutil_mtxA_tf_point(start, &start_local);
    if (circle) {
        if (bit0) {
            end_local.x = 0.0f;
            end_local.y = 0.0f;
            end_local.z = 0.0f;
        } else {
            len2 = (start_local.x * start_local.x) + (start_local.y * start_local.y);
            if (len2 < 1.0f) {
                radial = 0;
            } else {
                f32 r = mathutil_rsqrt(len2);
                end_local.x = start_local.x + (2000.0f * (start_local.x * r));
                end_local.y = start_local.y + (2000.0f * (start_local.y * r));
                end_local.z = 0.0f;
            }
        }
    }
    start_local.x /= node_scale->x;
    start_local.y /= node_scale->y;
    if (!radial) mathutil_mtxA_tf_point(end, &end_local);
    end_unscaled = end_local;
    end_local.x /= node_scale->x;
    end_local.y /= node_scale->y;
    mathutil_mtxA_pop();
    second = &game_scene_work->coli.hits[1];
    contact = &game_scene_work->coli.hits[0];
    sign = bit0 ? 1.0f : -1.0f;
    psvec_sub_vec3(&end_local, &start_local, &move);
    behind = !(sign * ((end_local.x * end_local.x) + (end_local.y * end_local.y) - 0.25f) >= 0.0f);
    if (behind) FLAG_CLEAR(mask, 29);
    allowed[0] = coli_counts_surface(ctx, node, sect, 2);
    a = coli_dot_xy(&move, &move);
    b = coli_dot_xy(&move, &start_local);
    c = coli_dot_xy(&start_local, &start_local) - 0.25f;
    if ((b * b) - (a * c) >= 0.0f) {
        root = mathutil_sqrt((b * b) - (a * c));
        if (float_is_finite(root)) {
            root = sign * root;
            t = -(b + root) / a;
            if (0.0f <= t && t <= 1.0f && float_is_finite(t)) {
                crossed |= 0x20000000;
                if (second->flags == 0 || t < second->t) found = 0x20000000;
            }
            if (test2 && !allowed[0] && !FLAG_BIT(found, 29)) {
                t = -(b - root) / a;
                if (0.0f <= t && t <= 1.0f && float_is_finite(t)) {
                    crossed |= 0x02000000;
                    if (contact->flags == 0 || t < contact->t) found = 0x02000000;
                }
            }
        }
    }
    if (allowed[0] && behind && !FLAG_BIT(found, 29) && (flags & COLI_ROAD_FROM_BEHIND)) {
        crossed |= 0x20000000;
        if (second->flags == 0) {
            found = 0x20000000;
            t = 0.0f;
        }
    }
    out = allowed[0];
    if (!out) out = sign * ((start_local.x * start_local.x) + (start_local.y * start_local.y) - 0.25f) >= 0.0f;
    if (test2 && found == 0 && (!out || (allowed[1] = coli_counts_surface(ctx, node, sect, 29))) && !behind && (flags & COLI_ROAD_FROM_BEHIND)) {
        crossed |= 0x02000000;
        if (contact->flags == 0) {
            found = 0x02000000;
            t = 0.0f;
        }
    }
    if (FLAG_BIT(found, 29) && !bit0 && (flags & COLI_START_ON_ROAD_SIDE) && !out) found &= ~SIDE_ROAD;
    if (found != 0) {
        psvec_scale_add(&start_local, &move, t, &hit_point);
        if (FLAG_BIT(found, 25)) {
            sign = -sign;
            bit0 = !bit0;
            mask = 0;
            found = 0;
        } else {
            contact = second;
        }
        if (radial) {
            mathutil_mtxA_tf_point(&end_unscaled, &game_scene_work->scratchVec);
            psvec_sub_scale_add(&game_scene_work->scratchVec, start, t, &push_dir, &contact->point);
        } else {
            psvec_sub_scale_add(end, start, t, &push_dir, &contact->point);
        }
        contact->normal.x = push_dir.x = sign * hit_point.x;
        contact->normal.y = push_dir.y = sign * hit_point.y;
        contact->normal.z = push_dir.z = 0.0f;
        mathutil_mtxA_tf_vec(&contact->normal, &contact->normal);
        mathutil_vec_normalize_len(&contact->normal);
        depth = sign * (0.5f - mathutil_sqrt((end_local.x * end_local.x) + (end_local.y * end_local.y)));
        if (depth > 0.0f) {
            mathutil_vec_set_len(depth, &push_dir, &push_dir);
            push_dir.x *= node_scale->x;
            push_dir.y *= node_scale->y;
            mathutil_mtxA_tf_vec(&push_dir, &contact->correction);
        } else {
            contact->correction.x = 0.0f;
            contact->correction.y = 0.0f;
            contact->correction.z = 0.0f;
        }
        if (radial) {
            dist = vec3_distance(start, &contact->point);
            t = dist / vec3_distance(start, end);
            if (!float_is_finite(t)) t = 0.0f;
        }
        contact->t = t;
        contact->flags = bit0 ? ROAD_CYLINDER | ROAD_OUTSIDE : ROAD_CYLINDER;
        contact->branch = game_scene_work->coli.branch;
        contact->sect = game_scene_work->coli.sect;
        contact->ratio = game_scene_work->coli.ratio;
        contact->link = ctx != 0 ? &ctx->cur->masks[ctx->cur->count] : 0;
    }
    if (found != 0 && bit21 != 0) {
        course = stage_get_course_id();
        if (course == COURSE_CYLINDER_WAVE) {
            if ((game_scene_work->coli.sect >= 20 && game_scene_work->coli.sect <= 21) || (game_scene_work->coli.sect == 19 && 0.8f <= game_scene_work->coli.ratio) || (game_scene_work->coli.sect == 22 && 0.32f >= game_scene_work->coli.ratio)) {
                angle = mathutil_atan2(start_local.y, start_local.x);
                if (angle >= 0x1800 && angle <= 0x6800) game_scene_work->coli.surface_flags = ROAD_MARK_PIT;
            } else {
                scene = game_scene_work;
                if (game_scene_work->coli.branch == 2 && ((game_scene_work->coli.sect >= 38 && scene->coli.sect <= 39) || (game_scene_work->coli.sect == 40 && 0.877f >= game_scene_work->coli.ratio))) {
                    angle = mathutil_atan2(start_local.y, start_local.x);
                    if (angle >= 0x1800 && angle <= 0x6800) game_scene_work->coli.surface_flags = ROAD_MARK_PIT;
                }
            }
        } else if (course == COURSE_SPIRAL) {
            if (game_scene_work->coli.sect >= 91 && game_scene_work->coli.sect <= 102) {
                u16 uangle = mathutil_atan2(start_local.y, start_local.x);
                if (uangle >= 0x6000 && uangle <= 0xA000) game_scene_work->coli.surface_flags = ROAD_MARK_PIT;
            }
        }
    }
    if (ctx != 0) {
        u32 rest = crossed & ~0x02000000;
        ctx->cur->segments[ctx->cur->count] = node;
        ctx->cur->widths[ctx->cur->count] = node_scale->x;
        ctx->cur->masks[ctx->cur->count] = node->flags | (FLAG_BIT(crossed, 25) ? 4 : 0);
        if (mask != 0 || found != 0 || rest != 0) {
            ctx->cur->masks[ctx->cur->count] |= 0xF0000000;
        }
        ctx->cur->ids[ctx->cur->count] = sect;
        if (ctx->cur->count < 3) ctx->cur->count++;
    }
}
/* fzgx:end coli_test_cylinder_road */

/* fzgx:begin coli_test_open_cylinder_road */
static inline f32 coli_open_cylinder_scale_y(CourseTrackNode *seg, f32 t)
{
    CourseTrackNode *src = seg->children;
    return src->curves->keys[TRACK_SCALE_Y] != NULL ? bg_curve_eval(t, src->curves->counts[TRACK_SCALE_Y], src->curves->keys[TRACK_SCALE_Y]) : src->scale.y;
}

void coli_test_open_cylinder_road(Vec3 *end, Vec3 *start, u32 flags, CourseTrackNode *node, Vec3 *node_scale, TrackQuery *ctx, CurveCache *curve_cache,
    s32 sect, f32 time) {
    Vec3 end_local;
    Vec3 start_local;
    Vec3 end_unscaled;
    Vec3 start_unscaled;
    Vec3 move;
    Vec3 hit_point;
    Vec3 sample;
    Vec3 push_dir;
    f32 sin_angle;
    f32 cos_angle;
    s32 test_back;
    ColiContact *target;
    s32 hit;
    s32 hit_inner;
    s32 radial;
    s32 edge;
    s32 outside;
    s32 flat;
    ColiContact *second;
    s32 circle;
    ColiContact *contact;
    s32 behind;
    s32 allowed[2];
    f32 ratio;
    f32 sign;
    f32 radius;
    f32 half;
    f32 a;
    f32 b;
    f32 t;
    f32 c;
    f32 root;
    f32 len2;
    f32 depth;
    f32 dist;
    f32 surface_y;
    f32 normal_x;
    f32 normal_y;

    radius = 0.5f;
    edge = 1;
    hit = 0;
    hit_inner = 0;
    if (node->child_count == 1) {
        half = coli_open_cylinder_scale_y(node, time);
        if (half < 0.0f) {
            half = 0.0f;
        } else if (half > 1.0f) {
            half = 1.0f;
        }
        mathutil_sin_cos_split((32768.0f * half), &sin_angle, &cos_angle);
        half = 0.5f * cos_angle;
    }
    coli_enter_node(flags, node, node_scale, curve_cache, time);
    outside = node->flags & ROAD_OUTSIDE;
    test_back = 0;
    if (ctx != 0 && outside == 0) test_back = 1;
    ratio = node_scale->y / node_scale->x;
    flat = ratio < 0.1f;
    circle = 0;
    if ((flags & COLI_ROAD_MARKS) && PPC_FABS(ratio - 1.0f) < 0.01f) circle = 1;
    radial = circle;
    mathutil_mtxA_push();
    mathutil_mtxA_rigid_invert();
    mathutil_mtxA_tf_point(start, &start_local);
    if (circle) {
        if (outside) {
            end_local.x = 0.0f;
            end_local.y = 0.0f;
            end_local.z = 0.0f;
        } else {
            len2 = (start_local.x * start_local.x) + (start_local.y * start_local.y);
            if (len2 < 1.0f) {
                radial = 0;
            } else {
                f32 r = mathutil_rsqrt(len2);
                end_local.x = start_local.x + (2000.0f * (start_local.x * r));
                end_local.y = start_local.y + (2000.0f * (start_local.y * r));
                end_local.z = 0.0f;
            }
        }
    }
    start_unscaled = start_local;
    start_local.x /= node_scale->x;
    start_local.y /= node_scale->y;
    if (!radial) mathutil_mtxA_tf_point(end, &end_local);
    end_unscaled = end_local;
    end_local.x /= node_scale->x;
    end_local.y /= node_scale->y;
    mathutil_mtxA_pop();
    second = &game_scene_work->coli.hits[1];
    contact = &game_scene_work->coli.hits[0];
    sign = outside ? 1.0f : -1.0f;
    psvec_sub_vec3(&end_local, &start_local, &move);
    behind = !(sign * (coli_dot_xy(&end_local, &end_local) - 0.25f) >= 0.0f);
    if (behind) edge = 0;
    allowed[0] = coli_counts_surface(ctx, node, sect, 2);
    if (flat) {
        radius = 0.5f + (10.0f * (game_scene_work->coli.half_width / node_scale->x)) * (0.1f - node_scale->y / node_scale->x);
        if (flags & COLI_SECT_OF_MIDDLE) {
            mathutil_vec_lerp(&end_unscaled, &start_unscaled, &sample, 0.5f);
        } else if (flags & COLI_SECT_OF_START) {
            sample = start_unscaled;
        } else {
            sample = end_unscaled;
        }
        surface_y = PPC_FABS(sample.x) / (0.5f * node_scale->x);
        if (surface_y > 1.0f) surface_y = 1.0f;
        surface_y = sign * (0.5f * node_scale->y) * mathutil_sqrt(1.0f - (surface_y * surface_y));
        if (surface_y >= end_unscaled.y) edge = 0;
        if (PPC_FABS(sample.x) <= radius * node_scale->x) {
            t = (start_unscaled.y - surface_y) / (start_unscaled.y - end_unscaled.y);
            if (start_unscaled.y >= end_unscaled.y) {
                if (0.0f <= t && t <= 1.0f && float_is_finite(t)) {
                    hit = 1;
                } else if (end_unscaled.y <= surface_y && surface_y <= start_unscaled.y) {
                    t = 0.0f;
                    hit = 1;
                }
            } else if (test_back && !allowed[0]) {
                if (0.0f <= t && t <= 1.0f && float_is_finite(t)) {
                    hit_inner = 1;
                } else if (end_unscaled.y >= surface_y && surface_y >= start_unscaled.y) {
                    t = 0.0f;
                    hit_inner = 1;
                }
            }
        }
    } else {
        a = (move.x * move.x) + (move.y * move.y);
        b = (move.x * start_local.x) + (move.y * start_local.y);
        c = coli_dot_xy(&start_local, &start_local) - 0.25f;
        if ((b * b) - (a * c) >= 0.0f) {
            root = mathutil_sqrt((b * b) - (a * c));
            if (float_is_finite(root)) {
                root = sign * root;
                t = -(b + root) / a;
                if (0.0f <= t && t <= 1.0f && (second->flags == 0 || t < second->t) && float_is_finite(t)) hit = 1;
                if (test_back && !hit && !allowed[0]) {
                    t = -(b - root) / a;
                    if (0.0f <= t && t <= 1.0f && (contact->flags == 0 || t < contact->t) && float_is_finite(t)) {
                        hit_inner = 1;
                    }
                }
            }
        }
        if (allowed[0] && behind && second->flags == 0 && !hit && (flags & COLI_ROAD_FROM_BEHIND)) {
            t = 0.0f;
            hit = 1;
            hit_inner = 0;
        }
        if (!allowed[0]) allowed[0] = sign * (coli_dot_xy(&start_local, &start_local) - 0.25f) >= 0.0f;
        if (test_back && !hit && (!allowed[0] || (allowed[1] = coli_counts_surface(ctx, node, sect, 29))) && !behind && contact->flags == 0 &&
            !hit_inner && (flags & COLI_ROAD_FROM_BEHIND)) {
            hit_inner = 1;
            t = 0.0f;
        }
    }
    if (hit_inner) hit = 1;
    psvec_scale_add(&start_local, &move, t, &hit_point);
    if (!flat && hit) {
        if (outside) {
            if (hit_point.y < half) {
                hit = 0;
                hit_inner = 0;
            } else if ((flags & COLI_START_ON_ROAD_SIDE) && start_local.y < half) {
                hit = 0;
                hit_inner = 0;
            }
        } else {
            f32 limit = -half;
            if (hit_point.y > limit) {
                hit = 0;
                hit_inner = 0;
            } else if (flags & COLI_START_ON_ROAD_SIDE) {
                if (start_local.y > limit) {
                    hit = 0;
                    hit_inner = 0;
                } else if (!allowed[0]) {
                    hit = 0;
                    hit_inner = 0;
                }
            }
        }
    }
    if (flat && -radius <= end_local.x && end_local.x <= radius && !outside && end_local.y > -half) edge = 1;
    if (hit) {
        if (hit_inner) {
            sign = -sign;
            target = contact;
            outside = !outside;
            hit = 0;
            edge = 0;
        } else {
            target = second;
        }
        if (radial) {
            mathutil_mtxA_tf_point(&end_unscaled, &game_scene_work->scratchVec);
            psvec_sub_scale_add(&game_scene_work->scratchVec, start, t, &push_dir, &target->point);
        } else {
            psvec_sub_scale_add(end, start, t, &push_dir, &target->point);
        }
        if (flat) {
            normal_x = 0.0f;
            normal_y = outside ? 1.0f : -1.0f;
        } else {
            normal_x = hit_point.x / node_scale->x;
            normal_y = hit_point.y / node_scale->y;
            if (!float_is_finite(normal_y)) {
                normal_x = 0.0f;
                normal_y = outside ? 1.0f : -1.0f;
            }
        }
        target->normal.x = push_dir.x = sign * normal_x;
        target->normal.y = push_dir.y = sign * normal_y;
        target->normal.z = push_dir.z = 0.0f;
        mathutil_mtxA_tf_vec(&target->normal, &target->normal);
        mathutil_vec_normalize_len(&target->normal);
        if (flat) {
            depth = surface_y - end_unscaled.y;
        } else {
            depth = sign * (radius - mathutil_sqrt(coli_dot_xy(&end_local, &end_local)));
        }
        if (depth > 0.0f) {
            mathutil_vec_set_len(depth, &push_dir, &push_dir);
            if (flat) {
                push_dir.x *= node_scale->x;
            } else {
                push_dir.x *= node_scale->x;
                push_dir.y *= node_scale->y;
            }
            mathutil_mtxA_tf_vec(&push_dir, &target->correction);
        } else {
            target->correction.x = 0.0f;
            target->correction.y = 0.0f;
            target->correction.z = 0.0f;
        }
        if (radial) {
            dist = vec3_distance(start, &target->point);
            t = dist / vec3_distance(start, end);
            if (!float_is_finite(t)) t = 0.0f;
        }
        target->t = t;
        target->flags = outside ? ROAD_OPEN_CYLINDER | ROAD_OUTSIDE : ROAD_OPEN_CYLINDER;
        target->branch = game_scene_work->coli.branch;
        target->sect = game_scene_work->coli.sect;
        target->ratio = game_scene_work->coli.ratio;
        target->link = ctx != 0 ? &ctx->cur->masks[ctx->cur->count] : 0;
    }
    if (ctx != 0) {
        ctx->cur->segments[ctx->cur->count] = node;
        ctx->cur->widths[ctx->cur->count] = node_scale->x;
        if (edge || hit) {
            ctx->cur->masks[ctx->cur->count] = node->flags | 0xF0000000;
        } else {
            ctx->cur->masks[ctx->cur->count] = node->flags;
        }
        if (hit_inner) ctx->cur->masks[ctx->cur->count] |= 4;
        ctx->cur->ids[ctx->cur->count] = sect;
        if (ctx->cur->count < 3) ctx->cur->count++;
    }
}
/* fzgx:end coli_test_open_cylinder_road */

/* fzgx:begin coli_test_capsule_road */
/* degrees to the s16 angle unit (the float converts at the call) */
#define COLI_DEG_TO_S16(deg) ((deg) * 65536.0f / 360.0f)

#define LC ((f32 *)LC_BASE)


static inline void coli_set_capsule_surface_flags(SceneWork *g)
{
    s32 n = g->coli.sect;
    if ((n >= 0x1E && n <= 0x45) ||
        (n == 0x5C && 0.5f <= g->coli.ratio) ||
        (n >= 0x5D && g->coli.sect <= 0x60) ||
        (n == 0x61 && 0.5f >= g->coli.ratio) ||
        (n >= 0x78 && g->coli.sect <= 0x8B)) {
        g->coli.surface_flags = ROAD_MARK_ICE;
    }
}

void coli_test_capsule_road(Vec3 *end, Vec3 *start, u32 flags, CourseTrackNode *seg, Vec3 *scale, TrackQuery *ctx, CurveCache *curve_cache, int id, f32 time)
{
    Vec3 end_local;
    Vec3 start_local;
    Vec3 hit_point;
    Vec3 move;
    Vec3 push_dir;
    Vec3 discard;
    f32 top;
    u32 near;
    s32 side;
    s32 flat_side;
    u32 outer;
    u32 edge;
    u32 hits;
    u32 kind;
    s32 behind;
    f32 bottom;
    ColiContact *contact;
    f32 diameter;
    f32 flat_width;
    s32 allowed;
    f32 sign;
    f32 quarter;
    f32 zero;
    f32 end_radial;
    f32 start_radial;
    f32 t;
    f32 b;
    f32 disc;
    f32 root;
    f32 cross_t;
    s32 flat_inside;
    s32 flat_found;
    f32 a;
    f32 depth;
    f32 side_offset;
    Vec3 edge_point;
    s32 found;
    s32 any;

    if (seg->flags & ROAD_OUTSIDE) {
        kind = ROAD_CAPSULE | ROAD_OUTSIDE;
        sign = 1.0f;
    } else {
        kind = ROAD_CAPSULE;
        sign = -1.0f;
    }
    outer = 0xF0000000;
    edge = 0xF0000000;
    hits = 0;
    coli_enter_node(flags, seg, scale, curve_cache, time);
    quarter = 0.25f;
    near = flags & COLI_ROAD_FROM_BEHIND;
    zero = 0.0f;
    flat_width = game_scene_work->coli.capsule_flat_width;
    diameter = game_scene_work->coli.capsule_diameter;
    for (side = 0; side <= 1; side++) {
        contact = &game_scene_work->coli.hits[1];
        found = 0;
        mathutil_mtxA_push();
        side_offset = flat_width * (side == 0 ? 0.5f : -0.5f);
        mathutil_mtxA_translate_x(side_offset);
        mathutil_mtxA_rigid_inv_tf_point(end, &end_local);
        end_local.x /= diameter;
        end_local.y /= diameter;
        mathutil_mtxA_rigid_inv_tf_point(start, &start_local);
        start_local.x /= diameter;
        start_local.y /= diameter;
        psvec_sub_vec3(&end_local, &start_local, &move);
        end_radial = (end_local.x * end_local.x) + (end_local.y * end_local.y) - quarter;
        start_radial = (start_local.x * start_local.x) + (start_local.y * start_local.y) - quarter;
        behind = sign * end_radial <= zero;
        if (behind) outer &= ~(0x80000000 >> side);
        if (end_radial > zero && start_radial > zero) edge &= ~(0x80000000 >> side);
        allowed = coli_counts_surface(ctx, seg, id, side);
        a = (move.x * move.x) + (move.y * move.y);
        b = (move.x * start_local.x) + (move.y * start_local.y);
        disc = (b * b) - (a * start_radial);
        if (disc >= zero) {
            root = mathutil_sqrt(disc);
            if (float_is_finite(root)) {
                t = -(b + (sign * root)) / a;
                if (zero <= t && t <= 1.0f) {
                    if (contact->flags == 0 || t < contact->t) {
                        if (float_is_finite(t)) found = 1;
                    }
                }
            }
        }
        if (allowed && !found && behind && contact->flags == 0 && near) {
            found = 1;
            t = zero;
        }
        if (found) {
            f32 x = start_local.x + (t * move.x);
            if (side == 0) {
                if (x < zero) found = 0;
            } else {
                if (x > zero) found = 0;
            }
        }
        if (found) {
            psvec_scale_add(&start_local, &move, t, &hit_point);
            psvec_sub_vec3(end, start, &push_dir);
            psvec_scale_add(start, &push_dir, t, &contact->point);
            contact->normal.x = push_dir.x = sign * hit_point.x;
            contact->normal.y = push_dir.y = sign * hit_point.y;
            contact->normal.z = push_dir.z = zero;
            mathutil_mtxA_tf_vec(&contact->normal, &contact->normal);
            mathutil_vec_normalize_len(&contact->normal);
            depth = sign * (0.5f - mathutil_sqrt((end_local.x * end_local.x) + (end_local.y * end_local.y)));
            if (depth > zero) {
                mathutil_vec_set_len(depth, &push_dir, &push_dir);
                push_dir.x *= diameter;
                push_dir.y *= diameter;
                mathutil_mtxA_tf_vec(&push_dir, &contact->correction);
            } else {
                contact->correction.x = zero;
                contact->correction.y = zero;
                contact->correction.z = zero;
            }
            contact->t = t;
            contact->flags = kind;
            contact->branch = game_scene_work->coli.branch;
            contact->sect = game_scene_work->coli.sect;
            contact->ratio = game_scene_work->coli.ratio;
            contact->link = ctx != NULL ? &ctx->cur->masks[ctx->cur->count] : NULL;
            hits |= 0x80000000 >> side;
        }
        mathutil_mtxA_pop();
    }
    top = 0.5f * diameter;
    zero = 0.0f;
    bottom = -0.5f * diameter;
    for (flat_side = 2; flat_side <= 3; flat_side++) {
        contact = &game_scene_work->coli.hits[1];
        flat_found = 0;
        mathutil_mtxA_push();
        if (flat_side == 3) mathutil_mtxA_rotate_z(COLI_DEG_TO_S16(180.0f));
        if (seg->flags & ROAD_OUTSIDE) {
            mathutil_mtxA_translate_y(top);
        } else {
            mathutil_mtxA_translate_y(bottom);
        }
        mathutil_mtxA_rigid_inv_tf_point(end, &end_local);
        end_local.x /= flat_width;
        mathutil_mtxA_rigid_inv_tf_point(start, &start_local);
        start_local.x /= flat_width;
        flat_inside = zero >= end_local.y;
        if (flat_inside) outer &= ~(0x80000000 >> flat_side);
        if ((zero < sign * end_local.y && zero < sign * start_local.y) || (-0.5f > end_local.x && -0.5f > start_local.x) || (0.5f < end_local.x && 0.5f < start_local.x)) {
            edge &= ~(0x80000000 >> flat_side);
        }
        allowed = coli_counts_surface(ctx, seg, id, flat_side);
        if (flat_inside && start_local.y >= zero) {
            if (!((-0.5f > start_local.x && -0.5f > end_local.x) || (0.5f < start_local.x && 0.5f < end_local.x))) {
                cross_t = start_local.y / (start_local.y - end_local.y);
                if (contact->flags == 0 || cross_t < contact->t) {
                    if (float_is_finite(cross_t)) flat_found = 1;
                }
            }
        }
        if (!flat_found && flat_inside && contact->flags == 0 && allowed && near) {
            flat_found = 1;
            cross_t = zero;
        }
        if (flat_found) {
            psvec_sub_scale_add(&end_local, &start_local, cross_t, &discard, &edge_point);
            if ((allowed && !(seg->flags & ROAD_OUTSIDE)) || (-0.5f <= edge_point.x && edge_point.x <= 0.5f)) {
                f32 depth2;

                psvec_sub_scale_add(end, start, cross_t, &discard, &contact->point);
                contact->normal.x = av_system_mathutil_data->mtxA[0][1];
                contact->normal.y = av_system_mathutil_data->mtxA[1][1];
                contact->normal.z = av_system_mathutil_data->mtxA[2][1];
                depth2 = -end_local.y;
                if (depth2 > zero) {
                    coli_get_axis_y(&contact->correction, depth2);
                } else {
                    contact->correction.x = zero;
                    contact->correction.y = zero;
                    contact->correction.z = zero;
                }
                contact->t = cross_t;
                contact->flags = kind;
                contact->branch = game_scene_work->coli.branch;
                contact->sect = game_scene_work->coli.sect;
                contact->ratio = game_scene_work->coli.ratio;
                contact->link = ctx != NULL ? &ctx->cur->masks[ctx->cur->count] : NULL;
                hits |= 0x80000000 >> flat_side;
            }
        }
        mathutil_mtxA_pop();
    }
    if (hits != 0 && (flags & COLI_ROAD_MARKS) && stage_get_course_id() == COURSE_METEOR_STREAM) {
        coli_set_capsule_surface_flags(game_scene_work);
    }
    if (!(seg->flags & ROAD_OUTSIDE)) {
        any = 0;
        if (FLAG_BIT(edge, 31) || FLAG_BIT(edge, 30) || (FLAG_BIT(edge, 29) && FLAG_BIT(edge, 28))) any = 1;
        if (any || hits != 0) {
            outer = 0xF0000000;
        } else {
            outer = 0;
        }
    }
    if (ctx != NULL) {
        ctx->cur->segments[ctx->cur->count] = seg;
        ctx->cur->widths[ctx->cur->count] = scale->x;
        if ((outer | hits) != 0) {
            ctx->cur->masks[ctx->cur->count] = seg->flags | (outer | hits);
        } else {
            ctx->cur->masks[ctx->cur->count] = seg->flags;
        }
        ctx->cur->ids[ctx->cur->count] = id;
        if (ctx->cur->count < 3) ctx->cur->count++;
    }
}

#undef LC
/* fzgx:end coli_test_capsule_road */

/* fzgx:begin coli_get_trigger_area_flags */
static inline u32 coli_calc_area_flags(Vec3 *pos, u32 mask, CourseVolume *vol, s32 count) {
    s32 i;
    u32 result;
    Vec3 local;

    result = 0;
    for (i = 0; i < count; i++, vol++) {
        if (vol->flags & mask) {
            mathutil_mtxA_from_translate(&vol->pos);
            if (vol->rot_z) {
                mathutil_mtxA_rotate_z(vol->rot_z);
            }
            if (vol->rot_y) {
                mathutil_mtxA_rotate_y(vol->rot_y);
            }
            if (vol->rot_x) {
                mathutil_mtxA_rotate_x(vol->rot_x);
            }
            mathutil_mtxA_rigid_inv_tf_point(pos, &local);
            if (PPC_FABS(local.x) <= 5.0f * vol->size.x
             && PPC_FABS(local.y) <= 5.0f * vol->size.y
             && PPC_FABS(local.z) <= 5.0f * vol->size.z) {
                result |= vol->flags;
            }
        }
    }
    return result;
}

u32 coli_get_trigger_area_flags(void *pos, u32 mask) {
    return coli_calc_area_flags(pos, mask, stcoli_data->trigger_volumes, stcoli_data->trigger_volume_count);
}
/* fzgx:end coli_get_trigger_area_flags */

/* fzgx:begin coli_get_draw_area_flags */
u32 coli_get_draw_area_flags(Vec3 *pos, u32 mask) {
    return coli_calc_area_flags(pos, mask, stcoli_data->effect_volumes, stcoli_data->effect_volume_count);
}
/* fzgx:end coli_get_draw_area_flags */

/* fzgx:begin coli_calc_point_lineseg_distance */
f32 coli_calc_point_lineseg_distance(Vec3 *point, Vec3 *start, Vec3 *end, Vec3 *closest) {
    f32 t;
    Vec3 d, a, b;
    f32 l, m;
    psvec_sub(end, start, &d);
    psvec_sub(start, point, &a);
    t = -coli_vec_dot(&d, &a) / vec3_len_sq(&d);
    if (!float_is_finite(t)) {
        *closest = *start;
        return vec3_len(&a);
    }
    if (0.0f <= t && t <= 1.0f) {
        psvec_scale(&d, t, &game_scene_work->scratchVec);
        psvec_add(&a, &game_scene_work->scratchVec, &a);
        psvec_add(start, &game_scene_work->scratchVec, closest);
        return vec3_len(&a);
    }
    psvec_sub(end, point, &b);
    l = vec3_len_sq(&a);
    m = vec3_len_sq(&b);
    if (l < m) {
        *closest = *start;
        return mathutil_sqrt(l);
    }
    *closest = *end;
    return mathutil_sqrt(m);
}
/* fzgx:end coli_calc_point_lineseg_distance */

/* fzgx:begin coli_calc_lineseg_lineseg_distance_sq */
/* Treat an infinite/NaN result as zero (exponent field all ones). */

#define COLI_LINESEG_LINESEG_IS_FINITE(v) float_is_finite(v)

/* Closest points between segments p1-p2 and p3-p4; returns their squared distance. */

f32 coli_calc_lineseg_lineseg_distance_sq(Vec3 *p1, Vec3 *p2, Vec3 *p3, Vec3 *p4,
    Vec3 *outA, Vec3 *outB) {
    f32 p3x, p3y;
    f32 s;
    Vec3 diff;
    f32 t;
    f32 p3z, p1y;
    f32 d2y, d2z;
    f32 d1y, d1x, rx, d1z, rz;
    f32 d2x;
    f32 a, e, c, b, f;
    f32 ry;
    f32 p1z, p1x;

    p3x = p3->x;
    p1x = p1->x;
    rx = p1x - p3x;
    d2x = p4->x - p3x;
    d1x = p2->x - p1x;
    p3y = p3->y;
    p1y = p1->y;
    d2y = p4->y - p3y;
    d1y = p2->y - p1y;
    ry = p1y - p3y;
    p3z = p3->z;
    p1z = p1->z;
    d2z = p4->z - p3z;
    rz = p1z - p3z;
    d1z = p2->z - p1z;

    e = (rx * d2x) + (ry * d2y) + (rz * d2z);
    b = (d2x * d1x) + (d2y * d1y) + (d2z * d1z);
    c = (d2x * d2x) + (d2y * d2y) + (d2z * d2z);
    f = (rx * d1x) + (ry * d1y) + (rz * d1z);
    a = (d1x * d1x) + (d1y * d1y) + (d1z * d1z);

    s = ((e * b) - (f * c)) / ((a * c) - (b * b));
    if (!COLI_LINESEG_LINESEG_IS_FINITE(s)) {
        s = 0.0f;
    }
    t = (e + (s * b)) / c;
    if (!COLI_LINESEG_LINESEG_IS_FINITE(t)) {
        t = 0.0f;
    }

    psvec_sub_vec3(p2, p1, outA);
    if (s < 0.0f) {
        s = 0.0f;
    } else if (s > 1.0f) {
        s = 1.0f;
    }
    psvec_scale(outA, s, outA);
    psvec_add(p1, outA, outA);

    psvec_sub_vec3(p4, p3, outB);
    if (t < 0.0f) {
        t = 0.0f;
    } else if (t > 1.0f) {
        t = 1.0f;
    }
    psvec_scale(outB, t, outB);
    psvec_add(p3, outB, outB);

    psvec_sub_vec3(outB, outA, &diff);
    return vec3_len_sq(&diff);
}
/* fzgx:end coli_calc_lineseg_lineseg_distance_sq */

/* fzgx:begin coli_get_road_width */
f32 coli_get_road_width(ColiProbe *self, f32 *out_ratio) {
    u32 flags = self->m_search;
    f32 ratio;
    f32 width;

    if ((flags & (ROAD_CAPSULE | ROAD_OPEN_CYLINDER | ROAD_CYLINDER)) != 0) {
        ratio = self->scale.y / self->scale.x;
        if (ratio < 0.05) {
            ratio = 0.0f;
        }
    } else if ((flags & (ROAD_MODULATED | ROAD_FLAT)) != 0) {
        ratio = 1.0f;
    } else {
        OSReport("ERROR in coli.c (0) m_search: %08x\n", flags);
        OSPanic("coli.c", VERSION_SELECT(0x1650, 0x1650, 0x1611),
                    "???");
    }

    if ((self->m_search & (ROAD_MODULATED | ROAD_FLAT)) != 0 ||
        0.0f == ratio) {
        width = self->road_flat_width;
    } else if ((self->m_search & (ROAD_OPEN_CYLINDER | ROAD_CYLINDER)) != 0) {
        f32 t;

        t = 2.1415927f * ratio;
        width = (1.0f + t) * (self->hcylin * self->road_flat_width);
    } else if ((self->m_search & ROAD_CAPSULE) != 0) {
        f32 t;
        f64 prod;

        t = 2.1415927f * ratio;
        prod = 2.0 * self->capsule_flat_width;
        width = prod + (1.0f + t) * (self->road_flat_width - self->capsule_flat_width);
    } else {
        OSReport("ERROR in coli.c (1) m_search: %08x\n", self->m_search);
        OSPanic("coli.c", VERSION_SELECT(0x1661, 0x1661, 0x1622),
                    "???\n");
    }

    if (out_ratio != 0) {
        *out_ratio = ratio;
    }
    return width;
}
#undef COLI_LINESEG_LINESEG_IS_FINITE
/* fzgx:end coli_get_road_width */

/* fzgx:begin coli_calc_mtxA_on_road */

/* The current matrix (mtxA) lives in the locked cache. */

void coli_calc_mtxA_on_road(ColiProbe *obj, s32 point_only, Vec3 *out, f32 pos, f32 width, f32 height_ratio) {
    f32 distance;
    f32 (*mtx)[4];
    u32 flags;
    f32 half;
    f32 sign;

    if (0.0 == height_ratio) {
        mathutil_mtxA_set_3x3(obj->mtx);
        mathutil_mtxA_set_translate(&obj->floor_pos);
    } else {
        mathutil_mtxA_from_mtx(obj->mtx);
    }
    flags = obj->m_search;
    if (flags & ROAD_OUTSIDE) {
        height_ratio = -height_ratio;
    }
    if ((flags & (ROAD_MODULATED | ROAD_FLAT)) || 0.0f == height_ratio) {
        distance = pos * width;
        mathutil_mtxA_translate_x(distance);
    } else if (flags & (ROAD_OPEN_CYLINDER | ROAD_CYLINDER)) {
        mathutil_mtxA_scale_xyz(1.0f, height_ratio, 1.0f);
        mathutil_mtxA_rotate_z(32768.0 * (2.0 * pos * obj->hcylin));
        mathutil_mtxA_translate_y(0.5 * -obj->road_flat_width);
        if (point_only == 0 && (obj->m_search & ROAD_OUTSIDE)) {
            mathutil_mtxA_rotate_z_s_c(0.0f, -1.0f);
        }
    } else if (flags & ROAD_CAPSULE) {
        half = 0.5 * (obj->capsule_flat_width / width);
        sign = (pos > 0.0f) ? 1.0 : -1.0;
        if (1.0 != height_ratio) {
            mathutil_mtxA_scale_xyz(1.0f, height_ratio, 1.0f);
        }
        if (PPC_FABS(pos) < half) {
            mathutil_mtxA_translate_xyz(pos * width, 0.5 * -obj->capsule_diameter, 0.0f);
        } else {
            f64 poolHalf = 0.5;
            if (PPC_FABS(pos) > poolHalf - half) {
                mathutil_mtxA_translate_xyz(width * ((f64)(poolHalf * sign) - pos), poolHalf * obj->capsule_diameter, 0.0f);
                if (point_only == 0) {
                    mathutil_mtxA_rotate_z_s_c(0.0f, -1.0f);
                }
            } else {
                pos = (pos - (sign * half)) / (poolHalf - (2.0 * half));
                mathutil_mtxA_translate_x(poolHalf * (sign * obj->capsule_flat_width));
                mathutil_mtxA_rotate_z(32768.0f * pos);
                mathutil_mtxA_translate_y(0.5 * -obj->capsule_diameter);
            }
        }
        if (point_only == 0 && (obj->m_search & ROAD_OUTSIDE)) {
            mathutil_mtxA_rotate_z_s_c(0.0f, -1.0f);
        }
    } else {
        OSReport("ERROR in coli.c (2) m_search: %08x\n", flags);
        OSPanic("coli.c", VERSION_SELECT(0x16A5, 0x16A5, 0x1666), "???\n");
    }
    if (point_only) {
        mtx = LC_MTXA;
        psvec_set(out, mtx[2][3], mtx[1][3], mtx[0][3]);
    }
}

/* fzgx:end coli_calc_mtxA_on_road */

/* fzgx:begin coli_get_road_point */
void coli_get_road_point(ColiProbe *obj, f32 x, Vec3 *out) {
    f32 ratio;
    f32 scale;

    scale = coli_get_road_width(obj, &ratio);
    coli_calc_mtxA_on_road(obj, 1, out, x, scale, ratio);
}
/* fzgx:end coli_get_road_point */

/* fzgx:begin coli_find_sect_near_start */
int coli_find_sect_near_start(Vec3 *pos, f32 *out) {
    f32 value;
    int result;
    int index;
    CourseFile *object;

    value = 0.0f;
    result = 0;
    object = stcoli_data;
    if (object != 0) {
        if (object->is_open != 0) {
            index = 0;
        } else {
            index = object->segment_count - 1;
        }
        do {
            result = coli_find_sect_on_branch(pos, &value, index--, 0, 0);
        } while (result < 0 && index >= 0);
        if (result < 0) {
            result = 0;
            value = 0.0f;
        }
    }
    *out = value;
    return result;
}
/* fzgx:end coli_find_sect_near_start */

/* fzgx:begin coli_find_nearest_sect */
s32 coli_find_nearest_sect(Vec3 *pos, f32 *out_ratio) {
    Vec3 closest;
    Vec3 from_end;
    Vec3 from_start;
    Vec3 along;
    s32 is_open;
    s32 count;
    s32 best;
    s16 *cell;
    s32 next_entry;
    s32 skip_lower_level;
    s32 weighted;
    s32 sect;
    s32 i;
    s32 end;
    s32 start;
    CourseCheckpoint *checkpoint;
    s32 inside_start;
    s32 inside_end;
    CourseSegment *seg;
    s32 checkpoint_count;
    s32 column;
    s32 row;
    s16 course;
    f32 margin;
    f32 best_dist;
    f32 start_dist;
    f32 end_dist;
    f32 dist;
    f32 t;
    f32 start_dist_sq;
    f32 end_dist_sq;
    f32 along_len_sq;
    f32 along_dot;
    f32 half_width;

    margin = (stage_get_course_id() == COURSE_LATERAL_SHIFT) ? 1.7f : 0.001f;
    *out_ratio = 0.0f;
    if (!stcoli_data) {
        return -1;
    }
    count = stcoli_data->segment_count;
    if (count == 0) {
        return -1;
    }
    best_dist = 0.0f;
    is_open = stcoli_data->is_open;
    best = -1;
    if (stcoli_data->segment_grid) {
        column = fpscr_floorf((pos->x - stcoli_data->grid_x) / stcoli_data->grid_width);
        row = fpscr_floorf((pos->z - stcoli_data->grid_z) / stcoli_data->grid_depth);
        if (column < 0) {
            column = 0;
        } else if (column > stcoli_data->grid_columns - 1) {
            column = stcoli_data->grid_columns - 1;
        }
        if (row < 0) {
            row = 0;
        } else if (row > stcoli_data->grid_rows - 1) {
            row = stcoli_data->grid_rows - 1;
        }
        cell = stcoli_data->segment_grid[column + row * stcoli_data->grid_columns];
        if (!cell) {
            return -1;
        }
    }
    course = stage_get_course_id();
    skip_lower_level = course == COURSE_DOUBLE_BRANCHES;
    weighted = course != COURSE_LOOP_CROSS;
    next_entry = 0;
    for (;;) {
        if (stcoli_data->segment_grid) {
            sect = cell[next_entry];
            if (sect < 0) {
                break;
            }
        } else {
            sect = next_entry;
            if (next_entry >= count) {
                break;
            }
        }
        next_entry++;
        if (skip_lower_level && ((sect >= 0x6B && sect <= 0xDE) || (sect >= 0xF2 && sect <= 0x131) ||
                     (sect >= 0x13 && sect <= 0x24) || sect == 0x25 || sect == 0xF1)) {
            continue;
        }
        seg = &stcoli_data->segments[sect];
        checkpoint_count = seg->checkpoint_count;
        if (checkpoint_count > 1) {
            end = checkpoint_count - 1;
            start = 1;
        } else {
            start = 0;
            end = 0;
        }
        checkpoint = seg->checkpoints;
        for (i = start; i <= end; i++, checkpoint++) {
            register f32 n1z, n1y, n1x;
            register f32 z, y, x;
            register f32 n2z, n2y, n2x;
            register f32 start_dot, end_dot;

            x = pos->x;
            y = pos->y;
            z = pos->z;
            n1x = checkpoint->start_normal.x;
            n1y = checkpoint->start_normal.y;
            n1z = checkpoint->start_normal.z;
            n2x = checkpoint->end_normal.x;
            n2y = checkpoint->end_normal.y;
            n2z = checkpoint->end_normal.z;
            MATHUTIL_DOT_3(start_dot, x, y, z, n1x, n1y, n1z);
            MATHUTIL_DOT_3(end_dot, x, y, z, n2x, n2y, n2z);
            start_dist = checkpoint->start_distance + start_dot;
            end_dist = checkpoint->end_distance + end_dot;
            if (sect == 0) {
                inside_end = -margin <= end_dist;
                inside_start = z < 0.0f;
                if (is_open) {
                    inside_start = 1;
                }
            } else if (sect == count - 1) {
                inside_end = z >= 0.0f;
                inside_start = -margin <= start_dist;
                if (is_open && stage_get_course_id() != COURSE_STORY_5) {
                    inside_end = 1;
                }
            } else {
                inside_end = -margin <= end_dist;
                inside_start = -margin <= start_dist;
            }
            if (inside_start && inside_end) {
                psvec_sub_vec3(&checkpoint->end, &checkpoint->start, &along);
                psvec_sub_vec3(&checkpoint->start, pos, &from_start);
                along_dot = coli_vec_dot(&along, &from_start);
                along_len_sq = vec3_len_sq(&along);
                t = -along_dot / along_len_sq;
                if ((*(u32 *)&t & 0x7F800000) == 0x7F800000) {
                    closest = checkpoint->start;
                    dist = vec3_len(&from_start);
                } else if (0.0f <= t && t <= 1.0f) {
                    f32 s = t;
                    psvec_scale(&along, s, &game_scene_work->scratchVec);
                    psvec_add(&from_start, &game_scene_work->scratchVec, &from_start);
                    psvec_add(&checkpoint->start, &game_scene_work->scratchVec, &closest);
                    dist = vec3_len(&from_start);
                } else {
                    psvec_sub_vec3(&checkpoint->end, pos, &from_end);
                    start_dist_sq = vec3_len_sq(&from_start);
                    end_dist_sq = vec3_len_sq(&from_end);
                    if (start_dist_sq < end_dist_sq) {
                        closest = checkpoint->start;
                        dist = mathutil_sqrt(start_dist_sq);
                    } else {
                        closest = checkpoint->end;
                        dist = mathutil_sqrt(end_dist_sq);
                    }
                }
                if (weighted) {
                    half_width = 0.5f * checkpoint->width;
                    dist -= half_width;
                }
                if (best < 0 || dist < best_dist) {
                    best = sect;
                    best_dist = dist;
                    *out_ratio = start_dist / (start_dist + end_dist);
                }
            }
        }
    }
    return best;
}
/* fzgx:end coli_find_nearest_sect */

/* fzgx:begin coli_find_sect_on_branch */
/* the course header's sect table (header +0xC, header +0x8 entries) */

static inline s32 is_odd(s32 k) {
    if (k & 1) {
        return 1;
    }
    return 0;
}

/* Search the sects outward from `index`, alternating forward (side 0) and backward (side 1), or only forward
 * on an open course. */
s32 coli_find_sect_on_branch(Vec3 *pos, f32 *out_ratio, s32 index, s32 branch, Vec3 *out_pos) {
    s32 is_open;
    s32 k;
    s32 count;
    u32 ref;
    s32 refid;
    CourseSegment *segs;
    s32 result;
    s32 side;
    CourseCheckpoint *rec;
    s32 cur;
    s32 inside_start;
    s32 inside_end;
    s32 step[2];
    s32 skip[2];
    s32 prev0[2];
    s32 prev1[2];
    f32 thr;
    register f32 n1z;
    register f32 n1y;
    register f32 n1x;
    register f32 z;
    register f32 y;
    register f32 x;
    register f32 n2z;
    register f32 n2y;
    register f32 n2x;
    f32 start_dist;
    f32 end_dist;
    register f32 dot1;
    register f32 dot0;

    thr = (stage_get_course_id() == COURSE_LATERAL_SHIFT) ? 1.7f : 0.001f;
    *out_ratio = 0.0f;
    if (out_pos != NULL) {
        *out_pos = *pos;
    }
    if (stcoli_data == NULL) {
        return -1;
    }
    count = stcoli_data->segment_count;
    segs = stcoli_data->segments;
    if (count == 0) {
        return -1;
    }
    if (index < 0 || count <= index) {
        return -1;
    }
    step[0] = 0;
    step[1] = -1;
    skip[0] = skip[1] = 0;
    result = -1;
    prev1[0] = prev1[1] = 1;
    prev0[0] = prev0[1] = 1;
    is_open = stcoli_data->is_open;
    ref = segs[index].track->flags;
    refid = segs[index].checkpoint_count;
    for (k = 0; k < count; k++) {
        side = is_open ? 0 : is_odd(k);
        cur = (index + step[side] + count) % count;
        if (branch != 0 && (ref != segs[cur].track->flags || refid != segs[cur].checkpoint_count)) {
            skip[side] = 1;
        }
        if (side) {
            step[side]--;
        } else {
            step[side]++;
        }
        if (skip[side] != 0) {
            continue;
        }
        rec = &segs[cur].checkpoints[branch];
        x = pos->x;
        y = pos->y;
        z = pos->z;
        n1x = rec->start_normal.x;
        n1y = rec->start_normal.y;
        n1z = rec->start_normal.z;
        n2x = rec->end_normal.x;
        n2y = rec->end_normal.y;
        n2z = rec->end_normal.z;
        MATHUTIL_DOT_3(dot0, x, y, z, n1x, n1y, n1z);
        MATHUTIL_DOT_3(dot1, x, y, z, n2x, n2y, n2z);
        start_dist = rec->start_distance + dot0;
        end_dist = rec->end_distance + dot1;
        if (cur == 0) {
            inside_end = -thr <= end_dist;
            inside_start = z < 0.0f;
            if (is_open) {
                inside_start = 1;
            }
        } else if (cur == count - 1) {
            inside_end = z >= 0.0f;
            inside_start = -thr <= start_dist;
            if (is_open && stage_get_course_id() != COURSE_STORY_5) {
                inside_end = 1;
            }
        } else {
            inside_end = -thr <= end_dist;
            inside_start = -thr <= start_dist;
        }
        if (inside_start && inside_end) {
            result = cur;
            *out_ratio = start_dist / (start_dist + end_dist);
            if (out_pos != NULL) {
                psvec_sub_vec3(&rec->end, &rec->start, &game_scene_work->scratchVec);
                psvec_scale_add(&rec->start, &game_scene_work->scratchVec, *out_ratio, out_pos);
            }
            break;
        }
        if ((side == 0 && prev1[side] == 0 && !inside_start) || (side != 0 && prev0[side] == 0 && !inside_end)) {
            result = -1;
            break;
        }
        prev0[side] = inside_start;
        prev1[side] = inside_end;
    }
    return result;
}

/* fzgx:end coli_find_sect_on_branch */

/* fzgx:begin coli_find_sect_at_distance */
s32 coli_find_sect_at_distance(f32 *out, f32 x, s32 start) {
    CourseFile *tbl;
    s32 old_value;
    s32 offset;
    s32 *loc_ptr;
    s32 i;
    s32 sum;
    s32 idx;
    s32 loc[2];
    f32 t;
    f32 period;
    s32 n;
    s32 found;
    *out = 0.0f;
    if (stcoli_data == 0) {
        return 0;
    }
    n = stcoli_data->segment_count;
    if (n == 0) {
        return 0;
    }
    if (start < 0 || n <= start) {
        start = 0;
    }
    found = 0;
    loc[0] = 0;
    loc[1] = -1;
    t = x;
    if (float_is_nonfinite(t)) {
        return 0;
    }
    while (x < 0.0f) {
        period = *stcoli_data->length;
        x += period;
    }
    while (x >= *stcoli_data->length) {
        x -= *stcoli_data->length;
    }
    /* Reload the shared table pointer after normalizing the position. */
    tbl = *(CourseFile **)&stcoli_data;
    loc_ptr = loc;
    for (i = 0; i < n; i++) {
        CourseCheckpoint *checkpoint;
        f32 track_start;
        f32 track_end;
        offset = (i & 1) * 4;
        old_value = *(s32 *)((u8 *)loc_ptr + offset);
        sum = old_value;
        sum += n;
        idx = (start + sum) % n;
        if (i & 1) {
            *(s32 *)((u8 *)loc_ptr + offset) = old_value - 1;
        } else {
            *(s32 *)((u8 *)loc_ptr + offset) = old_value + 1;
        }
        checkpoint = tbl->segments[idx].checkpoints;
        track_start = checkpoint->track_start;
        track_end = checkpoint->track_end;
        if (track_start <= x && x <= track_end) {
            *out = (x - track_start) / (track_end - track_start);
            found = idx;
            break;
        }
    }
    return found;
}
/* fzgx:end coli_find_sect_at_distance */

/* fzgx:begin coli_follow_sect_or_keep */
s32 coli_follow_sect_or_keep(Vec3 *point, f32 *ratio, s32 index) {
    int local;

    int status;

    local = 0;
    status = coli_walk_to_sect(point, ratio, index, (void *)&local, 0);
    if (status < 0) {
        local = 0;
        *ratio = coli_get_sect_ratio(point, index, 0);
        return index;
    }
    return status;
}
/* fzgx:end coli_follow_sect_or_keep */

/* fzgx:begin coli_follow_sect */
s32 coli_follow_sect(Vec3 *pos, f32 *ratio, intptr_t index) {
    s32 local;

    local = 0;
    return coli_walk_to_sect(pos, ratio, (s32)index, &local, 0);
}
/* fzgx:end coli_follow_sect */

/* fzgx:begin coli_check_in_sect */
s32 coli_check_in_sect(Vec3 *pos, s32 idx, s32 branch) {
    CourseCheckpoint *checkpoint;
    CourseSegment *seg;
    s32 count;
    s32 ok_a;
    s32 ok_b;
    s32 is_open;
    f32 thresh;
    register f32 n1z;
    register f32 n1y;
    register f32 n1x;
    register f32 z;
    register f32 y;
    register f32 x;
    register f32 n2z;
    register f32 n2y;
    register f32 n2x;
    f32 a;
    f32 b;
    register f32 dot_b;
    register f32 dot_a;

    if (stage_get_course_id() == COURSE_LATERAL_SHIFT) {
        thresh = 1.7f;
    } else {
        thresh = 0.001f;
    }
    if (stcoli_data == NULL) {
        return -1;
    }
    count = stcoli_data->segment_count;
    if (count == 0) {
        return -1;
    }
    if (idx < 0 || count <= idx) {
        idx = 0;
    }
    seg = stcoli_data->segments;
    checkpoint = seg[idx].checkpoints + branch;
    is_open = stcoli_data->is_open;
    x = pos->x;
    y = pos->y;
    z = pos->z;
    n1x = checkpoint->start_normal.x;
    n1y = checkpoint->start_normal.y;
    n1z = checkpoint->start_normal.z;
    n2x = checkpoint->end_normal.x;
    n2y = checkpoint->end_normal.y;
    n2z = checkpoint->end_normal.z;
    MATHUTIL_DOT_3(dot_a, x, y, z, n1x, n1y, n1z);
    MATHUTIL_DOT_3(dot_b, x, y, z, n2x, n2y, n2z);
    a = checkpoint->start_distance + dot_a;
    b = checkpoint->end_distance + dot_b;
    if (idx == 0) {
        ok_b = -thresh <= b;
        ok_a = pos->z < 0.0f;
        if (is_open) {
            ok_a = 1;
        }
    } else if (idx == count - 1) {
        ok_b = pos->z >= 0.0f;
        ok_a = -thresh <= a;
        if (is_open && stage_get_course_id() != COURSE_STORY_5) {
            ok_b = 1;
        }
    } else {
        ok_b = -thresh <= b;
        ok_a = -thresh <= a;
    }
    if (!ok_a || !ok_b) {
        if (stage_get_course_id() == COURSE_AERO_DIVE && idx >= 32 && idx <= 43) {
            if (checkpoint->start.z - 0.3f <= pos->z && pos->z <= checkpoint->end.z + thresh) {
                return idx;
            }
        }
        return -1;
    }
    return idx;
}

/* fzgx:end coli_check_in_sect */

/* fzgx:begin coli_draw_no_road */
void coli_draw_no_road(CourseTrackNode *self, f32 *frame, f32 t) {
    coli_apply_node_curves(self, frame, 0, t);
}
/* fzgx:end coli_draw_no_road */

/* fzgx:begin coli_draw_road_line */
#include "dolphin/gx.h"

/* Written through a pointer: with GX_WRITE_F32 MWCC loads the coordinates of coli_draw_road_line in another order.
   How the original spelled it is not known. */
static inline void gx_pos3(f32 x, f32 y, f32 z) {
    GX_WRITE_ALIASED_F32(x);
    GX_WRITE_ALIASED_F32(y);
    GX_WRITE_ALIASED_F32(z);
}

void coli_draw_road_line(uintptr_t road_scale, f32 left, f32 right) {
    f32 *width = (f32 *)road_scale;
    int hasLeft;
    int hasRight;
    Vec3 right_top;
    Vec3 right_foot;
    Vec3 left_top;
    Vec3 left_foot;
    Vec3 road_right;
    Vec3 road_left;

    hasLeft = 0.0f != left;
    hasRight = 0.0f != right;
    vec_set_xyz(&road_left, -0.5f, 0.0f, 0.0f);
    road_left.x *= *width;
    mathutil_mtxA_tf_point(&road_left, &road_left);
    vec_set_xyz(&road_right, 0.5f, 0.0f, 0.0f);
    road_right.x *= *width;
    mathutil_mtxA_tf_point(&road_right, &road_right);
    if (hasLeft) {
        vec_set_xyz(&left_foot, -0.5f, 0.0f, 0.0f);
        left_foot.x *= *width;
        mathutil_mtxA_tf_point(&left_foot, &left_foot);
        vec_set_xyz(&left_top, -0.5f, left, 0.0f);
        left_top.x *= *width;
        mathutil_mtxA_tf_point(&left_top, &left_top);
    }
    if (hasRight) {
        vec_set_xyz(&right_foot, 0.5f, 0.0f, 0.0f);
        right_foot.x *= *width;
        mathutil_mtxA_tf_point(&right_foot, &right_foot);
        vec_set_xyz(&right_top, 0.5f, right, 0.0f);
        right_top.x *= *width;
        mathutil_mtxA_tf_point(&right_top, &right_top);
    }
    mathutil_mtxA_push();
    mathutil_mtxA_from_mtxB();
    gxutil_load_pos_nrm_mtxA();
    GXBegin(GX_LINESTRIP, GX_VTXFMT0, 2);
    GX_WRITE_F32(road_left.x);
    GX_WRITE_F32(road_left.y);
    GX_WRITE_F32(road_left.z);
    GX_WRITE_F32(road_right.x);
    GX_WRITE_F32(road_right.y);
    GX_WRITE_F32(road_right.z);
    if (hasLeft) {
        GXBegin(GX_LINESTRIP, GX_VTXFMT0, 2);
        gx_pos3(left_foot.x, left_foot.y, left_foot.z);
        gx_pos3(left_top.x, left_top.y, left_top.z);
    }
    if (hasRight) {
        GXBegin(GX_LINESTRIP, GX_VTXFMT0, 2);
        gx_pos3(right_foot.x, right_foot.y, right_foot.z);
        gx_pos3(right_top.x, right_top.y, right_top.z);
    }
    mathutil_mtxA_pop();
}
/* fzgx:end coli_draw_road_line */

/* fzgx:begin coli_draw_flat_road */
void coli_draw_flat_road(CourseTrackNode *self, f32 *frame, f32 t) {
    f32 right_height;
    f32 left_height;

    coli_apply_node_curves(self, frame, 0, t);
    if ((self->flags & ROAD_RIGHT_WALL) != 0) {
        right_height = self->right_height;
    } else {
        right_height = 0.0f;
    }
    if ((self->flags & ROAD_LEFT_WALL) != 0) {
        left_height = self->left_height;
    } else {
        left_height = 0.0f;
    }
    coli_draw_road_line((uintptr_t)(frame), left_height, right_height);
}
/* fzgx:end coli_draw_flat_road */

/* fzgx:begin coli_draw_surface_strip */
void coli_draw_surface_strip(CourseTrackNode *self, f32 *frame, f32 t) {
    coli_apply_node_curves(self, frame, 0, t);
    coli_draw_road_line((uintptr_t)(frame), 1.0f, 1.0f);
}
/* fzgx:end coli_draw_surface_strip */

/* fzgx:begin coli_draw_modulated_road */
void coli_draw_modulated_road(CourseTrackNode *self, void *frame) {
    f32 right_height;
    f32 left_height;

    if ((self->flags & ROAD_RIGHT_WALL) != 0) {
        right_height = self->right_height;
    } else {
        right_height = 0.0f;
    }
    if ((self->flags & ROAD_LEFT_WALL) != 0) {
        left_height = self->left_height;
    } else {
        left_height = 0.0f;
    }
    coli_draw_road_line((uintptr_t)(frame), left_height, right_height);
}
/* fzgx:end coli_draw_modulated_road */

/* fzgx:begin coli_draw_cylinder_road */
/* 0.0f */

/* 0.5f */

#include "dolphin/GXVert.h"

void coli_draw_cylinder_road(CourseTrackNode *entity, Vec3 *scale, f32 t) {
    Vec3 points[16];
    Vec3 *point;
    s32 i;
    s32 angle;

    coli_apply_node_curves(entity, (void *)scale, NULL, t);
    point = points;
    for (i = 0, angle = 0; i < 16; i++, angle += 0x1000) {
        vec_set_xyz(point, 0.5f * mathutil_sin(angle), 0.5f * mathutil_sin(angle + 0x4000), 0.0f);
        point->x *= scale->x;
        point->y *= scale->y;
        mathutil_mtxA_tf_point(point, point);
        point++;
    }
    mathutil_mtxA_push();
    mathutil_mtxA_from_mtxB();
    gxutil_load_pos_nrm_mtxA();
    point = points;
    GXBegin(GX_LINESTRIP, GX_VTXFMT0, 17);
    for (i = 0; i < 16; i++) {
        GXPosition3f32(point->x, point->y, point->z);
        point++;
    }
    GXPosition3f32(points[0].x, points[0].y, points[0].z);
    mathutil_mtxA_pop();
}
/* fzgx:end coli_draw_cylinder_road */

/* fzgx:begin coli_draw_open_cylinder_road */

#include "dolphin/GXVert.h"

void coli_draw_open_cylinder_road(CourseTrackNode *entity, f32 *scale, f32 time) {
    Vec3 v;
    Vec3 pts[16];
    Vec3 *p;
    s32 i;
    s32 angle;
    f32 t;
    CourseTrackNode *child;
    CourseTrackCurves *src;

    coli_apply_node_curves(entity, scale, NULL, time);
    p = pts;
    for (i = 0, angle = 0; i < 16; i++, angle += 0x1000) {
        vec_set_xyz(p, 0.5f * mathutil_sin(angle), 0.5f * mathutil_sin(angle + 0x4000), 0.0f);
        p->x *= scale[0];
        p->y *= scale[1];
        mathutil_mtxA_tf_point(p, p);
        p++;
    }
    mathutil_mtxA_push();
    mathutil_mtxA_from_mtxB();
    gxutil_load_pos_nrm_mtxA();
    p = pts;
    GXBegin(GX_LINESTRIP, GX_VTXFMT0, 17);
    for (i = 0; i < 16; i++) {
        GXPosition3f32(p->x, p->y, p->z);
        p++;
    }
    GXPosition3f32(pts[0].x, pts[0].y, pts[0].z);
    mathutil_mtxA_pop();

    if (entity->child_count == 1) {
        child = entity->children;
        src = child->curves;
        if (src->keys[1] != NULL) {
            t = bg_curve_eval(time, src->counts[1], src->keys[1]);
        } else {
            t = child->scale.y;
        }
        t = -0.5f + t;
        vec_set_xyz(&v, 0.5f, t, 0.0f);
        v.x *= scale[0];
        v.y *= scale[1];
        p = pts;
        mathutil_mtxA_tf_point(&v, p);
        p++;
        v.x = -v.x;
        mathutil_mtxA_tf_point(&v, p);
        mathutil_mtxA_push();
        mathutil_mtxA_from_mtxB();
        gxutil_load_pos_nrm_mtxA();
        GXBegin(GX_LINESTRIP, GX_VTXFMT0, 2);
        GXPosition3f32(pts[0].x, pts[0].y, pts[0].z);
        GXPosition3f32(pts[1].x, pts[1].y, pts[1].z);
        mathutil_mtxA_pop();
    }
}

/* fzgx:end coli_draw_open_cylinder_road */

/* fzgx:begin coli_draw_capsule_road */

#include "dolphin/GXVert.h"

void coli_draw_capsule_road(CourseTrackNode *obj, Vec3 *scale, f32 t) {
    Vec3 *point;
    Vec3 *next_point;
    Vec3 *drawn_point;
    f32 width;
    f32 diameter;
    f32 value;
    s32 i;
    s32 j;
    CourseTrackCurves *anim;
    s32 angle;
    Vec3 buf[18];

    anim = obj->curves;
    if (anim->keys[6] != NULL) {
        value = bg_curve_eval(t, anim->counts[6], anim->keys[6]);
    } else {
        value = obj->pos.x;
    }
    width = PPC_FABS(value * (2.0f * scale->x));
    if (anim->keys[1] != NULL) {
        value = bg_curve_eval(t, anim->counts[1], anim->keys[1]);
    } else {
        value = obj->scale.y;
    }
    diameter = PPC_FABS(value * scale->y);

    next_point = buf;
    for (i = 0; i < 2; i++) {
        mathutil_mtxA_push();
        mathutil_mtxA_translate_x(width * ((i == 0) ? 0.5f : -0.5f));
        angle = (i == 0) ? 0 : 0x8000;
        point = next_point;
        for (j = 0; j <= 8; j++) {
            vec_set_xyz(point, 0.5f * mathutil_sin(angle), 0.5f * mathutil_sin(angle + 0x4000), 0.0f);
            point->x *= diameter;
            point->y *= diameter;
            mathutil_mtxA_tf_point(point, point);
            angle += 0x1000;
            point++;
            next_point++;
        }
        mathutil_mtxA_pop();
    }

    mathutil_mtxA_push();
    mathutil_mtxA_from_mtxB();
    gxutil_load_pos_nrm_mtxA();
    drawn_point = buf;
    GXBegin(GX_LINESTRIP, GX_VTXFMT0, 19);
    for (i = 0; i < 18; i++) {
        GXPosition3f32(drawn_point->x, drawn_point->y, drawn_point->z);
        drawn_point++;
    }
    GXPosition3f32(buf[0].x, buf[0].y, buf[0].z);
    mathutil_mtxA_pop();
}
/* fzgx:end coli_draw_capsule_road */

/* fzgx:begin coli_pass_time_extension_gate */

s32 coli_pass_time_extension_gate(Vec3 *end, Vec3 *start, u32 *mask) {
    s32 result;
    s32 i;
    s32 first;
    CourseGate *gate;
    Vec3 local_end;
    Vec3 local_start;
    Vec3 delta;
    Vec3 hit;
    f32 half_width;
    f32 half_height;
    f32 t;
    s32 below1;

    result = -1;
    if (stage_get_course_id() == -1) {
        return -1;
    }
    if (stcoli_data == NULL) {
        return -1;
    }
    first = PPC_CNTLZW(*mask);
    mathutil_mtxA_push();
    for (i = first, gate = &stcoli_data->gates[first]; i < stcoli_data->gate_count; i++, gate++) {
        if (!BIT_TEST_MSB(*mask, i)) {
            continue;
        }
        mathutil_mtxA_from_translate(&gate->pos);
        if (gate->rot_z) {
            mathutil_mtxA_rotate_z(gate->rot_z);
        }
        if (gate->rot_y) {
            mathutil_mtxA_rotate_y(gate->rot_y);
        }
        if (gate->rot_x) {
            mathutil_mtxA_rotate_x(gate->rot_x);
        }
        mathutil_mtxA_rigid_invert();
        mathutil_mtxA_tf_point(end, &local_end);
        mathutil_mtxA_tf_point(start, &local_start);
        below1 = local_start.z < 0.0f;
        if (!(local_end.z < 0.0f) || below1) {
            continue;
        }
        half_width = 0.5f * (10.0f * gate->width);
        half_height = 0.5f * (10.0f * gate->height);
        local_end.x /= half_width;
        local_end.y /= half_height;
        local_start.x /= half_width;
        local_start.y /= half_height;
        psvec_sub_vec3(&local_end, &local_start, &delta);
        t = -(local_end.z / delta.z);
        psvec_scale_add(&local_end, &delta, t, &hit);
        if (gate->round) {
            f32 x_sq = hit.x * hit.x;
            f32 y_sq = hit.y * hit.y;
            if (x_sq + y_sq <= 1.0f) {
                result = i;
                break;
            }
        } else if ((-1.0f) <= hit.x && hit.x <= 1.0f && (-1.0f) <= hit.y && hit.y <= 1.0f) {
            result = i;
            break;
        }
    }
    mathutil_mtxA_pop();
    if (result >= 0) {
        *mask &= 0xFFFFFFFFu >> (result + 1);
    }
    return result;
}

/* Unknown retail object: three colour tables and an offset vector after the last literal of coli.c
 * (.rodata 7C4..83F). No retail code reads them; the debug drawing that used them is not linked. */

static const GXColor coli_debug_colors_a[11] = {
    {0xC0, 0xC0, 0xC0, 0xFF}, {0x40, 0x40, 0xFF, 0xFF}, {0x40, 0xFF, 0x40, 0xFF}, {0xFF, 0x40, 0x40, 0xFF},
    {0x40, 0xFF, 0xFF, 0xFF}, {0xFF, 0xFF, 0x40, 0xFF}, {0xFF, 0x40, 0xFF, 0xFF}, {0x40, 0x40, 0x40, 0xFF},
    {0xFF, 0xFF, 0xFF, 0xFF}, {0xFF, 0xC0, 0xC0, 0xFF}, {0xC0, 0xFF, 0xC0, 0xFF},
};
static const GXColor coli_debug_colors_b[11] = {
    {0xFF, 0xFF, 0xFF, 0xFF}, {0x60, 0x60, 0xFF, 0xFF}, {0x60, 0xFF, 0x60, 0xFF}, {0xFF, 0x60, 0x60, 0xFF},
    {0x60, 0xFF, 0xFF, 0xFF}, {0xFF, 0xFF, 0x60, 0xFF}, {0xFF, 0x60, 0xFF, 0xFF}, {0x60, 0x60, 0x60, 0xFF},
    {0xFF, 0xFF, 0xFF, 0xFF}, {0xFF, 0xC0, 0xC0, 0xFF}, {0xC0, 0xFF, 0xC0, 0xFF},
};
static const Vec3 coli_debug_offset = {0.0f, 0.0f, -10.0f};
static const GXColor coli_debug_colors_c[6] = {
    {0x80, 0x80, 0x80, 0xFF}, {0x80, 0x80, 0x80, 0xFF}, {0x40, 0x80, 0x40, 0xFF},
    {0x60, 0x80, 0x60, 0xFF}, {0xFF, 0xFF, 0xFF, 0xFF}, {0xFF, 0xFF, 0x00, 0xFF},
};

/* Unknown retail object: .data 56D0, the words -1 and 0, no retail reader */
s32 coli_unread_minus_one_pair[2] = {-1, 0};
/* fzgx:end coli_pass_time_extension_gate */
