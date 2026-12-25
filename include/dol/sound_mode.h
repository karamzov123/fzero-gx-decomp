#ifndef DOL_SOUND_MODE_H
#define DOL_SOUND_MODE_H

/* AXSetMode() */
enum {
    AX_MODE_STEREO = 0,
    AX_MODE_SURROUND = 1,
    AX_MODE_DPL2 = 2,
};

/* MIXSetSoundMode() */
enum {
    MIX_SOUND_MODE_MONO = 0,
    MIX_SOUND_MODE_STEREO = 1,
    MIX_SOUND_MODE_SURROUND = 2,
    MIX_SOUND_MODE_DPL2 = 3,
};

#endif
