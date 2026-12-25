/* Built with -inline auto,deferred like the other sasnd files: retail inlines the four Get
 * helpers at some sites and calls them at others. */
#include "dol/snd_message.h"
#include "sasnd/sasnd_modes.h"
#include "dol/sasnd.h"
#include "msl/float_limits.h"
#include "sasnd/sasnd.h"
#include "ppc_intrinsics.h"
#include "dolphin/ax.h"

SndTrack sndTracks[16];

extern f64 log10(f64 x);
extern f64 pow(f64, f64);
void SndPlayTrackRegion(u8 key, SndRegion *region, u8 track, u8 index);
void SndLoadTrackRecord(u32 track, u32 sel);

#define NAN MSL_FLOAT_NAN
#define INFINITY MSL_FLOAT_HUGE
static inline double sqrt(double x) {
    if (x > 0.0) {
        double guess = PPC_FRSQRTE(x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        guess = .5 * guess * (3.0 - guess * guess * x);
        return x * guess;
    } else if (x == 0) {
        return 0;
    } else if (x) {
        return NAN;
    }
    return INFINITY;
}

typedef struct SndPitchZone {
    u8 key;
    u8 pad_1;
    u16 val;
    s16 slope;
} SndPitchZone;

static const s16 snd_track_fader_table[16] = {
    -900, -420, -390, -360, -330, -300, -270, -240, -210, -180, -150, -120, -90, -60, -30, 0
};
static const u8 snd_track_pan_table[128] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01, 0x01, 0x01,
    0x01, 0x02, 0x02, 0x02, 0x02, 0x03, 0x03, 0x04, 0x04, 0x05, 0x05, 0x06, 0x07, 0x07, 0x08, 0x09,
    0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x13, 0x14, 0x15, 0x17, 0x18, 0x1A, 0x1C, 0x1D,
    0x1F, 0x21, 0x23, 0x25, 0x27, 0x29, 0x2B, 0x2E, 0x30, 0x32, 0x34, 0x36, 0x38, 0x3A, 0x3C, 0x3E,
    0x40, 0x42, 0x44, 0x46, 0x48, 0x4A, 0x4C, 0x4E, 0x50, 0x52, 0x54, 0x57, 0x59, 0x5B, 0x5D, 0x5E,
    0x60, 0x62, 0x64, 0x65, 0x67, 0x68, 0x6A, 0x6B, 0x6C, 0x6E, 0x6F, 0x70, 0x71, 0x72, 0x73, 0x74,
    0x75, 0x76, 0x77, 0x77, 0x78, 0x79, 0x79, 0x7A, 0x7B, 0x7B, 0x7C, 0x7C, 0x7C, 0x7D, 0x7D, 0x7D,
    0x7E, 0x7E, 0x7E, 0x7E, 0x7E, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F
};

#ifdef __MWERKS__
extern void MIXInitChannel(void *, u32, s32, s32, s32, s16, s16, s32);
#else
extern void MIXInitChannel(void *, u32, int, int, int, int, int, int);
#endif
extern void MIXSetInput(void *, s32);
#ifdef __MWERKS__
extern void MIXSetPan(void *, s16);
extern void MIXSetSPan(void *, s16);
#else
extern void MIXSetPan(void *, s32);
extern void MIXSetSPan(void *, u32);
#endif
extern void MIXSetAuxA(void *, s32);
extern void MIXSetAuxB(void *, s32);


/* The library reports a request it cannot serve to the game; 1.30 dropped the reports. */
static inline void ReportError(s32 error) {
#if VERSION != VERSION_PAL
    void (*callback)(s32, u32) = sndState->errorCallback;

    if (callback) {
        callback(error, sndState->command);
    }
#endif
}

/* Releases the voices held by one step of a track. */
static inline void ReleaseTrackRegion(u8 track, u8 step) {
    if (sndTracks[track].voices[step][SND_REGION_STATE] == 1) {
        if (sndTracks[track].voices[step][SND_REGION_VOICE] != 0xff) {
            SndReleaseVoice(sndTracks[track].voices[step][SND_REGION_VOICE]);
        }
        if (sndTracks[track].voices[step][SND_REGION_VOICE2] != 0xff) {
            SndReleaseVoice(sndTracks[track].voices[step][SND_REGION_VOICE2]);
        }
        sndTracks[track].voices[step][SND_REGION_STATE] = 0;
    }
}

