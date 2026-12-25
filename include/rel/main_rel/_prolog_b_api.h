#ifndef REL_MAIN_REL__PROLOG_B_API_H
#define REL_MAIN_REL__PROLOG_B_API_H

#include "types.h"
#include "game/save_data.h"

/* rel/main_rel/_prolog_b.c */
void pad_clamp_stick_gate(s8 *outX, s8 *outY, StickPoint *gate, StickRange *dz);
s8 pad_clamp_axis(s8 axis, u8 *max, u8 *dead);
void pad_init(void);
void pad_update(void);
void pad_poll_in_retrace(void);
void pad_reset_configs(void);
u8 pad_get_controller_kind(u32 port);
void pad_clear_pending_buttons(void);

extern u32 pad_si_types[4];
extern const PadConfig pad_default_config_block[3];

#endif
