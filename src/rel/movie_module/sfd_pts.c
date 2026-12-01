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

static int sfpts_Search(SfdPtsEntry *entries, u32 start, u32 size, u32 end, u32 position, int index, int capacity, int count) {
    u32 entry_end;
    /* WARNING: compiler-diff device, not original code: one-field carriers entry and i; plain locals differ
     * in 20 and 17 words. */
    struct {
        SfdPtsEntry *value;
    } entry;
    struct {
        int value;
    } i;
    int current = index;
    u32 entry_start;

    for (i.value = 0; i.value < count; i.value++) {
        entry.value = &entries[current];
        entry_start = (u32)entry.value->data;
        entry_end = entry_start + entry.value->size;
        if (entry_end <= end) {
            if (entry_start <= position && position < entry_end) {
                return i.value;
            }
        } else {
            if ((entry_start <= position && position < end) || (start <= position && position < entry_end - size)) {
                return i.value;
            }
        }
        current = sfpts_Wrap(current + 1, capacity);
    }
    return -1;
}

/* SFPTS_ReadPtsQue */
int fn_12_2CDD0(SfdHandle *handle, int buffer, u32 position, SfdPtsEntry *output) {
    u32 end;
    int offset;
    SfdPtsEntry *entries;
    int index;
    /* WARNING: compiler-diff device, not original code: the carrier and the base at element 0 of buffers
     * keep retail's `handle + buffer * 0x74`; a plain pointer differs in 24 words. */
    struct {
        SfdHandle *value;
    } base;
    int capacity;
    int count;
    u32 start;
    u32 size;

    output->pts = -1;
    base.value = (SfdHandle *)((SfdBufferState *)handle + buffer);
    entries = base.value->buffers[0].work.ring.pts_queue.entries;
    start = (u32)base.value->buffers[0].work.ring.supply.buffer;
    size = base.value->buffers[0].work.ring.supply.buffer_size;
    if (entries == 0) {
        return 0;
    }
    end = start + size;
    if (position >= end) {
        position -= size;
    }
    count = base.value->buffers[0].work.ring.pts_queue.count;
    if (count != 0) {
        index = base.value->buffers[0].work.ring.pts_queue.read_index;
        capacity = base.value->buffers[0].work.ring.pts_queue.capacity;
        offset = sfpts_Search(entries, start, size, end, position, index, capacity, count);
        if (offset != -1) {
            index = sfpts_Wrap(index + offset, capacity);
            base.value->buffers[0].work.ring.pts_queue.count -= offset;
            base.value->buffers[0].work.ring.pts_queue.read_index = index;
            *output = base.value->buffers[0].work.ring.pts_queue.entries[index];
        }
    }
    return 0;
}
