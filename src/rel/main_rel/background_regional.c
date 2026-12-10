/* Previously matched Japan/PAL units of background.c, retained until that TU matches those releases as one unit. */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/burner.h"

extern u8 lbl_1_rodata_EB4[124];
extern void *lbl_801A6410;
extern void fn_1_46B4(void *, Obj_1_bss_6EA04_Target *, u8 *, u32);
extern f32 lbl_1_rodata_4104[59];
extern Obj_1_data_27DE0 *fn_1_986A4(Obj_1_data_27DE0 *obj);
extern void fn_800794F0(Obj_1_data_27DE0 *arg0, Obj_1_data_27DE0 *arg1, s32 arg2);
extern void fn_1_98804(Obj_1_data_27DE0 *obj);
extern void fn_1_9AF80(u32 arg0, u32 arg1, u32 arg2);
extern u32 lbl_1_rodata_4210;
extern void fn_80007AB4(u32 *arg0);
extern void fn_1_9CC6C(void *arg0, s32 arg1);
extern void lbl_8006D7B0(s32);
extern s32 lbl_8006D24C(f32, f32);
extern void mathutil_mtxA_rotate_x(s16);
extern void mathutil_mtxA_rotate_y(s32);
extern s32 strlen(const char *);
extern s32 fn_8006FC5C(const char *, const char *, s32);
extern s32 fn_8006FC1C(const char *, const char *);
extern u32 fn_1_9D260(void);
extern s32 fn_1_3F0C8(void);
extern u8 lbl_1_bss_8E51D;
extern u8 fn_1_7B074(void);
extern void fn_8006FDEC(void);
extern void fn_80071718(u32);
extern void fn_800711A8(u32);
extern void fn_1_55A84(void (*callback)(void), void *arg0, s32 arg1, s32 arg2);
extern void *fn_1_12F118(void);
extern void *fn_1_36AD0(void);
extern void fn_1_14F6F8(u8 arg0, u8 arg1, u8 arg2, void *arg3);
extern void fn_80008BA8(void *arg0, const void *arg1, int arg2);

extern u32 lbl_1_rodata_4210;
extern void fn_80007AB4(u32 *arg0);
extern void fn_1_9CC6C(void *arg0, s32 arg1);
extern void fn_1_9D360(void);
extern Obj_1_data_2A7E0_At3C * lbl_801A66CC;
extern u32 fn_1_4630(u32, u32, u32, u32);
extern const f32 lbl_1_rodata_4100;
extern void *memset(void *dest, int value, u32 size);
extern u32 fn_1_584AC(void);
extern void lbl_8006D7DC(void *);
extern void lbl_8006DFC4(void *);
extern void lbl_8006E1B0(void *, void *);
extern void fn_1_862D4(u32 arg0, void *arg1);
extern u32 fn_1_1FB80(void *arg0, s32 arg1);
extern u32 fn_1_41488(u32 arg0, void *arg1);
extern void fn_1_4270C(void *arg0, u32 arg1, u32 arg2);
extern f32 lbl_1_rodata_4260[16];
extern f32 lbl_8006D0B4(f32);
extern void lbl_8006DB74(void *);
extern void lbl_8006D848(f32);
extern f32 lbl_1_rodata_26F8[22];
extern u32 lbl_1_rodata_9194[10];
extern u8 lbl_1_rodata_85AC[60];
extern const f32 lbl_1_rodata_8658;
extern const f32 lbl_1_rodata_8BA8;
extern const f32 lbl_1_rodata_8A4C;
extern s8 fn_1_A5DC4(void);
extern const f32 lbl_1_rodata_91BC;
extern void fn_1_4E724(void *);

/* fzgx:begin fn_1_9A958 noprologue */
#include "types.h"

struct fn_1_9A958_data {
    u8 pad0[0x720];
    s16 current;
    u8 pad1[0x792];
    void *entries[0x58];
    u8 indices[1];
    u8 pad2[0x1A9B];
    char string_a[0xC];
    char string_b[0x4];
    char string_c[0x4];
};

extern struct fn_1_9A958_data lbl_1_data_2A0C0;
extern int sprintf(char *, const char *, ...);
extern s32 fn_1_465D0(char *, s32);

#pragma opt_propagation off
void fn_1_9A958(int index, int flag) {
    struct fn_1_9A958_data *data = &lbl_1_data_2A0C0;
    u8 *indices = data->indices;
    u8 buffer_a[0x20];
    u8 buffer_b[0x20];
    int idx = indices[index];
    void *entry;
    void ** table;

    if (data->current != idx) {
        int offset = idx * 4;
        table = data->entries;
        entry = *(void **)((u8 *)table + offset);
        if (entry != 0) {
            sprintf((char *)buffer_a, data->string_a, data->string_b, entry);
            sprintf((char *)buffer_b, data->string_c, data->string_b, entry);
            if (flag != 0) {
                fn_1_465D0((char *)buffer_a, 2);
                fn_1_465D0((char *)buffer_b, 2);
            } else {
                fn_1_465D0((char *)buffer_a, 1);
                fn_1_465D0((char *)buffer_b, 1);
            }
        }
    }
}
#pragma opt_propagation reset
/* fzgx:end fn_1_9A958 */

/* fzgx:begin fn_1_9AA2C noprologue */
#include "types.h"

struct fn_1_9AA2C_data {
    u8 pad0[0xEB4];
    void *entries[0x58];
    u8 indices[1];
    u8 pad1[0x1A9B];
    char string_a[0xC];
    char string_b[0x4];
    char string_c[0x4];
};

extern struct fn_1_9AA2C_data lbl_1_data_2A0C0;
extern void sprintf(void *buffer, const char *format, const char *arg, ...);
extern void fn_1_46DC4(void *buffer);

#pragma opt_dead_assignments off
static inline void * * fn_1_9AA2C_read_pointer(struct fn_1_9AA2C_data * owner) { return owner->entries; }
void fn_1_9AA2C(int index) {
    struct fn_1_9AA2C_data *data = &lbl_1_data_2A0C0;
    u8 *indices = data->indices;
    void *entry = fn_1_9AA2C_read_pointer(data)[indices[index]];
    u8 buffer_b[0x20];
    u8 buffer_a[0x20];

    if (entry != 0) {
        sprintf(buffer_b, data->string_a, data->string_b, entry);
        sprintf(buffer_a, data->string_c, data->string_b, entry);
        fn_1_46DC4(buffer_b);
        fn_1_46DC4(buffer_a);
    }
}
#pragma opt_dead_assignments reset
/* fzgx:end fn_1_9AA2C */

/* fzgx:begin fn_1_9AD20 noprologue */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/burner.h"
#include "fpscr.h"
#include "psvec.h"
#include "rel/main_rel/car_test.h"
#include "rel/main_rel/screen_effect.h"
#include "rel/main_rel/background.h"
#include "mathutil_lc.h"





typedef struct {
    u8 pad[8];
    u8 *entries;
} fn_1_9D360_BurnerTable;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} fn_1_9CCE8_Vec3;

typedef struct {
    u8 pad[0x1e];
    u8 count;
} Burner;

typedef struct {
    u8 pad[0x60];
} fn_1_9CD6C_GlobalState;

typedef struct {
    f32 x, y, z;
} Vec;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} fn_1_9C724_Vec;

typedef struct {
    u8 unk_0;
    s8 unk_1;
} Obj9C;

struct fn_1_98804_Arg0 {
    u32 unk_0;
    u32 unk_4;
};

typedef struct fn_1_9AF80_Sub {
    u8 pad_0[0x8];
    u32 unk_8;
} fn_1_9AF80_Sub;

typedef struct fn_1_9AF80_Model {
    u8 pad_0[0x8];
    fn_1_9AF80_Sub *sub;
    u32 *flags;
} fn_1_9AF80_Model;

typedef struct fn_1_9AF80_Vec {
    f32 x, y, z;
} fn_1_9AF80_Vec;

typedef struct fn_1_9AF80_Track {
    s32 cursor[4];
    u32 count;
    void *keys;
} fn_1_9AF80_Track;

typedef struct fn_1_9AF80_Anim {
    f32 start;                      /* 0x00 */
    f32 end;                        /* 0x04 */
    s32 frame[4];                   /* 0x08 */
    u32 mask;                       /* 0x18 */
    fn_1_9AF80_Track scale[3];      /* 0x1C */
    fn_1_9AF80_Track rot[3];        /* 0x64 */
    fn_1_9AF80_Track pos[3];        /* 0xAC */
    fn_1_9AF80_Track visible;       /* 0xF4 */
    fn_1_9AF80_Track alpha;         /* 0x10C */
} fn_1_9AF80_Anim;

typedef struct fn_1_9AF80_Dest {
    u8 pad_0[0x10];
    fn_1_9AF80_Vec pos;
    s16 rot[3];
    fn_1_9AF80_Vec scale;
} fn_1_9AF80_Dest;

typedef struct fn_1_9AF80_Owner {
    u8 pad_0[0x4C];
    f32 frame;
} fn_1_9AF80_Owner;

typedef struct fn_1_9AF80_Entry {
    s32 lo;
    s32 hi;
    u8 unk_8;
    u8 unk_9;
    u8 pad_A;
    s8 hold;
    s32 frame[4];
} fn_1_9AF80_Entry;

typedef struct fn_1_9AF80_List {
    u32 unk_0;
    fn_1_9AF80_Owner *owner;
    s32 count;
    fn_1_9AF80_Entry *entries;
} fn_1_9AF80_List;

typedef struct fn_1_9AF80_Obj {
    u32 flags;                      /* 0x00 */
    u32 unk_4;
    fn_1_9AF80_Model *model;        /* 0x08 */
    fn_1_9AF80_Vec pos;             /* 0x0C */
    s16 rot[3];                     /* 0x18 */
    u16 mode;                       /* 0x1E */
    fn_1_9AF80_Vec scale;           /* 0x20 */
    f32 alpha;                      /* 0x2C */
    fn_1_9AF80_Anim *anim;          /* 0x30 */
    fn_1_9AF80_Dest *dest;          /* 0x34 */
    fn_1_9AF80_List *list;          /* 0x38 */
    u32 unk_3C;
} fn_1_9AF80_Obj;

typedef struct Node {
    struct Node *prev;
    struct Node *next;
} Node;

typedef struct {
    f32 x, y, z;
} fn_1_98E18_Vec;

struct FormatTable {
    const char *fmt[44][6];
};

struct FormatEntry {
    s16 f[5];
};

struct EntryTable {
    struct FormatEntry e[44];
};

typedef u32 (*FilterCallback)(u32, void *);

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Fn183D28Vec3;

typedef struct {
    u32 flags;
    s32 count;
    void *nodes;
} EffectManager;

typedef struct { u32 a, b, c; } BurnerResourceData;

typedef struct { u32 a, b; BurnerResourceData *data; u32 d; } BurnerSavedResource;

typedef struct {
    u32 x;
    u32 y;
    u32 z;
} Sig_fn_1_D7724_Vec3Bits;

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct {
    u8 pad_0[0x214];
    u16 unk_214;
} fn_1_9C724_Car;

typedef struct {
    u8 pad_0[0xB8];
    s32 unk_B8;
    u8 pad_BC[0x84];
    s32 unk_140;
} fn_1_9C724_Progress;

typedef struct {
    u8 unk_00[8];
    u32 unk_08;
    u32 unk_0C;
    u32 unk_10;
    f32 unk_14;
} Sig_fn_1_555D0_Object;