/* Plays a key on every step of a track whose key range holds it and stops the others; key 0
 * stops the track. */
static inline void PlayTrack(u32 track, u32 key) {
    u8 step;
    u8 *data;
    SndRegion *region;

    if (sndTracks[track].active) {
        data = (u8 *)sndTracks[track].regions;
        for (step = 0; step <= sndTracks[track].lastRegion; step++) {
            region = (SndRegion *)data;
            if (region->lo <= key && region->hi >= key && key != 0) {
                SndPlayTrackRegion(key, region, track, step);
            } else {
                ReleaseTrackRegion(track, step);
            }
            data += region->size;
        }
        sndTracks[track].key = key;
    } else {
        ReportError(-5);
    }
}

#define LEVEL(dst, v)                                                    \
    if ((v) != 0) {                                                      \
        dst = (10.0 * (20.0 * log10(v / 127.0f)));     \
    } else {                                                             \
        dst = -904;                                                      \
    }

/* 1.30 works out zone values in single precision. */
#if VERSION == VERSION_PAL
typedef f32 ZoneFloat;
#define ZONE_FLOAT(x) x##f
#else
typedef f64 ZoneFloat;
#define ZONE_FLOAT(x) x
#endif

/* 1.30 lets a region choose its voice's resampling filter. */
#if VERSION == VERSION_PAL
#define SRC_TYPE(region) ((region)->srcType)
#else
#define SRC_TYPE(region) 1
#endif

static inline SndWave *GetBankWave(u8 track, u16 sample) {
    SndBank *bank = sndState->bankState[sndTracks[track].bank].bank;
    SndWave *w = (SndWave *)(bank->waveOffset + (uintptr_t)bank + 4);
    u32 i;

    for (i = 0; i < sample - 0x100; i++) {
        w++;
    }
    return w;
}

static inline s16 GetPan(s16 v, s16 offset) {
#if VERSION == VERSION_PAL
    v += (offset - 64) << 1;
#else
    v += offset - 64;
#endif

    if (v < 0) {
        v = 0;
    } else if (v > 127) {
        v = 127;
    }
    v = snd_track_pan_table[v];
    return v;
}


static f64 GetRatioFrac(ZoneFloat ratio, u16 whole);
static ZoneFloat GetPitchRatio(SndRegion *region, u8 key, u8 track);
static ZoneFloat GetZonePitch(SndRegion *region, u8 key);
s16 SndCalcTrackVolume(SndRegion *info, u8 key, u8 track, f32 *out_db, s16 *out_level);
void SndCalcTrackSends(SndRegion *info, u8 track, u8 key, s32 *out0, s32 *out1, s32 *out2);
static s16 GetZoneValue(SndRegion *region, s32 k, u8 key);

void SndInitTracks(void) {
    u8 i;
    u8 j;

    for (i = 0; i < 16; i++) {
        sndTracks[i].bank = 0xff;
        sndTracks[i].active = 0;
        sndTracks[i].volume = 0x7f;
        sndTracks[i].pan = 0x40;
        sndTracks[i].surroundPan = 0x40;
        sndTracks[i].auxA = 0x40;
        sndTracks[i].auxB = 0x40;
        sndTracks[i].coarse = 0x40;
        sndTracks[i].fine = 0x40;
        sndTracks[i].key = 0;
        sndTracks[i].lastRegion = 0;
        sndTracks[i].unreadRecordByte = 0;
        sndTracks[i].fader = 0;
        sndTracks[i].prio = 0;
        sndTracks[i].regions = 0;
        for (j = 0; j < 16; j++) {
            sndTracks[i].voices[j][SND_REGION_STATE] = 0;
            sndTracks[i].voices[j][SND_REGION_FLAGS] = 0;
            sndTracks[i].voices[j][SND_REGION_VOICE] = 0xff;
            sndTracks[i].voices[j][SND_REGION_VOICE2] = 0xff;
        }
    }
}

