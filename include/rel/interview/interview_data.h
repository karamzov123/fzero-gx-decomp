#ifndef REL_INTERVIEW_DATA_H
#define REL_INTERVIEW_DATA_H

#include "types.h"
#include "rel/interview/camera_track.h"
#include "rel/interview/cam_params.h"

/* seventeen s32 frame/state thresholds, read by name at their offsets */
typedef struct {
    s32 unread_word_00;
    s32 live_header_frame;
    s32 bgm_fade_frame;
    s32 intro_talk_frame;
    s32 opening_end_frame;
    s32 unread_word_14;
    s32 unread_word_18;
    s32 unread_word_1C;
    s32 unread_word_20;
    s32 ending_frame;
    s32 next_time_frame;
    s32 unread_word_2C;
    s32 thanks_frame;
    s32 thanks_end_frame;
    s32 unlock_notice_frame;
    s32 unlock_notice_end_frame;
    s32 fade_out_frame;
} InterviewThresholds;

typedef struct {
    u8 *menu_name;
    void (*at_4)(void);
    void (*at_8)(void);
    void (*at_C)(void);
    u8 *interview_name;
    void (*at_14)(void);
    void (*at_18)(void);
    void (*at_1C)(void);
} InterviewSubmodeTable;

extern InterviewThresholds interview_timeline;
extern u8 *interview_place_motion_names[4];
extern u8 *interview_question_motion_names[16];
extern u8 *interview_camera_tracks[656];
extern InterviewCameraMove interview_camera_opening[4];
extern InterviewCameraMove interview_camera_closing[3];
extern InterviewSubmodeTable interview_submodes;

#endif
