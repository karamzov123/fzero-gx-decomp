#include "dolphin/os_address.h"
#include <dolphin/dvd.h>
#include <dolphin/hw_regs.h>

#include "dol/gcci.h"

#define GCCI_MAX_HANDLES 40
#define GCCI_DEFAULT_SECTOR_LENGTH 0x800
#define GCCI_DVD_PRIORITY 2
#define GCCI_CANCEL_TIMEOUT_MS 2000

#define DVD_STATE_FATAL_ERROR -1
#define DVD_STATE_END 0
#define DVD_STATE_CANCELED 10

#define OSTicksToMilliseconds(ticks) ((ticks) / (OS_TIMER_CLOCK / 1000))

typedef enum GcCiStatus {
    GCCI_STATUS_IDLE = 0,
    GCCI_STATUS_COMPLETE = 1,
    GCCI_STATUS_TRANSFERRING = 2,
    GCCI_STATUS_ERROR = 3
} GcCiStatus;

typedef struct GcCiObject {
    signed char used;
    unsigned char reserved_01;
    signed char status;
    unsigned char reserved_03;
    unsigned char reserved_04[4];
    void *transfer_buffer;
    s32 dvd_status;
    s32 sector_length;
    s32 file_size;
    s32 sector_count;
    s32 sector_position;
    s32 transfer_length;
    s32 request_sectors;
    DVDFileInfo file_info;
} GcCiObject;

typedef struct GcCiDebug {
    s32 dvd_status;
    signed char transfer_status;
    unsigned char reserved_05[3];
    s32 canceling;
} GcCiDebug;

GcCiDebug gcci_debug;
void *gcci_error_object;
CvFsErrorCallback gcci_error_callback;
GcCiObject gcci_obj[GCCI_MAX_HANDLES];
// Retail startup reads and writes this trailing word without changing its value.
static volatile u32 sGcCiStartupWord;

extern char gcci_root_dir[256];

s32 DVDGetCommandBlockStatus(const DVDCommandBlock *block);
s32 DVDGetDriveStatus(void);
s32 DVDCancel(DVDCommandBlock *block);
u32 OSGetTick(void);
void DCInvalidateRange(void *addr, u32 nBytes);
void DCStoreRange(void *addr, u32 nBytes);
s32 DVDGetTransferredSize(DVDFileInfo *fileinfo);
void gcci_rd_cbfn(s32 result, DVDFileInfo *file_info);
s32 DVDReadAsyncPrio(DVDFileInfo *fileInfo, void *addr, s32 length, s32 offset, void (*callback)(s32, DVDFileInfo *), s32 prio);
s32 DVDReadPrio(DVDFileInfo *fileInfo, void *addr, s32 length, s32 offset, s32 prio);
s32 DVDClose(DVDFileInfo *fileInfo);
s32 DVDOpen(const char *fileName, DVDFileInfo *fileInfo);
#include "msl/string.h"
char *strcpy(char *dst, const char *src);
char *strcat(char *dst, const char *src);

/* Diagnostic strings in retail order; each array includes its terminator and alignment tail. */
static const char sGcCiBuild[44] = "\nGCCI Ver.1.09 Build:May  9 2003 17:09:53\n";
static const char sGcCiNullHandle[24] = "E0092912:handl is null.";
static const char sGcCiInvalidateNullHandle[24] = "E0040302:handl is null.";
static const char sGcCiInvalidateSize[28] = "E0040303:invalidate size.";
static const char sGcCiCommandNullHandle[24] = "E0040301:handl is null.";
static const char sGcCiCancelFailed[28] = "E0092917:DVDCancel failed.";
static const char sGcCiCancelTimeout[32] = "E0092918:DVDCancel time out.";
static const char sGcCiRequestSectors[32] = "E0092913:nsct < 0.(gcCiReqRd)";
static const char sGcCiRequestBuffer[36] = "E0092914:buf is null.(gcCiReqRd)";
static const char sGcCiOpenNullName[36] = "E0092908:fname is null.(gcCiOpen)";
static const char sGcCiOpenMode[36] = "E0092909:rw is illigal.(gcCiOpen)";
static const char sGcCiOpenHandles[48] = "E0092910:not enough handle resource.(gcCiOpen)";
static const char sGcCiOpenFailed[36] = "E0092911:DVDOpen fail.(gcCiOpen)";
static const char sGcCiSizeNullName[44] = "E0092901:fname is null.(gcCiGetFileSize)";
static const char sGcCiSizeOpenFailed[48] = "E0040201:can't open a file.(gcCiGetFileSize)";
static const char sGcCiSizeCloseFailed[48] = "E0040202:can't close a file.(gcCiGetFileSize)";



