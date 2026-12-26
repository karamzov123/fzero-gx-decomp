/* Compiler: GC/2.0p2, not a shipped release. Retail's lg code was built by a CodeWarrior 2.0 that no release matches
 * (the shipped 1.3.2, 2.0, 2.5, 2.6 and 2.7 and the 2.0p1 binary patch each leave functions of this file different).
 * GC/2.0p2 is built by doldecomp/mweppc from the CC0 recovered MWCC source and treats small-data globals and float
 * literals like memory behind a pointer, which is the behaviour this file shows (a literal load is not hoisted out of a
 * loop, a state word is reloaded after a store to it). With it the plain source below gives retail's instructions in
 * all 37 functions. tools/download_tool.py installs it from the pinned mweppc release. */
#include "dolphin/SISteering.h"
#include "dolphin/si.h"
#include "types.h"
#include "dol/lg.h"
#include "dolphin/os/OSTime.h"
#include "dolphin/types.h"
#include "dolphin/hw_regs.h"
#include "sdk_addresses.h"
#include "ppc_intrinsics.h"

/* LGEffect.flags */
#define LG_EFFECT_PLAYING 0x1
#define LG_EFFECT_UPDATED 0x2  /* updated since its start */
#define LG_EFFECT_DIRECTED 0x4  /* has an angle; nothing reads it */
#define LG_EFFECT_CONSTANT 0x10
#define LG_EFFECT_RAMP 0x20
#define LG_EFFECT_PERIODIC 0x40
#define LG_EFFECT_CONDITION 0x80  /* a spring or a damper */

typedef struct LGFlags {
    u8 open : 1;
    u8 disconnected : 1;
    u8 rest : 6;
} LGFlags;

typedef struct LGCalib {
    u8 pad_0[3];
    s8 min_wheel;
    u8 min_accel;
    u8 min_brake;
    s8 min_combined;
    u8 min_left_paddle;
    u8 min_right_paddle;
    u8 pad_9[4];
    s8 max_wheel;
    u8 max_accel;
    u8 max_brake;
    s8 max_combined;
    u8 max_left_paddle;
    u8 max_right_paddle;
    u8 pad_13[4];
    s8 dead_wheel;
    u8 dead_accel;
    u8 dead_brake;
    u8 pad_1A;
    u8 dead_left_paddle;
    u8 dead_right_paddle;
    u8 pad_1D;
    SISteeringReport last_raw;
    s32 pedal_wait;
} LGCalib;

typedef struct LGFFData LGFFData;

/* A playing effect as LGEffectSetParams fills it; LGEffect names the same bytes for the update. */
typedef struct LGEffectParams {
    LGForceEffect effect;
    LGFFData *owner;
    u32 flags;
    u32 elapsed;
    u32 delay_left;
    s32 force;
    s32 lo;
    s32 hi;
} LGEffectParams;

struct LGCondParam {
    u8 pad_0[0x2];
    u8 negative_saturation;
    u8 positive_saturation;
    s16 negative_coefficient;
    s16 positive_coefficient;
};

struct LGEnvelope {
    u32 attack_time;
    u32 fade_time;
    u8 attack_level;
    u8 fade_level;
};

typedef struct LGEffect {
    u8 type;
    u8 pad_1[3];
    u32 duration;
    u32 start_delay;
    union {
        struct {
            union {
                s16 force_level;
                u8 level; /* the periodic effects (type 2 to 6) keep an 8-bit level here */
            };
            u16 angle;
            u16 period_or_ramp_angle;
            u16 phase;
        };
        struct LGCondParam cond;
    };
    s16 offset;
    struct LGEnvelope envelope;
    LGFFData *owner;
    u32 flags;
    u32 elapsed;
    u32 delay_left;
    s32 force;
    u32 phase_or_lo;
    u32 hi;
} LGEffect;

typedef struct LGDevice LGDevice;

struct LGFFData {
    struct LGFFData *self;
    u32 last_time;
    s32 wheel;
    s32 position;
    s32 filter_coefs[10];
    s32 filter_history[10];
    s32 filter_pos;
    s32 velocity;
    s32 delta_history[16];
    s32 time_history[16];
    s32 history_pos;
    s32 output_force;
    LGDevice *device;
    LGEffect *items[64];
    LGEffect effects[64];
    s32 gain;
};

struct LGDevice {
    s32 index;
    LGFlags flags;
    u8 pad_5[3];
    LGHandle value;
    SISteeringReport raw;
    LGCalib calib;
    LGStatus status;
    u8 pad_4E[2];
    LGFFData ff_data;
};

LGDevice lg_devices[4];
s32 lg_wave_tables_initialized;
u32 lg_effect_id_serial;
u32 lg_next_effect_slot;
u32 lg_force_table_initialized;
s32 lg_initialized;
u8 lg_force_response_table[132];
s16 lg_sine_table[64];
s16 lg_ramp_table[64];
f32 lg_velocity_filter_coefs[10] __attribute__((aligned(8))) = {
    0.099546924f, 0.0998378f, 0.10006451f, 0.10022669f, 0.10032411f,
    0.10032411f, 0.10022669f, 0.10006451f, 0.0998378f, 0.099546924f,
};
s32 lg_velocity_filter_fixed[11];

