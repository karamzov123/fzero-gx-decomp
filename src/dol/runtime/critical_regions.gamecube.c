#include "types.h"

extern void *malloc(unsigned long size);
extern void free(void *allocation);
extern u8 __lower_map[256];

void __begin_critical_region(int region);
void __end_critical_region(int region);

void __kill_critical_regions(void) {
}

void __begin_critical_region(int region) {
    (void)region;
}

void __end_critical_region(int region) {
    (void)region;
}
