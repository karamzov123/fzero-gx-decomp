#ifndef GAME_MACHINE_KINDS_H
#define GAME_MACHINE_KINDS_H

/* car_get_kind_flags */
#define CAR_KIND_AX 0x10000000  /* one of the F-Zero AX machines */
#define CAR_KIND_IN_SHOP_FROM_START 0x20000000
#define CAR_KIND_RIVAL_FROM_START 0x40000000  /* may race against a player who does not own it */
#define CAR_KIND_OWNED_FROM_START 0x80000000

/* parts_get_flags */
#define PART_NOT_SOLD 0x10000000  /* never reaches the shop */
#define PART_IN_SHOP_FROM_START 0x20000000
#define PART_OWNED_FROM_START 0x40000000
#define PART_AX 0x80000000  /* one of the F-Zero AX parts */

/* parts_get_flags of a booster: how the names of the parts make the name of a machine */
#define PART_NAME_COCKPIT_FIRST 0x1  /* the first word is the cockpit's, not the body's */
#define PART_NAME_THIRD_WORD 0x2  /* the third word of the booster ends the name */
#define PART_NAME_BOOSTER_SECOND 0x4  /* SECOND: the second name of the part is used */
#define PART_NAME_BODY_SECOND 0x8
#define PART_NAME_COCKPIT_SECOND 0x10

#endif
