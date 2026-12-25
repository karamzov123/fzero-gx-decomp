#ifndef REL_MAIN_REL_OBJPUT_API_H
#define REL_MAIN_REL_OBJPUT_API_H

#include "dolphin/gx/GXStruct.h"
#include "dol/av_model.h"
#include "dol/av_callback.h"
#include "types.h"

void objput_draw_model_immediate(void *obj);
void objput_init(void);
void objput_set_cull_radius_scale(f32 scale);
void objput_set_ambient_color(f32 r, f32 g, f32 b);
void objput_set_alpha(f32 alpha);
void objput_set_z_mode(u8 compareEnable, u8 compareFunc, u8 updateEnable);
u32 objput_load_or_clear_tex_mtxs(s32 enable);
void objput_set_tex_mtx(s32 index, void *mtx);
void objput_set_tex_mtx_from_translate_xy(s32 index, f32 x, f32 y);
void objput_set_mul_color(f32 r, f32 g, f32 b, f32 a);
void objput_set_add_color(f32 r, f32 g, f32 b, f32 a);
void objput_set_fog_enable(u32 enable);
void objput_set_fog(s32 type, f32 start, f32 end);
void objput_set_fog_color(u8 r, u8 g, u8 b);
AvMaterialCallback objput_set_material_callback(AvMaterialCallback callback);
AvDrawCallback objput_set_draw_callback(AvDrawCallback callback);
u32 objput_get_mtx_buffer_count(void);
void objput_set_dst_alpha(int enable, u8 alpha);
s32 objput_keep_material(AvDrawCall *call);

void objput_draw_model_at_entry(AvModel *obj, s32 index);
void objput_draw_model_unsplit(AvModel *obj);
void objput_queue_model(AvModel *obj);
void objput_queue_model_at_entry(AvModel *obj, s32 index);
void objput_draw_model_geometry(AvModel *obj);
void objput_draw_model_culled_mtxA(AvModel *obj);
void objput_draw_model_culled(AvModel *obj);

void objput_set_add_color_u8(GXColor *color);

void objput_draw_model_immediate_culled(AvModel *obj);
void objput_draw_model_immediate_culled_mtxA(AvModel *obj);

void objput_draw_model(AvModel *obj);

#endif
