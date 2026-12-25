#ifndef DOL_SND_MESSAGE_H
#define DOL_SND_MESSAGE_H

/* Messages to the sound driver (dol/sasnd). They go into a queue that SndUpdate() reads. */

/* SndSendSystemCommand(bank, message, value); bank 0x10 means every bank */
#define SND_STOP_ALL 0xA0000100  /* every voice but the ones of the highest priority, and the tracks */
#define SND_STOP_NOTES 0xA0000200
#define SND_STOP_SOUNDS 0xA0000300  /* the notes with a level of their own: sound effects */
#define SND_STOP_TRACKS 0xA0000400
#define SND_STOP_ALL_OF_BANK 0xA0001100
#define SND_STOP_NOTES_OF_BANK 0xA0001200
#define SND_STOP_SOUNDS_OF_BANK 0xA0001300
#define SND_OUTPUT_TO_STEREO 0xA0000800
#define SND_OUTPUT_TO_MONO 0xA0000900
#define SND_MASTER_VOLUME 0xA0010000
#define SND_PAUSE_SEQUENCES 0xA0020000  /* of a bank */
#define SND_RESUME_SEQUENCES 0xA0030000
#define SND_BANK_SELECTED_VOLUME 0xA0040000
#define SND_BANK_SELECTED_VOLUME_BIAS 0xA0050000
#define SND_BANK_PITCH 0xA0070000
#define SND_FADE_IN_SEQUENCE 0xA0090000  /* how fast the next sequence fades in */
#define SND_FADE_OUT_SEQUENCES 0xA00A0000
#define SND_BANK_VOLUME 0xA0100000  /* SndMix.defaultVolume */
#define SND_BANK_VOLUME_BIAS 0xA0110000  /* SndMix.defaultVolumeBias */
#define SND_SELECT_LIST 0xA0190000
#define SND_BANK_NOTE_VOLUME 0xA01C0000  /* only for the notes of sequences */
#define SND_PART_CULL_WHEN_SILENT 0xA0280000
#define SND_PART_KEEP_WHEN_SILENT 0xA0290000
#define SND_MASTER_LEVEL 0xA0310000
#define SND_UNFLAGGED_SLOT_LEVEL 0xA0340000
#define SND_FLAGGED_SLOT_LEVEL 0xA0400000

/* SndSendTrackCommand(track, message, value): a track is a sound that the game keeps changing, such as an engine */
#define SND_TRACK_PROGRAM 0xA5000000  /* loads a record of the bank */
#define SND_TRACK_VOLUME 0xA5100000
#define SND_TRACK_PAN 0xA5200000
#define SND_TRACK_SURROUND_PAN 0xA5300000
#define SND_TRACK_AUX_A 0xA5400000  /* how much goes to the first effect */
#define SND_TRACK_AUX_B 0xA5500000
#define SND_TRACK_BANK 0xA5700000  /* sent by SND_TRACK_PROGRAM */
#define SND_TRACK_PLAY 0xA6000000  /* with a key; 0 stops the track */
#define SND_TRACK_COARSE_PITCH 0xA7000000
#define SND_TRACK_FINE_PITCH 0xA7100000
#define SND_TRACK_LEVEL 0xA7200000

/* SndSendControlChange(bank, part, message, value): MIDI controllers. The _NEXT ones do not change the notes that sound already. */
#define SND_CONTROL_VOLUME 0xB0070000
#define SND_CONTROL_PAN 0xB00A0000
#define SND_CONTROL_AUX_A 0xB00D0000
#define SND_CONTROL_AUX_B 0xB00E0000
#define SND_CONTROL_VOLUME_NEXT 0xB0270000
#define SND_CONTROL_PAN_NEXT 0xB02A0000
#define SND_CONTROL_AUX_A_NEXT 0xB02D0000
#define SND_CONTROL_AUX_B_NEXT 0xB02E0000
#define SND_CONTROL_SOUND_OFF 0xB0780000

/* SndSendFxCommand(message, bank << 8 | effect) */
#define SND_FX_START 0xA4000000
#define SND_FX_BANK 0xA4700000  /* sent by SND_FX_START */

/* SndSendCommand(): starts a sequence of the music bank; its number goes into bits 8-14 */
#define SND_PLAY_SEQUENCE 0xA8000000

#endif