#ifdef __MWERKS__
extern f64 pow(f32, f32);
#else
extern f64 pow(f64, f64);
#endif
extern f64 sin(f64);
void LGFFInit(LGFFData *ff);
void LGFFInitForceTable(void);
s32 LGFFDownloadEffect(LGFFData *ff, u32 *out, const LGForceEffect *params);
s32 LGFFUpdateEffect(LGFFData *data, u32 effectId, const LGForceEffect *params);
s32 LGFFDestroyEffect(LGFFData *data, u32 effectId);
s32 LGFFStartEffect(LGFFData *data, u32 effectId);
s32 LGFFStopEffect(LGFFData *data, u32 effectId);
s32 LGFFOpen(LGFFData *data, LGDevice *value);
s32 LGFFDestroyAllEffects(LGFFData *data);
u32 LGFFAllocEffectID(LGFFData *data);
void LGEffectInit(void *effect);
s32 LGEffectSetParams(LGEffectParams *dst, const LGForceEffect *src);
s32 LGEffectStart(LGEffect *effect);
s32 LGEffectStop(LGEffect *effect);
s32 LGEffectUpdate(LGEffect *effect, u32 step);
s32 LGEffectApplyEnvelope(LGEffect *effect, struct LGEnvelope *envelope, s32 level);
void LGEffectCalcDirectedForce(u32 level, u32 angle, s32 *force);
s32 LGEffectCalcSpring(LGEffect *effect, struct LGCondParam *cond);
s32 LGEffectCalcDamper(LGEffect *effect, struct LGCondParam *cond);
void LGFFInitState(LGFFData *ff, LGFFData *self);
s32 LGFFUpdate(LGFFData *ff);

void LGResetCallback(s32 chan, s32 result) {
    if (result == 0) {
        return;
    }
    lg_devices[chan].status.err = -1;
}

static inline u8 LGScaleAxis(s32 value, u8 *min, u8 *max, u8 dead) {
    s32 lo;
    s32 hi;
    s32 range;
    s32 result;

    lo = *min;
    hi = *max;
    if (value < lo) {
        *min = value;
        lo = value;
    }
    if (value > hi) {
        *max = value;
        hi = value;
    }
    range = hi - lo - dead * 2;
    if (range == 0) {
        range = 1;
    }
    result = (value - (lo + dead)) * 0xFF / range;
    if (result < 0) {
        result = 0;
    }
    if (result > 0xFF) {
        result = 0xFF;
    }
    return result;
}

static inline s8 LGCalcHalfDifference(s32 a, s32 b) {
    s32 result;

    result = (a - b) / 2;
    if (result < -0x80) {
        result = -0x80;
    } else if (result > 0x7F) {
        result = 0x7F;
    }
    return result;
}

void LGUpdatePedals(LGStatus *out, SISteeringReport *in, LGCalib *calib) {
    if ((in->flags ^ calib->last_raw.flags) & 8) {
        calib->pedal_wait = 0x40;
        calib->min_accel = 0x50;
        calib->min_brake = 0x50;
        calib->min_combined = LGCalcHalfDifference(calib->min_accel, calib->min_brake);
        calib->max_accel = 0xB0;
        calib->max_brake = 0xB0;
        calib->max_combined = LGCalcHalfDifference(calib->max_accel, calib->max_brake);
        calib->dead_accel = 10;
        calib->dead_brake = 10;
    }
    if (calib->pedal_wait > 0) {
        calib->pedal_wait--;
        out->brake = 0;
        out->accel = 0;
        out->combined = 0;
        return;
    }
    if (in->flags & LG_SEPARATE_PEDALS) {
        out->accel = LGScaleAxis(in->accel, &calib->min_accel, &calib->max_accel, calib->dead_accel);
        out->brake = LGScaleAxis(in->brake, &calib->min_brake, &calib->max_brake, calib->dead_brake);
        out->combined = LGCalcHalfDifference(out->accel, out->brake);
    } else {
        out->brake = 0;
        out->accel = 0;
        out->combined = 0;
    }
}

void LGUpdatePaddles(LGStatus *out, SISteeringReport *in, LGCalib *calib) {
    s32 value;

    if (in->left_paddle > calib->max_left_paddle - calib->dead_left_paddle * 2) {
        if ((in->buttons ^ calib->last_raw.buttons) & 0x40) {
            value = in->left_paddle - calib->dead_left_paddle;
            calib->max_left_paddle = value < 0 ? 0 : value;
            out->left_paddle = 0xFF;
        } else if (in->buttons & 0x40) {
            out->left_paddle = 0xFF;
        } else {
            out->left_paddle = LGScaleAxis(in->left_paddle, &calib->min_left_paddle, &calib->max_left_paddle, calib->dead_left_paddle);
        }
    } else {
        out->left_paddle = LGScaleAxis(in->left_paddle, &calib->min_left_paddle, &calib->max_left_paddle, calib->dead_left_paddle);
    }

    if (in->right_paddle > calib->max_right_paddle - calib->dead_right_paddle * 2) {
        if ((in->buttons ^ calib->last_raw.buttons) & 0x20) {
            value = in->right_paddle - calib->dead_right_paddle;
            calib->max_right_paddle = value < 0 ? 0 : value;
            out->right_paddle = 0xFF;
        } else if (in->buttons & 0x20) {
            out->right_paddle = 0xFF;
        } else {
            out->right_paddle = LGScaleAxis(in->right_paddle, &calib->min_right_paddle, &calib->max_right_paddle, calib->dead_right_paddle);
        }
    } else {
        out->right_paddle = LGScaleAxis(in->right_paddle, &calib->min_right_paddle, &calib->max_right_paddle, calib->dead_right_paddle);
    }
}

