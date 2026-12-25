# Backlog: what is open, and why

The current list of open work and the blocker of each item. History and evidence live in
[TU_COLLAPSE.md](TU_COLLAPSE.md); this file only names what is left. Counts come from
`uv run tools/fzgx.py scope` (`--list` names every remaining data unit); quote them from there.

Update this file in the same commit that closes or blocks an item: delete closed rows, add a row
for every newly measured blocker.

## Data ownership (R2): data units

All 8 remaining data units are hand-owned, typed data-only TUs (zero generated `src/**/data/` or `include/**/data/` files remain):

| Module | Unit | Notes |
|---|---|---|
| main | `src/dol/ahx/ahx_table.c` | Typed AHX synthesis tables (`AhxSynthFn[16]`, `f32[544]`) shared across `ahx_bits.c`, `ahx_decode.c`, `ahx_synthobj.c` |
| main | `src/dol/locale.c` | Real data-only TU |
| main | `src/dol/sasnd/sasnd_table.c` | Typed sound driver tables |
| main_rel | `src/rel/main_rel/bitmap_asset_table.c` | Typed bitmap asset table |
| main_rel | `src/rel/main_rel/bitmap_index_table.c` | Typed bitmap index table |
| main_rel | `src/rel/main_rel/custom_parts_table.c` | Typed custom parts table |
| main_rel | `src/rel/main_rel/machine_table.c` | Typed `MachineParameterRecord` table |
| movie_module | `src/rel/movie_module/sfd_mpv_tables.c` | Typed video time tables; a separate file by measurement (in `sfd_mpv.c` they are reached through the section base, 55 lines differ) |

## Open R5–R7 items

**Current verified baseline (`uv run tools/scope_metrics.py`, 2026-12-25):**
- **R1 (TU fidelity)**: DONE (`rel_tu_files_multi_unit: 0`, `rel_tu_files_one_unit: 212/212`, `dol_tus_one_unit: 277/277`, `noprologue: 0`).
  2026-12-25: `archive.c`, `enemy_ctrl_d.c` and `sel_static.c`, the last units compiled from a generated copy, compile from the source itself. The
  `fzgx:begin`/`end` markers, the text of pasted headers and about 230 includes between functions are gone from all files (includes stand at the top).
