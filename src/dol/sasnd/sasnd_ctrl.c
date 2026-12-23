/* Built with -inline auto,deferred: functions are in reverse source order (as in sasnd_core.c), and fn_800643F4
 * inlines fn_80064E84, which comes after it in .text. */
#include "sasnd/sasnd.h"

extern void *AXAcquireVoice(u32 priority, void (*callback)(void *), u32 user_context);
extern void AXFreeVoice(void *);
extern void AXARTRemoveSound(void *);
#ifdef __MWERKS__
extern void fn_8005C298(u32, u32);
#else
extern void fn_8005C298(s32, u8);
#endif
extern void fn_8005C478(u32);
extern void fn_8005C5C8(u32);
extern void fn_8005C7C0(u32);
extern void fn_8005C9D8(u32);
#if VERSION == VERSION_PAL
extern void fn_8005E128(u32);
#endif
extern void fn_8005DCEC(u16 *, u8);
extern void fn_8005FBDC(u32);
extern void fn_8005FCD8(u32);
extern void fn_80060BDC(u32);
extern void fn_8006331C(u8, u8);

void fn_80063F38(u16 event, u8 channel);
s32 fn_800647F0(u32 *object);
void fn_80064A30(u16 event, u32 mask);
void fn_80064D4C(u8 channel, u8 kind);
void fn_80064E84(u8 channel, u8 index);
void fn_80064FDC(u8 channel, u8 *list);

#if VERSION == VERSION_PAL
/* The only setter 1.30 kept; it is the older versions' fn_800658A8. */
void fn_80065890(void (*callback)(u32, u32)) {
    lbl_801A6C80->unk_5B18 = callback;
}
#else
void fn_800658A8(void (*callback)(u32, u32)) {
    lbl_801A6C80->unk_5B18 = callback;
}

void fn_8006589C(void (*callback)(s32, u32)) {
    lbl_801A6C80->callback = callback;
}

void fn_80065890(s32 value) {
    lbl_801A6C80->unk_5B20 = value;
}
#endif

void fn_800657F4(u8 channel) {
    SndBank *bank = lbl_801A6C80->chan[channel].bank;
    u8 *data = (u8 *)bank + bank->listOffset;
    u16 entry;

    lbl_801A6C80->mix[channel].unk_8 = 0xFF;
    lbl_801A6C80->mix[channel].unk_9 = 0x7F;
    entry = bank->list[1];
    if (entry != 0) {
        u8 *list;

        lbl_801A6C80->mix[channel].unk_4 = data + entry;
        list = lbl_801A6C80->mix[channel].unk_4;
        if (list[1] != 0x80) {
            lbl_801A6C80->mix[channel].unk_B = list[1];
        }
        fn_80064FDC(channel, list);
    } else {
        lbl_801A6C80->mix[channel].unk_4 = 0;
    }
}

static void SndSlotReset(u8 index) {
    lbl_801A6C80->slot[index].unk_2 = 0;
    lbl_801A6C80->slot[index].unk_11 = 0x40;
    lbl_801A6C80->slot[index].unk_12 = 0;
    lbl_801A6C80->slot[index].unk_13 = 0;
    lbl_801A6C80->slot[index].unk_14 = 0;
    lbl_801A6C80->slot[index].unk_15 = 0;
}

static void SndSlotClear(u8 index) {
    lbl_801A6C80->slot[index].unk_0 = 0;
    lbl_801A6C80->slot[index].unk_1 = 0;
    lbl_801A6C80->slot[index].split = 0;
    lbl_801A6C80->slot[index].seq = 0;
    SndSlotReset(index);
}

