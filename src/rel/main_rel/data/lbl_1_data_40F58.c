/* Imported data, string literals restored by tools/consolidate/data_strings.py; provenance in state/dataimports/. */
#include "types.h"
#include "version.h"
#include "rel/main_rel/data/lbl_1_data_41158.h"


char lbl_1_data_40F58[4] __attribute__((aligned(8))) = "NON";

#pragma explicit_zero_data on
__declspec(section ".data") Data_lbl_1_data_41158 lbl_1_data_41158 __attribute__((aligned(8))) = {
    (u8 *)&lbl_1_data_40F58,
    (u8 *)"MASTER RECV",
    (u8 *)"MASTER SEND",
    (u8 *)"SLAVE SEND",
    (u8 *)"SLAVE RECV",
    (u8 *)"INIT",
    (u8 *)"TEST",
    (u8 *)"TESTEND",
    (u8 *)"SETUP",
    (u8 *)"SETUP_DONE",
    (u8 *)"SETUP_COUNTER",
    (u8 *)"SETUP_CNT_DONE",
    (u8 *)"UNLINK",
    (u8 *)"COIN",
    (u8 *)"ENTRY_WAIT",
    (u8 *)"CHALLENGER",
    (u8 *)"CHALLENGER_OK",
    (u8 *)"ENTRY",
    (u8 *)"ENTRY_OK",
    (u8 *)"SINGLECHECK",
    (u8 *)"SINGLECHECK_OK",
    (u8 *)"COURSE",
    (u8 *)"COURSE_OK",
    (u8 *)"COURSE_DATA",
    (u8 *)"COURSE_DATA_OK",
    (u8 *)"MACHINE",
    (u8 *)"MACHINE_OK",
    (u8 *)"CONFIG",
    (u8 *)"CONFIG_OK",
    (u8 *)"COUNTERADJUST",
    (u8 *)"LINKWAIT",
    (u8 *)"LINKWAITOK",
    (u8 *)"LINKSEL",
    (u8 *)"LINKDELIVERYSTART",
    (u8 *)"LINKDELIVERY",
    (u8 *)"LINKDELIVERYOK",
    (u8 *)"LINKSELOK",
    (u8 *)"COURSEVIEW",
    (u8 *)"COURSEVIEW_OK",
    (u8 *)"LINKREQ",
    (u8 *)"LINKSTANDBY",
    (u8 *)"LINKOK",
    (u8 *)"LINK",
    (u8 *)"PAUSE",
    (u8 *)"ERROR"
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4120C[31] __attribute__((aligned(4))) = "Controller %d is disconnected\n";
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4122C[4] __attribute__((aligned(4))) = {
    0x00U, 0x00U, 0x00U, 0x00U
};
#pragma explicit_zero_data reset

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_41230[68] __attribute__((aligned(4))) = "\203R\203\223\203g\203\215\201[\203\211%d\202\252\202\312\202\257\202\304\202\242\202\334\202"
    "\267\n\203R\203\223\203g\203\215\201[\203\211\203|\201[\203g%d\202\311\202\263\202\265\202\304"
    "\202\255\202\276\202\263\202\242\000\000";
#pragma explicit_zero_data reset

char lbl_1_data_41274[29] __attribute__((aligned(4))) = "Please set up your machine. ";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_41294[36] __attribute__((aligned(4))) = "\203}\203V\203\223\202\360\203Z\203b\203e\203B\203\223\203O\202\265\202\304\202\255\202\276\202"
    "\263\202\242\201B\000";
#pragma explicit_zero_data reset

#if VERSION == VERSION_JPN
char lbl_1_data_412B8[] = "Please set up your machine. By stick LR. ";
#else
char lbl_1_data_412B8[66] __attribute__((aligned(4))) = "Press the Control Stick Left or Right to select Machine Settings.";
#endif
#if VERSION == VERSION_PAL
char help_select_settings_german[] = "Dr\374cke \203\255 nach rechts oder links, um die Einstellung des Gleiters zu w\344hlen.";
char help_select_settings_french[] = "Utilisez le Stick directionnel pour la mise au point de la machine.";
char help_select_settings_spanish[] = "Mueve el Stick de Control a derecha o izquierda para seleccionar la configuraci\363n de la nave.";
char help_select_settings_italian[] = "Muovi il Control Stick a sinistra e a destra per  scegliere le impostazioni vettura.";
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_412FC[68] __attribute__((aligned(4))) = "\203R\203\223\203g\203\215\201[\203\213\203X\203e\203B\203b\203N\202\314\215\266\211E\202\305"
    "\201A\203}\203V\203\223\202\360\203Z\203b\203e\203B\203\223\203O\202\265\202\304\202\255\202\276"
    "\202\263\202\242\201B\000";
#pragma explicit_zero_data reset

#if VERSION == VERSION_JPN
char lbl_1_data_41340[] = " Decide";
#else
char lbl_1_data_41340[7] __attribute__((aligned(4))) = " Enter";
#endif
#if VERSION == VERSION_PAL
char help_enter_german[] = " O.K.";
char help_enter_french[] = " Confirmer";
char help_enter_spanish[] = " Confirmar";
char help_enter_italian[] = " Conferma";
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_41348[8] __attribute__((aligned(4))) = " \214\210\222\350\000\000";
#pragma explicit_zero_data reset

char lbl_1_data_41350[8] __attribute__((aligned(4))) = " Cancel";
#if VERSION == VERSION_PAL
char help_cancel_german[] = " Abbruch";
char help_cancel_french[] = " Annuler";
char help_cancel_spanish[] = " Cancelar";
char help_cancel_italian[] = " Esci";
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_41358[12] __attribute__((aligned(4))) = " \203L\203\203\203\223\203Z\203\213";
#pragma explicit_zero_data reset

#if VERSION == VERSION_JPN
char lbl_1_data_41364[] = " Select color";
#else
char lbl_1_data_41364[14] __attribute__((aligned(4))) = " Change Color";
#endif
#if VERSION == VERSION_PAL
char help_change_color_german[] = " Farbe \344ndern";
char help_change_color_french[] = " Changer de couleur";
char help_change_color_spanish[] = " Cambiar color";
char help_change_color_italian[] = " Cambia colore";
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_41374[8] __attribute__((aligned(4))) = " \220F\221\326\202\246";
#pragma explicit_zero_data reset

#if VERSION == VERSION_PAL
char lbl_1_data_4137C[] = " Return";
#else
char lbl_1_data_4137C[9] __attribute__((aligned(4))) = " Return ";
#endif
#if VERSION == VERSION_PAL
char help_return_german[] = " Zur\374ck";
char help_return_french[] = " Retour";
char help_return_spanish[] = " Volver";
char help_return_italian[] = " Indietro";
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_41388[8] __attribute__((aligned(4))) = " \226\337\202\351\000\000";
#pragma explicit_zero_data reset

char lbl_1_data_41390[9] __attribute__((aligned(4))) = " Delete ";
#if VERSION == VERSION_PAL
char help_delete_german[] = " L\366schen ";
char help_delete_french[] = " Effacer ";
char help_delete_spanish[] = " Borrar ";
char help_delete_italian[] = " Cancella ";
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4139C[8] __attribute__((aligned(4))) = " \217\301\202\267\000\000";
#pragma explicit_zero_data reset

#if VERSION == VERSION_JPN
char lbl_1_data_413A4[] = " Load ghost";
#else
char lbl_1_data_413A4[12] __attribute__((aligned(4))) = " Load Ghost";
#endif
#if VERSION == VERSION_PAL
char help_load_ghost_german[] = " Geist laden";
char help_load_ghost_french[] = " Charger un fant\364me";
char help_load_ghost_spanish[] = " Cargar fantasmas";
char help_load_ghost_italian[] = " Fantasma";
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_413B0[16] __attribute__((aligned(4))) = " \203S\201[\203X\203g\203\215\201[\203h";
#pragma explicit_zero_data reset

#if VERSION == VERSION_JPN
char lbl_1_data_413C0[] = " Select ghost";
#else
char lbl_1_data_413C0[14] __attribute__((aligned(4))) = " Select Ghost";
#endif
#if VERSION == VERSION_PAL
char help_select_ghost_german[] = " W\344hle Geist!";
char help_select_ghost_french[] = " S\351lection du fant\364me";
char help_select_ghost_spanish[] = " Elegir fantasma";
char help_select_ghost_italian[] = " Seleziona";
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_413D0[16] __attribute__((aligned(4))) = " \203S\201[\203X\203g\221I\221\360\000\000";
#pragma explicit_zero_data reset

char lbl_1_data_413E0[10] __attribute__((aligned(4))) = " Pen size";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_413EC[12] __attribute__((aligned(4))) = " \203y\203\223\203T\203C\203Y";
#pragma explicit_zero_data reset

char lbl_1_data_413F8[8] __attribute__((aligned(4))) = " Rotate";
#if VERSION == VERSION_PAL
char help_rotate_german[] = " Drehen";
char help_rotate_french[] = " Pivoter";
char help_rotate_spanish[] = " Girar";
char help_rotate_italian[] = " Ruota";
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_41400[8] __attribute__((aligned(4))) = " \211\361\223]\000\000";
#pragma explicit_zero_data reset

#if VERSION == VERSION_JPN
char lbl_1_data_41408[] = " Reflect";
#else
char lbl_1_data_41408[8] __attribute__((aligned(4))) = " Invert";
#endif
#if VERSION == VERSION_PAL
char help_invert_german[] = " Umdrehen";
char help_invert_french[] = " Inverser";
char help_invert_spanish[] = " Invertir";
char help_invert_italian[] = " Rovescia";
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_41410[8] __attribute__((aligned(4))) = " \224\275\223]\000\000";
#pragma explicit_zero_data reset

char lbl_1_data_41418[6] __attribute__((aligned(4))) = " Help";
#if VERSION == VERSION_PAL
char help_help_german[] = " Hilfe";
char help_help_french[] = " Aide";
char help_help_spanish[] = " Ayuda";
char help_help_italian[] = " Aiuto";
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_41420[8] __attribute__((aligned(4))) = " \203w\203\213\203v";
#pragma explicit_zero_data reset

char lbl_1_data_41428[6] __attribute__((aligned(4))) = " Save";
#if VERSION == VERSION_PAL
char help_save_german[] = " Speichern";
char help_save_french[] = " Sauvegarder";
char help_save_spanish[] = " Guardar";
char help_save_italian[] = " Salva";
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_41430[8] __attribute__((aligned(4))) = " \203Z\201[\203u";
#pragma explicit_zero_data reset

#if VERSION == VERSION_JPN
char lbl_1_data_41438[] = " GarageLoad";
#else
char lbl_1_data_41438[13] __attribute__((aligned(4))) = " Load Garage";
#endif
#if VERSION == VERSION_PAL
char help_load_garage_german[] = " Fuhrpark laden";
char help_load_garage_french[] = " Charger le garage";
char help_load_garage_spanish[] = " Cargar garaje";
char help_load_garage_italian[] = " Carica Garage";
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_41448[16] __attribute__((aligned(4))) = " \203K\203\214\201[\203W\203\215\201[\203h";
#pragma explicit_zero_data reset

char lbl_1_data_41458[13] __attribute__((aligned(4))) = " Select slot";

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_41468[16] __attribute__((aligned(4))) = " \203X\203\215\203b\203g\221I\221\360\000\000";
#pragma explicit_zero_data reset

#if VERSION == VERSION_JPN
char lbl_1_data_41478[] = " remove emblem";
#else
char lbl_1_data_41478[11] __attribute__((aligned(4))) = " Peel off ";
#endif
#if VERSION == VERSION_PAL
char help_peel_off_german[] = " Abziehen";
char help_peel_off_french[] = " Enlever";
char help_peel_off_spanish[] = " Quitar";
char help_peel_off_italian[] = " Rimuovi";
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_41484[8] __attribute__((aligned(4))) = " \202\315\202\252\202\267";
#pragma explicit_zero_data reset

#if VERSION != VERSION_JPN
#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4148C[16] __attribute__((aligned(4))) = " Difficulty\201F\000\000";
#pragma explicit_zero_data reset
#if VERSION == VERSION_PAL
char help_difficulty_german[] = " Schwierigkeitsgrad:";
char help_difficulty_french[] = " Difficult\351:";
char help_difficulty_spanish[] = " Dificultad:";
char help_difficulty_italian[] = " Difficolt\340:";
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_4149C[12] __attribute__((aligned(4))) = " \223\357\210\325\223x\201F\000\000";
#pragma explicit_zero_data reset

char lbl_1_data_414A8[23] __attribute__((aligned(4))) = "The Next Course is %s.";
#if VERSION == VERSION_PAL
char help_next_course_german[] = "Die n\344chste Strecke ist %s.";
char help_next_course_french[] = "Prochaine course: %s.";
char help_next_course_spanish[] = "El siguiente circuito es %s.";
char help_next_course_italian[] = "La prossima pista \350 %s.";
#endif

#pragma explicit_zero_data on
__declspec(section ".data") char lbl_1_data_414C0[24] __attribute__((aligned(4))) = "\216\237\202\314\203R\201[\203X\202\315%s\202\305\202\267\201B\000\000\000";
#pragma explicit_zero_data reset
#endif

#if VERSION == VERSION_PAL
char help_save_changes_english[] = " Save changes";
char help_save_changes_german[] = " \304nderungen speichern";
char help_save_changes_french[] = " Sauvegarder les changements";
char help_save_changes_spanish[] = " Guardar cambios";
char help_save_changes_italian[] = " Salva i cambiamenti";
#endif
