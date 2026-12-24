/* Compiler: GC/2.0p2, not a shipped release. Retail's lg code was built by a CodeWarrior 2.0 that no release matches
 * (the shipped 1.3.2, 2.0, 2.5, 2.6 and 2.7 and the 2.0p1 binary patch each leave functions of this file different).
 * GC/2.0p2 is built by doldecomp/mweppc from the CC0 recovered MWCC source and treats small-data globals and float
 * literals like memory behind a pointer, which is the behaviour this file shows (a literal load is not hoisted out of a
 * loop, a state word is reloaded after a store to it). With it the plain source below gives retail's instructions in
 * all 37 functions. tools/download_tool.py installs it from the pinned mweppc release. */
#include "types.h"
#include "dolphin/os/OSTime.h"
#include "dolphin/types.h"
#include "dolphin/hw_regs.h"
#include "sdk_addresses.h"
#include "ppc_intrinsics.h"

typedef struct LGFlags {
    u8 open : 1;
    u8 disconnected : 1;
    u8 rest : 6;
} LGFlags;

typedef struct LGStatus {
    u16 buttons;
    u8 flags;
    s8 wheel;
    u8 accel;
    u8 brake;
    s8 combined;
    u8 left_paddle;
    u8 right_paddle;
    s8 err;
} LGStatus;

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
    LGStatus last_raw;
    s32 pedal_wait;
} LGCalib;

typedef struct LGRawStatus {
    u16 buttons;
    u8 data[6];
    s8 status;
} LGRawStatus;

typedef struct LGDevice {
    s32 index;
    LGFlags flags;
    u8 pad_5[3];
    s32 value;
    u16 raw_buttons;
    u8 raw_flags;
    u8 raw_wheel;
    u8 raw_accel;
    u8 raw_brake;
    u8 raw_left_paddle;
    u8 raw_right_paddle;
    s8 state;
    u8 pad_15[6];
    s8 min_wheel;
    u8 min_accel;
    u8 min_brake;
    u8 min_combined;
    u8 min_left_paddle;
    u8 min_right_paddle;
    u8 pad_21[4];
    u8 max_wheel;
    u8 max_accel;
    u8 max_brake;
    u8 max_combined;
    u8 max_left_paddle;
    u8 max_right_paddle;
    u8 pad_2b[4];
    u8 dead_wheel;
    u8 dead_accel;
    u8 dead_brake;
    u8 pad_32;
    u8 dead_left_paddle;
    u8 dead_right_paddle;
    u8 pad_35[15];
    LGStatus status;
    u8 pad_4E[2];
    u8 ff_data[0x1248 - 0x50];
} LGDevice;

typedef struct LGForceEffect {
    u8 type;
    u8 pad_1[3];
    u32 duration;
    u32 start_delay;
    union {
        struct {
            s16 level;
            u16 angle;
            u32 attack_time;
            u32 fade_time;
            u8 attack_level;
            u8 fade_level;
        } constant;
        struct {
            s16 level;
            s16 end_level;
            u16 angle;
        } ramp;
        struct {
            u8 level;
            u8 pad_D;
            u16 angle;
            u16 period;
            u16 phase;
            s16 offset;
            u16 pad_16;
            u32 attack_time;
            u32 fade_time;
            u8 attack_level;
            u8 fade_level;
        } periodic;
        struct {
            s8 center;
            u8 width;
            u8 negative_saturation;
            u8 positive_saturation;
            s16 negative_coefficient;
            s16 positive_coefficient;
        } condition;
        u8 raw[0x1C];
    } u;
    u32 flags;
    u8 pad_2C[0xC];
    s32 lo;
    s32 hi;
} LGForceEffect;

struct LGCondParam {
    u8 pad_0[0x2];
    u8 negative_saturation;
    u8 positive_saturation;
    s16 negative_coefficient;
    s16 positive_coefficient;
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
    u8 pad_16[0xE];
    void *owner;
    u32 flags;
    u32 elapsed;
    u32 delay_left;
    s32 force;
    u32 phase_or_lo;
    u32 hi;
} LGEffect;

struct LGEnvelope {
    u32 attack_time;
    u32 fade_time;
    u8 attack_level;
    u8 fade_level;
};

typedef struct LGSub {
    u32 index;
    u8 pad_4[0x43];
    s8 wheel;
} LGSub;

typedef struct LGFFData {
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
    u32 *device;
    LGEffect *items[64];
    u8 pad_1F4[0x1000];
    s32 gain;
} LGFFData;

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
    0.0995469242f, 0.0998378024f, 0.100064509f, 0.100226693f, 0.100324109f,
    0.100324109f, 0.100226693f, 0.100064509f, 0.0998378024f, 0.0995469242f,
};
s32 lg_velocity_filter_fixed[11];

