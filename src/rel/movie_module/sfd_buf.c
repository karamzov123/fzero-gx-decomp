#include "sofdec/sfd_handle.h"

/* sfd_buf.c (CRI SFD): the buffers of a handle. The library is compiled with deferred inlining, so this
 * file is in the opposite order of the retail code. */

void fn_12_2CFEC(SfdPtsQueue *queue); /* SFPTS_InitPtsQue */
SJ *SJRBF_Create(void *buffer, int buffer_size, int extra_size); /* SJRBF_Create */

/* SFBUF_Init */
void fn_12_22FB8(int *work) {
}

/* SFBUF_Finish */
void fn_12_22FB4(int *work) {
}

static void sfbuf_SetSupply(SfdBufferState *buffer, SfdBufferRing *ring, SfdBufferSupply *supply, int active) {
    int token;

    fn_12_24970(&token);
    buffer->active = active;
    ring->supply = *supply;
    ring->delimiter_position = 0;
    ring->delimiter_end = 0;
    ring->write_total = 0;
    ring->read_total = 0;
    fn_12_2CFEC(&ring->pts_queue);
    fn_12_24950(&token);
}

static SJ *sfbuf_CreateSj(SfdBufferSupply *supply, u8 *address, int size, int extra_size) {
    if (size <= 0) {
        return 0;
    }
    supply->extra_size = extra_size;
    supply->field_14 = 0;
    supply->stream_joint = SJRBF_Create(address, size, extra_size);
    return supply->stream_joint;
}

static int sfbuf_InitRing(SfdBufferState *buffer, u8 **address, int size, int extra_size) {
    int active;
    int storage_mode;
    SfdBufferSupply supply;

    if (size == 0) {
        active = 0;
        storage_mode = 4;
    } else {
        active = 1;
        storage_mode = 5;
        supply.kind = 0;
        supply.buffer = *address;
        supply.buffer_size = size - extra_size;
        if (sfbuf_CreateSj(&supply, *address, supply.buffer_size, extra_size) == 0) {
            return -1;
        }
        sfbuf_SetSupply(buffer, &buffer->work.ring, &supply, 1);
    }
    buffer->storage_mode = storage_mode;
    buffer->active = active;
    buffer->prepared = 0;
    buffer->terminated = 0;
    buffer->input_transport = 9;
    buffer->output_transport = 9;
    return 0;
}

static void sfbuf_InitVideo(SfdHandle *handle, SfdBufferState *buffer, u8 **address, int *size) {
    long i;
    int active;

    active = *size != 0;
    buffer->storage_mode = 1;
    buffer->active = active;
    buffer->prepared = 0;
    buffer->terminated = 0;
    buffer->input_transport = 9;
    buffer->output_transport = 9;
    buffer->work.video.buffer = *address;
    buffer->work.video.buffer_size = *size;
    buffer->work.video.field_08 = 0;
    buffer->work.video.field_0C = 0;
    buffer->work.video.frames = handle->video_frames;
    for (i = 0; i < 16; i++) {
        buffer->work.video.frames[i].state = 0;
    }
}

static void sfbuf_InitAudio(SfdBufferState *buffer, u8 **address, int *size) {
    int i;
    int active;

    active = *size != 0;
    buffer->storage_mode = 2;
    buffer->active = active;
    buffer->prepared = 0;
    buffer->terminated = 0;
    buffer->input_transport = 9;
    buffer->output_transport = 9;
    buffer->work.audio.buffer = *address;
    buffer->work.audio.buffer_size = *size;
    for (i = 0; i < 7; i++) {
        buffer->work.audio.fields_08[i] = 0;
    }
    buffer->work.audio.field_24 = 0;
    buffer->work.audio.field_28 = 0;
    buffer->work.audio.field_2C = 0;
}

