#include "types.h"

#pragma use_lmw_stmw on

typedef int (*fn_8007E96C_Compare)(const void *, const void *);

/* MSL bsearch */
void *fn_8007E96C(const void *key, const void *table_base, u32 num_members, u32 member_size,
                  fn_8007E96C_Compare compare_members) {
    const char *mid_point;
    u32 left;
    u32 right;
    u32 mid;
    const char *base;
    int cmp;

    if (!key || !table_base || !num_members || !member_size || !compare_members) {
        return 0;
    }

    base = table_base;

    if ((cmp = (*compare_members)(key, base)) == 0) {
        return (void *)base;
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