typedef u32 (*FilterCallback)(u32, void *);
extern u8 lbl_1_rodata_EB4[124];
extern void *lbl_801A6410;
extern void fn_1_46B4(u32 arg0, u32 arg1, const char *arg2, int arg3);
extern f32 lbl_1_rodata_4104[59];
extern void *fn_1_986A4(void);
extern void fn_800794F0(u8 *dst, u8 *src, s32 len);
extern void fn_1_98804(Obj_1_data_27DE0 *obj);
extern void fn_1_9AF80(fn_1_9AF80_Obj *obj, s32 count, s32 reset);
extern u32 lbl_1_rodata_4210;
extern void fn_80007AB4(u32 *arg0);
extern void fn_1_9CC6C(void *arg0, s32 arg1);
extern void lbl_8006D7B0(s32);
extern s32 lbl_8006D24C(f32, f32);
extern void mathutil_mtxA_rotate_x(s16);
extern void mathutil_mtxA_rotate_y(s32);
extern size_t strlen(const char *str);
extern s32 fn_8006FC5C(const char *, const char *, s32);
extern s32 fn_8006FC1C(const char *, const char *);
extern u32 fn_1_9D260();
extern s16 fn_1_3F0C8(void);
extern u8 lbl_1_bss_8E51D;
extern u8 fn_1_7B074(void);
extern s32 fn_8006FDEC(void);
extern void fn_80071718(u32);
extern void fn_800711A8(u32);
extern u32 fn_1_12F118(void);
extern void *fn_1_36AD0(void);
extern void fn_1_14F6F8(u8 arg0, u8 arg1, u8 arg2, void *arg3);
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern void fn_1_9D360(Burner *burner, fn_1_9D360_BurnerTable *table, u8 *indices);
extern Obj_1_data_2A7E0_At3C * lbl_801A66CC;
extern u32 fn_1_4630();
extern const f32 lbl_1_rodata_4100;
extern void *memset(void *dest, int value, u32 size);
extern u32 fn_1_584AC(void);
extern void lbl_8006D7DC(void *);
extern void lbl_8006DFC4(void *);
extern void lbl_8006E1B0(void *, void *);
extern void fn_1_862D4(u32 arg0, void *arg1);
extern u32 fn_1_1FB80(void *pos, u32 mask);
extern u32 fn_1_41488(u32 arg0, void *arg1);
extern void fn_1_4270C(void *arg0, u32 arg1, u32 arg2);
extern f32 lbl_1_rodata_4260[16];
extern f32 lbl_8006D0B4(f32);
extern void lbl_8006DB74(void *);
extern void lbl_8006D848(f32);
extern f32 lbl_1_rodata_26F8[22];
extern u32 lbl_1_rodata_9194[10];
extern u8 lbl_1_rodata_85AC[60];
extern const f32 lbl_1_rodata_8658;
extern const f32 lbl_1_rodata_8BA8;
extern const f32 lbl_1_rodata_8A4C;
extern s8 fn_1_A5DC4(void);
extern const f32 lbl_1_rodata_91BC;
extern void fn_1_4E724(void *);
extern u32 lbl_801A63C0;
extern u32 lbl_801A66A0;
extern Vec lbl_1_bss_6EA10[4];
extern u32 lbl_1_bss_6EA40[4];
extern Obj9C lbl_1_bss_9C;
extern void fn_80008BEC(void *dest, int value, u32 size);
extern void fn_1_9D9E4(void);
extern void fn_1_102FD0(void);
extern void fn_1_9AD20(void);
extern s16 fn_1_7B054(void);
extern u32 fn_1_58C4(void);
extern void fn_1_103030(void);
extern u32 fn_1_9D230();
extern void fn_1_9AD54(void);
extern void fn_1_103058(void);
extern void fn_1_9AD88(void);
extern u8 fn_1_101348__fzgx_offset_0[];
extern u8 fn_1_1013A0__fzgx_offset_0[];
extern u8 fn_1_1013C0__fzgx_offset_0[];
extern u8 fn_1_1013C4__fzgx_offset_0[];
extern u8 fn_1_101400__fzgx_offset_0[];
extern u8 fn_1_101404__fzgx_offset_0[];
extern u8 fn_1_101424__fzgx_offset_0[];
extern u8 fn_1_101428__fzgx_offset_0[];
extern u8 fn_1_101448__fzgx_offset_0[];
extern u8 fn_1_10144C__fzgx_offset_0[];
extern u8 fn_1_101454__fzgx_offset_0[];
extern u8 fn_1_150500__fzgx_offset_0[];
extern u8 fn_1_150518__fzgx_offset_0[];
extern u8 fn_1_150570__fzgx_offset_0[];
extern u8 fn_1_150574__fzgx_offset_0[];
extern u8 fn_1_1505B4__fzgx_offset_0[];
extern u8 fn_1_150608__fzgx_offset_0[];
extern u8 fn_1_150650__fzgx_offset_0[];
extern u8 fn_1_151764__fzgx_offset_0[];
extern u8 fn_1_15176C__fzgx_offset_0[];
extern u8 fn_1_153988__fzgx_offset_0[];
extern u8 fn_1_15398C__fzgx_offset_0[];
extern u8 fn_1_1539D0__fzgx_offset_0[];
extern u8 fn_1_153A28__fzgx_offset_0[];
extern u8 fn_1_153AAC__fzgx_offset_0[];
extern u8 fn_1_153AB0__fzgx_offset_0[];
extern u8 fn_1_153AF4__fzgx_offset_0[];
extern u8 fn_1_1543E8__fzgx_offset_0[];
extern u8 fn_1_154410__fzgx_offset_0[];
extern u8 fn_1_1586A8__fzgx_offset_0[];
extern u8 fn_1_1586AC__fzgx_offset_0[];
extern u8 fn_1_158980__fzgx_offset_0[];
extern u8 fn_1_158984__fzgx_offset_0[];
extern u8 fn_1_15903C__fzgx_offset_0[];
extern u8 fn_1_159040__fzgx_offset_0[];
extern u8 fn_1_159060__fzgx_offset_0[];
extern u8 fn_1_159064__fzgx_offset_0[];
extern u8 fn_1_15906C__fzgx_offset_0[];
extern u8 fn_1_15B428__fzgx_offset_0[];
extern u8 fn_1_15B42C__fzgx_offset_0[];
extern u8 fn_1_15B4F8__fzgx_offset_0[];
extern u8 fn_1_15B4FC__fzgx_offset_0[];
extern u8 fn_1_15B51C__fzgx_offset_0[];
extern u8 fn_1_15B520__fzgx_offset_0[];
extern u8 fn_1_15B540__fzgx_offset_0[];
extern u8 fn_1_15B698__fzgx_offset_0[];
extern u8 fn_1_15B70C__fzgx_offset_0[];
extern u8 fn_1_D3C00__fzgx_offset_0[];
extern u8 fn_1_D3C04__fzgx_offset_0[];
extern u8 fn_1_D3C58__fzgx_offset_0[];
extern u8 fn_1_D3CF4__fzgx_offset_0[];
extern u8 fn_1_D3DDC__fzgx_offset_0[];
extern u8 fn_1_D3E08__fzgx_offset_0[];
extern u8 fn_1_D3E8C__fzgx_offset_0[];
extern u8 fn_1_D5C68__fzgx_offset_0[];
extern u8 fn_1_D5C70__fzgx_offset_0[];
extern u8 fn_1_D720C__fzgx_offset_0[];
extern u8 fn_1_D7274__fzgx_offset_0[];
extern u8 fn_1_D744C__fzgx_offset_0[];
extern u8 fn_1_D74C4__fzgx_offset_0[];
extern u8 fn_1_D75CC__fzgx_offset_0[];
extern u8 fn_1_D7688__fzgx_offset_0[];
extern u8 fn_1_D76EC__fzgx_offset_0[];
extern u8 fn_1_D8F4C__fzgx_offset_0[];
extern u8 fn_1_D8FC4__fzgx_offset_0[];
extern u8 fn_1_DA7B8__fzgx_offset_0[];
extern u8 fn_1_DA7E4__fzgx_offset_0[];
extern u8 fn_1_DA9F0__fzgx_offset_0[];
extern u8 fn_1_DAA34__fzgx_offset_0[];
extern u8 fn_1_DAA58__fzgx_offset_0[];
extern u8 fn_1_DAAC4__fzgx_offset_0[];
extern u8 fn_1_DAAF8__fzgx_offset_0[];
extern u8 fn_1_DAB5C__fzgx_offset_0[];
extern u8 fn_1_DABB4__fzgx_offset_0[];
extern u8 fn_1_DAD68__fzgx_offset_0[];
extern u8 fn_1_DAD6C__fzgx_offset_0[];
extern u8 fn_1_DADA8__fzgx_offset_0[];
extern u8 fn_1_DAE24__fzgx_offset_0[];
extern u8 fn_1_DAEF8__fzgx_offset_0[];
extern u8 fn_1_DAEFC__fzgx_offset_0[];
extern u8 fn_1_DAF90__fzgx_offset_0[];
extern u8 fn_1_DC1B8__fzgx_offset_0[];
extern u8 fn_1_DC1C0__fzgx_offset_0[];
extern u8 fn_1_DC204__fzgx_offset_0[];
extern u8 fn_1_DC208__fzgx_offset_0[];
extern u8 fn_1_DC264__fzgx_offset_0[];
extern u8 fn_1_DC268__fzgx_offset_0[];
extern u8 fn_1_DC2F8__fzgx_offset_0[];
extern u8 fn_1_DC33C__fzgx_offset_0[];
extern u8 fn_1_DC3A0__fzgx_offset_0[];
extern u8 fn_1_DCB9C__fzgx_offset_0[];
extern u8 fn_1_DCBF4__fzgx_offset_0[];
extern u8 fn_1_F5AAC__fzgx_offset_0[];
extern u8 fn_1_F5AB0__fzgx_offset_0[];
extern u8 fn_1_F5AEC__fzgx_offset_0[];
extern u8 fn_1_F5AF0__fzgx_offset_0[];
extern u8 fn_1_F5B38__fzgx_offset_0[];
extern u8 fn_1_F5B3C__fzgx_offset_0[];
extern u8 fn_1_F5B84__fzgx_offset_0[];
extern u8 fn_1_F70C0__fzgx_offset_0[];
extern u8 fn_1_F70C8__fzgx_offset_0[];
extern u8 fn_1_FA6C0__fzgx_offset_0[];
extern u8 fn_1_FA75C__fzgx_offset_0[];
extern u8 fn_1_FA82C__fzgx_offset_0[];
extern u8 fn_1_FA830__fzgx_offset_0[];
extern u8 fn_1_FA854__fzgx_offset_0[];
extern u8 fn_1_FA878__fzgx_offset_0[];
extern u8 fn_1_FA898__fzgx_offset_0[];
extern u8 fn_1_FB770__fzgx_offset_0[];
extern u8 fn_1_FB798__fzgx_offset_0[];
extern u8 fn_1_FE5E0__fzgx_offset_0[];
extern u8 fn_1_FE5E4__fzgx_offset_0[];
extern u8 fn_1_FE640__fzgx_offset_0[];
extern u8 fn_1_FE644__fzgx_offset_0[];
extern u8 fn_1_FE780__fzgx_offset_0[];
extern u8 fn_1_FE784__fzgx_offset_0[];
extern u8 fn_1_FE7D4__fzgx_offset_0[];
extern u8 lbl_1_data_1E968__fzgx_offset_0[];
extern u8 lbl_1_data_1E974__fzgx_offset_0[];
extern u8 lbl_1_data_1E980__fzgx_offset_0[];
extern u8 lbl_1_data_1E98C__fzgx_offset_0[];
extern u8 lbl_1_data_1E998__fzgx_offset_0[];
extern u8 lbl_1_data_1E9A4__fzgx_offset_0[];
extern u8 lbl_1_data_1E9B0__fzgx_offset_0[];
extern u8 lbl_1_data_1E9BC__fzgx_offset_0[];
extern u8 lbl_1_data_1E9C8__fzgx_offset_0[];
extern u8 lbl_1_data_1E9D4__fzgx_offset_0[];
extern u8 lbl_1_data_1E9E0__fzgx_offset_0[];
extern u8 lbl_1_data_1E9EC__fzgx_offset_0[];
extern u8 lbl_1_data_1E9F8__fzgx_offset_0[];
extern u8 lbl_1_data_1EA04__fzgx_offset_0[];
extern u8 lbl_1_data_1EA10__fzgx_offset_0[];
extern u8 lbl_1_data_1EA1C__fzgx_offset_0[];
extern u8 lbl_1_data_1EA34__fzgx_offset_0[];
extern u8 lbl_1_data_1EA40__fzgx_offset_0[];
extern u8 lbl_1_data_1EA4C__fzgx_offset_0[];
extern u8 lbl_1_data_1EA58__fzgx_offset_0[];
extern u8 lbl_1_data_1EA64__fzgx_offset_0[];
extern u8 lbl_1_data_1ED48__fzgx_offset_0[];
extern u8 lbl_1_data_1ED54__fzgx_offset_0[];
extern u8 lbl_1_data_1ED60__fzgx_offset_0[];
extern u8 lbl_1_data_1ED6C__fzgx_offset_0[];
extern u8 lbl_1_data_1ED78__fzgx_offset_0[];
extern u8 lbl_1_data_1ED84__fzgx_offset_0[];
extern u8 lbl_1_data_1ED90__fzgx_offset_0[];
extern u8 lbl_1_data_1ED9C__fzgx_offset_0[];
extern u8 lbl_1_data_1EDA8__fzgx_offset_0[];
extern u8 lbl_1_data_1EDB4__fzgx_offset_0[];
extern u8 lbl_1_data_1EDC0__fzgx_offset_0[];
extern u8 lbl_1_data_1EDCC__fzgx_offset_0[];
extern u8 lbl_1_data_1EDD8__fzgx_offset_0[];
extern u8 lbl_1_data_1EDE4__fzgx_offset_0[];
extern u8 lbl_1_data_1EDF0__fzgx_offset_0[];
extern u8 lbl_1_data_1EDFC__fzgx_offset_0[];
extern u8 lbl_1_data_1EE08__fzgx_offset_0[];
extern u8 lbl_1_data_1EE14__fzgx_offset_0[];
extern u8 lbl_1_data_1EE20__fzgx_offset_0[];
extern u8 lbl_1_data_1EE2C__fzgx_offset_0[];
extern u8 lbl_1_data_1EE38__fzgx_offset_0[];
extern u8 lbl_1_data_2A0C0__fzgx_offset_0[];
extern u8 lbl_1_data_2A0D0__fzgx_offset_0[];
extern u8 lbl_1_data_2A0E0__fzgx_offset_0[];
extern u8 lbl_1_data_2A0EC__fzgx_offset_0[];
extern u8 lbl_1_data_2A0F8__fzgx_offset_0[];
extern u8 lbl_1_data_2A10C__fzgx_offset_0[];
extern u8 lbl_1_data_2A13C__fzgx_offset_0[];
extern u8 lbl_1_data_2A144__fzgx_offset_0[];
extern u8 lbl_1_data_2A14C__fzgx_offset_0[];
extern u8 lbl_1_data_2A15C__fzgx_offset_0[];
extern u8 lbl_1_data_2A16C__fzgx_offset_0[];
extern u8 lbl_1_data_2A17C__fzgx_offset_0[];
extern u8 lbl_1_data_2A18C__fzgx_offset_0[];
extern u8 lbl_1_data_2A19C__fzgx_offset_0[];
extern u8 lbl_1_data_2A1AC__fzgx_offset_0[];
extern u8 lbl_1_data_2A1FC__fzgx_offset_0[];
extern u8 lbl_1_data_2A200__fzgx_offset_0[];
extern u8 lbl_1_data_2A210__fzgx_offset_0[];
extern u8 lbl_1_data_2A21C__fzgx_offset_0[];
extern u8 lbl_1_data_2A228__fzgx_offset_0[];
extern u8 lbl_1_data_2A234__fzgx_offset_0[];
extern u8 lbl_1_data_2A240__fzgx_offset_0[];
extern u8 lbl_1_data_2A250__fzgx_offset_0[];
extern u8 lbl_1_data_2A260__fzgx_offset_0[];
extern u8 lbl_1_data_2A270__fzgx_offset_0[];
extern u8 lbl_1_data_2A280__fzgx_offset_0[];
extern u8 lbl_1_data_2A290__fzgx_offset_0[];
extern u8 lbl_1_data_2A2A0__fzgx_offset_0[];
extern u8 lbl_1_data_2A2AC__fzgx_offset_0[];
extern u8 lbl_1_data_2A30C__fzgx_offset_0[];
extern u8 lbl_1_data_2A314__fzgx_offset_0[];
extern u8 lbl_1_data_2A31C__fzgx_offset_0[];
extern u8 lbl_1_data_2A32C__fzgx_offset_0[];
extern u8 lbl_1_data_2A33C__fzgx_offset_0[];
extern u8 lbl_1_data_2A34C__fzgx_offset_0[];
extern u8 lbl_1_data_2A35C__fzgx_offset_0[];
extern u8 lbl_1_data_2A37C__fzgx_offset_0[];
extern u8 lbl_1_data_2A384__fzgx_offset_0[];
extern u8 lbl_1_data_2A3B4__fzgx_offset_0[];
extern u8 lbl_1_data_2A3C4__fzgx_offset_0[];
extern u8 lbl_1_data_2A3CC__fzgx_offset_0[];
extern u8 lbl_1_data_2A3DC__fzgx_offset_0[];
extern u8 lbl_1_data_2A3EC__fzgx_offset_0[];
extern u8 lbl_1_data_2A3FC__fzgx_offset_0[];
extern u8 lbl_1_data_2A40C__fzgx_offset_0[];
extern u8 lbl_1_data_2A41C__fzgx_offset_0[];
extern u8 lbl_1_data_2A444__fzgx_offset_0[];
extern u8 lbl_1_data_2A46C__fzgx_offset_0[];
extern u8 lbl_1_data_2A474__fzgx_offset_0[];
extern u8 lbl_1_data_2A47C__fzgx_offset_0[];
extern u8 lbl_1_data_2A484__fzgx_offset_0[];
extern u8 lbl_1_data_2A494__fzgx_offset_0[];
extern u8 lbl_1_data_2A49C__fzgx_offset_0[];
extern u8 lbl_1_data_2A4B4__fzgx_offset_0[];
extern u8 lbl_1_data_2A4C0__fzgx_offset_0[];
extern u8 lbl_1_data_2A4D4__fzgx_offset_0[];
extern u8 lbl_1_data_2A4E8__fzgx_offset_0[];
extern u8 lbl_1_data_2A508__fzgx_offset_0[];
extern u8 lbl_1_data_2A518__fzgx_offset_0[];
extern u8 lbl_1_data_2A528__fzgx_offset_0[];
extern u8 lbl_1_data_2A530__fzgx_offset_0[];
extern u8 lbl_1_data_2A538__fzgx_offset_0[];
extern u8 lbl_1_data_2A544__fzgx_offset_0[];
extern u8 lbl_1_data_2A55C__fzgx_offset_0[];
extern u8 lbl_1_data_2A570__fzgx_offset_0[];
extern u8 lbl_1_data_2A580__fzgx_offset_0[];
extern u8 lbl_1_data_2A5D0__fzgx_offset_0[];
extern u8 lbl_1_data_2A5DC__fzgx_offset_0[];
extern u8 lbl_1_data_2A5EC__fzgx_offset_0[];
extern u8 lbl_1_data_2A5F8__fzgx_offset_0[];
extern u8 lbl_1_data_2A608__fzgx_offset_0[];
extern u8 lbl_1_data_2A618__fzgx_offset_0[];
extern u8 lbl_1_data_2A624__fzgx_offset_0[];
extern u8 lbl_1_data_2A62C__fzgx_offset_0[];
extern u8 lbl_1_data_2A664__fzgx_offset_0[];
extern u8 lbl_1_data_2A66C__fzgx_offset_0[];
extern u8 lbl_1_data_2A674__fzgx_offset_0[];
extern u8 lbl_1_data_2A684__fzgx_offset_0[];
extern u8 lbl_1_data_2A690__fzgx_offset_0[];
extern u8 lbl_1_data_2A69C__fzgx_offset_0[];
extern u8 lbl_1_data_2A6A8__fzgx_offset_0[];
extern u8 lbl_1_data_2A6B4__fzgx_offset_0[];
extern u8 lbl_1_data_2A6C0__fzgx_offset_0[];
extern u8 lbl_1_data_2A6F0__fzgx_offset_0[];
extern u8 lbl_1_data_2A6F8__fzgx_offset_0[];
extern u8 lbl_1_data_2A700__fzgx_offset_0[];
extern u8 lbl_1_data_2A70C__fzgx_offset_0[];
extern u8 lbl_1_data_2A718__fzgx_offset_0[];
extern u8 lbl_1_data_2A724__fzgx_offset_0[];
extern u8 lbl_1_data_2A730__fzgx_offset_0[];
extern u8 lbl_1_data_2A740__fzgx_offset_0[];
extern u8 lbl_1_data_2A74C__fzgx_offset_0[];
extern u8 lbl_1_data_2A758__fzgx_offset_0[];
extern u8 lbl_1_data_2A764__fzgx_offset_0[];
extern u8 lbl_1_data_2A774__fzgx_offset_0[];
extern u8 lbl_1_data_2A980__fzgx_offset_0[];
extern u8 lbl_1_data_2A988__fzgx_offset_0[];
extern u8 lbl_1_data_2A994__fzgx_offset_0[];
extern u8 lbl_1_data_2A9A0__fzgx_offset_0[];
extern u8 lbl_1_data_2A9AC__fzgx_offset_0[];
extern u8 lbl_1_data_2A9B8__fzgx_offset_0[];
extern u8 lbl_1_data_2A9C4__fzgx_offset_0[];
extern u8 lbl_1_data_2A9D0__fzgx_offset_0[];
extern u8 lbl_1_data_2A9DC__fzgx_offset_0[];
extern u8 lbl_1_data_2A9EC__fzgx_offset_0[];
extern u8 lbl_1_data_2A9F8__fzgx_offset_0[];
extern u8 lbl_1_data_2AA04__fzgx_offset_0[];
extern u8 lbl_1_data_2AA14__fzgx_offset_0[];
extern u8 lbl_1_data_2AA7C__fzgx_offset_0[];
extern u8 lbl_1_data_2AA8C__fzgx_offset_0[];
extern u8 lbl_1_data_2AA9C__fzgx_offset_0[];
extern u8 lbl_1_data_2AAAC__fzgx_offset_0[];
extern u8 lbl_1_data_2AABC__fzgx_offset_0[];
extern u8 lbl_1_data_2AAD0__fzgx_offset_0[];
extern u8 lbl_1_data_2AAE4__fzgx_offset_0[];
extern u8 lbl_1_data_2AAF8__fzgx_offset_0[];
extern u8 lbl_1_data_2AB08__fzgx_offset_0[];
extern u8 lbl_1_data_2AB1C__fzgx_offset_0[];
extern u8 lbl_1_data_2AB2C__fzgx_offset_0[];
extern u8 lbl_1_data_2AB40__fzgx_offset_0[];
extern u8 lbl_1_data_2AEC4__fzgx_offset_0[];
extern u8 lbl_1_data_2AECC__fzgx_offset_0[];
extern u8 lbl_1_data_2AED4__fzgx_offset_0[];
extern u8 lbl_1_data_2AEE0__fzgx_offset_0[];
extern u8 lbl_1_data_2AEE8__fzgx_offset_0[];
extern u8 lbl_1_data_2AEF4__fzgx_offset_0[];
extern u8 lbl_1_data_2AEFC__fzgx_offset_0[];
extern u8 lbl_1_data_2AF04__fzgx_offset_0[];
extern u8 lbl_1_data_2AF10__fzgx_offset_0[];
extern u8 lbl_1_data_2AF18__fzgx_offset_0[];
extern u8 lbl_1_data_2AF20__fzgx_offset_0[];
extern u8 lbl_1_data_2AF2C__fzgx_offset_0[];
extern u8 lbl_1_data_2AF34__fzgx_offset_0[];
extern u8 lbl_1_data_2AF3C__fzgx_offset_0[];
extern u8 lbl_1_data_2AF44__fzgx_offset_0[];
extern u8 lbl_1_data_2AF4C__fzgx_offset_0[];
extern u8 lbl_1_data_2AF54__fzgx_offset_0[];
extern u8 lbl_1_data_2AF60__fzgx_offset_0[];
extern u8 lbl_1_data_2AF68__fzgx_offset_0[];
extern u8 lbl_1_data_2B15C__fzgx_offset_0[];
extern u8 lbl_1_data_2B160__fzgx_offset_0[];
extern u8 lbl_1_data_2B16C__fzgx_offset_0[];
extern u8 lbl_1_data_2B178__fzgx_offset_0[];
extern u8 lbl_1_data_2B184__fzgx_offset_0[];
extern u8 lbl_1_data_2B190__fzgx_offset_0[];
extern u8 lbl_1_data_2B19C__fzgx_offset_0[];
extern u8 lbl_1_data_2B1A8__fzgx_offset_0[];
extern u8 lbl_1_data_2B1B8__fzgx_offset_0[];
extern u8 lbl_1_data_2B1C4__fzgx_offset_0[];
extern u8 lbl_1_data_2B1D0__fzgx_offset_0[];
extern u8 lbl_1_data_2B1E0__fzgx_offset_0[];
extern u8 lbl_1_data_2B1F0__fzgx_offset_0[];
extern u8 lbl_1_data_2B1FC__fzgx_offset_0[];
extern u8 lbl_1_data_2B208__fzgx_offset_0[];
extern u8 lbl_1_data_2B218__fzgx_offset_0[];
extern u8 lbl_1_data_2B220__fzgx_offset_0[];
extern u8 lbl_1_data_2B230__fzgx_offset_0[];
extern u8 lbl_1_data_2B240__fzgx_offset_0[];
extern u8 lbl_1_data_2B248__fzgx_offset_0[];
extern u8 lbl_1_data_2B258__fzgx_offset_0[];
extern u8 lbl_1_data_2B268__fzgx_offset_0[];
extern u8 lbl_1_data_2B274__fzgx_offset_0[];
extern u8 lbl_1_data_2B284__fzgx_offset_0[];
extern u8 lbl_1_data_2B294__fzgx_offset_0[];
extern u8 lbl_1_data_2B2A4__fzgx_offset_0[];
extern u8 lbl_1_data_2B2AC__fzgx_offset_0[];
extern u8 lbl_1_data_2B474__fzgx_offset_0[];
extern u8 lbl_1_data_2B47C__fzgx_offset_0[];
extern u8 lbl_1_data_2B48C__fzgx_offset_0[];
extern u8 lbl_1_data_2B49C__fzgx_offset_0[];
extern u8 lbl_1_data_2B4AC__fzgx_offset_0[];
extern u8 lbl_1_data_2B4BC__fzgx_offset_0[];
extern u8 lbl_1_data_2B4CC__fzgx_offset_0[];
extern u8 lbl_1_data_2B4DC__fzgx_offset_0[];
extern u8 lbl_1_data_2B4EC__fzgx_offset_0[];
extern u8 lbl_1_data_2B4FC__fzgx_offset_0[];
extern u8 lbl_1_data_2B50C__fzgx_offset_0[];
extern u8 lbl_1_data_2B520__fzgx_offset_0[];
extern u8 lbl_1_data_2B530__fzgx_offset_0[];
extern u8 lbl_1_data_2B540__fzgx_offset_0[];
extern u8 lbl_1_data_2B550__fzgx_offset_0[];
extern u8 lbl_1_data_2B560__fzgx_offset_0[];
extern u8 lbl_1_data_2B574__fzgx_offset_0[];
extern u8 lbl_1_data_2B584__fzgx_offset_0[];
extern u8 lbl_1_data_2B594__fzgx_offset_0[];
extern u8 lbl_1_data_2B5A4__fzgx_offset_0[];
extern u8 lbl_1_data_2B5B4__fzgx_offset_0[];
extern u8 lbl_1_data_2B5C4__fzgx_offset_0[];
extern u8 lbl_1_data_2B5D4__fzgx_offset_0[];
extern u8 lbl_1_data_2B5E4__fzgx_offset_0[];
extern u8 lbl_1_data_2B5F4__fzgx_offset_0[];
extern u8 lbl_1_data_2B604__fzgx_offset_0[];
extern u8 lbl_1_data_2B614__fzgx_offset_0[];
extern u8 lbl_1_data_2B624__fzgx_offset_0[];
extern u8 lbl_1_data_2B634__fzgx_offset_0[];
extern u8 lbl_1_data_2B644__fzgx_offset_0[];
extern u8 lbl_1_data_2B654__fzgx_offset_0[];
extern u8 lbl_1_data_2B664__fzgx_offset_0[];
extern u8 lbl_1_data_2B678__fzgx_offset_0[];
extern u8 lbl_1_data_2B68C__fzgx_offset_0[];
extern u8 lbl_1_data_2B6A0__fzgx_offset_0[];
extern u8 lbl_1_data_2B6B4__fzgx_offset_0[];
extern u8 lbl_1_data_2B6C8__fzgx_offset_0[];
extern u8 lbl_1_data_2B6D8__fzgx_offset_0[];
extern u8 lbl_1_data_2B6E8__fzgx_offset_0[];
extern u8 lbl_1_data_2B6F8__fzgx_offset_0[];
extern u8 lbl_1_data_2B708__fzgx_offset_0[];
extern u8 lbl_1_data_2B718__fzgx_offset_0[];
extern u8 lbl_1_data_2B728__fzgx_offset_0[];
extern u8 lbl_1_data_2B738__fzgx_offset_0[];
extern u8 lbl_1_data_2B748__fzgx_offset_0[];
extern u8 lbl_1_data_2B758__fzgx_offset_0[];
extern u8 lbl_1_data_2B768__fzgx_offset_0[];
extern u8 lbl_1_data_2B77C__fzgx_offset_0[];
extern u8 lbl_1_data_2B790__fzgx_offset_0[];
extern u8 lbl_1_data_2B7A4__fzgx_offset_0[];
extern u8 lbl_1_data_2B7B8__fzgx_offset_0[];
extern u8 lbl_1_data_2B7CC__fzgx_offset_0[];
extern u8 lbl_1_data_2B7E0__fzgx_offset_0[];
extern u8 lbl_1_data_2B7F4__fzgx_offset_0[];
extern u8 lbl_1_data_2B808__fzgx_offset_0[];
extern u8 lbl_1_data_2B81C__fzgx_offset_0[];
extern u8 lbl_1_data_2B830__fzgx_offset_0[];
extern u8 lbl_1_data_2B840__fzgx_offset_0[];
extern u8 lbl_1_data_2B850__fzgx_offset_0[];
extern u8 lbl_1_data_2B860__fzgx_offset_0[];
extern u8 lbl_1_data_2B870__fzgx_offset_0[];
extern u8 lbl_1_data_2B884__fzgx_offset_0[];
extern u8 lbl_1_data_2B894__fzgx_offset_0[];
extern u8 lbl_1_data_2B8A4__fzgx_offset_0[];
extern u8 lbl_1_data_2B8B4__fzgx_offset_0[];
extern u8 lbl_1_data_2B8C4__fzgx_offset_0[];
extern u8 lbl_1_data_2B8D8__fzgx_offset_0[];
extern u8 lbl_1_data_2B8EC__fzgx_offset_0[];
extern u8 lbl_1_data_2B900__fzgx_offset_0[];
extern u8 lbl_1_data_2B914__fzgx_offset_0[];
extern u8 lbl_1_data_2B928__fzgx_offset_0[];
extern u8 lbl_1_data_2B93C__fzgx_offset_0[];
extern u8 lbl_1_data_2B948__fzgx_offset_0[];
extern u8 lbl_1_data_2B954__fzgx_offset_0[];
extern u8 lbl_1_data_2B960__fzgx_offset_0[];
extern u8 lbl_1_data_2B96C__fzgx_offset_0[];
extern u8 lbl_1_data_2B97C__fzgx_offset_0[];
extern u8 lbl_1_data_2B990__fzgx_offset_0[];
extern u8 lbl_1_data_2B9A4__fzgx_offset_0[];
extern u8 lbl_1_data_2B9B8__fzgx_offset_0[];
extern u8 lbl_1_data_2B9CC__fzgx_offset_0[];
extern u8 lbl_1_data_2B9DC__fzgx_offset_0[];
extern u8 lbl_1_data_2B9F0__fzgx_offset_0[];
extern u8 lbl_1_data_2BA04__fzgx_offset_0[];
extern u8 lbl_1_data_2BA18__fzgx_offset_0[];
extern u8 lbl_1_data_2BA2C__fzgx_offset_0[];
extern u8 lbl_1_data_2BA40__fzgx_offset_0[];
extern u8 lbl_1_data_2BA4C__fzgx_offset_0[];
extern u8 lbl_1_data_2BA58__fzgx_offset_0[];
extern u8 lbl_1_data_2BA64__fzgx_offset_0[];
extern u8 lbl_1_data_2BA70__fzgx_offset_0[];
extern u8 lbl_1_data_2BA80__fzgx_offset_0[];
extern u8 lbl_1_data_2BA94__fzgx_offset_0[];
extern u8 lbl_1_data_2BAA8__fzgx_offset_0[];
extern u8 lbl_1_data_2BABC__fzgx_offset_0[];
extern u8 lbl_1_data_2BAD0__fzgx_offset_0[];
extern u8 lbl_1_data_2BAE8__fzgx_offset_0[];
extern u8 lbl_1_data_2BAFC__fzgx_offset_0[];
extern u8 lbl_1_data_2BB10__fzgx_offset_0[];
extern u8 lbl_1_data_2BB24__fzgx_offset_0[];
extern u8 lbl_1_data_2BB38__fzgx_offset_0[];
extern u8 lbl_1_data_2BB48__fzgx_offset_0[];
extern u8 lbl_1_data_2BB58__fzgx_offset_0[];
extern u8 lbl_1_data_2BB68__fzgx_offset_0[];
extern u8 lbl_1_data_2BB78__fzgx_offset_0[];
extern u8 lbl_1_data_2BB88__fzgx_offset_0[];
extern u8 lbl_1_data_2BB9C__fzgx_offset_0[];
extern u8 lbl_1_data_2BBB0__fzgx_offset_0[];
extern u8 lbl_1_data_2BBC4__fzgx_offset_0[];
extern u8 lbl_1_data_2BBD8__fzgx_offset_0[];
extern u8 lbl_1_data_2BBEC__fzgx_offset_0[];
extern u8 lbl_1_data_2BC00__fzgx_offset_0[];
extern u8 lbl_1_data_2BC14__fzgx_offset_0[];
extern u8 lbl_1_data_2BC28__fzgx_offset_0[];
extern u8 lbl_1_data_2BC3C__fzgx_offset_0[];
extern u8 lbl_1_data_2BC50__fzgx_offset_0[];
extern u8 lbl_1_data_2BC64__fzgx_offset_0[];
extern u8 lbl_1_data_2BC78__fzgx_offset_0[];
extern u8 lbl_1_data_2BC8C__fzgx_offset_0[];
extern u8 lbl_1_data_2BCA0__fzgx_offset_0[];
extern u8 lbl_1_data_2BCB4__fzgx_offset_0[];
extern u8 lbl_1_data_2BCC4__fzgx_offset_0[];
extern u8 lbl_1_data_2BCD0__fzgx_offset_0[];
extern u8 lbl_1_data_2BCDC__fzgx_offset_0[];
extern u8 lbl_1_data_2BCE8__fzgx_offset_0[];
extern u8 lbl_1_data_2BCF4__fzgx_offset_0[];
extern u8 lbl_1_data_2BD00__fzgx_offset_0[];
extern u8 lbl_1_data_2BD10__fzgx_offset_0[];
extern u8 lbl_1_data_2BD20__fzgx_offset_0[];
extern u8 lbl_1_data_2BD30__fzgx_offset_0[];
extern u8 lbl_1_data_2BD40__fzgx_offset_0[];
extern u8 lbl_1_data_2C7BC__fzgx_offset_0[];
extern u8 lbl_1_data_2C7C0__fzgx_offset_0[];
extern u8 lbl_1_data_2C7E4__fzgx_offset_0[];
extern u8 lbl_1_data_2C7E8__fzgx_offset_0[];
extern u8 lbl_1_data_2C7F0__fzgx_offset_0[];
extern u8 lbl_1_data_2C7F8__fzgx_offset_0[];
extern u8 lbl_1_data_2C804__fzgx_offset_0[];
extern u8 lbl_1_data_2C80C__fzgx_offset_0[];
extern u8 lbl_1_data_2C818__fzgx_offset_0[];
extern u8 lbl_1_data_2C824__fzgx_offset_0[];
extern u8 lbl_1_data_2C86C__fzgx_offset_0[];
extern u8 lbl_1_data_2C870__fzgx_offset_0[];
extern u8 lbl_1_data_2C890__fzgx_offset_0[];
extern u8 lbl_1_data_2C8B0__fzgx_offset_0[];
extern u8 lbl_1_data_2C8D0__fzgx_offset_0[];
extern int sprintf(char *s, const char *format, ...);
extern s32 fn_1_46DC4(s32 value);
extern u32 lbl_1_bss_6EA50;
extern u32 lbl_1_bss_6EA54;
extern s32 fn_1_45D0();
extern void fn_1_103054(void);
extern void fn_1_9D2EC(void);
extern void *fn_1_D3A4C(void *name);
extern void *fn_1_D3768(void *name, void *user);
extern u32 fn_80077D40(void *archive);
extern u32 fn_80077BD4();
extern void fn_1_9CF78(void *arg0, FilterCallback arg1);
extern void fn_1_9D994(int);
extern s8 fn_1_86624(void);
extern void fn_1_9ADCC(Obj_1_data_2A7E0_At3C *, s32);
extern void fn_1_42E74(void *object);
extern f32 fn_1_9E170(s32 count, const BackgroundCurveKey *keys, s32 *cursor, f32 t);
extern void lbl_8006DFE8(Fn183D28Vec3 *);
extern s32 fn_1_79C88(EffectManager *manager, u32 *out, s32 reverse, f32 value);
extern u8 lbl_1_data_2CB8C__fzgx_offset_0[];
extern u8 lbl_1_data_2CBDC__fzgx_offset_0[];
extern BurnerSavedResource lbl_1_bss_6EA58;
extern BurnerSavedResource lbl_1_bss_6EA68;
extern u32 lbl_1_bss_38460[21];
extern f32 lbl_8006DAEC(void);
extern s32 fn_1_6F84(void);
extern u32 fn_1_20A5C(void *, void *);
extern u32 fn_1_79E54(void *, void *, void *, u32, f32);
extern u32 fn_1_7A240(void *, void *, void *, void *, f32);
extern void fn_800720B0(s32 arg0);
extern void lbl_8006D1BC(s16, f32 *, f32 *);
extern u32 lbl_8006D9E8(f32, f32, f32);
extern u32 mathutil_mtxA_rotate_z(u32);
extern void GXInvalidateTexAll(void);
extern void fn_1_566EC(int enable, u8 alpha);
extern void fn_1_9CCE8(s32 arg0);
extern void fn_1_9CD6C(void *arg0, f32 arg1);
extern void fn_1_D7724(Sig_fn_1_D7724_Vec3Bits *, s32);
extern void fn_8006E250(Vec3f *, Vec3f *);
extern void lbl_8006DCA4(void);
extern void lbl_8006E0A4(u32);
extern void lbl_8006E13C(void *);
extern void fn_1_D7758(Vec *pos, f32 scale);
extern void fn_1_D76F0(const f32 *src, s16 index);
extern s32 fn_1_54F5C(void *arg0, f32 arg1, f32 arg2);
extern void lbl_8006DB30(void);
extern void fn_80072558(void);
extern void fn_1_5638C(u32 value);
extern void fn_1_5631C(const u32 *);
extern void fn_1_5616C(s32 index, f32 x, f32 y);
extern u32 fn_1_56018(s32 enable);
extern void fn_1_56000(u8 compareEnable, u8 compareFunc, u8 updateEnable);
extern void fn_1_55FC4(f32 scale);
extern void fn_1_55FF0(f32 scale);
extern void fn_1_556B8(void *value);
extern void fn_1_553C4(void *value, void *arg);
extern void fn_1_55210(void *value);
extern void fn_1_9D3E8(void *arg0, void *arg1, void *arg2);
extern void fn_1_55678(void *value);
extern void fn_80077E0C(void *);
extern void fn_80076134(void);
extern void fn_80077E7C(void *);
extern u32 fn_1_5910(void);
extern s16 camera_get_mode(void);
extern u32 fn_1_8C5DC(u32 index);
extern s32 fn_1_7000(void);
extern void *fn_1_86254(int index);
extern u32 fn_1_8627C(s32 index);
extern u32 fn_1_864E8(int index);
extern u32 camera_forward_status(void);
extern u8 fn_1_12850(void);
extern u32 fn_1_1FC98(void *pos, u32 mask);
extern u32 camera_is_mode_0x0b(void);
extern void fn_8006E294(fn_1_9CCE8_Vec3 *);
extern const u8 lbl_1_rodata_41F0[];
extern u32 lbl_801A6D00;
extern u32 lbl_1_bss_6EA78;
extern u32 lbl_1_bss_6EA7C;
extern const f32 lbl_1_rodata_41FC;
extern u8 * fn_1_14F04(void);
extern f32 lbl_1_rodata_4244[7];
extern void fn_1_17920(s32 index, f32 t, void *arg1);
extern void fn_1_85C58(s32 index, f32 arg1);
extern void GXPeekZ(u32, u32, void *);
extern void GXPokeAlphaRead(u32 arg0);
extern void fn_8003432C(u32, u32, u32 *);
extern void fn_80006E10(const char *path);
extern s32 fn_1_45730(void *, void *);
extern s32 fn_1_45B2C(void *);
extern void fn_1_458A0(void *, void *, u32, u32);
extern void fn_1_45850(void *);
extern void fn_1_4247C(void *, void *, void *);
extern void fn_1_426E4(void *, void *);
extern s32 fn_1_9D93C(s32 arg0, u32 *arg1);
extern f32 fn_1_9E14C(s32 count, BackgroundCurveKey *keys, f32 t);
extern u32 fn_1_3FC48(void);
extern void fn_1_A2D84(u32 arg0);
extern void fn_1_555D0(Sig_fn_1_555D0_Object *);
extern void lbl_8006E0B4(f32, f32, f32);
extern void fn_1_9D0EC(u32, u32, void *, void *);
extern void fn_1_98840(Node *node);
extern void *fn_1_5448C(fn_1_98E18_Vec *pos);
extern void fn_80077F8C(Burner *);
extern const struct FormatTable lbl_1_rodata_7050;
extern const struct EntryTable lbl_1_rodata_6E38;
extern void fn_1_98640(Obj_1_data_27DE0 *obj);
extern void fn_1_987D0(u32 address);
extern void fn_1_8645C(int index, void *arg);
extern s16 fn_1_58E3C(void *source);
extern void lbl_8006DBAC(void *arg0);
extern void *fn_1_868C0(s8 index);
extern void *fn_1_14DDF4(void *arg0);
extern void lbl_8006E1C0(void *mtx, void *dst);
extern void lbl_8006D668(void *dst);
extern void lbl_8006DD14(void *arg0, void *arg1);
extern s32 fn_1_54E34(void *arg0, f32 arg1);
extern void * fn_1_548AC(u32 amount);
extern void fn_1_98F28(void);
extern void fn_1_5489C(void **arg0, void **arg1);
extern u32 fn_80077A18();
extern char *strcpy(char *dst, const char *src);
extern s32 fn_1_465D0(char *path, s32 arg1);

