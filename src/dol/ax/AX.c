#include <types.h>
#include <dolphin/os/OSInterrupt.h>
#include "types.h"

u8 lbl_801A6AB0[8];
u8 lbl_801A6AA8[8];
u8 lbl_801A6AA0[8];
u8 lbl_801A6A98[8];
u8 lbl_801A6A90[8];
u8 lbl_801A6A88[8];
u8 lbl_801A6A80[8];
u8 lbl_801A6A78[8];
u8 lbl_801A6A70[8];
u8 lbl_801A6A68[8];
u8 lbl_801A6A60[8];
u8 lbl_801A6A58[8];
u8 lbl_801A6A50[8];
u8 lbl_801A6A48[8];
u8 lbl_801A6A40[8];
u8 lbl_801A6A38[8];
u8 lbl_801A6A30[8];
u8 lbl_801A6A28[8];

void fn_80020724(void) {
    lbl_801A6AB0[0] = 0;
    lbl_801A6AB0[0] = 0;
    lbl_801A6AA8[0] = 0;
    lbl_801A6AA0[0] = 0;
    lbl_801A6A98[0] = 0;
    lbl_801A6A90[0] = 0;
    lbl_801A6A88[0] = 0;
    lbl_801A6A80[0] = 0;
    lbl_801A6A78[0] = 0;
    lbl_801A6A70[0] = 0;
    lbl_801A6A68[0] = 0;
    lbl_801A6A60[0] = 0;
    lbl_801A6A58[0] = 0;
    lbl_801A6A50[0] = 0;
    lbl_801A6A48[0] = 0;
    lbl_801A6A40[0] = 0;
    lbl_801A6A38[0] = 0;
    lbl_801A6A30[0] = 0;
    lbl_801A6A28[0] = 0;
}

extern u32 OSRegisterVersion(u32);
extern u32 fn_80020874(u32);
extern u32 fn_80020D58(u32);
extern u32 fn_800218EC(u32);
extern u32 fn_80021C7C(u32);
extern u32 fn_80022420(u32);
extern u32 fn_80022EA4(u32);
extern u32 lbl_801A64E8;

u32 fn_80020778(void) {
    u32 t0, t1, t2, t3, t4, t5;
    t0 = OSRegisterVersion(lbl_801A64E8);
    t1 = fn_80020874(t0);
    t2 = fn_80022EA4(t1);
    t3 = fn_80022420(t2);
    t4 = fn_80020D58(t3);
    t5 = fn_800218EC(t4);
    return fn_80021C7C(t5);
}

extern void fn_80020928(void);
extern void fn_800230A0(void);
extern void fn_8002244C(void);
extern void fn_80020E3C(void);
extern void fn_80021910(void);
extern void fn_80021FBC(void);

void fn_800207B4(void) {
    fn_80020928();
    fn_800230A0();
    fn_8002244C();
    fn_80020E3C();
    fn_80021910();
    fn_80021FBC();
}

extern u32 lbl_8015D100[32];

u32 fn_800207E8(u32 index) {
    return lbl_8015D100[index];
}

typedef struct Node Node;
struct Node {
    u32 unk_00;
    u32 unk_04;
    u32 unk_08;
    u32 unk_0c;
    void (*callback)(Node *);
};

extern Node *fn_80020A0C(void);
extern void fn_80020A28(Node *);
extern void fn_800209DC(Node *);

void fn_80020800(void) {
    Node *node;

    node = fn_80020A0C();
    while (node != 0) {
        if (node->unk_0c != 0) {
            if (node->callback != 0) {
                node->callback(node);
            }
            fn_80020A28(node);
            fn_800209DC(node);
        }
        node = fn_80020A0C();
    }
}
