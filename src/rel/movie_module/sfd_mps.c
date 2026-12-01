#include "sofdec/mps.h"
#include "sofdec/sfd_handle.h"

/* sfd_mps.c (CRI SFD): the transport that decodes the MPEG system stream. The library is compiled with
 * deferred inlining, so this file is in the opposite order of the retail code. */

typedef void (*SfmpsElementFn)(void *argument, int element_id);

typedef struct SfmpsWork {
    MpsHandle *decoder;
    int max_video_bound;
    int max_audio_bound;
    int video_pts_baseline;
    int audio_pts_baseline;
    int concat_count;
    int previous_video_stream;
    int previous_audio_stream;
    int first_video_stream;
    int first_audio_stream;
    int selected_video_id;
    int selected_audio_id;
    int delimiter_state;
    SJ *element_outputs[0x44];
    SfmpsElementFn element_callback;
    void *element_argument;
    u8 unknown_14C[0x1C];
} SfmpsWork;

typedef struct SfmpsLibWork {
    MpsErrorFn error_callback;
    void *error_object;
    int error;
    int handle_count;
    MpsHandle handles[32];
} SfmpsLibWork;

#define SFMPS_WORK(handle) ((SfmpsWork *)(handle)->transports[1].context)

int fn_12_21E94(SfdHandle *handle, int index);                        /* SFBUF_GetWTot */
int fn_12_21F28(SfdHandle *handle, int index);                        /* SFBUF_GetRTot */
int fn_12_22008(SfdHandle *handle, int index, int amount);            /* SFBUF_RingAddRead */
int fn_12_22254(SfdHandle *handle, int index, int amount, int value); /* SFBUF_RingAddWrite */
int fn_12_22390(SfdHandle *handle, int index, SfdBufferTransfer *transfer); /* SFBUF_RingGetRead */
int fn_12_224FC(SfdHandle *handle, int index, SfdBufferTransfer *transfer); /* SFBUF_RingGetWrite */
void fn_12_22668(SfdHandle *handle, int index, int channel, SfdBufferChannel *output); /* SFBUF_GetUoch */
int fn_12_231F8(SfdHandle *handle);                                   /* SFCON_IsSystemEndcodeSkip */
int fn_12_23250(SfdHandle *handle);                                   /* SFCON_IsEndcodeSkip */
void fn_12_245C4(SfdHandle *handle);                                  /* SFHDS_ReprocessHdr */
int fn_12_247BC(SfdHandle *handle, int type, const u8 *data, int size, int *header_flag); /* SFHDS_SetHdr */
int fn_12_2CF20(SfdHandle *handle, int index, SfdPtsEntry *entry);    /* SFPTS_WritePtsQue */
void *fn_12_57F0(void *destination, const void *source, u32 size);    /* MEM_Copy */

int fn_12_266A8(SfdHandle *handle);
int fn_12_26684(SfdHandle *handle);
int fn_12_26664(SfdHandle *handle);
int fn_12_250F0(SfdHandle *handle);
int fn_12_2507C(SfdHandle *handle);
int fn_12_25074(SfdHandle *handle);
int fn_12_2506C(SfdHandle *handle);
int fn_12_25064(SfdHandle *handle);
int fn_12_2505C(SfdHandle *handle, int state);
int fn_12_25034(SfdHandle *handle, void *transfer);
int fn_12_2500C(SfdHandle *handle, int parameter, int value);
int fn_12_24FE4(SfdHandle *handle, void *transfer);
int fn_12_24FBC(SfdHandle *handle, int parameter, int value);
int fn_12_24EA0(SfdHandle *handle, int parameter, int value);

/* SFD_tr_sd_mps */
const SfdTransportInterface lbl_12_rodata_B90 = {
    fn_12_266A8, fn_12_26684, fn_12_26664, fn_12_250F0, fn_12_2507C, fn_12_25074, fn_12_2506C,
    fn_12_25064, fn_12_2505C, fn_12_25034, fn_12_2500C, fn_12_24FE4, fn_12_24FBC, fn_12_24EA0,
};

typedef int (*SfmpsCopyFn)(SfdHandle *handle, int stream_index, const u8 *data, int size, int pts);