s32 SndSendTrackCommand(s32 track, s32 command, s32 setting) {
    u32 trackBits = (track & 0xF) << 16;
    u32 p = trackBits + command;
    s32 r;

    switch (command) {
    case SND_TRACK_PROGRAM:
        r = SndSendCommand((u32)((trackBits - 0x5A900000) + (setting & 0x7F00)));
        if (r != 0)
            return r;
        p = (trackBits - 0x5B000000) + ((setting & 0x7F) << 8);
        break;
    case SND_TRACK_VOLUME:
        p += (setting & 0x7F) << 8;
        break;
    case SND_TRACK_PAN:
    case SND_TRACK_SURROUND_PAN:
    case SND_TRACK_AUX_A:
    case SND_TRACK_AUX_B:
    case SND_TRACK_COARSE_PITCH:
    case SND_TRACK_FINE_PITCH:
        p += ((setting + 0x40) & 0x7F) << 8;
        break;
    case SND_TRACK_PLAY:
        p += ((setting & 0x7F) << 8) + ((setting << 13) & 0x100000);
        break;
    case SND_TRACK_LEVEL: {
        sndState->trackLevelPending[track & 0xF] = setting;
        break;
    }
    default:
        return -2;
    }
    return SndSendCommand(p);
}

static inline void refresh(u32 track) {
    if (sndTracks[track].active != 0 && sndTracks[track].key != 0) {
        PlayTrack(track, sndTracks[track].key);
    }
}

void SndExecTrackCommand(void) {
    u32 track = (sndState->command >> 16) & 0xF;
    u32 value = (sndState->command >> 8) & 0x7F;

    switch (sndState->command & 0xFF700000) {
    case SND_TRACK_PROGRAM:
        SndLoadTrackRecord(track, value);
        break;
    case SND_TRACK_VOLUME:
        sndTracks[track].volume = value;
        refresh(track);
        break;
    case SND_TRACK_PAN:
        sndTracks[track].pan = value;
        refresh(track);
        break;
    case SND_TRACK_SURROUND_PAN:
        sndTracks[track].surroundPan = value;
        refresh(track);
        break;
    case SND_TRACK_AUX_A:
        sndTracks[track].auxA = value;
        refresh(track);
        break;
    case SND_TRACK_AUX_B:
        sndTracks[track].auxB = value;
        refresh(track);
        break;
    case SND_TRACK_BANK:
        sndTracks[track].bankId = value;
        break;
    case SND_TRACK_COARSE_PITCH:
        sndTracks[track].coarse = value;
        refresh(track);
        break;
    case SND_TRACK_FINE_PITCH:
        sndTracks[track].fine = value;
        refresh(track);
        break;
    case 0xA6100000:
        value += 0x80;
    case SND_TRACK_PLAY:
        PlayTrack(track, value);
        break;
    case SND_TRACK_LEVEL:
        sndState->trackLevel[track] = sndState->trackLevelPending[track];
        refresh(track);
        break;
    }
}

/* Gives a track the track record `sel` of its bank. */
void SndLoadTrackRecord(u32 track, u32 sel) {
    s8 found = -1;
    s8 i;
    s8 k;
    u8 key;
    SndBank *bank;
    u32 *cursor;
    u32 *table;
    u8 *rec;

    for (i = 0; i < 16; i++) {
        if (sndTracks[track].bankId == sndState->bankState[i].id) {
            found = i;
            break;
        }
    }
    if (found != -1) {
        key = sndTracks[track].key;
        if (key != 0) {
            PlayTrack(track, 0);
        }
        sndTracks[track].active = 1;
        bank = sndState->bankState[found].bank;
        table = (u32 *)((u8 *)bank + bank->trackOffset);
        cursor = table;
        for (k = 0; k <= sel; k++) {
            cursor++;
        }
        rec = (u8 *)table + *cursor;
        sndTracks[track].lastRegion = rec[0];
        sndTracks[track].unreadRecordByte = rec[1];
        sndTracks[track].fader = rec[2];
        sndTracks[track].prio = rec[3] + 0x15;
        sndTracks[track].regions = (SndRegion *)(rec + 8);
        sndTracks[track].bank = found;
        if (key != 0) {
            PlayTrack(track, key);
        }
    } else {
        ReportError(-4);
    }
}

