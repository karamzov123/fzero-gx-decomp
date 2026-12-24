/* The time tables of the video transport. They are a file of their own; its name is not known.
 *
 * REVIEW NOTE: inferred from sfd_mpv.c's code. MWCC reaches the data a file defines through one base register as
 * soon as a function uses three objects of one section, and sfd_mpv.c's code does so for its .bss. Its time code
 * function uses all three of these tables and addresses each by its own symbol, the way it addresses SFTIM_prate
 * of sfd_tim.c. Measured with the retail compiler: with the three defined in sfd_mpv.c (at file level or inside
 * the function, static or not) they are reached through the base and 55 lines differ; with any one of them
 * defined in another file the function is retail's. MWCC aligns a file's .rodata to 8 bytes, which leaves one
 * possible start for the other file: the first table (the two others start 4 bytes off such a boundary). A
 * separate file for the functions instead would have to cut sfd_mpv.c's code in two places. */
#include "sofdec/sfd_mpv_tables.h"

const int sfmpv_round_frame_rates[9] = {
    0, 24, 24, 25, 30, 30, 50, 60, 60
};

const SfdDropFrameTiming sfmpv_drop_frame_timing_29970 = {
    107892, 17982, 1800, 1798, 28, 30, 10, 2
};

const SfdDropFrameTiming sfmpv_drop_frame_timing_59940 = {
    215784, 35964, 3600, 3596, 56, 60, 10, 4
};