int fn_12_25DA8(SfdHandle *handle, int stream_index, const u8 *data, int size, int pts);
int fn_12_25AAC(SfdHandle *handle, int stream_index, const u8 *data, int size, int pts);
int fn_12_25748(SfdHandle *handle, int stream_index, const u8 *data, int size, int pts);
int fn_12_25740(SfdHandle *handle, int stream_index, const u8 *data, int size, int pts);

/* sfmps_CopyPketFn */
const SfmpsCopyFn lbl_12_rodata_BC8[4] = {fn_12_25DA8, fn_12_25AAC, fn_12_25748, fn_12_25740};

SfmpsLibWork lbl_12_bss_7E8C; /* sfmps_libwork */
int lbl_12_bss_7E88;          /* copy_sj_error */

/* SFD_SetElementOutSj */
int fn_12_26734(SfdHandle *handle, int element_id, SJ *stream, SfmpsElementFn callback, void *argument) {
    SfmpsWork *work;

    if (fn_12_24990(handle) != 0) {
        return fn_12_24A88(0, 0xFF000171);
    }
    if (element_id < 0xBC || element_id > 0xFF) {
        return 0;
    }
    work = SFMPS_WORK(handle);
    work->element_callback = callback;
    work->element_argument = argument;
    work->element_outputs[element_id - 0xBC] = stream;
    return 0;
}

/* WARNING: compiler-diff device, not original code: retail keeps the test of a constant size; with
 * propagation on, MWCC removes it (15 words). */
#pragma opt_propagation off
/* SFMPS_Init */
int fn_12_266A8(SfdHandle *handle) {
    int result;
    int size = sizeof(SfmpsWork);

    if (size > (int)sizeof(handle->mps_work)) {
        result = fn_12_24A88(0, 0xFF000D0C);
    } else {
        result = 0;
    }
    if (result != 0) {
        for (;;) {
        }
    }
    if (fn_12_6ECC(32, &lbl_12_bss_7E8C) != 0) {
        return fn_12_24A88(0, 0xFF000D01);
    }
    lbl_12_bss_7E88 = 0;
    return 0;
}
#pragma opt_propagation reset

/* SFMPS_Finish */
int fn_12_26684(SfdHandle *handle) {
    fn_12_6DE8();
    return 0;
}

int fn_12_26534(SfdHandle *handle);

/* SFMPS_ExecServer */
int fn_12_26664(SfdHandle *handle) {
    return fn_12_26534(handle);
}

static int sfmps_GetRead(SfdHandle *handle, const u8 **data, int *size, int *readable) {
    SfdBufferTransfer transfer;
    int result;

    result = fn_12_22390(handle, handle->transports[1].parameter_10, &transfer);
    if (result != 0) {
        return result;
    }
    *size = transfer.chunks[0].len;
    *data = transfer.chunks[0].data;
    *readable = *size + transfer.chunks[1].len;
    return 0;
}

static int sfmps_AddRead(SfdHandle *handle, int size) {
    int read_result;
    int result;

    read_result = fn_12_22008(handle, handle->transports[1].parameter_10, size);
    result = 0;
    if (read_result != 0) {
        result = read_result;
    }
    return result;
}

int fn_12_26218(SfdHandle *handle, const u8 *data, u32 length, int *consumed, int readable);
void fn_12_252A0(SfdHandle *handle);

static int sfmps_ExecServerLoop(SfdHandle *object, int limit) {
    int result;
    int size;
    const u8 *data;
    int total;
    int readable;
    int consumed;
    /* WARNING: compiler-diff device, not original code: without the copy of the handle 22 words of
     * fn_12_26534 have other registers. */
    SfdHandle *handle = object;

    result = 0;
    total = 0;
    while (total < limit) {
        result = sfmps_GetRead(handle, &data, &size, &readable);
        if (result != 0) {
            break;
        }
        result = fn_12_26218(handle, data, size, &consumed, readable);
        if (result != 0) {
            break;
        }
        if (consumed == 0) {
            break;
        }
        result = sfmps_AddRead(handle, consumed);
        if (result != 0) {
            break;
        }
        total += consumed;
    }
    if (handle->playback_state == 2) {
        fn_12_252A0(handle);
    }
    return result;
}

/* WARNING: compiler-diff device, not original code: retail calls this function; without the pragma
 * -inline auto expands it in fn_12_26664. */
