#include "types.h"
#include "rel/main_rel/heap.h"
#include "rel/main_rel/motasglist.h"
#include "msl/math.h"

/* A .mal file; the offsets count from its start. */
typedef struct MotaFile {
    u8 unused_00[4];
    u16 motion_count;
    u8 group_count;
    u8 unused_byte;
    u32 motions;
    u32 key_ranges;
    u16 key_count;
    u16 unused_12;
    u32 keys;
    u32 copied_18;
    u32 names;
    u8 character;
    u8 slot_count;
    u16 flags;
    u32 groups;
} MotaFile;

typedef struct MotaFileMotion {
    u16 copied_00;
    u16 unused_02;
    u8 copied_04;
    u8 copied_05;
    u16 copied_06;
    u16 copied_08;
    u16 copied_0A;
    u16 copied_0C;
    u16 copied_0E;
    f32 copied_float_10;
    f32 copied_float_14;
    u32 copied_18;
    u32 name;
    u32 copied_20;
} MotaFileMotion;

typedef struct MotaFileGroup {
    u16 first;
    u16 count;
    u32 name;
} MotaFileGroup;

extern int strtable_find(StringTable *, const char *);
extern void offset_table_relocate(void *);

MotaKey *motasglist_find_next_key(MotaList *list, s32 slot);
MotaKey *motasglist_find_cur_key(MotaList *list, s32 slot);
void motasglist_copy_key(MotaKey *dst, MotaKey *src);

/* no key */
MotaKey motasglist_null_key = {0};

/* Makes a motion list from a file. */
MotaList *motasglist_create(MotaFile *file) {
    MotaList *out = alloc_from_heap(__OSCurrHeap, sizeof(MotaList), "motasglist.c", 0x63);
    MotaFile *src_file = file;
    s32 i;

    out->character = src_file->character;
    out->flags = src_file->flags | MOTA_FILE;
    out->motions = alloc_from_heap(__OSCurrHeap, (src_file->motion_count * sizeof(MotaMotion) + 31) & ~31, "motasglist.c", 0x67);
    out->motion_count = src_file->motion_count;
    out->group = 0;
    out->archive = 0;
    out->slot_count = src_file->slot_count;
    out->key_count = src_file->key_count;
    out->copied_18 = src_file->copied_18;
    out->group_count = src_file->group_count;
    out->groups = alloc_from_heap(__OSCurrHeap, (src_file->group_count * sizeof(MotaGroup) + 31) & ~31, "motasglist.c", 0x70);
    out->names = (char *)src_file + src_file->names;
    out->skeleton_file = 0;
    out->skeleton = 0;
    out->extra_groups = 0;
    out->cleared_27 = 0;
    out->freed_extra_block = 0;
    out->extra_keys = 0;
    out->extra_names = 0;
    out->cleared_48 = 0;
    out->extra_group_base = 0;
    out->cleared_44 = 0;
    out->extra_key_count = 0;
    if (out->key_count != 0) {
        out->keys = (MotaKey *)((u8 *)src_file + src_file->keys);
    } else {
        out->keys = 0;
    }
    out->current_keys = alloc_from_heap(__OSCurrHeap, ((src_file->slot_count << 4) + 31) & ~31, "motasglist.c", 0x82);
    out->next_keys = alloc_from_heap(__OSCurrHeap, ((src_file->slot_count << 4) + 31) & ~31, "motasglist.c", 0x83);
    for (i = 0; i < src_file->slot_count; i++) {
        motasglist_copy_key(&out->current_keys[i], &motasglist_null_key);
        motasglist_copy_key(&out->next_keys[i], &motasglist_null_key);
    }
    {
        s32 k;
        const MotaFileMotion *s = (const MotaFileMotion *)((u8 *)src_file + src_file->motions);
        MotaKeyRange *ranges = (MotaKeyRange *)((u8 *)src_file + src_file->key_ranges);
        const MotaFileGroup *e = (const MotaFileGroup *)((u8 *)src_file + src_file->groups);
        for (i = 0; i < src_file->group_count; i++) {
            MotaGroup *d = &out->groups[i];
            d->name = out->names + e[i].name;
            d->motions = out->motions + e[i].first;
            d->count = e[i].count;
            d->current = 0;
        }
        for (i = 0; i < src_file->motion_count; i++) {
            MotaMotion *d = &out->motions[k = i];
            d->copied_00 = s[k].copied_00;
            d->copied_04 = s[k].copied_04;
            d->copied_05 = s[k].copied_05;
            d->copied_06 = s[k].copied_06;
            d->copied_08 = s[k].copied_08;
            d->copied_0A = s[k].copied_0A;
            d->copied_0C = s[k].copied_0C;
            d->copied_0E = s[k].copied_0E;
            d->copied_float_14 = s[k].copied_float_10;
            d->copied_float_18 = s[k].copied_float_14;
            d->name = s[k].name;
            d->copied_20 = s[k].copied_18;
            d->copied_24 = s[k].copied_20;
            d->cleared_10 = 0;
            d->next = 0;
            d->cleared_2C = 0;
            d->key_ranges = ranges + k * src_file->slot_count;
        }
    }
    return out;
}

