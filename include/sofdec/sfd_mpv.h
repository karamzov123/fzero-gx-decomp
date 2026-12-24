#ifndef SOFDEC_SFD_MPV_H
#define SOFDEC_SFD_MPV_H

#include "sofdec/mpv_context.h"
#include "sofdec/sfd_frame.h"

/* The video transport (sfd_mpv.c, sfd_mpvf.c). */

struct SfdHandle;

/* SFD_SetMpvParaTbl: the sizes and buffers of the frame pool. */
typedef struct SfdMpvParameters {
    int chroma_width;
    int chroma_height;
    int width;
    int height;
    u8 *reference_buffer;
    int maximum_width;
    int maximum_height;
    s32 frame_count;
    u8 *frame_buffer;
} SfdMpvParameters;

typedef struct SfdMpvFrame {
    int state; /* 0 free, 1 decoding, 2 ready, 3 drawn, 4 referenced and ready */
    void *frame_buffer;
    int time_value;
    int time_scale;
    int error_count;
    int recovered_count;
    int concat_count;
    int stream_time_value;       /* the time before and after the concatenated movies are added */
    int total_time_value;
    MwsPictureUserData *picture_user;
    MPVPictureAttributes picture;
} SfdMpvFrame;

/* SFD_SetPicUsrBuf: the game's buffer for picture user data. The first element receives the data of the picture
 * that is being decoded, the others belong to the frames. */
typedef struct SfdPictureUserBuffer {
    u8 *buffer;
    int count;
    int element_size;
    u8 *current;
    int current_size;
    MwsPictureUserData frames[16];
} SfdPictureUserBuffer;

/* The context of transport 2. */
typedef struct SfdMpvFrameWork {
    MPVContext *decoder;
    SfdMpvParameters parameters;
    u8 *reference_buffers[2];
    u8 *frame_buffers[16];
    SfdMpvFrame *drawn_frame;
    int link_state;          /* 2 to 5: which pictures can be decoded after a skipped one */
    int delimiter_mask; /* the start codes that decoding resumes at */
    int decoder_terminated;
    int gop_state;
    int skip_count;          /* pictures skipped since the last decoded one */
    int concat_count;        /* movies joined so far */
    MPVPictureAttributes picture;
    int group_count;
    int group_changed;
    int enough_data;         /* bytes in the ring that let playback start */
    int pts_temporal_reference;
    int pts_group_pictures;
    int pts_last_picture;
    SfdPtsEntry pts;
    int forward_plane;
    int backward_plane;
    MPVPlaneSet planes[2];
    SfdMpvFrame *reference_frames[2];
    SfdMpvFrame *pending_frame; /* the first field of a frame is decoded */
    int frame_count;
    SfdMpvFrame frames[16];
    SfdPictureUserBuffer picture_user;
} SfdMpvFrameWork;

void SFD_SetMpvParaTbl(SfdMpvParameters *parameters, void **reference_buffers, void **frame_buffers); /* SFD_SetMpvParaTbl */
void SFD_CalcYccPlane(void *buffer, int width, int height, MPVPlaneSet *planes);                     /* SFD_CalcYccPlane */
int SFD_SetMpvCond(struct SfdHandle *handle, int condition, intptr_t value);                       /* SFD_SetMpvCond */
int SFD_GetNumDecPool(struct SfdHandle *handle, int *count);                                          /* SFD_GetNumDecPool */
int SFD_IsNextFrmReady(struct SfdHandle *handle);                                                      /* SFD_IsNextFrmReady */
int SFD_SetPicUsrBuf(struct SfdHandle *handle, void *buffer, int count, int element_size);           /* SFD_SetPicUsrBuf */

#endif
