# Lost code

Some functions of the original game cannot be recovered. The programmers wrote them, but nothing called them in the
finished game, so the original linker left their instructions out of the disc. What stayed behind is what they used:
numbers, strings, or the order of variables in memory.

We still have to put those leftovers at the right address, or the rebuilt files differ from the retail ones. So each lost
function has a small stand-in. The stand-in only makes the compiler emit the leftovers. Our linker then drops the
stand-in too, as the original linker dropped the real function (see `strip_allow.txt` of each module).

**A stand-in shows what is left, not what the original did.** Its name and body are ours.

In the source each one has a comment that starts with `LOST CODE` and the marker
`STRIPPED-FUNCTION STAND-IN, not original code`. By the owner's decision of 2026-12-17 (docs/ASM_POLICY.md, 3a) a
stand-in is **not** a compiler-diff device: other matching decompilations keep the same kind of stand-in (TWW's
`static void dummy()` functions and `DEAD_STRING`, Super Mario Sunshine, Mario Kart: Double Dash, Sonic Heroes, MK
Deception) and count it as finished source. It is counted on its own (`lost_code` in `tools/scope_metrics.py`),
neither as a device nor as natural C, and it is replaced by a real body when evidence for the original turns up.

## Where they are

45 stand-ins, counted by `uv run tools/scope_metrics.py` (`lost_code`).