#pragma dont_inline on
/* sfmps_ExecServerSub */
int fn_12_26534(SfdHandle *handle) {
    int term1 = fn_12_21D30(handle, handle->transports[1].parameter_18);
    int term2 = fn_12_21D30(handle, handle->transports[1].parameter_14);
    int term3 = fn_12_21D30(handle, handle->transports[1].parameter_1C);

    if ((term1 & term2 & term3) == 1) {
        return 0;
    }
    return sfmps_ExecServerLoop(handle, 0x7FFFFFFF);
}
#pragma dont_inline reset

static SfdSeeSystem *sfmps_GetSeekSystem(SfdHandle *handle) {
    SfdSeeWork *see = handle->seek_state.work;

    if (see == 0) {
        return 0;
    }
    if (SFMPS_WORK(handle)->concat_count > 0) {
        return 0;
    }
    return &see->system;
}

static int sfmps_IsBufferEnd(SfdHandle *handle, const u8 *data, int size) {
    SfdBufferState *buffers = handle->buffers;
    SfdBufferState *buffer = &buffers[handle->transports[1].parameter_10];

    if (buffer->work.ring.supply.kind == 0 &&
        (buffer->work.ring.supply.extra_size != 0 || buffer->work.ring.supply.field_14 != 0)) {
        return 0;
    }
    if (data + size == buffer->work.ring.supply.buffer + buffer->work.ring.supply.buffer_size) {
        return 1;
    }
    return 0;
}

static void sfmps_SaveSystemHeader(MpsHandle *decoder, SfdSeeSystem *seek, const u8 *data, int size) {
    MpsSystemHeader system;
    SfdSystemHeaders *headers = &seek->headers;
    u8 *destination;
    int copy_size;

    fn_12_68D4(decoder, &system);
    copy_size = 0xB0;
    if (size < copy_size) {
        copy_size = size;
    }
    if (system.video_bound > 0) {
        headers->length[0] = copy_size;
        destination = headers->data[0];
    } else if (system.audio_bound > 0) {
        headers->length[1] = copy_size;
        destination = headers->data[1];
    } else {
        return;
    }
    fn_12_57F0(destination, data, copy_size);
}

int fn_12_2559C(SfdHandle *handle, const u8 *data, int size, int readable);
int fn_12_25FA8(SfdHandle *handle, const u8 *data, int available, int *consumed, int *copied);

/* WARNING: compiler-diff device, not original code: the signed copy of the size (2 words), and the test
 * for zeros and the search for a delimiter written out (more than 100 words as helpers). */
/* sfmps_DecodeOneUnit */
int fn_12_26218(SfdHandle *handle, const u8 *data, u32 length, int *consumed, int readable) {
    int size = length;
    int amount;
    int unit;
    int is_zero;
    int i;
    const s8 *bytes;
    int skip;
    MpsHandle *decoder;
    int result = 0;
    SfdSeeSystem *system;
    int header_flags;
    int decoded;
    int packet_consumed;
    int copied;

    *consumed = 0;
    decoder = SFMPS_WORK(handle)->decoder;
    if (fn_12_2559C(handle, data, size, readable) == 0) {
        return 0;
    }
    if (fn_12_654C(decoder, data, size, &decoded, &header_flags) != 0) {
        result = fn_12_24A88(handle, 0xFF000D03);
    }
    if ((header_flags & MPS_DELIM_SYSHD) != 0) {
        system = sfmps_GetSeekSystem(handle);
        if (system != 0 && system->active == 0) {
            sfmps_SaveSystemHeader(decoder, system, data, size);
        }
    }
    if (header_flags == MPS_DELIM_END && fn_12_23250(handle) != 0) {
        SFMPS_WORK(handle)->concat_count++;
        *consumed = 4;
    } else if (header_flags == MPS_DELIM_END && fn_12_231F8(handle) != 0) {
        *consumed = 4;
    } else if (header_flags == 0) {
        unit = handle->create_config.buffer.ring_alignment;
        if (size >= unit + 3) {
            bytes = (const s8 *)data;
            for (i = 0; i < unit; i++) {
                if (*bytes++ != 0) {
                    is_zero = 0;
                    goto zero_done; /* The test for zeros is written out (device above). */
                }
            }
            is_zero = 1;
        zero_done:
            if (is_zero) {
                skip = unit;
                goto skip_done; /* The search is written out (device above). */
            }
        }
        amount = 0;
        while (size >= 4) {
            if ((fn_12_67A4(data) & (MPS_DELIM_END | MPS_DELIM_PKET | MPS_DELIM_PACK)) != 0) {
                skip = amount;
                goto skip_done; /* The search is written out (device above). */
            }
            amount++;
            data++;
            size--;
        }
        if (size > 0 && size < 4) {
            if (sfmps_IsBufferEnd(handle, data, size)) {
                amount += size;
            }
        }
        skip = amount;
    skip_done:
        *consumed = skip;
    } else if ((header_flags & MPS_DELIM_PKET) == 0) {
        result = fn_12_24A88(handle, 0xFF000D05);
    } else {
        data += decoded;
        size -= decoded;
        result = fn_12_25FA8(handle, data, size, &packet_consumed, &copied);
        if (copied == 1) {
            *consumed = decoded + packet_consumed;
        }
    }
    return result;
}

