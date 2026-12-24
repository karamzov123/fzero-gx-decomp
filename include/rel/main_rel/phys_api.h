#ifndef REL_MAIN_REL_PHYS_API_H
#define REL_MAIN_REL_PHYS_API_H

#include "types.h"

void phys_alloc_tables(void);
void phys_place_objs_on_stage(void);
void phys_copy_placements(void);
void phys_init(void);
void phys_free(void);
void phys_restart(void);
void PhysObjDisp(void);
void PhysObjPostDisp(void *context);
void PhysObjCalc(void *context);
s16 phys_get_obj_count(s16 type);
s16 phys_count_remaining_objs(s16 type);
s16 phys_get_obj_id(void *base);
s16 phys_get_obj_type(void *base);
f32 phys_get_obj_restitution(void *base);
f32 phys_get_obj_mass(void *base);
f32 phys_get_obj_static_friction(void *base);
f32 phys_get_obj_kinetic_friction(void *base);
u32 phys_get_obj_hit_car_mask(void *base);
f32 phys_get_obj_radius(void *base);
f32 phys_get_obj_air_drag(void *base);
void phys_set_obj_alpha(void *base, f32 value);
void phys_set_obj_vel(void *object, void *source);
void phys_set_obj_rot(void *base, const void *value);
void phys_set_obj_scale(void *base, void *value);
void phys_set_obj_normal(void *base, const void *value);
void phys_set_obj_flags(void *base, u64 mask);
void phys_set_obj_restitution(void *base, f32 value);
void phys_set_obj_mass(void *base, f32 value);
void phys_set_obj_static_friction(void *base, f32 value);
void phys_set_obj_pos(void *base, void *value);
void phys_set_obj_force(void *base, void *value);
void phys_set_obj_accel(void *base, void *value);
void phys_set_obj_ang_vel(void *base, void *value);
void phys_set_obj_air_drag(void *base, f32 value);
void phys_test_draw_floor_grid(s16 a, s16 b, f32 w, f32 h);
void phys_test_edit_params(u8 *obj, s16 count);
void phys_init_shadow_view(f32 width, f32 height);
s32 phys_shadow_volumes_view_callback(u32 unused_first_arg, u32 unused_second_arg);
void PhysShadowPreRend(void *context);

#endif