static inline s8 LGScaleSignedAxis(s8 value, s8 *min, s8 *max, s8 dead) {
    s32 lo;
    s32 hi;
    s32 range;
    s32 result;
    lo = *min;
    hi = *max;
    if (value < lo) { *min = value; lo = value; }
    if (value > hi) { hi = value; *max = value; }
    range = hi - lo - dead * 2;
    if (range == 0) range = 1;
    result = (value - (lo + dead)) * 255 / range - 127;
    if (result < -128) result = -128;
    if (result > 127) result = 127;
    return result;
}

void LGUpdateStatus(LGStatus *status, SISteeringReport *raw, LGCalib *calib) {
    status->wheel = LGScaleSignedAxis(raw->wheel, &calib->min_wheel, &calib->max_wheel, calib->dead_wheel);
    LGUpdatePedals(status, raw, calib);
    LGUpdatePaddles(status, raw, calib);
    status->buttons = raw->buttons;
    status->flags = raw->flags;
    calib->last_raw = *raw;
    status->err = 0;
}

void LGSamplingCallback(void) {
    s32 i;
    LGDevice *entry;
    SISteeringReport *out;

    i = 0;
    do {
        entry = &lg_devices[i];
        if (entry->flags.open) {
            out = &entry->raw;
            SIReadSteering(i, out);
            switch (out->status) {
            case -1:
                entry->status.err = -1;
                entry->flags.disconnected = 1;
                break;
            case 0:
                LGUpdateStatus(&entry->status, out, &entry->calib);
                LGFFUpdate(&entry->ff_data);
                break;
            }
        }
        i++;
    } while (i < 4);
}

void LGInitDevice(LGDevice *device, s32 index) {
    s32 value;
    LGDevice *entry = device;
    entry->index = index;
    entry->flags.open = 0;
    entry->flags.disconnected = 0;
    entry->value = LG_INVALID_HANDLE;
    entry->raw.buttons = 0;
    entry->raw.flags = 0;
    entry->raw.wheel = 0;
    entry->raw.accel = 128;
    entry->raw.brake = 128;
    entry->raw.left_paddle = 128;
    entry->raw.right_paddle = 128;
    entry->raw.status = -1;
    entry->calib.min_wheel = -64;
    entry->calib.min_left_paddle = 80;
    entry->calib.min_right_paddle = 80;
    entry->calib.max_wheel = 64;
    entry->calib.max_left_paddle = 176;
    entry->calib.max_right_paddle = 176;
    entry->calib.dead_wheel = 6;
    entry->calib.dead_left_paddle = 12;
    entry->calib.dead_right_paddle = 12;
    entry->calib.min_accel = 80;
    entry->calib.min_brake = 80;
    value = entry->calib.min_accel - entry->calib.min_brake;
    value /= 2;
    if (value < -128) value = -128;
    else if (value > 127) value = 127;
    entry->calib.min_combined = value;
    entry->calib.max_accel = 176;
    entry->calib.max_brake = 176;
    value = entry->calib.max_accel - entry->calib.max_brake;
    value /= 2;
    if (value < -128) value = -128;
    else if (value > 127) value = 127;
    entry->calib.max_combined = value;
    entry->calib.dead_accel = 10;
    entry->calib.dead_brake = 10;
    LGUpdateStatus(&entry->status, &entry->raw, &entry->calib);
}

void LGInit(void) {
    LGDevice *entry;
    s32 i;

    if (lg_initialized == 0) {
        for (i = 0; i < 4; i++) {
            entry = &lg_devices[i];
            LGFFInit(&entry->ff_data);
            LGInitDevice(entry, i);
            SIResetSteeringAsync(i, LGResetCallback);
            SIReadSteering(i, &entry->raw);
        }
        SISetSteeringSamplingCallback((uintptr_t)LGSamplingCallback);
        lg_initialized = 1;
    }
}

void LGExit(void) {
    s32 i;

    if (lg_initialized != 0) {
        for (i = 0; i < 4; i++) {
            LGClose(&lg_devices[i]);
            SIControlSteering(i, 0x400, 0);
        }
        lg_initialized = 0;
    }
}

s32 LGOpen(s32 index, LGHandle *out) {
    LGDevice *entry;
    SISteeringReport *data;
    s8 state;

    if (index >= 4 || index < 0) {
        return -2;
    }
    if (out == 0) {
        return -2;
    }

    entry = &lg_devices[index];
    if (entry->flags.disconnected) {
        LGClose(entry);
    }
    if (entry->flags.open) {
        *out = entry->value;
        return -3;
    }
    if (SIResetSteeringAsync(index, LGResetCallback) != -1) {
        LGInitDevice(entry, index);
        data = &entry->raw;
        SIReadSteering(index, data);
        state = lg_devices[index].raw.status;
        switch (state) {
        case -1:
            lg_devices[index].status.err = -1;
            return -4;
        case 0:
            LGUpdateStatus(&entry->status, data, &entry->calib);
            break;
        }
        lg_devices[index].status.err = 0;
        *out = entry;
        entry->index = index;
        entry->value = *out;
        LGFFOpen(&entry->ff_data, entry);
        entry->flags.open = 1;
        return 0;
    }
    return -4;
}

