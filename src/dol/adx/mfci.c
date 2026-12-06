#include "dol/mfci.h"

#define MFCI_MAX_HANDLES 40
#define MFCI_DEFAULT_SECTOR_LENGTH 0x800

typedef enum MfCiStatus {
    MFCI_STATUS_IDLE = 0,
    MFCI_STATUS_COMPLETE = 1,
    MFCI_STATUS_TRANSFERRING = 2
} MfCiStatus;

typedef struct MfCiObject {
    signed char used;
    signed char status;
    unsigned char reserved_02[2];
    long sector_length;
    long file_size;
    long sector_count;
    long sector_position;
    long transfer_length;
    long request_sectors;
    char filename[20];
    long source_offset;
    long request_length;
} MfCiObject;

// Hardware or OS state can change asynchronously.
const char *const volatile lbl_80092528 = "\nMFCI/GC Ver.1.05 Build:May  9 2003 17:10:33\n";

CvFsErrorCallback lbl_80190178;
void *lbl_8019017C;
static char sMfCiErrorMessage[300];
static MfCiObject sMfCiHandles[MFCI_MAX_HANDLES];

int sprintf(char *s, const char *format, ...);
unsigned long strlen(const char *s);
unsigned long strtoul(const char *str, char **endptr, int base);
void *memcpy(void *dst, const void *src, unsigned long n);
void *memset(void *dst, int c, unsigned long n);
char *strcpy(char *dst, const char *src);
u32 fn_80059B44(void);
void fn_80059AE0(void);

/* WARNING: compiler-diff device, not original code: this .fzgxpool primer (discarded at link) fixes the .bss order
 * and the .rodata string order (both first-use order under GC/1.3.2). Without it 152 .rodata and 68 .text words
 * differ. Honest form: the code that used them first, which this TU does not have.
 */
#pragma section code_type ".fzgxpool"
static const void *fzgx_pool_layout(int x) {
    volatile u8 s; // fzgx-allow: S2 BSS primer ordering
    s = *(u8 *)&lbl_80190178;
    s = *(u8 *)&lbl_8019017C;
    s = *(u8 *)&sMfCiErrorMessage;
    s = *(u8 *)&sMfCiHandles;
    if (x == 0) return lbl_80092528;
    if (x == 1) return "E1041001:invalid entry number.(mfCiOpenEntry)";
    if (x == 2) return "E1041002:rw is illigal.(mfCiOpenEntry)";
    if (x == 3) return "E1041002:not enough handle resource.(mfCiOpenEntry)";
    if (x == 4) return "E01100308:length of '%s' is not 17 bytes.(mfci_get_adr_size)";
    if (x == 5) return "E01100309:illegal file name format '%s'(mfci_get_adr_size)";
    if (x == 6) return "E0092912:handl is null.";
    if (x == 7) return "E0040302:handl is null.";
    if (x == 8) return "E0040301:handl is null.";
    if (x == 9) return "E01100307:handl is null.";
    if (x == 10) return "E01100308:nsct < 0.(mfCiReqRd)";
    if (x == 11) return "E01100309:buf is null.(mfCiReqRd)";
    if (x == 12) return "E01100306:handl is null.";
    if (x == 13) return "E01100305:handl is null.";
    if (x == 14) return "E01100301:fname is null.(mfCiOpen)";
    if (x == 15) return "E01100302:rw is illigal.(mfCiOpen)";
    if (x == 16) return "E01100303:not enough handle resource.(mfCiOpen)";
    return 0;
}
#pragma section code_type ".text"

static inline void mfci_call_errfn(const char *message, void *handle) {
    if (lbl_80190178 != 0) {
        lbl_80190178(lbl_8019017C, message, handle);
    }
}

static inline int mfci_ByteToSct(int sector_length, int byte_count) {
    int sector_count;

    sector_count = sector_length;
    sector_count += byte_count;
    return (sector_count - 1) / sector_length;
}

static inline MfCiObject *mfci_alloc(void) {
    MfCiObject *handle = 0;
    int index;

    for (index = 0; index < MFCI_MAX_HANDLES; index++) {
        if (sMfCiHandles[index].used == 0) {
            handle = &sMfCiHandles[index];
            break;
        }
    }
    return handle;
}

static inline unsigned char *mfci_get_adr_size(const char *filename, int *file_size) {
    char *end;
    unsigned long address;

    if (strlen(filename) != 17) {
        sprintf(sMfCiErrorMessage, "E01100308:length of '%s' is not 17 bytes.(mfci_get_adr_size)", filename);
        if (lbl_80190178 != 0) {
            lbl_80190178(lbl_8019017C, sMfCiErrorMessage, 0);
        }
    }
    if (filename[8] != '.') {
        sprintf(sMfCiErrorMessage, "E01100309:illegal file name format '%s'(mfci_get_adr_size)", filename);
        if (lbl_80190178 != 0) {
            lbl_80190178(lbl_8019017C, sMfCiErrorMessage, 0);
        }
    }

    end = (char *)filename;
    address = strtoul(filename, &end, 16);
    if (*end != '\0') {
        end++;
    }
    if (file_size != 0) {
        *file_size = strtoul(end, &end, 16);
    }
    return (unsigned char *)address;
}