- **R2 (Data ownership)**: DONE (8 hand-owned typed data-only TUs, `scaffolding_names: 0`).
- **R3 (Build independence)**: DONE (`pool_remapped_units: 0`, `primer: 0`).
- **R4 (Platform boundary)**: `hw_literals: 0`, `intrinsics: 0`; **508/508 `src/**/*.c` files compile cleanly under host 64-bit GCC `-std=c11 -fsyntax-only`** (portable `#ifdef __MWERKS__` fallbacks in `ppc_intrinsics.h`, `runtime/va_list.h`, `types.h` `AT_ADDRESS`/`FZGX_SECTION`/`FZGX_WEAK`, Sofdec/math/OS/TRK units).
- **R5 (Portable game C)**:
  - **Host link, repeatable (`tools/consolidate/hostlink.py`, 2026-12-25)**: all **507** C files, SDK included, compile and every module
    links with 0 duplicate definitions. **57** symbols are left undefined: what a port supplies, by group in [PLATFORM_BOUNDARY.md](PLATFORM_BOUNDARY.md). **2** symbols are flagged by `-Wlto-type-mismatch` (`--types`;
    201 before): `mbtowc` and `wcstombs`, whose C declarations are identical (`unsigned short wchar_t` vs GCC's 4-byte builtin `wchar_t`). Fixed-address variables are `AT_EXTERN T x AT_ADDRESS(a);`.
  - **One type per symbol (2026-12-23)**. Rules from the 201 -> 127 -> 36 batches:
    - *Small structs go by value.* `GXColor` is the only colour type. MWCC passes a 4-byte struct through a hidden copy, so
      `tmp = c; f(&tmp)` was the compiler's code written out by hand; write `f(c)`. The slot order in the frame tells the spelling: a pulsing
      or constant colour is a compound literal, `f((GXColor){0xFF, 0xFF, 0xFF, 255.0f * alpha})`.
    - *An address parameter declared `u32` is a wrong definition.* Change the definition to a pointer (or `uintptr_t`), never cast at the call.
    - *Address-taken scalar outputs* have their real type (`f32 value; u8 flag;`); `u8 x[4]` or `u32` stand-ins move the frame slots.
    - `msl/float_limits.h` holds NAN, HUGE_VAL and the `<float.h>` limits; the host form is real floating point.
    - *Never index a struct with pointers by byte or word offset.* `gx[0x204 / 4]` (`avdisp.c`) and `(u8 *)&progress + 0x1FC * i`
      read the wrong field on a 64-bit host; include the real type (`GXData`, `CarProgress`).
    - *Size objects with `sizeof`, never a number.* `alloc_from_heap(__OSCurrHeap, 0x200, ...)` for 128 pointers is half the room a 64-bit
      host needs. `tools/consolidate/sizes64.py` lists such literals (2026-12-23: about 68 replaced). What it still prints is not an object
      size: the `SJMEM_Create` arguments, the arena alignments of 0x20, a frame number in `effect.c`, and the texture list
      (0x20 bytes, enough on both) and the never read model buffer of `effect_car.c`. 2026-12-25: it printed only exact multiples and so missed
      the race's two task managers (0x215C and 0x161C are `TASK_MANAGER_SIZE(200)` and `(120)`); it prints every literal now.
    - *Partial struct views (`tools/consolidate/views64.py`, 2026-12-23)*: machines (`Car`), emblem projections (`EmbProjection`), Sofdec
      handles (`SfdHandle`/`MPVContext`/`MPVMCContext`/`MPVPlaneSet`), memory-card file menus (`MemcardFileMenu`), `OSThread`,
      `FontDrawPacket`, `PhysObj`, `CourseTrackNode`, `EffectObject` and `GamePlayer` now use one shared type each. The 10 remaining
      entries in 8 files are false positives: 8 trailing-object `(T *)(base + 1)` casts (`AhxSynth`/`AhxDecoder`, `AvTexture`/`AvModel`,
      `SkeletonJoint`/`Skeleton`) and 2 `memcard.c` `CardWork.buffer` reuses (`McFile`, `MemcardCheckEntry`).
    - *A definition may take parameters it ignores*: the code is the same, so declare the ones callers pass.
    - *Collapse prototype pairs* (`#ifdef __MWERKS__` / `#else`, `proto_pairs.py`: 287 -> 76). In order: the host form alone; the definition
      with the type its callers were compiled with (`u8` flags); the host form with the narrowing written at the call, `f((s16)x)`.
    - *2026-12-24*: eight pairs were definitions with their parameters in the wrong order (MWCC_IDIOMS.md, "The order of mixed integer and
      floating-point parameters"). `use_headers.py` replaced about 150 more private prototypes; it now writes a cast where the caller was compiled
      with another integer type. `SndVoice` holds the AXART articulator structs, the model and draw callbacks have their types
      (`AvMaterialCallback`, `AvDrawCallback`), and `objput.c` draws `AvModel`s.
    - *The 76 left are evidence, do not search them again* (2026-12-23, every cast form at every call;
      check PAL and Japan too, `memcard.c` needs its pair only there). Retail passes `0xC000` to
      `mathutil_mtxA_rotate_x` whole in some files, so the prototype there took an `int`; in others an explicit cast adds a compiler
      temporary that moves registers or schedules differently, so the prototype there took an `s16`. Both compute the same on a host.
    - Left, 2: `mbtowc` and `wcstombs` (identical C declarations; GCC's builtin `wchar_t` is 4 bytes vs MSL's 2-byte `unsigned short`).
      `load_queue_call` is unified as `(void *, volatile void *)`, `gx_cache_set_tex_copy_dst` in `shadowmap.c` is unified, and the remaining
      narrowing / hidden-reference / non-variadic callers (`parts_get_car_name`, `car_get_name`, `JpegDecReadScanHeader`,
      `gx_cache_set_tex_copy_dst` in `screen_effect.c`, `__CARDGetFontEncode`, `CARDSetDiskID`, `__open_file`, `OSReport` in `usr_put.c`)
      carry host-matching `#else` prototypes alongside their MWCC evidence prototypes.
  - **Lists read past their end (2026-12-25): 22 -> 0.** `rob.c` reads one joint per skin matrix of a model, but the symbol map had cut 23
    joint lists in two, some ends typed as text (`"\"#$'(+,"` is 34, 35, 36, 39, 40, 43, 44). Retail's layout put the end behind the start, so the
    match hid it; a port would have read another object. They are whole again, checked against the matrix counts of all character models
    on the disc (420 parts, none longer than its list). The other data nothing refers to was read: leftovers of the original, not cut-off ends.
    Joint numbers have the names of the `.skl` files (`game/character_joint.h`).
  - **Constant accesses past an object (`tools/consolidate/bounds.py`, 2026-12-25): 0 open, 15 known.** gcc's bounds analysis over all files in
    three regions. Source faults: the TRK messages were read as offsets from a 4-byte array (now the string literals they were), and
    the name entry's eighth letter was two separate fields. Original faults, kept for MWCC and corrected for a host: `memcard_draw`
    reads `memcard_slots[2]` when both slots have a message (`SLOT_OVERWRITES`), and two window loops read a seventh step from an array of six.
    The Japanese host build did not compile (`hud_draw_course_view_lap_count` is static there); CI now checks the syntax of all three regions.
  - **Locals read before they are set (2026-12-25): 10 original faults given a host value.** gcc lists 136 candidates over the three regions. Reading them
    left ten that a reachable path can hit: `spot_light_draw` (lights with `SPOT_NO_FADE`), `effect_draw_car_belt`, `effect_draw_rstart_e3scn_ring`, `CalcLights`
    with no lights, `SndSetFx` with an effect on AUX B only, `SFXZ_MakeZ16Table`/`SFXZ_MakeZ32Table` without Z data, the two venue icons, `car_load_data`
    without a texture file and `sfmpv_DecodeOneUnit` on a slice. `HOST_INIT`
    (`must_match.h`) gives them a value on a host and nothing under MWCC. The other candidates are switches that cover every value the game stores, or
    values that are not used afterwards. `sample_lz_decode_impl` returned the address of a local; on a host that local is static.
  - **Host tests that had stopped running (2026-12-25).** `hostrun.py` looked for `orig/GFZJ01.iso` only, so with any other image name six areas
    (audio, video, saves, load, course, motion) were skipped as "NOT RUN", and their drivers had fallen behind the headers. It now takes `orig/GFZJ01*.iso`, all
    51 groups run (4 more are known faults), and the motion lists showed one fault: `motasglist_create` sized arrays that hold pointers as 52 and 12
    bytes an element. Allocations of typed arrays use `sizeof` now. A run counts only if it prints no "NOT RUN".
  - **Literal byte offsets (`tools/consolidate/byteoffs.py`, 2026-12-25): 0 open.** `offset_views` counts spellings; this asks clang for every byte or
    `void` pointer plus a literal. It found the machine's corners and body points (`coli_b.c`, `effect_car.c`), the card's `CARDFileInfo`, serial and
    `CARDStat` (`memcard.c`) and the card file's banner, icon and data. They are members, or `offsetof` where retail forms the address in that order. The
    functions in its KNOWN list walk text, pixels, tables or file records.
  - **Tables stored as raw bytes (`tools/consolidate/padded_tables.py`, 2026-12-23): 12 -> 0.** A recovered struct with `u8 pad[N]` whose
    initializer holds the data keeps floats and words as big-endian bytes. `type_table.py` rewrites them from the built regional bytes.
  - **Pointers held in 32-bit integers (2026-12-23)**: `gcc -std=c11 -fsyntax-only` reports them as `int-to-pointer`/`pointer-to-int`.
    `AXAlloc.c`, `mix.c`, the sound command queue, the machine preload table (`game/sel_car.h`) and a dozen game sites are typed. Almost all
    that remain are SDK files a port replaces. `OSResizeAllocFileLine` in `os/heap.c` is typed too.
  - **Byte order (`tools/consolidate/byteorder.py`, 2026-12-23)**. Three cases, three rules:
    - *Byte streams* (MPEG, ADX, WAV, SFD, sound sequences, Shift-JIS) go through `BE16`/`BE32`/`LE_SWAPPED` of `include/byte_order.h`.
    - *In-memory puns and constant tables* get their real type; no byte-order macro.
    - *Typed asset structures loaded once* (models, course collision, motions, archives, bitmaps, sound banks) stay plain C: a
      port's asset loader swaps them when it loads the file. Do not add `BE32` there.

    Left: `narrow` 3, `wide` 193, `blob` 23 (word copies and colours), `union` 804, `bits` 8. Most unions are whole-word colour moves and fixed-type records, which are safe;
    `axrna_get_voice_address` (`ax_rna.c`) now builds the 32-bit address from `currentAddressHi`/`currentAddressLo` on non-MWCC hosts. The census cannot see a plain `u32 *` reading a file.
  - `addr_to_int`: **0**
  - `decl_census`: **0** (`0` type-spelling conflicts, `0` integer/pointer conflicts across 1,441 objects).
  - `offset_views`: **15** (2026-12-25; down from 2,719; 0 active clusters in `views_census.py --skip state/r5_deferred.md`, 1 deferred cluster `src/rel/movie_module/mpv_mcy.c:MPVMC16_OneRef1p` with 13 unaligned MC loads).
  - **64-bit host pointer loss (`python3 tools/consolidate/host64.py --census`, 2026-12-23): 0 errors, 97 integer-to-pointer casts,
    127 pointer-to-integer casts, 221 implicit 64-to-32-bit narrowings** (at the start: 1,765, 1,342 and 266; census now passes `-ffreestanding` for the GameCube `void main` signature; **only 28 pointer-cast warnings remain outside Dolphin SDK/runtime/TRK** — all hardware/ARAM addresses, OS/module relocation, CRI `s32` condition/callback APIs, or measured codegen/generated-header floors: `ax_rna.c:977`, `mmu.c:77`, `DebuggerDriver.c:190`, `car.c:2936`, `load.c:485,487`, `main_rel/_prolog.c:794-818`, `bg_lig.c:175`, `game_b.c:150`, `sasnd_core.c:2085,2088`, `mpv_dec.c:18-19`, `mwsfdset.c:388`, `sfd_ply.c:674,685`, `avfile.c:96,98`, `cftfx.c:239,269`, `THPDec.c:1048,1065`, `lg.c:558,775`, `ranking.c:1177`). This is the
    real size of the item: the `ptr_to_int` pattern (**41**) sees only a few spellings in REL code, and the host C11 check is
    syntax only. Variables, parameters, globals and results that provably receive an address are `uintptr_t`/`intptr_t`
    in every declaration, also where one file declared a pointer interface with integers. Struct fields become `void *`
    once reviewed in `state/host64_fields.txt`. The race state,
    memory-card request, task manager and AXFX effects now have one shared type each (`game/race_state.h`,
    `game/memcard_request.h`, `rel/main_rel/task_types.h`, `dolphin/axfx.h`) instead of private views and fixed-size
    copies. Screen effects,
    bitmap heaps, accessory entries, track queries, the curve cache and memory-card file entries followed, then the
    menus' off-screen views (`RenderView`, `game/render_view.h`), and the spot lights, sun flares and depth read-back
    requests (`game/spot_light.h`) with one work structure per course that embeds them (`game/main_rel/course_work.h`).
    The video transport `sfd_mpv.c` now uses `SfdHandle`, which embeds the real transport work structures
    (`SfdMpvFrameWork` in `sofdec/sfd_mpv.h`, `SfmpsWork`, `SfadxtWork`) instead of fixed-size arrays, and frame
    addresses go through the transports as `intptr_t`. The course file `stage/COLI_COURSE%02d.lz` is one set of types
    (`game/course_data.h`: `CourseFile`, `CourseSegment`, `CourseObject`, `CourseModelSet`, `CourseCell`) from the loader
    `stcoli.c` to the collision, car, physics, camera and background code; about 70 private views of its tables and the
    `u32` table addresses are gone. The memory card state machine (`memcard.c`) now has one task per slot (`CardTask`)
    and one work area (`CardWork`), which embed the SDK's `CARDFileInfo` and `CARDStat`; 116 private views of these and
    of the file-kind table are gone, and the file has no address casts left. `effect_car.c` uses the shared
    `EffectObject` and `CarBody` throughout, in place of 34 private views. `tools/consolidate/merge_views.py` does this
    conversion for any object that functions reach through a pointer. The collision code (`coli.c`,
    `coli_b.c`), `game.c`, `phys.c`, `accessory_b.c`, `ghost.c` and the cameras use the same `CarBody`, `CarProgress`
    and `TrackQuery`. `game.c` still has its own `GameCar` (= `Car`; its 8-byte alignment is unexplained). Left: 13 fields (68 before), all numbers, flags, stream lengths
    or CPU contexts, not addresses of the game's objects. 2026-12-23: the task scheduler is declared once
    (`rel/main_rel/task_manager.h`) and every task manager, light buffer, frame buffer, interview script and car texture
    is held in a pointer. Most casts left are in the SDK (`OSLink.c`, `OS.c`, `heap.c`, `GXFifo.c`, `AXVPB.c`), which a
    port replaces; the rest in game code are file relocation (`game_b.c`, `_prolog.c`), the debug heap bar (`bg_lig.c`)
    and ARAM addresses.
    Also 16 address-taken or callback interfaces, and locals loaded from such fields (`host64.py --list`).
  - **Calls that lose arguments (`python3 tools/consolidate/callargs.py`): 0** in all three regions (157 when first
    measured, 2026-12-22). A wrapper written `void f(void) { g(); }` matches because f's register arguments are still
    there for g; on any other platform they are gone. No other metric sees it: the code matches, and an old-style
    declaration compiles. Run the checker after every batch and keep it at 0. `--void` lists the mirror case, a result used
    from a function defined `void`; the ones that carried a value are fixed (the `ADXSJD_Get*` queries, `archive_load`,
    `camera_get_current_view_flags` and others), what is left are unused or stripped results and assembly bodies. `--extra` lists
    arguments the callee ignores. One call keeps retail's missing argument under `__MWERKS__` and passes the intended
    value on a host: `LOAD_SLOT` in `toolkit_b.c`.
  - **Host stand-ins that do nothing: 102** (166 on 2026-12-21). The game's own assembly now has working C for a host: the
    matrix library, string compares, CPU skinning, display-list writers, THP colour conversion, chorus and the reverbs.
    It was compared with an interpreter running the assembly text (`reverb_hi_4ch.c`, PAL only, was not; it has the same body as
    `reverb_hi.c`). The 102 left are the console layer a port replaces (OS, PPCArch, caches, TRK, CodeWarrior runtime), quantization
    register setup, a delay loop, and the page-table search in `av/mmu.c`.
  - `unk_views`: **0**, `ptr_to_int`: **0** (2026-12-23).
- **R7 (Names, 2026-12-24/25)**: `fn_named: 0`. Coded values, flags, table indices and argument values have names (images, fonts, sprites, sounds,
  collision, race, menu and object states), and functions with one-letter locals were renamed. What stays a number was read and is ordinary:
  timers, positions, sizes, random-number constants, hardware register fields, C-library type masks and the mode numbers of the story script.
  Models are named by what the retail archives store (`game/scene_models.h`; `tools/consolidate/model_names.py` prints the names and
  confirms the USA-to-Japan order of efcmdl.gma). That corrected four wrong names: the license card scene's "ring", "logo" and
  "band" are `MEM_CARD`, `KYOUTAI` (the arcade cabinet) and `MARU` (a circle).
  One-letter names stay in vector, curve and colour arithmetic and where a macro of the same function expects them.
- **R6 (Natural C, no devices)**: `devices: 4`, all documented and confined to the matching build (ASM_POLICY 3b, 2026-12-25; 24 on the morning of 2026-12-24), `lost_code: 45`, `cri_behaviour: 0`, `pragma_setters: 6` (2026-12-23; `hw_literals: 1` is a false positive in `camera_b.c:581`, retail s16 angle pair `0xE0000000`).
  2026-12-24: the 11 ADX markers of the suspected CRI compiler difference (four functions) count as devices, and
  `sound.c` `sound_stream_fade` (`volatile` local) is newly marked; about 5,200 other forms (unions, arrays, struct
  copies, views, inlined helpers, structs by value) never keep retail's store and reload of the same slot. The audit for unread code
  (`tools/consolidate/inert_census.py`, all 508 files in about a minute) was finished on 2026-12-25: 125 unread locals and dead stores. 20 leftovers
  in game code were deleted; 14 in SDK, C library and sound driver files change nothing and stay. Of the 91 that matter, assembly uses many, the
  other DOL ones are frame slots or instructions that retail runs, and those in game code have their initializers in retail's data (unread
  colours, points and menu tables). The exception is the inferred `largest_scale` in `coli.c`, marked there. Removed the same day: `coli_b.c`
  `car_phys_reset` (`zero = zero`; the original sets the corner force with the engine's `vec_set_xyz`) and three unmarked
  spellings in `bg_common.c`, `accessory.c` and `effect_car.c`. Newly marked: `gxutil.c`, built with `-opt nolifetimes`
  for `gxutil_set_fog_color` alone (52,000 forms without the flag, none matches). The cause is known (IRO_SplitLifetimes and
  expression propagation, from the recovered source): each packing step must end in a declared local, of its own or never split, that is
  still used twice when the second optimizer pass starts. The best form (separate locals, stores between the steps) has both copies and is one instruction short.
  An assembly statement that reads the register word also keeps it whole and matches in all regions without the flag, but nothing in retail
  shows such a statement, and a dead register move would be the worst kind of device.
  Also newly marked: `profile_b.c` (a call without its argument, 68 words with it). A sweep of every unread local whose
  removal changes an object found the SDK pads of `dvd.c`, `arc.c`, `CARDBlock.c`, `CARDDir.c`, `SISteering.c`, `db.c` and
  `phys.c`: all came from an inlined helper, a function-level local or a private copy of a type, and are gone. When
  retail's frame is 8 bytes too large, look for an inlined helper with a result local first. The unread locals left
  (`dsp_task.c`, `OSThread.c`, `OSMemory.c`, `exi2.c`, `DVDCancelAsync`) are frame slots that MWCC 1.2.5 reserves only for a
  declared local, so the originals had one there. The debug SDK named the others (2026-12-24, doldecomp/dolsdk2001 and 2004):
  `OSAudioSystem.c` checks the DSP's message and sets `err_flag` (its marked dead compare is gone too), `OSReset.c` keeps
  `rc` and `enabled`, and `ai.c` has a profile time.
  The older ones, each with a measured floor or a known cause (2026-12-23). The ADX decoders (6, one per
  function) are plain C since the ADX and AHX libraries are built with the inferred compiler model GC/1.3.2cri (docs/CRI_COMPILER.md). `mpvabdec.c` is solved: the MPV
  library is built with the top-down inliner (2026-12-24, docs/CRI_COMPILER.md).
  `enemy_ctrl_d.c`: plain C with the default flags since 2026-12-24, except one inferred line, an unread squared distance (29 words
  without it). An assembly kernel whose result is dropped survives the optimizer and is removed only after scheduling, so it moves registers
  and leaves no code; 312 of 360 spellings match. Look for a dropped kernel result before trying statement orders. `_prolog_c.c`: no slot type, tick helper or
  address passed to an inline function spills the parameter (880 forms), and no optimization level or pragma does.
  `rep_memcard.c`: 24 words over 150,000 helper, loop and pointer-or-object forms. `spline.c`: 2 words over 370,000 forms;
  only an f64 step in the last argument closes it.
  Open item, one inferred compiler: GC/1.3.2cri is a model of the compiler CRI used, worked out from this game's own code. One function
  that only Sonic Heroes keeps supports it; two instructions there are unexplained (docs/CRI_COMPILER.md). Replace it if the real one is found.
  Assembly audit (2026-12-24): the 195 ledger rows with status `asm` are the only functions not written in C, and every source file holding
  them now states its evidence. The five without a special instruction (three in `avdisp.c`, two in `mathutil_vec.c`) were checked by hand.
- **R7 (Naming & interfaces)**: `fn_named: 0 / 7,384`: every function, global, member, argument and local has a readable name (2026-12-23).

### History & blocker notes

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

## Tools for this work

- `tools/consolidate/rel_define.py MODULE TU SECTION LO HI [--apply | --apply-only]`: defines a REL
  TU's data from its import units and retires them; `--apply-only` keeps hand-written definitions.
  Its docstring records the `.bss` layout rules.
- `tools/consolidate/README.md`: every other consolidation tool.
- `uv run tools/fzgx.py asm SYMBOL`: retail disassembly from the active split.
- `uv run tools/donors_fetch.py SDK`: a donor decomp at the revision our imports cite
  (`state/sdkimports/donors.json`).
