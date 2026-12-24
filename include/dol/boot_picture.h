#ifndef DOL_BOOT_PICTURE_H
#define DOL_BOOT_PICTURE_H

#include "types.h"

/* Pointer to the 0x8C000-byte boot picture buffer (boot_picture_image in boot_picture.c),
 * reused as a shared scratch buffer after startup. */
extern void *boot_picture_image_ptr;

#endif
