#ifndef DOL_AV_SYSTEM_FLAGS_H
#define DOL_AV_SYSTEM_FLAGS_H

/* av_system_flags */
#define AV_SYSTEM_EXTRA_MEM 0x1  /* the memory above 24 MB of a development console is free for the game */
#define AV_SYSTEM_LOCKED_CACHE 0x2
#define AV_SYSTEM_SECOND_FIFO 0x4
#define AV_SYSTEM_DEV_CONSOLE 0x8  /* more than 24 MB of memory */
#define AV_SYSTEM_ONE_FRAME_BUFFER 0x10
#define AV_SYSTEM_NO_BUFFER_SWAP 0x20

#endif
