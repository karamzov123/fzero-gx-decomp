#include "types.h"
#include "game/main_rel/course_work.h"
#include "rel/main_rel/camera_view.h"
#include "dolphin/gx/GXFunc.h"
#include "dolphin/os/OSArena.h"
#include "dol/gxutil.h"
#include "dol/mem_util.h"
#include "dolphin/os/OSError.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/bg_lig.h"
#include "sdk_addresses.h"

#include "game/game_main.h"




s32 bg_lig_select_light(u32 arg0, CourseObject *arg1) {
    BgLigWork *work;
    RainRippleWork *ripples;
    CourseObject *scan;

    work = (BgLigWork *)lbl_1_data_2A7E0.unk_3C;
    ripples = &work->ripples;

    switch (arg0) {
    case 0:
        work->spots.lights[work->spots.count].flags |= 0x40000000;
        work->spots.lights[work->spots.count].flags |= 0x10000000;
        work->spots.lights[work->spots.count].object = arg1;
        work->spots.count++;
        if (work->spots.count >= 32) {
            OSPanic("bg_lig.c", 0x577, "SPOT LIGHT OVER!");
        }
        break;
    case 1:
        work->spots.lights[work->spots.count].flags |= 0x40000000;
        work->spots.lights[work->spots.count].flags |= 0x20000000;
        work->spots.lights[work->spots.count].object = arg1;
        work->spots.count++;
        if (work->spots.count >= 32) {
            OSPanic("bg_lig.c", 0x57e, "SPOT LIGHT OVER!");
        }
        break;
    case 2:
        work->spots.lights[work->spots.count].flags |= 0x40000000;
        work->spots.lights[work->spots.count].flags |= 0x10000000;
        work->spots.lights[work->spots.count].flags |= 0x08000000;
        work->spots.lights[work->spots.count].object = arg1;
        work->spots.count++;
        if (work->spots.count >= 32) {
            OSPanic("bg_lig.c", 0x586, "SPOT LIGHT OVER!");
        }
        break;
    case 3:
        work->spots.lights[work->spots.count].flags |= 0x40000000;
        work->spots.lights[work->spots.count].flags |= 0x20000000;
        work->spots.lights[work->spots.count].flags |= 0x08000000;
        work->spots.lights[work->spots.count].object = arg1;
        work->spots.count++;
        if (work->spots.count >= 32) {
            OSPanic("bg_lig.c", 0x58e, "SPOT LIGHT OVER!");
        }
        break;
    case 5:
        arg1->flags |= 0x01000000;
        break;
    case 6:
        if ((s32)fn_1_58C4() <= 2) {
            arg1->flags |= 0x02000000;
            ripples->scale_s = 0x1b;
            ripples->scale_t = 0x28;
        } else {
            arg1->flags &= ~0x02000000;
        }
        break;
    case 7:
    case 8:
    case 9:
        if ((s32)fn_1_58C4() <= 2) {
            arg1->flags |= 0x02000000;
            ripples->scale_s = 0x18;
            ripples->scale_t = 0x18;
        } else {
            arg1->flags &= ~0x02000000;
        }
        break;
    case 10:
        scan = lbl_1_bss_3BE0->objects;
        work->object_index = 0;
        while (scan != arg1) {
            scan++;
            work->object_index++;
        }
        arg1->flags |= 0x80000000;
        break;
    default:
        break;
    }
    return 1;
}

