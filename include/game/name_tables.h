#ifndef GAME_NAME_TABLES_H
#define GAME_NAME_TABLES_H

/* String tables every module reads. Hand-owned. */

extern char *rob_test_chara_names[45];     /* rob.c: name of each character in capitals, for the debug displays */
extern char *rob_chara_file_names[45];     /* rob.c: file name stem of each character's models, motions and faces */
extern char *background_course_names_by_language[111][6]; /* background.c: course names, [course][main_language text language] */
extern char *rob_chara_names_japanese[45];     /* rob.c: pilot names in Japanese (Shift-JIS), by character number */
extern char *rob_chara_names[45];     /* rob.c: pilot names in English, by character number */
extern char *background_venue_names[22];     /* background.c: venue names in English, by venue number */
extern char *background_venue_names_jp[22];     /* background.c: venue names in Japanese (Shift-JIS), by venue number */
extern const char *sels_wait_messages[6]; /* sel_static_disp.c: "Please wait a moment.", by main_language text language */

#endif