void SndReleaseAllTracks(void) {
    SndTrack *entries = sndTracks;
    u8 i;
    u8 j;

    for (i = 0; i < 16; i++) {
        for (j = 0; j < 16; j++) {
            if (entries[i].voices[j][SND_REGION_STATE] == 1) {
                if (entries[i].voices[j][SND_REGION_VOICE] != 0xff) {
                    SndReleaseVoice(entries[i].voices[j][SND_REGION_VOICE]);
                }
                if (entries[i].voices[j][SND_REGION_VOICE2] != 0xff) {
                    SndReleaseVoice(entries[i].voices[j][SND_REGION_VOICE2]);
                }
                entries[i].voices[j][SND_REGION_STATE] = 0;
            }
        }
        entries[i].key = 0;
    }
}

void SndPlayTrackRegion(u8 key, SndRegion *region, u8 track, u8 index) {
    SndWave local_wave;
    AXPBADPCM adpcm;
    AXPBADDR params;
    AXPBSRC src;
    AXPBADDR params2;
    AXPBSRC second_voice_src;
    AXPBADPCMLOOP adpcm_loop;
    f32 db;
    s32 aux_a;
    s32 aux_b;
    s32 mode;
    s16 left;
    s16 right;
    s16 level;
    u16 surroundPan;
    u16 pan;
    SndWave *wave;
    u32 loop_end;
    u32 loop_start;
    u32 cur;
    u8 bps;
    s32 voice = -1;
    s16 vol;
    u32 ok = 1;
    u32 n;
    u8 state;
    u32 i;
    u32 base;
    u32 start;
    s16 fader;
    s16 center;
    ZoneFloat ratio;
    u16 hi;
    u16 lo;
    s32 voice2;
    f32 fratio;
    f32 x;
    s32 j;
    s32 k;

    if (region->sample >= 0x100) {
        wave = GetBankWave(track, region->sample);
    } else {
        n = region->sample;
        local_wave.rate = 44100;
        local_wave.stereo = 0;
        local_wave.format = 4;
        local_wave.loop_start = 0;
        if (n <= 42) {
            local_wave.offset2 = 200;
            local_wave.loop_end = VERSION_SELECT(99, 100, 99);
            local_wave.offset = (n - 1) * 200;
        } else if (n <= 84) {
            local_wave.offset2 = 400;
            local_wave.loop_end = VERSION_SELECT(199, 200, 199);
            local_wave.offset = (n - 43) * 200;
        } else {
            local_wave.offset2 = 100;
            local_wave.loop_end = VERSION_SELECT(49, 50, 49);
            local_wave.offset = (n - 85) * 100;
        }
        wave = &local_wave;
    }

    state = sndTracks[track].voices[index][SND_REGION_STATE];
    if (state == 0 || (region->flags & 2) == 2) {
        if (!(region->flags & 2) || !(region->flags & 1) || state != 1) {
            voice = SndAllocVoice(sndTracks[track].prio);
        }
        if (voice < 0) {
            return;
        }
        vol = SndCalcTrackVolume(region, key, track, &db, &level);
        if (wave->stereo == 1) {
            pan = 4;
            SndCalcStereoVolumes(GetPan(GetZoneValue(region, 1, key), sndTracks[track].pan), db, level, &left, &right);
            vol = left;
        } else {
            pan = GetPan(GetZoneValue(region, 1, key), sndTracks[track].pan);
        }
        if (sndState->stereo == 0) {
            if (wave->stereo == 1) {
                pan = 0x40;
                vol = 0.75f * (left + right) + vol;
            } else {
                x = (127 - (s16)pan) / 127;
                left = -20.0 * log10(sqrt(x));
                x = (s16)pan / 127;
                right = 20.0 * log10(sqrt(x));
                pan = 0x40;
                vol = 0.75f * (left + right) + vol;
            }
        }
        fader = snd_track_fader_table[region->fader];
        SndCalcTrackSends(region, track, key, &mode, &aux_a, &aux_b);
        surroundPan = GetPan(GetZoneValue(region, 2, key), sndTracks[track].surroundPan);

        sndTracks[track].voices[index][SND_REGION_VOICE] = voice;
        sndTracks[track].voices[index][SND_REGION_FLAGS] = region->flags;
        sndState->voice[voice].startCommand = 0;
        sndState->voice[voice].type = SND_VOICE_TRACK;
        sndState->voice[voice].flags = 0;
        sndState->voice[voice].exclusiveGroup = 0;
        sndState->voice[voice].prio = 30;
        sndState->voice[voice].exclusiveMode = 0;
#if VERSION == VERSION_PAL
        if (region->release != 0) {
            sndState->voice[voice].releaseCountOrStage = region->release;
        } else {
            sndState->voice[voice].releaseCountOrStage = 1;
        }
#else
        sndState->voice[voice].releaseCountOrStage = region->release;
#endif
        sndState->voice[voice].step = 0;
        sndState->voice[voice].track = track;
        sndState->voice[voice].index = index;
        MIXInitChannel(sndState->voice[voice].obj, mode, vol, aux_a, aux_b, pan, surroundPan, fader);

        if ((wave->format & 3) == 0) {
            params.format = 10;
            bps = 2;
            adpcm.gain = 0x800;
            for (j = 0; j < 8; j++) {
                for (k = 0; k < 2; k++) {
                    adpcm.a[j][k] = 0;
                }
            }
            adpcm.pred_scale = 0;
            adpcm.yn1 = 0;
            adpcm.yn2 = 0;
        } else if ((wave->format & 3) == 1) {
            params.format = 25;
            bps = 1;
            adpcm.gain = 0x100;
            for (j = 0; j < 8; j++) {
                for (k = 0; k < 2; k++) {
                    adpcm.a[j][k] = 0;
                }
            }
            adpcm.pred_scale = 0;
            adpcm.yn1 = 0;
            adpcm.yn2 = 0;
        } else {
            params.format = 0;
            bps = 4;
            adpcm.gain = wave->gain;
            for (j = 0; j < 8; j++) {
                for (k = 0; k < 2; k++) {
                    adpcm.a[j][k] = wave->coef[j * 2 + k];
                }
            }
            adpcm.pred_scale = wave->ps;
            adpcm.yn1 = wave->yn1;
            adpcm.yn2 = wave->yn2;
        }

        if (region->sample >= 0x100) {
            base = wave->offset + sndState->bankState[sndTracks[track].bank].base;
        } else {
            base = sndState->builtinWaveAddr + wave->offset;
        }
        if (bps != 4) {
            start = base / bps;
            cur = start;
        } else {
            start = base * 2;
            cur = start + 2;
        }
        if (wave->format & 4) {
            params.loopFlag = 1;
            if (bps != 4) {
                loop_start = start + wave->loop_start;
                loop_end = LOOP_END(start, wave);
                adpcm_loop.loop_pred_scale = 0;
                adpcm_loop.loop_yn1 = 0;
                adpcm_loop.loop_yn2 = 0;
            } else {
                loop_start = start + wave->loop_start;
                loop_end = start + wave->loop_end;
                adpcm_loop.loop_pred_scale = wave->loop_ps;
                adpcm_loop.loop_yn1 = wave->loop_yn1;
                adpcm_loop.loop_yn2 = wave->loop_yn2;
            }
            AXSetVoiceAdpcmLoop(sndState->voice[voice].obj, &adpcm_loop);
        } else {
            params.loopFlag = 0;
            if (bps != 4) {
                loop_start = sndState->silenceAddr / bps;
                loop_end = LOOP_END(start, wave);
            } else {
                loop_start = sndState->silenceAddr * 2 + 2;
                loop_end = start + wave->loop_end;
            }
        }
        params.loopAddressHi = loop_start >> 16;
        params.loopAddressLo = loop_start;
        params.endAddressHi = loop_end >> 16;
        params.endAddressLo = loop_end;
        params.currentAddressHi = cur >> 16;
        params.currentAddressLo = cur;

        ratio = GetPitchRatio(region, key, track);
        hi = PPC_FABS(ratio);
        lo = GetRatioFrac(ratio, hi);
        if (hi >= 4 && lo != 0) {
            hi = 4;
            lo = 0;
        }
        src.ratioHi = hi;
        src.ratioLo = lo;
        src.currentAddressFrac = 0;
        src.last_samples[0] = 0;
        src.last_samples[1] = 0;
        src.last_samples[2] = 0;
        src.last_samples[3] = 0;
        AXSetVoiceSrc(sndState->voice[voice].obj, &src);
        AXSetVoiceAddr(sndState->voice[voice].obj, &params);
        AXSetVoiceAdpcm(sndState->voice[voice].obj, &adpcm);
        AXSetVoiceSrcType(sndState->voice[voice].obj, SRC_TYPE(region));

        if (wave->stereo == 1) {
            voice2 = SndAllocVoice(sndTracks[track].prio);
            if (voice2 != -1) {
                sndTracks[track].voices[index][SND_REGION_VOICE2] = voice2;
                sndTracks[track].voices[index][SND_REGION_FLAGS] = region->flags;
                sndState->voice[voice2].startCommand = 0;
                sndState->voice[voice2].type = SND_VOICE_TRACK;
                sndState->voice[voice2].flags = 0;
                sndState->voice[voice2].exclusiveGroup = 0;
                sndState->voice[voice2].prio = 30;
                sndState->voice[voice2].exclusiveMode = 0;
#if VERSION == VERSION_PAL
                sndState->voice[voice2].releaseCountOrStage = sndState->voice[voice].releaseCountOrStage;
#else
                sndState->voice[voice2].releaseCountOrStage = region->release;
#endif
                sndState->voice[voice2].step = 0;
                sndState->voice[voice2].track = track;
                sndState->voice[voice2].index = index;
                if (sndState->stereo != 0) {
                    vol = right;
                    pan = 0x7C;
                }
                MIXInitChannel(sndState->voice[voice2].obj, mode, vol, aux_a, aux_b, pan, surroundPan, fader);
                if ((wave->format & 3) == 0) {
                    params2.format = 10;
                } else if ((wave->format & 3) == 1) {
                    params2.format = 25;
                } else {
                    params2.format = 0;
                }
                start = wave->offset + sndState->bankState[sndTracks[track].bank].base + wave->offset2;
                if (bps != 4) {
                    start /= bps;
                } else {
                    start *= 2;
                }
                if (wave->format & 4) {
                    params2.loopFlag = 1;
                    if (bps != 4) {
                        loop_start = start + wave->loop_start;
                        loop_end = LOOP_END(start, wave);
                    } else {
                        loop_start = start + wave->loop_start;
                        loop_end = LOOP_END(start, wave);
                    }
                    AXSetVoiceAdpcmLoop(sndState->voice[voice2].obj, &adpcm_loop);
                } else {
                    params2.loopFlag = 0;
                    if (bps != 4) {
                        loop_start = sndState->silenceAddr / bps;
                        loop_end = LOOP_END(start, wave);
                    } else {
                        loop_start = sndState->silenceAddr * 2;
                        loop_end = LOOP_END(start, wave);
                    }
                }
                params2.loopAddressHi = loop_start >> 16;
                params2.loopAddressLo = loop_start;
                params2.endAddressHi = loop_end >> 16;
                params2.endAddressLo = loop_end;
                params2.currentAddressHi = start >> 16;
                params2.currentAddressLo = start;
                second_voice_src.ratioHi = hi;
                second_voice_src.ratioLo = lo;
                second_voice_src.currentAddressFrac = 0;
                second_voice_src.last_samples[0] = 0;
                second_voice_src.last_samples[1] = 0;
                second_voice_src.last_samples[2] = 0;
                second_voice_src.last_samples[3] = 0;
                AXSetVoiceAddr(sndState->voice[voice2].obj, &params2);
                AXSetVoiceAdpcm(sndState->voice[voice2].obj, &adpcm);
                AXSetVoiceSrcType(sndState->voice[voice2].obj, SRC_TYPE(region));
                AXSetVoiceSrc(sndState->voice[voice2].obj, &second_voice_src);
                AXSetVoiceState(sndState->voice[voice2].obj, 1);
                sndState->voice[voice2].playState = SND_PLAY_PLAYING;
                sndState->voice[voice].link0 = voice;
                sndState->voice[voice].link1 = voice2;
                sndState->voice[voice2].link0 = voice;
                sndState->voice[voice2].link1 = voice2;
            } else {
                ok = 0;
            }
        }
        if (ok) {
            AXSetVoiceState(sndState->voice[voice].obj, 1);
            sndState->voice[voice].playState = SND_PLAY_PLAYING;
            sndTracks[track].voices[index][SND_REGION_STATE] = 1;
        } else {
            SndKillVoice((u8)voice);
        }
    } else {
        voice = sndTracks[track].voices[index][SND_REGION_VOICE];
        fratio = GetPitchRatio(region, key, track);
        if (fratio > 4.0f) {
            fratio = 4.0f;
        }
        AXSetVoiceSrcRatio(sndState->voice[voice].obj, fratio);
        vol = SndCalcTrackVolume(region, key, track, &db, &level);
        surroundPan = GetPan(GetZoneValue(region, 2, key), sndTracks[track].surroundPan);
        SndCalcTrackSends(region, track, key, &mode, &aux_a, &aux_b);
        MIXSetAuxA(sndState->voice[voice].obj, aux_a);
        MIXSetAuxB(sndState->voice[voice].obj, aux_b);
        if (sndTracks[track].voices[index][SND_REGION_VOICE2] == 0xFF) {
            MIXSetInput(sndState->voice[voice].obj, vol);
            pan = GetPan(GetZoneValue(region, 1, key), sndTracks[track].pan);
            MIXSetPan(sndState->voice[voice].obj, pan);
            MIXSetSPan(sndState->voice[voice].obj, surroundPan);
        } else {
            center = GetPan(GetZoneValue(region, 1, key), sndTracks[track].pan);
            SndCalcStereoVolumes(center, db, level, &left, &right);
#if VERSION == VERSION_PAL
            if (sndState->stereo == 0) {
                if (wave->stereo != 1) {
                    x = (127 - center) / 127;
                    left = -20.0 * log10(sqrt(x));
                    x = center / 127;
                    right = 20.0 * log10(sqrt(x));
                }
            }
#endif
            MIXSetInput(sndState->voice[voice].obj, left);
            MIXSetSPan(sndState->voice[voice].obj, surroundPan);
            voice2 = sndTracks[track].voices[index][SND_REGION_VOICE2];
            AXSetVoiceSrcRatio(sndState->voice[voice2].obj, fratio);
            MIXSetInput(sndState->voice[voice2].obj, right);
            MIXSetSPan(sndState->voice[voice2].obj, surroundPan);
            MIXSetAuxA(sndState->voice[voice2].obj, aux_a);
            MIXSetAuxB(sndState->voice[voice2].obj, aux_b);
        }
    }
}