static int sfmps_CopyToSj(SJ *sj, const u8 *data, int size) {
    SJCK second;
    SJCK first;

    if (sj->interface->get_num_data(sj, 0) < size) {
        return 0;
    }
    sj->interface->get_chunk(sj, 0, size, &first);
    fn_12_57F0(first.data, data, first.len);
    sj->interface->put_chunk(sj, 1, &first);
    if (first.len == 0) {
        return 0;
    }
    size -= first.len;
    data += first.len;
    if (size > 0) {
        sj->interface->get_chunk(sj, 0, size, &second);
        fn_12_57F0(second.data, data, second.len);
        sj->interface->put_chunk(sj, 1, &second);
        if (second.len != size) {
            lbl_12_bss_7E88++;
        }
    }
    return 1;
}

static int sfmps_CopyToElement(SfmpsWork *work, SJ *output, int stream_id, const u8 *data, int size) {
    void *argument = work->element_argument;
    SfmpsElementFn callback = work->element_callback;
    int result;

    result = sfmps_CopyToSj(output, data, size);
    if (result == 1 && callback != 0) {
        callback(argument, stream_id);
    }
    return result;
}

/* sfmps_CopyPketData */
int fn_12_25FA8(SfdHandle *handle, const u8 *data, int available, int *consumed, int *copied) {
    SfmpsWork *work;
    int result;
    MpsPacketHeader header;
    int stream_id;
    int stream_type;
    int stream_index;
    int payload_length;
    int pts;
    SJ *output;

    result = 0;
    *consumed = 0;
    *copied = 0;
    work = SFMPS_WORK(handle);
    if (fn_12_683C(work->decoder, &header) != 0) {
        result = fn_12_24A88(handle, 0xFF000D06);
    }
    payload_length = header.payload_length;
    stream_id = header.stream_id;
    stream_type = header.stream_type;
    stream_index = header.stream_index;
    pts = header.pts;
    if (payload_length < 0) {
        return fn_12_24A88(handle, 0xFF000D0E);
    }
    if (payload_length == 0) {
        *consumed = 0;
        *copied = 1;
        return 0;
    }
    if (available < payload_length) {
        return 0;
    }
    output = work->element_outputs[stream_id - 0xBC];
    if (output != 0) {
        *copied = sfmps_CopyToElement(work, output, stream_id, data, payload_length);
    } else {
        *copied = lbl_12_rodata_BC8[stream_type](handle, stream_index, data, payload_length, pts);
    }
    switch (*copied) {
    case 1:
        *consumed = payload_length;
        break;
    case 0:
        break;
    default:
        result = *copied;
        break;
    }
    return result;
}

static int sfmps_CopyToBuffer(SfdHandle *handle, int index, const u8 *data, int size, int pts) {
    SfdPtsEntry entry;
    int result;
    SfdBufferTransfer transfer;
    u8 *first_data;
    int first_length;
    u8 *second_data;
    int total;

    result = fn_12_224FC(handle, index, &transfer);
    if (result != 0) {
        return result;
    }
    first_length = transfer.chunks[0].len;
    first_data = transfer.chunks[0].data;
    second_data = transfer.chunks[1].data;
    total = transfer.total;
    if (size > first_length + transfer.chunks[1].len) {
        return 0;
    }
    if (size <= first_length) {
        fn_12_57F0(first_data, data, size);
    } else {
        fn_12_57F0(first_data, data, first_length);
        fn_12_57F0(second_data, data + first_length, size - first_length);
    }
    result = fn_12_22254(handle, index, size, total);
    if (result != 0) {
        return result;
    }
    if (pts >= 0) {
        entry.pts = pts;
        entry.data = first_data;
        entry.size = size;
        result = fn_12_2CF20(handle, index, &entry);
        if (result != 0) {
            return result;
        }
    }
    return 1;
}

