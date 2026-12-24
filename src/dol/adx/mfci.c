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
    s32 sector_length;
    s32 file_size;
    s32 sector_count;
    s32 sector_position;
    s32 transfer_length;
    s32 request_sectors;
    char filename[20];
    s32 source_offset;
    s32 request_length;
} MfCiObject;

// Hardware or OS state can change asynchronously.
const char *const volatile mfci_build = "\nMFCI/GC Ver.1.05 Build:May  9 2003 17:10:33\n";

CvFsErrorCallback mfci_error_callback;
void *mfci_error_object;
static char sMfCiErrorMessage[300];
static MfCiObject sMfCiHandles[MFCI_MAX_HANDLES];

int sprintf(char *s, const char *format, ...);
#include "msl/string.h"
unsigned long strtoul(const char *str, char **endptr, int base);
char *strcpy(char *dst, const char *src);
void SVM_Lock(void);



static void mfci_call_errfn(const char *message, void *handle) {
    if (mfci_error_callback != 0) {
        mfci_error_callback(mfci_error_object, message, handle);
    }
}

/* mfCiOpenEntry as in CRI's mfci.c (MK Deception decomp, CC0; that later version also sets an init flag this build's
 * .bss does not have). Nothing in this build calls it, so the link strips it; its messages stay in .rodata. */
MfCiObject *mfCiOpenEntry(int entry, int mode) {
    MfCiObject *handle;

    if (entry < 0 || entry >= MFCI_MAX_HANDLES) {
        sprintf(sMfCiErrorMessage, "E1041001:invalid entry number.(mfCiOpenEntry)");
        mfci_call_errfn(sMfCiErrorMessage, 0);
        return 0;
    }
    if (mode != 0) {
        sprintf(sMfCiErrorMessage, "E1041002:rw is illigal.(mfCiOpenEntry)");
        mfci_call_errfn(sMfCiErrorMessage, 0);
        return 0;
    }
    handle = &sMfCiHandles[entry];
    if (handle->used != 0) {
        sprintf(sMfCiErrorMessage, "E1041002:not enough handle resource.(mfCiOpenEntry)");
        mfci_call_errfn(sMfCiErrorMessage, 0);
        return 0;
    }
    handle->used = 1;
    return handle;
}

static inline int mfci_ByteToSct(int sector_length, int byte_count) {
    int sector_count;

    sector_count = sector_length;
    sector_count += byte_count;
    return (sector_count - 1) / sector_length;
}

