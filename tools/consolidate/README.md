# TU consolidation tools

Deterministic passes that merge adjacent matched units into larger compile units and retire
`noprologue` blocks. Each candidate is accepted only when the compiled object is unchanged
(per-function `.text` bytes and relocations, or the whole unit's section bytes, relocations and
defined symbols); the full gate (`gate.sh`: three region builds + `fzgx lint`) still decides.
Run from the repository root; dry-run first.

| script | what it does |
|---|---|
| `consolidate_all.sh` | runs every merger below with `--apply` until the unit count stops falling |
| `apply_unpooled_all_v3.py [--dry-run]` | merges adjacent unpooled `.text`-only runs (REL, dol/, movie_module/) |
| `apply_reloc_derived_multi_primer.py [--dry-run]` | pooled REL merges; pool maps re-derived from relocations |
| `apply_reloc_derived_dol_mm.py [--dry-run]` | the same for dol/ and movie_module/ |
| `apply_multisection_rels.py`, `apply_multisection_dol_mm.py` | merges whose `.data/.rodata/.bss` must also be contiguous |
| `extern_prune.py [--apply] [FILE...]` | remove file-scope `extern` lines that repeat an earlier line or an included header, or stand above a definition that precedes the first use; objects must stay the same in all three regions |
| `decl_prune.py --blocks [--apply] TU...` | After configuring GFZE01 and running `ninja build.ninja`, drop unused declarations inside blocks. Keep functions and references from other blocks in the same unit. Check each affected object's sections, relocations, definitions and pool bindings across matching regions before writing the file. |
| `nopro_retire.py [--fix] [--prune] [--apply] [TU...]` | drops `noprologue` when the prologue-deduped block leaves the unit's object identical; `--fix` reconciles duplicate/retyped declarations (`declfix.py`, cast views disabled). With `--prune`, discard shared declarations unused by blocks that include the prologue. Apply checks every affected object in its matching regions and updates literal names by section and offset. |
| `byteorder.py [--list] [--all] [FILE...]` (`uv run --no-project --with libclang python`) | places whose result depends on the GameCube's byte order: wide reads of byte data, narrow reads of wider variables, raw-byte tables read as other types, unions, bit fields |
| `padded_tables.py [--all]` | objects defined with data inside `u8 pad_X[N]`: numbers stored as big-endian bytes, which a little-endian host reads wrong (12 found and typed on 2026-12-23, 0 left) |
| `type_table.py FILE SYMBOL "TYPE[N]" LAYOUT` | rewrites such an object with a typed initializer, from bytes that must agree in the three gated regional builds |
| `hostlink.py [--types] [--undefined]` | compiles every file for the host, links each module, and counts symbols that files declare with different types and symbols a port must supply |
| `hostrun.py [AREA...]` | runs, on the host and with sanitizers, the code that needs no graphics, sound or console hardware, and compares it with references |
| `hostgx.py` | records what the GX library and the drawing code write to the graphics FIFO on the host, decodes it strictly, and compares registers and vertices with the inputs |
| `model_names.py [REGEX]` | prints the names a model archive of your own discs stores, by index and region: the evidence for `include/game/scene_models.h` |
| `hostmodel.py [REGEX]` | loads every model and texture file of your own discs with the game's loader on a 64-bit little-endian host, with sanitizers, and compares the result with a separate reading of the file; `hostmodel_convert.py` is the converter, a reference for a port |
| `proto_pairs.py [FILE...]` | lists prototypes written once for MWCC and once for other compilers; `hostlink.py` sees only the second form |
| `vec_types.py` | replaces private x/y/z structs with the shared `Vec3` where the object stays the same |
| `find_owned.py` | lists private padded structs whose offsets agree with a type owned by a header; some pairs are coincidences, so check the meaning before merging |
| `old_protos.py [--apply] [FILE...]` | gives `extern T f();` the parameters of the definition; what it leaves is a call that contradicts the definition |
| `sizes64.py` | lists literal sizes in allocations, clears and copies of objects that contain pointers, so they are wrong where a pointer has 8 bytes |
| `bounds.py [--all]` | compiles every file for the three regions with the host's gcc and lists constant accesses past the end of an object, which the retail layout hides from the byte match; also fails when a file does not compile for a region |
| `byteoffs.py [FILE...]` | lists literal offsets added to a byte or `void` pointer in game code (clang), which read another field once a pointer has 8 bytes; KNOWN names the functions that walk fixed layouts |
| `shiftable.py [--list] [--self-test]` | after a build: links the DOL and all RELs again with padding in front of every object, into `build/<VERSION>/shift/`, and lists words, register offsets, buffer alignments and REL table entries that depend on the old layout (about 5 s; `--self-test` hides addresses in copies of objects and must find them). Growing a struct needs a compile and is not covered |
| `host64.py [--census] [--list] [--why] [--apply]` | finds 32-bit integers that hold addresses, over the whole program, and widens every declaration of each to `uintptr_t` (the same type as `u32` under CodeWarrior); `--census` counts what a 64-bit host still truncates |
| `devprobe.py` | removes each pragma device's pragma and reports whether the unit's object is unchanged |
| `devprobe_tokens.py` | the same for `volatile` and one-member-carrier devices |
| `unitcmp.py [--version V] FILE...` | every unit of FILE, git HEAD vs working tree, in all regions of its `matching_for` |
| `pragma_prune.py [--apply] FILE...` | removes optimizer pragmas that leave every unit (all regions) unchanged |
| `tuflag.py [--all]`, `apply_tuflag.py` | is a pragma kind really a TU-wide build flag? (all units of the TU, all regions) |
| `tuversion.py` | strips all optimizer pragmas of a TU and tries each compiler version x fp_contract |
| `pairdiag.py`, `merge_prep.py` | why adjacent clean units of a TU do not merge; reconcile their declarations |
| `steer_prune.py --kind K [--apply]` | removes steering that no longer changes any object: `volatile`, one-member `carrier`s, `register`, `castview` (`*(T *)&x`), `pcast` (`(T)(e)`), `icast` (`(T)x`), `ptrcast` (`(T *)e`), `plus0`, `derefaddr` (`*&x`), `parens` (`((x))`), `soloparen` (`(x)`), `unusedlocal` (declarations inside function bodies whose name is never used); per block, bisected on failure, all regions |
| `pragma_rank.py`, `pragma_diff.py`, `trysrc.py` | rank pragma setters by words changed; show the asm diff; try a hand rewrite (scoped to one function) against the unit object |
| `tu_data.py CAND UNIT SECTION LO` | a candidate's data section against retail, relocated words masked, before `tu_own_data.py` |
| `tu_define.py UNIT SECTION LO HI [--literals] [--apply]` | define a TU's extern data in the TU (or spell its literal pool) and hand the range to `tu_own_data.py` |
| `data_strings.py MODULE [--apply]` | merge contiguous REL `.data` import units and restore their string literals |
| `adopt_pool.py [--apply]` | one-unit TUs keep the private pool/strings/.bss that equal retail; import units and bindings go |
| `rel_define.py MODULE TU SECTION LO HI [--apply \| --apply-only]` | define a one-unit REL TU's extern data in the TU (tries `= 0` scalars, definitions after the code and before each existing definition for `.bss` order); refuses a run whose JP/PAL shift differs from the TU's neighbouring object (a hidden TU boundary); applying moves `split_next_for` hints and configures all three regions; `--apply-only` retires the import units into hand-written definitions after checking their offsets |
| `sync_symbols.py [--apply] [--rename-map OUT.json] UNIT:SECTION...` | symbol table extents and names follow the objects a TU defines; `--rename-map` collects dtk names the TU's objects replace, for `fzgx rename --map` + `rename_regions.py` |
| `data_split.py dol/data/U.c SYM... [--apply]` | splits a data-import unit at object boundaries (a unit is aligned to its most aligned object, so a trimmed unit can need splitting first) |
| `rename_regions.py MAP.json` | after `fzgx rename --map`: restores units.json order and versions and renames in the region symbol files and TU maps |
| `tu_cut.py SRC OUT FN...` | cuts a source down to some function definitions (declarations and static inlines kept), to split a unit that crosses TUs |
| `tu_reverse.py SRC OUT` | writes a file's definitions in reverse order (MSL's source order under `-inline deferred`), hoisting declarations and keeping each function's pragmas |
| `tu_order.py CAND UNIT` | the function order a candidate emits, against retail's (tu_regions.py compares by name only) |
| `s2cw.py dol/NAME.s ...` | drafts CodeWarrior `asm` functions (`nofralloc`, real names and scope from symbols.txt, in-function `.sym` labels as `entry`, mfspr/mtspr numbers decoded from the instruction word, small-data operands as `la rD, sym(r13)` / `sym`) from standalone `.s` units, for mixed C/asm TUs; give real prototypes, declare small-data objects with their size (an unsized extern gets an ADDR16 relocation, not SDA21), compare with `tu_regions.py`, register the spans in `config/original_assembly.json` |
| `pool_merge.py CAND UNIT --from A,B` | the `pool` map for a candidate that merges pool-mapped units: literals matched by section and bytes; a value two old units map to different retail symbols means two TUs |
| `pragma_reset.py [--apply] [FILE...]` | every block resets the optimizer pragmas it sets; a later block of the same unit that inherited a leaked setting states it; orphan resets go (unitcmp checks every changed unit); lint rule P1 keeps it so |
| `pool_literals.py FILE [--tu TU] [--range LO-HI] [--apply]` | before a collapse: reads of the TU's own `.rodata` floats (`lbl_N_rodata_X`, `X[k]`) become their retail literals; prints what it left (address-of, stores, pointer views). Literal vs named `const` object is decided only by the whole-TU compile (`tu_fndiff.py`, `rodata_cmp.py`) |
| `tu_draft.py TU OUT.c` | reconciles every block against everything before it (`declfix`, no cast views): a whole-TU draft |
| `tu_dedup.py FILE` | drops top-level declarations repeated from the prologue, its headers or earlier blocks (`HOIST=a.h,b.h` adds includes first) |
| `tu_compile.py TU OUTDIR` | compiles the TU's blocks as one file (`SRC=DRAFT.c` for a draft); lists the distinct errors |
| `tu_where.py DRAFT.c TU LINE...` | maps `OUTDIR/m.c` line numbers back to blocks |
| `tu_fndiff.py TU DRAFT OUTDIR [FN...] [--relocs]` | compiles a draft whole and diffs each function against the current unit objects (relocation names ignored); rebuild first so the objects are current |
| `rodata_cmp.py OBJ RETAIL_OBJ` | word diff of `.rodata` (pool layout) against the retail split object |
| `pool_use.py BASE_HEX OBJ...` | which functions read each pool offset; an offset nobody reads is a literal of code the retail link stripped (place it with a `strip_allow.txt` stub) |
| `gate.sh` | GFZP01/GFZJ01/GFZE01 builds + lint |

