#include "types.h"
#include "rel/main_rel/globals.h"
#include "rel/main_rel/alloc.h"
#include "rel/main_rel/heap.h"
#define LiveCamera _cam_LiveCamera
#define live_camera _cam_live_camera
#include "rel/main_rel/camera.h"
#undef LiveCamera
#undef live_camera

extern void OSPanic(const char *file, int line, const char *msg, ...);
extern void fn_80009AA8(int heap, void *ptr, const char *file, int line);
extern u32 fn_1_435C(u32 value);
extern void fn_1_426C(s16 value);
u32 lbl_1_bss_F60[2];
extern s32 memcmp(Obj_1_bss_7AC20 *, u32 *, u32);
extern u32 lbl_801A6410;
extern u32 fn_800793D4(void *dst, u32 value, u32 size);
extern void fn_1_6394(void);
extern void fn_1_63D4(void);
extern void fn_1_DF74(void);
extern u8 lbl_1_bss_F76;
s32 fn_1_3FC28(void);
void fn_1_3EF14(u32 *);
extern void fn_8006CE1C(f32);
extern void fn_1_4BB0(void);
extern f32 fn_1_4D14(Obj_1_data_2CDC *);
extern void fn_1_4CD8(void);
extern void fn_1_4E60(Obj_1_data_2CDC *);
extern void fn_1_4DE0(Obj_1_data_2CDC *, u32);
extern void fn_1_4010(s32, void (*)(Obj_1_data_2CDC *, u32));
extern void fn_8006CDFC(GXColor *);
extern void fn_1_4060(void);


extern u16 fn_1_3F8C();
extern void *OSGetArenaLo(void);
extern void *OSGetArenaHi(void);
extern int OSSetCurrentHeap(int heap);
extern void *OSInitAlloc(void *arenaStart, void *arenaEnd, int maxHeaps);
extern int OSCreateHeap(void *start, void *end);
extern u32 OSDestroyHeap(u32);
extern long fn_80009FA4(int heap);
extern long OSCheckHeap(int heap);
extern void *fn_80009830(int heap, s32 size, const char *file, int line);
extern void fn_1_481E8(int arg0);
extern u32 fn_1_566DC(void);
extern u32 fn_80077848(void);
extern u32 fn_8007785C(u32 count, s32 useArena);
extern u32 OSReport(const void *, ...);
extern u32 lbl_801A6CF8;
extern u32 lbl_801A6CFC;

typedef struct {
    int heap;
    u32 frames;
    void *ptr;
} DelayFreeEntry;

u32 lbl_1_bss_DB8 = 0;
u32 lbl_1_bss_DBC = 0;
u32 lbl_1_data_2C70 = -1;
char lbl_1_data_2C74[] = "Alloc: warning : allocate size is 0.\n";
char lbl_1_data_2C9C[] = "Cannot free memory.";
char lbl_1_data_2CB0[] = "Not enought [free delay elem].";
static char lbl_1_data_2CD0[] = "alloc.c";

s32 lbl_1_bss_DC0;
int lbl_1_bss_DC4;
u32 lbl_1_bss_DC8;
DelayFreeEntry lbl_1_bss_DCC[33];

void fn_1_4404(void) {
    lbl_1_data_2C70 = OSSetCurrentHeap(lbl_1_bss_DC0);
}

void fn_1_4438(void) {
    lbl_1_data_2C70 = OSSetCurrentHeap(lbl_1_bss_DC4);
}

void fn_1_446C(void) {
    OSSetCurrentHeap(lbl_1_data_2C70);
    lbl_1_data_2C70 = -1;
}

int fn_1_44A4(void) {
    return lbl_1_bss_DC4;
}

void fn_1_44B4(void) {
    void *hi = OSGetArenaHi();
    void *lo = OSGetArenaLo();
    lbl_1_bss_DC8 = (u32)OSInitAlloc(lo, hi, 8);
    lbl_1_bss_DC4 = OSCreateHeap((void *)lbl_1_bss_DC8, (void *)(lbl_1_bss_DC8 + 0xE0000 - 2848));
    lbl_1_bss_DC0 = -1;
}