/* Frees a motion list. */
void motasglist_free(MotaList *list) {
    void *entry_key_ranges;
    void *strings;
    void *shared_keys;
    void *node_key_ranges;
    void *linked_keys;
    void *tracks;
    void *ext_tracks;
    void *ext_block;
    void *cur_keys;
    void *next_key_buffer;
    void *owned_skeleton;
    u16 list_flags;
    s32 offset;
    MotaMotion *next_node;
    s32 i;
    MotaMotion *node;

    list_flags = list->flags;
    if (list_flags & MOTA_ARRAY) {
        if (!(list_flags & MOTA_FILE)) {
            i = 0;
            offset = 0;
            while (i < list->motion_count) {
                entry_key_ranges = list->motions[i].key_ranges;
                if (entry_key_ranges != NULL) {
                    alloc_free_to_heap(__OSCurrHeap, entry_key_ranges, "motasglist.c", (0x123));
                }
                offset += 0x34;
                i += 1;
            }
            strings = list->names;
            if (strings != NULL) {
                alloc_free_to_heap(__OSCurrHeap, strings, "motasglist.c", (0x125));
            }
            shared_keys = list->keys;
            if (shared_keys != NULL) {
                alloc_free_to_heap(__OSCurrHeap, shared_keys, "motasglist.c", (0x126));
            }
        }
        alloc_free_to_heap(__OSCurrHeap, list->motions, "motasglist.c", (0x128));
    } else {
        node = list->motions;
        while (node != NULL) {
            node_key_ranges = node->key_ranges;
            next_node = node->next;
            if (node_key_ranges != NULL) {
                alloc_free_to_heap(__OSCurrHeap, node_key_ranges, "motasglist.c", (0x12E));
            }
            alloc_free_to_heap(__OSCurrHeap, node, "motasglist.c", (0x12F));
            node = next_node;
        }
        linked_keys = list->keys;
        if (linked_keys != NULL) {
            alloc_free_to_heap(__OSCurrHeap, linked_keys, "motasglist.c", (0x131));
        }
    }
    tracks = list->groups;
    if (tracks != NULL) {
        alloc_free_to_heap(__OSCurrHeap, tracks, "motasglist.c", (0x133));
    }
    ext_tracks = list->extra_groups;
    if (ext_tracks != NULL) {
        alloc_free_to_heap(__OSCurrHeap, ext_tracks, "motasglist.c", (0x10B));
    }
    ext_block = list->freed_extra_block;
    if (ext_block != NULL) {
        alloc_free_to_heap(__OSCurrHeap, ext_block, "motasglist.c", (0x10C));
    }
    cur_keys = list->current_keys;
    if (cur_keys != NULL) {
        alloc_free_to_heap(__OSCurrHeap, cur_keys, "motasglist.c", (0x10D));
    }
    next_key_buffer = list->next_keys;
    if (next_key_buffer != NULL) {
        alloc_free_to_heap(__OSCurrHeap, next_key_buffer, "motasglist.c", (0x10E));
    }
    list->extra_groups = NULL;
    list->cleared_27 = 0;
    list->freed_extra_block = NULL;
    list->extra_keys = 0;
    list->extra_names = 0;
    list->cleared_48 = 0;
    list->extra_group_base = 0;
    owned_skeleton = list->skeleton;
    if ((owned_skeleton != NULL) && !(list->flags & MOTA_SHARED_SKELETON)) {
        alloc_free_to_heap(__OSCurrHeap, owned_skeleton, "motasglist.c", (0x137));
    }
    alloc_free_to_heap(__OSCurrHeap, list, "motasglist.c", (0x138));
}