void fn_1_9AD20(void) {
    fn_1_9AF80( (fn_1_9AF80_Obj *)(u32)(lbl_1_bss_3BE0->unk_54), lbl_1_bss_3BE0->unk_48, 1);
}
/* fzgx:end fn_1_9AD20 */

/* fzgx:begin fn_1_9AD54 noprologue */
void fn_1_9AD54(void) {
    fn_1_9AF80( (fn_1_9AF80_Obj *)(u32)(lbl_1_bss_3BE0->unk_54), lbl_1_bss_3BE0->unk_48, 0);
}
/* fzgx:end fn_1_9AD54 */

/* fzgx:begin fn_1_9AD88 noprologue */
// Seed the temporary value, then notify the active burner using its shared state.
void fn_1_9AD88(void) {
    u32 value = lbl_1_rodata_4210;

    fn_80007AB4(&value);
    fn_1_9CC6C((void *)lbl_1_bss_3BE0->unk_54, lbl_1_bss_3BE0->unk_48);
}
/* fzgx:end fn_1_9AD88 */

/* fzgx:begin fn_1_9ADCC noprologue */
typedef struct {
    u8 pad_0[0x8];
    u8 unk_8;
    u8 unk_9;
    u8 pad_A;
    s8 unk_B;
    s32 slots[4];
} BurnerEntry;