static inline void gcci_call_error(const char *message, void *handle) {
    if (gcci_error_callback != 0) {
        gcci_error_callback(gcci_error_object, message, handle);
    }
}


static inline int gcci_is_dvd_finished(const GcCiObject *handle) {
    int done = 0;
    if (handle->dvd_status == DVD_STATE_END || handle->dvd_status == DVD_STATE_CANCELED) {
        done = 1;
    }
    return done;
}



static inline int gcci_is_idle(const GcCiObject *handle) {
    int idle = 0;
    if (handle->status == GCCI_STATUS_COMPLETE || handle->status == GCCI_STATUS_IDLE) {
        idle = 1;
    }
    return idle;
}


static inline void gcci_update_transfer(GcCiObject *handle) {
    int nbyte;
    int read_length;
    unsigned char *fill;

    if (handle->used != 1 || handle->status != GCCI_STATUS_TRANSFERRING) {
        return;
    }
    handle->dvd_status = DVDGetCommandBlockStatus(&handle->file_info.cb);
    gcci_debug.dvd_status = handle->dvd_status;
    switch (handle->dvd_status) {
    case DVD_STATE_FATAL_ERROR:
        handle->status = GCCI_STATUS_ERROR;
        gcci_debug.transfer_status = GCCI_STATUS_ERROR;
        break;
    case DVD_STATE_END:
        read_length = handle->request_sectors * handle->sector_length;
        DCInvalidateRange(handle->transfer_buffer, read_length);
        handle->transfer_length = read_length;
        handle->sector_position += handle->request_sectors;
        if (handle->sector_position * handle->sector_length > handle->file_size) {
            nbyte = handle->sector_position * handle->sector_length - handle->file_size;
            fill = (unsigned char *)((uintptr_t)handle->transfer_buffer + handle->transfer_length - nbyte);
            memset(fill, 0, nbyte);
            DCStoreRange(fill, nbyte);
        }
        handle->status = GCCI_STATUS_COMPLETE;
        gcci_debug.transfer_status = GCCI_STATUS_COMPLETE;
        break;
    case DVD_STATE_CANCELED:
        read_length = DVDGetTransferredSize(&handle->file_info);
        DCInvalidateRange(handle->transfer_buffer, read_length);
        handle->transfer_length = handle->sector_length * (read_length / handle->sector_length);
        handle->sector_position += read_length / handle->sector_length;
        handle->status = gcci_debug.transfer_status = GCCI_STATUS_IDLE;
        break;
    }
}

static inline s32 gcci_is_any_transferring(GcCiObject *table) {
    s32 index;

    for (index = 0; index < GCCI_MAX_HANDLES; index++) {
        if (table[index].used == 1 && table[index].status == GCCI_STATUS_TRANSFERRING) {
            return 1;
        }
    }
    return 0;
}

static inline void gcci_update_table(GcCiObject *table) {
    s32 index;

    for (index = 0; index < GCCI_MAX_HANDLES; index++) {
        gcci_update_transfer(&table[index]);
    }
}


static inline void gcci_StopTr(void *object) {
    GcCiObject *handle;
    int cancel_result;
    u32 start;
    u32 current;
    u32 elapsed;

    handle = object;
    if (handle == 0) {
        gcci_call_error(sGcCiNullHandle, 0);
        return;
    }
    if (handle->status == GCCI_STATUS_COMPLETE || handle->status == GCCI_STATUS_IDLE) {
        return;
    }
    DVDGetCommandBlockStatus(&handle->file_info.cb);
    DVDGetDriveStatus();
    gcci_debug.canceling = 1;
    cancel_result = DVDCancel(&handle->file_info.cb);
    gcci_debug.canceling = 0;
    if (cancel_result < 0) {
        gcci_call_error(sGcCiCancelFailed, handle);
        return;
    }
    start = OSTicksToMilliseconds(OSGetTick());
    while (!gcci_is_dvd_finished(handle)) {
        handle->dvd_status = DVDGetCommandBlockStatus(&handle->file_info.cb);
        gcci_debug.dvd_status = handle->dvd_status;
        current = OSTicksToMilliseconds(OSGetTick());
        elapsed = (current >= start) ? (current - start) : (0xFFFFFFFF - start + current);
        if (elapsed > GCCI_CANCEL_TIMEOUT_MS) {
            gcci_call_error(sGcCiCancelTimeout, handle);
            break;
        }
    }
    handle->status = GCCI_STATUS_IDLE;
    gcci_debug.transfer_status = GCCI_STATUS_IDLE;
    DVDGetCommandBlockStatus(&handle->file_info.cb);
    DVDGetDriveStatus();
}
static inline void gcci_make_path(char *path, const char *filename) {
    char *current;
    u32 length;
    u32 index;

    strcpy(path, gcci_root_dir);
    strcat(path, filename);
    length = (u32)strlen(path);
    current = path;
    for (index = 0; index < length; index++) {
        if (*current == '\\') {
            *current = '/';
        }
        current++;
    }
}