MotaMotion *motasglist_get_track_item(MotaList *list, s32 group_index, s32 index) {
    MotaGroup *group;
    MotaMotion *motion;
    int i;

    group = motasglist_get_track(list, group_index);
    if ((list->flags & MOTA_ARRAY) != 0) {
        return &group->motions[index];
    }

    motion = group->motions;
    for (i = 0; i < index; i++) {
        motion = motion->next;
    }
    return motion;
}

MotaGroup *motasglist_get_track(MotaList *list, s32 index) {
    if (index < list->group_count) {
        return &list->groups[index];
    }

    if (list->extra_groups == 0) {
        return (MotaGroup *)list;
    }

    return &list->extra_groups[index - list->extra_group_base];
}

/* Gives the list the motions it names. */
void motasglist_set_motion_table(MotaList *list, MotionArchive *archive) {
    s32 i;
    MotaMotion *motion;
    s32 index;

    list->archive = archive;
    offset_table_relocate(archive);
    if (list->flags & MOTA_FILE) {
        for (i = 0; i < list->motion_count; i++) {
            motion = &list->motions[i];
            index = strtable_find(&archive->names, list->names + motion->name);
            motion->motion = index;
            if (motion->motion == 65535) {
                motion->motion = 0;
            }
        }
    }
}

static inline void motasglist_step_nodes(MotaGroup *group, int n) {
    MotaMotion *motion;
    int j;
    motion = group->motions;
    j = 0;
    while (j < n) {
        motion = motion->next;
        j++;
    }
}

/* Poses the body and finds the keys of the other slots at this frame. */
void motasglist_update(MotaList *list) {
    MotaGroup *group;
    int i;
    MotaKey *next;
    MotaKey *b;
    MotaKey *c;
    MotaKey *current;

    skl_update(list->skeleton);

    if (list->group < list->group_count) {
        group = &list->groups[list->group];

    } else if (list->extra_groups != 0) {
        group = &list->extra_groups[list->group - list->extra_group_base];
    }

    if ((list->flags & MOTA_ARRAY) == 0) {
        motasglist_step_nodes(group, group->current);
    }

    for (i = 0; i < list->slot_count; i++) {
        next = motasglist_find_next_key(list, i);
        b = &list->current_keys[i];
        c = &list->next_keys[i];
        if (next != 0) {
            current = motasglist_find_cur_key(list, i);
        } else {
            next = &motasglist_null_key;
            current = &motasglist_null_key;
        }
        if (((0) == ((b->flags & 4)))) {
            motasglist_copy_key(b, current);
        }
        motasglist_copy_key(c, next);
    }
}

void motasglist_interp_keys(MotaList *list, u32 slot, MotaPose *pose) {
    MotaKey *key = &list->current_keys[slot];
    MotaKey *next = &list->next_keys[slot];
    f32 delta;
    f32 start;
    f32 end;
    f32 value;

    pose->motion = key->motion;
    pose->next_motion = next->motion;
    delta = (next->frame - key->frame);
    if (0.0f == delta) {
        delta = 1.0f;
    }
    pose->value = (list->skeleton->motion.frame - key->frame) / delta;
    if (pose->motion == pose->next_motion) {
        start = key->value;
        end = next->value;
        value = pose->value * (end - start);
        pose->value = start + value;
        pose->value = pose->value / 10000.0f;
    }
    pose->flags = next->flags;
}

/* Replaces the names in the keys of one slot. */
void motasglist_for_each_key_of_type(MotaList *list, int slot, MotaNameCallback callback, void *arg) {
    MotaKey *key;
    int i;

    for (i = 0; i < list->key_count; i++) {
        key = &list->keys[i];
        if (key->slot == slot) {
            key->motion = callback(arg, list->names + key->motion);
        }
    }

    for (i = 0; i < list->extra_key_count; i++) {
        key = &list->extra_keys[i];
        if (key->slot == slot) {
            key->motion = callback(arg, list->extra_names + key->motion);
        }
    }
}

