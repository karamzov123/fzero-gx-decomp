/* Built with -fp_contract off (TU-wide build setting, MWCC's default; SMB1's game code from the same engine builds this way). */
#include "types.h"
#include "version.h"
#include "font.h"
#include "ppc_intrinsics.h"
#include "game/pad.h"
#include "game/vec3.h"
#include "rel/customize/toolkit_render.h"
#include "rel/customize/data/lbl_3_data_4648.h"
#include "rel/main_rel/burner.h"
#include "rel/main_rel/car_name.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/part_display.h"
#include "rel/main_rel/selection_text.h"

typedef struct {
    f32 unk_0;  // 0 loads, 8 stores
    f32 unk_4;  // 0 loads, 8 stores
    f32 unk_8;  // 0 loads, 7 stores
    f32 unk_C;  // 0 loads, 7 stores
    u8 pad_10[0x10];
    f32 unk_20;  // 7 loads, 0 stores
    f32 unk_24;  // 7 loads, 0 stores
    u8 pad_28[0x10];
    u8 unk_38;  // 0 loads, 8 stores
    u8 pad_39[0xF];
    f32 unk_48;  // 0 loads, 5 stores
    u8 pad_4C[0xC];
    u32 unk_58;  // 0 loads, 8 stores
    u8 pad_5C[0x134];
} Obj_3_bss_241E0;
/* ---- the scene state, defined in customize.c ---- */
typedef struct {
    u32 flags;
    s16 unk_4;
    s16 controller;
    s16 index;
    s16 language; /* 5 is Japanese, 0 English */
    s16 unk_C;
    s16 choice[11]; /* by unk_C */
    u32 status;     /* 0x80000000 while a transition runs, the lower bits say which */
    s16 unk_28;
    s16 timer; /* of the transition, out of duration; negative for one that moves back */
    s16 duration;
    u8 pad_2E[2];
} CustomizeState;
extern CustomizeState lbl_3_bss_F0;
typedef struct {
    u8 id;
    u8 pad_1[3];
    u32 object[1];
} CustomizePart;
typedef struct {
    s16 count;
    s16 items[26];
} CustomizeChoices;
/* the part selection panel */
typedef struct {
    CustomizePart parts[3];
    s16 category;
    s16 variants[3];
    CustomizeChoices choices[3];
    s16 index;
    s16 scroll;
    s16 sel[3];
    s16 level;
    s16 machine;
} CustomizePanel;
extern CustomizePanel lbl_3_bss_20;
/* a garage save record */
typedef struct {
    u32 flags;
    u8 pad_4[3];
    u8 unk_7;
    u8 pad_8[0x8198];
    u8 machine;
    u8 pad_81A1[3];
    CustomizePart parts[3];
    u8 pad_81BC[4];
} CustomizePlayer;
extern CustomizePlayer lbl_3_bss_140[4];
extern s16 lbl_3_bss_20844;
extern u32 lbl_3_bss_20848;
/* a 0x440-byte entry record */
typedef struct {
    u8 pad_0[0x390];
    u32 flags;
    u8 pad_394[0xC];
    void *unk_3A0;
    void *unk_3A4;
    u8 pad_3A8[0x98];
} CustomizeEntry;
extern CustomizeEntry *lbl_3_bss_20854;
extern CustomizeEntry lbl_3_bss_20860[4];
extern u8 lbl_3_bss_21960[4][0xA20];
/* the 7x7 machine select grid */
typedef struct {
    s16 id;
    u16 pad_2;
    u32 flags;
} CustomizeGridCell;
extern CustomizeGridCell lbl_3_bss_2C584[7][7];
/* a machine model being shown */
typedef struct {
    CustomizeEntry *entry;
    u8 pad_4[0x1043C];
} CustomizeModel;
extern CustomizeModel lbl_3_bss_2C7C0[4];
/* a part record, filled by fn_1_14E9E4 */
typedef struct {
    s16 id;
    s16 kind;
    f32 weight;
    s16 grade;
    s16 cost;
    u8 pad_C[4];
} CustomizeItem;
extern CustomizeItem lbl_3_bss_6D8C0[75];
extern CustomizeItem lbl_3_bss_7E6F0[75];
extern s16 lbl_3_bss_7EBA0;
extern u8 lbl_3_bss_6DE20[25][0xA20];
/* an entry of the other shop list, filled by fn_1_F8D5C */
typedef struct {
    s16 id;
    s16 kind;
    s16 cost;
    s16 unk_6;
    s16 unk_8;
} CustomizeCourse;
extern CustomizeCourse lbl_3_bss_7E084[44];
extern s16 lbl_3_bss_7E23C;
extern s16 lbl_3_bss_18;
extern s16 lbl_3_data_C4;
extern Obj_3_bss_241E0 lbl_3_bss_241E0;

/* ---- main.rel ---- */
/* a loaded model: textures with flag 0x20000 take their matrix from fn_1_560F0 */
typedef struct {
    u32 flags;
    u8 pad_4[0x1C];
} CustomizeTexture;
typedef struct {
    u8 pad_0[0x18];
    u16 texture_count;
    u8 pad_1A[0x26];
    CustomizeTexture textures[1];
} CustomizeShape;
typedef struct {
    CustomizeShape *shape;
    char *name;
} CustomizeShapeEntry;
typedef struct {
    u8 pad_0[8];
    CustomizeShapeEntry *entries;
} CustomizeShapeFile;
extern struct {
    u8 pad_0[0xC];
    CustomizeShapeFile *file;
    u8 pad_10[0x44];
} lbl_1_bss_38460;
/* the scene light */
typedef struct {
    u32 unk_0[3];
    Vec3 direction;
    u32 unk_18[7];
} Light1E5C0;
extern Light1E5C0 lbl_1_data_1E5C0;