extern void SIReadSteering(s32, void *);
extern s32 SIResetSteeringAsync(s32, void *);
extern void SIControlSteering(u32, u32, s32);
extern uintptr_t SISetSteeringSamplingCallback(uintptr_t);
#ifdef __MWERKS__
extern f64 pow(f32, f32);
#else
extern f64 pow(f64, f64);
#endif
extern f64 sin(f64);
s32 LGClose(void *handle);
void LGFFInit(LGFFData *ff);
void LGFFInitForceTable(void);
s32 LGFFDownloadEffect(LGFFData *ff, u32 *out, u8 *params);
s32 LGFFUpdateEffect(LGFFData *data, u32 effectId, u32 params);
s32 LGFFDestroyEffect(LGFFData *data, u32 effectId);
s32 LGFFStartEffect(LGFFData *data, u32 effectId);
s32 LGFFStopEffect(LGFFData *data, u32 effectId);
s32 LGFFOpen(LGFFData *data, void *value);
s32 LGFFDestroyAllEffects(LGFFData *data);
u32 LGFFAllocEffectID(LGFFData *data);
void LGEffectInit(void *effect);
s32 LGEffectSetParams(LGForceEffect *dst, const LGForceEffect *src);
s32 LGEffectStart(LGEffect *effect);
s32 LGEffectStop(LGEffect *effect);
s32 LGEffectUpdate(LGEffect *effect, u32 step);
s32 LGEffectApplyEnvelope(LGEffect *effect, struct LGEnvelope *envelope, s32 level);
void LGEffectCalcDirectedForce(u32 level, u32 angle, s32 *force);
s32 LGEffectCalcSpring(LGEffect *effect, struct LGCondParam *cond);
s32 LGEffectCalcDamper(LGEffect *effect, struct LGCondParam *cond);
void LGFFInitState(LGFFData *ff, void *self);
s32 LGFFUpdate(LGFFData *ff);

