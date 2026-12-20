#ifndef GAME_REL_MODULE_H
#define GAME_REL_MODULE_H

/* The entry points the loaded module's prolog installs for rel_loader.c (defined there). Hand-owned. */
extern void (*lbl_1_bss_7167C)(void); /* called by rel_loader_call_hook_0 */
extern void (*lbl_1_bss_71680)(void); /* called by rel_loader_call_hook_1 */
extern void (*lbl_1_bss_71684)(void); /* called by rel_loader_call_hook_2 */
extern void (*lbl_1_bss_71688)(void); /* called by rel_loader_scene_main */
extern void (*lbl_1_bss_7168C)(void); /* called by rel_loader_call_hook_3 */

#endif