/* SFBUF_InitHn */
int fn_12_22954(SfdHandle *handle, SfdBufferState *buffers, SfdBufferCreateConfig *create) {
    u8 *addresses[9];
    int remainder;
    int result0;
    int result1;
    int result2;
    int i;
    u8 **cursor;
    u8 *current;

    current = create->memory;
    cursor = addresses;
    for (i = 0; i < 7; i++) {
        *cursor++ = current;
        current += create->buffer_sizes[i];
    }
    *cursor = current;

    remainder = create->buffer_sizes[0] % create->ring_alignment;
    result0 = sfbuf_InitRing(&buffers[0], &addresses[0], create->buffer_sizes[0], remainder);
    result1 = sfbuf_InitRing(&buffers[1], &addresses[1], create->buffer_sizes[1], 0x800);
    result2 = sfbuf_InitRing(&buffers[2], &addresses[2], create->buffer_sizes[2], 0);
    if (result0 != 0 || result1 != 0 || result2 != 0) {
        return fn_12_24A88(handle, 0xFF00040A);
    }
    sfbuf_InitVideo(handle, &buffers[3], &addresses[3], &create->buffer_sizes[3]);
    sfbuf_InitAudio(&buffers[4], &addresses[4], &create->buffer_sizes[4]);
    sfbuf_InitVideo(handle, &buffers[5], &addresses[5], &create->buffer_sizes[5]);
    sfbuf_InitAudio(&buffers[6], &addresses[6], &create->buffer_sizes[6]);
    buffers[7].storage_mode = 3;
    buffers[7].active = 1;
    buffers[7].prepared = 0;
    buffers[7].terminated = 0;
    buffers[7].input_transport = 9;
    buffers[7].output_transport = 9;
    for (i = 0; i < 3; i++) {
        buffers[7].work.user_channels[i].stream_joint = 0;
        buffers[7].work.user_channels[i].handle_callback = 0;
        buffers[7].work.user_channels[i].object_callback = 0;
        buffers[7].work.user_channels[i].object = 0;
    }
    return 0;
}

static void sfbuf_DestroySupply(SfdBufferSupply *supply) {
    if (supply->stream_joint != 0) {
        supply->stream_joint->interface->destroy(supply->stream_joint);
        supply->stream_joint = 0;
    }
}

/* SFBUF_DestroySj */
void fn_12_22888(SfdHandle *handle) {
    SfdBufferState *buffer;
    SfdBufferSupply *supply;

    buffer = &handle->buffers[0];
    supply = &buffer->work.ring.supply;
    if (buffer->storage_mode == 5) {
        sfbuf_DestroySupply(supply);
    }
    buffer = &handle->buffers[1];
    supply = &buffer->work.ring.supply;
    if (buffer->storage_mode == 5) {
        sfbuf_DestroySupply(supply);
    }
    buffer = &handle->buffers[2];
    supply = &buffer->work.ring.supply;
    if (buffer->storage_mode == 5) {
        sfbuf_DestroySupply(supply);
    }
}

static int sfbuf_CheckSupply(SfdBufferSupply *supply) {
    if (supply->stream_joint == 0) {
        return -1;
    }
    if (supply->kind == 0) {
        if (supply->buffer == 0) {
            return -1;
        }
        if (supply->buffer_size <= 0) {
            return -1;
        }
        if (supply->field_14 > 0) {
            return -1;
        }
    }
    return 0;
}

/* SFBUF_SetSupplySj */
int fn_12_226D0(SfdHandle *handle, SfdBufferSupply *supply) {
    int index;
    SfdBufferRing *ring;
    SfdBufferState *buffer;
    SfdBufferState *buffers;

    if (sfbuf_CheckSupply(supply) != 0) {
        return fn_12_24A88(handle, 0xFF000408);
    }
    if (fn_12_2F1B4(handle, 1) != 0) {
        index = 0;
    } else if (fn_12_2F1B4(handle, 2) != 0) {
        index = 1;
    } else if (fn_12_2F1B4(handle, 3) != 0) {
        index = 2;
    } else {
        index = 0;
    }
    buffers = handle->buffers;
    buffer = &buffers[index];
    ring = &buffer->work.ring;
    if (buffer->storage_mode != 4) {
        return fn_12_24A88(handle, 0xFF000409);
    }
    sfbuf_SetSupply(buffer, ring, supply, supply->stream_joint != 0);
    return 0;
}

