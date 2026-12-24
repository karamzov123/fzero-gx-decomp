/* Built with -inline auto,deferred: functions are in reverse source order (as in sasnd_core.c), and SndExecPartEvent
 * inlines SndSetSlotProgram, which comes after it in .text. */
#include "sasnd/sasnd.h"
#include "dolphin/ax.h"

extern void *AXAcquireVoice(u32 priority, void (*callback)(void *), u32 user_context);
extern void AXFreeVoice(void *);
extern void AXARTRemoveSound(void *);
extern void SndUpdateVoiceModDepth(s32, u8);
extern void SndUpdateVoicePitch(u32);
extern void SndUpdateVoiceSends(u32);
extern void SndUpdateVoicePan(u32);
extern void SndUpdateVoiceVolume(u32);
#if VERSION == VERSION_PAL
extern void SndUpdateVoiceSurroundPan(u32);
#endif
extern void SndStartLayerVoice(u16 *, u8);
extern void SndReleaseVoice(u32);
extern void SndKillVoice(u32);
extern void SndDetachTrackVoice(u32);
extern void SndSetFx(u8, u8);

void SndUpdateBankSlots(u16 event, u8 bankIndex);
s32 SndVoiceDropCallback(AXVPB *object);
void SndUpdateMatchingVoices(u16 event, u32 mask);
void SndFreeBankSlots(u8 bankIndex, u8 kind);
void SndSetSlotProgram(u8 bankIndex, u8 index);
void SndLoadListSlots(u8 bankIndex, u8 *list);

#if VERSION == VERSION_PAL
/* The only setter 1.30 kept. */
void SndSetCommandCallback(void (*callback)(u32, u32)) {
    sndState->commandCallback = callback;
}
#else
void SndSetCommandCallback(void (*callback)(u32, u32)) {
    sndState->commandCallback = callback;
}

void SndSetErrorCallback(void (*callback)(s32, u32)) {
    sndState->errorCallback = callback;
}

void SndSetFxHeap(s32 value) {
    sndState->fxHeap = value;
}
#endif

void SndInitBankMix(u8 bankIndex) {
    SndBank *bank = sndState->bankState[bankIndex].bank;
    u8 *data = (u8 *)bank + bank->listOffset;
    u16 entry;

    sndState->mix[bankIndex].selectedIndex = 0xFF;
    sndState->mix[bankIndex].bankVolume = 0x7F;
    entry = bank->list[1];
    if (entry != 0) {
        u8 *list;

        sndState->mix[bankIndex].defaultList = data + entry;
        list = sndState->mix[bankIndex].defaultList;
        if (list[1] != 0x80) {
            sndState->mix[bankIndex].defaultVolume = list[1];
        }
        SndLoadListSlots(bankIndex, list);
    } else {
        sndState->mix[bankIndex].defaultList = 0;
    }
}

static void SndSlotReset(u8 index) {
    sndState->slot[index].cullWhenSilent = 0;
    sndState->slot[index].pitchBend = 0x40;
    sndState->slot[index].sustain = 0;
    sndState->slot[index].modulation = 0;
    sndState->slot[index].unreadController2 = 0;
    sndState->slot[index].clearedByte = 0;
}

static void SndSlotClear(u8 index) {
    sndState->slot[index].used = 0;
    sndState->slot[index].flags = 0;
    sndState->slot[index].listRecord = 0;
    sndState->slot[index].program = 0;
    SndSlotReset(index);
}

void SndSelectList(u32 force) {
    u8 i;
    u8 j;
    u32 bankIndex;
    SndState *state;
    SndBank *bank;
    u32 selected;
    u32 packed;
    u8 *list;
    u8 index;

    state = sndState;
    packed = state->command;
    bankIndex = packed & 15;
    selected = (packed >> 8) & 255;
    bank = state->bankState[bankIndex].bank;
    if (bank && (selected != state->mix[bankIndex].selectedIndex || force)) {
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
        list = state->mix[bankIndex].selectedList = data + *table;
        sndState->mix[bankIndex].selectedIndex = selected;
        if (list[1] != 0x80) {
            sndState->mix[bankIndex].selectedVolume = list[1];
        }
        SndFreeBankSlots(bankIndex, 1);
        SndLoadListSlots(bankIndex, list);
        SndSetFx(list[3], list[4]);
    } else if (bank) {
        for (i = 0; i < 16; i++) {
            for (j = 0; j < 4; j++) {
                index = sndState->slotMap[bankIndex][i][j];
                if (index != 0xFF) {
                    u8 isSelected = 0;

                    if (!(sndState->slot[index].flags & 1)) {
                        isSelected = 1;
                    }
                    if (isSelected) {
                        SndSlotReset(index);
                    }
                }
            }
        }
    }
}