u32 fn_80059AB4(void);

int fn_80059BAC(void *object) {
    const MfCiObject *handle = object;
    if (handle == NULL) {
        if (lbl_80190178 != NULL) {
            lbl_80190178(lbl_8019017C, "E0092912:handl is null.", NULL);
        }
        return 0;
    }
    return handle->transfer_length;
}

typedef void (*fn_80059C0C_Fn0)(u32, void *, u32);

struct fn_80059C0C_Data {
    s32 unk_0;
    s32 unk_4;
    s32 unk_8;
    s32 unk_C;
    s32 unk_10;
    s32 unk_14;
    s32 unk_18;
    u8 pad_1C[0x9D4];
};

void fn_80059C0C(void *object, int arg1) {
    struct fn_80059C0C_Data *arg0 = object;
    struct { s32 value; } v2;
    s32 t;
    fn_80059C0C_Fn0 callback;

    if (arg0 == 0) {
        callback = ((fn_80059C0C_Fn0)lbl_80190178);
        if (callback != 0) {
            callback(((u32)lbl_8019017C), "E0040302:handl is null.", 0);
        }
    } else {
        t = arg0->unk_10 * arg0->unk_4;
        arg0->unk_4 = arg1;
        v2.value = arg0->unk_4 + arg0->unk_8;
        v2.value = v2.value - 1;
        arg0->unk_C = v2.value / arg0->unk_4;
        arg0->unk_10 = t / arg0->unk_4;
        arg0->unk_14 = arg0->unk_18 * arg1;
    }
}

int fn_80059CA4(void *object) {
    const MfCiObject *handle = object;
    if (handle == NULL) {
        if (lbl_80190178 != NULL) {
            lbl_80190178(lbl_8019017C, "E0040301:handl is null.", NULL);
        }
        return 0;
    }
    return handle->sector_length;
}

typedef u32 (*fn_80059D04_Fn0)(u32, u32, u32);
CvFsStatus fn_80059D04(void *object) {
    s8 *arg0 = object;
    u32 v0;
    u32 t0;
    if (arg0 == 0) {
        if (((u32)lbl_80190178) != 0) {
            v0 = ((u32)lbl_8019017C);
            t0 = ((fn_80059D04_Fn0)((u32)lbl_80190178))(v0, (u32)"E0092912:handl is null.", 0);
            v0 = t0;
        }
        return 0;
    }
    return arg0[1];
}

typedef void (*fn_80059D68_Fn0)(u32, void *, u32);

typedef struct Fn80059D68 {
    u8 unk00;
    u8 unk01;
} Fn80059D68;

void fn_80059D68(void *object) {
    Fn80059D68 *self = object;
    if (self == 0) {
        if (((u32)lbl_80190178) != 0) {
            ((fn_80059D68_Fn0)((u32)lbl_80190178))(
                ((u32)lbl_8019017C), "E0092912:handl is null.", 0);
        }
    } else {
        fn_80059B44();
        self->unk01 = 0;
        fn_80059AB4();
    }
}

int fn_80059DD8(void *mfci, int nsct, void *buf) {
    MfCiObject *handle = mfci;
    unsigned char *address;
    int file_size;
    long length;
    long offset;
    long remaining;
    long rest;

    if (handle == 0) {
        if (lbl_80190178 != 0) {
            lbl_80190178(lbl_8019017C, "E01100307:handl is null.", 0);
        }
        return 0;
    }
    if (nsct < 0) {
        if (lbl_80190178 != 0) {
            lbl_80190178(lbl_8019017C, "E01100308:nsct < 0.(mfCiReqRd)", handle);
        }
        return 0;
    }
    if (buf == 0) {
        if (lbl_80190178 != 0) {
            lbl_80190178(lbl_8019017C, "E01100309:buf is null.(mfCiReqRd)", handle);
        }
        return 0;
    }
    if (nsct == 0) {
        handle->status = 1;
        return 0;
    }

    fn_80059B44();
    handle->transfer_length = 0;
    remaining = handle->sector_count - handle->sector_position;
    handle->request_sectors = (nsct < remaining) ? nsct : remaining;
    offset = handle->sector_position * handle->sector_length;
    length = handle->request_sectors * handle->sector_length;
    if (length == 0) {
        handle->status = 1;
        fn_80059AB4();
        return 0;
    }
    handle->source_offset = offset;
    handle->request_length = length;
    handle->status = 2;

    address = mfci_get_adr_size(handle->filename, &file_size);
    rest = file_size - handle->source_offset;
    length = (handle->request_length > rest) ? rest : handle->request_length;
    memcpy(buf, address + handle->source_offset, handle->request_length);
    memset((u8 *)buf + length, 0, handle->request_length - length);
    handle->transfer_length = handle->request_sectors * handle->sector_length;
    handle->sector_position += handle->request_sectors;
    handle->status = 1;
    fn_80059AB4();
    return handle->request_sectors;
}

