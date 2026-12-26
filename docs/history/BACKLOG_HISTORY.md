# Backlog history

How the typed-data and naming items of [BACKLOG.md](../BACKLOG.md) were closed, moved here on 2026-12-25 when the last of them was done. Counts, old
`fn_`/`lbl_` names and words like "left" and "next" are those of the day each note was written; none of it is open work. What is worth keeping are the
measured laws (which spelling retail needs, and what was tried).

- **R5 (`unk_views`: 15 on 2026-12-23, 22 when this was written):** `src/rel/main_rel/memcard.c` (`memcard_update_check_mode`; removing the cast shrinks it by 8 bytes due to MWCC CSE), `src/rel/main_rel/effect_car.c` (18 sites), and `src/rel/main_rel/coli_b.c` (3 sites, `unk_4A0..4A8`).
- **R5 (`offset_views`: 255, `ptr_to_int`: 53, REL game code; first count 2,719):** `unk_views`/`addr_to_int` only
  caught two spellings. Dereferences of a cast at a constant offset (`*(u32 *)(sound + 0x38)`, `*(f32 *)((u8 *)obj + 8)`)
  are layouts not typed yet, and many hold pointers in `u32`, which a port to another pointer size cannot keep. Largest:
  memcard.c, coli_b.c, effect.c, accessory.c, rob.c, bg_cas_d.c, effect_car.c, sel_static_disp.c. Some sites are
  legitimate byte buffers or file formats; the counts are review queues. Typing them (shared struct headers, then
  member access) is now the largest open recompilation item; every rewrite must keep all three regions byte-identical.
  2026-12-17: 2,670 after the mathutil block (`lbl_801A6D00`, 46 files, 16 private type spellings) became one
  `MathutilData *` in `include/mathutil_data.h` (layout in `include/mathutil_lc.h`, 0x1C0 bytes); code identical in
  every file. Recipe and tools: `tools/consolidate/decl_census.py` ranks shared objects by distinct declaration
  spellings (131 left; next `lbl_801A66CC` 14, `lbl_1_rodata_26F8` 11, `lbl_1_bss_6EAD0` 11, `lbl_1_bss_D58` 10);
  `views_census.py` ranks byte-offset views per function and base; `retype_global.py SYMBOL LAYOUT.json OUTDIR
  FILES --include HEADER` rewrites each file's private declaration and views into member access (candidates only),
  keeping line numbers; the files it cannot convert (private struct views) are listed for hand edits; check every
  candidate with `tryfile.py`, then `gate.sh`. Wrong local prototypes surface as compile errors once the pointer is
  typed: fix them to the definition, but keep a caller's narrower parameter when retail truncates (burner.c's
  `fn_1_6A0C(u8, ...)`).
  Then `lbl_801A66CC` (14 spellings, 21 files): the 0xC00-byte scene work block. Its eleven private views were
  disjoint ranges of one struct, now `SceneWork` in `include/game/scene_work.h` with the draw-order table, frustum,
  lights and collision state types it embeds (coli.c and coli_b.c had identical private copies); a compile-time size
  check guards it. A block shared by subsystems is usually one struct: check the ranges before treating it as a
  union. In `lbl_1_data_2A7E0`, the saved order table (`unk_68`) and matrix buffer (`unk_78`) are pointers.
  The model loader and both `bg_san` views use the live `unk_3C` pointer, and `stcoli_get_unk14` returns the
  relocated zone pointer, not a course-file offset.
  Then `lbl_1_rodata_26F8` (11 spellings, 37 files: `FontDrawPacket`, `f32[22]`, `u32`, `char`, private structs and
  macro-view regions), the default text packet sprite.c defines: one `extern const FontDrawPacket` in font.h; copies
  are plain `packet = lbl_1_rodata_26F8;`. Its private 0x58-byte clones (`*_Copy88`, `PanelPacket`, `DrawPacket`,
  `PanelTemplate`...) are merged too: `unify_locals.py SYMBOL OWNED.h OWNED_NAME OUTDIR [FILE ...] [--write]` retypes
  every local copied from SYMBOL, resolving each access spelling (clone field, cast, word array) to a byte offset and
  then to the owned member. No view of the packet is left; vertex callbacks take `(const FontDrawPacket *, FontVertex
  *)`. Two traps: a clone's field names can be shifted against the owned ones (go by offset, car_colchg.c), and a
  clone's signed `glyph` needs `(s32)packet.image` in compares against an image id (enemy_ctrl_b.c). When a header change breaks the current
  file, `tryfile.py --vs-build` compares against the built objects; for sel/record.c it reports a GFZJ01 difference
  even for a no-op candidate (devprobe's region flags differ from that unit's real JP flags), so trust the build.
  Then four interface objects, one hand-owned header each in `include/game/`: `game_main.h` (game_main.c's shared
  scalars, 71 users), `pad_state.h` (the merged pad block is a fifth `GamePad`, 18 users), `sound_streams.h`
  (`SoundStreams`, 19 users) and `race_select.h` (`RaceSelect` `lbl_1_bss_8B3A0`, 0x14C bytes, 26 files, some 80 private
  struct views). The last one used `tools/consolidate/unify_views.py SYMBOL OWNED.h NAME OUTDIR FILES`: it resolves
  every private view to an offset and writes the owned member at that offset, so differing names do not matter, and
  drops the structs nothing names any more; `unify_scalar.py` does the same for scalars.
  Address shapes retail fixes in sel.c/sel_b.c: an s16 at `courses[i] + 0x14` read through `(u8 *)courses + i * 0x94 +
  0x14` (`addi; lhax`) is not reproduced by `courses[i].unk_14` (`add; lha 0x14`) in fn_10_C258, fn_10_C274,
  fn_10_E034 and fn_10_13ECC, which keep the byte form; `player = &players[port]; player->car = 6` gives the
  `add; sth 0xE` that `players[port].car = 6` (`sthx`) does not. Left there: `SelTbl`/`item` byte walks of one
  `RaceSelectCourse` and `MachineMenuSlot` strides in sel_static.c.
  Then twelve smaller shared objects, 50 files: the per-port pad arrays (`PADStatus`, `PadPortAxes`, `PadAxisValues` in
  `pad_state.h`), `light.h` (`LightDef`), `movie_display.h` (`MovieDisplay`), `scene_models.h` (the `init/*.gma`
  archives are `AvModelArchive *[7]`, so every `+ 8`/`+ n * 8` walk is `->entries[n].model`), `name_tables.h`
  (character file names `char *[45]`, course names `char *[111][6]`), `rel_module.h` and two scalars. Retail fixes
  two signs in `MovieDisplay`: movie.c reads `skip_mask` with `extsb`, title.c compares `skipped` with `cmpwi`.
  `fn_1_1461C8` needs `table[(s32)idx][lang]` with its u8 index. `structs.py` takes owned types from one table,
  `OWNED_HEADERS`. 
  Then `lbl_1_bss_38458` (efcmdl.gma) and `lbl_1_bss_38454` (common.gma), also `AvModelArchive *`, in 19 files. The
  Japanese efcmdl.gma orders its models differently; the offset pairs of nine files agree on one USA-to-Japan index
  map, now `EFFECT_MODEL_n` in `scene_models.h`. The effect records' `+0x34` member is the model pointer (was `u32`).
  `ptr_to_int` counts 3 more than before because byte loads into a `u32` hid those holds: what is left are `u32`
  locals in bg_common.c, background.c and effect_car.c that also carry other values, and `unk_1584` of the generated
  background state. Then the control records `lbl_1_bss_A88` (`PadControl` in `pad_state.h`; replay.c's `ReplayInput` was the same
  record) and their new-request bits `lbl_1_bss_CC0`; camera_b.c tests those with `FLAG_BIT`, a plain shift or mask is
  one instruction short. Then the save block `lbl_1_bss_718E0` (`SaveData`
  in `save_data.h`, 13 files) with the live controller settings it keeps (`lbl_1_data_2AC0..2B60`, `lbl_1_bss_AA0`).
  Then `lbl_1_bss_7F0C0` (`GameProgress` in `game_progress.h`, 11 files), its tail `lbl_1_bss_84420` and the course
  records `lbl_1_bss_25CD0`; game.c's `BurnerSlot` and spline_d.c's `SplineTimeTable` were the same 0x180-byte record.
  Then `lbl_1_bss_718C0` (`SaveRaceSelect *` in `save_data.h`, 6 files), pointing at `SaveData.unk_55C2` (the packed
  timestamp followed by `level[4]`, `group[6]`, and `RaceSelectPlayer players[4]`), retiring `Obj_1_bss_718C0` and
  `Obj_1_bss_718C0_Entry`.
  Then the pilot and venue name tables (`lbl_1_data_21078`, `212A8`, `2AA24`, `2AB54`) and the "Please wait" strings
  (`lbl_1_data_418D4`), 13 files, in `name_tables.h`.
  Then what game.c keeps of a finished race, in `race_result.h`: `lbl_1_bss_525C` (`RaceResult`: 30 racers, the
  player's `GamePlayer` and the VS order; car.c's byte at +0xF8 is `player.rank`), the shop arrival box `lbl_1_bss_5138`
  (`TicketMessage`, members named from its message strings) and the replay grid `lbl_1_bss_26B80` (`GridSlot`).
  Then the 0x81C0-byte garage machine, `MachineRecord` in `machine_record.h` (with its `MachineEntrant`, the 12 bytes
  replays store, its emblems and its parts): about 20 private copies in 15 files, sel.c's garage `lbl_10_bss_3C0[9]`
  and game.c's `lbl_1_bss_5480[4]`. sel_static_disp.c's `fn_1_131C08` keeps one byte-offset index: every typed spelling
  adds a register copy.
  emb_paste_editor.c, bg_cas_c.c, sel_b.c and the generated customize headers use it too; `id` relative to the first
  garage machine matches as `table + id - 41`, not `table[id - 41]`.
  Then the replay state `lbl_1_bss_7EFD8` and its 0x1014C-byte buffer (`ReplayState`, `ReplayBuffer` in `replay_state.h`;
  9300 inputs and four events close the allocated size exactly) in six files, and one `GXRenderModeObj`
  (`dolphin/gx/GXRenderMode.h`) for the render mode `lbl_801A6CF4`. replay.c's `fn_1_F38C0_finish` still steps two
  pointers through the state: indexed members give another register order.
  Then the 0xB4-byte machine parameters (`MachineParameterRecord` in `machine_parameters.h`) for the stock table
  `lbl_1_data_28060`, the three custom part tables and 17 private copies; car.c's `fn_1_82EDC` still copies the
  record as words from the table's fixed address.
  Then the globals whose declarations differed only in spelling (`lbl_1_data_3D544` is a `u32[4]`, the rep_memcard.c
  tables are in `rep_memcard_tables.h`); and those whose views disagreed on the contents: the HUD's
  mission values `lbl_1_bss_84` (`hud_source.h`), the fog channels `lbl_1_bss_6D620` (`fog_channel.h`), the card file
  table `lbl_1_bss_77380` (`card_file.h`), the fixed camera `lbl_1_bss_7ADE8` (`bg_for_camera.h`) and the course light
  tables `lbl_1_data_2A8D8`/`2A92C` (`LightPair` in `light.h`). sel.c's `lbl_1_bss_8B5F4` stays volatile: without it
  `_prolog` and `fn_10_5230` differ. The mode modules' conflicts are gone too (`render_view.h`, `sofdec/mpv_tables.h`,
  `trk_state.h`). `decl_census.py` now lists only `lbl_1_bss_8B5F4` (`lbl_3_bss_6DE20` is unified as `u8[0xFD40]`; `toolkit_b.c` indexes it by `0xA20` stride, preserving the `0x20`-byte tail). Offset views, by `views_census.py`: driver.c's default
  poses (`DriverPose` in `driver_pose.h`, 44 entries) and the effects (`EffectObject` in `effect.h`: every
  handler in effect.c, its two arrays, and 19 spawn records in effect_car.c). All callers of `fn_1_58E3C` now use
  its shared `EffectObject` declaration, including bg_aur.c, bg_lig_b.c, burner.c and car.c.
  bg_cas_d.c now shares the emitter layout across spawn, update and draw, and the drift field across
  initialization and update. Screen capture setup uses `ScreenCaptureRect`; rob.c loads and releases
  skeletons through the animation system's 26 slots. These changes removed 218 offset views.
  The CRI MPV decoder handle is one type, `MPVContext` in `sofdec/mpv_context.h` (GX's 0x2000-byte Ver.1.852
  slot, size-checked): every mpv_*.c file reads it by member, including fn_12_CCC4 (mpvlib_InitHn), the header
  decoder (mpv_hdec.c: the GOP header fn_12_B9E8 is the library's own C now) and the motion compensation blocks
  of mpv_umc.c. One spelling still steers registers: fn_12_BBC0's loop over
  `macroblock_positions` reuses dead bit-window locals as a `u32` cursor (a typed cursor: 40 placements, at best 14 words off).
  Removed last: `profile_draw_title_bar` (the helper `profile_chara_name` was ours; written out, the call has its
  argument) and `subtitle_type_next` (a helper that reads the current character from the object by name). Left outside CRI
  ADX: `enemy_ctrl_update_scripted_mode`, `sound_stream_fade`, `gxutil_set_fog_color`,
  `timer_slot_elapsed_us`.
  `enemy_ctrl_update_scripted_mode` (2026-12-24): 3,420 combinations of a ratio helper, look-ahead spelling and statement
  order without the flag all stay at 29 words or more. A dead read or branch in the block does not help either; only the
  dead pedal compare lowers it (21 words), and the two helpers then fix the registers.
- **R7 (naming & interfaces — unpaused per owner 2026-12-23; lower priority than R1–R6):** 0 of 7,384 functions still `fn_` named (`fn_named` in `tools/scope_metrics.py`); name a collapsed file with `tools/consolidate/name_bundle.py FILE`, apply with `fzgx rename --map MAP` then `tools/consolidate/rename_regions.py MAP`; pasted `/* begin ... */` header blocks in `src/` are now at 0.