void fn_80065528(u32 force) {
    u8 i;
    u8 j;
    u32 slot;
    SndState *state;
    SndBank *bank;
    u32 selected;
    u32 packed;
    u8 *command;
    u8 index;

    state = lbl_801A6C80;
    packed = state->command;
    slot = packed & 15;
    selected = (packed >> 8) & 255;
    bank = state->chan[slot].bank;
    if (bank && (selected != state->mix[slot].unk_8 || force)) {
        u8 *data;
        u8 n;
        u16 *table;

        table = bank->list;
        data = (u8 *)bank + bank->listOffset;
        if (selected > ((*table >> 8) - 1)) {
            return;
        }
        n = 0;
        while (n <= selected + 1) {
            table++;
            n++;
        }
        if (!*table) {
            return;
        }
        command = state->mix[slot].unk_0 = data + *table;
        lbl_801A6C80->mix[slot].unk_8 = selected;
        if (command[1] != 0x80) {
            lbl_801A6C80->mix[slot].unk_A = command[1];
        }
        fn_80064D4C(slot, 1);
        fn_80064FDC(slot, command);
        fn_8006331C(command[3], command[4]);
    } else if (bank) {
        for (i = 0; i < 16; i++) {
            for (j = 0; j < 4; j++) {
                index = lbl_801A6C80->voiceMap[slot][i][j];
                if (index != 0xFF) {
                    u8 active = 0;

                    if (!(lbl_801A6C80->slot[index].unk_1 & 1)) {
                        active = 1;
                    }
                    if (active) {
                        SndSlotReset(index);
                    }
                }
            }
        }
    }
}

void fn_80065390(void) {
    u32 idx;
    SndBank *bank;
    u8 *data;
    u8 *ptr;

    idx = lbl_801A6C80->command & 0xF;
    bank = lbl_801A6C80->chan[idx].bank;
    data = (u8 *)bank + bank->listOffset;
    if (bank->list[1] != 0) {
        fn_80064D4C(idx, 0);
        lbl_801A6C80->mix[idx].unk_4 = data + bank->list[1];
        ptr = lbl_801A6C80->mix[idx].unk_4;
        if (ptr[1] != 0x80) {
            lbl_801A6C80->mix[idx].unk_B = ptr[1];
        }
        fn_80064FDC(idx, ptr);
    } else {
        lbl_801A6C80->mix[idx].unk_4 = 0;
    }
}

/* A slot's volume on a channel: the channel's level plus its offset from 0x40, kept in 0..0x7F. */
static s16 SndMixVolume(u8 k, u8 channel) {
    s8 offset = 0;
    u8 level;
    s16 sum;

    if ((s8)lbl_801A6C80->slot[k].unk_1 & 2) {
        level = lbl_801A6C80->mix[channel].unk_B;
        if (lbl_801A6C80->mix[channel].unk_D != 0x40) {
            offset = ((s8)lbl_801A6C80->mix[channel].unk_D - 0x40) * 2;
        }
    } else {
        level = lbl_801A6C80->mix[channel].unk_A;
        if (lbl_801A6C80->mix[channel].unk_C != 0x40) {
            offset = ((s8)lbl_801A6C80->mix[channel].unk_C - 0x40) * 2;
        }
    }
    sum = (s8)level + offset;
    if (sum < 0) {
        return 0;
    } else if (sum > 0x7F) {
        return 0x7F;
    }
    return sum;
}

void fn_80064FDC(u8 channel, u8 *list) {
    u8 n;
    u8 count;
    u8 index;
    u8 i;
    SndSplit *split;
    u8 k;

    split = (SndSplit *)(list + 8);
    n = 0;
    count = list[0];
    while (n <= count) {
        index = 0xFF;
        if (split->flags & 0x80) {
            for (i = 0; i < 64; i++) {
                if (lbl_801A6C80->slot[i].unk_0 == 0) {
                    index = i;
                    break;
                }
            }
            lbl_801A6C80->slot[i].unk_0 = 1;
            lbl_801A6C80->slot[i].unk_1 = split->flags;
            lbl_801A6C80->slot[i].unk_3[1] = split->unk_2;
            lbl_801A6C80->slot[i].unk_3[2] = split->unk_3;
            lbl_801A6C80->slot[i].unk_6 = split->unk_A;
            lbl_801A6C80->slot[i].unk_7 = split->unk_9;
            lbl_801A6C80->slot[i].unk_8 = split->unk_B;
            lbl_801A6C80->slot[i].unk_9 = split->unk_C;
            lbl_801A6C80->slot[i].unk_A = split->unk_6;
            lbl_801A6C80->slot[i].unk_B = split->unk_7;
            lbl_801A6C80->slot[i].unk_C = split->unk_8;
            lbl_801A6C80->slot[i].unk_D = split->unk_D;
            lbl_801A6C80->slot[i].unk_E = split->unk_D;
            lbl_801A6C80->slot[i].unk_F = split->unk_E;
            lbl_801A6C80->slot[i].unk_3[0] = split->unk_1;
            lbl_801A6C80->slot[i].split = split;
            lbl_801A6C80->slot[i].unk_10 = SndMixVolume(index, channel);
            fn_80064E84(channel, index);
        }
        if (index != 0xFF) {
            for (k = 0; k < 4; k++) {
                if (lbl_801A6C80->voiceMap[channel][split->unk_1][k] & 1) {
                    lbl_801A6C80->voiceMap[channel][split->unk_1][k] = index;
                    break;
                }
            }
        }
        split++;
        n++;
    }
}

