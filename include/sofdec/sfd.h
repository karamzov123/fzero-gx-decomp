#ifndef SOFDEC_SFD_H
#define SOFDEC_SFD_H

#include "types.h"

/* GX views: fields beyond the recovered accesses remain unnamed. */
typedef struct SfdPlaybackSettings {
    u8 values_before_frame_rate[0x14];
    int frame_rate_code;
} SfdPlaybackSettings;

typedef struct SfdHandle {
    u8 create_config_bytes[0x44];
    int server_request;
    int playback_state;
    u8 rest_before_playback_settings[0x8C0];
    SfdPlaybackSettings playback_settings;
} SfdHandle;

typedef struct SfdLibraryWork {
    u8 rest_before_handles[0x204];
    SfdHandle* handles[8];
} SfdLibraryWork;

typedef struct SfdTimerSummary {
    long long total;
    long long minimum;
    long long maximum;
    int count;
    u8 unused_tail[4];
} SfdTimerSummary;

int SFD_IsSvrWait(void);
void SFTIM_GetTimeOneFrmVideo(SfdHandle* handle, s32* value, s32* scale);
void SFTMR_AddTsum(SfdTimerSummary* summary, long long elapsed);

#endif