static MfCiObject *mfci_alloc(void) {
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

static unsigned char *mfci_get_adr_size(const char *filename, int *file_size) {
    char *end;
    unsigned long address;

    if (strlen(filename) != 17) {
        sprintf(sMfCiErrorMessage, "E01100308:length of '%s' is not 17 bytes.(mfci_get_adr_size)", filename);
        if (mfci_error_callback != 0) {
            mfci_error_callback(mfci_error_object, sMfCiErrorMessage, 0);
        }
    }
    if (filename[8] != '.') {
        sprintf(sMfCiErrorMessage, "E01100309:illegal file name format '%s'(mfci_get_adr_size)", filename);
        if (mfci_error_callback != 0) {
            mfci_error_callback(mfci_error_object, sMfCiErrorMessage, 0);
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


void SVM_Unlock(void);

int mfCiGetNumTr(void *object) {
    const MfCiObject *handle = object;
    if (handle == NULL) {
        if (mfci_error_callback != NULL) {
            mfci_error_callback(mfci_error_object, "E0092912:handl is null.", NULL);
        }
        return 0;
    }
    return handle->transfer_length;
}

struct MfCiSctLenView {
    s32 used_and_status;
    s32 sector_length;
    s32 file_size;
    s32 sector_count;
    s32 sector_position;
    s32 transfer_length;
    s32 request_sectors;
    u8 pad_1C[0x9D4];
};

void mfCiSetSctLen(void *object, int sector_length) {
    struct MfCiSctLenView *handle = object;
    struct { s32 value; } rounded_size;
    s32 t;

    if (handle == 0) {
        if (mfci_error_callback != NULL) {
            mfci_error_callback(mfci_error_object, "E0040302:handl is null.", NULL);
        }
    } else {
        t = handle->sector_position * handle->sector_length;
        handle->sector_length = sector_length;
        rounded_size.value = handle->sector_length + handle->file_size;
        rounded_size.value = rounded_size.value - 1;
        handle->sector_count = rounded_size.value / handle->sector_length;
        handle->sector_position = t / handle->sector_length;
        handle->transfer_length = handle->request_sectors * sector_length;
    }
}

int mfCiGetSctLen(void *object) {
    const MfCiObject *handle = object;
    if (handle == NULL) {
        if (mfci_error_callback != NULL) {
            mfci_error_callback(mfci_error_object, "E0040301:handl is null.", NULL);
        }
        return 0;
    }
    return handle->sector_length;
}

CvFsStatus mfCiGetStat(void *object) {
    s8 *handle = object;
    if (handle == 0) {
        if (mfci_error_callback != NULL) {
            mfci_error_callback(mfci_error_object, "E0092912:handl is null.", NULL);
        }
        return 0;
    }
    return handle[1];
}

void mfCiStopTr(void *object) {
    MfCiObject *handle = (MfCiObject *)object;
    if (handle == 0) {
        if (mfci_error_callback != 0) {
            mfci_error_callback(mfci_error_object, "E0092912:handl is null.", 0);
        }
        return;
    }
    SVM_Lock();
    handle->status = MFCI_STATUS_IDLE;
    SVM_Unlock();
}

int mfCiReqRd(void *mfci, int nsct, void *buf) {
    MfCiObject *handle = mfci;
    unsigned char *address;
    int file_size;
    s32 length;
    s32 offset;
    s32 remaining;
    s32 rest;

    if (handle == 0) {
        if (mfci_error_callback != 0) {
            mfci_error_callback(mfci_error_object, "E01100307:handl is null.", 0);
        }
        return 0;
    }
    if (nsct < 0) {
        if (mfci_error_callback != 0) {
            mfci_error_callback(mfci_error_object, "E01100308:nsct < 0.(mfCiReqRd)", handle);
        }
        return 0;
    }
    if (buf == 0) {
        if (mfci_error_callback != 0) {
            mfci_error_callback(mfci_error_object, "E01100309:buf is null.(mfCiReqRd)", handle);
        }
        return 0;
    }
    if (nsct == 0) {
        handle->status = 1;
        return 0;
    }

    SVM_Lock();
    handle->transfer_length = 0;
    remaining = handle->sector_count - handle->sector_position;
    handle->request_sectors = (nsct < remaining) ? nsct : remaining;
    offset = handle->sector_position * handle->sector_length;
    length = handle->request_sectors * handle->sector_length;
    if (length == 0) {
        handle->status = 1;
        SVM_Unlock();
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
    SVM_Unlock();
    return handle->request_sectors;
}

int mfCiTell(void *object) {
    const MfCiObject *handle = object;
    if (handle == NULL) {
        if (mfci_error_callback != NULL) {
            mfci_error_callback(mfci_error_object, "E01100306:handl is null.", NULL);
        }
        return 0;
    }
    return handle->sector_position;
}

int mfCiSeek(void *object, int offset, int origin) {
    MfCiObject *handle = object;
    if (handle == NULL) {
        if (mfci_error_callback != NULL) {
            mfci_error_callback(mfci_error_object, "E01100305:handl is null.", NULL);
        }
        return 0;
    }
    SVM_Lock();
    if (origin == 0) {
        handle->sector_position = offset;
    } else if (origin == 2) {
        handle->sector_position = handle->sector_count + offset;
    } else if (origin == 1) {
        handle->sector_position += offset;
    }
    handle->sector_position = (handle->sector_position < handle->sector_count) ? handle->sector_position : handle->sector_count;
    handle->sector_position = (handle->sector_position > 0) ? handle->sector_position : 0;
    SVM_Unlock();
    return handle->sector_position;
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

void *mfCiOpen(const char *filename, void *parameter, int mode) {
    MfCiObject *handle;
    int file_size;

    if (filename == 0) {
        mfci_call_errfn("E01100301:fname is null.(mfCiOpen)", 0);
        return 0;
    }
    if (mode != 0) {
        if (mfci_error_callback != 0) {
            mfci_error_callback(mfci_error_object, "E01100302:rw is illigal.(mfCiOpen)", 0);
        }
        return 0;
    }

    handle = mfci_alloc();
    if (handle == 0) {
        if (mfci_error_callback != 0) {
            mfci_error_callback(mfci_error_object, "E01100303:not enough handle resource.(mfCiOpen)", 0);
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

void mfCiEntryErrFunc(CvFsErrorCallback callback, void *object) {
    mfci_error_callback = callback;
    mfci_error_object = object;
}

void mfCiExecServer(void) {
    s32 i;

    for (i = 0; i < MFCI_MAX_HANDLES; i++) {
    }
}

CvFsInterface mfci_interface = {
    mfCiExecServer,
    mfCiEntryErrFunc,
    mfCiGetFileSize,
    NULL,
    mfCiOpen,
    mfCiClose,
    mfCiSeek,
    mfCiTell,
    mfCiReqRd,
    NULL,
    mfCiStopTr,
    mfCiGetStat,
    mfCiGetSctLen,
    mfCiSetSctLen,
    mfCiGetNumTr,
};

// The retail code performs this read even though its value is discarded.
CvFsInterface *mfCiGetInterface(void) {
    mfci_build[0];
    return &mfci_interface;
}