static int sfmps_IsAudioChange(SfdHandle *handle, SfmpsWork *work, int stream_index) {
    if (fn_12_2D73C(handle, 0x37) != 0) {
        return stream_index < work->previous_audio_stream;
    }
    return stream_index == work->first_audio_stream;
}

/* sfmps_CopyAudio */
int fn_12_25DA8(SfdHandle *handle, int stream_index, const u8 *data, int size, int pts) {
    SfmpsWork *work;
    int desired;
    int minimum;

    if (fn_12_2D73C(handle, 6) == 0) {
        return 1;
    }
    work = SFMPS_WORK(handle);
    if (work->selected_audio_id == -1) {
        work->selected_audio_id = stream_index;
    }
    if (work->first_audio_stream == -1) {
        work->first_audio_stream = stream_index;
    }
    desired = fn_12_2D73C(handle, 0x1E);
    if (desired != -1) {
        if (sfmps_IsAudioChange(handle, work, stream_index)) {
            work->selected_audio_id = desired;
        }
    }
    work->previous_audio_stream = stream_index;
    if (work->selected_audio_id != stream_index) {
        return 1;
    }
    if (pts >= 0) {
        minimum = work->video_pts_baseline;
        if (pts < minimum) {
            minimum = pts;
        }
        work->video_pts_baseline = minimum;
        minimum = work->audio_pts_baseline;
        if (pts < minimum) {
            minimum = pts;
        }
        work->audio_pts_baseline = minimum;
        pts -= work->video_pts_baseline;
    }
    return sfmps_CopyToBuffer(handle, handle->transports[1].parameter_18, data, size, pts);
}

static void sfmps_UpdateBounds(SfdHandle *handle) {
    SfmpsWork *work = SFMPS_WORK(handle);
    MpsHandle *decoder = work->decoder;
    int max_audio = 0;
    int max_video = 0;
    int i;
    MpsSystemHeader header;

    for (i = 0; i < 3; i++) {
        fn_12_696C(decoder, &header, i);
        max_audio = (max_audio > header.audio_bound) ? max_audio : header.audio_bound;
        max_video = (max_video > header.video_bound) ? max_video : header.video_bound;
    }
    work->max_audio_bound = max_audio;
    work->max_video_bound = max_video;
}

static int sfmps_SelectVideo(SfdHandle *handle, int stream_index) {
    SfmpsWork *work;

    switch (fn_12_2D73C(handle, 0x3B)) {
    case 1:
        return stream_index;
    case 2:
        work = SFMPS_WORK(handle);
        sfmps_UpdateBounds(handle);
        if (work->max_video_bound >= 2) {
            return 2;
        }
        return stream_index;
    case 0:
    default:
        return stream_index;
    }
}

static int sfmps_IsVideoHeader(const u8 *data, int size) {
    u8 code;

    if (size < 4) {
        return 0;
    }
    if (data[0] != 0) {
        return 0;
    }
    if (data[1] != 0) {
        return 0;
    }
    if (data[2] != 1) {
        return 0;
    }
    code = data[3];
    if (code == 0xB3) {
        return 1;
    }
    return code == 0xB8;
}

static int sfmps_IsVideoChange(SfdHandle *handle, SfmpsWork *work, int stream_index) {
    if (fn_12_2D73C(handle, 0x37) != 0) {
        return stream_index < work->previous_video_stream;
    }
    return stream_index == work->first_video_stream;
}