s32 fn_1_451C(void) {
    void *hi = OSGetArenaHi();
    int heap;
    OSGetArenaLo();
    fn_1_481E8(188);
    for (heap = lbl_1_bss_DC4 + 1; heap < 8; heap++) {
        if ((u32)fn_80009FA4(heap) != 0xFFFFFFFF) {
            OSDestroyHeap(heap);
        }
    }
    lbl_1_bss_DC0 = OSCreateHeap((void *)(lbl_1_bss_DC8 + 0xE0000 - 2848), hi);
    OSSetCurrentHeap(lbl_1_bss_DC0);
    fn_80077848();
    fn_8007785C(fn_1_566DC(), 0);
    return lbl_1_bss_DC0;
}

void *fn_1_45D0(int heap, s32 size, const char *file, int line) {
    void *allocation;

    if (size == 0) {
        OSReport(lbl_1_data_2C74);
        return NULL;
    }
    allocation = fn_80009830(heap, size, file, line);
    if (allocation == NULL) {
        OSCheckHeap(heap);
        return NULL;
    }
    return allocation;
}



void *fn_1_4630(int heap, s32 size, const char *file, int line) {
    void *allocation = fn_1_45D0(heap, size, file, line);
    fn_800793D4(allocation, 0, size);
    return allocation;
}


void fn_1_46B4(int heap, void *allocation, const char *file, int line) {
    if (allocation == NULL) {
        OSPanic(file, line, lbl_1_data_2C9C);
    }
    fn_80009AA8(heap, allocation, file, line);
}



void fn_1_4730(int heap, void *allocation, u32 size, const char *file, int line) {
    s32 remaining;
    DelayFreeEntry *entry;

    if (allocation == NULL) {
        OSPanic(file, line, lbl_1_data_2C9C);
    }
    if (size == 0) {
        if (allocation == NULL) {
            OSPanic(file, line, lbl_1_data_2C9C);
        }
        fn_80009AA8(heap, allocation, file, line);
    }

    entry = (((DelayFreeEntry *)&lbl_1_bss_DCC));
    remaining = 0x20;
    while (remaining > 0) {
        if (entry->ptr == NULL) {
            break;
        }
        remaining--;
        entry++;
    }
    if (remaining == 0) {
        OSPanic(file, line, lbl_1_data_2CB0);
    }
    entry->heap = heap;
    entry->frames = size;
    entry->ptr = allocation;
}


s32 fn_1_48B0(u32 arg0, u32 arg1) {
    s32 v0;
    v0 = (arg1 * ((lbl_801A6CF8 - arg0) / arg1));
    if ((arg1 * ((lbl_801A6CF8 - arg0) / arg1)) < lbl_801A6CFC) {
    v0 = 0;
    return v0;
    }
    lbl_801A6CF8 = v0;
    return v0;
}




s32 fn_1_48E8(u32 size, u32 align) {
    s32 start = lbl_801A6CFC;
    u32 end;

    start = align * ((start - 1) / align + 1);
    end = start + size;
    if (end > lbl_801A6CF8) {
        return 0;
    }
    lbl_801A6CFC = end;
    return start;
}

u32 lbl_1_bss_F58;
u32 lbl_1_bss_F5C;

void fn_1_4928(void) {
    int heap;
    void *ptr;
    s32 remaining;
    DelayFreeEntry *entry;

    entry = lbl_1_bss_DCC;
    remaining = 0x20;
    while (remaining > 0) {
        if (entry->ptr != NULL) {
            entry->frames--;
            if (entry->frames == 0) {
                ptr = entry->ptr;
                heap = entry->heap;
                if (ptr == NULL) {
                    OSPanic(lbl_1_data_2CD0, 0x15b, lbl_1_data_2C9C);
                }
                fn_80009AA8(heap, ptr, lbl_1_data_2CD0, 0x15b);
                entry->ptr = NULL;
            }
        }
        remaining--;
        entry++;
    }
}

void fn_1_49F0(GXColor *value) {
    lbl_1_data_2CD8 = *value;
}