typedef struct {
    u8 unk_0;  // 12 loads, 6 stores
    u8 pad_1[0x3];
    u32 unk_4;  // 1 loads, 3 stores
    u8 unk_8;  // 3 loads, 0 stores
    u8 pad_9[0x7];
    u8 unk_10;  // 3 loads, 0 stores
    u8 pad_11[0x7];
    s16 unk_18;  // 15 loads, 0 stores
    s16 unk_1A;  // 12 loads, 7 stores
    s16 unk_1C;  // 1 loads, 0 stores
    s16 unk_1E;  // 1 loads, 0 stores
    s16 unk_20;  // 11 loads, 2 stores
    s16 unk_22;  // 10 loads, 4 stores
    s16 unk_24;  // 1 loads, 0 stores
    u8 pad_26[0x4];
    s16 unk_2A;  // 2 loads, 0 stores
    s16 unk_2C;  // 7 loads, 6 stores
    u8 pad_2E[0xA2];
} Obj_3_bss_20;
typedef struct {
    s16 unk_0;  // 2 loads, 7 stores
    s16 unk_2;  // 2 loads, 7 stores
    s16 unk_4;  // 3 loads, 10 stores
    s16 unk_6;  // 2 loads, 7 stores
} Obj_3_bss_A2460;
typedef struct {
    u32 unk_0;
    Vec3 eye;
    Vec3 target;
    u8 pad_1C[0x8];
} Obj_3_bss_A2468;
typedef struct {
    u8 pad_0[0x2];
    s16 unk_2;  // 2 loads, 0 stores
    f32 unk_4;  // 2 loads, 0 stores
    s16 unk_8;  // 2 loads, 0 stores
    u8 pad_A[0x4A6];
} Obj_3_bss_6D8C0;
typedef struct {
    u32 flags;
    u8 pad[0x1c];
} fn_3_1F81C_CustomizeEntry;
typedef struct fn_3_273F4_Pool {
    u8 pad_0[0x1c];
    f32 unk_1C;
    u8 pad_20[0x40];
    f32 unk_60;
    u8 pad_64[0x11c];
    f32 unk_180;
    u8 pad_184[0x4];
    f32 unk_188;
    u8 pad_18C[0x44];
    f32 unk_1D0;
    u8 pad_1D4[0x58];
    f32 unk_22C;
    u8 pad_230[0x14c];
    f32 unk_37C;
    u8 pad_380[0x74];
    f32 unk_3F4;
    u8 pad_3F8[0xc];
    f32 unk_404;
    u8 pad_408[0x10];
    f32 unk_418;
    u8 pad_41C[0xf8];
    f32 unk_514;
    u8 pad_518[0x4];
    f32 unk_51C;
    u8 pad_520[0x24];
    f32 unk_544;
    u8 pad_548[0x1c];
    f32 unk_564;
    u8 pad_568[0x34];
    u32 unk_59C;
    u32 unk_5A0;
    u32 unk_5A4;
    u32 unk_5A8;
    f32 unk_5AC;
    f32 unk_5B0;
    f32 unk_5B4;
    f32 unk_5B8;
    f32 unk_5BC;
    f32 unk_5C0;
    f32 unk_5C4;
    f32 unk_5C8;
    f32 unk_5CC;
} fn_3_273F4_Pool;
typedef struct CustomizeObject CustomizeObject;
struct CustomizeObject {
    u8 pad0[0x18];
    u16 count;
    u8 pad1[0x26];
    fn_3_1F81C_CustomizeEntry entries[1];
    u8 pad2[0xc];
    f32 value;
};
typedef struct {
    u32 flags;
    u8 pad_4[0x1C];
} fn_3_2C290_Entry;
typedef struct {
    u8 pad_0[0x18];
    u16 count;
    u8 pad_1A[0x26];
    fn_3_2C290_Entry entries[1];
} fn_3_2C290_Model;
typedef struct {
    u8 pad_0[0x8];
    fn_3_2C290_Model **model;
} fn_3_2C290_Holder;
typedef struct {
    u8 pad_0[0xC];
    fn_3_2C290_Holder *holder;
} fn_3_2C290_Bss38460;
typedef struct fn_3_1F81C_CustomizeObject fn_3_1F81C_CustomizeObject;
struct fn_3_1F81C_CustomizeObject {
    u8 pad0[0x18];
    u16 count;
    u8 pad1[0x26];
    fn_3_1F81C_CustomizeEntry entries[1];
    u8 pad2[0xc];
    f32 value;
};
typedef struct {
    f32 m[3][4];
} fn_3_2C290_Mtx;
typedef struct fn_3_268D0_CustomizeObject {
    u8 pad000[4];
    f32 x;
    f32 y;
    u8 pad00c[0x2c];
    u32 resource;
    u8 pad03c[0x18];
    u8 pad054[0];
} fn_3_268D0_CustomizeObject;
typedef struct {
    u8 pad_0[0x390];
    u32 flags;
    u8 pad_394[0xC];
    void *unk_3A0;
} fn_3_2C290_Racer;
typedef struct {
    fn_3_2C290_Racer *racer;
} fn_3_2C290_Arg;
typedef struct {
    s16 name;
    u8 pad_2[14];
} fn_3_1C278_Fn3_1C278_Entry;
struct fn_3_1D338_a2460 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
};
struct fn_3_21300_Entry {
    s16 unk_0;
    s16 unk_2;
    f32 unk_4;
    s16 unk_8;
    s16 unk_A;
    u8 pad_C[4];
};
struct fn_3_24BC0_Copy176 { u32 a[44]; };
typedef union Color {
    u8 bytes[4];
    u32 word;
} Color;
typedef struct {
u8 unk_0;
u8 pad_1[0x3];
u32 unk_4;
u8 unk_8;
u8 pad_9[0x7];
u8 unk_10;
u8 pad_11[0x7];
s16 unk_18;
s16 unk_1A;
s16 unk_1C;
s16 unk_1E;
s16 unk_20;
s16 unk_22;
s16 unk_24;
u8 pad_26[0x4];
s16 unk_2A;
s16 unk_2C;
u8 pad_2E[0xA2];
} Obj_3_bss_20_273F4;
typedef struct {
u8 pad_0[0x2];
s16 unk_2;
f32 unk_4;
s16 unk_8;
u8 pad_A[0x4A6];
} Obj_3_bss_6D8C0_273F4;
typedef struct {
    u8 pad_0[0x390];
    u32 flags;
} fn_3_2C73C_Obj;
typedef struct fn_3_1D338_a2460  fn_3_1D338_V_lbl_3_bss_A2460;
typedef char * (*fn_3_21300_F_fn_1_14EA74)(s32, char *, s16);
typedef u32 (*fn_3_225F8_F_fn_1_F8DC4)(s16, s16, void *);
typedef char *fn_3_23A1C_V_lbl_1_data_212A8[];
extern char *lbl_1_data_21078[];
typedef char * (*fn_3_23A1C_F_fn_1_14EA74)(s16, char *, s16);
typedef char * (*fn_3_24138_F_fn_1_14EA74)(s16, void *, s16);
typedef char * (*fn_3_273F4_F_fn_1_14EA74)(s32, char *, s16);
typedef s32 (*fn_3_286BC_F_fn_1_F7C48)(s16);
typedef u32 (*fn_3_286BC_F_fn_3_278F8)(s16, s16, u32, s16, s16, s16, s16, s16, u32, u32, u32);
typedef void (*fn_3_286BC_F_fn_3_28378)(s16, s16, u32, u32);
typedef fn_3_2C290_Bss38460  fn_3_2C290_V_lbl_1_bss_38460;
extern const FontDrawPacket lbl_1_rodata_26F8;
extern u32 lbl_801A66A8;
extern u32 lbl_801A66A0;
typedef struct MtxSystem {
    u8 pad_0[0x60];
    f32 unk_60[3][4];
} MtxSystem;
extern MtxSystem *lbl_801A6D00;
extern s32 lbl_3_bss_7EC04;
extern u32 lbl_801A66C0[1];
extern s32 lbl_3_bss_24370;
extern s32 lbl_801A66B4;
extern s32 lbl_1_data_416B8[][3];
extern s16 lbl_1_bss_962;
extern char *lbl_1_data_212A8[];
extern s16 lbl_3_bss_7EBAC;
extern s16 lbl_3_bss_7EBB0[41];
extern s16 lbl_3_bss_7EC02;
extern void fn_1_49410(void);
extern void fn_1_495FC(void);
extern void fn_1_495B0(u32);
extern void fn_1_4965C(u8);
extern void fn_1_495C8(u8);
extern void fn_1_4955C(f32, f32);
extern void fn_1_496FC(f32, f32);
extern void fn_1_4954C(f32);
extern void fn_1_495A0(f32);
extern char *fn_1_14FEAC(s16 arg0, s16 arg1, s16 arg2, char *out, s16 arg4);
extern void fn_1_494DC(s16 index);
extern void fn_1_4962C(void);
extern void fn_1_14F6F8(s16, s16, s16, char *);
extern void fn_1_136714(f32 arg0, f32 arg1, f32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, FontVertexCallback arg7);
extern void fn_1_51914(const FontDrawPacket *src);
extern void fn_1_51564(u16, u16, u16, u16, u16, u16);
extern void fn_1_5158C(FontDrawPacket *, u32, s16, s16);
extern void fn_1_51990(FontDrawPacket *);
extern u32 fn_1_13EF64(u32, u32, u32, char *, u32, FontColor *, void *, f32);
extern void fn_80074188(s16, s16, s16, s16);
extern void fn_80008BA8(void *, void *, u32);
extern u16 fn_1_A5DB0(void);
extern s8 fn_1_A5DC4(void);
extern f32 lbl_8006D188(s16);
extern void fn_1_50164(void *, f32, f32, f32, f32);
extern void fn_1_49590(f32);
extern void fn_1_4966C(f32, f32);
extern void fn_80008BEC(void *, int, u32);
extern void fn_8006F038(Vec3 *, Vec3 *, s16);
extern void lbl_8006DCDC(void);
extern void lbl_8006DCA4(void);
extern void lbl_8006E0B4(f32, f32, f32);
extern void fn_1_F7870(void *);
extern void mathutil_mtxA_rotate_x(s32);
extern void mathutil_mtxA_rotate_y(s32);
void fn_3_1F81C(void);
extern void fn_1_55FF0(f32);
extern void fn_1_870BC(void *, s8, void *, s32, u8, f32);
extern s16 fn_1_F22E4(s32 arg);
extern u32 fn_1_56018(s32);
extern void fn_1_7B558(s32 arg0, s32 arg1, u32 x, u32 y, u32 w, u32 h, f32 scale);
extern void lbl_8006D784(void *);
extern void fn_1_55210(void *);
extern void fn_1_553C4(void *value, void *arg);
extern void fn_1_560F0(s32, void *);
extern void fn_80072558(void);
extern void lbl_8006E14C(f32);
extern void lbl_8006DB74(void *);
extern void fn_1_151BDC(void *);
extern void lbl_8006DAEC(void);
extern void lbl_8006DB30(void);
extern void lbl_8006DBAC(void *);
extern void fn_1_FCFA4(void *);
extern void fn_1_14E2DC(void *, s16, f32);
extern void fn_1_50190(void *, f32, f32, f32, f32, f32, f32);
s32 fn_3_1FF7C(void);
extern s32 fn_3_837C(s16);
void fn_3_23A1C(s16 arg0,u32 arg1,u32 arg2,s16 arg3,s32 arg4);
void fn_3_26A34(s16 x, s16 y, s16 z);
extern void fn_1_133DBC(void *);
extern void fn_1_8D1EC(void *, void *, void *);
extern void fn_1_134AD4(void);
extern u32 fn_1_13ABA8(u32);
extern void fn_1_138120(void *);
extern void fn_1_49748(f32);
extern char * fn_1_14EA74(s32, void *, s16);
extern f32 fn_1_A6FE8(void);
s32 fn_3_1EFE4(void);
void fn_3_2A2F8(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4);
extern void fn_3_7A08(s16 *, s16 *, int);
void fn_3_225F8(s16 arg0, s16 arg1, s16 arg2);
extern void fn_1_54278(u32, u32);
extern void fn_1_5428C(f32);
extern void fn_1_53BD8(void *, f32, f32, f32, f32, f32);
void fn_3_2B778(s32 x, s32 y, s16 z, s16 idx, s32 selected);
extern void fn_1_5621C(f32, f32, f32, f32);
extern void lbl_8006D7DC(void*);
extern void lbl_8006DFE8(void*);
s32 fn_3_1EC2C(void);
void fn_3_23724(s16 arg0, s16 arg1, s16 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6);
void fn_3_21300(s16 arg0, s16 arg1, s16 arg2);
extern u32 fn_1_151E20(u32, s16);
extern void fn_1_A9868(void);
extern void fn_1_AA188(s32, s32, s32, s32, void *, void *, void *, void *);
extern void fn_1_AA538(void);
extern void fn_1_4E0F4(void);
extern int sprintf(char *, const char *, ...);
extern u8 fn_1_B7C00(void);
extern void lbl_8006E0A4(void *);
extern s32 fn_1_F8158(s32);
extern s32 fn_1_F809C(s32);
extern s32 fn_1_F965C(s16);
extern s32 fn_1_F9028(s16);
extern void fn_1_F8DC4(s16, s16, void *);
extern char * fn_1_F8E30(s16, s16, char *);
extern u32 strlen(char *);
extern f32 fn_1_4B040(char *);
extern s16 fn_1_12C930(s16);
s32 fn_3_1F958(void);
void fn_3_24138(u32 arg0, u32 arg1, u32 arg2);
extern s16 fn_1_F7B80(void);
extern s32 fn_1_F7BE4(s16);
void fn_3_24BC0(s16 arg0, u32 arg1, u32 arg2, u32 arg3, f32 arg4, f32 arg5, f32 arg6);
extern void fn_1_151E74(u32 *, s16, int);
void fn_3_268D0(fn_3_268D0_CustomizeObject *self);
extern s32 fn_1_F7EDC(s16);
extern u32 fn_1_8D5F0(s16);
extern s16 fn_1_F7C48(s16);
extern s16 fn_1_8D640(s16);
s32 fn_3_20374(Vec3 *);
extern u32 fn_1_8D3F8(void *, void *, void *, void *);
void fn_3_278F8(s16 x, s16 y, s16 z, s16 value, s16 id, s16 enabled, s16 level, s16 special, u32 icon, s16 left, s16 right);
void fn_3_28378(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
s32 fn_3_20748(Vec3 *);
void fn_3_28EBC(s16 arg0, s16 arg1, s16 arg2, u32 arg3, s16 arg4, s16 arg5, u32 arg6, s16 arg7, s16 arg8);
s32 fn_3_20B3C(s16 *);
void fn_3_1D338(s16 kind);
extern void fn_3_0(s16);
extern u32 fn_1_50A90(void *, u32, u32, u32, u32);
extern void fn_80077B04(f32);
void fn_3_2C290(fn_3_2C290_Arg *arg0);
extern s16 fn_1_14EF40(s16, s16, s16);
/* The two screen-mode words of fn_1_13ABA8; GFZP01 passes 0x2400/0x2408 in place of 0x2800/0x2810. */
#define TOOLKIT_B_MODE_A VERSION_SELECT(0x28000000, 0x24000000, 0x28000000)
#define TOOLKIT_B_MODE_B VERSION_SELECT(0x28100000, 0x24080000, 0x28100000)
extern void fn_1_138120(void *);
extern void fn_1_49748(f32);
extern char * fn_1_14EA74(s32, void *, s16);
extern f32 fn_1_A6FE8(void);
s32 fn_3_1EFE4(void);
void fn_3_2A2F8(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4);
extern void fn_3_7A08(s16 *, s16 *, int);
void fn_3_225F8(s16 arg0, s16 arg1, s16 arg2);
extern void fn_1_54278(u32, u32);
extern void fn_1_5428C(f32);
extern void fn_1_53BD8(void *, f32, f32, f32, f32, f32);
void fn_3_2B778(s32 x, s32 y, s16 z, s16 idx, s32 selected);
extern void fn_1_5621C(f32, f32, f32, f32);
extern void lbl_8006D7DC(void*);
extern void lbl_8006DFE8(void*);
s32 fn_3_1EC2C(void);
void fn_3_23724(s16 arg0, s16 arg1, s16 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6);
void fn_3_21300(s16 arg0, s16 arg1, s16 arg2);
extern u32 fn_1_151E20(u32, s16);
extern void fn_1_A9868(void);
extern void fn_1_AA188(s32, s32, s32, s32, void *, void *, void *, void *);
extern void fn_1_AA538(void);
extern void fn_1_4E0F4(void);
extern int sprintf(char *, const char *, ...);
extern u8 fn_1_B7C00(void);
extern void lbl_8006E0A4(void *);
extern s32 fn_1_F8158(s32);
extern s32 fn_1_F809C(s32);
extern s32 fn_1_F965C(s16);
extern s32 fn_1_F9028(s16);
extern void fn_1_F8DC4(s16, s16, void *);
extern char * fn_1_F8E30(s16, s16, char *);
extern u32 strlen(char *);
extern f32 fn_1_4B040(char *);
extern s16 fn_1_12C930(s16);
s32 fn_3_1F958(void);
void fn_3_24138(u32 arg0, u32 arg1, u32 arg2);
extern s16 fn_1_F7B80(void);
extern s32 fn_1_F7BE4(s16);
void fn_3_24BC0(s16 arg0, u32 arg1, u32 arg2, u32 arg3, f32 arg4, f32 arg5, f32 arg6);
extern void fn_1_151E74(u32 *, s16, int);
void fn_3_268D0(fn_3_268D0_CustomizeObject *self);
extern s32 fn_1_F7EDC(s16);
extern u32 fn_1_8D5F0(s16);
extern s16 fn_1_F7C48(s16);
extern s16 fn_1_8D640(s16);
s32 fn_3_20374(Vec3 *);
extern u32 fn_1_8D3F8(void *, void *, void *, void *);
void fn_3_278F8(s16 x, s16 y, s16 z, s16 value, s16 id, s16 enabled, s16 level, s16 special, u32 icon, s16 left, s16 right);
void fn_3_28378(s16 arg0, s16 arg1, s16 arg2, s32 arg3);
s32 fn_3_20748(Vec3 *);
void fn_3_28EBC(s16 arg0, s16 arg1, s16 arg2, u32 arg3, s16 arg4, s16 arg5, u32 arg6, s16 arg7, s16 arg8);
s32 fn_3_20B3C(s16 *);
void fn_3_1D338(s16 kind);
extern void fn_3_0(s16);
extern u32 fn_1_50A90(void *, u32, u32, u32, u32);
extern void fn_80077B04(f32);
void fn_3_2C290(fn_3_2C290_Arg *arg0);
extern s16 fn_1_14EF40(s16, s16, s16);


/* GFZJ01 has no "BOOSTER" row (30) in the message table, so its ids from "Pilot" up are one lower. */
#define TOOLKIT_B_MSG(id) VERSION_SELECT(id, id, (id) - 1)
/* ... and the booster label reuses the "BOOST" row. */
#define TOOLKIT_B_MSG_BOOSTER VERSION_SELECT(30, 30, 29)
#if VERSION == VERSION_PAL
#define TOOLKIT_B_EURO(de, fr, es, it) de, fr, es, it
#else
#define TOOLKIT_B_EURO(de, fr, es, it) "", "", "", ""
#endif

CustomizeMessage lbl_3_data_4648[VERSION_SELECT(55, 55, 51)] = {
    {{
        "Really\077\n",
        "",
        "",
        "",
        "",
        "\202\334\202\266\202\305\077\n",
    }},
    {{
        "YES\n",
        TOOLKIT_B_EURO("JA", "OUI", "S\315", "S\354"),
        "\202\315\202\242\n",
    }},
    {{
        "NO\n",
        TOOLKIT_B_EURO("NEIN", "NON", "NO", "No"),
        "\202\242\202\242\202\246\n",
    }},
    {{
        "c0x83a4 Help",
        "c0x83a4",
        "c0x83a4",
        "c0x83a4",
        "c0x83a4",
        "c0x83a4 \220\340\226\276",
    }},
    {{
        "Help Msg",
        "",
        "",
        "",
        "",
        "\203K\203\214\201[\203W\223o\230^\202\305\202\253\202\351\203}\203V\203\223\202\315\201A\n(1) " "\203p\201[\203c\202\305\221g\202\335\227\247\202\304\202\275\203I\203\212\203W\203i\203\213\203}" "\203V\203\223\n(2) \216g\227p\202\305\202\253\202\351\203L\203\203\203\211\203N\203^\220\352\227" "p\203}\203V\203\223\n\202\306\202\310\202\350\202\334\202\267\201B\n\215\305\221\345%d\202\302" "\202\334\202\305\223o\230^\202\267\202\351\202\261\202\306\202\252\202\305\202\253\202\334\202" "\267\201B\n\n\203K\203\214\201[\203W\223o\230^\202\265\202\275\203}\203V\203\223\202\315\201A" "\203A\201[\203P\201[\203h\224\305\202\311\202\304\216g\227p\202\267\202\351\202\261\202\306\202" "\252\202\305\202\253\202\334\202\244\201B\n(\203\201\203\202\203\212\201[\203J\201[\203h\202\360" "\221}\223\374\202\265\202\275\217\352\215\207\202\314\202\335)",
    }},
    {{
        "You can change colors. ",
        "",
        "",
        "",
        "",
        "\203p\201[\203c\202\360\214\360\212\267\202\265\202\304\202\255\202\276\202\263\202\242\n",
    }},
    {{
        "Help Msg",
        "",
        "",
        "",
        "",
        "\203J\203\211\201[\202\360\225\317\202\246\202\304\202\255\202\276\202\263\202\242\n",
    }},
    {{
        "Help Msg",
        "",
        "",
        "",
        "",
        "\203h\203\211\203C\203o\202\360\221I\202\361\202\305\202\255\202\276\202\263\202\242\n",
    }},
    {{
        "Help Msg",
        "",
        "",
        "",
        "",
        "\202\261\202\261\202\305\224\203\202\301\202\275\202\255\202\351\202\334\202\315\203Q\201[\203" "\200\222\206\202\311\216g\202\246\202\351\202\346\202\244\202\311\202\310\202\350\202\334\202" "\267\n",
    }},
    {{
        "Help Msg",
        "",
        "",
        "",
        "",
        "\202\261\202\261\202\305\203p\201[\203c\202\360\224\203\202\301\202\304\202\251\202\347\203p\201" "[\203c\203J\201[\202\360\221g\202\337\201B\n",
    }},
    {{
        "Help Msg",
        "",
        "",
        "",
        "",
        "\203A\203C\203e\203\200\202\360\224\203\202\242 \203Q\201[\203\200\202\360\202\265\202\334\202" "\265\202\345\202\244\201B\n",
    }},
    {{
        "Change Parts\n",
        TOOLKIT_B_EURO("Teile \344ndern", "Changer les\n\351l\351ments", "Cambiar\nm\363dulos", "Cambia pezzi"),
        "\203p\201[\203c\203`\203F\203\223\203W\n",
    }},
    {{
        "Change Color\n",
        TOOLKIT_B_EURO("Farbe \344ndern", "Changer\nla couleur", "Cambiar\ncolor", "Cambia\ncolore"),
        "\203J\203\211\201[\203`\203F\203\223\203W\n",
    }},
    {{
        VERSION_SELECT("Attach\nEmblem\n", "Attach\nEmblem\n", "Attach Emblem\n"),
        TOOLKIT_B_EURO("Abzeichen\nanbringen", "Poser un\nembl\350me", "Colocar\nescudo", "Applica\nsimbolo"),
        "\203G\203\223\203u\203\214\203\200\202\360\223\\\202\351\n",
    }},
    {{
        VERSION_SELECT("Clear\nRegistration\n", "Clear\nRegistration\n", "Clear Registration\n"),
        TOOLKIT_B_EURO("Anmeldung\nl\366schen", "Annuler\nl'enregistrement", "Borrar\nregistro", "Cancella\nimmatricolazione"),
        "\223o\230^\203N\203\212\203A\n",
    }},
    {{
        "No Data\n",
        TOOLKIT_B_EURO("Keine Daten vorhanden", "Aucune donn\351e", "No hay datos.", "Vuoto"),
        "\203f\201[\203^\202\252\202\240\202\350\202\334\202\271\202\361\n",
    }},
    {{
        VERSION_SELECT("Create and\nRegister an\nOriginal Machine\n", "Create and\nRegister an\nOriginal Machine\n", "Create and Register an Original Machine\n"),
        TOOLKIT_B_EURO("Gestalte und\nmelde einen\nOriginalgleiter an.", "Cr\351er et\nenregister une\nmachine unique", "Crear y\nregistrar una\nnave original", "Crea e immatricola\nuna Vettura\nOriginale"),
        "\203I\203\212\203W\203i\203\213\203}\203V\203\223\202\360\215\354\220\254\202\265\202\304\223o" "\230^\n",
    }},
    {{
        VERSION_SELECT("Register a\nPilot-Exclusive\nMachine\n", "Register a\nPilot-Exclusive\nMachine\n", "Register a Pilot-Exclusive Machine\n"),
        TOOLKIT_B_EURO("Melde den\nGleiter eines\nPiloten an.\n", "Enregistrer la\nmachine exclusive\nd'un pilote\n", "Registrar una\nnave exclusiva\nde un piloto", "Immatricola una\nVettura Esclusiva"),
        "\203p\203C\203\215\203b\203g\220\352\227p\203}\203V\203\223\202\360\223o\230^\n",
    }},
    {{
        VERSION_SELECT("Pilot-exclusive machine available!\n", "Pilot-exclusive machine available!\n", "You can get a pilot-exclusive machine!\n"),
        TOOLKIT_B_EURO("Gleiter der Piloten erh\344ltlich!", "Machines exclusives disponibles!", "\241Consigue naves de otros pilotos!", "Disponibili Vetture Esclusive!"),
        "\203p\203C\203\215\203b\203g\220\352\227p\203}\203V\203\223\202\360\216\350\202\311\223\374\202" "\352\202\351\202\261\202\306\202\252\202\305\202\253\202\334\202\267\n",
    }},
    {{
        VERSION_SELECT("Original machine parts available!\n", "Original machine parts available!\n", "You can get parts for an original machine!\n"),
        TOOLKIT_B_EURO("Original-Zubeh\366r erh\344ltlich!", "El\351ments personnalis\351s disponibles!", "\241Consigue m\363dulos originales!", "Disponibili Pezzi Vettura Originali!"),
        "\203I\203\212\203W\203i\203\213\203}\203V\203\223\220\352\227p\203p\201[\203c\202\360\216\350" "\202\311\223\374\202\352\202\351\202\261\202\306\202\252\202\305\202\253\202\334\202\267\n",
    }},
    {{
        VERSION_SELECT("You can get various items\n", "You can get various items\n", "You can get various items!\n"),
        TOOLKIT_B_EURO("Hier gibt es verschiedene Items!", "Vous pouvez acheter divers articles!", "\241Consigue nuevos objetos!", "Puoi ottenere vari oggetti!"),
        "\202\242\202\353\202\242\202\353\202\310\203A\203C\203e\203\200\202\360\216\350\202\311\223\374" "\202\352\202\351\202\261\202\306\202\252\202\305\202\253\202\334\202\267\n",
    }},
    {{
        "Item\n",
        TOOLKIT_B_EURO("Items\n", "De nombreux articles F-ZERO.\n", "Art\355culos\n", "Oggetti\n"),
        "\203A\203C\203e\203\200",
    }},
    {{
        "Parts\n",
        TOOLKIT_B_EURO("Teile\n", "El\351ments\n", "M\363dulos\n", "Pezzi\n"),
        "\203p\201[\203c",
    }},
    {{
        "Body Parts\n",
        TOOLKIT_B_EURO("Panzerung\n", "Carrosserie\n", "Carrocer\355a\n", "Scocca\n"),
        "\203{\203f\203B\203p\201[\203c",
    }},
    {{
        "Cockpit Parts\n",
        TOOLKIT_B_EURO("Cockpit\n", "Cockpit\n", "Cabina\n", "Abitacolo"),
        "\203R\203b\203N\203s\203b\203g\203p\201[\203c",
    }},
    {{
        "Booster Parts\n",
        TOOLKIT_B_EURO("Turbo\n", "Booster\n", "Propulsi\363n\n", "Turbo\n"),
        "\203u\201[\203X\203^\201[\203p\201[\203c",
    }},
    {{
        "BODY",
        TOOLKIT_B_EURO("Panzerung", "Carrosserie", "Carrocer\355a", "Scocca"),
        "\203{\203f\203B",
    }},
    {{
        "GRIP",
        TOOLKIT_B_EURO("Haftung", "Adh\351rence", "Agarre", "Tenuta"),
        "\203O\203\212\203b\203v",
    }},
    {{
        "COCKPIT",
        TOOLKIT_B_EURO("Cockpit", "Cockpit", "Cabina", "Abitacolo"),
        "\203R\203b\203N\203s\203b\203g",
    }},
    {{
        "BOOST",
        TOOLKIT_B_EURO("Turbo", "Booster", "Turbo", "Turbo"),
        "\203u\201[\203X\203^\201[",
    }},
#if VERSION != VERSION_JPN
    {{
        "BOOSTER",
        TOOLKIT_B_EURO("Turbo", "Booster", "Turbo", "Turbo"),
        "\203u\201[\203X\203^\201[",
    }},
#endif
    {{
        "Pilot\n",
        TOOLKIT_B_EURO("Pilot\n", "Pilote\n", "Piloto\n", "Pilota\n"),
        "\203p\203C\203\215\203b\203g",
    }},
    {{
        VERSION_SELECT("Weight\n", "Weight", "Weight\n"),
        TOOLKIT_B_EURO("Gewicht", "Poids", "Peso", "Peso"),
        "\217d\227\312",
    }},
    {{
        "Strength",
        TOOLKIT_B_EURO("H\344rte", "R\351sistance", "Solidez", "Resistenza"),
        "\220\253\224\\",
    }},
    {{
        "Ticket\n",
        TOOLKIT_B_EURO("Tickets", "Tickets", "Billetes", "Biglietti"),
        "\203`\203P\203b\203g",
    }},
    {{
        "R",
        TOOLKIT_B_EURO("R", "R", "R", "R"),
        "R",
    }},
    {{
        "G",
        TOOLKIT_B_EURO("G", "V", "V", "V"),
        "G",
    }},
    {{
        "B",
        TOOLKIT_B_EURO("B", "B", "A", "A"),
        "B",
    }},
    {{
        "Select a Pilot",
        TOOLKIT_B_EURO("W\344hle einen Piloten!", "S\351lectionner un pilote.", "Elige un piloto.", "Seleziona pilota."),
        "\203p\203C\203\215\203b\203g\202\360\221I\202\361\202\305\202\255\202\276\202\263\202\242\201B",
    }},
    {{
        "Select Parts",
        TOOLKIT_B_EURO("W\344hle Teile!", "S\351lectionnez les \351l\351ments.", "Elige los m\363dulos.", "Seleziona pezzi."),
        "\203p\201[\203c\202\360\221I\202\361\202\305\202\255\202\276\202\263\202\242\201B",
    }},
    {{
        "Buy Parts",
        "",
        "",
        "",
        "",
        "\203p\201[\203c\202\360\224\203\202\301\202\304\202\255\202\276\202\263\202\242\201B",
    }},
    {{
        "Buy Items",
        "",
        "",
        "",
        "",
        "\203A\203C\203e\203\200\202\360\224\203\202\301\202\304\202\255\202\276\202\263\202\242\201B",
    }},
    {{
        "Registering a pilot-specific machine. ",
        TOOLKIT_B_EURO("Anmeldung eines Piloten-Gleiters.", "Enregistrement de la machine d'un pilote.", "Registra la nave de un piloto.", "Immatricolazione Vettura Esclusiva."),
        "\203p\203C\203\215\203b\203g\220\352\227p\203}\203V\203\223\202\360\223o\230^\202\265\202\334" "\202\267\201B",
    }},
    {{
        "You can register Garage Data for up to four machines. ",
        TOOLKIT_B_EURO("Du kannst bis zu vier Gleiter in deinem Fuhrpark anmelden.", "Jusqu'\340 4 machines peuvent \352tre enregistr\351es dans les donn\351es du garage.", "Puedes registrar hasta cuatro naves en el garaje.", "Puoi immatricolare fino a quattro vetture nei dati garage."),
        "\203K\203\214\201[\203W\203f\201[\203^\202\3114\221\344\202\334\202\305\203}\203V\203\223\202" "\360\223o\230^\202\305\202\253\202\334\202\267\201B",
    }},
    {{
        "You can buy a machine!",
        "",
        "",
        "",
        "",
        "\203}\203V\203\223\202\360\224\203\202\244\202\261\202\306\202\252\202\305\202\253\202\334\202" "\267\201B",
    }},
    {{
        "You can change part colors. ",
        TOOLKIT_B_EURO("Die Farbe der Gleiterteile kann ver\344ndert werden.", "Vous pouvez modifier la couleur des \351l\351ments.", "Puedes cambiar el color de los m\363dulos.", "Puoi cambiare i colori dei pezzi."),
        "\203p\201[\203c\202\314\220F\202\360\225\317\202\246\202\351\202\261\202\306\202\252\202\305\202" "\253\202\334\202\267\201B",
    }},
    {{
        "Garage",
        TOOLKIT_B_EURO("Fuhrpark", "Garage", "Garaje", "Garage"),
        "\203K\203\214\201[\203W",
    }},
    {{
        "Emblem Editor",
        TOOLKIT_B_EURO("Abzeichen-Editor", "Editeur d'embl\350me", "Editor de escudos", "Editor simbolo"),
        "\203G\203\223\203u\203\214\203\200\203G\203f\203B\203^",
    }},
    {{
        "F-ZERO Shop",
        TOOLKIT_B_EURO("F-ZERO Shop", "Magasin F-ZERO", "Tienda F-ZERO", "Negozio F-ZERO"),
        "F-ZERO\203V\203\207\203b\203v",
    }},
    {{
        VERSION_SELECT("Use c0x83ad or c0x83b5 to select. ", "Use c0x83ad or c0x83b5 to select. ", "Select Custommode"),
        TOOLKIT_B_EURO("Dr\374cke c0x83ad oder c0x83b5 f\374r die Auswahl.", "Utilisez c0x83ad ou c0x83b5 pour choisir.", "Elige una opci\363n con c0x83ad o c0x83b5.", "Usa c0x83ad o c0x83b5 per scegliere."),
        "c0x83ad\202\251c0x83b5\202\305\215\200\226\332\202\360\221I\202\361\202\305\202\255\202\276\202" "\263\202\242\201B",
    }},
    {{
        "There is no item",
        TOOLKIT_B_EURO("Es gibt kein Item.", "Aucun objet.", "No hay ning\372n objeto.", "Non c'\350 alcun oggetto."),
        "\203A\203C\203e\203\200\202\3151\202\302\202\340\202\240\202\350\202\334\202\271\202\361\n",
    }},
    {{
        "Help Message",
        "Help Message",
        "Help Mssage",
        "Help Mssage",
        "Help Mssage",
        "\203w\203\213\203v\203\201\203b\203Z\201[\203W",
    }},
#if VERSION != VERSION_JPN
    {{
        "Accessing the Memory Card",
        TOOLKIT_B_EURO("Zugriff auf die Memory Card (Speicherkarte)", "Acc\350s \340 la Memory Card (carte m\351moire)", "Accediendo a la Memory Card (tarjeta de memoria)", "Accesso alla Memory Card (Scheda Memoria)"),
        "\203\201\203\202\203\212\201[\203J\201[\203h\202\311\203A\203N\203Z\203X\222\206\202\305\202\267" "\201B   ",
    }},
    {{
        "in Slot A.",
        TOOLKIT_B_EURO("in Steckplatz A.", "dans le Slot A.", "de la Ranura A.", "nello Slot A"),
        "",
    }},
    {{
        "in Slot B.",
        TOOLKIT_B_EURO("in Steckplatz B.", "dans le Slot B.", "de la Ranura B.", "nello Slot B"),
        "",
    }}
#endif
};

Obj_3_bss_A2460 lbl_3_bss_A2460;
Obj_3_bss_A2468 lbl_3_bss_A2468;

/* Loads the scene light turned 45 degrees about the vertical axis. */
static void toolkit_b_turn_light(void) {
    Light1E5C0 *src;
    Light1E5C0 light;
    f32 k;
    f32 a;
    f32 b;

    src = &lbl_1_data_1E5C0;
    k = 0.7f;
    a = src->direction.x * k;
    b = src->direction.y * k;
    light = *src;
    light.direction.x = a - b;
    light.direction.y = a + b;
    light.direction.z = src->direction.z;
    fn_1_F7870(&light);
}

/* Unknown retail object: .rodata 0x76C..0x77B holds four marker colours that no code in this TU reads. */
const GXColor lbl_3_rodata_76C = {0xFF, 0xFF, 0xFF, 0x00};
const GXColor lbl_3_rodata_770 = {0xFF, 0xFF, 0x00, 0x00};
const GXColor lbl_3_rodata_774 = {0xFF, 0x00, 0x00, 0x00};
const GXColor lbl_3_rodata_778 = {0x00, 0x00, 0xFF, 0x00};
Obj_3_bss_A2460 lbl_3_bss_A248C;
s16 lbl_3_bss_A2494;
Vec3 lbl_3_bss_A2498;
Vec3 lbl_3_bss_A24A4;
S16Vec3 lbl_3_bss_A24B0;

/* Sprite packet as used here: the word at 0x50 carries the colour pointer. */

/* 16-byte records of lbl_3_bss_6D8C0, viewed from their field at +8. */

/* The stat labels of the machine list. GFZP01 indexes them by the language (the Japanese setting shows
   the English column) and prints them through fn_1_4CF3C with a width; the weight line becomes
   "%s %4dkg" and calls the four-scale gauge fn_1_136E04. */
#if VERSION == VERSION_PAL
extern void fn_1_4CF3C(f32 x, const char *format, ...);
extern void fn_1_136E04(f32 arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, FontVertexCallback arg8);
#define TOOLKIT_B_PRINT(text, width) fn_1_4CF3C((width), (text))
#define TOOLKIT_B_NAME_X 446.0f
#define TOOLKIT_B_LABEL_X 390.0f
#define TOOLKIT_B_LABEL_SCALE 0.40625f
#define TOOLKIT_B_LABEL(row) fn_1_4CF3C(54.0f, fn_3_2B750((row), mode == 5 ? 0 : mode))
#define TOOLKIT_B_WEIGHT(level) \
    fn_1_4AE0C("%s %4dkg\n", fn_3_2B750(TOOLKIT_B_MSG(0x20), mode), (level)); \
    fn_1_136E04(100.0f, 13.0f, 118.0f, alpha, (level), 300, 381, 2, color)
#else
#define TOOLKIT_B_PRINT(text, width) fn_1_4AE0C(text)
#define TOOLKIT_B_NAME_X 441.0f
#define TOOLKIT_B_LABEL_X 395.0f
#define TOOLKIT_B_LABEL_SCALE 0.48749998f
#define TOOLKIT_B_LABEL(row) fn_1_4AE0C(fn_3_2B750((row), 0))
#define TOOLKIT_B_WEIGHT(level) \
    fn_1_4AE0C("Weight %4dkg\n", (level)); \
    fn_1_136714(100.0f, 13.0f, alpha, (level), 300, 381, 2, color)
#endif

void fn_3_1C278(s16 id, s16 a, s16 b, s16 c, FontVertexCallback color, f32 alpha) {
    char text[0x40];
    FontDrawPacket packet;
    FontDrawPacket icon;
    char desc[0xB8];
    fn_3_1C278_Fn3_1C278_Entry *table;
    s16 mode;
    s16 count;
    s32 col;
    s32 row;

    if (a == -1 || b == -1 || c == -1) {
        fn_3_1C8D0(id, color, alpha);
        return;
    }

    mode = lbl_3_bss_F0.language;
#if VERSION != VERSION_JPN
    if (lbl_3_bss_F0.language == 5)
#endif
    {
        fn_1_49410();
        fn_1_495FC();
        fn_1_495B0(0x80000000);
        fn_1_4965C(2);
        fn_1_495C8(1);
        fn_1_4955C(0.45833334f, 0.45833334f);
        fn_1_496FC(284.0f, 329.0f);
        fn_1_4954C(100.0f);
        if (color != NULL) {
            fn_1_49738(color);
        }
        fn_1_495A0(alpha);
        fn_1_4AE0C("%s\n", fn_1_14FEAC(a, b, c, text, mode));
    }

#if VERSION != VERSION_JPN
    fn_1_49410();
#endif
    fn_1_495C8(9);
    fn_1_494DC(0x23);
    fn_1_4962C();
    fn_1_4955C(0.9166667f, 0.9166667f);
    fn_1_496FC(284.0f, 360.0f);
    fn_1_4954C(100.0f);
    if (color != NULL) {
        fn_1_49738(color);
    }
    fn_1_495A0(alpha);
    fn_1_4AE0C("%s\n", fn_1_14FEAC(a, b, c, text, 0));

    fn_1_49410();
    fn_1_495FC();
    fn_1_495B0(0x80000000);
    fn_1_4965C(2);
    fn_1_4954C(100.0f);
    fn_1_4955C(0.5416667f, 0.5416667f);
    {
        FontColor color0 = {0xFF, 0xF2, 0x00, 0xFF};
        fn_1_49514(&color0);
    }
    if (color != NULL) {
        fn_1_49738(color);
    }
    fn_1_495A0(alpha);

    fn_1_496FC(TOOLKIT_B_NAME_X, 332.0f);
    table = (fn_3_1C278_Fn3_1C278_Entry *)((u8 *)&lbl_3_bss_6D8C0 + 8);
    fn_1_4AE0C("%s\n", fn_1_14EE00(table[a].name, text, mode));
    fn_1_496FC(TOOLKIT_B_NAME_X, 345.0f);
    fn_1_4AE0C("%s\n", fn_1_14EE00(table[c].name, text, mode));
    fn_1_496FC(TOOLKIT_B_NAME_X, 358.0f);
    fn_1_4AE0C("%s\n", fn_1_14EE00(table[b].name, text, mode));

    count = fn_1_14EF40(a, b, c);
    fn_1_14F6F8(a, b, c, desc);

    fn_1_49410();
    fn_1_495FC();
    fn_1_495B0(0x80000000);
    fn_1_4965C(2);
    fn_1_4954C(100.0f);
    fn_1_4955C(TOOLKIT_B_LABEL_SCALE, 0.5416667f);
    if (color != NULL) {
        fn_1_49738(color);
    }
    fn_1_495A0(alpha);
    fn_1_496FC(TOOLKIT_B_LABEL_X, 331.0f);
    TOOLKIT_B_LABEL(0x1A);
    fn_1_496FC(TOOLKIT_B_LABEL_X, 345.0f);
    TOOLKIT_B_LABEL(0x1D);
    fn_1_496FC(TOOLKIT_B_LABEL_X, 359.0f);
    TOOLKIT_B_LABEL(0x1B);

    packet = lbl_1_rodata_26F8;
    packet.image = 0x8903;
    packet.x = 320.0f;
    packet.y = 362.0f;
    packet.z = 200.0f;
    packet.flags = 10;
    if (color != NULL) {
        packet.vertex_callback = color;
        packet.flags |= 0x04000000;
    }
    packet.alpha = alpha;
    fn_1_4F734(&packet);

    fn_1_49410();
    fn_1_495FC();
    fn_1_495B0(0x80000000);
    fn_1_4965C(2);
    fn_1_496FC(323.0f, 381.0f);
    fn_1_4954C(100.0f);
    fn_1_4955C(0.5416667f, 0.5416667f);
    if (color != NULL) {
        fn_1_49738(color);
    }
    fn_1_495A0(alpha);
    TOOLKIT_B_WEIGHT(count);

    icon = lbl_1_rodata_26F8;
    icon.image = 0x890F;
    row = id / 6;
    col = id % 6;
    icon.x = 0.007843138f + col / 6.0f;
    icon.y = 0.007843138f + row / 7.0f;
    icon.scale_x *= 0.14901961f;
    icon.scale_y *= 0.12941177f;
    fn_1_51914(&icon);

    packet = lbl_1_rodata_26F8;
    packet.image = 0xA000;
    packet.flags = 10;
    fn_1_51564(0, 0, 0x78, 0x78, 6, 7);
    fn_1_5158C(&packet, packet.image, col, row);
    packet.x = 132.0f;
    packet.y = 362.0f;
    packet.z = 150.0f;
    packet.scale_x *= 0.8f;
    packet.scale_y *= 0.8f;
    fn_1_51990(&packet);
    if (color != NULL) {
        packet.vertex_callback = color;
        packet.flags |= 0x04000000;
    }
    packet.alpha = alpha;
    fn_1_4F734(&packet);

    {
        FontColor color1 = {0xFF, 0xFF, 0x00, 0x00};
        fn_1_13EF64(0x1FB, 0x16A, 100, desc, 0x8906, &color1, color, 0.3f * alpha);
    }
}

/* Sprite packet as used here: the word at 0x50 carries the colour pointer. */

/* 16-byte records of lbl_3_bss_6D8C0, viewed from their field at +8. */

#define SWAP_KIND(v) \
    switch (v) { \
    case 0: kind = 1; break; \
    case 1: kind = 1; break; \
    case 2: kind = 3; break; \
    case 3: kind = 5; break; \
    case 4: kind = 7; break; \
    case 5: kind = 9; break; \
    }

#define BAR(IMG, X, Y, Z, FLAGS) \
    packet = lbl_1_rodata_26F8; \
    packet.image = IMG; \
    packet.x = X; \
    packet.y = Y; \
    packet.z = Z; \
    packet.flags = FLAGS; \
    if (color != NULL) { \
        packet.vertex_callback = color; \
        packet.flags |= 0x04000000; \
    } \
    packet.alpha = alpha; \
    fn_1_4F734(&packet);

void fn_3_1C8D0(s16 id, FontVertexCallback color, f32 alpha) {
    char desc[0xB4];
    FontDrawPacket packet;
    FontDrawPacket icon;
    char text[0x40];
    s16 mode;
    s16 level;
    s16 kind;
    s32 idx;
    s32 col;
    s32 row;

    mode = lbl_3_bss_F0.language;
    if (id == -1) {
#if VERSION != VERSION_JPN
        if (lbl_3_bss_F0.language == 5)
#endif
        {
            fn_1_49410();
            fn_1_495FC();
            fn_1_495B0(0x80000000);
            fn_1_4965C(2);
            fn_1_495C8(1);
            fn_1_4955C(0.45833334f, 0.45833334f);
            fn_1_496FC(320.0f, 380.0f);
            fn_1_4954C(100.0f);
            if (color != NULL) {
                fn_1_49738(color);
            }
            fn_1_495A0(alpha);
            fn_1_4AE0C(fn_3_2B750(0xF, mode));
        }
        BAR(0x891F, 320.0f, 362.0f, 200.0f, 0xF)
        BAR(0x891F, 320.0f, 362.0f, 200.0f, 0x8000D)
        BAR(0x891F, 320.0f, 362.0f, 200.0f, 0x100007)
        BAR(0x891F, 320.0f, 362.0f, 200.0f, 0x180005)
        BAR(0x890A, 320.0f, 334.0f, 100.0f, 6)
    } else {
        u32 images[41] = {
            0x4A00, 0x5400, 0x3800, 0x3E00, 0x3700, 0x5500, 0x3000, 0x3500,
            0x3A00, 0x4000, 0x4400, 0x5000, 0x3300, 0x2E00, 0x3100, 0x4F00,
            0x3900, 0x3D00, 0x4C00, 0x3F00, 0x4800, 0x5200, 0x4500, 0x5300,
            0x3C00, 0x5600, 0x4300, 0x4200, 0x3200, 0x2F00, 0x3400, 0x3600,
            0x4D00, 0x4600, 0x4100, 0x5100, 0x4E00, 0x4700, 0x3B00, 0x4B00,
            0x4900,
        };

#if VERSION != VERSION_JPN
        if (lbl_3_bss_F0.language == 5)
#endif
        {
            fn_1_49410();
            fn_1_495FC();
            fn_1_495B0(0x80000000);
            fn_1_4965C(2);
            fn_1_495C8(1);
            fn_1_4955C(0.45833334f, 0.45833334f);
            fn_1_496FC(284.0f, 329.0f);
            fn_1_4954C(100.0f);
            if (color != NULL) {
                fn_1_49738(color);
            }
            fn_1_495A0(alpha);
            fn_1_4AE0C("%s\n", fn_1_7F49C(id, mode, text));
        }

        packet = lbl_1_rodata_26F8;
        idx = id;
        packet.image = images[idx];
        packet.x = 284.0f;
        packet.y = 360.0f;
        packet.z = 100.0f;
        packet.flags = 10;
        if (color != NULL) {
            packet.flags |= 0x04000000;
            packet.vertex_callback = fn_3_240A4;
        }
        packet.alpha = alpha;
        fn_1_4F734(&packet);

        fn_80008BA8(desc, &lbl_1_data_28060.entries[idx], 0xB4);
        level = lbl_1_data_28060.entries[idx].unk_4;

        fn_1_49410();
        fn_1_495FC();
        fn_1_495B0(0x80000000);
        fn_1_4965C(2);
        fn_1_4954C(100.0f);
        fn_1_4955C(0.5416667f, 0.5416667f);
        {
            FontColor color0 = {0xFF, 0xF2, 0x00, 0xFF};
            fn_1_49514(&color0);
        }
        if (color != NULL) {
            fn_1_49738(color);
        }
        fn_1_495A0(alpha);

        SWAP_KIND(lbl_1_data_416B8[idx][0])
        fn_1_496FC(TOOLKIT_B_NAME_X, 331.0f);
        fn_1_4AE0C("%s\n", fn_1_14EE00(kind, text, mode));
        SWAP_KIND(lbl_1_data_416B8[idx][1])
        fn_1_496FC(TOOLKIT_B_NAME_X, 345.0f);
        fn_1_4AE0C("%s\n", fn_1_14EE00(kind, text, mode));
        SWAP_KIND(lbl_1_data_416B8[idx][2])
        fn_1_496FC(TOOLKIT_B_NAME_X, 359.0f);
        fn_1_4AE0C("%s\n", fn_1_14EE00(kind, text, mode));

        fn_1_49410();
        fn_1_495FC();
        fn_1_495B0(0x80000000);
        fn_1_4965C(2);
        fn_1_4954C(100.0f);
        fn_1_4955C(0.40625f, 0.5416667f);
        if (color != NULL) {
            fn_1_49738(color);
        }
        fn_1_495A0(alpha);
        fn_1_496FC(TOOLKIT_B_LABEL_X, 331.0f);
        TOOLKIT_B_LABEL(0x1A);
        fn_1_496FC(TOOLKIT_B_LABEL_X, 345.0f);
        TOOLKIT_B_LABEL(0x1D);
        fn_1_496FC(TOOLKIT_B_LABEL_X, 359.0f);
        TOOLKIT_B_LABEL(0x1B);

        BAR(0x8903, 320.0f, 362.0f, 200.0f, 10)

        fn_1_49410();
        fn_1_495FC();
        fn_1_495B0(0x80000000);
        fn_1_4965C(2);
        fn_1_496FC(323.0f, 381.0f);
        fn_1_4954C(100.0f);
        fn_1_4955C(0.5416667f, 0.5416667f);
        if (color != NULL) {
            fn_1_49738(color);
        }
        fn_1_495A0(alpha);
        TOOLKIT_B_WEIGHT(level);

        icon = lbl_1_rodata_26F8;
        icon.image = 0x890F;
        col = id % 6;
        row = id / 6;
        icon.x = 0.007843138f + col / 6.0f;
        icon.y = 0.007843138f + row / 7.0f;
        icon.scale_x *= 0.14901961f;
        icon.scale_y *= 0.12941177f;
        fn_1_51914(&icon);

        packet = lbl_1_rodata_26F8;
        packet.image = 0xA000;
        packet.flags = 10;
        fn_1_51564(0, 0, 0x78, 0x78, 6, 7);
        fn_1_5158C(&packet, packet.image, col, row);
        packet.x = 132.0f;
        packet.y = 362.0f;
        packet.z = 150.0f;
        packet.scale_x *= 0.8f;
        packet.scale_y *= 0.8f;
        fn_1_51990(&packet);
        if (color != NULL) {
            packet.vertex_callback = color;
            packet.flags |= 0x04000000;
        }
        packet.alpha = alpha;
        fn_1_4F734(&packet);

        {
            FontColor color1 = {0xFF, 0xFF, 0x00, 0x00};
            fn_1_13EF64(0x1FB, 0x16A, 100, desc, 0x8906, &color1, color, 0.3f * alpha);
        }
    }
}

#undef SWAP_KIND
#undef BAR

#define SETUP_SPRITE(id, xv, yv, zv)                                          \
    do {                                                                      \
        sprite = lbl_1_rodata_26F8;                                           \
        sprite.image = id;                                                   \
        sprite.x = xv;                                                      \
        sprite.y = yv;                                                      \
        sprite.z = zv;                                                      \
        sprite.flags = 10;                                                    \
        if (!fn_1_A5DC4()) {                                                  \
            sprite.vertex_callback = fn_3_2406C;                                         \
            sprite.flags |= 0x04000000;                                       \
        }                                                                     \
    } while (0)

#define TOOLKIT_B_PULSE() \
    lbl_8006D188(16384.0f + 65536.0f * (lbl_801A66A8 % 60) / 60.0f)
#define SET_COLOR()                                                           \
    do {                                                                      \
        sprite.color.r = 40.0f + 40.0f * TOOLKIT_B_PULSE();                   \
        sprite.color.g = 80.0f + 80.0f * TOOLKIT_B_PULSE();                   \
        sprite.color.b = 80.0f + 80.0f * TOOLKIT_B_PULSE();                   \
    } while (0)

/* Colours of the unlit slot markers drawn by fn_3_1D338. */
static const GXColor toolkit_b_dim_color0 = {0, 0, 0, 0};
static const GXColor toolkit_b_dim_color1 = {0, 0, 0, 0};
static const GXColor toolkit_b_dim_color2 = {0, 0, 0, 0};
static const GXColor toolkit_b_dim_color3 = {0, 0, 0, 0};
static const GXColor toolkit_b_dim_color4 = {0, 0, 0, 0};
static const GXColor toolkit_b_dim_color5 = {0, 0, 0, 0};

#define CLAMP(x, lo, hi) ((x) < (lo) ? (lo) : ((x) > (hi) ? (hi) : (x)))

void fn_3_1D338(s16 kind) {
    FontDrawPacket sprite;
    u32 v29;
    f32 f31;
    f32 f30;
    f32 f29;
    f32 lab_t0;

    v29 = 640;
    f31 = fn_1_A5DB0() / 480.0f;
    f30 = 640.0f;
    f29 = 62.0f;
    if (fn_1_A5DC4()) {
        s32 w = 640;
        w *= 1.3411765098571777f; v29 = w; f30 *= 1.3411765098571777f;
    }
    if ((lbl_3_bss_F0.status & 0x80000000) &&
        (lbl_3_bss_F0.status & 0x20000000)) {
        if (lbl_3_bss_F0.timer < 8.0f) {
            f29 = 8.0f;
            f30 = CLAMP((s16)v29 * (f32)lbl_3_bss_F0.timer / 8.0f, 8.0f, (s16)v29);
        } else if (lbl_3_bss_F0.timer < 16) {
            f29 = CLAMP(62.0f * (lbl_3_bss_F0.timer - 8.0f) / 8.0f, 8.0f, 62.0f);
            f30 = (s16)v29;
        } else {
            f29 = 62.0f;
            f30 = (s16)v29;
        }
    } else if ((lbl_3_bss_F0.status & 0x80000000) &&
               (lbl_3_bss_F0.status & 0x10000000)) {
        if (lbl_3_bss_F0.timer < 8.0f) {
            f29 = CLAMP(62.0f * (1.0f - lbl_3_bss_F0.timer / 8.0f), 8.0f, 62.0f);
            f30 = (s16)v29;
        } else if (lbl_3_bss_F0.timer < 16) {
            f29 = 8.0f;
            f30 = CLAMP((s16)v29 * (1.0f - (lbl_3_bss_F0.timer - 8.0f) / 8.0f), 8.0f, (s16)v29);
        } else {
            f30 = 8.0f;
            f29 = 8.0f;
        }
    }
    (*(fn_3_1D338_V_lbl_3_bss_A2460 *)&lbl_3_bss_A2460).unk0 = (320.0f - (f30 / 2.0f));
    (*(fn_3_1D338_V_lbl_3_bss_A2460 *)&lbl_3_bss_A2460).unk4 = f30;
    (*(fn_3_1D338_V_lbl_3_bss_A2460 *)&lbl_3_bss_A2460).unk2 = ((215.0f - (f29 / 2.0f)) * f31);
    (*(fn_3_1D338_V_lbl_3_bss_A2460 *)&lbl_3_bss_A2460).unk6 = (f29 * f31);

    sprite = lbl_1_rodata_26F8;
    sprite.image = 0x8929;
    sprite.x = 320.0f;
    sprite.y = 215.0f;
    sprite.z = 100.0f;
    sprite.flags = 10;
    fn_1_50164(&sprite, f30, f29, 3.0f, 3.0f);

    if (fn_1_A5DC4()) {
        if (lbl_3_bss_F0.status & 0x80000000) {
            if (lbl_3_bss_F0.status & 0x20000000) {
                return;
            }
            if (lbl_3_bss_F0.status & 0x10000000) {
                return;
            }
        }
    } else if (f30 != (s16)v29) {
        return;
    }

    switch (kind) {
    case 0:
        SETUP_SPRITE(0x8920, 180.0f, 215.0f, 90.0f);
        fn_1_50164(&sprite, 240.0f, 44.0f, 8.0f, 8.0f);

        SETUP_SPRITE(0x8913, 180.0f, 215.0f, 89.9f);
        sprite.alpha = 0.5f;
        if (lbl_3_bss_F0.choice[lbl_3_bss_F0.unk_C] == 0) {
            SET_COLOR();
        } else {
            sprite.color = toolkit_b_dim_color0;
        }
        fn_1_50164(&sprite, 240.0f, 44.0f, 7.0f, 7.0f);

        SETUP_SPRITE(0x8920, 460.0f, 215.0f, 90.0f);
        fn_1_50164(&sprite, 240.0f, 44.0f, 8.0f, 8.0f);

        SETUP_SPRITE(0x8913, 460.0f, 215.0f, 89.9f);
        sprite.alpha = 0.5f;
        if (lbl_3_bss_F0.choice[lbl_3_bss_F0.unk_C] == 1) {
            SET_COLOR();
        } else {
            sprite.color = toolkit_b_dim_color1;
        }
        fn_1_50164(&sprite, 240.0f, 44.0f, 7.0f, 7.0f);

        fn_1_49410();
        fn_1_495C8(9);
        fn_1_4955C(0.6666666865348816f, 0.6666666865348816f);
#if VERSION == VERSION_JPN
        switch (lbl_3_bss_F0.language) {
        case 5:
            break;
        case 0:
        default:
            fn_1_49590(0.5f);
            fn_1_4955C(0.46666666865348816f, 0.6666666865348816f);
            break;
        }
        fn_1_496FC(180.0f, 215.0f);
        fn_1_4954C(80.0f);
        fn_1_4955C(0.6078431606292725f, 0.6078431606292725f);
#else
        switch (lbl_3_bss_F0.language) {
        case 5:
            fn_1_4955C(0.6078431606292725f, 0.6078431606292725f);
            break;
        case 0:
        default:
            fn_1_4966C(-3.0f, 0.0f);
            lab_t0 = 0.5f;
            fn_1_49590(lab_t0);
            fn_1_4955C(0.6196078658103943f, 0.5058823823928833f);
            break;
        }
        fn_1_496FC(180.0f, 215.0f);
        fn_1_4954C(80.0f);
#endif
        if (!fn_1_A5DC4()) {
            fn_1_49738(fn_3_240DC);
        } else {
            fn_1_49738(fn_1_5233C);
        }
        fn_1_4AE0C(fn_3_2B750(16, lbl_3_bss_F0.language));
        fn_1_496FC(460.0f, 215.0f);
        fn_1_4954C(80.0f);
        if (!fn_1_A5DC4()) {
            fn_1_49738(fn_3_240DC);
        } else {
            fn_1_49738(fn_1_5233C);
        }
        fn_1_4AE0C(fn_3_2B750(17, lbl_3_bss_F0.language));
        break;
    case 1:
    case 2:
        SETUP_SPRITE(0x8920, 100.0f, 216.0f, 90.0f);
        if (kind == 2) {
            sprite.alpha = 0.20000000298023224f;
        }
        fn_1_50164(&sprite, 140.0f, 44.0f, 8.0f, 8.0f);

        SETUP_SPRITE(0x8913, 100.0f, 216.0f, 89.9f);
        sprite.alpha = 0.5f;
        if (kind == 2) {
            sprite.alpha = 0.20000000298023224f;
        }
        if (lbl_3_bss_F0.choice[lbl_3_bss_F0.unk_C] == 0) {
            SET_COLOR();
        } else {
            sprite.color = toolkit_b_dim_color2;
        }
        fn_1_50164(&sprite, 140.0f, 44.0f, 7.0f, 7.0f);

        SETUP_SPRITE(0x8920, 250.0f, 216.0f, 90.0f);
        if (kind == 2) {
            sprite.alpha = 0.20000000298023224f;
        }
        fn_1_50164(&sprite, 140.0f, 44.0f, 8.0f, 8.0f);

        SETUP_SPRITE(0x8913, 250.0f, 216.0f, 89.9f);
        sprite.alpha = 0.5f;
        if (kind == 2) {
            sprite.alpha = 0.20000000298023224f;
        }
        if (lbl_3_bss_F0.choice[lbl_3_bss_F0.unk_C] == 1) {
            SET_COLOR();
        } else {
            sprite.color = toolkit_b_dim_color3;
        }
        fn_1_50164(&sprite, 140.0f, 44.0f, 7.0f, 7.0f);

        SETUP_SPRITE(0x8920, 400.0f, 216.0f, 90.0f);
        fn_1_50164(&sprite, 140.0f, 44.0f, 8.0f, 8.0f);

        SETUP_SPRITE(0x8913, 400.0f, 216.0f, 89.9f);
        sprite.alpha = 0.5f;
        if (lbl_3_bss_F0.choice[lbl_3_bss_F0.unk_C] == 2) {
            SET_COLOR();
        } else {
            sprite.color = toolkit_b_dim_color4;
        }
        fn_1_50164(&sprite, 140.0f, 44.0f, 7.0f, 7.0f);

        SETUP_SPRITE(0x8920, 550.0f, 216.0f, 90.0f);
        fn_1_50164(&sprite, 140.0f, 44.0f, 8.0f, 8.0f);

        SETUP_SPRITE(0x8913, 550.0f, 216.0f, 89.9f);
        sprite.alpha = 0.5f;
        if (lbl_3_bss_F0.choice[lbl_3_bss_F0.unk_C] == 3) {
            SET_COLOR();
        } else {
            sprite.color = toolkit_b_dim_color5;
        }
        fn_1_50164(&sprite, 140.0f, 44.0f, 7.0f, 7.0f);

        fn_1_49410();
        fn_1_495C8(9);
        fn_1_4955C(0.6666666865348816f, 0.6666666865348816f);
        switch (lbl_3_bss_F0.language) {
        case 5:
            break;
#if VERSION == VERSION_PAL
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
#else
        case 0:
        default:
#endif
            fn_1_49590(0.5f);
            fn_1_4955C(0.46666666865348816f, 0.6666666865348816f);
            break;
        }
        fn_1_496FC(100.0f, 216.0f);
        fn_1_4954C(80.0f);
        if (!fn_1_A5DC4()) {
            fn_1_49738(fn_3_240DC);
        } else {
            fn_1_49738(fn_1_5233C);
        }
        if (kind == 2) {
            fn_1_495A0(0.20000000298023224f);
        }
        TOOLKIT_B_PRINT(fn_3_2B750(11, lbl_3_bss_F0.language), 133.0f);
        if (!fn_1_A5DC4()) {
            fn_1_49738(fn_3_240DC);
        } else {
            fn_1_49738(fn_1_5233C);
        }
        fn_1_496FC(250.0f, 216.0f);
        fn_1_4954C(80.0f);
        if (kind == 2) {
            fn_1_495A0(0.20000000298023224f);
        }
        TOOLKIT_B_PRINT(fn_3_2B750(12, lbl_3_bss_F0.language), 133.0f);
        if (!fn_1_A5DC4()) {
            fn_1_49738(fn_3_240DC);
        } else {
            fn_1_49738(fn_1_5233C);
        }
        fn_1_496FC(400.0f, 216.0f);
        fn_1_4954C(80.0f);
        fn_1_495A0(1.0f);
        TOOLKIT_B_PRINT(fn_3_2B750(13, lbl_3_bss_F0.language), 133.0f);
        if (!fn_1_A5DC4()) {
            fn_1_49738(fn_3_240DC);
        } else {
            fn_1_49738(fn_1_5233C);
        }
        fn_1_496FC(550.0f, 216.0f);
        fn_1_4954C(80.0f);
        fn_1_495A0(1.0f);
        TOOLKIT_B_PRINT(fn_3_2B750(14, lbl_3_bss_F0.language), 133.0f);
    }
}

#undef SETUP_SPRITE
#undef SET_COLOR


s32 fn_3_1EC2C(void) {
    CustomizeItem *item;

    item = &lbl_3_bss_7E6F0[lbl_3_bss_20.index];
    fn_80008BEC(&lbl_3_bss_A2468.eye, 0, 12);
    fn_80008BEC(&lbl_3_bss_A2468.target, 0, 12);
    fn_80008BA8(&lbl_3_bss_A2468.eye, &(Vec3){0.0f, 10.0f, -5.0f}, 12);
    fn_80008BA8(&lbl_3_bss_A2468.target, &(Vec3){0.0f, 0.0f, 0.0f}, 12);
    fn_8006F038(&lbl_3_bss_A2468.eye, &lbl_3_bss_A2468.target, 0);
    lbl_8006DCDC();
    toolkit_b_turn_light();

    lbl_8006DCA4();
    lbl_8006E0B4(0.0f, -0.5f, 0.0f);
    mathutil_mtxA_rotate_x(0x2000);
    mathutil_mtxA_rotate_y(182.04445f * (360 - lbl_801A66A0 % 360));
    fn_3_1F81C();

    lbl_8006DCA4();
    mathutil_mtxA_rotate_x(0x2000);
    mathutil_mtxA_rotate_y(182.04445f * (lbl_801A66A0 % 360));
    fn_1_55FF0(lbl_3_bss_18 / 10.0f);
    {
        void *booster = NULL;
        void *cockpit = NULL;
        Vec3 origin = {0.0f, 0.0f, 0.0f};

        switch (item->kind) {
        case 0:
            fn_1_14DE80(lbl_3_bss_6DE20[fn_1_14F118(item->id, item->kind)], &booster, &cockpit, lbl_3_bss_20848, 1.0f);
            break;
        case 1:
            fn_1_14E054(lbl_3_bss_6DE20[fn_1_14F118(item->id, item->kind)], &origin, lbl_3_bss_20848, 1.0f);
            break;
        case 2:
            fn_1_14E198(lbl_3_bss_6DE20[fn_1_14F118(item->id, item->kind)], &origin, lbl_3_bss_20848, 1.0f);
            break;
        }
    }
    return 0;
}

s32 fn_3_1EFE4(void) {
    CustomizeCourse *item;
    CustomizeShape *shape;
    CustomizeEntry *machine;
    s16 id;

    item = &lbl_3_bss_7E084[lbl_3_bss_20.index];
    fn_80008BEC(&lbl_3_bss_A2468.eye, 0, 12);
    fn_80008BEC(&lbl_3_bss_A2468.target, 0, 12);
    fn_80008BA8(&lbl_3_bss_A2468.eye, &(Vec3){0.0f, 10.0f, -5.0f}, 12);
    fn_80008BA8(&lbl_3_bss_A2468.target, &(Vec3){0.0f, 0.0f, 0.0f}, 12);
    fn_8006F038(&lbl_3_bss_A2468.eye, &lbl_3_bss_A2468.target, 0);
    lbl_8006DCDC();
    toolkit_b_turn_light();

    lbl_8006DCA4();
    lbl_8006E0B4(0.0f, -0.5f, 0.0f);
    mathutil_mtxA_rotate_x(0x2000);
    mathutil_mtxA_rotate_y(182.04445f * (360 - lbl_801A66A0 % 360));
    fn_3_1F81C();

    if (lbl_3_bss_7E23C > 0) {
        switch (item->kind) {
        case 0:
            shape = lbl_1_bss_38460.file->entries[4].shape;
            fn_1_56018(1);
            lbl_8006D784(lbl_801A6D00->unk_60);
            lbl_801A6D00->unk_60[0][3] = (60.0f - lbl_801A66A0 % 120) / 60.0f;
            fn_1_560F0(0, lbl_801A6D00->unk_60);
            fn_1_56018(1);
            lbl_8006D784(lbl_801A6D00->unk_60);
            lbl_801A6D00->unk_60[1][3] = (3.75f - (lbl_801A66A0 % 60) / 8) / 3.5f;
            fn_1_560F0(1, lbl_801A6D00->unk_60);
            fn_1_56018(1);
            lbl_8006D784(lbl_801A6D00->unk_60);
            lbl_801A6D00->unk_60[0][3] = (60.0f - lbl_801A66A0 % 120) / 60.0f;
            fn_1_560F0(2, lbl_801A6D00->unk_60);
            fn_1_56018(1);
            lbl_8006D784(lbl_801A6D00->unk_60);
            lbl_801A6D00->unk_60[0][3] = -((60.0f - lbl_801A66A0 % 120) / 60.0f);
            fn_1_560F0(3, lbl_801A6D00->unk_60);

            lbl_8006DCA4();
            mathutil_mtxA_rotate_x(0x2000);
            mathutil_mtxA_rotate_y(182.04445f * (lbl_801A66A0 % 360));
            lbl_8006E14C(0.5f);
            lbl_8006E0B4(0.0f, 0.2f * lbl_8006D188(182.04445f * (lbl_801A66A0 * 4 % 360)), 0.0f);
            fn_80072558();
            fn_1_55210(shape);
            break;
        case 1:
            lbl_8006DCA4();
            mathutil_mtxA_rotate_x(0x2000);
            fn_1_7B558(1, 1, 210, 17, 208, 208, 1.0f);
            break;
        case 2:
            lbl_8006DCA4();
            mathutil_mtxA_rotate_x(0x2000);
            mathutil_mtxA_rotate_y(182.04445f * (lbl_801A66A0 % 360));
            fn_80072558();
            id = fn_1_F22E4(item->unk_8);
            machine = &lbl_3_bss_20854[id];
            if (id < 0 || id > 40) {
                machine = NULL;
            }
            if (machine == NULL) {
                return 0;
            }
            fn_1_870BC(machine, 1, machine, 0, 4, 0.5f);
            break;
        case 3:
            lbl_8006DCA4();
            mathutil_mtxA_rotate_x(0x2000);
            mathutil_mtxA_rotate_y(0x8000);
            lbl_8006E14C(1.0f + 0.05f * lbl_8006D188(182.04445f * (lbl_801A66A0 * 4 % 360)));
            lbl_8006E14C(0.5f);
            lbl_8006E0B4(0.0f, 0.2f * lbl_8006D188(182.04445f * (lbl_801A66A0 * 4 % 360)), 0.0f);
            fn_80072558();
            fn_1_55210(lbl_1_bss_38460.file->entries[2].shape);

            lbl_8006DCA4();
            mathutil_mtxA_rotate_x(0x2000);
            mathutil_mtxA_rotate_y(182.04445f * (lbl_801A66A0 * 3 % 360));
            lbl_8006E14C(0.5f);
            fn_80072558();
            fn_1_553C4(lbl_1_bss_38460.file->entries[3].shape, (void *)1);
            break;
        }
    }
    return 0;
}

/* The stand under the machine: its textures with flag 0x20000 slide along x. */
void fn_3_1F81C(void) {
    s16 i;
    CustomizeShape *shape;
    CustomizeTexture *texture;

    shape = lbl_1_bss_38460.file->entries[0].shape;
    texture = shape->textures;
    for (i = 0; i < shape->texture_count; i++, texture++) {
        if (texture->flags & 0x20000) {
            fn_1_56018(1);
            lbl_8006D784(lbl_801A6D00->unk_60);
            lbl_801A6D00->unk_60[0][3] = 1.0f - lbl_8006D188((s32)(182.04445f * (lbl_801A66A0 % 180)) + 0x4000);
            fn_1_560F0(0, lbl_801A6D00->unk_60);
        }
    }
    fn_80072558();
    fn_1_55210(shape);
}

static inline f32 uint_float(u32 x, f64 bias) {
 union { f64 d; struct { u32 hi,lo; } w; } v;
 v.w.hi=0x43300000;
 v.w.lo=x;
 return (v.d-bias);
}

/* Whether the button that shows every part at full strength is held.
   REVIEW NOTE: inferred helper. AX's debug build (GFZJ8P Rev C, fzD.customize.rel 0x90026710) moves the result of
   this test through a second register, and GX's registers need the same. */
static inline s32 toolkit_b_show_all(s16 controller) {
    return (((lbl_1_bss_9F8[controller].held.buttons >> 10) & 1) && lbl_3_bss_7EC04 == 0) ? 1 : 0;
}

/* The three chosen parts: the category being picked blinks, the other two are faint unless all are shown. */
s32 fn_3_1F958(void) {
    s16 i;
    s16 index;
    s16 controller;
    s32 saved;
    s32 show_all;
    f32 blink;
    f32 alpha;
    void *cockpit;
    void *booster;
    f32 mtx[3][4];

    index = lbl_3_bss_F0.index;
    controller = lbl_3_bss_F0.controller;
    fn_80008BEC(&lbl_3_bss_A2468.eye, 0, 12);
    fn_80008BEC(&lbl_3_bss_A2468.target, 0, 12);
    fn_80008BA8(&lbl_3_bss_A2468.eye, &(Vec3){0.0f, 10.0f, -5.0f}, 12);
    fn_80008BA8(&lbl_3_bss_A2468.target, &(Vec3){0.0f, 0.0f, 0.0f}, 12);
    fn_8006F038(&lbl_3_bss_A2468.eye, &lbl_3_bss_A2468.target, 0);
    lbl_8006DCDC();
    toolkit_b_turn_light();

    lbl_8006DCA4();
    lbl_8006E0B4(0.0f, -0.5f, 0.0f);
    mathutil_mtxA_rotate_x(0x2000);
    mathutil_mtxA_rotate_y(182.04445f * (360 - lbl_801A66A0 % 360));
    fn_3_1F81C();

    lbl_8006DCA4();
    mathutil_mtxA_rotate_x(0x2000);
    mathutil_mtxA_rotate_y(182.04445f * (lbl_801A66A0 % 360));
    lbl_8006DB74(mtx);
    for (i = 0; i < 25; i++) {
        if (lbl_3_bss_20.variants[0] == i) {
            saved = 0;
            blink = lbl_3_bss_18 / 10.0f;
            show_all = toolkit_b_show_all(controller);
            cockpit = NULL;
            booster = NULL;
            if ((lbl_3_bss_140[index].flags & 0x80000000) | (lbl_3_bss_140[index].flags & 0x40000000)) {
                saved = 1;
            }

            fn_1_151BDC(NULL);
            if (saved == 1 && lbl_3_bss_20.parts[0].id == lbl_3_bss_140[index].parts[0].id) {
                fn_1_151BDC(&lbl_3_bss_140[index]);
            }
            if (lbl_3_bss_20.category == 0) {
                alpha = blink;
            } else if (show_all) {
                alpha = 1.0f;
            } else {
                alpha = 0.25f;
            }
            fn_1_14DEA4(lbl_3_bss_6DE20[lbl_3_bss_20.variants[0]], &cockpit, &booster, lbl_3_bss_20848, alpha);
            lbl_8006DAEC();

            fn_1_151BDC(NULL);
            if (saved == 1 && lbl_3_bss_20.parts[1].id == lbl_3_bss_140[index].parts[1].id) {
                fn_1_151BDC(&lbl_3_bss_140[index]);
            }
            if (lbl_3_bss_20.category == 1) {
                alpha = blink;
            } else if (show_all) {
                alpha = 1.0f;
            } else {
                alpha = 0.25f;
            }
            fn_1_14E078(lbl_3_bss_6DE20[lbl_3_bss_20.variants[1]], cockpit, lbl_3_bss_20848, alpha);
            lbl_8006DB30();

            fn_1_151BDC(NULL);
            if (saved == 1 && lbl_3_bss_20.parts[2].id == lbl_3_bss_140[index].parts[2].id) {
                fn_1_151BDC(&lbl_3_bss_140[index]);
            }
            if (lbl_3_bss_20.category == 2) {
                alpha = blink;
            } else if (show_all) {
                alpha = 1.0f;
            } else {
                alpha = 0.25f;
            }
            fn_1_14E1BC(lbl_3_bss_6DE20[lbl_3_bss_20.variants[2]], booster, lbl_3_bss_20848, alpha);
        }
    }
    if (lbl_3_bss_20.category < 3) {
        lbl_8006DBAC(mtx);
        fn_80072558();
        fn_1_FCFA4(&lbl_3_bss_2C7C0[index]);
    }
    return 0;
}

s32 fn_3_1FF7C(void) {
    s16 index;

    index = lbl_3_bss_F0.index;
    fn_80008BEC(&lbl_3_bss_A2468.eye, 0, 12);
    fn_80008BEC(&lbl_3_bss_A2468.target, 0, 12);
    fn_80008BA8(&lbl_3_bss_A2468.eye, &(Vec3){0.0f, 10.0f, -5.0f}, 12);
    fn_80008BA8(&lbl_3_bss_A2468.target, &(Vec3){0.0f, 0.0f, 0.0f}, 12);
    fn_8006F038(&lbl_3_bss_A2468.eye, &lbl_3_bss_A2468.target, 0);
    lbl_8006DCDC();
    toolkit_b_turn_light();

    lbl_8006DCA4();
    lbl_8006E0B4(0.0f, -0.5f, 0.0f);
    mathutil_mtxA_rotate_x(0x2000);
    mathutil_mtxA_rotate_y(182.04445f * (360 - lbl_801A66A0 % 360));
    fn_3_1F81C();

    lbl_8006DCA4();
    mathutil_mtxA_rotate_x(0x2000);
    mathutil_mtxA_rotate_y(182.04445f * (lbl_801A66A0 % 360));
    lbl_8006DB74(lbl_801A6D00->unk_60);
    fn_1_151BDC(&lbl_3_bss_140[index]);
    fn_1_14E2DC(lbl_3_bss_21960[index], lbl_3_bss_20848, 1.0f);
    lbl_8006DBAC(lbl_801A6D00->unk_60);
    fn_80072558();
    fn_1_FCFA4(&lbl_3_bss_2C7C0[lbl_3_bss_F0.index]);
    return 0;
}

/* The machine select grid. F-Zero AX's debug build (GFZJ8P Rev C, fzD.customize.rel 0x90026F74) keeps the two
   cell sizes in locals and centres each axis by half a cell times the cell count minus one; GX's constants
   are the folded products. */
s32 fn_3_20374(Vec3 *origin) {
    Vec3 base = *origin;
    f32 width = 3.517647f;
    f32 depth = 3.517647f;
    f32 mtx[3][4];
    Vec3 pos;
    CustomizeEntry *machine;
    s16 row;
    s16 col;
    s16 id;
    s32 dim;

    fn_80008BEC(&lbl_3_bss_A2468.eye, 0, 12);
    fn_80008BEC(&lbl_3_bss_A2468.target, 0, 12);
    lbl_3_bss_A2468.target.y = base.y;
    fn_8006F038(&lbl_3_bss_A2468.eye, &lbl_3_bss_A2468.target, 0);
    lbl_8006DCDC();
    toolkit_b_turn_light();

    for (row = 0; row < 7; row++) {
        for (col = 0; col < 7; col++) {
            id = lbl_3_bss_2C584[row][col].id;
            dim = 0;
            if (id == -1 || (lbl_3_bss_2C584[row][col].flags & 0x40000000) ||
                (lbl_3_bss_2C584[row][col].flags & 0x80000000)) {
                continue;
            }
            if (lbl_3_bss_2C584[row][col].flags & 0x08000000) {
                dim = 1;
            }
            fn_80008BA8(&pos, &base, 12);
            pos.x += col * width - 6.0f * (0.5f * width);
            pos.z += row * depth - 5.0f * (0.5f * depth);
            lbl_8006D7DC(&pos);
            mathutil_mtxA_rotate_x(182.04445f * (315.0f - 2.0f * pos.z));
            if (lbl_3_data_C4 == id && dim != 1) {
                mathutil_mtxA_rotate_y(182.04445f * (lbl_801A66A0 % 360));
                lbl_8006E14C(1.3f);
            } else {
                mathutil_mtxA_rotate_y(0x6000);
            }
            lbl_8006E14C(0.6f);
            lbl_8006DB74(mtx);
            lbl_8006DFE8(mtx);
            fn_80072558();
            machine = &lbl_3_bss_20854[id];
            if (machine == NULL) {
                return 0;
            }
            if (dim == 1) {
                fn_1_5621C(0.627451f, 0.627451f, 0.627451f, 0.7529412f);
            }
            fn_1_870BC(machine, 1, machine, 0, 4, 1.0f);
            fn_1_5621C(1.0f, 1.0f, 1.0f, 1.0f);
        }
    }
    return 0;
}

/* The same grid for the garage, rows 3.6 apart, only the visible rows (AX fzD.customize.rel 0x900273A0). */
s32 fn_3_20748(Vec3 *origin) {
    Vec3 base = *origin;
    f32 width = 3.517647f;
    f32 depth = 3.6f;
    f32 mtx[3][4];
    Vec3 pos;
    CustomizeEntry *machine;
    s16 first;
    s16 last;
    s16 row;
    s16 col;
    s16 id;

    fn_80008BEC(&lbl_3_bss_A2468.eye, 0, 12);
    fn_80008BEC(&lbl_3_bss_A2468.target, 0, 12);
    lbl_3_bss_A2468.target.y = base.y;
    fn_8006F038(&lbl_3_bss_A2468.eye, &lbl_3_bss_A2468.target, 0);
    lbl_8006DCDC();
    toolkit_b_turn_light();

    for (row = 0; row < 7; row++) {
        for (col = 0; col < 7; col++) {
            id = lbl_3_bss_2C584[row][col].id;
            if (id == -1 || (lbl_3_bss_2C584[row][col].flags & 0x40000000) ||
                (lbl_3_bss_2C584[row][col].flags & 0x80000000)) {
                continue;
            }
            fn_3_7A08(&first, &last, 3);
            if ((lbl_3_bss_F0.status & 0x80000000) && (lbl_3_bss_F0.status & 0x00800000)) {
                if (row < first - 1 || row > last + 1) {
                    continue;
                }
            } else {
                if (row < first || row > last) {
                    continue;
                }
            }
            fn_80008BA8(&pos, &base, 12);
            pos.x += col * width - 6.0f * (0.5f * width);
            pos.z += row * depth - 5.0f * (0.5f * depth);
            lbl_8006D7DC(&pos);
            mathutil_mtxA_rotate_x(182.04445f * (315.0f - 2.0f * pos.z));
            if (lbl_3_data_C4 == id) {
                mathutil_mtxA_rotate_y(182.04445f * (lbl_801A66A0 % 360));
                lbl_8006E14C(1.3f);
            } else {
                mathutil_mtxA_rotate_y(0x6000);
            }
            lbl_8006E14C(0.6f);
            lbl_8006DB74(mtx);
            lbl_8006DFE8(mtx);
            fn_80072558();
            machine = &lbl_3_bss_20854[id];
            if (machine == NULL) {
                return 0;
            }
            fn_1_870BC(machine, 1, machine, 0, 4, 1.0f);
        }
    }
    return 0;
}

/* Unknown retail object: .rodata 0xA1C..0xA3F holds three camera vectors that no code in this TU reads. */
const f32 lbl_3_rodata_A1C = 0.0f;
const f32 lbl_3_rodata_A20 = 10.0f;
const f32 lbl_3_rodata_A24 = -5.0f;
const f32 lbl_3_rodata_A28 = 0.0f;
const f32 lbl_3_rodata_A2C = 0.0f;
const f32 lbl_3_rodata_A30 = 0.0f;
const f32 lbl_3_rodata_A34 = 0.0f;
const f32 lbl_3_rodata_A38 = 0.0f;
const f32 lbl_3_rodata_A3C = 0.0f;

s32 fn_3_20B3C(s16 *selected) {
    s16 order[4] = {0, 3, 2, 1};
    s16 base[4] = {0, 1, 2, 3};
    f32 mtx[3][4];
    s16 i;
    Vec3 pos;
    CustomizePlayer *player;
    CustomizeEntry *machine;
    f32 radius;
    f32 sine;
    s16 angle;
    s16 start;
    u8 kind;

    fn_80008BEC(&lbl_3_bss_A2468.eye, 0, 12);
    fn_80008BEC(&lbl_3_bss_A2468.target, 0, 12);
    fn_80008BA8(&lbl_3_bss_A2468.eye, &(Vec3){0.0f, 5.0f, -15.0f}, 12);
    fn_80008BA8(&lbl_3_bss_A2468.target, &(Vec3){0.0f, 0.0f, 0.0f}, 12);
    fn_8006F038(&lbl_3_bss_A2468.eye, &lbl_3_bss_A2468.target, 0);
    lbl_8006DCDC();
    toolkit_b_turn_light();

    radius = 5.2117648f;
    for (i = 0; i < 4; i++) {
        if ((lbl_3_bss_F0.status & 0x80000000) && (lbl_3_bss_F0.status & 0x40000000)) {
            start = lbl_3_bss_F0.timer;
        } else {
            start = base[*selected] * 90;
        }
        pos.y = 0.0f;
        angle = start + order[i] * 90;
        angle %= 360;
        sine = 182.04445f * angle;
        pos.x = -radius * lbl_8006D188(sine);
        pos.z = -radius * lbl_8006D188((s32)sine + 0x4000);
        lbl_8006DCA4();
        pos.y -= 0.5f;
        lbl_8006E0A4(&pos);
        mathutil_mtxA_rotate_y(182.04445f * (360 - lbl_801A66A0 % 360));
        fn_3_1F81C();

        lbl_8006DCA4();
        lbl_8006E0A4(&pos);
        player = &lbl_3_bss_140[i];
        if (!(player->flags & 0x80000000)) {
            mathutil_mtxA_rotate_y(0x82D8);
            lbl_8006E14C(1.0f + 0.05f * lbl_8006D188(182.04445f * (lbl_801A66A0 * 4 % 360)));
            lbl_8006E14C(0.5f);
            lbl_8006E0B4(0.0f, 0.2f * lbl_8006D188(182.04445f * (lbl_801A66A0 * 4 % 360)), 0.0f);
            fn_80072558();
            fn_1_55210(lbl_1_bss_38460.file->entries[1].shape);
        } else if (player->flags & 0x40000000) {
            fn_1_151BDC(player);
            mathutil_mtxA_rotate_y(182.04445f * (lbl_801A66A0 % 360));
            lbl_8006DB74(mtx);
            fn_1_55FF0(lbl_3_bss_18 / 10.0f);
            fn_1_14E2DC(lbl_3_bss_21960[i], lbl_3_bss_20848, 1.0f);
            kind = player->unk_7;
            if (kind != 0 && kind <= 4) {
                machine = lbl_3_bss_2C7C0[i].entry;
                if (machine != NULL && machine->unk_3A4 != NULL) {
                    machine->unk_3A0 = lbl_3_bss_21960[i];
                    machine->flags |= 0x04000000;
                    lbl_8006DBAC(mtx);
                    fn_1_FCFA4(&lbl_3_bss_2C7C0[i]);
                    machine->flags &= ~0x04000000;
                    machine->unk_3A0 = NULL;
                }
            }
        } else {
            mathutil_mtxA_rotate_y(182.04445f * (lbl_801A66A0 % 360));
            fn_1_870BC(&lbl_3_bss_20860[i], 1, &lbl_3_bss_20860[i], 0, 4, 1.0f);
            kind = player->unk_7;
            if (kind != 0 && kind <= 4) {
                machine = lbl_3_bss_2C7C0[i].entry;
                if (machine != NULL && machine->unk_3A4 != NULL) {
                    fn_1_FCFA4(&lbl_3_bss_2C7C0[i]);
                }
            }
        }
    }
    return 0;
}

#define DRAW() fn_1_4F734(&loc_60)

#define RESET() (loc_60 = lbl_1_rodata_26F8)

#define CALLBACK() (loc_60.vertex_callback = fn_3_2406C)

#define STATE() fn_1_49410(); fn_1_495B0(0x80000000); fn_1_4965C(2); fn_1_4955C(0.5f,0.5f)

#define TEXTSTATE() fn_1_4954C(10.0f); fn_1_49738(fn_3_240DC); fn_1_49748(1.0f)

/* Unknown retail object: .rodata 0xA6C..0xA8F holds three camera vectors that no code in this TU reads. */
const f32 lbl_3_rodata_A6C = 0.0f;
const f32 lbl_3_rodata_A70 = 0.0f;
const f32 lbl_3_rodata_A74 = -0.21176471f;
const f32 lbl_3_rodata_A78 = 0.0f;
const f32 lbl_3_rodata_A7C = 0.0f;
const f32 lbl_3_rodata_A80 = 0.0f;
const f32 lbl_3_rodata_A84 = 0.0f;
const f32 lbl_3_rodata_A88 = 0.0f;
const f32 lbl_3_rodata_A8C = 0.0f;

void fn_3_21300(s16 arg0, s16 arg1, s16 arg2) {
    s16 v40;
    s32 v59;
    s32 v60;
    s16 number;
    s16 v0;
    s32 id;
    s16 kind;
    s16 amount;
    s16 value;
    s16 flag;
    f32 v5;
    u16 t0;
    f32 v38;
    s32 v42;
    s32 v41;
    s32 v53;
    s32 v54;
    s32 v55;
    s32 v56;
    s32 v57;
    s32 v58;
    FontDrawPacket loc_60;
    char loc_20[64];
    union { u32 packed; FontColor rgba; } loc_1C;
    union { u32 packed; FontColor rgba; } loc_18;
    union { u32 packed; FontColor rgba; } loc_14;
    union { u32 packed; FontColor rgba; } loc_10;
    union { u32 packed; FontColor rgba; } loc_C;
    s16 loc_A;
    s16 loc_8;
    s16 tens;
    s16 units;
    f32 rowY;
    f32 pulse;
    s32 clamped;
    s32 xpos0;
    s32 xpos1;
    s32 xpos2;
    s32 xpos3;
    s32 xpos4;
    s32 xpos5;
    s32 xpos6;
    s32 xpos7;
    s32 xpos8;
    s16 flag2;
    CustomizeState *p_lbl_3_bss_F0;

    p_lbl_3_bss_F0 = &lbl_3_bss_F0;
    v0 = p_lbl_3_bss_F0->language;
    
    t0 = fn_1_A5DB0();
    v5 = t0 / 480.0f;
    lbl_3_bss_A2460.unk_0 = 30;
    lbl_3_bss_A2460.unk_2 = (266.0f * v5);
    lbl_3_bss_A2460.unk_4 = 640;
    lbl_3_bss_A2460.unk_6 = (120.0f * v5);
    fn_3_7A08(&loc_A, &loc_8, 6);
    RESET();
    loc_60.image = 0xA321;
    loc_60.x = arg0;
    loc_60.y = arg1;
    loc_60.z = arg2;
    loc_60.flags = 10;
    fn_1_50190(&loc_60, 547.0f, 173.0f, 7.0f, 7.0f, 23.0f, 7.0f);
    if (loc_A > 0) {
        RESET();
        loc_60.image = 0xA317;
        loc_60.x = 223.0f;
        loc_60.y = 257.0f;
        loc_60.z = 10.0f;
        loc_60.flags = 10;
        loc_60.color = (GXColor){0x00, 0xFF, 0xFF, 0x00};
        if ((lbl_3_bss_F0.status & 0x80000000) && (lbl_3_bss_F0.status & 0x08000000)) {
            s16 dir = lbl_3_bss_F0.duration;
            if (dir < 0) {
                pulse = lbl_8006D188(182.04444885253906f * (180.0f * ((f32)lbl_3_bss_F0.timer / dir)));
                loc_60.scale_x *= 1.0f + 0.5f * pulse;
                loc_60.scale_y *= 1.0f + 0.5f * pulse;
                loc_60.alpha = 1.0f - 0.5f * pulse;
            }
        }
        DRAW();
    }
    if (loc_8 < lbl_3_bss_7EBA0 - 1) {
        RESET();
        loc_60.image = 0xA317;
        loc_60.x = 223.0f;
        loc_60.y = 395.0f;
        loc_60.z = 10.0f;
        loc_60.flags = 0x10000A;
        loc_60.color = (GXColor){0x00, 0xFF, 0xFF, 0x00};
        if ((lbl_3_bss_F0.status & 0x80000000) && (lbl_3_bss_F0.status & 0x08000000)) {
            s16 dir = lbl_3_bss_F0.duration;
            if (dir > 0) {
                pulse = lbl_8006D188(182.04444885253906f * (180.0f * ((f32)lbl_3_bss_F0.timer / dir)));
                loc_60.scale_x *= 1.0f + 0.5f * pulse;
                loc_60.scale_y *= 1.0f + 0.5f * pulse;
                loc_60.alpha = 1.0f - 0.5f * pulse;
            }
        }
        DRAW();
    }
    v38 = 20.0f * (f32)lbl_3_bss_20.scroll;
    STATE();
#define v40 arg0
#define v41 arg1
#define v42 (v41 - 82)
    fn_1_496FC((v40 - 137), v42);
    fn_1_4954C(10.0f);
    fn_1_49748(1.0f);
    loc_1C.rgba = (FontColor){0x00, 0xFF, 0x00, 0x00};
    fn_1_49514(&loc_1C.rgba);
    fn_1_4AE0C(fn_3_2B750(22, v0));
    STATE();
#if VERSION == VERSION_PAL
    fn_1_496FC((v40 + 30), v42);
#else
    fn_1_496FC((v40 + 41), v42);
#endif
    fn_1_4954C(10.0f);
    fn_1_49748(1.0f);
    loc_18.rgba = (FontColor){0x00, 0xFF, 0x00, 0x00};
    fn_1_49514(&loc_18.rgba);
    fn_1_4AE0C(fn_3_2B750(TOOLKIT_B_MSG(32), v0));
    STATE();
#if VERSION == VERSION_JPN
    fn_1_496FC((v40 + 98), v42);
#else
    switch (lbl_3_bss_F0.language) {
#if VERSION == VERSION_PAL
    case 5:
        fn_1_496FC((v40 + 98), v42);
        break;
    case 0:
        fn_1_496FC((v40 + 92), v42);
        break;
    default:
        fn_1_496FC((v40 + 87), v42);
        break;
#else
    default:
    case 5:
        fn_1_496FC((v40 + 98), v42);
        break;
    case 0:
        fn_1_496FC((v40 + 92), v42);
        break;
#endif
    }
#endif
    fn_1_4954C(10.0f);
    fn_1_49748(1.0f);
    loc_14.rgba = (FontColor){0x00, 0xFF, 0x00, 0x00};
    fn_1_49514(&loc_14.rgba);
#if VERSION == VERSION_PAL
    {
        struct fn_3_21300_Entry *entry = (struct fn_3_21300_Entry *)&lbl_3_bss_7E6F0;
        entry += lbl_3_bss_20.index;
        switch (entry->unk_2) {
        case 0: fn_1_4CF3C(111.0f, "%s(%s)", fn_3_2B750(TOOLKIT_B_MSG(33), v0), fn_3_2B750(26, v0 == 5 ? 0 : v0)); break;
        case 1: fn_1_4CF3C(111.0f, "%s(%s)", fn_3_2B750(TOOLKIT_B_MSG(33), v0), fn_3_2B750(28, v0 == 5 ? 0 : v0)); break;
        case 2: fn_1_4CF3C(111.0f, "%s(%s)", fn_3_2B750(TOOLKIT_B_MSG(33), v0), fn_3_2B750(TOOLKIT_B_MSG_BOOSTER, v0 == 5 ? 0 : v0)); break;
        }
    }
#else
    fn_1_4AE0C("%s", fn_3_2B750(TOOLKIT_B_MSG(33), v0));
    {
        struct fn_3_21300_Entry *entry = (struct fn_3_21300_Entry *)&lbl_3_bss_7E6F0;
        entry += lbl_3_bss_20.index;
        switch (entry->unk_2) {
        case 0: fn_1_4AE0C("(%s)", fn_3_2B750(26, 0)); break;
        case 1: fn_1_4AE0C("(%s)", fn_3_2B750(28, 0)); break;
        case 2: fn_1_4AE0C("(%s)", fn_3_2B750(TOOLKIT_B_MSG_BOOSTER, 0)); break;
        }
    }
#endif
    STATE();
#if VERSION == VERSION_JPN
    fn_1_496FC((v40 + 207), v42);
#else
    switch (p_lbl_3_bss_F0->language) {
    default:
    case 5:
        fn_1_496FC((v40 + 207), v42);
        break;
    case 0:
        fn_1_496FC((v40 + 227), v42);
        break;
    }
#endif
    fn_1_4954C(10.0f);
    fn_1_49748(1.0f);
    loc_10.rgba = (FontColor){0x00, 0xFF, 0x00, 0x00};
    fn_1_49514(&loc_10.rgba);
    fn_1_4AE0C(fn_3_2B750(TOOLKIT_B_MSG(34), v0));
    xpos0 = v40 - 271;
    xpos1 = v40 - 269;
    xpos2 = v40 - 153;
    v53 = v41 - 51;
    v54 = v41 - 45;
    xpos3 = v40 + 19;
    v55 = v41 - 40;
    v56 = v41 - 47;
    xpos4 = v40 + 105;
    v57 = v41 - 39;
    v58 = v41 - 48;
    xpos5 = v40 + 233;
#define v59 (v40 - 202)
    xpos6 = v40 + 204;
    xpos7 = v40 + 236;
    xpos8 = v40 + 248;
    for (v60 = 0; (s16)v60 < lbl_3_bss_7EBA0; v60++) {
        number = ((struct fn_3_21300_Entry *)&lbl_3_bss_7E6F0)[v60].unk_4;
        id = ((struct fn_3_21300_Entry *)&lbl_3_bss_7E6F0)[v60].unk_0;
        kind = ((struct fn_3_21300_Entry *)&lbl_3_bss_7E6F0)[v60].unk_2;
        amount = ((struct fn_3_21300_Entry *)&lbl_3_bss_7E6F0)[v60].unk_8;
        value = ((struct fn_3_21300_Entry *)&lbl_3_bss_7E6F0)[v60].unk_A;
        flag = fn_1_F8158(id);
        flag2 = fn_1_F809C(id);
        if ((s16)v60 >= loc_A - 2 && (s16)v60 <= loc_8 + 2) {
            if ((s16)v60 == lbl_3_bss_20.index) {
                RESET();
                loc_60.image = 0xA31E;
                loc_60.x = xpos0;
                loc_60.y = v38 + (v53 + v60 * 20);
                loc_60.z = 12.0f;
                loc_60.scale_x *= 67.75f;
                loc_60.scale_y *= 2.5f;
                loc_60.color.r = (40.0f + (40.0f * lbl_8006D188(16384.0f + ((65536.0f * (lbl_801A66A8 % 60)) / 60.0f))));
                loc_60.color.g = (80.0f + (80.0f * lbl_8006D188(16384.0f + ((65536.0f * (lbl_801A66A8 % 60)) / 60.0f))));
                loc_60.color.b = (80.0f + (80.0f * lbl_8006D188(16384.0f + ((65536.0f * (lbl_801A66A8 % 60)) / 60.0f))));
                loc_60.alpha = 0.35f + (0.15f * lbl_8006D188(16384.0f + ((65536.0f * (lbl_801A66A8 % 60)) / 60.0f)));
                DRAW();
            }
            if (flag != 0) {
                RESET();
                loc_60.image = 0xA30B;
                loc_60.x = xpos1;
                loc_60.y = v38 + (v54 + v60 * 20);
                loc_60.z = 10.0f;
                loc_60.flags = 0x04000000;
                CALLBACK();
                DRAW();
            }
            fn_1_49410();
            fn_1_495B0(0x80000000);
            fn_1_4965C(2);
            fn_1_495C8(9);
            fn_1_4955C(0.5f, 0.5f);
            fn_1_496FC(v59, rowY = v38 + (v55 + v60 * 20));
            TEXTSTATE();
            RESET();
            switch (kind) {
            case 0:
                loc_60.image = 0xA316;
                fn_1_4AE0C(fn_3_2B750(26, v0));
                break;
            case 1:
                loc_60.image = 0xA314;
                fn_1_4AE0C(fn_3_2B750(28, v0));
                break;
            case 2:
                loc_60.image = 0xA313;
                fn_1_4AE0C(fn_3_2B750(TOOLKIT_B_MSG_BOOSTER, v0));
                break;
            }
            loc_60.x = v59;
            loc_60.y = rowY;
            loc_60.z = 11.0f;
            loc_60.flags = 0x0400000A;
            CALLBACK();
            fn_1_50164(&loc_60, 80.0f, 16.0f, 6.0f, 6.0f);
            STATE();
            fn_1_496FC(xpos2, rowY = v38 + (v56 + v60 * 20));
            TEXTSTATE();
            fn_1_4AE0C("%s", ((fn_3_21300_F_fn_1_14EA74)fn_1_14EA74)(id, loc_20, v0));
            STATE();
            fn_1_496FC(xpos3, rowY);
            TEXTSTATE();
            {
                const char *format = "%4dkg";
                fn_1_4AE0C(format, number);
            }
            STATE();
            fn_1_496FC(xpos4, rowY);
            TEXTSTATE();
            loc_C.rgba = (FontColor){0xFF, 0xFF, 0x00, 0x00};
            fn_1_49514(&loc_C.rgba);
            fn_1_4AE0C("%s", fn_1_14EE00(amount, loc_20, v0));
            if (flag2 != 0) {
                RESET();
                loc_60.image = 0xA30F;
                loc_60.x = xpos5;
                loc_60.y = v38 + (v57 + v60 * 20);
                loc_60.z = 10.0f;
                loc_60.flags = 0x0400000A;
                CALLBACK();
                DRAW();
            } else {
                RESET();
                loc_60.image = 0xA302;
                loc_60.x = xpos6;
                rowY = v38 + (v58 + v60 * 20);
                loc_60.y = rowY;
                loc_60.z = 10.0f;
                loc_60.flags = 0x04000000;
                CALLBACK();
                loc_60.scale_y = 0.8f;
                loc_60.scale_x = 0.8f;
                DRAW();
                clamped = value < 0 ? 0 : (value > 99 ? 99 : value);
                value = clamped;
                tens = ((value / 10) % 10);
                RESET();
                loc_60.image = 0xA31F;
                loc_60.x = xpos7;
                loc_60.y = rowY;
                loc_60.z = 10.0f;
                loc_60.flags = 0x04000000;
                CALLBACK();
                fn_1_51564(0, 0, 12, 16, 10, 9);
                fn_1_5158C(&loc_60, loc_60.image, (tens % 10), (tens / 10));
                DRAW();
                RESET();
                loc_60.image = 0xA31F;
                loc_60.x = xpos8;
                loc_60.y = rowY;
                loc_60.z = 10.0f;
                loc_60.flags = 0x04000000;
                CALLBACK();
                fn_1_51564(0, 0, 12, 16, 10, 9);
                units = (value % 10);
                fn_1_5158C(&loc_60, loc_60.image, (units % 10), (units / 10));
                DRAW();
            }
        }
    }
}

#undef DRAW
#undef RESET
#undef CALLBACK
#undef STATE
#undef TEXTSTATE
#undef v40
#undef v41
#undef v42
#undef v59

#define RESET_PACKET() (loc_54 = lbl_1_rodata_26F8)

void fn_3_225F8(s16 arg0, s16 arg1, s16 arg2) {
    u8 *p_lbl_3_bss_7E084;
    f32 v1; f32 v2; f32 v3; f32 v4; f32 v5;
    s32 v6; f64 v7; u32 v8;
    f32 v9; f32 v10; f32 v11;
    u32 v12; u32 v13; s16 v14; f64 v15;
    f32 v16; f32 v17; f32 v18; f32 v19; f32 v20; f32 v21; f32 v22; f32 v23;
    u32 v24; u32 v25; s16 v26; f64 v27;
    f32 v28; f32 v29; f32 v30; f32 v31; f32 v32; f32 v33; f32 v34; f32 v35;
    f64 v36; f32 v37; f32 v38; f32 v39;
    s16 v40; s16 v41;
    s32 v42; s32 v43; f64 v44; f32 v45; s32 v46; f64 v47;
    s32 v48; s32 v49; s32 v50; s32 v51; s32 v52; s32 v53; s32 v54;
    s32 v55; s16 v0; u32 v56; u32 v57; u32 v58; u32 v59; u32 v60; u8 *v61;
    FontDrawPacket loc_54;
    char loc_14[64];
    union { u32 packed; FontColor rgba; } loc_10;
    union { u32 packed; FontColor rgba; } loc_C;
    s16 loc_A;
    s16 loc_8;
    u16 t0;
    f32 t3;
    f32 t5;
    const char *t15;
    const char *t25;
    s16 id;
    s16 category;
    s16 count;
    s16 available;
    s16 owned;
    f32 textY;
    s16 number;
    s16 digit;
    s16 digit2;
    s32 xHighlight;
    s32 xAvailable;
    s32 xOwned;
    s32 xTens;
    s32 xOnes;

    v0 = lbl_3_bss_F0.language;
    t0 = fn_1_A5DB0();
    v1 = (u32)(t0 & 0xFFFF);
    v2 = 480.0f;
    v3 = 100.0f;
    v4 = 286.0f;
    v5 = (v1 / v2);
    lbl_3_bss_A2460.unk_0 = 30;
    lbl_3_bss_A2460.unk_4 = 640;
    lbl_3_bss_A2460.unk_2 = v4 * v5;
    lbl_3_bss_A2460.unk_6 = v3 * v5;
    fn_3_7A08(&loc_A, &loc_8, 5);
    RESET_PACKET();
    v7 = 4503601774854144.0;
    v8 = (0x10000 - 23775);
    v9 = 7.0f;
    v11 = arg1;
    v10 = arg0;
    loc_54.image = v8;
    loc_54.x = v10;
    loc_54.y = v11;
    loc_54.z = arg2;
    loc_54.flags = 10;
    fn_1_50190(&loc_54, 547.0f, 153.0f, v9, v9, 23.0f, v9);
    if (loc_A > 0) {
        RESET_PACKET();
        v13 = (0x10000 - 23785);
        loc_54.image = v13;
        loc_54.x = 223.0f;
        loc_54.y = 277.0f;
        loc_54.z = 10.0f;
        loc_54.flags = 10;
        loc_54.color = (GXColor){0x00, 0xFF, 0xFF, 0x00};
        v12 = lbl_3_bss_F0.status;
        if ((v12 & ~0x7FFFFFFF) != 0 && (v12 & 0x8000000) != 0) {
            v14 = lbl_3_bss_F0.duration;
            if (v14 < 0) {
                v15 = 4503601774854144.0;
                v16 = 180.0f;
                v17 = lbl_3_bss_F0.timer;
                v18 = 182.04444885253906f;
                t3 = lbl_8006D188(v18 * (v16 * (v17 / v14)));
                v19 = 1.0f;
                v22 = loc_54.scale_x * (v21 = (v19 + (0.5f * t3)));
                v23 = (loc_54.scale_y * v21);
                loc_54.alpha = (v19 - (0.5f * t3));
                loc_54.scale_x = v22;
                loc_54.scale_y = v23;
            }
        }
        fn_1_4F734(&loc_54);
    }
    if (loc_8 < (lbl_3_bss_7E23C - 1)) {
        RESET_PACKET();
        v25 = (0x10000 - 23785);
        loc_54.image = v25;
        loc_54.x = 223.0f;
        loc_54.y = 395.0f;
        loc_54.z = 10.0f;
        loc_54.flags = (0x100000 + 10);
        loc_54.color = (GXColor){0x00, 0xFF, 0xFF, 0x00};
        v24 = lbl_3_bss_F0.status;
        if ((v24 & ~0x7FFFFFFF) != 0 && (v24 & 0x8000000) != 0) {
            v26 = lbl_3_bss_F0.duration;
            if (v26 > 0) {
                v27 = 4503601774854144.0;
                v28 = 180.0f;
                v29 = lbl_3_bss_F0.timer;
                v30 = 182.04444885253906f;
                t5 = lbl_8006D188(v30 * (v28 * (v29 / v26)));
                v31 = 1.0f;
                v34 = loc_54.scale_x * (v33 = (v31 + (0.5f * t5)));
                v35 = (loc_54.scale_y * v33);
                loc_54.alpha = (v31 - (0.5f * t5));
                loc_54.scale_x = v34;
                loc_54.scale_y = v35;
            }
        }
        fn_1_4F734(&loc_54);
    }
    v36 = 4503601774854144.0;
    v37 = 20.0f;
    v38 = (v37 * (s32)*(s16 *)((u8 *)&lbl_3_bss_20 + 0xC4));
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_4965C(2);
    v39 = 0.5f;
    fn_1_4955C(v39, v39);
    v40 = arg0;
    v41 = arg1;
    v42 = (v40 - 153);
    v43 = (v41 - 72);
    v44 = 4503601774854144.0;
    fn_1_496FC(v42, v43);
    fn_1_4954C(10.0f);
    fn_1_49748(1.0f);
    loc_10.rgba = (FontColor){0x00, 0xFF, 0x00, 0x00};
    fn_1_49514(&loc_10.rgba);
    t15 = fn_3_2B750(21, v0);
    fn_1_4AE0C(t15);
    fn_1_49410();
    fn_1_495B0(0x80000000);
    fn_1_4965C(2);
    v45 = 0.5f;
    fn_1_4955C(v45, v45);
    v46 = (v40 + 204);
    v47 = 4503601774854144.0;
    fn_1_496FC(v46, v43);
    fn_1_4954C(10.0f);
    fn_1_49748(1.0f);
    loc_C.rgba = (FontColor){0x00, 0xFF, 0x00, 0x00};
    fn_1_49514(&loc_C.rgba);
    t25 = fn_3_2B750(TOOLKIT_B_MSG(34), v0);
    fn_1_4AE0C(t25);
    v61 = (u8 *)&lbl_3_bss_20;
    v48 = (v41 - 40);
    p_lbl_3_bss_7E084 = (u8 *)&lbl_3_bss_7E084;
    xHighlight = v40 - 271;
    v49 = (v41 - 35);
    v50 = (v41 - 30);
    xAvailable = v40 - 269;
    v51 = (v41 - 37);
    v52 = (v41 - 29);
    xOwned = v40 + 233;
    v53 = (v41 - 38);
    v54 = (v40 - 202);
    xTens = v40 + 236;
    xOnes = v40 + 248;
#define xHighlight (v40 - 271)
#define xAvailable (v40 - 269)
#define xOwned (v40 + 233)
#define xTens (v40 + 236)
#define xOnes (v40 + 248)
    v55 = 0;
    for (; (s16)v55 < lbl_3_bss_7E23C; v55++) {
        id = *(s16 *)(p_lbl_3_bss_7E084 + v55 * 10);
        category = *(s16 *)(p_lbl_3_bss_7E084 + v55 * 10 + 2);
        count = *(s16 *)(p_lbl_3_bss_7E084 + v55 * 10 + 4);
        available = fn_1_F965C(id);
        owned = fn_1_F9028(id);
        if ((s16)v55 >= loc_A - 2 && (s16)v55 <= loc_8 + 2) {
            if ((s16)v55 == *(s16 *)(v61 + 0xC2)) {
                RESET_PACKET();
                loc_54.image = 0xA31E;
                loc_54.x = xHighlight;
                loc_54.y = v38 + (v48 + v55 * 20);
                loc_54.z = 12.0f;
                loc_54.scale_x *= 67.75f;
                loc_54.scale_y *= 2.5f;
                t3 = lbl_8006D188(16384.0f + (65536.0f * (lbl_801A66A8 % 60)) / 60.0f);
                v56 = lbl_801A66A8 % 60;
                loc_54.color.r = 40.0f + (40.0f * t3);
                t3 = lbl_8006D188(16384.0f + (65536.0f * v56) / 60.0f);
                v56 = lbl_801A66A8 % 60;
                loc_54.color.g = 80.0f + (80.0f * t3);
                t3 = lbl_8006D188(16384.0f + (65536.0f * v56) / 60.0f);
                v56 = lbl_801A66A8 % 60;
                loc_54.color.b = 80.0f + (80.0f * t3);
                loc_54.alpha = 0.35f + (0.15f * lbl_8006D188(16384.0f + (65536.0f * v56) / 60.0f));
                loc_54.alpha = 0.5f;
                fn_1_4F734(&loc_54);
            }
            if (available) {
                RESET_PACKET();
                loc_54.image = 0xA30B;
                loc_54.x = xAvailable;
                loc_54.y = v38 + (v49 + v55 * 20);
                loc_54.z = 10.0f;
                loc_54.flags = 0x04000000;
                loc_54.vertex_callback = fn_3_2406C;
                fn_1_4F734(&loc_54);
            }
            fn_1_49410();
            fn_1_495B0(0x80000000);
            fn_1_4965C(2);
            fn_1_495C8(9);
            fn_1_4955C(0.5f, 0.5f);
            fn_1_496FC((s32)v54, textY = v38 + (v50 + v55 * 20));
            fn_1_4954C(10.0f);
            fn_1_49738(fn_3_240DC);
            fn_1_49748(1.0f);
            RESET_PACKET();
            switch (category) {
                case 0: loc_54.image = 0xA315; break;
                case 1: loc_54.image = 0xA313; break;
                case 2: loc_54.image = 0xA312; break;
                case 3: loc_54.image = 0xA314; break;
            }
            TOOLKIT_B_PRINT((const char *)((fn_3_225F8_F_fn_1_F8DC4)fn_1_F8DC4)(category, v0, loc_14), 73.0f);
            loc_54.x = (s32)v54;
            loc_54.y = textY;
            loc_54.z = 11.0f;
            loc_54.flags = 0x0400000A;
            loc_54.vertex_callback = fn_3_2406C;
            fn_1_50164(&loc_54, 80.0f, 16.0f, 6.0f, 6.0f);
            fn_1_49410();
            fn_1_495B0(0x80000000);
            fn_1_4965C(2);
            fn_1_4955C(0.5f, 0.5f);
            fn_1_496FC(v42, v38 + (v51 + v55 * 20));
            fn_1_4954C(10.0f);
            fn_1_49738(fn_3_240DC);
            fn_1_49748(1.0f);
            fn_1_4AE0C(fn_1_F8E30(id, v0, loc_14));
            if (owned) {
                RESET_PACKET();
                loc_54.image = 0xA30F;
                loc_54.x = xOwned;
                loc_54.y = v38 + (v52 + v55 * 20);
                loc_54.z = 10.0f;
                loc_54.flags = 0x0400000A;
                loc_54.vertex_callback = fn_3_2406C;
                fn_1_4F734(&loc_54);
            } else {
                RESET_PACKET();
                loc_54.image = 0xA302;
                loc_54.x = v46;
                textY = v38 + (v53 + v55 * 20);
                loc_54.y = textY;
                loc_54.z = 10.0f;
                loc_54.flags = 0x04000000;
                loc_54.vertex_callback = fn_3_2406C;
                loc_54.scale_y = 0.8f;
                loc_54.scale_x = 0.8f;
                fn_1_4F734(&loc_54);
                number = count < 0 ? 0 : count > 99 ? 99 : count;
                digit = number / 10 % 10;
                RESET_PACKET();
                loc_54.image = 0xA31F;
                loc_54.y = textY;
                loc_54.x = xTens;
                loc_54.z = 10.0f;
                loc_54.flags = 0x04000000;
                loc_54.vertex_callback = fn_3_2406C;
                fn_1_51564(0, 0, 12, 16, 10, 9);
                fn_1_5158C(&loc_54, loc_54.image, (digit % 10), (digit / 10));
                fn_1_4F734(&loc_54);
                RESET_PACKET();
                loc_54.image = 0xA31F;
                loc_54.y = textY;
                loc_54.x = xOnes;
                loc_54.z = 10.0f;
                loc_54.flags = 0x04000000;
                loc_54.vertex_callback = fn_3_2406C;
                fn_1_51564(0, 0, 12, 16, 10, 9);
                digit2 = number % 10;
                fn_1_5158C(&loc_54, loc_54.image, (digit2 % 10), (digit2 / 10));
                fn_1_4F734(&loc_54);
            }
        }
    }
}

#undef RESET_PACKET
#undef xHighlight
#undef xAvailable
#undef xOwned
#undef xTens
#undef xOnes

#define F(off) ((off)==0x74 ? 6.0f : (off)==0x188 ? 1.0f : (off)==0x18c ? 0.5f : (off)==0x1d0 ? 0.0f : (off)==0x22c ? 10.0f : (off)==0x37c ? 16.0f : (off)==0x39c ? -71.0f : (off)==0x3a0 ? 172.0f : 63.0f)

void fn_3_23524(void) {
    FontDrawPacket packet;
    s16 a,b;
    f32 scale;
    f32 t;
    fn_1_133DBC((void *)1);
    lbl_3_bss_241E0.unk_38 = 0;
    lbl_3_bss_241E0.unk_58 = 0;
    lbl_3_bss_241E0.unk_0 = F(0x1d0);
    lbl_3_bss_241E0.unk_4 = F(0x39c);
    lbl_3_bss_241E0.unk_8 = lbl_3_bss_241E0.unk_20;
    lbl_3_bss_241E0.unk_C = lbl_3_bss_241E0.unk_24;
#if VERSION == VERSION_JPN
    fn_1_8D1EC(&lbl_3_bss_241E0, fn_3_1EC2C, 0);
    fn_3_2A2F8(0x228,0x19,5,15,lbl_1_bss_7F0C0.unk_48F8);
#else
    lbl_3_bss_241E0.unk_48 = fn_1_A6FE8();
    fn_1_8D1EC(&lbl_3_bss_241E0, fn_3_1EC2C, 0);
    fn_3_2A2F8(0x228,0x19,5,15,lbl_1_bss_7F0C0.unk_48F8);
#endif
#if VERSION == VERSION_JPN
    if (lbl_3_bss_7EBA0 > 6) {
        t = F(0x74)/lbl_3_bss_7EBA0;
        scale = t < F(0x1d0) ? F(0x1d0) : t > F(0x188) ? F(0x188) : t;
        fn_3_7A08(&a,&b,6);
        t = (a+b)/2.0f;
        fn_3_23724(0x252,0xe6,10,F(0x37c),F(0x3a0),
            t/(lbl_3_bss_7EBA0-F(0x188)),scale);
    }
#else
    t = F(0x74)/lbl_3_bss_7EBA0;
    scale = t < F(0x1d0) ? F(0x1d0) : t > F(0x188) ? F(0x188) : t;
    fn_3_7A08(&a,&b,6);
    t = (a+b)/2.0f;
    fn_3_23724(0x252,0xe6,10,F(0x37c),F(0x3a0),
        t/(lbl_3_bss_7EBA0-F(0x188)),scale);
#endif
    fn_3_21300(0x12f,0x13c,0xc8);
    fn_1_134AD4();
    fn_1_13ABA8(TOOLKIT_B_MODE_A);
    packet = lbl_1_rodata_26F8;
    packet.image = 0xa310;
    packet.x = F(0x3a4);
    packet.y = F(0x37c);
    packet.z = F(0x22c);
    fn_1_4F734(&packet);
}

#undef F

void fn_3_23724(s16 arg0, s16 arg1, s16 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6) {
    FontDrawPacket u;
    f32 t0;
    f32 t1;
    f32 t2;
    f32 t3;
    f32 t4;
    f32 t5;
    f32 lab_t3;
    t0 = arg4 - 4.0f;
    t1 = t0 - 24.0f;
    u = lbl_1_rodata_26F8;
    u.image = 0x8921;
    u.x = arg0;
    u.y = arg1;
    u.z = arg2;
    u.flags = 6;
    lab_t3 = 7.0f;
    fn_1_50190(&u, arg3, arg4, lab_t3, 7.0f, 23.0f, 7.0f);
    t2 = t1 * ((arg6 < 0.0f) ? 0.0f : ((arg6 > 1.0f) ? 1.0f : arg6));
    u = lbl_1_rodata_26F8;
    u.image = 0x8902;
    u.x = arg0;
    t4 = (24.0f + (t1 * ((arg5 < 0.0f) ? 0.0f : ((arg5 > 1.0f) ? 1.0f : arg5))) < ((((t2 / 2.0f))) + (24.0f)))
        ? (((t2 / 2.0f) + 24.0f))
        : ((t3 = 24.0f) + (t1 * ((arg5 < 0.0f) ? 0.0f : ((arg5 > 1.0f) ? 1.0f : arg5))) > t0 - ((t2 / 2.0f)))
        ? t0 - ((t2 / 2.0f))
        : t3 + (t1 * ((arg5 < 0.0f) ? 0.0f : ((arg5 > 1.0f) ? 1.0f : arg5)));
    t5 = (((arg1) + t4));
    u.y = t5;
    u.z = (arg2 - 1);
    u.flags = 10;
    fn_1_50164(&u, 12.0f, t2, 5.0f, 5.0f);
}


/* 3231711232u is -5.0f, 3245342720u is -15.0f (decimal so they are not read as addresses) */

void fn_3_23A1C(s16 arg0,u32 arg1,u32 arg2,s16 arg3,s32 arg4) {
 CustomizeState *p_lbl_3_bss_F0 = &lbl_3_bss_F0;
 Obj_3_bss_20 *p_lbl_3_bss_20 = (Obj_3_bss_20 *)&lbl_3_bss_20;
 s32 xBase;
 s32 x;
 s32 v3;
 s32 v4=0;
 s32 v1 = p_lbl_3_bss_F0->language;
 f32 v11 = (s16)arg2 - 0.1f;
 f32 v12 = 15.0f;
 f32 v2 = 1.0f;
 f32 v13 = 5.0f;
 s32 v7=0;
 FontDrawPacket loc_58;
 char buffer[64];
 struct fn_3_23A1C_Ids { s16 a[4]; } loc_10;
 union { u32 packed; FontColor rgba; } color1, color2;
 v3=arg3;
 while ((s16)v4 < 4) {
  loc_10 = (struct fn_3_23A1C_Ids){{0x17, 0x18, 0x19, TOOLKIT_B_MSG(0x1F)}};
  loc_58=lbl_1_rodata_26F8;
  xBase=arg0;
  x=xBase+v4*v3;
  loc_58.image=0x8904;
  loc_58.x=x;
  loc_58.y=(s16)arg1;
  loc_58.z=(s16)arg2;
  loc_58.flags=10;
  if(arg4==1 && (s16)v4==3) loc_58.alpha=0.2f;
  fn_1_50164(&loc_58, 127.0f, 40.0f, 8.0f, 8.0f);
  if(p_lbl_3_bss_20->unk_18==(s16)v4) {
   loc_58=lbl_1_rodata_26F8;
   loc_58.image=0x8913;
   loc_58.x=x;
   loc_58.y=(s16)arg1;
   loc_58.z=v11;
   loc_58.flags=10;
   loc_58.alpha=0.5f;
   if(arg4==1 && (s16)v4==3) loc_58.alpha=0.2f;
   loc_58.color.r=(40.0f+(40.0f*lbl_8006D188(16384.0f+(65536.0f*(lbl_801A66A8%60))/60.0f)));
   loc_58.color.g=(80.0f+(80.0f*lbl_8006D188(16384.0f+(65536.0f*(lbl_801A66A8%60))/60.0f)));
   loc_58.color.b=(80.0f+(80.0f*lbl_8006D188(16384.0f+(65536.0f*(lbl_801A66A8%60))/60.0f)));
   fn_1_50164(&loc_58, 127.0f, 40.0f, 7.0f, 7.0f);
  }
  fn_1_49410();
  fn_1_495C8(1);
#if VERSION == VERSION_JPN
  fn_1_4955C(0.5416666865348816f,0.5416666865348816f);
#else
  switch(p_lbl_3_bss_F0->language) {
#if VERSION == VERSION_PAL
  case 5: fn_1_4955C(0.5416666865348816f,0.5416666865348816f); break;
  case 0: case 1: case 2: case 3: case 4: default: fn_1_4955C(0.4583333432674408f,0.5416666865348816f); break;
#else
  case 5: default: fn_1_4955C(0.5416666865348816f,0.5416666865348816f); break;
  case 0: fn_1_4955C(0.4583333432674408f,0.5416666865348816f); break;
#endif
  }
#endif
  fn_1_4966C(-2.0f,0.0f);
  color1.rgba=(FontColor){0xFF, 0xFF, 0xFF, 0x00};
  fn_1_49514(&color1.rgba);
  fn_1_496FC(loc_58.x,loc_58.y-v12);
  fn_1_4954C(loc_58.z-v2);
  fn_1_49738(fn_1_5233C);
  if(arg4==1 && (s16)v4==3) fn_1_495A0(0.2f);
  switch(p_lbl_3_bss_F0->language) {
  case 0: default: fn_1_49590(0.5f); break;
  case 5: break;
  }
  TOOLKIT_B_PRINT(fn_3_2B750(loc_10.a[v4],v1), 99.0f);
  fn_1_49410();
  fn_1_495C8(1);
  fn_1_495B0(0x80000000);
  fn_1_4965C(2);
  fn_1_4955C(0.4166666567325592f,0.5f);
  color2.rgba=(FontColor){0xFF, 0xFF, 0x00, 0x00};
  fn_1_49514(&color2.rgba);
  fn_1_496FC(loc_58.x,(v13+loc_58.y)-v2);
  fn_1_4954C(loc_58.z-v2);
  fn_1_49738(fn_1_5233C);
  fn_1_49748(1.0f);
  if(arg4==1 && (s16)v4==3) fn_1_495A0(0.2f);
  switch(p_lbl_3_bss_F0->language) {
  case 0: default: fn_1_49590(0.5f); break;
  case 5: break;
  }
  if((s16)v4==3) {
   s16 id=*(s16 *)((u8 *)p_lbl_3_bss_20+0xce);
   switch(p_lbl_3_bss_F0->language) {
   case 5: fn_1_4AE0C("%s\n",lbl_1_data_21078[fn_1_12C930(id)]); break;
   default: fn_1_4AE0C("%s\n",(*(fn_3_23A1C_V_lbl_1_data_212A8 *)&lbl_1_data_212A8)[fn_1_12C930(id)]); break;
   }
  } else {
   fn_1_4AE0C("%s",((fn_3_23A1C_F_fn_1_14EA74)fn_1_14EA74)(((s16 (*)[8])&lbl_3_bss_6D8C0)[((u8 *)p_lbl_3_bss_20)[v4*8]][0],buffer,v1));
  }
  v7+=v3;
  v4++;
 }
}


void fn_3_2406C(const struct FontDrawPacket *packet, struct FontVertex *vertices) {
    (void)packet;
    (void)vertices;
    fn_80074188((*(s16 (*)[4])&lbl_3_bss_A2460)[0], (*(s16 (*)[4])&lbl_3_bss_A2460)[1],
                (*(s16 (*)[4])&lbl_3_bss_A2460)[2], (*(s16 (*)[4])&lbl_3_bss_A2460)[3]);
}


void fn_3_240A4(const struct FontDrawPacket *packet, struct FontVertex *vertices) {
    (void)packet;
    (void)vertices;
    fn_80074188((*(s16 (*)[21])&lbl_3_bss_A248C)[0], (*(s16 (*)[21])&lbl_3_bss_A248C)[1],
                (*(s16 (*)[21])&lbl_3_bss_A248C)[2], (*(s16 (*)[21])&lbl_3_bss_A248C)[3]);
}


void fn_3_240DC(const struct FontDrawPacket *packet, struct FontVertex *vertices) {
    fn_80074188((*(s16 (*)[4])&lbl_3_bss_A2460)[0],
                (*(s16 (*)[4])&lbl_3_bss_A2460)[1],
                (*(s16 (*)[4])&lbl_3_bss_A2460)[2],
                (*(s16 (*)[4])&lbl_3_bss_A2460)[3]);
    fn_1_5233C(packet, vertices);
}

static inline void fn_3_24138_print_weight(const char *format, const s32 *value) {
    union {
        s32 value;
        struct { signed int high : 16; signed int low : 16; } halves;
    } converted;
    converted.value = *value;
    fn_1_4AE0C(format, converted.halves.low);
}

void fn_3_24138(u32 arg0, u32 arg1, u32 arg2) {
    CustomizeState *p_lbl_3_bss_F0;
    s16 v0;
    f32 v5;
    s16 first, last;
    struct { char chars[64]; } text;
    FontDrawPacket packet;
    Obj_3_bss_20 *category_state;
    Obj_3_bss_20 *menu;
    Obj_3_bss_6D8C0 *entries;
    f32 scroll, row_y;
    s32 i;
    s16 item;
    s32 weight;
    s16 kind;
    f32 wave;
    p_lbl_3_bss_F0 = &lbl_3_bss_F0;
    v0 = p_lbl_3_bss_F0->language;
    v5 = fn_1_A5DB0() / 480.0f;
    lbl_3_bss_A2460.unk_0 = 38;
    lbl_3_bss_A2460.unk_2 = 161.0f * v5;
    lbl_3_bss_A2460.unk_4 = 260;
    lbl_3_bss_A2460.unk_6 = 127.0f * v5;
    packet = lbl_1_rodata_26F8;
    packet.image = 0x8921;
    packet.x = (s16)arg0;
    packet.y = (s16)arg1;
    packet.z = (s16)arg2;
    packet.flags = 10;
    fn_1_50190(&packet, 278.0f, 184.0f, 7.0f, 7.0f, 23.0f, 7.0f);
    category_state = (Obj_3_bss_20 *)&lbl_3_bss_20;
    if (category_state->unk_18 != 4) {
        fn_1_49410();
        fn_1_495B0(0x80000000);
        fn_1_4965C(2);
        fn_1_4955C(0.4583333432674408f, 0.4583333432674408f);
        fn_1_496FC(47.0f, 127.0f);
        fn_1_4954C(10.0f);
        fn_1_49738(fn_1_5233C);
        fn_1_49748(1.0f);
        {
            FontColor color0 = {25, 255, 25, 0};
            fn_1_49514(&color0);
        }
        fn_1_4AE0C("%s", fn_1_14EEC4(category_state->unk_18, text.chars, v0));
        fn_1_49410();
        fn_1_495B0(0x80000000);
        fn_1_4965C(2);
        fn_1_4955C(0.4583333432674408f, 0.4583333432674408f);
#if VERSION == VERSION_JPN
        fn_1_496FC(216.0f, 127.0f);
#else
#if VERSION == VERSION_JPN
        fn_1_496FC(216.0f, 127.0f);
#else
        switch (p_lbl_3_bss_F0->language) {
#if VERSION == VERSION_PAL
        case 5: fn_1_496FC(216.0f, 127.0f); break;
        case 0: default: fn_1_496FC(197.0f, 127.0f); break;
#else
        case 5: default: fn_1_496FC(216.0f, 127.0f); break;
        case 0: fn_1_496FC(197.0f, 127.0f); break;
#endif
        }
#endif
#endif
        fn_1_4954C(10.0f);
        fn_1_49738(fn_1_5233C);
        fn_1_49748(1.0f);
        {
            FontColor color1 = {25, 255, 25, 0};
            fn_1_49514(&color1);
        }
        fn_1_4AE0C(fn_3_2B750(TOOLKIT_B_MSG(32), v0));
        fn_1_49410();
        fn_1_495B0(0x80000000);
        fn_1_4965C(2);
        fn_1_4955C(0.4583333432674408f, 0.4583333432674408f);
#if VERSION == VERSION_JPN
        fn_1_496FC(269.0f, 127.0f);
#else
        switch (p_lbl_3_bss_F0->language) {
#if VERSION == VERSION_PAL
        case 5: fn_1_496FC(269.0f, 127.0f); break;
        case 0: default: fn_1_496FC(250.0f, 127.0f); break;
#else
        case 5: default: fn_1_496FC(269.0f, 127.0f); break;
        case 0: fn_1_496FC(250.0f, 127.0f); break;
#endif
        }
#endif
        fn_1_4954C(10.0f);
        fn_1_49738(fn_1_5233C);
        fn_1_49748(1.0f);
        {
            FontColor color2 = {25, 255, 25, 0};
            fn_1_49514(&color2);
        }
        TOOLKIT_B_PRINT(fn_3_2B750(TOOLKIT_B_MSG(33), v0), 50.0f);
    }
    fn_3_7A08(&first, &last, 6);
    if (first > 0) {
        GXColor cyan = {0, 255, 255, 0};
        packet = lbl_1_rodata_26F8;
        packet.image = 0x890D;
        packet.x = 181.0f;
        packet.y = 152.0f;
        packet.z = 10.0f;
        packet.flags = 10;
        packet.color = cyan;
        if ((lbl_3_bss_F0.status & 0x80000000) && (lbl_3_bss_F0.status & 0x08000000) && lbl_3_bss_F0.duration < 0) {
            wave = lbl_8006D188(182.04444885253906f * (180.0f * ((f32)lbl_3_bss_F0.timer / lbl_3_bss_F0.duration)));
            packet.scale_x *= 1.0f + 0.5f * wave;
            packet.scale_y *= 1.0f + 0.5f * wave;
            packet.alpha = 1.0f - 0.5f * wave;
        }
        fn_1_4F734(&packet);
    }
    if (last < lbl_3_bss_20.choices[category_state->unk_18].count - 1) {
        GXColor cyan = {0, 255, 255, 0};
        packet = lbl_1_rodata_26F8;
        packet.image = 0x890D;
        packet.x = 181.0f;
        packet.y = 297.0f;
        packet.z = 10.0f;
        packet.flags = 0x10000A;
        packet.color = cyan;
        if ((lbl_3_bss_F0.status & 0x80000000) && (lbl_3_bss_F0.status & 0x08000000) && lbl_3_bss_F0.duration > 0) {
            wave = lbl_8006D188(182.04444885253906f * (180.0f * ((f32)lbl_3_bss_F0.timer / lbl_3_bss_F0.duration)));
            packet.scale_x *= 1.0f + 0.5f * wave;
            packet.scale_y *= 1.0f + 0.5f * wave;
            packet.alpha = 1.0f - 0.5f * wave;
        }
        fn_1_4F734(&packet);
    }
    menu = (Obj_3_bss_20 *)&lbl_3_bss_20;
    scroll = 23.0f * (f32)*(s16 *)((u8 *)menu + 0xC4);
    for (i = 0; (s16)i < ((Obj_3_bss_20 *)((u8 *)menu + category_state->unk_18 * 0x36))->unk_20; i++) {
        entries = (Obj_3_bss_6D8C0 *)&lbl_3_bss_6D8C0;
        item = *(&((Obj_3_bss_20 *)((u8 *)menu + category_state->unk_18 * 0x36))->unk_22 + i);
        kind = ((Obj_3_bss_6D8C0 *)((u8 *)entries + item * 16))->unk_8;
        weight = ((Obj_3_bss_6D8C0 *)((u8 *)entries + item * 16))->unk_4;
        if (item == *((u8 *)menu + category_state->unk_18 * 8)) {
            packet = lbl_1_rodata_26F8;
            packet.image = 0x891E;
            packet.x = (s16)arg0 - 137;
            packet.y = scroll + ((s16)arg1 - 57 + i * 23);
            packet.z = 11.0f;
            packet.scale_x *= 34.25f;
            packet.scale_y *= 2.5f;
            packet.color.r = (40.0f + (40.0f * lbl_8006D188(16384.0f + (65536.0f * (lbl_801A66A8 % 60) / 60.0f))));
            packet.color.g = (80.0f + (80.0f * lbl_8006D188(16384.0f + (65536.0f * (lbl_801A66A8 % 60) / 60.0f))));
            packet.color.b = (80.0f + (80.0f * lbl_8006D188(16384.0f + (65536.0f * (lbl_801A66A8 % 60) / 60.0f))));
            packet.alpha = 0.35f + (0.15f * lbl_8006D188(16384.0f + (65536.0f * (lbl_801A66A8 % 60) / 60.0f)));
            fn_1_4F734(&packet);
        }
        fn_1_49410();
        fn_1_495B0(0x80000000);
        fn_1_4965C(2);
        fn_1_4955C(0.4583333432674408f, 0.4583333432674408f);
        row_y = scroll + (161 + i * 23);
        fn_1_496FC(38.0f, row_y);
        fn_1_4954C(10.0f);
        fn_1_49738(fn_3_240DC);
        fn_1_49748(1.0f);
        fn_1_4AE0C("%s", ((fn_3_24138_F_fn_1_14EA74)fn_1_14EA74)(item, &text, v0));
        fn_1_49410();
        fn_1_495B0(0x80000000);
        fn_1_4965C(2);
        fn_1_4955C(0.4583333432674408f, 0.4583333432674408f);
        fn_1_496FC(198.0f, row_y);
        fn_1_4954C(10.0f);
        fn_1_49738(fn_3_240DC);
        fn_1_49748(1.0f);
        fn_1_4AE0C("%4dkg\n", (s16)(s64)weight);
        fn_1_49410();
        fn_1_495B0(0x80000000);
        fn_1_4965C(2);
        fn_1_4955C(0.4583333432674408f, 0.4583333432674408f);
        fn_1_496FC(276.0f, row_y);
        fn_1_4954C(10.0f);
        fn_1_49738(fn_3_240DC);
        fn_1_49748(1.0f);
        {
            FontColor color3 = {255, 255, 0, 0};
            fn_1_49514(&color3);
        }
        fn_1_4AE0C("%s", fn_1_14EE00(kind, text.chars, v0));
    }
}

static inline f32 fn_3_24BC0_float(s16 value) { return value; }

static inline s32 fn_3_24BC0_number(s16 arg) {
    return arg==30 ? 0 : (arg>30 ? arg : arg+1);
}

static inline void fn_3_24BC0_digits(FontDrawPacket *packet, u32 code, s32 number, int tens) {
    s16 digit = tens ? number/10 : number%10;
    fn_1_5158C(packet, code, (digit%10), (digit/10));
}

void fn_3_24BC0(s16 arg0, u32 arg1, u32 arg2, u32 arg3, f32 arg4, f32 arg5, f32 arg6) {
    s32 number;
    s16 digit;
    s16 i;
    f32 y;
    f32 ratio;
    union { u32 packed; FontColor rgba; } color;
    char buffer[64];
    FontDrawPacket packet;
    struct fn_3_24BC0_Copy176 table;
    packet = lbl_1_rodata_26F8;
    packet.image=0x8919;
    packet.x=(s16)arg1; packet.y=(s16)arg2; packet.z=(s16)arg3;
    packet.alpha=arg4; packet.flags=0x0400000f; packet.vertex_callback=fn_3_2406C;
    packet.color=(GXColor){0x00,0xFF,0xFF,0x00}; packet.scale_x*=arg5; packet.scale_y*=arg5;
    fn_1_4F734(&packet);
    packet = lbl_1_rodata_26F8;
    packet.image=0x8919;
    packet.x=(s16)arg1; packet.y=(s16)arg2; packet.z=(s16)arg3;
    packet.alpha=arg4; packet.flags=0x0408000d; packet.vertex_callback=fn_3_2406C;
    packet.color=(GXColor){0x00,0xFF,0xFF,0x00}; packet.scale_x*=arg5; packet.scale_y*=arg5;
    fn_1_4F734(&packet);
    packet = lbl_1_rodata_26F8;
    packet.image=0x8919;
    packet.x=(s16)arg1; packet.y=(s16)arg2; packet.z=(s16)arg3;
    packet.alpha=arg4; packet.flags=0x04100007; packet.vertex_callback=fn_3_2406C;
    packet.color=(GXColor){0x00,0xFF,0xFF,0x00}; packet.scale_x*=arg5; packet.scale_y*=arg5;
    fn_1_4F734(&packet);
    packet = lbl_1_rodata_26F8;
    packet.image=0x8919;
    packet.x=(s16)arg1; packet.y=(s16)arg2; packet.z=(s16)arg3;
    packet.alpha=arg4; packet.flags=0x04180005; packet.vertex_callback=fn_3_2406C;
    packet.color=(GXColor){0x00,0xFF,0xFF,0x00}; packet.scale_x*=arg5; packet.scale_y*=arg5;
    fn_1_4F734(&packet);
    table = (struct fn_3_24BC0_Copy176){{0x6500, 0x6D00, 0x8000, 0x5800, 0x6900, 0x7500, 0x6400, 0x7400, 0x6300, 0x6C00, 0x5A00, 0x6E00, 0x8200, 0x6B00, 0x7900, 0x6800, 0x6A00, 0x5900, 0x6F00, 0x5700, 0x7200, 0x7E00, 0x7300, 0x7100, 0x5B00, 0x8100, 0x6200, 0x7A00, 0x5D00, 0x7C00, 0x5C00, 0x6100, 0x6000, 0x5E00, 0x7F00, 0x5F00, 0x7700, 0x7000, 0x7600, 0x7800, 0x7D00, 0x6700, 0x7B00, 0x6600}};
    packet = lbl_1_rodata_26F8;
    packet.image=table.a[fn_1_12C930(arg0)];
    packet.x=(s16)arg1; packet.y=(s16)arg2; packet.z=(s16)arg3-1;
    packet.alpha=arg4; packet.flags=0x0400000a; packet.vertex_callback=fn_3_2406C;
    packet.scale_x*=0.75f; packet.scale_y*=0.75f;
    packet.scale_x*=arg6; packet.scale_y*=arg6;
    fn_1_4F734(&packet);
    number=fn_3_24BC0_number(arg0);
    packet = lbl_1_rodata_26F8;
    packet.image=0x891a;
    packet.x=fn_3_24BC0_float(arg1)-(37.0f*arg5);
    y=fn_3_24BC0_float(arg2)-(74.0f*arg5);
    packet.y=y; packet.z=fn_3_24BC0_float(arg3);
    packet.alpha=arg4; packet.flags=0x04000005; packet.vertex_callback=fn_3_2406C;
    packet.color=(GXColor){0x00,0xFF,0xFF,0x00}; packet.scale_x*=arg5; packet.scale_y*=arg5;
    fn_1_51564(0,0,12,16,10,1);
    fn_3_24BC0_digits(&packet,packet.image,number,1);
    fn_1_4F734(&packet);
    number=fn_3_24BC0_number(arg0);
    packet = lbl_1_rodata_26F8;
    packet.image=0x891a;
    packet.x=(s16)arg1-(26.0f*arg5); packet.y=y; packet.z=(s16)arg3;
    packet.alpha=arg4; packet.flags=0x04000005; packet.vertex_callback=fn_3_2406C;
    packet.color=(GXColor){0x00,0xFF,0xFF,0x00}; packet.scale_x*=arg5; packet.scale_y*=arg5;
    fn_1_51564(0,0,12,16,10,1);
    fn_3_24BC0_digits(&packet,packet.image,number,0);
    fn_1_4F734(&packet);
    if (lbl_1_bss_962 != 93) {
        fn_1_49410(); fn_1_494DC(9); fn_1_495C8(1);
        fn_1_496FC((s16)arg1,(s16)arg2+(63.0f*arg5));
        fn_1_4954C((s16)arg3);
        fn_1_4962C(); fn_1_495A0(arg4);
        color.rgba=(FontColor){0x00,0xFF,0xFF,0x00}; fn_1_49514(&color.rgba); fn_1_49738(fn_3_2406C);
        for(i=0;i<strlen(lbl_1_data_212A8[fn_1_12C930(arg0)]);i++) {
            if ((u8)lbl_1_data_212A8[fn_1_12C930(arg0)][i]=='&') buffer[i]='_';
            else if ((u8)lbl_1_data_212A8[fn_1_12C930(arg0)][i]==0x8145U) buffer[i]='^';
            else if ((u8)lbl_1_data_212A8[fn_1_12C930(arg0)][i]=='-') buffer[i]='\\';
            else if ((u8)lbl_1_data_212A8[fn_1_12C930(arg0)][i]=='.') buffer[i]='[';
            else buffer[i]=lbl_1_data_212A8[fn_1_12C930(arg0)][i];
        }
        buffer[i]=0;
        ratio=70.0f/fn_1_4B040(buffer);
        if (ratio<1.0f) ratio=70.0f/fn_1_4B040(buffer); else ratio=1.0f;
        fn_1_4955C(ratio,1.0f);
        fn_1_4AE0C("%s\n",buffer);
    }
}


void fn_3_255DC(void) {
    s16 mode;
    FontDrawPacket packet;

    mode = lbl_3_bss_F0.language;
    if (lbl_3_bss_20.category != 3) {
        FontDrawPacket bar;
        s16 first;
        s16 last;
        f32 ratio;
        f32 scroll;
        f32 height;
        f32 y;
        s16 i;
        s16 cat;

        fn_1_133DBC((void *)1);
        lbl_3_bss_241E0.unk_38 = 0;
        lbl_3_bss_241E0.unk_58 = 0;
        lbl_3_bss_241E0.unk_0 = 147.0f;
        lbl_3_bss_241E0.unk_4 = 0.0f;
        lbl_3_bss_241E0.unk_8 = lbl_3_bss_241E0.unk_20;
        lbl_3_bss_241E0.unk_C = lbl_3_bss_241E0.unk_24;
        fn_1_8D1EC(&lbl_3_bss_241E0, fn_3_1F958, NULL);
        fn_3_24138(0xA6, 0xD6, 0xC8);
        cat = lbl_3_bss_20.category;
#if VERSION == VERSION_JPN
        if (lbl_3_bss_20.choices[cat].count > 6.0f) {
#endif
        ratio = CLAMP(6.0f / lbl_3_bss_20.choices[cat].count, 0.0f, 1.0f);
        for (i = 0; i < lbl_3_bss_20.choices[cat].count; i++) {
            if (lbl_3_bss_20.choices[cat].items[i] == lbl_3_bss_20.parts[cat].id) {
                break;
            }
        }
        fn_3_7A08(&first, &last, 6);
        scroll = ((first + last) / 2.0f) / (lbl_3_bss_20.choices[lbl_3_bss_20.category].count - 1.0f);
        bar = lbl_1_rodata_26F8;
        bar.image = 0x8921;
        bar.x = 317.0f;
        bar.y = 122.0f;
        bar.z = 10.0f;
        bar.flags = 6;
        fn_1_50190(&bar, 16.0f, 184.0f, 7.0f, 7.0f, 23.0f, 7.0f);
        height = 156.0f * CLAMP(ratio, 0.0f, 1.0f);
        bar = lbl_1_rodata_26F8;
        bar.image = 0x8902;
        bar.x = 317.0f;
        y = CLAMP(24.0f + 156.0f * CLAMP(scroll, 0.0f, 1.0f), 24.0f + height / 2.0f, 180.0f - height / 2.0f);
        bar.y = 122.0f + y;
        bar.z = 9.0f;
        bar.flags = 10;
        fn_1_50164(&bar, 12.0f, height, 5.0f, 5.0f);
#if VERSION == VERSION_JPN
        }
#endif
        fn_1_138120(fn_3_2B750(TOOLKIT_B_MSG(0x27), mode));
    } else {
        f32 pulse;
        f32 slideCenter;
        f32 shiftX;
        f32 slide;
        f32 alpha;
        f32 scale;
        f32 iconScale;
        f32 slot;
        f32 heightScale;
        s16 offset;
        s16 index;
        s16 neighbor;
        s16 i;
        s16 machine;

        heightScale = fn_1_A5DB0() / 480.0f;
        if (fn_1_A5DC4()) {
            lbl_3_bss_A2460.unk_4 = 373;
            if (fn_1_F7B80() < 5) {
                lbl_3_bss_A2460.unk_4 = 220;
            }
        } else {
            lbl_3_bss_A2460.unk_4 = 520;
            if (lbl_3_bss_7EBAC < 5) {
                lbl_3_bss_A2460.unk_4 = 290;
            }
        }
        lbl_3_bss_A2460.unk_0 = 320.0f - lbl_3_bss_A2460.unk_4 / 2.0f;
        lbl_3_bss_A2460.unk_6 = 201;
        lbl_3_bss_A2460.unk_2 = (216.0f - lbl_3_bss_A2460.unk_6 / 2.0f) * heightScale;
        fn_1_133DBC((void *)1);
        if (!((lbl_3_bss_F0.status & 0x80000000) && (lbl_3_bss_F0.status & 0x01000000))) {
            packet = lbl_1_rodata_26F8;
            packet.image = 0x890D;
            packet.x = 320.0f;
            packet.y = 122.0f;
            packet.z = 200.0f;
            packet.flags = 0x0010000A;
            {
                GXColor color = {0x00, 0xFF, 0xFF, 0x00};
                packet.color = color;
            }
            if ((lbl_3_bss_F0.status & 0x80000000) && (lbl_3_bss_F0.status & 0x06000000)) {
                pulse = lbl_8006D188(182.04444885253906f * (180.0f * ((f32)lbl_3_bss_F0.timer / lbl_3_bss_F0.duration)));
                packet.scale_x *= 1.0f + 0.5f * pulse;
                packet.scale_y *= 1.0f + 0.5f * pulse;
                packet.alpha = 1.0f - 0.5f * pulse;
            }
            fn_1_4F734(&packet);

            packet = lbl_1_rodata_26F8;
            packet.image = 0x890D;
            packet.x = 320.0f;
            packet.y = 304.0f;
            packet.z = 200.0f;
            packet.flags = 0x0000000A;
            {
                GXColor color = {0x00, 0xFF, 0xFF, 0x00};
                packet.color = color;
            }
            if ((lbl_3_bss_F0.status & 0x80000000) && (lbl_3_bss_F0.status & 0x06000000)) {
                pulse = lbl_8006D188(182.04444885253906f * (180.0f * ((f32)lbl_3_bss_F0.timer / lbl_3_bss_F0.duration)));
                packet.scale_x *= 1.0f + 0.5f * pulse;
                packet.scale_y *= 1.0f + 0.5f * pulse;
                packet.alpha = 1.0f - 0.5f * pulse;
            }
            fn_1_4F734(&packet);

            packet = lbl_1_rodata_26F8;
            packet.image = 0x8900;
            packet.x = 40.0f;
            packet.y = 216.0f;
            packet.z = 200.0f;
            packet.flags = 0x0008000A;
            {
                GXColor color = {0x00, 0xFF, 0xFF, 0x00};
                packet.color = color;
            }
            if ((lbl_3_bss_F0.status & 0x80000000) && (lbl_3_bss_F0.status & 0x06000000)) {
                pulse = lbl_8006D188(182.04444885253906f * (180.0f * ((f32)lbl_3_bss_F0.timer / lbl_3_bss_F0.duration)));
                packet.scale_x *= 1.0f + 0.3f * pulse;
                packet.scale_y *= 1.0f + 0.3f * pulse;
                packet.alpha = 1.0f - 0.5f * pulse;
            }
            fn_1_4F734(&packet);

            packet = lbl_1_rodata_26F8;
            packet.image = 0x8900;
            packet.x = 600.0f;
            packet.y = 216.0f;
            packet.z = 200.0f;
            packet.flags = 0x0000000A;
            {
                GXColor color = {0x00, 0xFF, 0xFF, 0x00};
                packet.color = color;
            }
            if ((lbl_3_bss_F0.status & 0x80000000) && (lbl_3_bss_F0.status & 0x06000000)) {
                pulse = lbl_8006D188(182.04444885253906f * (180.0f * ((f32)lbl_3_bss_F0.timer / lbl_3_bss_F0.duration)));
                packet.scale_x *= 1.0f + 0.3f * pulse;
                packet.scale_y *= 1.0f + 0.3f * pulse;
                packet.alpha = 1.0f - 0.5f * pulse;
            }
            fn_1_4F734(&packet);
        }

        alpha = iconScale = scale = 1.0f;
        offset = 0;
        if (lbl_3_bss_F0.status & 0x80000000) {
            slideCenter = (f32)lbl_3_bss_F0.timer / lbl_3_bss_F0.duration;
            if (lbl_3_bss_F0.status & 0x01000000) {
                alpha *= slideCenter;
                machine = lbl_3_bss_20.machine;
            } else {
                scale = 1.0f - (1.0f - 0.9f) * slideCenter;
                alpha = 1.0f - (1.0f - 0.5f) * slideCenter;
                iconScale = 1.0f - (1.0f - 0.66f) * slideCenter;
                for (i = 0; i < 41; i++) {
                    if (lbl_3_bss_20.machine == lbl_3_bss_7EBB0[i]) {
                        index = i;
                        break;
                    }
                }
                if (lbl_3_bss_F0.status & 0x04000000) {
                    offset = -102.0f * slideCenter;
                    do {
                        s32 next = index - 1;
                        s32 last = lbl_3_bss_7EC02 - 1;
                        if (next > last) {
                            next = 0;
                        } else if (next < 0) {
                            next = last;
                        }
                        index = next;
                    } while (!fn_1_F7BE4(lbl_3_bss_7EBB0[index]));
                } else if (lbl_3_bss_F0.status & 0x02000000) {
                    offset = 102.0f * slideCenter;
                    do {
                        s32 next = index + 1;
                        s32 last = lbl_3_bss_7EC02 - 1;
                        if (next > last) {
                            next = 0;
                        } else if (next < 0) {
                            next = last;
                        }
                        index = next;
                    } while (!fn_1_F7BE4(lbl_3_bss_7EBB0[index]));
                }
                machine = lbl_3_bss_20.machine;
            }
        } else {
            machine = lbl_3_bss_20.machine;
        }
        slot = 0.0f;
        for (i = 0; i < 41; i++) {
            if (machine == lbl_3_bss_7EBB0[i]) {
                index = i;
                break;
            }
        }
        fn_3_24BC0(machine, (s32)(320.0f + offset), 0xD8, 0xC8, alpha, scale, iconScale);

        slot -= 1.0f;
        shiftX = 102.0f * slot;
        scale = 0.9f;
        alpha = 0.5f;
        iconScale = 0.66f;
        if (lbl_3_bss_F0.status & 0x80000000) {
            slide = (f32)lbl_3_bss_F0.timer / lbl_3_bss_F0.duration;
            if (lbl_3_bss_F0.status & 0x01000000) {
                shiftX *= slide;
                alpha *= slide;
            } else if (lbl_3_bss_F0.status & 0x02000000) {
                scale = 0.9f + (1.0f - 0.9f) * slide;
                alpha = 0.5f + (1.0f - 0.5f) * slide;
                iconScale = 0.66f + (1.0f - 0.66f) * slide;
            }
        }
        neighbor = index - 1;
        if (neighbor < 0) {
            neighbor += lbl_3_bss_7EC02;
        }
        fn_3_24BC0(lbl_3_bss_7EBB0[neighbor], (s32)(320.0f + shiftX + offset), 0xD8, 0xD2, alpha, scale, iconScale);
        if (lbl_3_bss_7EBAC >= 5) {
            slot -= 1.0f;
            shiftX = 102.0f * slot;
            alpha = 0.5f;
            scale = 0.9f;
            iconScale = 0.66f;
            if ((lbl_3_bss_F0.status & 0x80000000) && (lbl_3_bss_F0.status & 0x01000000)) {
                slide = (f32)lbl_3_bss_F0.timer / lbl_3_bss_F0.duration;
                shiftX *= slide;
                alpha *= slide;
            }
            neighbor = index - 2;
            if (neighbor < 0) {
                neighbor += lbl_3_bss_7EC02;
            }
            fn_3_24BC0(lbl_3_bss_7EBB0[neighbor], (s32)(320.0f + shiftX + offset), 0xD8, 0xDC, alpha, scale, iconScale);
            slot -= 1.0f;
            shiftX = 102.0f * slot;
            if ((lbl_3_bss_F0.status & 0x80000000) && (lbl_3_bss_F0.status & 0x01000000)) {
                slide = (f32)lbl_3_bss_F0.timer / lbl_3_bss_F0.duration;
                shiftX *= slide;
                alpha *= slide;
            }
            neighbor = index - 3;
            if (neighbor < 0) {
                neighbor += lbl_3_bss_7EC02;
            }
            fn_3_24BC0(lbl_3_bss_7EBB0[neighbor], (s32)(320.0f + shiftX + offset), 0xD8, 0xDC, alpha, scale, iconScale);
        }

        scale = 0.9f;
        alpha = 0.5f;
        slot = 1.0f;
        shiftX = 102.0f * slot;
        if (lbl_3_bss_F0.status & 0x80000000) {
            slide = (f32)lbl_3_bss_F0.timer / lbl_3_bss_F0.duration;
            if (lbl_3_bss_F0.status & 0x01000000) {
                shiftX *= slide;
                alpha *= slide;
            } else if (lbl_3_bss_F0.status & 0x04000000) {
                scale = 0.9f + (1.0f - 0.9f) * slide;
                alpha = 0.5f + (1.0f - 0.5f) * slide;
                iconScale = 0.66f + (1.0f - 0.66f) * slide;
            }
        }
        neighbor = index + 1;
        if (neighbor > lbl_3_bss_7EC02 - 1) {
            neighbor -= lbl_3_bss_7EC02;
        }
        fn_3_24BC0(lbl_3_bss_7EBB0[neighbor], (s32)(320.0f + shiftX + offset), 0xD8, 0xD2, alpha, scale, iconScale);
        if (lbl_3_bss_7EBAC >= 5) {
            slot += 1.0f;
            shiftX = 102.0f * slot;
            alpha = 0.5f;
            scale = 0.9f;
            iconScale = 0.66f;
            if ((lbl_3_bss_F0.status & 0x80000000) && (lbl_3_bss_F0.status & 0x01000000)) {
                slide = (f32)lbl_3_bss_F0.timer / lbl_3_bss_F0.duration;
                shiftX *= slide;
                alpha *= slide;
            }
            neighbor = index + 2;
            if (neighbor > lbl_3_bss_7EC02 - 1) {
                neighbor -= lbl_3_bss_7EC02;
            }
            fn_3_24BC0(lbl_3_bss_7EBB0[neighbor], (s32)(320.0f + shiftX + offset), 0xD8, 0xDC, alpha, scale, iconScale);
            slot += 1.0f;
            shiftX = 102.0f * slot;
            if ((lbl_3_bss_F0.status & 0x80000000) && (lbl_3_bss_F0.status & 0x01000000)) {
                slide = (f32)lbl_3_bss_F0.timer / lbl_3_bss_F0.duration;
                shiftX *= slide;
                alpha *= slide;
            }
            neighbor = index + 3;
            if (neighbor > lbl_3_bss_7EC02 - 1) {
                neighbor -= lbl_3_bss_7EC02;
            }
            fn_3_24BC0(lbl_3_bss_7EBB0[neighbor], (s32)(320.0f + shiftX + offset), 0xD8, 0xDC, alpha, scale, iconScale);
        }
        fn_1_138120(fn_3_2B750(TOOLKIT_B_MSG(0x26), mode));
    }
    fn_1_134AD4();
    if (fn_3_837C(lbl_3_bss_F0.index) == 1) {
        fn_1_13ABA8(TOOLKIT_B_MODE_B);
    } else {
        fn_1_13ABA8(TOOLKIT_B_MODE_A);
    }
    packet = lbl_1_rodata_26F8;
    packet.image = 0x890C;
    packet.x = 95.0f;
    packet.y = 16.0f;
    packet.z = 10.0f;
    fn_1_4F734(&packet);
    fn_3_23A1C(0x5A, 0x5A, 0xA, 0x97, 0);
    fn_3_1C278(lbl_3_bss_20.machine, lbl_3_bss_20.parts[0].id, lbl_3_bss_20.parts[1].id, lbl_3_bss_20.parts[2].id, NULL, 1.0f);
}

void fn_3_268D0(fn_3_268D0_CustomizeObject *self) {
    Color color;
    u32 value;

    fn_80008BA8( (void *)(u32 *)(&value), &self->pad054, 4);
    color.bytes[0] = ((u8)fn_1_151E20(value, 0));
    color.bytes[1] = ((u8)fn_1_151E20(value, 1));
    color.bytes[2] = ((u8)fn_1_151E20(value, 2));
    color.bytes[3] = 0xff;

    if (fn_1_A9868(), fn_1_A5DC4()) {
        u32 a;
        u32 b;
        u32 c;
        u32 d;

        f32 fx = self->x - 37.0f;
        f32 fy = self->y - 6.0f;
        d = self->resource;
        c = color.word;
        b = c;
        a = d;
        fn_1_AA188(fx, fy, 0x81, 0xb, &a, &b, &c, &d);
    } else {
        u32 a;
        u32 b;
        u32 c;
        u32 d;

        f32 fx = self->x - 84.0f;
        f32 fy = self->y - 6.0f;
        d = self->resource;
        c = color.word;
        b = c;
        a = d;
        fn_1_AA188(fx, fy, 0xaa, 0xb, &a, &b, &c, &d);
    }
    fn_1_AA538();
    fn_1_4E0F4();
}

void fn_3_26A34(s16 x, s16 y, s16 z) {
    FontDrawPacket pkt;
    u32 color;
    s16 i;
    u32 obj;
    f32 depth2;
    f32 depth;
    u32 value;

    depth = z - 10;
    obj = *(u32 *)((u8 *)&lbl_3_bss_20 + (lbl_3_bss_20.category << 3) +
                   (((s16 *)((u8 *)&lbl_3_bss_20 + 0xC6))[lbl_3_bss_20.category] << 2) + 4);

    pkt = lbl_1_rodata_26F8;
    pkt.image = 0x8904;
    pkt.x = x;
    pkt.y = y;
    pkt.z = z;
    pkt.flags = 10;
    fn_1_50190(&pkt, 278.0f, 116.0f, 8.0f, 8.0f, 30.0f, 8.0f);

    pkt = lbl_1_rodata_26F8;
    pkt.image = 0x8910;
    pkt.x = 34.0f;
    pkt.y = 195.0f;
    pkt.z = z - 10;
    pkt.scale_y *= 0.9f;
    fn_1_4F734(&pkt);

    pkt = lbl_1_rodata_26F8;
    pkt.image = 0x8912;
    pkt.x = 270.0f;
    pkt.y = 202.0f;
    pkt.z = depth;
    pkt.flags = 10;
    fn_1_50164(&pkt, 40.0f, 14.0f, 3.0f, 3.0f);

    pkt = lbl_1_rodata_26F8;
    depth2 = 1.0f + depth;
    pkt.image = 0x12;
    pkt.x = 270.0f;
    pkt.y = 202.0f;
    pkt.z = depth2;
    pkt.color.r = fn_1_151E20(obj, 0);
    pkt.color.g = fn_1_151E20(obj, 1);
    pkt.color.b = fn_1_151E20(obj, 2);
    pkt.flags = 10;
    fn_1_50164(&pkt, 40.0f, 14.0f, 3.0f, 3.0f);

    for (i = 0; i < 3; i++) {
        value = fn_1_151E20(obj, i);
        {
        s16 names[3] = {TOOLKIT_B_MSG(35), TOOLKIT_B_MSG(36), TOOLKIT_B_MSG(37)};

        pkt = lbl_1_rodata_26F8;
        pkt.image = 0x8912;
        pkt.x = 204.0f;
        pkt.y = i * 24 + 238;
        pkt.z = depth;
        pkt.flags = 10;
        fn_1_50164(&pkt, 172.0f, 12.0f, 3.0f, 3.0f);

        pkt = lbl_1_rodata_26F8;
        pkt.image = 0x12;
        pkt.x = 204.0f;
        pkt.y = i * 24 + 238;
        pkt.z = depth2;
        pkt.flags = 0x400000A;
        pkt.alpha = 0.0f;
        pkt.scale_x *= 21.5f;
        pkt.scale_y *= 1.5f;
        pkt.color.r = fn_1_151E20(obj, 0);
        pkt.color.g = fn_1_151E20(obj, 1);
        pkt.color.b = fn_1_151E20(obj, 2);
        pkt.color.a = 255;
        fn_1_151E74(&color, 0, pkt.color.r);
        fn_1_151E74(&color, 1, pkt.color.g);
        fn_1_151E74(&color, 2, pkt.color.b);
        switch (i) {
        case 0:
            pkt.color.r = 0;
            fn_1_151E74(&color, 0, 255);
            break;
        case 1:
            pkt.color.g = 0;
            fn_1_151E74(&color, 1, 255);
            break;
        case 2:
            pkt.color.b = 0;
            fn_1_151E74(&color, 2, 255);
            break;
        }
        fn_80008BA8(&pkt.unk_54, &color, 4);
        pkt.vertex_callback = (FontVertexCallback)fn_3_268D0;
        fn_1_4F734(&pkt);

        fn_1_49410();
        fn_1_495FC();
        fn_1_495B0(0x80000000);
        fn_1_4965C(2);
        fn_1_4955C(0.5f, 0.5f);
        fn_1_496FC(48.0f, i * 24 + 232);
        fn_1_4954C(depth);
        {
            FontColor white = {255, 255, 255, 0};
            fn_1_49514(&white);
        }
        if (i == *(s16 *)((u8 *)&lbl_3_bss_20 + 0xCC)) {
            FontColor yellow = {255, 255, 0, 0};
            fn_1_49514(&yellow);
        }
        fn_1_4AE0C(fn_3_2B750(names[i], lbl_3_bss_F0.language));
        fn_1_4AE0C(" %3d\n", value);

        {
        GXColor bar = {255, 242, 0, 0};
        pkt = lbl_1_rodata_26F8;
        pkt.image = 0x8911;
        pkt.x = 117.0f + 166.0f * value / 255.0f;
        pkt.y = i * 24 + 244;
        pkt.z = depth;
        pkt.color = bar;
        fn_1_4F734(&pkt);
        }

        if (i == *(s16 *)((u8 *)&lbl_3_bss_20 + 0xCC)) {
            pkt = lbl_1_rodata_26F8;
            pkt.image = 0x891E;
            pkt.x = 29.0f;
            pkt.y = i * 24 + 228;
            pkt.z = z - 1;
            pkt.color.r = 40.0f + 40.0f * lbl_8006D188(16384.0f + 65536.0f * (lbl_801A66A8 % 60) / 60.0f);
            pkt.color.g = 80.0f + 80.0f * lbl_8006D188(16384.0f + 65536.0f * (lbl_801A66A8 % 60) / 60.0f);
            pkt.color.b = 80.0f + 80.0f * lbl_8006D188(16384.0f + 65536.0f * (lbl_801A66A8 % 60) / 60.0f);
            pkt.scale_x = 34.25f;
            pkt.scale_y = 2.5f;
            pkt.alpha = 0.35f + 0.15f * lbl_8006D188(16384.0f + 65536.0f * (lbl_801A66A8 % 60) / 60.0f);
            fn_1_4F734(&pkt);
        }
        }
    }
}

void fn_3_273F4(void) {
fn_3_273F4_Pool *pool;
s16 mode;
Obj_3_bss_20_273F4 *cfg;
CustomizeState *state;
u32 slot;
s16 value;
Obj_3_bss_6D8C0_273F4 *entry;
char buf[64];
FontDrawPacket pkt;
state = &lbl_3_bss_F0;
mode = state->language;
fn_1_133DBC((void *)1);
lbl_3_bss_241E0.unk_38 = 0;
lbl_3_bss_241E0.unk_58 = 0;
lbl_3_bss_241E0.unk_0 = 147.0f;
lbl_3_bss_241E0.unk_4 = 0.0f;
lbl_3_bss_241E0.unk_8 = lbl_3_bss_241E0.unk_20;
lbl_3_bss_241E0.unk_C = lbl_3_bss_241E0.unk_24;
fn_1_8D1EC(&lbl_3_bss_241E0, fn_3_1FF7C, 0);
fn_1_134AD4();
if (fn_3_837C(lbl_3_bss_F0.index) == 1) {
fn_1_13ABA8(TOOLKIT_B_MODE_B);
} else {
fn_1_13ABA8(TOOLKIT_B_MODE_A);
}
fn_1_138120(fn_3_2B750(TOOLKIT_B_MSG(45), state->language));
fn_3_23A1C(90, 90, 10, 151, 1);
cfg = (Obj_3_bss_20_273F4 *)&lbl_3_bss_20;
slot = *((u8 *)cfg + cfg->unk_18 * 8);
entry = (Obj_3_bss_6D8C0_273F4 *)((u8 *)&lbl_3_bss_6D8C0 + (s16)slot * 16);
{
s16 id;
id = entry->unk_8;
value = entry->unk_4;
pkt = lbl_1_rodata_26F8;
pkt.image = 0x8904;
pkt.x = 27.0f;
pkt.y = 122.0f;
pkt.z = 200.0f;
fn_1_50190(&pkt, 278.0f, 64.0f, 8.0f, 8.0f, 30.0f,
8.0f);
fn_1_49410(); fn_1_495B0(0x80000000); fn_1_4965C(2); fn_1_4955C(0.45833334f, 0.45833334f) ;
fn_1_496FC(38.0f, 128.0f);
fn_1_4954C(199.0f); fn_1_49738(fn_1_5233C); fn_1_49748(1.0f) ;
{
FontColor color = {0x19, 0xFF, 0x19, 0x00};
fn_1_49514(&color);
}
fn_1_4AE0C("%s", fn_1_14EEC4(cfg->unk_18, buf, mode));
fn_1_49410(); fn_1_495B0(0x80000000); fn_1_4965C(2); fn_1_4955C(0.45833334f, 0.45833334f) ;
#if VERSION == VERSION_JPN
fn_1_496FC(214.0f, 128.0f);
#else
switch (state->language) {
#if VERSION == VERSION_PAL
case 5:
fn_1_496FC(214.0f, 128.0f);
break;
case 0:
default:
fn_1_496FC(194.0f, 128.0f);
break;
#else
default:
case 5:
fn_1_496FC(214.0f, 128.0f);
break;
case 0:
fn_1_496FC(194.0f, 128.0f);
break;
#endif
}
#endif
fn_1_4954C(199.0f); fn_1_49738(fn_1_5233C); fn_1_49748(1.0f) ;
{
FontColor color = {0x19, 0xFF, 0x19, 0x00};
fn_1_49514(&color);
}
fn_1_4AE0C(fn_3_2B750(TOOLKIT_B_MSG(0x20), mode));
fn_1_49410(); fn_1_495B0(0x80000000); fn_1_4965C(2); fn_1_4955C(0.45833334f, 0.45833334f) ;
#if VERSION == VERSION_JPN
fn_1_496FC(269.0f, 128.0f);
#else
switch (state->language) {
#if VERSION == VERSION_PAL
case 5:
fn_1_496FC(269.0f, 128.0f);
break;
case 0:
default:
fn_1_496FC(249.0f, 128.0f);
break;
#else
default:
case 5:
fn_1_496FC(269.0f, 128.0f);
break;
case 0:
fn_1_496FC(249.0f, 128.0f);
break;
#endif
}
#endif
fn_1_4954C(199.0f); fn_1_49738(fn_1_5233C); fn_1_49748(1.0f) ;
{
FontColor color = {0x19, 0xFF, 0x19, 0x00};
fn_1_49514(&color);
}
TOOLKIT_B_PRINT(fn_3_2B750(TOOLKIT_B_MSG(0x21), mode), 52.0f);
fn_1_49410(); fn_1_495B0(0x80000000); fn_1_4965C(2); fn_1_4955C(0.45833334f, 0.45833334f) ;
fn_1_496FC(38.0f, 157.0f);
fn_1_4954C(199.0f); fn_1_49738(fn_1_5233C); fn_1_49748(1.0f) ;
fn_1_4AE0C("%s", ((fn_3_273F4_F_fn_1_14EA74)fn_1_14EA74)(slot, buf, mode));
fn_1_49410(); fn_1_495B0(0x80000000); fn_1_4965C(2); fn_1_4955C(0.45833334f, 0.45833334f) ;
fn_1_496FC(214.0f, 157.0f);
fn_1_4954C(199.0f); fn_1_49738(fn_1_5233C); fn_1_49748(1.0f) ;
fn_1_4AE0C("%4dkg\n", value);
fn_1_49410(); fn_1_495B0(0x80000000); fn_1_4965C(2); fn_1_4955C(0.45833334f, 0.45833334f) ;
fn_1_496FC(282.0f, 157.0f);
fn_1_4954C(199.0f); fn_1_49738(fn_1_5233C); fn_1_49748(1.0f) ;
{
FontColor color = {0xFF, 0xFF, 0x00, 0x00};
fn_1_49514(&color);
}
fn_1_4AE0C("%s", fn_1_14EE00(id, buf, mode));
}
fn_3_26A34(0xa6, 0xf8, 0xc8);
pkt = lbl_1_rodata_26F8;
pkt.image = 0x890c;
pkt.x = 95.0f;
pkt.y = 16.0f;
pkt.z = 10.0f;
fn_1_4F734(&pkt);
fn_3_1C278(lbl_3_bss_20.machine, lbl_3_bss_20.parts[0].id, lbl_3_bss_20.parts[1].id,
lbl_3_bss_20.parts[2].id, 0, 1.0f);
}

void fn_3_278F8(s16 x, s16 y, s16 z, s16 value, s16 id, s16 enabled, s16 level, s16 special,
                u32 icon, s16 left, s16 right) {
    FontDrawPacket pkt;
    f32 back;
    s16 digit;
    FontVertexCallback cb;
    u32 t;
    f32 pulse;

    back = (z - 20);
    cb = fn_3_2406C;

    pkt = lbl_1_rodata_26F8;
    pkt.image = icon;
    pkt.x = x;
    pkt.y = y;
    pkt.z = z;
    pkt.flags = 10;
    if (cb) {
        pkt.vertex_callback = cb;
        pkt.flags |= 0x4000000;
    }
    pkt.alpha = 1.0f;
    fn_1_4F734(&pkt);

    if (enabled) {
        pkt = lbl_1_rodata_26F8;
        pkt.image = 0xA324;
        pkt.x = x;
        pkt.y = (y - 10);
        pkt.z = (z + 1);
        pkt.flags = 10;
        if (cb) {
            pkt.vertex_callback = cb;
            pkt.flags |= 0x4000000;
        }
        pkt.alpha = 1.0f;
        fn_1_4F734(&pkt);
    } else {
        value = value < 0 ? 0 : (value > 99 ? 99 : value);

        pkt = lbl_1_rodata_26F8;
        pkt.image = 0xA302;
        pkt.x = (x - 27);
        pkt.y = (y + 16);
        pkt.z = (z + 1);
        if (cb) {
            pkt.vertex_callback = cb;
            pkt.flags |= 0x4000000;
        }
        pkt.scale_x = pkt.scale_y = 0.8f;
        pkt.alpha = 1.0f;
        fn_1_4F734(&pkt);

        digit = value / 10 % 10;
        pkt = lbl_1_rodata_26F8;
        pkt.image = 0xA31F;
        pkt.x = (x + 3);
        pkt.y = (y + 16);
        pkt.z = (z + 1);
        if (cb) {
            pkt.vertex_callback = cb;
            pkt.flags |= 0x4000000;
        }
        pkt.alpha = 1.0f;
        fn_1_51564(0, 0, 12, 16, 10, 1);
        fn_1_5158C(&pkt, pkt.image, digit % 10, digit / 10);
        fn_1_4F734(&pkt);

        value = value % 10;
        pkt = lbl_1_rodata_26F8;
        pkt.image = 0xA31F;
        pkt.x = (x + 15);
        pkt.y = (y + 16);
        pkt.z = (z + 1);
        if (cb) {
            pkt.vertex_callback = cb;
            pkt.flags |= 0x4000000;
        }
        pkt.alpha = 1.0f;
        fn_1_51564(0, 0, 12, 16, 10, 1);
        fn_1_5158C(&pkt, pkt.image, value % 10, value / 10);
        fn_1_4F734(&pkt);
    }

    if (level) {
        pkt = lbl_1_rodata_26F8;
        t = lbl_801A66A0;
        pkt.image = 0xA30C;
        pkt.x = x;
        pkt.y = (y - 10);
        pkt.z = (z + 1);
        pkt.flags = 10;
        pkt.rotation_z = 182.04444885253906f * (t % 360);
        pulse = 0.125f * lbl_8006D188(182.04444885253906f * (t * 2 % 360));
        pkt.scale_x = pkt.scale_y = 1.0f + pulse;
        if (cb) {
            pkt.vertex_callback = cb;
            pkt.flags |= 0x4000000;
        }
        pkt.alpha = 1.0f;
        fn_1_4F734(&pkt);

        pkt = lbl_1_rodata_26F8;
        pkt.image = 0xA30B;
        pkt.x = x;
        pkt.y = (y - 10);
        pkt.z = back;
        pkt.flags = 10;
        if (cb) {
            pkt.vertex_callback = cb;
            pkt.flags |= 0x4000000;
        }
        pkt.alpha = 1.0f;
        fn_1_4F734(&pkt);
    }

    if (special) {
        pkt = lbl_1_rodata_26F8;
        pkt.image = 0xA30F;
        pkt.x = x;
        pkt.y = (y - 10);
        pkt.z = back;
        pkt.flags = 10;
        if (cb) {
            pkt.vertex_callback = cb;
            pkt.flags |= 0x4000000;
        }
        pkt.alpha = 1.0f;
        fn_1_4F734(&pkt);
    }

    if (left) {
        pkt = lbl_1_rodata_26F8;
        pkt.image = 0xA323;
        pkt.x = (x - 26);
        if (left > 1) {
            pkt.image = 0xA322;
            pkt.x = (x - 28);
        }
        pkt.y = (y - 36);
        pkt.z = z;
        pkt.flags = 7;
        if (cb) {
            pkt.vertex_callback = cb;
            pkt.flags |= 0x4000000;
        }
        pkt.alpha = 1.0f;
        fn_1_4F734(&pkt);
    }

    if (right) {
        pkt = lbl_1_rodata_26F8;
        pkt.image = 0xA323;
        pkt.x = (x + 26);
        if (right > 1) {
            pkt.image = 0xA322;
            pkt.x = (x + 28);
        }
        pkt.y = (y - 36);
        pkt.z = z;
        pkt.flags = 0x80005;
        if (cb) {
            pkt.vertex_callback = cb;
            pkt.flags |= 0x4000000;
        }
        pkt.alpha = 1.0f;
        fn_1_4F734(&pkt);
    }
}

void fn_3_28378(s16 arg0, s16 arg1, s16 arg2, s32 arg3) {
    s16 c = arg2;
    s32 d = arg3;
    FontVertexCallback fnptr = fn_3_2406C;
    FontDrawPacket packet;

    packet = lbl_1_rodata_26F8;
    packet.image = d;
    packet.x = (arg0 - 8);
    packet.y = (arg1 - 1);
    packet.z = c;
    packet.flags = 0xf;
    if (fn_3_2406C) {
        packet.vertex_callback = fnptr;
        packet.flags |= 0x4000000;
    }
    packet.alpha = 1.0f;
    fn_1_4F734( &packet);

    packet = lbl_1_rodata_26F8;
    packet.image = d;
    packet.x = (arg0 + 8);
    packet.y = (arg1 - 1);
    packet.z = c;
    packet.flags = 0x8000d;
    if (fnptr) {
        packet.vertex_callback = fnptr;
        packet.flags |= 0x4000000;
    }
    packet.alpha = 1.0f;
    fn_1_4F734( &packet);

    packet = lbl_1_rodata_26F8;
    packet.image = d;
    packet.x = (arg0 - 8);
    packet.y = (arg1 + 1);
    packet.z = c;
    packet.flags = 0x100007;
    if (fnptr) {
        packet.vertex_callback = fnptr;
        packet.flags |= 0x4000000;
    }
    packet.alpha = 1.0f;
    fn_1_4F734( &packet);

    packet = lbl_1_rodata_26F8;
    packet.image = d;
    packet.x = (arg0 + 8);
    packet.y = (arg1 + 1);
    packet.z = c;
    packet.flags = 0x180005;
    if (fnptr) {
        packet.vertex_callback = fnptr;
        packet.flags |= 0x4000000;
    }
    packet.alpha = 1.0f;
    fn_1_4F734( &packet);
}

static inline void fn_3_286BC_SetViewport(s16 x, s16 y, s16 w, s16 h) {
    lbl_3_bss_A2460.unk_4 = w;
    lbl_3_bss_A2460.unk_0 = x;
    lbl_3_bss_A2460.unk_6 = h;
    lbl_3_bss_A2460.unk_2 = y;
}

#define SCROLL (*(s16 *)((u8 *)&lbl_3_bss_20 + 0xC4))

void fn_3_286BC(void) {
    s32 x;
    s32 y;
    s16 col;
    s32 v1;
    u32 edge;
    u32 width;
    s16 sx;
    s16 sy;
    s16 id;
    s16 enabled;
    s16 special;
    s16 level;
    u32 icon;
    s16 row;
    CustomizeState *p_lbl_3_bss_F0;
    s16 v0;
    u32 v2;
    s16 v3;
    s32 v4;
    s16 v5;
    f32 v7;
    f32 v8;
    f32 v9;
    f32 v10;
    f32 v12;
    f32 v13;
    s16 first, last;
    FontDrawPacket packet2;
    FontDrawPacket packet1;
    s16 maxrows;
    CustomizeGridCell *entry;
    f32 pulse, scale;
    u16 t2;

    v1 = 0;
    v0 = 0;
    while (v0 < 41) {
        if ((fn_1_8D5F0(v0) & 0x10000000) != 0 && fn_1_F7EDC(v0) != 0) {
            v1 = 1;
            break;
        }
        v0++;
    }
    p_lbl_3_bss_F0 = &lbl_3_bss_F0;
    v2 = p_lbl_3_bss_F0->status;
    if ((v2 & 0x80000000) && (v2 & 0x800000)) {
        v4 = 1;
        if (p_lbl_3_bss_F0->unk_28 > 0) v4 = -1;
        v5 = v4;
        v7 = 76.0f;
        v8 = (v7 * v5);
        v9 = (v7 * (SCROLL - v5));
        v3 = (v9 + (v8 * ((f32)lbl_3_bss_F0.timer / lbl_3_bss_F0.duration)));
    } else {
        v3 = (SCROLL * 76);
    }
    t2 = fn_1_A5DB0();
    v10 = t2 / 480.0f;
    v12 = 229.0f;
    v13 = 74.0f;
    fn_3_286BC_SetViewport(0, v13 * v10, 640, v12 * v10);
    {
    Vec3 loc_1C = {0.0f, -20.0f, 0.0f};
    packet1 = lbl_1_rodata_26F8;
    packet1.x = 320.0f;
    packet1.y = 299.0f + v3;
    packet1.z = 80.0f;
    packet1.flags = 10;
    packet1.flags |= 0x04000000;
    packet1.vertex_callback = fn_3_2406C;
    lbl_3_bss_241E0.unk_38 = 1;
    lbl_3_bss_241E0.unk_58 = 1;
    lbl_3_bss_241E0.unk_4 = 0.0f;
    lbl_3_bss_241E0.unk_0 = 0.0f;
    lbl_3_bss_241E0.unk_8 = lbl_3_bss_241E0.unk_20;
    lbl_3_bss_241E0.unk_C = lbl_3_bss_241E0.unk_24;
#if VERSION == VERSION_JPN
    fn_1_8D3F8(&lbl_3_bss_241E0, &packet1, fn_3_20374, &loc_1C);
#else
    lbl_3_bss_241E0.unk_48 = 1.3333333730697632f;
    fn_1_8D3F8(&lbl_3_bss_241E0, &packet1, fn_3_20374, &loc_1C);
#endif
    }
    fn_1_133DBC((void *)1);
    fn_1_134AD4();
    fn_1_13ABA8(TOOLKIT_B_MODE_A);
    packet2 = lbl_1_rodata_26F8;
    packet2.image = 0xA310;
    packet2.x = 63.0f;
    packet2.y = 16.0f;
    packet2.z = 10.0f;
    fn_1_4F734(&packet2);
    maxrows = 3;
    if (v1 == 1) maxrows = 5;
    fn_3_7A08(&first, &last, 3);
    if (first > 0 || ((p_lbl_3_bss_F0->status & 0x80000000) && (p_lbl_3_bss_F0->status & 0x800000) && lbl_3_bss_F0.duration < 0)) {
        packet2 = lbl_1_rodata_26F8;
        packet2.image = 0xA30D;
        packet2.x = 320.0f;
        packet2.y = 69.0f;
        packet2.z = 85.0f;
        packet2.scale_x = packet2.scale_y = 1.0f;
        packet2.alpha = 1.0f;
        packet2.flags = 10;
        fn_1_51678(&packet2, 0xA30D, 0, 0, 20, 12);
        if ((p_lbl_3_bss_F0->status & 0x80000000) && (p_lbl_3_bss_F0->status & 0x800000) && lbl_3_bss_F0.duration < 0) {
            pulse = lbl_8006D188(182.04444885253906f * (180.0f * ((f32)lbl_3_bss_F0.timer / lbl_3_bss_F0.duration)));
            packet2.scale_x *= 1.0f + 0.5f * pulse;
            packet2.scale_y *= 1.0f + 0.5f * pulse;
            packet2.alpha = 1.0f - 0.5f * pulse;
        }
        fn_1_4F734(&packet2);
    }
    if (last < maxrows || ((p_lbl_3_bss_F0->status & 0x80000000) && (p_lbl_3_bss_F0->status & 0x800000) && lbl_3_bss_F0.duration > 0)) {
        packet2 = lbl_1_rodata_26F8;
        packet2.image = 0xA30D;
        packet2.x = 320.0f;
        packet2.y = 309.0f;
        packet2.z = 85.0f;
        packet2.scale_x = packet2.scale_y = 1.0f;
        packet2.alpha = 1.0f;
        packet2.flags = 10;
        fn_1_51678(&packet2, 0xA30D, 20, 0, 20, 12);
        if ((p_lbl_3_bss_F0->status & 0x80000000) && (p_lbl_3_bss_F0->status & 0x800000) && lbl_3_bss_F0.duration > 0) {
            pulse = lbl_8006D188(182.04444885253906f * (180.0f * ((f32)lbl_3_bss_F0.timer / lbl_3_bss_F0.duration)));
            packet2.scale_x *= 1.0f + 0.5f * pulse;
            packet2.scale_y *= 1.0f + 0.5f * pulse;
            packet2.alpha = 1.0f - 0.5f * pulse;
        }
        fn_1_4F734(&packet2);
    }
    fn_3_2A2F8(552, 25, 5, 15, lbl_1_bss_7F0C0.unk_48F8);
    for (row = 0; row < 7; row++) {
        for (col = 0; col < 7; col++) {
            entry = &lbl_3_bss_2C584[row][col];
            edge = 0;
            id = entry->id;
            enabled = entry->flags >> 31;
            special = (entry->flags >> 27) & 1;
            level = ((fn_3_286BC_F_fn_1_F7C48)fn_1_F7C48)(id);
            icon = 0xA305;
            if (special == 1) level = 0;
            if (fn_1_8D5F0(id) & 0x10000000) icon = 0xA306;
            if (id != -1 && !(entry->flags & 0x40000000)) {
                sx = 74 + col * 82;
                sy = 113 + row * 76;
                if (col == 0) edge = 2;
                if (col == 6) width = 2;
                else if ((v1 == 0 && id == 30) || (v1 == 1 && id == 40)) width = 2;
                else width = 1;
                ((fn_3_286BC_F_fn_3_278F8)fn_3_278F8)(sx, (sy + v3), 90, fn_1_8D640(id), id, enabled, level, special, icon, edge, width);
                if (id == lbl_3_data_C4) {
                    ((fn_3_286BC_F_fn_3_28378)fn_3_28378)(sx, (sy - 10 + v3), 81, 0xA30E);
                }
            }
        }
    }
    fn_3_1C8D0(fn_1_F7EDC(lbl_3_data_C4) != 0 ? lbl_3_data_C4 : -1, 0, 1.0f);
}

#undef SCROLL

static inline void finish_impl(FontDrawPacket *p, FontVertexCallback cb) {
    if (cb) {
        p->vertex_callback = cb;
        p->flags |= 0x4000000;
    }
    p->alpha = 1.0f;
    fn_1_4F734(p);
}

void fn_3_28EBC(s16 arg0, s16 arg1, s16 arg2, u32 arg3, s16 arg4, s16 arg5, u32 arg6, s16 arg7, s16 arg8) {
    FontDrawPacket p;
    FontVertexCallback cb;
    f32 back;
    back = (arg2 - 20);
    cb = fn_3_2406C;
    p = lbl_1_rodata_26F8;
    p.image = arg6;
    p.x = arg0;
    p.y = arg1;
    p.z = arg2;
    p.flags = 10;
    if (fn_3_2406C) {
        p.vertex_callback = cb;
        p.flags |= 0x4000000;
    }
    p.alpha = 1.0f;
    fn_1_4F734(&p);
    if (arg4) {
        p = lbl_1_rodata_26F8;
        p.image = 0x892a;
        p.x = arg0;
        p.y = arg1;
        p.z = arg2 + 1;
        p.flags = 10;
        finish_impl(&p, cb);
    }
    if (arg5) {
        p = lbl_1_rodata_26F8;
        p.image = 0x8908;
        p.x = arg0;
        p.y = arg1;
        p.z = arg2 + 1;
        p.flags = 10;
        p.rotation_z = (lbl_801A66A0 % 360) * 182.04444885253906f;
        p.scale_x = p.scale_y = 1.0f + (0.125f * lbl_8006D188(((lbl_801A66A0 * 2) % 360) * 182.04444885253906f));
        finish_impl(&p, cb);
        p = lbl_1_rodata_26F8;
        p.image = 0x8907;
        p.x = arg0;
        p.y = arg1;
        p.z = back;
        p.flags = 10;
        finish_impl(&p, cb);
    }
    if (arg7) {
        s32 arrow_x;
        p = lbl_1_rodata_26F8;
        arrow_x = arg0;
        p.image = 0x8923;
        p.x = arrow_x - 26;
        if (arg7 > 1) {
            p.image = 0x8922;
            p.x = arrow_x - 28;
        }
        p.y = arg1 - 36;
        p.z = arg2;
        p.flags = 7;
        finish_impl(&p, cb);
    }
    if (arg8) {
        s32 arrow_x;
        p = lbl_1_rodata_26F8;
        arrow_x = arg0;
        p.image = 0x8923;
        p.x = arrow_x + 26;
        if (arg8 > 1) {
            p.image = 0x8922;
            p.x = arrow_x + 28;
        }
        p.y = arg1 - 36;
        p.z = arg2;
        p.flags = 0x80005;
        finish_impl(&p, cb);
    }
}

/* the definition types these u32 but casts each to s16 (all but arg6); retail passes y unextended until the call */

static inline void fn_3_29508_SetViewport(s16 x, s16 y, s16 w, s16 h) {
    lbl_3_bss_A2460.unk_4 = w;
    lbl_3_bss_A2460.unk_0 = x;
    lbl_3_bss_A2460.unk_6 = h;
    lbl_3_bss_A2460.unk_2 = y;
}

#define SCROLL (*(s16 *)((u8 *)&lbl_3_bss_20 + 0xC4))

void fn_3_29508(void) {
    s16 col;
    s16 offset;
    s16 limit;
    s16 sx;
    s16 sy;
    s16 id;
    s16 enabled;
    s32 found;
    CustomizeState *p_lbl_3_bss_F0;
    s16 i;
    u32 flags;
    s16 edge;
    s32 dir;
    s16 step;
    f32 rowh;
    f32 base;
    f32 cur;
    f32 scale;
    f32 h;
    f32 y;
    s16 first, last;
    FontDrawPacket packet2;
    FontDrawPacket packet1;
    s16 width;
    CustomizeGridCell *entry;
    f32 pulse;
    u16 height;

    found = 0;
    i = 0;
    while (i < 41) {
        if ((fn_1_8D5F0(i) & 0x10000000) != 0 && fn_1_F7BE4(i) != 0) {
            found = 1;
            break;
        }
        i++;
    }
    p_lbl_3_bss_F0 = &lbl_3_bss_F0;
    flags = p_lbl_3_bss_F0->status;
    if ((flags & 0x80000000) && (flags & 0x800000)) {
        dir = 1;
        if (p_lbl_3_bss_F0->unk_28 > 0) dir = -1;
        step = dir;
        rowh = 76.0f;
        base = (rowh * step);
        cur = (rowh * (SCROLL - step));
        offset = (cur + (base * ((f32)lbl_3_bss_F0.timer / lbl_3_bss_F0.duration)));
    } else {
        offset = (SCROLL * 76);
    }
    height = fn_1_A5DB0();
    scale = height / 480.0f;
    h = 229.0f;
    y = 74.0f;
    fn_3_29508_SetViewport(0, y * scale, 640, h * scale);
    {
    Vec3 loc_14 = {0.0f, -20.0f, 0.0f};
    packet1 = lbl_1_rodata_26F8;
    packet1.x = 320.0f;
    packet1.y = 308.0f + offset;
    packet1.z = 80.0f;
    packet1.flags = 10;
    lbl_3_bss_241E0.unk_38 = 1;
    lbl_3_bss_241E0.unk_58 = 1;
    lbl_3_bss_241E0.unk_4 = 0.0f;
    lbl_3_bss_241E0.unk_0 = 0.0f;
    lbl_3_bss_241E0.unk_8 = lbl_3_bss_241E0.unk_20;
    lbl_3_bss_241E0.unk_C = lbl_3_bss_241E0.unk_24;
    packet1.flags |= 0x04000000;
    packet1.vertex_callback = fn_3_2406C;
#if VERSION == VERSION_JPN
    fn_1_8D3F8(&lbl_3_bss_241E0, &packet1, fn_3_20748, &loc_14);
#else
    lbl_3_bss_241E0.unk_48 = 1.3333333730697632f;
    fn_1_8D3F8(&lbl_3_bss_241E0, &packet1, fn_3_20748, &loc_14);
#endif
    }
    fn_1_133DBC((void *)1);
    fn_1_134AD4();
    fn_1_13ABA8(TOOLKIT_B_MODE_B);
    fn_1_138120(fn_3_2B750(TOOLKIT_B_MSG(0x2A), lbl_3_bss_F0.language));
    packet2 = lbl_1_rodata_26F8;
    packet2.image = 0x890C;
    packet2.x = 95.0f;
    packet2.y = 16.0f;
    packet2.z = 10.0f;
    fn_1_4F734(&packet2);
    limit = 4;
    if (found == 1) limit = 5;
    fn_3_7A08(&first, &last, 3);
    if (first > 0 || ((p_lbl_3_bss_F0->status & 0x80000000) && (p_lbl_3_bss_F0->status & 0x800000) && lbl_3_bss_F0.duration < 0)) {
        packet2 = lbl_1_rodata_26F8;
        packet2.image = 0x8909;
        packet2.x = 320.0f;
        packet2.y = 69.0f;
        packet2.z = 85.0f;
        packet2.scale_x = packet2.scale_y = 1.0f;
        packet2.alpha = 1.0f;
        packet2.flags = 10;
        fn_1_51678(&packet2, 0x8909, 0, 0, 20, 12);
        if ((p_lbl_3_bss_F0->status & 0x80000000) && (p_lbl_3_bss_F0->status & 0x800000) && lbl_3_bss_F0.duration < 0) {
            pulse = lbl_8006D188(182.04444885253906f * (180.0f * ((f32)lbl_3_bss_F0.timer / lbl_3_bss_F0.duration)));
            packet2.scale_x *= 1.0f + 0.5f * pulse;
            packet2.scale_y *= 1.0f + 0.5f * pulse;
            packet2.alpha = 1.0f - 0.5f * pulse;
        }
        fn_1_4F734(&packet2);
    }
    if (last < limit || ((p_lbl_3_bss_F0->status & 0x80000000) && (p_lbl_3_bss_F0->status & 0x800000) && lbl_3_bss_F0.duration > 0)) {
        packet2 = lbl_1_rodata_26F8;
        packet2.image = 0x8909;
        packet2.x = 320.0f;
        packet2.y = 309.0f;
        packet2.z = 85.0f;
        packet2.scale_x = packet2.scale_y = 1.0f;
        packet2.alpha = 1.0f;
        packet2.flags = 10;
        fn_1_51678(&packet2, 0x8909, 20, 0, 20, 12);
        if ((p_lbl_3_bss_F0->status & 0x80000000) && (p_lbl_3_bss_F0->status & 0x800000) && lbl_3_bss_F0.duration > 0) {
            pulse = lbl_8006D188(182.04444885253906f * (180.0f * ((f32)lbl_3_bss_F0.timer / lbl_3_bss_F0.duration)));
            packet2.scale_x *= 1.0f + 0.5f * pulse;
            packet2.scale_y *= 1.0f + 0.5f * pulse;
            packet2.alpha = 1.0f - 0.5f * pulse;
        }
        fn_1_4F734(&packet2);
    }
    for (i = 0; i < 7; i++) {
        for (col = 0; col < 7; col++) {
            entry = &lbl_3_bss_2C584[i][col];
            edge = 0;
            id = entry->id;
            enabled = entry->flags >> 31;
            if (id != -1 && !(entry->flags & 0x40000000)) {
                sx = 74 + col * 82;
                sy = 113 + i * 76;
                if (col == 0) edge = 2;
                if (col == 6) width = 2;
                else if ((found == 0 && id == 30) || (found == 1 && id == 40)) width = 2;
                else width = 1;
                fn_3_28EBC(sx, sy + offset, 90, id, enabled, 0, 0x8905, edge, width);
                if (id == lbl_3_data_C4) {
                    fn_3_28378(sx, sy + offset, 81, 0x890B);
                }
            }
        }
    }
    fn_3_1C8D0(fn_1_F7BE4(lbl_3_data_C4) != 0 ? lbl_3_data_C4 : -1, 0, 1.0f);
}

#undef SCROLL

/* retail .rodata 0x768-0xD70: the TU's literal pool up to this function's own aggregates, so its constants land at their retail offsets */

/* lbl_3_bss_140 holds 0x81C0-byte records (as in fn_3_0); retail reads these bytes as (base + field) + offset */

#define REC_BYTE(off, field) (*(u8 *)((uintptr_t)&lbl_3_bss_140 + (field) + (off)))

static inline void draw_slot(s16 idx, f32 alpha) {
    s32 off = idx * 0x81C0;
    u32 flags = *(u32 *)((u8 *)&lbl_3_bss_140 + off);
    if (!(flags & 0x80000000)) {
        fn_3_1C278(-1, -1, -1, -1, 0, alpha);
    } else if (!(flags & 0x40000000)) {
        fn_3_1C278(REC_BYTE(off, 0x81A0), -1, -1, -1, 0, alpha);
    } else {
        fn_3_1C278(REC_BYTE(off, 0x81A0), REC_BYTE(off, 0x81A4), REC_BYTE(off, 0x81AC), REC_BYTE(off, 0x81B4), 0, alpha);
    }
}

/* retail keeps the halving multiplies apart from the subtracts (fmuls; fsubs, no fnmsubs) */

void fn_3_29C94(void) {
    s16 *p8;
    CustomizeState *st;
    CustomizeState *st2;
    u32 flags;
    f32 frac, scale, a, b;
    s16 dir;
    s16 m;
    s16 idx;
    FontDrawPacket pkt;

    fn_1_133DBC((void *)1);
    lbl_3_bss_241E0.unk_38 = 0;
    lbl_3_bss_241E0.unk_58 = 0;
    lbl_3_bss_241E0.unk_0 = 0.0f;
    lbl_3_bss_241E0.unk_4 = -98.0f;
    lbl_3_bss_241E0.unk_8 = lbl_3_bss_241E0.unk_20;
    lbl_3_bss_241E0.unk_C = lbl_3_bss_241E0.unk_24;
#if VERSION == VERSION_JPN
    fn_1_8D1EC(&lbl_3_bss_241E0, fn_3_20B3C, p8 = &lbl_3_bss_F0.index);
#else
    lbl_3_bss_241E0.unk_48 = fn_1_A6FE8();
    fn_1_8D1EC(&lbl_3_bss_241E0, fn_3_20B3C, p8 = &lbl_3_bss_F0.index);
#endif
    fn_1_134AD4();
    fn_1_13ABA8(TOOLKIT_B_MODE_A);
    st2 = &lbl_3_bss_F0;
    fn_1_138120(fn_3_2B750(TOOLKIT_B_MSG(43), st2->language));
    flags = *(u32 *)((u8 *)&lbl_3_bss_140 + *p8 * 0x81C0);
    if (!(flags & 0x80000000)) {
        if (lbl_3_bss_F0.unk_C == 1 || ((lbl_3_bss_F0.status & 0x80000000) && (lbl_3_bss_F0.status & 0x10000000))) {
            fn_3_1D338(0);
        }
    } else {
        st = &lbl_3_bss_F0;
        m = st->unk_C;
        if (m == 1 || ((st->status & 0x80000000) && (st->status & 0x10000000))) {
            if (!(flags & 0x40000000)) {
                fn_3_1D338(2);
            } else {
                fn_3_1D338(1);
            }
        } else if (m == 2) {
            s16 ids[2] = {2, 1};
            fn_1_49410();
            fn_1_495C8(1);
            fn_1_496FC(320.0f, 240.0f);
            {
                FontColor c = {0xFF, 0x00, 0x00, 0x00};
                fn_1_49514(&c);
            }
            fn_1_4AE0C(fn_3_2B750(0, st2->language));
            {
                FontColor c = {0xFF, 0xFF, 0xFF, 0x00};
                fn_1_49514(&c);
            }
            for (m = 0; m <= 1; m++) {
                {
                    FontColor c = {0xFF, 0xFF, 0xFF, 0x00};
                    fn_1_49514(&c);
                }
                if (lbl_3_bss_F0.choice[st->unk_C] == m) {
                    FontColor c = {0x00, 0xFF, 0x00, 0x00};
                    fn_1_49514(&c);
                }
                fn_1_4AE0C(fn_3_2B750(ids[m], st2->language));
                {
                    FontColor c = {0xFF, 0xFF, 0xFF, 0x00};
                    fn_1_49514(&c);
                }
            }
        }
    }
    pkt = lbl_1_rodata_26F8;
    pkt.image = 0x890C;
    pkt.x = 95.0f;
    pkt.y = 16.0f;
    pkt.z = 10.0f;
    fn_1_4F734(&pkt);
    scale = fn_1_A5DB0() / 480.0f;
    st = &lbl_3_bss_F0;
    frac = PPC_FABS((f32)(st->duration - st->timer)) / 90.0;
    a = PPC_FABS(lbl_8006D188((s32)(182.04444885253906f * (180.0f * frac)) + 0x4000));
    b = PPC_FABS(lbl_8006D188(182.04444885253906f * (90.0f * frac)));
    lbl_3_bss_A248C.unk_4 = 640;
    lbl_3_bss_A248C.unk_0 = 320.0f - lbl_3_bss_A248C.unk_4 / 2.0f;
    lbl_3_bss_A248C.unk_6 = 100.0f * a;
    lbl_3_bss_A248C.unk_2 = (362.0f - lbl_3_bss_A248C.unk_6 / 2.0f) * scale;
    if ((lbl_3_bss_F0.status & 0x80000000) && (lbl_3_bss_F0.status & 0x40000000)) {
        dir = 1;
        idx = *p8;
        if (st->duration > st->timer) {
            dir = -1;
        }
        idx = (idx + dir + 4) % 4;
        fn_3_0(idx);
        draw_slot(idx, b);
        fn_3_0(*p8);
        draw_slot(*p8, 1.0f - b);
    } else {
        draw_slot(*p8, 1.0f);
    }
}

#undef REC_BYTE

void fn_3_2A2F8(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4) {
    s32 digit;
    s32 value;
    FontDrawPacket loc_8;

    if (arg4 < 0) {
        value = 0;
    } else {
        value = 0x1869F;
        if (arg4 <= 0x1869F) {
            value = arg4;
        }
    }
    if (lbl_3_bss_24370 - 1 > value) {
        value = lbl_3_bss_24370 - 1;
    }
    lbl_3_bss_24370 = value;

    loc_8 = lbl_1_rodata_26F8;
    loc_8.image = 0xA302;
    loc_8.x = (arg0 - 0x32);
    loc_8.y = arg1;
    loc_8.z = (arg2 - 1);
    fn_1_4F734(&loc_8);

    loc_8 = lbl_1_rodata_26F8;
    loc_8.image = 0xA311;
    loc_8.x = (arg0 - 0x3F);
    loc_8.y = (arg1 - 0xF);
    loc_8.z = arg2;
    fn_1_4F734(&loc_8);

    digit = lbl_3_bss_24370 % 10;
    loc_8 = lbl_1_rodata_26F8;
    loc_8.image = 0xA300;
    loc_8.x = ((((arg3 * 3) + arg0) + (3)));
    loc_8.y = arg1;
    loc_8.z = (arg2 - 2);
    fn_1_51564(0, 0, 0x10, 0x14, 0xA, 1);
    fn_1_5158C(&loc_8, loc_8.image, (digit % 10), (digit / 10));
    fn_1_4F734(&loc_8);

    digit = (lbl_3_bss_24370 / 10) % 10;
    loc_8 = lbl_1_rodata_26F8;
    loc_8.image = 0xA300;
    loc_8.x = ((((arg3 * 2) + arg0) + (3)));
    loc_8.y = arg1;
    loc_8.z = (arg2 - 2);
    fn_1_51564(0, 0, 0x10, 0x14, 0xA, 1);
    fn_1_5158C(&loc_8, loc_8.image, (digit % 10), (digit / 10));
    fn_1_4F734(&loc_8);

    digit = (lbl_3_bss_24370 / 100) % 10;
    loc_8 = lbl_1_rodata_26F8;
    loc_8.image = 0xA300;
    loc_8.x = (((((arg0) + arg3)) + (3)));
    loc_8.y = arg1;
    loc_8.z = (arg2 - 2);
    fn_1_51564(0, 0, 0x10, 0x14, 0xA, 1);
    fn_1_5158C(&loc_8, loc_8.image, (digit % 10), (digit / 10));
    fn_1_4F734(&loc_8);

    digit = (lbl_3_bss_24370 / 1000) % 10;
    loc_8 = lbl_1_rodata_26F8;
    loc_8.image = 0xA300;
    loc_8.x = (arg0 + 3);
    loc_8.y = arg1;
    loc_8.z = (arg2 - 2);
    fn_1_51564(0, 0, 0x10, 0x14, 0xA, 1);
    fn_1_5158C(&loc_8, loc_8.image, (digit % 10), (digit / 10));
    fn_1_4F734(&loc_8);

    digit = (lbl_3_bss_24370 / 10000) % 10;
    loc_8 = lbl_1_rodata_26F8;
    loc_8.image = 0xA300;
    loc_8.x = ((arg0 - arg3) + 3);
    loc_8.y = arg1;
    loc_8.z = (arg2 - 2);
    fn_1_51564(0, 0, 0x10, 0x14, 0xA, 1);
    fn_1_5158C(&loc_8, loc_8.image, (digit % 10), (digit / 10));
    fn_1_4F734(&loc_8);
}

/* Shared retail literal-pool layout. */

/* These u32 tables hold IEEE-754 literal-pool bits, not addresses. */

static void fn_3_2AAF4_frame(FontDrawPacket *packet, s32 selected) {
    packet->scale_x *= 56.350002f;
    packet->scale_y *= 9.45f;
    packet->flags = 10;
    if (selected) {
        packet->color.r = (40.0f + (40.0f * lbl_8006D188(16384.0f + 65536.0f * (lbl_801A66A8 % 60) / 60.0f)));
        packet->color.g = (80.0f + (80.0f * lbl_8006D188(16384.0f + 65536.0f * (lbl_801A66A8 % 60) / 60.0f)));
        packet->color.b = (80.0f + (80.0f * lbl_8006D188(16384.0f + 65536.0f * (lbl_801A66A8 % 60) / 60.0f)));
    } else {
        packet->color = (GXColor){0, 0, 0, 0};
    }
}

void fn_3_2AAF4(void) {
    FontDrawPacket sprite;
    FontDrawPacket frame;
    s16 i;
    s16 language;

    language = lbl_3_bss_F0.language;
    sprite = lbl_1_rodata_26F8;
    sprite.image = 0xA310;
    sprite.x = 63.0f;
    sprite.y = 17.0f;
    sprite.z = 10.0f;
    fn_1_4F734(&sprite);
    fn_3_2A2F8(552, 25, 5, 15, lbl_1_bss_7F0C0.unk_48F8);
    for (i = 0; i < 3; i++) {
        s32 selected = lbl_3_bss_20844 == i ? 1 : 0;
        u32 icons[3] = {0xA309, 0xA307, 0xA308};
        u32 titles[3] = {0xA31C, 0xA318, 0xA31A};
        u32 glows[3] = {0xA31D, 0xA319, 0xA31B};

        frame = lbl_1_rodata_26F8;
        frame.image = 0xA31E;
        frame.x = 317.0f;
        frame.y = (s16)(138 + i * 98);
        frame.z = 200.0f;
        fn_3_2AAF4_frame(&frame, selected);
        frame.alpha = 0.5f;
        fn_1_4F734(&frame);

        frame = lbl_1_rodata_26F8;
        frame.image = 0xA30A;
        frame.x = 317.0f;
        frame.y = (s16)(138 + i * 98);
        frame.z = 199.0f;
        frame.flags = 10;
        fn_1_50A90(&frame, 30, 28, 460, 84);

        sprite = lbl_1_rodata_26F8;
        sprite.image = 0xA320;
        sprite.x = 131.0f;
        sprite.y = 112 + i * 98;
        sprite.z = 190.0f;
        fn_1_50164(&sprite, 72.0f, 54.0f, 8.0f, 8.0f);

        sprite = lbl_1_rodata_26F8;
        sprite.image = icons[i];
        sprite.x = 167.0f;
        sprite.y = 139 + i * 98;
        sprite.z = 180.0f;
        sprite.flags = 10;
        fn_1_4F734(&sprite);

        sprite = lbl_1_rodata_26F8;
        sprite.image = titles[i];
        sprite.x = 211.0f;
        sprite.y = 119 + i * 98;
        sprite.z = 190.0f;
        fn_1_4F734(&sprite);

        sprite = lbl_1_rodata_26F8;
        sprite.image = glows[i];
        sprite.x = 211.0f;
        sprite.y = 119 + i * 98;
        sprite.z = 190.1f;
        sprite.color = (GXColor){255, 242, 0, 255};
        sprite.alpha = 0.5f;
        fn_1_4F734(&sprite);

        fn_1_49410();
        fn_1_496FC(211.0f, 149 + i * 98);
        fn_1_4954C(190.0f);
#if VERSION == VERSION_JPN
        fn_1_4955C(0.5f, 0.5f);
#else
        switch (lbl_3_bss_F0.language) {
        default:
        case 5:
            fn_1_4955C(0.5f, 0.5f);
            break;
        case 0:
            fn_1_49590(0.5f);
            fn_1_4966C(-2.0f, 0.0f);
            fn_1_4955C(0.4862745f, 0.6117647f);
            break;
        }
#endif
        switch (i) {
        case 0: TOOLKIT_B_PRINT(fn_3_2B750(18, language), 322.0f); break;
        case 1: TOOLKIT_B_PRINT(fn_3_2B750(19, language), 322.0f); break;
        case 2: TOOLKIT_B_PRINT(fn_3_2B750(20, language), 322.0f); break;
        }
    }
    fn_1_133DBC((void *)1);
    fn_1_134AD4();
    fn_1_13ABA8(TOOLKIT_B_MODE_A);
}

#define clamp(value, min, max) ((value) < (min) ? (min) : (value) > (max) ? (max) : (value))

void fn_3_2B268(void) {
    f32 v0;
    f32 v1;
    f32 v3;
    f64 v4;
    f32 v5;
    f32 v6;
    f32 v7;
    f64 v8;
    u32 v9;
    f32 v10;
    GXColor loc_C;
    FontDrawPacket loc_68;
    FontDrawPacket loc_10;
    s16 loc_A;
    s16 loc_8;
    f32 t1;
    f32 width;
    f32 half;
    f32 center;
    f32 fade;
    f32 time;
    fn_1_133DBC((void *)1);
    lbl_3_bss_241E0.unk_38 = 0;
    lbl_3_bss_241E0.unk_58 = 0;
    lbl_3_bss_241E0.unk_0 = 0.0f;
    lbl_3_bss_241E0.unk_4 = -71.0f;
    lbl_3_bss_241E0.unk_8 = lbl_3_bss_241E0.unk_20;
    lbl_3_bss_241E0.unk_C = lbl_3_bss_241E0.unk_24;
#if VERSION == VERSION_JPN
#else
    t1 = fn_1_A6FE8();
    lbl_3_bss_241E0.unk_48 = t1;
#endif
    fn_1_8D1EC(&lbl_3_bss_241E0, fn_3_1EFE4, (void *)0);
    fn_3_2A2F8(552, 25, 5, 15, lbl_1_bss_7F0C0.unk_48F8);
#if VERSION == VERSION_JPN
    if (lbl_3_bss_7E23C > 5) {
#endif
    v4 = 4503601774854144.0;
    v5 = 5.0f;
    v6 = (v5 / lbl_3_bss_7E23C);
    v7 = clamp(v6, 0.0f, 1.0f);
    fn_3_7A08(&loc_A, &loc_8, 5);
    v8 = 4503601774854144.0;
    v0 = (loc_A + loc_8);
    v1 = 0.5f;
    v10 = ((v0 * v1) / (lbl_3_bss_7E23C - 1.0f));
    loc_10 = lbl_1_rodata_26F8;
    v3 = 7.0f;
    loc_10.image = 0x8921;
    loc_10.x = 594.0f;
    loc_10.y = 250.0f;
    loc_10.z = 10.0f;
    loc_10.flags = 6;
    fn_1_50190(&loc_10, 16.0f, 152.0f, v3, v3, 23.0f, v3);
    width = 124.0f * clamp(v7, 0.0f, 1.0f);
    loc_10 = lbl_1_rodata_26F8;
    loc_10.image = 0x8902;
    loc_10.x = 594.0f;
    center = clamp(24.0f + (124.0f * clamp(v10, 0.0f, 1.0f)),
                   24.0f + (half = (width * (v0 = 0.5f))), 148.0f - half);
    loc_10.y = 250.0f + center;
    loc_10.z = 9.0f;
    loc_10.flags = 10;
    v3 = 5.0f;
    fn_1_50164(&loc_10, 12.0f, width, v3, v3);
#if VERSION == VERSION_JPN
    }
#endif
    fn_3_225F8(303, 326, 200);
    fn_1_134AD4();
    fn_1_13ABA8(TOOLKIT_B_MODE_A);
    loc_68 = lbl_1_rodata_26F8;
    loc_68.image = 0xA310;
    loc_68.x = 63.0f;
    loc_68.y = 16.0f;
    loc_68.z = 10.0f;
    fn_1_4F734(&loc_68);
    if (lbl_3_bss_7E23C == 0) {
        fade = 1.0f;
        v9 = lbl_801A66C0[0];
        if (v9 < 25) {
            time = v9 / 25.0f;
            v1 = fade - time;
            fn_1_54278((s32)((320.0f * v1) * v1), 0);
            fade = time * time;
        } else {
            fn_1_54278(0, 0);
        }
        fn_1_5428C(fade);
        loc_C = (GXColor){0xFF, 0xFF, 0xFF, 0xFF};
        fn_1_53BD8(&loc_C, 320.0f, 240.0f, 300.0f, 100.0f, 0.1f);
        fn_1_49410();
        fn_1_495FC();
        fn_1_495B0(0x80000000);
        fn_1_4965C(2);
        fn_1_495C8(9);
        fn_1_496FC(320.0f, 240.0f);
        fn_1_4954C(0.001f);
        fn_1_495A0(fade);
        v1 = 0.75f;
        fn_1_4955C(v1, v1);
        fn_1_4AE0C(fn_3_2B750(TOOLKIT_B_MSG(50), lbl_3_bss_F0.language));
        fn_1_54278(0, 0);
    }
}

#undef clamp

char *fn_3_2B750(s16 message, s16 language) {
    return lbl_3_data_4648[message].text[language];
}

// fn_3_2B774: empty in retail (single blr).

void fn_3_2B774(void) {
}


/* Pulsing colour channel: base + base * sin(phase of a 60-frame cycle). */

/* Unknown retail object: .rodata 0xE10 is a zero colour that no code in this TU reads. */
const GXColor lbl_3_rodata_E10 = {0, 0, 0, 0};

#define PULSE(base) \
    ((base) + ((base) * lbl_8006D188(16384.0f + 65536.0f * (lbl_801A66A8 % 60) / 60.0f)))

void fn_3_2B778(s32 x, s32 y, s16 z, s16 idx, s32 selected) {
    s16 sel;
    s16 bx;
    s16 by;
    FontDrawPacket pkt;

    bx = x - 90;
    by = y - 112;
    if (fn_1_B7C00() != 0) {
        return;
    }
    pkt = lbl_1_rodata_26F8;
    pkt.image = 18;
    pkt.x = (s16)x;
    pkt.y = (s16)y;
    pkt.z = z;
    pkt.flags = 10;
    if (selected == 1) {
        pkt.color.r = PULSE(40.0f);
        pkt.color.g = PULSE(80.0f);
        pkt.color.b = PULSE(80.0f);
    } else {
        pkt.color = (GXColor){0, 0, 0, 0};
    }
    pkt.alpha = 0.5f;
    pkt.scale_x = 20.0f;
    pkt.scale_y = 27.0f;
    fn_1_4F734(&pkt);

    {
    s16 zz;
    pkt = lbl_1_rodata_26F8;
    zz = z;
    pkt.image = 0xA109;
    pkt.x = (s16)x;
    pkt.y = (s16)y;
    pkt.z = zz - 1;
    pkt.flags = 10;
    fn_1_50A90(&pkt, 30, 28, 180, 224);

    pkt = lbl_1_rodata_26F8;
    sel = idx;
    switch (sel) {
    case 0:
        pkt.image = 0x8506;
        break;
    case 1:
        pkt.image = 0x8504;
        break;
    case 2:
        pkt.image = 0x8508;
        break;
    default:
        pkt.image = 0x8506;
        break;
    }
    pkt.x = bx + 90;
    pkt.y = by + 53;
    pkt.z = zz - 3;
    pkt.flags = 10;
    fn_1_4F734(&pkt);

    pkt = lbl_1_rodata_26F8;
    switch (sel) {
    case 0:
        pkt.image = 0x8507;
        break;
    case 1:
        pkt.image = 0x8505;
        break;
    case 2:
        pkt.image = 0x8509;
        break;
    default:
        pkt.image = 0x8507;
        break;
    }
    pkt.x = bx + 90;
    pkt.y = by + 53;
    pkt.z = zz - 2;
    pkt.color = (GXColor){255, 208, 0, 0};
    pkt.flags = 10;
    pkt.alpha = 0.5f;
    fn_1_4F734(&pkt);

#if VERSION != VERSION_JPN
    if (lbl_3_bss_F0.language == 5)
#endif
    {
        fn_1_49410();
        fn_1_495FC();
        fn_1_495B0(0x80000000);
        fn_1_4965C(2);
        fn_1_495C8(9);
        fn_1_4955C(0.5f, 0.5f);
        fn_1_496FC(bx + 90, by + 92);
        fn_1_4954C(zz - 2);
        switch (sel) {
        case 0:
            fn_1_4AE0C(lbl_3_data_4648[TOOLKIT_B_MSG(46)].text[lbl_3_bss_F0.language]);
            break;
        case 1:
            fn_1_4AE0C(lbl_3_data_4648[TOOLKIT_B_MSG(47)].text[lbl_3_bss_F0.language]);
            break;
        case 2:
            fn_1_4AE0C(lbl_3_data_4648[TOOLKIT_B_MSG(48)].text[lbl_3_bss_F0.language]);
            break;
        default:
            fn_1_4AE0C(lbl_3_data_4648[TOOLKIT_B_MSG(46)].text[lbl_3_bss_F0.language]);
            break;
        }
    }

    pkt = lbl_1_rodata_26F8;
    switch (sel) {
    case 0:
        pkt.image = 0x8501;
        break;
    case 1:
        pkt.image = 0x8500;
        break;
    case 2:
        pkt.image = 0x8502;
        break;
    default:
        pkt.image = 0x8501;
        break;
    }
    pkt.x = bx + 90;
    pkt.y = by + 154;
    pkt.z = zz - 3;
    pkt.flags = 10;
    fn_1_4F734(&pkt);

    pkt = lbl_1_rodata_26F8;
    pkt.image = 12;
    pkt.x = bx + 90;
    pkt.y = by + 154;
    pkt.z = zz - 2;
    pkt.flags = 10;
    fn_1_50164(&pkt, 136.0f, 100.0f, 8.0f, 8.0f);
    }
}


#undef PULSE

void fn_3_2BFB4(void) {
#if VERSION != VERSION_JPN
    char text[0x108];
#endif
    FontDrawPacket packet;
#if VERSION != VERSION_JPN
    u8 buttons;
#endif

    fn_1_133DBC((void *)1);
    fn_1_134AD4();
    fn_1_13ABA8(0);
    packet = lbl_1_rodata_26F8;
    packet.image = 0x8503;
    packet.x = 167.0f;
    packet.y = 38.0f;
    packet.z = 10.0f;
    packet.flags = 10;
    fn_1_4F734(&packet);
    fn_1_13ABA8(TOOLKIT_B_MODE_A);
#if VERSION == VERSION_JPN
    /* "Accessing the Memory Card." */
    fn_1_138120("\203\201\203\202\203\212\201[\203J\201[\203h\202\311\203A\203N\203Z\203X\222\206\202\305\202\267\201B   ");
#else
    if (lbl_801A66B4 == 0) {
        buttons = fn_1_B7C00();
        if (buttons & 1) {
            sprintf(text, "%s %s", fn_3_2B750(52, lbl_801A66B4), fn_3_2B750(53, lbl_801A66B4));
        } else if (buttons & 2) {
            sprintf(text, "%s %s", fn_3_2B750(52, lbl_801A66B4), fn_3_2B750(54, lbl_801A66B4));
        } else {
            sprintf(text, "%s.", lbl_3_data_4648[52].text[(s16)lbl_801A66B4]);
        }
    } else {
        sprintf(text, "%s.", fn_3_2B750(52, lbl_801A66B4));
    }
    fn_1_138120(text);
#endif
}


void fn_3_2C164(void) {
    FontDrawPacket packet;
    s16 x;
    s16 i;

    for (i = 0, x = 128; i < 3; i++) {
        fn_3_2B778(x, 236, 10, i, lbl_3_bss_F0.unk_4 == i);
        x += 192;
    }
    fn_1_133DBC((void *)1);
    fn_1_134AD4();
    fn_1_13ABA8(TOOLKIT_B_MODE_A);
    packet = lbl_1_rodata_26F8;
    packet.image = 0x8503;
    packet.x = 167.0f;
    packet.y = 38.0f;
    packet.z = 10.0f;
    packet.flags = 10;
    fn_1_4F734(&packet);
    fn_1_138120(fn_3_2B750(TOOLKIT_B_MSG(49), lbl_3_bss_F0.language));
}

/* Fade level of the machine view, 0 to 15, from the negated frame counter. */
static s32 toolkit_b_fade(void) {
    return CLAMP(-lbl_3_bss_A2494, 0, 15);
}

static inline void fn_3_2C290_place(Vec3 *pos) {
    f32 angle;
    s16 deg;

    deg = 0; /* retail wraps the fixed angle at run time */
    deg %= 360;
    pos->y = 0.0f;
    angle = 182.04445f * deg;
    {
        f32 radius;
        f32 sine = lbl_8006D188(angle);
        radius = 5.2117648f;
        radius = -radius;
        pos->x = radius * sine;
        pos->z = radius * lbl_8006D188((s32)angle + 0x4000);
    }
    lbl_8006DCA4();
    pos->y -= 0.5f;
    lbl_8006E0A4(pos);
}

/* file-scope objects of the retail TU, in retail order: MWCC addresses them off one section base */

void fn_3_2C290(fn_3_2C290_Arg *arg0) {
    fn_3_2C290_Mtx mtx;
    fn_3_2C290_Entry *entry;
    fn_3_2C290_Model *model;
    s16 i;
    Vec3 pos;
    fn_3_2C290_Racer *racer;

    racer = arg0->racer;
    fn_8006F038((Vec3 *)&lbl_3_bss_A2498, (Vec3 *)&lbl_3_bss_A24A4, 0);
    lbl_8006DCDC();

    toolkit_b_turn_light();

    fn_3_2C290_place(&pos);
    mathutil_mtxA_rotate_y(182.04445f * (360 - lbl_801A66A0 % 360));

    fn_80077B04(1.0f - toolkit_b_fade() / 15.0f);

    if (lbl_3_bss_A2494 >= -1) {
        model = *(*(fn_3_2C290_V_lbl_1_bss_38460 *)&lbl_1_bss_38460).holder->model;
        entry = model->entries;
        for (i = 0; i < model->count; i++, entry++) {
            if (entry->flags & 0x20000) {
                fn_1_56018(1);
                lbl_8006D784(lbl_801A6D00->unk_60);
                lbl_801A6D00->unk_60[0][3] = 1.0f - lbl_8006D188((s32)(182.04445f * (lbl_801A66A0 % 180)) + 0x4000);
                fn_1_560F0(0, lbl_801A6D00->unk_60);
            }
        }
        fn_80072558();
        fn_1_55210(model);
    }

    fn_80077B04(1.0f);
    lbl_8006DCA4();
    lbl_8006E0A4(&pos);
    if (racer->flags & 0x04000000) {
        mathutil_mtxA_rotate_y(182.04445f * (lbl_801A66A0 % 360));
        lbl_8006DB74(&mtx);
        fn_1_14E2DC(racer->unk_3A0, 0, 1.0f);
        lbl_8006DBAC(&mtx);
        fn_1_FCFA4(arg0);
    } else {
        mathutil_mtxA_rotate_y(182.04445f * (lbl_801A66A0 % 360));
        fn_1_870BC(racer, 0, racer, 0, 4, 1.0f);
        fn_1_FCFA4(arg0);
    }
}

void fn_3_2C73C(void *arg0, fn_3_2C73C_Obj **ctx, Vec3 a, Vec3 b, S16Vec3 src, f32 value, f32 max) {
    fn_3_2C73C_Obj *obj;
    f32 t;
    f32 ratio;
    f32 inv;

    obj = *ctx;

    t = CLAMP(value, 0.0f, max);
    ratio = t / max;
    inv = 1.0f - ratio;
    lbl_3_bss_A24B0 = src;
    lbl_3_bss_A2498.x = a.x * inv + b.x * ratio;
    lbl_3_bss_A2498.y = a.y * inv + b.y * ratio;
    lbl_3_bss_A2498.z = a.z * inv + b.z * ratio;
    lbl_3_bss_A24A4 = (Vec3){0.0f, 0.0f, 0.0f};
    lbl_3_bss_A2494 = t;
    lbl_3_bss_241E0.unk_38 = 0;
    lbl_3_bss_241E0.unk_58 = 0;

    lbl_3_bss_241E0.unk_0 = 14.0f * CLAMP(t, 0.0f, 10.0f);
    lbl_3_bss_241E0.unk_4 = -99.0f + 4.3f * CLAMP(t, 0.0f, max);

    if (obj->flags & 0x04000000) {
        fn_1_151BDC(arg0);
    }
    fn_1_8D1EC(&lbl_3_bss_241E0, fn_3_2C290, ctx);
}