void SndReloadDefaultList(void) {
    u32 idx;
    SndBank *bank;
    u8 *data;
    u8 *ptr;

    idx = sndState->command & 0xF;
    bank = sndState->bankState[idx].bank;
    data = (u8 *)bank + bank->listOffset;
    if (bank->list[1] != 0) {
        SndFreeBankSlots(idx, 0);
        sndState->mix[idx].defaultList = data + bank->list[1];
        ptr = sndState->mix[idx].defaultList;
        if (ptr[1] != 0x80) {
            sndState->mix[idx].defaultVolume = ptr[1];
        }
        SndLoadListSlots(idx, ptr);
    } else {
        sndState->mix[idx].defaultList = 0;
    }
}

/* A slot's volume in a bank: the bank's level plus its offset from 0x40, kept in 0..0x7F. */
static s16 SndMixVolume(u8 k, u8 bankIndex) {
    s8 offset = 0;
    u8 level;
    s16 sum;

    if ((s8)sndState->slot[k].flags & 2) {
        level = sndState->mix[bankIndex].defaultVolume;
        if (sndState->mix[bankIndex].defaultVolumeBias != 0x40) {
            offset = ((s8)sndState->mix[bankIndex].defaultVolumeBias - 0x40) * 2;
        }
    } else {
        level = sndState->mix[bankIndex].selectedVolume;
        if (sndState->mix[bankIndex].selectedVolumeBias != 0x40) {
            offset = ((s8)sndState->mix[bankIndex].selectedVolumeBias - 0x40) * 2;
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

void SndLoadListSlots(u8 bankIndex, u8 *list) {
    u8 n;
    u8 count;
    u8 index;
    u8 i;
    SndListRecord *record;
    u8 k;

    record = (SndListRecord *)(list + 8);
    n = 0;
    count = list[0];
    while (n <= count) {
        index = 0xFF;
        if (record->flags & 0x80) {
            for (i = 0; i < 64; i++) {
                if (sndState->slot[i].used == 0) {
                    index = i;
                    break;
                }
            }
            sndState->slot[i].used = 1;
            sndState->slot[i].flags = record->flags;
            sndState->slot[i].partAndProgram[1] = record->programBank;
            sndState->slot[i].partAndProgram[2] = record->program;
            sndState->slot[i].fader = record->fader;
            sndState->slot[i].volume = record->volume;
            sndState->slot[i].pan = record->pan;
            sndState->slot[i].surroundPan = record->surroundPan;
            sndState->slot[i].auxFlags = record->auxFlags;
            sndState->slot[i].auxA = record->auxA;
            sndState->slot[i].auxB = record->auxB;
            sndState->slot[i].baseCoarse = record->coarse;
            sndState->slot[i].coarse = record->coarse;
            sndState->slot[i].fine = record->fine;
            sndState->slot[i].partAndProgram[0] = record->part;
            sndState->slot[i].listRecord = record;
            sndState->slot[i].mixVolume = SndMixVolume(index, bankIndex);
            SndSetSlotProgram(bankIndex, index);
        }
        if (index != 0xFF) {
            for (k = 0; k < 4; k++) {
                if (sndState->slotMap[bankIndex][record->part][k] & 1) {
                    sndState->slotMap[bankIndex][record->part][k] = index;
                    break;
                }
            }
        }
        record++;
        n++;
    }
}

/* Points a slot at the event data of its program: the bank's common list, or entry [bank][program]. */
void SndSetSlotProgram(u8 bankIndex, u8 index) {
    SndBank *bank = sndState->bankState[bankIndex].bank;

    if (sndState->slot[index].flags & 2) {
        if (bank->commonOffset != 0) {
            sndState->slot[index].program = (u8 *)bank + bank->commonOffset;
        } else {
            sndState->slot[index].program = NULL;
        }
    } else {
        u32 i;
        u16 *entry;
        u8 *list;

        list = (u8 *)bank + bank->programOffset;
        entry = (u16 *)list;
        for (i = 0; i <= sndState->slot[index].partAndProgram[1]; i++) {
            entry++;
        }
        list += *entry;
        entry = (u16 *)list;
        for (i = 0; i <= sndState->slot[index].partAndProgram[2]; i++) {
            entry++;
        }
        if (*entry != 0) {
            sndState->slot[index].program = (u8 *)(*entry + (uintptr_t)list);
        } else {
            sndState->slot[index].program = NULL;
        }
    }
}

void SndFreeBankSlots(u8 bankIndex, u8 kind) {
    u8 i;
    u8 j;
    u8 idx;
    u8 flag;

    for (i = 0; i < 0x10; i++) {
        for (j = 0; j < 4; j++) {
            idx = sndState->slotMap[bankIndex][i][j];
            if (idx == 0xFF) {
                continue;
            }
            flag = 0;
            if (sndState->slot[idx].flags & 1) {
                if (kind == 0) {
                    flag = 1;
                }
            } else if (kind == 1) {
                flag = 1;
            }
            if (flag) {
                SndSlotClear(idx);
                sndState->slotMap[bankIndex][i][j] = 0xFF;
            }
        }
    }
}

void SndUpdateMatchingVoices(u16 event, u32 mask) {
    u32 i;

    for (i = 0; i < 0x40; i++) {
        if (sndState->voice[i].type == 0xFF) {
            continue;
        }
        if (sndState->voice[i].type == 3) {
            continue;
        }
        if (sndState->voice[i].type == 4) {
            continue;
        }
        if ((sndState->command & mask) != (sndState->voice[i].startCommand & mask)) {
            continue;
        }
        switch (event) {
        case 0x8000:
            if (sndState->voice[i].playState != 1) {
                break;
            }
            if ((sndState->voice[i].flags & 8) == 8) {
                break;
            }
            if (sndState->voice[i].flags & 1) {
                sndState->voice[i].flags |= 2;
            } else {
                SndReleaseVoice(i);
            }
            break;
        case 0xA001:
        case 0xA004:
        case 0xA005:
        case 0xA010:
        case 0xA011:
        case 0xA034:
        case 0xA040:
            SndUpdateVoiceVolume(i);
            break;
        case 0xA002:
            if (sndState->voice[i].type == 1) {
                SndKillVoice(i);
            }
            break;
        case 0xA007:
            SndUpdateVoicePitch(i);
            break;
        case 0xA01C:
            if (sndState->voice[i].type == 1) {
                SndUpdateVoiceVolume(i);
            }
            break;
        case 0xB001:
            SndUpdateVoiceModDepth(i, 1);
            break;
        case 0xB002:
            SndUpdateVoiceModDepth(i, 2);
            break;
        case 0xB007:
            SndUpdateVoiceVolume(i);
            break;
        case 0xB00A:
            if (sndState->voice[i].note->pan & 0x80) {
                SndUpdateVoicePan(i);
            }
            break;
#if VERSION == VERSION_PAL
        case 0xB00B:
            if (sndState->voice[i].note->surroundPan & 0x80) {
                SndUpdateVoiceSurroundPan(i);
            }
            break;
#endif
        case 0xB00D:
            if (sndState->voice[i].note->useSlotSends != 0) {
                SndUpdateVoiceSends(i);
            }
            break;
        case 0xB040:
            sndState->voice[i].flags &= 0xFE;
            if (sndState->slot[sndState->voice[i].slot].sustain != 0) {
                sndState->voice[i].flags |= 1;
            } else if (sndState->voice[i].flags & 2) {
                SndReleaseVoice(i);
            }
            break;
        case 0xB078:
            if ((sndState->voice[i].startCommand & 0xF000000) != (sndState->command & 0xF000000)) {
                break;
            }
            SndKillVoice(i);
            break;
        case 0xE000:
            SndUpdateVoicePitch(i);
            break;
        }
    }
}

s32 SndAllocVoice(u8 priority) {
    s32 result_index;
    u8 i;
    void *result;

    result_index = -1;
    result = AXAcquireVoice(priority & 0xFF, (void (*)(void *))SndVoiceDropCallback, sndState->voiceSerial);
    if (result != 0) {
        for (i = 0; i < 0x40; i++) {
            if (sndState->voice[i].type == 0xFF) {
                result_index = i;
                sndState->voice[i].obj = result;
                sndState->voice[i].serial = sndState->voiceSerial;
                break;
            }
        }
    }
    sndState->voiceSerial++;
    if (result != 0 && result_index == -1) {
        AXFreeVoice(result);
    }
    return result_index;
}

s32 SndVoiceDropCallback(AXVPB *object) {
    u8 i;

    i = 0;
    while (i < 0x40) {
        if (sndState->voice[i].serial == object->userContext && sndState->voice[i].type != 0xFF) {
            if (sndState->voice[i].type == 3) {
                SndDetachTrackVoice(i);
            } else {
                AXARTRemoveSound(sndState->voice[i].sound);
            }
            sndState->voice[i].obj = 0;
            sndState->voice[i].type = 0xFF;
            sndState->voice[i].startCommand = 0;
            sndState->voice[i].playState = 0;
            if (sndState->voice[i].link0 != 0xFF || sndState->voice[i].link1 != 0xFF) {
                if (sndState->voice[i].link0 == i) {
                    sndState->voice[sndState->voice[i].link1].link0 = 0xFF;
                    sndState->voice[sndState->voice[i].link1].link1 = 0xFF;
                } else if (sndState->voice[i].link1 == i) {
                    sndState->voice[sndState->voice[i].link0].link0 = 0xFF;
                    sndState->voice[sndState->voice[i].link0].link1 = 0xFF;
                }
            }
            sndState->voice[i].link0 = 0xFF;
            sndState->voice[i].link1 = 0xFF;
            break;
        }
        i++;
    }
    return 0;
}

void SndUpdateTargetVoices(u16 event) {
    u32 mask;

    mask = ((sndState->command >> 4) & 1) ? 0 : 15;
    SndUpdateMatchingVoices(event, mask);
}

/* sasnd_voice.c declares this with a u16 parameter (its callers' u16 extension is retail's); the
 * definition takes u32 and narrows into `command`, which reproduces the entry clrlwi. */
void SndExecPartEvent(u32 cmd) {
    u16 event;
    u8 program_number;
    u8 slot;
    u32 slotOffset;
    u32 part;
    u16 value;
    u32 i;
    u32 bankIndex;
    u32 message;
    u16 *layerOffset; /* REVIEW NOTE: inferred local; with the expression as the argument the first call swaps two instructions */

    event = cmd;
    message = sndState->command;
    bankIndex = message & 0xF;
    part = (message >> 24) & 0xF;
    value = (message >> 8) & 0x7F;
    program_number = (message >> 16) & 0x7F;
    for (i = 0; i < 4; i++) {
        slot = sndState->slotMap[bankIndex][part][i];
        if ((s32)slot == 0xFF) {
            continue;
        }
        sndState->curBank = bankIndex;
        switch (event) {
        case 0x9000: {
            slotOffset = ((u8)slot) * sizeof(SndSlot);
            if ((((SndState *)((u8 *)sndState + slotOffset))->slot[0].flags & 0x80) && ((SndState *)((u8 *)sndState + slotOffset))->slot[0].program != NULL) {
                layerOffset = &((u16 *)((SndState *)((u8 *)sndState + slotOffset))->slot[0].program)[4];
                SndStartLayerVoice(layerOffset, slot);
                layerOffset = &((u16 *)((SndState *)((u8 *)sndState + slotOffset))->slot[0].program)[5];
                SndStartLayerVoice(layerOffset, slot);
                layerOffset = &((u16 *)((SndState *)((u8 *)sndState + slotOffset))->slot[0].program)[6];
                SndStartLayerVoice(layerOffset, slot);
                layerOffset = &((u16 *)((SndState *)((u8 *)sndState + slotOffset))->slot[0].program)[7];
                SndStartLayerVoice(layerOffset, slot);
            }
            break;
        }
        case 0xB000:
            sndState->slot[slot].partAndProgram[1] = value;
            SndSetSlotProgram(bankIndex, slot);
            break;
        case 0xB001:
            sndState->slot[slot].modulation = value;
            break;
        case 0xB002:
            sndState->slot[slot].unreadController2 = value;
            break;
        case 0xB007:
            sndState->slot[slot].volume = value;
            break;
        case 0xB00A:
            sndState->slot[slot].pan = value;
            break;
#if VERSION == VERSION_PAL
        case 0xB00B:
            sndState->slot[slot].surroundPan = value;
            break;
#endif
        case 0xB00D:
            sndState->slot[slot].auxA = value;
            break;
        case 0xB00E:
            sndState->slot[slot].auxB = value;
            break;
        case 0xB040:
            if (value >= 0x40) {
                sndState->slot[slot].sustain = value;
            } else {
                sndState->slot[slot].sustain = 0;
            }
            break;
        case 0xC000:
            sndState->slot[slot].partAndProgram[2] = program_number;
            break;
        case 0xE000:
            sndState->slot[slot].pitchBend = value;
            break;
        }
    }
}

void SndSetBankParam(u16 id, u16 sel) {
    u32 k;

    if (sndState->command & 0x10) {
        u8 i = 0;

        while (i < 0x10) {
            k = i;

            if (sndState->bankState[k].loadedId != 0xFFFFFFFF) {
                switch (sel) {
                case 0xA004: {
                    u8 v = (sndState->command >> 8) & 0x7F;

                    if (id == 4) {
                        sndState->mix[k].selectedVolume = v;
                    } else if (id == 0xA005) {
                        sndState->mix[k].selectedVolumeBias = v;
                    } else if (id == 0xA010) {
                        sndState->mix[k].defaultVolume = v;
                    } else if (id == 0xA011) {
                        sndState->mix[k].defaultVolumeBias = v;
                    }
                    break;
                }
                case 0xA034:
                    if (id == 0xA034) {
                        sndState->unflaggedSlotLevel[k] = sndState->pendingUnflaggedSlotLevel[k];
                    } else if (id == 0xA040) {
                        sndState->flaggedSlotLevel[k] = sndState->pendingFlaggedSlotLevel[k];
                    }
                    break;
                }
            }
            i++;
        }
    } else {
        u8 n = sndState->command & 0xF;

        switch (sel) {
        case 0xA004: {
            u8 v = (sndState->command >> 8) & 0x7F;

            if (id == 4) {
                sndState->mix[n].selectedVolume = v;
            } else if (id == 0xA005) {
                sndState->mix[n].selectedVolumeBias = v;
            } else if (id == 0xA010) {
                sndState->mix[n].defaultVolume = v;
            } else if (id == 0xA011) {
                sndState->mix[n].defaultVolumeBias = v;
            }
            break;
        }
        case 0xA034:
            if (id == 0xA034) {
                sndState->unflaggedSlotLevel[n] = sndState->pendingUnflaggedSlotLevel[n];
            } else if (id == 0xA040) {
                sndState->flaggedSlotLevel[n] = sndState->pendingFlaggedSlotLevel[n];
            }
            break;
        }
    }
}

void SndUpdateTargetSlots(u16 event) {
    u32 command = sndState->command;

    if (command & 0x10) {
        u8 i = 0;

        while (i < 0x10) {
            if (sndState->bankState[i].loadedId != 0xFFFFFFFF) {
                SndUpdateBankSlots(event, i);
            }
            i++;
        }
    } else {
        SndUpdateBankSlots(event, command & 0xF);
    }
}

void SndUpdateAllSlots(u16 event) {
    u8 i;

    for (i = 0; i < 0x10; i++) {
        if (sndState->bankState[i].loadedId != 0xFFFFFFFF) {
            SndUpdateBankSlots(event, i);
        }
    }
}

/* Key-on reset of one slot for SndUpdateBankSlots: restarts its envelope and reloads the split's settings. */
static void SndSlotRestore(u8 k) {
    SndListRecord *record;

    if ((s8)sndState->slot[k].flags & 1) {
        return;
    }
    sndState->slot[k].pitchBend = 0x40;
    sndState->slot[k].sustain = 0;
    sndState->slot[k].modulation = 0;
    sndState->slot[k].unreadController2 = 0;
    sndState->slot[k].clearedByte = 0;
    record = sndState->slot[k].listRecord;
    sndState->slot[k].pan = record->pan;
    sndState->slot[k].coarse = record->coarse;
    sndState->slot[k].fine = record->fine;
}

void SndUpdateBankSlots(u16 event, u8 bankIndex) {
    u8 i;
    u8 j;
    s8 delta;

    delta = ((s8)((sndState->command >> 8) & 0x7F) - 0x40);
    for (i = 0; i < 0x10; i++) {
        for (j = 0; j < 4; j++) {
            if (sndState->slotMap[bankIndex][i][j] == 0xFF) {
                continue;
            }
            switch (event) {
            case 1:
            case 0x11:
                SndSlotRestore(sndState->slotMap[bankIndex][i][j]);
                break;
            case 0xA004:
                sndState->slot[sndState->slotMap[bankIndex][i][j]].mixVolume =
                    SndMixVolume(sndState->slotMap[bankIndex][i][j], bankIndex);
                break;
            case 0xA007:
                if (!((s8)sndState->slot[sndState->slotMap[bankIndex][i][j]].flags & 1)) {
                    sndState->slot[sndState->slotMap[bankIndex][i][j]].coarse =
                        sndState->slot[sndState->slotMap[bankIndex][i][j]].baseCoarse + delta;
                }
                break;
            }
        }
    }
}

s32 SndCalcPitchBend(u8 index, s8 positive, s8 negative) {
    s32 value;
    s32 factor;

    value = sndState->slot[index].pitchBend - 0x40;
    if (value > 0) {
        value++;
        factor = positive << 8;
    } else if (value < 0) {
        factor = negative << 8;
    }
    return (value * factor) >> 6;
}
