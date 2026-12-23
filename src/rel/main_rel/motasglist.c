#include "types.h"
#include "rel/main_rel/heap.h"
#include "rel/main_rel/motasglist.h"
#include "msl/math.h"

/* A .mal file; the offsets count from its start. */
typedef struct MotaFile {
    u8 unk_00[4];
    u16 motion_count;
    u8 group_count;
    u8 unk_07;
    u32 motions;
    u32 key_ranges;
    u16 key_count;
    u16 unk_12;
    u32 keys;
    u32 unk_18;
    u32 names;
    u8 character;
    u8 slot_count;
    u16 flags;
    u32 groups;
} MotaFile;

typedef struct MotaFileMotion {
    u16 unk_00;
    u16 unk_02;
    u8 unk_04;
    u8 unk_05;
    u16 unk_06;
    u16 unk_08;
    u16 unk_0A;
    u16 unk_0C;
    u16 unk_0E;
    f32 unk_10;
    f32 unk_14;
    u32 unk_18;
    u32 name;
    u32 unk_20;
} MotaFileMotion;

typedef struct MotaFileGroup {
    u16 first;
    u16 count;
    u32 name;
} MotaFileGroup;

extern int game_b_strtable_find(StringTable *, const char *);
extern void game_b_reloc_table(MotionArchive *);

MotaKey *motasglist_find_key_a(MotaList *list, s32 slot);
MotaKey *motasglist_find_key_b(MotaList *list, s32 slot);
void motasglist_copy_sig(MotaKey *dst, MotaKey *src);

/* no key */
MotaKey lbl_1_data_6710 = {0};

/* Makes a motion list from a file. */
MotaList *motasglist_eval_node(MotaFile *file) {
    MotaList *out = fn_1_45D0(__OSCurrHeap, sizeof(MotaList), "motasglist.c", 0x63);
    MotaFile *arg0 = file;
    s32 i;

    out->character = arg0->character;
    out->flags = arg0->flags | MOTA_FILE;
    out->motions = fn_1_45D0(__OSCurrHeap, (arg0->motion_count * 52 + 31) & ~31, "motasglist.c", 0x67);
    out->motion_count = arg0->motion_count;
    out->group = 0;
    out->archive = 0;
    out->slot_count = arg0->slot_count;
    out->key_count = arg0->key_count;
    out->unk_18 = arg0->unk_18;
    out->group_count = arg0->group_count;
    out->groups = fn_1_45D0(__OSCurrHeap, (arg0->group_count * 12 + 31) & ~31, "motasglist.c", 0x70);
    out->names = (char *)arg0 + arg0->names;
    out->skeleton_file = 0;
    out->skeleton = 0;
    out->extra_groups = 0;
    out->unk_27 = 0;
    out->unk_38 = 0;
    out->extra_keys = 0;
    out->extra_names = 0;
    out->unk_48 = 0;
    out->extra_group_base = 0;
    out->unk_44 = 0;
    out->extra_key_count = 0;
    if (out->key_count != 0) {
        out->keys = (MotaKey *)((u8 *)arg0 + arg0->keys);
    } else {
        out->keys = 0;
    }
    out->current_keys = fn_1_45D0(__OSCurrHeap, ((arg0->slot_count << 4) + 31) & ~31, "motasglist.c", 0x82);
    out->next_keys = fn_1_45D0(__OSCurrHeap, ((arg0->slot_count << 4) + 31) & ~31, "motasglist.c", 0x83);
    for (i = 0; i < arg0->slot_count; i++) {
        motasglist_copy_sig(&out->current_keys[i], &lbl_1_data_6710);
        motasglist_copy_sig(&out->next_keys[i], &lbl_1_data_6710);
    }
    {
        s32 k;
        const MotaFileMotion *s = (const MotaFileMotion *)((u8 *)arg0 + arg0->motions);
        MotaKeyRange *ranges = (MotaKeyRange *)((u8 *)arg0 + arg0->key_ranges);
        const MotaFileGroup *e = (const MotaFileGroup *)((u8 *)arg0 + arg0->groups);
        for (i = 0; i < arg0->group_count; i++) {
            MotaGroup *d = &out->groups[i];
            d->name = out->names + e[i].name;
            d->motions = out->motions + e[i].first;
            d->count = e[i].count;
            d->current = 0;
        }
        for (i = 0; i < arg0->motion_count; i++) {
            MotaMotion *d = &out->motions[k = i];
            d->unk_00 = s[k].unk_00;
            d->unk_04 = s[k].unk_04;
            d->unk_05 = s[k].unk_05;
            d->unk_06 = s[k].unk_06;
            d->unk_08 = s[k].unk_08;
            d->unk_0A = s[k].unk_0A;
            d->unk_0C = s[k].unk_0C;
            d->unk_0E = s[k].unk_0E;
            d->unk_14 = s[k].unk_10;
            d->unk_18 = s[k].unk_14;
            d->name = s[k].name;
            d->unk_20 = s[k].unk_18;
            d->unk_24 = s[k].unk_20;
            d->unk_10 = 0;
            d->next = 0;
            d->unk_2C = 0;
            d->key_ranges = ranges + k * arg0->slot_count;
        }
    }
    return out;
}

