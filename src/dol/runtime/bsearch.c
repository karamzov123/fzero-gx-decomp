#include "types.h"

typedef int (*fn_8007E96C_Compare)(const void *, const void *);

/* MSL bsearch */
void *bsearch(const void *key, const void *table_base, u32 num_members, u32 member_size,
                  fn_8007E96C_Compare compare_members) {
    u32 left;
    u32 right;
    u32 mid;
    int cmp;
    const char *mid_point;

    if (!key || !table_base || !num_members || !member_size || !compare_members) {
        return 0;
    }

    mid_point = table_base;

    cmp = (*compare_members)(key, mid_point);
    if (cmp == 0) {
        return (void *)mid_point;
    }

    if (cmp < 0) {
        return 0;
    }

    left = 1;
    right = num_members - 1;

    while (left <= right) {
        mid = (left + right) / 2;
        mid_point = (const char *)table_base + member_size * mid;
        cmp = (*compare_members)(key, mid_point);
        if (cmp == 0) {
            return (void *)mid_point;
        } else if (cmp < 0) {
            right = mid - 1;
        } else {
            left = mid + 1;
        }
    }

    return 0;
}
