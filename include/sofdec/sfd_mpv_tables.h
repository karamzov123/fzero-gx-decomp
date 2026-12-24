#ifndef SOFDEC_SFD_MPV_TABLES_H
#define SOFDEC_SFD_MPV_TABLES_H

/* The time tables of the video transport (sfd_mpv_tables.c), used by sfd_mpv.c. */

/* Each ten-minute block starts with a full minute of frame numbers. */
typedef struct SfdDropFrameTiming {
    int frames_per_hour;
    int frames_per_block;
    int frames_first_minute;
    int frames_per_drop_minute;
    int frames_first_second;
    int frames_per_second;
    int minutes_per_block;
    int dropped_frames;
} SfdDropFrameTiming;

extern const int sfmpv_round_frame_rates[9];             /* frames per second, rounded, by frame rate code */
extern const SfdDropFrameTiming sfmpv_drop_frame_timing_29970; /* 29.97 frames per second */
extern const SfdDropFrameTiming sfmpv_drop_frame_timing_59940; /* 59.94 frames per second */

#endif
