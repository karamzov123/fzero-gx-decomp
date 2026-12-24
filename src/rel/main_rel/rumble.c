#include "types.h"
#include "dol/mem_util.h"
#include "rel/main_rel/globals.h"

extern void PADControlAllMotors(u32 *);
extern void PADControlMotor(int index, int value);
#include "game/game_main.h"
#include "rel/main_rel/car_api.h"

void RumbleSet(s32 idx, intptr_t kind, intptr_t val);
void RumbleStopAll(void);

/* one controller port */
typedef struct RumbleRequest {
    u8 kind;
    u8 pad_1;
    u16 frames;
} RumbleRequest;

typedef struct RumbleMotorState {
    u8 kind;
    u8 pad_1;
    u16 frames;
} RumbleMotorState;

u8 rumble_enable_mask = 0x0F;

u8 rumble_flags = 0;
RumbleRequest rumble_requests[4];
RumbleMotorState rumble_motor_states[4];
u32 rumble_event_id;

void RumbleInit(void) {
    mem_util_set(rumble_requests, 0, sizeof(rumble_requests));
    mem_util_set(rumble_motor_states, 0, sizeof(rumble_motor_states));
    rumble_flags |= 1;
}

void RumbleMain(void *context) {
    int i;
    RumbleMotorState *dst;
    RumbleRequest *src;

    dst = rumble_motor_states;
    src = rumble_requests;
    for (i = 0; i < 4; i++) {
        if (src->kind != 0) {
            dst->kind = src->kind;
            if (src->kind == 6 || src->kind == 5) {
                dst->frames = 0;
            } else if ((u8)(src->kind - 1) <= 2 || src->kind == 4) {
                PADControlMotor(i, 1);
                dst->frames = src->frames;
            }
            src->kind = 0;
        }
        dst++;
        src++;
    }

    dst = rumble_motor_states;
    for (i = 0; i < 4; i++) {
        if (dst->kind == 6) {
            PADControlMotor(i, 0);
            dst->kind = 0;
        } else if (dst->kind == 5) {
            PADControlMotor(i, 2);
            dst->kind = 0;
        } else {
            if (dst->kind == 3) {
                if (game_frame_count & 1) {
                    PADControlMotor(i, 0);
                } else {
                    PADControlMotor(i, 1);
                }
            }
            if (dst->kind == 4) {
                if (game_frame_count & 1) {
                    PADControlMotor(i, 2);
                } else {
                    PADControlMotor(i, 1);
                }
            }
            if (dst->frames != 0) {
                dst->frames--;
            }
            if (dst->frames == 1) {
                PADControlMotor(i, dst->kind == 1 ? 2 : 0);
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
        switch (car_get_flags2(value) & 0x10) {
        case 0:
            RumbleSet(port, (intptr_t)kind, (intptr_t)frames);
            break;
        default:
            break;
        }
    }
}

void RumbleSet(s32 idx, intptr_t kind, intptr_t val) {
    RumbleRequest *p;
    if ((rumble_flags & 1) == 0) return;
    if (kind == 0) return;
    if (idx < 0 || idx >= 4) return;
    {
        if (val > 180) return;
        if ((rumble_enable_mask & (1 << idx)) == 0) return;
        if (kind == 6 || kind == 5) val = 0;
        p = &rumble_requests[idx];
        switch (p->kind) {
        case 6:
            if (kind == 5) p->kind = kind;
            break;
        case 1:
            switch (kind) {
            case 5:
            case 6:
                p->kind = kind;
                break;
            case 1:
                if (p->frames < val) {
                    p->kind = kind;
                    p->frames = val;
                }
                break;
            }
            break;
        case 2:
            switch (kind) {
            case 5:
            case 6:
                p->kind = kind;
                break;
            case 2:
            case 3:
            case 4:
                if (p->frames < val) break;
            case 1:
                p->kind = kind;
                p->frames = val;
                break;
            }
            break;
        case 3:
            switch (kind) {
            case 5:
            case 6:
                p->kind = kind;
                break;
            case 3:
            case 4:
                if (p->frames < val) break;
            case 1:
            case 2:
                p->kind = kind;
                p->frames = val;
                break;
            }
            break;
        case 4:
            switch (kind) {
            case 5:
            case 6:
                p->kind = kind;
                break;
            case 4:
                if (p->frames < val) break;
            case 1:
            case 2:
            case 3:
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
