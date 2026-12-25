#ifndef REL_MAIN_REL_PHYS_API_H
#define REL_MAIN_REL_PHYS_API_H

#include "dol/av_callback.h"
#include "game/vec3.h"
#include "types.h"
#include "game/main_rel/phys_types.h"

void phys_alloc_tables(void);
void phys_place_objs_on_stage(void);
void phys_copy_placements(void);
void phys_init(void);
void phys_free(void);
void phys_restart(void);
void PhysObjDisp(void);
void PhysObjPostDisp(void *context);
void PhysObjCalc(void *context);
PhysObj *phys_get_obj(s16 type, s16 index);
s16 phys_get_obj_count(s16 type);
s16 phys_count_remaining_objs(s16 type);
s16 phys_get_obj_id(PhysObj *base);
s16 phys_get_obj_type(PhysObj *base);
f32 phys_get_obj_restitution(PhysObj *base);
f32 phys_get_obj_mass(PhysObj *base);
f32 phys_get_obj_static_friction(PhysObj *base);
f32 phys_get_obj_kinetic_friction(PhysObj *base);
u32 phys_get_obj_hit_car_mask(PhysObj *base);
f32 phys_get_obj_radius(PhysObj *base);
f32 phys_get_obj_air_drag(PhysObj *base);
void phys_set_obj_alpha(f32 value, PhysObj *base);
void phys_set_obj_vel(PhysObj *object, Vec3 *source);
void phys_set_obj_rot(PhysObj *base, const Vec3 *value);
void phys_set_obj_scale(PhysObj *base, void *value);
void phys_set_obj_normal(PhysObj *base, const Vec3 *value);
void phys_set_obj_flags(PhysObj *base, u64 mask);
void phys_set_obj_restitution(PhysObj *base, f32 value);
void phys_set_obj_mass(PhysObj *base, f32 value);
void phys_set_obj_static_friction(PhysObj *base, f32 value);
void phys_set_obj_pos(PhysObj *base, Vec3 *value);
void phys_set_obj_force(PhysObj *base, void *value);
void phys_set_obj_accel(PhysObj *base, void *value);
void phys_set_obj_ang_vel(PhysObj *base, Vec3 *value);
void phys_set_obj_air_drag(PhysObj *base, f32 value);
void phys_test_draw_floor_grid(s16 columns, s16 rows, f32 w, f32 h);
void phys_test_edit_params(PhysObj *objs, s16 count);
void phys_init_shadow_view(f32 width, f32 height);
s32 phys_shadow_volumes_view_callback(void *context);
void PhysShadowPreRend(void *context);
void phys_bounce_obj(PhysObj *obj, Vec3 *dir, f32 min_speed);
Vec3 *phys_get_obj_pos_ptr(PhysObj *self);
Vec3 *phys_get_obj_vel_ptr(PhysObj *self);
Vec3 *phys_get_obj_scale_ptr(PhysObj *self);
s32 phys_has_obj_flags(PhysObj *obj, u64 mask);
void phys_clear_obj_flags(PhysObj *obj, u64 mask);

void phys_append_shadow_tev_stage(AvMaterialCall *call);

#endif