inline s32 LGClose(LGHandle handle) {
    LGDevice *data = handle;

    if (data == 0 || data == LG_INVALID_HANDLE) {
        return -2;
    }
    if (data->flags.open == 0) {
        return -2;
    }
    data->flags.open = 0;
    data->flags.disconnected = 0;
    LGFFDestroyAllEffects(&data->ff_data);
    data->value = LG_INVALID_HANDLE;
    return 0;
}

s32 LGRead(LGStatus *out) {
    s32 i;
    LGDevice *entry;

    if (out == 0) {
        return -2;
    }
    for (i = 0; i < 4; i++) {
        entry = &lg_devices[i];
        if (entry->flags.disconnected) {
            LGClose(entry);
        }
        if (entry->flags.open) {
            out[i] = entry->status;
        } else {
            out[i].err = -1;
        }
    }
    return 0;
}

s32 LGDownloadForceEffect(LGHandle handle, u32 *effect_id, const LGForceEffect *params) {
    LGDevice *data = handle;

    if (data == 0 || data == LG_INVALID_HANDLE) {
        return -2;
    }
    if (data->flags.open == 0) {
        return -2;
    }
    if (effect_id == 0) {
        return -2;
    }
    if (params == 0) {
        return -2;
    }
    if (data->flags.disconnected != 0) {
        LGClose(data);
        return -2;
    }
    return LGFFDownloadEffect(&data->ff_data, effect_id, params);
}

s32 LGUpdateForceEffect(u32 effectId, const LGForceEffect *params) {
    u32 index;
    LGDevice *entry;

    index = effectId >> 16;
    if (index >= 4) {
        return -2;
    }
    entry = &lg_devices[index];
    if (entry->flags.open == 0) {
        return -2;
    }
    if (params == 0) {
        return -2;
    }
    if (entry->flags.disconnected) {
        LGClose(entry);
        return -2;
    }
    return LGFFUpdateEffect(&entry->ff_data, effectId, params);
}

s32 LGStartForceEffect(u32 value) {
    u32 index;
    LGDevice *entry;

    index = value >> 16;
    if (index >= 4) {
        return -2;
    }
    entry = &lg_devices[index];
    if (entry->flags.open == 0) {
        return -2;
    }
    if (entry->flags.disconnected) {
        LGClose(entry);
        return -2;
    }
    return LGFFStartEffect(&entry->ff_data, value);
}

s32 LGStopForceEffect(u32 value) {
    u32 index;
    LGDevice *entry;

    index = value >> 16;
    if (index >= 4) {
        return -2;
    }
    entry = &lg_devices[index];
    if (entry->flags.open == 0) {
        return -2;
    }
    if (entry->flags.disconnected) {
        LGClose(entry);
        return -2;
    }
    return LGFFStopEffect(&entry->ff_data, value);
}

s32 LGDestroyForceEffect(u32 value) {
    u32 index;
    LGDevice *entry;

    index = value >> 16;
    if (index >= 4) {
        return -2;
    }
    entry = &lg_devices[index];
    if (entry->flags.open == 0) {
        return -2;
    }
    if (entry->flags.disconnected) {
        LGClose(entry);
        return -2;
    }
    return LGFFDestroyEffect(&entry->ff_data, value);
}

void LGFFInit(LGFFData *ff) {
    s32 i;

    LGFFInitState(ff, ff);
    ff->gain = 0xFF;
    for (i = 0; i < 64; i++) {
        ff->items[i] = 0;
    }
    if ((s32)lg_force_table_initialized == 0) {
        LGFFInitForceTable();
        lg_force_table_initialized = 1;
    }
}

/* Power curve sample at x / 128; the conversions share one stack slot only when inlined. */
static inline f32 curve(s32 x) {
    return pow(x / 128.0f, 0.6666667f);
}

void LGFFInitForceTable(void) {
    s32 i;
    f32 force;
    for (i = 0; i < 129; i++) {
        if (i < 0) {
            force = -(0.5f + 128.0f * curve(-i));
        } else {
            force = 0.5f + 128.0f * curve(i);
        }
        lg_force_response_table[i] = force;
    }
}

s32 LGFFDownloadEffect(LGFFData *ff, u32 *out, const LGForceEffect *params) {
    u32 value;
    s32 result;
    s32 type;
    u32 index;
    LGEffect *record;

    result = 0;
    *out = LGFFAllocEffectID(ff);
    value = *out;
    if (value == 0xFFFFFFFF) {
        result = -5;
    } else {
        index = value & 0x3F;
        type = params->type;
        record = &ff->effects[index];
        switch (type) {
        case LG_FORCE_CONSTANT:
        case LG_FORCE_RAMP:
        case LG_FORCE_SINE:
        case LG_FORCE_SQUARE:
        case LG_FORCE_TRIANGLE:
        case LG_FORCE_SAW_UP:
        case LG_FORCE_SAW_DOWN:
        case LG_FORCE_SPRING:
        case LG_FORCE_DAMPER:
            LGEffectInit(record);
            record->owner = ff;
            LGEffectSetParams((LGEffectParams *)record, params);
            break;
        default:
            *out = 0xFFFFFFFF;
            result = -2;
            break;
        }
        if (record != 0) {
            ff->items[index] = record;
        }
    }
    return result;
}

s32 LGFFUpdateEffect(LGFFData *data, u32 effectId, const LGForceEffect *params) {
    s32 result;

    result = -2;
    if (data->items[effectId & 0x3f] != 0) {
        result = LGEffectSetParams((LGEffectParams *)data->items[effectId & 0x3f], params);
    }
    return result;
}