void fn_1_4A00(s32 enabled, u8 mode, void *value) {
    Obj_1_data_2CDC *data = &lbl_1_data_2CDC;
    void *allocated;

    if (data->unk_6 != -1) {
        fn_1_4BB0();
        lbl_1_data_2CDC.unk_4 = (65535.0f * fn_1_4D14(&lbl_1_data_2CDC));
    } else if (enabled != 0) {
        data->unk_4 = -1;
    } else {
        data->unk_4 = 0;
    }
    lbl_1_data_2CDC.unk_3 = 0;
    if (mode == 0) {
        if (enabled != 0) fn_1_4CD8();
        else fn_8006CE1C(1.0f);
        return;
    }
    if (enabled != 0) {
        lbl_1_data_2CDC.unk_3 |= 2;
        if (lbl_1_data_2CDC.unk_4 < 0x100) {
            fn_1_4CD8();
            lbl_1_data_2CDC.unk_4 = 0;
            return;
        }
    } else {
        lbl_1_data_2CDC.unk_3 |= 4;
        if (lbl_1_data_2CDC.unk_4 > 0xff00) {
            fn_8006CE1C(1.0f);
            lbl_1_data_2CDC.unk_4 = -1;
            return;
        }
    }
    lbl_1_data_2CDC.unk_3 |= 1;
    lbl_1_data_2CDC.unk_1 = 0;
    lbl_1_data_2CDC.unk_2 = 1;
    lbl_1_data_2CDC.unk_0 = mode;
    lbl_1_data_2CDC.unk_C = (u32)value;
    allocated = (void *)fn_1_435C((u32)value);
    data->unk_6 = fn_1_3F8C(lbl_1_data_2CEC, (void (*)(void))fn_1_4E60, &lbl_1_data_2CDC, 0);
    fn_1_4010(data->unk_6, fn_1_4DE0);
    fn_1_435C((u32)allocated);
}

void fn_1_4BB0(void) {
    if (lbl_1_data_2CDC.unk_3 & 1) {
        u32 value = fn_1_435C(lbl_1_data_2CDC.unk_C);
        fn_1_426C(lbl_1_data_2CDC.unk_6);
        fn_1_435C(value);
    }
}

int fn_1_4C10(void) {
    u8 value = lbl_1_data_2CDC.unk_3;
    return value & 1;
}

f32 fn_1_4C24(void) {
    f32 ratio;

    if ((lbl_1_data_2CDC.unk_3 & 1) == 0) {
        return (-1.0f);
    }

    ratio = (f32)lbl_1_data_2CDC.unk_1 / lbl_1_data_2CDC.unk_0;
    if (ratio < (0.0f)) {
        return (0.0f);
    }
    if (ratio > (1.0f)) {
        return (1.0f);
    }
    return ratio;
}

u32 fn_1_4CAC(void) {
    return (lbl_1_data_2CDC.unk_3 >> 1) & 1;
}

void fn_1_4CC0(void) {
    lbl_1_data_2CDC.unk_3 &= 0xfe;
}

void fn_1_4CD8(void) {
    fn_8006CE1C(0.0f);
    lbl_1_data_2CDC.unk_8 = lbl_1_data_2CD8;
}

f32 fn_1_4D14(Obj_1_data_2CDC *obj) {
    f32 value3;
    u8 value;
    f32 value1;
    f32 temp;

    value3 = obj->unk_4 / 65535.0f;
    value = 0x0f;
    if (obj->unk_0 != 0x3c) {
        value = obj->unk_0;
    }
    if (obj->unk_1 > value) {
        value1 = 1.0f;
    } else {
        value1 = ((f32)obj->unk_1) / value;
    }

    if (obj->unk_3 & 2) {
        value1 = value3 * (1.0f - value1);
    } else {
        temp = 1.0f - value3;
        temp = temp * value1;
        value1 = value3 + temp;
    }
    return value1;
}

void fn_1_4DE0(Obj_1_data_2CDC *obj, u32 arg1) {
    if (arg1 == 1) {
        obj->unk_3 &= 0xFE;
        if (obj->unk_3 & 2) {
            fn_1_4CD8();
        } else {
            fn_8006CE1C(1.0f);
        }
        obj->unk_6 = -1;
    }
}

void fn_1_4E60(Obj_1_data_2CDC *obj) {
    f32 base;
    u8 max;
    u8 c1;
    f32 ratio;
    f32 value;
    GXColor unk8;

    base = obj->unk_4 / 65535.0f;
    max = (obj->unk_0 == 0x3c) ? 0xf : obj->unk_0;
    c1 = obj->unk_1;
    if (c1 > max) {
        ratio = 1.0f;
    } else {
        ratio = (f32)c1 / max;
    }
    if (obj->unk_3 & 2) {
        value = base * (1.0f - ratio);
    } else {
{
    f32 delta;
        delta = 1.0f - base;
        delta = delta * ratio;
        value = base + delta;
}
    }
    if (0.0f == value) {
        fn_1_4CD8();
    } else {
        unk8 = obj->unk_8;
        fn_8006CDFC(&unk8);
        fn_8006CE1C(value);
    }
    obj->unk_1 = obj->unk_1 + obj->unk_2;
    if (obj->unk_1 > obj->unk_0) {
        obj->unk_3 &= 0xfe;
    }
    if ((obj->unk_3 & 1) == 0) {
        obj->unk_6 = -1;
        obj->unk_4 = (65535.0f * value);
        fn_1_4060();
    }
}

