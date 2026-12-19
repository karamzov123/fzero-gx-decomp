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