static f64 GetRatioFrac(ZoneFloat ratio, u16 whole) {
    return (ratio - whole) * pow(2.0, 16.0);
}

static ZoneFloat GetPitchRatio(SndRegion *region, u8 key, u8 track) {
    ZoneFloat cents = GetZonePitch(region, key);

    cents += ZONE_FLOAT(100.0) * (sndTracks[track].coarse - 64) + ZONE_FLOAT(1.5625) * (sndTracks[track].fine - 64);
    if (cents) {
        cents /= ZONE_FLOAT(1200.0);
    }
    return pow(2.0, cents);
}

static ZoneFloat GetZonePitch(SndRegion *region, u8 key) {
    SndZoneList *list = region->zone;
    SndPitchZone *z = (SndPitchZone *)((u8 *)list + list[3].offset);
    u8 i;
    u8 low = region->lo;
    ZoneFloat t;

    for (i = 0; i < list[3].count; z++, i++) {
        if (key <= z->key) {
            break;
        }
        low = z->key + 1;
    }
    t = z->slope * (key - low) / ZONE_FLOAT(256.0);
    return ZONE_FLOAT(3.125) * ((z->val - 0xC00) + t);
}

void SndDetachTrackVoice(u32 voiceIndex) {
    u8 i = sndState->voice[voiceIndex].track;
    u8 j = sndState->voice[voiceIndex].index;

    if (voiceIndex == sndTracks[i].voices[j][SND_REGION_VOICE]) {
        sndTracks[i].voices[j][SND_REGION_VOICE] = 0xff;
        sndTracks[i].voices[j][SND_REGION_STATE] = 0;
        return;
    }
    if (voiceIndex == sndTracks[i].voices[j][SND_REGION_VOICE2]) {
        sndTracks[i].voices[j][SND_REGION_VOICE2] = 0xff;
        sndTracks[i].voices[j][SND_REGION_STATE] = 0;
    }
}

