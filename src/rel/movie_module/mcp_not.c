#include "types.h"
#include "byte_order.h"
#include "msl/string.h"

void *MEM_Copy(void *dst, const void *src, u32 size) {
    return memcpy(dst, src, size);
}


