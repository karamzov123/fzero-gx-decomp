#ifndef SASND_SASND_MODES_H
#define SASND_SASND_MODES_H

#include "dol/sound_mode.h"

/* SndVoice.playState */
enum {
    SND_PLAY_STOPPED = 0,
    SND_PLAY_PLAYING = 1,
    SND_PLAY_RELEASING = 2, /* fades out after the key off */
};

/* outputMode of the driver */
enum {
    SND_OUTPUT_MONO = 0,
    SND_OUTPUT_STEREO = 1,
    SND_OUTPUT_SURROUND = 2,
    SND_OUTPUT_DPL2 = 3, /* Dolby Pro Logic II */
};

/* auxAFxType and auxBFxType of the driver */
enum {
    SND_FX_REVERB_STD = 0,
    SND_FX_REVERB_HI = 1,
    SND_FX_CHORUS = 2,
    SND_FX_DELAY = 3,
    SND_FX_REVERB_HI_DPL2 = 4, /* needs SND_OUTPUT_DPL2 */
    SND_FX_NONE = 255,
};

/* SndNote.exclusiveMode, SndVoice.exclusiveMode */
#define SND_EXCLUSIVE_SLOT_REPLACES 0x1  /* ends the voices of its group in the same slot */
#define SND_EXCLUSIVE_SLOT_REFUSED 0x2  /* does not start while its group plays in the same slot */
#define SND_EXCLUSIVE_BANK_REPLACES 0x4  /* the same for all slots */
#define SND_EXCLUSIVE_BANK_REFUSED 0x8
#define SND_EXCLUSIVE 0x80  /* alone: ends the same note of the same slot */

#endif