s16 SndCalcTrackVolume(SndRegion *info, u8 key, u8 track, f32 *out_db, s16 *out_level) {
    SndZoneList *table = info->zone;
    SndZone *range;
    SndBank *bank;
    u8 *p;
    u8 i;
    u8 low = info->lo;
    u32 n;
    u8 b;
    f32 db;
    s16 level;

    range = (SndZone *)((u8 *)table + table[0].offset);
    for (i = 0; i < table[0].count; range++, i++) {
        if (key <= range->key) {
            break;
        }
        low = range->key + 1;
    }
    n = (range->slope * (key - low)) >> 8;
    bank = sndState->bankState[sndTracks[track].bank].bank;
    /* the bank's data at 0x84 + bank->levelOffset, spelled as integers: retail adds the offset first (add r4,r3,r4) */
    p = (u8 *)(bank->levelOffset + (uintptr_t)bank + 0x84);
    n += range->val;
    for (i = 0; i < n; i++) {
        p++;
    }
    b = *p;
    if (b != 0) {
        db = 20.0 * log10(b / 255.0f);
    } else {
        db = -960.0f;
    }
    b = sndTracks[track].volume;
    if (b != 0) {
        db += (f32)(20.0 * log10(b / 127.0f));
    } else {
        db = -960.0f;
    }
    b = sndTracks[track].fader;
    if (b != 0) {
        db += (f32)(20.0 * log10(b / 127.0f));
    } else {
        db = -960.0f;
    }
    level = sndState->trackLevel[track];
    b = sndState->masterVolume;
    if (b != 0) {
        db += (f32)(20.0 * log10(b / 127.0f));
    } else {
        db = -960.0f;
    }
    level += sndState->masterLevel;
    *out_db = db;
    *out_level = level;
    level += (s16)(10.0f * db);
    if (level < -960) {
        level = -960;
    }
    return level;
}