/* Frees a motion list. */
void motasglist_apply_track(MotaList *list) {
    void *temp_r4;
    void *temp_r4_2;
    void *temp_r4_3;
    void *temp_r4_4;
    void *temp_r4_5;
    void *temp_r4_6;
    void *temp_r4_7;
    void *temp_r4_8;
    void *temp_r4_9;
    void *temp_r4_10;
    void *temp_r4_11;
    u16 temp_r3;
    s32 var_r28;
    MotaMotion *temp_r28;
    s32 var_r27;
    MotaMotion *var_r27_2;

    temp_r3 = list->flags;
    if (temp_r3 & MOTA_ARRAY) {
        if (!(temp_r3 & MOTA_FILE)) {
            var_r27 = 0;
            var_r28 = 0;
            while (var_r27 < list->motion_count) {
                temp_r4 = list->motions[var_r27].key_ranges;
                if (temp_r4 != NULL) {
                    fn_1_46B4(__OSCurrHeap, temp_r4, "motasglist.c", (0x123));
                }
                var_r28 += 0x34;
                var_r27 += 1;
            }
            temp_r4_2 = list->names;
            if (temp_r4_2 != NULL) {
                fn_1_46B4(__OSCurrHeap, temp_r4_2, "motasglist.c", (0x125));
            }
            temp_r4_3 = list->keys;
            if (temp_r4_3 != NULL) {
                fn_1_46B4(__OSCurrHeap, temp_r4_3, "motasglist.c", (0x126));
            }
        }
        fn_1_46B4(__OSCurrHeap, list->motions, "motasglist.c", (0x128));
    } else {
        var_r27_2 = list->motions;
        while (var_r27_2 != NULL) {
            temp_r4_4 = var_r27_2->key_ranges;
            temp_r28 = var_r27_2->next;
            if (temp_r4_4 != NULL) {
                fn_1_46B4(__OSCurrHeap, temp_r4_4, "motasglist.c", (0x12E));
            }
            fn_1_46B4(__OSCurrHeap, var_r27_2, "motasglist.c", (0x12F));
            var_r27_2 = temp_r28;
        }
        temp_r4_5 = list->keys;
        if (temp_r4_5 != NULL) {
            fn_1_46B4(__OSCurrHeap, temp_r4_5, "motasglist.c", (0x131));
        }
    }
    temp_r4_6 = list->groups;
    if (temp_r4_6 != NULL) {
        fn_1_46B4(__OSCurrHeap, temp_r4_6, "motasglist.c", (0x133));
    }
    temp_r4_7 = list->extra_groups;
    if (temp_r4_7 != NULL) {
        fn_1_46B4(__OSCurrHeap, temp_r4_7, "motasglist.c", (0x10B));
    }
    temp_r4_8 = list->unk_38;
    if (temp_r4_8 != NULL) {
        fn_1_46B4(__OSCurrHeap, temp_r4_8, "motasglist.c", (0x10C));
    }
    temp_r4_9 = list->current_keys;
    if (temp_r4_9 != NULL) {
        fn_1_46B4(__OSCurrHeap, temp_r4_9, "motasglist.c", (0x10D));
    }
    temp_r4_10 = list->next_keys;
    if (temp_r4_10 != NULL) {
        fn_1_46B4(__OSCurrHeap, temp_r4_10, "motasglist.c", (0x10E));
    }
    list->extra_groups = NULL;
    list->unk_27 = 0;
    list->unk_38 = NULL;
    list->extra_keys = 0;
    list->extra_names = 0;
    list->unk_48 = 0;
    list->extra_group_base = 0;
    temp_r4_11 = list->skeleton;
    if ((temp_r4_11 != NULL) && !(list->flags & MOTA_SHARED_SKELETON)) {
        fn_1_46B4(__OSCurrHeap, temp_r4_11, "motasglist.c", (0x137));
    }
    fn_1_46B4(__OSCurrHeap, list, "motasglist.c", (0x138));
}

