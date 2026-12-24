#include "types.h"
#include "msl/string.h"

typedef struct RNAResource {
    s32 used;
    u32 buffer; /* ARAM address >> 1 */
    u32 size;
} RNAResource;

u32 RNARES_GetBufSize(RNAResource *resource) {
    if (resource == NULL) {
        return 0;
    }
    return resource->size;
}

extern u32 ARAlloc(u32 length);
extern u32 ARFree(u32 *length);
extern void RNAERR_CallErrFunc(const char *message);
/* Zero-initialized, so -sdata 0 keeps them in .bss ahead of the handle table, in this order. */
u32 rnares_init_cnt = 0;   /* RNARES_Init reference count */
u32 rnares_user_area = 0;   /* nonzero: the caller supplied the ARAM area */
u32 rnares_num_buffers = 0;   /* number of buffers */
u32 rnares_area_size = 0;   /* ARAM area size */
u32 rnares_area_address = 0;   /* ARAM area address */
RNAResource rnares_obj[32];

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
        if (rnares_obj[i].used == 0) {
            break;
        }
    }
    if (i == 32) {
        RNAERR_CallErrFunc("E1070313:Not enough RNARES handle.\n");
        return 0;
    }
    resource = &rnares_obj[i];
    resource->used = 1;
    return resource;
}

void RNARES_Finish(void) {
    u32 length;
    int i;

    if (--rnares_init_cnt == 0) {
        for (i = 0; i < 32; i++) {
            if (rnares_obj[i].used == 1) {
                RNARES_Destroy(&rnares_obj[i]);
            }
        }
        memset(rnares_obj, 0, sizeof(rnares_obj));
        if (rnares_user_area == 0) {
            ARFree(&length);
            if (length != rnares_area_size) {
                RNAERR_CallErrFunc("E1090601:Free area other than ADX buffer.\n");
            }
            rnares_num_buffers = 0;
            rnares_area_size = 0;
            rnares_area_address = 0;
        }
    }
}

void RNARES_Init(void) {
    int i;
    RNAResource *resource;

    if (rnares_init_cnt == 0) {
        if (rnares_user_area == 0) {
            rnares_num_buffers = 32;
            rnares_area_size = 0x40000;
            rnares_area_address = ARAlloc(0x40000);
        }
        memset(rnares_obj, 0, sizeof(rnares_obj));
        for (i = 0; i < rnares_num_buffers; i++) {
            resource = &rnares_obj[i];
            resource->buffer = (rnares_area_address + i * 0x2000U) >> 1;
            resource->size = 0x1000;
        }
    }
    rnares_init_cnt++;
}
