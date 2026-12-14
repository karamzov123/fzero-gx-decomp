#include "sofdec/sfd_handle.h"

/* sfd_pts.c (CRI SFD): the queue of picture time stamps of a ring buffer. The library is compiled with
 * deferred inlining, so this file is in the opposite order of the retail code. */

/* SFPTS_InitPtsQue */
void fn_12_2CFEC(SfdPtsQueue *queue) {
    queue->entries = 0;
    queue->capacity = 0;
    queue->count = 0;
    queue->write_index = 0;
    queue->read_index = 0;
}

static int sfpts_Wrap(int index, int capacity) {
    return index < capacity ? index : index - capacity;
}

static int sfpts_Write(SfdPtsQueue *queue, SfdPtsEntry *entry) {
    int index;

    if (queue->count == queue->capacity) {
        return -1;
    }
    index = queue->write_index;
    queue->entries[index] = *entry;
    index++;
    index = sfpts_Wrap(index, queue->capacity);
    queue->count++;
    queue->write_index = index;
    return 0;
}

/* SFPTS_WritePtsQue */
int fn_12_2CF20(SfdHandle *handle, int buffer, SfdPtsEntry *entry) {
    if (entry->pts < 0) {
        return 0;
    }
    if (handle->buffers[buffer].work.ring.pts_queue.entries == 0) {
        return 0;
    }
    if (sfpts_Write(&handle->buffers[buffer].work.ring.pts_queue, entry) == -1) {
        return fn_12_24A88(handle, 0xFF000421);
    }
    return 0;
}

static int sfpts_Search(SfdPtsEntry *entries, int current, int count, int capacity, u32 position, u32 start, u32 size, u32 end) {
    int i;

    for (i = 0; i < count; i++) {
        u32 entry_start = (u32)entries[current].data;
        u32 entry_end = entry_start + entries[current].size;

        if (entry_end <= end) {
            if (entry_start <= position && position < entry_end) {
                return i;
            }
        } else if ((entry_start <= position && position < end) || (start <= position && position < entry_end - size)) {
            return i;
        }
        current = sfpts_Wrap(current + 1, capacity);
    }
    return -1;
}

/* The handle moved on by the stride of its buffers, so that buffers[0] is the given buffer.
 * REVIEW NOTE: inferred helper.  Retail forms handle + buffer * 0x74 without the offset of buffers; the CC0
 * Shadow the Hedgehog source has the same helper in a later version of this function. */
static inline SfdHandle *sfpts_GetQueue(SfdHandle *handle, int buffer) {
    SfdHandle *base = (SfdHandle *)((u8 *)handle + buffer * sizeof(SfdBufferState));
    return base;
}

/* SFPTS_ReadPtsQue */
int fn_12_2CDD0(SfdHandle *handle, int buffer, u32 position, SfdPtsEntry *output) {
    u32 end;
    SfdPtsEntry *entries;
    int index;
    int next;
    int offset;
    int capacity;
    int count;
    u32 start;
    u32 size;
    SfdHandle *base;

    output->pts = -1;
    base = sfpts_GetQueue(handle, buffer);
    entries = base->buffers[0].work.ring.pts_queue.entries;
    start = (u32)base->buffers[0].work.ring.supply.buffer;
    size = base->buffers[0].work.ring.supply.buffer_size;
    if (entries == 0) {
        return 0;
    }
    end = start + size;
    if (position >= end) {
        position -= size;
    }
    count = base->buffers[0].work.ring.pts_queue.count;
    if (count != 0) {
        index = base->buffers[0].work.ring.pts_queue.read_index;
        capacity = base->buffers[0].work.ring.pts_queue.capacity;
        offset = sfpts_Search(entries, index, count, capacity, position, start, size, end);
        if (offset != -1) {
            next = sfpts_Wrap(index + offset, capacity);
            base->buffers[0].work.ring.pts_queue.count -= offset;
            base->buffers[0].work.ring.pts_queue.read_index = next;
            *output = base->buffers[0].work.ring.pts_queue.entries[next];
        }
    }
    return 0;
}
