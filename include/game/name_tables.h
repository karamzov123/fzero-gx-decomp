#ifndef GAME_NAME_TABLES_H
#define GAME_NAME_TABLES_H

/* String tables every module reads. Hand-owned. */

extern char *lbl_1_data_20B14[45];     /* rob.c: name of each character in capitals, for the debug displays */
extern char *lbl_1_data_20D1C[45];     /* rob.c: file name stem of each character's models, motions and faces */
extern char *lbl_1_data_2BD54[111][6]; /* background.c: course names, [course][lbl_801A66B4 text language] */
extern char *lbl_1_data_21078[45];     /* rob.c: pilot names in Japanese (Shift-JIS), by character number */
extern char *lbl_1_data_212A8[45];     /* rob.c: pilot names in English, by character number */
extern char *lbl_1_data_2AA24[22];     /* background.c: venue names in English, by venue number */
extern char *lbl_1_data_2AB54[22];     /* background.c: venue names in Japanese (Shift-JIS), by venue number */
extern const char *lbl_1_data_418D4[6]; /* sel_static_disp.c: "Please wait a moment.", by lbl_801A66B4 text language */

#endif
