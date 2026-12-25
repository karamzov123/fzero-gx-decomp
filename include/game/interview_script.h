#ifndef GAME_INTERVIEW_SCRIPT_H
#define GAME_INTERVIEW_SCRIPT_H

#include "types.h"

/* One scripted line of the interview. The dlg/*_int.bin files hold arrays of these records too (interview_load_scripts). */
typedef struct {
    s16 frame;
    char motion[0x12];
    f32 blend_time;
} InterviewCue;
typedef struct {
    s16 unread_leading_half;
    s16 question_talk_frame;
    s16 raise_mike_frame;
    s16 answer_talk_frame;
    InterviewCue cues[5];
    f32 wait_blend_time;
    s16 reply_talk_frame;
    u8 reply_talk[0x10];
    s16 lower_mike_frame;
    s16 closing_talk_frame;
    u8 closing_talk[0x12];
    f32 unread_float_a;
    f32 unread_float_b;
    u8 question[0x80];
    u8 *text; /* what subtitle_start prints (rep_memcard.c) */
} InterviewScript;

void subtitle_start(InterviewScript *script);

#endif
