#include "types.h"
#include "sofdec/sfd.h"

/* --- rel/movie_module/SFTMR_AddTsum.c --- */
void SFTMR_AddTsum(SfdTimerSummary *summary, long long elapsed) {
    long long minimum;
    long long maximum;
    summary->total += elapsed;
    minimum = summary->minimum;
    if (elapsed < minimum) {
        minimum = elapsed;
    }
    summary->minimum = minimum;
    maximum = summary->maximum;
    elapsed = maximum < elapsed ? elapsed : maximum;
    summary->maximum = elapsed;
    summary->count++;
}

/* --- rel/movie_module/SFTMR_InitTsum.c --- */
struct SfdTimerSummaryWords {
    u32 total_hi;
    u32 total_lo;
    u32 minimum_hi;
    u32 minimum_lo;
    u32 maximum_hi;
    u32 maximum_lo;
    u32 count;
};

void SFTMR_InitTsum(struct SfdTimerSummaryWords *summary) {
    summary->total_lo = 0;
    summary->total_hi = 0;
    summary->minimum_lo = -1;
    summary->minimum_hi = (0x80000000 - 1);
    summary->maximum_lo = 0;
    summary->maximum_hi = 0;
    summary->count = 0;
}