static inline MotaMotion *mota_current_motion(MotaGroup *group, u16 flags) {
    MotaMotion *motion;
    s32 i;

    if (flags & MOTA_ARRAY) {
        motion = &group->motions[group->current];
    } else {
        motion = group->motions;
        for (i = 0; i < group->current; i++) {
            motion = motion->next;
        }
    }
    return motion;
}

/* The first key of a slot after this frame. */
MotaKey *motasglist_find_next_key(MotaList *list, s32 slot) {
    u16 index = list->group;
    u8 count = list->group_count;
    MotaGroup *group;
    u16 flags;
    MotaMotion *motion;
    MotaKeyRange *t;
    u8 n;
    MotaKey *keys;
    s32 frame;

    if (index < count) {
        group = &list->groups[index];
    } else if (list->extra_groups != NULL) {
        group = &list->extra_groups[index - list->extra_group_base];
    }

    flags = list->flags;
    motion = mota_current_motion(group, flags);

    t = &motion->key_ranges[slot];
    frame = list->skeleton->motion.frame;
    if (list->group >= list->group_count) {
        keys = list->extra_keys;
    } else {
        keys = list->keys;
    }

    n = t->count;
    if (n != 0 || keys != NULL) {
        if (list->flags & MOTA_FILE) {
            MotaKey *k;
            MotaKey *base;
            s32 j;

            if (n == 0) {
                return NULL;
            }
            base = &keys[t->start];
            k = base;
            for (j = 0; j < n; j++) {
                if ((u16)frame < k->frame) {
                    break;
                }
                k++;
            }
            if (j == n) {
                j = 0;
            }
            return &base[j];
        } else {
            u16 start = t->start;
            u16 cur;
            MotaKey *k;
            u16 best = 0xFFFF;

            cur = start;

            do {
                k = &keys[cur];
                if ((u16)frame < k->frame) {
                    best = cur;
                    cur = k->left;
                } else {
                    cur = k->right;
                }
            } while (cur != 0xFFFF);

            if (best == 0xFFFF) {
                best = start;
                while (keys[best].left != 0xFFFF) {
                    best = keys[best].left;
                }
            }
            return &keys[best];
        }
    }
    return NULL;
}

/* The last key of a slot at or before this frame. */
MotaKey *motasglist_find_cur_key(MotaList *list, s32 slot) {
    u16 index = list->group;
    u8 count = list->group_count;
    MotaGroup *group;
    u16 flags;
    MotaMotion *motion;
    MotaKeyRange *t;
    u8 n;
    MotaKey *keys;
    s32 frame;

    if (index < count) {
        group = &list->groups[index];
    } else if (list->extra_groups != NULL) {
        group = &list->extra_groups[index - list->extra_group_base];
    }

    flags = list->flags;
    motion = mota_current_motion(group, flags);

    t = &motion->key_ranges[slot];
    frame = list->skeleton->motion.frame;
    if (list->group >= list->group_count) {
        keys = list->extra_keys;
    } else {
        keys = list->keys;
    }

    n = t->count;
    if (n != 0 || keys != NULL) {
        if (list->flags & MOTA_FILE) {
            MotaKey *k;
            MotaKey *base;
            s32 j;

            base = &keys[t->start];
            k = base;
            for (j = 0; j < n; j++) {
                if ((u16)frame < k->frame) {
                    break;
                }
                k++;
            }
            if (j == 0) {
                j = n;
            }
            return &base[j - 1];
        } else {
            u16 start = t->start;
            u16 cur;
            MotaKey *k;
            u16 best = 0xFFFF;

            cur = start;

            do {
                k = &keys[cur];
                if ((u16)frame < k->frame) {
                    best = cur;
                    cur = k->left;
                } else {
                    cur = k->right;
                }
            } while (cur != 0xFFFF);

            if (best == 0xFFFF) {
                best = start;
                while (keys[best].left != 0xFFFF) {
                    best = keys[best].left;
                }
            }
            return &keys[best];
        }
    }
    return NULL;
}

void motasglist_copy_key(MotaKey *dst, MotaKey *src) {
    dst->flags = src->flags;
    dst->motion = src->motion;
    dst->frame = src->frame;
    dst->value = src->value;
}
