# Backlog: what stays, and why

The current list of open work and the blocker of each item. History and evidence live in
[TU_COLLAPSE.md](history/TU_COLLAPSE.md); this file only names what is left. Counts come from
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

## R1–R7: state and rules

**Current verified baseline (`uv run tools/scope_metrics.py`, 2026-12-25):**
- **R1 (TU fidelity)**: DONE (`rel_tu_files_multi_unit: 0`, `rel_tu_files_one_unit: 212/212`, `dol_tus_one_unit: 277/277`, `noprologue: 0`).
  2026-12-25: `archive.c`, `enemy_ctrl_d.c` and `sel_static.c`, the last units compiled from a generated copy, compile from the source itself. The
  `fzgx:begin`/`end` markers, the text of pasted headers and about 230 includes between functions are gone from all files (includes stand at the top).
- **R2 (Data ownership)**: DONE (8 hand-owned typed data-only TUs, `scaffolding_names: 0`).
- **R3 (Build independence)**: DONE (`pool_remapped_units: 0`, `primer: 0`).
- **R4 (Platform boundary)**: `hw_literals: 0`, `intrinsics: 0`; **508/508 `src/**/*.c` files compile cleanly under host 64-bit GCC `-std=c11 -fsyntax-only`** (portable `#ifdef __MWERKS__` fallbacks in `ppc_intrinsics.h`, `runtime/va_list.h`, `types.h` `AT_ADDRESS`/`FZGX_SECTION`/`FZGX_WEAK`, Sofdec/math/OS/TRK units).
- **R5 (Portable game C)**:
  - **Host link, repeatable (`tools/consolidate/hostlink.py`, 2026-12-25)**: all **508** C files, SDK included, compile and every module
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
    arguments the callee ignores. Two calls keep retail's missing argument under `__MWERKS__` and pass it on a host: `LOAD_SLOT` in
    `toolkit_b.c` and `CustomMemcardMain` in `emb_paste_editor.c` (found on 2026-12-25; the checker is part of the publishing gate now).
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
- **R6 (Natural C, no devices)**: `devices: 2`, documented and confined to the matching build (ASM_POLICY 3b, 2026-12-25; 24 on the morning of 2026-12-24), `lost_code: 45`, `cri_behaviour: 0`, `pragma_setters: 6` (2026-12-23; `hw_literals: 1` is a false positive in `camera_b.c:581`, retail s16 angle pair `0xE0000000`).
  2026-12-24: the 11 ADX markers of the suspected CRI compiler difference (four functions) count as devices, and
  `sound.c` `sound_stream_fade` (`volatile` local) is newly marked; about 5,200 other forms (unions, arrays, struct
  copies, views, inlined helpers, structs by value) never keep retail's store and reload of the same slot. The audit for unread code
  (`tools/consolidate/inert_census.py`, all 508 files in about a minute) was finished on 2026-12-25: 125 unread locals and dead stores. 20 leftovers
  in game code were deleted; 14 in SDK, C library and sound driver files change nothing and stay. Of the 91 that matter, assembly uses many, the
  other DOL ones are frame slots or instructions that retail runs, and those in game code have their initializers in retail's data (unread
  colours, points and menu tables). The exception is the inferred `largest_scale` in `coli.c`, marked there. Removed the same day: `coli_b.c`
  `car_phys_reset` (`zero = zero`; the original sets the corner force with the engine's `vec_set_xyz`) and three unmarked
  spellings in `bg_common.c`, `accessory.c` and `effect_car.c`. Solved 2026-12-25: `gxutil.c`, until then built with
  `-opt nolifetimes` for `gxutil_set_fog_color` alone (its register writes are an inline assembly helper, `include/dol/gx_pipe.h`). The cause is known (IRO_SplitLifetimes and
  expression propagation, from the recovered source): each packing step must end in a declared local, of its own or never split, that is
  still used twice when the second optimizer pass starts. The best form (separate locals, stores between the steps) has both copies and is one instruction short.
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
  `cftfx.c` `CFTFX_Ycc420plnToZ32`: three registers rotated (9 words) over about 160,000 forms; counted since 2026-12-25 (ASM_POLICY 3b).
  Known unknown, one inferred compiler: GC/1.3.2cri is a model of the compiler CRI used, worked out from this game's own code. One function
  that only Sonic Heroes keeps supports it; two instructions there are unexplained (docs/CRI_COMPILER.md). Replace it if the real one is found.
  Assembly audit (2026-12-24): the 195 ledger rows with status `asm` are the only functions not written in C, and every source file holding
  them now states its evidence. The five without a special instruction (three in `avdisp.c`, two in `mathutil_vec.c`) were checked by hand.
- **R7 (Naming & interfaces)**: `fn_named: 0 / 7,384`: every function, global, member, argument and local has a readable name (2026-12-23).

### What stays, and why (2026-12-25)

No item below is open work: each is a measured limit of the evidence. How the closed items were done is in [BACKLOG_HISTORY.md](history/BACKLOG_HISTORY.md).

| What | Count | Why it stays |
|---|---|---|
| Compiler-diff devices | 2 | the scripted driving line in `enemy_ctrl_d.c`: which two points it measured cannot be known; the step values in `cftfx.c`: no form gives their register order; ASM_POLICY 3b |
| Build settings of single files | 13 | each measured: CRI_COMPILER.md for the CRI files, the rest in TU_COLLAPSE.md; `units.json` lists them |
| Inferred `volatile` variables | 2 | timer index and sound step: probably original, not proved; ASM_POLICY 3b, owner's decision of 2026-12-25 |
| Stand-ins for stripped functions | 45 | the retail link removed the functions; docs/LOST_CODE.md |
| Inferred CRI compiler | 1 | GC/1.3.2cri is a model, not CRI's own build; docs/CRI_COMPILER.md |
| Prototypes private to one file | about 700 | the caller was compiled with another type than the header's: with the header's its object changes (`use_headers.py` prints each reason) |
| Host symbols a port supplies | 57 | the console layer; PLATFORM_BOUNDARY.md |
| Known faults of the original | 4 host groups, 15 array accesses, 1 model | kept for MWCC, corrected or listed for a host; KNOWN in `hostrun.py`, `bounds.py`, `hostmodel.py` |
| Course file pointers named by offset | `relocated_ptr_*` | the loader relocates them and nothing reads them, so no use names them |

## Tools for this work

- `tools/consolidate/rel_define.py MODULE TU SECTION LO HI [--apply | --apply-only]`: defines a REL
  TU's data from its import units and retires them; `--apply-only` keeps hand-written definitions.
  Its docstring records the `.bss` layout rules.
- `tools/consolidate/README.md`: every other consolidation tool.
- `uv run tools/fzgx.py asm SYMBOL`: retail disassembly from the active split.
- `uv run tools/donors_fetch.py SDK`: a donor decomp at the revision our imports cite
  (`state/sdkimports/donors.json`).

## Names and repeated code (reviewed over every function, 2026-12-25)

- Every parameter and local of all 9,005 functions was listed with its type and its number of uses. In game code, 571 of the names
  that said nothing (`obj`, `entry`, `p`, `data`) were replaced by the name of their type where that name was free. Short
  names stay for loop counters, coordinates, small arithmetic, and pairs of one type (`a` and `b`).
- Every run of six or more equal lines within a game file was tried as an inline function. 174 inline functions replaced their
  copies with identical objects in three regions. The other runs stay repeated: the object differs, the text needs a
  `return`, `case` or more than eight arguments, or it does not compile as a function. Retail's compiler placed those copies
  separately, so they stand for repeated source or for macros that left no trace.
- Copies in different modules stay apart: each module is a separate executable with its own copy (`name_entry.c` in option,
  sel and title).
