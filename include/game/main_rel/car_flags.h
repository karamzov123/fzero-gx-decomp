#ifndef GAME_MAIN_REL_CAR_FLAGS_H
#define GAME_MAIN_REL_CAR_FLAGS_H

/* The flag words of CarBody (game/main_rel/car_types.h), named by the code that sets and reads each bit. */

/* CarBody.flags */
#define BODY_CAN_RESTART 0x1 /* after a crash or a fall the machine is put back on the course */
#define BODY_AIRBORNE 0x2
#define BODY_LONG_AIRBORNE 0x4 /* in the air for more than ten frames */
#define BODY_SPIN_ATTACK 0x8
#define BODY_LANDED 0x10 /* touched the ground in this frame */
#define BODY_BOOSTING 0x20
#define BODY_BOOST_PRESSED 0x40
#define BODY_ENERGY_OUT 0x80
#define BODY_NO_DRIFT_CAMERA 0x100 /* the camera does not follow a drift (MachineParameters.body_flags, bit 0) */
#define BODY_CPU 0x200 /* a rival, not a player */
#define BODY_RUNNING 0x400 /* started, so it hovers */
#define BODY_OUT_OF_COURSE 0x800
#define BODY_COMBO_PRESSED 0x1000  /* the button combination of PadControl.requests 0x10; nothing reads it */
#define BODY_ACCEL_TAPPED 0x2000   /* the accelerator went down in this frame */
#define BODY_DRIFTING 0x4000
#define BODY_START_HOLD 0x8000     /* held on the grid or while it is put back */
#define BODY_FINISHED 0x10000
#define BODY_SIDE_ATTACK 0x20000
#define BODY_LAP_DONE 0x40000      /* crossed the line in this frame */
#define BODY_ENGINE_KICK 0x80000   /* the engine gets power; sound.c plays it */
#define BODY_LAUNCHED 0x100000     /* left the start hold in this frame */
#define BODY_PLATE_BOOST 0x200000  /* the boost comes from a boost plate */
#define BODY_ON_BOOST_PLATE 0x400000
#define BODY_HIT_WALL 0x800000
#define BODY_PUSHED 0x1000000      /* the course pushed it back without a wall hit */
#define BODY_HIT_CAR 0x2000000
#define BODY_CPU_CONTROL 0x4000000 /* driven by the computer: a rival, or a player after the goal */
#define BODY_RETIRED 0x8000000
#define BODY_TIME_UP 0x10000000
#define BODY_NOT_RANKED 0x20000000 /* no place, no progress; nothing in retail sets it */
#define BODY_CRASHED 0x40000000
#define BODY_PART_FLAG_2 0x80000000 /* MachineParameters.body_flags, bit 1; nothing reads it */

/* CarBody.flags2 */
#define BODY2_USED_PIT 0x1 /* no bonus for a race without recovery */
#define BODY2_JUMPED 0x2   /* thrown up by a jump plate or as a wreck, until it lands */
#define BODY2_WHEEL_INPUT 0x4
#define BODY2_UPDATED 0x8 /* the physics ran in this frame */
#define BODY2_WRECKED 0x10
#define BODY2_WRECK_TUMBLES 0x20
#define BODY2_ENERGY_CHEAT 0x40 /* gained energy in a way the race does not allow: no record */
#define BODY2_EXPLODED 0x80
#define BODY2_EXPLODES 0x100 /* the explosion starts in this frame */
#define BODY2_TOUCHED_LAVA 0x200

/* CarBody.surface_flags: what the machine touches in this frame */
#define SURFACE_LAVA 0x2000000
#define SURFACE_JUMP_PLATE 0x4000000
#define SURFACE_PIT 0x8000000
#define SURFACE_BOOST_PLATE 0x10000000
#define SURFACE_DIRT 0x20000000
#define SURFACE_MINE 0x40000000
#define SURFACE_ICE 0x80000000

/* Car.flags, and CarLoadEntry.flags, whose highest four bits are the players' ports (0x80000000 >> port) */
#define CAR_FLAG_NO_FLASH 0x40000     /* drawn without the added flash color */
#define CAR_FLAG_COMMON_FILES 0x100000 /* uses the files of car_get_common_file_name */
#define CAR_FLAG_DESTROYED 0x200000   /* drawn as the wreck model */
#define CAR_FLAG_LOADED 0x400000
#define CAR_FLAG_GONE 0x1000000       /* the wreck has disappeared */
#define CAR_FLAG_CUSTOM 0x4000000     /* built from three parts */

#endif