/* sfmps_CopyVideo */
int fn_12_25AAC(SfdHandle *handle, int stream_index, const u8 *data, int size, int pts) {
    SfmpsWork *work;
    int desired;

    if (fn_12_2D73C(handle, 5) == 0) {
        return 1;
    }
    work = SFMPS_WORK(handle);
    if (work->selected_video_id == -1) {
        work->selected_video_id = sfmps_SelectVideo(handle, stream_index);
    }
    if (work->first_video_stream == -1) {
        work->first_video_stream = stream_index;
    }
    desired = fn_12_2D73C(handle, 0x1D);
    if (desired != -1) {
        if (sfmps_IsVideoChange(handle, work, stream_index) && work->selected_video_id != desired) {
            if (sfmps_IsVideoHeader(data, size)) {
                work->selected_video_id = desired;
            }
        }
    }
    work->previous_video_stream = stream_index;
    if (work->selected_video_id != stream_index) {
        return 1;
    }
    return sfmps_CopyToBuffer(handle, handle->transports[1].parameter_14, data, size, pts);
}

static int sfmps_CopyUoch(SfdHandle *handle, int stream_index, const u8 *data, int size) {
    SfdBufferChannel channel;
    SfdBufferHandleFn handle_callback;
    SfdBufferObjectFn object_callback;
    void *object;
    SJ *sj;
    int result;

    fn_12_22668(handle, handle->transports[1].parameter_1C, stream_index, &channel);
    sj = channel.stream_joint;
    handle_callback = channel.handle_callback;
    object_callback = channel.object_callback;
    object = channel.object;
    if (sj == 0) {
        return 1;
    }
    result = sfmps_CopyToSj(sj, data, size);
    if (result == 1) {
        if (handle_callback != 0) {
            handle_callback(handle, stream_index);
        }
        if (object_callback != 0) {
            object_callback(object, stream_index);
        }
    }
    return result;
}

static int sfmps_CopyUo(SfdHandle *handle, int stream_index, const u8 *data, int size) {
    if (handle->transports[1].parameter_1C == 8) {
        return 1;
    }
    return sfmps_CopyUoch(handle, stream_index, data, size);
}

/* sfmps_CopyPrvate */
int fn_12_25748(SfdHandle *handle, int stream_index, const u8 *data, int size, int pts) {
    int header_flag;

    if (fn_12_247BC(handle, stream_index, data, size, &header_flag) != 0) {
        if (header_flag != 0) {
            data -= 0x12;
            size += 0x12;
            sfmps_CopyUo(handle, 0, data, size);
        }
        return 1;
    }
    return sfmps_CopyUo(handle, stream_index, data, size);
}

/* sfmps_CopyPadding */
int fn_12_25740(SfdHandle *handle, int stream_index, const u8 *data, int size, int pts) {
    return 1;
}

/* sfmps_IsDecodable */
int fn_12_2559C(SfdHandle *handle, const u8 *data, int size, int readable) {
    int unit;
    SfmpsWork *work;
    int index;
    int delimiter;
    int is_end;

    work = SFMPS_WORK(handle);
    index = handle->transports[1].parameter_10;
    unit = handle->create_config.buffer.ring_alignment;

    if (size >= 4) {
        delimiter = fn_12_67A4(data);
        if (delimiter == MPS_DELIM_END) {
            if (handle->transports[1].state < 0) {
                handle->transports[1].state = fn_12_21F28(handle, index) + 4;
            }
            work->delimiter_state = 1;
        } else if (delimiter != 0) {
            work->delimiter_state = 0;
        }
    } else {
        delimiter = 0;
    }
    if (delimiter != MPS_DELIM_END) {
        is_end = 0;
    } else if (fn_12_23250(handle) != 0 || fn_12_231F8(handle) != 0) {
        is_end = 0;
    } else {
        is_end = 1;
    }
    if (is_end) {
        fn_12_21D40(handle, handle->transports[1].parameter_18, 1);
        fn_12_21D40(handle, handle->transports[1].parameter_14, 1);
        fn_12_21D40(handle, handle->transports[1].parameter_1C, 1);
        return 0;
    }
    if (readable < 4 && fn_12_21D30(handle, index) == 1) {
        fn_12_21D40(handle, handle->transports[1].parameter_18, 1);
        fn_12_21D40(handle, handle->transports[1].parameter_14, 1);
        fn_12_21D40(handle, handle->transports[1].parameter_1C, 1);
        return 0;
    }
    if (size < unit) {
        if (delimiter == MPS_DELIM_PACK) {
            return 0;
        }
        if (delimiter == MPS_DELIM_PKET) {
            return 1;
        }
        return 1;
    }
    return 1;
}

