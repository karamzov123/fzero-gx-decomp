#include "sasnd/sasnd_modes.h"
#include "dol/mix.h"
#include "msl/math_functions.h"
#include "sasnd/sasnd.h"
#include "dolphin/os/OSInterrupt.h"
#include "dolphin/ax.h"


s32 SndCalcNoteLevel(SndNote *note, u8 bankIndex);

#define stop_voice(i) \
    AXSetVoiceState(sndState->voice[i].obj, 0); \
    MIXReleaseChannel(sndState->voice[i].obj); \
    AXFreeVoice(sndState->voice[i].obj); \
    sndState->voice[i].obj = 0; \
    AXARTRemoveSound(&sndState->voice[i].sound); \
    if (sndState->voice[i].type != SND_VOICE_FREE) { \
        sndState->voice[i].type = SND_VOICE_FREE; \
        sndState->voice[i].startCommand = 0; \
        sndState->voice[i].playState = SND_PLAY_STOPPED; \
        sndState->voice[i].clearedWord = 0; \
    }

void SndKillMixVoices(u32 kind, u32 target);

void SndInitMix(void) {
    u32 i;

    sndState->volume = 0x7F;
    sndState->unreadOne = 1;
    for (i = 0; i < 16; i++) {
        sndState->mix[i].volume = 0x7F;
        sndState->mix[i].pan = 0x40;
    }
    for (i = 0; i < 64; i++) {
        sndState->voice[i].clearedWord = 0;
        sndState->voice[i].bank = 0xFF;
    }
}

s32 SndCalcNoteLevel(SndNote *note, u8 bankIndex) {
    SndBank *bank;
    u8 *p;
    u8 count;
    u8 i;
    u8 v;
    f32 level;
    s32 result;

    bank = sndState->bankState[sndState->curBank].bank;
    count = note->volume;
    p = (u8 *)(bank->levelOffset + (uintptr_t)bank + note->levelCurve * 0x80 + 4);
    for (i = 0; i < count; i++) {
        p++;
    }
    v = *p;
    if (v != 0) {
        level = 20.0 * log10(v / 255.0f);
    } else {
        level = -960.0f;
    }
    if (sndState->volume != 0) {
        level += (f32)(20.0 * log10(sndState->volume / 127.0f));
    } else {
        level = -960.0f;
    }
    if (sndState->mix[bankIndex].volume != 0) {
        level += (f32)(20.0 * log10(sndState->mix[bankIndex].volume / 127.0f));
    } else {
        level = -960.0f;
    }
    result = sndState->bankLevel[bankIndex];
    if (sndState->masterVolume != 0) {
        level += (f32)(20.0 * log10(sndState->masterVolume / 127.0f));
    } else {
        level = -960.0f;
    }
    result += sndState->masterLevel;
    result += (s16)(10.0f * level);
    if (result < -960) {
        result = -960;
    }
    return result;
}

static inline void update_mix_levels(s32 all, s32 bankIndex) {
    u32 i;
    s32 r;

    for (i = 0; i < 64; i++) {
        if (sndState->voice[i].type == SND_VOICE_UNUSED_KIND) {
            if (all == 0x10 || bankIndex == sndState->voice[i].bank) {
                r = SndCalcNoteLevel(sndState->voice[i].note, sndState->voice[i].bank);
                sndState->voice[i].volArt.attenuation = (r - (sndState->voice[i].volModArt.attenuation >> 16)) << 16;
                sndState->voice[i].vol = r;
            }
        }
    }
}

s32 SndExecMixCommand(u32 target, s32 kind, s16 value) {
    s32 intr;
    s32 all;
    u16 t;
    u8 i;

    intr = OSDisableInterrupts();
    switch (kind) {
    case 0xA0120000:
        all = target & 0x10;
        t = target;
        if (all == 0x10) {
            for (i = 0; i < 16; i++) {
                sndState->mix[i].volume = value & 0x7F;
            }
        } else {
            sndState->mix[t & 0xF].volume = value & 0x7F;
        }
        update_mix_levels(all, t & 0xF);
        break;
    case 0xA0000500:
    case 0xA0001500:
        SndKillMixVoices(kind, target);
        break;
    case 0xA0220000:
        all = target & 0x10;
        t = target;
        if (all == 0x10) {
            for (i = 0; i < 16; i++) {
                sndState->bankLevel[i] = value;
            }
        } else {
            sndState->bankLevel[t & 0xF] = value;
        }
        update_mix_levels(all, t & 0xF);
        break;
    default:
        OSRestoreInterrupts(intr);
        return -1;
    }
    OSRestoreInterrupts(intr);
    return 0;
}

void SndKillMixVoices(u32 kind, u32 target) {
    u8 i;

    for (i = 0; i < 64; i++) {
        if (kind + 0x60000000 == 0x500) {
            if (sndState->voice[i].type == SND_VOICE_UNUSED_KIND) {
                stop_voice(i)
            }
        } else if (kind + 0x60000000 == 0x1500) {
            if (sndState->voice[i].type == SND_VOICE_UNUSED_KIND) {
                if (sndState->voice[i].bank == (s32)(target & 0xF)) {
                    stop_voice(i)
                }
            }
        }
    }
}
