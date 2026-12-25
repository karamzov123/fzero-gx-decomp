#ifndef GAME_COURSE_ID_H
#define GAME_COURSE_ID_H

/* Course numbers, as stage_get_course_id returns them and as the stNN files are numbered. The names are retail's own
 * (background_course_names); a number missing here has no name there. */
enum {
    COURSE_TWIST_ROAD = 1,
    COURSE_SERIAL_GAPS = 3,
    COURSE_MULTIPLEX = 5,
    COURSE_AERO_DIVE = 7,
    COURSE_LOOP_CROSS = 8,
    COURSE_HALF_PIPE = 9,
    COURSE_INTERSECTION = 10,
    COURSE_MOBIUS_RING = 11,
    COURSE_LONG_PIPE = 13,
    COURSE_DRIFT_HIGHWAY = 14,
    COURSE_CYLINDER_KNOT = 15,
    COURSE_SPLIT_OVAL = 16,
    COURSE_UNDULATION = 17,
    COURSE_DRAGON_SLOPE = 21,
    COURSE_TRIDENT = 24,
    COURSE_LATERAL_SHIFT = 25,
    COURSE_SURFACE_SLIDE = 26,
    COURSE_ORDEAL = 27,
    COURSE_SLIM_LINE_SLITS = 28,
    COURSE_DOUBLE_BRANCHES = 29,

    /* the six arcade courses */
    COURSE_SCREW_DRIVE = 31,
    COURSE_METEOR_STREAM = 32,
    COURSE_CYLINDER_WAVE = 33,
    COURSE_THUNDER_ROAD = 34,
    COURSE_SPIRAL = 35,
    COURSE_SONIC_OVAL = 36,

    /* the story chapters (story_mode_chapters); retail also names the first one "Sonic Oval" */
    COURSE_STORY_1 = 37,
    COURSE_STORY_2,
    COURSE_STORY_3,
    COURSE_STORY_4,
    COURSE_STORY_5,
    COURSE_STORY_6,
    COURSE_STORY_7,
    COURSE_STORY_8,
    COURSE_STORY_9,

    /* the stage behind the winning scene (winning.c) */
    COURSE_WINNING = 50,
};

#endif