| File | Stand-in | What is left in retail | What we checked |
|---|---|---|---|
| `dol/adx/adx_fini.c` | `ADXF_GetNumCmd` | The order of the ADXF work areas in `.bss` | Nothing in GX calls it; name and body follow the CC0 MK Deception decomp (ADX 7.17, GX has 7.07), provenance in `state/sdkimports/stripped.json` |
| `dol/adx/cri_cvfs.c` | `cvFsGetFileSize` | Its four messages in `.rodata` and the order of the work areas in `.bss` | Nothing in GX calls it; name and body follow the CC0 MK Deception decomp, provenance in `state/sdkimports/stripped.json` |
| `dol/av/avload.c` | `AvTextureListCreateTexObjs` | 0.0f and the unsigned conversion constant at the start of the pool, ahead of av_load_init_tex_obj's 10.0f | No function left in the file uses them in that order; Super Monkey Ball's version of the library has a texture-object builder at this place (evidence only, the body is written from this file's routines) |
| `dol/av/avmaterial.c` | `avmaterial_stripped_layout` | The order of `.bss`, and 0.0 and 255.0 at the start of the pool | F-Zero AX has the same order and no such function either |
| `rel/customize/customize.c` | `customize_layout_rodata_0` | 0, 320, 240, 0.001, 0.01, 0.5, 480, 2 | No file kept a copy of its body |
| `rel/customize/customize.c` | `customize_layout_rodata_face` | "chara" and other strings, a white colour, literals | No copy of the body in any module |
| `rel/interview/interview.c` | `interview_layout_rodata_200` | 9.0, 0.04, 1.04 | No function reads the three together |
| `rel/main_rel/_prolog.c` | `prolog_stripped_file_name` | The string "main.c" | No reader in GX, and F-Zero AX lacks the string |
| `rel/main_rel/bg_cas_c.c` | `emb_projection_stripped_1` | A run of numbers | No reader, and no other function has the run |
| `rel/main_rel/bg_cas_c.c` | `emb_projection_stripped_2` | A run of numbers | No reader, and no other function has the run |
| `rel/main_rel/bg_lig_b.c` | `bg_lig_b_stripped_spawner_a` | An up vector, a zero vector and numbers | 0.008 is read nowhere else; the closest function shares 31% of the numbers |
| `rel/main_rel/bg_lig_b.c` | `bg_lig_b_stripped_spawner_b` | An up vector | Same search |
| `rel/main_rel/bg_win_c.c` | `bg_win_c_layout_rodata_DD68` | A colour and twenty numbers | 3.3 is read nowhere else; the closest function shares 39% of the numbers |
| `rel/main_rel/camera_b.c` | `camera_b_stripped_literals`, `camera_b_stripped_vectors` | 0.02, 64, 135, and two zero vectors | The numbers never occur together elsewhere |
| `rel/main_rel/camera_c.c` | `camera_c_stripped_pers` | The position of 55.0 | Plain helpers give the same order, but then MWCC inlines four functions that retail calls |
| `rel/main_rel/camera_c.c` | `camera_c_stripped_half` | The position of 0.5 | Same as above |
| `rel/main_rel/coli_b.c` | `car_phys_stripped_1` | 0.25, 0.07, 0.2, 0.84, 2.0 | 0.84 and 0.07 are read nowhere in retail |
| `rel/main_rel/effect_car.c` | `effect_car_stripped_0` | A run of numbers | Any overlap with other functions looks like chance |
| `rel/main_rel/effect_car.c` | `effect_car_stripped_1` | A run of numbers | Any overlap with other functions looks like chance |
| `rel/main_rel/effect_car.c` | `effect_car_stripped_2` | A run of numbers | Any overlap with other functions looks like chance |
| `rel/main_rel/effect_car.c` | `effect_car_stripped_3` | A run of numbers | Any overlap with other functions looks like chance |
| `rel/main_rel/effect_car.c` | `effect_car_stripped_5` | A run of numbers | Any overlap with other functions looks like chance |
| `rel/main_rel/effect_car.c` | `effect_car_stripped_6` | A run of numbers | Any overlap with other functions looks like chance |
| `rel/main_rel/effect_car.c` | `effect_car_stripped_7` | A run of numbers | Any overlap with other functions looks like chance |
| `rel/main_rel/game.c` | `game_debug_scenario` | "Clear Scenario8" and three more debug strings, and the order in which the file first uses its pools | No retail code reads the strings |
| `rel/main_rel/ghost.c` | `ghost_probe_7E9E8` | The position of one variable | Reversed function order does not explain it |
| `rel/main_rel/ghost.c` | `ghost_debug_strings` | Ghost battle names and time formats | F-Zero AX uses the strings in a banner, but its numbers are missing here, so GX had another function |
| `rel/main_rel/live_camera.c` | `live_camera_layout_rodata_130` | 17.0, -1.0, 0.4f, 0.4 | No function has the run |
| `rel/main_rel/live_camera.c` | `live_camera_layout_rodata_1c8` | 0.03 | No function of the file reads it |
| `rel/main_rel/phys.c` | `phys_stripped_model_names` | "BIGROCK02" and "C38_ROAD02" | No reader |
| `rel/main_rel/phys.c` | `phys_stripped_axis`, `phys_stripped_yellow` | An axis vector, six green colours, 200.0 and a yellow colour | No reader |
| `rel/main_rel/relocation.c` | `relocation_stripped_print_header` | The 13 format strings of a module header dump, at the start of `.data` | The strings name the fields of `OSModuleHeader` in order; nothing in GX refers to them |
| `rel/main_rel/screen_effect_b.c` | `screen_effect_b_data_tail` | "FC" and "ROAD_MDL_NOCOLI" | No reader in any region, and F-Zero AX lacks the strings |
| `rel/main_rel/som.c` | `som_probe_1810` | The position of the decoder's thread object in `.bss`, right after its argument block | The only retail user, fn_1_13018, comes after the functions that first use the reader state; F-Zero AX has no thread start either |
| `rel/main_rel/sel_static_disp.c` | `sel_static_disp_stripped_head` | 50.0, 0.75, 0.5, 100.0, 12.0 (not in the Japanese build), 24.0 at the head of `.rodata`, before the first function | No retail function reads them from this position; other functions only reuse the pooled words |
| `rel/main_rel/sel_static_disp.c` | `sel_static_disp_stripped_scales` | 0.87, 9.0 and 0.65 between sels_disp_car_ratings_row and sels_get_car_ratings | Other functions read the words, but none in .text creates them at this position |
| `rel/main_rel/sprite.c` | `sprite_scale_80_60` | 80.0 and 60.0 | No retail code refers to them |
| `rel/profile/profile.c` | `profile_layout_rodata_4` | 0, 320, 240, 0.001, 0.01, 0.5, 480, 2 | No file kept a copy of its body |
| `rel/sel/sel.c` | `sel_stripped_rodata_4` | 0, 320, 240, 1e-5, 1e-4, 0.5, 480, 2 | No file kept a copy of its body |
| `rel/sel/sel_b.c` | `sel_stripped_pulse` | 0.07 | F-Zero AX has a size-pulse helper here with the same number; one number is too little to write it into GX |
| `rel/sel/sel_b.c` | `sel_stripped_card_report` | "MemCard %d", "Pad[%1d]:" and seven more strings | F-Zero AX has neither the function nor the strings |
| `rel/sel/sel_b.c` | `sel_stripped_report_sizes` | 0.75 and 250.0 | F-Zero AX has nothing at this place |
| `rel/title/operation.c` | `operation_layout_rodata_160` | 15, 320, 640, 1, 150, 0.1, 20, 0.83 | 0.1 is read nowhere, and no page has this order |
| `rel/winning/winning.c` | `winning_stripped_suffix` | 9.0 and 1.04 | No function reads the two together |

`customize.c` also has two unread pieces of `.bss` (a word at 0x14 and 332 bytes at the end). They may be lost code or
unused variables; they carry a plain note ("Unknown retail objects, not code steering", owner decision C71(12)), not a
device marker.

## If you want to solve one

- Look for evidence first: another function, module or region that uses the same numbers in the same order, or an older
  build that still has the function.
- Do not write a body because it looks likely. Many different functions would leave the same numbers.
- If you do find evidence, write the function, say in a `REVIEW NOTE` what is inferred and from what, and remove its line
  here.