void fn_1_4FEC(void) {
    lbl_1_bss_F58 = 0;
}

void fn_1_4FFC(void) {
    u8 value[0x14ac];
    u32 result;

    lbl_1_bss_F5C &= ~0x20000000;
    lbl_1_bss_F5C &= ~0x08000000;
    lbl_1_bss_F5C &= 0x3fffffff;

    if (lbl_1_bss_F60[0] != 0) {
        lbl_1_bss_F60[0]--;
    }

    if (fn_1_3FC28() != 0) {
        fn_1_3EF14((u32 *)value);
        result = *(u32 *)value;
        if ((result & 0x2) != 0) {
            lbl_1_bss_7EFD8.unk_19 = 1;
        } else {
            lbl_1_bss_7EFD8.unk_19 = 0;
        }
    }
}

// Initialize the allocation state and report whether initialization succeeded.
s32 fn_1_509C(void) {
    lbl_1_bss_7AC40 = lbl_1_bss_F58;
    if (memcmp(&lbl_1_bss_7AC20, &lbl_1_bss_7AC40, 4) == 0) {
        return 0;
    }

    lbl_1_bss_7AC20.unk_0 = lbl_1_bss_7AC40;
    return 1;
}

void fn_1_5104(void) {
    lbl_1_bss_F58 = lbl_1_bss_7AC40;
    lbl_1_bss_7AC20.unk_0 = lbl_1_bss_7AC40;
}

GXColor lbl_1_data_2CD8 = { 0x00U, 0x00U, 0x00U, 0xFFU };
Obj_1_data_2CDC lbl_1_data_2CDC = {
    0x00U, 0x00U, 0x00U, 0x00U, 0x0000U, -1,
    { 0x00U, 0x00U, 0x00U, 0xFFU }, 0x00000000U
};
u8 lbl_1_data_2CEC[0xA] = "fade_ctrl";

typedef struct {
    u32 head[5];
    u8 *desc[32];
    u32 tail;
} DipSwitchDescTable;

extern DipSwitchDescTable lbl_1_data_3210;