/* Points a slot at the event data of its program: the bank's common list, or entry [bank][program]. */
void fn_80064E84(u8 channel, u8 index) {
    SndBank *bank = lbl_801A6C80->chan[channel].bank;

    if (lbl_801A6C80->slot[index].unk_1 & 2) {
        if (bank->commonOffset != 0) {
            lbl_801A6C80->slot[index].seq = (u8 *)bank + bank->commonOffset;
        } else {
            lbl_801A6C80->slot[index].seq = NULL;
        }
    } else {
        u32 i;
        u16 *entry;
        u8 *list;

        list = (u8 *)bank + bank->programOffset;
        entry = (u16 *)list;
        for (i = 0; i <= lbl_801A6C80->slot[index].unk_3[1]; i++) {
            entry++;
        }
        list += *entry;
        entry = (u16 *)list;
        for (i = 0; i <= lbl_801A6C80->slot[index].unk_3[2]; i++) {
            entry++;
        }
        if (*entry != 0) {
            lbl_801A6C80->slot[index].seq = (u8 *)(*entry + (uintptr_t)list);
        } else {
            lbl_801A6C80->slot[index].seq = NULL;
        }
    }
}

void fn_80064D4C(u8 channel, u8 kind) {
    u8 i;
    u8 j;
    u8 idx;
    u8 flag;

    for (i = 0; i < 0x10; i++) {
        for (j = 0; j < 4; j++) {
            idx = lbl_801A6C80->voiceMap[channel][i][j];
            if (idx == 0xFF) {
                continue;
            }
            flag = 0;
            if (lbl_801A6C80->slot[idx].unk_1 & 1) {
                if (kind == 0) {
                    flag = 1;
                }
            } else if (kind == 1) {
                flag = 1;
            }
            if (flag) {
                SndSlotClear(idx);
                lbl_801A6C80->voiceMap[channel][i][j] = 0xFF;
            }
        }
    }
}

void fn_80064A30(u16 event, u32 mask) {
    u32 i;

    for (i = 0; i < 0x40; i++) {
        if (lbl_801A6C80->voice[i].state == 0xFF) {
            continue;
        }
        if (lbl_801A6C80->voice[i].state == 3) {
            continue;
        }
        if (lbl_801A6C80->voice[i].state == 4) {
            continue;
        }
        if ((lbl_801A6C80->command & mask) != (lbl_801A6C80->voice[i].time & mask)) {
            continue;
        }
        switch (event) {
        case 0x8000:
            if (lbl_801A6C80->voice[i].active != 1) {
                break;
            }
            if ((lbl_801A6C80->voice[i].flags & 8) == 8) {
                break;
            }
            if (lbl_801A6C80->voice[i].flags & 1) {
                lbl_801A6C80->voice[i].flags |= 2;
            } else {
                fn_8005FBDC(i);
            }
            break;
        case 0xA001:
        case 0xA004:
        case 0xA005:
        case 0xA010:
        case 0xA011:
        case 0xA034:
        case 0xA040:
            fn_8005C9D8(i);
            break;
        case 0xA002:
            if (lbl_801A6C80->voice[i].state == 1) {
                fn_8005FCD8(i);
            }
            break;
        case 0xA007:
            fn_8005C478(i);
            break;
        case 0xA01C:
            if (lbl_801A6C80->voice[i].state == 1) {
                fn_8005C9D8(i);
            }
            break;
        case 0xB001:
            fn_8005C298(i, 1);
            break;
        case 0xB002:
            fn_8005C298(i, 2);
            break;
        case 0xB007:
            fn_8005C9D8(i);
            break;
        case 0xB00A:
            if (lbl_801A6C80->voice[i].note->pan & 0x80) {
                fn_8005C7C0(i);
            }
            break;
#if VERSION == VERSION_PAL
        case 0xB00B:
            if (lbl_801A6C80->voice[i].note->unk_7 & 0x80) {
                fn_8005E128(i);
            }
            break;
#endif
        case 0xB00D:
            if (lbl_801A6C80->voice[i].note->unk_15 != 0) {
                fn_8005C5C8(i);
            }
            break;
        case 0xB040:
            lbl_801A6C80->voice[i].flags &= 0xFE;
            if (lbl_801A6C80->slot[lbl_801A6C80->voice[i].slot].unk_12 != 0) {
                lbl_801A6C80->voice[i].flags |= 1;
            } else if (lbl_801A6C80->voice[i].flags & 2) {
                fn_8005FBDC(i);
            }
            break;
        case 0xB078:
            if ((lbl_801A6C80->voice[i].time & 0xF000000) != (lbl_801A6C80->command & 0xF000000)) {
                break;
            }
            fn_8005FCD8(i);
            break;
        case 0xE000:
            fn_8005C478(i);
            break;
        }
    }
}