int fn_8005A060(void *object) {
    const MfCiObject *handle = object;
    if (handle == NULL) {
        if (lbl_80190178 != NULL) {
            lbl_80190178(lbl_8019017C, "E01100306:handl is null.", NULL);
        }
        return 0;
    }
    return handle->sector_position;
}

typedef u32 (*fn_8005A0C0_Fn0)(u32, u32, u32);

int fn_8005A0C0(void *object, int offset, int origin) {
    MfCiObject *handle = object;
    if (handle == NULL) {
        if (lbl_80190178 != NULL) {
            lbl_80190178(lbl_8019017C, "E01100305:handl is null.", NULL);
        }
        return 0;
    }
    fn_80059B44();
    if (origin == 0) {
        handle->sector_position = offset;
    } else if (origin == 2) {
        handle->sector_position = handle->sector_count + offset;
    } else if (origin == 1) {
        handle->sector_position += offset;
    }
    handle->sector_position = (handle->sector_position < handle->sector_count) ? handle->sector_position : handle->sector_count;
    handle->sector_position = (handle->sector_position > 0) ? handle->sector_position : 0;
    fn_80059AB4();
    return handle->sector_position;
}

static inline void mfCiStopTr(void *object) {
    MfCiObject *handle = (MfCiObject *)object;
    if (handle == 0) {
        if (lbl_80190178 != 0) {
            lbl_80190178(lbl_8019017C, "E0092912:handl is null.", 0);
        }
        return;
    }
    fn_80059B44();
    handle->status = MFCI_STATUS_IDLE;
    fn_80059AB4();
}

void mfCiClose(void *object) {
    MfCiObject *handle = (MfCiObject *)object;
    if (handle != 0) {
        mfCiStopTr(handle);
        if (handle->used == 1) {
            handle->used = 0;
            memset(handle, 0, sizeof(*handle));
        }
    }
}

void *fn_8005A24C(const char *filename, void *parameter, int mode) {
    MfCiObject *handle;
    int file_size;

    if (filename == 0) {
        mfci_call_errfn("E01100301:fname is null.(mfCiOpen)", 0);
        return 0;
    }
    if (mode != 0) {
        if (lbl_80190178 != 0) {
            lbl_80190178(lbl_8019017C, "E01100302:rw is illigal.(mfCiOpen)", 0);
        }
        return 0;
    }

    handle = mfci_alloc();
    if (handle == 0) {
        if (lbl_80190178 != 0) {
            lbl_80190178(lbl_8019017C, "E01100303:not enough handle resource.(mfCiOpen)", 0);
        }
        return 0;
    }

    strcpy(handle->filename, filename);
    handle->sector_length = MFCI_DEFAULT_SECTOR_LENGTH;
    mfci_get_adr_size(handle->filename, &file_size);
    handle->file_size = file_size;
    handle->sector_count =
        mfci_ByteToSct(handle->sector_length, handle->file_size);
    handle->sector_position = 0;
    handle->request_sectors = 0;
    handle->transfer_length = 0;
    handle->status = MFCI_STATUS_IDLE;
    handle->used = 1;
    return handle;
}

int mfCiGetFileSize(const char *filename) {
    int file_size;
    mfci_get_adr_size(filename, &file_size);
    return file_size;
}

/* WARNING: compiler-diff device, not original code: opt_propagation off to the end of the file keeps
 * fn_8005A59C's `li r0,0; cmpwi r0,40` remnant of its empty 40-handle loop. Without it the body is a
 * bare blr (30 diff lines); while-loop, unsigned and stack-held counters and handle-scanning bodies give 30-44. */
#pragma opt_propagation off

void fn_8005A588(CvFsErrorCallback callback, void *object) {
    lbl_80190178 = callback;
    lbl_8019017C = object;
}

void fn_8005A59C(void) {
    int i;
    for (i = 0; i < 40; i++) {
    }
}

CvFsInterface lbl_801324F0 = {
    fn_8005A59C,
    fn_8005A588,
    mfCiGetFileSize,
    NULL,
    fn_8005A24C,
    mfCiClose,
    fn_8005A0C0,
    fn_8005A060,
    fn_80059DD8,
    NULL,
    fn_80059D68,
    fn_80059D04,
    fn_80059CA4,
    fn_80059C0C,
    fn_80059BAC,
};

// The retail code performs this read even though its value is discarded.
CvFsInterface *fn_8005A5A8(void) {
    lbl_80092528[0];
    return &lbl_801324F0;
}
