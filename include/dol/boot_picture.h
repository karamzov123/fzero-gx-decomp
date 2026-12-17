#ifndef DOL_BOOT_PICTURE_H
#define DOL_BOOT_PICTURE_H

#include "types.h"

/* Pointer to the 0x8C000-byte boot picture buffer (lbl_80095EC0 in boot_picture.c),
 * reused as a shared scratch buffer after startup. */
extern void *lbl_801A63D0;

#endif