typedef struct {
    u8 pad_0[0x24];
    u32 unk_24;
} BurnerParent;

void fn_1_9ADCC(Obj_1_data_2A7E0_At3C *arg0, s32 arg1) {
    s32 i;
    BurnerEntry *entry;
    s32 *slotp;
    s32 value;
    u32 temp_word;
    u8 temp[3];
    u32 ret;

    entry = (BurnerEntry *)arg0->unk_C;
    i = 0;
    while (i < (s32)arg0->unk_8) {
        if ((entry->unk_9 & lbl_1_data_2A7E0.unk_48) != 0 &&
            (arg1 == 0 || entry->unk_B >= 0)) {
            slotp = &entry->slots[lbl_1_data_2A7E0.unk_60];
            if (*slotp == -1) {
                if (arg1 == 0) {
                    if (entry->unk_B < 0) {
                        value = 1;
                    } else {
                        value = 0;
                    }
                } else {
                    fn_1_862D4(lbl_1_data_2A7E0.unk_5C, &temp_word);
                    if ((1 << (entry->unk_B + 0x10)) & fn_1_1FB80(&temp_word, -65536)) {
                        value = 1;
                    } else {
                        value = 0;
                    }
                }
                if (value) {
                    s32 j;
                    BurnerEntry *scan;
                    s32 slot;
                    u8 c;

                    scan = (BurnerEntry *)arg0->unk_C;
                    j = 0;
                    while (j < (s32)arg0->unk_8) {
                        slot = lbl_1_data_2A7E0.unk_60;
                        if (scan->slots[slot] >= 0) {
                            if ((scan->unk_9 & 1) != 0) {
                                scan->slots[slot] = -2;
                            } else {
                                scan->slots[slot] = -1;
                            }
                        }
                        j++;
                        scan = (BurnerEntry *)((u8 *)scan + 0x1c);
                    }
                    *slotp = 0;
                    arg0 = (Obj_1_data_2A7E0_At3C *)arg0->unk_4;
                    c = entry->unk_8;
                    temp[0] = 0x4d;
                    temp[1] = (c + 0x30);
                    temp[2] = 0;
                    ret = fn_1_41488(((BurnerParent *)arg0)->unk_24, temp);
                    if (ret == 0xffffffff) {
                        ret = 0;
                    }
                    fn_1_4270C(arg0, 0, ret & 0xffff);
                    return;
                }
            }
        }
        i++;
        entry = (BurnerEntry *)((u8 *)entry + 0x1c);
    }
}
/* fzgx:end fn_1_9ADCC */