MotaMotion *motasglist_get_track_item(MotaList *list, s32 group_index, s32 index) {
    MotaGroup *group;
    MotaMotion *motion;
    int i;

    group = motasglist_get_entry(list, group_index);
    if ((list->flags & MOTA_ARRAY) != 0) {
        return &group->motions[index];
    }

    motion = group->motions;
    for (i = 0; i < index; i++) {
        motion = motion->next;
    }
    return motion;
}

MotaGroup *motasglist_get_entry(MotaList *list, s32 index) {
    if (index < list->group_count) {
        return &list->groups[index];
    }

    if (list->extra_groups == 0) {
        return (MotaGroup *)list;
    }

    return &list->extra_groups[index - list->extra_group_base];
}

/* Gives the list the motions it names. */
void motasglist_bind_data(MotaList *list, MotionArchive *archive) {
    s32 i;
    MotaMotion *motion;
    s32 index;

    list->archive = archive;
    game_b_reloc_table(archive);
    if (list->flags & MOTA_FILE) {
        for (i = 0; i < list->motion_count; i++) {
            motion = &list->motions[i];
            index = game_b_strtable_find(&archive->names, list->names + motion->name);
            motion->motion = index;
            if (motion->motion == 65535) {
                motion->motion = 0;
            }
        }
    }
}

static inline void fn_1_41CB8_walk(MotaGroup *group, int n) {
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
void motasglist_reloc_entries(MotaList *list) {
    MotaGroup *group;
    int i;
    MotaKey *next;
    MotaKey *b;
    MotaKey *c;
    MotaKey *current;

    fn_1_42E74(list->skeleton);

    if (list->group < list->group_count) {
        group = &list->groups[list->group];

    } else if (list->extra_groups != 0) {
        group = &list->extra_groups[list->group - list->extra_group_base];
    }

    if ((list->flags & MOTA_ARRAY) == 0) {
        fn_1_41CB8_walk(group, group->current);
    }

    for (i = 0; i < list->slot_count; i++) {
        next = motasglist_find_key_a(list, i);
        b = &list->current_keys[i];
        c = &list->next_keys[i];
        if (next != 0) {
            current = motasglist_find_key_b(list, i);
        } else {
            next = &lbl_1_data_6710;
            current = &lbl_1_data_6710;
        }
        if (((0) == ((b->flags & 4)))) {
            motasglist_copy_sig(b, current);
        }
        motasglist_copy_sig(c, next);
    }
}

void motasglist_interp_entry(MotaList *list, u32 slot, MotaPose *pose) {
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
void motasglist_for_each_type(MotaList *list, int slot, MotaNameCallback callback, void *arg) {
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
MotaKey *motasglist_find_key_a(MotaList *list, s32 slot) {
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
MotaKey *motasglist_find_key_b(MotaList *list, s32 slot) {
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

void motasglist_copy_sig(MotaKey *dst, MotaKey *src) {
    dst->flags = src->flags;
    dst->motion = src->motion;
    dst->frame = src->frame;
    dst->value = src->value;
}