s32 LGFFDestroyEffect(LGFFData *data, u32 effectId) {
    s32 result;

    result = -2;
    if (data->items[effectId & 0x3f] != 0) {
        data->items[effectId & 0x3f] = 0;
        result = 0;
    }
    return result;
}

s32 LGFFStartEffect(LGFFData *data, u32 effectId) {
    u32 result;

    result = -2;
    if (data->items[effectId & 0x3f] != 0) {
        result = LGEffectStart(data->items[effectId & 0x3f]);
    }
    return result;
}

s32 LGFFStopEffect(LGFFData *data, u32 effectId) {
    u32 result;

    result = -2;
    if (data->items[effectId & 0x3f] != 0) {
        result = LGEffectStop(data->items[effectId & 0x3f]);
    }
    return result;
}

s32 LGFFOpen(LGFFData *data, LGDevice *value) {
    u32 i;
    data->gain = 0xff;
    for (i = 0; i < 64; i++) {
        data->items[i] = 0;
    }
    data->device = value;
    return 0;
}

s32 LGFFDestroyAllEffects(LGFFData *data) {
    u32 i;
    for (i = 0; i < 64; i++) {
        if (data->items[i] != 0) {
            data->items[i] = 0;
        }
    }
    return 0;
}

u32 LGFFAllocEffectID(LGFFData *data) {
    u32 start;
    u32 result;
    u32 i;

    start = lg_next_effect_slot;
    result = -1;
    for (i = 0; i < 0x40; i++) {
        u32 index = (i + start) & 0x3f;

        if (data->items[index] == 0) {
            lg_next_effect_slot = index + 1;
            lg_next_effect_slot &= 0x3f;
            result = (index & 0x3f) | (((data->device->index << 16) | ((lg_effect_id_serial & 0xff) << 8)) & ~0x3f);
            break;
        }
    }
    return result;
}

/* Word-aligned clear: eight words per pass, then the byte tail. */
static inline void ClearAligned(u32 *p, u32 n) {
    u8 *c;
    u32 i;

    p--;
    i = n >> 5;
    do {
        *++p = 0;
        *++p = 0;
        *++p = 0;
        *++p = 0;
        *++p = 0;
        *++p = 0;
        *++p = 0;
        *++p = 0;
    } while (--i);
    n &= 3;
    c = (u8 *)(p + 1) - 1;
    if (n) {
        do {
            *++c = 0;
        } while (--n);
    }
}

void LGEffectInit(void *effect) {
    s32 j;

    ClearAligned(effect, sizeof(LGEffect));
    if (lg_wave_tables_initialized == 0) {
        for (j = 0; j < 64; j++) {
            f32 s = (f32)sin(3.1415927f * (f32)j / 128.0f);
            lg_sine_table[j] = 1024.0f * s;
            lg_ramp_table[j] = (j * 0x400) / 63;
        }
        lg_wave_tables_initialized = 1;
    }
}

#define CLAMP_S(x) ((x) < -255 ? -255 : (x))
#define CLAMP_H(x) ((x) > 255 ? 255 : (x))
/* angle in degrees to a 0..255 fraction of a turn */
#define WRAP_ANGLE(a) ((((a) % 360) << 8) / 360)

s32 LGEffectSetParams(LGEffectParams *dst, const LGForceEffect *src) {
    s32 result;
    s32 type;
    s32 t;

    result = 0;
    type = src->type;
    dst->effect.type = type;
    dst->effect.duration = src->duration;
    dst->effect.start_delay = src->start_delay;

    switch (type) {
    case LG_FORCE_CONSTANT:
        dst->flags |= LG_EFFECT_CONSTANT | LG_EFFECT_DIRECTED;
        t = CLAMP_S(src->u.constant.level);
        dst->effect.u.constant.level = CLAMP_H(t);
        dst->effect.u.constant.angle = WRAP_ANGLE(src->u.constant.angle);
        dst->effect.u.constant.attack_time = src->u.constant.attack_time;
        dst->effect.u.constant.fade_time = src->u.constant.fade_time;
        dst->effect.u.constant.attack_level = CLAMP_H((s32)src->u.constant.attack_level);
        dst->effect.u.constant.fade_level = CLAMP_H((s32)src->u.constant.fade_level);
        break;
    case LG_FORCE_RAMP:
        dst->flags |= LG_EFFECT_RAMP | LG_EFFECT_DIRECTED;
        t = CLAMP_S(src->u.ramp.level);
        dst->effect.u.ramp.level = CLAMP_H(t);
        t = CLAMP_S(src->u.ramp.end_level);
        dst->effect.u.ramp.end_level = CLAMP_H(t);
        dst->effect.u.ramp.angle = WRAP_ANGLE(src->u.ramp.angle);
        break;
    case LG_FORCE_SINE:
    case LG_FORCE_SQUARE:
    case LG_FORCE_TRIANGLE:
    case LG_FORCE_SAW_UP:
    case LG_FORCE_SAW_DOWN:
        dst->flags |= LG_EFFECT_PERIODIC | LG_EFFECT_DIRECTED;
        dst->effect.u.periodic.level = CLAMP_H((s32)src->u.periodic.level);
        dst->effect.u.periodic.angle = WRAP_ANGLE(src->u.periodic.angle);
        dst->effect.u.periodic.period = src->u.periodic.period < 2 ? 2 : src->u.periodic.period;
        dst->effect.u.periodic.phase = WRAP_ANGLE(src->u.periodic.phase);
        t = CLAMP_S(src->u.periodic.offset);
        dst->effect.u.periodic.offset = CLAMP_H(t);
        dst->effect.u.periodic.attack_time = src->u.periodic.attack_time;
        dst->effect.u.periodic.fade_time = src->u.periodic.fade_time;
        dst->effect.u.periodic.attack_level = CLAMP_H((s32)src->u.periodic.attack_level);
        dst->effect.u.periodic.fade_level = CLAMP_H((s32)src->u.periodic.fade_level);
        if (dst->effect.u.periodic.period < 4) {
            dst->effect.u.periodic.phase = 0x40;
        }
        break;
    case LG_FORCE_SPRING:
    case LG_FORCE_DAMPER:
        dst->flags |= LG_EFFECT_CONDITION;
        dst->effect.u.condition.center = src->u.condition.center;
        dst->effect.u.condition.width = src->u.condition.width;
        t = CLAMP_S(src->u.condition.positive_coefficient);
        dst->effect.u.condition.positive_coefficient = CLAMP_H(t);
        t = CLAMP_S(src->u.condition.negative_coefficient);
        dst->effect.u.condition.negative_coefficient = CLAMP_H(t);
        dst->effect.u.condition.negative_saturation = (u32)src->u.condition.negative_saturation >> 1;
        dst->effect.u.condition.positive_saturation = (u32)src->u.condition.positive_saturation >> 1;
        dst->lo = (dst->effect.u.condition.center - ((u32)dst->effect.u.condition.width >> 1)) << 12;
        dst->hi = (dst->effect.u.condition.center + ((u32)dst->effect.u.condition.width >> 1)) << 12;
        break;
    default:
        result = -2;
        break;
    }
    return result;
}

