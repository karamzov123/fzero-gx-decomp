#include "types.h"

u32 RNARES_GetBufSize(u32 arg0) {
    u32 v0;
    v0 = arg0;
    if (arg0 == 0) {
    v0 = 0;
    return v0;
    }
    v0 = *(u32 *)((u8 *)v0 + 8);
    return v0;
}

typedef struct RNAResource {
    s32 used;
    u32 buffer; /* ARAM address >> 1 */
    u32 size;
} RNAResource;

extern u32 ARAlloc(u32 length);
extern u32 ARFree(u32 *length);
extern void RNAERR_CallErrFunc(const char *message);
extern void *memset(void *, int, u32);

/* Zero-initialized, so -sdata 0 keeps them in .bss ahead of the handle table, in this order. */
u32 lbl_80192BD0 = 0;   /* RNARES_Init reference count */
u32 lbl_80192BD4 = 0;   /* nonzero: the caller supplied the ARAM area */
u32 lbl_80192BD8 = 0;   /* number of buffers */
u32 lbl_80192BDC = 0;   /* ARAM area size */
u32 lbl_80192BE0 = 0;   /* ARAM area address */
RNAResource lbl_80192BE4[32];

int RNARES_GetBuf(RNAResource *resource) {
    if (resource == 0) {
        return 0;
    }
    return resource->buffer;
}

void RNARES_Destroy(RNAResource *resource) {
    if (resource == 0) {
        return;
    }
    resource->used = 0;
}

RNAResource *RNARES_Create(void) {
    int i;
    RNAResource *resource;
    for (i = 0; i < 32; i++) {
        if (lbl_80192BE4[i].used == 0) {
            break;
        }
    }
    if (i == 32) {
        RNAERR_CallErrFunc("E1070313:Not enough RNARES handle.\n");
        return 0;
    }
    resource = &lbl_80192BE4[i];
    resource->used = 1;
    return resource;
}

void RNARES_Finish(void) {
    u32 length;
    int i;

    if (--lbl_80192BD0 == 0) {
        for (i = 0; i < 32; i++) {
            if (lbl_80192BE4[i].used == 1) {
                RNARES_Destroy(&lbl_80192BE4[i]);
            }
        }
        memset(lbl_80192BE4, 0, sizeof(lbl_80192BE4));
        if (lbl_80192BD4 == 0) {
            ARFree(&length);
            if (length != lbl_80192BDC) {
                RNAERR_CallErrFunc("E1090601:Free area other than ADX buffer.\n");
            }
            lbl_80192BD8 = 0;
            lbl_80192BDC = 0;
            lbl_80192BE0 = 0;
        }
    }
}

/* WARNING: compiler-diff device, not original code: opt_propagation off and the fzgx_value
 * carrier keep the 0x1000 store in its own register. */
#pragma opt_propagation off
void RNARES_Init(void) {
    u32 off;
    u32 fzgx_value;
    u32 addr;
    if (lbl_80192BD0 == 0) {
        u32 i;
        u32 n;
        u32 base;
        RNAResource *e;
        if (lbl_80192BD4 == 0) {
            lbl_80192BD8 = 32;
            lbl_80192BDC = 0x40000;
            lbl_80192BE0 = ARAlloc(0x40000);
        }
        memset(lbl_80192BE4, 0, sizeof(lbl_80192BE4));
        n = lbl_80192BD8;
        base = lbl_80192BE0;
        off = 0;
        e = lbl_80192BE4;
        i = 0;
        for (; n > i; n--) {
            addr = base + off;
            e->buffer = addr >> 1;
            fzgx_value = 0x1000;
            e->size = fzgx_value;
            off += 0x2000;
            e++;
        }
    }
    lbl_80192BD0++;
}
#pragma opt_propagation reset