/* fzgx:begin fn_1_9AF80 noprologue */
#pragma section code_type ".fzgxpool"
__declspec(section ".fzgxpool") static void fn_1_9AF80_fzgx_pool_prime1(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 0.0f;
}
static const u32 fzgx_pool_table2[3] = {0x00000000, 0x00000000, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep2(void) { const u32 *volatile cp; cp = fzgx_pool_table2; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime3(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    s = 6885000.0f;
}
static const u32 fzgx_pool_table4[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep4(void) { const u32 *volatile cp; cp = fzgx_pool_table4; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime5(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503599627370496.0;
}
static const u32 fzgx_pool_table6[2] = {0x000000FF, 0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep6(void) { const u32 *volatile cp; cp = fzgx_pool_table6; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime7(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 4503601774854144.0;
    s = 60.0f;
}
static const u32 fzgx_pool_table8[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep8(void) { const u32 *volatile cp; cp = fzgx_pool_table8; }  /* fzgx-allow: S2 pool primer sink */
__declspec(section ".fzgxpool") static void fzgx_pool_prime9(void) {
    volatile f32 s; volatile f64 d;  /* fzgx-allow: S2 pool primer sinks */
    d = 0.5;
    d = 1.0;
    s = 182.04444885253906f;
}
static const u32 fzgx_pool_table10[1] = {0x00000000};  /* fzgx-allow: A1 retail pool bytes */
__declspec(section ".fzgxpool") static void fzgx_pool_keep10(void) { const u32 *volatile cp; cp = fzgx_pool_table10; }  /* fzgx-allow: S2 pool primer sink */
#pragma section code_type ".text"


/* one keyframe track: a cursor per player slot, then the key list */










static inline void fn_1_9AF80_tick(s32 *frame, s32 start, s32 end, s32 hold, s32 wrap) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (frame[i] != -1 && frame[i] != -2) {
            frame[i]++;
            if (frame[i] >= end) {
                if (wrap) {
                    frame[i] = -2;
                } else if (hold) {
                    frame[i] = -1;
                } else {
                    frame[i] = start;
                }
            }
        }
    }
}

static inline s32 fn_1_9AF80_restart(fn_1_9AF80_List *list) {
    s32 found = 0;
    s32 j = 0;
    fn_1_9AF80_Entry *entry = list->entries;
    fn_1_9AF80_Owner *owner = list->owner;
    s32 *frame;

    for (; j < list->count; j++, entry++) {
        frame = &entry->frame[lbl_1_data_2A7E0.unk_60];
        if (*frame >= 0) {
            owner->frame = (f32)entry->lo + (*frame % (entry->hi - entry->lo));
            fn_1_42E74(owner);
            found = 1;
            break;
        }
    }
    return found;
}

static inline void fn_1_9AF80_copy(fn_1_9AF80_Obj *obj) {
    fn_1_9AF80_Dest *dest = obj->dest;

    dest->pos = obj->pos;
    dest->rot[0] = obj->rot[0];
    dest->rot[1] = obj->rot[1];
    dest->rot[2] = obj->rot[2];
    dest->scale = obj->scale;
}

void fn_1_9AF80(fn_1_9AF80_Obj *obj, s32 count, s32 reset) {
    s32 j;
    fn_1_9AF80_Obj *first;
    fn_1_9AF80_Anim *anim;
    fn_1_9AF80_List *list;
    fn_1_9AF80_Entry *entry;
    u32 *flags;
    u32 mask;
    u32 bit;
    u32 slot;
    s32 player;
    s32 player2;
    s32 i;
    s32 done;
    s32 frame;
    s32 *cur;
    u32 loc[3];
    f32 t;
    f32 len;
    f32 now;

    if (!obj) {
        return;
    }
    first = obj;
    mask = fn_1_9D260();
    if (reset) {
        s32 n;

        for (n = 0; n < count; n++) {
            obj->flags &= ~0x60000000;
            anim = obj->anim;
            if (anim && (obj->flags & 0x40000)) {
                anim->frame[0] = anim->frame[1] = anim->frame[2] = anim->frame[3] = -1;
            }
            list = obj->list;
            if (list) {
                entry = list->entries;
                for (j = 0; j < list->count; j++, entry++) {
                    if (entry->hold >= 0) {
                        entry->frame[0] = entry->frame[1] = entry->frame[2] = entry->frame[3] = -1;
                    }
                }
            }
            obj++;
        }
        obj = first;
    }

    for (i = 0; i < count; i++, obj++) {
        if (count != 1 && (obj->flags & 0x20000)) {
            flags = obj->model->flags;
            fn_1_9AF80_copy(obj);
            if (obj->flags & 0x20000000) {
                obj->flags &= ~0x20000000;
                obj->flags |= 0x40000000;
            }
            if (flags && (*flags & 0x4000) && !(obj->mode & lbl_1_data_2A7E0.unk_A0)) {
                continue;
            }
        }
        obj->flags &= ~0x800000;
        if (!(obj->flags & mask)) {
            continue;
        }
        bit = (obj->model->sub->unk_8 != 0) ? 0x800000 : 0;
        if (bit == 0 && !obj->model->flags) {
            continue;
        }
        anim = obj->anim;
        list = obj->list;
        if (count != 1) {
            done = 0;
            if (obj->flags & 0x40000) {
                if (lbl_1_data_2A7E0.unk_6[(obj->mode >> 14) & 3] != 0) {
                    fn_1_9AF80_tick(anim->frame, anim->start, anim->end, 1, obj->mode & 1);
                }
                done = 1;
            }
            if (list) {
                entry = list->entries;
                for (j = 0; j < list->count; j++, entry++) {
                    if (lbl_1_data_2A7E0.unk_6[(obj->mode >> 14) & 3] != 0) {
                        if (list->entries->lo == 0 && list->entries->hi == 0) {
                            if (list->owner) {
                                frame = (s32)list->owner->frame + 1;
                                entry->frame[0] = entry->frame[1] = entry->frame[2] = entry->frame[3] = frame;
                            }
                        } else if (anim) {
                            fn_1_9AF80_tick(entry->frame, anim->start, anim->end, entry->hold, obj->mode & 1);
                        } else {
                            fn_1_9AF80_tick(entry->frame, entry->lo, entry->hi, entry->hold, obj->mode & 1);
                        }
                    }
                }
                done = 1;
            }
            if (done) {
                continue;
            }
        }
        obj->flags |= bit;
        slot = lbl_1_data_2A7E0.unk_60;
        if (list && list->owner) {
            player = lbl_1_data_2A7E0.unk_5C;
            if (player >= 0 && player < fn_1_86624() && slot < 4) {
                obj->flags &= ~0x800000;
                fn_1_9ADCC((Obj_1_data_2A7E0_At3C *)list, 1);
                if (fn_1_9AF80_restart(list)) {
                    obj->flags |= 0x800000;
                } else {
                    fn_1_9ADCC((Obj_1_data_2A7E0_At3C *)list, 0);
                    if (fn_1_9AF80_restart(list)) {
                        obj->flags |= 0x800000;
                    }
                }
            }
        }
        if (!anim) {
            continue;
        }
        if (obj->flags & 0x40000) {
            player2 = lbl_1_data_2A7E0.unk_5C;
            if ((obj->flags & 0xE0) && !(obj->flags & lbl_1_data_2A7E0.unk_48)) {
                obj->flags &= ~0x800000;
            } else if (player2 >= 0 && player2 < fn_1_86624() && slot < 4) {
                cur = &anim->frame[slot];
                if (*cur == -1) {
                    fn_1_862D4(player2, loc);
                    if (anim->mask & fn_1_1FB80(loc, 0xFFFF0000)) {
                        *cur = 0;
                    }
                }
                if (*cur < 0) {
                    obj->flags &= ~0x800000;
                } else {
                    now = *cur;
                }
            } else {
                obj->flags &= ~0x800000;
            }
            if (!(obj->flags & 0x800000)) {
                continue;
            }
        } else {
            now = lbl_1_data_2A7E0.unk_1C[(obj->mode >> 14) & 3];
        }
        t = now - anim->start;
        len = anim->end - anim->start;
        if (obj->mode & 1) {
            if (t > len) {
                t = len;
            }
        } else {
            t -= (f32)(len * fpscr_floor(t / len));
        }
        t += anim->start;
        t /= 60.0f;
        if (obj->mode & 0x80) {
            if (lbl_1_bss_960 == 9 && lbl_1_bss_84.unk_14 != 0) {
                lbl_1_data_2A7E0.unk_9C -= *(f32 *)lbl_1_bss_84.unk_14;
                lbl_1_bss_84.unk_14 = 0;
            }
            t -= lbl_1_data_2A7E0.unk_9C;
        }
        if (anim->visible.keys &&
            fn_1_9E170(anim->visible.count, (const BackgroundCurveKey *)(void *)(anim->visible.keys), &anim->visible.cursor[slot], t) < 0.5) {
            obj->flags &= ~0x800000;
            continue;
        }
        if (anim->alpha.keys) {
            obj->alpha = fn_1_9E170(anim->alpha.count, (const BackgroundCurveKey *)(void *)(anim->alpha.keys), &anim->alpha.cursor[slot], t);
            if (obj->alpha >= 1.0) {
                obj->flags &= ~0x800000;
                continue;
            }
        }
        if (anim->scale[0].keys) {
            obj->scale.x = fn_1_9E170(anim->scale[0].count, (const BackgroundCurveKey *)(void *)(anim->scale[0].keys), &anim->scale[0].cursor[slot], t);
        }
        if (anim->scale[1].keys) {
            obj->scale.y = fn_1_9E170(anim->scale[1].count, (const BackgroundCurveKey *)(void *)(anim->scale[1].keys), &anim->scale[1].cursor[slot], t);
        }
        if (anim->scale[2].keys) {
            obj->scale.z = fn_1_9E170(anim->scale[2].count, (const BackgroundCurveKey *)(void *)(anim->scale[2].keys), &anim->scale[2].cursor[slot], t);
        }
        if (anim->rot[0].keys) {
            obj->rot[0] = 182.04444885253906f * fn_1_9E170(anim->rot[0].count, (const BackgroundCurveKey *)(void *)(anim->rot[0].keys), &anim->rot[0].cursor[slot], t);
        }
        if (anim->rot[1].keys) {
            obj->rot[1] = 182.04444885253906f * fn_1_9E170(anim->rot[1].count, (const BackgroundCurveKey *)(void *)(anim->rot[1].keys), &anim->rot[1].cursor[slot], t);
        }
        if (anim->rot[2].keys) {
            obj->rot[2] = 182.04444885253906f * fn_1_9E170(anim->rot[2].count, (const BackgroundCurveKey *)(void *)(anim->rot[2].keys), &anim->rot[2].cursor[slot], t);
        }
        if (anim->pos[0].keys) {
            obj->pos.x = fn_1_9E170(anim->pos[0].count, (const BackgroundCurveKey *)(void *)(anim->pos[0].keys), &anim->pos[0].cursor[slot], t);
        }
        if (anim->pos[1].keys) {
            obj->pos.y = fn_1_9E170(anim->pos[1].count, (const BackgroundCurveKey *)(void *)(anim->pos[1].keys), &anim->pos[1].cursor[slot], t);
        }
        if (anim->pos[2].keys) {
            obj->pos.z = fn_1_9E170(anim->pos[2].count, (const BackgroundCurveKey *)(void *)(anim->pos[2].keys), &anim->pos[2].cursor[slot], t);
        }
    }

    if (reset) {
        obj = first;
        for (i = 0; i < count; i++) {
            if (obj->flags & 0x20000) {
                fn_1_9AF80_copy(obj);
            }
            obj++;
        }
    }
}
/* fzgx:end fn_1_9AF80 */

/* fzgx:begin fn_1_9D360 noprologue */
#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/burner.h"
#include "fpscr.h"
#include "psvec.h"
#include "rel/main_rel/car_test.h"
#include "rel/main_rel/screen_effect.h"
#include "rel/main_rel/background.h"
#include "mathutil_lc.h"





typedef struct {
    u8 pad[8];
    u8 *entries;
} fn_1_9D360_BurnerTable;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} fn_1_9CCE8_Vec3;

typedef struct {
    u8 pad[0x1e];
    u8 count;
} Burner;

typedef struct {
    u8 pad[0x60];
} fn_1_9CD6C_GlobalState;

typedef struct {
    f32 x, y, z;
} Vec;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} fn_1_9C724_Vec;

typedef struct {
    u8 unk_0;
    s8 unk_1;
} Obj9C;

struct fn_1_98804_Arg0 {
    u32 unk_0;
    u32 unk_4;
};

typedef struct fn_1_9AF80_Sub {
    u8 pad_0[0x8];
    u32 unk_8;
} fn_1_9AF80_Sub;

typedef struct fn_1_9AF80_Model {
    u8 pad_0[0x8];
    fn_1_9AF80_Sub *sub;
    u32 *flags;
} fn_1_9AF80_Model;

typedef struct fn_1_9AF80_Vec {
    f32 x, y, z;
} fn_1_9AF80_Vec;

typedef struct fn_1_9AF80_Track {
    s32 cursor[4];
    u32 count;
    void *keys;
} fn_1_9AF80_Track;

typedef struct fn_1_9AF80_Anim {
    f32 start;                      /* 0x00 */
    f32 end;                        /* 0x04 */
    s32 frame[4];                   /* 0x08 */
    u32 mask;                       /* 0x18 */
    fn_1_9AF80_Track scale[3];      /* 0x1C */
    fn_1_9AF80_Track rot[3];        /* 0x64 */
    fn_1_9AF80_Track pos[3];        /* 0xAC */
    fn_1_9AF80_Track visible;       /* 0xF4 */
    fn_1_9AF80_Track alpha;         /* 0x10C */
} fn_1_9AF80_Anim;

typedef struct fn_1_9AF80_Dest {
    u8 pad_0[0x10];
    fn_1_9AF80_Vec pos;
    s16 rot[3];
    fn_1_9AF80_Vec scale;
} fn_1_9AF80_Dest;

typedef struct fn_1_9AF80_Owner {
    u8 pad_0[0x4C];
    f32 frame;
} fn_1_9AF80_Owner;

typedef struct fn_1_9AF80_Entry {
    s32 lo;
    s32 hi;
    u8 unk_8;
    u8 unk_9;
    u8 pad_A;
    s8 hold;
    s32 frame[4];
} fn_1_9AF80_Entry;

typedef struct fn_1_9AF80_List {
    u32 unk_0;
    fn_1_9AF80_Owner *owner;
    s32 count;
    fn_1_9AF80_Entry *entries;
} fn_1_9AF80_List;

typedef struct fn_1_9AF80_Obj {
    u32 flags;                      /* 0x00 */
    u32 unk_4;
    fn_1_9AF80_Model *model;        /* 0x08 */
    fn_1_9AF80_Vec pos;             /* 0x0C */
    s16 rot[3];                     /* 0x18 */
    u16 mode;                       /* 0x1E */
    fn_1_9AF80_Vec scale;           /* 0x20 */
    f32 alpha;                      /* 0x2C */
    fn_1_9AF80_Anim *anim;          /* 0x30 */
    fn_1_9AF80_Dest *dest;          /* 0x34 */
    fn_1_9AF80_List *list;          /* 0x38 */
    u32 unk_3C;
} fn_1_9AF80_Obj;

typedef struct Node {
    struct Node *prev;
    struct Node *next;
} Node;

typedef struct {
    f32 x, y, z;
} fn_1_98E18_Vec;

struct FormatTable {
    const char *fmt[44][6];
};

struct FormatEntry {
    s16 f[5];
};

struct EntryTable {
    struct FormatEntry e[44];
};

typedef u32 (*FilterCallback)(u32, void *);

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Fn183D28Vec3;

typedef struct {
    u32 flags;
    s32 count;
    void *nodes;
} EffectManager;

typedef struct { u32 a, b, c; } BurnerResourceData;

typedef struct { u32 a, b; BurnerResourceData *data; u32 d; } BurnerSavedResource;

typedef struct {
    u32 x;
    u32 y;
    u32 z;
} Sig_fn_1_D7724_Vec3Bits;

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct {
    u8 pad_0[0x214];
    u16 unk_214;
} fn_1_9C724_Car;

typedef struct {
    u8 pad_0[0xB8];
    s32 unk_B8;
    u8 pad_BC[0x84];
    s32 unk_140;
} fn_1_9C724_Progress;

typedef struct {
    u8 unk_00[8];
    u32 unk_08;
    u32 unk_0C;
    u32 unk_10;
    f32 unk_14;
} Sig_fn_1_555D0_Object;

typedef u32 (*FilterCallback)(u32, void *);
extern u8 lbl_1_rodata_EB4[124];
extern void *lbl_801A6410;
extern void fn_1_46B4(u32 arg0, u32 arg1, const char *arg2, int arg3);
extern f32 lbl_1_rodata_4104[59];
extern void *fn_1_986A4(void);
extern void fn_800794F0(u8 *dst, u8 *src, s32 len);
extern void fn_1_98804(Obj_1_data_27DE0 *obj);
extern void fn_1_9AF80(fn_1_9AF80_Obj *obj, s32 count, s32 reset);
extern u32 lbl_1_rodata_4210;
extern void fn_80007AB4(u32 *arg0);
extern void fn_1_9CC6C(void *arg0, s32 arg1);
extern void lbl_8006D7B0(s32);
extern s32 lbl_8006D24C(f32, f32);
extern void mathutil_mtxA_rotate_x(s16);
extern void mathutil_mtxA_rotate_y(s32);
extern size_t strlen(const char *str);
extern s32 fn_8006FC5C(const char *, const char *, s32);
extern s32 fn_8006FC1C(const char *, const char *);
extern u32 fn_1_9D260();
extern s16 fn_1_3F0C8(void);
extern u8 lbl_1_bss_8E51D;
extern u8 fn_1_7B074(void);
extern s32 fn_8006FDEC(void);
extern void fn_80071718(u32);
extern void fn_800711A8(u32);
extern u32 fn_1_12F118(void);
extern void *fn_1_36AD0(void);
extern void fn_1_14F6F8(u8 arg0, u8 arg1, u8 arg2, void *arg3);
extern void fn_80008BA8(void *dst, void *src, u32 size);
extern void fn_1_9D360(Burner *burner, fn_1_9D360_BurnerTable *table, u8 *indices);
extern Obj_1_data_2A7E0_At3C * lbl_801A66CC;
extern u32 fn_1_4630();
extern const f32 lbl_1_rodata_4100;
extern void *memset(void *dest, int value, u32 size);
extern u32 fn_1_584AC(void);
extern void lbl_8006D7DC(void *);
extern void lbl_8006DFC4(void *);
extern void lbl_8006E1B0(void *, void *);
extern void fn_1_862D4(u32 arg0, void *arg1);
extern u32 fn_1_1FB80(void *pos, u32 mask);
extern u32 fn_1_41488(u32 arg0, void *arg1);
extern void fn_1_4270C(void *arg0, u32 arg1, u32 arg2);
extern f32 lbl_1_rodata_4260[16];
extern f32 lbl_8006D0B4(f32);
extern void lbl_8006DB74(void *);
extern void lbl_8006D848(f32);
extern f32 lbl_1_rodata_26F8[22];
extern u32 lbl_1_rodata_9194[10];
extern u8 lbl_1_rodata_85AC[60];
extern const f32 lbl_1_rodata_8658;
extern const f32 lbl_1_rodata_8BA8;
extern const f32 lbl_1_rodata_8A4C;
extern s8 fn_1_A5DC4(void);
extern const f32 lbl_1_rodata_91BC;
extern void fn_1_4E724(void *);
extern u32 lbl_801A63C0;
extern u32 lbl_801A66A0;
extern Vec lbl_1_bss_6EA10[4];
extern u32 lbl_1_bss_6EA40[4];
extern Obj9C lbl_1_bss_9C;
extern void fn_80008BEC(void *dest, int value, u32 size);
extern void fn_1_9D9E4(void);
extern void fn_1_102FD0(void);
extern void fn_1_9AD20(void);
extern s16 fn_1_7B054(void);
extern u32 fn_1_58C4(void);
extern void fn_1_103030(void);
extern u32 fn_1_9D230();
extern void fn_1_9AD54(void);
extern void fn_1_103058(void);
extern void fn_1_9AD88(void);
extern u8 fn_1_101348__fzgx_offset_0[];
extern u8 fn_1_1013A0__fzgx_offset_0[];
extern u8 fn_1_1013C0__fzgx_offset_0[];
extern u8 fn_1_1013C4__fzgx_offset_0[];
extern u8 fn_1_101400__fzgx_offset_0[];
extern u8 fn_1_101404__fzgx_offset_0[];
extern u8 fn_1_101424__fzgx_offset_0[];
extern u8 fn_1_101428__fzgx_offset_0[];
extern u8 fn_1_101448__fzgx_offset_0[];
extern u8 fn_1_10144C__fzgx_offset_0[];
extern u8 fn_1_101454__fzgx_offset_0[];
extern u8 fn_1_150500__fzgx_offset_0[];
extern u8 fn_1_150518__fzgx_offset_0[];
extern u8 fn_1_150570__fzgx_offset_0[];
extern u8 fn_1_150574__fzgx_offset_0[];
extern u8 fn_1_1505B4__fzgx_offset_0[];
extern u8 fn_1_150608__fzgx_offset_0[];
extern u8 fn_1_150650__fzgx_offset_0[];
extern u8 fn_1_151764__fzgx_offset_0[];
extern u8 fn_1_15176C__fzgx_offset_0[];
extern u8 fn_1_153988__fzgx_offset_0[];
extern u8 fn_1_15398C__fzgx_offset_0[];
extern u8 fn_1_1539D0__fzgx_offset_0[];
extern u8 fn_1_153A28__fzgx_offset_0[];
extern u8 fn_1_153AAC__fzgx_offset_0[];
extern u8 fn_1_153AB0__fzgx_offset_0[];
extern u8 fn_1_153AF4__fzgx_offset_0[];
extern u8 fn_1_1543E8__fzgx_offset_0[];
extern u8 fn_1_154410__fzgx_offset_0[];
extern u8 fn_1_1586A8__fzgx_offset_0[];
extern u8 fn_1_1586AC__fzgx_offset_0[];
extern u8 fn_1_158980__fzgx_offset_0[];
extern u8 fn_1_158984__fzgx_offset_0[];
extern u8 fn_1_15903C__fzgx_offset_0[];
extern u8 fn_1_159040__fzgx_offset_0[];
extern u8 fn_1_159060__fzgx_offset_0[];
extern u8 fn_1_159064__fzgx_offset_0[];
extern u8 fn_1_15906C__fzgx_offset_0[];
extern u8 fn_1_15B428__fzgx_offset_0[];
extern u8 fn_1_15B42C__fzgx_offset_0[];
extern u8 fn_1_15B4F8__fzgx_offset_0[];
extern u8 fn_1_15B4FC__fzgx_offset_0[];
extern u8 fn_1_15B51C__fzgx_offset_0[];
extern u8 fn_1_15B520__fzgx_offset_0[];
extern u8 fn_1_15B540__fzgx_offset_0[];
extern u8 fn_1_15B698__fzgx_offset_0[];
extern u8 fn_1_15B70C__fzgx_offset_0[];
extern u8 fn_1_D3C00__fzgx_offset_0[];
extern u8 fn_1_D3C04__fzgx_offset_0[];
extern u8 fn_1_D3C58__fzgx_offset_0[];
extern u8 fn_1_D3CF4__fzgx_offset_0[];
extern u8 fn_1_D3DDC__fzgx_offset_0[];
extern u8 fn_1_D3E08__fzgx_offset_0[];
extern u8 fn_1_D3E8C__fzgx_offset_0[];
extern u8 fn_1_D5C68__fzgx_offset_0[];
extern u8 fn_1_D5C70__fzgx_offset_0[];
extern u8 fn_1_D720C__fzgx_offset_0[];
extern u8 fn_1_D7274__fzgx_offset_0[];
extern u8 fn_1_D744C__fzgx_offset_0[];
extern u8 fn_1_D74C4__fzgx_offset_0[];
extern u8 fn_1_D75CC__fzgx_offset_0[];
extern u8 fn_1_D7688__fzgx_offset_0[];
extern u8 fn_1_D76EC__fzgx_offset_0[];
extern u8 fn_1_D8F4C__fzgx_offset_0[];
extern u8 fn_1_D8FC4__fzgx_offset_0[];
extern u8 fn_1_DA7B8__fzgx_offset_0[];
extern u8 fn_1_DA7E4__fzgx_offset_0[];
extern u8 fn_1_DA9F0__fzgx_offset_0[];
extern u8 fn_1_DAA34__fzgx_offset_0[];
extern u8 fn_1_DAA58__fzgx_offset_0[];
extern u8 fn_1_DAAC4__fzgx_offset_0[];
extern u8 fn_1_DAAF8__fzgx_offset_0[];
extern u8 fn_1_DAB5C__fzgx_offset_0[];
extern u8 fn_1_DABB4__fzgx_offset_0[];
extern u8 fn_1_DAD68__fzgx_offset_0[];
extern u8 fn_1_DAD6C__fzgx_offset_0[];
extern u8 fn_1_DADA8__fzgx_offset_0[];
extern u8 fn_1_DAE24__fzgx_offset_0[];
extern u8 fn_1_DAEF8__fzgx_offset_0[];
extern u8 fn_1_DAEFC__fzgx_offset_0[];
extern u8 fn_1_DAF90__fzgx_offset_0[];
extern u8 fn_1_DC1B8__fzgx_offset_0[];
extern u8 fn_1_DC1C0__fzgx_offset_0[];
extern u8 fn_1_DC204__fzgx_offset_0[];
extern u8 fn_1_DC208__fzgx_offset_0[];
extern u8 fn_1_DC264__fzgx_offset_0[];
extern u8 fn_1_DC268__fzgx_offset_0[];
extern u8 fn_1_DC2F8__fzgx_offset_0[];
extern u8 fn_1_DC33C__fzgx_offset_0[];
extern u8 fn_1_DC3A0__fzgx_offset_0[];
extern u8 fn_1_DCB9C__fzgx_offset_0[];
extern u8 fn_1_DCBF4__fzgx_offset_0[];
extern u8 fn_1_F5AAC__fzgx_offset_0[];
extern u8 fn_1_F5AB0__fzgx_offset_0[];
extern u8 fn_1_F5AEC__fzgx_offset_0[];
extern u8 fn_1_F5AF0__fzgx_offset_0[];
extern u8 fn_1_F5B38__fzgx_offset_0[];
extern u8 fn_1_F5B3C__fzgx_offset_0[];
extern u8 fn_1_F5B84__fzgx_offset_0[];
extern u8 fn_1_F70C0__fzgx_offset_0[];
extern u8 fn_1_F70C8__fzgx_offset_0[];
extern u8 fn_1_FA6C0__fzgx_offset_0[];
extern u8 fn_1_FA75C__fzgx_offset_0[];
extern u8 fn_1_FA82C__fzgx_offset_0[];
extern u8 fn_1_FA830__fzgx_offset_0[];
extern u8 fn_1_FA854__fzgx_offset_0[];
extern u8 fn_1_FA878__fzgx_offset_0[];
extern u8 fn_1_FA898__fzgx_offset_0[];
extern u8 fn_1_FB770__fzgx_offset_0[];
extern u8 fn_1_FB798__fzgx_offset_0[];
extern u8 fn_1_FE5E0__fzgx_offset_0[];
extern u8 fn_1_FE5E4__fzgx_offset_0[];
extern u8 fn_1_FE640__fzgx_offset_0[];
extern u8 fn_1_FE644__fzgx_offset_0[];
extern u8 fn_1_FE780__fzgx_offset_0[];
extern u8 fn_1_FE784__fzgx_offset_0[];
extern u8 fn_1_FE7D4__fzgx_offset_0[];
extern u8 lbl_1_data_1E968__fzgx_offset_0[];
extern u8 lbl_1_data_1E974__fzgx_offset_0[];
extern u8 lbl_1_data_1E980__fzgx_offset_0[];
extern u8 lbl_1_data_1E98C__fzgx_offset_0[];
extern u8 lbl_1_data_1E998__fzgx_offset_0[];
extern u8 lbl_1_data_1E9A4__fzgx_offset_0[];
extern u8 lbl_1_data_1E9B0__fzgx_offset_0[];
extern u8 lbl_1_data_1E9BC__fzgx_offset_0[];
extern u8 lbl_1_data_1E9C8__fzgx_offset_0[];
extern u8 lbl_1_data_1E9D4__fzgx_offset_0[];
extern u8 lbl_1_data_1E9E0__fzgx_offset_0[];
extern u8 lbl_1_data_1E9EC__fzgx_offset_0[];
extern u8 lbl_1_data_1E9F8__fzgx_offset_0[];
extern u8 lbl_1_data_1EA04__fzgx_offset_0[];
extern u8 lbl_1_data_1EA10__fzgx_offset_0[];
extern u8 lbl_1_data_1EA1C__fzgx_offset_0[];
extern u8 lbl_1_data_1EA34__fzgx_offset_0[];
extern u8 lbl_1_data_1EA40__fzgx_offset_0[];
extern u8 lbl_1_data_1EA4C__fzgx_offset_0[];
extern u8 lbl_1_data_1EA58__fzgx_offset_0[];
extern u8 lbl_1_data_1EA64__fzgx_offset_0[];
extern u8 lbl_1_data_1ED48__fzgx_offset_0[];
extern u8 lbl_1_data_1ED54__fzgx_offset_0[];
extern u8 lbl_1_data_1ED60__fzgx_offset_0[];
extern u8 lbl_1_data_1ED6C__fzgx_offset_0[];
extern u8 lbl_1_data_1ED78__fzgx_offset_0[];
extern u8 lbl_1_data_1ED84__fzgx_offset_0[];
extern u8 lbl_1_data_1ED90__fzgx_offset_0[];
extern u8 lbl_1_data_1ED9C__fzgx_offset_0[];
extern u8 lbl_1_data_1EDA8__fzgx_offset_0[];
extern u8 lbl_1_data_1EDB4__fzgx_offset_0[];
extern u8 lbl_1_data_1EDC0__fzgx_offset_0[];
extern u8 lbl_1_data_1EDCC__fzgx_offset_0[];
extern u8 lbl_1_data_1EDD8__fzgx_offset_0[];
extern u8 lbl_1_data_1EDE4__fzgx_offset_0[];
extern u8 lbl_1_data_1EDF0__fzgx_offset_0[];
extern u8 lbl_1_data_1EDFC__fzgx_offset_0[];
extern u8 lbl_1_data_1EE08__fzgx_offset_0[];
extern u8 lbl_1_data_1EE14__fzgx_offset_0[];
extern u8 lbl_1_data_1EE20__fzgx_offset_0[];
extern u8 lbl_1_data_1EE2C__fzgx_offset_0[];
extern u8 lbl_1_data_1EE38__fzgx_offset_0[];
extern u8 lbl_1_data_2A0C0__fzgx_offset_0[];
extern u8 lbl_1_data_2A0D0__fzgx_offset_0[];
extern u8 lbl_1_data_2A0E0__fzgx_offset_0[];
extern u8 lbl_1_data_2A0EC__fzgx_offset_0[];
extern u8 lbl_1_data_2A0F8__fzgx_offset_0[];
extern u8 lbl_1_data_2A10C__fzgx_offset_0[];
extern u8 lbl_1_data_2A13C__fzgx_offset_0[];
extern u8 lbl_1_data_2A144__fzgx_offset_0[];
extern u8 lbl_1_data_2A14C__fzgx_offset_0[];
extern u8 lbl_1_data_2A15C__fzgx_offset_0[];
extern u8 lbl_1_data_2A16C__fzgx_offset_0[];
extern u8 lbl_1_data_2A17C__fzgx_offset_0[];
extern u8 lbl_1_data_2A18C__fzgx_offset_0[];
extern u8 lbl_1_data_2A19C__fzgx_offset_0[];
extern u8 lbl_1_data_2A1AC__fzgx_offset_0[];
extern u8 lbl_1_data_2A1FC__fzgx_offset_0[];
extern u8 lbl_1_data_2A200__fzgx_offset_0[];
extern u8 lbl_1_data_2A210__fzgx_offset_0[];
extern u8 lbl_1_data_2A21C__fzgx_offset_0[];
extern u8 lbl_1_data_2A228__fzgx_offset_0[];
extern u8 lbl_1_data_2A234__fzgx_offset_0[];
extern u8 lbl_1_data_2A240__fzgx_offset_0[];
extern u8 lbl_1_data_2A250__fzgx_offset_0[];
extern u8 lbl_1_data_2A260__fzgx_offset_0[];
extern u8 lbl_1_data_2A270__fzgx_offset_0[];
extern u8 lbl_1_data_2A280__fzgx_offset_0[];
extern u8 lbl_1_data_2A290__fzgx_offset_0[];
extern u8 lbl_1_data_2A2A0__fzgx_offset_0[];
extern u8 lbl_1_data_2A2AC__fzgx_offset_0[];
extern u8 lbl_1_data_2A30C__fzgx_offset_0[];
extern u8 lbl_1_data_2A314__fzgx_offset_0[];
extern u8 lbl_1_data_2A31C__fzgx_offset_0[];
extern u8 lbl_1_data_2A32C__fzgx_offset_0[];
extern u8 lbl_1_data_2A33C__fzgx_offset_0[];
extern u8 lbl_1_data_2A34C__fzgx_offset_0[];
extern u8 lbl_1_data_2A35C__fzgx_offset_0[];
extern u8 lbl_1_data_2A37C__fzgx_offset_0[];
extern u8 lbl_1_data_2A384__fzgx_offset_0[];
extern u8 lbl_1_data_2A3B4__fzgx_offset_0[];
extern u8 lbl_1_data_2A3C4__fzgx_offset_0[];
extern u8 lbl_1_data_2A3CC__fzgx_offset_0[];
extern u8 lbl_1_data_2A3DC__fzgx_offset_0[];
extern u8 lbl_1_data_2A3EC__fzgx_offset_0[];
extern u8 lbl_1_data_2A3FC__fzgx_offset_0[];
extern u8 lbl_1_data_2A40C__fzgx_offset_0[];
extern u8 lbl_1_data_2A41C__fzgx_offset_0[];
extern u8 lbl_1_data_2A444__fzgx_offset_0[];
extern u8 lbl_1_data_2A46C__fzgx_offset_0[];
extern u8 lbl_1_data_2A474__fzgx_offset_0[];
extern u8 lbl_1_data_2A47C__fzgx_offset_0[];
extern u8 lbl_1_data_2A484__fzgx_offset_0[];
extern u8 lbl_1_data_2A494__fzgx_offset_0[];
extern u8 lbl_1_data_2A49C__fzgx_offset_0[];
extern u8 lbl_1_data_2A4B4__fzgx_offset_0[];
extern u8 lbl_1_data_2A4C0__fzgx_offset_0[];
extern u8 lbl_1_data_2A4D4__fzgx_offset_0[];
extern u8 lbl_1_data_2A4E8__fzgx_offset_0[];
extern u8 lbl_1_data_2A508__fzgx_offset_0[];
extern u8 lbl_1_data_2A518__fzgx_offset_0[];
extern u8 lbl_1_data_2A528__fzgx_offset_0[];
extern u8 lbl_1_data_2A530__fzgx_offset_0[];
extern u8 lbl_1_data_2A538__fzgx_offset_0[];
extern u8 lbl_1_data_2A544__fzgx_offset_0[];
extern u8 lbl_1_data_2A55C__fzgx_offset_0[];
extern u8 lbl_1_data_2A570__fzgx_offset_0[];
extern u8 lbl_1_data_2A580__fzgx_offset_0[];
extern u8 lbl_1_data_2A5D0__fzgx_offset_0[];
extern u8 lbl_1_data_2A5DC__fzgx_offset_0[];
extern u8 lbl_1_data_2A5EC__fzgx_offset_0[];
extern u8 lbl_1_data_2A5F8__fzgx_offset_0[];
extern u8 lbl_1_data_2A608__fzgx_offset_0[];
extern u8 lbl_1_data_2A618__fzgx_offset_0[];
extern u8 lbl_1_data_2A624__fzgx_offset_0[];
extern u8 lbl_1_data_2A62C__fzgx_offset_0[];
extern u8 lbl_1_data_2A664__fzgx_offset_0[];
extern u8 lbl_1_data_2A66C__fzgx_offset_0[];
extern u8 lbl_1_data_2A674__fzgx_offset_0[];
extern u8 lbl_1_data_2A684__fzgx_offset_0[];
extern u8 lbl_1_data_2A690__fzgx_offset_0[];
extern u8 lbl_1_data_2A69C__fzgx_offset_0[];
extern u8 lbl_1_data_2A6A8__fzgx_offset_0[];
extern u8 lbl_1_data_2A6B4__fzgx_offset_0[];
extern u8 lbl_1_data_2A6C0__fzgx_offset_0[];
extern u8 lbl_1_data_2A6F0__fzgx_offset_0[];
extern u8 lbl_1_data_2A6F8__fzgx_offset_0[];
extern u8 lbl_1_data_2A700__fzgx_offset_0[];
extern u8 lbl_1_data_2A70C__fzgx_offset_0[];
extern u8 lbl_1_data_2A718__fzgx_offset_0[];
extern u8 lbl_1_data_2A724__fzgx_offset_0[];
extern u8 lbl_1_data_2A730__fzgx_offset_0[];
extern u8 lbl_1_data_2A740__fzgx_offset_0[];
extern u8 lbl_1_data_2A74C__fzgx_offset_0[];
extern u8 lbl_1_data_2A758__fzgx_offset_0[];
extern u8 lbl_1_data_2A764__fzgx_offset_0[];
extern u8 lbl_1_data_2A774__fzgx_offset_0[];
extern u8 lbl_1_data_2A980__fzgx_offset_0[];
extern u8 lbl_1_data_2A988__fzgx_offset_0[];
extern u8 lbl_1_data_2A994__fzgx_offset_0[];
extern u8 lbl_1_data_2A9A0__fzgx_offset_0[];
extern u8 lbl_1_data_2A9AC__fzgx_offset_0[];
extern u8 lbl_1_data_2A9B8__fzgx_offset_0[];
extern u8 lbl_1_data_2A9C4__fzgx_offset_0[];
extern u8 lbl_1_data_2A9D0__fzgx_offset_0[];
extern u8 lbl_1_data_2A9DC__fzgx_offset_0[];
extern u8 lbl_1_data_2A9EC__fzgx_offset_0[];
extern u8 lbl_1_data_2A9F8__fzgx_offset_0[];
extern u8 lbl_1_data_2AA04__fzgx_offset_0[];
extern u8 lbl_1_data_2AA14__fzgx_offset_0[];
extern u8 lbl_1_data_2AA7C__fzgx_offset_0[];
extern u8 lbl_1_data_2AA8C__fzgx_offset_0[];
extern u8 lbl_1_data_2AA9C__fzgx_offset_0[];
extern u8 lbl_1_data_2AAAC__fzgx_offset_0[];
extern u8 lbl_1_data_2AABC__fzgx_offset_0[];
extern u8 lbl_1_data_2AAD0__fzgx_offset_0[];
extern u8 lbl_1_data_2AAE4__fzgx_offset_0[];
extern u8 lbl_1_data_2AAF8__fzgx_offset_0[];
extern u8 lbl_1_data_2AB08__fzgx_offset_0[];
extern u8 lbl_1_data_2AB1C__fzgx_offset_0[];
extern u8 lbl_1_data_2AB2C__fzgx_offset_0[];
extern u8 lbl_1_data_2AB40__fzgx_offset_0[];
extern u8 lbl_1_data_2AEC4__fzgx_offset_0[];
extern u8 lbl_1_data_2AECC__fzgx_offset_0[];
extern u8 lbl_1_data_2AED4__fzgx_offset_0[];
extern u8 lbl_1_data_2AEE0__fzgx_offset_0[];
extern u8 lbl_1_data_2AEE8__fzgx_offset_0[];
extern u8 lbl_1_data_2AEF4__fzgx_offset_0[];
extern u8 lbl_1_data_2AEFC__fzgx_offset_0[];
extern u8 lbl_1_data_2AF04__fzgx_offset_0[];
extern u8 lbl_1_data_2AF10__fzgx_offset_0[];
extern u8 lbl_1_data_2AF18__fzgx_offset_0[];
extern u8 lbl_1_data_2AF20__fzgx_offset_0[];
extern u8 lbl_1_data_2AF2C__fzgx_offset_0[];
extern u8 lbl_1_data_2AF34__fzgx_offset_0[];
extern u8 lbl_1_data_2AF3C__fzgx_offset_0[];
extern u8 lbl_1_data_2AF44__fzgx_offset_0[];
extern u8 lbl_1_data_2AF4C__fzgx_offset_0[];
extern u8 lbl_1_data_2AF54__fzgx_offset_0[];
extern u8 lbl_1_data_2AF60__fzgx_offset_0[];
extern u8 lbl_1_data_2AF68__fzgx_offset_0[];
extern u8 lbl_1_data_2B15C__fzgx_offset_0[];
extern u8 lbl_1_data_2B160__fzgx_offset_0[];
extern u8 lbl_1_data_2B16C__fzgx_offset_0[];
extern u8 lbl_1_data_2B178__fzgx_offset_0[];
extern u8 lbl_1_data_2B184__fzgx_offset_0[];
extern u8 lbl_1_data_2B190__fzgx_offset_0[];
extern u8 lbl_1_data_2B19C__fzgx_offset_0[];
extern u8 lbl_1_data_2B1A8__fzgx_offset_0[];
extern u8 lbl_1_data_2B1B8__fzgx_offset_0[];
extern u8 lbl_1_data_2B1C4__fzgx_offset_0[];
extern u8 lbl_1_data_2B1D0__fzgx_offset_0[];
extern u8 lbl_1_data_2B1E0__fzgx_offset_0[];
extern u8 lbl_1_data_2B1F0__fzgx_offset_0[];
extern u8 lbl_1_data_2B1FC__fzgx_offset_0[];
extern u8 lbl_1_data_2B208__fzgx_offset_0[];
extern u8 lbl_1_data_2B218__fzgx_offset_0[];
extern u8 lbl_1_data_2B220__fzgx_offset_0[];
extern u8 lbl_1_data_2B230__fzgx_offset_0[];
extern u8 lbl_1_data_2B240__fzgx_offset_0[];
extern u8 lbl_1_data_2B248__fzgx_offset_0[];
extern u8 lbl_1_data_2B258__fzgx_offset_0[];
extern u8 lbl_1_data_2B268__fzgx_offset_0[];
extern u8 lbl_1_data_2B274__fzgx_offset_0[];
extern u8 lbl_1_data_2B284__fzgx_offset_0[];
extern u8 lbl_1_data_2B294__fzgx_offset_0[];
extern u8 lbl_1_data_2B2A4__fzgx_offset_0[];
extern u8 lbl_1_data_2B2AC__fzgx_offset_0[];
extern u8 lbl_1_data_2B474__fzgx_offset_0[];
extern u8 lbl_1_data_2B47C__fzgx_offset_0[];
extern u8 lbl_1_data_2B48C__fzgx_offset_0[];
extern u8 lbl_1_data_2B49C__fzgx_offset_0[];
extern u8 lbl_1_data_2B4AC__fzgx_offset_0[];
extern u8 lbl_1_data_2B4BC__fzgx_offset_0[];
extern u8 lbl_1_data_2B4CC__fzgx_offset_0[];
extern u8 lbl_1_data_2B4DC__fzgx_offset_0[];
extern u8 lbl_1_data_2B4EC__fzgx_offset_0[];
extern u8 lbl_1_data_2B4FC__fzgx_offset_0[];
extern u8 lbl_1_data_2B50C__fzgx_offset_0[];
extern u8 lbl_1_data_2B520__fzgx_offset_0[];
extern u8 lbl_1_data_2B530__fzgx_offset_0[];
extern u8 lbl_1_data_2B540__fzgx_offset_0[];
extern u8 lbl_1_data_2B550__fzgx_offset_0[];
extern u8 lbl_1_data_2B560__fzgx_offset_0[];
extern u8 lbl_1_data_2B574__fzgx_offset_0[];
extern u8 lbl_1_data_2B584__fzgx_offset_0[];
extern u8 lbl_1_data_2B594__fzgx_offset_0[];
extern u8 lbl_1_data_2B5A4__fzgx_offset_0[];
extern u8 lbl_1_data_2B5B4__fzgx_offset_0[];
extern u8 lbl_1_data_2B5C4__fzgx_offset_0[];
extern u8 lbl_1_data_2B5D4__fzgx_offset_0[];
extern u8 lbl_1_data_2B5E4__fzgx_offset_0[];
extern u8 lbl_1_data_2B5F4__fzgx_offset_0[];
extern u8 lbl_1_data_2B604__fzgx_offset_0[];
extern u8 lbl_1_data_2B614__fzgx_offset_0[];
extern u8 lbl_1_data_2B624__fzgx_offset_0[];
extern u8 lbl_1_data_2B634__fzgx_offset_0[];
extern u8 lbl_1_data_2B644__fzgx_offset_0[];
extern u8 lbl_1_data_2B654__fzgx_offset_0[];
extern u8 lbl_1_data_2B664__fzgx_offset_0[];
extern u8 lbl_1_data_2B678__fzgx_offset_0[];
extern u8 lbl_1_data_2B68C__fzgx_offset_0[];
extern u8 lbl_1_data_2B6A0__fzgx_offset_0[];
extern u8 lbl_1_data_2B6B4__fzgx_offset_0[];
extern u8 lbl_1_data_2B6C8__fzgx_offset_0[];
extern u8 lbl_1_data_2B6D8__fzgx_offset_0[];
extern u8 lbl_1_data_2B6E8__fzgx_offset_0[];
extern u8 lbl_1_data_2B6F8__fzgx_offset_0[];
extern u8 lbl_1_data_2B708__fzgx_offset_0[];
extern u8 lbl_1_data_2B718__fzgx_offset_0[];
extern u8 lbl_1_data_2B728__fzgx_offset_0[];
extern u8 lbl_1_data_2B738__fzgx_offset_0[];
extern u8 lbl_1_data_2B748__fzgx_offset_0[];
extern u8 lbl_1_data_2B758__fzgx_offset_0[];
extern u8 lbl_1_data_2B768__fzgx_offset_0[];
extern u8 lbl_1_data_2B77C__fzgx_offset_0[];
extern u8 lbl_1_data_2B790__fzgx_offset_0[];
extern u8 lbl_1_data_2B7A4__fzgx_offset_0[];
extern u8 lbl_1_data_2B7B8__fzgx_offset_0[];
extern u8 lbl_1_data_2B7CC__fzgx_offset_0[];
extern u8 lbl_1_data_2B7E0__fzgx_offset_0[];
extern u8 lbl_1_data_2B7F4__fzgx_offset_0[];
extern u8 lbl_1_data_2B808__fzgx_offset_0[];
extern u8 lbl_1_data_2B81C__fzgx_offset_0[];
extern u8 lbl_1_data_2B830__fzgx_offset_0[];
extern u8 lbl_1_data_2B840__fzgx_offset_0[];
extern u8 lbl_1_data_2B850__fzgx_offset_0[];
extern u8 lbl_1_data_2B860__fzgx_offset_0[];
extern u8 lbl_1_data_2B870__fzgx_offset_0[];
extern u8 lbl_1_data_2B884__fzgx_offset_0[];
extern u8 lbl_1_data_2B894__fzgx_offset_0[];
extern u8 lbl_1_data_2B8A4__fzgx_offset_0[];
extern u8 lbl_1_data_2B8B4__fzgx_offset_0[];
extern u8 lbl_1_data_2B8C4__fzgx_offset_0[];
extern u8 lbl_1_data_2B8D8__fzgx_offset_0[];
extern u8 lbl_1_data_2B8EC__fzgx_offset_0[];
extern u8 lbl_1_data_2B900__fzgx_offset_0[];
extern u8 lbl_1_data_2B914__fzgx_offset_0[];
extern u8 lbl_1_data_2B928__fzgx_offset_0[];
extern u8 lbl_1_data_2B93C__fzgx_offset_0[];
extern u8 lbl_1_data_2B948__fzgx_offset_0[];
extern u8 lbl_1_data_2B954__fzgx_offset_0[];
extern u8 lbl_1_data_2B960__fzgx_offset_0[];
extern u8 lbl_1_data_2B96C__fzgx_offset_0[];
extern u8 lbl_1_data_2B97C__fzgx_offset_0[];
extern u8 lbl_1_data_2B990__fzgx_offset_0[];
extern u8 lbl_1_data_2B9A4__fzgx_offset_0[];
extern u8 lbl_1_data_2B9B8__fzgx_offset_0[];
extern u8 lbl_1_data_2B9CC__fzgx_offset_0[];
extern u8 lbl_1_data_2B9DC__fzgx_offset_0[];
extern u8 lbl_1_data_2B9F0__fzgx_offset_0[];
extern u8 lbl_1_data_2BA04__fzgx_offset_0[];
extern u8 lbl_1_data_2BA18__fzgx_offset_0[];
extern u8 lbl_1_data_2BA2C__fzgx_offset_0[];
extern u8 lbl_1_data_2BA40__fzgx_offset_0[];
extern u8 lbl_1_data_2BA4C__fzgx_offset_0[];
extern u8 lbl_1_data_2BA58__fzgx_offset_0[];
extern u8 lbl_1_data_2BA64__fzgx_offset_0[];
extern u8 lbl_1_data_2BA70__fzgx_offset_0[];
extern u8 lbl_1_data_2BA80__fzgx_offset_0[];
extern u8 lbl_1_data_2BA94__fzgx_offset_0[];
extern u8 lbl_1_data_2BAA8__fzgx_offset_0[];
extern u8 lbl_1_data_2BABC__fzgx_offset_0[];
extern u8 lbl_1_data_2BAD0__fzgx_offset_0[];
extern u8 lbl_1_data_2BAE8__fzgx_offset_0[];
extern u8 lbl_1_data_2BAFC__fzgx_offset_0[];
extern u8 lbl_1_data_2BB10__fzgx_offset_0[];
extern u8 lbl_1_data_2BB24__fzgx_offset_0[];
extern u8 lbl_1_data_2BB38__fzgx_offset_0[];
extern u8 lbl_1_data_2BB48__fzgx_offset_0[];
extern u8 lbl_1_data_2BB58__fzgx_offset_0[];
extern u8 lbl_1_data_2BB68__fzgx_offset_0[];
extern u8 lbl_1_data_2BB78__fzgx_offset_0[];
extern u8 lbl_1_data_2BB88__fzgx_offset_0[];
extern u8 lbl_1_data_2BB9C__fzgx_offset_0[];
extern u8 lbl_1_data_2BBB0__fzgx_offset_0[];
extern u8 lbl_1_data_2BBC4__fzgx_offset_0[];
extern u8 lbl_1_data_2BBD8__fzgx_offset_0[];
extern u8 lbl_1_data_2BBEC__fzgx_offset_0[];
extern u8 lbl_1_data_2BC00__fzgx_offset_0[];
extern u8 lbl_1_data_2BC14__fzgx_offset_0[];
extern u8 lbl_1_data_2BC28__fzgx_offset_0[];
extern u8 lbl_1_data_2BC3C__fzgx_offset_0[];
extern u8 lbl_1_data_2BC50__fzgx_offset_0[];
extern u8 lbl_1_data_2BC64__fzgx_offset_0[];
extern u8 lbl_1_data_2BC78__fzgx_offset_0[];
extern u8 lbl_1_data_2BC8C__fzgx_offset_0[];
extern u8 lbl_1_data_2BCA0__fzgx_offset_0[];
extern u8 lbl_1_data_2BCB4__fzgx_offset_0[];
extern u8 lbl_1_data_2BCC4__fzgx_offset_0[];
extern u8 lbl_1_data_2BCD0__fzgx_offset_0[];
extern u8 lbl_1_data_2BCDC__fzgx_offset_0[];
extern u8 lbl_1_data_2BCE8__fzgx_offset_0[];
extern u8 lbl_1_data_2BCF4__fzgx_offset_0[];
extern u8 lbl_1_data_2BD00__fzgx_offset_0[];
extern u8 lbl_1_data_2BD10__fzgx_offset_0[];
extern u8 lbl_1_data_2BD20__fzgx_offset_0[];
extern u8 lbl_1_data_2BD30__fzgx_offset_0[];
extern u8 lbl_1_data_2BD40__fzgx_offset_0[];
extern u8 lbl_1_data_2C7BC__fzgx_offset_0[];
extern u8 lbl_1_data_2C7C0__fzgx_offset_0[];
extern u8 lbl_1_data_2C7E4__fzgx_offset_0[];
extern u8 lbl_1_data_2C7E8__fzgx_offset_0[];
extern u8 lbl_1_data_2C7F0__fzgx_offset_0[];
extern u8 lbl_1_data_2C7F8__fzgx_offset_0[];
extern u8 lbl_1_data_2C804__fzgx_offset_0[];
extern u8 lbl_1_data_2C80C__fzgx_offset_0[];
extern u8 lbl_1_data_2C818__fzgx_offset_0[];
extern u8 lbl_1_data_2C824__fzgx_offset_0[];
extern u8 lbl_1_data_2C86C__fzgx_offset_0[];
extern u8 lbl_1_data_2C870__fzgx_offset_0[];
extern u8 lbl_1_data_2C890__fzgx_offset_0[];
extern u8 lbl_1_data_2C8B0__fzgx_offset_0[];
extern u8 lbl_1_data_2C8D0__fzgx_offset_0[];
extern int sprintf(char *s, const char *format, ...);
extern s32 fn_1_46DC4(s32 value);
extern u32 lbl_1_bss_6EA50;
extern u32 lbl_1_bss_6EA54;
extern s32 fn_1_45D0();
extern void fn_1_103054(void);
extern void fn_1_9D2EC(void);
extern void *fn_1_D3A4C(void *name);
extern void *fn_1_D3768(void *name, void *user);
extern u32 fn_80077D40(void *archive);
extern u32 fn_80077BD4();
extern void fn_1_9CF78(void *arg0, FilterCallback arg1);
extern void fn_1_9D994(int);
extern s8 fn_1_86624(void);
extern void fn_1_9ADCC(Obj_1_data_2A7E0_At3C *, s32);
extern void fn_1_42E74(void *object);
extern f32 fn_1_9E170(s32 count, const BackgroundCurveKey *keys, s32 *cursor, f32 t);
extern void lbl_8006DFE8(Fn183D28Vec3 *);
extern s32 fn_1_79C88(EffectManager *manager, u32 *out, s32 reverse, f32 value);
extern u8 lbl_1_data_2CB8C__fzgx_offset_0[];
extern u8 lbl_1_data_2CBDC__fzgx_offset_0[];
extern BurnerSavedResource lbl_1_bss_6EA58;
extern BurnerSavedResource lbl_1_bss_6EA68;
extern u32 lbl_1_bss_38460[21];
extern f32 lbl_8006DAEC(void);
extern s32 fn_1_6F84(void);
extern u32 fn_1_20A5C(void *, void *);
extern u32 fn_1_79E54(void *, void *, void *, u32, f32);
extern u32 fn_1_7A240(void *, void *, void *, void *, f32);
extern void fn_800720B0(s32 arg0);
extern void lbl_8006D1BC(s16, f32 *, f32 *);
extern u32 lbl_8006D9E8(f32, f32, f32);
extern u32 mathutil_mtxA_rotate_z(u32);
extern void GXInvalidateTexAll(void);
extern void fn_1_566EC(int enable, u8 alpha);
extern void fn_1_9CCE8(s32 arg0);
extern void fn_1_9CD6C(void *arg0, f32 arg1);
extern void fn_1_D7724(Sig_fn_1_D7724_Vec3Bits *, s32);
extern void fn_8006E250(Vec3f *, Vec3f *);
extern void lbl_8006DCA4(void);
extern void lbl_8006E0A4(u32);
extern void lbl_8006E13C(void *);
extern void fn_1_D7758(Vec *pos, f32 scale);
extern void fn_1_D76F0(const f32 *src, s16 index);
extern s32 fn_1_54F5C(void *arg0, f32 arg1, f32 arg2);
extern void lbl_8006DB30(void);
extern void fn_80072558(void);
extern void fn_1_5638C(u32 value);
extern void fn_1_5631C(const u32 *);
extern void fn_1_5616C(s32 index, f32 x, f32 y);
extern u32 fn_1_56018(s32 enable);
extern void fn_1_56000(u8 compareEnable, u8 compareFunc, u8 updateEnable);
extern void fn_1_55FC4(f32 scale);
extern void fn_1_55FF0(f32 scale);
extern void fn_1_556B8(void *value);
extern void fn_1_553C4(void *value, void *arg);
extern void fn_1_55210(void *value);
extern void fn_1_9D3E8(void *arg0, void *arg1, void *arg2);
extern void fn_1_55678(void *value);
extern void fn_80077E0C(void *);
extern void fn_80076134(void);
extern void fn_80077E7C(void *);
extern u32 fn_1_5910(void);
extern s16 camera_get_mode(void);
extern u32 fn_1_8C5DC(u32 index);
extern s32 fn_1_7000(void);
extern void *fn_1_86254(int index);
extern u32 fn_1_8627C(s32 index);
extern u32 fn_1_864E8(int index);
extern u32 camera_forward_status(void);
extern u8 fn_1_12850(void);
extern u32 fn_1_1FC98(void *pos, u32 mask);
extern u32 camera_is_mode_0x0b(void);
extern void fn_8006E294(fn_1_9CCE8_Vec3 *);
extern const u8 lbl_1_rodata_41F0[];
extern u32 lbl_801A6D00;
extern u32 lbl_1_bss_6EA78;
extern u32 lbl_1_bss_6EA7C;
extern const f32 lbl_1_rodata_41FC;
extern u8 * fn_1_14F04(void);
extern f32 lbl_1_rodata_4244[7];
extern void fn_1_17920(s32 index, f32 t, void *arg1);
extern void fn_1_85C58(s32 index, f32 arg1);
extern void GXPeekZ(u32, u32, void *);
extern void GXPokeAlphaRead(u32 arg0);
extern void fn_8003432C(u32, u32, u32 *);
extern void fn_80006E10(const char *path);
extern s32 fn_1_45730(void *, void *);
extern s32 fn_1_45B2C(void *);
extern void fn_1_458A0(void *, void *, u32, u32);
extern void fn_1_45850(void *);
extern void fn_1_4247C(void *, void *, void *);
extern void fn_1_426E4(void *, void *);
extern s32 fn_1_9D93C(s32 arg0, u32 *arg1);
extern f32 fn_1_9E14C(s32 count, BackgroundCurveKey *keys, f32 t);
extern u32 fn_1_3FC48(void);
extern void fn_1_A2D84(u32 arg0);
extern void fn_1_555D0(Sig_fn_1_555D0_Object *);
extern void lbl_8006E0B4(f32, f32, f32);
extern void fn_1_9D0EC(u32, u32, void *, void *);
extern void fn_1_98840(Node *node);
extern void *fn_1_5448C(fn_1_98E18_Vec *pos);
extern void fn_80077F8C(Burner *);
extern const struct FormatTable lbl_1_rodata_7050;
extern const struct EntryTable lbl_1_rodata_6E38;
extern void fn_1_98640(Obj_1_data_27DE0 *obj);
extern void fn_1_987D0(u32 address);
extern void fn_1_8645C(int index, void *arg);
extern s16 fn_1_58E3C(void *source);
extern void lbl_8006DBAC(void *arg0);
extern void *fn_1_868C0(s8 index);
extern void *fn_1_14DDF4(void *arg0);
extern void lbl_8006E1C0(void *mtx, void *dst);
extern void lbl_8006D668(void *dst);
extern void lbl_8006DD14(void *arg0, void *arg1);
extern s32 fn_1_54E34(void *arg0, f32 arg1);
extern void * fn_1_548AC(u32 amount);
extern void fn_1_98F28(void);
extern void fn_1_5489C(void **arg0, void **arg1);
extern u32 fn_80077A18();
extern char *strcpy(char *dst, const char *src);
extern s32 fn_1_465D0(char *path, s32 arg1);

// Builds the burner's entry pointers from its index list, then finalizes it.
void fn_1_9D360(Burner *burner, fn_1_9D360_BurnerTable *table, u8 *indices) {
    void **out;
    s32 i;

    out = (void **)fn_80077A18(burner);
    i = 0;
    while (i < burner->count) {
        *out = table->entries + 0x88 + indices[i] * 0x18c;
        out++;
        i++;
    }
    fn_80077F8C(burner);
}
/* fzgx:end fn_1_9D360 */

/* fzgx:begin fn_1_9D3E8 noprologue */
void fn_1_9D3E8(void *arg0, void *arg1, void *arg2) {
    fn_1_55A84(fn_1_9D360, arg0, arg1, arg2);
}
/* fzgx:end fn_1_9D3E8 */