s32 fn_8006496C(u32 priority) {
    s32 result_index;
    u8 i;
    void *result;

    result_index = -1;
    result = AXAcquireVoice(priority & 0xFF, (void (*)(void *))fn_800647F0, lbl_801A6C80->unk_44C);
    if (result != 0) {
        for (i = 0; i < 0x40; i++) {
            if (lbl_801A6C80->voice[i].state == 0xFF) {
                result_index = i;
                lbl_801A6C80->voice[i].obj = result;
                lbl_801A6C80->voice[i].unk_24 = lbl_801A6C80->unk_44C;
                break;
            }
        }
    }
    lbl_801A6C80->unk_44C++;
    if (result != 0 && result_index == -1) {
        AXFreeVoice(result);
    }
    return result_index;
}

s32 fn_800647F0(u32 *object) {
    u8 i;

    i = 0;
    while (i < 0x40) {
        if (lbl_801A6C80->voice[i].unk_24 == object[5] && lbl_801A6C80->voice[i].state != 0xFF) {
            if (lbl_801A6C80->voice[i].state == 3) {
                fn_80060BDC(i);
            } else {
                AXARTRemoveSound(lbl_801A6C80->voice[i].env);
            }
            lbl_801A6C80->voice[i].obj = 0;
            lbl_801A6C80->voice[i].state = 0xFF;
            lbl_801A6C80->voice[i].time = 0;
            lbl_801A6C80->voice[i].active = 0;
            if (lbl_801A6C80->voice[i].link0 != 0xFF || lbl_801A6C80->voice[i].link1 != 0xFF) {
                if (lbl_801A6C80->voice[i].link0 == i) {
                    lbl_801A6C80->voice[lbl_801A6C80->voice[i].link1].link0 = 0xFF;
                    lbl_801A6C80->voice[lbl_801A6C80->voice[i].link1].link1 = 0xFF;
                } else if (lbl_801A6C80->voice[i].link1 == i) {
                    lbl_801A6C80->voice[lbl_801A6C80->voice[i].link0].link0 = 0xFF;
                    lbl_801A6C80->voice[lbl_801A6C80->voice[i].link0].link1 = 0xFF;
                }
            }
            lbl_801A6C80->voice[i].link0 = 0xFF;
            lbl_801A6C80->voice[i].link1 = 0xFF;
            break;
        }
        i++;
    }
    return 0;
}

void fn_800647B8(u16 event) {
    u32 mask;

    mask = ((lbl_801A6C80->command >> 4) & 1) ? 0 : 15;
    fn_80064A30(event, mask);
}

/* sasnd_voice.c declares this with a u16 parameter (its callers' u16 extension is retail's); the
 * definition takes u32 and narrows into `command`, which reproduces the entry clrlwi. */