static void sfmps_GetHeaders(SfdHandle *handle) {
    SfmpsWork *work;
    MpsHandle *decoder;
    MpsPackHeader pack;
    MpsSystemHeader system;

    work = SFMPS_WORK(handle);
    decoder = work->decoder;
    fn_12_6A18(decoder, &pack);
    if (pack.mux_rate != -1 && pack.mux_rate > 0) {
        handle->playback_settings.values_18[0] = pack.mux_rate;
    }
    fn_12_696C(decoder, &system, 1);
    if (system.fixed_flag != -1) {
        handle->playback_settings.values_18[1] = system.fixed_flag;
    }
    if (handle->playback_settings.values_18[3] == -1) {
        handle->playback_settings.values_18[3] = work->max_audio_bound;
    }
    if (handle->playback_settings.values_18[4] == -1) {
        handle->playback_settings.values_18[4] = work->max_video_bound;
    }
}

static void sfmps_SaveSeekSystem(SfdHandle *handle) {
    SfdSeeSystem *system;
    SfmpsWork *work;
    int audio_pts;

    system = sfmps_GetSeekSystem(handle);
    if (system != 0) {
        work = SFMPS_WORK(handle);
        audio_pts = work->audio_pts_baseline;
        if (audio_pts != 0x7FFFFFFF) {
            handle->timer_state.audio_start_pts = audio_pts - system->video_pts_baseline;
            if (system->active == 0) {
                system->byte_rate = handle->playback_settings.values_18[0] * 50;
                system->rate_bound = handle->playback_settings.values_18[1];
                system->video_bound = work->max_video_bound;
                system->audio_bound = work->max_audio_bound;
                system->scr_base = handle->timer_state.field_114;
                system->video_pts_baseline = work->video_pts_baseline;
                system->first_video_stream = work->first_video_stream;
                system->first_audio_stream = work->first_audio_stream;
            }
        }
    }
}

/* sfmps_ProcPrep */
void fn_12_252A0(SfdHandle *handle) {
    SfmpsWork *work;
    int prep1;
    int prep2;
    int prep3;
    SfdBufferState *buffers;
    SfdBufferState *buffer;
    int size;
    int need;

    sfmps_UpdateBounds(handle);

    prep2 = fn_12_21D50(handle, handle->transports[1].parameter_18);
    prep1 = fn_12_21D50(handle, handle->transports[1].parameter_14);
    prep3 = fn_12_21D50(handle, handle->transports[1].parameter_1C);
    if ((prep2 | prep1 | prep3) != 1) {
        if (fn_12_21D50(handle, handle->transports[1].parameter_10) == 1) {
            need = handle->conditions_primary[22];
            size = handle->create_config.buffer.buffer_sizes[0];
            buffers = handle->buffers;
            buffer = &buffers[handle->transports[1].parameter_10];
            if (size <= 0) {
                size = buffer->work.ring.supply.buffer_size;
            }
            if (size <= 0) {
                size = need;
            }
            if (size < need) {
                need = size;
            }
            if (fn_12_21E94(handle, 0) >= need) {
                fn_12_21D60(handle, handle->transports[1].parameter_18, 1);
                fn_12_21D60(handle, handle->transports[1].parameter_14, 1);
                fn_12_21D60(handle, handle->transports[1].parameter_1C, 1);
            }
        }
    }

    sfmps_GetHeaders(handle);

    work = SFMPS_WORK(handle);
    if (fn_12_2D73C(handle, 6) == 1 && work->max_audio_bound == 0 && fn_12_2F1F0(handle, 6) != 0) {
        fn_12_2D7DC(handle, 6, 0);
    }
    if (fn_12_2D73C(handle, 5) == 1 && work->max_video_bound == 0 && fn_12_2F1F0(handle, 7) != 0) {
        fn_12_2D7DC(handle, 5, 0);
    }

    sfmps_SaveSeekSystem(handle);
}

