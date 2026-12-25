#ifndef GAME_EMB_PROJECTION_H
#define GAME_EMB_PROJECTION_H

#include "types.h"
#include "dolphin/gx/GXTexObj.h"
#include "layout_check.h"
#include "game/main_rel/car_types.h"
#include "game/machine_record.h"
#include "game/mtx34.h"

/* The work area that projects the emblems of one custom machine onto its parts (bg_cas_c.c): emb_projection_init clears
 * it, emb_projection_setup_machine fills it from a machine record. */

/* One view of the emblem projection (0x4100 bytes). */
typedef struct {
    GXTexObj depth_tex;  /* 0x0 */
    GXTexObj emblem_tex; /* 0x20 */
    Mtx34 proj_tex_mtx;       /* 0x40 */
    Mtx34 depth_mtx;       /* 0x70 */
    Mtx34 view_mtx;       /* 0xA0 */
    u8 unused_before_depth_map[0x10];
    u8 depth_map[0x4000];   /* 0xE0 */
    f32 car_alpha;
    f32 size_x;
    f32 size_y;
    Car *obj;           /* 0x40EC */
    MachineEmblem *emblem;         /* 0x40F0 */
    MachinePart *part;           /* 0x40F4 */
    u8 pad_40F8[8];
} EmbProjectionView;

/* EmbProjection.flags */
#define PROJECTION_ALWAYS 0x20000000  /* drawn in every view */
#define PROJECTION_OWN_VIEW 0x40000000  /* a race: drawn once, in the view of its machine */
#define PROJECTION_NOT_DRAWN 0x80000000
typedef struct EmbProjection {
    Car *car;            /* 0x0 */
    u8 count;            /* 0x4 */
    u8 pad_5[3];
    f32 unread_float;    /* 0x8 */
    u32 flags;           /* 0xC */
    u8 pad_10[0x10];
    EmbProjectionView views[4];    /* 0x20 */
    s32 (*should_skip)(void);
    s32 (*can_draw)(struct EmbProjection *);
    void (*render)(struct EmbProjection *, EmbProjectionView *);    /* 0x10428 */
    void (*draw)(struct EmbProjection *, EmbProjectionView *);      /* 0x1042C */
    u8 pad_10430[0x10];
} EmbProjection;            /* 0x10440 bytes */

CHECK_SIZE(EmbProjection, 0x10440);

void emb_projection_init(EmbProjection *projectors, int count);
void emb_projection_clear_work(EmbProjection *projectors, int count);
u8 emb_projection_setup_machine(MachineRecord *record, EmbProjection *projector);
void EmbProjectionDummyObjPutMain(EmbProjection *projector);
void emb_projection_reset_view_counts(void);
void emb_projection_enable_draw(void);
void emb_projection_disable_draw(void);

/* for can_draw */
s32 emb_projection_can_draw_model(EmbProjection *projector);
s32 emb_projection_can_draw_car(EmbProjection *projector);

/* for render */
void emb_projection_draw_depth_part(EmbProjection *projector, EmbProjectionView *view);

/* for draw */
void emb_projection_draw_part_at_origin(EmbProjection *projector, EmbProjectionView *view);
void emb_projection_draw_part_placed(EmbProjection *projector, EmbProjectionView *view);
void emb_projection_draw_on_car(EmbProjection *projector, EmbProjectionView *view);
void emb_projection_draw_part(EmbProjection *projector, EmbProjectionView *view);
void emb_projection_draw_customize_part(EmbProjection *projector, EmbProjectionView *view);

#endif