#include "dolphin/GXVert.h"
extern s32 *fn_8000961C(s32);
typedef struct HeapColor { u8 r, g, b, a; } HeapColor;
extern void GXSetTevColor(s32 id, HeapColor color);
typedef struct HeapBlock {
struct HeapBlock *prev;
struct HeapBlock *next;
u32 size;
} HeapBlock;
typedef struct HeapView { f32 x, y, z; } HeapView;
static inline void VERT(f32 x, f32 y, f32 z) { GXPosition3f32(x, y, z); }
void bg_lig_draw_quad(s32 heap, HeapView *pos, f32 width, f32 height) {
HeapBlock *head;
uintptr_t lo;
uintptr_t hi;
HeapBlock *block;
u32 index;
HeapBlock *scan;
u32 count;
f32 start, end;
f32 depth;
head = (HeapBlock *)fn_8000961C(heap);
lo = (uintptr_t)OSGetArenaLo();
hi = (uintptr_t)OSGetArenaHi();
fn_80074918(0, 7, 0);
fn_80074788(1);
fn_80074660(0);
fn_80073678(1);
fn_80073C6C(0);
fn_800747D0(4, 0, 0, 0, 0, 2, 2);
fn_80072AB0(0, 0, 0);
fn_800734A8(0, 255, 255, 4);
fn_80072C24(0, 15, 15, 15, 2);
fn_80072D64(0, 0, 0, 0, 1, 0);
fn_80072CC4(0, 7, 7, 7, 1);
fn_80072E20(0, 0, 0, 0, 1, 0);
fn_800728A8(1, 4, 5, 0);
fn_80072864(2);
fn_8007245C(512);
{
HeapColor color = { 0x00, 0x00, 0x00, 0xFF };
GXSetTevColor(1, color);
}
GXBegin(128, 7, 4);
VERT(pos->x, pos->y, pos->z);
VERT(pos->x+width, pos->y, pos->z);
VERT(pos->x+width, pos->y+height, pos->z);
VERT(pos->x, pos->y+height, pos->z);
width -= 1.0f;
height -= 1.0f;
pos->x += 1.0f;
pos->y += 1.0f;
{
HeapColor color = { 0x7F, 0x7F, 0x7F, 0xFF };
GXSetTevColor(1, color);
}
GXBegin(128, 7, 4);
VERT(pos->x, pos->y, pos->z-0.001f);
VERT(pos->x+width, pos->y, pos->z-0.001f);
VERT(pos->x+width, pos->y+height, pos->z-0.001f);
VERT(pos->x, pos->y+height, pos->z-0.001f);
{
HeapColor color = { 0x00, 0xFF, 0x00, 0xFF };
GXSetTevColor(1, color);
}
GXBegin(128, 7, 4);
depth = 0.002f;
VERT(pos->x+(((lo) + 0x80000000)) *width/25165824.0f , pos->y, pos->z-depth);
VERT(pos->x+(((hi) + 0x80000000)) *width/25165824.0f , pos->y, pos->z-depth);
VERT(pos->x+(((hi) + 0x80000000)) *width/25165824.0f , pos->y+height, pos->z-depth);
VERT(pos->x+(((lo) + 0x80000000)) *width/25165824.0f , pos->y+height, pos->z-depth);
if (head) {
block = (HeapBlock *)head->size;
while (block) {
HeapColor color = { 0xFF, 0x00, 0x00, 0xFF };
GXSetTevColor(1, color);
GXBegin(128, 7, 4);
VERT(pos->x+(((uintptr_t)(block) + 0x80000000)) *width/25165824.0f , pos->y, pos->z-depth);
VERT(pos->x+width*((((uintptr_t)block+block->size) + 0x80000000)) /25165824.0f , pos->y, pos->z-depth);
VERT(pos->x+width*((((uintptr_t)block+block->size) + 0x80000000)) /25165824.0f , pos->y+height, pos->z-depth);
VERT(pos->x+(((uintptr_t)(block) + 0x80000000)) *width/25165824.0f , pos->y+height, pos->z-depth);
block = block->next;
}
head = head->next;
count = 0;
scan = head;
while (scan) {
scan = scan->next;
if (scan) {
count++;
}
}
index = 0;
while (head) {
HeapColor color = { 0x00, 0x00, 0xFF, 0xFF };
GXSetTevColor(1, color);
if (head->next) {
if (index == (lbl_801A66C8 >> 7) % count) {
HeapColor blink = { 0xFF, 0xFF, 0x00, 0xFF };
GXSetTevColor(1, blink);
}
index++;
}
GXBegin(128, 7, 4);
VERT(pos->x+(((uintptr_t)(head) + 0x80000000)) *width/25165824.0f , pos->y, pos->z-depth);
VERT(pos->x+width*((((uintptr_t)head+head->size) + 0x80000000)) /25165824.0f , pos->y, pos->z-depth);
VERT(pos->x+width*((((uintptr_t)head+head->size) + 0x80000000)) /25165824.0f , pos->y+height, pos->z-depth);
VERT(pos->x+(((uintptr_t)(head) + 0x80000000)) *width/25165824.0f , pos->y+height, pos->z-depth);
head = head->next;
}
}
}

// bg_lig_const_zero_a: returns a constant.
int bg_lig_const_zero_a(void) {
    return 0;
}

// bg_lig_const_one_a: returns a constant.
int bg_lig_const_one_a(void) {
    return 1;
}

// bg_lig_const_zero_b: returns a constant.
int bg_lig_const_zero_b(void) {
    return 0;
}

// bg_lig_const_zero_c: returns a constant.
int bg_lig_const_zero_c(void) {
    return 0;
}

// bg_lig_const_zero_d: returns a constant.
int bg_lig_const_zero_d(void) {
    return 0;
}

// bg_lig_const_zero_e: returns a constant.
int bg_lig_const_zero_e(void) {
    return 0;
}

// bg_lig_const_zero_f: returns a constant.
int bg_lig_const_zero_f(void) {
    return 0;
}

/* Gives its argument back (retail: a single blr, and the callers use the result). */
u8 bg_lig_noop_a(u8 value) {
    return value;
}

int bg_lig_callback_a(void *unused, void *arg)
{
    /* Shift-JIS: アミューズメント. The caller gets the 16 encoded bytes. */
    static char label[] __attribute__((aligned(8))) =
        "\x83\x41\x83\x7E\x83\x85\x81\x5B\x83\x59\x83\x81\x83\x93\x83\x67";

    fn_80008BA8(arg, label, sizeof(label) - 1);
    return 1;
}

// bg_lig_noop_b: empty in retail (single blr).
void bg_lig_noop_b(void) {
}

void bg_lig_map_index(u8 arg0, u8 *arg1, s8 *arg2) {
    u8 table[4] = { 6, 2, 5, 4 };

    *arg1 = table[arg0];
    *arg2 = (lbl_801A66A0 / ((arg0 + 1) * 0x1E)) & 3;
}

// bg_lig_const_one_b: returns a constant.
int bg_lig_const_one_b(u8 index) {
    return 1;
}
