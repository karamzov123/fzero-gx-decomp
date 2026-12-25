#include "game/rumble.h"
#include "game/main_rel/car_flags.h"
#include "dolphin/pad.h"
#include "types.h"
#include "dol/mem_util.h"
#include "rel/main_rel/globals.h"

#include "game/game_main.h"
#include "rel/main_rel/car_api.h"

void RumbleSet(s32 idx, intptr_t kind, intptr_t val);
void RumbleStopAll(void);

/* one controller port */
typedef struct RumbleState {
    u8 kind;
    u8 pad_1;
    u16 frames;
} RumbleState;


u8 rumble_enable_mask = 0x0F;

u8 rumble_flags = 0;
RumbleState rumble_requests[4];
RumbleState rumble_motor_states[4];
u32 rumble_event_id;

void RumbleInit(void) {
    mem_util_set(rumble_requests, 0, sizeof(rumble_requests));
    mem_util_set(rumble_motor_states, 0, sizeof(rumble_motor_states));
    rumble_flags |= 1;
}

void RumbleMain(void *context) {
    int i;
    RumbleState *dst;
    RumbleState *src;

    dst = rumble_motor_states;
    src = rumble_requests;
    for (i = 0; i < 4; i++) {
        if (src->kind != 0) {
            dst->kind = src->kind;
            if (src->kind == RUMBLE_STOP || src->kind == RUMBLE_STOP_HARD) {
                dst->frames = 0;
            } else if ((u8)(src->kind - 1) <= 2 || src->kind == RUMBLE_HALF_BRAKE) {
                PADControlMotor(i, PAD_MOTOR_RUMBLE);
                dst->frames = src->frames;
            }
            src->kind = 0;
        }
        dst++;
        src++;
    }

    dst = rumble_motor_states;
    for (i = 0; i < 4; i++) {
        if (dst->kind == RUMBLE_STOP) {
            PADControlMotor(i, PAD_MOTOR_STOP);
            dst->kind = 0;
        } else if (dst->kind == RUMBLE_STOP_HARD) {
            PADControlMotor(i, PAD_MOTOR_STOP_HARD);
            dst->kind = 0;
        } else {
            if (dst->kind == RUMBLE_HALF) {
                if (game_frame_count & 1) {
                    PADControlMotor(i, PAD_MOTOR_STOP);
                } else {
                    PADControlMotor(i, PAD_MOTOR_RUMBLE);
                }
            }
            if (dst->kind == RUMBLE_HALF_BRAKE) {
                if (game_frame_count & 1) {
                    PADControlMotor(i, PAD_MOTOR_STOP_HARD);
                } else {
                    PADControlMotor(i, PAD_MOTOR_RUMBLE);
                }
            }
            if (dst->frames != 0) {
                dst->frames--;
            }
            if (dst->frames == 1) {
                PADControlMotor(i, dst->kind == RUMBLE_ON_BRAKE ? PAD_MOTOR_STOP_HARD : PAD_MOTOR_STOP);
                dst->kind = 0;
                dst->frames = 0;
            }
        }
        dst++;
    }
}

void RumbleEnd(void) {
    RumbleStopAll();
    rumble_flags &= 0xFE;
}

void RumbleSetUnlessRetired(int port, void *kind, void *frames) {
    s8 value;

    value = car_get_port_car_index((s8)port);
    if (value >= 0) {
        switch (car_get_flags2(value) & BODY2_WRECKED) {
        case 0:
            RumbleSet(port, (intptr_t)kind, (intptr_t)frames);
            break;
        default:
            break;
        }
    }
}

void RumbleSet(s32 idx, intptr_t kind, intptr_t val) {
    RumbleState *p;
    if ((rumble_flags & 1) == 0) return;
    if (kind == 0) return;
    if (idx < 0 || idx >= 4) return;
    {
        if (val > 180) return;
        if ((rumble_enable_mask & (1 << idx)) == 0) return;
        if (kind == RUMBLE_STOP || kind == RUMBLE_STOP_HARD) val = 0;
        p = &rumble_requests[idx];
        switch (p->kind) {
        case RUMBLE_STOP:
            if (kind == RUMBLE_STOP_HARD) p->kind = kind;
            break;
        case RUMBLE_ON_BRAKE:
            switch (kind) {
            case RUMBLE_STOP_HARD:
            case RUMBLE_STOP:
                p->kind = kind;
                break;
            case RUMBLE_ON_BRAKE:
                if (p->frames < val) {
                    p->kind = kind;
                    p->frames = val;
                }
                break;
            }
            break;
        case RUMBLE_ON:
            switch (kind) {
            case RUMBLE_STOP_HARD:
            case RUMBLE_STOP:
                p->kind = kind;
                break;
            case RUMBLE_ON:
            case RUMBLE_HALF:
            case RUMBLE_HALF_BRAKE:
                if (p->frames < val) break;
            case RUMBLE_ON_BRAKE:
                p->kind = kind;
                p->frames = val;
                break;
            }
            break;
        case RUMBLE_HALF:
            switch (kind) {
            case RUMBLE_STOP_HARD:
            case RUMBLE_STOP:
                p->kind = kind;
                break;
            case RUMBLE_HALF:
            case RUMBLE_HALF_BRAKE:
                if (p->frames < val) break;
            case RUMBLE_ON_BRAKE:
            case RUMBLE_ON:
                p->kind = kind;
                p->frames = val;
                break;
            }
            break;
        case RUMBLE_HALF_BRAKE:
            switch (kind) {
            case RUMBLE_STOP_HARD:
            case RUMBLE_STOP:
                p->kind = kind;
                break;
            case RUMBLE_HALF_BRAKE:
                if (p->frames < val) break;
            case RUMBLE_ON_BRAKE:
            case RUMBLE_ON:
            case RUMBLE_HALF:
                p->kind = kind;
                p->frames = val;
                break;
            }
            break;
        case 0:
            p->kind = kind;
            p->frames = val;
            break;
        }
    }
}

void RumbleSetEnableMask(u8 value) {
    rumble_enable_mask = value;
}

u8 RumbleGetEnableMask(void) {
    return rumble_enable_mask;
}

void RumbleStopAll(void) {
    u32 values[4];

    values[0] = 2;
    values[1] = 2;
    values[2] = 2;
    values[3] = 2;
    PADControlAllMotors(values);
    mem_util_set(rumble_requests, 0, sizeof(rumble_requests));
    mem_util_set(rumble_motor_states, 0, sizeof(rumble_motor_states));
}