#pragma explicit_zero_data on
__declspec(section ".data") u8 *lbl_1_data_2ECC[32] __attribute__((aligned(4))) = {
    (u8 *)"DIP_DEBUG",
    (u8 *)"DIP_DISP",
    (u8 *)"DIP_PERF",
    (u8 *)"DIP_NO_PERF",
    (u8 *)"DIP_DISP_COLI",
    (u8 *)"DIP_DISP_LAP",
    (u8 *)"DIP_CARID_DISP",
    (u8 *)"DIP_EN_LINE",
    (u8 *)"DIP_LINE_DISP",
    (u8 *)"DIP_NO_RACE_SEQ",
    (u8 *)"DIP_NO_DEAD",
    (u8 *)"DIP_NO_DAMAGE",
    (u8 *)"DIP_AUTODRIVE",
    (u8 *)"DIP_NO_BG",
    (u8 *)"DIP_NO_SCREFC",
    (u8 *)"DIP_EFFECT_MAX",
    (u8 *)"DIP_CPU_MAX",
    (u8 *)"DIP_EMBLEM_USE",
    (u8 *)"DIP_NO_DISP_IMM",
    (u8 *)"DIP_NO_EFFECT",
    (u8 *)"DIP_FONT_OFF",
    (u8 *)"DIP_SPR_OFF",
    (u8 *)"DIP_CAR_LOD",
    (u8 *)"DIP_CAR_NODISP",
    (u8 *)"DIP_CAR_MAXSIZE",
    (u8 *)"DIP_MIPMAP_DISP",
    (u8 *)"DIP_MASK_MIPMAP",
    (u8 *)"DIP_PHYS_DEBUG",
    (u8 *)"DIP_PHYS_NODISP",
    (u8 *)"DIP_SEL_DEVELOP",
    (u8 *)"DIP_CAM_CTRL",
    (u8 *)"DIP_FOR_PUB"
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") DipSwitchDescTable lbl_1_data_3210 __attribute__((aligned(4))) = {
    {
    0x83708375U,
    0x97704449U,
    0x50816994U,
    0xC4977081U,
    0x6A000000U,
    },
    {
    (u8 *)"\203f\203o\203b\203O\202\360\227L\214\370\202\311\202\267\202\351\000\000\000",
    (u8 *)"\203f\203o\203b\203O\225\\\216\246\202\360\215s\202\244\000",
    (u8 *)"\203p\203t\203H\201[\203}\203\223\203X\203\202\203j\203^\217\355\202\311\225\\\216\246\000\000" "\000",
    (u8 *)"\203p\203t\203H\201[\203}\203\223\203X\203\202\203j\203^\224\361\225\\\216\246\000",
    (u8 *)"\203R\203\212\203W\203\207\203\223\202\360\225\\\216\246\202\267\202\351\000\000\000",
    (u8 *)"\217\207\210\312\202\306\203^\203C\203\200\225\\\216\246\000\000\000",
    (u8 *)"\216\324\224\324\215\206\225\\\216\246\000",
    (u8 *)"\223G\216\324\221\226\215s\203\211\203C\203\223\202\360\216\346\223\276\000\000\000",
    (u8 *)"\223G\216\324\221\226\215s\203\211\203C\203\223\202\360\225\\\216\246\000\000\000",
    (u8 *)"\203\214\201[\203X\202\314\203V\201[\203P\203\223\203X\202\360\215s\202\355\202\310\202\242\000" "\000\000",
    (u8 *)"\203\212\203^\203C\203A\202\265\202\310\202\242\000",
    (u8 *)"\216\324\221\314\202\315\203_\203\201\201[\203W\202\360\216\363\202\257\202\310\202\242\000\000" "\000",
    (u8 *)"1P\210\310\212O\202\314\216\324\202\360\216\251\223\256\221\200\217c\000\000\000",
    (u8 *)"\203o\203b\203N\203O\203\211\203E\203\223\203h\224\361\225\\\216\246\000",
    (u8 *)"\203X\203N\203\212\201[\203\223\203G\203t\203F\203N\203g\202n\202e\202e\000",
    (u8 *)"\203G\203t\203F\203N\203g\202l\202`\202w\000\000\000",
    (u8 *)"\202b\202o\202t \202l\202`\202w\000\000",
    (u8 *)"\217\355\202\311\203G\203\223\203u\203\214\203\200\202\314\225\211\211\327\202\360\202\251\202" "\257\202\351\000\000\000",
    (u8 *)"\224\274\202\306\202\244\226\276\202\314\202\335\225\\\216\246(Debug\202\314\202\335)",
    (u8 *)"\203G\203t\203F\203N\203g\202n\202e\202e\000\000\000",
    (u8 *)"ARAM\203t\203H\203\223\203g\224\361\225\\\216\246\000",
    (u8 *)"\203X\203v\203\211\203C\203g\224\361\225\\\216\246\000\000\000",
    (u8 *)"\202\255\202\351\202\334LOD\000\000",
    (u8 *)"\202\255\202\351\202\334\224\361\225\\\216\246\000\000\000",
    (u8 *)"\202\255\202\351\202\334\215\305\210\253\202\314\221g\215\207\202\271\202\305Load\000\000\000",
    (u8 *)"MIPMAP\202\360\225\\\216\246\000\000\000",
    (u8 *)"MIPMAP\215\305\217\343\210\312\202\360\203}\203X\203N\202\267\202\351\000\000\000",
    (u8 *)"\225\250\227\235\203f\203o\203b\203O\000\000\000",
    (u8 *)"\225\250\227\235\203I\203u\203W\203F\224\361\225\\\216\246\000",
    (u8 *)"\212J\224\255\222\206\202\314\203Z\203\214\203N\203^\202\311\215s\202\253\202\334\202\267\000",
    (u8 *)"CAM\203R\203\223\203g\203\215\201[\203\213 from 2P Pad",
    (u8 *)&lbl_1_data_3210,
    },
    0x00000000U
};
#pragma explicit_zero_data reset