void LGResetCallback(u32 chan, u32 result) {
    if ((s32)result == 0) {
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

void LGUpdatePedals(LGStatus *out, LGStatus *in, LGCalib *calib) {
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
    if (in->flags & 8) {
        out->accel = LGScaleAxis(in->accel, &calib->min_accel, &calib->max_accel, calib->dead_accel);
        out->brake = LGScaleAxis(in->brake, &calib->min_brake, &calib->max_brake, calib->dead_brake);
        out->combined = LGCalcHalfDifference(out->accel, out->brake);
    } else {
        out->brake = 0;
        out->accel = 0;
        out->combined = 0;
    }
}

typedef struct LGRawPaddles {
    u16 buttons;
    u8 pad_2[4];
    u8 left_paddle;
    u8 right_paddle;
} LGRawPaddles;

void LGUpdatePaddles(LGStatus *out, LGStatus *in_pad, LGCalib *calib) {
    LGRawPaddles *in = (LGRawPaddles *)in_pad;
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

void LGUpdateStatus(LGStatus *status, LGStatus *raw, LGCalib *calib) {
    status->wheel = LGScaleSignedAxis(raw->wheel, &calib->min_wheel, &calib->max_wheel, calib->dead_wheel);
    LGUpdatePedals(status, raw, calib);
    LGUpdatePaddles(status, raw, calib);
    status->buttons = raw->buttons;
    status->flags = raw->flags;
    calib->last_raw = *raw;
    status->err = 0;
}

void LGSamplingCallback(void) {
    u8 *base;
    s32 i;
    LGDevice *entry;
    LGRawStatus *out;

    i = 0;
    base = (u8 *)lg_devices;
    do {
        entry = (LGDevice *)(base + i * 0x1248);
        if (entry->flags.open) {
            out = (LGRawStatus *)((u8 *)entry + 0xc);
            SIReadSteering(i, out);
            switch (out->status) {
            case -1:
                entry->status.err = -1;
                entry->flags.disconnected = 1;
                break;
            case 0:
                LGUpdateStatus(&entry->status, (LGStatus *)out, (LGCalib *)((u8 *)entry + 0x18));
                LGFFUpdate((LGFFData *)entry->ff_data);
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
    entry->value = -1;
    entry->raw_buttons = 0;
    entry->raw_flags = 0;
    entry->raw_wheel = 0;
    entry->raw_accel = 128;
    entry->raw_brake = 128;
    entry->raw_left_paddle = 128;
    entry->raw_right_paddle = 128;
    entry->state = -1;
    entry->min_wheel = -64;
    entry->min_left_paddle = 80;
    entry->min_right_paddle = 80;
    entry->max_wheel = 64;
    entry->max_left_paddle = 176;
    entry->max_right_paddle = 176;
    entry->dead_wheel = 6;
    entry->dead_left_paddle = 12;
    entry->dead_right_paddle = 12;
    entry->min_accel = 80;
    entry->min_brake = 80;
    value = entry->min_accel - entry->min_brake;
    value /= 2;
    if (value < -128) value = -128;
    else if (value > 127) value = 127;
    entry->min_combined = value;
    entry->max_accel = 176;
    entry->max_brake = 176;
    value = entry->max_accel - entry->max_brake;
    value /= 2;
    if (value < -128) value = -128;
    else if (value > 127) value = 127;
    entry->max_combined = value;
    entry->dead_accel = 10;
    entry->dead_brake = 10;
    LGUpdateStatus(&entry->status, (LGStatus *)&entry->raw_buttons, (LGCalib *)((u8 *)entry + 0x18));
}

void LGInit(void) {
    s32 off;
    u8 *base;
    LGDevice *entry;
    s32 i;

    if (lg_initialized == 0) {
        base = (u8 *)lg_devices;
        i = 0;
        off = 0;
        do {
            entry = (LGDevice *)(base + i * 0x1248);
            LGFFInit((LGFFData *)entry->ff_data);
            LGInitDevice(entry, i);
            SIResetSteeringAsync(i, LGResetCallback);
            SIReadSteering(i, (u8 *)entry + 0xc);
            i++;
            off += 0x1248;
        } while (i < 4);
        SISetSteeringSamplingCallback((uintptr_t)LGSamplingCallback);
        lg_initialized = 1;
    }
}

void LGExit(void) {
    s32 i;
    u8 *base;

    if (lg_initialized != 0) {
        base = (u8 *)lg_devices;
        for (i = 0; i < 4; i++) {
            LGClose((LGDevice *)(base + i * 0x1248));
            SIControlSteering(i, 0x400, 0);
        }
        lg_initialized = 0;
    }
}

s32 LGOpen(s32 index, u32 *out) {
    s32 offset;
    LGDevice *entry;
    u8 *data;
    s8 state;

    if (index >= 4 || index < 0) {
        return -2;
    }
    if (out == 0) {
        return -2;
    }

    offset = index * 0x1248;
    entry = (LGDevice *)((u8 *)lg_devices + offset);
    if (entry->flags.disconnected) {
        LGClose(entry);
    }
    if (entry->flags.open) {
        *out = entry->value;
        return -3;
    }
    if (SIResetSteeringAsync(index, LGResetCallback) != -1) {
        LGInitDevice(entry, index);
        data = (u8 *)entry + 0xc;
        SIReadSteering(index, data);
        state = ((u8 *)lg_devices)[offset + 0x14];
        switch (state) {
        case -1:
            ((s8 *)lg_devices)[offset + 0x4d] = -1;
            return -4;
        case 0:
            LGUpdateStatus(&entry->status, (LGStatus *)data, (LGCalib *)((u8 *)entry + 0x18));
            break;
        }
        ((u8 *)lg_devices)[offset + 0x4d] = 0;
        *out = (u32)entry;
        entry->index = index;
        entry->value = *out;
        LGFFOpen((LGFFData *)entry->ff_data, entry);
        entry->flags.open = 1;
        return 0;
    }
    return -4;
}

inline s32 LGClose(void *handle) {
    LGDevice *data = handle;

    if (data == 0 || data == (void *)-1) {
        return -2;
    }
    if (data->flags.open == 0) {
        return -2;
    }
    data->flags.open = 0;
    data->flags.disconnected = 0;
    LGFFDestroyAllEffects((LGFFData *)data->ff_data);
    data->value = -1;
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

s32 LGDownloadForceEffect(LGDevice *data, u32 *effect_id, u8 *params) {
    if (data == 0 || data == (void *)-1) {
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
    return LGFFDownloadEffect((LGFFData *)data->ff_data, effect_id, params);
}

s32 LGUpdateForceEffect(u32 effectId, u32 params) {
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
    return LGFFUpdateEffect((LGFFData *)entry->ff_data, effectId, params);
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
    return LGFFStartEffect((LGFFData *)entry->ff_data, value);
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
    return LGFFStopEffect((LGFFData *)entry->ff_data, value);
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
    return LGFFDestroyEffect((LGFFData *)entry->ff_data, value);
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

s32 LGFFDownloadEffect(LGFFData *ff, u32 *out, u8 *params) {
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
        type = *params;
        record = (LGEffect *)((u8 *)ff + (index << 6) + 0x1F4);
        switch (type) {
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8:
            LGEffectInit(record);
            record->owner = ff;
            LGEffectSetParams((LGForceEffect *)record, (const LGForceEffect *)params);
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

s32 LGFFUpdateEffect(LGFFData *data, u32 effectId, u32 params) {
    s32 result;

    result = -2;
    if (data->items[effectId & 0x3f] != 0) {
        result = LGEffectSetParams((LGForceEffect *)data->items[effectId & 0x3f], (const LGForceEffect *)params);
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

s32 LGFFOpen(LGFFData *data, void *value) {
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
            result = (index & 0x3f) | (((*data->device << 16) | ((lg_effect_id_serial & 0xff) << 8)) & ~0x3f);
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

    ClearAligned(effect, 0x40);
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

s32 LGEffectSetParams(LGForceEffect *dst, const LGForceEffect *src) {
    s32 result;
    s32 type;
    s32 t;

    result = 0;
    type = src->type;
    dst->type = type;
    dst->duration = src->duration;
    dst->start_delay = src->start_delay;

    switch (type) {
    case 0:
        dst->flags |= 0x14;
        t = CLAMP_S(src->u.constant.level);
        dst->u.constant.level = CLAMP_H(t);
        dst->u.constant.angle = WRAP_ANGLE(src->u.constant.angle);
        dst->u.constant.attack_time = src->u.constant.attack_time;
        dst->u.constant.fade_time = src->u.constant.fade_time;
        dst->u.constant.attack_level = CLAMP_H((s32)src->u.constant.attack_level);
        dst->u.constant.fade_level = CLAMP_H((s32)src->u.constant.fade_level);
        break;
    case 1:
        dst->flags |= 0x24;
        t = CLAMP_S(src->u.ramp.level);
        dst->u.ramp.level = CLAMP_H(t);
        t = CLAMP_S(src->u.ramp.end_level);
        dst->u.ramp.end_level = CLAMP_H(t);
        dst->u.ramp.angle = WRAP_ANGLE(src->u.ramp.angle);
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        dst->flags |= 0x44;
        dst->u.periodic.level = CLAMP_H((s32)src->u.periodic.level);
        dst->u.periodic.angle = WRAP_ANGLE(src->u.periodic.angle);
        dst->u.periodic.period = src->u.periodic.period < 2 ? 2 : src->u.periodic.period;
        dst->u.periodic.phase = WRAP_ANGLE(src->u.periodic.phase);
        t = CLAMP_S(src->u.periodic.offset);
        dst->u.periodic.offset = CLAMP_H(t);
        dst->u.periodic.attack_time = src->u.periodic.attack_time;
        dst->u.periodic.fade_time = src->u.periodic.fade_time;
        dst->u.periodic.attack_level = CLAMP_H((s32)src->u.periodic.attack_level);
        dst->u.periodic.fade_level = CLAMP_H((s32)src->u.periodic.fade_level);
        if (dst->u.periodic.period < 4) {
            dst->u.periodic.phase = 0x40;
        }
        break;
    case 7:
    case 8:
        dst->flags |= 0x80;
        dst->u.condition.center = src->u.condition.center;
        dst->u.condition.width = src->u.condition.width;
        t = CLAMP_S(src->u.condition.positive_coefficient);
        dst->u.condition.positive_coefficient = CLAMP_H(t);
        t = CLAMP_S(src->u.condition.negative_coefficient);
        dst->u.condition.negative_coefficient = CLAMP_H(t);
        dst->u.condition.negative_saturation = (u32)src->u.condition.negative_saturation >> 1;
        dst->u.condition.positive_saturation = (u32)src->u.condition.positive_saturation >> 1;
        dst->lo = (dst->u.condition.center - ((u32)dst->u.condition.width >> 1)) << 12;
        dst->hi = (dst->u.condition.center + ((u32)dst->u.condition.width >> 1)) << 12;
        break;
    default:
        result = -2;
        break;
    }
    return result;
}

s32 LGEffectStart(LGEffect *effect) {
    effect->flags = (effect->flags | 1);
    effect->flags = (effect->flags & 0xFFFFFFFD);
    effect->elapsed = 0;
    effect->delay_left = effect->start_delay;
    if ((effect->flags & 0x40) != 0) {
        effect->phase_or_lo = (effect->phase << 16);
    }
    return 0;
}

s32 LGEffectStop(LGEffect *effect) {
    effect->flags = (effect->flags & ~0x1);
    return 0;
}

static inline s32 LGEffectCalcRamp(s32 current, s32 duration, s32 start, s32 end) {
    s32 round;
    s32 difference;
    difference = end - start;
    round = duration / 2;
    if (difference < 0) round = -round;
    difference = difference * current;
    difference += round;
    return start + difference / duration;
}

s32 LGEffectUpdate(LGEffect *effect, u32 step) {
    s32 scratch_value;
    u32 angle;
    s16 magnitude;
    s32 wave;
    s32 scaled;
    struct LGCondParam *lab_t1;

    if (effect->flags & 1) {
        if (effect->delay_left != 0) {
            effect->delay_left -= step;
            if ((s32)effect->delay_left < 0) effect->delay_left = 0;
        } else {
            effect->elapsed += step;
            if (effect->duration != -1 && effect->duration < effect->elapsed) {
                if (effect->flags & 2) effect->flags &= ~1;
            }
        }
    }
    effect->flags |= 2;
    scratch_value = 0;
    if ((effect->flags & 1) && effect->delay_left == 0) scratch_value = 1;
    if (scratch_value) {
        if (effect->flags & 0x10) {
            scratch_value = LGEffectApplyEnvelope(effect, (struct LGEnvelope *)&effect->period_or_ramp_angle, effect->force_level);
            LGEffectCalcDirectedForce(scratch_value, effect->angle, &effect->force);
        } else if (effect->flags & 0x20) {
            scratch_value = LGEffectCalcRamp(effect->elapsed, effect->duration, effect->force_level, *(s16 *)&effect->angle);
            LGEffectCalcDirectedForce(scratch_value, effect->period_or_ramp_angle, &effect->force);
        } else if (effect->flags & 0x40) {
            step = (step << 24) / effect->period_or_ramp_angle;
            effect->phase_or_lo += step;
            if (effect->phase_or_lo >= 0x1000000) effect->phase_or_lo -= effect->phase_or_lo & ~0xFFFFFF;
            magnitude = LGEffectApplyEnvelope(effect, (struct LGEnvelope *)((u8 *)effect + 0x18), effect->level);
            switch (effect->type) {
            case 2:
                angle = (effect->phase_or_lo >> 16) & 0xFF;
                if (angle < 64) scratch_value = lg_sine_table[angle];
                else if (angle < 128) scratch_value = lg_sine_table[127 - angle];
                else if (angle < 192) scratch_value = -lg_sine_table[angle - 128];
                else scratch_value = -lg_sine_table[255 - angle];
                wave = scratch_value;
                break;
            case 3:
                wave = -1024;
                if ((effect->phase_or_lo >> 16) < 128) wave = 1024;
                break;
            case 4:
                angle = (effect->phase_or_lo >> 16) & 0xFF;
                if (angle < 64) scratch_value = lg_ramp_table[angle];
                else if (angle < 128) scratch_value = lg_ramp_table[127 - angle];
                else if (angle < 192) scratch_value = -lg_ramp_table[angle - 128];
                else scratch_value = -lg_ramp_table[255 - angle];
                wave = scratch_value;
                break;
            case 5: wave = lg_ramp_table[(effect->phase_or_lo >> 18) & 63]; break;
            case 6: wave = lg_ramp_table[(255 - ((effect->phase_or_lo >> 16) & 255)) >> 2]; break;
            default: wave = 0; break;
            }
            scratch_value = 512;
            if (wave < 0) scratch_value = -512;
            scaled = wave * magnitude;
            scaled += scratch_value;
            scratch_value = scaled / 1024 + effect->offset;
            LGEffectCalcDirectedForce(scratch_value, effect->angle, &effect->force);
        } else if (effect->flags & 0x80) {
            lab_t1 = &effect->cond;
            switch (effect->type) {
            case 7:
                effect->force = LGEffectCalcSpring(effect, lab_t1);
                break;
            case 8:
                effect->force = LGEffectCalcDamper(effect, lab_t1);
                if ((s32)effect->force == 0) effect->force = effect->force + 1;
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
    current = *(s32 *)((u8 *)effect->owner + 0xc);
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

    current = *(s32 *)((u8 *)effect->owner + 0x64);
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

void LGFFInitState(LGFFData *ff, void *self) {
    u32 local[1] = {0x1000};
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

    LGFFLoadFilter(ff, (s32 *)local);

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
    ff->wheel = ((LGSub *)ff->self->device)->wheel;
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
            SIControlSteering(((LGSub *)ff->self->device)->index, 0x400, 0);
        } else {
            SIControlSteering(((LGSub *)ff->self->device)->index, 0x600, r);
        }
    }
    return r;
}