void fn_800643F4(u32 cmd) {
    u16 command;
    u8 value2;
    u8 ch;
    u32 chOffset;
    u32 group;
    u16 value;
    u32 i;
    u32 slot;
    u32 flags;
    u16 *layer; /* REVIEW NOTE: inferred local; with the expression as the argument the first call swaps two instructions */

    command = cmd;
    flags = lbl_801A6C80->command;
    slot = flags & 0xF;
    group = (flags >> 24) & 0xF;
    value = (flags >> 8) & 0x7F;
    value2 = (flags >> 16) & 0x7F;
    for (i = 0; i < 4; i++) {
        ch = lbl_801A6C80->voiceMap[slot][group][i];
        if ((s32)ch == 0xFF) {
            continue;
        }
        lbl_801A6C80->curChan = slot;
        switch (command) {
        case 0x9000: {
            chOffset = ((u8)ch) * sizeof(SndSlot);
            if ((((SndState *)((u8 *)lbl_801A6C80 + chOffset))->slot[0].unk_1 & 0x80) && ((SndState *)((u8 *)lbl_801A6C80 + chOffset))->slot[0].seq != NULL) {
                layer = &((u16 *)((SndState *)((u8 *)lbl_801A6C80 + chOffset))->slot[0].seq)[4];
                fn_8005DCEC(layer, ch);
                layer = &((u16 *)((SndState *)((u8 *)lbl_801A6C80 + chOffset))->slot[0].seq)[5];
                fn_8005DCEC(layer, ch);
                layer = &((u16 *)((SndState *)((u8 *)lbl_801A6C80 + chOffset))->slot[0].seq)[6];
                fn_8005DCEC(layer, ch);
                layer = &((u16 *)((SndState *)((u8 *)lbl_801A6C80 + chOffset))->slot[0].seq)[7];
                fn_8005DCEC(layer, ch);
            }
            break;
        }
        case 0xB000:
            lbl_801A6C80->slot[ch].unk_3[1] = value;
            fn_80064E84(slot, ch);
            break;
        case 0xB001:
            lbl_801A6C80->slot[ch].unk_13 = value;
            break;
        case 0xB002:
            lbl_801A6C80->slot[ch].unk_14 = value;
            break;
        case 0xB007:
            lbl_801A6C80->slot[ch].unk_7 = value;
            break;
        case 0xB00A:
            lbl_801A6C80->slot[ch].unk_8 = value;
            break;
#if VERSION == VERSION_PAL
        case 0xB00B:
            lbl_801A6C80->slot[ch].unk_9 = value;
            break;
#endif
        case 0xB00D:
            lbl_801A6C80->slot[ch].unk_B = value;
            break;
        case 0xB00E:
            lbl_801A6C80->slot[ch].unk_C = value;
            break;
        case 0xB040:
            if (value >= 0x40) {
                lbl_801A6C80->slot[ch].unk_12 = value;
            } else {
                lbl_801A6C80->slot[ch].unk_12 = 0;
            }
            break;
        case 0xC000:
            lbl_801A6C80->slot[ch].unk_3[2] = value2;
            break;
        case 0xE000:
            lbl_801A6C80->slot[ch].unk_11 = value;
            break;
        }
    }
}

void fn_80064230(u16 id, u16 sel) {
    u32 k;

    if (lbl_801A6C80->command & 0x10) {
        u8 i = 0;

        while (i < 0x10) {
            k = i;

            if (lbl_801A6C80->chan[k].unk_0 != 0xFFFFFFFF) {
                switch (sel) {
                case 0xA004: {
                    u8 v = (lbl_801A6C80->command >> 8) & 0x7F;

                    if (id == 4) {
                        lbl_801A6C80->mix[k].unk_A = v;
                    } else if (id == 0xA005) {
                        lbl_801A6C80->mix[k].unk_C = v;
                    } else if (id == 0xA010) {
                        lbl_801A6C80->mix[k].unk_B = v;
                    } else if (id == 0xA011) {
                        lbl_801A6C80->mix[k].unk_D = v;
                    }
                    break;
                }
                case 0xA034:
                    if (id == 0xA034) {
                        lbl_801A6C80->unk_5A34[k] = lbl_801A6C80->unk_5AB4[k];
                    } else if (id == 0xA040) {
                        lbl_801A6C80->unk_5A54[k] = lbl_801A6C80->unk_5AD4[k];
                    }
                    break;
                }
            }
            i++;
        }
    } else {
        u8 n = lbl_801A6C80->command & 0xF;

        switch (sel) {
        case 0xA004: {
            u8 v = (lbl_801A6C80->command >> 8) & 0x7F;

            if (id == 4) {
                lbl_801A6C80->mix[n].unk_A = v;
            } else if (id == 0xA005) {
                lbl_801A6C80->mix[n].unk_C = v;
            } else if (id == 0xA010) {
                lbl_801A6C80->mix[n].unk_B = v;
            } else if (id == 0xA011) {
                lbl_801A6C80->mix[n].unk_D = v;
            }
            break;
        }
        case 0xA034:
            if (id == 0xA034) {
                lbl_801A6C80->unk_5A34[n] = lbl_801A6C80->unk_5AB4[n];
            } else if (id == 0xA040) {
                lbl_801A6C80->unk_5A54[n] = lbl_801A6C80->unk_5AD4[n];
            }
            break;
        }
    }
}