s32 LGEffectStart(LGEffect *effect) {
    effect->flags |= LG_EFFECT_PLAYING;
    effect->flags &= ~LG_EFFECT_UPDATED;
    effect->elapsed = 0;
    effect->delay_left = effect->start_delay;
    if ((effect->flags & LG_EFFECT_PERIODIC) != 0) {
        effect->phase_or_lo = effect->phase << 16;
    }
    return 0;
}

s32 LGEffectStop(LGEffect *effect) {
    effect->flags &= ~LG_EFFECT_PLAYING;
    return 0;
}

static inline s32 LGEffectCalcRamp(s32 current, s32 duration, s32 start, s32 end) {
    s32 round;
    s32 difference;
    difference = end - start;
    round = duration / 2;
    if (difference < 0) round = -round;
    difference *= current;
    difference += round;
    return start + difference / duration;
}

s32 LGEffectUpdate(LGEffect *effect, u32 step) {
    s32 active;
    s32 ramp;
    s32 sine;
    s32 triangle;
    s32 rounding;
    u32 angle;
    s16 magnitude;
    s32 wave;
    s32 scaled;
    struct LGCondParam *lab_t1;

    if (effect->flags & LG_EFFECT_PLAYING) {
        if (effect->delay_left != 0) {
            effect->delay_left -= step;
            if ((s32)effect->delay_left < 0) effect->delay_left = 0;
        } else {
            effect->elapsed += step;
            if (effect->duration != -1 && effect->duration < effect->elapsed) {
                if (effect->flags & LG_EFFECT_UPDATED) effect->flags &= ~LG_EFFECT_PLAYING;
            }
        }
    }
    effect->flags |= LG_EFFECT_UPDATED;
    active = 0;
    if ((effect->flags & LG_EFFECT_PLAYING) && effect->delay_left == 0) active = 1;
    if (active) {
        if (effect->flags & LG_EFFECT_CONSTANT) {
            LGEffectCalcDirectedForce(
                LGEffectApplyEnvelope(effect, (struct LGEnvelope *)&effect->period_or_ramp_angle, effect->force_level),
                effect->angle, &effect->force);
        } else if (effect->flags & LG_EFFECT_RAMP) {
            ramp = LGEffectCalcRamp(effect->elapsed, effect->duration, effect->force_level, *(s16 *)&effect->angle);
            LGEffectCalcDirectedForce(ramp, effect->period_or_ramp_angle, &effect->force);
        } else if (effect->flags & LG_EFFECT_PERIODIC) {
            step = (step << 24) / effect->period_or_ramp_angle;
            effect->phase_or_lo += step;
            if (effect->phase_or_lo >= 0x1000000) effect->phase_or_lo -= effect->phase_or_lo & ~0xFFFFFF;
            magnitude = LGEffectApplyEnvelope(effect, &effect->envelope, effect->level);
            switch (effect->type) {
            case LG_FORCE_SINE:
                angle = (effect->phase_or_lo >> 16) & 0xFF;
                if (angle < 64) sine = lg_sine_table[angle];
                else if (angle < 128) sine = lg_sine_table[127 - angle];
                else if (angle < 192) sine = -lg_sine_table[angle - 128];
                else sine = -lg_sine_table[255 - angle];
                wave = sine;
                break;
            case LG_FORCE_SQUARE:
                wave = -1024;
                if ((effect->phase_or_lo >> 16) < 128) wave = 1024;
                break;
            case LG_FORCE_TRIANGLE:
                angle = (effect->phase_or_lo >> 16) & 0xFF;
                if (angle < 64) triangle = lg_ramp_table[angle];
                else if (angle < 128) triangle = lg_ramp_table[127 - angle];
                else if (angle < 192) triangle = -lg_ramp_table[angle - 128];
                else triangle = -lg_ramp_table[255 - angle];
                wave = triangle;
                break;
            case LG_FORCE_SAW_UP: wave = lg_ramp_table[(effect->phase_or_lo >> 18) & 63]; break;
            case LG_FORCE_SAW_DOWN: wave = lg_ramp_table[(255 - ((effect->phase_or_lo >> 16) & 255)) >> 2]; break;
            default: wave = 0; break;
            }
            rounding = 512;
            if (wave < 0) rounding = -512;
            scaled = wave * magnitude;
            scaled += rounding;
            LGEffectCalcDirectedForce((scaled / 1024 + effect->offset), effect->angle, &effect->force);
        } else if (effect->flags & LG_EFFECT_CONDITION) {
            lab_t1 = &effect->cond;
            switch (effect->type) {
            case LG_FORCE_SPRING:
                effect->force = LGEffectCalcSpring(effect, lab_t1);
                break;
            case LG_FORCE_DAMPER:
                effect->force = LGEffectCalcDamper(effect, lab_t1);
                if ((s32)effect->force == 0) effect->force += 1;
                break;
            default: effect->force = 0; break;
            }
        } else return 0;
    } else effect->force = 0;
    return 1;
}

