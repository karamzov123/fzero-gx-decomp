# Whole-TU collapse workstream

This file is the batch log and evidence. The open items and their blockers are in [BACKLOG.md](../BACKLOG.md).

Synthetic `.fzgxpool` layout primers are the largest known-scaffolding category (939 of the 960 owner functions in `docs/history/DEVICE_CENSUS.md`, 2026-11-17). They exist because each function block compiles as its own unit and cannot reproduce its translation unit's literal pool or section-base addressing. Removing them one function at a time is a measured negative frontier. A TU that compiles and links as one object (`fzgx tu-check`, `tutrial`, `collapse`) produces those layouts natively, so collapsing whole TUs is the main route to removing primers, per-function pragmas and `noprologue` scaffolding together. Collapsing alone does not retire the per-function devices, though: one pass removing each of the 75 marked devices, directives and carriers in 14 already-collapsed units retired one marked device and one carrier; the others still differ (see "Collapsed-unit inverse pass" in `docs/history/DEVICE_CENSUS.md`). Primers disappear with the collapse; the other devices need source recovery.

## Survey (2026-11-16)

`state/repairs/tu-whole-compile-survey-20261116.jsonl.gz` records, for every un-collapsed TU, its block count, census debt counts and whole-file compile result:

- 21 TUs are already collapsed. The other 70 TUs have all functions matched, but **none compiles as one file**. Every one stops at its first conflicting declaration (`-maxerrors 1`), so the first error does not show how far a TU is from compiling.
- 4,273 blocks remain, 1,406 of them `noprologue`. Primers are concentrated: the ten heaviest files hold 7,620 of 10,630 definitions (`sel.c` 2,301, `effect.c` 1,054, `effect_car.c` 702, `accessory.c` 608, `pilotpoint.c` 606, `toolkit.c` 599).
- After normalizing the module default (`-` = GC/1.3.2 for RELs), 23 of 70 TUs use one compiler profile. Only 136 functions need another (88 GC/1.3, 28 GC/2.5, 8 GC/2.0, plus a few flag variants). Each one blocks a single-profile whole-TU compile and needs its own investigation.

## Pilot: bg_tow.c / rep_memcard.c boundary

The TU map gave bg_tow.c seven functions, but only `fn_1_154410` belongs there (it panics with `"bg_tow.c"`). `fn_1_154708`-`fn_1_1549B8` belong to rep_memcard.c. Their data includes the `"rep_memcard.c"` file string passed with line 0x73, the `REP_MEMCARD_*` state names and `"RepMemcardEvent"`. rep_memcard's state table at 0x49A18 lists `fn_1_1548A8`, `fn_1_154930` and `fn_1_1549B8` together with `fn_1_154A08` and `fn_1_154BE4`, across the old boundary. The map now starts rep_memcard.c at 0x154708, with data from 0x49A18. `fzgx tu-regroup` moved exactly those six blocks, byte-identical and relink-verified. Unused rep_memcard declarations were pruned from bg_tow.c, and the ledger snapshot changes only those six unit paths.

The literal pool and handler table then showed that bg_tow.c also started too late. Retail's background handler table `lbl_1_data_2A9B8` has nine handlers per background, and bg_tow's entry is `fn_1_153988`, `15398C`, `1539D0`, `153A28`, `153AAC`, `153AB0`, `153AF4`, `1543E8` and `154410`. The helpers `153AF8`-`154164` are called only from those handlers, and `153B24`/`153D74` use bg_tow's literal pool `lbl_1_rodata_D508`, which already backed `fn_1_154410`. `fn_1_154410` panics at bg_tow.c lines 482-527, so most of that file precedes it, and `fn_1_152FAC` ends exactly at 0x153988. bg_tow.c therefore starts at 0x153988, and regroup moved those 15 functions from bg_aur.c byte-identically.

The remaining "bg_aur.c" range still mixes TUs. bg_aur's own handler entry is `fn_1_150500`-`fn_1_15176C`, which starts before the mapped range. `fn_1_151AF0`-`fn_1_152FAC` are a separate library used by customize and sel, and no evidence names it yet, so that range keeps its current mapping.

Without its primer, the one-function bg_tow.c compiled whole but fell to 99.49% and could not place its literals. Its pool belonged to the larger TU above, so a wrong TU boundary can also be what makes a primer necessary.

**bg_tow.c now compiles as one file and matches 16/16 inside that compile**, the first un-collapsed TU to do so. Its moved blocks carried bg_aur's whole old prologue. Removing 294 extern declarations no block referenced changed no code and let tutruth unify 15 of 16 blocks. `fn_1_1540B0` was the last self-contained block (93%, an r27/r28 swap from passing the object as `u32`). It now takes the shared object type and copies the constant vector as a struct, and it matches under the TU prologue. The file has no `noprologue` blocks left. Bodies replay from `state/repairs/bgtow-whole-tu-20261116.sources.json.gz`.

That intermediate version still needed a primer: without it `fn_1_154410` dropped to 99.51% and the strings no longer filled the `.data` range. **Resolved in `93147f1cb`:** all 16 functions now build in one unit without a pool map or primer. The unit owns retail `.rodata` at `0xD508–0xD598` and `.data` at `0x46408–0x46468`. Use it as a control for recovering real literal and aggregate ownership rather than stripping primer bodies in isolation.

The pilot also showed what each TU needs before it can collapse:

1. **Correct ownership**: TU boundaries, then regenerated TU headers. Regenerating moves declarations; a block that redeclares a symbol with another type (for example a scalar `lbl_1_data_49A18` against the header's `u32[5]`) and data units or import records that name the old header must follow in the same change.
2. **One declaration per symbol**: `fzgx tutruth`. Lifter-style blocks (register-mirroring locals, private struct views over the TU's section base) cannot follow shared declarations and stay self-contained. They need natural reconstruction, usually as real file-scope statics in retail order, which is also the original source shape.
3. **One compiler profile**, then `tutrial` per-function scoring and `collapse` with the full link hash as the oracle.

## Next batch: unify declarations before moving storage

An initial whole-file compile on current GFZE01 found declaration conflicts in all nine single-profile candidates probed (`effect_car`, `bg_lig`, `bg_cas`, `ranking`, `face`, `bitmap`, `car_test`, `custom_memcard`, `rob`). Use `bg_lig` as the bounded pilot (40 functions, with its first two already grouped). Resolve declarations using the definition, caller use and retail object width; compare edited functions before moving on. Once the whole file compiles, score every function and check the native data extents and relocation owners before re-registering any range. Expand to other files only after a linked, primer-free range lands.

In `bg_lig`, removing an unused copy-helper prototype, replacing one-word struct views of `lbl_801A66A0` with its measured `u32` object, and using the signed result type of `fn_1_66B8` preserve the linked binaries. The five `fn_1_681C` callers now share a byte-sized index and an untyped output pointer: the callee masks the index to eight bits and writes a 12-byte result. Widening the caller declaration to `u32` instead changed instructions in four callers; the byte-sized declaration preserves all five. The declared return type of `fn_1_DA6A8` was also reconciled with its `void` definition.

The state setup block now uses the same local declarations as the rest of `bg_lig`, and `bg_san`'s `fn_1_DA3A0` definition no longer claims two float inputs that its body and callers never use. The `fn_1_D9D8C` state/model types are still local views, not a shared layout recovery. The current first whole-file blocker is now incompatible private arrays named `fzgx_pool_table1`, emitted by separate function primers. Recover their common retail literal ownership before attempting to link the whole file; merely renaming the arrays would retain the synthetic copies.

Negative controls: compiling without the existing primers changed five instruction words in `title:fn_8_0` (literal-base displacements) and twenty in `sel:fn_10_261E4`. Neither edit was retained. This favors native pool ownership over more isolated primer deletions.

The two lighting render paths and `background.c` now share the 0x40-byte `BackgroundQuad` layout. The GX declarations agree with the DOL definitions, and the callback forward declaration agrees with its current body. Changing the callback body's argument and introducing a new source-pointer local changed the linked REL, so those variants were not retained.

The scratch whole-file probe now compiles all 40 registered `bg_lig` functions with its eight primer regions removed, preserving the live velocity helper and `lig_down` initializer. Against the extracted retail objects, 31 have identical instruction words; nine differ. Six have equal-size bodies with differences confined to the lower instruction halfwords, which is a lead for literal/relocation analysis, not proof of a relocation-only mismatch. `fn_1_D8D58` has equal size but also differs in upper halfwords. `fn_1_D83E4` and `fn_1_D8878` grow by six and eight words, respectively. Next compare the six equal-shape functions' load displacements and relocation targets against the measured retail pool before changing splits. This probe is not a linked match; production still uses its existing primers and splits.

Follow-up: the six equal-shape functions' 113 differing words are all `lwz`, `lfs`, or `lfd` displacements, and all 113 loads read the same bytes as retail. Naming the `fn_1_D8D58` entry's flag word and declaring its zero temporary before its one temporary preserves the retail build and eliminates that function's register swaps in the whole-file probe. Its 13 remaining differences are also verified same-payload load displacements. This comparison resolves each function's retail base (`0x6360` or `0x6490`) and checks the scratch object's `.rodata` HA/LO pair before comparing the loaded bytes. The scratch compiler uses one 0x1b0-byte section and coalesces nine pairs of retail load slots observed across the original six functions; the measured retail extent is 0x2c8 bytes. A uniform relocation rebase cannot recover those separate slots.

The two instruction-count differences came from compiler settings leaking across the former function boundaries. Resetting `fp_contract` after `fn_1_D7758` removes six extra instructions from each of `fn_1_D83E4` and `fn_1_D8878`; resetting `opt_propagation` after `fn_1_D83E4` removes the two extra register moves still present in `fn_1_D8878`. Both resets are now in the source. All 40 probe functions have retail instruction counts: 31 match after masking relocation fields, and the remaining nine differ at 151 load displacements. Resolving the retail and probe pool bases shows that all 151 loads read the same bytes as retail. This narrows the observed instruction differences to pool layout; it does not establish full relocation equality or a linked match.

The whole-file probe has 395 code relocation sites with matching function-relative positions and types. Of these, 355 retain the same symbol and addend; 18 refer to the two strings and jump table that MWCC emits at their retail `.data` offsets under local names (all 11 table relocations match); the remaining 22 are retail `.rodata` references replaced by local pool references. The leading 14 functions are now one production object without a primer or pool map: `.text 0xD5C70–0xD6748`, existing `.rodata 0x6328–0x6358` and `.data 0x3DBE8–0x3DC38`. The compiler emits the existing 0x30 read-only bytes and 0x4c initialized data bytes; the linked extent includes four trailing zero bytes. The `0x6358` constant remains external. All 16 linked USA artifacts still match. This is a verified partial build grouping, not an asserted original TU boundary.

Two more exact partial groups are now in production: nine functions at `.text 0xD720C–0xD7758` and two at `.text 0xD8EEC–0xD8FC4`. Both emit retail-identical masked instruction words. The first retains the existing `fn_1_D7274` binding to `lbl_1_rodata_64A0`, with the private symbol renamed from `@33` to `@37` by the grouped compile. The second needs no pool binding. No retail data splits moved, and all 16 linked USA artifacts still match.

Boundary control: compiling only the prefix before `fn_1_D720C` leaves all 57 displacement differences in `fn_1_D6748` and `fn_1_D6C10`. Compiling those two functions alone without primers gives `fn_1_D6748` retail-identical masked words and leaves 15 differing load displacements in `fn_1_D6C10`. Keeping the primers in that pair instead gives 16 differing words in `fn_1_D6C10` and expands the emitted pool to `0x148` bytes, so neither direct merge is ready. Trace the first-use order of `fn_1_D6C10`'s scalar constants and velocity aggregate against the 0x130-byte retail object at `0x6360`. Neither experiment establishes an original TU boundary.

In the standalone `fn_1_D6C10` unit, only one of 38 individual scalar primer-assignment removals preserved both code and all `0x130` pool bytes: the `0.0f` assignment in `fzgx_pool_prime2`. The compiler still emits the slot at `+0x10`. Its removal renumbers many private literals, but none of their 22 individual bindings is referenced by live code: the two pool relocations target `...rodata.0` and the loads use fixed offsets. After dropping the discarded primer section, retargeting only the base preserves all 1,532 unmasked `.text` bytes and all 25 code relocation tuples. The production map now contains only that base binding; no splits moved.

The two-function probe's `.rodata` agrees with retail through `+0x6b`. It puts the zero-velocity aggregate at `+0x68`, where retail instead has a nonzero word at `+0x6c`; retail's zero-velocity loads are at `+0xdc/+0xe0/+0xe4`. All 15 displacement differences occur at or beyond this divergence. The retail `800.0f` and `60.0f` loads also interrupt the later sequence at `+0x80` and `+0xa0`; moving the zero vector alone would not repair that order. In the standalone production unit, replacing the zero-vector primer/helper pair with one named `static const` vector kept all 0x130 `.rodata` bytes but shortened the function from 383 to 379 words. Keep the helper and primer for now. The obsolete C view of `lbl_1_rodata_6360` was dead and is removed; the compiled pool binding is unchanged.

The spawn routine and its `bg_san.c` caller now share the `Vec3 *` declaration. The caller's entry begins with a position vector and still has its flag word at `+0x20` and stride `0x24`. The primer-free whole-file probe still compiles after the type change, with the same 24 displacement differences in `fn_1_D6C10`. Without the remaining `0.05` primer, swapping arithmetic operands, hoisting a local, and extracting the addition into an inline helper all left the same two swapped pool slots. Further lexical-only rewrites are unlikely to help; investigate what makes MWCC emit a literal before the first live use instead.

A relocation scan of the indexed retail `main_rel` objects found only the pool-base pairs in `fn_1_D6748` and `fn_1_D6C10`. The former's pool loads end at `+0x60` (8 bytes); the latter loads `800.0f` at `+0x80` for the spawn cutoff and `60.0f` at `+0xa0` for lifetime scaling. No load through either base accounts for the nonzero word at `+0x6c` or the other intervening nonzero slots. This identifies current retail users, not the original producers of the unread bytes; adding more neighboring functions to the probe is not justified by a direct reference. At the pool tail, deleting only the primed `0.02` leaves the compiler to emit it from the particle size calculation at `+0x128`, with all 383 masked words and 0x130 pool bytes unchanged. The literal's private symbol changes from `@154` to `@252`, so the binding must follow it without changing the retail target. Deleting both tail assignments swaps the two doubles at `+0x120/+0x128` and changes two loads. Keep the `0.05` primer until native C reproduces that order as well.

Using the shared `Vec3` layout for `lbl_8006E1C0` and preserving the `f32` return of the in-place normalize helper `lbl_8006D668` clears the vector declaration conflicts without changing the USA binaries. `fn_1_D7EF4` and its callers now share the 0x30-byte `LigParticle` layout. The scratch probe must retain `lig_down`, a live vector initializer inside a primer region, when dropping the layout-only code. Retail's `fn_1_58C4` reads an unsigned byte and takes no arguments. Declaring a byte return at all `bg_lig` call sites changed code in nine functions under MWCC, so the linked build keeps a consistent local `s32` declaration, with explicit unsigned comparisons where retail uses `cmplwi`. This is not a global ABI cleanup. The scratch probe gets past that conflict and an unused duplicate `LigEvent` typedef; shared header declarations now also resolve the `fn_1_D8CA8` and `fn_1_D8D08` state-pointer conflicts, preserving the existing 0xac-byte entry stride and all linked bytes. The callback queue and traversal (`fn_1_D8784`, `fn_1_D8EEC`) now also use shared declarations. The primer-free probe gets past those declarations and an unused duplicate declaration of `fn_1_5448C`. It next stops at `fn_1_D8D58`, where the caller and definition use different state views and the name `LigObject` is reused for other layouts.

The primer-free scratch build gets past `lbl_1_data_2A7E0`, `fn_1_D79E4`, and `fn_1_D7A10`: the spawn block uses the shared global declaration, the clear helper's forward declaration agrees with its definition, and the segment update has one tagged parameter type. It now also gets past the draw-entry and callback declarations (`fn_1_D7B7C`, `fn_1_D7C44`) and the conflicting culling and allocation declarations (`fn_1_54E34`, `fn_1_548AC`). The production build still uses the original split and primers. The candidate retail pool at `0x6360–0x6628` is covered by five contiguous objects with no relocations inside their payloads; this is extent evidence, not proof of a native compiler-emitted pool.

The `fn_1_D8D58` caller and definition now share the same state and entry types in `bg_lig.h`. Both local `LigVec` definitions now use the shared `Vec3` layout, resolving the camera-helper declaration conflicts. Keep the local math helpers at their existing declaration sites: moving the shared offset helper to the common header changed MWCC's anonymous literal labels in unrelated blocks and invalidated their pool maps. Distinct local names preserve the current builds. The caller now uses `fn_1_D83E4`'s tagged state type and unsigned index. The two render blocks also agree on the matrix helpers' pointer declarations and the Z-rotation argument (both retail callers load it with `lha`). The primer-free probe gets past those conflicts and stops at `fn_1_9EDE8`, whose callers use different render-packet types.

### `bg_lig.c` pilot closure: `0x6360` emission proof, `lbl_1_data_2ABAC` boundary, and 24-function primer-free group

1. **Why `fn_1_D6748` + `fn_1_D6C10` (`lbl_1_rodata_6360`, `0x6360..0x6490`, `0x130` bytes) cannot merge without a primer**:
   - MWCC emits a function's local aggregate initializers (`Vec3 zero = {0.0f, 0.0f, 0.0f}`) into `...rodata.0` during front-end parsing *before* the back-end emits that function's new scalar float/double literals.
   - `fn_1_D6748` (called by `fn_1_D41D8`) accounts for `+0x000..+0x067` of `lbl_1_rodata_6360` (`Vec3 {0, 0, 0}` at `+0x000..+0x00b` followed by its 15 scalar literals in exact first-use order).
   - `fn_1_D6C10` (called by `fn_1_DCB10`) has its local aggregate initializer `Vec3 {0, 0, 0}` at `+0x0dc..+0x0e7`, and all 10 of `fn_1_D6C10`'s unique scalar literals (`20.0f`, `0.09`, `30.0`, `10.0f`, `1.5f`, `0.02f`, `0.1`, `221.0f`, `0.05`, `0.02`) follow in exact first-use order at `+0x0e8..+0x12f`.
   - Consequently, the `0x74`-byte middle region `+0x068..+0x0db` (`Vec3 {0, 1, 0}`, `Vec3 {0, 0, 0}`, `800.0f`, `0.008`, `10.0`, `50.0`, `60.0f`, `2.5f`, `85.0f`, `21.0f`, `0.04`, `0.08f`, `182.04444885253906`, `1.5`, `Vec3 {0, 1, 0}`) was emitted into `...rodata.0` *before* `fn_1_D6C10` was compiled—by dead-stripped unreferenced particle-spawner function(s) between `fn_1_D6748` (`bg_lig` particle helper) and `fn_1_D6C10` (`bg_por` particle helper called by `fn_1_DCB10`) whose `.text` was stripped by `mwld` while their pooled `...rodata.0` entries remained and were reused by `fn_1_D6C10` (`800.0f` at `+0x080`, `60.0f` at `+0x0a0`, `182.04444885253906` at `+0x0c0`).
   - `fn_1_D6748`'s `units.json` pool map was simplified from 17 entries down to the single base binding `"pool": {"...rodata.0": "lbl_1_rodata_6360"}`.
2. **True stage TU boundary between `0x6360` and `0x6490` from `lbl_1_data_2ABAC`**:
   - Like `bg_tow.c` (whose `OSPanic("bg_tow.c", ...)` sits in its 9th handler `fn_1_154410`), each background stage TU registers 9 handlers in the stage handler table `lbl_1_data_2ABAC`. `bg_lig.c`'s 9th/last handler is `fn_1_D5C70` (which panics with `"bg_lig.c"` at lines `0x577`/`0x57e`).
   - `fn_1_D720C .. fn_1_DA6A8` (29 functions: 9 stage handlers `fn_1_D720C`, `fn_1_D7274`, `fn_1_D744C`, `fn_1_D74C4`, `fn_1_D75CC`, `fn_1_D7688`, `fn_1_D76EC`, `fn_1_D8F4C`, `fn_1_D8FC4` plus their 20 helpers, currently split across the second half of `src/rel/main_rel/bg_lig.c` and the head of `src/rel/main_rel/bg_san.c`) form a single retail stage TU (`bg_san`) sharing `.rodata` `0x6490..0x6628` (`0x198` bytes), `.data` `0x3DC50..0x3DC70`, and `.bss` `0x7AD78..0x7ADB8`.
   - This explains why the old 40-function whole-file `bg_lig.c` probe coalesced 9 literal pairs: `0x6360` (`fn_1_D6748..fn_1_D6C10`) and `0x6490` (`fn_1_D720C..fn_1_DA6A8`) belong to separate retail TUs with separate `.rodata` pools.
3. **Production consolidation of the 24-function `fn_1_D720C .. fn_1_D8F4C` group**:
   - All 24 trailing functions of `src/rel/main_rel/bg_lig.c` (`fn_1_D720C .. fn_1_D8F4C`, `.text 0x000D720C..0x000D8FC4`) are now consolidated into a single production compile unit (`rel/main_rel/bg_lig/fn_1_D720C.c`) with zero `.fzgxpool` layout primers, retiring all 7 remaining primers in that range (`fn_1_D7758`, `fn_1_D7A10`, `fn_1_D7C44`, `fn_1_D7EF4`, `fn_1_D83E4`, `fn_1_D8878`, `fn_1_D8D58`) and replacing the external `.rodata` array workarounds in `fn_1_D720C`, `fn_1_D7B7C`, `fn_1_D7EF4`, and `fn_1_D8784` with natural local initializers and literals.
   - `src/rel/main_rel/bg_lig.c` is now consolidated from 19 production units down to 5 (`fn_1_D3C00.c` [6 fns], `fn_1_D52DC.c` [8 fns], `fn_1_D6748.c` [1 fn], `fn_1_D6C10.c` [1 fn], `fn_1_D720C.c` [24 fns]), reducing `.fzgxpool` primer blocks in `bg_lig.c` from 8 down to 1 (`fn_1_D6C10`, caused by dead-stripped TU pool entries). All 16 USA binaries and `fzgx lint` pass.

### `bg_lig.c` / `bg_san.c` boundary realignment and 73-function `bg_san.c` native-ownership consolidation

- Realigned `bg_lig.c` (`0x000D5C70..0x000D720C`, 16 functions `fn_1_D5C70..fn_1_D6C10`) and `bg_san.c` (`0x000D720C..0x000DCBF4`, 73 functions `fn_1_D720C..fn_1_DCB9C`) in `config/GFZE01/main_rel/tus.json` and moved the 24 `fn_1_D720C..fn_1_D8F4C` blocks from `src/rel/main_rel/bg_lig.c` to `src/rel/main_rel/bg_san.c`, matching retail handler table `lbl_1_data_2ABAC`. `bg_lig.c` now compiles cleanly whole via `fzgx tu-check rel/main_rel/bg_lig.c` and builds in 3 production units (`fn_1_D5C70.c` [14 fns], `fn_1_D6748.c` [1 fn], `fn_1_D6C10.c` [1 fn], 1 primer remaining).
- Consolidated all 73 `bg_san.c` functions from 50 build units (`rel/main_rel/bg_lig/fn_1_D720C.c` plus 49 old `rel/main_rel/bg_san/*.c` units) into **4 primer-free native-ownership units**: `fn_1_D720C.c` (29 fns, `.rodata 0x6490..0x6628`, `.data 0x3DC50..0x3DC70`, `.bss 0x7AD78..0x7ADB8`), `fn_1_DA7B8.c` (12 fns, `.rodata 0x6628..0x6638`), `fn_1_DAD68.c` (16 fns, `.rodata 0x6638..0x66D0`, `.data 0x3DC70..0x3DC78`, `.bss 0x7ADB8..0x7ADE8`), and `fn_1_DC204.c` (16 fns, `.rodata 0x66D0..0x6750`).
- Retired all 6 `.fzgxpool` primer blocks (`fn_1_D9224`, `fn_1_D9D8C`, `fn_1_DB268`, `fn_1_DB53C`, `fn_1_DB9B0`, `fn_1_DC764`) and all 8 `"pool"` maps across `bg_san.c` (`1,373 -> 1,365` `mwcc_pool` units), deleted `src/rel/main_rel/data/{lbl_1_bss_7AD78,lbl_1_bss_7ADB8}.c`, trimmed `lbl_1_rodata_6358.c` (`0x6358..0x6490`) and `lbl_1_data_3DC38.c` (`0x3DC38..0x3DC50`), and removed 17 migrated data-import records from `state/dataimports/GFZE01.json` (plus `lbl_1_data_3DC70` `size:0x8 -> size:0x4` in `symbols.txt` / `s32` in `bg_san.h`).
- The `fn_1_72648` declarations now agree with its parameterless definition in `screen_effect.c`. Dropping the superfluous argument in `fn_1_DC2F8` preserves the `fn_1_DC204` group's instruction bytes and relocations. Whole-file `tu-check` now reaches the `fn_1_103090` conflict: the TU prologue uses `void *`, the earlier block declarations use a lighting-entry view, and the definition in `cloth.c` uses `ClothState *`. The four production groups are unchanged.

### `effect_car.c`: native resource setup and registration group

- Retail setup `fn_1_680F8` and registration `fn_1_68248` are adjacent (`.text 0x680F8..0x68284`) and reference the same `"effect_car.c"` filename with line numbers `0xC7` and `0xE2`. Setup is also the sole retail user of the `0x60`-byte BSS object at `0x6C878`. The following function, `fn_1_68284`, uses the literal pool at `0x2D70`; it is not part of this build group.
- The two functions now compile together with GC/1.3.2, owning `.data 0x1D8A8..0x1D8B8` and `.bss 0x6C878..0x6C8D8` directly. The compiled `.text` is identical to the extracted `0x18C` bytes, with the same 18 relocation offsets, types, symbols and addends. The compiler emits the exact 13-byte filename and 96-byte BSS extent; the three trailing initialized-section alignment bytes are zero in retail and match at link time. Both standalone data sources and their import records were removed. This group uses no pool map or primer and retires none elsewhere. All 16 hashes and lint pass.
- Production units fell from 37 to 36 without claiming that the prefix is a separate original TU. The common prologue and the self-contained `fn_1_68284` block now use a single `CarObject` declaration and the shared `Vec3`/`Vec3f` definitions. The whole-file probe now stops at the duplicate `EventNode` definition.

### `bg_cas.c`: declaration and boundary checks

- `lbl_1_data_2ABAC` registers `fn_1_FA6C0` through `fn_1_FB798` as the nine `bg_cas` handlers; the last handler passes `"bg_cas.c"` to `OSPanic`. The next nine-entry row starts at `fn_1_FE5E0`, inside the current `bg_cas.c` mapping. Trace its helpers and pool users before treating all 81 functions as one original TU.
- The first two production groups, headed by `fn_1_FA6C0` and `fn_1_FB870`, now use the same three-float `Vec3` definition. The latter group also declares the `u32` length that `fn_80008BEC` actually takes. Their existing `.rodata`, `.data` and `.bss` splits are unchanged and all 16 retail hashes pass. Whole-file `tu-check` now reaches the conflict over the pointer argument and return type of `GXLoadTexMtxImm`; the two groups have not been merged.

### `ranking.c`: native conversion constants in `fn_1_1598C4`

- The `0.0999000967f` scale and MWCC's unsigned integer-to-float conversion constant belong to the same 16-byte retail slice, `.rodata 0xDAE8..0xDAF8`. With an ordinary float literal, GC/1.3.2 emits both constants and the natural four-byte alignment gap in retail order. An explicit `const` definition instead duplicates the float when MWCC folds the reference.
- The unit now owns that slice natively, with identical 540 instruction bytes and all 30 relocations after resolving local constants by address. The `.rodata` bytes also match exactly. The neighboring imported ranges remain unchanged in content and have separate owners on each side. Two import records and one pool map were retired; no `.fzgxpool` helper was involved. All 16 retail hashes and lint pass.

### `bg_for.c`: compiler profile alignment

- The draw routines pass the shared `Vec3` layout to `fn_8006EE70`, matching its DOL definition. Consumers of `lbl_1_rodata_6780` agree on its read-only declaration and keep their existing pool views. The byte-copy, vector-normalization, translation, and matrix-angle callers now agree on their declarations. The whole-file probe reaches a duplicate `fzgx_pool_prime1` definition in `fn_1_DEDC4`. No storage changed hands.
- GC/1.3.2 scratch builds without primers preserved `.text` size in all eight primer-bearing units but matched none. Six units changed only floating-point load displacements, including eight in `fn_1_E1A00` and ten in `fn_1_DF6AC`. `fn_1_DE4B0` and `fn_1_DEDC4` also changed other instructions. These experiments did not alter production source or pool maps.
- `fn_1_DF6AC` now loads −1, 0, and 1 directly from offsets `0x0`, `0x20`, and `0x28` of the existing retail pool at `lbl_1_rodata_6780`. Keeping a single pool pointer and naming the computed weight preserves the retail loads and multiply operand order. All 1,296 instruction bytes and 23 relocations match; the unit emits no local pool and no longer uses a primer or pool map. The shared storage is unchanged.
- `fn_1_E07B8` also reads the existing pool directly, including the three slide constants at offsets `0xF8`, `0xFC`, and `0x100`. A named intermediate for the initial scale preserves the original two-multiply sequence and register order. All 3,152 instruction bytes and 44 relocations match without a local pool, primer, or pool map. The shared storage is unchanged.

#### Finding the next shared-pool batch

After building GFZE01, run `python3 tools/fzgx.py poolcensus --json`. It groups units by module and retail pool base when the extracted `.text` has one zero-addend HA/LO pair to that base and no relocation to another symbol named by the pool map. At the current baseline, 449 of 1,362 pool-mapped units meet that screen. The largest cohorts are `main_rel:lbl_1_rodata_2950` (72), `sel:lbl_10_rodata_158` (40), and `main_rel:lbl_1_rodata_2D70` (28).

Recover the constant layout once per pool. For each consumer, prove the base register and load widths, then check the retail bytes at each effective offset. Use direct read-only references where the source allows it, as in `fn_1_DF6AC` and `fn_1_E07B8`. A census hit is not proof that the compiler will keep the same register allocation or that the entire pool can move. Keep units with compiler-emitted conversion biases or structural codegen differences out of the first batch. In `bg_for.c`, `fn_1_DD890` still differs at its integer-to-float conversion, `fn_1_E1A00` grows by two instructions, and `fn_1_DFBBC` retains register differences despite recovering its retail pool offsets. None of those probes was applied. Require exact instruction and relocation comparisons per unit and the 16-image hash gate on the combined batch before landing.
- `fn_1_DD4DC`, the only explicitly pinned GC/1.3 unit in this mapping, produces a byte-identical object with GC/1.3.2 under the same production flags (948 bytes of `.text`, 64 relocation entries). It now uses the same compiler as its neighbors. No unit or pool ownership changed.
- The whole-file probe uses the shared course-state definition from `globals.h`, keeping the spotlight view at offset `0x3C`, and no longer redeclares the owned camera BSS object with an unused partial type. After removing unused `fn_8006F1F0` declarations and reconciling the draw-helper declarations, it reached `fn_1_DD890`. That block now shares the object layout and prototype used by `fn_1_DD4DC`. It passes matrix addresses directly to `lbl_8006DFE8`, whose retail entry reads a full matrix through the incoming pointer. The rotation helpers now consistently take the callers' signed angle values and declare no return value, matching their matrix-update role. Whole-file compilation next stops at the conflicting vector-pointer declaration of `fn_8006EE70`.
- `fn_1_E1934` walks adjacent objects and calls `fn_1_E1408` on each pair. Correcting that call's declaration to the callee's `s32` return and tagged pointer arguments lets the adjacent functions build together without data sections or pool rewriting. The GC/1.3.2 group owns `.text 0xE1408..0xE1A00` (1,528 bytes); its instruction bytes and all 16 linked hashes match retail. This reduces the mapping from 16 to 15 units without asserting a separate original TU.
- `fn_1_DD4DC` calls the adjacent draw helper `fn_1_DCFA4` with the object address in `r3`; the old float parameter was unused. The two functions first matched as a pair (2,284 instruction bytes and 133 relocations) and now build with the preceding spotlight and camera functions. The six-function GC/1.3.2 group owns `.text 0xDCBF4..0xDD890`: all 3,228 instruction bytes and 166 resolved relocations match. Its existing `.rodata 0x6750..0x6780`, `.data 0x3DC78..0x3DC98`, and `.bss 0x7ADE8..0x7AE88` are unchanged; the last three `.data` bytes are linker alignment. The draw functions still reference the following retail pool externally.
- `fn_1_DDF80` and `fn_1_DE180` use the same vector helpers and three constants at offsets `0x0`, `0x20`, and `0x28` from `lbl_1_rodata_6780`. They now share the vector and pool-view types and build as one GC/1.3.2 unit owning `.text 0xDDF80..0xDE4B0`. All 1,328 instruction bytes and 19 relocations match. This group emits no data and still references the retail pool externally. The mapping now has 12 production units.

### `effect_car.c` prologue unification, `bg_san.c` TU boundary proof, and `stcoli.c` shared-pool retirements

- `effect_car.c`: removed 24 unused copied `car_types.h` declarations and unified all 11 `noprologue` blocks (`fn_1_68284`, `fn_1_68B6C`, `fn_1_694A4`, `fn_1_69BCC`, `fn_1_6A7A4`, `fn_1_6C87C`, `fn_1_6DD68`, `fn_1_6E320`, `fn_1_6F288`, `fn_1_6FFA0`, `fn_1_71024`) with the common prologue, leaving zero `noprologue` blocks and simplifying their 11 `units.json` pool maps to the single live `...rodata.0 -> lbl_1_rodata_2D70` base binding. Whole-file `fzgx tu-check` now advances to the duplicate `fzgx_pool_prime1` definition. A scratch primer-free whole-file GC/1.3.2 compile succeeds for all 37 functions (`0x360` bytes of `.rodata`, 31/37 at retail `.text` size; the remaining six size differences correspond to unreset per-block optimizer pragmas). Production units and splits remain unchanged until native `lbl_1_rodata_2D70` ownership is verified.
- `bg_san.c`: inspecting retail `.rodata` across the four already primer-free units (`fn_1_D720C` `0x6490`, `fn_1_DA7B8` `0x6628`, `fn_1_DAD68` `0x6638`, `fn_1_DC204` `0x66D0`) shows each unit emits its own separate `0.0f` and `1.0f` literals, proving they are four distinct original translation units that must remain separate.
- `stcoli.c`: retired five `.fzgxpool` primers and their `mwcc_pool` maps (`1,362 -> 1,357`) via proved direct read-only references to `lbl_1_rodata_6C8` (`fn_1_16E68`, `fn_1_17920`, `fn_1_216F0`, `fn_1_21950`) and `lbl_1_rodata_840` (`fn_1_2BD30`). Each emits zero local `.rodata`, matches retail 100.0% in `objdiff-cli` under GC/1.3.2, and passes all 16 GFZE01 retail hashes and `fzgx lint` with zero findings. Shared retail storage is unchanged.
- Cross-module shared-pool cohort retirements (`1,357 -> 1,351` `mwcc_pool` units): retired six additional `.fzgxpool` primers and their `mwcc_pool` maps via proved direct read-only references to their retail pools: `customize:fn_3_106FC` (`lbl_3_rodata_288`), `sel:fn_10_1A760` (`lbl_10_rodata_158`), `main_rel:fn_1_9C724` (`lbl_1_rodata_41F0`), `main_rel:fn_1_10A8D0` and `main_rel:fn_1_1188CC` (`lbl_1_rodata_7AB8`), and `main_rel:fn_1_E733C` (`lbl_1_rodata_6780`, GC/1.3). Each emits zero local `.rodata`, matches retail 100.0%, and passes all 16 GFZE01 hashes and `fzgx lint` with zero findings. Shared retail storage is unchanged.
- Additional `main_rel` shared-pool retirements (`1,351 -> 1,348` `mwcc_pool` units): retired three more `.fzgxpool` primers and their `mwcc_pool` maps via proved direct read-only references: `fn_1_1185B4` (`accessory.c`, `lbl_1_rodata_7AB8`), `fn_1_61370` (`effect.c`, `lbl_1_rodata_2950`), and `fn_1_A888` (`camera.c`, `lbl_1_rodata_200`). Each emits zero local `.rodata`, matches retail 100.0% under GC/1.3.2, and passes all 16 GFZE01 hashes and `fzgx lint` with zero findings. Shared retail storage is unchanged.
- `bg_cas.c` native TU consolidation (`1,348 -> 1,338` `mwcc_pool` units; `10,952 -> 10,937` total units): consolidated the 17-function contiguous retail TU `fn_1_FE5E0..fn_1_10069C` (`0x0FE5E0..0x1011CC`, `0x2BEC` bytes `.text`) into a single primer-free native unit `rel/main_rel/bg_cas/fn_1_FE5E0.c` owning its `0x150`-byte `.rodata` pool (`0x76A8..0x77F8`, previously `lbl_1_rodata_76A8[84]` in `lbl_1_rodata_7650.c`). Retired 10 `mwcc_pool` maps, 9 `.fzgxpool` primers, 16 build units, and the `lbl_1_rodata_76A8` external data import; split `lbl_1_rodata_7650.c` into `lbl_1_rodata_7650.c` (`0x7650..0x76A8`) and `lbl_1_rodata_77F8.c` (`0x77F8..0x7A50`); exposed the retail secondary entry point `mathutil_mtxA_rotate_z_s_c` (`0x8006E430`) in `src/dol/mathutil_mtxA_rotate_z.s` and `config/GFZE01/symbols.txt`. Passes all 16 GFZE01 hashes and `fzgx lint` with zero findings.
- `effect_car.c` 9-function prefix consolidation (`1,338 -> 1,334` `mwcc_pool` units; `10,937 -> 10,930` total units): consolidated `fn_1_680F8..fn_1_6A7A4` (`0x0680F8..0x06AF70`, 9 functions, retaining `.data 0x1D8A8..0x1D8B8` and `.bss 0x6C878..0x6C8D8`) into a single primer-free GC/1.3.2 unit `rel/main_rel/effect_car/fn_1_680F8.c` with ternary `clampf`, retiring 5 `.fzgxpool` primers (`fn_1_68284`, `fn_1_68B6C`, `fn_1_694A4`, `fn_1_69BCC`, `fn_1_6A7A4`), 4 `mwcc_pool` maps (keeping the single `...rodata.0 -> lbl_1_rodata_2D70` base because trailing `fn_1_6C87C..fn_1_723E0` share `lbl_1_rodata_2D70` across dead-stripped retail pool entries starting at `+0x14C`), and 7 build units. Passes all 16 GFZE01 hashes and `fzgx lint` with zero findings.
- `face.c` 15-function consolidation (`1,334 -> 1,333` `mwcc_pool` units; `10,930 -> 10,915` total units): consolidated `fn_1_D2D24..fn_1_D2FB0` (`0x0D2D24..0x0D2FC0`, 9 functions) into `rel/main_rel/face/fn_1_D2D24.c` and the 6-function debug-window loader TU `fn_1_D2FC0..fn_1_D31E0` (`0x0D2FC0..0x0D3214`) into `rel/main_rel/face/fn_1_D2FC0.c` owning `.data 0x3DB40..0x3DBC0` natively. Retired 1 `.fzgxpool` string primer, 1 `mwcc_pool` map, 3 `noprologue` blocks, 15 build units, `src/rel/main_rel/data/{lbl_1_data_3DB40,lbl_1_data_3DB58}.c`, and 3 migrated data-import records. Passes all 16 GFZE01 hashes and `fzgx lint` with zero findings.
- `bitmap.c` 21-function TU consolidation (`1,333 -> 1,332` `mwcc_pool` units; `10,915 -> 10,895` total units): consolidated all 21 bitmap functions `fn_1_47AD4..fn_1_48780` (`0x047AD4..0x0487EC`) into a single primer-free, pool-map-free GC/1.3.2 unit `rel/main_rel/bitmap/fn_1_47AD4.c` (using `lbl_1_data_1A364` directly for `".lz"`). Retired 1 `mwcc_pool` map, 7 `noprologue` blocks, and 20 build units. Passes all 16 GFZE01 hashes and `fzgx lint` with zero findings.
- `ranking.c` 60-function consolidation (`10,895 -> 10,837` total units): consolidated the 33-function unpooled run `fn_1_156198..fn_1_156B18` (`0x156198..0x156C08`) into `rel/main_rel/ranking/fn_1_156198.c` and the 27-function tail run `fn_1_159440..fn_1_15B698` (`0x159440..0x15B70C`, retaining native `.rodata 0x0000DAE8..0x0000DAF8`) into `rel/main_rel/ranking/fn_1_159440.c`, both under GC/1.3.2. Retired 58 build units and 6 `noprologue` blocks (`fn_1_156218`, `fn_1_1567A8`, `fn_1_1568C4`, `fn_1_1596DC`, `fn_1_159804`, `fn_1_1598C4`). Passes all 16 GFZE01 hashes and `fzgx lint` with zero findings.
- `spline.c` 105-function consolidation (`10,837 -> 10,737` total units): consolidated 5 contiguous unpooled GC/1.3.2 runs — `fn_1_F4F08..fn_1_F5B84` (14 fns, `0x0F4F08..0x0F5B88`), `fn_1_F7B2C..fn_1_F9C6C` (58 fns, `0x0F7B2C..0x0F9CA0`), `fn_1_F9CD0..fn_1_F9E4C` (12 fns, `0x0F9CD0..0x0F9E80`), `fn_1_F9FB4..fn_1_FA180` (11 fns, `0x0F9FB4..0x0FA1A8`), and `fn_1_FA450..fn_1_FA69C` (10 fns, `0x0FA450..0x0FA6C0`) — retiring 100 build units and 6 `noprologue` blocks (`fn_1_F8AFC`, `fn_1_F8C50`, `fn_1_F8E30`, `fn_1_FA01C`, `fn_1_FA0A0`, `fn_1_FA0BC`). Passes all 16 GFZE01 hashes and `fzgx lint` with zero findings.
- `main_rel` zero-edit unpooled consolidation (`10,737 -> 9,869` total units): consolidated 245 compiler-verified contiguous unpooled GC/1.3.2 runs (1,113 functions -> 245 build units, retiring 868 build units) across 34 `main_rel` TUs (`car`, `font`, `memcard`, `sel_static_disp`, `effect`, `phys`, `archive`, `game`, `_prolog`, `camera`, `ghost`, `stcoli`, `enemy_ctrl`, `replay`, `load`, `driver`, `sound`, etc.). Passes all 16 GFZE01 hashes and `fzgx lint` with zero findings.
- Secondary-REL zero-edit unpooled consolidation (`9,869 -> 9,824` total units): consolidated 27 compiler-verified contiguous unpooled GC/1.3.2 runs (72 functions -> 27 build units, retiring 45 build units) across `customize`, `interview`, `option`, `sel`, and `title`. Passes all 16 GFZE01 hashes and `fzgx lint` with zero findings.
- `ranking.c` primer-free 35-function consolidation + `main_rel` `noprologue`-bridging batch (`1,332 -> 1,331` `mwcc_pool` units; `9,824 -> 9,810` total units): extended `rel/main_rel/ranking/fn_1_156198.c` to `fn_1_156198..fn_1_156D9C` (`0x156198..0x156F54`), generating the 56-byte `lbl_1_rodata_D8C8` prefix (`0xD8C8..0xD900`) natively without `.fzgxpool` primers (retiring 2 primers, 1 `mwcc_pool` map, and `fn_1_156D9C`'s `noprologue`), and bridged 6 `noprologue` runs across `font`, `live_camera`, `sel_static_disp`, and `bg_common` (retiring 14 build units and 10 `noprologue` blocks total). Passes all 16 GFZE01 hashes and `fzgx lint` with zero findings.
- `main_rel` `noprologue` retirement + `effect.c` `fn_1_59514..fn_1_5962C` primer-free prefix (`1,331 -> 1,330` `mwcc_pool` units; `9,810 -> 9,774` total units): retired 51 `noprologue` blocks across 20 `main_rel` TUs and merged 23 newly contiguous unpooled runs (retiring 35 build units), plus merged `effect/fn_1_59514..fn_1_5962C` primer-free (exact 64-byte `lbl_1_rodata_2950` prefix, retiring 1 `.fzgxpool` primer, 1 `mwcc_pool` map, and 1 build unit). Passes all 16 GFZE01 hashes and `fzgx lint` with zero findings.
- Dolphin SDK (`main.dol`, GC/1.2.5n) 22-TU consolidation (`9,774 -> 9,703` total units): consolidated 93 functions across 22 same-TU Dolphin SDK runs — including `EXIBios` (`SetExiInterruptMask..EXIGetID`, 23->1), `dvdlow` (`DVDLowSeek..DVDLowReset`, 10->1), `CARDBios` (`TimeoutHandler..__CARDEraseSector`, 7->1), `OSInterrupt` (`__OSInterruptInit..__OSDispatchInterrupt`, 5->1), `Pad` (`SPEC0_MakeStatus..PADSetAnalogMode`, 4->1), `CARDBlock` (`EraseCallback..__CARDUpdateFatBlock`, 4->1), `OSRtc`, `dvdfs`, `Padclamp`, `ai`, `dsp`, `CARDStat`, `OSFont`, `OSLink`, `OSMemory`, `dsp_task`, `CARDDelete`, and `GXFifo` — retiring 71 build units and single-function `.c` files. Passes all 16 GFZE01 hashes and `fzgx lint` with zero findings.
- `main.dol` (`GC/1.3.2` & `GC/2.0p1`) + `movie_module` consolidation (`9,703 -> 9,468` total units): consolidated 92 compiler-verified contiguous unpooled runs in `src/dol/` (retiring 180 build units and `.c` files) and 25 runs in `src/rel/movie_module/` (retiring 55 build units and `.c` files) — 235 build units and single-function `.c` files retired total. Passes all 16 GFZE01 hashes and `fzgx lint` with zero findings.

### `sasnd`: typed TUs that own their data (2026-11-23)

`sasnd_mix.c`, `sasnd_track.c` and `sasnd_voice.c` are single units on the shared layouts in `include/sasnd/sasnd.h`, and each owns its `.sdata2`; `sasnd_voice.c` also owns `.rodata 0x800929D8..0x80092B38`. `tools/consolidate/tu_own_data.py` moves a verified range into a collapsed DOL unit. Measured while building them:

- A plain `static` helper creates its literals at its definition even when every call is inlined, and the link strips its code. `static inline` does not. Moving the zone, pitch and ratio helpers of `sasnd_track.c` to plain statics reproduced the retail pool with no primer or pool map.
- `tu_try.py` compiles a candidate with the first unit's compiler. In a run mixing GC/1.3 and GC/1.3.2, check the candidate under each before trusting a diff: one false table-addressing difference in `sasnd_voice.c` came from this.
- A caller can need a different declaration from the definition's. `fn_8005C7C0` and `fn_8005C9D8` match only with a block-scope integer-returning declaration of the later `s16 fn_8005D258`.
- All five mapped sasnd TUs are now one unit each and need no literal remap. `sasnd_core.c` owns its strings, the fade and wave tables, `.sdata2 0x801A7328..0x801A7350`, `.bss 0x801932A8..0x80199670` and `.sbss 0x801A6C78..0x801A6C88`. `tools/consolidate/tu_install.py` installs a candidate when `tu_try.py` cannot express a unit's pool selectors.
- One layout primer remains, in `sasnd_core.c`. Uninitialized objects are emitted in first-access order, which does not produce retail's `.bss` order. `= {0}` gives the retail order but moves the objects to `.data`, with or without `explicit_zero_data off`. Find the retail access that sets this order before removing the primer.
- PAL's sound data differs: the bank level offset is at 0x60 and `SndRegion` is four bytes longer, both recorded in the header. `fn_80060724`, `fn_80060950` and `fn_80060BDC` match PAL under that layout. `fn_80060C54` has further code differences, so the track and voice objects are USA and Japan only for now.

### Render TUs before `heap.c` (2026-11-23)

`0x80007A44..0x80008E34` is two TUs: `src/dol/render/render_clear.c` (5 functions) and `render_util.c` (12 functions plus the USA stub `fn_80008E30`, which stays its own USA-only unit). The names are descriptive placeholders: the retail DOL has no `render*.c` filename anchor, and the AX cross-reference has no source filename for `fn_80007CDC`. Both build under GC/2.5 and own their `.sdata2`; `render_clear.c` also owns `.sbss 0x801A6728`. Its color at `.sdata 0x801A6408` is still in the shared data unit `lbl_801A63C0.c`.

- A TU's `.sdata2` starts on an 8-byte boundary and the object before it does not include the padding. The empty word at `0x801A6F0C` separates the two TUs: one compile packs the next literal there.
- Split ends must stop at the last object. A region symbol without a size takes the distance to the next symbol, so shortening a USA object also needs `size:` on the Japan and PAL symbol.
- `fn_80008E30` is empty in USA, absent in Japan and a real function in PAL that reads this TU's literal `0x801A6F20`. `render_util.c` therefore builds for USA and Japan, and PAL links it from retail assembly.
- `fn_80008C20` keeps one marked `opt_propagation off` device. `fn_80007B68` spells out the steps of `fn_80007AB4`, because calling it swaps two stack copies.

### AHX: seven typed TUs (2026-11-23)

The AHX range `0x8004FF68..0x8005466C` is seven TUs in `src/dol/ahx/`: `ahx_bits.c`, `ahx_decode.c`, `ahx_adxt.c`, `ahx_transform.c`, `ahx_synth.c`, `ahx_synthobj.c` and `ahx_player.c`. The file names are placeholders. All 63 functions build from one unit per TU under GC/1.3.2 with `-sdata 0 -sdata2 0`, in USA, Japan and PAL, and every TU with `.rodata` owns it. `ahx_bits.c` also owns its `.bss`.

- Three of the boundaries come from data alone: `0.0f` repeats at `.rodata 0x80091338`, the version string starts on the 8-byte boundary `0x80091358`, and `.bss` jumps from `0x8018710C` to `0x80187110`.
- `-sdata 0` replaces the old array and pad declarations that kept these globals out of small data.
- The remaining `.bss` of `ahx_decode.c`, `ahx_synthobj.c` and `ahx_player.c` stays in data units: first-access order would not reproduce retail's object order without a primer.
- Marked optimizer devices remain in `fn_800501F4`, `fn_80050698`, `fn_80051448` and `fn_80053A84`.

### DOL `.text` TU map complete (2026-11-23)

`state/tumap/GFZE01_main.json` now assigns all 2,230 DOL functions to 259 TUs. The map is a draft in one respect: where no data bounds a TU, its extent is positional and its `notes` say so, and names without a retail or donor source are placeholders. That covers `sasnd_ctrl.c`, `render_*.c`, `lg_view.c`, `exi2.c` and the AHX and sasnd files.

- `sasnd_ctrl.c` holds the last 19 sasnd functions as one typed unit for USA and Japan. `fn_80064FDC` is still a lifted body with byte offsets.
- `dol_tu_split.py --pooled` splits units that carry literal bindings. The historical blockers were `dol/trk/serpoll.c`, `dol/adx/adx_tlk.c` and `dol/fn_8007FE70.c`. A 2026-11-27 audit of `units.json` against this map finds no DOL code unit spanning multiple known `.text` TU owners; unknown owners are not evidence of a boundary.

### Sample REL TU map (2026-11-27)

`config/GFZE01/sample/tus.json` records a provisional single-TU grouping for the four
functions covering the module's complete `.text` section (`0x0..0x730`) and its five-byte
`.rodata` section. The retail REL has no `*.c` filename anchor; the only readable string is
the `.rodata` object referenced by `_prolog`. The grouping follows the current matched source
unit, but the original filename and internal TU boundary are not independently proven. This
map is ownership evidence only and does not change build splits.

### DOL startup and interrupt-vector ownership

[`GFZE01_main_init.json`](../../state/tumap/GFZE01_main_init.json) records the six
TU ranges covering the DOL's `.init` code and vector table (`0x80003100..0x80005544`),
which the `.text` map did not count. The pinned MarioClub_us split and symbol
tables agree with the addresses and sizes of all 15 tracked entries, treating
the vector table as an assembly table rather than C. GFZE01 retail-object
relocations confirm the `TRK_fill_mem` call, the reset-vector branch at table
offset `0x100`, and the reset routine's call to `OSResetSystem`. The map
identifies three `.init` ranges with siblings in the `.text` map. The trailing
`_rom_copy_info` and `_bss_init_info` linker tables are not TU code. This is
ownership evidence only: source names, split extents, compilation and linkage
are unchanged.

The consolidation TU guard reads this map alongside the `.text` map. Its
`text_map_file` entries identify the same owner across sections; other `.init`
owners remain distinct when checking candidate merges.

`dol/trk/mem_TRK.c` owns the two `.init` wrappers and the `.text` fill routine
in one GC/1.3.2 object. The fill routine writes out its eight stores, which keeps
the retail call instead of inlining it. USA, Japan and PAL have the same
wrapper bytes apart from the branch displacement to their respective fill
symbols, and identical fill bodies. All three builds now compile the wrappers
from source rather than using retail fallback in Japan and PAL.

`dol/__mem.c` now owns the 0x138-byte runtime `.init` range in all three regions:
`memset`, `__fill_mem`, and `memcpy`, defined last to first because the runtime
is built with deferred code generation. The regional `__fill_mem`
symbols are at `0x80003488`: the branch in each retail `memset` targets that
address, and the entire range has identical bytes in the three DOLs.

The reset entry at `0x80005518` now builds in `dol/trk/dolphin_trk.c` with its
six `.text` siblings in USA and Japan. The `.init` entry and all six existing
functions match in both builds; PAL's existing retail fallback for this TU
is unchanged. The interrupt-vector assembly remains a separate owner.

`dol/runtime/__ppc_eabi_init.c` reunites the two `.init` assembly routines
and the three constructor/exit routines in `.text` under GC/1.2.5n. The
hardware-enable and cache-flush assembly bodies are translated from the
existing matched GX assembly; the SDK reference corroborates their form and
ownership. All three regions now link the full compiled unit, including
the two startup routines that were retail fallback in Japan and PAL.

`dol/__start.c` restores the six-entry, 0x300-byte startup code unit in all
three regions. The regional DOL headers use the same entry address, and
the differences in the startup instructions resolve to named call targets,
the stack and SDA bases, and `Debug_BBA`.
It retains the weak assembler entry and frameless register setup next to the
four C routines. GC/1.2.5n emits the two BBA small-data relocations at byte
offset +2 within the same instruction rather than +0; their type, target and
linked bytes are unchanged. The original owner now defines `Debug_BBA` as a
normal `u8` in `.sbss`; the USA `Reschedule` data import retains its separate
word and preceding extent. The linker still supplies the copy/BSS tables.

### AV system data and regional source coverage

The three existing AV system compile units now emit the USA `.data` span
`0x8015A860..0x8015ABC0` (864 bytes including alignment). The display setup
passes three arrays of 16-byte vertex format records to `fn_800726C0`; the
cache and its callers now use the same record type. The allocator diagnostics
share the `avsystem.c` filename base. The model loader's three literals are
emitted together by MWCC, with the first string exported for `avload.c`.
The three generated data-import units no longer supply these bytes.

The 31 functions now link from source in all regions, replacing eight retail
fallback functions in Japan and 31 in PAL. The PAL TV-mode switch has a
32-byte longer body: retail calls `OSGetEuRgb60Mode` and selects one of two
60-byte render-mode records. The function name is corroborated by
`libs/dolphin/os/OSRtc.c` in SwareJonge/mkdd at
`2a9eb75fefd75c649c0488742db931571cbd7812`; the call targets, flags and mode
records come from the PAL DOL. `split_resize_for` checks the corresponding
symbol-size change and all shared addresses when placing the split. The new
PAL source branch also renumbers three private float literals; `pool_for`
selects their verified PAL bindings without altering the USA/Japan map.

All code bytes and relocations match after resolving the compiler's local
`.data` base alias to the retail name at the same offset. The compile units
remain separate: putting them in one compiler invocation shifted the latter
two string bases and changed their base-relative instructions. This is a data
ownership and regional source-coverage milestone, not a complete TU collapse.

### USA main.rel consolidation and Japan/PAL source retention

The USA memory-card, second selection-display, font and sprite consolidations
use new whole-object splits. `config/GFZE01/regional_fragments.json` retains the
previously verified Japan/PAL compiler inputs instead of letting DTK silently
replace them with retail fallback. Those entries carry the old split extents in
USA coordinates; configure translates them using each region's symbol map.
Unlike `units.json`, the fragment manifest never selects units for USA. Remove
its entries and source containers when the replacement whole object is proven
to match the corresponding regions.

The strip allowlist records helpers for which no retail text survives. The
font/sprite and selection-panel placeholders preserve data layout only; their
bodies are not credited reconstructions. A bulk probe that replaced the five
font/sprite placeholders with explicit objects failed the retail hash gate.
These helpers remain compiler-diff debt, not portable replacements for the
unavailable original bodies.

### AV loader diagnostics and location strings

`avload.c` now defines six writable strings in its native `.data` range
`0x8015ABC0..0x8015AC68` (168 bytes including alignment). Their bindings and
extents come from the USA retail DOL, and uses are in the loader's allocation,
error-reporting and texture paths. The two 21-entry display lookup tables that
follow remain a separate matching import starting at `0x8015AC68`; their
contents and references are unchanged. Japan and PAL previously used retail
fallback for the six strings. The loader has the same `.text` and `.data`
match against fresh regional extraction in all three releases, and is linked
from the compiler output rather than the extracted object in each release.

### AV display lookup tables and vectors

The USA display-head fragment now defines the two 21-entry lookup tables
(`0x8015AC68..0x8015AD10`); the material fragment defines three look-at vectors
(`0x8015AD10..0x8015AD38`) using the shared `Vec3` type. The last vector retains
its measured trailing word without assigning it a semantic role. The original
split objects and consumers establish the extents and ordering. These are
ownership transfers into matching source fragments, not a claim that all of
`avdisp.c` builds as one TU. Japan and PAL keep their existing build selection.

The adjacent 288-byte diagnostic span (`0x8015AD38..0x8015AE58`) now compiles
with `avdisp_tail.c` in USA. The first string and the typed diagnostics object
retain their separate retail symbols. Combining them into one aggregate had
added an `addi` in `fn_80077B14` and `fn_80077B64`; the separate symbol allows
both material warning paths to use an ordinary `OSReport(const char *, ...)`
call and match retail text. The display tail now performs the original
base-relative arithmetic on a 32-bit DOL address rather than forming pointers
outside the first string. It still depends on the two objects being adjacent.

`avdisp_mat.c` now defines its typed 96-byte state in BSS in USA. The matrix
fragment retains its existing layout primer for matching code generation; a
plain external declaration changed the code in `fn_800756B0`, so that probe was
not adopted. The state transfer does not claim to remove that primer.

## MSL is built with `-inline deferred` (2026-11-24)

In USA and PAL, `exit.c` owns its 64-entry `__atexit_funcs` callback table and
`alloc.c` owns its default pool. The pool initializer in retail clears 52 bytes;
the old 56-byte import also covered the four bytes before the next 8-byte-aligned
object. The split still preserves that alignment gap.

The four MSL exit-state words and the byte-sized allocation initialization
flag now build from `exit.c` and `alloc.c` in USA and PAL. The destructor
chain head builds with its typed linked-list walker in USA. The console
initialization flag is defined with its writer in USA. The zero-valued
operands used by `log` and `log10` are defined as doubles in their respective
units in all three builds. These transfers retain the measured small-BSS
ordering and alignment gaps. The shared `errno` storage remains separate;
its consumers establish its use, not its original translation unit.

### MetroTRK and debugger-driver small BSS

The DDH and GDEV initialization flags, EXI2 callback, and six debugger-driver
state objects now compile with their users in USA, Japan, and PAL. The three
flags and callback slots that formerly had oversized standalone definitions
retain their split extents and following padding. The EXI2 callback must use
16-byte alignment: PAL's slot is at `0x801AA2F0`, and overaligning it shifts
the following small-data addresses by 16 bytes. The existing pair at
`lbl_801A6E18` is built separately in all regions to retain both symbols in
the gap. Ninja links all five objects from source; each `.sbss` split matches
the freshly extracted retail object, and all regional retail hashes pass.

`nubinit.c` now links from source in all three releases and owns the endian
flag in ordinary BSS. The retail PAL banner is v2.6; USA and Japan use v2.0.
The input-pending slot now has its pointer type and builds from source in
all three regions. Keep it in a separate small-BSS unit: compiling `nubinit.c`
with `-sdata 0` preserves its retail HA/LO loads of the two typed globals, but
would place a pointer defined in that same unit in ordinary BSS. The slot
retains 32-byte alignment in USA and 16-byte alignment in Japan and PAL.

The event queue, three message buffers, and serial-poll state now build in
`nubevent.c`, `msgbuf.c`, and `serpoll.c` in all three regions. The support
state also builds with `support.c` in all three regions. Together these definitions replace two
standalone BSS imports. The support definition explicitly selects ordinary
BSS through MWCC's `.data` section declaration: an unqualified definition
landed in small BSS and shifted the linked layout.

In USA, `serpoll.c` also owns its eleven trace strings at `.rodata`
`0x800956C0..0x80095850`. Ordinary literals under GC/1.3.2 with `-str readonly`
produce the retail first-use order: 393 initialized bytes followed by seven
verified zero alignment bytes. This replaces six private string arrays and
five byte-offset format-string accesses, removes eleven pointer-to-integer
casts, and retires the standalone byte-array import and pool binding. All
sixteen USA target hashes pass; Japan/PAL retail inputs were unavailable for
this ownership change. Reproduction evidence is in
[`serpoll-native-rodata-20261127.json`](../../state/repairs/serpoll-native-rodata-20261127.json).

PAL's final support routine (`fn_8008AD00`) preserves the reply status on a
length mismatch instead of synthesizing the USA/Japan status. Its retail
function is `0x220` bytes, `0x20` shorter than the other variants. The PAL
split translates its verified final-function extent without excluding any
shared function or the support BSS object.

### MSL stream and decimal state

The standard-stream table (`__files`, 320 bytes) is owned by `ansi_files.c`
in USA and PAL. The retail `.data` contains three initialized 80-byte stream
records and a fourth zero record; each populated row has two buffer addresses,
three console callbacks and a link to the next row. The structure and callback
types follow the stream consumers rather than a flattened import. PAL's
`0x8015D858` table and its targets were checked against the original DOL.
The three 256-byte console buffers also belong to `ansi_files.c`; their BSS
extent is bracketed by independent neighboring objects in both USA and PAL.
The build keeps those neighbors in their previous order and compiles the
stream table and buffers without pool remapping. Japan retains its previous
fallback.

The eight-entry decimal powers table at `0x8015AF98` is now private to
`ansi_fp.c`, its only source consumer. It precedes that object's switch tables
in `.data`, rather than sharing an imported object with the stream records.
The compiled `.text` and `.data` match in USA and PAL; Japan retains its
existing fallback for `ansi_fp.c`.

MWCC's `-inline auto,deferred` emits a file's functions in reverse source order and can inline a
function defined later in the file. MSL's retail TUs are laid out last-defined-first (string.c starts
with strstr and strtok, FILE_POS.c with fseek, _fseek, ftell), and FILE_POS.c's `_fseek` inlines
`_ftell`, which only deferred inlining allows. Written in MSL's source order and compiled with
`-inline auto,deferred`, string, scanf, printf, file_io, ansi_files, direct_io, buffer_io, mem,
strtoul, strtold, GCN_Mem_Alloc and FILE_POS reproduce retail; `tools/consolidate/tu_reverse.py`
reverses an address-ordered file and `tu_order.py` checks the emitted order. Reordering renumbers
`@N` literals, so pooled units need their maps re-derived (`tu_try.py ... --apply`).

### MetroTRK message handlers

`msghndlr.c` now builds all eight mapped functions as one GC/1.3.2 object in USA and Japan.
The SerialIO handler's three literals occupy the first `0x34` bytes of the message-handler
string pool, immediately before `DoContinue` at `lbl_800958C4`. Disabling small data and
compiling the strings read-only preserves the handler's existing HA/LO pair and leaves the
seven other functions and their `.data` jump tables unchanged. The single remaining pool
binding is to `lbl_80095890`; read-only data ownership did not move. PAL coverage is unchanged.

### Profile REL ownership evidence

The GFZE01 `profile.c` map covers the 41 functions in the REL's contiguous `0x0..0x6D48`
text range. `tools/seeds/debug_strings.py --module profile` finds the `profile.c` string at
section 5 offset `0x82BF8` through `_epilog`'s direct references. That seed omits `_prolog`:
its retail instructions at `0x88` and `0x450`, `0x474`, and `0x4F0` instead reach the same
string as `.data + 0x80000 + 0x2BF8` for three allocations. It also wires profile callbacks
from the next code group and uses the same BSS base as `_epilog`. These observations place
the entry point in the same map; the remaining helper extents are inferred from the single
filename anchor and module limits. No compile units or data ownership changed.

### movie_module: Sofdec TU map and recut (2026-11-27)

`tools/consolidate/tumap_movie.py` maps movie_module onto MK Deception's GQNE5D `libmwsfdg.a`
link order (CC0 dtk config): 78 TUs, 789 of 791 functions (`_prolog`/`_epilog` are the entry
prefix). A global alignment by function size, with 104 forced anchors (equal names and the
Sofdec import bindings), gives 484 equal-size pairs and 77 contiguous objects in donor order;
the 23 runs it leaves between two objects are decided in the script's `GAPS` table from
.rodata/.bss relocations, CRI error strings (they name their function) and the static call
graph. GX's Sofdec is SFD/GC 1.852 (May 2003), older than the donor: objects carry extra
functions and lack others, and `mpvabdec.o` links between `mpv_umc` and `mpv_mcy`.

`tools/consolidate/rel_tu_batch.py movie_module --recut --apply` cut the 37 units that crossed
those boundaries into per-TU pieces (each checked against its old unit), and the TU guard now
reads every REL `tus.json`, so the consolidators merge only within TUs. Result: crossing units
45 -> 8, one-unit TUs 16 -> 25, code units 303 -> 312. Most TUs still fail as one file: the
lifted blocks declare shared callees and globals with conflicting types (`strncmp(u32, u32,
u32)` against `strncmp(void *, char *, s32)`, pointer arguments passed as `u32`, two struct
views of one global). That is declaration reconciliation (`fzgx tutruth` after `fzgx tu-migrate
--module movie_module`, or donor C), not another merge pass. The remaining crossing units: five
whose pool maps bind section selectors (`...rodata.0`, `...bss.0`, which `tu_try.py` cannot
rebind), and `fn_12_1EF80`, `fn_12_30930`, `fn_12_670C` (data splits or assembly).

Follow-up (same day): `decl_prune.py` removed 1,992 leftover declarations from the recut pieces
(object-identical), `rel_tu_migrate.py` moved 35 multi-unit Sofdec TUs into block-format TU
files, and `fzgx tutruth` + `relmerge.py` collapsed nine of them to one unit each (sud_lib,
sfd_mem, sfd_pl2, sfd_set, sfd_uo, sfd_vom, uty_tmr, mwstm, mwsfdsvm); movie_module
code units 312 -> 292. tutruth assumed one block per unit; two fixes make multi-block units
work (restore a unit whole, carry private-type renames into the unit's later blocks). What still
fails is the same assumption elsewhere: a later block of a multi-function unit inherits the
earlier block's declarations, so tutruth sees no old declaration to adapt its calls from
(`fn_12_24A88(arg0, 0xff000a01)` against a pointer prototype) and the unit's joined text no
longer compiles. Next: split those units into one function per unit before tutruth (each block
then carries its own declarations, the model tutruth verifies), or teach tutruth to read a
block's inherited declarations from its unit.

### REL TU pipeline on the older game TUs (2026-11-27)

`rel_unit_split.py` -> `fzgx tutruth` -> `relmerge.py` collapsed 15 Sofdec TUs, but over 25 of the
39 multi-unit TU files in `main_rel`, `customize`, `title` and `option` it merged none (every
attempt was rolled back; the 14 largest files were not tried). The failures point at three
limits, none of them a matter of more attempts:

- `tutruth` verifies each rewritten block in USA only. These TU files also feed Japan and PAL,
  and a USA-identical rewrite changed PAL `main_rel.rel` in three of them. Its oracle needs the
  regional builds before its rewrites can be trusted here.
- TU files that define data under their prologue (`option/_prolog.c`) end up defining the same
  objects in several units (`multiply-defined: lbl_4_data_*`). Definitions must stay with one
  unit until the TU is one unit.
- Where blocks disagree beyond what call-site casts and renames fix, `tutruth` restores them
  self-contained: the result has no fewer `noprologue` blocks, and the driver discards it.

`relmerge.py` now retains Japan/PAL units as regional fragments when a merge is USA-only, so
once `tutruth` passes in all regions these files can merge without losing regional source.

### Regional reconciliation and native REL data ownership

`tutruth` checks each complete generated unit against its production object in every region
the unit already builds for. Run `tools/consolidate/gate.sh` first to populate the regional
profiles and production objects. Reconciliation compares the emitted sections, symbol layout,
alignment and relocations after applying the existing pool bindings. Numbered private names
can change only when the same relocation sites and full object comparison prove the new map.
Failed groups restore their old source, including exactly one copy of their original prologue.
Simple named prologue storage stays with the unit whose split already owns it; other units
see declarations only. These checks supplement, not replace, the three-region linked hashes.

The first measured collapse after this change is Sofdec `mpv_err.c`: four functions in
`.text` `0xA660..0xA7B0`, one GC/1.3.2 object, no pool map and no isolated blocks. The
shared declarations retain the TU's private inline helper instead of making it an extern.
All three regions retain source coverage for the four functions.

For `mwsfdfrm.c`, the split-first candidate did not recombine: the loader's standalone error
call declares a different variadic ABI. Reconcile the original grouped units instead when
their combined objects verify: four units stay four while isolated blocks fall from ten to
two. The unit containing that call keeps its original source and compiler profile.

The same grouped retry retired all thirteen isolated blocks in `sfd_con.c`. The next pass
resolved the whole-file declaration conflict: both callers now declare `fn_12_6B28` with
the opaque `MovieEntry` return pointee used by its reconstructed definition. GC/1.3.2 with
`-use_lmw_stmw on` compiles the thirteen functions at `.text` `0x22FBC..0x23F00` as one unit
instead of six. All thirteen functions match the freshly split retail objects in USA, PAL,
and Japan, and all three linked hash gates pass. No pool map or regional fragments are needed.

The smallest-first sweep also reconciled `sfx_cnv.c`: 16 to 2 isolated blocks with fourteen
compile units both before and after. The candidate did not collapse to a single object;
only the declaration sharing is retained, with all three hash and lint gates passing.

Two more declaration-only changes preserve the existing splits. `dct_ac.c` uses the existing
typed transform and inverse-table declarations and retires two isolated blocks. Its proposed
three-to-one merge failed the PAL build because the pool retargeter could not empty a private
section; the original splits remain. A follow-up compiled the same merged source under the
three production region profiles. All three derived the same two literal bindings and the
same `.bss` section-base binding. After applying them, `.rodata` and `.fzgxpool` were empty,
but `.bss` still contained `0x404` bytes: the wrapper now refers directly to the in-object
definition of `lbl_12_bss_798`, whereas the initializer uses the section base. The actual
blocker is the local storage that cannot be discarded, not PAL-only literal numbering.
Replacing the transform's zero literal with an extern changes its relocation layout and
does not solve this. The successful follow-up moved the `0x798..0xBA0` BSS split into the
single `dct_ac.c` unit, removed the now-obsolete BSS retargeting and retired the standalone
import. The existing table definitions occupy `0x404` bytes, with the next split starting
at the original aligned boundary. The initializer's `...bss.0` relocations resolve to the
same address as `lbl_12_bss_798`; the raw objdiff score does not recognize that equivalence.
All three regions build the merged unit from source and match the linked retail hashes.
`bg_for.c` drops from thirteen to five isolated blocks
at the original twelve units. Its split-first candidate had fourteen units, and combining
the original groups still hits the duplicate `Fn183D28Vec3` typedef. The accepted rewrite
rebinds two renumbered MWCC literals without changing their retail targets.

Reconciliation against the original twelve `mwsfdsfx.c` units retires 23 isolated blocks
(32 to 9). The split-first variant leaves more units and was rejected. The whole-file compile
still exposes incompatible `MWSFSVM_Error` declarations between groups; no split or compiler
profile changes are part of the retained result. All three region builds and hashes pass.

`main_rel/driver.c` shares four more isolated blocks (12 to 8) across its existing eight
units. A whole-file build still rejects the conflicting private declarations of
`lbl_1_bss_6F648`; the original splits and compiler settings remain in place.

For large TUs, `fzgx tutruth TU --repair-budget N` limits optional declaration-repair trials.
Zero skips the search after the initial reconciliation; it does not skip the initial or
final regional object checks. The JSON reports `repair_trials` and `repair_budget_reached`.
Use this mode for a first sweep and revisit useful failures with a higher budget. The split
`interview.c` replay finished in 60 seconds at budget zero, with all 60 intermediate units
verified under their matching regional profiles, but all 79 blocks remained isolated. That
result is not a merge or a reason to retain the intermediate splits.

At its original fourteen units, `movie_module/sfd_tim.c` drops from 37 to 15 isolated
blocks using three repair trials. All three regional hash and lint gates pass at the
existing splits. Whole-file probes still reject the duplicate `MovieModule_u2` tag.

The smallest-first sweep now has a terminal result for all 63 multi-unit REL files from
the `df39b67f1` inventory. The unbounded driver recorded results through index 55; a
separate, zero-repair-budget replay covered indices 56–62. The split-first path retained
three candidates: `mpv_err.c` collapsed to one unit, while `sfx_cnv.c` and `driver.c`
reduced isolation at their original unit counts. The other sixty split-first candidates
were discarded. This does not count the separate grouped and manual passes, including the
verified `sfd_con.c` collapse. Interview and the last six files did not qualify for
retention. A completed sweep is not equivalent to completing R1: 61 of 145 mapped REL
source files still build as multiple units. Use the rejected object or compiler diagnostics
to select the next repair rather than repeating the same split-first pass unchanged.

`movie_module/sfd_see.c` now builds as one unit instead of two. The analysis and
estimation helpers had duplicate private names despite taking different reconstructed
views of the handle. Naming the estimation helpers separately removes that collision
without changing their bodies or compiler settings. The merged USA text range is
`0x2D008..0x2D500`; all five functions match their freshly extracted retail objects
in USA, Japan and PAL. No new pool bindings were needed.

`movie_module/cftfx.c` now builds as one unit instead of two. The conversion
routines shared eight identical BSS definitions, each duplicated with its own
ordering primer in the old split. The merged file keeps one copy and uses the
second group's existing GC/1.3.2 `-use_lmw_stmw on` profile. All 12 functions
match fresh retail objects in USA, Japan and PAL. The BSS and constant pool
still link through existing retail data splits; the merge is not a transfer
of data ownership.

The subsequent `cftfx.c` ownership transfer assigns `.bss` `0x1E088..0x1E3DC`
to its existing code unit. In the old split, the `0x354`-byte opaque import
provided storage for the section-base remap; the conversion routines were its
only recorded consumers. The source already defines the two matrices, three
pointers and three conversion tables. Fresh MWCC objects in all three regions
emit them at offsets `0x0`, `0x24`, `0x48`, `0x4C`, `0x50`, `0x54`, `0x154`
and `0x254` respectively, filling the whole range. Retire the opaque import and
BSS retarget only; the constant pool and existing ordering primer remain.

Two more Sofdec code units now own their BSS. `mwsfdsvm.c` owns the error buffer
and server state at `0x1B8A0..0x1B9B0`, formerly three standalone imports.
`DCT_FsriInitSparseTbl.c` owns the `float[64][64]` table at `0xDB0..0x4DB0`;
the neighboring `0xBA8..0xDB0` import was left alone. Both use ordinary BSS
definitions with the existing alignment requirements, without the importer's
section overrides. The compiled objects filled the transferred ranges, and
every function in the two units matched retail in USA, Japan and PAL.

In `movie_module/mpv_hdec.c`, `MPV_MoveChunk` now uses the shared Sofdec
stream declarations in `sofdec/sj.h`. Removing its obsolete isolation marker
leaves the existing group intact: both `MPV_MoveChunk` and `fn_12_ABDC` match
retail in all three regional objects.

The two `customize/emblem.c` groups share `EmbColor` without duplicating the
editor's help table or BSS. The storage stays in the first group's block;
eight canvas blocks use the shared prologue. Both USA objects are byte-identical
to their pre-change builds, and Japan/PAL coverage is unchanged. A single
object still changes four instruction words in `fn_3_14778` and was not kept.

Four `movie_module/sfd_buf.c` blocks (`fn_12_21D40`, `fn_12_224FC`,
`fn_12_22FB4`, and `fn_12_22FB8`) now include the shared prologue. The three
affected compile units are byte-identical to their baseline objects in every
region. The whole-file probe still stops at conflicting `fn_12_2F210`
declarations; the compile-unit count is unchanged.

`tools/consolidate/rel_own_data.py` transfers whole adjacent import units into a specified
one-unit REL TU. It checks contiguity and matching regional coverage, carries over the existing
typed definitions in retail order, and verifies the moved symbols against fresh compiled and
retail split objects in addition to the three-region link gate. For a private string already
emitted by the TU, `--native-literal` retires the duplicate import and pool binding without
changing the source spelling that produces the retail code.

- `sample/_prolog.c` takes `.rodata` `0x0..0x5` in USA and PAL. `_prolog` is the import's
  only consumer, and the existing GC/1.3.2 literal (`@33`) emits the five bytes at offset zero
  without the pool fixup. The attempted named-array spelling shortened PAL `_prolog` by one
  instruction and was rejected. NTSC-J continues to use its prior fallback.
- `main_rel/burner.c` extends USA `.data` from `0x27DE0..0x27E08` to `0x27DE0..0x27E20`.
  Its filename anchor `lbl_1_data_27E08` (9 bytes) and `lbl_1_data_27E14` (12 bytes of existing
  zero-initialized storage) follow the 40-byte object already in the TU. GC/1.3.2 emits the
  moved objects at section offsets `0x28` and `0x34`. This preserves the imported C types and
  layout, without claiming to recover the zero object's purpose; regional fallback is unchanged.

### Partial contiguous REL TU collapses (`tutruth` + `relmerge --keep`, 2026-11-27)

`tools/fzgx/tutruth.py` now parses function-pointer parameter lists in prototypes (nested
parentheses in `PROTO_RE`) and prefixes colliding block-private `static`/`inline` helpers and
pool primers with `<block>_` so merged compiles do not fail on duplicate local helper names.
Pairing `tutruth` with `relmerge.py --keep` over the longest contiguous non-reverted run
collapsed four additional multi-unit REL TUs (`code_units` 1407 -> 1395, `noprologue` 603 -> 601),
all verified across `GFZP01`, `GFZJ01`, `GFZE01`, and `fzgx lint` (0 findings):

- `rel/main_rel/bg_cas_b.c`: 3 -> 2 units (merged 2 contiguous units; remaining unit `fn_1_FB870`
  owns `.rodata`/`.bss` and defines `lbl_1_bss_84454[5]` against an extern struct view).
- `rel/movie_module/sfd_lib.c`: 5 -> 2 units (merged 7 split units into one).
- `rel/movie_module/mwsfdsl.c`: 10 -> 6 units (merged 8 split units into one).
- `rel/movie_module/sfd_mps.c`: 12 -> 8 units (merged 5 split units into one).

Remaining blockers logged on the unmerged small/medium game and Sofdec TUs: `emblem.c`
(`fn_3_14778` 4 words differ), `option/_prolog.c` (`fn_4_ABB0`/`fn_4_AC58` 14/3 words differ
under GC/2.5; `fn_4_0` kept self-contained), `screen_effect.c` (`fn_1_76A94` redeclared),
`screen_effect_b.c` (`Sig_fn_1_556F8_Fn1_556F8Object` redeclared + regional mismatch),
`driver.c` (`static lbl_1_bss_6F648` vs extern), `enemy_ctrl.c` (`lbl_1_bss_7AC48` + regional
mismatch), `sfd_hds.c`/`sfx_cnv.c` (reloc layout differs), `sfd_trn.c` (function size/padding
mismatch), and `mwsfdfrm.c`/`mwsfdsfx.c` (`MWSFSVM_Error` signature conflict).

### Full `sfd_trn.c` collapse and ready contiguous-run sweep (2026-11-27)

Closing the leaked `#pragma opt_propagation off` after `fn_12_2F63C` in `rel/movie_module/sfd_trn.c`
restored the 1-instruction diff in `fn_12_2F730`/`fn_12_2F7AC` and collapsed `sfd_trn.c` from
4 units to 1 unit (`rel_tu_files_one_unit` 87 -> 88). Sweeping all 36 remaining multi-unit REL TUs
for existing contiguous non-`noprologue` runs with `relmerge.py --keep` eliminated 39 total code
units (`code_units` 1395 -> 1356, `pool_remapped_units` 592 -> 590), all verified across `GFZP01`,
`GFZJ01`, `GFZE01`, and `fzgx lint` (0 findings):

- `rel/movie_module/sfd_trn.c`: 4 -> 1 unit (full 1-unit collapse)
- `rel/movie_module/sfx_cnv.c`: 14 -> 4 units
- `rel/movie_module/mwsfdsfx.c`: 12 -> 4 units
- `rel/movie_module/sfd_mps.c`: 8 -> 4 units
- `rel/movie_module/mwsfdfrm.c`: 4 -> 2 units
- `rel/movie_module/mwsfdlib.c`: 4 -> 3 units
- `rel/movie_module/sfd_tim.c`: 14 -> 13 units
- `rel/main_rel/ghost.c`: 46 -> 42 units (Japan/PAL retained in `ghost_regional.c`)
- `rel/main_rel/sound.c`: 39 -> 37 units (Japan/PAL retained in `sound_regional.c`)
- `rel/main_rel/camera.c`: 20 -> 19 units (Japan/PAL retained in `camera_regional.c`)
- `rel/main_rel/bg_for.c`: 12 -> 11 units (Japan/PAL retained in `bg_for_regional.c`)
- `rel/main_rel/bg_win.c`: 17 -> 16 units (Japan/PAL retained in `bg_win_regional.c`)
- `rel/main_rel/sel_static_disp_c.c`: 53 -> 52 units (Japan/PAL retained in `sel_static_disp_c_regional.c`)

A follow-up greedy maximal-sub-run sweep (plus canonicalizing all `STB_LOCAL` symbol names by
`(section, offset)` in `tools/fzgx/tutruth_build.py`'s `link_signature`) eliminated 6 more code
units (`code_units` 1356 -> 1350, `pool_remapped_units` 590 -> 588) across `GFZP01`/`GFZJ01`/`GFZE01`
and `fzgx lint` (0 findings):

- `rel/customize/_prolog.c`: 53 -> 51 units (Japan/PAL retained in `customize/_prolog_regional.c`)
- `rel/main_rel/driver.c`: 8 -> 6 units (Japan/PAL retained in `driver_regional.c`)
- `rel/main_rel/bg_common.c`: 14 -> 13 units (Japan/PAL retained in `bg_common_regional.c`)
- `rel/interview/interview.c`: 52 -> 51 units

### Static-helper deduplication and `main_rel` collapse batch (2026-11-27)

Prefixing colliding block-private `static`/`inline` helpers and pool primers across 21 multi-unit
REL TUs followed by `fzgx tutruth --repair-budget 0` + greedy `relmerge.py --keep` eliminated
10 more `main_rel` code units (`code_units` 1350 -> 1340, `pool_remapped_units` 588 -> 587),
verified across `GFZP01`, `GFZJ01`, `GFZE01`, and `fzgx lint` (0 findings):

- `rel/main_rel/camera_c.c`: 16 -> 14 units
- `rel/main_rel/screen_effect_b.c`: 12 -> 10 units
- `rel/main_rel/background.c`: 17 -> 15 units
- `rel/main_rel/ghost.c`: 42 -> 40 units
- `rel/main_rel/camera.c`: 19 -> 18 units
- `rel/main_rel/sound.c`: 37 -> 36 units

### Full `mwsfdfrm.c` collapse and adjacent REL data ownership (2026-11-27)

Retiring the remaining two isolated blocks (`fn_12_3379C`, `fn_12_33874`) in
`rel/movie_module/mwsfdfrm.c` (removing duplicate `Sig_fn_12_2D470_MovieModuleState` and dead
`MWSFSVM_Error` return capture) collapsed `mwsfdfrm.c` from 2 units to 1 unit
(`rel_tu_files_one_unit` 88 -> 89, `code_units` 1340 -> 1339). In the same verified batch,
`tools/consolidate/rel_own_data.py` transferred two adjacent standalone data imports into their
owning one-unit REL TUs (`data_units` 3444 -> 3442), verified across `GFZP01`/`GFZJ01`/`GFZE01`,
exact compiled/retail symbol extents, and `fzgx lint` (0 findings):

- `rel/main_rel/accessory_b.c` absorbed `rel/main_rel/data/lbl_1_bss_897A0.c` (`.bss 0x89760..`, 2 symbols).
- `rel/title/title.c` absorbed `rel/title/data/lbl_8_data_7E50.c` (`.data 0x0..0x7E60`, 2 symbols).

A follow-up exclusive-consumer `rel_own_data.py` batch transferred seven more standalone `.bss`/`.data`
imports into their owning one-unit REL TUs (`data_units` 3442 -> 3435), verified across
`GFZP01`/`GFZJ01`/`GFZE01`, compiled/retail symbol extents, and `fzgx lint` (0 findings):

- `rel/movie_module/mpv_err.c` <- `lbl_12_bss_4E60.c`
- `rel/movie_module/fn_12_4F3C.c` <- `lbl_12_data_0.c`
- `rel/movie_module/fn_12_A374.c` <- `lbl_12_data_68.c`
- `rel/movie_module/sfd_con.c` <- `lbl_12_bss_69B0.c`
- `rel/main_rel/background_c.c` <- `lbl_1_bss_6EA80.c`
- `rel/main_rel/bitmap.c` <- `lbl_1_bss_3E000.c`
- `rel/main_rel/ranking_d.c` <- `lbl_1_bss_8F588.c`

Five additional exclusive `.bss`/`.data` imports transferred into their owning one-unit REL TUs
(`data_units` 3435 -> 3430), verified across `GFZP01`/`GFZJ01`/`GFZE01`, compiled/retail symbol
extents, and `fzgx lint` (0 findings):

- `rel/sel/record.c` <- `lbl_10_data_6BD0.c`
- `rel/movie_module/sfd_con.c` <- `lbl_12_bss_7250.c`
- `rel/main_rel/ptclput.c` <- `lbl_1_bss_6EA88.c`
- `rel/main_rel/custom_memcard.c` <- `lbl_1_data_41930.c`
- `rel/main_rel/ranking_d.c` <- `lbl_1_bss_8F878.c`

### `profile.c` block-format migration and initial merge (2026-11-27)

`tools/consolidate/rel_tu_migrate.py profile --apply` migrated all 20 standalone `src/rel/profile/*.c`
units (41 functions) into the canonical block-format TU `src/rel/profile/profile.c` (`rel_tu_files`
145 -> 146). Running `fzgx tutruth rel/profile/profile.c --repair-budget 10` (prefixing 40 colliding
static helpers) and `relmerge.py --keep` merged 2 contiguous units (`profile`: 20 -> 19 units,
`code_units` 1339 -> 1338), verified across `GFZP01`, `GFZJ01`, `GFZE01`, and `fzgx lint` (0 findings).

### Partial `movie_module` TU migration and 26-unit collapse batch (2026-11-27)

Added `--partial` mode to `tools/consolidate/rel_tu_migrate.py` so non-crossing, non-`asm` C units
of mapped REL TUs can migrate into block-format TU files without waiting on a single crossing/asm
neighbor. Migrating 13 remaining `movie_module` TUs (75 standalone C files -> 13 TU files,
`rel_tu_files` 146 -> 159) and running `fzgx tutruth --repair-budget 10` + greedy `relmerge.py --keep`
eliminated 26 `movie_module` code units (`code_units` 1338 -> 1312, `rel_tu_files_one_unit` 89 -> 93),
verified across `GFZP01`, `GFZJ01`, `GFZE01`, and `fzgx lint` (0 findings):

- `rel/movie_module/mps_get.c`: 3 -> 1 unit (full 1-unit collapse)
- `rel/movie_module/mpv_cdec.c`: 5 -> 1 unit (full 1-unit collapse)
- `rel/movie_module/mwsfdply.c`: 5 -> 1 unit (full 1-unit collapse)
- `rel/movie_module/mwsfdsst.c`: 3 -> 1 unit (full 1-unit collapse)
- `rel/movie_module/sfd_mpv.c`: 17 -> 13 units
- `rel/movie_module/mwsfdset.c`: 7 -> 3 units
- `rel/movie_module/mps_lib.c`: 4 -> 2 units
- `rel/movie_module/mpv_lib.c`: 4 -> 2 units
- `rel/movie_module/mps_dec.c`: 4 -> 3 units
- `rel/movie_module/sfh_main.c`: 3 -> 2 units

Follow-up Sofdec collapses + DOL pragma cleanup (`code_units` 1312 -> 1306, `rel_tu_files_one_unit`
93 -> 94, `devices` 523 -> 521, `pragma_setters` 626 -> 620), verified across `GFZP01`, `GFZJ01`,
`GFZE01`, and `fzgx lint` (0 findings):

- `rel/movie_module/mps_lib.c`: 2 -> 1 unit (full 1-unit collapse after renaming colliding `static inline fn_12_6C78`)
- `rel/movie_module/dct_fsri.c`: 3 -> 2 units (under `GC/2.7`)
- `rel/movie_module/mpv_umc.c`: 7 -> 5 units (forward-declared `MovieModule` in prologue)
- `rel/movie_module/sfd_adxt.c`: 10 -> 8 units (forward-declared Sofdec handle structs in prologue)
- `dol/gx/GXInit.c`: removed three redundant `#pragma peephole off` / `reset` pairs (`devprobe.py`: `SAME`)

Breaking below 1,300 code units (`code_units` 1306 -> 1299, `rel_tu_files_one_unit` 94 -> 95),
verified across `GFZP01`, `GFZJ01`, `GFZE01`, and `fzgx lint` (0 findings):

- `rel/movie_module/mps_dec.c`: 3 -> 1 unit (full 1-unit collapse under `GC/1.3.2 -use_lmw_stmw on` after `#undef`-guarding per-block `READ_BITS`/`READ_BIT`/`SKIP_BITS` macros)
- `rel/movie_module/sfd_ply.c`: 14 -> 9 units (forward-declared Sofdec handle structs in prologue + `tutruth` + greedy `relmerge --keep`)

### `tutruth` / `relmerge` fixes and 20-unit REL collapse batch (2026-11-28)

Three targeted fixes in `tools/fzgx/tutruth.py` (recursive `#include` scanning for `hdecl`, collision-free `fresh_type_name()` when renaming colliding block typedefs, and preserving `prologue_storage` types over conflicting externs) plus three fixes in `tools/consolidate/relmerge.py` (appending new fragments into existing `*_regional.c` containers, validating non-empty pool maps with `poolfix.py` before accepting a merge, and rejecting local `@N` pool targets) eliminated 20 REL code units (`code_units` 1262 -> 1242, `pool_remapped_units` 584 -> 580, `noprologue` 859 -> 857), verified across `GFZP01`, `GFZJ01`, `GFZE01` (`16 files OK`), and `fzgx lint` (0 findings):

- `rel/main_rel/sel_static_disp.c`: 46 -> 40 units (appended Japan/PAL fragments to `sel_static_disp_regional.c`)
- `rel/customize/emb_paste_editor.c`: 18 -> 13 units (`tutruth` `noprologue` 14 -> 10 + 2-unit and 5-unit merges; Japan/PAL retained in `emb_paste_editor_regional.c`)
- `rel/movie_module/sfd_ply.c`: 9 -> 6 units (4-unit merge `fn_12_2C640..fn_12_2CD44`)
- `rel/main_rel/load.c`: 19 -> 17 units (appended Japan/PAL fragments to `load_regional.c`)
- `rel/main_rel/bg_for.c`: 11 -> 10 units (appended Japan/PAL fragments to `bg_for_regional.c`)
- `rel/main_rel/camera_b.c`: 7 -> 6 units (appended Japan/PAL fragments to `camera_b_regional.c`)
- `rel/main_rel/get_line.c`: 3 -> 2 units (`fn_1_1071E8..fn_1_10780C`)
- `rel/customize/toolkit.c`: 13 -> 12 units (`fn_3_1BA20..fn_3_1BF08`)

Follow-up declaration reconciliation (`fn_1_F5D94`, `fn_1_4270C`, `fn_1_4300C`, `fn_1_12F118`, `fn_1_36AD0`, `fn_80008BA8`, `fn_1_4D0D4`) + greedy `relmerge.py --keep` eliminated 6 more REL code units (`code_units` 1242 -> 1236, `pool_remapped_units` 580 -> 578), verified across `GFZP01`, `GFZJ01`, `GFZE01` (`16 files OK`), and `fzgx lint` (0 findings):

- `rel/main_rel/archive.c`: 35 -> 31 units (3-unit merge `fn_1_12C5E4..fn_1_12CB04` + 2-unit merges `fn_1_12CCB0..fn_1_12CEA8`, `fn_1_12E424..fn_1_12ECA8`)
- `rel/main_rel/spline.c`: 16 -> 15 units (`fn_1_F4F08..fn_1_F5D94`)
- `rel/main_rel/motasglist_b.c`: 11 -> 9 units (`fn_1_4270C..fn_1_42AD0..fn_1_4300C`)
- `rel/main_rel/live_camera.c`: 21 -> 20 units (`fn_1_10AF0..fn_1_1138C`)
- `rel/title/operation.c`: 31 -> 30 units (`fn_8_988C..fn_8_9B04`)

### DOL `ax_rna.c` 6->1 collapse, 6 REL collapses, and 42 R5 `addr_to_int` removals (2026-11-28)

Verified across `GFZP01`, `GFZJ01`, `GFZE01` (`16 files OK`), and `fzgx lint` (0 findings) — `code_units` 1233 -> 1222 (`main` 287 -> 282, `main_rel` 526 -> 520), `dol_tus_one_unit` 255 -> 256 / 259, `pool_remapped_units` 577 -> 573, `addr_to_int` 322 -> 280:

- `dol/adx/ax_rna.c`: collapsed all 6 contiguous C units (`dol/AXRNA_SetAdjsfreqFlg.c`, `dol/axrna_end_trans.c`, `dol/AXRNA_Destroy.c`, `dol/AXRNA_Create.c`, `dol/axrna_voice_drop.c`, `dol/AXRNA_Init.c`, `0x8005A668..0x8005BE68`, 23 functions) into 1 TU under `GC/1.3.2` (`-sdata 0 -sdata2 0 -str reuse,readonly -use_lmw_stmw on -inline on,noauto`), reducing pool-remapped units by 2.
- `dol/av/avsystem.c` (blocker documented): retail `.text` disassembly proves `avsystem.c` (`...data.0` = `0x8015A860`), `fn_80070AC0.c` (`...data.0` = `0x8015AA78`), and `fn_80070E1C.c` (`...data.0` = `0x8015AB70`) were 3 separate retail TUs with distinct `.data` string-pool bases (superseded 2026-11-30: two of the three cuts were misplaced, see below); `THPDec.c` and `avdisp.c` remain split by interleaved asm units.
- `rel/main_rel/` (6 units collapsed): `archive.c` 31 -> 29 (`fn_1_12A8A4..fn_1_12A9BC`, `fn_1_12BF7C..fn_1_12C0EC`), `motasglist_b.c` 9 -> 7 (`fn_1_442D8..fn_1_44A74`), `live_camera.c` 20 -> 19 (`fn_1_11ABC..fn_1_11C08`), `bg_common.c` 13 -> 12 (`fn_1_105BD8..fn_1_105CC8`).
- R5 `addr_to_int` cleanup (-42): removed 16 redundant `(T *)(u32)&x` casts across 9 REL files and typed `DVDClose`, `fn_1_6DD68`, `fn_1_53FE4`, `fn_1_F7870`, and `fn_1_53C9C` call sites across `memcard.c`, `effect_car.c`, `sel_b.c`, `sel_static_disp_b.c`, `custom_memcard.c`, and `profile.c`.

### Breaking below 1,200 code units: 32 REL units collapsed, 48 `noprologue` retired, 16 `addr_to_int` removed (2026-11-28)

Verified across `GFZP01`, `GFZJ01`, `GFZE01` (`16 files OK`), and `fzgx lint` (0 findings) — `code_units` 1222 -> 1190 (`main_rel` 520 -> 502, `movie_module` 177 -> 163), `pool_remapped_units` 573 -> 568, `noprologue` 857 -> 809, `addr_to_int` 280 -> 264:

- `rel/main_rel/bg_cas_b.c`: 2 -> 1 unit (full 1-unit TU collapse after dropping unused `bg_cas.h` include and reconciling `fn_800734A8`/`fn_80073A58`/`fn_800745A4` externs)
- `rel/main_rel/sound.c`: 36 -> 26 units (`tutruth` `noprologue` 53 -> 23 + two 4->1 merges and four 2->1 merges)
- `rel/main_rel/camera.c`: 18 -> 12 units (`tutruth` `noprologue` 38 -> 17 + 6->1 and 2->1 merges)
- `rel/main_rel/background.c`: 15 -> 14 units (`tutruth` `noprologue` 26 -> 19 + 2->1 merge)
- `rel/movie_module/mwsfdsvr.c`: 7 -> 3 units (`tutruth` + reconciled `fn_12_3AB00`/`fn_8004E580`/`fn_12_34CC8`/`fn_12_38DBC` + 5->1 merge)
- `rel/movie_module/sfd_mpv.c`: 13 -> 9 units (`tutruth` + 4->1 and 2->1 merges)
- `rel/movie_module/mpv_dec.c`: 5 -> 3 units (`tutruth` + 3->1 merge)
- `rel/movie_module/sfd_tim.c`: 13 -> 11 units (`tutruth` + 3->1 merge)
- `rel/movie_module/mwsfdsl.c`: 6 -> 5 units (`tutruth` + reconciled `MWSFSVM_Error`/`fn_80056730`/`fn_12_3A36C` + 2->1 merge)
- `rel/movie_module/mwsfdcre.c`: 6 -> 5 units (`tutruth` + 2->1 merge)
- Additional `tutruth` `noprologue` retirements in `screen_effect.c`, `screen_effect_b.c`, `phys.c`, `mpv_hdec.c`, `sfd_adxt.c`.
- R5 `addr_to_int` cleanup (-16): eliminated all 14 `addr_to_int` casts in `rel/main_rel/live_camera.c` (14 -> 0) and 2 in `rel/option/_prolog.c` (`fn_1_B9DE8`/`fn_1_C0510`).

### `tutruth`/`relmerge` fixes + 34-unit collapse in `bg_cas_c`, `bg_cas_d`, `sel_static_disp_c` (2026-11-28)

Two tooling fixes unlocked 34 more REL code-unit collapses (`code_units` 1190 -> 1156, `main_rel` 502 -> 468, `pool_remapped_units` 568 -> 564, `noprologue` 809 -> 768), verified across `GFZP01`, `GFZJ01`, `GFZE01` (`16 files OK`), and `fzgx lint` (0 findings):

- `tools/fzgx/tutruth.py`: `prologue_storage()` now converts non-`extern` prologue data definitions owned by another split unit (e.g., `lbl_1_bss_84428`, `lbl_1_data_3EED0`, `lbl_1_data_3EF30` owned by `bg_cas/fn_1_FA6C0.c`) into `extern` declarations instead of leaving them in the shared prologue.
- `tools/consolidate/relmerge.py`: `regional()` now skips fragments whose symbols are already retained in `*_regional.c`, enabling multi-pass merges without duplicate-definition errors.
- `rel/main_rel/bg_cas_c.c`: 23 -> 6 units (`tutruth` `noprologue` 23 -> 3 + 4->1, 7->1, 9->1 merges)
- `rel/main_rel/bg_cas_d.c`: 16 -> 3 units (`tutruth` `noprologue` 32 -> 0 + 8 pair merges + middle 6->1 merge)
- `rel/main_rel/sel_static_disp_c.c`: 46 -> 42 units (`tutruth` `noprologue` 75 -> 59 + four 2->1 merges)

### Breaking below 1,150 code units: 9 more REL collapses + 14 R5 `addr_to_int` removals (2026-11-28)

Verified across `GFZP01`, `GFZJ01`, `GFZE01` (`16 files OK`), and `fzgx lint` (0 findings) — `code_units` 1156 -> 1147 (`main_rel` 468 -> 459), `pool_remapped_units` 564 -> 561, `addr_to_int` 264 -> 250:

- `rel/main_rel/archive.c`: 29 -> 23 units (two 3->1 merges + two 2->1 merges)
- `rel/main_rel/live_camera.c`: 19 -> 17 units (two 2->1 merges)
- `rel/main_rel/bg_win.c`: 16 -> 15 units (2->1 merge)
- R5 `addr_to_int` cleanup (-14): converted all 7 field-address getters in `rel/main_rel/car.c` from `u32` to `void *` (7 -> 0), replaced 4 `.fzgxpool` primer `(u32)&` touches in `rel/customize/emb_memcard.c`, and typed `lbl_8006D5A4`'s 2nd parameter as `void *` in `rel/main_rel/coli_b.c` (-3).

### Breaking below 200 `addr_to_int` casts (-51) + 3 second-pass REL collapses (2026-11-28)

Verified across `GFZP01`, `GFZJ01`, `GFZE01` (`16 files OK`), and `fzgx lint` (0 findings) — `code_units` 1147 -> 1144 (`main_rel` 459 -> 456), `pool_remapped_units` 561 -> 560, `addr_to_int` 250 -> 199:

- Second-pass greedy merges: `rel/main_rel/sel_static_disp_c.c` 42 -> 40 (-2), `rel/main_rel/sound.c` 26 -> 25 (-1).
- R5 `addr_to_int` cleanup (-51): removed 26 redundant `(u32)&fn_*` casts across 7 REL files (and fixed 4 misdeclared `extern s32 fn_*;` function symbols in `option/_prolog.c` and `title/operation.c` to `extern void fn_*(void);`), plus 25 deref-load `v = (u32)&sym; v = *(u32 *)v;` collapses across `customize/_prolog.c` (-10), `memcard.c` (-10), `profile.c` (-4), and `sel_static_disp_c.c` (-1).

### `tutruth` nested-struct-member fix + `movie_module` collapses (2026-11-28)

Fixed a bug in `tools/fzgx/tutruth.py` where `\}\s*(\w+)\s*;` matched nested struct/union field names (e.g., `fields` / `view_video_frames` inside `SfdHandle_u0`) as top-level typedefs and renamed member accesses to `fn_..._fields`. Verified across `GFZP01`, `GFZJ01`, `GFZE01` (`16 files OK`), and `fzgx lint` (0 findings) — `code_units` 1144 -> 1142 (`movie_module` 163 -> 161), `noprologue` 818 -> 808, `pragma_setters` 612 -> 611:

- `rel/movie_module/sfd_buf.c`: 3 -> 2 units (`noprologue` 3 -> 0)
- `rel/movie_module/sfd_ply.c`: 6 -> 5 units (`noprologue` 4 -> 2)
- `rel/movie_module/mpv_hdec.c`: `noprologue` 9 -> 4
- `rel/main_rel/sound.c`: pruned 1 redundant `#pragma opt_propagation` setter via `pragma_prune.py`

## DOL data ownership, 2026-11-29

`tools/consolidate/tu_define.py UNIT SECTION LO HI [--apply]` is the source half of `tu_own_data.py`: it turns a TU's `extern` data
into definitions (type from the TU, extent from `symbols.txt`, initializer from the import unit), tries declaration order,
`static`/`const` and `-sdata 0`, and keeps the edit only if code, relocation targets, layout and bytes are unchanged. Measured:

- `mathutil.c` was three retail files. Its `.sdata2` pools start at 0x801A73B8, 0x801A73D0 and 0x801A73F0 and repeat FLT_EPSILON, 0.0f
  and 1.0f. With native literals per file no unit needs a pool map, and `lbl_801A73B4` was one 4-byte float.
- MWCC prints `x / 2.0f` as `fmuls x, 0.5f` (variable first); `x * 0.5f` puts the literal first.
- A matched body can name its own literal: `strtold.c` has a `double` zero and a `long double` zero, so the type of a compared value
  decides which literal it loads.
- An oversized import hides the next object's alignment: `DriveInfo` is 32-byte aligned (`ATTRIBUTE_ALIGN(32)` in the SDK).
- dtk's link-order check is ownership evidence: giving `lbl_801A66A0` to `render_util.c` is a cycle, because it lies before
  `game_main.c`'s `.sbss`.
- A private string copy left in `.data` after a `.rodata` transfer means the TU is compiled `-str readonly` (`rna_res.c`).

### Adopting private pools (2026-11-29)

A one-unit TU emits its own literal pool, strings and layout-ordered `.bss`; the pool map then threw those copies away and
bound the code to import units. `tools/consolidate/adopt_pool.py [--apply]` keeps the copies when every binding of a section
agrees on one retail base and bytes, relocation targets and outside names check out, cutting import units at object
boundaries (28 ranges; pool-mapped units 530 -> 506). Run it repeatedly: a cut unit must be rebuilt first.

- `BASES` in its report means the literal order differs from retail (a hidden TU boundary or a helper, as in `mathutil.c`);
  `SELF` means the body still names its own datum as `extern`; `EXTREF` means another unit names it.
- `poolfix.py` requires an empty `.rodata` only when a binding points into it, and `rel_strip_check.py` ignores `.fzgxpool`.
- `tools/consolidate/sync_symbols.py UNIT:SECTION...` makes `symbols.txt` describe the objects the TU really defines and
  renames `OWNER__fzgx_offset_HEX` objects to their address names. objdiff matched data 5,003,581 -> 5,065,849 bytes.

## The AV display block is six files, 2026-11-30

The draft map called 0x80071C04..0x80079654 one `avdisp.c`; the tree had it as six C units, five standalone `.s` units and 22 data
imports, and every internal cut was at the wrong place. Retail data settles the boundaries:

| File | `.text` | Evidence |
| --- | --- | --- |
| `avsupport.c` | 80071C04..80071D30 | `.bss` `DVDFileInfo` ends at 8019E24C; the next object starts at 8019E250 |
| `gxutil.c` | 80071D30..80072778 | pool 801A7448..7464; `fn_800725DC`..`fn_800726C0` use its `.bss` |
| `gxcache.c` | 80072778..800749B0 | pool 801A7468..7480 repeats 0.0f; the 0xCA0-byte cache at `lbl_801A6D38` |
| `avmaterial.c` | 800749B0..800777D4 | pool 801A7480..74A4 repeats 0.0f and the unsigned conversion constant; `.bss` addressed off 8019F040 |
| `avdisp.c` | 800777D4..800791A4 | pool 801A74A8 repeats 1.0f, 0.0f; its `.data` holds `"avdisp.c"` |
| `avcopy.c` | 800791A4..80079654 | `.sbss` restarts 8-aligned at 801A6DB0 (801A6DAC is a gap, not a variable) |

Only `avdisp.c` is a retail name. Compiler GC/2.5 (`fn_800736C0` and `fn_800744F8` rule out earlier versions) with `-inline on,noauto`
(`-inline auto` inlines `fn_800747D0` into itself).

Closed: 11 code units -> 6, each one whole file; 20 data-import units removed and 2 trimmed; pool maps of `avdisp_mtx`, `avdisp_mat` and
`avdisp_state` replaced by one (`avmaterial.c`); the 15-object `.bss` primer cut to 6 and marked; optimizer devices gone from
`fn_80073E8C`, `fn_80075908`, `fn_80076790` and `fn_80078360` (two). The state cache, materials, models and archives are typed in
`include/dol/gx_state_cache.h` and `include/dol/av_material.h`; strings are literals, and the `lbl_8015AD38` address arithmetic is gone.
The five paired-single/DMA routines are CodeWarrior `asm` functions in their files, bytes unchanged. `gxcache`, `avmaterial`, `avdisp`,
`avcopy` and `avsupport` now build from source in all three regions (PAL polls `PPCMfwpar() & 1` around FIFO work and asserts on line 2424),
`gxutil` in USA and Japan.

Laws measured here:

- A conditional assigned to an **enum** local keeps the branch and a register copy (`li r4,0; beq; li r4,6; mr r29,r4`); the same expression
  in an `s32` becomes branchless. Two compared values that are both enums also order their temporaries differently
  (`fn_80075908`): with `int` fields only `opt_common_subs off` matched.
- A callback declared to return `s32` whose result is returned through a `u8` inline gives `clrlwi r0,r3,24 ... clrlwi. r0,r0,24`.
- `a[(s32)(i - 1)]` with unsigned `i` keeps `addi r0,i,-1; slwi; stwx`; `a[i - 1]` folds to `stw -4(...)`.
- A trailing word in a dtk `.sbss` symbol may be alignment between files. Defining it links in USA only because the symbol is
  `force_active`; PAL strips it and every later address moves. That mismatch found the `avcopy.c` boundary.

Open:

- `avmaterial.c` still binds its literals to imports. Retail's pool starts 0.0f, 255.0f, 1.0f and `.bss` starts with `lbl_8019F040`, but no
  surviving function uses them in that order, and `lbl_801A6D54`, `lbl_801A6D50`, `lbl_801A6D4C`, `lbl_801A6D48` are read and never set: the
  linker removed setters. Their source is not recoverable from GX, so the order stays a marked primer rather than an invented function.
- `fn_80074D88` and `fn_80075240` store three floats through an unfolded base. Several hundred C spellings, compilers 1.2.5n to 2.7 and the
  optimizer pragmas do not give retail's float registers; an inline-assembly `stfs x,0(p); stfs y,4(p); stfs z,8(p)` helper gives
  `fn_80074D88` and leaves only the image-base carrier in `fn_80075240` (relocation-masked comparison, not linked). An allocation match is not proof of original assembly
  (`docs/ASM_POLICY.md`), so the existing devices stay; a second independent site of the same helper would be evidence.
- The start of `avsupport.c`, the place of `fn_80077654`/`fn_80077714`, and the owner of `.sbss` 801A6D30 have no data evidence.
  `gxutil.c` keeps its four older devices, and PAL keeps retail code there (it polls the pipe inside the fog and matrix routines).

## Game entry, boot picture, disc messages and avfile, 2026-11-30

The same two signals (a pool that repeats a value, a section that restarts 8-aligned) move three more DOL boundaries:

- `game_main.c` ends at 80005A08: its pool 801A6E40..6E58 is followed by one that repeats 480.0f and 0.0f, `.sdata` leaves a gap at 801A63CC,
  and PAL inserts functions there. `fn_80005A08`..`fn_80005E0C` draw the boot picture (`boot_picture.c`, a placeholder name).
- `game_main_disc.c` ends at 80006AFC: `fn_80006AFC` and `fn_80006B30` use `avfile.c`'s buffer, `"/"` literal and read callback.
- `avload.c` takes `fn_80070E1C`, which shares the string at 8015AB70 with three `avload.c` functions (its start moved again, below).

Closed: 40 data-import units removed (all of `.sdata` 801A63C0..6418, `.sbss` 801A66A0..6710 and `.sbss2` 801A7900..7928 is owned), the
pool maps of `game_main`, `game_main_disc`, `heap` and `fn_80070E1C` retired, `fp_contract` pragma device of `fn_8000659C` replaced by the
file's `-fp_contract off`, disc messages written as string tables, and the hard-coded FIFO address in both files replaced by
`GX_WRITE_F32`. `mmu.c`, `render_clear.c`, `heap.c`, `render_util.c` and `avsystem.c` take their strings and colours. Source coverage:
`boot_picture` in three regions (was USA), `game_main` in USA and Japan; PAL's `game_main` and the non-USA disc messages stay retail.

- A constant stored through a `volatile` FIFO is reloaded every time. A plain-pointer store hides that and forces named `extern` constants;
  the `volatile` port with ordinary literals reproduces retail.
- A struct literal passed by value (`f((GXColor){0, 0, 0, 0})`, or a block-scope local) is one load from `.sbss2`; a function-scope local is
  copied to the stack first.
- A regional auto object inherits its alignment from the symbol: Japan's picture after `fz.sample.rel` needs `align:32` in `symbols.txt`.

Open: `avload.c` still maps four literals (retail creates 10.0f after the unsigned conversion constant). The `OSDumpHeap` strings in
`heap.c` and `FileReadAsync Buffer Over.` in `avfile.c` belong to functions the linker removed and are named objects. The `GXDraw` and
`GXTransform` pools start with a constant no surviving function uses first (consistent with removed SDK functions), so they stay mapped;
`GXTexture` and `perfdraw` change code under native literals and were not pursued.

## Frame loop, avsystem, avload and single-owner `.sbss` words, 2026-11-30

`avsystem.c` was cut in the wrong place in both the tree and this document. Which function uses which word settles it:

| File | `.text` | Evidence |
| --- | --- | --- |
| `avframe.c` (placeholder) | 8006FCB4..80070158 | only these use `.sbss` 801A6CB0..6CDC and `.data` 8015A860..AA72 |
| `avsystem.c` | 80070158..80070D60 | `fn_800702E4`, `fn_80070620` and `fn_80070AC0` share one `"avsystem.c"` literal; `.data` 8015AA78, `.sbss` 801A6CE0, `.bss` 8019E140 |
| `avload.c` | 80070D60..80071C04 | `fn_80070D60`..`fn_80070E00` set the callbacks at `.sbss` 801A6D08..6D28 that the loaders call |

A literal shared by two units is proof that they are one file. An `...data.0`-looking base address is not proof of a boundary: MWCC also bases
several string literals of one function on the first of them.

Other ownership: `arq.c` takes `fn_800206FC`/`fn_8002071C` (chunk size at 801A6A20; the rest of that unit is now `dol/ax/AX.c`); `dsp_task.c` owns
the task list 801A6BA8..6BC0 that `dsp.c` defined, and `dsp.c` its init flag; `SISamplingRate`, `SISteering`, `fn_800137C4`, EXIBios, `EXIUart`,
`SIBios`, `dvdfs`, `Pad`, `OSArena`, `OSFont` and TRK `exi2` own their `.sbss`; `arc`, `perf`, `msg`, `lsc`, `lsc_crs`, `adx_mgc` and `targimpl`
spell their strings and constant tables. MWCC 1.2.5 to 2.5 lay `.sbss` out in reverse declaration order, so declaring a file's whole section once
in descending address order is enough.

Open: `gcci.c` must not define `lbl_80188870` (the code changes), `adx_dcd.c` must not use literals for its filter constants, and the `.bss` of
`ahx_decode`, `ahx_synthobj`, `ahx_player`, `adx_fs` and `ADXT_InsertHdrSfa` is in first-access order of code that is not there. The second
`.sdata` word of TRK `exi2` and the `Pad` version strings were not pursued. `tu_own_data.py` now refuses a range whose last symbol the unit
does not define.

## Sofdec has one compiler profile; nine TUs own their data, 2026-12-01

The CRI version strings of movie_module's DCT, MPV, SFD and MWSFD libraries carry `Append: MW2407 GC05Sep2002Patch3`. MWCC's
`__MWERKS__` is 0x2407 for GC/1.3.2 to 2.7 and not for 1.2.5 (0x2301) or 1.3 (0x2406), so every Sofdec unit held on GC/1.2.5 or GC/1.3 had the
wrong profile. Measured over the 784 functions compiled from the current sources: GC/1.3.2 with `-use_lmw_stmw on` reproduces 779. The
per-function settings (`-use_lmw_stmw` off, `-sdata 8`, `-O4,s`, GC/1.2.5, GC/1.3, GC/2.7) were artefacts of untyped source. 86 units took the
single profile with identical objects in all three regions; `fn_12_21C00`, `fn_12_2E7C8`, the REL's own `_prolog.c` and `dct_fsri.c` (GC/2.7) stay.

| File | `.text` | Was | Owns now |
| --- | --- | --- | --- |
| `sfx_lib.c` | 307C..34A8 | 2 units, primer, map | `.rodata` 448..4E8, `.bss` 8..4C0 |
| `sfx_alp.c` | 34A8..3630 | parts of 2 crossing units | `.bss` 4C0..568 |
| `sfx_zmv.c` | 3630..4980 | parts of 2 units, primer, map | `.rodata` 4E8..590, `.bss` 568..798 |
| `dct_ver.c` | 4E14..4E28 | 1 unit, BSS only | `.rodata` 5B8..610, `.bss` BA0..BA8 |
| `dct_fsri.c` | 4E28..57F0 | 2 units and a `.s` unit, 2 maps | `.rodata` 610..668, `.data` 0..30, `.bss` BA8..4DB0 |
| `sfd_hds.c` | 23F00..24950 | 2 units (GC/1.2.5 and 1.3.2) | `.bss` 7A50..7C58 |
| `sfd_lib.c` | 24950..24D78 | 2 units, primer, map | `.rodata` B00..B58, `.bss` 7C58..7E88 |
| `sfh_main.c` | 30BF8..332DC | 2 units and part of a crossing unit, primer, map | `.rodata` 10A8..1100, `.data` D10..D38, `.bss` 1B758..1B770 |
| `mpv_cmc.c` | 8AEC..8BD8 | 2 units (GC/1.2.5 and 1.3.2) | no data |

`mpv_dec.c`, `mwsfdsvr.c` and `mpv_lib.c`'s C half then merged unchanged except for `mpv_lib.c`'s two cache loops, which are plain 256- and
91-iteration loops that MWCC unrolls. Three partial runs merged in `mwsfdsl.c`, `sfd_tim.c` and `sfx_cnv.c`. Closed: code units 1139 -> 1123,
one-unit REL TU files 95 -> 107 (of 158 -> 161), pool-mapped units 494 -> 486, primer files 86 -> 82, data units 605 -> 599, standalone assembly
units 14 -> 13 (`fn_12_52E8` is an `asm` function of `dct_fsri.c`, bytes unchanged), and the `opt_dead_assignments` device of `fn_12_3570`, the
`PPC_CNTLZW` in `sfh_main.c` and 15 redundant `use_lmw_stmw` pragmas are gone. The nine files share `sofdec/sfx.h`, `sfh.h` and `sfd_header.h`.
Matched data is unchanged (5,065,905 bytes) and source coverage per region is unchanged (2,796 PAL, 3,247 Japan, 7,351 USA functions).
Shapes and field names come from the CC0 MK Deception Sofdec sources; layouts, calls and bytes are GX's.

Laws measured here:

- **`= 0` decides `.bss` order.** MWCC emits a scalar initialized to zero at its definition, in definition order, ahead of the tentative
  definitions, which follow in first-access order. `s32 a = 0; s32 b = 0; Work w; const char *v;` gives retail's `a, b, w, v` with no primer.
  An aggregate with `= {0}` goes to `.data` instead.
- **A removed static function leaves its order behind.** MWCC inlines a small or once-called `static` function and still emits it; mwld strips it
  (`-strip_partial`), but its literals and `.bss` objects keep the place its position gave them. `sfxz_MakeZ32Tbl` before its caller puts the doubles
  ahead of the caller's strings; `dctFsriInitTbl` before `DCT_FsriInitSparseTbl` puts `BB0` ahead of `DB0`. `config/GFZE01/movie_module/strip_allow.txt`
  names the four. Earlier notes ("first-access order of code that is not there") describe the same thing.
- **`const` on a pointer parameter moves loads past stores.** `fn_12_365C` looked GC/1.3.2-only; without `const` every version matches.
  `DCT_FsriInitScanTbl` keeps `const` and needs GC/2.5 or later, so the Sofdec compiler may be 2.5 to 2.7 throughout; no other function decides it.
- Typed members replace compiler overrides: `&header->video` in `fn_12_23F00`, `output->blocks` in `fn_12_8B0C` and a single `result` in `fn_12_2ED74`
  were the three functions that only matched GC/1.2.5 or (lmw off) single-function settings.
- `return object;` in an early exit (`fn_12_3570`) keeps the store scheduling that needed `opt_dead_assignments off`.

Failed or open:

- (Superseded for MWPLY and the SFD core by the next two sections: the files were tested in `.text` order.) `-inline deferred` was tested for Sofdec because `Init` is the last function and first in `.bss`; it puts the version pointer before the work
  area (`sfx_lib`) and fails. Forward order with `-inline auto` matches. `sfd_hds.c` and `mwsfdsvr.c` still need `-inline on,noauto`: retail calls
  `fn_12_24570` and `fn_12_24670`, which `auto` inlines. Since 2026-12-23 one is: see docs/CRI_COMPILER.md, "Build settings".
- `DCT_FsriInitSparseTbl` keeps `opt_loop_invariants off`, now marked as a device: nine spellings, four inline modes and eight compilers fail.
- `dct_ac.c`: a static `dctac_Cos` and a removed `DCT_AcFdctDouble` give retail's literal and `.bss` order exactly, but MWCC then pools the doubles
  off one base (it does so from three distinct doubles; retail loads four separately). Same shape in `fn_12_2FE60`. Not changed.
- `sfd_buf.c` is one word short as one unit (`fn_12_21C00`, `li r29,0` against `mr r29,r31`); 19 spellings. `sfd_tst.c` stays two units.
- The other multi-unit Sofdec files now fail only on duplicate struct tags and prototypes, not on flags.
- The extent of `lbl_12_bss_7A50` (0x204 to 0x208 bytes; 32 handles use 0x200) and the names of `stride_250`/`stride_252` are not recovered.

## CRI MWPLY uses deferred inlining; all 14 files own their data, 2026-12-01

movie_module 3379C..3B65C is CRI's player library (MWPLY, "MWSFD/GC Ver.2.73"). Retail evidence for `-inline auto,deferred`:

- CRI numbered its messages in source order (E1122601 StartFname, 602 Stop, 603 GetTime, 604 Pause, 605 SetOutVol, ...). The functions and the
  strings are in descending order in every file: deferred inlining compiles the last function of a file first.
- `fn_12_39CF8` contains `mwPlyGetSfdHn` (`fn_12_3A7D8`), which is after it in `.text`; `fn_12_39A68` contains four such functions.
- Messages of public calls that retail does not have (`mwPlyAttachM2v`, `mwPlySetFloatSpeed`, `mwPlyFxGetOutZscale`, ...) are in `.rodata` exactly
  where the compile order puts their definitions, so the retail link removed global functions of the library that nothing called.

Each file was written whole, in the opposite order, with one `MwsPlayer` (0x228 bytes) and one `MwsLibraryWork` in `sofdec/mwply.h`. The first compile
gave retail's `.rodata`, `.data` and `.bss` of every file that has them, byte for byte.

| File | `.text` | Was | Owns |
| --- | --- | --- | --- |
| `mwsfdfrm.c` | 3379C..3412C | 1 unit, map | `.rodata` 1118..12E0 |
| `mwsfdrna.c`, `mwsfdrsc.c`, `mwstm.c`, `mwsfdsee.c` | 3412C..341E4, 34E90..35018 | 4 units | no data |
| `mwsfdsl.c` | 341E4..34B64 | 4 units, 3 maps, primer | `.rodata` 12E0..15D0, `.bss` 1B780..1B8A0 |
| `mwsfdsvm.c` | 34B64..34E90 | 1 unit, aligned BSS views | `.bss` 1B8A0..1B9B0 |
| `mwsfdsfx.c` | 35018..35E34 | 4 units and part of another, map, primer | `.rodata` 15D0..1D88 |
| `mwsfdcre.c` | 35E34..388C4 | 5 units, 2 maps, 2 primers | `.rodata` 1D88..2270, `.data` D38..E90, `.bss` 1B9B0..1B9D8 |
| `mwsfdlib.c` | 388C4..38DC8 | 3 units, map, primer | `.rodata` 2270..2480, `.bss` 1B9D8..1CC58 |
| `mwsfdply.c` | 38DC8..39A68 | 1 unit and part of another, map | `.rodata` 2480..2718 |
| `mwsfdset.c` | 39A68..3A888 | 3 units and part of another, 2 maps | `.rodata` 2718..2D28 |
| `mwsfdsvr.c` | 3A888..3B15C | 1 unit | `.rodata` 2D28..2E10, `.bss` 1CC58..1CC64 |
| `mwsfdsst.c` | 3B15C..3B65C | 1 unit and part of another | `.data` E90..E98 |

Boundaries resolved: `fn_12_35018` and `fn_12_3503C` are `mwsfdsfx.c`, not `mwsfdsee.c` (donor order, before `MWSFSFX_SetPicUsrDat`); `fn_12_39678..39A18`
are `mwsfdply.c` and `fn_12_39A68` is `mwPlyGetPlyInf` of `mwsfdset.c` (the old unit crossed the boundary); `MWSST_StartSj` is `mwsfdsst.c` (same
manager object), and the rest of its old unit is `cftyp422_ppc.c`. The CFT tables at `.bss` 1CC80 are 32-byte aligned: `mwsfdsvr.c` ends at 1CC64.

Closed: code units 1123 -> 1108 (movie_module 145 -> 130), pool-mapped units 486 -> 476, primer files 82 -> 78, data units 599 -> 593. The
optimizer pragmas of `fn_12_3A598`, `fn_12_33C78`, `fn_12_36208`, `fn_12_3A9A0`, `fn_12_3AB00` and `fn_12_3ACD0` are gone, with the volatile view of
`fn_12_3AE84`, the one-field carriers of `fn_12_33A44` and `fn_12_36208`, and the `PPC_CNTLZW` of `mwsfdsl.c`, `mwsfdsfx.c` and `mwstm.c`. Matched data is
unchanged (5,065,905 bytes), and so is source coverage (2,796 PAL, 3,247 Japan, 7,351 USA functions).

Build rule: `strip_allow.txt` may name a global function. Such a name is not a root of the dead-stripping link (`tools/rel_forceactive.py`), and
`tools/rel_strip_check.py` now compares global symbols too, so a removal that is not listed still stops the build. The check found a guessed
`.bss` object (`mwsfd_svr_bdr_cnt`, from the later CRI version) on its first run; it is not in the source.

Devices that remain, all marked: `dont_inline` on `fn_12_39678`, `mwsftag_GetAinfFromSj` and `fn_12_38340` (retail calls them once each and `-inline auto`
expands them), `opt_propagation off` on `fn_12_35B08` and `fn_12_38704`, `opt_dead_assignments off` on `fn_12_3763C`. Except for the three `dont_inline`
they were there before, unmarked.

Uncertain:

- Seventeen library functions are in the source only because their messages are in `.rodata`. Their names and messages are retail's; their bodies
  are the smallest that give the literals, and the conversion calls that the six `CnvFrm`/`MakeTbl` calls made are not recovered. The comment
  "Not in the retail code" marks them (and `MWSFCRE_DestroySfd`, whose body is known from its inlined copy in `mwSfdDestroy`). The four `E21105x` messages name one function twice; the second name is a guess (`HighHalf`).
- Retail calls `fn_12_3A9A0`, `fn_12_3AA58` and `fn_12_3AB00` where `-inline auto` expands them, and no spelling, level or compiler from 1.3.2 to 2.7 changes it.
  `mwsfdsvr.c` is therefore `-inline on,noauto,deferred` with `inline` helpers, the other files are `-inline auto,deferred`.
- `fn_12_3B65C` is placed in `cftyp422_ppc.c` by elimination. The names of the static helpers are not retail's.
- The compiler stays GC/1.3.2. GC/2.0 gives the same functions for all 14 files; 2.0p1 does not (`fn_12_38DC8`), nor do 1.3 (five files) and 1.2.5. 2.5
  to 2.7 differ only in `fn_12_3763C`, with its device (9 words); without devices the same three functions differ from retail in all of them.

## The SFD core uses deferred inlining too; 11 files build whole, 2026-12-01

CRI numbers its error codes (`0xFF000xxx`) in source order. In the SFD core (movie_module 2166C..2FD9C) they fall as addresses rise, as the MWPLY
messages do: `sfd_aoap` 1A4 to 1A1, `sfd_pl2` 146 to 141, `sfd_ply` 139 to 131, `sfd_set` 11C to 111. Each file was written whole in the opposite order of
`.text` with `-inline auto,deferred`, on one typed player handle (`sofdec/sfd_handle.h`, `SfdHandle`, 0x29D8 bytes; its offsets come from retail).
The earlier test of deferred inlining failed because it kept the source in `.text` order.

| File | `.text` | Was | Owns |
| --- | --- | --- | --- |
| `sfd_aoap.c` | 2166C..21C00 | 1 unit | `.rodata` A80..AB8 |
| `sfd_mem.c` | 24D78..24E94 | 1 unit | `.rodata` B58..B90 |
| `sfd_pl2.c` | 2ACA8..2B188 | 1 unit and part of another | no data |
| `sfd_ply.c` | 2B188..2CDD0 | 5 units and part of another | `.rodata` C78..E10, `.data` CF0..D0C |
| `sfd_pts.c` | 2CDD0..2D008 | part of 1 unit | no data |
| `sfd_see.c` | 2D008..2D470 | 1 unit (with a function of `sfd_set.c`) | no data |
| `sfd_set.c` | 2D470..2DAB4 | 1 unit | no data |
| `sfd_tim.c` | 2DAB4..2F1B4 | 9 units, map | `.rodata` E10..E90, `.bss` 1B730..1B740 |
| `sfd_trn.c` | 2F1B4..2F8A0 | 1 unit | no data |
| `sfd_uo.c`, `sfd_vom.c` | 2F8A0..2FD9C | 2 units | `.rodata` E90..F00 |

Boundaries resolved: `fn_12_2B138` is `SFD_GetPaStat` of `sfd_pl2.c` (code 141, after 142 and 143); `fn_12_2CD8C` is `SFPLY_Init` of `sfd_ply.c` (it checks
the last word, 0x5A5A5A5A, of that file's condition table); `fn_12_2D470` has code 11C, of the `sfd_set.c` group (`sfd_see.c` uses 15x).

`.bss` 1B730..1B740 is four words of `sfd_tim.c` that were two data imports. The four timer fields that the retail code reads again after a call
(`frame_clock`, `previous_external_sample`, `current_clock_sample`, `clock_sample_scale`) are `volatile` members, which closed `fn_12_2E490` and `fn_12_2EAC4`
without `opt_propagation off`. `sfd_see.c` loses both volatile views: the header byte rate needed no view once the layout was `SfdHeaderState`, and the last
fallback takes the work from the handle again.

Closed: code units 1108 -> 1095 (movie_module 130 -> 117), pool-mapped 476 -> 475, `opt_* off` pragmas 553 -> 548, marked devices 538 -> 537 (with the
unmarked carriers and pragmas of `sfd_ply.c`, `sfd_tim.c`, `sfd_trn.c` and `sfd_uo.c`). No block of the 11 files has a private view of the handle any more. Data units stay
593 (three imports gone, three left by splitting two of them). Matched data (5,065,905 bytes) and source coverage (2,796 PAL, 3,247 Japan, 7,351 USA functions) are unchanged.

Devices that remain, all marked:

- `sfd_tim.c`: `opt_common_subs off`, a carrier and the written-out `fn_12_2E714` in `fn_12_2DBD4` (44 register words without them), and `dont_inline` on
  `fn_12_2DEB0` (retail calls it, `-inline auto` expands it).
- `sfd_pts.c`: three one-field carriers in `fn_12_2CDD0` (17 to 24 words each). `fn_12_2CF20` needs none.

Uncertain: the meaning of handle fields that keep an offset as name; the size of `SfdSeeWork` past what `sfd_see.c` reads; `sftim_ToFloat`, which gives the
conversion constant its place before 10000.0f, is inferred from that place only. The names of the static helpers are not retail's. `sfd_adxt`, `sfd_mpv`, `sfd_mps` and
`sfd_buf` still have their old units; `sfd_mpv`'s codes fall too (F1B to F01), so the same method is the next thing to try there.

## sfd_buf, sfd_con and sfd_mps build whole, 2026-12-01

Three more SFD core files are whole `-inline auto,deferred` units in the opposite order of `.text`, on the same `SfdHandle`. 64 functions.

| File | `.text` | Was | Owns now |
| --- | --- | --- | --- |
| `sfd_buf.c` | 21C00..22FBC | 2 units (one on `-opt speed,level=2,peephole,schedule`) | no data |
| `sfd_con.c` | 22FBC..23F00 | 1 unit | `.rodata` AB8..B00, `.bss` 69B0..7A50 (the old unit had the `.bss` as three aligned arrays in an explicit section) |
| `sfd_mps.c` | 24E94..267C0 | 4 units (13 `noprologue` blocks) | `.rodata` B90..BD8, `.bss` 7E88..96A0 |

Evidence for the mode: `sfd_mps`'s codes fall as addresses rise (D0D, D0B, D0A, D08/D09, D06, D03/D05, D01, with D0E and D0C added later out of order),
`Init` is the last function of `sfd_buf` and `sfd_mps` as in the other files, and the first whole-file compile gave retail's `.rodata` (transport
table, then packet table) and `.bss` (`copy_sj_error`, then the MPS work). `sfd_buf`'s own codes (401, 40B, 408, 409, 40A) do not fall and decide nothing; the file
compiles exactly under the mode, and the old `fn_12_21C00` word (`li r29,0` against `mr r29,r31`), open since the 1.852 profile was fixed, is closed by it.

`fn_12_2396C` (two optimizer pragmas and two one-field carriers before) is plain C. Retired with them: the per-unit `-opt` override, the `opt_dead_assignments off` of
`fn_12_25DA8` and `fn_12_26734`, `inline_max_size`/`inline_max_total_size`, the carrier of `fn_12_250F0`, and an unmarked `opt_propagation off` that had no `reset` and ran from
`fn_12_26664` to the end of its unit. The MPS decoder's structures are in `sofdec/mps.h`; `SfdHeaderInf` (0x40 bytes: retail clears 0x40) is one type in
`sofdec/sfd_header_inf.h`, used by `sfd_con.c` and by `mwPlyGetHdrInf` in `mwsfdcre.c`, whose private copy was 0x48 bytes and had pointers as `u32`.
`SfdSeeWork.system` is the seek record of `sfd_mps.c`, and the handle has `video_frames[16]` and `mps_work[0x80]`.

Closed: code units 1095 -> 1091 (movie_module 117 -> 113), `noprologue` blocks 754 -> 741, data units 593 -> 591, pragma setters 581 -> 577. Matched data
(5,065,905 bytes) and source coverage (2,796 PAL, 3,247 Japan, 7,351 USA functions) are unchanged. Marked devices go up, 534 -> 538: the four below were there before
without a mark or under another device.

Devices that remain in `sfd_mps.c`, all marked:

- `fn_12_266A8` (Init): `opt_propagation off`. Retail keeps `li r0,360; cmpwi r0,512`. 42 spellings (seven forms of the endless loop, six of the test) all fold it.
- `fn_12_26534`: `dont_inline` (retail calls it, `-inline auto` expands it in `fn_12_26664`, also when it is written out in full), and a copy of the handle in its loop helper.
- `fn_12_26218`: the size is an unsigned parameter with a signed copy (2 words), and the zero test and the search use `goto`, as in the old body.

Uncertain:

- `sfd_con.c` may be two files. 22FBC..232DC is exactly the donor's `sfd_con.c`; 232DC..23F00 is `SFD_GetHdrInf` (`fn_12_23E0C`) and its callees, which the donor does not
  link. The two halves share no data and do not call each other, and they compile to retail's bytes as one file or as two, so nothing in the code decides it. They are not part of
  `sfd_hds.c`: `fn_12_2396C` calls `fn_12_24760`, a one-line wrapper that `auto` would expand. The old map (one file) is kept.
- `sfd_hds.c` stays `-inline on,noauto` in `.text` order. In deferred order `auto` expands `fn_12_24570` and `fn_12_24670`, which retail calls; 9 of its 12 functions match. It is the same
  open question as `fn_12_2DEB0`, `fn_12_26534` and the three of MWPLY.
- The names of the static helpers are not retail's. `sfmps_work` storage is taken as 0x200 bytes from the size test. The meaning of `SfdBufferTransfer.total` and of the last 0x1C bytes of the
  MPS work is not recovered.

Next: `sfd_adxt` (8 units) and `sfd_mpv` (9 units, codes F1B to F01).

## sfd_adxt, sfd_tst and dct_ac build whole; unpooled literals mean `<math.h>`, 2026-12-02

Retail loads the `.rodata` literals of `fn_12_214B0`, `fn_12_4D14` and `fn_12_2FE60` one by one; MWCC addressed ours off one base, in every compiler, level and spelling
(open since the Sofdec profile batch). The cause is a header. MSL's `math.h` defines `sqrtf` as an `extern inline` function with two function-local `static const` doubles. MWCC
emits them as weak objects at the start of the file's `.rodata`, whether or not anything uses them, and then does not address that section off a base. `.data`
and `.bss` are still pooled. The three files are the ones that call `cos` (`dct_ac`), `log` (`sfd_adxt`) or an inlined `floor` (`sfd_tst`); all other Sofdec functions with three or more
float literals pool them (`fn_12_3710`, `fn_12_3A64`, `DCT_FsriInit`, `fn_12_38AF0`, `cftyp422_ppc`, `cftfx`) and call no math function. The link strips the weak constants
(`strip_allow.txt`). The header is `include/msl/math.h`.

| File | `.text` | Was | Owns now |
| --- | --- | --- | --- |
| `mpv_mcy.c` | 1EF80..20168 | part of a crossing unit | `.rodata` A08..A18, `.data` CD0..CF0 |
| `mpv_m2v.c` | 20168..2018C | part of it | no data |
| `sfd_adxt.c` | 2018C..2166C | 8 units and part of it, 26 `noprologue` blocks, map | `.rodata` A18..A80, `.bss` 6988..69B0 |
| `sfd_tst.c` | 2FE60..30BF8 | 2 units | `.rodata` F00..10A8, `.bss` 1B740..1B758 |
| `dct_ac.c` | 4A38..4E14 | 1 unit, map, `.bss` primer | `.rodata` 590..5B8, `.bss` 798..BA0 |

`sfd_adxt.c` and `sfd_tst.c` are `-inline auto,deferred` in the opposite order of `.text`, like the rest of the SFD core: `sfd_tst`'s first literal is the string of its last function.
`dct_ac.c` stays in `.text` order. Retired: `opt_propagation off` and two carriers (`fn_12_208C4`), `opt_common_subs off` and a `(void)` use (`fn_12_2105C`), `PPC_CNTLZW` (`fn_12_215F4`),
the explicit `__div2i` calls and pointer views of `fn_12_2FE60`, and a loop-variable split in `fn_12_4A38`. `fn_80079D74` is MWCC's `__cvt_sll_dbl`, which a conversion from `s64` calls; it has
that name now (the reviewed assembly body is unchanged: the old digest is that of the same tokens under the old name). `SFTST_Work` is a member of `SfdTimerState`, and `SfdSeeAudio` is the seek
record of `sfd_adxt.c`. No marked device is in any of the five files.

Closed: code units 1091 -> 1084 (movie_module 113 -> 106), data units 591 -> 585, pool-mapped units 475 -> 473, `noprologue` 741 -> 715, primer files 78 -> 77, pragma setters 577 -> 575. Marked devices
538, unchanged. Source coverage is unchanged (2,796 PAL, 3,247 Japan, 7,351 USA functions).

objdiff's matched data falls from 5,065,905 to 5,065,337 bytes: it compares sections of objects, and the `.rodata` of the three files has the 16 bytes that the link removes. The linked `.rodata`
is retail's (16/16 hashes in three regions). This is a limit of that measure, not a difference in the data.

Uncertain: the PAL and Japanese builds compile the five files under the same declarations, but their data is verified by the hash only. `fn_12_215F4` ("(c)CRI") is compiled last and its string is the last
literal, which fits `sfd_adxt.c`, but a file of its own would fit too.
`sfd_tst`'s names for the `.bss` words are the donor's.

Next: `sfd_mpv` (9 units); then every file outside Sofdec where retail does not pool `.rodata` (see `docs/MWCC_IDIOMS.md`).

### The patched compiler `GC/1.3.2r` stands for `<math.h>` (main_rel, 2026-12-02)

`GC/1.3.2r` is Animal Crossing's patched 1.3.2 (`.rodata` pooling off), not a CodeWarrior release. `enemy_ctrl_b.c` (47 functions, one unit) needed it: stock GC/1.3.2 matches 16. With `msl/math.h` stock
GC/1.3.2, 2.0 and 2.5 match 47, so the unit is now GC/1.3.2. The other unit on 1.3.2r, `sel_static_disp.c` `fn_1_139D60..13A848`, also matches with the stock compiler and the header (6 of 6); it keeps 1.3.2r
until that file is collapsed, because the header would go in the prologue of its 40 units.

Survey of the RELs: for each function that uses three or more `.rodata` floats, whether retail loads them one by one or off a base (retail REL relocations). Files that load them one by one
throughout, and so include `<math.h>`:

| File | Units | Pool-mapped | State |
| --- | ---: | ---: | --- |
| `enemy_ctrl_b.c` | 1 | 0 | done here |
| `sel_static_disp.c` | 40 | 30 | `fn_1_133A8C`, `fn_1_133BD8` and `fn_1_13DA0C` load from one base (arrays, or another file: not checked) |
| `ghost.c` | 40 | 30 | all of the measured functions |
| `sound.c` | 25 | 18 | all |
| `motasglist.c`, `motasglist_b.c` | 1, 1 | 0, 0 | `motasglist_b.c` done below |
| `camera.c` | 1 | 0 | done below (`GC/2.5`, 61 functions) |

`accessory.c`, `effect.c`, `interview.c`, `sel_b.c`, `pilotpoint.c`, `font.c`, `phys.c` and `memcard.c` pool. The measure is a heuristic (a load from the first object of a base counts as
pooled); it selects files to test, and the proof is the compile. In these files external float constants and literal maps are not needed once a file builds whole.

objdiff's matched data falls again, to 5,063,617 bytes (the `.rodata` of `enemy_ctrl_b.c`, 0x6B8 bytes, has the 16 weak bytes in front).

### sfd_mpvf builds whole (2026-12-02)

`sfd_mpvf.c` (2A85C..2ACA8, 12 functions) is one `-inline auto,deferred` unit in the opposite order of `.text`, on `sofdec/sfd_mpv.h` (the frame pool of transport 2). It was the second
half of `fn_12_2A6FC.c` (which crossed into `sfd_mpv.c`) and all of `fn_12_2A9DC.c`. GX's version is older than the donor's: frames are compared by one time value, there is no
reference count, and `SFMPVF_IsNextFrmReady` holds the whole decision and returns `int` (there is no `sfmpvf_ReferNextFrmReady`). No device. Code units 1084 -> 1083.

`sfd_mpv.c` (267C0..2A85C, 34 functions, 16 KB) is deferred too: in retail's transport table `SFMPV_Seek` has the lowest address and `SFMPV_Init` the highest but one, the opposite of the
donor's source order. It is the last multi-unit file of the SFD core.

### `motasglist_b.c` builds whole and realigns `fn_1_4502C`–`fn_1_451D4` into `load.c` (2026-12-01)

Retail `.rodata` and `.bss` ownership resolves the `motasglist_b.c` / `load.c` boundary and collapses `motasglist_b.c` into one direct unit (`src/rel/main_rel/motasglist_b.c`):

- **Boundary (`tus.json`, `splits.txt`, `units.json`)**: `fn_1_4502C` initializes `load.c`'s entire `.bss` (`0x384C0..0x3DD30`) and calls `fn_1_46EB4`, and `fn_1_451D4` is the ARQ callback clearing `lbl_1_bss_384CC` polled by `fn_1_451E4`. Neither references `motasglist_b.c`'s `.rodata`. Both were moved from `motasglist_b.c` (`0x4247C..0x4502C`, 20 functions) to the start of `load.c` (`0x4502C..0x47AD4`, as `rel/main_rel/load/fn_1_4502C.c`, retaining its `.bss` pool map and primer until `load.c` owns its `.bss`).
- **Whole-TU collapse and native `.rodata`**: With `#include "msl/math.h"`, stock `GC/1.3.2` emits `motasglist_b.c`'s entire `.rodata` literal table (`0xF50..0xF88`, 56 bytes: `1.0f`, `0.0f`, unsigned/signed int-to-float constants, `182.044449f`, `90.0f`, `3.0f`, `2.0f`, `-2.0f`, `0.0333333351f`, `1.1920929e-07f`) in exact retail order and matches all 20 functions (`11,184 / 11,184` bytes, 319/319 relocations) across USA (`GFZE01`), Japan (`GFZJ01`), and PAL (`GFZP01`).
- **Retired**: 5 code units (`1,084 -> 1,079`; `main_rel` `456 -> 451`), 4 pool-mapped units (`473 -> 469`), 2 `noprologue` blocks (`715 -> 713`), 2 pragma setters (`575 -> 573`), 1 primer file (`77 -> 76`), 11 external `.rodata` data-import entries (`lbl_1_rodata_F50..F80`; `lbl_1_rodata_F88` stays in `rel/main_rel/data/lbl_1_rodata_F50.c` at `0xF88..0xFD0`), the `volatile` load-order cast in `fn_1_438AC`, and `src/rel/main_rel/motasglist_b_regional.c` (2 regional fragments). Regional source coverage rose from `3,247 -> 3,249` functions in `GFZJ01` and `2,796 -> 2,798` in `GFZP01`.
- **Verification**: All three regions pass `16 files OK` (`dtk shasum -c`), `fzgx lint` reports `0 finding(s)`, USA matches `7,351 / 7,351` functions. objdiff's USA matched data is `5,063,561` (was `5,063,617`: the 56-byte `.rodata` section of `motasglist_b.o` has the 16 weak `msl/math.h` bytes in front that the linker strips).
- **Remaining / uncertain**: `motasglist_b.c` still keeps four `#pragma opt_propagation off` blocks (`fn_1_4247C`, `fn_1_433E0..fn_1_43E08`, `fn_1_44884`, `fn_1_44A74`) and `#pragma opt_lifetimes off` on `fn_1_44A74` (removing them drops `motasglist_b.c` to `5,036 / 11,184`; `-O4,p` is required by `fn_1_442D8`). `fn_1_4502C`/`fn_1_451D4` still wait on `load.c` `.bss` ownership to retire their `.bss` primer and pool map, and `motasglist_b.c`'s internal skeleton/keyframe struct types can be further unified with `motasglist.c`.

### `alloc.c` / `alloc_b.c` / `camera.c` boundary resolved and `camera.c` builds whole (2026-12-01)

Retail `.rodata`, `.data`, and `.bss` ownership resolves the `alloc.c` / `alloc_b.c` / `camera.c` TU boundary, retires `alloc_b.c`, and collapses `camera.c` into one direct unit (`src/rel/main_rel/camera.c`) owning its entire `.rodata`, `.data`, and `.bss`:

- **Boundary (`tus.json`, `splits.txt`, `units.json`)**: `alloc.c` ends at `0x5124` (16 functions, `0x4928..0x5124`, 2,044 code bytes, `.rodata 0x160..0x178`, `.bss 0xF60..0xF68`, no `.data`). `camera.c` begins at `fn_1_5124` (which embeds `"camera.c"` `OSPanic` strings) and spans `0x5124..0x8B10` (61 functions: 9 moved from `alloc.c`'s tail, all 4 from retired `alloc_b.c`, and all 48 from `camera.c`, totaling 14,828 code bytes). `camera_b.c` (`0x8B10`) starts a fresh `.rodata` pool at `0x200` repeating `0.0f`/`1.0f`/`55.0f`.
- **Whole-TU collapse and native data ownership**: Compiled with `GC/2.5` and `#include "msl/math.h"`, `src/rel/main_rel/camera.c` natively emits `.rodata 0x178..0x200` (136 bytes after the 16 weak `msl/math.h` bytes stripped at link), `.data 0x32A8..0x3678` (976 bytes: `"OVERTAKE"`..`"LAP"`, `lbl_1_data_32F0`, `lbl_1_data_3310`, `lbl_1_data_3314`, `"camera.c"` strings, jump tables, and `lbl_1_data_35C8[8]`), and `.bss 0xF68..0x1008` (160 bytes: `lbl_1_bss_F68`, `game_camera_entries`, `live_camera`, `lbl_1_bss_F74..F76`, `lbl_1_bss_F78`, `lbl_1_bss_F7C`, `lbl_1_bss_F7D[136]`), matching all 61/61 functions, 733/733 `.text` relocations (`0x225C`), and 55/55 `.data` relocations (`0x294`). `alloc.c` (`rel/main_rel/alloc/fn_1_4928.c`) matches 16/16 functions (2,044/2,044 bytes), 133/133 `.text` relocations (`0x63C`), and 32/32 data bytes.
- **Separate `.bss` symbol `lbl_1_bss_6EAC6`**: Retail `fn_1_727C` folds `+0x12` into `lbl_1_bss_6EAB4+0x12@ha/@l` because `0x6EAC6` is a distinct `.bss` object (`size:0xA`) following `Obj_1_bss_6EAB4` (`size:0x12`). Split `lbl_1_bss_6EAB4` / `lbl_1_bss_6EAC6` in `config/GFZE01/main_rel/symbols.txt` and `src/rel/main_rel/data/lbl_1_bss_6EAB0.c` and updated `sound.c`'s pool-map targets in `units.json`, eliminating `fn_1_727C`'s offset-symbol pool map cleanly.
- **Retired**: `src/rel/main_rel/alloc_b.c`, 7 data-import files (`lbl_1_data_32A8.c`, `lbl_1_data_35B0.c`, `lbl_1_data_35E8.c`, `lbl_1_data_3630.c`, `lbl_1_bss_F68.c`, `live_camera.c`, `lbl_1_bss_F78.c`), 41 entries in `state/dataimports/GFZE01.json` (trimmed `lbl_1_rodata_188.c` to `0x200..0x6B0`), 24 code units (`1,091 -> 1,067` vs `e8d94533e`; `main_rel` `463 -> 439`), 14 pool-mapped units (`477 -> 463`), 5 `noprologue` blocks (`718 -> 713`), 1 primer file (`76 -> 75`, 5 primer lines), and `fn_1_847C`'s `#pragma opt_propagation off` (`580 -> 579` pragma setters). `rel_tu_files_one_unit` rose `88 -> 90`.
- **Verification**: All three regions pass `16 files OK` (`dtk shasum -c`), `fzgx lint` reports `0 finding(s)`, USA matches `7,351 / 7,351` functions, and regional source coverage is preserved (`GFZJ01`: `3,249 / 7,376` functions; `GFZP01`: `2,798 / 7,421` functions; `camera_regional.c` + `regional_fragments.json` retain the 10 pre-existing regional units until whole-TU `camera.c` is proven for JP/PAL). objdiff's USA matched data is `5,063,233` (the 136-byte `.rodata` of `camera.o` has the 16 weak `msl/math.h` bytes in front that the linker strips).
- **Remaining / uncertain**: `camera.c` still keeps 8 pragma pairs (`opt_propagation off` on `fn_1_5948` and `fn_1_6BC0`, `opt_common_subs off` on `fn_1_627C`, `peephole off` on `fn_1_681C`/`fn_1_6898`/`fn_1_6914`/`fn_1_6990`, and `opt_dead_assignments off` on `fn_1_6D2C`; each was individually tested and is still required under `GC/2.5`). `camera.c` compiles with `GC/2.5` (matching `fn_1_56B8`, `live_camera_set_shake`, and `game_camera_set_shake` together when `delta` is non-`const` `f32 *`), whereas stock `GC/1.3.2` still hoists `saved` stack loads in `fn_1_56B8`. The 136-byte tail `lbl_1_bss_F7D[136]` (`0xF80..0x1008`) has no observed direct references inside `camera.c` and stays typed as trailing `.bss` storage until its consumers in neighboring TUs are unified.



#### Allocator data follow-up

The current USA `alloc.c` split already owned `.data 0x2CD0..0x2CD8`.
Its code references the following color, fade-control record and `fade_ctrl`
name, so those three typed objects (`0x2CD8..0x2CF6`) are now defined naturally
in that TU. The split extends through the two zero alignment bytes to `0x2CF8`.
The debug-label strings and pointer tables from `0x2CF8..0x32A8` remain a
separate data unit: their original ownership has not been proven. Its source
was renamed for the new boundary, and its two import records retain their
payload and relocations with updated unit metadata. The three absorbed import
records were retired.

USA GC/2.5 emits all three moved symbols at their retail offsets and sizes;
the 2,044 `.text` bytes match exactly. The compiled allocator data matches the
first 38 of the retail split's 40 bytes, with the final two zero bytes supplied
by link padding. Objdiff marks one instruction in `fn_1_4C24` as 99.85% due
to an `R_PPC_NONE` annotation naming a four-byte local at `.rodata+8` instead
of the retail eight-byte symbol at `.rodata+4` plus 4; the encoded instruction
and effective referenced offset agree. The remaining imported data section
matches all 1,456 retail bytes and has 64 relocations on each side. The USA
source unit is selected; Japan and PAL retain their prior retail coverage.
All three regional builds and 16 linked hashes per region pass; lint is clean.

### `camera_b.c`: data boundaries corrected; the whole file matches 11 of 13 functions (2026-12-02)

**Boundaries.** Retail `.data` relocations fix where the three camera files meet:

| `.data` | Read by | File |
| --- | --- | --- |
| 0x3678..0x3BD0 | `fn_1_8B10`, `fn_1_8D08`, `fn_1_90E0` | `camera_b.c` |
| 0x3BD0..0x4068 (the 14-entry preset table) | `fn_1_AEB8`, `fn_1_AFC8` | `camera_b.c` |
| 0x4068..0x43B8 (a word and five `printf` formats) | `fn_1_BD54`, `fn_1_C178`, `fn_1_C268`, `fn_1_C304`, `camera_report_position`, ... | `camera_c.c` |
| 0x43B8..0x4420 (`"OVERTAKE"`..`"LAP"` again and their table `lbl_1_data_4400`) | live-camera functions | `live_camera.c` |

The second copy of the OVERTAKE..LAP strings is the start of another file, as in `camera.c` and `camera_b.c` (0x3684). `tus.json` had `camera_b.c` up to 0x4420 and
`camera_c.c` empty; it now has 0x3678..0x4068, 0x4068..0x43B8 and 0x43B8..0x5188. The data import `lbl_1_data_3BD0.c` crossed all three files; `data_split.py` (now also for
REL modules) cut it at 0x4068 and 0x43B8, so each data unit lies in one file (data units 578 -> 580). No code or other data moved; 16/16 hashes in three regions, lint clean.

**Collapse attempt (not installed).** One clean source for the whole file, compiled once (GC/1.3.2, main_rel flags), matches 11 of the 13 functions, and its `.rodata` (0x200..0x400, all
literals and aggregate initializers at retail's offsets), `.data` (0x3678..0x4068) and `.bss` (`camera_transition_count`) have retail's layout. Installed, it would retire the 21 pool primers of
`fn_1_AFC8`, the pool maps of four units, the `fzgx_pool_*` constants and the `noprologue` blocks. Findings on the way:

- `fn_1_90E0` needs no `opt_propagation off` inside the whole file (aligned instruction diff 667 -> 112 without it, and `fn_1_A888` becomes exact).
- `fn_1_58C4` returns `u32` and `fn_1_86678` returns `u16` (the callers' extensions show it).
- `fn_1_90E0` compares the double `0.05 - 4e-5f * t` with a float bound held in an `f32` (`lfs` of 0.01f); the literal `0.01f` written in the comparison is promoted to a double constant.
- Retail `.rodata` 0x3B0..0x3E0 (0.02, 64.0f, 135.0 and 24 zero bytes) is read by no function in the USA or PAL builds: it belongs to code that the link removed. The shape
  `r = 0.02 * v; if (r > 64.0f) r = 64.0f; return r + 135.0;` puts the three literals in retail order, and a 24-byte zero `const` object defined after it fills the rest. The body is unknown, so this
  would be a marked device.

`fn_1_8D08` (39 differing instructions in an aligned diff) and `fn_1_90E0` (60) still differ, both only in the floating-point registers of literal constants: the look distance `-10.0f` of the
matrix-column sequence (three sites), the `0.5` of the angle blend and the constants of the NaN-reset block. Retail colors these constants after the values computed with them, as it colors a
declared local; ours are propagated constants that are colored first. A `volatile` read of a named `const` restores the registers at the look-distance site, which shows the cause, but it takes
the literal out of the pool. Nothing else tested reproduces it: every compiler in `build/compilers/GC` (1.3.2, 2.0, 2.5, 2.6 and 2.7 give identical output), `-O4,s`, `-O3`, `-inline on`/`deferred`,
`-opt nopeephole`/`nocse`, `-use_lmw_stmw on`, `-fp_contract off` for the file, the per-function pragmas `opt_propagation`, `opt_common_subs`, `opt_loop_invariants`, `opt_dead_assignments`,
`scheduling`, `optimization_level 2/3` and `opt_lifetimes`, and ten inline-helper spellings of the matrix column (locals, expressions, parameter order, `__fmadds`).

Uncertain: which source form makes MWCC treat a literal as a variable here; whether `fn_1_8D08`/`fn_1_90E0` were compiled with different settings from the rest of the file. The candidate, its
pieces and the probe scripts are kept locally in `.fzgx/tu_collapse/camera_b_1202/` (not committed). Next: find that form in a small probe that reproduces `fn_1_8D08`'s first site, then install
the file with the dead-code literals as a marked device.

Later the same day: in `fn_1_8D08`, `#pragma opt_propagation off` (before `opt_lifetimes off`) together with `static const Vec fwd = {0.0f, 0.0f, -1.0f}; cam->unk_98 = fwd;`
matches all three look-distance sites (39 -> 35 differing instructions). What remains is the scheduling of the `fwd` copy (retail copies after the `sth` and reuses `r3`/`r0` from `li r3,0`/`li r0,-1`)
and swapped `f3`/`f4` in the angle blend. Under the same pragma `fn_1_90E0` gets worse (60 -> 357), so the pragma is per function. Still not installed.

### `camera_c.c` builds whole and owns its `.rodata`, `.data` and `.bss` (2026-12-02)

`camera_c.c` (`.text` 0xB724..0xDA34, 30 functions: the free debug camera, its two-key editor and the key playback) is now one source file and one unit,
GC/1.3.2 with `-inline on,noauto`, matching in GFZE01, GFZJ01 and GFZP01. It defines its retail `.rodata` 0x400..0x4E0 (literals and the editor's colour table), `.data`
0x4068..0x43B8 (pitch, screen position and selected item, then the formats and menu strings as string literals) and `.bss` 0x1010..0x1148 natively.
Retired: 14 code units (1067 -> 1054; 9 of them pool-mapped, 463 -> 454), 7 data units plus the middle piece of `lbl_1_rodata_188.c` (split at 0x400 and 0x4E0 by `data_split.py`;
580 -> 574), the `.fzgxpool` primers, the `fzgx_obj_*`/`fzgx_pool_*` layout objects (204 references) and 21 of 25 pragma lines. 16/16 hashes in all three regions, lint clean.

What decided it:

- **Same-file calls.** Under the module's `-inline auto`, `fn_1_C770` absorbs `camera_save_slot`, `camera_snapshot`, `fn_1_C10C`, `fn_1_C178`... (0x918 bytes against retail's 0x4EC).
  Retail calls them: the unit carries `-inline on,noauto`, as `ax_rna.c` and `avdisp.c` do.
- **`.bss` order.** Uninitialised objects are emitted in first-access order, which put `camera_state` (first written by `fn_1_B724`) at 0x1010. Writing `= 0` on the first three
  scalars (`lbl_1_bss_1010`, `lbl_1_bss_1014`, `lbl_1_bss_1015`) emits them first in definition order; first access then gives exactly retail's order for the rest. Aggregates with
  `= {0}` go to `.data` instead, so only scalars can take the initializer.
- **Objects that dtk merged.** Retail stores the key saved for playback at base+0x110 (0x1120), not through `lbl_1_bss_10D8`: the 0x70-byte `lbl_1_bss_10D8` is two keys (0x48), the saved key
  `lbl_1_bss_1120` (0x24) and a word `lbl_1_bss_1144`. `fn_1_CC5C` compares each item's value address with `&lbl_1_bss_1144`, an item without a value. `lbl_1_bss_104C` (0x40) is the playback
  state (0x10) and a 0x30 matrix `lbl_1_bss_105C`. `lbl_1_data_4068` is a `u16` pitch (`lhz`/`extsh`) followed by two bytes. `sync_symbols.py` wrote these sizes and names.
- **Parameter order.** `fn_1_C770` evaluates the floats before the frame count, so `fn_1_C038` is `(f32 start, f32 end, s32 frames)`; the registers are the same in either order.
- **No `opt_common_subs off`** in `fn_1_CC5C` inside the whole file. `opt_lifetimes off` (`fn_1_B870`) and `fp_contract off` (`fn_1_BD54`) are still needed; `-fp_contract off` for the
  whole file breaks `fn_1_B724` and `fn_1_B870`.

Marked devices (3, all `WARNING: compiler-diff device`):

- `PAD0`, a cast of the pad array `lbl_1_bss_9F8` to its own element pointer. MWCC then reads the held buttons as an indirect access: it re-reads them after the stores to the stick offsets and
  keeps the pad's address in a register, as retail `fn_1_B870` does. A plain element access, `&lbl_1_bss_9F8[0]`, a const pointer local, `volatile` and an incomplete array all keep one read
  (11 -> 24..134 differing instructions). The stick array `lbl_1_bss_A48` needs no cast.
- `camera_c_stripped_pers` and `camera_c_stripped_half`: retail `.rodata` holds 55.0f at 0x40C (after `fn_1_B724`'s literals, before `fn_1_B870`'s zero aggregates) and 0.5f at 0x4A0
  (after `fn_1_C038`'s 0.0f, before `fn_1_C268`'s 55.0), but their first users are later functions. MWCC creates aggregate initializers when it parses a function and scalar literals when
  it generates code (a store's literal before its condition's), so no form inside `fn_1_B870` or `fn_1_C3B8` comes earlier; a file-scope `const` lands at 0xC but its uses still take a
  propagated literal. Only code compiled in between creates them there, and the link strips it (both are in `strip_allow.txt`, like `game_debug_scenario`). F-Zero AX (`-sdata2`, reverse
  function order) uses the same literals in the same functions and shows no extra function either.

Uncertain: what the original pad access was, and what the two stripped functions contained. `fn_1_CC5C`'s doubled `p == END` test (`PRINT_VALUE2`) and the editor's byte-pointer `ADVANCE`
come from the matched block unchanged. The Shift-JIS menu strings are hex escapes with English glosses.

### `get_line.c` builds whole with the module's own flags; an auto-inlined helper explains its first literal (2026-12-02)

`get_line.c` (`.text` 0x106EB0..0x107900, 4 functions: the course-line debug probe and its sample buffer `il`) is one source file and one unit, GC/1.3.2 with main_rel's
default flags (`-inline auto`). It defines `.rodata` 0x7A48..0x7AB8 (cut from `lbl_1_rodata_77F8.c` with `data_split.py`), `.data` 0x3F428..0x3F510 (the `s16` -1 and the
`OSPanic`/`printf` strings as string literals) and `.bss` 0x86EC0..0x86ED0 natively. Retired: 2 pool-mapped code units (1054 -> 1053, pool 454 -> 452), 4 data units (574 -> 570),
the `.bss` layout primer, the `.fzgxpool` literal primer and every `fzgx_obj_*`/`fzgx_pad_*` object (36 references). No compiler-diff device is added.

- **The first literal.** Retail `.rodata` starts with the int-to-double constant 0x4330000080000000, before `fn_1_106EB0`'s 256.0 and 0.0f. Inside one function MWCC
  creates conversion constants after the function's float literals (retail `fn_1_1071E8` converts `u32` in its first statement, and its 2^52 constant is the last
  literal of the file), so something compiled before `fn_1_106EB0` converts an `int`. A small static helper `get_line_pos` (the floored position, used by the init
  block and the main body) does it: under `-inline auto` MWCC inlines it at both uses and still emits its own copy first, which the link strips. A probe confirms
  that `-inline auto` both inlines a small static function and emits it. The helper is in `strip_allow.txt` as a compiler artefact, not a device. An explicit `inline`
  helper, a non-static or `extern inline` definition, an `inline` definition after a plain prototype, `-inline all`/`smart`/`level=8` and deferred inlining all fail
  (an out-of-line copy is either not emitted, or it is called instead of inlined).
- **`.bss` order.** `u8 *lbl_1_bss_86EC0 = NULL;` emits the buffer pointer first; first access gives the rest (`86EC4` flag, `86EC5`..`86EC7`, `86EC8` last position, `86ECC`
  sample index, `86ECE` last sample). dtk's 8-byte `lbl_1_bss_86EC4` is five objects; `sync_symbols.py` wrote them.
- **Kept from the matched blocks:** the init stays a `static inline` helper (written directly in `fn_1_106EB0` it costs 4 instructions); `fn_1_1071E8` still needs
  `opt_lifetimes off`, `opt_dead_assignments off` and its existing `volatile` first load (34, 77 and 6 differing instructions without them). The first two sample reads are
  spelled `base + (i + row * 512)` and the later ones `base + i + row * 512`, as in retail.

Regions: the file matches GFZJ01 and GFZP01 too (all four functions, relocations masked), but `region_config.py` does not pair USA `lbl_1_bss_7AC88` (an external
read by `fn_1_1071E8`; JP 0x7AC48 is `rgn_lbl_1_bss_7AC48`, PAL 0x7B9A8 is unnamed) and refuses the unit ("1 of 4 functions differ"). The unit is GFZE01-only, the same
regional coverage as the units it replaces. Next: teach the pairing about `lbl_1_bss_7AC88` (also read by `coli.c`, `coli_b.c`, `enemy_ctrl.c` and `stcoli.c`).

### `car_test_b.c` builds whole and owns its `.rodata` and `.bss` (2026-12-02)

`car_test_b.c` (`.text` 0x7E8F4..0x7EB8C, 4 functions: course fog state update) is now one direct source file and unit (`rel/main_rel/car_test_b.c`), GC/1.3.2 with `main_rel`'s default flags (`-inline auto`). It defines `.rodata` 0x3500..0x3508 (`0.0f` and `100.0f` as ordinary float literals) and `.bss` 0x6D7F0..0x6D820 (`lbl_1_bss_6D7F0` and `lbl_1_bss_6D7F4`, emitted in retail order by first access) natively, while referencing external `lbl_1_bss_6D620[13]` as a typed array.

- **Cleaner C, zero pragmas.** Writing `(lbl_1_bss_6D620[0].enabled != 0 || lbl_1_bss_6D620[0].unk_10 < 0x20) != 0` in `fn_1_7E8F4` and `fn_1_7E9C4` matches retail without `#pragma opt_propagation off`, without `fzgx_obj_*` layout scaffolding, and without the byte-pointer casts in `fn_1_7E9C4`.
- **Retired:** 1 pool-mapped unit (`452 -> 451`), 2 data units (`570 -> 568`: `lbl_1_rodata_3500.c` and `lbl_1_bss_6D7F0.c`, 4 `state/dataimports/GFZE01.json` entries), 24 `fzgx_obj_*` references, and 2 pragma lines. Zero devices added.
- **Regions:** `GFZE01`-only, matching the unit it replaces (`fn_80072014` is not paired in `GFZP01`). All three regions pass 16/16 (`dtk shasum -c`), `fzgx lint` reports `0 finding(s)`.

### `bg_lig_b.c` builds whole without `.fzgxpool` primers (2026-12-02)

`bg_lig_b.c` (`.text` 0xD6748..0xD720C, 2 functions: `fn_1_D6748` and `fn_1_D6C10`, owning `.rodata` 0x6360..0x6490) is now one direct source file and unit (`rel/main_rel/bg_lig_b.c`), GC/1.3.2 with `main_rel`'s default flags (`-inline auto`). Both functions share the unified `ParticleDesc` and `Vec3` layouts.

- **Retired:** all 70 `.fzgxpool` primer/table/sink references (1 primer file), every `fzgx-allow:` lint suppression, the `fzgx_pool_f32_*` locals, and the two `fzgx:begin` blocks.
- **Marked devices (3, all `WARNING: compiler-diff device`, listed in `strip_allow.txt`):** `bg_lig_b_stripped_spawner_a` and `bg_lig_b_stripped_spawner_b` emit the dead-stripped particle spawner's `.rodata` (`0x63C8..0x643B`, from which `fn_1_D6C10` reuses `800.0f`, `60.0f` and `182.04444885253906`); `bg_lig_b_stripped_tail_order` shares `zero_vec` (`0x643C`) and places `0.05` (`0x6480`) before `fn_1_D6C10`'s `0.02` (`0x6488`), because under MWCC GC/1.3.2 writing `0.05 + (f64)(0.02 * ...)` swaps `f31` and `0x160(r1)` while `v1 = 0.02 * ...; 0.05 + v1` swaps the two `.rodata` slots.
- **Regions:** `GFZE01`-only, matching the unit it replaces. All three regions pass 16/16 (`dtk shasum -c`), `fzgx lint` reports `0 finding(s)`.

### `accessory_b.c` builds whole without a pool map (2026-12-02)

`accessory_b.c` (`.text` 0x128F10..0x12A290, 8 functions: rear-view danger indicator and overhead name/marker tags) is now one direct source file and unit (`rel/main_rel/accessory_b.c`), GC/1.3.2 with `main_rel`'s default flags (`-inline auto`), keeping its native `.rodata` (0x8068..0x8160), `.data` (0x405C8..0x40600) and `.bss` (0x89760..0x897A8).

- **Retired:** 1 `mwcc_pool` unit (`451 -> 450`; calling `mathutil_mtxA_rotate_z_s_c` directly instead of `mathutil_mtxA_rotate_z__fzgx_offset_C`, and dropping the unneeded `color$180 -> lbl_1_rodata_8070` remap since `lbl_1_rodata_8070` is local), ~4,100 lines of unused `accessory.c` prologue, the `lbl_1_bss_9C` macro cast, and all 8 `fzgx:begin` blocks. Zero devices added.
- **Regions:** `GFZE01`-only, matching the unit it replaces. All three regions pass 16/16 (`dtk shasum -c`), `fzgx lint` reports `0 finding(s)`.

### `ranking_c.c` builds whole and owns its `.rodata`; an auto-inlined helper explains its head pool (2026-12-02)

`ranking_c.c` (`.text` 0x1586A8..0x159440, 9 functions: background floating-object grid update) is now one direct source file and unit (`rel/main_rel/ranking_c.c`), GC/1.3.2 with `main_rel`'s default flags (`-inline auto`). It defines `.rodata` 0xD958..0xDA20 natively (cut from `lbl_1_rodata_D958.c` at `lbl_1_rodata_DA20` with `data_split.py`).

- **The head literals (`0xD958..0xD977`).** Retail `.rodata` opens with `10.0f`, `100.0f`, `20.0f`, `1000.0f`, `2000.0f` and the signed int-to-double constant `0x4330000080000000` before `fn_1_1586AC`'s zero vectors (`0xD978`, `0xD984`). All six belong to `snap_to_grid`, a `static` helper auto-inlined into `fn_1_15906C`: under `-inline auto` MWCC emits its out-of-line copy first (creating the head literals in exact retail order) and the linker strips the uncalled copy (`strip_allow.txt`, compiler artefact, not a device).
- **Native aggregates and literals.** `fn_1_1586AC` copies two block-scoped zero vectors (`0xD978`, `0xD984`), `fn_1_158984` uses a local `RankingColor` `{100, 100, 100, 0}` (`0xD990`) and ordinary literals (`0xD994..0xD9CF`), and `fn_1_15906C` emits its four zero vectors and five literals (`0xD9D0..0xDA1F`) natively.
- **Retired:** 1 `mwcc_pool` unit (`450 -> 449`), all `.fzgxpool` primers and `fzgx_pool_table_*` copies (1 primer file, 10 primer refs), `lbl_1_rodata_D958.c` (3 `state/dataimports/GFZE01.json` entries; `lbl_1_rodata_DA20.c` holds the remaining `0xDA20..0xDAE8`), and all 9 `fzgx:begin` blocks. Zero compiler-diff devices added.
- **Regions:** `GFZE01`-only, matching the unit it replaces. All three regions pass 16/16 (`dtk shasum -c`), `fzgx lint` reports `0 finding(s)`.

### `bg_cas.c` builds whole without its `.fzgxpool` primer or pool map (2026-12-02)

`bg_cas.c` (`.text` 0xFA6C0..0xFB870, 15 functions, owning `.rodata` 0x7480..0x7590, `.data` 0x3EED0..0x3EFA8 and `.bss` 0x84428..0x84450) is now one direct source file and unit (`rel/main_rel/bg_cas.c`), GC/1.3.2 with `main_rel`'s default flags (`-inline auto`).

- **Retired the `.fzgxpool` device.** Extracting the spawn position and rotation/scale setup of `spline_spawn_loop` into two small `static` helpers (`spline_set_spawn_pos` and `spline_set_spawn_rot_scale`) lets `-inline auto` inline both into `fn_1_FB18C` while emitting their out-of-line copies first, placing `presets[3]` (`0x74E4`) and `-0.5f`, `32767.0f`, `0.05235988f`, `216.0` (`0x755C..0x756F`) in exact retail order before `fn_1_FB18C`'s `up` initializer (`0x7570`). The uncalled copies are stripped by the linker (`strip_allow.txt`, compiler artefact, not a device).
- **Retired:** 1 `mwcc_pool` unit (`449 -> 448`; `lbl_1_data_3EF90` `"bg_cas.c"` is local in `symbols.txt`), 1 `.fzgxpool` primer file and marked compiler-diff device (`fzgx_pool_primer3`), and all 15 `fzgx:begin` blocks.
- **Regions:** `GFZE01`-only, matching the unit it replaces. All three regions pass 16/16 (`dtk shasum -c`), `fzgx lint` reports `0 finding(s)`.

### `background_c.c` split into its two retail TUs (`background_c.c` + `background_d.c`) owning `.rodata` and `.bss` (2026-12-02)

Retail `.rodata` proves `background_c.c` (`0x9E14C..0x9F7DC`, 14 functions) is two adjacent TUs: `fn_1_9E29C`/`fn_1_9E514` pool `0.5f`, `1.0f`, `0.0f`, `16777216.0f` at `0x42C0..0x42D0`, and `fn_1_9E608..fn_1_9F4B4` emit fresh `0.0f`, `1.0f` at `0x42D0..0x42D8`.

- **`background_c.c`** (`.text` 0x9E14C..0x9E608, 9 functions, `-fp_contract off`): owns `.rodata` 0x42C0..0x42D0 and `.bss` 0x6EA80..0x6EA88 (`lbl_1_bss_6EA80`, `lbl_1_bss_6EA84` as plain `.bss` globals without `__declspec(section ".data")`). `fn_1_9E514` uses float literals directly and `(u32)value`.
- **`background_d.c`** (`.text` 0x9E608..0x9F7DC, 5 functions, default `main_rel` flags): owns `.rodata` 0x42D0..0x42D8 natively (`0.0f`, `1.0f` as literals; `fn_1_9F4B4` uses `volatile f32 *` for its GX FIFO writes).
- **Retired:** 1 `mwcc_pool` unit (`448 -> 447`), 1 data unit (`lbl_1_rodata_42C0.c`, 3 `state/dataimports/GFZE01.json` entries), and all 14 `fzgx:begin` blocks. Zero compiler-diff devices added.
- **Regions:** `GFZE01`-only, matching the unit replaced. All three regions pass 16/16 (`dtk shasum -c`), `fzgx lint` reports `0 finding(s)`.

### `replay.c` builds whole and owns its `.rodata`, `.data` and `.bss` (2026-12-02)

`replay.c` (`.text` 0xF2780..0xF4E3C, 29 functions) is now one direct source file and unit (`rel/main_rel/replay.c`), GC/1.3.2 with `main_rel`'s default flags (`-inline auto`). `fn_1_F4E3C` (0xF4E3C..0xF4F08) uses `spline.c`'s `.rodata` (`0x6D68..`) and moved to `src/rel/main_rel/spline.c`.

- **Native data ownership:** `.rodata` 0x6D60..0x6D68 (`25.0f`, `5.0f`, split from `lbl_1_rodata_6780.c` via `data_split.py`), `.data` 0x3E8C8..0x3E8E0 (`"replay.c"`, `"%x %x %d\n"`, split from `lbl_1_data_3E198.c` via `data_split.py`), and `.bss` 0x7EFD0..0x7F028 (`u16 lbl_1_bss_7EFD0 = 0; u8 lbl_1_bss_7EFD4 __attribute__((aligned(4))) = 0; Obj_1_bss_7EFD8 lbl_1_bss_7EFD8; u16 lbl_1_bss_7F01C; u32 lbl_1_bss_7F020;`).
- **Retired:** 1 `mwcc_pool` unit (`447 -> 446`), 5 data-import units (`lbl_1_rodata_6D60.c`, `lbl_1_data_3E8C8.c`, `lbl_1_bss_7EFD0.c`, `lbl_1_bss_7EFD8.c`, `lbl_1_bss_7F020.c`; 9 `state/dataimports/GFZE01.json` entries, net -3 data files after splitting `lbl_1_rodata_6D68.c` and `lbl_1_data_3E8E0.c`), and all 29 `fzgx:begin` blocks in `replay.c`. Zero compiler-diff devices added.
- **Regions:** `GFZE01`-only, matching the unit replaced. All three regions pass 16/16 (`dtk shasum -c`), `fzgx lint` reports `0 finding(s)`.

### `enemy_ctrl.c` collapses 5 units -> 1 direct TU, retiring its 63-literal `.fzgxpool` device and `.bss` primer (2026-12-02)

`enemy_ctrl.c` (`.text` 0xC39FC..0xC6F8C, 11 functions: CPU route-slot setup, per-frame rival/lane update, and AI steering) is now one direct source file and unit (`rel/main_rel/enemy_ctrl.c`), GC/1.3.2 with `-fp_contract off`. It owns `.rodata` 0x5168..0x59C0, `.data` 0x3D138..0x3D288 (`lbl_1_data_3D180[8]`, `lbl_1_data_3D1A0[36]`, `lbl_1_data_3D230`, all string literals and the `fn_1_C4ABC` jump table), and `.bss` 0x7AC48..0x7ACA0 natively.

- **Retired the entire `.fzgxpool` and `.bss` primer device.** The four literals previously thought unread (`0.00390625`, `1.2`, `1.05`, `1.025`) come naturally from `fn_1_C3A0C` and `fn_1_C40A0`. Making three existing `fn_1_C4ABC` helpers (`cpu_line_scan`, `cpu_outside_ranges`, `cpu_deal_slots`) plain `static` functions at the top of the file lets `-inline auto` inline all three into `fn_1_C4ABC` while emitting their out-of-line copies first, placing `0.0f`, `0.0`, `32767.0f`, `0.01`, `4503599627370496.0` and `lbl_1_bss_7AC64` in exact retail order before `fn_1_C3A0C`. The uncalled copies are stripped by the linker (`strip_allow.txt`, compiler artefacts, not devices). Only `cpu_madd`'s existing `__fmadds` device remains.
- **Retired:** 4 code units (`5 -> 1`), 4 `mwcc_pool` units (`446 -> 442`), 11 `.fzgxpool` primers (1 primer file), `lbl_1_data_3D138.c` + `lbl_1_data_3D180.h` (8 `state/dataimports/GFZE01.json` entries), 4 `noprologue` blocks, and all 11 `fzgx:begin` blocks. `sync_symbols.py` updated `lbl_1_data_3D180`/`lbl_1_data_3D1A0` in `symbols.txt`.
- **Regions:** `GFZE01`-only (matching existing regional coverage). All three regions pass 16/16 (`dtk shasum -c`), `fzgx lint` reports `0 finding(s)`.

### `bg_cas_d.c` and `cloth.c` boundaries settled; both build whole and own their data (2026-12-02)

Retail `.rodata`, `.data` and `.bss` boundaries settle the exact cuts between `bg_cas_d.c`, `cloth.c` and `bg_common.c`:

- **`bg_cas_d.c`** (`.text` 0xFE5E0..0x1014B4, 29 functions, default `main_rel` flags): owns `.rodata` 0x76A8..0x77F8 natively (no `.data`, no `.bss`). Collapsed from 3 units (`fn_1_1011CC.c`, `fn_1_101348.c`, `fn_1_10161C.c`) after moving `fn_1_1014B4` (`"ClothCalc"`/`"ClothDisp"` init), `fn_1_10161C` and `fn_1_1018BC` into `cloth.c`.
- **`cloth.c`** (`.text` 0x1014B4..0x102FD0, 10 functions, default `main_rel` flags): owns `.rodata` 0x77F8..0x78D0 (split from `lbl_1_rodata_77F8.c` at `lbl_1_rodata_78D0`), `.data` 0x3EFB8..0x3F188 (`"m_fut2"`, the three Shift-JIS mode strings, `"test_model/..."`, `"ClothCalc"`, `"ClothDisp"`, `"%s"`, `"Cloth Test [%s] %d\n"`, `"cloth.c"`, split from `lbl_1_data_3EFA8.c` at `lbl_1_data_3EFB8` and `lbl_1_data_3F188`), and `.bss` 0x85250..0x85280 (`lbl_1_bss_85250`) natively.
- **`bg_common/fn_1_102FD0.c`** (`.text` 0x102FD0..0x103264, 8 functions): uses `bg_common`'s `.data` `0x3F244`, `.bss` `0x85288`, and `.rodata` `0x78D0..0x78D8`, moved out of `cloth.c` into `bg_common/`.
- **Retired:** 2 `mwcc_pool` units net (`442 -> 440`; `bg_cas_d.c` and `cloth.c` both have zero pool maps), 2 `.fzgxpool` primer files (8 primers), 3 data-import units (`lbl_1_rodata_77F8.c`, `lbl_1_data_3EFB8.c`, `lbl_1_bss_85250.c`; `lbl_1_data_3F0F8.h`; 9 `state/dataimports/GFZE01.json` entries), and all `fzgx:begin` blocks in `bg_cas_d.c` and `cloth.c`. `sync_symbols.py` updated `cloth.c:.data` in `symbols.txt`. Zero compiler-diff devices added.
- **Regions:** `GFZE01`-only (matching existing regional coverage). All three regions pass 16/16 (`dtk shasum -c`), `fzgx lint` reports `0 finding(s)`.

### `_prolog.c` and `mode.c` split along retail TU boundaries; both build whole and own their data (2026-12-02)

`_prolog.c` (previously 4 sliced units, 3 `mwcc_pool` maps, 7 `.fzgxpool` primers) was two retail TUs, evidenced by disjoint `.data` (`0x0..0x460` vs `0x460..0x2A40`) and `.bss` (`0x0..0xA8` vs `0x960..0x970`) section bases:

- **`_prolog.c`** (`.text` 0x0..0xE9C, 16 functions, GC/1.3.2 `-inline on,noauto` so `_prolog` does not auto-inline `fn_1_668`): owns `.rodata` 0x0..0x70 (`lbl_1_rodata_0`, `lbl_1_rodata_28`, and `_prolog`'s 8 float literals, split from `lbl_1_rodata_0.c` at `lbl_1_rodata_70`), `.data` 0x0..0x460 (`lbl_1_data_0`, `lbl_1_data_4`, `lbl_1_data_8`, `lbl_1_data_218[45]`, `lbl_1_data_370[41]`, `lbl_1_data_414`, and string literals, split from `lbl_1_data_0.c` at `lbl_1_data_2A40`), and `.bss` 0x0..0xA8 (`lbl_1_bss_0`, `lbl_1_bss_4`, `s_bss_8` with `= 0`, followed by first-access order `lbl_1_bss_C`..`lbl_1_bss_9C`). One marked compiler-diff device (`prolog_stripped_file_name`, `strip_allow.txt`) places the unread `"main.c"` string at `.data` 0x418.
- **`mode.c`** (`.text` 0xE9C..0x1304, 7 functions: `fn_1_E9C`, `fn_1_ECC`, `fn_1_1280`, `fn_1_128C`, `fn_1_12B4`, `fn_1_12FC`, `fn_1_1300`, GC/1.3.2 `-inline on,noauto`): owns `.data` 0x460..0x2A40 (`T30 lbl_1_data_460[18]`, `T28 lbl_1_data_7C0[200]`, `"sub  mode: error %d:%s.\n"`) and `.bss` 0x960..0x970 (`lbl_1_bss_960`..`lbl_1_bss_96C`) natively.
- **Retired:** 3 `mwcc_pool` units (`440 -> 437`), 4 sliced code units -> 2 direct TUs, 7 `.fzgxpool` primers, 6 data-import units (`lbl_1_rodata_0.c`, `lbl_1_data_0.c`, `lbl_1_bss_0.c`, `lbl_1_bss_58.c`, `lbl_1_bss_960.c`, `lbl_1_bss_968.c`; 26 `state/dataimports/GFZE01.json` entries; 5 generated headers `lbl_1_data_{8,218,370,460,7C0}.h`), and all `fzgx:begin` / `noprologue` blocks. `sync_symbols.py` updated 5 symbol sizes in `symbols.txt`.
- **Regions:** `GFZE01`-only (matching existing regional coverage). All three regions pass 16/16 (`dtk shasum -c`), `fzgx lint` reports `0 finding(s)`.

### `bg_lig.c`: direct TU owns its menu label and byte table

The 14-function span (`.text` 0xD5C70..0xD6748) now builds directly as `rel/main_rel/bg_lig.c` with the existing GC/1.3.2 flags. The span starts with the retail `bg_lig.c` panic filename and ends at the independently recovered `bg_lig_b.c` boundary. Its last two data references extend the native `.rodata` split to 0x6328..0x6360 and the `.data` split to 0x3DBE8..0x3DC50.

- `fn_1_D66F8` loads one word from 0x6358 and indexes its bytes on the stack. A local `u8[4]` initializer emits the same instructions and the four retail bytes (`06 02 05 04`) at `.rodata+0x30`; the following four zero bytes are alignment padding, not a second table element.
- `fn_1_D66BC` copies the 16 Shift-JIS bytes at 0x3DC38. A bare string literal preserved `.text` but emitted the string at `.data+0x4C`, four bytes early, immediately after the switch table. An 8-aligned block-local `char[]` places the 17-byte NUL-terminated string at `.data+0x50`; making that array `const` instead puts it in `.rodata`. The seven trailing zero bytes are section padding, not part of the array.
- MWCC objects match all 14 function extents and 2,776 raw `.text` bytes in GFZE01 and GFZJ01. In each, all 70 `.text` and 11 `.data` relocations match by offset, type and target (defining section + offset for local targets), as do both local extents and the data bytes including alignment padding. GFZP01 still selects retail for this group. All three builds and explicit `dtk shasum -c` checks passed 16/16; `fzgx lint` reported zero findings.
- Retired the generated code path, 14 TU block wrappers, and two standalone data imports. No pool map or primer remained in the input group. The existing heap debug renderer's FIFO and address arithmetic are outside this ownership change. The source-level names and meaning of the four byte values are not known.

### `live_camera.c` / `som.c`: recover the initialized stream-data boundary

The previous map began `som.c` data at its filename (0x5188). The preceding live-camera preset array at 0x4AA0 ends exactly at 0x5180; the retail `.text` relocations to 0x5180 and 0x5184 are all in the four-function `som.c` group. The next unit, `stcoli.c`, starts its data at 0x5190. MWCC emits the two size words and filename in order under the existing GC/1.3.2 flags. The `som.c` data range now starts at 0x5180 and the code range remains 0x1304C..0x1384C. Four generated block wrappers, the header symbol-renaming macro and three import records were removed; the remaining live-camera import is not claimed as native data.

GFZE01 selects the direct `som.c` source: four function extents, all 2,048 text bytes, all 104 text relocations and all three data extents match retail. The 14 bytes of initialized data plus two bytes of zero tail padding match the 16-byte retail split. The shortened import `lbl_1_data_4440.c` still matches all 3,392 bytes, 13 extents and 21 relocations. GFZJ01 and GFZP01 keep the existing retail selection. All three region builds and explicit `dtk shasum -c` checks pass 16/16; `fzgx lint` reports zero findings. Shared BSS is unchanged: `live_camera.c` also resets 0x3B28 and 0x3B2C, so `som.c`'s use alone does not determine their original owner. The existing volatile access order and the `fn_1_1304C` return of a local address were not changed.

### `custom_memcard.c` owns two adjacent diagnostic strings

GFZE01 retail has exactly two HA/LO pairs into `.data` 0x41928..0x41940: `fn_1_13198C` references the six-byte `NULL\n` string at 0x41928, and `fn_1_132774` references the 16-byte Shift-JIS format string at 0x41930. The two bytes between them are zero alignment padding. Two aligned character arrays emit all 24 bytes in retail order, replacing the standalone `lbl_1_data_41928.c` import and the raw byte initializer and section pragma for `lbl_1_data_41930`. The neighboring imports are unchanged.

The USA MWCC object matches all 16 function extents, 8,204 text bytes, 24 linked data bytes, both string extents and all 567 text relocations. Japan and PAL retain retail selection; all three regions pass 16/16 hashes and `fzgx lint` reports zero findings. The existing pool fixups and BSS layout primer remain: removing the primer in a separate probe moved the 6,144-byte entry array from BSS offset 0x140 to 0, changed 23 text bytes and renumbered both double literals. Equal BSS size alone does not preserve the interior bindings; the probe was not integrated.

### `ord_tbl.c` and `frustum.c` build directly as separate TUs

The existing USA split boundary at text 0x549F4 is also a boundary in `.rodata` (0x2880) and `.bss` (0x6C710). Kept both TUs separate and retained their GC/2.5 profile. Each already owned its constants and typed BSS; the change removes two generated source paths and 20 block wrappers without editing any function body or changing ownership ranges.

The direct USA objects match retail: `ord_tbl.c` has 13 function extents, 1,840 text bytes, 16 read-only bytes and 53 text relocations; `frustum.c` has seven function extents, 1,828 text bytes, 40 read-only bytes and 58 text relocations. The 32 KiB ordering-table array and the 132-byte saved frustum match their retail symbol extents; the frustum split includes four additional bytes of BSS alignment padding. Japan and PAL retain retail selection. All three regions pass 16/16 hashes and `fzgx lint` reports zero findings. This does not resolve the shared work-block type, which both sources still describe through partial views.

### `shadowmap.c` builds directly with its original section ranges

Retail allocation and release paths reference the `shadowmap.c` filename at `.data` 0x1C660. The direct GC/1.3.2 object keeps the existing text range 0x5672C..0x57714, all 160 read-only bytes at 0x28B0..0x2950, and the 12-byte filename plus four alignment bytes at 0x1C660..0x1C670. All seven USA function extents, 4,072 text bytes, and 157 text relocations match retail. Retired seven block wrappers and the generated source path without changing function bodies. Japan and PAL still select retail; all three regions pass 16/16 hashes and `fzgx lint` reports zero findings.

The `fn_1_5745C` devices remain. Removing only the `opt_common_subs` pragma pair changes 13 text bytes. Replacing only the forced camera-pointer read with an ordinary read changes six text bytes; using a natural local pointer or passing the global pointer directly to the inline vector setter each changes two instruction words. These are separate failed probes, not evidence of original `volatile` or per-function compiler settings.

### `driver_b.c` builds directly and keeps its debug draw type private

Preserved the existing boundaries between `driver.c`, `driver_b.c`, and `memcard.c`. All 22 USA retail relocation records targeting the 48-byte debug draw object at `.bss` 0x71690 originate within `driver_b.c`'s text range (0xA9868..0xAA590). Removed the unused, incompatible declaration from `driver.h`; `driver_b.c` retains its typed definition and the existing symbol binding. The source now compiles directly, without seven generated block wrappers.

The direct GC/2.5 object matches seven function extents, 3,368 text bytes, 64 read-only bytes, the full 48-byte BSS object, and 113 text relocations. A probe removing both same-type casts from the debug draw accesses makes the text eight bytes shorter and shifts later functions, so those expressions are unchanged; the probe does not establish the original spelling. Japan and PAL still select retail. All three builds pass 16/16 hashes and `fzgx lint` reports zero findings.

### `emblem.c` and `emblem_canvas.c` build directly at 0x146C0

The USA `customize` REL's `emblem.c` filename is at `.data` 0x3574; all 12 HA/LO pairs that refer to it are in the editor range 0x1307C..0x146C0. The eight canvas functions at 0x146C0..0x1552C refer to a separate BSS group starting at 0xA23D8; neither range directly references the other's BSS. The one-object GC/1.3.2 probe (with stock inline settings and again with automatic inlining disabled) used the earlier BSS base in `fn_3_14778`: four store displacements changed and the first canvas object started four bytes earlier than retail. This supports keeping the existing object boundary. `emblem_canvas.c` is a descriptive name; the original canvas filename is not known.

The two objects now compile directly with the same GC/1.3.2 flags, sharing only the color type. Removed all 32 block wrappers and both generated source paths without introducing pool remaps. The compiled objects match all 32 function extents, 9,392 text bytes, 418 text and 60 data relocations, initialized sections and BSS extents after retail alignment padding. Both match their pre-change compiler objects as well. Japan and PAL retain retail selection. All three regional builds and explicit hash checks pass 16/16; `fzgx lint` reports zero findings.

### The four `bg_san` TUs build directly

The four independently emitted float pools discussed above start at `.rodata` 0x6490, 0x6628, 0x6638 and 0x66D0. Kept their existing text and data boundaries and GC/1.3.2 settings. `bg_san.c`, `bg_san_b.c`, `bg_san_c.c` and `bg_san_d.c` now compile directly, without 73 generated block wrappers or four generated source paths. No function bodies, pool bindings, or existing optimizer workarounds were changed.

USA MWCC objects match all 73 function extents, 665 text relocations, initialized section bytes, and BSS extents against retail, accounting only for the measured zero tail alignment. All four objects also matched their previous generated compiler inputs in a scratch probe. Japan and PAL retain retail selection. All three regions build and pass 16/16 hashes; `fzgx lint` reports zero findings.

Three separate whole-file probes stopped before object comparison: `emb_memcard.c` has conflicting struct and array declarations of `lbl_3_bss_7ED58`; `mpv_vlc.c` disagrees on the signedness of `lbl_12_bss_63B0`; `option/_prolog.c` declares `lbl_1_bss_9F8` through distinct pad types. These probes did not change those sources or close their boundaries.

### `background_b.c` builds directly as mixed C and assembly

The C curve evaluator and evidenced CodeWarrior assembly function now build directly from `background_b.c` under the existing GC/1.3.2 profile. The existing text range 0x9DDA8..0x9E14C and read-only range 0x42A0..0x42C0 are unchanged. Both function extents, all 932 text bytes and both relocations match retail; the 28 emitted read-only bytes plus four zero alignment bytes also match. No assembly or approval changed. Japan and PAL keep retail selection. All three regions pass 16/16 hashes and `fzgx lint` reports zero findings.

An `mpv_vlc.c` follow-up in scratch reconciled the table declarations and scoped the propagation pragma. The full source then compiled, but stock inlining expanded `fn_12_10F3C` from 556 to 4,180 bytes. Disabling automatic inlining restored the length and all other function bytes but left that initializer different. The probe still used the BSS primer and did not transfer data ownership, so it was not integrated.

### `avline.c` builds directly in USA and Japan

Kept the existing `avline.c` boundaries and compiler profile, removing 15 block wrappers and the generated input path. Both USA and Japan select and link the direct source object. Both objects match all 15 function extents, 3,480 text bytes, 139 text relocations and the initialized and zero-fill data, including three bytes of `.data` tail padding and two bytes of `.bss` tail padding. PAL retains retail selection. All three regions pass 16/16 hashes and `fzgx lint` reports zero findings.

The adjacent `car_test.c` probe was not retained. Its direct object matched the existing generated compiler object in USA and Japan, but both compiler objects have 11,124 text bytes and 463 text relocations versus 10,584 bytes and 442 relocations in the retail split. The prior full hash results therefore do not demonstrate whole-object fidelity for this TU; investigate the extra text before removing the generated path.

Follow-up at base `b301dd55e`: the difference is entirely in the existing out-of-line copies of `disp_model_info` (360 bytes) and `disp_tex_info` (180 bytes). No surviving relocation targets their ranges. In USA and Japan, direct GC/1.3.2 builds now replace the generated path, preserving every allocated section and relocation of the old object. The retail comparison verifies nine function extents, 10,584 instruction bytes, and 468 resolved relocations (442 text, 14 read-only data, 12 initialized data) per region. The `.rodata`, `.data`, and `.bss` split tails are four, two, and four bytes, respectively. The TU ranges, source, assembly and compiler settings are unchanged. PAL retains retail selection; all 48 regional DTK hash checks passed and lint reported zero findings.

### `editor.c` and `editor_b.c` build directly in USA

Kept the existing object boundary at text 0x17098, `.rodata` 0x5F0, `.data` 0x35C0 and `.bss` 0xA2410. The first object contains the `editor.c` allocation/free filename, and each direct GC/2.5 object independently matches its retail range. Removed two generated source paths and 18 block wrappers without changing function bodies or adding pool remaps. The descriptive `editor_b.c` name and the existing `editor.c` optimization override are unchanged; this does not establish the original name or flags of either range beyond the filename evidence.

USA matches all 18 function extents, 12,368 text bytes, 443 text relocations, and the read-only, initialized, and BSS layouts including retail tail alignment. Both direct objects equal the corresponding previous compiler objects after normalizing compiler-local names. Japan and PAL retain retail selection. All three builds and explicit retail hash checks passed 16/16; `fzgx lint` reported zero findings.

### Sofdec `mps_dec.c`, `mps_get.c`, and `mps_lib.c` build directly

Removed three generated source paths and 17 block wrappers without changing function bodies, compiler flags, or section ownership. The direct GC/1.3.2 objects match the previous compiler objects and retail in USA, Japan, and PAL: 17 function extents and 39 text relocations per region, with the existing eight-byte `mps_lib.c` BSS range intact. All three regional builds and explicit hash checks passed 16/16; `fzgx lint` reported zero findings.

This closes the generated inputs, not the inferred TU map. The neighboring direct object beginning at 0x670C crosses the map's provisional decoder/getter boundary at 0x67A4. The object beginning at 0x6ECC also contains functions after the map's `mps_lib.c` boundary at 0x6FEC. Neither neighbor was split or reassigned without independent ownership evidence.

### Four Sofdec MPV sources build directly in all regions

`mpv_dec.c`, `mpv_err.c`, `mpv_get.c`, and `mpv_lib.c` replace four generated source paths and 23 block wrappers. Their existing text ranges and the 24-byte `mpv_err.c` BSS range are unchanged. The direct MWCC objects match their previous compiler objects and retail in USA, Japan, and PAL: 23 function extents and 119 text relocations per region, with matching section payloads and BSS extents. All three regions passed 16/16 retail hashes and `fzgx lint` reported zero findings.

The `mpv_lib.c` conversion covers its existing 0xCAB4..0xD0B8 split, not the inferred TU map's full range through 0xD42C. Existing optimizer overrides in `mpv_dec.c` are unchanged; direct compilation does not establish their original provenance.

### Sofdec `mps_get.c`: restore the complete mapped getter object

The ordered Sofdec map places `fn_12_683C` first in `mps_get.c`. It
uses the same checked-copy convention as the getters that follow it;
the preceding two functions instead classify stream start codes and
own one jump table each. Move the getter to `mps_get.c` using its existing
result type and the measured offset `0xA0`. Its six mapped functions
now build as one ordinary C object. USA, Japan and PAL all reproduce
596 text bytes and eight relocation tuples exactly, and pass 16/16 hashes.

The preceding two classifiers stay together for now. A full three-way
recut matched individual text sizes but MWCC aligned the standalone
second jump table to eight bytes at retail `.data + 0x4C`, where only
four-byte alignment is possible without shifting the table. The trial
failed the PAL REL hash. Keep their original joint `.data 0x30..0x68`
split rather than forcing the compiler or changing linker behavior.

### Three more Sofdec sources build directly in all regions

`sfx_alp.c`, `mpv_cmc.c`, and `uty_tmr.c` replace three generated source paths and 15 block wrappers, retaining their GC/1.3.2 settings and existing splits. The previous compiler objects and retail agree with the direct objects in USA, Japan, and PAL: 15 function extents, 820 text bytes, 21 text relocations, and the 168-byte `sfx_alp.c` BSS range per region. All three builds passed 16/16 retail hashes, with zero `fzgx lint` findings.

Two additional USA probes reproduced the generated objects but not the retail text extents: `sfx_zmv.c` emits 6,156 bytes against 4,944 retail, and `dct_fsri.c` emits 2,840 against 2,504. Neither was converted. These are pre-existing differences, not proof that deleting the wrappers changed code generation.

### `sfx_zmv.c` and `dct_fsri.c` build directly in all regions

The follow-up at base `da14c6576` resolves the raw-object size concern above. The extra `.text` is precisely three local out-of-line helpers already emitted by the generated builds: `sfxz_MakeZ32Tbl` (604 bytes), `sfxz_MakeZ16Tbl` (608 bytes), and `dctFsriInitTbl` (336 bytes). They have no references from the retail functions and do not survive the retail link. Comparing by surviving function and normalizing relocations to retail section coordinates verifies all 21 function extents, 7,448 text bytes, and 91 text relocations per region. The direct objects also match the prior generated objects in all allocated sections and all relocations. The `sfx_zmv` retail split includes one read-only tail byte and four BSS tail bytes beyond its native object.

Both source paths now bypass generation using the existing Sofdec TU map and unchanged split ranges and compiler settings (GC/1.3.2 and GC/2.7 respectively). The now-unused block comments remain in source. Existing compiler directives, data ownership and the evidenced `fn_12_52E8` assembly are unchanged; this verifies direct builds, not device-free source. USA, PAL and Japan each passed 16 independent DTK hashes, and `fzgx lint` reported zero findings.

### The 35-function Sofdec header parser builds directly in all regions

At base `04f978d80`, the existing CRI Sofdec TU map places `sfh_main.c` at movie-module `.text 0x30BF8..0x332DC`, with `.rodata 0x10A8..0x1100`, `.data 0xD10..0xD38`, and `.bss 0x1B758..0x1B770`. Build the existing file directly instead of generating `sfh_main/fn_12_30BF8.c`, retaining those ranges, the GC/1.3.2 compiler profile, and all source bodies.

In USA, PAL and Japan the direct object matches all allocated sections and relocations of the generated object. Against each retail split, the 35 surviving functions match all 9,956 instruction bytes, 27 resolved text relocations, and nine initialized-data relocations. The 16-byte local MWCC copy of `sfh_is_free` is unreferenced and absent from retail; the read-only, initialized-data and BSS tails are three, four and four bytes respectively. All 48 independent DTK checks passed, with zero lint findings. This removes a generated build input; it does not move ownership, change assembly, or retire compiler devices.

### `light.c`, `enemy_ctrl_c.c`, and `ranking_b.c` build directly in USA

Removed three generated source paths and 34 block wrappers, retaining all existing GC/1.3.2 settings, storage ownership and split boundaries. The direct compiler objects match both their previous generated builds and the corresponding retail splits: 34 function extents, 7,780 text bytes, 315 text relocations, 103 initialized-data relocations, and section bytes and BSS extents with the measured tail alignment. Japan and PAL still select retail. All three builds and explicit retail hash checks passed 16/16; `fzgx lint` reported zero findings.

These conversions do not establish the original filenames for `enemy_ctrl_c.c` and `ranking_b.c` or resolve the discrepancy between the wider heuristic `ranking_b.c` data range and its verified split. `alloc.c` also passed a USA direct-object baseline probe but was left untouched because another worktree contains changes to the file.

### Four more `main_rel` translation units build directly

Converted `game_b.c`, `bg_tow.c`, `prog.c`, and `prog_b.c` without moving any split boundaries or changing code, assembly, compiler settings, or data ownership. Removed four generated source paths and 55 block wrappers. The USA objects match their previous generated objects and retail: 55 function extents, 510 text relocations and 68 data/read-only relocations, including the pointer-rich `prog.c` literal pool. Section contents and BSS extents agree after the measured tail alignment. Japan and PAL both retain and match the eight-function `prog_b.c` source object; the other three remain USA-only. All three regional builds and hash sets passed 16/16; `fzgx lint` reported zero findings.

This pass does not establish original filenames for the descriptive `_b` units. `motasglist.c` was skipped because upstream PR #22 touches its source and adds a unit mapped to it.

### Six more sources bypass generated TU inputs

`sud_lib.c`, `mpv_cdec.c`, `sfd_hds.c`, `sfd_lib.c`, and `relocation.c` compile directly in USA, Japan and PAL, with 41 function extents and 154 text relocations verified per region. `story_mode_b.c` compiles directly in USA only, with seven function extents, 249 text relocations, and 60 initialized-data relocations verified. In each matching region, the GC/1.3.2 objects match their previous generated builds and their extracted retail sections, including the four zero tail bytes in the `sfd_lib.c` read-only split.

Removed six generated source paths and 48 block wrappers without changing ownership, code, or compiler flags. Japan and PAL retain retail selection for `story_mode_b.c`; its original filename is still unknown. All three builds and retail hash sets passed 16/16; `fzgx lint` reported zero findings. `cftfx.c` and `operation_b.c` were excluded because other worktrees contain changes to them.

### `burner.c`, `mdlload.c`, and `rep_memcard.c` build directly in USA

Removed three generated inputs and 79 block wrappers without moving split boundaries or changing bodies, section ownership, or GC/1.3.2 flags. The direct objects match both their previous compiler objects and the extracted retail splits: 79 function extents, 21,640 text bytes, 735 text relocations, and 27 initialized-data relocations. Initialized bytes and BSS extents agree, including the measured tail alignment. Japan and PAL still select retail; all three builds and retail hash sets passed 16/16, with zero `fzgx lint` findings.

Three other direct-source probes reproduced their generated objects, but their text exceeded the retail extents: option `name_entry.c` by 396 bytes, sel `name_entry.c` by 608 bytes, and `replay_mode.c` by 132 bytes. They were not integrated; the extra code needs to be identified before those units count as whole-object matches.

### `objput.c` builds directly in USA without losing regional source

Removed the generated path and 43 block wrappers for the USA GC/2.5 object, without changing its text or data boundaries. The direct object matches its previous compiler object and the retail split: 43 function extents, 5,652 text bytes, 362 text relocations, and the read-only, initialized, and BSS sections (including seven zero tail bytes in the initialized split). Japan and PAL still select `regional/objput.c` for their existing five-function range; both objects match retail, including all 15 relocations each. All three regions passed 16/16 retail hashes; `fzgx lint` reported zero findings.

Direct probes for `enemy_ctrl_b.c` and `rob.c` reproduced their previous compiler objects but exceeded the USA retail text extents by 204 and 416 bytes respectively. Neither was converted. `ranking_d.c` was excluded because another worktree has changes to it.

Follow-up at base `93ed515da`: both units now compile directly in USA. The extra text is entirely unreferenced out-of-line copies: `fn_1_D0428_course_name` (204 bytes) in `enemy_ctrl_b.c`, and `rob_open_lip` (132), `rob_set_blink_wait` (120), and `rob_load_coin_models` (164) in `rob.c`. The direct objects reproduce the generated objects' allocated sections and relocations. Against retail, all 105 function extents, 80,668 text bytes, 3,570 text relocations, 20 read-only-data relocations and 1,485 initialized-data relocations match after translating to retail coordinates. The two unreferenced weak `sqrtf` constants account for the 16-byte `enemy_ctrl_b.c` read-only prefix; section tails and native BSS were checked separately.

The existing TU map, split extents, MWCC profiles, source and assembly are unchanged. PAL and Japan retain retail selection. All three builds and 48 independent DTK hash checks passed; lint reported zero findings. No pool remaps, primers, or compiler directives were retired.

### The 246-function `car.c` builds directly in USA

At base `e4c749373`, the retail TU map and accepted split agree on `.text 0x7EB8C..0x8E4A4` and `.data 0x1F1D8..0x209C0`. The build now compiles `car.c` directly with the same GC/1.3.2 settings, including `-inline on,noauto`, and retains the existing `.rodata` and `.bss` ranges. The generated input `car/fn_1_7EB8C.c` is no longer needed.

The direct and previous generated MWCC objects have identical allocated sections and relocations. The USA retail comparison verifies 246 function extents, 63,768 text bytes, 2,077 text relocations, 260 read-only-data relocations, and 299 initialized-data relocations. The four literal-order helpers and `depth_fade_far` account for 156 extra unreferenced text bytes in both MWCC objects. The source bodies, compiler devices, assembly and data ownership are unchanged; in particular, the literal-order devices remain open. PAL and Japan retain retail selection, all 48 regional DTK hashes passed, and lint reported zero findings.

### `effect.c` and `game.c` build directly in USA

At base `e181f86f5`, the existing TU map and retail split agree on the two text ranges: `effect.c` at `0x584AC..0x680F8` (190 functions), and `game.c` at `0x2C768..0x40F54` (158 functions). Both now build from their tracked sources with unchanged GC/1.3.2 profiles and unchanged text, read-only data, initialized data, and BSS ownership. PAL and Japan still select retail for these units.

The direct MWCC objects match the generated baselines in every allocated section and relocation. After accounting for 4,480 bytes in 19 out-of-line `game.c` helpers absent from retail, all 348 retail function extents, 148,536 instruction bytes, and 5,366 resolved relocations match. Section comparison also accounted for four read-only and four BSS tail bytes in `effect.c` and seven initialized-data tail bytes in `game.c`. All three regional builds, 48 independent DTK hashes, and lint passed. No assembly or compiler-device changes were made. The effect TU's candidate data anchor in the TU map is not its verified owned data range; this build change does not resolve that discrepancy.

### `sprite.c` and `sel_static_disp_b.c` build directly in USA

At base `37de97c18`, the two TUs now build directly with their existing GC/2.5 profile (`-fp_contract off`). Both retain the accepted split ranges and ownership. The map's `sprite.c` data observation stops at `0x1C650`; its start (`0x1C500`) and the neighboring range remain as previously verified, not reassigned. PAL and Japan retain retail coverage.

The direct objects match the generated baselines in every allocated section and relocation. All 133 surviving retail functions, 58,684 instruction bytes and 2,329 resolved relocations match. Six out-of-line local helpers account for all 980 extra MWCC text bytes; none is a surviving relocation target. Section checks account for the eight-byte `sprite.c` BSS tail (`gap_05_00064708_bss`) and the verified zero tails in initialized sections. All three regional builds and 48 independent DTK checks passed, with zero lint findings. No source bodies, assembly, pool maps, primers or compiler devices changed; the original filename of `sel_static_disp_b.c` was not established by this conversion.

### The two collision TUs build from their tracked sources in USA

At base `6bc1c2a9a`, `coli.c` and `coli_b.c` replace two generated inputs at the existing USA text boundary `0x2277C`. GC/1.3.2, split extents, source bodies, and the three existing literal bindings remain unchanged. The direct objects reproduce the previous pooled objects in every allocated section and relocation. Normalized retail comparison verifies 112 function extents and 1,802 relocations (1,715 text and 87 data), including the definitions of the aliases exported by the pool step. PAL and Japan retain retail selection. The three regional builds, all 48 independent DTK hashes, and lint passed.

The attempted retirement of `coli_b.c`'s `@60` binding did not land. Plain `0.0f` resolves to the correct local literal but changes register selection and scheduling around the vector reset in `fn_1_25A14`; putting the initializer before the immediately preceding loop also failed the USA `main.rel` hash. The matched source and binding remain. Direct compilation here removes source generation, not the post-compile pool step.

### `bg_aur.c` takes its retail boundary and builds whole in all regions

`bg_aur.c` now spans `.text` 0x150500..0x151AF0 (19 functions), `.rodata` 0xCF40..0xD048 and `.data` 0x463C8..0x46408, as one direct GC/1.3.2 unit with `-fp_contract off`. Previously this file held 0x15176C..0x153988. Eight functions came from `sel_static_disp_c.c`'s 0x14FDAC unit, and eleven came from its 0x1507C4, 0x150D3C, 0x150ED0, 0x151054 and 0x151668 units. Most of that code sat behind pool maps and `.fzgxpool` primers.

Evidence for the boundary:
- The retail background handler table `lbl_1_data_2A9B8` (.data 0x2ADEC..0x2AE0C) lists 150500, 150518, 150570, 1505B4, 150574, 150608, 150650, 151764 and 15176C.
- The decoded `bl` graph shows that 150654..151668 are called only from those functions.
- 15176C's assert strings name `bg_aur.c` in `.data` 0x463C8.
- The unit reproduces the pool and strings that the removed `lbl_1_rodata_9828`/`lbl_1_data_46300` data units used to own.
- fn_1_150464, called from fn_1_7F3AC/7F658, stays in `sel_static_disp_c.c`.

The previous `bg_aur.c` keeps its blocks as `bg_aur_b.c` (0x151AF0..0x153988; name unknown).

Retired:
- Three pool-mapped code units (1,605 -> 1,604 units; pool maps 437 -> 434).
- Five `.fzgxpool` primer functions.
- The 15176C unit's pool map.
- The CF40..D048 and 463C8..46408 slices of two data units.
- 36 ledger unit paths, now pointing at `bg_aur.c`/`bg_aur_b/`.

The bodies are hand-typed: work, light, elevator and point structs instead of byte-offset views. The levers that matched them were:
- indexed `elevs[i]` and `timer[i]` instead of pointer walks;
- a ternary clamp;
- a float tested as a flag;
- an unrolled three-axis loop.

Added one marked device: `bg_aur_stripped`, listed in `strip_allow.txt`. It holds the 22 literals at `.rodata` 0xCFC8..0xD028 that no function reads in USA or PAL; these come from code retail stripped. Its double must be exactly `307.199951171875`. A nearby `307.19999694824219` changed one byte of the REL.

Regional coverage grew. Japan and PAL had matched 7 of these functions through the old 0x150D3C unit; they now link `bg_aur.o` for all 19. `tools/region_config.py` refused the unit because it never places 4-byte `blr` functions (`.text: 2 unnamed functions and bytes differ`). fn_1_150570 and fn_1_150650 were therefore added to `config/{GFZJ01,GFZP01}/main_rel/symbols.txt` by hand, after checking both regions hold `blr` at the neighbour-derived addresses. A rerun of `region_config.py` without `--units` would drop them.

Verification:
- The direct object matched retail per function in USA, Japan and PAL.
- All three builds and `dtk shasum` passed 16/16. The REL hash covers relocations: the USA object has 97 text relocations, 95 of which match the retail split; the other 2 load the stripped stub's literals.
- `fzgx lint` reported zero findings.

Uncertain:
- fn_1_151AF0 has no data references and is called from bg_common's fn_1_106CAC. It could be the last function of `bg_aur.c` instead of the first of `bg_aur_b.c`.
- The stripped code's body is unknown.
- The field names are descriptive (`type45`, `range6_min`, ...), not original.

### `effect_car.c` builds whole and owns its literal pool

`effect_car.c` (`fn_1_680F8`..`fn_1_723E0`, 37 functions) is now one direct GC/1.3.2 unit with the module's default flags (`fp_contract` on, `-inline auto`). It owns `.text 0x680F8..0x72648`, `.rodata 0x2D70..0x3180`, `.data 0x1D8A8..0x1D960` and `.bss 0x6C878..0x6C8D8`. Before this change it was 18 block units. Every one carried a pool map, and the file held 70 `.fzgxpool` primer functions and 76 `fzgx_pool_table` objects. Its literals came from the data unit `lbl_1_rodata_2D70` (0x2D70..0x33A8).

Evidence for the ranges:
- `.text` is the existing 37-function mapping and is unchanged.
- `.rodata`: every slot from 0x2D70 to 0x317C is read only by these functions or is unread. Reader lists come from following each function's pool base register.
- The whole-TU compile reproduces those 0x40C bytes in retail order with native float literals.
- 0x317C..0x3180 is zero alignment for the next unit, which `data_split.py` now starts at `lbl_1_rodata_3180` (align 8).
- `.data` ends at 0x1D960, where the matched `screen_effect` unit (`fn_1_727BC`) begins. `tus.json` had both files meeting at 0x1DAC0; both are corrected.

Retired:
- 18 pool maps (434 -> 416). Units fell 1,604 -> 1,587.
- Every primer, pool table and `fzgx_` name in the file. This includes the `fzgx_obj_lbl_1_bss_38458` copy: the unit now references the real `lbl_1_bss_38458`, which belongs to another TU.
- The `lbl_1_rodata_2D70` import records `lbl_1_rodata_2D70` and `lbl_1_rodata_314C`.
- 37 ledger unit paths, which now point at `effect_car.c`.

Source changes that matched the remaining bodies:
- Native literals replace pool reads. The lifter's byte-offset `F(0xNN)`/`D(0xNN)` macros are expanded into literals.
- A repeated value in the retail pool means an aggregate initializer, because MWCC deduplicates scalars within a TU but not aggregate initializers:
  - `fn_1_6C87C`, `fn_1_7099C` and `fn_1_6DD68` use block-local `{0.0f, 0.1f, …}` vectors.
  - `fn_1_6ED40` uses a local `static const` initializer.
  - `fn_1_6F404` uses `{0.0f, 0.4f, 1.0f}`.
  - `fn_1_72318` uses an `EffectWorkVec` with `{0.0f, 5.0f, 0.0f}`. A `Vec3` struct copy grew the frame by 12 bytes.
- `fn_1_6DD68` and `fn_1_6F404` use a ternary clamp that repeats its argument. It creates the bounds before the argument's constants; an inline clamp or an if-chain creates the argument first.
- `fn_1_7099C` keeps 0.4f in an `f32` local. Mixed with a double, a literal is folded to `(f64)0.4f` in the pool, but retail loads an `f32` and widens it.

Unchanged: the per-block pragma devices of `fn_1_6E62C` (5 functions) and `fn_1_71768` (2 functions) still cover their whole former unit. A `reset` now ends each one before the next unit's first function (`fn_1_6F90C`, `fn_1_71D0C`), as the per-block build implied. Each of the 14 pragma devices was removed individually at TU scope, and each removal still breaks its function (4 to 287 differing rows).

Literal-order laws measured with GC/1.3.2 probes:
- `+` and `*` create the right operand's constants first.
- `-` creates them left to right.
- Separate statements create them in source order.
- A fused `a*b+c` still creates the addend first.
- A `(f32)` cast on a product blocks fusion.
- Named file-scope `static const` objects are emitted where they are defined. Local initializers are emitted at their first use.

Added 10 marked devices, all listed in `strip_allow.txt`:
- `effect_car_stripped_0` to `effect_car_stripped_7` hold the unread literals of eight `.rodata` runs in retail order. Each sits at the source position that the retail pool order implies.
- `effect_car_order_6AF70` and `effect_car_order_6B8A4` created the first new literals of those two functions in retail order.
  **Removed 2026-12-12:** these literals come from the out-of-line copies of small `static` helpers that `-inline auto` inlines
  (slide, trail length, trail count and life time for `fn_1_6AF70`; limit and size for `fn_1_6B8A4`). Within one function the
  pool order and the register order are always the same, so a difference between them means such a helper.
- The file's device count goes from 19 to 29.

Regions: the unit stays USA-only, as its 18 predecessors were. `region_config.py --units rel/main_rel/effect_car.c` refuses it for Japan (`.text: symbols move apart`), so Japan and PAL keep their retail objects.

Verification:
- The whole-TU object matched retail per function and in `.rodata`.
- All three builds and explicit `dtk shasum -c` passed 16/16. The link uses `build/GFZE01/src/rel/main_rel/effect_car.o`, and the REL hash covers every relocation.
- The strip check lists exactly the 10 devices.
- `fzgx lint` reported zero findings.

Uncertain:
- The bodies of the eight stripped functions are unknown.
- The source shape that gives the coupled order in `fn_1_6AF70`/`fn_1_6B8A4` is unknown; possibly a macro or a different expression tree.
- Why Japan's `.text` diverges was not traced.
- Field and helper names are descriptive.

### `bg_for.c` is the spotlight group; its other functions belong to `phys.c`

`bg_for.c` now holds only `fn_1_DCBF4`, `fn_1_DCE60`, `fn_1_DCED0` and `fn_1_DCF54` (`.text 0xDCBF4..0xDCFA4`). It is a direct GC/1.3.2 unit owning:
- `.rodata 0x6750..0x6780`;
- `.data 0x3DC78..0x3DC98`: the `"bg_for.c"` / `"SPOT LIGHT OVER!"` strings of `fn_1_DCBF4`'s `OSPanic` calls;
- `.bss 0x7ADE8..0x7AE88`: the camera that `fn_1_DCF54` writes.

The file is 126 lines of plain C, with no blocks, pool map or primer. The other 15 functions of the old mapping (`fn_1_DCFA4`..`fn_1_E1A00`, `.text 0xDCFA4..0xE1C10`) moved to the head of `phys.c`. The phys TU now spans `.text 0xDCFA4..0xE9680` (82 functions) and starts its `.data` at 0x3DC98.

Evidence:
- **Pool base.** MWCC addresses a TU's pooled literals through one base: the TU's `.rodata` start. This was checked on `effect_car.c`, `bg_aur.c`, `camera_c.c`, `get_line.c`, `replay.c` and `enemy_ctrl.c`, whose lowest in-range HA target is always their split start.
  - `fn_1_DCE60` loads from base 0x6750.
  - Every pool reader from `fn_1_DCFA4` to `fn_1_E95B4` uses base 0x6780. That covers the old `bg_for.c` functions and all of `phys.c`.
  - The next TU (`fn_1_EA314`..) uses base 0x6B60.
  - phys functions read slots that the old bg_for functions created first: -1 at 0x6780, 0.25, 5.0 at 0x67A4, and 1.0 at 0x67A8.
  - Repeated values in the pool are aggregate initializers within single functions, or distinct doubles.
- **Data.** The PYLON/FLAG0/ROCK/SROCK/COIN/ETANK name table at 0x3DC98 is read by `fn_1_E1E9C`, `fn_1_E4A38`, `fn_1_E7524` and `fn_1_E8938`. `fn_1_E1A00`'s `.data` (0x3DCE0..0x3DDA8) lies between that table and the phys data at 0x3DDA8, which `fn_1_E3324` reads.

Method:
- The 6-function `fn_1_DCBF4` unit was cut at `fn_1_DCFA4`.
- Each moved multi-block unit first became `noprologue`, with only the old `bg_for.c` declarations its blocks name. Each pruned unit compiled to an identical object.
- `fzgx tutruth rel/main_rel/phys.c` then reconciled 7 of those units with the phys prologue. It also re-keyed renumbered `@N` pool keys in `fn_1_E4A38`, `fn_1_E5430` and `fn_1_E7F88`.
- `tutruth` left `fn_1_E2DCC` self-contained because its object differed. The only difference was `@N` numbering: its 43 pool keys were re-keyed by (section, offset, size), and its block is back under the prologue.

Totals:
- `noprologue` blocks of the two files: 22 before, 22 after. `fn_1_DD890`, `fn_1_DE9C4` and `fn_1_DF2A4` keep the flags they had.
- Pool maps are unchanged at 416. Units go 1,587 -> 1,588: the old unit became `bg_for.c` plus `phys/fn_1_DCFA4.c`.

Regions: all of these units were and remain USA-only; Japan and PAL coverage is unchanged.

Verification:
- All three builds and explicit `dtk shasum -c` passed 16/16.
- `fzgx lint` reported zero findings.

Uncertain:
- The phys TU's end at `fn_1_E9680` rests on ghost.c's `.data` references and the 0x6B60 pool, not on a filename string.
- Whether `phys.c` is the original name of the whole 82-function file is not proven. `"phys.c"` sits at `.data 0x3DDB4`, after `fn_1_E1A00`'s table.
- The `phys.c` collapse itself (28 units, 21 pool maps) remains open.

Follow-up declaration cleanup: `fn_1_DD890` reads `lbl_801A66A0` as the same
`u32` object already declared by the TU prologue. The USA symbol map records a
four-byte object; removing the duplicate one-word struct view and using the
scalar directly preserves all linked hashes. The prologue and block also agree
that `lbl_8006DFE8` reads its input: its DOL assembly copies the argument to
`r4` and loads through it. These changes clear the first two whole-file
declaration conflicts, without removing a `noprologue` block or changing a
unit boundary. The formatting callbacks passed to `fn_1_E50F0`, `fn_1_E5164`
and `fn_1_E4A38` now share a typed variadic signature: `fn_1_E5164` compares
the callback with the declared formatting functions, and `fn_1_E4A38` calls it
with string data. This also removes the object-to-function pointer conversion.
`fn_1_DD890` no longer takes the spurious float argument: the value assigned
from it was overwritten before every use, and its callers pass only an object.
The three region builds and hashes remain unchanged. The next whole-file
conflict is the declaration of `fn_1_9E14C`: its definition in `background_c.c`
takes count, key pointer, then time, whereas a phys prologue declaration puts
time first. Reordering the six prologue-based calls to match the definition
compiled but changed the USA REL hash; that experiment was reverted. Objdiff
reported a 96.49% match for `fn_1_E2DCC`: six identical `lfs f1, 0x20(r29)`
loads moved from before the corresponding integer argument loads to after
them. A second variant using a local zero-valued time produced a 94.38% `.text`
match and was also reverted. A byte-matching portable reconstruction of those
calls remains open; changing the interface must not rely on a compiler-diff
device to force the load order.

The shared declarations now allow `fn_1_DD890` to compile under the phys TU
prologue, retiring its `noprologue` isolation. The generated USA unit retains
its GC/1.3.2 profile and matches after rekeying five compiler-local literal
bindings by their measured section locations; the underlying pool targets
are unchanged. Japan and PAL use their prior retail coverage for this unit.
This is one fewer isolated block, not a build-unit or pool-map retirement.
All three regional builds and their sixteen linked hashes pass, with zero lint
findings.

### Customize prologue reconciliation

Ten already-matched blocks now use their existing TU prologues instead of
independent `noprologue` declarations: `fn_3_5070`, `fn_3_5500`, `fn_3_6270`,
`fn_3_6AC4`, and `fn_3_7360` in `_prolog.c`; `fn_3_1C278`, `fn_3_1C8D0`,
and `fn_3_29508` in `toolkit_b.c`; and `fn_3_104C4` and `fn_3_10B68` in
`emb_paste_editor.c`. Their production compiler profiles and ownership are
unchanged. The USA compiler-object comparisons retain all ten retail matches;
the two editor blocks also match the Japan and PAL retail objects. The other
eight units remain USA-only. Five compiler-local pool keys in `fn_3_29508`
were rekeyed by measured object location, without changing their targets.
All three regional linked builds and sixteen hashes pass, with zero lint
findings. No build units, pool mappings, or data imports were retired.

### Title operation declaration reconciliation

`fn_8_6A70` now uses the existing scalar view of `lbl_801A63C0` rather
than a one-field struct. The USA symbol map describes the object as four
bytes; the generated function matches retail in all three regions. This
clears the first whole-file redeclaration conflict in `title/operation.c`,
but does not collapse a unit. Five unused `fn_1_48140` declarations that
disagreed with its `void fn_1_48140(int)` definition in `main_rel/bitmap.c`
were then removed. The five affected USA functions still match retail in
objdiff. Five unused declarations of `fn_8_69D8` that conflicted with its
`void fn_8_69D8(void)` definition were removed from the same blocks, followed
by five unused conflicting declarations of `fn_8_6C50`. The same USA blocks
again match their retail objects. The next whole-file conflict is a duplicated
`fzgx_pool_prime1` scaffolding definition, not a recovered game interface. Its
elimination needs literal-pool and object evidence; no unit was merged.

### SDK declaration pruning

Pruned 111 unused declarations and helpers from twelve standalone CARD and
DVD sources. `decl_prune.py` compiled each original and candidate with the
unit's production settings for its supported regions and compared sections,
relocations and defined symbols before accepting the change. The three linked
regional builds and sixteen hashes pass; lint reports zero findings. This is
declaration cleanup, not a claimed TU merge or a new retail function match.
The pruner now attaches same-line comments to their declarations, preserving
lint annotations on surviving SDK asynchronous state instead of moving them
to the previous declaration or dropping them.

### EXI2 control-pointer type

`lbl_801A6678` is now a native pointer to `EXI2Control`, shared between its
definition and the EXI2 consumer rather than represented by an eight-byte
one-pointer-plus-zero synthetic record. The generated USA object contains a
four-byte `.sdata` symbol and an `R_PPC_ADDR32` relocation to `lbl_801A6398`;
the existing eight-byte split retains its four-byte zero tail. Production
object relocation scans in all three regions found twelve direct references
per region, all from `exi2.c` and all at addend zero. The 17 functions in
that object match their regional retail objects; all three regional builds,
sixteen hashes per region, and lint pass. The obsolete regeneration record
was removed so a future import replay cannot replace the typed pointer. The
data definition is compiled for USA only; Japan and PAL retain their retail
data. The data split and its original TU ownership remain unresolved; this
is type recovery, not a data-unit retirement.

The adjacent `lbl_801A6680` is likewise a native byte pointer, initialized to
`lbl_801A6E18`, instead of a synthetic pointer-plus-zero record. Its consumer
reads and writes a byte through that pointer. The target is now declared as a
byte in `exi2.c` rather than relying on a byte view of a `u32`; MWCC retains
the following `.sbss` symbols at offsets 4 and 8 in all regions. The USA data
object contains a four-byte `.sdata` symbol with an `R_PPC_ADDR32` relocation
to `lbl_801A6E18`; its eight-byte split still reserves the zero tail. Production
relocation scans find five addend-zero references to the pointer in the EXI2
object in each region. All 17 EXI2 functions match each regional retail object,
all three regional builds and their sixteen hashes pass, and lint reports zero
findings. USA builds the pointer definition; Japan and PAL retain retail data.
The old regeneration record was removed, but the data split remains separate.

An ownership probe appended both native definitions after the EXI2 functions
under the USA GC/1.2.5 production profile. The unannotated definitions preserved
the complete `.text` bytes and text relocation tuples, but MWCC placed the
second pointer at `.sdata+4`; retail requires `.sdata+8`. Explicitly aligning
both pointers to eight bytes yielded offsets 0 and 8 with the expected two
relocations and still preserved the code, but the available retail evidence
does not establish that alignment as original source rather than split-induced
placement. The probe was not landed; both data units and their measured split
boundaries remain in place, and the regional retail data fallbacks are intact.

### Movie data-import provenance reconciliation

Two saved import records named standalone sources that no longer exist:
`lbl_12_bss_4E40` is defined as a typed 32-byte callback table by
`mpv_cdec.c`, and `lbl_12_bss_BA0` is defined as a four-byte pointer by
`dct_ver.c`. Their existing USA splits belong to those code units, and each
regional production object defines the corresponding symbol. Removed only the
two obsolete regeneration records; this does not transfer data, create new
function matches, or retire units. The neighboring `lbl_12_bss_4E78` import
and its related records are unchanged.

The same audit found three saved rumble imports still pointing to the removed
`rel/main_rel/data/lbl_1_bss_7F028.c`: `lbl_1_bss_7F02C`, `lbl_1_bss_7F03C`,
and `lbl_1_bss_7F04C`. The existing USA `rumble.c` object defines them at
`.bss` offsets 4, 20 and 36 with sizes 16, 16 and 4 respectively, within its
already-owned `0x7F028..0x7F050` split. All eight USA functions match the
retail object; Japan and PAL retain retail coverage for this unit. Removed the
three obsolete import records only; no data or build unit moved in this batch.
All three regional builds and sixteen hashes pass, with zero lint findings.

### `spline.c` was three TUs: `spline.c`, `spline_b.c`, `spline_c.c`

The 133-function mapping `fn_1_F4F08`..`fn_1_FA69C` is now three files. `fn_1_F4E3C`, previously listed under `replay.c` in `tus.json` though already linked in a spline unit, joins `spline.c`.

| File | `.text` | Functions | `.rodata` | `.data` | `.bss` |
| --- | --- | --- | --- | --- | --- |
| `spline.c` | `0xF4E3C..0xF5B88` | 15 | `0x6D68..0x6D88` | `0x3E8E0..0x3E8F0` | — |
| `spline_b.c` (name unknown) | `0xF5B88..0xF75D8` | 13 | pool `0x6D88..0x6E20` | `0x3E8F0..0x3E910` | `0x7F028..0x7F050` |
| `spline_c.c` (name unknown) | `0xF75D8..0xFA6C0` | 106 | pool from `0x6E20` | `0x3E910..0x3EF90` | from `0x7F050` |

Evidence for each file:
- **`spline.c`:**
  - `fn_1_F4F08` passes the `"spline.c"` string at 0x3E8E0.
  - `fn_1_F4E3C`, `fn_1_F4F08` and `fn_1_F5458` share the single deduplicated 2.0 at 0x6D6C.
- **`spline_b.c`:**
  - `fn_1_F5B88`, `fn_1_F5D94` and `fn_1_F65A0` address their literals through base 0x6D88.
  - `fn_1_F70D0`..`fn_1_F7578` use `.bss` 0x7F028..0x7F03C and `.data` 0x3E8F0.
- **`spline_c.c`:**
  - `fn_1_F75D8` addresses base 0x6E20.
  - `fn_1_F75D8` and later use `.bss` 0x7F050/0x7F0A0/0x7F0C0.
  - `fn_1_FA1D8` reads `.data` 0x3E910 (the story/course/ghost/sound menu strings follow).

Both pool starts are preceded by a zero alignment word (0x6D84, 0x6E1C): a new section starting on its own 8-byte alignment.

Method:
- `unit_split.py` cut the `fn_1_F4F08` unit (it spanned `fn_1_F4E3C`..`fn_1_F5D94`) at `fn_1_F5B88`, deriving each half's pool map from relocations.
- `tu_split_file.py` then moved whole units into `spline_c.c` and `spline_b.c`.
- Prologues were copied unchanged and `noprologue` flags kept (6 in `spline_c.c`).
- Units go 1,588 -> 1,589 and pool maps are unchanged.
- Data ownership is unchanged: the `lbl_1_rodata_6D68`, `lbl_1_data_3E8E0`/`3E910` and `lbl_1_bss_7F028`/`7F050`/`7F0A0`/`7F0C0` imports still own those bytes.

Per-function regional coverage is identical for all 163 replay/spline functions. Japan and PAL still build 6 and 9 `spline_c` units from source.

Verification:
- All three builds and `dtk shasum -c` passed 16/16.
- `fzgx lint` reported zero findings.

Uncertain:
- The original names of `spline_b.c` and `spline_c.c` are unknown.
- Each copied prologue still carries the other files' externs.
- `spline_c.c` is the largest of the three (106 functions, many small accessors on `lbl_1_bss_7F0C0`/`lbl_1_bss_84420`). It could hide a further cut that only a data-free scan can't see.

### `spline.c`, `spline_b.c` and `rumble.c` build whole at their retail boundaries

Handler-table, pool-base, `.data` and `.bss` evidence split the 28-function range `0xF4E3C..0xF75D8` into three direct USA `GC/1.3.2` translation units that own all of their `.rodata`, `.data` and `.bss`:

| File | `.text` | Functions | `.rodata` | `.data` | `.bss` | Flags |
| --- | --- | ---: | --- | --- | --- | --- |
| `spline.c` | `0xF4E3C..0xF5AAC` | 8 | `0x6D68..0x6D88` | `0x3E8E0..0x3E8F0` | — | `-fp_contract off -pool off` |
| `spline_b.c` (name unknown) | `0xF5AAC..0xF70D0` | 12 | `0x6D88..0x6E20` | — | — | default |
| `rumble.c` (name unproven; `"RumbleMain"` in `game.c`) | `0xF70D0..0xF75D8` | 8 | — | `0x3E8F0..0x3E910` | `0x7F028..0x7F050` | default |

Boundary evidence:
- **`spline.c`** (`fn_1_F4E3C`..`fn_1_F5A2C`): cubic spline and quaternion math, emitting `"spline.c"` at `.data 0x3E8E0` and its 7 float literals (`3.0f, 2.0f, 0.0f, 1.0f, -4.0f, -0.95f, 0.95f`) at `.rodata 0x6D68..0x6D88` natively. Retires `#pragma fp_contract off` in `fn_1_F588C` (whole TU compiles with `-fp_contract off -pool off`), retires `lbl_1_data_3E8E0.c`, and moves `fn_1_F5AAC`..`fn_1_F5B84` into `spline_b.c`.
- **`spline_b.c`** (`fn_1_F5AAC`..`fn_1_F70C8`): `lbl_1_data_2AA24.c` places all 9 callbacks (`fn_1_F5AAC`..`fn_1_F5B84`, `fn_1_F70C0`, `fn_1_F70C8`) together as one background handler entry, and `fn_1_F5AB0`/`fn_1_F5AF0`/`fn_1_F5B3C` dispatch to `fn_1_F5B88`/`fn_1_F5D94`/`fn_1_F65A0`, which share the 148-byte `.rodata 0x6D88..0x6E20` pool. Retires 2 `pool` maps (including 35 `@N` entries in `fn_1_F65A0`) and 2 `.fzgxpool` primers. Adds 2 marked devices (`spline_b_order_F5D94`, `spline_b_order_F65A0`, `strip_allow.txt`) for three coupled clamp literal-order pairs (`1.5f`/`2.0f`, `0.8f`/`0.049999997f`, `20.0f`/`3.8f`) where natural C spellings either swapped the pool pair or altered the branch/register schedule.
- **`rumble.c`** (`fn_1_F70D0`..`fn_1_F7578`): controller rumble manager (`PADControlMotor`; `game.c` registers `fn_1_F7128` as `"RumbleMain"` in `lbl_1_bss_7F04C`). Compiles cleanly under stock `GC/1.3.2` (retiring `GC/1.3` on `fn_1_F73A8`..`fn_1_F7578`), owns `lbl_1_data_3E8F0` + `jumptable_1_data_3E8F4` and `.bss 0x7F028..0x7F050` (`lbl_1_bss_7F028`, `lbl_1_bss_7F02C`, `lbl_1_bss_7F03C`, `lbl_1_bss_7F04C`), retires `lbl_1_bss_7F028.c`, and replaces byte-offset pointer arithmetic in `fn_1_F70D0` with direct symbol references.

Data imports:
- Retired `lbl_1_data_3E8E0.c`, `lbl_1_bss_7F028.c`, and 10 records from `state/dataimports/GFZE01.json`.
- Sliced `lbl_1_rodata_6D68.c` at `0x6E20` into `lbl_1_rodata_6E20.c` (`.rodata 0x6E20..0x7480`, 1,632 bytes exact).
- `mwcc_pool` units drop `416 -> 414`; split objects drop `1,593 -> 1,590`.

Regions: all three TUs stay USA-only (`matching_for: ["GFZE01"]`), preserving Japan and PAL coverage.

Verification:
- Object section sizes and relocations verified for `spline.o`, `spline_b.o`, `rumble.o`, and `lbl_1_rodata_6E20.o`.
- All three regional builds (`GFZE01`, `GFZJ01`, `GFZP01`) and explicit `dtk shasum -q -c` passed 16/16.
- `fzgx lint` reported zero findings.

Uncertain:
- Original filenames for `spline_b.c` and `rumble.c` are not proven by retail filename strings (`"RumbleMain"` is a task name in `game.c`).
- `fn_1_F5458`'s existing `f64 lab_t3` device in `spline.c` and the coupled-order stub `spline_b_order_F5D94` in `spline_b.c` remain open for natural-C recovery. `spline_b_order_F65A0` is recovered: both clamps are a `CLAMP` macro over the whole expression, which creates the limits before the expression's own literals.
- `spline_c.c` remains open for boundary review, data ownership, and collapse.

### `custom_memcard.c` takes its retail boundary from `archive.c` and builds whole

Assert-line, string-table, state-machine and `.bss` evidence put the 20 functions `fn_1_130EE8`..`fn_1_1318D4` (`.text 0x130EE8..0x13198C`) in one direct USA `GC/1.3.2` translation unit owning all of its `.data` and `.bss`, and separate the 7 trailing functions `fn_1_13198C`..`fn_1_132FB4` into `custom_memcard_b.c`:

| File | `.text` | Functions | `.data` | `.bss` | Flags |
| --- | --- | ---: | --- | --- | --- |
| `custom_memcard.c` | `0x130EE8..0x13198C` | 20 | `0x40D50..0x40F58` | `0x8CA40..0x8E3C8` | default |
| `custom_memcard_b.c` (name unknown) | `0x13198C..0x1332FC` | 7 | `0x41928..0x41940` | — | `-fp_contract off` |

Boundary evidence:
- **`custom_memcard.c`** (`fn_1_130EE8`..`fn_1_1318D4`): the 11 functions `fn_1_130EE8`..`fn_1_131194` previously mapped to the tail of `archive.c` share the `lbl_1_bss_8CA40` state machine, dispatch through `lbl_1_data_40D50` (`fn_1_1310FC`..`fn_1_131620`), register `"CustomMemcardMain"` / `"CustomMemcardDisp"`, and pass `"custom_memcard.c"` (`0x40EA4`) with monotonic line numbers (`0xF5` in `fn_1_131194` through `0x22b` in `fn_1_1318D4`).
- **`custom_memcard.c` data ownership**: emits `.data 0x40D50..0x40F58` (dispatch table, state-name table, task names, `"custom_memcard.c"` and all error/format strings) and `.bss 0x8CA40..0x8E3C8` (`lbl_1_bss_8CA40`..`lbl_1_bss_8E384`) natively as typed globals. Retires 3 `archive.c` units (`fn_1_130EE8.c`, `fn_1_130F98.c`, `fn_1_131194.c`), 2 `noprologue` blocks, 5 data-import units (`lbl_1_data_40D50.c`, `lbl_1_data_40EF8.c`, `lbl_1_data_40F30.c`, `lbl_1_bss_8CA40.c`, `lbl_1_bss_8E380.c`; 13 records in `state/dataimports/GFZE01.json`), the `.fzgxpool` primer `fzgx_bss_layout`, and all 12 `fzgx_obj_*` / `__fzgx_offset_*` scaffolding globals. Adds 1 marked BSS-order stub (`custom_memcard_bss_order` in `strip_allow.txt`) to place `lbl_1_bss_8E380` before `lbl_1_bss_8E384` without altering `fn_1_1317C4`.
- **`custom_memcard_b.c`** (`fn_1_13198C`..`fn_1_132FB4`): 3D/UI display helpers using `.data 0x41928..0x41940`, `.rodata 0x8600..0x86D4`, and `lbl_1_bss_8B3A0` / `lbl_1_bss_8E3C8`. Keeps only its 2 `@N` conversion-constant pool entries (`@197 -> lbl_1_rodata_8608`, `@326 -> lbl_1_rodata_8600`).
- Split objects drop `1,590 -> 1,583`; `mwcc_pool` units stay at `414`.

Regions: both units stay USA-only (`matching_for: ["GFZE01"]`), preserving Japan and PAL coverage.

Verification:
- All 20 functions, `.data` (514 bytes, 8-byte aligned to 520), and `.bss` (6,536 bytes, 32-byte aligned) of `custom_memcard.o` verified exact against retail.
- All three regional builds (`GFZE01`, `GFZJ01`, `GFZP01`) and explicit `dtk shasum -q -c` passed 16/16.
- `fzgx lint` reported zero findings.

Uncertain:
- Original filename of `custom_memcard_b.c` is unknown (its `.data` and `.rodata` sit right before `sel_static_disp.c`).
- `fn_1_1310B8`'s existing `#pragma peephole off`, `fn_1_131620`'s existing one-field `i` carrier, and `custom_memcard_bss_order` remain open devices.
- `custom_memcard_b.c` `.rodata` ownership (slicing `lbl_1_rodata_83C0.c`) remains open.

#### `custom_memcard_b.c` owns the preview angle array

In USA retail, `fn_1_131C08` materializes `.bss +0x8E3C8` five times. Its indexed stores (`sthx`) and unsigned loads (`lhzx`) scale the player index by two, and its final read sign-extends the halfword before calling `mathutil_mtxA_rotate_y`. The retail object is eight bytes, immediately after `custom_memcard.c`'s BSS and before the next object at `0x8E3D0`. Both update paths and the rotation read now use the same four-element `u16` array defined in `custom_memcard_b.c`. One standalone BSS import and its provenance record are retired; no function boundary or assembly source changed.

With `GC/1.3.2 -fp_contract off`, the first typed-array probe preserved the 8-byte BSS layout but exchanged two registers in both inlined update paths (18 changed instruction words), failing the USA `main_rel` hash. Taking the address of the selected slot for the read-modify-write retained retail allocation without a cast or compiler directive. The compiler renumbered the two existing conversion constants (`@197` → `@195`, `@326` → `@324`); their payloads and all 26 raw-object references are unchanged. Both remaps remain: the data import containing their targets also serves other TUs, and this batch does not establish the `.rodata` boundary or original filename.

After pool retargeting, all seven GFZE01 functions, the entire `.text`, all 458 relocations (sites, types, symbols and addends), the 24-byte `.data`, and the 8-byte `.bss` match the fresh retail split. The linked PLF retains the BSS object at `0x8E3C8` and its neighbor at `0x8E3D0`. Japan and PAL still use retail inputs for this group. All three full Ninja builds and independent DTK checks passed 16/16 each; `fzgx lint` reported zero findings.

### `sel/name_entry_b.c` belongs to `sel/record.c`, which now builds whole with zero `sel` data units remaining

Shared `.rodata`, `.data`, `.bss`, and cross-calls show `name_entry_b.c` (`fn_10_25E1C`..`fn_10_26434`, 6 functions) and `record.c` (`fn_10_26554`, `fn_10_266AC`) are one retail `GC/1.3.2` (`-inline on,noauto`) translation unit `rel/sel/record.c`:

| File | `.text` | Functions | `.rodata` | `.data` | `.bss` |
| --- | --- | ---: | --- | --- | --- |
| `rel/sel/record.c` | `0x25E1C..0x269A4` | 8 | `0x1D70..0x1E28` | `0x6A48..0x6BEF` | `0x55CE0..0x55CE3` |

Evidence and closures:
- `fn_10_266AC` reads `lbl_10_rodata_1D70` (same pool as `fn_10_25E1C`/`fn_10_260D4`/`fn_10_261E4`), `lbl_10_data_6B2C` (`sEraseQuestion`, same `.data` block as `sEraseYes`/`sEraseNo` and immediately preceding `"record.c"` at `0x6BD0`), and `lbl_10_bss_55CE0`–`55CE2`; `fn_10_26000` calls `fn_10_26554` and `fn_10_266AC` calls `fn_10_261E4`.
- Retires `src/rel/sel/name_entry_b.c`, the `.fzgxpool` primer `fzgx_pool_fn_10_261E4`, all 21 `fzgx_pool_sQuestionEn`..`fzgx_pool_sEraseNo` scaffolding globals, 1 `mwcc_pool` map (`414 -> 413`), all 3 remaining `sel` data-import units (`lbl_10_rodata_1D70.c`, `lbl_10_data_6A48.c`, `lbl_10_bss_55CE0.c`; 9 records in `state/dataimports/GFZE01.json`, leaving `sel` with 0 data units), and 12 raw GX FIFO address casts in `fn_10_266AC` (now `GXWGFifo.f32`).
- Adds 1 marked stripped-code stub (`record_stripped_dialog_box` in `config/GFZE01/sel/strip_allow.txt`) for the 15 literals at `.rodata 0x1DA8..0x1DE8` that precede `fn_10_261E4`.
- Split objects drop `1,583 -> 1,579`; regional source coverage is unchanged (`matching_for: ["GFZE01"]`).

Verification:
- All 8 functions and `.rodata` (184 bytes), `.data` (423 bytes), and `.bss` (3 bytes, align 32) of `record.o` verified exact against retail.
- All three regional builds (`GFZE01`, `GFZJ01`, `GFZP01`) and explicit `dtk shasum -q -c` passed 16/16.
- `fzgx lint` reported zero findings.

Uncertain:
- `record_stripped_dialog_box` remains open until the stripped dialog helper preceding `fn_10_261E4` is recovered.

### `winning/winning.c`, `sel/sel.c`, and `sel/name_entry.c` build directly without `mwcc_pool` or `.fzgxpool`

Three already-consolidated single-unit RELs (`winning/winning.c` = entire `winning` REL, `sel/sel.c`, and `sel/name_entry.c`) now compile directly as native `GC/1.3.2` translation units:

| File | `.text` | Functions | `.rodata` | `.data` | `.bss` |
| --- | --- | ---: | --- | --- | --- |
| `rel/winning/winning.c` | `0x0..0x588C` | 48 | `0x0..0x1EC` | `0x0..0x1F7D` | `0x0..0x480` |
| `rel/sel/sel.c` | `0x0..0xD044` | 116 | `0x0..0x154` | `0x0..0xCFC` | `0x0..0x55680` |
| `rel/sel/name_entry.c` | `0x2325C..0x25E1C` | 8 | `0x1548..0x1D70` | `0x68E0..0x6A48` | `0x55CD8..0x55CE0` |

Closures:
- Retires 2 `mwcc_pool` maps (`413 -> 411`), 2 `.fzgxpool` primers (`fzgx_pool_prime_suffix` in `winning.c`, `fzgx_rodata_28` in `sel.c`), and 3 generated fragment paths (`rel/winning/winning/_prolog.c`, `rel/sel/sel/fn_10_0.c`, `rel/sel/name_entry/fn_10_2325C.c`).
- Replaces the two `.fzgxpool` primers with plain marked stripped-code stubs (`winning_stripped_suffix` in new `config/GFZE01/winning/strip_allow.txt`, `sel_stripped_rodata_28` in `config/GFZE01/sel/strip_allow.txt`).
- `winning` REL is now 100% direct-TU with 0 `mwcc_pool` maps, 0 `.fzgxpool` sections, and 0 data-import units; `sel` now has 3 of 4 TUs direct (`sel.c`, `name_entry.c`, `record.c`) with only `sel_b.c` remaining on `mwcc_pool` / `GC/2.5`.

Verification:
- All 172 functions and all `.rodata`/`.data`/`.bss` sections verified 100.0% exact in `report.json` and `STRIP CHECK`.
- All three regional builds (`GFZE01`, `GFZJ01`, `GFZP01`) and explicit `dtk shasum -q -c` passed 16/16.
- `fzgx lint` reported zero findings.

Uncertain:
- `winning_stripped_suffix` (`9.0f`/`1.04f` at `.rodata 0xFC..0x100`) and `sel_stripped_rodata_28` (`u32->f64` constant at `.rodata 0x28`) remain open marked devices until the stripped code that originally emitted them is recovered.
- `sel_b.c` (`GC/2.5`, 11 `.fzgxpool` primers, `lbl_10_bss_51750__fzgx_offset_2`) remains open.

### `sel_b.c` builds directly without a pool remap in USA

At base `7609c1c5b`, the HA/LO pair in `fn_10_1772C` targets `.bss +0x51752`, which `sel.c` already owns as a two-byte countdown. Replace the out-of-bounds neighbor view (`0x51750 + 2`) and the competing 54-byte consumer declaration with the real `u16` object. The other map was a self-binding of the existing `.rodata +0x158` definition; ordinary MWCC production preserves the section without it. The 91-function unit now compiles from tracked `sel_b.c` without generation or `mwcc_pool`, and the split ranges and GC/2.5 flags are unchanged.

The USA comparison verifies 90,648 instruction bytes and all 4,718 resolved retail relocations. The new object preserves the previous production payload and bindings outside the discarded primer section, after equating the old timer addend with the native symbol. The neighboring `sel.c` object is byte-identical. The linker still discards `.fzgxpool`; the 11 existing source primers were not removed, and their literal-layout dependencies remain open. PAL and Japan retain their existing selection. All three builds and 48 independent DTK hashes passed; lint reported zero findings.

All 11 `sel_b.c` primers were also tested individually with GC/2.5 at `09cba6c71`. Removing nine changed surviving relocation bindings or sites. Removing `fzgx_pool_prime_4A0` or `fzgx_pool_keep_111C` left the text and normalized bindings intact, but changed the read-only payload (a reorder and a 144-byte loss respectively). No primer removal was retained; the zero-relocation-difference cases still need evidence for their data ownership.

### Direct TU builds for `car_colchg`, `pilotpoint`, `replay`, `story`, and `option/name_entry`, plus `profile.rel` 2-TU boundary

Five already-consolidated zero-pool, zero-data-unit TUs now compile directly from source (194 functions across 5 RELs):

| File | `.text` | Functions | `.rodata` | `.data` | `.bss` |
| --- | --- | ---: | --- | --- | --- |
| `rel/car_colchg/car_colchg.c` | `0x0..0x1CB0` | 37 | `0x0..0x5C` | `0x0..0x344` | `0x0..0xE8` |
| `rel/pilotpoint/pilotpoint.c` | `0x0..0xDFE8` | 68 | `0x0..0x54C` | `0x0..0x3534` | `0x0..0x9482` |
| `rel/replay/replay_mode.c` | `0x0..0xFAC` | 19 | `0x0..0x1C` | `0x0..0xB0` | `0x0..0x5E` |
| `rel/story/story_mode.c` | `0x0..0x4108` | 61 | `0x0..0x780` | `0x0..0x13FE0` | `0x0..0x1960` |
| `rel/option/name_entry.c` | `0xADF4..0xD888` | 9 | `0x410..0xC34` | `0x2F78..0x30E0` | `0x5680..0x5686` |

- `car_colchg`, `pilotpoint`, `replay`, and `story` (with existing direct `story_mode_b.c`) are now 100% direct-TU with 0 `mwcc_pool` maps and 0 data-import units.

**`profile.rel` retail 2-TU boundary (`config/GFZE01/profile/tus.json`)**:
- Retail `.rodata` pool-base addressing (`0x0` vs `0x58`), `.rodata` float literal duplication (`0.0f`, `0.5f`, `1.0f`, `0.625f`, `2.0f`, `240.0f`, `320.0f`, `480.0f` all duplicated across `0x58`), and `.data` pool-base addressing (`0x0` vs `0x82DB0`) prove `profile.rel` is two retail translation units:
  - `profile.c` (`_prolog`..`fn_16_2528`, 26 fns): `.text 0x0..0x2560`, `.rodata 0x0..0x58`, `.data 0x0..0x82DB0`, `.bss 0x0..0x860C8` (all 13 `.bss` globals).
  - `profile_b.c` (name unknown, `fn_16_2560`..`fn_16_6CD8`, 15 fns): `.text 0x2560..0x6D48`, `.rodata 0x58..0x23C`, `.data 0x82DB0..0x8353A`, no `.bss` of its own.
- A whole-TU `GC/1.3.2` prototype of `profile.c` matched `.rodata` (`0x0..0x58`), `.data` (`0x0..0x82DB0`, 535,977 bytes), all 14 `.bss` symbol offsets (`0x0..0x860C8`), all 26 function sizes, and 22/26 functions byte-exact, with 4 register-allocation ties remaining (`fn_16_E20`, `fn_16_1038`, `fn_16_14D4`, `fn_16_20F4`). Build splits for `profile` remain unchanged until those 4 ties and `profile_b.c` are closed.

Verification:
- All 5 direct units verified 100.0% code/data match in `report.json` (194/194 functions).
- All three regional builds (`GFZE01`, `GFZJ01`, `GFZP01`) and explicit `dtk shasum -q -c` passed 16/16.
- `fzgx lint` reported zero findings.

### `bg_cas_c.c` builds whole in all regions and owns its pool, `.data` and `.bss`

`bg_cas_c.c` (`fn_1_FC414`..`fn_1_FE5C4`, 23 functions) is now one direct GC/1.3.2 unit with the module's default flags. It owns `.text 0xFC414..0xFE5E0`, `.rodata 0x7600..0x76A8`, `.data 0x3EFA8..0x3EFB8` and `.bss 0x850C0..0x85250`. USA, Japan and PAL all link the compiled object.

Before this change, USA built it from 6 block units. Five of them carried pool maps (23 entries). Japan and PAL built it from 15 `noprologue` fragments in `bg_cas_c_regional.c`, and Japan also used the USA `fn_1_FD3A8` unit. Its data came from 10 data-import units: `lbl_1_rodata_7600/7608/7620/7638/7648/7650`, `lbl_1_data_3EFA8` and `lbl_1_bss_850C0/850D8/850E0`.

Evidence for the ranges:
- `.rodata`: the retail REL relocations into `0x7600..0x76A8` come only from these functions. `bg_cas_d.c`'s pool base is `0x76A8`.
- The whole-TU compile reproduces all 0xA8 bytes in retail order, in all three regions.
- `.data`: only `fn_1_FCA10`, `fn_1_FCF74`, `fn_1_FCFA4` and `fn_1_FD3A8` reference `0x3EFA8`/`0x3EFB0`. `bg_cas.c` (`fn_1_FB798`) owns `0x3EF90`/`0x3EF9C`, and `cloth.c` begins at `0x3EFB8`.
- `tus.json` gave all four `bg_cas*` files an empty `.data` range at `0x3F17C`. Their ranges are corrected, and `cloth.c` now starts at `0x3EFB8`.
- `.bss`: every relocation into `0x850C0..0x85250` comes from these functions.

Retired:
- 5 pool maps (pool-mapped units 411 -> 406). Code units fell 1,027 -> 1,022.
- The 3 USA and 1 regional `.fzgxpool` primer sections.
- 10 `fzgx_obj_*`/`__fzgx_offset_*` scaffolding names.
- 17 `noprologue` blocks, `bg_cas_c_regional.c` and its 15 regional fragments.
- 10 data-import units (41 import records), so data units fell 548 -> 538.
- `fn_1_FD3A8`'s `opt_lifetimes off` pragma.
- Every primer `volatile` sink, and `fn_1_FCFA4`'s `volatile` byte reload, which a plain `++lbl_1_data_3EFB0[i]` replaces. The one `volatile` left is the GX FIFO port, which no longer hardcodes `0xCC008000`.

Source shapes that matched (GC/1.3.2 laws, measured with the whole-TU compile):
- **`.bss` order:** `lbl_1_bss_850C0..850D0` are seven separate `= 0` file-scope objects, not one struct. `= 0` objects go first in `.bss`, ahead of the first-access-ordered rest. This also gives retail's by-name `lis; stb X@l` for the `850C6` flag.
- **Unfolded `0.0f * x`:** a literal `0.0f * d` folds away, but retail keeps the multiply. `cas_depth(0.0f)`, a `static inline` lerp, keeps it.
- **`fn_1_FD3A8`'s FPR coloring:** the remaining v9 f31/f27 coloring flip came from the `GXInitTexObjLOD` `0.0f` literal arguments. A reload through a pool pointer reproduced it, but no plain C spelling did. The existing locked-cache kernel `mathutil_mtxA_translate_z` (`include/mathutil_mtxA_translate_col.h`) replaces both open-coded translate blocks. With it the function matches with natural literals and no pragma. The header already recorded this function as a user.
- **Retail `fn_1_FCFA4` reads `.rodata 0x7608`**, the first `0xFFFFFFFF` aggregate, created between `fn_1_FC414`'s literals and `fn_1_FC51C`'s. A `static inline cas_set_white` defined there gives exactly that reference. An aggregate written inside `fn_1_FCFA4` creates and reads its own copy instead. The relocation table caught this; the masked per-function compare did not. Check every relocation target (`.fzgx/t3/relchk.py`-style), not only code words.
- `fn_1_FD844`'s `{0, 1, 0}` up vector is a `static inline` helper defined before `fn_1_FD3A8`. That is where retail's `0x763C` sits.
- `fn_1_FDC00`'s callees take an `s32` argument (from their declarations elsewhere). Unprototyped calls promoted the float.
- `fn_1_FD388` forwards both of its arguments to `fn_1_FD3A8`.

Added 3 marked devices, all listed in `strip_allow.txt`:
- `bg_cas_c_stripped_0` creates the unread `0xFFFFFFFF` aggregate at `0x7638`.
- `bg_cas_c_stripped_1` and `_2` create `0x7660..0x76A8`, the unread literals of stripped code:
  - `{0,0,5}` and `{0,0,0}`;
  - 0.35f and 0.01f;
  - the u32->float constant;
  - `0xFFFFFFFF`;
  - 28 zero bytes.
- An aggregate created after scalars needs a second function, because aggregates are created before scalars within one function.

Regions: the whole object matches every function and every relocation target in Japan and PAL. In those regions `cloth.c` is still a retail auto object, which dtk aligned to 8. That put the next `.bss` 8 bytes early, because retail's `cloth.o` `.bss` is 16-aligned (as its USA compile shows). The old import unit hid this by sizing `lbl_1_bss_85224` to 0x2C. `lbl_1_bss_85250` now carries `align:16` in `config/GFZJ01|GFZP01/main_rel/symbols.txt`, a hand edit like the `bg_aur` blr names, because `region_config.py` writes no object alignment.

Verification:
- Per function, all 23 functions match in USA, Japan and PAL.
- Each region's relocation-target check covers 420 `.text` relocations, all equal to retail.
- `.rodata` is byte-exact.
- All three builds and `dtk shasum -c` pass 16/16.
- `fzgx lint` reports zero findings.

Uncertain:
- The stripped bodies behind the three stubs are unknown.
- Whether `0x7638` is a stripped function's literal or an unread aggregate inside `fn_1_FCFA4` is undecided.
- The `cas_set_white`/`cas_depth`/`cas_up_vector` helper names and the `Cas*` field names are descriptive.
- `region_config.py` should eventually carry object alignment, so the `align:16` hand edit survives a regeneration. A trial regeneration also rewrote 109 unrelated `matching_for` lists, so it was not used here.

### `bg_aur_b.c` builds whole in all regions

`bg_aur_b.c` (`fn_1_151AF0`..`fn_1_152FAC`, 17 functions) is now one direct GC/1.3.2 unit. It owns `.text 0x151AF0..0x153988`, `.rodata 0xD048..0xD508` and `.bss 0x8ED88..0x8ED90`. USA, Japan and PAL all link the compiled object. Before, it was 2 block units:
- `fn_1_151AF0` alone, matching USA only, so Japan and PAL kept the retail object for it;
- 16 `noprologue` blocks.

Evidence for the ranges:
- The retail REL relocations into `.rodata 0xD048..0xD508` and `.bss 0x8ED88..0x8ED90` come only from these functions.
- `fn_1_151BE8` copies the 75x4 colour table; `fn_1_151C9C` uses the 1.0f and the u8->float constant.
- `0x8ED90`/`0x8ED94` belong to `rep_memcard`.
- `fzgx headers` had typed `lbl_1_bss_8ED88` as `u32` in `include/rel/main_rel/bg_aur_b.h`, which only this file included. The header is removed; the TU defines the real `MenuColorData *`.

The blocks' own declarations become the file's, and the old prologue's conflicting copies are dropped:
- `fn_1_151C9C(void)` against `(MenuModel *)`;
- `u16` against `s16` for `lbl_1_bss_8ED8C`/`8ED8E`;
- `int` against `s32` callee returns.

All 17 functions matched on the first whole-file compile. There were no pool maps, primers or devices to retire. This change retires 1 unit and 16 `noprologue` blocks.

Verification:
- Per function, all 17 functions match in USA, Japan and PAL.
- All 82 `.text` relocation targets equal retail in each region.
- `.rodata` is byte-exact in each region.
- All three builds and `dtk shasum -c` pass 16/16.
- `fzgx lint` reports zero findings.

Uncertain:
- `fn_1_151AF0` has no reference anywhere: no caller in any module and no data relocation. It is the only caller of `fn_8003BE1C`/`C1A4`/`C6D0`/`CBB0`/`CE74`, so nothing decides whether it ends `bg_aur.c` or starts `bg_aur_b.c`. It stays where the TU map puts it.
- The file name `bg_aur_b.c` is a placeholder. The library is used by `customize`, `sel` and `pilotpoint`, which call 12 of its functions.

### `bitmap.c` is a direct TU in USA and Japan; PAL's source differences are recorded

`bitmap.c` (`fn_1_47AD4`..`fn_1_48780`, 21 functions) was one collapsed TU-block unit, linked in USA only. It is now a direct GC/1.3.2 unit linked in USA and Japan. It owns `.text 0x47AD4..0x487EC`, `.data 0x1A368..0x1A3B8` and `.bss 0x3E000..0x3E058`, as before. Japan needed no source change: all 21 functions and all 177 `.text` relocation targets equal Japanese retail.

PAL differs in source, not just in addresses. Retail PAL `fn_1_47AD4` is 0x3A0 bytes against USA's 0x380, and two additions account for the difference:
1. **A fallback file lookup.** When `fn_1_45730` fails for `paths[lbl_801A66B4]`, PAL retries with `paths[0]` before returning 0.
2. **An `arg3 != 0` guard** around rebuilding the texture header (`dst[0]`, `dst[1]`, and the `dst[3]` allocation).

The `bitmap.c` line numbers passed to `OSPanic`/`fn_1_45D0` confirm both additions:
- +4 after the lookup (307 against 0x12F, 346 against 0x156);
- +5 inside the guard (365 against 0x168);
- +6 for every later message.

The source now carries these as `#if VERSION == VERSION_PAL` branches, `VERSION_SELECT` values and `BITMAP_LINE`.

PAL still links retail. With the branches, PAL compiles 20/21 functions exact and all 178 `.text` relocation targets equal retail. `fn_1_47AD4` has the right size and instruction stream, but five webs take a different callee-saved order:
- retail: `arg1` r31, `arg0` r30, `handle` r29, `arg3` r28, `arg2` r27;
- ours: `handle`, `arg3`, `arg2`, `arg1`, `arg0` from r31 down.

Things that did not change it:
- moving any declaration to any position (14 locals);
- local copies of `arg0`/`arg1`/`arg2`/`arg3`, with or without `opt_propagation off`;
- the typed `BitmapResource *` parameter instead of the cast copy.

Since the instructions are otherwise identical, the interference graph is the same. The order therefore comes from web numbering, which source order and copies did not reach.

Verification:
- USA and Japan: 21/21 functions; 177 relocation targets equal retail.
- All three builds and `dtk shasum -c` pass 16/16.
- `fzgx lint` reports 0 findings.

### `spline_c.c` is two retail TUs: `spline_c.c` (E+J) and `spline_d.c` (USA) own their data

The map's `spline_c.c` (`fn_1_F75D8`..`fn_1_FA69C`, 106 functions) was twelve USA TU-block units. There were also six data-import units for `.rodata 0x6E20..0x7480`, `.data 0x3E910..0x3EED0` and `.bss 0x7F050..0x84428`. It is now two direct GC/1.3.2 units built with the module's default flags.

The boundary comes from the `.bss` section base:
- Retail `fn_1_F7A20` hoists one `.bss` base whose relocation targets `0x7F0A0`, and then reaches `0x7F0A0+0`, `+0x20` and `+0x5380` from it.
- MWCC addresses several TU-defined objects off the anonymous `...bss.0` symbol with addend 0. A hoisted base therefore marks the TU's `.bss` start.
- So the TU that holds `fn_1_F7A20` begins its `.bss` at `0x7F0A0`.
- `0x7F050..0x7F0A0` (five 16-byte override tables read by `fn_1_F75D8`) belongs to an earlier TU.

`.bss` is laid out in first-access order. `fn_1_F75D8`..`fn_1_F79C8` therefore sit in front of that TU, and they own `.rodata 0x6E20..0x6E38`. The `.data` base relocation in `fn_1_FA1D8` targets `0x3E910`, which places the unreferenced `[Car   ]%s\n` debug strings `0x3E910..0x3E9B0` in the second TU.

The two units:
- **`spline_c.c`**: `.text 0xF75D8..0xF7A20` (7 functions), `.rodata 0x6E20..0x6E38`, `.bss 0x7F050..0x7F0A0`. Built from source in USA and Japan; Japan previously linked retail. Japan needed no source change: all 7 functions and all 55 relocation targets equal Japanese retail.
- **`spline_d.c`**: `.text 0xF7A20..0xFA6C0` (99 functions), `.rodata 0x6E38..0x7480` (the 44×5 `s16` table, the `"Story"` menu strings and the 44×6 name table), `.data 0x3E910..0x3EED0` and `.bss 0x7F0A0..0x84428`. Built from source in USA.

Japan and PAL keep exactly the from-source coverage of `spline_d.c` they had before: 9 fragments in `spline_d_regional.c` (6 for Japan, 9 for PAL). The other regional differences:
- PAL `fn_1_FA61C` sets a bit that USA clears.
- PAL's `.data` layout moves `fn_1_FA1D8`'s offsets.
- Japan lacks `fn_1_F9F2C`/`FA1D8`/`FA61C`/`FA638`/`FA650`.

Source shapes the whole-file compile required:
- `fn_1_F75D8` takes a fourth parameter, because retail callers set r6.
- `0x7F050` is five separate arrays; one struct changes `fn_1_F75D8`'s code.
- The `fn_1_F9CA0`/`F9E80` bit tests index the two `u16` arrays.
- `fn_1_FA69C` returns `u32`, and `fn_1_FA1A8` compares it with 0.
- `fn_1_FA1D8` writes its `1.5` literal natively, instead of reading `lbl_1_rodata_7470`.

Retired:
- 12 USA block units and 6 data-import units (65 records); the units list goes from 1559 to 1543.
- 3 `pool` maps (403 left).
- The `.fzgxpool` primer and layout primer in `fn_1_F7A20`.
- 9 `fzgx_obj`/`__fzgx_offset`/`fzgx_pool_init` names.
- 6 `noprologue` blocks.

Added: one marked stub, `spline_d_stripped_0` (in `strip_allow.txt`). It creates the 11 unread `.data` format strings in retail order. Kept: the `rlwnm` `WARNING`s, the `fn_1_F7F48` one-field flag, and `fn_1_FA1D8`'s `opt_common_subs off` (without it, 11 diffs remain).

Symbols:
- `sync_symbols.py` split `lbl_1_bss_7F050` into its five objects and trimmed `lbl_1_bss_84420` (to 4 bytes) and `lbl_1_data_3EE90` (to 0x3C).
- Japan's `symbols.txt` gets the matching names, including `lbl_1_bss_7F0A0` at Japan's `0x7F080`. Without it, Japan's auto-named `0x7F080` object collides with the USA name `lbl_1_bss_7F080`.

Verification:
- USA: 106/106 functions. All 759 relocation targets (including same-section `bl` displacements) equal retail. `.rodata` (0x660 bytes) and `.data` (0x5BC bytes) are byte-exact. objdiff reports 100% data for both units.
- Japan: `spline_c.c` 7/7 functions, 55 relocation targets.
- All three builds and `dtk shasum -c` pass 16/16.
- `fzgx lint` reports 0 findings.

Uncertain:
- The text cut between `fn_1_F79C8` and `fn_1_F7A20` follows from the `.bss` order, not from a direct reference.
- Both file names are placeholders.
- No code in retail writes the `0x7F050` override tables.

#### PAL builds `spline_d.c` whole

PAL `spline_d.c` differs from USA in two places in its source:
1. **The four European columns.** The `"Story"`/`"Course"`/`"Ghost"`/`"Sound"` menu table (`lbl_1_rodata_6FF0`) and the 44×6 title table (`lbl_1_rodata_7050`) are the same pointer tables in both releases. PAL fills columns 1–4 with German, French, Spanish and Italian text, where USA has `""`. Columns 0 (English) and 5 (Japanese) are byte-identical, and so is the rest of `.data`. The source writes those columns as `EURO(de, fr, es, it)`, which expands to the text in PAL and to `"", "", "", ""` elsewhere, so USA preprocesses to the same tokens as before. `-str reuse` shares repeated strings exactly as retail does (the German `"Story"`, the French `"Course"`, the Italian `"Fantasma"`).
2. **`fn_1_FA61C`.** PAL sets the flag bit with `|= 1`; USA clears it with `&= 0xfe`.

With both written as version branches, PAL compiles all 99 functions exact. Its `.rodata` (0x648 bytes) and `.data` (0xCC4 bytes) are byte-exact, and every relocation target equals retail.

`.data` grows by 0x708 bytes with no single owning object, because each translation sits next to its English string. `split_resize_for` names one resized object, so it cannot describe this. `configure.py` therefore gains `split_next_for`: the regional section ends where the USA object that directly follows it (`lbl_1_data_3EED0`) starts in that region. It applies only when both symbol tables place that object and the result is not shorter than the uniform move. PAL `symbols.txt` gets `lbl_1_data_3E910` and `lbl_1_data_3EED0` at their PAL addresses.

Effect:
- PAL links the compiled `spline_d.o`.
- `spline_d_regional.c` keeps only Japan's 6 fragments (84 functions). The 3 PAL-only fragments are gone, and the rest no longer list PAL.

#### Japan builds `spline_d.c` whole; `spline_d_regional.c` is retired

Japan's `spline_d.c` is an earlier version of the same source. Its `fn_1_F9F2C` (at `0xF7210`) and `fn_1_FA1D8` (at `0xF748C`) were unnamed in Japan's `symbols.txt`; they are not missing. The differences, each written as a `VERSION_JPN` branch:
- **No debug dump.** Japan's `.data` starts with `"Story"` at `0x3D6D8`, with no `[Car   ]%s` format strings, so the `spline_d_stripped_0` stub is USA/PAL only.
- **Chapter 9's English title** is "Chapter 9 The Last Match: Enter the Supreme Creators" (`CHAPTER_9_TITLE`).
- **Super Arrow comes before Mrs. Arrow** in both the byte table and the Japanese name table.
- **No English name table** (`lbl_1_data_3EEA4`). `fn_1_FA1D8` copies the Japanese names unconditionally.
- `fn_1_F9EE4` does not clear the 40-byte working buffer, and `fn_1_F9F2C` has no range checks.
- `fn_1_FA1A8` returns `fn_1_FA69C`'s result as is.
- `fn_1_FA61C`, `FA638` and `FA650` do not exist, and `fn_1_F7A20` does not call `fn_1_FA61C`.

`fn_1_F9EE4` clears its slot flag through the `unk_66` array, the spelling of its sibling flag functions; the byte-offset form gives Japan different registers. All 96 Japanese functions are exact, `.rodata` (0x648 bytes) and `.data` (0x448 bytes) are byte-exact, and all 685 relocation targets equal retail.

Placement: Japan's `.text` loses 0xEC bytes across several functions, so `split_next_for` now skips the uniform-move rule. A listed section runs from its first symbol both tables place to the regional address of the object that follows it, and the shared symbols must keep their order. Japan uses it for `.text` (`fn_1_FA6C0`) and `.data` (`lbl_1_data_3EED0`). Japan's `symbols.txt` gains `fn_1_F9F2C`, `fn_1_FA1D8`, `lbl_1_data_3E9B0` and `lbl_1_data_3EED0`.

`spline_d.c` is now one unit for every region. `spline_d_regional.c` and its 6 Japan fragments (84 functions) are gone.

#### PAL builds `spline_c.c` whole

PAL keeps the menu language in the saved spline state; the other releases don't. Two additions, both `VERSION_PAL` branches:
- `fn_1_F7954` stores `lbl_801A66B4` (the current language) in state byte `0x86` before saving.
- `fn_1_F79C8`, after loading, calls a PAL-only function when that byte differs from the current language. The function, at PAL `.text 0xA08`, stores its argument in `lbl_801A66B4` and calls two helpers. It is named `rgn_fn_1_A08` in PAL's `symbols.txt`, like PAL's existing `rgn_fn_1_924`.

All 7 functions and all 62 relocation targets equal PAL retail, and `.rodata` is byte-exact. PAL's `.text` is 0x30 bytes longer and is placed with `split_next_for` (`fn_1_F7A20`). PAL's `symbols.txt` gains the `spline_c.c` data names.

Both `spline_c.c` and `spline_d.c` are now single units linked from source in USA, Japan and PAL.

### title `name_entry.c` is the shared name-entry TU; `operation_c.c` was a map artifact

`title`'s `fn_8_D630`..`fn_8_100B4` (9 functions, `.text 0xD630..0x100C4`) are the same source file as `sel/name_entry.c` (`fn_10_2325C`..) and `option/name_entry.c` (`fn_4_ADF4`..):
- The first seven functions have identical sizes in all three modules (`0x734 0x6DC 0xB64 0xA40 0x278 0x340 0xE8`).
- `fn_8_F9E4`/`fn_8_FC5C` pass `"name_entry.c"` to the allocator and free calls.
- The TU's sections line up object for object: `.rodata 0x408..0xC2C` (sel `0x1548..0x1D70`), `.data 0xA1E8..0xA350` (sel `0x68E0..0x6A48`) and `.bss 0x550..0x556` (sel `0x55CD8..0x55CE0`).
- Only the tail differs: title ends with `fn_8_10084` (copies the entered name out) and `fn_8_100B4` (sets the done flag), where sel has `fn_10_25CB0`.

The map had cut `fn_8_D5F4`..`fn_8_FC5C` into a separate `operation_c.c` (5 block units, 4 `pool` maps, `.fzgxpool` primers and private font-type copies) and left `name_entry.c` with only its last 3 functions and no data. Both were wrong.

`rel/title/name_entry.c` is now one direct `GC/1.3.2` (`-fp_contract off`) unit:
- It is sel's device-free source with title's names and the two title tail functions.
- It owns `.rodata 0x408..0xC2C` (the four character pages and the literal pool), `.data 0xA1E8..0xA350` (the 8-entry page table and strings) and `.bss 0x550..0x556`.
- Its three inlined helpers are listed in new `config/GFZE01/title/strip_allow.txt`.
- It is linked in USA and Japan.
- Japan's earlier source is two `VERSION` branches:
  - `fn_8_E440` does not clear `unk_F` before resetting the menu cursors; it is 8 bytes shorter, placed with `split_resize_for`.
  - The allocator and free line numbers are `VERSION_SELECT(0x4EF, 0x553, 0x4ED)` and `VERSION_SELECT(0x562, 0x5CA, 0x560)`.

`fn_8_D5F4` (3 sound calls, no data) has no counterpart in the shared TU, so it joins `operation_b.c` as a second block of that unit. This placement is inferred from the text range only: option's `fn_4_ADB0`/`fn_4_ADF0` and sel's `fn_10_2323C`/`fn_10_2324C` likewise sit at the end of the preceding TU. `tus.json` now records `operation_b.c` as `.text 0xD034..0xD630`, `.data 0xA0C0..0xA1E8` (the `fn_8_D034` base and the `.rodata 0x368` message table targets) and `name_entry.c` as `.text 0xD630..0x100C4`, `.data 0xA1E8..0xA350`.

Closures:
- Retires `src/rel/title/operation_c.c` (5 block units, 4 `mwcc_pool` maps, its `.fzgxpool` primers and scaffolding), the old 3-function `name_entry.c` unit, and 3 data-import units (`lbl_8_rodata_408.c`, `lbl_8_bss_550.c`, and the `lbl_8_data_A1E8.c` tail split from `lbl_8_data_8050.c`; 89 records).
- `scope_metrics`:
  - code units 1011 -> 1006, data units 532 -> 530;
  - `pool` maps 403 -> 399, primer lines 2393 -> 2358, primer files 58 -> 57;
  - scaffolding names 4464 -> 4450, pragma setters 574 -> 571, `noprologue` 659 -> 658;
  - devices unchanged (561).

Verification:
- USA: all 9 functions, `.rodata`/`.data` bytes and all 483 relocation targets equal retail (`report.json` 9/9, 100% data).
- Japan: all 9 functions and all 483 relocation targets equal retail at `.text 0xD534`, `.rodata 0x3C8`, `.data 0x8978`.
- `GFZE01`, `GFZJ01` and `GFZP01` build 16/16, explicit `dtk shasum -q -c` passes in all three, and `fzgx lint` reports 0 findings.

Open:
- PAL keeps the retail object. Its `name_entry.c` is `0xCD4` bytes longer, and its symbol table has no names for most of the TU.
- `operation_b.c` still carries its `.fzgxpool` primers and does not own `.data 0xA0C0..0xA1E8`.
- `fn_8_D5F4`'s TU placement is inferred.
- sel's unmarked `opt_*` pragmas come with the shared source.

### title `operation_b.c` is the ranking-info scene `0xCF58..0xD630` and builds whole in all regions

The call graph fixes the boundary:
- `fn_8_D024`, `fn_8_D034` and `fn_8_D5F4` are one scene's init, main and exit. title.c calls them from `fn_8_55CC`, `fn_8_5608` and `fn_8_5810`.
- `fn_8_D024` writes the scene's `.bss 0x544` countdown.
- `fn_8_CF94` and `fn_8_D020` are referenced only by `fn_8_D034` (installed as callbacks).
- `fn_8_CF58`, `CF60`, `CF68` and `CF70` are referenced only by `fn_8_CF94` (the screen task's handlers).
- `fn_8_CC4C` and everything before it address `operation.c`'s `.rodata 0x160` pool.

`rel/title/operation_b.c` is now one direct `GC/1.3.2` (`-fp_contract off`) unit of 9 functions:
- It owns `.rodata 0x368..0x408`, `.data 0xA0C0..0xA1E8` and `.bss 0x540..0x550`, and is linked in USA, Japan and PAL.
- The `.rodata` is the message table copy, the white color and the literal pool.
- The `.data` is the attract counter `= 36` and the help text in English, the placeholders `GER`/`FRA`/`SPA`/`ITA`, and Japanese.
- The help text is a natural local `const char *msgs[6]` initializer. The `.bss` order comes from `= 0` scalar definitions.
- The 7 handler and init functions moved out of `operation.c`'s `fn_8_C7B0` unit (now `0xC7B0..0xCF58`, 4 functions).

Closures:
- Retires `operation_b.c`'s `.fzgxpool` primers (`.bss` layout sink, message table, color, padding table, 20-literal pool primer) and the `lbl_8_data_A0C0` data views.
- Retires the `lbl_8_data_A0C0.c` slice of `lbl_8_data_8050.c` (7 data-import records).
- `sync_symbols` records the real `.data` objects (`lbl_8_data_A184` 0x5E; `lbl_8_data_A1E8`/`A238`, the two halves of `name_entry.c`'s page table).
- The inherited 9-bit field view of the pad word in `fn_8_D034` is now a marked device. Plain shifts, masks, a pointer local and an `s16` view all swap r3/r4. Devices 561 -> 562; the view was previously unmarked.
- `opt_propagation off` on `fn_8_D034` stays (inherited pragma setter). Without it, 29 rows of literal loads are rescheduled.

Verification:
- In all three regions, all 9 functions, all 82 relocation targets and every `.rodata`/`.data` byte equal retail.
- `GFZE01`, `GFZJ01` and `GFZP01` build 16/16, explicit `dtk shasum -q -c` passes, and `fzgx lint` reports 0 findings. objdiff reads 9/9 functions and 100% data.

### Sofdec `mpv_umc.c` builds whole in all regions, with its GQR leaf as an approved `asm` function

`rel/movie_module/mpv_umc.c` (`0x112D4..0x126B0`, 14 functions, CRI `sfdcore/mpv/mpv_umc.c` by the movie TU map) was 5 block units (5 `noprologue` blocks with private copies of the shared types) plus a standalone `.s` unit `fn_12_12564` that split the file between `fn_12_124A0` and `fn_12_1258C`.

It is now one direct `GC/1.3.2` (`-use_lmw_stmw on`) unit:
- It is linked in USA, Japan and PAL (all at the same addresses).
- It owns `.rodata 0x9E8..0x9F0` (the `{1.0f, 0.0f}` paired-single bias that `fn_12_118E8` loads) and `.bss 0x6948..0x6988` (the two typed `MPVMCFunction [2][2][2]` motion-compensation tables that `fn_12_12624` fills and `fn_12_11F5C` reads).
- `fn_12_12564` is a CodeWarrior `asm void` function in place. It sets GQR4/GQR3/GQR5 with `li; oris; mtspr`, the evidenced form in [the movie GQR audit](findings/gfze01-assembly-origin-audit.md#movie-gqr). It is registered in `config/original_assembly.json` like `dct_fsri.c`'s `fn_12_52E8`.
- The blocks' two `MovieModule` views merge into one layout.
- `fn_12_121BC`'s `opt_propagation off` had no reset, so it ended at the old unit boundary. The whole TU resets it before `fn_12_124A0`; without the reset, `fn_12_124A0` and `fn_12_12590` differ.

Closures:
- Retires 5 block units, 1 `asm` unit (`fn_12_12564.s`) and 5 `noprologue` blocks.
- Retires 3 data-import units: `lbl_12_bss_6948.c`, `lbl_12_bss_6968.c`, and the `lbl_12_rodata_9E8.c` tail split from `lbl_12_rodata_768.c`.
- `scope_metrics`: code units 1006 -> 1001, asm units 13 -> 12, data units 530 -> 528, `noprologue` 658 -> 653.

Verification:
- All 14 functions, all 35 relocation targets, the `.rodata` bytes and the `.bss` layout equal retail.
- `GFZE01`, `GFZJ01` and `GFZP01` build 16/16, explicit `dtk shasum -q -c` passes, and `fzgx lint` reports 0 findings (the asm span is approved by hash). objdiff reads 14/14 functions and 100% data.

Open:
- The `opt_propagation off` pair in `fn_12_120E4`/`fn_12_121BC` is inherited.

### Sofdec `mpv_vlc.c`, `mpv_hdec.c`, `sfx_cnv.c` and `sfd_mpv.c` build whole in all regions (0 multi-unit containers left in `movie_module`)

The remaining four multi-unit containers in `movie_module` are now single direct `GC/1.3.2` TUs linked in USA, Japan and PAL, owning their retail `.rodata` and `.bss` sections:

- **`rel/movie_module/mpv_vlc.c`** (`0xE0F4..0x112D4`, 18 functions): one direct `GC/1.3.2` (`-use_lmw_stmw on -inline on,noauto,deferred`) unit owning `.rodata 0x938..0x9E8` (run-level tables) and `.bss 0x52F0..0x6948` (all 16 backing VLC tables and 22 exported table pointers). `-inline deferred` emits both `.text` and `.bss` in reverse declaration order, matching retail without `.fzgxpool` primers or pool remaps. Retires 3 block units, 1 pool remap, 1 `.fzgxpool` primer, 2 `noprologue` blocks, 6 scaffolding names, and 26 standalone `.bss` data units (38 data-import records).
- **`rel/movie_module/mpv_hdec.c`** (`0xABDC..0xCAB4`, 14 functions): one direct `GC/1.3.2` (`-use_lmw_stmw on -str reuse,readonly`) unit owning `.rodata 0x768..0x890` (8 typed function-pointer dispatch tables + `"IDCPREC"`/`"STCCODE"`). Replaces all 8 `fzgx_pool_init_*` union devices and 22 `fn_12_*__fzgx_offset_0` scaffolding names, and retires 4 block units, 1 pool remap, 4 `noprologue` blocks, and 5 data-import records from `lbl_12_rodata_768.c`.
- **`rel/movie_module/sfx_cnv.c`** (`0x8E4..0x3074`, 16 functions): one direct `GC/1.3.2` (`-use_lmw_stmw on -str reuse,readonly -inline on,noauto`) unit owning `.rodata 0x60..0x448`. Replaces all `lbl_12_rodata_*` / `pool + offset` views with real string literals and records the 6 dead-stripped CRI library functions (`SFX_CnvFrmRgb888`, `SFX_MakeTblZ32`, `SFX_MakeTblZ16`, `sfxcnv_MakeTable`, `SFX_CnvFrmARGB8888Mb`, `SFX_CnvFrmMbARGB8888`) in `config/GFZE01/movie_module/strip_allow.txt`. Retires 3 block units, 3 pool remaps, all 6 `.fzgxpool` primers, and 5 data-import records from `lbl_12_rodata_0.c`.
- **`rel/movie_module/sfd_mpv.c`** (`0x267C0..0x2A85C`, 34 functions, absorbing `fn_12_2A6FC.c`): one direct `GC/1.3.2` (`-use_lmw_stmw on -inline on,noauto,deferred`) unit owning `.rodata 0xBD8..0xC78` (`SFD_tr_vd_mpv` + `sfmpv_fps_round` + drop-frame tables) and `.bss 0x96A0..0x1B730`. Retires 10 code units (9 `sfd_mpv/*` blocks + `fn_12_2A6FC.c`), 1 pool remap, 2 `.fzgxpool` primers, 10 `noprologue` blocks, 3 scaffolding names, and 2 standalone data units (`lbl_12_rodata_BD8.c`, `lbl_12_bss_9710.c`).

Closures (`scope_metrics`):
- `code_units`: 1001 → 985 (`movie_module`: 101 → 85, 0 multi-unit containers remaining).
- `data_units`: 528 → 500 (-28 standalone data units).
- `pool_remapped_units`: 399 → 393 (-6).
- `rel_tu_files_multi_unit`: 29 → 25 (-4).
- `primer_files`: 56 → 52 (-4); `noprologue`: 653 → 637 (-16); `scaffolding_names`: 4450 → 4419 (-31); `devices`: 562 → 562; `pragma_setters`: 569 → 569.

Verification:
- `GFZE01`, `GFZJ01` and `GFZP01` all build 16/16 (`dtk shasum -c` OK in all three regions) and `fzgx lint` reports 0 findings.

Open:
- `fn_12_2814C` in `sfd_mpv.c` carries `#pragma pool_data off` / `reset` so `lbl_12_rodata_C10`/`C34`/`C54` keep retail's separate `lis/addi` loads under `-inline deferred`.
- Inherited `opt_propagation`/`opt_lifetimes`/`opt_common_subs` pragmas in these four TUs remain unchanged.

### `option/_prolog.c`, `customize/emb_memcard.c`, and `main_rel/{driver.c, print.c, rel_loader.c}` direct TUs (`option.rel` 0 split containers)

Three multi-unit containers are now closed into clean direct TUs owning their retail `.rodata`, `.data`, and `.bss` sections:

- **`option.rel` (`0` multi-unit containers left)**: split `rel/option/_prolog.c` (previously 3 block units) into 3 direct TUs — `rel/option/fn_4_0.c` (`0x0000..0x0250`, 1 fn, `GC/1.3.2`, all three regions), `rel/option/_prolog.c` (`0x0250..0xAB30`, 58 fns, `GC/2.5`, owning `.rodata 0x0..0x410`, `.data 0x0..0x2F00`, `.bss 0x0..0x5628`, USA), and `rel/option/option_b.c` (`0xAB30..0xADF4`, 10 fns, `GC/1.3.2`, owning `.data 0x2F00..0x2F78`, `.bss 0x5628..0x5680`, USA). `option.rel` now has 4 direct TUs, 0 `noprologue` blocks, and 0 pool remaps.
- **`rel/customize/emb_memcard.c`**: retail section boundaries at `0xC400` separate `emb_memcard.c` (`0xBD98..0xC400`, 11 fns, direct `GC/1.3.2`, owning `.rodata 0x270..0x288`, `.data 0x1958..0x1A40`, `.bss 0x7ED58..0x7EDC0`) from `fn_3_C400..fn_3_F948` (`0xC400..0xF984`, 8 fns, sharing `.rodata 0x288`, `.data 0x1A40`, and `.bss 0x7EDC0..0x9F640` with `emb_paste_editor.c`), which moved into `rel/customize/emb_paste_editor.c`.
- **`rel/main_rel/{driver.c, print.c, rel_loader.c}`**: retail `.bss` base (`0x6F648`) and `"[ERROR] print.c : ..."` debug strings split the old 6-unit `driver.c` container into 3 direct `GC/1.3.2` TUs in USA:
  - `rel/main_rel/driver.c` (`0xA7294..0xA8FA0`, 29 fns): owns `.rodata 0x4A28..0x4A98`, `.data 0x34348..0x35990` (with `lbl_1_data_343C4..lbl_1_data_35864` defined at file tail so `fn_1_A8270` keeps retail separate `lis/addi` loads), `.bss 0x6F640..0x6F648`. Retires 2 pool remaps and `fzgx_pool_prime_a861c`.
  - `rel/main_rel/print.c` (`0xA8FA0..0xA96FC`, 11 fns): owns `.rodata 0x4A98..0x4AA0`, `.data 0x35990..0x359D8`, `.bss 0x6F648..0x71670`. Retires 3 block units, 3 pool remaps, 2 `.fzgxpool` primers, 1 `noprologue` block, and 4 standalone data units (`lbl_1_data_35990.c`, `lbl_1_bss_6F648.c`, `lbl_1_bss_70658.c`, `lbl_1_bss_71658.c`).
  - `rel/main_rel/rel_loader.c` (`0xA96FC..0xA9868`, 7 fns): owns `.data 0x359D8..0x35AC8` and `.bss 0x71670..0x71690`. Retires 7 `noprologue` blocks and `lbl_1_rodata_4A28.c`.

Closures (`scope_metrics`):
- `code_units`: 985 → 982 (-3); `data_units`: 500 → 495 (-5); `pool_remapped_units`: 393 → 388 (-5).
- `rel_tu_files_multi_unit`: 25 → 22 (-3); `primer_files`: 52 → 50 (-2); `noprologue`: 637 → 626 (-11); `scaffolding_names`: 4419 → 4409 (-10).

Verification:
- `GFZE01`, `GFZJ01` and `GFZP01` all build 16/16 (`dtk shasum -c` OK in all three regions) and `fzgx lint` reports 0 findings.

Open:
- `customize/emb_paste_editor.c` still holds `fn_3_C400..fn_3_F948` as a separate unit until `emb_paste_editor.c` is collapsed.
- Inherited optimizer pragmas in `driver.c` and `print.c` (`fn_1_A948C` `#pragma opt_lifetimes off`) remain unchanged.

## `screen_effect.c` builds whole in all three regions; `screen_effect_b.c` owns `.data` 0x1DCF0, 2026-12-04

`rel/main_rel/screen_effect.c` (`.text 0x72648..0x789E8`, 37 functions) is one direct `GC/2.5 -fp_contract off` unit. It owns
`.rodata 0x3180..0x3278`, `.data 0x1D960..0x1DCF0` and `.bss 0x6C8D8..0x6D600`. Before this it was 7 code units on two compilers
(GC/1.3.2 and GC/2.5), 30 `noprologue` blocks, 6 pool maps, 15 `.fzgxpool` primer functions and 4 data-import units. Japan and PAL
now build all 37 functions from this source; before, they built 5 and 3 of the 7 units.

Boundaries (retail evidence):
- `.data` ends at 0x1DCF0, not 0x1EE44 as `tus.json` said. `screen_effect_b.c` addresses its `.data` from base 0x1DCF0
  (`fn_1_7ACDC`: `addi r29, base`; `addi r26, r29, 692` reaches 0x1DFA4; `fn_1_7B098` uses +2000 and +2016). So 0x1DFA4 and
  the link-state name table belong to `screen_effect_b.c`. This corrects the alignment-based claim in 8f852385b that 0x1DFA4 is
  `screen_effect.c`'s. `tus.json` now records `screen_effect.c` `.data [0x1D960, 0x1DCF0]` and `screen_effect_b.c` `[0x1DCF0, 0x1E558]`.
- `.rodata` ends where `screen_effect_b.c`'s pool begins (0x3278). `lbl_1_rodata_3180.c` is split: the tail
  `0x3278..0x33A8` stays an import unit (`lbl_1_rodata_3278.c`, 27 records moved, 22 retired).
- `.bss` is 0xD0C bytes (0x6C8D8..0x6D5E4); the 0x1C tail is padding before the 32-aligned `lbl_1_bss_6D600`.

Source shapes the whole-TU compile needed:
- Prototypes: `fn_1_727BC(u8, u8)` and `fn_1_76A94(..., u8)` (u8 parameters; `fn_1_7269C` passes them through without `clrlwi`);
  real `GXInitTexObj`/`GXInitTexObjLOD` signatures; `lbl_8006D3D0` returns `s32` (no `extsh`); `PPC_ABS` from
  `ppc_intrinsics.h` (the dropped include made `fn_1_77384` 0x40 bytes long).
- Literals instead of `extern const` pool views (`40.0f`, `1.0f`, `480.0f`, `0.0f`, `0.5f`, `0.1422991f`). The externs
  compiled and passed a relocation-name check, but nothing defines those names in a whole-TU link.
- `.bss` objects: `= 0` scalars 0x6C8D8..0x6C8E8 first in definition order (0x6C8E0 is read by no retained code), then
  `lbl_1_bss_6C8EC`, then statics in first-access order. `fn_1_729F8`'s old `p_bss` view over `&lbl_1_bss_6C8D8` was really
  separate statics: a `u8` flag (0x6D14C), a `FontDrawPacket` (0x6D150, passed to `fn_1_4E220`; 0x6D150 + 0x58 = 0x6D1A8),
  the texture pointer (0x6D1A8), three `u16` (0x6D1AC/AE/B0) and a `u8` (0x6D1B2). Retail folds every offset into the
  displacement off the hoisted section base. Struct members or array elements add an `addi` (+12 bytes), so they are not the original shape.
- Japan: `fn_1_729F8` is 0x40 shorter (case 29 has one `fn_800747D0(2, 0, 1, 1, 0, 0, 2)` instead of two calls; case 32 lacks
  four `fn_80073C6C` calls), and every later assert line is 7 lower. Both are `VERSION_JPN` branches plus
  `SCREEN_EFFECT_LINE(usa)`. `split_next_for` places Japan `.text` (ends at `fn_1_789E8`) and PAL `.bss` (ends at
  `lbl_1_bss_6D600`, 0x18 shorter after padding).

Measured MWCC law (GC/2.5, probe compiles): a function that touches three distinct objects of one section (globals
included; two are not enough) makes MWCC create that section's anonymous base object (`...bss.0`). Section bases take
virtual registers in creation order across the TU. Retail `fn_1_729F8` (`.bss` base r31 over `.rodata` r30, `lis` temporary
r6) and `fn_1_77C5C` (`lis r6` `.bss`, `lis r7` `.rodata`) need `...bss.0` created before `fn_1_727BC` creates `...data.0`. No
retained function does that. One marked device remains: `screen_effect_fzgx_bss_base` in `.fzgxpool` reads the three leading
`= 0` words. It replaces the old 15 primers. The unread word 0x6C8E0 suggests a function the link stripped, but nothing
recovers its body, so it is not reconstructed.

Region symbol edits (hand, like `bg_aur`/`cloth`): Japan names its 0x1DC80 and 0x1DD18 objects `lbl_1_data_1DD18` and
`lbl_1_data_1DDB0`; PAL names 0x1DAB0/0x1DABC `lbl_1_data_1D0B0`/`lbl_1_data_1D0BC`. Bytes were checked against USA.
Without these names, dtk auto-names them by address and they collide with this TU's USA-named globals. Both regions get
`align:32` on `lbl_1_bss_6D600` (Japan placed it 0x18 early). USA `symbols.txt`: `sync_symbols.py` sized
`lbl_1_bss_6C8DC`, added `lbl_1_bss_6C8E0` and trimmed `lbl_1_rodata_323C`; the eleven statics 0x6D14C..0x6D4DC are
listed as `scope:local` objects with their real sizes.

Closures (`scope_metrics`, HEAD `22a6df3ce` -> this change): `code_units` 977 -> 971, `data_units` 492 -> 489,
`pool_remapped_units` 386 -> 380, `rel_tu_files_multi_unit` 22 -> 21, `noprologue` 633 -> 603, `primer` 2339 -> 2322,
`devices` 562 -> 563 (the one marked device above).

Verification: all 37 functions match the retail `.text` of USA, PAL and Japan (normalized compare). `.rodata`, `.data` and
`.bss` layouts are byte- and offset-exact. All 832 relocations into the TU's own sections bind correctly (827 in Japan).
`GFZE01`, `GFZP01` and `GFZJ01` each build 16/16 under `dtk shasum -c`, and `fzgx lint` reports 0 findings.

Open:
- The `.bss` base device stands until the stripped code (or another creation-order cause) is recovered.
- `include/rel/main_rel/screen_effect.h` (generated) still declares `lbl_1_bss_6D14C` with the old 0x5C layout. Regenerate
  headers rather than editing them. `screen_effect_b.c` blocks still carry unused externs for this TU's old names.
- Names: the two packet statics are `sPacketActive`/`sPacket`; the other new statics keep address names.
- `tus.json` data ranges for `light.c` and `car_test` also disagree with `splits.txt` (`light.c` `.data` starts 0x1E558);
  this change does not correct them.

## DOL SDK data ownership: AX recut, mix tables, SI/GX small data (2026-12-05)

Name-only pool maps. `OSError.c`, `TRK_main.c` and `nubinit.c` remapped literals inside sections they already own
(`@73` to `@76` and similar). `symbols.txt` now uses the names the TU emits, so the remap is gone.
`lbl_801A6430` is `__OSFpscrEnableBits`.

The AX map was positional (`sdk-order`). Data use moves three of its boundaries:

| File | `.text` | Evidence |
| --- | --- | --- |
| `AXCL.c` | 800211F8..80021930 | `fn_800211F8`/`fn_80021200` (were AXAux) and `fn_800218EC`..`fn_80021928` (were AXOut) use only the command-list words at `.sbss` 801A6AF8..6B10 and the `.bss` buffer at 8015FF00. Their order is the SDK's AXCL.c order. |
| `AXOut.c` | 80021930..8002201C | `fn_80021FBC` (was AXSPB) cancels AXOut's DSP task, sleeps on its thread queue and clears its frame callback. `fn_80022014` sets that callback. |
| `AXSPB.c` | 8002201C..800224E4 | Starts with `__AXGetStudio` (`fn_8002201C`). |

Each file reproduces its retail `.text` word for word (relocations masked) under the AX library's existing flags.

Ownership:

- `AXCL.c` owns `__AXCommandList` and the five `.sbss` words; `__AXClMode` is global because AXAux reads it.
- `AXOut.c` owns `__AXOutBuffer`, `__AXOutSBuffer`, `task`, `__AXDramImage`, the `AXPROFILE` record and
  `__AXOutThreadQueue`.
- `AXVPB.c` owns `__AXPB`, `__AXITD`, `__AXUpdates` and `__AXVPB`, without its layout primer.
- `mix.c` owns `__MIXPanTable`, `__MIX_DPL2_front`, `__MIX_DPL2_rear` and `__MIXAIVolumeTable`. Its lookups index the
  tables, not byte offsets off `lbl_80128990`.
- `SIBios.c` defines `__SIVersion` as the SDK does and owns `.sdata` 801A6448..6460.
- `GXInit.c` defines `gx` and owns `.sdata2` 801A7058..7080.

Laws measured here (GC/1.2.5n):

- Under GC/1.1 and 1.2.5n, `static` `.bss`/`.sbss` objects are laid out in declaration order; referenced globals come
  first in TU-wide first-reference order. Four static tables declared in retail order reproduce AXVPB's layout, so the
  `.fzgxpool` primer that forced the order is not needed. GC/1.3.2 and later place statics like globals, so this lever
  does not exist there.
- A TU whose compiled `.bss` ends short of the next object leaves a gap. The next unit then needs its first object's real
  alignment: the AX studio block at 80164D20 is 32-byte aligned. An oversized import symbol used to hide this.

Tooling: `tu_own_data.py` cuts a range out of the middle of an import unit (it used to trim only the head or the tail).

Closures (`scope_metrics`, `88144bb69` -> this batch): `pool_remapped_units` 380 -> 372, `data_units` 489 -> 486,
`primer_files` 50 -> 49, `scaffolding_names` 4408 -> 4402.

Verification: `GFZE01` builds 16/16 after every step and `fzgx lint` reports 0 findings. PAL and Japan were not built (no
disc). Every touched unit is `matching_for: ["GFZE01"]` except `nubinit.c`, whose region symbol names were changed the
same way.

Open:

- `GXDraw`, `GXTransform` and `GXTexture` keep their pool maps (see 2026-11-30).
- `THPDec.c` is still nine units, five of them standalone assembly.
- The MSL/TRK maps: `msghndlr.c` and `strtold.c` start on an unaligned range, and `ansi_fp.c`'s bytes differ.
- The AXOut `.sbss` words 801A6B10..6B2C keep address names.

## Layout primers: what the compiler still needs (2026-12-05)

`.bss` layout rules, measured with probe compiles:

- GC/1.3.2 to 2.7, globals and statics alike: objects the TU references come first, in TU-wide first-reference order
  (code generation order, so operand evaluation order counts). Unreferenced objects follow in reverse declaration order.
- GC/1.1 and 1.2.5n do the same for globals, but lay out `static` objects in declaration order. In those TUs, declaring
  the objects `static` in retail order can replace a primer.

All remaining primer files compile with GC/1.3.2 or later. There a primer is needed only when retail's first reference
came from code the source does not have.

Removal test: each `.fzgxpool` block was removed on its own and every unit of its file recompiled, comparing sections,
relocations and symbols with `@N` names canonicalised. Then each file's passing removals were rechecked together.
34 blocks in 18 files changed no object and are gone. `pool_renumber.py` re-keys the seven pool maps whose `@N` names
shifted. The primers in `*_regional.c` files are not built for USA and were not tested.

The ten DOL primers that stay are in `adx_bsc`, `adx_mgc`, `adx_sje`, `adx_tlk` (two), `ax_rna`, `gcci`, `mfci`, `svm`
and `sasnd_core`. Each now carries a `WARNING: compiler-diff device` marker with the measured residual of removing it.

### THPDec is three TUs, and GC/1.2.5n asm functions leak `peephole off` (2026-12-05)

Measured with probe compiles: under GC/1.2.5 and 1.2.5n, a CodeWarrior `asm` function (static or not, with or without
`nofralloc`/`fralloc`) leaves the peephole optimizer off for every later function in the file. GC/1.3 and later do not.
A C function containing an `asm { }` block does not leak. Retail SDK code was built with the leak: `OS.c`'s C after
`__OSFPRInit` changes if peephole is forced back on.

The positional map had one `THPDec.c` for 0x80039C40..0x8003D4E0. The evidence splits it:

- `THPDec.c` 80039C40..8003BE1C: one `.sdata2` pool 801A7178..71B8. MWCC aligns every `.sdata2` section to 8, so the
  MCU literals at 801A7194 and the colour constants at 801A71A4 continue this TU's pool and do not start new ones. The
  retail MCU code after the IDCT routines is peephole-optimised, so `fn_8003AB08`/`fn_8003B010` were C functions with
  inline asm blocks (MWCC frames, as the assembly-origin audit says) and not `asm` functions.
- `THPDecDraw.c` 8003BE1C..8003D42C: the draw code follows the frameless asm leaves `fn_8003BCE4`/`fn_8003BD78`, yet it
  is peephole-optimised, so it is a separate TU. It was already one unit.
- `THPBits.c` 8003D42C..8003D4E0: the bit reader `fn_8003D42C` matches only at `-O2`, and its neighbours match at
  `-O4,p`. It is followed by the ECID read `fn_8003D4C0`. No data decides whether the two share a file.

Both new file names are placeholders. Collapsing `THPDec.c` needs the two IDCT routines rebuilt as C with inline asm
blocks. As whole `asm` functions they make the following MCU code fail to match (peephole leak). A trial TU of all four
C files and the asm routines, with one `THPDecoder` type replacing the `ThpDec`/`JpegDec`/`ThpRoot` views, otherwise
compiled and matched the header parser. The type and its offsets are recorded in this entry's commit message.

### `THPDec.c` builds whole (2026-12-05)

`src/dol/thp/THPDec.c` is one unit for 0x80039C40..0x8003BE1C. It owns `.rodata` 8008FF50..8008FFE0 and `.sdata2`
801A7178..801A71B8, and every word of all three sections equals retail. It replaces two C units, four standalone `.s`
units and six `.sdata2` import units. One `THPDecoder` type replaces the `ThpDec`/`JpegDec` views.

- `fn_8003AB08` and `fn_8003B010` (the two 2D IDCT routines) are C functions with paired-single inline `asm` blocks.
  The C carries the frame, the MCU/component/block loops and the restart-marker handling. The asm blocks hold the two
  IDCT passes (GQR5/GQR6 `psq_l`, `psq_stu`/`psq_stux`), and `for` loops around them give the `mtctr`/`bdnz`.
  `fn_8003B010` is the software-pipelined variant: its pass-1 block runs its own counted loops.
- `fn_8003BCE4`/`fn_8003BD78` stay CodeWarrior `asm` functions. They are the last code in the file, so the GC/1.2.5n
  peephole leak reaches no C.
- The MCU literals (16.5f, 0.878f) are now plain literals, and the YCbCr constants are `static const` objects read by
  the asm leaves. They come out at the retail pool offsets.

Allocation laws measured on the way (GC/1.2.5n, with inline asm):

- A `register` variable named in an asm block is a normal allocator web. Declaration order, block scope and which
  values share a variable fix its callee-saved register, as for C locals. Retail reuses one register for the
  pass-1 scratch word and the output stride (`t3`/`stride` are one variable).
- Naming the FPRs that an asm block clobbers (`f10`..`f13` in `fn_8003B010`) changes the coloring of the C
  `register f32` constants. Without names they rotate by one. With the scratch registers declared as variables, the
  constants take f27..f31 in reverse declaration order, the same order as in `fn_8003AB08`.
- An epilogue `mtlr` before or after the FPR restores was the only difference between GC/1.2.5n and GC/1.2.5/1.1 here.
  It confirms the 1.2.5n profile.

Both IDCT routines are registered as `inline-block` spans in `config/original_assembly.json`, and the leaves as
`asm-function`. Source forms: `standalone-assembly` 12 -> 8, `mixed` 5 -> 7. The unit is `matching_for: ["GFZE01"]`
like the four `.s` units it absorbs. Japan and PAL retain the previous `THPDec_hdr.c` and `THPDec_mcu.c`
source units through `regional_fragments.json`, without changing their other THP selections.

### Ten single-object REL containers build directly

At base `e2c699833`, the USA build now takes seven `main_rel` sources directly: `memcard.c` (170 functions),
`accessory.c` (101), `font.c` (76), `ranking_d.c` (27), `alloc.c` (16), `motasglist.c` (11), and `stcoli.c` (7).
Three Sofdec sources in `movie_module` also build directly: `cftfx.c` (12), `sfx_lib.c` (8), and `dct_ver.c` (1).
Japan and PAL keep the prior source coverage for `motasglist.c` and the three Sofdec units. The other six were
and remain USA-only. Removed 429 block wrappers; split ranges, compiler profiles, and data ownership are unchanged.
The ledger edit updates only the 429 registered functions' source paths.

For all 18 source-built regional objects, the direct Ninja edges point at tracked C. The MWCC objects match the
previous objects in allocated section payloads and extents, alignment, symbols, and relocations, allowing the
changed ELF file name and non-runtime table offsets. The fresh DTK extracts preserve those same properties
against the old extracts. Retail objdiff compared 429 USA functions and 32 each in Japan and PAL: raw scores
are unchanged, including two existing symbol-comparison residuals per region. All 48 independent DTK checksum
checks passed and lint had zero findings. This removes ten generated inputs, not ten split boundaries or any
pool mappings. Four other single-object containers (`customize.c`, `ranking.c`, and the title REL's `title.c`
and `_prolog.c`) still use pool remaps and were not changed.

### Last four single-object REL containers build directly, with their pool maps retained

At base `54cbcf0b6`, the USA build takes `customize/customize.c` (10 functions), `main_rel/ranking.c` (51),
`title/_prolog.c` (6), and `title/title.c` (53) directly. They were already single objects; the split ranges,
regional fallback and all pool maps are unchanged. Removed 120 block wrappers and updated 118 existing ledger
rows; the two title loader entrypoints do not have ledger rows. The production MWCC and extracted DTK objects
retain identical allocated sections, definitions and relocations, apart from file-name metadata. Fresh retail
objdiff reports all 120 functions at 100%.

In `title/title.c`, 553 nonempty writable string definitions no longer force `.data` or surround it with
`explicit_zero_data` pragmas. Keep the existing alignment: the ordinary initialized arrays emit identical raw
GC/1.3.2 objects before poolfix. Zero-only definitions and the pool rules are separate work. The ownership
probe still rejects ranking's BSS because a 0x230-byte compiler definition describes only part of the retail
0x478-byte object. Title and customize also have shared external references or sections split across code
owners; their current maps were retained instead of moving storage on the strength of a checksum alone.

### Share the ranking BSS record with the results display

`ranking.c` clears/copies ten 0x38-byte entries, `fn_1_14B500` writes those same entries, and
`fn_1_144F40` reads the records with the same stride. They now use the same declaration as the native
BSS definition at `lbl_1_bss_8EF68`. The remaining 0x248 bytes are still unrecovered storage, not inferred
entries or known padding. This makes ranking's compiler declaration cover the full 0x478-byte symbol,
removing the separate tail declaration and its primer access. The ownership probe now reaches external
reference validation for ranking's BSS rather than rejecting its extent. No split moved: ranking still
needs section-base handling for the neighboring BSS symbols and separate `.rodata` recovery at 0xD900.

The ranking pool map needs five entries, not thirteen. Eight BSS aliases are redundant once the layout
primer is discarded: removing them together leaves the complete linker-facing object unchanged. The
section-base mappings, the first float mapping, and the two remaining named BSS bindings are still needed.
The shared declaration of the D8C8 float table now agrees with its `const` definition. In `fn_1_157358`,
two legacy array accesses use the D8C8 base to reach 700.0f and 150.0f in the adjacent D914 array. Direct
references to D914 and immediate literals both change code generation; those accesses are not repaired by
const-qualification alone.

### Prune redundant bindings from 60 USA pool maps

At base `af046cc5e`, take the 60 largest USA-only maps with at least four entries, excluding regional
overrides and units that own or export literal symbols. Recompile each existing production input under
its exact Ninja profile. Starting with the complete map, drop one entry at a time only when poolfix
still clears its private sections, adds no skipped bindings, and preserves section payloads and extents,
defined symbols, and relocation tuples relative to the production object. Keep each map nonempty.
The final 60 maps remove 2,727 entries. All 60 rebuilt objects preserve the same signature, and retail
objdiff scores are unchanged across 95 functions. No source, split, or compilation rule changed. This
exposes the bindings that still matter; it does not eliminate the post-compile remapping step.

At base `4c5172343`, a bounded probe removed each candidate's complete private `.fzgxpool` helper
and compared the resulting stock MWCC object after the existing pool map was applied. The isolated
BSS primer for `fn_1_14A9D0` was redundant: without it, the production `fn_1_14A9CC` unit preserves
its section bytes, definitions and relocation tuples. Keep the two live remaps in that unit. Only one
of 160 tested spans passed this proof, so do not repeat the broad removal sweep. Three separate
single-interior-binding probes (`fn_3_F984`, `fn_1_EB0B0`, `fn_1_EF978`) emitted different code or
relocations when rewritten as direct array/member accesses; those bindings are unchanged.

### Six contiguous REL groups after PR #467

At `71eb80a09`, the new device removals were already on `main`. The remaining
large fragmented containers were screened with `tools/consolidate/relmerge.py`
against their linked MWCC objects. The table records retained merges; ranges are
USA `.text` offsets from the existing retail splits, not new filename evidence.

| Container | Retail range | Functions | MWCC |
| --- | --- | ---: | --- |
| `main_rel/phys.c` | `0xDFBBC..0xE1A00` | 4 | GC/1.3.2 |
| `main_rel/phys.c` | `0xE3778..0xE3C38` | 3 | GC/1.3.2 |
| `main_rel/ghost.c` | `0xEA314..0xEB0D8` | 4 | GC/1.3.2 |
| `profile/profile.c` | `0x0..0x1038` | 13 | GC/1.3.2 |
| `interview/interview.c` | `0xC9C..0x1794` | 2 | GC/1.3.2, `-fp_contract off` |
| `main_rel/sel_static_disp_c.c` | `0x14E2DC..0x14ED00` | 12 | GC/2.0, `-fp_contract off` |

Each pair now builds as one object. The `phys` groups retain the live
`lbl_1_rodata_6780` section-base binding; a wider merge starting at `0xDF6AC`
changed the relocation layout and was not applied. The selection-display merge
needs no pool remap in USA. Japan and PAL still build `fn_1_14EBF8` separately
from the same tracked block under their original compiler profiles; neither
region lost existing source coverage. No retail data ownership moved, and the
five containers are not yet single TUs.

Fresh retail objdiff checks match 38/38 affected source-built functions in USA
(22,044 bytes), 6/6 in Japan, and 4/4 in PAL. The before/after source-built symbol
sets are unchanged, and Ninja links the measured MWCC objects in each region.
All three full builds passed 16/16 independent DTK hashes each; lint reported
zero findings. USA code units fell from 966 to 960, and the affected pool maps
have 90 fewer keys; this is not 90 retired remapping rules or new function matches.

### Customize toolkit renderer declarations

The 67,188-byte `customize/toolkit_b.c` container had 34 compiled objects at
`3304db7da`. A whole-container MWCC probe exposed conflicting declarations of
`fn_1_46B4`, `fn_3_149AC`, and other unused externs. Remove only declarations
unused in their own blocks, and share the identical packet/color records rather
than giving the combined compiler input two definitions of each type. Use the
existing `void` definition of `fn_3_1C8D0` for its three callers: retail passes
the same arguments and none of the calls consumes a return value. Do not
change `toolkit.c`'s separate `fn_3_19F7C` thunk: its retail instructions forward
incoming registers to `fn_3_149AC` without setting up a new argument list.

Merge the contiguous `.text` range `0x2C164..0x2C73C` under GC/1.3.2 with
`-fp_contract off`, retaining the two live pool bindings. The other compiled
objects preserve their section payloads, symbol definitions and relocations.
Fresh retail objdiff reports 41/41 USA toolkit functions and the same source
coverage in Japan (2/2) and PAL (1/1). All three builds pass 16/16 independent
DTK hashes and lint reports zero findings.

The whole-container compile is still blocked by conflicting integer and pointer
declarations of `fn_3_2B750`. The definition indexes six entries per message in
`lbl_3_data_4648`, whose owner has 330 initialized pointers. The next source
repair should reconcile that table and its consumers, not cast one prototype
to match another. A 203-window recheck after declaration cleanup found no
additional confirmed adjacent-group merge.

At `7e05efeb2`, all three message-table consumers were reconciled with the
definition in `lbl_3_data_3780.c`. The retail `fn_3_2B750` uses a 24-byte row
stride and indexes a pointer within that row. A flat pointer array folded both
indices together and mismatched this function; the `CustomizeMessage` record
with six pointers reproduces both operations without a byte view. The table
keeps its original split, alignment, pointer order and relocation bindings.
`fn_3_2B750` and its callers use the shared pointer-returning interface.

The production data object's allocated payload, definitions and 468 relocation
tuples are unchanged. All 81 USA functions across the toolkit containers match
their retail objects; retail hashes and lint pass across all three regions.
The full `toolkit_b.c` input now reaches `fn_1_49738`, where callback, object
pointer and integer declarations coexist. Its actual font-state consumer must
be reconciled before further whole-container merging.

### Selection display and live camera adjacent groups

At `b59b89ca2`, three more independently verified pairs from the contiguous
range screen merged under their existing flags. `sel_static_disp.c` combines
`0x1363F0..0x1368A0` and `0x14083C..0x14108C` in all three versions;
`live_camera.c` combines `0xF3D0..0xFA84` in USA. Each pair retains its live
pool bindings. Retail objdiff confirms all six affected USA functions
(5,044 bytes) and the same four functions as before in Japan and PAL
(3,328 bytes per region). All three 16-target hash sets and lint pass.

### Shared THP bit-reader interface

At `ca231d238`, register-flow inspection of retail `fn_8003D42C` shows that
`r3` is the only incoming argument: the first instruction defines `r4`, and
each path defines `r5` before using it. The bit reader now takes the same
`THPDecoder *` used by THPDec and walks its byte cursor as a pointer. Both the
USA decoder and the Japan/PAL MCU builds use the shared declaration, without
passing the decoder as an integer or relying on an unprototyped call.

Old and new production object signatures are identical (19 retail functions
in USA and seven each in Japan/PAL), and all retail hashes pass. Independent
GC/1.2.5n probes leave the peephole and propagation pragmas in place: removing
either changes code. The DOL map's last multi-object entry still groups the
reader provisionally with the separate ECID register-read leaf. Their contrasting
use (THP decode versus ranking) does not by itself prove a retail TU boundary;
no split or assembly approval changed here.

### Font vertex callback: typed storage and sprite producers

At `cd9471d4a`, `fn_1_49738` stores the supplied callback in font state at
`+0x54`. The font renderer copies it to the draw packet, and the sprite
renderer invokes it with the packet and its vertices. Use the existing public
packet/vertex types to express that path, including the rotated-text callback
array and its top-layer callback. Those callbacks can read the packet's
existing `unk_54` field directly instead of indexing a byte view. Japan/PAL
retain their existing source-built setter with the same callback type.

Retail objdiff verifies 11 affected USA functions and two each in Japan and
PAL. All 48 retail hashes pass with unchanged source registrations. This is
the typed setter and one caller cohort, not a global interface migration:
Customize still needs the shape of the viewport-only `fn_3_2406C` callback,
the shadow forwarding callback, and its renderer arguments reconciled before
its whole-container compile can advance.

At `1479576fd`, the Customize viewport, clipping, and shadow-forwarding
callbacks adopted the recovered packet/vertex type, along with the renderer
arguments and selection-display helper that forward them to the font setter.
The viewport callbacks ignore both inputs. The shadow path forwards both in
order. The Japan shadow object's compiler-local literal moved from `@66` to
`@67`; its relocation still targets `lbl_1_rodata_2750`, and the hash and retail
object checks verify the updated binding.

The affected source registrations are unchanged. Retail comparisons across
the touched containers pass for 171 USA, 42 Japan, and 16 PAL functions, all
48 target hashes pass, and lint is clean. A fresh combined `toolkit_b.c` MWCC
probe now reaches conflicting `fn_1_49514` declarations instead of the callback
setter. No new consolidation was admitted by this probe.

At `530b08816`, Customize adopted the USA font renderer's shared `FontColor`
and `fn_1_49514` signature. Existing packed pool words are accessed through
their RGBA representation without changing their loads or pool bindings;
literal RGBA colors no longer need integer-pointer casts. All 39 checked
baseline object signatures are unchanged, the retail comparisons and all
48 target hashes pass, and lint is clean. The combined `toolkit_b.c` probe
now reaches the selection-display name formatter `fn_1_14EE00`: its current
definition returns the output buffer as an integer, but callers also declare
it as a string pointer. The whole-container split remains unchanged.

At `75ca82b04`, recover the shared string-buffer contracts of `fn_1_14EE00`
and its sibling `fn_1_14EEC4`: both copy a selected name and return the
caller's buffer. Customize, Pilotpoint, and Profile now use those signatures.
Both USA formatters and the shared Japan/PAL `fn_1_14EEC4` match retail.
All 48 target hashes and lint pass, with no source registration changes.
The next whole-container diagnostic is `fn_1_14EF40`. Its callers pass
numeric indices, but the definition used pointer placeholders. A straight
32-bit integer signature changed the USA caller's code; a 16-bit signature
changed the callee as well. Neither experiment was retained.

At `a1f3fa2a5`, inspect the whole `fn_1_14EF40` call chain before widening
or narrowing types. The retail caller passes the three register values
unchanged, and the callee forwards them without extending them. Giving both
`fn_1_14EF40` and its immediate lookup `fn_1_14E9E4` a signed halfword
parameter preserves `fn_1_14EF40`; the lookup then gains an extra `extsh`
before `fn_1_14F608` unless that downstream interface also changes. Leave
the live ABI untouched until that downstream implementation can match.

The whole-file compiler collision was due to an unused pointer declaration
in the Customize prologue, not its live call. Remove that declaration and a
second unused declaration. Both Customize draw paths now use the shared
`FontDrawPacket`, replacing their duplicate packet types and reconciling
the `fn_1_51914`, `fn_1_5158C`, and `fn_1_51990` declarations. All 39
compared production objects, regional source coverage, and 48 hashes are
preserved. The full-file probe now reaches conflicting `fn_1_7F49C`
declarations; no object split changed.

At `cfa11a6b2`, the localized machine-name lookup `fn_1_7F49C` adopted a
shared character-buffer signature in its owner and the compatible caller
cohort. It copies the selected name and returns the same destination pointer.
The existing word-aligned scratch buffers in Profile and Winning retain their
layout. Callers with separately reconstructed integer ABI views were not
migrated in this batch. Customize also uses the existing `MachineParameterRecord`
data owner rather than defining a duplicate partial record at the same symbol.

All 48 retail hashes and lint pass. The machine-name implementation matches
retail, the 39 compared production objects are identical, and regional source
registrations are unchanged. The whole-container probe gets past both the
machine-name declaration and duplicate machine-parameter record; it now stops
at the duplicate `fn_3_1D338_sprite` tag.

### `bg_common.c` declaration reconciliation and `bg_common`/`profile` consolidation

At `e93f87a2e`, reconciled the conflicting per-block declarations in
`src/rel/main_rel/bg_common.c` (unifying the DOL mathutil prototypes,
`lbl_801A6D00`, `lbl_801A63C0`, `fn_1_F2F34`, `lbl_1_bss_38460` via `cloth.h`,
`lbl_1_rodata_78D0`, `lbl_1_bss_85298`, the `fn_1_681C`/`fn_1_6914`/`fn_1_6990`
camera helpers, `fn_1_105CC8`'s by-value `Color` arguments, and `fn_1_103FCC`'s
callback signature, and dropping unused externs in `fn_1_106CAC`). This retired
`bg_common.c`'s sole remaining `noprologue` block (`fn_1_103FCC`).

Four verified consolidations then collapsed `rel/main_rel/bg_common.c` from 12
units to 6 (all built with `GC/2.5`, retiring 2 pool remaps and 2 primers) and
`rel/profile/profile.c` from 18 units to 17 (`fn_16_607C.c..fn_16_6508.c`,
retiring 1 pool remap and 1 primer). Japan and PAL regional fragments for
`fn_1_105AB8` and `fn_1_106CAC` were preserved in
`config/GFZE01/regional_fragments.json`. All three regional builds (GFZP01,
GFZJ01, GFZE01; 16/16 hashes each) and `fzgx lint` (0 findings) pass.

### `title/operation.c` declaration reconciliation and `fn_8_A954..fn_8_ABBC` merge

At `999572e05`, unified conflicting per-block extern declarations across
`src/rel/title/operation.c` (`fn_1_49410`, `fn_1_4D0A0`, `fn_1_495A0`,
`fn_1_49738`, `fn_1_5233C`, `fn_8_CC4C`, `fn_1_A7024`, `fn_80008BA8`,
`fn_1_4630`, `fn_1_46B4`, `fn_1_A1588`, `fn_1_F7870`, `lbl_8006D21C`,
`mathutil_mtxA_rotate_z`, `lbl_1_bss_96A`, and `fn_1_9E14C` in the non-macro
callers), removing 13 `(u32)` function-pointer casts at `fn_1_49738` call sites.

This unlocked a verified pooled consolidation of `fn_8_A954.c..fn_8_ABBC.c`
(`rel/title/operation.c` 30 → 29 units, -1 `mwcc_pool` remap, -1 primer).
All three regional builds (GFZP01, GFZJ01, GFZE01; 16/16 hashes each) and
`fzgx lint` (0 findings) pass.

### Pooled + `.data` jump-table consolidations across three TUs

At `3cf784f78`, scanned adjacent REL unit pairs where one unit is `.text`-only
with a pool remap (`.rodata`/`.bss` only) and its neighbor owns a `.data` jump
table — a combination skipped by both `apply_reloc_derived_multi_primer.py` and
`apply_multisection_rels.py`. Three USA-only pairs passed full compilation,
relocation-derived pool retargeting (leaving the local `.data` jump table
unremapped), and 16-target linking:

- `rel/customize/_prolog.c`: `fn_3_6270.c..fn_3_6540.c` (`.text 0x6270..0x679C`, `.data 0x1698..0x1930`; 51 → 50 units)
- `rel/main_rel/sel_static_disp.c`: `fn_1_13B548.c..fn_1_13C5EC.c` (`.text 0x13B548..0x13CCF8`, `.data 0x41DF0..0x41E50`; 38 → 37 units)
- `rel/main_rel/sel_static_disp_c.c`: `fn_1_14E2DC.c..fn_1_14ED00.c` (`.text 0x14E2DC..0x14F118`, `.data 0x462B8..0x46300`; 37 → 36 units)

Regional source coverage is unchanged (all six merged units were `GFZE01`-only).
All three regional builds (GFZP01, GFZJ01, GFZE01; 16/16 hashes each) and
`fzgx lint` (0 findings) pass.

### `interview.c` prototype reconciliation and two pooled consolidations

At `54894014f`, reconciled conflicting per-block prototypes across
`src/rel/interview/interview.c` (`fn_1_12CB04`, `fn_1_12C930`, `sprintf`,
`fn_17_74C0`, `fn_17_4214`, `fn_17_7728`, `camera_get_state_object`,
`fn_17_849C`, `fn_1_4F734`, `fn_1_935E4`, and `fn_1_97204`).

This unlocked two verified pooled consolidations on `GC/2.5` (`-fp_contract off`):
- `fn_17_3E08.c..fn_17_424C.c` (2 → 1 unit)
- `fn_17_802C.c..fn_17_849C.c` (2 → 1 unit, -1 `mwcc_pool` remap, -1 primer)

`rel/interview/interview.c` drops from 50 to 48 units; all four merged units
were `GFZE01`-only. All three regional builds (GFZP01, GFZJ01, GFZE01; 16/16
hashes each) and `fzgx lint` (0 findings) pass.

### `customize/_prolog.c` prototype reconciliation and four consolidations

At `7662861ae`, unified conflicting per-block prototypes across
`src/rel/customize/_prolog.c` (`fn_1_435C`, `fn_1_426C`, `strcpy`, `strstr`,
`fn_3_4A84`, `fn_3_6AC4`, `fn_3_7360`, `fn_80008BA8`, `fn_80008BEC`,
`fn_1_F809C` in `fn_3_7360`, `fn_1_12A2B8`, and `fn_1_12A2D0`).

This unlocked four verified `GC/1.3.2` consolidations, reducing
`rel/customize/_prolog.c` from 50 to 46 units:
- `fn_3_4A84.c..fn_3_4BEC.c` (unpooled, all regions)
- `fn_3_6AC4.c..fn_3_6D2C.c` (pooled, `GFZE01`)
- `fn_3_6F90.c..fn_3_7038.c` (pooled, `GFZE01`)
- `fn_3_7360.c..fn_3_7594.c` (pooled, `GFZE01`)

Japan and PAL regional fragments for `fn_3_6D2C.c` and `fn_3_6F90.c` were
preserved in `config/GFZE01/regional_fragments.json`. All three regional builds
(GFZP01, GFZJ01, GFZE01; 16/16 hashes each) and `fzgx lint` (0 findings) pass.

### Route remaining REL `__abs` intrinsics through `PPC_ABS`

At `c9d56d364`, replaced the last six direct `__abs(offset)` compiler intrinsic
calls in REL source (`src/rel/option/name_entry.c`, `src/rel/sel/name_entry.c`,
and `src/rel/title/name_entry.c`) with the existing `PPC_ABS(offset)` wrapper in
`include/ppc_intrinsics.h`. Under `__MWERKS__`, `PPC_ABS` expands identically to
`__abs`; all three compiled objects are byte-identical to baseline, leaving zero
direct CodeWarrior intrinsic calls in REL code (the two remaining regex matches
in `scope_metrics.py` are inside comments). All three regional builds (GFZP01,
GFZJ01, GFZE01; 16/16 hashes each) and `fzgx lint` (0 findings) pass.

### Sofdec SUD and SFX own their diagnostic and tag strings

`sud_lib.c` owns `.rodata 0x0..0x50` (the CRI SUD version banner and four
header markers); `sfx_set.c`, previously built as `fn_12_68C.c`, owns
`.rodata 0x50..0x60` (the two tags passed to `SJ_SearchTag`). The existing
Sofdec TU map and GX call relocations agree on the boundary. Both files
emit ordinary `const char` arrays with measured alignment. The SUD
object emits 0x49 bytes; the linker supplies the zero alignment tail up
to 0x50. The former combined `lbl_12_rodata_0.c` import and its seven
provenance records are retired.

Separate BSS probes did not land: a typed timer record reproduced the
writer, but both readers addressed the record base with load offsets
instead of materializing the clock member's address. The decoder-table
probe emitted the 0x40-byte buffers in reversed order under the existing
compiler profile. The original BSS splits are unchanged.

### `emb_paste_editor.c`: merge the adjacent input handlers at `0x10260..0x106FC`

`fn_3_10260` now uses the shared editor state and paste-slot declarations.
Its two output addresses are slot fields `unk_10` and `unk_14`, at
`0x30` and `0x34` including the enclosing slot header. Dropping an unused
conflicting `fn_3_12FD4` declaration from the common prologue lets the
two blocks compile together under their existing GC/2.5 profile.
USA goes from 14 to 13 build units: the combined object matches all 1,180
retail text bytes and all 59 relocation tuples. Japan and PAL keep their
unchanged standalone `fn_3_104C4` object from the same tracked source.

Next, `fn_3_10B68` needs only the button state, the four editor-state
members it reads or clears, and the sound call. Compile it without
the broad common prologue and join it to `fn_3_10CB8` under the same
GC/2.5 profile (`0x10B68..0x113AC`). USA goes from 13 to 12 build units:
2,116 text bytes and 64 relocation tuples match the combined retail
object exactly. Japan and PAL keep byte-equivalent standalone objects.
`fn_3_106FC` is unchanged: the controller/BSS type probe could compile
next to both adjoining groups but changed its relocation sites.

### Sofdec `uty_ppc.c` builds as one mixed translation unit

The existing map puts the two GQR leaves at `0x33664..0x336CC` and
the C header scanner at `0x336CC..0x3379C` together. The first two
have donor-size evidence; the scanner's membership remains inferred
from its neighbors, as recorded in the map. Move the unchanged retail
GQR instructions into two scoped CodeWarrior `asm` functions guarded by
`__MWERKS__` (see the movie GQR audit). No matching-only assembly was
added. Share the GQR prototypes and the existing `MwsHeaderInf` layout
in `sofdec/uty_ppc.h`; the C routine uses the typed member instead of
byte-offset writes. This retires two standalone assembly build units,
not two original assembly routines.

### Ten whole Sofdec objects use their mapped filenames

The exact ordered function lists in `config/GFZE01/movie_module/tus.json`
identify `sfx_inf.c`, `sfx_sud.c`, `mcp_not.c`, `mpv_emp.c`, `mpv_mc.c`,
`sfd_tmr.c`, `cmptime.c`, `memcpyd.c`, `memsetd.c`, and `cftcoladj.c`.
The move updates the build split and 22 ledger paths, with no changes to
bodies, range boundaries, compiler profiles, or regional source coverage.
The compiled objects agree with the pre-move objects in allocated sections,
symbol extents and relocations in all three regions.

The retail `mpv_mc.c` copy routine `fn_12_E0C8` is the only consumer of
the 16-byte default record at `.rodata 0x928..0x938`. It now owns the
typed zero-initialized `const` record. The preceding `0x890..0x928`
banner and callback-bearing table are still owned by the standalone
import used by the neighboring assembly initializer `fn_12_D0B8`.

### `fn_12_3D624.c` and `cftfx.c` own their native CFT `.data` objects

At `e6f80aa75`, retired the standalone data-import unit
`rel/movie_module/data/lbl_12_data_E98.c` (`.data 0xE98..0xEE8`, three symbols,
three `explicit_zero_data` pragma pairs, and its generated header) by moving
each definition into its sole consumer TU with native C types:

- `src/rel/movie_module/fn_12_3D624.c`: owns `lbl_12_data_E98` (`.data 0xE98..0xEA0`, pointer to `lbl_12_rodata_2E10` + null word)
- `src/rel/movie_module/cftfx.c`: owns `lbl_12_data_EA0` and `lbl_12_data_EC4` (`.data 0xEA0..0xEE8`, both `CFTMtx3D` color-conversion matrices)

Removed the retired `movie_module:lbl_12_data_{E98,EA0,EC4}` records from
`state/dataimports/GFZE01.json`. Both TUs emit exact `.text` and `.data`
against retail; all three regional builds (GFZP01, GFZJ01, GFZE01; 16/16 hashes
each) and `fzgx lint` (0 findings) pass.

### `THPDec.c` and `ADXT_InsertHdrSfa.c` own their native `.bss` buffers

At `a65035259`, used `tools/consolidate/tu_define.py --apply` to move two
single-consumer DOL `.bss` imports directly into their owning TUs:

- `src/dol/thp/THPDec.c`: owns `lbl_801788C0` (`.bss 0x801788C0..0x801789C0`, `f32[64]`), retiring `dol/data/lbl_801788C0.c`
- `src/dol/ADXT_InsertHdrSfa.c`: owns `lbl_8017B160` (`.bss 0x8017B160..0x8017B1A0`, `unsigned char[0x40]`), retiring `dol/data/lbl_8017B160.c`

Both retired records were removed from `state/dataimports/GFZE01.json`. All
three regional builds (GFZP01, GFZJ01, GFZE01; 16/16 hashes each) and
`fzgx lint` (0 findings) pass.

### `mathutil.c` owns its native `.data` lookup tables

At `ab1ab55b2`, used `tools/consolidate/tu_define.py --apply` to move three
contiguous single-consumer DOL `.data` lookup tables directly into
`src/dol/av/mathutil.c` (`.data 0x80132820..0x8015A860`): `lbl_80132820`
(`f32[16392]`), `lbl_80142840` (`f32[16392]`), and `lbl_80152860` (`f32[8192]`),
retiring `dol/data/lbl_80132820.c`, `dol/data/lbl_80142840.c`, and
`dol/data/lbl_80152860.c` along with their `state/dataimports/GFZE01.json`
records. Recorded the matching symbol extents in `config/GFZJ01/symbols.txt`
and `config/GFZP01/symbols.txt` so all three regions build `mathutil.c` with
its native `.data` tables. All three regional builds (GFZP01, GFZJ01, GFZE01;
16/16 hashes each) and `fzgx lint` (0 findings) pass.

### `adx_sje.c` owns its native `.data` and `"(c)CRI"` signature string

At `0a8f647bd`, moved `lbl_8012B8F8` (`s32 = 4096`), `lbl_8012B8FC`
(`const char *`), and its `"(c)CRI"` `.rodata` string (`0x80090978..0x80090980`)
directly into `src/dol/adx/adx_sje.c`, retiring `dol/data/lbl_8012B8F8.c`,
`include/dol/data/lbl_8012B8FC.h`, and their `state/dataimports/GFZE01.json`
records, and trimming `dol/data/lbl_80090970.c` to `0x80090970..0x80090978`.
Added matching symbol extents in `config/GFZJ01/symbols.txt` and
`config/GFZP01/symbols.txt`. All three regional builds (GFZP01, GFZJ01, GFZE01;
16/16 hashes each) and `fzgx lint` (0 findings) pass.

### `camera_b.c` `noprologue` retirement and `fn_1_A888..camera_update_transition` collapse

At `49a509121`, unified `src/rel/main_rel/camera_b.c` prologue declarations
(`lbl_1_rodata_200` as `const u8[]`, `fn_1_8627C`, `fn_1_862D4`, `fn_1_86634`,
`fn_1_6514`, `fn_1_AEB8`, `fn_1_715C`, `camera_get_entry_field_0xa4`,
`fn_1_40BB4`, `fn_1_F2F34`, `fn_1_86678`), retiring 8 of 9 `noprologue` blocks
(`fn_1_A888`, `fn_1_AA54`, `fn_1_ABAC`, `camera_get_position_delta`,
`camera_reset_transition`, `fn_1_AFC8`, `camera_get_target_orientation`,
`fn_1_B4D4`) and collapsing `fn_1_A888.c..camera_update_transition.c` (3->1,
`camera_b.c` 6->4 units, -1 `mwcc_pool`). Preserved `GFZJ01`/`GFZP01` regional
fragments for `fn_1_A888.c` and `fn_1_ABAC.c` in
`config/GFZE01/regional_fragments.json`. All three regional builds (GFZP01,
GFZJ01, GFZE01; 16/16 hashes each) and `fzgx lint` (0 findings) pass.

### `ahx_synthobj.c` and `adx_errs.c` own their native `.bss` buffers

At `7da7ffe50`, moved `lbl_80187380` (`AhxSynth *[16]`) and `lbl_801873C0`
(`u32[6]`) directly into `src/dol/ahx/ahx_synthobj.c` (`.bss 0x80187380..0x801873D8`)
and `lbl_8017B038` (`signed char[288]`) into `src/dol/adx/adx_errs.c`
(`.bss 0x8017B038..0x8017B158`), retiring `dol/data/lbl_80187380.c`,
`dol/data/lbl_801873C0.c`, `dol/data/lbl_8017B038.c`, and their
`state/dataimports/GFZE01.json` records, and recording matching symbol sizes in
`config/GFZJ01/symbols.txt` and `config/GFZP01/symbols.txt`. All three regional
builds (GFZP01, GFZJ01, GFZE01; 16/16 hashes each) and `fzgx lint` (0 findings)
pass.

### `reset.c` owns its native `OSPanic` strings

At `183bba0cc`, replaced `OSPanic(&lbl_1_data_3DBC0, 0x76, lbl_1_data_3DBC8)`
with `OSPanic("reset.c", 0x76, "NANDEYANEN!\077\n")` in
`src/rel/main_rel/reset.c` (`.data 0x3DBC0..0x3DBD8`), retiring
`rel/main_rel/data/lbl_1_data_3DBC0.c`, its `include/rel/main_rel/reset.h`
externs, and its `state/dataimports/GFZE01.json` records. All three regional
builds (GFZP01, GFZJ01, GFZE01; 16/16 hashes each) and `fzgx lint` (0 findings)
pass.

### `camera_b.c` `fn_1_A888..fn_1_AFC8` collapse (4->3 units)

At `c23660a27`, moved `fn_1_AFC8`'s `.fzgxpool` literal-pool primer to the top
of `fn_1_A888` in `src/rel/main_rel/camera_b.c` so `fn_1_A888`'s conversion
literal no longer shifts `fn_1_AFC8`'s pool offsets, collapsing
`fn_1_A888.c..fn_1_AFC8.c` (2->1, `camera_b.c` 4->3 units, -1 `mwcc_pool`).
The merged 3,740-byte `fn_1_A888.c` matches both `GFZE01` and `GFZJ01` directly,
retiring the `GFZJ01` regional fragments for `fn_1_A888.c`, `fn_1_AEB8.c`,
`camera_update_transition.c`, and `fn_1_ABAC.c` (while keeping `GFZP01`
coverage). All three regional builds (GFZP01, GFZJ01, GFZE01; 16/16 hashes each)
and `fzgx lint` (0 findings) pass.

### `bg_common.c` `fn_1_105BD8..fn_1_106084` collapse (-1 unit, -1 `mwcc_pool`, -1 primer)

At `ad44f92c5`, removed the duplicate `.fzgxpool` literal-pool primer in
`fn_1_106084` (`src/rel/main_rel/bg_common.c`) so it shares `fn_1_105CC8`'s
identical `lbl_1_rodata_78D0` primer, collapsing `fn_1_105BD8.c..fn_1_106084.c`
(2->1 on `GC/2.5`, -1 `mwcc_pool`, -1 `.fzgxpool` primer). All three regional
builds (GFZP01, GFZJ01, GFZE01; 16/16 hashes each) and `fzgx lint` (0 findings)
pass.

### `interview.c` builds whole and owns the module's data (2026-12-07)

`interview.c` (the whole `interview` REL: `.text` 0x0..0x9618, 79 functions) is one source file and one unit, GC/2.5 with `-fp_contract off`,
matching in GFZE01; the 10 previously matched Japan/PAL units stay in `interview_regional.c` until that TU matches those releases whole. The unit
defines `.rodata` 0x0..0x324, `.data` 0x0..0x6455E and `.bss` 0x0..0x370 itself: no pool map, no data unit. Retired: 47 code units (37 of them
pool-mapped), all 12 interview data units and their 50 import records, every `.fzgxpool` primer and pool layout object of the file.
`relmerge.py --own` merges without a pool map when the merged object's data sections equal retail's (compare them first).

What decided it (the draft started at 18 differing functions):

- **Cast views over the TU's own globals.** `(Struct *)&lbl_17_bss_0`, `((T **)lbl_17_bss_D8)[i]` and similar views schedule and colour differently
  from the plain object in the whole file. Direct globals with one real type closed most functions: `lbl_17_bss_10` is an `InterviewEntry *`,
  `lbl_17_bss_8` the projector, `lbl_17_bss_170` one record, the `lbl_17_bss_D8` slots carry the `+0x148` list record and a `Vec3` at `+0xA8`
  (`fn_17_65F4` copies a whole vector there; component stores do not match).
- **Callee prototypes from their definitions.** `fn_1_8F198(void *, s32, u32, u32)` and `s16 fn_1_97F1C(u8 *, s16)` (rob.c) decide `extsh` against `mr`.
- **`.bss` order.** The first-access stub touches `.data` before `.bss`.

Marked devices (6): four layout stubs that the link strips (`strip_allow.txt`: `.bss` first-access order and the literals at `.rodata` 0x2C, 0xF8/0x100
and 0x200), `fn_17_3E08`'s pool reads through a pointer (literals colour `row_x`/`row_z` f2/f3 against retail's f3/f2, also in the old per-function
unit; no spelling, order, type or pragma moves them), and `lbl_17_rodata_1B8`, a non-const object in `.rodata` (a `const` definition goes to `.data`
under GC/2.5 or swaps the copy's registers).

### `live_camera.c` builds whole and owns its data (2026-12-07)

`live_camera.c` (`.text` 0xDA34..0x1304C, 37 functions) is one unit (`rel/main_rel/live_camera/fn_1_103B0.c`, GC/1.3.2) matching in GFZE01, GFZJ01 and GFZP01
(the J and P differences are `#if VERSION` guards: the language tables and `fn_1_F3D0` of the PAL build, the Japanese strings and texture ids; the regional copies are gone). The unit defines `.rodata` 0x4E0..0x6B0 (the TU's literal pool),
`.data` 0x43B8..0x5180 and `.bss` 0x1148..0x1800 itself: no pool map, no primer. Retired: 10 code units (8 pool-mapped), the data units
`lbl_1_rodata_4E0`, `lbl_1_bss_17D0`, `lbl_1_bss_17F0`, `lbl_1_bss_17F8` and their 28 import records, every `.fzgxpool` primer and layout
object of the file and its `noprologue` flags. The prologue no longer includes the generated `rel/main_rel/live_camera.h` (it described the
TU's own objects from outside, with a stale `lbl_1_bss_17D0` layout); it keeps that header's types and the externs of other TUs' objects.

What decided it:

- **The pool is literals.** Reads of the pool's own symbols (`lbl_1_rodata_580`, `lbl_1_rodata_4F4[0]`, `ro->unk_B8` through a pointer to
  the pool) become the literals they hold; only then does the compiler lay the pool out itself.
- **Section-base views become the objects.** `fn_1_FA84` and `fn_1_12620` read `.data`/`.bss` through a base pointer plus offset; written
  against the named objects they match (MWCC addresses a TU's objects off one base by itself). `.bss` 0x17E8/0x17EC are objects of their own
  (retail addresses them off the section base, not as fields of `lbl_1_bss_17D0`); 0x17B8 is signed (`cmpw`).
- **Scope a function's pragma.** `fn_1_11544`'s `fp_contract off` device had no reset; in the whole file it turned contraction off for
  every later function (`fn_1_11E98` lost its `fmadds`).
- `fn_1_FB50` keeps retail's `value * 0.8` operand order only with the constant in a variable (a literal operand goes first).

Marked devices (4): `live_camera_layout_rodata_130` and `_1c8`, stubs the link strips (`strip_allow.txt`) that place literals of code the
retail link removed (0x130..0x14F: 17.0, -1.0, 0.4f, 0.4; 0x1C8: 0.03; read by no function in the USA build); `live_camera_layout_rodata_cc`,
which creates `fn_1_10AF0`'s case-3 literals ahead of case 0's (retail's pool order; swapping the cases fixes the pool but not the code, and
moving the case-3 code into an inline helper changes neither); and `live_camera_up`, a non-const object in `.rodata` (a `const` or
`static const` vector is copied before the locked-cache stores, 10 lines). `relmerge.py --own` now pairs a named object the merged unit
defines with the retail name at its address. `symbols.txt` keeps the dtk name `lbl_1_rodata_63C` for `live_camera_up`.

### Collapse preparation: pragma scope, pool literals, the scratch kit (2026-12-07)

- **Pragma scope (lint P1).** 42 REL blocks set an optimizer pragma without resetting it. Per-function units hide a
  leak; a whole-TU compile spreads it to every later function (`fn_1_11544`'s `fp_contract off` cost `fn_1_11E98` its
  `fmadds` in `live_camera.c`). `pragma_reset.py --apply` simulates each unit's pragma state in compile order (`reset`
  pops, `push`/`pop` save and restore), appends the resets and writes an inherited setting at the start of a later
  block of the same unit (`coli_b.c fn_1_27DE4` inherits `fp_contract off`, 16 sort comparators of
  `sel_static_disp_c.c` inherited `opt_lifetimes off`). 23 units compared byte-identical in every region they build for.
  `pragma_prune.py` then removed the 27 setters that changed no unit (all 16 inherited comparator settings among them),
  and 6 orphan resets went (a no-op per function; whole-TU they would pop a prologue setting).
  `pilotpoint.c`'s `pop` moved from `fn_14_7E04` into `fn_14_7584`, where its `push` is (one unit, same text).
- **Pool literals.** `pool_literals.py` replays the `live_camera.c` rewrite from its pre-collapse source
  (9 reads became `0.75`, `0.8`, `0.05f`, `55.0f`, `0.0f`, as landed; it leaves the `ro->` pointer view for hand work).
  The retail read form does not distinguish a literal from a named `const` object: GC/1.3.2 loads both by their own
  address, and in `ghost.c` (54 pool floats) and `sel_static_disp.c` (154) every read has that form. A per-function unit
  is no test either: its primers put the unit's literals into one anonymous section, which MWCC addresses off one
  hoisted base (`fn_1_F23E8`: `...rodata.0` in r30), unlike either retail form. Only the whole-TU compile decides.
- `live_camera_up` is now the name of `.rodata` 0x63C in all three regions (`sync_symbols.py --rename-map`, then
  `fzgx rename --map` and `rename_regions.py`).

### `_prolog_b.c` and `alloc.c`: a TU boundary inside a map gap (2026-12-09)

`_prolog_b.c` was the second half of `main_rel`'s unassigned TU-map prefix (10 code units, 49 functions, `.text`
0x1304..0x4928). Its tail is the beginning of `alloc.c`, not part of the pad/input TU:

- **Section base.** `fn_1_44B4` and `fn_1_451C` store to three `.bss` objects (0xDC0, 0xDC4, 0xDC8) and retail addresses
  them off a base at 0xDB8. MWCC uses the section base for a function that touches three or more objects, so the TU
  that holds these functions starts its `.bss` at 0xDB8, not at the pad TU's 0x978. As separate scalars they also
  reproduce retail's scheduling (`li r0,-1` between the two stores), which the old one-struct view did not.
- **Shared object.** "Cannot free memory." (`.data` 0x2C9C) is the panic message of `fn_1_46B4`/`fn_1_4730` and of
  `alloc.c`'s `fn_1_4928`, whose `__FILE__` string "alloc.c" follows it at 0x2CD0.
- **Adjacency.** `alloc.c`'s committed ranges start at `.rodata` 0x160, `.data` 0x2CD0 and `.bss` 0xF58, exactly where
  `_prolog_b`'s functions from `fn_1_4404` on stop using data (`.rodata` none, `.data` 0x2C70..0x2CD0, `.bss`
  0xDB8..0xF58).

Result: `_prolog_b.c` is one GC/1.3.2 `-inline on,noauto` unit (`.text` 0x1304..0x4404, 37 functions) that owns `.rodata`
0x70..0x160, `.data` 0x2A40..0x2C70 and `.bss` 0x978..0xDB8, and `alloc.c` (GC/2.5, `-inline auto`) now spans `.text`
0x4404..0x5124 (28 functions) with `.data` 0x2C70..0x2CF8 and `.bss` 0xDB8..0xF68. 10 code units and 20 data units
retired; no `.fzgxpool` sections remain. Under `-inline auto`, `fn_1_4630` is `fn_1_45D0` inlined plus a zero fill: it
matches only when `fn_1_45D0` is written with early returns (each `return` becomes an assignment to one result
variable, which shares r31 with `heap`). `fn_1_451C` is now natural C (the lifter had dropped
`fn_80008E84`'s argument, the stored heap handle still in r3). Japan/PAL keep the four committed units that built for
those regions (`fn_1_17C8`, `fn_1_3238`, `fn_1_451C`, `fn_1_45D0` groups) in `_prolog_b_regional.c`.

Marked devices (2), both stubs the link strips (`strip_allow.txt`): `prolog_b_layout_order` (first accesses in
address order; MWCC emits tentative `.bss` in first-access order and every compiler from 1.2.5n to 2.7 gives the same
non-retail order without it) and `prolog_b_rodata_f0` (the unread `0.1` at `.rodata` 0xF0). `alloc.c`'s 8 unreferenced
bytes at `.bss` 0xDB8 are two `= 0` scalars (`lbl_1_bss_DB8`, `lbl_1_bss_DBC`): storage that no surviving function reads.

### `bg_common.c`: one unit from `fn_1_102FD0`, with its loader thread (2026-12-09)

`bg_common.c` was a flat GC/1.3.2 unit (`fn_1_102FD0`..`fn_1_1030D4`, 8 functions, which the TU map gave to `cloth.c`
by text range), one block unit (27 functions) with a `.rodata`/`.bss` pool map and its primers, and 7 data units.
They are one TU:

- **Section base.** The pool reads of `fn_1_103264`..`fn_1_106084` are addressed off `.rodata` 0x78D0, the `60.0f` of
  `fn_1_102FD0`, and the signed int-to-float constant at 0x78D8 serves both groups (MWCC dedupes it only within one
  TU). `.bss` is addressed off 0x85280 on both sides as well.
- **Whole compile.** The file compiles as one GC/2.5 unit (default `-inline auto`) that matches all 35 functions and
  reproduces `.rodata` 0x78D0..0x7A48, `.data` 0x3F188..0x3F428 and `.bss` 0x85280..0x86EC0 byte for byte.

What the whole-TU compile asked for, all natural C:

- **`.bss` is real objects.** The old `lbl_1_bss_854B8` (0x1A08) and its `__fzgx_offset_` scalars are 21 objects: the
  0x10-byte model header, the streaming tables and `ARQRequest`, an `OSThread` (0x318) at 0x85B98, and its 0x1000-byte
  stack declared `__attribute__((aligned(32)))`, which lands at 0x85EC0 with no gap filler. `lbl_1_bss_85280` is two
  `= 0` scalars, so they lead the section; that is the measured `.bss` order law, not a primer. The functions that
  used a hand-built section base (`base + 0x248`, `+ 0x908`, `+ 0x918`) now name the objects.
- **Thread-shared state is `volatile`.** `fn_1_106CAC` runs as the loader thread and writes the loader state (0x854C8)
  and flips the double-buffer index (0x85B88). Retail keeps their stores in program order. With plain objects MWCC
  hoists the state store above the index store; with both declared `volatile` it matches.
- **Colours are compound literals.** `fn_1_105AB8` writes two `GXColor`s from `.rodata` 0x7A0C/0x7A10 in strict
  load/store order. `static const` objects (any scope, any spelling: struct, `u32`, arrays, a reused local) let the
  scheduler hoist the second load, and non-`const` objects reproduce the code but land in `.data`.
  `(Color){ 0x60, 0x60, 0x60, 0xA0 }` gives retail's code and its `.rodata` position.
- **Constant locals change FPR coloring.** With pool reads turned into literals, `v25 = 1.0f`-style locals are propagated
  and the callee-saved FPR permutation moved. A two-stage declaration-order search on the lifted locals (move one
  variable per stage, 0.2 s per whole-TU compile) closed it in two moves. `v42 = v42 + 1.0f` became `v42 += 1.0f`, and
  the far vector of `fn_1_104730` reuses the `a`/`b` locals the near vector uses (written with the constants inline,
  the product operands swap).
- **Literal order.** `-20.0f` sits before `fn_1_104730`'s constants, so the start-of-course reset is a static helper
  (`bg_common_start_records`, inlined into `fn_1_1049E0` and stripped: `strip_allow.txt`) defined before
  `fn_1_104730`. The six spot offsets are separate `static const f32`s; one struct of them pools differently.

The TU no longer includes `bg_common.h` or `cloth.h`: it defines its own model and model-list views. `bg_common.h`
stays as committed for `bg_common_regional.c` (a regenerated one retypes `lbl_1_bss_85288`, which a Japan/PAL
fragment declares as `u32[2]`). The Japan/PAL fragments `fn_1_105AB8` and `fn_1_106CAC`, which took their blocks from
`bg_common.c` itself, moved into `bg_common_regional.c` with the committed prologue. 2 code units and 7 data units
retired; no `.fzgxpool` sections, pool maps or marked devices remain. `fn_1_103264` keeps its inherited
block-scoped `opt_common_subs off` (still required); its `fzgx_live` carrier is gone. `cloth.h` was regenerated (it no
longer declares `lbl_1_bss_85280`).

### `load.c`: one unit for the ARAM loader (2026-12-09)

`load.c` (`fn_1_4502C`..`fn_1_47A60`, 47 functions) was 13 GC/1.3.2 block units with per-block `.bss` views, pool
maps and `.fzgxpool` order primers, plus 9 data units. It is one unit now: it matches all 47 functions and reproduces
`.rodata` 0xF88..0xFD0, `.data` 0x6730..0x67E9 (strings and the jump table of `fn_1_451E4`) and `.bss`
0x384C0..0x3DFF8 byte for byte. `.data` from 0x67F0 (the bitmap-set tables, 3,000 objects up to 0x1A368) stays
in its data unit for now; the TU map gives it to `load.c`.

- **Real objects with real types.** The views (`u32[179]` at 0x3DD28, `u32[5632]` at 0x384D8, byte views of the
  ring indices) are 22 objects: `LoadSlot[0x400]` (flags, id, ARAM address, size), `LoadCommand[0x200]`, the
  streaming `LoadWork` with its `LoadFile` (the DOL file layer's handle: kind, `DVDFileInfo`), one `ARQRequest`,
  the 16-entry ARQ ring (requests, busy flags, callbacks) and its two `u8` indices, the allocation cursor and
  ARAM bounds. `LoadHandle` (kind, `LoadFile`, `LoadSlot`) types the open/read/size functions. The hand-built
  section bases of `fn_1_45E98`, `fn_1_465D0`, `fn_1_469BC` and `fn_1_46A8C` now name the objects.
- **`.bss` order is first use, after the `= 0` objects.** Plain objects (static or global) land in first-access
  order (`fn_1_4502C` touches the slot table first). Retail has the queue indices, the stream state and the ring
  indices at 0x384C0..0x384D5 before the table, so those seven are `= 0` definitions, which lead the section in
  definition order. The "reverse declaration order" noted in the old `fn_1_451E4` block was its order primer.
- **Callback-shared state is `volatile`.** 0x384C8 (DVD callbacks `fn_1_45BA4`/`fn_1_45BE0`), 0x384CC (ARQ
  callback `fn_1_451D4`) and 0x384D0 (ARQ callback `fn_1_45890`): with 0x384D0 plain, `fn_1_4502C`'s stores
  reorder.
- **Signedness from compares.** `cmpwi`/`cmpw` on equality decide the types: 0x3DD28 is `s32`, a command's
  argument is `s32` (compared with a slot id), `LoadFile.kind` is `u32` (`cmplwi` in `fn_1_46838`). The queue
  writer `fn_1_46BFC` reads the head through `(u32)`, as the other writers read it into a `u32`; read signed,
  MWCC adds an `mr`.
- **Inlining.** Under `-inline auto`, `fn_1_45AD4` (ring busy) is inlined into `fn_1_45E98` and `fn_1_46144`, and
  `fn_1_467F4`/`fn_1_469BC` into `fn_1_46EE8`/`fn_1_4706C`, so those call the functions now (the old blocks had
  copies). `fn_1_46144`'s next-free-slot loop is not `fn_1_45CD8`: it breaks where `fn_1_45CD8` returns, and
  inlining `fn_1_45CD8` adds branches.
- `fn_1_45E98` returns its result (retail leaves it in r3 for `fn_1_45730`). The ARQ and DVD callbacks take their
  SDK arguments.

Japan/PAL: the unit is USA-only. The committed units that also built for Japan and PAL (`fn_1_45730`, `fn_1_45850`,
`fn_1_45AD4`, `fn_1_45E98`, `fn_1_469BC` groups) are kept for those regions in `load_regional.c`
(`relmerge.regional`). `load.h` stays as committed: the regional file and the 0x67F0 data unit use it. 13 code
units and 9 data units retired; no `.fzgxpool` sections, pool maps or marked devices remain.

### `profile.c` and `profile_b.c`: the profile module as two whole TUs (2026-12-10)

`files/fze.profile.rel` (0x0..0x6D48) is two TUs, as `tus.json` already recorded. `profile.c` (0x0..0x2560) was one
collapsed unit that borrowed its literals through a `.fzgxpool` primer and a pool map; `profile_b.c`
(0x2560..0x6D48) was 13 block units (15 functions) plus three data units.

- **Ownership by base registers.** Every `profile_b.c` reader addresses `.rodata` off 0x58 and `.data` off 0x82DB0,
  so those are its section starts. `profile.c`'s `.bss` base never reaches past 0x220, and by the section-base law
  (no base when the function touches an aggregate at a section offset >= 0x8000) `fn_16_1038` could not keep a
  base over `lbl_16_bss_0` if it owned `lbl_16_bss_B0B8`: the objects at 0x220..0x860C8 are not `profile.c`'s.
  They are not `profile_b.c`'s either: retail lays them out in address order, while `profile_b.c` touches 0x860C0
  first and never touches 0xB0B4 (MWCC 1.3.2 measured: first-access order, unreferenced objects last; a file of
  definitions alone is laid out in reverse definition order). They stay in the `.bss`-only unit
  `rel/profile/data/lbl_16_bss_0.c`, which is defined in reverse address order.
- **`profile_b.c` was rewritten as plain C** (no devices, no `fzgx_` names). The caption table is
  `char *lbl_16_data_82F28[17][6]` with its strings (English, four empty languages, Japanese); the portrait and
  emblem id tables follow it, then each function's strings in first-use order, then `fn_16_6834`'s jump table.
  Each function's `.rodata` run starts with its colour: a block-local `FontColor c = {..}` (aggregate templates are
  created at parse time, before the function's scalar literals); packet colours are compound literals. The
  pool-read views of `fn_16_6834`, `fn_16_6B24` and `fn_16_6CD8` are native literals (`return 0.05f * v` after a
  41-case switch). All three sections are byte-identical to retail on the first compile.
- **Laws measured here.**
  `fn_16_2560` calls `fn_1_486C4()` without the image argument. Retail r3 holds the image only because the
  packet store left it there, and passing any argument (the field or the constant) moves three callee-saved
  registers. So the TU declares `u16 fn_1_486C4();` old-style, and the other callers pass the image.
  `ProfileState.unk_2C` is `s32` (`cmpwi` in `fn_16_6B24`; `profile.c`'s `!= 1` is branch-free).
  A local aggregate initialiser is copied at its declaration, so `fn_16_607C`'s zero vector is declared in the
  block of its only use.
  Storing `0.0f` directly before `state = &lbl_1_bss_8B614` gives retail's address-register order (a `zero` local
  first swaps r4/r5).
- `profile.c` now owns `.rodata` 0x0..0x58: two marked layout stubs (`strip_allow.txt`) replace the primer and the
  pool map. The 0x220..0x860C8 `.bss` objects are extern there.

Japan/PAL: both units are USA-only. `fn_16_6CD8`'s committed unit, which also built for Japan, is kept in
`profile_regional.c`. Units: 13 code + 3 data retired, 1 added; `.fzgxpool` primers in the module: 0.

### `background.c`: the stage background dispatcher as one unit (2026-12-10)

`rel/main_rel/background.c` (36 functions, `.text` 0x9A1E8..0x9DDA8) was 14 code units plus 10 data units. It is
now one GC/1.3.2 unit that owns `.rodata` 0x41F0..0x42A0, `.data` 0x2A0C0..0x2CD20 and `.bss` 0x6EA10..0x6EA80.

- **Data boundary by section base.** Every function addresses its `.data` off `lbl_1_data_2A0C0`, so the TU's
  `.data` starts there and not at 0x2CB60, as the map said. `burner.c`'s range in `tus.json` ends at 0x2A0C0.
  `lbl_1_data_27E20.c` was cut at 0x2A0C0. `lbl_1_data_2CC70.c` lost its head and is now `lbl_1_data_2CD20.c`.
  The 39 per-object data headers inside the range were removed (their objects are now defined in the TU).
- **The data is natural C.** First come the per-stage name-rule tables (`{type, "NAME"}`, ending `{3, NULL}`).
  They are followed by the background state (`aligned(32)`: the 12 bytes before it are alignment) and the per-stage
  colour, name, handler (`{0}` for row 0), flag and rule-pointer tables. Next are the 111×6 model-name table, the
  animated-model table with its index arrays, the four effect descriptors and their keys, and the 37 fog records.
  Function statics and strings follow in function order (`fn_1_9BBE4`'s effect keys, `fn_1_9C724`'s
  `static s32 = -1`, `fn_1_9CF78`'s table list, `fn_1_9D994`'s board rules, `fn_1_9DB04`'s curve keys).
- **`globals.h` has the real state layout.** `lbl_1_data_2A7E0` was 0xF8 bytes. It is really 0xA4: 0x2A884 is a
  separate 21-entry colour table. The record now comes from `typedefs.json` with `unk_6[4]`, `unk_C[4]`, `unk_1C[4]`
  and a 16-byte fog record at 0x8C. Its colour is a local four-byte record, because pulling in `GXStruct.h` from
  `globals.h` collides with the ten TUs that still define their own `GXColor`. `bg_common.c`, `bg_aur.c` and
  `screen_effect_b.c` now read `unk_1C[0]`.
- **Literal order.** `fn_1_9AF80`'s restart helper is a plain `static` function (not `static inline`): it is
  generated where it is defined, so its int-to-float bias constant precedes the caller's literals, and then it is
  auto-inlined at both calls (`strip_allow.txt`). `182.04445f` is the spelling that rounds to retail's 0x43360B61.
  The 28 bytes at `.rodata` 0x4264 are aggregate templates of a function the link stripped. A marked layout stub
  (`strip_allow.txt`) holds them ahead of `fn_1_9DB04`'s literals.
- **Old-style declarations.** `fn_1_9D230()` and `fn_1_9D260()` are declared without prototypes, because
  `fn_1_9BBE4` and `fn_1_9C724` pass an argument that the callees never read (the same law as `profile_b.c`).
- Devices: 2 marked (the `.rodata` stub; `fn_1_9C724` keeps `opt_propagation off`, without which 130 lines
  differ). The old blocks had no marked devices but 168 lines of `fzgx_pool_gap`/primer/`noprologue` scaffolding.

Japan/PAL: the unit is USA-only. The committed units that also built for other regions (`fn_1_9AA2C` for Japan;
`fn_1_9AD20` and `fn_1_9D360` for Japan and PAL) are kept in `background_regional.c`. Units: 14 code + 10 data
retired, 1 code added, 1 data renamed.

### DOL literal pools owned by four TUs: `avmaterial.c`, `avload.c`, `GXTransform.c`, `GXDraw.c` (2026-12-10)

Each of these one-unit TUs compiled every literal its pool needed, but in another order, so `units.json` `pool`
rebound the private literals to `.sdata2` import units after the compile. Retail's order shows code the linker
removed: a value that comes first in the pool is first used by no surviving function. The DOL link dead-strips an
uncalled `static` function the same way the REL partial link does (checked: none of the four stubs is in
`main.elf`), so each TU now carries a marked uncalled stub ahead of its first function that uses those values first.

| TU | retail pool | stub uses | retired |
|---|---|---|---|
| `avmaterial.c` | 0x801A7480..0x801A74A8: 0.0f, 255.0f, 1.0f, ... | 0.0f, 255.0f, and the `.bss` first-access order the `.fzgxpool` primer gave | primer, pool map, 5 data units |
| `avload.c` | 0x801A7428..0x801A7448: 0.0f, unsigned conversion, 10.0f, signed conversion | 0.0f and a `u8` to `f32` argument | pool map, 2 data units |
| `GXTransform.c` | 0x801A7160..0x801A7178: 0.5f before `GXGetProjectionv`'s conversion constant | 0.5f | pool map, 2 data units, `extern f64 lbl_801A7168` |
| `GXDraw.c` | 0x801A7130..0x801A7160: 0.0f before `fn_80037E30`'s 1.0f | 0.0f | pool map, 5 data units |

`fn_80075240` read `1.0f`, `-1.0f` and `0.0f` through the names of avmaterial's pool entries, which kept the TU
from owning its pool. As literals they are propagated and the three constants swap `f0` and `f2`. No order fixes
that: 144 declaration/assignment orders, 360 statement orders, chained stores, a `Vec3 *` view and an inline setter
all leave 9 to 27 differing lines. `#pragma opt_dead_assignments off` scoped to the function keeps
the three locals and matches (marked device; as a TU-wide setting it changes three other functions).

`adopt_pool.py` now reads only the objects `build.ninja` builds: stale objects of retired units in `build/`
(`avdisp_mat.o`, `avdisp_mtx.o`) reported references that no longer exist.

Not adopted: `lg.c` (its pool 0x801A7370..0x801A7398 holds six values no surviving code reads and is addressed
through named pool entries and `volatile` devices), `reverb_hi.c` (the private pool spans a second TU's pool; 1.0f
appears twice), `msghndlr.c` (its `.rodata` strings are reached through a byte view at fixed offsets past its own
range). USA-verified: 16/16 hashes. `avload.c` and `GXTransform.c` also build for Japan; the derived Japan split
configures, but no Japan image was available to hash-check it.

### DOL data owned by `fstload.c`, `adx_tlk.c` and `adx_tsvr.c` (2026-12-10)

Three more name-only or layout pool maps go; each TU's compiled section already equalled retail.

| TU | now owns | retired |
|---|---|---|
| `fstload.c` | `.data` 0x80124158..0x801241C8 (the `OSReport` strings), `.bss` 0x8015CEF8..0x8015CF68 (`static bb2Buf` + `block`) | pool map; `bb2Buf` from `lbl_8015CEB0.c`, two strings from `lbl_80124110.c` |
| `adx_tlk.c` | `.rodata` 0x800909C0..0x80091098 (error strings, 0.85f), `.bss` 0x8017E568..0x8017E5A8 | pool map, 11 data units, 20 extern string labels, six `__fzgx_offset` names |
| `adx_tsvr.c` | `.rodata` 0x80091098..0x80091130 | 1 data unit, 3 extern string labels |

`adx_tlk.c` calls `fn_800474E4` with string literals again; the existing marked `.fzgxpool` primers still order
the pool ahead of them. Its `.bss` objects are plain definitions named after their use: `adxt_time_mode`,
`adxt_tsvr_enter_cnt`, `adxt_resync_cnt`, `adxt_destroy_cbf` (a `void (*)(ADXTHandle *)` that `ahx_adxt.c`
installs), `adxt_time_diff`, `adxt_time_unit`; two objects no surviving code reads keep address names. The
section-layout stand-ins for `adx_tsvr.c`'s and `adx_xpnd.c`'s objects are gone. Without the `.bss` primer all
8 objects move and 31 `.text` words differ. `adx_tsvr.c` takes `#pragma readonly_strings on`, as `adx_tlk.c` does.

`tu_own_data.py` now skips local symbols in its extent check (MWCC's `@N` literals collided with other TUs'
`@N` labels in `symbols.txt`), trims the head of a data unit that starts inside the range, and checks every
overlap before writing anything. `adxt_destroy_cbf` is renamed in the Japan and PAL symbol files because
`ahx_adxt.c` builds in every region. USA-verified: 16/16 hashes.


### DOL `.sdata2` owned by `mtx.c` and `C_MTXFrustum.c` (2026-12-10)

Both matrix TUs read their constants through the names of six `.sdata2` import units. Now each compiles its own pool.

| TU | retail pool | how | retired |
|---|---|---|---|
| `mtx.c` | 0x801A6F48..0x801A6F60: 1.0f, 0.0f, 0.5f, 2.0f, -1.0f, π/180 | the asm functions load float literal operands (`lfs f0, 0.0f`), which MWCC pools and dedupes with the C literals; a marked uncalled stub gives the first-use order of the stripped code (`PSMTXIdentity` alone puts 0.0f first) | 3 data units |
| `C_MTXFrustum.c` | 0x801A6F60..0x801A6F78: 1.0f, 2.0f, 0.0f, -1.0f, 0.5f, π/180 | plain literals; `C_MTXPerspective` in the SDK's own shape (`fovY = 0.5f * fovY`, `cot = 1.0f / tanf(...)`, `tmp = 1.0f / (f - n)`), (the old body's `one`/`zero` locals, read from literals, cost 8 bytes of frame) | 3 data units |

The three PSMTX routines stay whole asm functions: written as C functions with asm blocks they still match,
but MWCC GC/1.2.5n then schedules the following C functions differently (30+ words), the peephole leak
`THPDec.c` showed. The twelve `.sdata2` labels are renamed to the units' `@N` literals in all three symbol
files, so the Japan and PAL splits still derive. USA-verified: 16/16 hashes, lint clean.

### DOL constants owned by `perf.c`, `ClampStick.c` and `reverb_std.c` (2026-12-10)

| TU | now owns | form | retired |
|---|---|---|---|
| `perf.c` | `.sdata2` 0x801A71B8 (the event colour) | `PerfColor c = {255, 25, 0, 200};`, which MWCC copies from an anonymous `.sdata2` word | 1 data unit |
| `ClampStick.c` | `.rodata` 0x8008FF40..0x8008FF50 | the SDK's `static const PADClampRegion ClampRegion` | 1 data unit |
| `reverb_std.c` | `.sdata2` 0x801A6FE8..0x801A6FF8 | the asm kernel's `static const` `value0_3`, `value0_6`, `i2fMagic`, defined before it (only asm reads them, so nothing folds) | 2 data units |

Not adopted: `adx_dcd.c`. Its constants 0x80090938..0x80090968 are `.rodata` and every load is its own
`lis`/`@l` pair; as literals the pool order matches retail (with the square-root helper `static inline`), but
MWCC then addresses the pool from one base register (16 differing words in `fn_80046D94`).
USA-verified: 16/16 hashes, lint clean; Japan and PAL configure.

### `dvd.c` owns its `.sdata` and `defaultOptionalCommandChecker` (2026-12-10)

`.sdata` 0x801A6478..0x801A6490 was one import unit: `__DVDVersion`, `autoInvalidation`, a pointer to the
4-byte function at 0x80017768, `"dvd.c"` and `0xFFFFFFFF`. That function is the SDK's empty
`defaultOptionalCommandChecker`, the first function of `dvd.c`, which the TU map had put at the end of `dvdfs.c`.
It moves to `dvd.c` (`.text` now starts at 0x80017768) and the data is the SDK's: `__DVDVersion` points to a
string literal, `autoInvalidation = TRUE`, `static checkOptionalCommand = defaultOptionalCommandChecker`, the
`OSPanic` file name is a literal, and `static u32 ImmCommand[] = {0xFFFFFFFF}` is defined just before
`IsImmCommandWithResult`: GC/1.2.5n emits `"dvd.c"` at its first use, so defining `ImmCommand` earlier puts it
ahead of the string. The stale externs in `__EXIVersion.c` and `lbl_801A6438.c` go. USA-only, as both TUs
were; 16/16 hashes, lint clean.

### `dvderror.c`, `dvd.c` and `dvdqueue.c` own their tables and `.bss` (2026-12-10)

| TU | now owns | form | retired |
|---|---|---|---|
| `dvderror.c` | `.data` 0x80124110..0x80124158 | the SDK's `static u32 ErrorTable[]` (replaces the `#define ErrorTable lbl_80124110` alias) | 1 data unit |
| `dvd.c` | `.bss` to 0x8015CED8 | `static OSAlarm ResetAlarm` after `DummyCommandBlock`; the code still reaches it through the section view | 1 data unit, shared with: |
| `dvdqueue.c` | `.bss` 0x8015CED8..0x8015CEF8 | `static DVDQueue WaitingQueue[MAX_QUEUES]` | |

`tu_own_data.py` now refuses to trim a data unit whose symbols `symbols.txt` no longer names: renaming first left
the unit under its old name, and the tail it kept deleted its own source. USA-verified: 16/16 hashes, lint clean;
Japan and PAL configure.

### `OSThread.c` owns its scheduler `.bss` (2026-12-10)

`.bss` 0x8015C018..0x8015CA10 is the SDK's `static OSThreadQueue RunQueue[32]`, `static OSThread IdleThread`,
`DefaultThread` and `static OSContext IdleContext`. The TU read them through one extern struct over an import unit
(`struct SDK_OSThread____bss_0` with a 792-byte pad where `IdleThread` sits) and a local pointer to it in
`__OSThreadInit` and `SelectThread`. As four statics, MWCC hoists the same section base itself: every function is
byte-identical. 1 data unit retired. USA-verified: 16/16 hashes, lint clean.

### `Pad.c` and `ar.c` own their version strings and `.sdata` (2026-12-10)

| TU | now owns | form |
|---|---|---|
| `Pad.c` | `.sdata` 0x801A64B0..0x801A64D0, `.data` 0x80124598..0x801245F0 | the SDK's `__PADVersion` (a string literal), `ResettingChan = 32`, `XPatchBits`, `AnalogMode`, `Spec`, `MakeStatus = SPEC2_MakeStatus`, `cmdReadOrigin = 0x41 << 24`, `cmdCalibrate = 0x42 << 24` and `static OSResetFunctionInfo ResetFunctionInfo = {OnReset_Pad, 127}`, in that order |
| `ar.c` | `.sdata` 0x801A64D8, `.data` 0x80124638..0x80124680 | `const char *__ARVersion = "<< Dolphin SDK - AR ... >>"` |

Every function stays byte-identical; the two import units are cut around the new ranges. `ai.c`, `arq.c` and `AX.c`
take the same form and match too, but they also build for Japan (and `ai.c`/`arq.c` for PAL), whose symbol files
name neither the strings nor anything near them: owning the string leaves no symbol to place the `.data` split,
and keeping the string imported makes the pointer reference a name those regions do not define. They wait for a
Japan/PAL image. USA-verified: 16/16 hashes, lint clean; Japan and PAL configure.

### `dvdfs.c`, `OSFont.c` and `OSThread.c` own their small data (2026-12-10)

| TU | now owns | form | retired |
|---|---|---|---|
| `dvdfs.c` | `.sbss` 0x801A68B8 | `OSThreadQueue __DVDThreadQueue;` declared before the other `.sbss` globals (GC/1.2.5n lays them out in reverse declaration order) | 1 data unit |
| `OSFont.c` | `.sdata` 0x801A6438 | `static u16 FontEncode = 0xFFFF;` | |
| `OSThread.c` | `.text` from 0x80010140, `.sdata` 0x801A6440 | the empty function at 0x80010140 is the SDK's `DefaultSwitchThreadCallback`, the first function of `OSThread.c` (the TU map had it at the end of `OSSync.c`); `static OSSwitchThreadCallback SwitchThreadCallback = DefaultSwitchThreadCallback;` | 1 data unit with `FontEncode` |

`OSFont.c` and `OSSync.c` build in every region; their renamed symbols (`FontEncode`, `DefaultSwitchThreadCallback`)
follow in the Japan and PAL symbol files. USA-verified: 16/16 hashes, lint clean; Japan and PAL configure.

### `dvdlow.c` and `ar.c` own their small data; `ARRegisterDMACallback` moves to `ar.c` (2026-12-10)

- `dvdlow.c`: `.sdata` 0x801A6468 is the SDK's `static BOOL FirstRead = TRUE;` (cut from the `__EXIVersion`
  import unit, which keeps the EXI version pointer: `EXIBios.c` builds in Japan and PAL, whose symbol files
  name neither it nor its string).
- `ar.c`: the function at 0x8001E7E4 that swaps the DMA callback is the SDK's `ARRegisterDMACallback`, the first
  function of `ar.c`; the TU map had it at the end of `ai.c`. `ar.c`'s `.sbss` 0x801A69E0..0x801A6A00 is the SDK's
  eight statics in declaration order (`__AR_Callback`, `__AR_Size`, `__AR_InternalSize`, `__AR_ExpansionSize`,
  `__AR_StackPointer`, `__AR_FreeBlocks`, `__AR_BlockLength`, `__AR_init_flag`). As plain globals the same
  objects only laid out in reverse declaration order, which is why they had been declared backwards. `arq.c`
  calls `ARRegisterDMACallback` by name, renamed in all three symbol files.

1 data unit retired. USA-verified: 16/16 hashes, lint clean; Japan and PAL configure.

Integration follow-up: Japan and PAL keep `DefaultSwitchThreadCallback` and
`ARRegisterDMACallback` as regional source fragments until the whole `OSThread.c`
and `ar.c` objects match there. Both functions match their extracted retail
objects in both regions under GC/1.2.5n. USA uses the corrected whole-TU owners;
all three regions pass 16/16 linked hashes.

### `AXAlloc.c` starts at `__AXGetStackHead` and owns its voice stacks (2026-12-10)

The last two functions the TU map gave `AX.c`, `fn_800207E8` (returns `__AXStackHead[priority]`) and
`fn_80020800` (drains the callback stack), are the SDK's `__AXGetStackHead` and `__AXServiceCallbackStack`, the
first two functions of `AXAlloc.c`; they move there and `AXAlloc.c`'s `.text` starts at 0x800207E8. With them in
the TU, `__AXStackHead[32]` and `__AXStackTail[32]` become `AXAlloc.c` statics (`.bss` 0x8015D100..0x8015D200,
declaration order); `fn_80020A0C` takes `(void)` as its only caller now shows. Every function is byte-identical.
1 data unit retired; the two names follow in the Japan and PAL symbol files. USA-verified: 16/16 hashes, lint
clean; Japan and PAL configure.

### `GXInit.c` owns `gxData`, `FifoObj` and the register pointers (2026-12-10)

- `.bss` 0x80177BA0..0x80178118: the SDK's `static` `gxData` followed by `static GXFifoObj FifoObj`. `GXInit`
  reached the FIFO object as `gxData + 1272` through a local copy of `&gxData`; with `&FifoObj` and without
  that local the function is byte-identical (the local had cost nothing only while it was used).
- `.sbss` 0x801A6BC8..0x801A6BD8: `__piReg`, `__cpReg`, `__peReg`, `__memReg` defined `= 0` as in the SDK.
  Initialized to zero they stay in `.sbss` but are laid out in declaration order ahead of the function
  statics; left uninitialized they follow the statics in reverse order.

3 data units retired. USA-only TU; 16/16 hashes, lint clean.

### TRK's `targimpl.c`, `dolphin_trk.c` and `dolphin_trk_glue.c`, and `gcci_sub` own their data (2026-12-10)

| TU | now owns | form |
|---|---|---|
| `targimpl.c` | `.bss` 0x801A50B8..0x801A5638, `.data` 0x8015B868..0x8015B898 | MetroTRK's `u16 TRK_saved_exceptionID = 0;` ahead of `TRKState gTRKState;` and `gTRKCPUState`; `gTRKRestoreFlags`, `gTRKExceptionStatus = {{0, 0, 0}, TRUE, FALSE}` and the step status under `explicit_zero_data` |
| `dolphin_trk.c` | `.data` 0x8015B898..0x8015B8D8 | MetroTRK's `TRK_ISR_OFFSETS` (still `lbl_8015B898`), zero-terminated `u32[16]` |
| `dolphin_trk_glue.c` | `.data` 0x8015B8D8..0x8015B900 | `DBCommTable gDBCommTable = {0};` |
| `fn_800565F0.c` (`gcci_sub.c`) | `.bss` 0x80188870..0x80188970 | `char lbl_80188870[256];`, the path buffer GCCI's functions reach with `lis/addi` (an extern there: defined in `gcci.c` it would be addressed off that TU's `.bss` base) |

- `.bss` order rule, measured on GC/1.1..2.6 (completed in the next section): objects defined before the code that
  references them are laid out in first-reference order, then unreferenced ones in reverse declaration order. An
  object initialized `= 0` under `-sdata 0` stays in `.bss` but is laid out first, in declaration order; that is how
  `TRK_saved_exceptionID` (first in retail, first referenced after `gTRKState`) lands ahead. `targimpl.c` therefore
  builds with `-sdata 0 -sdata2 0`, like the rest of TRK; its code is unchanged.
- `gDBCommTable` is now named in the Japan and PAL symbol files (0x40 past `lbl_8015B898`, as in USA), which bounds the
  `dolphin_trk.c` split there and places `dolphin_trk_glue.c`'s.
- `tools/consolidate/tu_define.py` accepts a range that extends the unit's existing split: objects the TU already
  defines in the section are kept and only checked for layout.

4 data units retired (`gTRKRestoreFlags.c` trimmed twice, then retired). USA-verified: 16/16 hashes; Japan and PAL configure.

### TRK's `.bss` tail owned by `dolphin_trk_glue.c`, `UDP_Stubs.c`, `ddh/main.c`, `gdev/main.c` and `exi2.c` (2026-12-10)

`.bss` 0x801A5648..0x801A63B0 was one import unit; each object goes to the TU that references it, in link order:
`TRK_Use_BBA` (`u8`, `dolphin_trk_glue.c`), `lbl_801A5650` (`UDP_Stubs.c`), the receive buffer and `CircleBuffer` of
`ddh/main.c` (0x800 + 0x1C) and of `gdev/main.c` (0x500 + 0x1C), and `EXI2Control lbl_801A6398` (`exi2.c`).

- Both `main.c` files reference the `CircleBuffer` before the buffer (the buffer only reaches code in
  `*_cc_initialize`, the last function), yet retail lays the buffer first. Measured: an object *defined* before the
  code that references it is laid out in first-reference order; objects defined after all of their uses (the file
  declares them `extern` up top, as these did) are laid out in reverse definition order. Both files now define
  `CircleBuffer` then the buffer at the end of the file. The dtk sizes of the two `CircleBuffer`s (0x20) included
  alignment padding: 0x1C in `symbols.txt` now.
- `TRK_Use_BBA` is named in the Japan and PAL symbol files (8 bytes before `lbl_801A5650`, as in USA); the other
  names were already there.

1 data unit retired (cut four times). USA-verified: 16/16 hashes, lint clean; Japan and PAL configure.

### ADX `.bss` owned by `ADXT_InsertHdrSfa.c`, `adx_sfa.c`, `adx_stmc.c` and `adx_fs.c` (2026-12-10)

With the layout rule of the TRK section (objects defined after every use lay out in reverse definition order, after
the objects defined before their first use), the buffers that first-reference order put in the wrong place define at
the end of their file:

| TU | now owns | form |
|---|---|---|
| `ADXT_InsertHdrSfa.c` | `.bss` 0x8017B160..0x8017B5A0 | the 0x400-byte header buffer (`lbl_8017B1A0`, first referenced) and the 0x40-byte input buffer, defined at the end |
| `adx_sfa.c` | `.bss` 0x8017B5A0..0x8017B5A8 | `u32 lbl_8017B5A0[2]`; the TU builds with `-sdata 0 -sdata2 0` like the rest of CRI's ADX (code unchanged) |
| `adx_stmc.c` | `.bss` 0x8017D6F8..0x8017E568 | the four stream-control words ahead of the 0xE60-byte stream table, all defined at the end |
| `adx_fs.c` | `.bss` 0x80186640..0x80186FA8 | command index, per-command counters, command history and the partition flag ahead of the partition table and `ADXFFile[16]`, all defined at the end |

`adx_fini.c` (`ADXF_Init`/`ADXF_Finish`) still reaches `lbl_80186630` (16 bytes, imported) and every `adx_fs.c` object
through one `AdxfState` view: retail addresses them off one base, so `adx_fini.c`, `adx_fcch.c` and `adx_fs.c` are
one TU (CRI's `adx_fs.c`); that merge is the next step for this range. (Superseded below: they are two TUs.)

5 data units retired. USA-verified: 16/16 hashes, lint clean; Japan and PAL configure.

### `ahx_decode.c`, `ahx_player.c` and `fn_800433A4.c` own their `.bss` (2026-12-10)

| TU | now owns | form |
|---|---|---|
| `ahx_decode.c` | `.bss` 0x80187110..0x80187370 | the decoder counter, flag, six work words and the 0x200-byte header buffer ahead of `AhxDecoder *[16]`, all defined at the end |
| `ahx_player.c` | `.bss` 0x801873D8..0x80187430 | the init count, four work words and `AhxPlayer *[16]`, defined at the end; dtk's 0x44 for the table held the 4 bytes of padding before `cri_cvfs.c`'s `.bss` (0x40 in `symbols.txt` now) |
| `fn_800433A4.c` | `.bss` 0x8017A280..0x8017A288 | the two decoder hooks AHX installs (`ahx_adxt.c` stores them, this TU calls them), typed as the function pointers they are; `-sdata 0 -sdata2 0` like the rest of ADX |

Measured and left imported: `ahx_synthobj.c` reaches `lbl_80187370` and the slot table through an `AhxSynthGlobal` view
that ends in the slots; as separate objects defined in the TU, `fn_80053A84` and `fn_80053BFC` differ by 73 and 101
words, and as one 0x50-byte struct `fn_80053A38`/`fn_80053BB4` address the slots off 0x80187370 + 0x10 where retail
names 0x80187380.

3 data units retired. USA-verified: 16/16 hashes, lint clean; Japan and PAL configure.

### `sj_mem.c` and `sj_rbf.c` own their `.bss`; measured leftovers in TRK and ADX (2026-12-10)

- `sj_mem.c`: `.bss` 0x8018AE18..0x8018B2A0, the object count and the 0x484-byte object table; `sj_rbf.c`: `.bss`
  0x8018B2A0..0x8018F2A8, the count and `u32[0x1001]`. Both defined at the end, both TUs now build with `-sdata 0
  -sdata2 0` like the rest of CRI's code (their code is unchanged). 2 data units retired; USA-verified 16/16, lint
  clean, Japan and PAL configure.
- `msghndlr.c`'s strings (`.rodata` 0x80095890..0x80095A78, still imported): spelled as literals in first-use order
  they reproduce the pool once MetroTRK's never-called `TRKDoFlushCache` (whose `"DoFlushCache unimplemented!!!\n"`
  sits between `"DoContinue\n"` and `"SendACK ..."`, the linker having stripped its code) is in the file, and the last
  two strings, `"%02x "` and `"\n"`, belong to `fn_8008A764`, which with `fn_8008A5AC`..`fn_8008A754` is the tail of
  `msghndlr.c`, not the head of `support.c`: `support.c`'s functions address their strings off 0x80095A78, so its pool
  starts there. Blocker: `fn_8008A1CC` and `fn_8008A3C0` then differ by 10 words each (load order and the callee-saved
  register for the call result); the current source holds the pool base in a declared local, and no declaration order
  of the other locals (300 permutations) closes it.
- `adx_dcd.c`'s `"(c)CRI"` and float constants (`.rodata` 0x80090930..0x80090968, still imported) reproduce the retail
  pool under `-inline deferred`, but `fn_80046D94` then addresses them off one base register where retail loads each
  with its own `lis`, so they are not in `adx_dcd.c`'s pool.
- `ahx_synthobj.c` (above), `rna_res.c` (`lbl_80192BD0`) and `adx_fini.c` (`lbl_80186630`) reach their state through a
  view struct that runs into the next object; each needs the real objects and the code to match with them.

### `reverb_hi.c` owns its `.sdata2` (2026-12-10)

`.sdata2` 0x801A6F80..0x801A6FC0: the TU's literal pool (already reproduced through a pool map) plus, at
0x801A6FA8..0x801A6FBC, the SDK's constants for its two asm kernels (`4503601774854144.0`, `1.0f`, `0.3f`, `0.6f`).
Defined as `static const` where the externs stood, between the code using the earlier literals and the callback
using `0.5f`, they land between the two groups exactly as retail has them; the pool map is gone. 8 data units retired.
USA-verified: 16/16 hashes, lint clean; Japan and PAL configure.

Measured and left: `exi2.c`'s two `.sdata` pointers (0x801A6678 and 0x801A6680, each followed by 4 zero bytes) pack
into 8 bytes when both are defined in `exi2.c`, so retail has them in two TUs; `adx_inis.c` keeps the ADXT globals
in a callee-saved base register across calls, which real globals rematerialize after every call (8 and 20 bytes
more code); `lg.c`'s `.sdata2` 0x801A7370..0x801A7398 still carries marked devices and a `u32` constant.

### SDK tables owned by GX, CARD, MIX, AXFX and the `rem_pio2` pair (2026-12-11)

| TU | now owns | form |
|---|---|---|
| `GXInit.c` | `.data` 0x8012AC00..0x8012AD40, `.sdata` 0x801A6520 | `const char *__GXVersion = "<< Dolphin SDK - GX ... >>"`, the default vertex format list (`GXVtxAttrFmtList[13]`), the default projection (`f32[7]`) and `static OSResetFunctionInfo GXResetFuncInfo = {fn_8003086C, 127}` (the SDK's `__GXShutdown`) |
| `GXTev.c`, `GXPixel.c` | `.data` 0x8012B368..0x8012B3E0, 0x8012B3E0..0x8012B400 | the TEV op tables and the two small mode tables, `static` |
| `CARDUnlock.c`, `CARDMount.c` | `.data` 0x8012AA60..0x8012AC00 | the unlock DSP code (`static u8[352]`), the sector-size and latency tables |
| `CARDBios.c` | `.bss` 0x80177960..0x80177BA0 | `CARDControl lbl_80177960[2]` (the SDK's `__CARDBlock`) and `DVDDiskID lbl_80177B80` (`__CARDDiskNone`) |
| `mix.c` | `.bss` 0x80176160..0x80177960 | `static struct MIXChannel[64]` |
| `chorus.c`, `reverb_hi.c`, `reverb_std.c` | `.data` 0x80128160..0x80128990 | their delay and coefficient tables, `static` |
| `__ieee754_rem_pio2.c`, `__kernel_rem_pio2.c` | `.rodata` 0x80095408..0x800955E0 | fdlibm's `two_over_pi`/`npio2_hw` and `init_jk`/`PIo2` |

Code is unchanged in every TU. `GXInit.c` shows the `.data` rule: initialized objects are laid out in definition
order, so the vertex list and projection are defined just ahead of `GXResetFuncInfo` (after `fn_8003086C`), not
at their first use. Cutting `.sdata` at 0x801A6528 left a tail unit whose dtk-derived `aligned(16)` objects raised
its section alignment past its 8-aligned start (the link inserted 0x20 bytes); those objects are now `aligned(8)`.
`include/dol/data/GXResetFuncInfo.h`, `__GXVersion.h` and the `GXTevData` typedef in `gx_tables.h` had no users left.
USA-verified: 16/16 hashes, lint clean; Japan and PAL configure.

Measured and left: `.data` 0x80124800..0x80128160 is two data-only SDK objects, the AX compressor table
(`u16[3360]`) and the DSP slave code (`u8[7968]`). Given to `AXCL.c`/`AXOut.c` (their only users), dtk rejects the
link order (`AXCL -> AXOut -> AXSPB -> AXVPB`): `AXVPB.c`'s `.data` at 0x80124710 precedes them, so they belong to
the SDK's text-less AX objects after `AXVPB.c`. `sj_mem.c`/`sj_rbf.c`'s `.data` and `.rodata` still need their
imported declarations fixed before `tu_define` can compile them.

### MSL, fdlibm, GX and the `.sdata` tail own their tables (2026-12-11)

| TU | now owns | form |
|---|---|---|
| `GCN_Mem_Alloc.c` | `.rodata` 0x80094E48..0x80094EC0 | both `OSReport` messages as string literals; under `-str reuse,readonly` they land 4-aligned in `.rodata` as retail has them (`-str pool` packs them into one 111-byte object instead) |
| `alloc.c` | `.rodata` 0x80094EC0..0x80094ED8 | MSL's `static const unsigned long fix_pool_sizes[] = {4, 12, 20, 36, 52, 68}` |
| `fn_80087C44.c` (`__kernel_tan`) | `.rodata` 0x800955E0..0x80095648 | fdlibm's `static const double T[13]`, written with fdlibm's literals |
| `GXFrameBuf.c` | `.data` 0x8012AFB8..0x8012B120 | the six render modes the link keeps, in the SDK's order: `GXNtsc480IntDf`, `GXNtsc480Int`, `GXNtsc480Prog`, `GXMpal480IntDf`, `GXPal528IntDf`, `GXEurgb60Hz480IntDf` (renamed in `avsystem.c`, `GXInit.c` and main_rel's `prog.c`) |
| `runtime/ctype.c` (was `fn_8007ED90.c`) | `.text` 0x8007ED90, `.data` 0x8015B100..0x8015B400 | the function the TU map already called `ctype.c` is MSL's `tolower`; the TU defines `__ctype_map`, `__lower_map` and `__upper_map` ahead of it (`.data` sits between `ansi_fp.c` and `locale.c`, as `ctype.c`'s text sits between `critical_regions` and `direct_io.c`) |
| `GXAttr.c` | `.sdata` 0x801A6528..0x801A6538 | `__GXCalculateVLim`'s function-scope `static u8 tbl1[]`, `tbl2[]`, `tbl3[]` (`tbl3` is 4 bytes; dtk counted the padding) |
| `GXTexture.c` | `.sdata` 0x801A6538..0x801A6580 | `GXTexMode0Ids`..`GXTexTlutIds` and the static `GX2HWFiltConv`/`HW2GXFiltConv`, defined at the top in that order |
| `perfdraw.c` | `.sdata` 0x801A6590..0x801A6608 | the frame count, bar width, 22 `PerfColor`s and five enable flags, typed (the colors as `{r, g, b, a}`) |
| `sasnd_core.c`, `arc.c`, `mathutil_vec.c` | `.sdata` 0x801A6608, 0x801A6610, 0x801A6618 | the 4-byte empty sequence, `OSPanic`'s `"arc.c"` as a literal, and the two screen-centre floats `mathutil_vec.c` writes |

Every function is byte-identical. `.sdata` 0x801A6580..0x801A6590 stays imported: `perf.c`'s version pointer
targets the PERF string, which the Japan and PAL symbol files do not name. 4 data units retired and the `.sdata`
tail cut from 248 to 16 bytes. USA-verified: 16/16 hashes, lint clean; Japan and PAL configure.

### MSL `float.c`/`errno.c`, `string.c`'s pool, and ADX/SJ/TRK state (2026-12-11)

| TU | now owns | form |
|---|---|---|
| `runtime/float.c` (new, data only) | `.sdata` 0x801A6648..0x801A6678 | MSL's `__float_nan`, `__float_huge`, `__double_min`, `__double_max`, `__double_huge`, `__extended_min`, `__extended_max` as `unsigned long[]` bit patterns (renamed from `lbl_801A6648`..`lbl_801A6670` at every user) |
| `runtime/errno.c` (new, data only) | `.sbss` 0x801A6DE0 | `int errno`; `include/msl/errno.h` declares it with MSL's error numbers, and the fdlibm, `strtold`, `strtoul` and `FILE_POS` stores now read `EDOM`, `ERANGE`, `EFPOS` (33, 34, 40: the values the code stores) |
| `runtime/string.c` | `.rodata` 0x80095030..0x800953A0, `.sdata` 0x801A6640..0x801A6648 | `strtok`'s `static char *empty = ""` and `static char *next = ""`, plus MSL's `__strerror`/`strerror`. The link drops both functions (nothing calls them; `.text` is unchanged) but their messages stay in the TU's `@stringBase0`, which under `-str reuse,pool,readonly` reproduces the 880-byte pool exactly: `""` first, then the messages in the switch's alphabetical `E*` order |
| `adx_dcd.c` | `.bss` 0x8017B028 | the `s32` that `fn_80046F7C` sets (dtk counted the alignment padding: 4 bytes, not 8) |
| `adx_errs.c` | `.bss` 0x8017B030..0x8017B158 | `static` `adxerr_func = 0`, `adxerr_obj = 0`, `adxerr_tmp[32]`, `adxerr_msg[256]`. Zero-initialized under `-sdata 0`, the two callback words go first in declaration order; the `AdxErrState` overlay is gone and every function is byte-identical |
| `lsc_crs.c` | `.bss` 0x80188A88..0x8018AE10 | `static u32 lsc_init_cnt` and `LSCObject lsc_obj[16]` (`lsc.c` reads `lsc_obj`) |
| `sj_mem.c` | `.rodata` 0x800922F0..0x80092300, `.data` 0x801322D0..0x80132300 | `"SJMEM Error"` as a literal (`-str readonly`) and `static SJInterface sjmem_vtbl` |
| `sj_rbf.c` | `.rodata` 0x80092300..0x80092330, `.data` 0x80132300..0x80132330 | `const char *const volatile sj_build = "\nSJ/GC Ver.6.14 ..."` (string, then pointer, as in `lsc_crs.c`) and `static SJInterface sjrbf_vtbl` |
| `SJ_SearchTag.c` | `.data` 0x80132330..0x801324F0 | `int sj_hex_value[0x70]`, the hex digit table `sj_hexstr_to_val` reads |
| `trk/serpoll.c` | `.sbss` 0x801A6E00 | MetroTRK's `void *gTRKInputPendingPtr`, defined after `gTRKFramingState` as MetroTRK's `serpoll.c` does |

`trk/serpoll.c` states its own flags, TRK's without `-sdata 0 -sdata2 0`: retail has that word in `.sbss`, and with them it goes to `.bss`.
`arc.c` states its own too (GC/1.2.5 `-char unsigned`): signed `char` changes 2 words of `ARCEntryToPath`, and GC/1.2.5n changes three functions.

Every function is byte-identical. 15 data units retired (50 → 35). USA-verified: 16/16 hashes, lint clean; Japan
and PAL configure. `float.c` and `errno.c` are USA-only units like the data units they replace.

### ADX decoder and stream controller literals (2026-12-11)

In GFZE01, `adx_dcd.c` owns 0x80090930..0x80090970. The two header-size
calculations use the same "(c)CRI" string. Inlining the reciprocal square
root refinement places its constants after the angle and radicand, in
retail order. The individual loads agree with the MSL math header pattern
in MWCC_IDIOMS.md. Its two weak sqrtf constants disappear at link time,
so raw objdiff sees a 16-byte prefix before the decoder literals and
different relocation labels. The linked DOL matches retail.

`adx_stmc.c` owns the open-failure message at 0x80090990..0x800909C0
(including alignment). Both files use GC/1.3.2 with read-only strings.
This retires seven generated data units, leaving 28 in src/dol/data.

### AHX synthesis state and coefficients (2026-12-11)

`ahx_synthobj.c` now owns the whole GFZE01 .bss range
0x80187370..0x801873D8. The reference count, initialization flag and two
table pointers are separately zero-initialized statics. GC/1.3.2 places
them before the 16 slots, so the allocator and release paths can access
the same array directly. This removes the overlapping external struct
view and the allocator's `opt_propagation off` device.

The 0x2080-byte transform table at 0x8012B938 holds 2,048 big-endian
single-precision coefficients and 32 floats of zeroed space. The initializer
uses nine significant decimal digits and preserves negative zero. The
initialization loop moves the coefficients to a 32-byte boundary in place.
Retail objdiff matches .text, .rodata, .data and .bss in full.

### MetroTRK message handlers and file support (2026-12-11)

The earlier memory-handler mismatch is resolved. Both handlers read a
one-byte options field into a u32 local. That restores the address, count,
options load order. Inlining the shared TRKSendACK path lets the result
reuse the string base register at its last use.

In USA and Japan, msghndlr.c now ends after fn_8008A764. Its 17 functions
own the trace strings (USA 0x80095890..0x80095A78) and the connection
flag. The linker discards TRKDoFlushCache. Its surviving trace establishes
the string and its position, but its original return value is unknown.
PAL retains its nine previously matched tail functions and reads the two
dump strings from the regional retail pool. The other eight PAL functions
remain outside this unit.

The five support.c functions start at fn_8008A80C and own the next string
pool. Direct trace literals and a receive loop preserve the request code
without the loop-invariant optimization pragma. MWCC instruction bytes
match all 22 USA and Japan functions and all 14 PAL functions. Raw objdiff
still distinguishes local string relocations and trailing string padding.
All 48 linked hashes match.

### EXI2 driver and debugger API are two files (2026-12-11)

MetroTRK's EXI channel 2 code is two translation units. `trk/exi2_driver.c`
(fn_8008E770..fn_8008ED70, the channel-2 EXIBios copy) owns the 0x18-byte
`EXI2Control` in `.bss` (0x801A6398) and the `.sdata` pointer to it
(0x801A6678). `trk/exi2.c` (fn_8008EDB0..fn_8008F450, the EXI2_* debugger
API) owns its `.data` strings, the `.sdata` pointer to its input-pending byte
(0x801A6680) and its `.sbss` state (0x801A6E18..). The evidence is the layout:
each file's `.sdata` pointer sits at its own file's section start, eight bytes
apart, which one TU could not produce. The shared interface is
`include/dol/trk/exi2_driver.h`. The two standalone data units
`dol/data/lbl_801A6678.c` and `lbl_801A6680.c` are retired, and the six objects
are named (`exi2Control`, `exi2Channel`, `exi2InputPendingPtr`,
`exi2InputPending`, `exi2ReadStarted`, `exi2Notify`) in all three regions.
Both objects match retail in every section; all three regional builds pass
their sixteen hashes and lint reports zero findings.

### phys.c is one unit that owns its data (2026-12-11)

phys.c (main_rel .text 0xDCFA4..0xE9680, 82 functions; .rodata 0x6780..0x6B60, .data 0x3DC98..0x3E358,
.bss 0x7AE88..0x7B180) now builds as one GC/1.3.2 `-O4,p -inline auto` unit for USA. It replaces 14 code units
and 8 data units (`lbl_1_rodata_6780.c`, `lbl_1_data_3DC98/3DDA8/3DE40/3E150/3E160/3E190/3E198.c`; 75 data-import
records). Units go from 785 to 764. Every function matches and all three data sections are byte-identical
with their relocations. The six earlier units that also matched Japan/PAL are kept as fragments in
`phys_regional.c`. The draft, its generator (`own.py`, `fin.py`) and the installer are kept in
`.fzgx/tu_collapse/phys/`.

How the data became owned:

- **Strings and tables.** The PYLON..ETANK name table is `char *lbl_1_data_3DCC8[6]` and the bg_for byte
  string is `u8 lbl_1_data_3DDA8[0xC]`. Every string view is now the literal it points at. Equal literals
  dedupe across the TU, so "COIN" in `fn_1_E1E9C` resolves to the table's copy. The 47 flag names are a
  block-local `const char *tab[47]` in `fn_1_E5164`, and the component names are `"Favpwr"` literals.
- **Aggregate images.** Local initializers in `.rodata` are emitted per function, before that function's
  float literals. Colours are `PhysColor` locals, and the `fn_1_E8938` vectors are compound literals at the
  point of use. A declaration-time initializer moves the copy and changes the code.
- **Dead locals keep their images.** Retail has two images that no code reads: a magenta colour in
  `fn_1_E7764` and an up vector in `fn_1_E5CC4`. An unused initialized local creates the image and leaves
  the code unchanged. They are written as such locals, labelled "unused; retail keeps its image", and are
  not devices.
- **.bss order.** Uninitialised objects are laid out in first-use parse order, and `= 0` objects come
  first. `= {0}` on a struct moves it to `.data`. One struct over 0x7B14C..0x7B180 made four functions
  worse (as in ghost.c), so the objects stay separate, and a stripped-function stand-in assigns them in
  retail order.
- **fn_1_E1934.** A block-scope `extern void fn_1_E1934(...)` at each call site keeps the direct `bl` to
  this auto-inline candidate in `fn_1_E3C38` and `fn_1_E5CC4`. It is a marked device: the original calls
  were probably plain. The function-pointer device is gone.
- **Callers' declarations steer allocation.** `fn_1_E3C38` matches only with `extern CarBody
  *fn_1_86254(s32)` and `extern s8 fn_1_86624(void)`, although car.c defines them as `void *(int)` and
  `u8 (void)`.
- **fn_1_E4A38 signature.** It takes `(PhysObj *, s16, s16, Cb)` and passes its parameters raw to
  `fn_1_A8EF8(s16, s16)`, both in the USA unit and in the J/P fragment. The fragment had `u16` in both
  places, which also matched those regions. `phys_types.h` now says `s16`.

Devices remaining: 23 marked comments. They are the inherited optimizer-pragma pairs, three
volatile locked-cache reads, an f32 carrier, the two `fn_1_E1934` block externs, and eight
stripped-function stand-ins (`phys_stripped_*`, listed in `strip_allow.txt`, which the link removes).
The emitted static helpers (`phys_vec_flip` etc.) were already listed there. `phys_stripped_DE9C4` cannot
become a dead local in `fn_1_DE9C4`: there its image lands after that function's own literals.

### main_rel archive.c through fn_1_12B664

The USA range [0x12A290, 0x12BB18) now builds as one GC/2.5 object
(28 functions, formerly three objects). Japan and PAL keep the eight
functions starting at 0x12AF50 in archive_regional.c. The USA object
still maps one literal to lbl_1_rodata_8178.

The 64 slots searched in fn_1_12A350 have a 0x6C stride. The signed
comparison at the start of each slot checks occupancy. The destination
of fn_8006A3DC at +0x4C is an ARCHandle whose seven words end at the
allocation pointer at +0x68. The DOL implementation and REL callers
now share that layout and ARCFileInfo in dolphin/arc.h. The trailing
0x14 bytes in the table are still unidentified.

fn_1_12B664 reads the flags at lbl_1_bss_8B3A0 + 0x94 directly through
the shared globals header. MWCC emits the same code without the five
shadow BSS definitions or their ordering helper. The next separate
object begins at fn_1_12BB18.

### main_rel archive.c machine selection, 0x12BB18 through 0x12D404 exclusive

GC/2.5 builds the 18 functions in this range as one unit in all three
regions, reducing archive.c from ten units to eight. The normal inline
settings reproduce the calls to fn_1_12C7B8 in fn_1_12C930, fn_1_12CB04
and fn_1_12CCB0. The three callers previously contained separate copies
of the ID lookup. Disabling automatic inlining changes their relocations.

The machine menu has four 0x20-byte slots. fn_1_12B664 and fn_1_12BB18
agree on the ID at +0xE, and fn_1_12B664 writes the selection at +0x14.
fn_1_12C110 and fn_1_12C7B8 read the same 0x81C0-byte records returned by
fn_1_12F118. The shared 0x60-byte BSS object at 0x8B56C has twelve
key/handle pairs, as shown by registration in fn_1_12D354 and fn_1_12D404
and by lookup and clearing in fn_1_12DAEC.

The existing dead-assignment pragma and loop temporaries in fn_1_12CEA8
remain. A direct loop with a 0x4E0 object stride and a signed 32-bit item
matched relocation sites but differed in 35 instruction words. Combining
this range with the preceding USA unit also changes fn_1_12C110's calls.

### Correct the archive.c boundary and recover sel_static.c and the CPU driving unit

The December 12 split supersedes the archive boundaries described above.
All offsets below are main_rel section offsets in GFZE01.

* **archive.c** ends at 0x12AF7C. Its 21 functions now own .data
  [0x40600, 0x40798) and .bss [0x897A0, 0x8B2E0). The last two
  functions exchange the word at 0x40600. The filename, errors and
  compression suffix now have C definitions in the same object.
* **sel_static.c** begins with the color table setup in fn_1_12AF7C.
  The table at .bss 0x8B2E0 is used by fn_1_12B5B4 and fn_1_12B664.
  The filename at .data 0x40AF0 is 0x358 bytes from the SEL_WAIT base
  used by the allocation and release diagnostics. All 47 functions
  in [0x12AF7C, 0x12F4A8) build together and own .data [0x40798, 0x40BD8),
  including all 48 string-table pointers. The rebuilt archive and
  selection objects together reproduced the old 0x5B0-byte data import
  and all 48 relocation targets before the final three strings were added.
  Japan and PAL compile [0x12BB18, 0x12F028) with the same data.
  The earlier regional fragment remains in archive_regional.c.
  The USA unit also owns .rodata [0x8160, 0x83C0) and .bss
  [0x8B2E0, 0x8CA20). MWCC emits the same 604 read-only bytes as
  the retired import, including three copies of the 11 by 6 machine
  grid for lookup, reverse lookup and row length. A signed comparison
  in fn_1_12F028 preserves the branch after the call to fn_1_F89E4.
  Native state definitions replace the BSS primer in fn_1_12F358.
  The two byte flags at 0x8B5F0 and 0x8B5F1 precede eight selection
  handles at 0x8B5F4 and the profile REL's 0x140C-byte ProfileState
  at 0x8B614. Placing the handles in a separate MWCC object rounded
  their address up to 0x8B5F8. Their placement here is inferred from
  alignment and use across the selection and profile screens.
* **enemy_ctrl_d.c** is a descriptive name. In enemy_ctrl.c the CPU
  flags select fn_1_12F4A8 or fn_1_130C84. Both use fn_1_130B8C for
  steering. These three functions build together at [0x12F4A8, 0x130EE8).
  MWCC emits 404 bytes of .rodata at 0x83C0, the 30 lane pairs at
  .data 0x40BD8 and the 34 switch targets at 0x40CC8. The first 404
  bytes match the retail object directly. The linker supplies the four
  trailing zeros before 0x8558, so objdiff gives no matched-data credit
  for that 408-byte section despite the matching linked bytes. Both duplicate literal primers and the imported constant and
  lane images are gone. The existing marked workarounds in fn_1_12F4A8
  still need a natural-C replacement.

### ADXF, ADXT and RNARES state; `adx_sjd.c`'s strings (2026-12-12)

| TU | now owns | form |
|---|---|---|
| `adx_fini.c` | `.bss` 0x80186630..0x80186FA8 | the reference count, three state words, the command index, counters, history, the invalidate flag, the partition table and `ADXFFile[16]`, defined ahead of `ADXF_Init`/`ADXF_Finish` (`include/dol/adx_fs.h` declares them for `adx_fs.c`) |
| `adx_inis.c` | `.bss` 0x80178CA8..0x801798C0 | `ADXT_Init`'s reference count, an unused word, the main and file-system server ids, the V-sync count and `ADXTHandle[16]`, zero-initialized scalars ahead of the handle table, replacing the `adx_inisBss` view |
| `rna_res.c` | `.bss` 0x80192BD0..0x80192D68 | the reference count, the external-area flag, buffer count, area size and address, then `RNAResource[32]`; `fn_8005BFB4` calls the inlined `fn_8005BE98` per used handle |
| `adx_sjd.c` | `.rodata` 0x80090018..0x80090060 | the `fn_80047464` error message as two literals (`-str readonly`) |

The earlier reading was wrong: `adx_fini.c` and `adx_fs.c` are two TUs, not one. MWCC addresses objects
defined *before* a function off one section base when the function touches several of them, whether
they are static or global; objects defined later (or extern) are addressed by name. Retail's
`ADXF_Init`/`ADXF_Finish` use the base, `ADXF_Close`'s command history uses names, so the objects live
in `adx_fini.c`. Merged into one TU, `ADXF_Close` and `fn_8004F818` change. The same rule closes
`adx_inis.c` (its callee-saved base register is the section base, not a struct pointer) and `rna_res.c`.

`.bss` order, measured again on GC/1.3.2 with `-sdata 0`: under `-inline deferred` objects defined
before their code are laid out in reverse definition order; otherwise in first-reference order, with
`= 0` objects first in definition order. `adx_fini.c` therefore builds with `-inline deferred` (it
also puts `ADXF_Init` before `ADXF_Finish` in source, emitted in the reverse order as retail has them),
and `adx_inis.c`/`rna_res.c` initialize their scalars to zero. `rna_res.c` takes `-sdata 0 -sdata2 0`
like the rest of CRI's code; its existing `opt_propagation` pragma in `fn_8005C120` is now a marked
device (a natural loop leaves 38 words of register permutation after 6,624 declaration orders).

Every function is byte-identical. dtk's sizes counted padding (`lbl_80178CBC` 0xC00, `lbl_80192BE4`
0x180) and hid word objects (`lbl_80186630`, `lbl_80178CA8`, `lbl_80192BD0` are split into words in
all three symbol files). 4 data units retired and `lbl_8008FFE0.c` cut around `adx_sjd.c`'s strings
(22 -> 19 in `src/dol/data`). USA-verified: 16/16 hashes, lint clean; Japan and PAL configure.

Measured and left: the ADXT version string and its pointer (0x8008FFE0..0x80090018) belong to
`adx_inis.c` and `adx_bwav.c`'s eight tag strings to `adx_bwav.c`, but both TUs build in Japan and
PAL, whose symbol files do not name the strings. `.sbss` 0x801A6D30 sits between `gxutil.c` and
`gxcache.c`, neither of which references it.

### SDK version strings, AX/AXFX/CARD/EXI data, ADX tags and `lg.c`'s pool (2026-12-12)

| TU | now owns | form |
|---|---|---|
| `AXComp.c` (new) | `.data` 0x80124800..0x80126240 | `u16 __AXCompressorTable[3360]`, 32-aligned (AXVPB's data ends 0x18 bytes earlier) |
| `DSPCode.c` (new) | `.data` 0x80126240..0x80128160, `.sdata` 0x801A64F0 | `u16 axDspSlaveLength = 3984 * 2; u16 axDspSlave[3984]` |
| `axfx.c` (was `dol/fn_80025D00.c`) | `.sdata` 0x801A64F8..0x801A6500 | static `__AXFXAllocFunction`/`__AXFXFreeFunction`, the `__AXFXAlloc`/`__AXFXFree` hooks and `AXFXSetHooks` |
| `dsp.c`, `CARDBios.c` | `.sdata` 0x801A6500, 0x801A6508 | `__DSPVersion`, `__CARDVersion` as string-literal pointers; `DSPInit`'s message and build date are literals (the struct view is gone) |
| `CARDUnlock.c`, `CARDNet.c` (was `CARDGetSerialNo.c`) | `.sdata` 0x801A6510, 0x801A6518 | `static u32 next = 1`, `u16 __CARDVendorID = 0xFFFF` |
| `perf.c` | `.data` from 0x8012B548, `.sdata` 0x801A6580..0x801A6590 | `__PERFVersion`, `static volatile s32 CurrAutoSample = -1`, `static volatile u32 CurrToken = 0xFFFF` |
| `ai.c`, `arq.c`, `AX.c` | their version strings and pointers | `__AIVersion`, `__ARQVersion`, `__AXVersion` |
| `SetExiInterruptMask.c` (EXIBios) | `.data` 0x80123D00..0x80123E10, `.sdata` 0x801A6460 | `__EXIVersion` and `EXIGetTypeString`, which retail dead-strips while keeping its twelve device-name strings; mwld strips it here too |
| `adx_inis.c`, `adx_bwav.c`, `adx_baif.c`, `adx_bau.c` | `.rodata` 0x8008FFE0..0x80090018, 0x80090060..0x8009009C | the ADXT build banner behind a `const volatile` pointer; the RIFF/WAVE, FORM/AIFF and .snd/.sd tags as `memcmp` literals, fmt/data as pointer initializers; all four take `-str readonly`, `adx_baif`/`adx_bau` `-sdata2 0` |
| `lg.c` | `.sdata2` 0x801A7370..0x801A7398 | literals instead of the pool map (below) |

Japan and PAL: the earlier blocker ("the region symbol files name neither the strings nor anything near
them") holds only for TUs with no other object in the section. `.data` 0x80123B20..0x80124800 and `.sdata`
0x801A6400..0x801A6530 move by one delta in each region (Japan -0x7A0/-0x780, PAL +0x28C0/+0x34B0), and so does
`.rodata` 0x8008FF40..0x800900A0 (-0x9C0/+0x1EC0); the AI, ARQ, AX and EXI strings get symbols at the USA
address plus that delta. `perf.c` and the ADX TUs need none: their ranges hold symbols both regions name.

`lg.c`: a float literal passed to a `double` prototype folds to a double constant, so `pow` is declared with
the float parameters lg calls it with; `x / 128.0f` (not `* 0.0078125f`) is the spelling that keeps
`fn_8006B99C` byte-identical, and `u32 local[1] = {0x1000}` supplies the pooled word. MWCC 2.0p1 enters a
static whose address is read in the pool when it parses the read, and a plain literal when it generates the
code, so `fn_8006BCF8`'s 1024 device (an object) would precede pi; reading pi through its address in a
statement of its own restores retail's order (marked device). `lg.c`'s pool map is gone (73 -> 72).

Every function is byte-identical. 17 data units retired (19 -> 3 in `src/dol/data`). USA-verified: 16/16
hashes, lint clean; Japan and PAL configure. Left: `lbl_80095EC0` (the boot picture, a disc asset);
`lbl_8012D9B8`, 18,600 bytes of AHX tables after `ahx_synthobj.c`'s data that interleave objects
`ahx_bits.c`, `ahx_decode.c` and `ahx_synthobj.c` read (a data-only TU whose name is unknown); `.sbss`
0x801A6D30, read by `avframe.c`/`avsystem.c` but between `gxutil.c` and `gxcache.c`, neither of which uses it.

### `movie_module`: `mps_lib`, `uty_tmr`, `fn_12_6ECC` and `mpv_lib` own their data (2026-12-12)

| TU | now owns | form |
|---|---|---|
| `mps_lib.c` | `.bss` 0x4DB0..0x4DC0 | `lbl_12_bss_4DB0 = 0`, `lbl_12_bss_4DB4 = 0`, `u32 lbl_12_bss_4DB8[2]` (the `.data` declspec on 4DB0 is gone) |
| `uty_tmr.c` | `.bss` 0x1B770..0x1B780 | three objects: channel, init flag and the `s64` timer unit; `fn_12_33604` assigns them by name |
| `fn_12_6ECC.c` | `.bss` 0x4DC0..0x4E40 | the two 64-byte scan tables, defined after the code |
| `mpv_lib.c` | `.rodata` 0x890..0x928, `.bss` 0x4E78..0x52F0 | the `CRI MPV/GC Ver.1.852` banner, the default configuration record (`fn_12_CBC4`, magic 0x5A5A5A5A) and the work area `fn_12_D0B8` addresses off 0x4E78 |

`.bss` order on GC/1.3.2: objects defined before the code take first-reference order, `= 0` scalars first
in definition order (`= {0}` arrays go to `.data`); objects defined after the code take reverse definition
order. `mps_lib.c` uses the first, `fn_12_6ECC.c` and `mpv_lib.c` the second (`mpv_lib.c`'s 0x404-byte
work area is only read by `fn_12_D0B8`, which is not in the object). `uty_tmr.c`'s `fn_12_33604` writes
the channel, flag and unit through one base register: MWCC's section base for a function that touches
several objects defined before it, so the old `s32 *state` view of a 16-byte `lbl_12_bss_1B770` is
gone. `lbl_12_bss_1B770` is 4 bytes in all three symbol files; `lbl_12_bss_1B774` is new.

`fn_12_D0B8` (MPV initialization, `.text` 0xD0B8..0xD42C) is in `mpv_lib.c`'s TU but remains a
standalone assembly unit (`dcbz_l`, `mfspr HID2`); it reaches the data by symbol, so the data moves
without it. Eleven orphaned `include/rel/movie_module/data/` headers were removed. 7 data units retired
(8 -> 1 in `movie_module`). USA-verified: 16/16 hashes, lint clean; Japan and PAL configure.

Left: `.rodata` 0x2E10..0x2E78, the `CRI CFT/GC Ver.1.29` banner and the float pool shared by
`cftyp422_ppc.c` and `fn_12_3D624.c`, with the paired-single units `fn_12_3CB74` and `fn_12_3D144`
between them in `.text`. Owning it needs those two in the same object.

### `profile_b.c` owns `.bss` 0x220..0x860C8 (2026-12-12)

The 2026-12-10 entry kept the seven objects at 0x220..0x860C8 in a `.bss`-only unit because `profile_b.c`
touches 0x860C0 first. The movie_module batch's law settles it: objects defined after the code take
reverse definition order, so `profile_b.c` defines them after `fn_16_6CD8` in reverse address order
(`rel_define.py profile rel/profile/profile_b.c .bss 0x220 0x860C8`, `tail` style; every function
byte-identical). `lbl_16_bss_B0B4` is read only by `profile.c`, but `profile.c`'s base registers already
exclude everything past 0x220. 1 data unit retired (`profile` 1 -> 0). USA-verified: 16/16 hashes, lint clean.

### `emb_paste_editor.c` builds whole and owns its `.rodata`, `.data` and `.bss` (2026-12-12)

Merged 12 code units (43 functions, `.text` 0xC400..0x1307C) into a single GC/2.5 `-fp_contract off` unit
owning `.rodata` 0x288..0x4E0, `.data` 0x1A40..0x3360 and `.bss` 0x7EDC0..0xA1768, retiring all 14
remaining `src/rel/customize/data/*.c` units (128 records in `state/dataimports/GFZE01.json`, 19 orphaned
`include/rel/customize/data/*.h` headers), its `.fzgxpool` primers and its pool maps.

- `emb_paste_draw_confirm` is auto-inlined into `fn_3_E6F8` (`strip_allow.txt`).
- Two marked layout stubs (`emb_paste_layout_bss_order` for `.bss` first-access/anchor order,
  `emb_paste_layout_data_file` for `"emb_paste_editor.c"` ahead of the card row states, both in
  `strip_allow.txt`), plus the inherited per-function pragmas and volatile snapshot device.
- Japan/PAL units (`fn_3_1180C`..`fn_3_11994`, `fn_3_11F60`..`fn_3_11FD0`, and the three existing
  regional units) stay in `src/rel/customize/emb_paste_editor_regional.c` via `regional_fragments.json`.
- `tools/consolidate/declfix.py`: fix multi-line MWCC error joining and non-greedy signature match.

Customize data units: 14 -> 0 (code units 20 -> 9, pool maps 9 -> 0). USA-verified: 16/16 hashes,
`fzgx lint` 0 findings; Japan and PAL configure.

### `main_rel`: seven one-unit TUs own their neighbouring data (2026-12-12)

`rel_define.py` was run on both direct-unit neighbours of every run of `main_rel` data-import units. Seven
runs pass for exactly one neighbour (the other fails on layout or code), and are applied:

| TU | now owns | form | readers |
|---|---|---|---|
| `ranking_d.c` | `.rodata` 0xDA20..0xDAE8 | three `const u16` id lists ending in `0xFFFF` | none by name |
| `mode.c` | `.bss` 0x970..0x978 | `u8 lbl_1_bss_970[8]` | `_prolog.c` and other modules |
| `stcoli.c` | `.bss` 0x3BE8..0x3C00 | `u8 lbl_1_bss_3BE8[24]` | none by name |
| `ptclput.c` | `.bss` 0x6EA90..0x6EA98 | three scalars after the code (reverse definition order) | `ptclput.c` only |
| `prog_b.c` | `.bss` 0x6F638..0x6F640 | `u32 lbl_1_bss_6F638` | `driver.c` |
| `reset.c` | `.bss` 0x7AD58..0x7AD60 | `u8 lbl_1_bss_7AD58` | `mdlload.c` |
| `custom_memcard_b.c` | `.bss` 0x8E3D0..0x8E428 | five arrays, reverse definition order | `sel_static_disp.c` |

Only `ptclput.c` is also its objects' sole reader; the others rest on adjacency plus the layout check. Every
function is byte-identical. 8 data units retired (110 -> 102 in `main_rel`). USA-verified: 16/16 hashes, lint
clean; Japan and PAL configure.

The other runs fail: `.rodata` runs between direct TUs are literal pools whose order `rel_define` cannot
reproduce (camera, game, ptclput, face, enemy_ctrl_d, rep_memcard, ranking_c); most `.data` runs hold objects
the TU's header types do not match ("definitions do not match the units"); the remaining `.bss` runs need typed
definitions of `Obj_*` views or sit next to TUs that are still split into block units.

### `title`: `operation.c` builds whole and owns its data (2026-12-12)

`src/rel/title/operation.c` collapses all 15 `rel/title/operation/fn_8_*.c` units plus the 9
operation prologue functions (`fn_8_5C54`..`fn_8_67B0`) moved from `src/rel/title/title.c` into one
whole `GC/1.3.2` `-fp_contract off` translation unit (52 functions, `.text` `0x5C54..0xCF58`). It
owns its entire `.rodata` (`0x160..0x368`), `.data` (`0x7E50..0xA0C0`, including `lbl_8_data_7E50`
and `lbl_8_data_7E54` previously parked at the tail of `title.c`), and `.bss` (`0x2A8..0x540`).

- Retires 6 `title` data units (`lbl_8_bss_2A8`, `lbl_8_bss_2B0`, `lbl_8_bss_2B8`, `lbl_8_bss_2C0`,
  `lbl_8_bss_3D0`, `lbl_8_data_8050`), trims `lbl_8_rodata_0.c` to `0x0..0x160`, retires 175
  `state/dataimports/GFZE01.json` records, 50 orphaned `include/rel/title/data/*.h` headers, 13 pool
  maps and 124 `.fzgxpool` primers.
- One marked layout stub (`op_layout_rodata_page` in `config/GFZE01/title/strip_allow.txt`, fixing
  the `.rodata` `0x160..0x18F` first-use order where `0.1f` is unread by any retail function).
- Japan/PAL regional units (`fn_8_8C48`, `fn_8_8C80`, `fn_8_BAEC`, `fn_8_BC04`) are preserved in
  `src/rel/title/operation_regional.c` via `config/GFZE01/regional_fragments.json`.
  Since retired: `operation.c` builds whole for GFZJ01 and GFZP01 too, once the Japanese
  `GXSetProjectionv` call in `fn_8_C038` (`#if VERSION == VERSION_JPN`) was restored.

Title data units: 10 -> 4 (code units 19 -> 5, pool maps 15 -> 2, primers 135 -> 11). USA-verified:
16/16 hashes, `fzgx lint` 0 findings; Japan and PAL configure.

### `title`: `title.c` absorbs `_prolog.c` and owns the remaining 4 data units (2026-12-12)

Merged `src/rel/title/_prolog.c` (`fn_8_0`..`fn_8_784`, `.text 0x0..0x82C`, `.bss 0x228..0x238`) into
`src/rel/title/title.c` (now 50 functions, `.text 0x0..0x5C54`, `GC/1.3.2`) owning `.rodata`
`0x0..0x160`, `.data` `0x0..0x7E50`, and `.bss` `0x0..0x2A8`.

- Retires all 4 remaining `title` data units (`lbl_8_bss_0.c`, `lbl_8_bss_20.c`, `lbl_8_bss_238.c`,
  `lbl_8_rodata_0.c`), 77 `state/dataimports/GFZE01.json` records, 3 orphaned
  `include/rel/title/data/*.h` headers (`lbl_8_data_318.h`, `lbl_8_rodata_48.h`, `lbl_8_rodata_368.h`),
  both remaining pool maps (`_prolog.c`, `title.c`), and all 11 `.fzgxpool` primers.
- Splits `title_intro_steps` and the 5 intro strings (`0x3D8..0x434`) out of `lbl_8_data_318` so
  `fn_8_4D8` addresses them off `.data` directly; replaces `struct TitleState`/`TitleRodata` pointer
  casts with direct `.bss` globals and float literals.
- Five marked layout stubs (`title_layout_order`, `title_layout_rodata_mid1..4` in
  `config/GFZE01/title/strip_allow.txt`) fix `.rodata 0x0..0xEC`, section-base order, and
  `.bss 0x0..0x2A8`.

Title data units: 4 -> 0 (code units 5 -> 4, pool maps 2 -> 0, primers 11 -> 0). USA-verified:
16/16 hashes, `fzgx lint` 0 findings; Japan and PAL configure.

Since retired: the five layout stubs, the section attributes and the `explicit_zero_data` pragmas.
The literals come from static helpers inlined at every call and the `.bss` order from seven
explicitly zeroed scalars. `title.c` builds whole for GFZJ01 (48 functions) and GFZP01 (53) too.

### 2026-12-12 — AV display state and USA data symbols after PRs 495–500

The locked-cache allocation in avsystem.c reserves 0x1C bytes. The frame swap in
fn_8006FEFC identifies the current buffer, two buffer addresses, frame counter
and next index. GX setup and the FIFO calls identify the final two pointers.
The progressive scan prompt uses the same buffer pair. All three consumers now
share AvDisplay. MWCC emits a four-byte pointer at lbl_801A6D30. The remaining
four bytes before lbl_801A6D38 are alignment space. The defining TU is still
unknown, so the pointer remains in its own data unit.

After linking the combined tree against retail, running
`python3 tools/consolidate/sync_target_symbols.py --apply` synchronized the AV
pointer and EXI, DSP, customize and title objects. The USA report credits
5,068,413 of 5,068,413 data bytes. All three regional builds pass 16 hashes each.

## 2026-12-13 — Shared declarations for the main_rel selection display

From `2bde3b251`, configure GFZE01 and run
`python3 tools/consolidate/nopro_retire.py --prune --fix --apply rel/main_rel/sel_static_disp.c rel/main_rel/sel_static_disp_c.c`.
The shared prologues still declared types and externs used only by independent blocks.
Using the blocks that actually include each prologue as roots removed 365 and 270
unused declarations respectively. This let 14 and 2 more functions share their
file's prologue. The project-wide noprologue count fell from 137 to 121.
A repeat pass found zero further candidates in the two files.

The tool compared affected MWCC objects in their matching regions before writing.
Four compiler-local pool names changed in two units, with the same defining
section and offset and the same retail targets. USA, Japan and PAL each passed
16/16 retail hashes and lint reported zero findings.

## 2026-12-13 — Selection display part interfaces and adjacent units

Starting at `68f14c51b`, the six-argument declaration of `fn_1_14A9D0` in
`sel_static_disp_b.c` agrees with all its calls. Its old K&R definition had an
unused seventh parameter. The missing prototype in the shared prologue added a
byte mask to the calls in four units. The selection count in `fn_1_14B93C`
comes from byte loads. The name entry code uses the game record at offsets
0xE0 and 0xE2 and passes the encoded name to the unsigned-byte validator.

The body, cockpit and booster wrapper pairs pass alpha through f1. See calls in
`bg_cas_c.c`, `toolkit_b.c` and `operation.c`, the comparisons in
`fn_1_14DEC8`, `fn_1_14E09C`, `fn_1_14E1E0` and the scale argument to
`fn_1_55FF0` in `objput.c`. The part record accesses at +0x344, +8, +0
now use one model slot type. The selection table numbers passed to
`fn_1_14F118` and `fn_1_14F270` are signed halfword indices. The default
part ordinal in `fn_1_128B00` comes from constants or `fn_1_14D670`.
Declaring the result as a byte in sel added a mask in `fn_10_3954` and
`fn_10_75D4` when switching to the shared table interface.

Use `tools/consolidate/nopro_retire.py --fix --apply` after reconciling the
declarations, with `rel/main_rel/sel_static_disp_c.c` as the TU. Before merging,
`tools/consolidate/decl_prune.py --blocks --apply` on the two display files
removed 1,301 declarations in sel_static_disp_c and 1,054 in sel_static_disp.
The pass retains static primers and compares MWCC objects for every matching
region. Replayed the former from its intermediate source in a fresh worktree.
With `relmerge.py --keep` excluding units outside each range, merged
0x14BCBC..0x14BD94 (two units) and 0x14F118..0x14F344 (three units) into
one object each across all regions. No new fragments or pool maps.

Project scope changed from 554 to 551 code units and 121 to 91 noprologue
blocks. All three regions passed 16/16 hashes and lint reported zero findings.

## Selection display and model loading

The Japan and PAL fragments for sel_static_disp and sel_static_disp_c
can use the primary source for 18 and 21 functions respectively.
`relmerge.py --share-regional --apply` checked each fragment with its
regional MWCC profile and retained the regional object boundaries.
The literal names changed in fn_1_1375C0 and fn_1_14EEC4. The replacement
maps preserve the defining section and address of each literal.

fn_1_14D728 reads three signed part indices per request. fn_1_14D8DC
advances requests by 0x10 and fn_1_818BC reserves 0xA20 per vehicle for
three 0x360 part records. The shared parts header covers both loaders
and their clients, including the title module.

The inferred reset.c / mdlload.c boundary moves to USA 0xD358C
(Japan 0xD0A34, PAL 0xD3ABC). The two 0x24-byte wrappers following the
last reset state accessor pass model loader results to fn_1_D3B6C,
also used by the compressed loaders. The first direct file string
reference remains at fn_1_D35D4. Archive and game callers use the
returned pointers. The wrappers now express those calls in C.

The project retains 551 code units. The noprologue count fell from 91 to 74.
All three regions passed 16/16 hashes and lint reported zero findings.

### `main_rel`: `.bss` runs placed among a TU's existing definitions (2026-12-13)

`rel_define.py` gains a `slot` style for `.bss`: the definitions (address or reverse order) go before each
existing top-level definition ahead of the first function, keeping the TU's `extern` lines. It now also
requires every object the TU already defined in the section to keep its offset, and includes a donor's
header when the picked type is a typedef the TU cannot see. Applied where it passes:

| TU | now owns `.bss` | form |
|---|---|---|
| `_prolog.c` | 0xA8..0x960 | 60 `u32` (the movie function table `movie_module`'s prolog fills), `lbl_1_bss_198[0x7C0]`, `lbl_1_bss_958[2]`, reverse definition order between `lbl_1_bss_58` and `s_bss_78` |
| `camera.c` | 0x1008..0x1010 | `s16 camera_transition_count` ahead of the native `.data` |
| `game_b.c` | 0x384B8..0x384C0 | `u8 lbl_1_bss_384B8[8]` |
| `memcard.c` | 0x7AC20..0x7AC48 | two objects, reverse definition order |
| `enemy_ctrl_b.c` | 0x7ACD8..0x7ACF8 | seven objects, reverse definition order |
| `sel_static.c` | 0x8CA20..0x8CA28 | four objects, reverse definition order |

Every function is byte-identical. 41 data units retired (102 -> 61 in `main_rel`). USA-verified: 16/16
hashes, lint clean; Japan and PAL configure.

`rep_memcard.c` 0x8EF20..0x8F568 passes for USA but is not applied: GFZP01 places `lbl_1_bss_8EF20` 0x10 past the
end of `lbl_1_bss_8EDF0`, at the next 32-byte boundary, which points to a TU boundary there.

Still failing on layout with every style and split point: `reset.c` 0x7ACF8..0x7AD48, `custom_memcard.c`
0x8CA28..0x8CA40, `stcoli.c` 0x3BC0..0x3BE0, `prog.c` 0x6F5C0..0x6F5F0, both neighbours of 0x8E518..0x8ED88.
`prog.c` 0x6F520 and `stcoli.c` 0x1800..0x3BC0 fail because the donor's header (`camera.h`, the
`live_camera` types) redeclares objects the TU types differently.

## sel_static_disp_c.c

One GC/2.5 compilation now owns the ten code fragments and twelve data units.
The USA ranges are `.text` 0x14A00C..0x14D5CC, `.rodata` 0x9828..0x99D8,
`.data` 0x42878..0x43E78 and `.bss` 0x8E518..0x8E6B0. The selection state
follows MWCC first-use order without BSS primers. MWCC inlines the USA
full-width conversion and all three calls to the scroll limit helper.
The linker strips their unused out-of-line copies.

Regional symbol sizes come from each region's compiled object. Using each
object separately accounts for PAL's extra function and localized tables.
The split ranges stayed fixed during symbol synchronization. Objdiff matches
all code and data in all three regions, including 47 functions each in USA
and Japan and 48 in PAL.

### GFZE01 movie_module matches its Sofdec map (2026-12-14)

The 78 mapped files own all 789 mapped functions in order. The two REL
entry points remain in _prolog.c. There are no standalone data or assembly
units and no mwcc_pool rewrites in this module. The map still records
uncertain historical boundaries where multiple arrangements match.

- mps_del.c owns both start-code classifiers. GC/1.3.2 emits two 28-byte
  jump tables at .data 0x30 and 0x4C. Splitting at 0x67A4 gives the second
  object 8-byte alignment, moving its table to 0x50 and failing the REL hash.
  The paired tables outweigh the earlier inference from callers.
- mpv_bdec.c owns the four constant tables through .rodata 0x760 and the two
  scan buffers. The double at 0x760 belongs to fn_12_72F4 in mpv_cdec.c.
- mpv_lib.c includes the locked-cache initializer through .text 0xD42C.
  cftyp422_ppc.c includes both paired-single converters and the final table
  initializer. Its banner, literal pool, version pointer and five tables
  now come from one object. The shared alpha load uses the retail relocation
  at banner + 0x58. The initializer retains deferred code generation locally.
  Deferring the entire file places both assembly routines before fn_12_3B65C.
  Removing the separate initializer also removes its literal-pool primer.
- The three former assembly files retain their instruction streams as
  CodeWarrior assembly functions. Their hardware kernels are evidenced in
  docs/history/findings/gfze01-assembly-origin-audit.md. Their C frames and control
  flow still need recovery and remain classified as mixed-review.

The map generator includes the earlier SFD and MWSFD boundary decisions.
Two consecutive runs reproduce the same map. All three regional builds
pass their 16 retail hashes.

### MPV initialization in C (2026-12-14)

Recovered fn_12_D0B8 from the local agy initialization probe and the GX
object. Its 884 bytes match in mpv_lib.c. The HID2 read and store surround
a compiler-scheduled load at 0xD194. The 91 cache lines compile into 13
groups of seven with ppc_dcbi and ppc_dcbz_l. The VLC initializer receives
one pointer in r3 and never consumes r4.

The 12 mismatching bytes of the isolated probe were all BSS displacements.
The flag is at 0x4E78, the 1024-byte clipping table at 0x4E7C, its biased
pointer at 0x527C, the 92-byte manager at 0x528C and the version pointer
at 0x52E8. The deferred initializer sees all definitions in the same
section. The 0x2000 handle stride is shared by creation and callback setup.

### sfd_mps.c uses explicit inline helpers (2026-12-14)

With GC/1.3.2 -inline on,noauto,deferred, the 22 internal helpers that
formerly appeared only in the strip list expand at their call sites.
The public fn_12_26664 calls fn_12_26534 directly without dont_inline.
The entire 0x192C-byte .text matches the extracted USA object before
linking, and all three regions pass 16 hashes. This resolves the inlining
warning. The inferred sfmps_ReadAll handle type remains under review.

### ARGB lookup table and shared SFX interface (2026-12-14)

fn_12_3CB74 advances its two chroma bases by 0x1000 and 0x2000 and scales
each sample index by 16. The alpha builders fn_12_3B65C and fn_12_3BEF0
write three sets of 256 four-float entries. CFTArgbTable gives the first
builder its component arrays and the second its 768-entry view. The shared
SFXHandle field at +8 supplies the output pitch when nonzero, otherwise
the ARGB paths use four times the source width. The registered converter
signature now names the table type. Its assembly body is unchanged.

All eight CFT functions match the extracted .text before linking. The two
ARGB converters still need C control flow around their paired-single kernels.

### Movie decoder timecodes

The decoder and playback timer share the seven-int SfdTimeCode passed to
fn_12_2E374. The decoder snapshots enclose it between a validity flag and
the value/scale pair. Ten local declarations now use this layout, including
the output-start path that only reads frame_offset.

fn_12_2814C writes hours through frames at offsets 8 through 20. Its 29.97
and 59.94 fps tables each contain eight signed counts. The first minute in
each ten-minute block uses all frame numbers, and the remaining nine skip
two or four each. The linker supplies the final four bytes before C78 as
alignment padding. The extracted USA decoder text matches byte for byte.
Removing pool_data off still shrinks fn_12_2814C from 440 to 436 bytes.

### MWPLY start, stop and pause

In mwsfdply.c, fn_12_39930 calls fn_12_39678 while the start paths contain
the decoder stop and pause operations. The player interface in mwsfdcre.c
also stores mwSfdPause, and creation calls fn_12_390E4. Shared inline bodies
with external entry points preserve both uses. GC/1.3.2 with -inline
on,noauto,deferred reproduces the full extracted USA .text without the
dont_inline override or four stripped helper bodies. The AFS and filename
diagnostics occupy the first two read-only objects, before the floating
constants. The 663 bytes of .rodata match the extracted data before the
linker's final alignment byte. The compiler setting and declarations are
reconstructed from the call sites and layout.

### MWPLY creation and reference buffers

GC/1.3.2 with -inline on,noauto,deferred also preserves the call from
fn_12_3763C to fn_12_38340. The frame-size and arena helpers expand in
their callers. The player interface retains the address of mwSfdDestroy
while the error paths in creation inline its cleanup. The first eight
diagnostics follow the transport tables in .rodata. Naming these strings
preserves their order independently of where the helpers expand.

Removing the local dont_inline override and fifteen strip allowances leaves
one stripped function, mwPlyAttachPicUsrBuf (80 bytes at object offset
0x1808). Both retained spans match the extracted USA .text, 10,896 bytes
in total. All three regions passed the 16-target hash check.

### `sel_static_disp.c` absorbs `custom_memcard_b.c` and owns its data (2026-12-14)

The seven functions of `custom_memcard_b.c` (`fn_1_13198C`..`fn_1_132FB4`) and the 92 of `sel_static_disp.c` are one
retail translation unit. The two parts read one literal pool, and their section bases start at the TU's first object.
The `"sel_static_disp.c"` assert string at `.data 0x419E0` names the file. One GC/2.5 compilation (`-fp_contract off`) now
builds all 99 functions in all three regions. It owns these USA ranges:

| Section | Range |
|---|---|
| `.text` | 0x13198C..0x1420E0 |
| `.rodata` | 0x8558..0x92C0 |
| `.data` | 0x40F58..0x42198 |
| `.bss` | 0x8E3C8..0x8E428 |

- **Retired**: the two code units and their pool maps (USA plus the Japan and PAL `pool_for` maps). Also retired are
  the data units `lbl_1_rodata_8558`, `lbl_1_data_40F58`, `lbl_1_data_414D8`, `lbl_1_data_416B8` and `lbl_1_data_41940`
  (397 import records), and 22 data headers left without an includer. Data units: 14 -> 9 (`main_rel` 11 -> 6).
- **Data in C**: the 79 named `.rodata` objects are typed definitions placed before their first user, and 535 pool
  reads are literals. `.data` strings are plain `char` arrays, with no section `__declspec`, alignment attribute or
  `explicit_zero_data` pragma.
- **Exported tables**: `lbl_1_rodata_8558`, `85AC` and `9194` stay global, because `sel` and `profile` read the first.
- **Region differences in source**: Japan's `lbl_1_rodata_8F40` has 7 rows (`VERSION_SELECT(9, 9, 7)`). PAL's bar sizes
  are literals. The help table `lbl_1_data_414D8` has one `char *` type in every region.
- **Byte-identical sections**: `.rodata`, `.data` and `.bss` match retail in each region. The one exception is the
  16-byte weak `sqrtf` constant head of `<msl/math.h>`, which the link strips.
- **Devices**: two lost-code stand-ins (`strip_allow.txt`). `sel_static_disp_stripped_head` creates the literals
  retail has before `fn_1_13198C`; one of them, 12.0f, is absent in Japan. `sel_static_disp_stripped_scales` creates
  0.87f, 9.0f and 0.65f after `fn_1_136CC4`, words that no code loads in any region. The `opt_propagation` device in
  `fn_1_13EA9C` remains.
- **Source shapes**: the merge needed callee prototypes in caller-visible register order. `fn_1_13A994` and
  `fn_1_136174` take the two float scales third and fourth. `fn_1_13FB8C` takes `s32` sizes and casts them to `s16` in
  its body. The literal and aggregate shapes are in `docs/MWCC_IDIOMS.md` ("Literal and aggregate shapes from the merged
  selection display").
- **Verification**: all three regions pass 16/16 `dtk shasum` and lint reports no findings.
- **Superseded open items**: the original filename of `custom_memcard_b.c` and its `.rodata` ownership (listed open
  above) are resolved by this merge.
