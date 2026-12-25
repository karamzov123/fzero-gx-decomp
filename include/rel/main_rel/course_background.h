#ifndef REL_MAIN_REL_COURSE_BACKGROUND_H
#define REL_MAIN_REL_COURSE_BACKGROUND_H

#include "types.h"

/* The backgrounds, named after their files (background_file_names) */
enum {
    BACKGROUND_NONE,
    BACKGROUND_MUT, /* Mute City */
    BACKGROUND_POR, /* Port Town */
    BACKGROUND_POR_S, /* Port Town of the story */
    BACKGROUND_BIG, /* Big Blue */
    BACKGROUND_BIG_S, /* Big Blue of the story */
    BACKGROUND_LIG, /* Lightning */
    BACKGROUND_LIG_S, /* Lightning of the story */
    BACKGROUND_SAN, /* Sand Ocean */
    BACKGROUND_SAN_S, /* Sand Ocean of the story */
    BACKGROUND_FOR, /* Green Plant */
    BACKGROUND_FIR, /* Fire Field */
    BACKGROUND_FIR_S, /* Fire Field of the story */
    BACKGROUND_CAS, /* Casino Palace */
    BACKGROUND_MET, /* Outer Space */
    BACKGROUND_TOW, /* Aeropolis */
    BACKGROUND_ELE, /* Cosmo Terminal */
    BACKGROUND_COM, /* Mute City of Sonic Oval */
    BACKGROUND_COM_S, /* Mute City of the story */
    BACKGROUND_RAI, /* Phantom Road */
    BACKGROUND_WIN_GX, /* the winner's stage */
};

extern u8 background_index_by_course[0x70]; /* Course index to background */
extern u8 background_venue_ids[0x18]; /* Background to icon index */

#endif
