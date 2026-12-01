#include "msl/math.h"
#include "sofdec/sftst.h"

/* sfd_tst.c (CRI SFD): adjusts the audio time to the time of the system. The library is compiled with
 * deferred inlining, so this file is in the opposite order of the retail code. */

void *memset(void *destination, int value, u32 size);
char *strcpy(char *destination, const char *source);
u32 strlen(const char *string);
int sprintf(char *destination, const char *format, ...);

extern int lbl_12_bss_6988; /* sfadxt_stat */

int sftst_debout_siz = 0;
char *sftst_debout_buf = 0;
char *sftst_debout_round = 0;
char *sftst_debout_write = 0;
SFTST_Work *sftst_last = 0;

static void sftst_ResetHistory(SFTST_Work *work) {
    memset(work->errors, 0, sizeof(work->errors));
    work->average_index = 0;
    work->history_resets++;
}

static void sftst_InitDebout(void) {
    char header[] =
        "tst, help_time_sec, help_time_msec, help_time_64, help_time, mt_max, master_time, "
        "out_time,  mt_ot, mtmax_ot,  diff_l_max, diff_l_min, diff_a_max, tst->diff_a_min, pastat, "
        "adjmode, resethist, excesserr, adj_limit, adj_front, adj_rear,  movave_1st, movave_2nd, "
        " adxt_stat \n\n";

    if (sftst_debout_buf != 0) {
        memset(sftst_debout_buf, 0, sftst_debout_siz);
        sftst_debout_write = sftst_debout_buf;
        strcpy(sftst_debout_buf, header);
        sftst_debout_write += strlen(header);
        sftst_debout_round = sftst_debout_write;
    }
}

void SFTST_Create(SFTST_Work *work) {
    memset(work, 0, sizeof(*work));
    work->test_enabled = 1;
    work->paused = 0;
    work->reset_history = 0;
    work->adjust_enabled = 1;
    work->average_count = 10;
    sftst_ResetHistory(work);
    work->input_time.value = 0;
    work->input_time.scale = 1;
    work->sample_time.value = 0;
    work->sample_time.scale = 1;
    work->output_time.value = 0;
    work->output_time.scale = 1;
    work->tolerance.value = 16683;
    work->tolerance.scale = 1000000;
    work->excess_error.value = 200000;
    work->excess_error.scale = 1000000;
    work->adjustment_start.value = -16683;
    work->adjustment_start.scale = 1000000;
    work->adjustment_offset.value = -16683;
    work->adjustment_offset.scale = 1000000;
    work->previous_sample = -1;
    work->adjusted_time = 0;
    work->maximum_time = 0;
    work->adjustment_count = 0;
    work->positive_adjustments = 0;
    work->negative_adjustments = 0;
    work->history_resets = 0;
    work->excess_resets = 0;
    work->average = 0;
    work->adjusted_average = 0;
    work->front_max = 0;
    work->front_min = 0;
    work->rear_max = 0;
    work->rear_min = 0;
    sftst_InitDebout();
}

/* SFTST_SetTstFlg */
void fn_12_30A20(SFTST_Work *work, int value) {
    work->test_enabled = value;
}

/* SFTST_SetTolerance */
void fn_12_30A0C(SFTST_Work *work, SFTST_Time *value) {
    work->tolerance = *value;
}

/* SFTST_SetExcessErr */
void fn_12_309F8(SFTST_Work *work, SFTST_Time *value) {
    work->excess_error = *value;
}

/* SFTST_SetAdjStart */
void fn_12_309E4(SFTST_Work *work, SFTST_Time *value) {
    work->adjustment_start = *value;
}

/* SFTST_SetAdjPoff */
void fn_12_309D0(SFTST_Work *work, SFTST_Time *value) {
    work->adjustment_offset = *value;
}

/* SFTST_SetMovaveRange */
void fn_12_309C0(SFTST_Work *work, int value) {
    if (value > 0) {
        work->average_count = value;
    }
}

/* SFTST_Pause */
void fn_12_309B8(SFTST_Work *work, int value) {
    work->paused = value;
}

/* SFTST_SetAdjFlg */
void fn_12_309B0(SFTST_Work *work, int value) {
    work->adjust_enabled = value;
}

static s64 sftst_Scale(SFTST_Time *time, s64 scale) {
    return scale * time->value / time->scale;
}

/* SFTST_GoNextFrame */
void fn_12_30930(SFTST_Work *work, SFTST_Time *elapsed) {
    if (work->adjust_enabled == 0) {
        work->output_time.value += sftst_Scale(elapsed, work->output_time.scale);
    }
}

static int sftst_Average(SFTST_Work *work) {
    int i;
    int sum = 0;

    for (i = 0; i < work->average_count; i++) {
        sum += work->errors[i];
    }
    return sum / work->average_count;
}

static void sftst_MoveHistory(SFTST_Work *work, int value) {
    int i;

    for (i = 0; i < work->average_count; i++) {
        work->errors[i] -= value;
    }
}

static int sftst_GetMsec(SFTST_Time *time) {
    double value = 1000.0 * ((double)time->value / (double)time->scale) + 0.5;

    return (int)value > value ? (int)value - 1 : (int)value;
}

