#ifndef REL_CUSTOMIZE_EMB_PASTE_EDITOR_API_H
#define REL_CUSTOMIZE_EMB_PASTE_EDITOR_API_H

#include "types.h"
#include "game/machine_record.h"

/* rel/customize/emb_paste_editor.c */
void emb_paste_set_event_managers(TaskManager *main_event_manager, TaskManager *draw_event_manager);
void emb_paste_clear_event_managers(void);
void emb_paste_set_garage_slot(u8 card_slot, u8 garage_slot, MachineRecord *records);
void emb_paste_init(void);
void emb_paste_main(void);
void emb_paste_exit(void);
void customize_emb_topmenu_init(void);
void customize_emb_topmenu_main(void);
void customize_emb_topmenu_exit(void);
void customize_emb_menu_init(void);
void customize_emb_menu_main(void);
void customize_emb_menu_exit(void);
void customize_emb_pro_init(void);
void customize_emb_pro_main(void);
void customize_emb_pro_exit(void);
void customize_emb_mem_init(void);
void customize_emb_mem_main(void);
void customize_emb_mem_exit(void);

#endif