/* SFBUF_SetUoch */
void fn_12_2269C(SfdHandle *handle, int index, int channel, SfdBufferChannel *input) {
    handle->buffers[index].work.user_channels[channel] = *input;
}

/* SFBUF_GetUoch */
void fn_12_22668(SfdHandle *handle, int index, int channel, SfdBufferChannel *output) {
    *output = handle->buffers[index].work.user_channels[channel];
}

static void sfbuf_RingGetChunks(SJ *sj, int channel, SJCK *first, SJCK *second) {
    int size;

    size = sj->interface->get_num_data(sj, channel);
    sj->interface->get_chunk(sj, channel, 0x7FFFFFFF, first);
    if (first->len < size) {
        sj->interface->get_chunk(sj, channel, 0x7FFFFFFF, second);
        sj->interface->unget_chunk(sj, channel, second);
    } else {
        second->data = 0;
        second->len = 0;
    }
    sj->interface->unget_chunk(sj, channel, first);
}

/* SFBUF_RingGetWrite */
int fn_12_224FC(SfdHandle *handle, int index, SfdBufferTransfer *transfer) {
    SfdBufferState *buffers;
    SfdBufferState *buffer;
    SJ *sj;
    SJCK second;
    SJCK first;
    int token;

    transfer->chunks[0].data = 0;
    transfer->chunks[0].len = 0;
    transfer->chunks[1].data = 0;
    transfer->chunks[1].len = 0;
    transfer->field_10 = 0;
    transfer->total = 0;
    transfer->field_18 = 0;
    buffers = handle->buffers;
    buffer = &buffers[index];
    sj = buffer->work.ring.supply.stream_joint;
    if (buffer->active == 0 || sj == 0) {
        return 0;
    }
    fn_12_24970(&token);
    sfbuf_RingGetChunks(sj, 0, &first, &second);
    transfer->chunks[0].data = first.data;
    transfer->chunks[0].len = first.len;
    transfer->chunks[1].data = second.data;
    transfer->chunks[1].len = second.len;
    fn_12_24950(&token);
    return 0;
}

/* SFBUF_RingGetRead */
int fn_12_22390(SfdHandle *handle, int index, SfdBufferTransfer *transfer) {
    SfdBufferState *buffers;
    SfdBufferState *buffer;
    SJ *sj;
    SJCK second;
    SJCK first;
    int token;

    transfer->chunks[0].data = 0;
    transfer->chunks[0].len = 0;
    transfer->chunks[1].data = 0;
    transfer->chunks[1].len = 0;
    transfer->field_10 = 0;
    transfer->total = 0;
    transfer->field_18 = 0;
    buffers = handle->buffers;
    buffer = &buffers[index];
    sj = buffer->work.ring.supply.stream_joint;
    if (buffer->active == 0 || sj == 0) {
        return 0;
    }
    fn_12_24970(&token);
    sfbuf_RingGetChunks(sj, 1, &first, &second);
    transfer->chunks[0].data = first.data;
    transfer->chunks[0].len = first.len;
    transfer->chunks[1].data = second.data;
    transfer->chunks[1].len = second.len;
    fn_12_24950(&token);
    return 0;
}