static inline s32 interpolate(s32 start, s32 end, s32 current, s32 duration) {
    s32 round;
    s32 difference;
    difference = end - start;
    round = duration / 2;
    if (current < 0) round = -round;
    difference = current * difference;
    difference += round;
    return start + difference / duration;
}

s32 LGEffectApplyEnvelope(LGEffect *effect, struct LGEnvelope *envelope, s32 level) {
    u32 current;
    s32 negative;
    s32 magnitude;
    s32 result;
    s32 duration;
    s32 start;
    u32 end;

    current = effect->elapsed;
    magnitude = PPC_ABS(level);
    negative = (u32)level >> 31;
    result = magnitude;
    duration = envelope->attack_time;
    if (current < duration) {
        start = envelope->attack_level;
        result = interpolate(start, magnitude, current, duration);
    } else {
        end = effect->duration;
        if (end != 0xFFFFFFFF) {
            duration = envelope->fade_time;
            if (current > end - duration) {
                if (current < end) {
                    result = current - (end - duration);
                    start = envelope->fade_level;
                    result = interpolate(magnitude, start, result, duration);
                } else {
                    result = envelope->fade_level;
                }
            }
        }
    }
    if (negative) result = -result;
    return result;
}

void LGEffectCalcDirectedForce(u32 level, u32 angle, s32 *force) {
    u32 dir;
    s32 sine;
    s32 scaled_force;
    s32 round;

    dir = angle & 0xFF;
    if (dir < 64) {
        sine = lg_sine_table[dir];
    } else if (dir < 128) {
        sine = lg_sine_table[127 - dir];
    } else if (dir < 192) {
        sine = -lg_sine_table[dir - 128];
    } else {
        sine = -lg_sine_table[255 - dir];
    }
    scaled_force = level * sine;
    round = 0x1FE00;
    if (scaled_force < 0) {
        round = -0x1FE00;
    }
    {
        s32 scaled = scaled_force * 127;
        scaled += round;
        *force = -(scaled / 0x3FC00);
    }
}

s32 LGEffectCalcSpring(LGEffect *effect, struct LGCondParam *cond) {
    s32 bound;
    s32 current;
    s32 value;
    s32 delta;

    bound = effect->phase_or_lo;
    current = effect->owner->position;
    if (current < bound) {
        delta = current - bound;
        value = delta * cond->negative_coefficient / 0x20000;
        if (-(s32)cond->negative_saturation > value) {
            value = -(s32)cond->negative_saturation;
        }
        if (cond->negative_saturation < value) {
            value = cond->negative_saturation;
        }
        return -value;
    }

    bound = effect->hi;
    if (current > bound) {
        delta = current - bound;
        value = delta * cond->positive_coefficient / 0x20000;
        if (-((s32)cond->positive_saturation) > value) {
            value = -((s32)cond->positive_saturation);
        }
        if (cond->positive_saturation < value) {
            value = cond->positive_saturation;
        }
        return -value;
    }
    return 0;
}

s32 LGEffectCalcDamper(LGEffect *effect, struct LGCondParam *cond) {
    s32 current;
    s32 scale;
    s32 limit;
    s32 value;

    current = effect->owner->velocity;
    if (current < 0) {
        scale = -cond->negative_coefficient;
        limit = cond->negative_saturation;
    } else {
        scale = -cond->positive_coefficient;
        limit = cond->positive_saturation;
    }
    current *= scale;
    scale = -limit;
    value = current * 20 / 0xFF000;
    if (scale > value) {
        value = scale;
    }
    if (limit < value) {
        value = limit;
    }
    return value;
}

static inline void LGFFLoadFilter(LGFFData *ff, s32 *src) {
    s32 i;
    for (i = 0; i < 10; i++) {
        ff->filter_coefs[i] = src[i];
        ff->filter_history[i] = 0;
    }
}