static void sfmps_InitWork(SfmpsWork *work) {
    int i;

    work->decoder = 0;
    work->max_video_bound = 0;
    work->max_audio_bound = 0;
    work->video_pts_baseline = 0x7FFFFFFF;
    work->audio_pts_baseline = 0x7FFFFFFF;
    work->concat_count = 0;
    work->previous_video_stream = 0x7FFFFFFF;
    work->previous_audio_stream = 0x7FFFFFFF;
    work->first_video_stream = -1;
    work->first_audio_stream = -1;
    work->selected_video_id = -1;
    work->selected_audio_id = -1;
    work->delimiter_state = 0;
    for (i = 0; i < 0x44; i++) {
        work->element_outputs[i] = 0;
    }
    work->element_callback = 0;
    work->element_argument = 0;
}

void fn_12_250D0(void *object, int error);

/* SFMPS_Create */
int fn_12_250F0(SfdHandle *handle) {
    SfmpsWork *work = (SfmpsWork *)handle->mps_work;
    MpsHandle *decoder;

    handle->transports[1].context = work;
    sfmps_InitWork(work);
    decoder = fn_12_6B28();
    if (decoder == 0) {
        return fn_12_24A88(handle, 0xFF000D08);
    }
    if (fn_12_6CA8(decoder, fn_12_250D0, handle) != 0) {
        fn_12_6A90(decoder);
        return fn_12_24A88(handle, 0xFF000D09);
    }
    work->decoder = decoder;
    return 0;
}

/* sfmps_ErrFn */
void fn_12_250D0(void *object, int error) {
    fn_12_24A88(object, error);
}

/* SFMPS_Destroy */
int fn_12_2507C(SfdHandle *handle) {
    if (fn_12_6A90(SFMPS_WORK(handle)->decoder) != 0) {
        return fn_12_24A88(handle, 0xFF000D0A);
    }
    return 0;
}

/* SFMPS_Standby */
int fn_12_25074(SfdHandle *handle) {
    return 0;
}

/* SFMPS_Start */
int fn_12_2506C(SfdHandle *handle) {
    return 0;
}

/* SFMPS_Stop */
int fn_12_25064(SfdHandle *handle) {
    return 0;
}

/* SFMPS_Pause */
int fn_12_2505C(SfdHandle *handle, int state) {
    return 0;
}

/* SFMPS_GetWrite */
int fn_12_25034(SfdHandle *handle, void *transfer) {
    return fn_12_24A88(handle, 0xFF000D0B);
}

/* SFMPS_AddWrite */
int fn_12_2500C(SfdHandle *handle, int parameter, int value) {
    return fn_12_24A88(handle, 0xFF000D0B);
}

/* SFMPS_GetRead */
int fn_12_24FE4(SfdHandle *handle, void *transfer) {
    return fn_12_24A88(handle, 0xFF000D0B);
}

/* SFMPS_AddRead */
int fn_12_24FBC(SfdHandle *handle, int parameter, int value) {
    return fn_12_24A88(handle, 0xFF000D0B);
}

static int sfmps_DecodeSystemHeaders(SfdHandle *handle, SfmpsWork *work, SfdSeeSystem *system) {
    MpsHandle *decoder = work->decoder;
    SfdSystemHeaders *headers = &system->headers;
    int first;
    int second;
    int header_flags;
    int consumed;

    first = fn_12_654C(decoder, headers->data[0], headers->length[0], &consumed, &header_flags);
    second = fn_12_654C(decoder, headers->data[1], headers->length[1], &consumed, &header_flags);
    if (first != 0 || second != 0) {
        return fn_12_24A88(handle, 0xFF000D0D);
    }
    return 0;
}

/* SFMPS_Seek */
int fn_12_24EA0(SfdHandle *handle, int parameter, int value) {
    SfdSeeSystem *system = sfmps_GetSeekSystem(handle);
    SfmpsWork *work;
    int result;

    if (system == 0) {
        return 0;
    }
    if (system->active == 0) {
        return 0;
    }
    work = SFMPS_WORK(handle);
    fn_12_245C4(handle);
    result = sfmps_DecodeSystemHeaders(handle, work, system);
    if (result != 0) {
        return result;
    }
    work->first_video_stream = system->first_video_stream;
    work->first_audio_stream = system->first_audio_stream;
    handle->timer_state.field_114 = system->scr_base;
    work->video_pts_baseline = system->video_pts_baseline;
    return 0;
}

/* SFMPS_GetConcatCnt */
int fn_12_24E94(SfdHandle *handle) {
    return SFMPS_WORK(handle)->concat_count;
}