static int sfbuf_RingAddWrite(SfdHandle *handle, int index, int amount) {
    int token;
    int needed;
    int result = 0;
    SJCK remainder;
    SJCK chunk;
    SfdBufferRing *ring;
    SJ *sj;
    SfdBufferState *buffer;
    SfdBufferState *buffers;

    buffers = handle->buffers;
    buffer = &buffers[index];
    ring = &buffer->work.ring;
    sj = buffer->work.ring.supply.stream_joint;
    if (amount == 0) {
        result = 0;
    } else if (buffer->active == 0 || sj == 0) {
        result = 0;
    } else {
        fn_12_24970(&token);
        sj->interface->get_chunk(sj, 0, amount, &chunk);
        sj->interface->put_chunk(sj, 1, &chunk);
        if (chunk.len < amount) {
            needed = amount - chunk.len;
            sj->interface->get_chunk(sj, 0, needed, &remainder);
            sj->interface->put_chunk(sj, 1, &remainder);
            if (remainder.len < needed) {
                result = fn_12_24A88(handle, 0xFF00040B);
            }
        }
        if (ring->write_total >= 0) {
            ring->write_total += amount;
        }
        handle->server_request = 1;
        fn_12_24950(&token);
    }
    return result;
}

/* SFBUF_RingAddWrite */
int fn_12_22254(SfdHandle *handle, int index, int amount, int value) {
    return sfbuf_RingAddWrite(handle, index, amount);
}

/* Forgets the delimiter when the data that holds it has been read. */
static void sfbuf_CheckDlm(SfdBufferRing *ring, SJ *sj) {
    SJCK first;
    SJCK wrap;

    sfbuf_RingGetChunks(sj, 1, &first, &wrap);
    if ((ring->delimiter_position < first.data || ring->delimiter_position >= first.data + first.len) &&
        (ring->delimiter_position < wrap.data || ring->delimiter_position >= wrap.data + wrap.len)) {
        ring->delimiter_position = 0;
        ring->delimiter_end = 0;
    }
}

static int sfbuf_RingAddRead(SfdHandle *handle, int index, int amount) {
    int token;
    int result = 0;
    int needed;
    SJCK remainder;
    SJCK chunk;
    SJ *source;
    SJ *sj;
    SfdBufferRing *ring;
    SfdBufferState *buffer;
    SfdBufferState *buffers;

    buffers = handle->buffers;
    buffer = &buffers[index];
    ring = &buffer->work.ring;
    sj = buffer->work.ring.supply.stream_joint;
    if (amount == 0) {
        result = 0;
    } else if (buffer->active == 0 || sj == 0) {
        result = 0;
    } else {
        fn_12_24970(&token);
        sj->interface->get_chunk(sj, 1, amount, &chunk);
        sj->interface->put_chunk(sj, 0, &chunk);
        if (chunk.len < amount) {
            needed = amount - chunk.len;
            sj->interface->get_chunk(sj, 1, needed, &remainder);
            sj->interface->put_chunk(sj, 0, &remainder);
            if (remainder.len < needed) {
                result = fn_12_24A88(handle, 0xFF00040B);
            }
        }
        if (index == 1) {
            source = ring->supply.stream_joint;
            sfbuf_CheckDlm(ring, source);
        }
        if (ring->read_total >= 0) {
            ring->read_total += amount;
        }
        handle->server_request = 1;
        fn_12_24950(&token);
    }
    return result;
}

/* SFBUF_RingAddRead */
int fn_12_22008(SfdHandle *handle, int index, int amount) {
    return sfbuf_RingAddRead(handle, index, amount);
}

/* SFBUF_RingGetDlm */
void fn_12_21FA4(SfdHandle *handle, int index, u8 **position, u8 **end) {
    SfdBufferState *buffers = handle->buffers;
    SfdBufferState *buffer = &buffers[index];
    int token;

    fn_12_24970(&token);
    *position = buffer->work.ring.delimiter_position;
    *end = buffer->work.ring.delimiter_end;
    fn_12_24950(&token);
}

/* SFBUF_RingSetDlm */
void fn_12_21F48(SfdHandle *handle, int index, u8 *position, u8 *end) {
    SfdBufferState *buffers = handle->buffers;
    SfdBufferState *buffer = &buffers[index];
    int token;

    fn_12_24970(&token);
    buffer->work.ring.delimiter_position = position;
    buffer->work.ring.delimiter_end = end;
    fn_12_24950(&token);
}