static inline GcCiObject *gcci_find_unused_handle(void) {
    GcCiObject *handle;
    GcCiObject *current;
    int index;

    handle = 0;
    current = gcci_obj;
    for (index = 0; index < GCCI_MAX_HANDLES; current++, index++) {
        if (current->used == 0) {
            handle = &gcci_obj[index];
            break;
        }
    }
    return handle;
}


/* gcCiInit as in CRI's gcci.c (MK Deception decomp, CC0), where it precedes gcci_rd_cbfn. Nothing in this build
 * calls it, so the link strips it; its stores are the first references to the debug record and the error callback
 * pair, which gives .bss its retail order. */
void gcCiInit(void) {
    gcci_debug.transfer_status = 0;
    gcci_error_object = 0;
    gcci_error_callback = 0;
}

void gcci_rd_cbfn(s32 result, DVDFileInfo *file_info) {
}

int gcCiGetNumTr(void *object) {
    const GcCiObject *handle = object;
    if (handle == NULL) {
        if (gcci_error_callback != NULL) {
            gcci_error_callback(gcci_error_object, sGcCiNullHandle, NULL);
        }
        return 0;
    }
    return handle->transfer_length;
}

void gcCiSetSctLen(void *object, int sector_length) {
    GcCiObject *handle = object;
    s32 old_sector_length;
    u32 sector_position;
    u32 byte_position;

    if (handle == NULL) {
        if (gcci_error_callback != NULL) {
            gcci_error_callback(gcci_error_object, sGcCiInvalidateNullHandle, NULL);
        }
    } else {
        old_sector_length = handle->sector_length;
        if ((old_sector_length % 32) != 0) {
            if (gcci_error_callback != NULL) {
                gcci_error_callback(gcci_error_object, sGcCiInvalidateSize, NULL);
            }
        } else {
            sector_position = handle->sector_position;
            byte_position = sector_position * old_sector_length;
            handle->sector_length = sector_length;
            handle->sector_count = (handle->sector_length - 1 + handle->file_size) / handle->sector_length;
            handle->sector_position = (s32)byte_position / handle->sector_length;
            handle->transfer_length = (u32)handle->request_sectors * (u32)sector_length;
        }
    }
}

int gcCiGetSctLen(void *object) {
    const GcCiObject *handle = object;
    if (handle == NULL) {
        if (gcci_error_callback != NULL) {
            gcci_error_callback(gcci_error_object, sGcCiCommandNullHandle, NULL);
        }
        return 0;
    }
    return handle->sector_length;
}

CvFsStatus gcCiGetStat(void *object) {
    const GcCiObject *handle = object;
    if (handle == NULL) {
        if (gcci_error_callback != NULL) {
            gcci_error_callback(gcci_error_object, sGcCiNullHandle, NULL);
        }
        return 0;
    }
    return handle->status;
}

