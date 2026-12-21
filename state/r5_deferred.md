# Deferred R5 byte-offset view clusters

Clusters checked during R5 typing batches that should be skipped by routine `views_census.py` sweeps until a targeted codegen/policy change applies. Pass `--skip state/r5_deferred.md` to `tools/consolidate/views_census.py`.

| Cluster | Views | Reason |
|---|---:|---|
| `src/rel/movie_module/mpv_mcy.c:fn_12_1FADC` | 13 | Unaligned big-endian byte-stream reads (`p + 2`, `p - 1`, `p - 3`) for MPEG-2 motion compensation, not struct views. |
| `src/rel/movie_module/sfx_cnv.c:fn_12_1578` | 8 | Remaining `table_mode` writes in cases 17/4097/65/33 swap `r0`/`r3` when accessed via `MovieState::table_mode` (`d1419d564`). |
| `src/rel/main_rel/coli_b.c:fn_1_22F90` | 9 | Typing `CarCorner`/`CarSub3B4` loops reached 98.63%: MWCC folds `addi r28, r29, 0x244` instead of keeping `r28 = arg0`, shifting `r25`–`r28` (`cddb6e82c`). |
| `src/rel/main_rel/rob.c:fn_1_92554` | 6 | Typing `base` as `MathutilData *` reached 99.84%: only `r21`–`r24` rotate in the `car->unk_88 == 32` block because `base` no longer holds `car->unk_148[0].unk_8->unk_8` (`cddb6e82c`). |
| `src/rel/main_rel/background.c:fn_1_9BBE4` | 9 | Typing `v31` (`BgRenderModel *`) and `v35` (`BgModelRef *`) matches 721/721 instructions exactly, only `r20 -> r29` rotates `r21`–`r29` by -1 (`9518648d5`). |
| `src/rel/main_rel/effect.c:fn_1_5E4D8` | 4 | `arg0->color.x` in place of `*(f32 *)((u8 *)arg0+0x1c)` reaches 99.72% in every spelling tried (temp before/after `f`, `*=`, `f * x`): only f0-f3 rotate in the two colour-fade blocks; the view is a separate memory object for MWCC. |
| `src/rel/main_rel/motasglist_b.c:fn_1_438AC` | 3 | Typed `arg1->scale_x/y/z = 1.0f` (with the call argument as `&scale_x`, `(MotVec3 *)&scale_x` or `(u8 *)arg1 + 184`) reaches 99.39%: `addi r3, r28, 0xb8` schedules on the other side of the three stores. Only the byte-view stores keep retail order. |
| `src/rel/main_rel/bg_lig.c:fn_1_D5C70` | 3 | Retail uses `p = (u8 *)lbl_1_data_2A7E0.unk_3C + 0x10000` (single `addis r, r, 1`) with signed 16-bit negative displacements (`-0x1888`, `-0x1886`, `-0x1820`, `-0x29c`). Full struct adds 24 bytes; compact struct adds 4 bytes. |
| `src/rel/main_rel/burner.c:fn_1_988DC` | 4 | Typing `obj1`/`obj2` as `BurnerTarget *` causes a 22-row diff under full `ninja` build. |
| `src/rel/main_rel/bg_common.c:fn_1_103FCC` | 11 | Typing `v21` as `Fn1_103264_Entry *` causes a 16-row diff under full `ninja` build (`v13`/`v0`/`arg0`/`v1->unk_08`/`v2` left opaque). |
| `src/rel/main_rel/bg_common.c:fn_1_10576C` | 8 | Typing `v9`/`v13` as `Fn10576CEntry *` causes a 12-row diff under full `ninja` build (`v1->unk_8`/`v8`/`v5`/`v12` left opaque). |
| `src/rel/sel/sel_b.c:fn_10_D044` | 2 | Replacing `*(s16 *)((u8 *)p_lbl_1_bss_8B3A0 + 4)` with `p_lbl_1_bss_8B3A0->unk_4` swaps `li r24,0` and `lis r5,0` (24 differing rows under full build). |
| `src/rel/sel/sel_b.c:fn_10_13ECC` | 1 | Typing `loc_8` as `GXColor *` shrinks function 3512 -> 3508 bytes. |
| `src/rel/main_rel/screen_effect.c:fn_1_76448` | 1 | Cleaning `v3` offset view causes a 37-row diff under full `ninja` build. |
| `src/rel/main_rel/mdlload.c:fn_1_D3CF4` | 1 | Typing `obj` causes a 28-row diff (`_savegpr_27` -> `_savegpr_26`) under full `ninja` build. |
| `src/rel/main_rel/ranking_d.c:fn_1_15B588` | 1 | Typing `entry` adds `addi r4, r6, 0xc4` (2-row diff) under full `ninja` build. |
| `src/rel/main_rel/ranking_d.c:fn_1_15B5CC` | 1 | Typing `entry` adds `addi r4, r6, 0x74` (2-row diff) under full `ninja` build. |
| `src/rel/main_rel/ranking_d.c:fn_1_15B610` | 1 | Typing `entry` adds `addi r4, r6, 0x74` (2-row diff) under full `ninja` build. |
| `src/rel/main_rel/ranking_d.c:fn_1_15B654` | 1 | Typing `entry` adds `addi r4, r6, 0x60` (2-row diff) under full `ninja` build. |
| `src/rel/main_rel/ghost.c:fn_1_EB8F4` | 1 | Typing `entry` causes a 4-row diff under full `ninja` build. |
| `src/rel/main_rel/ghost.c:fn_1_F1A24` | 1 | Typing `buffer` causes a 3-row diff under full `ninja` build. |
| `src/rel/main_rel/bg_win_c.c:fn_1_15E7F4` | 1 | Typing `arg0` causes a 21-row diff under full `ninja` build. |
| `src/rel/main_rel/bg_san.c:fn_1_DA3A0` | 1 | Typing `v16` as `u16 *` causes a 2-word diff across all 3 regions. |
| `src/rel/movie_module/sfd_mpv.c:fn_12_2692C` | 2 | Typing `entry`/`context` causes a 1-word diff. |
| `src/rel/main_rel/bg_lig.c:macro:IDX` | 1 | Part of `bg_lig_select_light` (`fn_1_D5C70`) `+0x10000` base register / negative displacement trick. |
| `src/rel/main_rel/bg_lig.c:macro:SB0` | 1 | Part of `bg_lig_select_light` (`fn_1_D5C70`) `+0x10000` base register / negative displacement trick. |
| `src/rel/main_rel/bg_lig.c:macro:SB1` | 1 | Part of `bg_lig_select_light` (`fn_1_D5C70`) `+0x10000` base register / negative displacement trick. |
| `src/rel/main_rel/bg_lig.c:bg_lig_select_light` | 3 | Part of `fn_1_D5C70` `+0x10000` base register / negative displacement trick. |
| `src/rel/movie_module/sfx_cnv.c:sfxcnv_CnvToArgb8888Legacy` | 8 | Replacing `*(u32 *)((u8 *)arg0 + 52)` with `arg0->table_mode` drops `sfx_cnv` to 74.61% match. |
| `src/rel/main_rel/memcard.c:fn_1_AECCC` | 3 | Uses `u8 *` buffer `arg0->unk_24->unk_94` / `card2->unk_94` with typed `MemcardSerialBuf` in one branch. |
| `src/rel/main_rel/memcard.c:fn_1_B277C` | 1 | Remaining `u16 *` view on `dc`, left unchanged during R5 sweep. |
| `src/rel/main_rel/screen_effect.c:fn_1_76218` | 1 | Remaining `u32 *` view on `temp_r28`. |
| `src/rel/main_rel/accessory.c:fn_1_10C7B4` | 1 | Remaining `u16 *` view on `p` after typing `AccessoryItem` (`1fcecaaa5`). |
| `src/rel/main_rel/accessory.c:fn_1_128038` | 1 | Remaining `u16 *` view on `p` after typing `AccessoryItem` (`1fcecaaa5`). |
| `src/rel/sel/sel_b.c:fn_10_13128` | 1 | Remaining `u32 *` view on `e`, left unchanged during R5 sweep. |
| `src/rel/sel/sel_b.c:fn_10_1615C` | 1 | Remaining `s32 *` view on `arg0`, left unchanged during R5 sweep. |