Helpers: `apply_pooled_all.py` (ELF/relocation parsing), `apply_smart_dol_mm.py` (C file merge
with struct-tag renaming), `apply_dol_and_mm.py`, `apply_nopro_smart.py` (prologue-aware block
cleaning), `objsig.py` (order-independent object signature).

`devprobe.ninja_units()` parses build.ninja for the configured version; every check that matters
compiles each unit for all regions in its `matching_for` (flags differ only in `-DVERSION_*`).
Run from a GFZE01-configured tree, and still run `gate.sh`.

Measured limits (2026-11-20): with merges at a fixed point, the remaining `noprologue` blocks
disagree with their prologue on real types. Cast views (`(*(T *)&sym)`) would retire ~50 more
but were rejected as less natural than the self-contained block. All 36 pragma-device sites
change the object when the pragma is removed.
- Whole-TU `-fp_contract off` explains every fp_contract pragma of 13 TUs (applied); other
  `-opt no*` flags reproduce a few files but are not plausible build settings (not applied).
- No compiler version (1.2.5n..2.7, fp_contract on/off) reproduces stcoli/accessory/pilotpoint
  with their optimizer pragmas stripped (3 of 68 pragma-affected units): the ~850 remaining
  setters steer individual functions and need source-shape work.
- name_entry's volatile target-pointer devices: `volatile` is redundant but a no-op pointer cast
  (`*(T **)ref`) is still required, so the device stays; `x--` replaces a volatile reload of x.
