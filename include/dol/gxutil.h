#ifndef DOL_GXUTIL_H
#define DOL_GXUTIL_H

/* Cached GX state setters and helpers defined in dol/av/gxcache.c and dol/av/gxutil.c. */
#include "types.h"

void fn_800720B0(s32 arg0);
void fn_8007245C(u32 value);
void fn_800724C8(void);
void fn_80072558(void);
void fn_80072864(s32 mode);
void fn_800728A8(s32 type, s32 source, s32 dest, s32 op);
void fn_80072AB0(s32 stage, s32 ras, s32 tex);
void fn_80072C24(s32 stage, s32 a, s32 b, s32 c, s32 d);
void fn_80072CC4(s32 stage, s32 a, s32 b, s32 c, s32 d);
void fn_80072D64(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out);
void fn_80072E20(s32 stage, s32 op, s32 bias, s32 scale, u8 clamp, s32 out);
void fn_80072EDC(s32 stage, s32 mode);
void fn_800734A8(s32 stage, s32 coord, s32 map, s32 color);
void fn_800735C8(s32 stage, s32 select);
void fn_80073620(s32 stage, s32 select);
void fn_80073678(u8 count);
void fn_80073778(void *object, s32 index);
void fn_80073898(u8 count);
void fn_80073C6C(s32 stage);
void fn_80074188(u32 left, u32 top, u32 width, u32 height);
void fn_800745A4(u32 coord, s32 func, s32 source, u32 matrix, u8 normalize, u32 postMatrix);
void fn_80074660(u8 count);
void fn_80074788(u8 count);
void fn_800747D0(u32 id, u8 enable, s32 ambient, s32 material, u32 lights, s32 diffuse, s32 attenuation);
void fn_80074918(u8 enable, s32 func, u8 update);

#endif