void fn_800641A8(u16 event) {
    u32 command = lbl_801A6C80->command;

    if (command & 0x10) {
        u8 i = 0;

        while (i < 0x10) {
            if (lbl_801A6C80->chan[i].unk_0 != 0xFFFFFFFF) {
                fn_80063F38(event, i);
            }
            i++;
        }
    } else {
        fn_80063F38(event, command & 0xF);
    }
}

void fn_8006413C(u16 event) {
    u8 i;

    for (i = 0; i < 0x10; i++) {
        if (lbl_801A6C80->chan[i].unk_0 != 0xFFFFFFFF) {
            fn_80063F38(event, i);
        }
    }
}

/* Key-on reset of one slot for fn_80063F38: restarts its envelope and reloads the split's settings. */
static void SndSlotKeyOn(u8 k) {
    SndSplit *split;

    if ((s8)lbl_801A6C80->slot[k].unk_1 & 1) {
        return;
    }
    lbl_801A6C80->slot[k].unk_11 = 0x40;
    lbl_801A6C80->slot[k].unk_12 = 0;
    lbl_801A6C80->slot[k].unk_13 = 0;
    lbl_801A6C80->slot[k].unk_14 = 0;
    lbl_801A6C80->slot[k].unk_15 = 0;
    split = lbl_801A6C80->slot[k].split;
    lbl_801A6C80->slot[k].unk_8 = split->unk_B;
    lbl_801A6C80->slot[k].unk_E = split->unk_D;
    lbl_801A6C80->slot[k].unk_F = split->unk_E;
}

void fn_80063F38(u16 event, u8 channel) {
    u8 i;
    u8 j;
    s8 delta;

    delta = ((s8)((lbl_801A6C80->command >> 8) & 0x7F) - 0x40);
    for (i = 0; i < 0x10; i++) {
        for (j = 0; j < 4; j++) {
            if (lbl_801A6C80->voiceMap[channel][i][j] == 0xFF) {
                continue;
            }
            switch (event) {
            case 1:
            case 0x11:
                SndSlotKeyOn(lbl_801A6C80->voiceMap[channel][i][j]);
                break;
            case 0xA004:
                lbl_801A6C80->slot[lbl_801A6C80->voiceMap[channel][i][j]].unk_10 =
                    SndMixVolume(lbl_801A6C80->voiceMap[channel][i][j], channel);
                break;
            case 0xA007:
                if (!((s8)lbl_801A6C80->slot[lbl_801A6C80->voiceMap[channel][i][j]].unk_1 & 1)) {
                    lbl_801A6C80->slot[lbl_801A6C80->voiceMap[channel][i][j]].unk_E =
                        lbl_801A6C80->slot[lbl_801A6C80->voiceMap[channel][i][j]].unk_D + delta;
                }
                break;
            }
        }
    }
}

s32 fn_80063EF4(u8 index, s8 positive, s8 negative) {
    s32 value;
    s32 factor;

    value = lbl_801A6C80->slot[index].unk_11 - 0x40;
    if (value > 0) {
        value++;
        factor = positive << 8;
    } else if (value < 0) {
        factor = negative << 8;
    }
    return (value * factor) >> 6;
}