- steer_prune results (2026-11-20): carriers 24, volatile 128 (hardware/buffer/primer
  volatiles excluded by pattern), register 67, castview 993, pcast 4600, icast 3126, ptrcast 4209,
  plus0 280, derefaddr 394, parens 653, soloparen 1267 in the RELs; in lifted dol/fn_* files without
  SDK-imported symbols: pcast 602, icast 363, ptrcast 647, plus0 245, derefaddr 57, parens 102,
  soloparen 395, carrier 4 (volatile/register are not pruned in the DOL).
  Remaining instances change code. A member access is not always equivalent to the lifter's
  byte view: in car_test fn_1_7D6B8 only 7 of 16 offsets convert with an identical object.

For a block-based TU with a separate regional copy, run
`python3 tools/consolidate/relmerge.py rel/MODULE/TU.c --share-regional`.
This compares the regional fragments against the primary source under each
applicable regional compiler profile. It restores the USA configuration.
Repeat with `--apply` to redirect the fragments and delete the redundant
copy. Keep the regional object boundaries and run the full gate afterward.

## Conflicting prototypes (R6)

A caller's `extern` that disagrees with the definition (pointer against integer, float against integer, argument
count) links on the GameCube and breaks on a 64-bit host.

- `proto_census.py [all|ret-ptr|arg-ptr|arg-class|ret-class|argc|SYMBOL]`: counts and lists them.
- `proto_fix.py [FILE...]`: gives each caller the definition's prototype, dropping the casts that only served the wrong
  one, and keeps the change when the unit's code is identical. What it cannot fix goes to `build/protofix_bad.json`.
  Run a build and the host compile afterwards.
  It also casts arguments whose class changes, but never a pointer to `u32`: that conflict stays listed, because the definition is wrong.

## Trying source forms

- `lab.py`: compiles candidate texts of one file and compares objects in three regions; see its docstring. Used for
  every hand search of the device audit.
- `casts.py FILE...`: strips redundant pointer casts around names and string literals.
- `ptr_casts.py FILE...`: removes every pointer cast that neither MWCC nor a C11 host compiler needs, by bisection.
- `void_params.py FILE...`: a `void *` parameter always cast to one struct type gets that type, prototypes included.
- `view_offsets.py FILE:TYPE...`: every field several private structs give one record, by offset, before writing its shared type.
- `callbacks.py`: gives functions cast to a callback type that type's parameters, and drops the cast.
- `gotos.py`, `for_loops.py`: gotos and counted while loops as structured statements.
- `fold_temps.py`, `ptr_locals.py`: folds one-use temporaries; pointer types for integer locals that hold an address.
- `reindent.py`: whitespace-only indentation of functions written against the left margin.
- When retail's frame is 8 bytes larger than the C gives, look for an inlined helper with its own local, or a local
  that is never read, before keeping a steering construct. This replaced the one-member struct wrappers in the DOL.