/* SFBUF_GetRingBufSiz */
int fn_12_21F38(SfdHandle *handle, int index) {
    return handle->buffers[index].work.ring.supply.buffer_size;
}

/* SFBUF_GetRTot */
int fn_12_21F28(SfdHandle *handle, int index) {
    return handle->buffers[index].work.ring.read_total;
}

/* SFBUF_GetWTot */
int fn_12_21E94(SfdHandle *handle, int index) {
    SfdBufferState *buffers = handle->buffers;
    SfdBufferState *buffer = &buffers[index];
    int token;
    int write_total;
    int read_total;

    fn_12_24970(&token);
    write_total = buffer->work.ring.write_total;
    read_total = buffer->work.ring.read_total;
    if (write_total == 0 && read_total != 0) {
        write_total = read_total + buffer->work.ring.supply.stream_joint->interface->get_num_data(
                                       buffer->work.ring.supply.stream_joint, 1);
    }
    if (write_total < 0) {
        write_total = 0x7FFFFFFF;
    }
    fn_12_24950(&token);
    return write_total;
}

/* SFBUF_RingGetSj */
int fn_12_21E40(SfdHandle *handle, int index, SJ **output) {
    *output = 0;
    if (handle->buffers[index].active == 0) {
        return fn_12_24A88(handle, 0xFF000401);
    }
    *output = handle->buffers[index].work.ring.supply.stream_joint;
    return 0;
}

/* SFBUF_AddRtotSj */
void fn_12_21E20(SfdHandle *handle, int index, int amount) {
    if (handle->buffers[index].work.ring.read_total >= 0) {
        handle->buffers[index].work.ring.read_total += amount;
    }
}

/* SFBUF_VfrmGetRead */
int fn_12_21DD4(SfdHandle *handle, int index, void **output) {
    if (handle->buffers[index].active == 0) {
        return fn_12_2F210(handle, handle->buffers[index].input_transport, 11, (int)output, 0);
    }
    return 0;
}

/* SFBUF_VfrmAddRead */
int fn_12_21D70(SfdHandle *handle, int index, int amount) {
    int result = 0;
    SfdBufferState *buffers = handle->buffers;
    SfdBufferState *buffer = &buffers[index];

    if (buffer->active == 0) {
        result = fn_12_2F210(handle, buffer->input_transport, 12, amount, 0);
    }
    handle->server_request = 1;
    return result;
}

/* SFBUF_SetPrepFlg */
void fn_12_21D60(SfdHandle *handle, int index, int prepared) {
    handle->buffers[index].prepared = prepared;
}

/* SFBUF_GetPrepFlg */
int fn_12_21D50(SfdHandle *handle, int index) {
    return handle->buffers[index].prepared;
}

/* SFBUF_SetTermFlg */
void fn_12_21D40(SfdHandle *handle, int index, int terminated) {
    handle->buffers[index].terminated = terminated;
}

/* SFBUF_GetTermFlg */
int fn_12_21D30(SfdHandle *handle, int index) {
    return handle->buffers[index].terminated;
}

static int sfbuf_RingGetDataSiz(SfdBufferState *buffer) {
    SJCK first;
    SJCK second;
    int second_size;
    int first_size;
    SJ *sj;
    int token;

    first_size = 0;
    second_size = 0;
    sj = buffer->work.ring.supply.stream_joint;
    if (buffer->active != 0 && sj != 0) {
        fn_12_24970(&token);
        sfbuf_RingGetChunks(sj, 1, &first, &second);
        first_size = first.len;
        second_size = second.len;
        fn_12_24950(&token);
    }
    return first_size + second_size;
}

/* SFBUF_RingGetDataSiz */
int fn_12_21C00(SfdHandle *handle, int index) {
    return sfbuf_RingGetDataSiz(&handle->buffers[index]);
}