void gcCiStopTr(void *object) {
    GcCiObject *handle;
    int cancel_result;
    u32 start;
    u32 current;
    u32 elapsed;

    handle = object;
    if (handle == 0) {
        gcci_call_error(sGcCiNullHandle, 0);
        return;
    }
    if (handle->status == GCCI_STATUS_COMPLETE || handle->status == GCCI_STATUS_IDLE) {
        return;
    }
    DVDGetCommandBlockStatus(&handle->file_info.cb);
    DVDGetDriveStatus();
    gcci_debug.canceling = 1;
    cancel_result = DVDCancel(&handle->file_info.cb);
    gcci_debug.canceling = 0;
    if (cancel_result < 0) {
        gcci_call_error(sGcCiCancelFailed, handle);
        return;
    }
    start = OSTicksToMilliseconds(OSGetTick());
    while (!gcci_is_dvd_finished(handle)) {
        handle->dvd_status = DVDGetCommandBlockStatus(&handle->file_info.cb);
        gcci_debug.dvd_status = handle->dvd_status;
        current = OSTicksToMilliseconds(OSGetTick());
        elapsed = (current >= start) ? (current - start) : (0xFFFFFFFF - start + current);
        if (elapsed > GCCI_CANCEL_TIMEOUT_MS) {
            gcci_call_error(sGcCiCancelTimeout, handle);
            break;
        }
    }
    handle->status = GCCI_STATUS_IDLE;
    gcci_debug.transfer_status = GCCI_STATUS_IDLE;
    DVDGetCommandBlockStatus(&handle->file_info.cb);
    DVDGetDriveStatus();
}

int gcCiReqRd(void *object, int sectors, void *buffer) {
    int aligned_length;
    GcCiObject *handle = object;
    int offset;
    int length;
    int result;

    if (handle == 0) {
        if (gcci_error_callback != 0) {
            gcci_error_callback(gcci_error_object, sGcCiNullHandle, 0);
        }
        return 0;
    }
    if (sectors < 0) {
        if (gcci_error_callback != 0) {
            gcci_error_callback(gcci_error_object, sGcCiRequestSectors, handle);
        }
        return 0;
    }
    if (buffer == 0) {
        if (gcci_error_callback != 0) {
            gcci_error_callback(gcci_error_object, sGcCiRequestBuffer, handle);
        }
        return 0;
    }
    if (!gcci_is_idle(handle)) {
        return 0;
    }
    if (!gcci_is_dvd_finished(handle)) {
        return 0;
    }
    if (gcci_is_any_transferring(gcci_obj)) {
        return 0;
    }
    if (sectors == 0) {
        handle->status = GCCI_STATUS_COMPLETE;
        gcci_debug.transfer_status = GCCI_STATUS_COMPLETE;
        return 0;
    }
    handle->transfer_length = 0;
    handle->transfer_buffer = buffer;
    handle->request_sectors = sectors;
    gcci_update_table(gcci_obj);
    offset = handle->sector_position * handle->sector_length;
    length = handle->request_sectors * handle->sector_length;
    if (offset + length > handle->file_size) {
        length = handle->file_size - offset;
        if (length < 0) {
            handle->status = GCCI_STATUS_COMPLETE;
            gcci_debug.transfer_status = GCCI_STATUS_COMPLETE;
            return sectors;
        }
    }
    aligned_length = OSRoundUp32B(length);
    DCInvalidateRange(buffer, aligned_length);
    if (gcci_read_mode.synchronous == 0) {
        result = DVDReadAsyncPrio(&handle->file_info, buffer, aligned_length, offset, gcci_rd_cbfn, GCCI_DVD_PRIORITY);
    } else {
        result = DVDReadPrio(&handle->file_info, buffer, aligned_length, offset, GCCI_DVD_PRIORITY);
    }
    if (result == 0) {
        return 0;
    }
    handle->status = GCCI_STATUS_TRANSFERRING;
    gcci_debug.transfer_status = GCCI_STATUS_TRANSFERRING;
    return handle->request_sectors;
}

int gcCiTell(void *object) {
    const GcCiObject *handle = object;
    if (handle == NULL) {
        if (gcci_error_callback != NULL) {
            gcci_error_callback(gcci_error_object, sGcCiNullHandle, NULL);
        }
        return 0;
    }
    return handle->sector_position;
}

int gcCiSeek(void *object, int offset, int origin) {
    GcCiObject *handle = object;
    s32 value;
    s32 max_value;

    if (handle == 0) {
        if (gcci_error_callback != NULL) {
            gcci_error_callback(gcci_error_object, sGcCiNullHandle, NULL);
        }
        return 0;
    }

    if (origin == 0) {
        handle->sector_position = offset;
    } else if (origin == 2) {
        handle->sector_position = handle->sector_count + offset;
    } else if (origin == 1) {
        handle->sector_position += offset;
    }

    max_value = handle->sector_count;
    value = handle->sector_position;
    if (value < max_value) {
        max_value = value;
    }
    handle->sector_position = max_value;

    handle->sector_position = (handle->sector_position > 0) ? handle->sector_position : 0;
    return handle->sector_position;
}

