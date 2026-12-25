#ifndef DOL_ADX_FS_H
#define DOL_ADX_FS_H

/* CRI ADXF file system state. adx_fini.c (ADXF_Init/ADXF_Finish) defines every object ahead of its
 * code, so MWCC addresses them off one base there; adx_fs.c reads them by name. Merged into one TU,
 * adx_fs.c's functions would share that base too, which retail's do not. */

#include "types.h"
#include "sofdec/sj.h"

typedef struct ADXStream ADXStream;

typedef struct ADXFCommandRecord {
    u8 command;
    u8 phase;
    u16 sequence;
    struct ADXFFile *file;
    s32 position;
    s32 length;
} ADXFCommandRecord;

typedef struct ADXFFile {
    s8 used;
    s8 state;
    s8 sjflag;
    s8 stop_requested;
    ADXStream *stm;
    SJ *sj;
    u8 reserved_0C[8];
    s32 skpos;
    u8 reserved_18[8];
    s32 rdsct;
    void *buf;
    s32 bsize;
    u8 reserved_2C[0x18];
} ADXFFile;

/* An archive partition (ADXF_LoadPartition's work area): the archive's name and directory, and its files' sector
 * counts, 16 or 32 bits each by `type`. */
typedef struct AdxfPartitionEntry {
    u8 pad_000[8];
    s32 count;
    u8 pad_00C[3];
    s8 type;
    char filename[0x100];
    void *directory;
    s32 offset;
    union {
        struct {
            u16 first;
            u16 sectors[1];
        } narrow;
        struct {
            u32 first;
            u32 sectors[1];
        } wide;
    } files;
} AdxfPartitionEntry;

extern s32 adxf_init_cnt;            /* ADXF_Init reference count */
extern s32 adx_fini_unread_minus_one;            /* reset to -1 */
extern s32 adx_fini_cleared_s32_a;
extern s32 adx_fini_cleared_s32_b;
extern s32 adxf_history_next;            /* next command history slot */
extern u16 adxf_command_counts[16];        /* per-command sequence counters */
extern ADXFCommandRecord adxf_history[16]; /* command history */
extern s32 adxf_ocbi_flag;            /* 1: invalidate the read buffer on close */
extern AdxfPartitionEntry *adxf_partitions[256]; /* partition table */
extern ADXFFile adxf_obj[16];   /* ADXF handles */

#endif