void LGFFInitState(LGFFData *ff, LGFFData *self) {
#ifdef __MWERKS__
    s32 coefs[1] = {0x1000};
#else
    s32 coefs[10] = {0x1000};   /* LGFFLoadFilter reads ten */
#endif
    s32 i;

    ff->last_time = 0;
    ff->filter_pos = 0;
    ff->history_pos = 0;

    for (i = 0; i < 16; i++) {
        ff->delta_history[i] = 0;
        ff->time_history[i] = 0;
    }

    ff->self = self;
    ff->output_force = 0;
    ff->position = 0;
    ff->wheel = 0;
    ff->velocity = 0;

    ff->last_time = OSGetTick() / ((OS_BUS_CLOCK / 4) / 1000);

    LGFFLoadFilter(ff, coefs);

    ff->filter_pos = 0;

    {
        s32 j;
        for (j = 0; j < 10; j++) {
            lg_velocity_filter_fixed[j] = lg_velocity_filter_coefs[j] * 4096.0f;
        }
    }

    LGFFLoadFilter(ff, lg_velocity_filter_fixed);

    ff->filter_pos = 0;
}

/* Pushes (d, dt) into the ring buffers; returns dt. */
static inline u32 LGFFPushSample(LGFFData *ff, s32 d, u32 dt) {
    ff->history_pos--;
    if (ff->history_pos < 0) {
        ff->history_pos = 15;
    }
    ff->delta_history[ff->history_pos] = d;
    ff->time_history[ff->history_pos] = dt;
    return dt;
}

/* Sums the samples of the last 16 ms and runs the 10-tap filter over the sum history. */
static inline void LGFFFilterVelocity(LGFFData *ff) {
    s32 i;
    s32 idx;
    s32 delta_sum;
    u32 sumT;
    s32 t;
    s32 excess;
    s32 dd;
    s32 round;
    s32 j;
    s32 acc;
    s32 k;

    idx = ff->history_pos;
    for (i = 0, sumT = 0, delta_sum = 0; i < 16 && sumT < 16; i++) {
        delta_sum += ff->delta_history[idx];
        sumT += ff->time_history[idx++];
        if (idx == 16) {
            idx = 0;
        }
    }
    if (sumT > 16) {
        /* remove the part of the oldest sample that lies beyond 16 ms */
        idx--;
        if (idx < 0) {
            idx = 15;
        }
        excess = sumT - 16;
        t = ff->time_history[idx];
        dd = ff->delta_history[idx];
        round = t / 2;
        if (excess < 0) {
            round = -round;
        }
        dd = excess * dd;
        dd += round;
        delta_sum -= dd / t;
    }

    ff->filter_history[ff->filter_pos++] = delta_sum;
    if (ff->filter_pos > 9) {
        ff->filter_pos = 0;
    }
    acc = 0;
    for (j = 9; j >= 0; j--) {
        k = ff->filter_pos++;
        acc += ff->filter_history[k] * ff->filter_coefs[j];
        if (ff->filter_pos > 9) {
            ff->filter_pos = 0;
        }
    }
    ff->velocity = acc;
}

static inline s32 LGClampForce(s32 x) {
    x = x < -127 ? -127 : x;
    x = x > 127 ? 127 : x;
    return x;
}

/* x * scale / 255, rounded away from zero. */
static inline s32 LGApplyGain(s32 x, s32 scale) {
    s32 round;

    round = x < 0 ? -127 : 127;
    x *= scale;
    x += round;
    x /= 255;
    return x;
}

s32 LGFFUpdate(LGFFData *ff) {
    u32 dt;
    s32 a;
    s32 b;
    u32 now;
    s32 previous_wheel;
    s32 level;
    s32 round;
    s32 v;
    s32 scale;
    u32 flags;
    LGEffect *obj;
    s32 r;
    u32 n;

    a = 0;
    b = 0;
    now = OSGetTick() / (OS_TIMER_CLOCK / 1000);
    flags = now - ff->last_time;  /* elapsed ms; flags is reused as scratch below */
    ff->last_time = now;
    previous_wheel = ff->wheel;
    ff->wheel = ff->self->device->status.wheel;
    ff->position = ff->wheel << 12;
    dt = LGFFPushSample(ff, ff->wheel - previous_wheel, flags);
    LGFFFilterVelocity(ff);

    for (n = 0; n < 64; n++) {
        obj = ff->self->items[n];
        if (obj != NULL && (obj->flags & 1)) {
            s32 sel;
            LGEffectUpdate(obj, dt);
            flags = obj->flags;
            if ((flags & 1) && obj->delay_left == 0) {
                level = LGClampForce(obj->force);
                sel = flags & 4;
            } else {
                level = 0;
                sel = 0;
            }
            if (sel) {
                a += level;
            } else {
                b += level;
            }
        }
    }

    scale = ff->self->gain;
    a = a > 128 ? 128 : a;
    v = a < -128 ? -128 : a;
    if (v < 0) {
        v = -lg_force_response_table[-v];
    } else {
        v = lg_force_response_table[v];
    }
    if (scale < 255) {
        v = LGApplyGain(v, scale);
        round = 127;
        if (b < 0) {
            round = -127;
        }
        level = b * scale;
        level += round;
        b = level / 255;
    }
    level = v + b;
    level = level > 128 ? 128 : level;
    r = -128;
    if (level >= -128) {
        r = level;
    }
    if (ff->output_force != r) {
        ff->output_force = r;
        if (r == 0) {
            SIControlSteering(ff->self->device->index, 0x400, 0);
        } else {
            SIControlSteering(ff->self->device->index, 0x600, r);
        }
    }
    return r;
}