static void sftst_Debout(SFTST_Work *work) {
    char message[256];
    int length;

    sftst_last = work;
    if (sftst_debout_buf != 0) {
        length = sprintf(message,
                         "%08X, %d, %d, %08X%08X, %d, %d, %d, %d,   %d, %d,   %d, %d, %d, %d,   %d, %d, "
                         "  %d, %d, %d, %d, %d,   %d, %d,   %d \n",
                         work, (int)(work->sample_time.value / work->sample_time.scale),
                         sftst_GetMsec(&work->sample_time), (int)(work->sample_time.value >> 32),
                         (int)work->sample_time.value, (int)(work->sample_time.value & 0x7FFFFFFF),
                         (int)work->maximum_time, (int)work->input_time.value, (int)work->output_time.value,
                         (int)(work->input_time.value - work->output_time.value),
                         (int)(work->maximum_time - work->output_time.value), work->front_max, work->front_min,
                         work->rear_max, work->rear_min, work->paused, work->reset_history, work->history_resets,
                         work->excess_resets, work->adjustment_count, work->positive_adjustments,
                         work->negative_adjustments, work->average, work->adjusted_average, lbl_12_bss_6988);
        strcpy(sftst_debout_write, message);
        sftst_debout_write += length;
        if (sftst_debout_write >= sftst_debout_buf + sftst_debout_siz - 0x400) {
            sftst_debout_write = sftst_debout_round;
        }
    }
}

#define SFTST_MAX(a, b) ((a) > (b) ? (a) : (b))
#define SFTST_MIN(a, b) ((a) < (b) ? (a) : (b))

/* SFTST_Calc */
void fn_12_2FE60(SFTST_Work *work, SFTST_Time *master, SFTST_Time *sample, SFTST_Time *output) {
    s64 estimated;
    s64 steps;
    s64 adjustment;
    s64 magnitude;
    s64 mean;
    s64 limit;
    int difference;

    if (sample->scale == 1 || work->test_enabled == 0) {
        *output = *master;
        return;
    }
    master->value = SFTST_MAX(work->maximum_time, master->value);
    if (work->paused == 1) {
        work->reset_history = 0;
    } else if (work->reset_history == 0) {
        if (master->value > work->maximum_time) {
            work->reset_history = 1;
            if (work->previous_sample == -1) {
                adjustment = sftst_Scale(&work->adjustment_start, master->scale);
            } else {
                adjustment = sftst_Scale(&work->adjustment_offset, master->scale);
            }
            work->previous_sample = sample->value;
            work->adjusted_time = master->value + adjustment;
            sftst_ResetHistory(work);
        } else if (work->adjust_enabled == 0) {
            work->reset_history = 1;
        }
    }
    work->maximum_time = SFTST_MAX(work->maximum_time, master->value);
    if (work->previous_sample == -1) {
        estimated = 0;
    } else {
        estimated = work->adjusted_time + (sample->value - work->previous_sample) * master->scale / sample->scale;
    }
    if (work->reset_history == 0) {
        if (work->maximum_time < estimated) {
            if (work->adjust_enabled != 0) {
                work->previous_sample = sample->value;
                work->adjusted_time = work->maximum_time;
            } else {
                work->previous_sample = sample->value;
                work->adjusted_time = work->output_time.value;
            }
            work->adjustment_count++;
        }
    } else if (work->adjust_enabled == 1) {
        s64 distance;
        s64 excess;
        s64 absolute;

        absolute = ((distance = master->value - estimated) < 0) ? -distance : distance;
        excess = sftst_Scale(&work->excess_error, master->scale);
        if (excess < absolute) {
            work->previous_sample = sample->value;
            work->adjusted_time = master->value;
            sftst_ResetHistory(work);
            work->excess_resets++;
        } else {
            work->errors[work->average_index++ % work->average_count] = distance;
            mean = sftst_Average(work);
            work->average = mean;
            work->adjusted_average = mean;
            limit = master->scale * work->tolerance.value / work->tolerance.scale;
            magnitude = mean < 0 ? -mean : mean;
            if (limit < magnitude) {
                if (limit < mean) {
                    steps = mean * 2 / limit - 1;
                    work->positive_adjustments += (int)steps;
                } else {
                    steps = mean * 2 / limit + 1;
                    work->negative_adjustments += (int)-steps;
                }
                adjustment = steps * limit / 2;
                work->previous_sample = sample->value;
                work->adjusted_time = estimated + adjustment;
                sftst_MoveHistory(work, adjustment);
                work->adjusted_average = sftst_Average(work);
            }
        }
    }
    if (work->previous_sample == -1) {
        estimated = 0;
    } else {
        estimated = work->adjusted_time + (sample->value - work->previous_sample) * master->scale / sample->scale;
    }
    output->value = estimated;
    output->scale = master->scale;
    if (output->value < work->output_time.value) {
        *output = work->output_time;
    }
    work->input_time = *master;
    work->sample_time = *sample;
    work->output_time = *output;
    difference = master->value - output->value;
    if (work->reset_history == 0) {
        work->front_max = SFTST_MAX(work->front_max, difference);
        work->front_min = SFTST_MIN(work->front_min, difference);
    } else {
        work->rear_max = SFTST_MAX(work->rear_max, difference);
        work->rear_min = SFTST_MIN(work->rear_min, difference);
    }
    sftst_Debout(work);
}