void SndCalcTrackSends(SndRegion *info, u8 track, u8 key, s32 *out0, s32 *out1, s32 *out2) {
    SndZoneList *table = info->zone;
    SndZone *range;
    SndZone *range2;
    u8 low = info->lo;
    u8 i;
    s32 level;

    *out0 = info->mode;
    range = (SndZone *)((u8 *)table + table[4].offset);
    for (i = 0; i < table[4].count; range++, i++) {
        if (key <= range->key) {
            break;
        }
        low = range->key + 1;
    }
    level = (range->slope * (key - low)) >> 8;
    level += ((sndTracks[track].auxA - 64) << 1) + range->val;
    if (level > 127) {
        level = 127;
    } else if (level < 0) {
        level = 0;
    }
    LEVEL(*out1, level);
    range2 = (SndZone *)((u8 *)table + table[5].offset);
    for (i = 0; i < table[5].count; range2++, i++) {
        if (key <= range2->key) {
            break;
        }
        low = range2->key + 1;
    }
    level = (range2->slope * (key - low)) >> 8;
    level += ((sndTracks[track].auxB - 64) << 1) + range2->val;
    if (level > 127) {
        level = 127;
    } else if (level < 0) {
        level = 0;
    }
    LEVEL(*out2, level);
}

static s16 GetZoneValue(SndRegion *region, s32 k, u8 key) {
    SndZoneList *list = region->zone;
    SndZone *z = (SndZone *)((u8 *)list + list[k].offset);
    u8 i;
    u8 low = region->lo;
    ZoneFloat t;

    for (i = 0; i < list[k].count; z++, i++) {
        if (key <= z->key) {
            break;
        }
        low = z->key + 1;
    }
    t = z->slope * (key - low) / ZONE_FLOAT(256.0);
    return z->val + t;
}

/* Stops the tracks that play a bank. */
void SndStopBankTracks(u32 bank) {
    u32 i;

    for (i = 0; i < 16; i++) {
        if (bank == sndTracks[i].bank) {
            PlayTrack(i, 0);
            sndTracks[i].bank = 0xff;
            sndTracks[i].active = 0;
        }
    }
}