void gcCiClose(void *object) {
    GcCiObject *handle;

    handle = object;
    if (handle == 0) {
        return;
    }
    gcci_StopTr(object);
    DVDClose(&handle->file_info);
    handle->used = 0;
    memset(handle, 0, sizeof(GcCiObject));
}

void *gcCiOpen(const char *filename, void *parameter, int mode) {
    char path[256];
    GcCiObject *handle;
    int file_size;

    if (filename == 0) {
        gcci_call_error(sGcCiOpenNullName, 0);
        return 0;
    }
    if (mode != 0) {
        gcci_call_error(sGcCiOpenMode, 0);
        return 0;
    }
    handle = gcci_find_unused_handle();
    if (handle == 0) {
        gcci_call_error(sGcCiOpenHandles, 0);
        return 0;
    }
    gcci_make_path(path, filename);
    if (DVDOpen(path, &handle->file_info) == 0) {
        gcci_call_error(sGcCiOpenFailed, 0);
        memset(handle, 0, sizeof(*handle));
        return 0;
    }
    handle->sector_length = GCCI_DEFAULT_SECTOR_LENGTH;
    file_size = handle->file_info.length;
    if ((file_size & 0x80000000U) != 0) {
        file_size = 0x7FFFFFFF;
    }
    handle->file_size = file_size;
    handle->sector_count = (int)((unsigned int)handle->file_size + ((unsigned int)handle->sector_length - 1U)) / handle->sector_length;
    handle->sector_position = 0;
    handle->transfer_buffer = 0;
    handle->request_sectors = 0;
    handle->transfer_length = 0;
    handle->status = GCCI_STATUS_IDLE;
    handle->used = 1;
    return handle;
}

int gcCiGetFileSize(const char *filename) {
    char buf[260];
    DVDFileInfo info;
    char *p;
    u32 n;
    u32 i;
    u32 size;

    if (filename == NULL) {
        if (gcci_error_callback != NULL) {
            gcci_error_callback(gcci_error_object, sGcCiSizeNullName, NULL);
        }
        return 0;
    }
    strcpy(buf, gcci_root_dir);
    strcat(buf, filename);
    n = (u32)strlen(buf);
    p = buf;
    for (i = 0; i < n; i++) {
        if (p[i] == '\\') {
            p[i] = '/';
        }
    }
    if (!DVDOpen(buf, &info)) {
        if (gcci_error_callback != NULL) {
            gcci_error_callback(gcci_error_object, sGcCiSizeOpenFailed, NULL);
        }
        return 0;
    }
    size = info.length;
    if (size & ~0x7fffffff) {
        size = 0x7fffffff;
    }
    if (!DVDClose(&info)) {
        if (gcci_error_callback != NULL) {
            gcci_error_callback(gcci_error_object, sGcCiSizeCloseFailed, NULL);
        }
        return 0;
    }
    return size;
}

void gcCiEntryErrFunc(CvFsErrorCallback callback, void *object) {
    gcci_error_callback = callback;
    gcci_error_object = object;
}

static inline void gcci_update_transfers(void) {
    int index = 0;
    GcCiObject *current = gcci_obj;
    do {
        gcci_update_transfer(current);
        index++;
        current++;
    } while (index < 40);
}

void gcCiExecServer(void) { gcci_update_transfers(); }

CvFsInterface gcci_interface = {
    gcCiExecServer,
    gcCiEntryErrFunc,
    gcCiGetFileSize,
    NULL,
    gcCiOpen,
    gcCiClose,
    gcCiSeek,
    gcCiTell,
    gcCiReqRd,
    NULL,
    gcCiStopTr,
    gcCiGetStat,
    gcCiGetSctLen,
    gcCiSetSctLen,
    gcCiGetNumTr,
};

CvFsInterface *gcCiGetInterface(void) {
    sGcCiStartupWord = sGcCiStartupWord;
    memset(gcci_root_dir, 0, sizeof(gcci_root_dir));
    gcci_error_callback = 0;
    gcci_error_object = 0;
    memset(&gcci_debug, 0, sizeof(gcci_debug));
    return &gcci_interface;
}
