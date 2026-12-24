# GFZE01 source-debt census

Run `python tools/fzgx.py devicecensus` for the live summary, or add `--json` for every source location, owner and input fingerprint. The command is read-only: it does not compile, change claims, or update the ledger.

## Measured checkpoint

The latest source fingerprint and complete compressed inventory (schema 4) are retained in `state/repairs/device-census-pad-bit-20261117.json.gz`; `state/repairs/collapsed-device-inverse-pad-20261117.json`, `state/repairs/collapsed-device-inverse-20261117.json`, `state/repairs/bitmap-resource-layout-20261116.json`, `state/repairs/typed-index-recovery-20261116.json`, `state/repairs/bgwin-string-layout-20261116.json` and `state/repairs/automated-device-cleanup-20261116.json` record accepted source hashes, compiler context, replay archives and validation. Earlier inventories and their evidence manifests remain intact. Each inventory records its base commit and explicitly notes modified source/configuration; the source-tree digest identifies the measured contents independently of that base.

| Category | Spots | Files | Owner functions |
| --- | ---: | ---: | ---: |
| Explicit device-warning comments | 73 | 22 | 41 |
| ADX dead-write macro uses | 7 | 1 | 1 |
| Synthetic `.fzgxpool` primer function definitions | 9,854 | 138 | 901 |
| Tagged `__reg_value_` register-staging assignments | 44 | 8 | 10 |
| Optimization-setting directives (excluding reset/push/pop) | 906 | 269 | 676 |
| Anonymous one-field `value` carrier shapes (any element type) | 379 | 118 | 230 |
| Other `fzgx_` function definitions requiring review | 4 | 4 | 4 |
| `volatile` tokens | 14,364 | 381 | 1,159 |

Owner-PR merges #390-#403 (fdd881212: whole-TU collapses of pilotpoint, winning, replay, story, car_test, bg_cas, bg_aur, avline, driver and prog ranges, plus the PAD_BIT accessor in sel, prog and car_colchg) raised marked warnings 46 -> 75 by marking devices the collapses carried from main, and removed 704 primer definitions and 905 volatile tokens; the pass below then took the base to this checkpoint. Earlier owner-PR merges #380-#389 (whole-TU collapses of car_colchg, emb_memcard, bg_for, light, bg_tow, mdlload, shadowmap, prog and option ranges) moved the base before this checkpoint: they added nine marked warnings in car_colchg, mdlload, prog and shadowmap (38 -> 47) and removed 72 primer definitions. Schema 4 widens the carrier row from primitive element spellings to any element type, including typedef'd scalars and the struct-wrapped pointer shape: the same tree counts 264 under schema 3 and 384 under schema 4, so the row's growth is coverage, not regression.

The explicit-warning and ADX-use owner-function union is **41**, not 42. One shared-header warning has no single function owner. Warnings are spots, not distinct devices: several comments can describe the same device and one comment can describe several. The directive, carrier-shape and volatile rows are **review queues, not confirmed device totals**. Hardware volatility, SDK implementation requirements and legitimate aggregate types must not be counted as defects without review.

Including the confirmed synthetic layout-primer and tagged-staging owners gives a distinct known-scaffolding owner-function union of **940**. Schema 3 added tagged-staging coverage: that expansion from the earlier marker/primer-only union of 967 to 972 was not a source regression. There are 72 primer definitions in shared/unassigned scope, beyond the 901 mapped primer owners. Primer counts are physical definitions, including repeated source copies; they are not 9,854 distinct original data objects or instructions executed by retail. Four synthetic-name helpers outside `.fzgxpool` stay review-only. An independent balanced-parenthesis scan and separate section/attribute classifier agree with every one of the 10,634 synthetic definitions, including function-pointer parameters.

The current configured retail-function denominator is 7,351: 7,159 C-form, 186 standalone-assembly, five reviewed original-assembly, and one mixed function. These categories describe source form, not natural-C completion. Original assembly is legitimate when evidenced; the 192 outside-pure-C forms are not automatically C-conversion debt. Raw ledger totals can also retain retired entries, so they are not the source-form denominator.

## Scope and limitations

The scanner visits physical `src` and `include` C/C++/assembly files once, excluding generated build copies. It recognizes warning markers only inside comments and review tokens only outside comments/strings. Function ownership comes from matching configured units and physical TU block boundaries; shared helpers, primers and headers can affect additional consumers that this inventory does not infer. Public symbols are module-qualified. Every finding carries its path and source line; the JSON includes source/configuration fingerprints and unresolved owners.

This is a reproducible marked-debt lower bound and a review queue, **not a certified count of all remaining compiler devices, type/data recovery work, or device-free functions**. An unmarked function is not certified natural.

## Cleanup evidence

The first census-guided pass froze the 32 smallest single-function carrier owners. All 32 installed controls matched; none of the 66 removal-only or combined carrier/pragma probes matched. They are retained in `state/repairs/small-carrier-removals-20261116.sources.json.gz`, not installed.

A subsequent computation-based probe removed the carrier in `movie_module:fn_12_38680`: a real inline resource-offset computation performs the lookup and mode adjustment, rather than using an aggregate to steer allocation. It preserves the null guard, base-call ordering and unsigned arithmetic, emits no extra helper, and matches the retail object and relocations. The rounded-quotient alternatives for `main:fn_80059C0C` still differ by four aligned words and remain unaccepted.

All 103 probe bodies were reconstructed and recompiled using the shared repair archive replay. Their source-SHA sets, match verdicts and aligned-word error counts agree with the original measurements. The accepted source also passes lint and all 16 linked retail hashes. Removing one carrier reduces that review row from 274 to 273; it does not reduce the warning count and is not credited as project-wide natural-source completion.

The next recovery shares four constructor-evidenced layouts (`MotaSignal`, `MotaEntry`, `MotaTrack`, `MotaList`) between `fn_1_41518` and `fn_1_41C18`. The name binder now uses an ordinary typed indexed loop with no offset carrier or manually maintained byte stride. Both functions still match retail objects and relocations. Real MWCC-emitted layout data verifies four sizes and seven relevant offsets; the list remains only the observed 0x50-byte prefix of its 0x60-byte allocation, without inventing the tail. All eight source probes replay with identical hashes, verdicts and aligned errors, and all 16 linked hashes plus lint pass. This removes one more carrier, leaving 272 in the review queue; unrelated constructor devices are not credited as removed.

## Automated inverse-device checkpoint

The next batch removes 54 tagged register-copy blocks, three scalar carriers and eight duplicate optimizer setters across 22 functions. It preserves the staging type's conversion at each assignment and uses a real unsigned counted byte index for `main_rel:fn_1_15BA78`. These are partial cleanups, **not 22 newly certified natural functions**. The three text-entry clones in option/sel/title share a successful transformation but are each independently compiled and relocation-checked. Four literal-pool maps are refreshed from real object evidence; no compiler flags or acceptance gates are relaxed.

Six `automated-cleanup-*.sources.json.gz` archives retain 783 compiled probe bodies, including unsuccessful alternatives and controls. Shared repair-engine replay reproduces the complete source-SHA/compiler/flags/verdict/aligned-error multisets. The installed 22 source hashes are checked separately; the whole build and independent retail checks both report `16 files OK`, and lint reports zero findings.

A compiler-context bug explained a false barrier: ordinary sel units inherited the first unit's `-inline on,noauto` override. Module defaults now come from an override-free unit and cache invalidation includes `units.json`. Comparing 11,604 configured profiles finds no remaining effective flag differences after excluding output/control, default-C selector and include-path switches. The retained `sel:fn_10_23990` regression has 172 aligned errors with the leaked override and zero with its actual configured profile. Archive records pin effective compiler arguments and reject profile drift. Two historical positive-cohort probes explicitly retain the legacy override in their replay recipes rather than silently changing their measurements.

Use the existing engine's read-only mode for bounded cohorts:

```sh
python tools/fzgx.py fixup --cleanup --module sel --limit 32 --rounds 4 --max-candidates 64 --budget 120 --output .fzgx/manual-device-review/cleanup-sel-next
```

It requires exact installed-source controls, proposes known inverse devices only, stops when a round has no improvements, and preserves every frozen probe in its report/archive. It does not apply sources, change claims, run flag/allocator searches or claim linked verification. `--cleanup --apply` and incompatible repair selectors are rejected. Without `--output`, each run gets a separate timestamped cleanup directory rather than overwriting an ordinary repair corpus or previous checkpoint.

The live 32-function trial admitted 30 controls and blocked two: their code words match but extra-helper/source-policy checks reject them. It produced no further accepted proposals; a historical-body smoke cohort produced one. The sel trial admitted five controls and produced no further proposals. Zero yield is a stopping signal, not permission to widen arbitrary search. Primer removal remains a measured negative frontier in the retained actual-profile archive and rejected-generator snapshot. Further gains need shared types, actual computations or native-TU/data recovery, not repeated removal-only sweeps.

## Shared string-resource layout

`fn_1_15B970` (endian conversion) and `fn_1_15BA78` (name lookup) now share three layouts in `include/rel/main_rel/bg_win.h`: a header with count, entry-table offset and result-table offset, an 8-byte name entry (length, name offset) and an 8-byte result row whose second word is the value offset. The conversion swaps header words 0x08..0x18 and both words of every row; the lookup reads exactly the named fields. The first eight header bytes and result word zero remain uninterpreted. Both loops index the typed rows directly instead of maintaining byte strides. Real MWCC-emitted layout data verifies the three layout sizes, nine field offsets and the 0x10-byte global slot that holds the table pointer.

The lookup still loads the global through an explicitly marked staging copy: the direct typed global assignment differs by 13 aligned words in both tested forms. Marking it raises the warning row from 37 to 38 spots; the tagged-staging row (44) and the known-scaffolding union (972) are unchanged, so this is layout recovery, **not** device removal or new natural-function credit. Twelve compiled bodies, including both failing direct-load probes and a whitespace-only installed-form control, replay from `bgwin-string-layout-20261116.sources.json.gz` with identical source hashes, compiler profiles, verdicts and aligned errors. The whole build and the independent retail check report `16 files OK`; lint reports zero findings.

A follow-up frontier on that 13-word staging barrier is retained in `state/repairs/bgwin-staging-frontier-20261116.json.gz` (22 compiled bodies with their header variants). Without staging, the lookup is instruction-identical to retail except that `table` and `index` swap r28/r29. A typed pointer member, a scalar pointer global, all six local declaration orders with while/for loops, and a staging copy that reads the typed member all leave the same 13 words. Only the address-taken staging copy matches. The scalar global fits the evidence (two 4-byte offset-0 references; the next object is 32-byte aligned), but it would conflict with the saved 16-byte declared-bss import and gains nothing in codegen, so it is not installed. Do not repeat these variants; a removal needs a different source structure.

## Typed indexing and the ranking archive layout

Retail often keeps a byte offset and an index as separate induction registers. That is MWCC's strength reduction of `&array[i]`, not evidence for a hand-maintained offset. A scan of the carrier queue found seven offset carriers stepped by an element size across five functions. Three outcomes, each from one fixed cohort:

- `main:fn_80077D40` now loops `for (i = 0; i < count; i++) item = &items[i];` with no carrier. All four typed-index spellings match. The LOD tests are also spelled naturally: `addis/cmplwi 0xffff` is MWCC's unsigned compare with `0xFFFFFFFF`, and the promoted `u16` compare with `-1` needs no cast.
- Six ranking.c functions (`fn_1_159440`, `fn_1_159478`, `fn_1_1594AC`, `fn_1_159588`, `fn_1_1596DC`, `fn_1_159804`) now share `RankingArchive` in `include/rel/main_rel/ranking_archive.h` (`lbl_1_data_4C810[4]`, 0x3C each). It replaces five private views and the generated 0xF0 aggregate. Data relocations give its archive path (`"/bmp/bmp_cardt.arc"`, ...) and `-1`-terminated id table; the ring fields come from the enqueue/evict/move-to-tail code. Removing the `fn_1_1596DC` carrier first differed by 8 words, all MWCC's bottom-test loop inversion. Keeping the original top-test `break` with `for (i = 0;; i++)` matches. `fn_1_159478` needs the same entry pointer as `fn_1_159440`: direct `array[index]` addressing differs by 4 words. Callers now use `fn_1_159804`'s true `s16 (s16, RankingArchive *)` prototype. Every one of the 79 ranking.c units whose text changed compiles against retail. `fn_1_1577D0` keeps its pre-existing extra-helper policy flag with an exact object match, identical to its committed control. The raw-word data definition is unchanged.
- `main_rel:fn_1_10A8D0` stays as it is: node, in-half and cross-half edge indexing alone and combined differ by 8-61 words. Do not repeat those variants.

The carrier queue falls from 269 to 267. Neither function is credited as fully natural, because unmarked code is not certified device-free.

## Bitmap resource table layout

`lbl_1_data_FCD4` is 188 records of 0x28 bytes. Retail data relocates words 1-7 of each record to archive-path strings, which `lbl_801A66B4` selects by language. The loader `fn_1_47AD4` records the heap index (an entry of the three-heap table `lbl_1_data_6CA0`), sets `loaded` and stores an image set: a count, 0x10-byte texture headers (flags, data offset, width, height) and 0x20-byte objects built with `GXInitTexObj`. `include/rel/main_rel/bitmap_resource.h` now holds `BitmapResource`, `BitmapImages` and `BitmapImageInfo`. They replace twelve private type definitions and the generated aggregate that was duplicated in bitmap.h, font.h and ranking.h.

Twenty consumers across bitmap.c, font.c and ranking.c now index typed records instead of byte strides. All 28 changed units compile against retail. `fn_1_527B4` misses by 5 words with `&table[index]` or an index temporary, but matches as `entry = lbl_1_data_FCD4; entry += index;`, the same pointer-advance shape `fn_1_4F734` already uses. The loader keeps its own argument view: its body is a dense lifted reconstruction outside this batch. This is shared-type recovery, not device removal. Census rows are unchanged, and no function is credited as fully natural.

## Collapsed-unit inverse pass

Every earlier inverse-device sweep compiled one function per unit. A collapsed translation unit compiles all of its functions together, so a device that was needed in isolation may be unnecessary there. One fixed cohort tested that hypothesis: the 75 census spots (marked warnings, optimizer directives, carriers) owned by functions in the 14 multi-function units, one removal at a time plus all removals per function, and fixed hand hypotheses for the nine newly marked devices. Each variant replaced one TU block inside the base checkout's hash-verified generated unit and was compiled with that unit's exact ninja command (compiler, flags and pool retargeting). A variant was accepted only if its whole-unit object was objdiff-identical to the verified object for every symbol and section, the owner had zero aligned word errors under the repair engine, and the combined build passed every linked and independent hash.

Accepted: **one marked device and one carrier removed**, plus four inert or duplicate optimizer setters.

- `car_colchg:colchg_chgcol_disp` loses its marked `opt_lifetimes off`. The body reused its loop counter as the car index; written like its siblings `colchg_selcar_disp` and `colchg_selmate_disp` (`s16 car_id = lbl_9_bss_8->car;`, `&cars[car_id]` at each call), it matches without the pragma.
- `sel:fn_10_A480` drops its `temp` carrier; the plain local is object-identical.
- No-op setters removed: a `peephole on` that is already the `-O4,p` default (`story:fn_7_44DC`), duplicate `opt_propagation off` (`story:fn_7_4648`) and `opt_common_subs off` (`sel:fn_10_5E94`) setters with one surplus reset each, and an `opt_common_subs` pair around `sel`'s `confirm()` helper that changes no caller.

The other eight new marked devices stay. Their measured residues are in `state/repairs/collapsed-device-inverse-20261117.json`; do not repeat these forms:

- `fn_9_AF0`: the comma-expression `chan` pointer. Pointer increments, `&rgb[0]`, other placements and stores through `chan` leave at least 4 words, the `mr r29,r30` induction copy.
- `colchg_selmate_disp`: the loop-counter carrier. A plain `s16` and five separate-count, `for`-loop and declaration forms leave 8 words.
- `fn_1_A6480`: the volatile pad view (superseded: PR #391 removed it with the `PAD_BIT` accessor, see below). Retail reloads every pad field: `down` three times, and `unk_A` twice with a rematerialized base. Sixteen access-path spellings and eight inline-helper forms leave at least 4 words. No other unit reads the object as volatile, so there is no evidence for a shared volatile declaration.
- `fn_1_D42A8` and `fn_1_D47F0`: function-wide `opt_common_subs off`. Retail evaluates the clamped squared distance twice; twelve helper and clamp spellings reach at best 82.7%. CSE off for the whole TU matches `fn_1_D42A8` but breaks five other mdlload functions, so it is not a TU compiler setting.
- `fn_1_56D4C`: the volatile view on `target->pos.x`. Without it MWCC schedules the x load last; six declaration orders, three copy orders and a setter helper leave at least 5 words.
- `fn_1_5745C`: the plain pragma removal leaves 5 words; its psvec comma device was not attempted.

The other cohort removals miss by 3 to 121 words; the per-function minimum is recorded. All 213 distinct compiled bodies replay from `collapsed-device-inverse-20261117.sources.json.gz` through `fzgx fixup --archive` with identical source hashes, compiler profiles, verdicts and word errors. The engine marks every whole-unit body `matched=false` because it counts the unit's other functions as extra helpers, so word errors are the verdict for these records. Engine and harness agree on all 87 cohort variants and all 48 controls. The whole build and the independent retail check report `16 files OK`; lint reports zero findings.

Census effect: marked warnings 47 -> 46, optimizer directives 932 -> 927, carriers 385 -> 384 under schema 4, and the known-scaffolding union 961 -> 960. These are partial cleanups. No function is credited as fully natural, and the yield (7 of 87 cohort variants, in 6 functions, 2 of them real debt) is the stopping signal for removal-only passes over collapsed units.

## Pad-bit accessor and second collapsed-unit pass

PRs #390-#392 showed why retail's pad tests resisted every plain spelling: each test is `lhz` + `rlwinm` of one bit, and the word is loaded again in each statement (65 single-condition and 40 else-if cases over 1,106 loads in 189 REL functions). A plain shift keeps the word in a register; a volatile view reloads it even inside one condition; a 1-bit bit-field loads a byte. Only the CodeWarrior `__rlwinm` intrinsic gives all three, so `PAD_BIT(word, n)` is now one shared header, `include/game/pad.h` (the six identical per-TU defines include it; no code changed).

One fixed pass applied it to every block holding a volatile view of the pad words `lbl_1_bss_9F8`/`lbl_1_bss_D58`, and repeated the single-removal pass of the previous section on the units collapsed by #390-#403 (54 spots, 6 units, 20 owners; single removals, per-token volatile removals in marked owners, all-at-once). Accepted, each object-identical under its unit's ninja command and then under all 16 hashes:

- `car_test:fn_1_7D6B8`: 19 volatile pad views become `PAD_BIT`; removing `volatile` alone gives 97.665%. Its marked warning now covers only the two pragmas and the `var_r0` carrier, which still miss by 3-12 words with `PAD_BIT` in place.
- `option:fn_4_0`: 12 volatile byte-offset views and the `u8 *p` cursor become a typed pad array, `lbl_1_bss_9F8[index].unk_10/unk_12`, tested with `PAD_BIT`.
- `phys:fn_1_E733C` (6 views), `memcard:fn_1_AB64C`, `sel_static_disp:fn_1_14CAC8`: views become `PAD_BIT`.
- `sel:fn_10_7A10`: its pad helper loses `volatile` and its six tests use `PAD_BIT` (the plain helper with shifts: 98.263%).
- `pilotpoint:fn_14_34FC` loses its marked volatile selection read: `lbl_14_bss_110.unk_8[lbl_14_bss_110.unk_4]`, the global spelling the rest of the statement already uses, matches (`sel->unk_4`: 98.852%).
- `pilotpoint:fn_14_DC90` loses its marked `opt_lifetimes`/`opt_propagation` push/pop: inert in the collapsed unit.
- `sel:fn_10_AB98` loses its `count` carrier.
- The orphan `src/rel/main_rel/car_test/fn_1_7D6B8.c`, referenced by no unit since #400, is removed; part of the unassigned-row drop below is that file, not compiled debt.

Not accepted: `PAD_BIT` in `camera:fn_1_B870` (313 -> 353 words) and `memcard:fn_1_ABB4C`, `fn_1_AD264`, `fn_1_B03CC`, `fn_1_B171C`, `fn_1_B40C0` (68.9-98.4%). In those functions retail does keep some pad words in registers, so the remaining views need a per-statement reading, not the accessor. The `GX` FIFO macro's `volatile` in `bg_cas:fn_1_FAB40` also compiles without it, but it is the SDK's hardware write-gather volatile and stays. Two harness matches only edited the word "volatile" inside a WARNING comment and were discarded. The other 26 cohort removals miss by 2-110 words (`state/repairs/collapsed-device-inverse-pad-20261117.json`, `retained_devices`). A second fixed round (`state/repairs/pad-bit-round2-20261117.json`, 26 replayed bodies) took the remaining blocks: `sel:fn_10_578C` (18 reads, `PAD_BIT` over its own address forms), `sel:fn_10_A90C` (4 views, typed `PAD_BIT`; its `opt_common_subs` pair then proved inert and is removed, the other two pragmas still miss by 10-20 words) and `sel:fn_10_18A50` (4 polls and the `v8`/`v9` captures; its `id` volatile read stays, 2 words) are accepted. `camera:fn_1_ABAC` (18 words) and `archive:fn_1_12B664` (15-16 words) are not: their pad words are held across tests in retail.

All 118 compiled bodies replay from `collapsed-device-inverse-pad-20261117.sources.json.gz` through `fzgx fixup --archive` with identical source hashes, compiler profiles, verdicts and word errors; the engine's zero-word rows are exactly the harness matches. Census effect: marked warnings 75 -> 73, optimizer directives 913 -> 907, carriers 382 -> 379, volatile tokens 14,446 -> 14,390 (14,364 and directives 906 after the second round), known-scaffolding union 941 -> 940. These are partial cleanups; no function is credited as fully natural.

## Carriers that stood for inlined code (2026-12-16)

The IR scalarizes a one-field carrier into a compiler temporary (`@N` in `tools/capture/irolog.py`'s dumps): the IR
decisions are the same as for a plain local, but the back end numbers and colours a temporary like the local of an
inlined function, above the function's own locals and induction pointers. So a carrier that only fixes register
order often marks code the original had in another function. Check same-TU functions for the same loop before
writing a helper. Removed 10 of 27 carriers:

- load.c `fn_1_466B0` is `fn_1_45D78(addr, 1, NULL, mode)`, auto-inlined (`-inline auto`); its odd `start + 1` was
  `start + size`. `fn_1_45D78` compares against `start + size` in the loop (a hoisted `limit` local does not inline
  the same way).
- replay.c `fn_1_F38C0`: `fn_1_86624` returns `s8` (callers sign-extend; its `lbz` body cannot show the sign). With
  that prototype the carriers, the `#define` aliases and the `(s8)` casts go; `ReplayInfoEncode`'s count is `s32`.
- phys.c `fn_1_E3324_count_story_triggers`: declaration order. `fn_1_E5164`: the flag-name loop counter must be
  claimed before the strength-reduced table pointer, which only an inlined function's counter is.
- ahx_player.c `fn_80053F38`: the second loop counter is plain when declared first; the sample count needs the
  decoder query through an inlined accessor (all three decoder queries now use one).

Measured and left: `mfCiSetSctLen` (4 words, also with a typed handle and six quotient spellings), THPDec_draw
`fn_8003C1A4` (retail's frame is 8 bytes larger than with plain locals under GC/1.2.5n, so an aggregate local is
missing, not an order), accessory_b `Check` (17), sasnd_core `fn_80065F34` (38).

Later the same day: bg_cas_c's `CasModelRef`/`CasObjectRef`/`CasContext` one-field parameter types were the first
fields of `CasManager` and `CasView`; sasnd_voice `fn_8005FBDC` decrements the voice priority in place. Carriers
27 -> 14. accessory_b `Check` in plain form (no `fzgx_loop_*` scaffolding, plain `s16 item`) stops at 9 words over
all 720 declaration orders, the residue being the `item`/`count`/`i` colouring, so the scaffolding stays.

## Duplicate inline copies (2026-12-16)

The same law shows up as duplicates: a static inline that repeats a function already defined in the same TU is often
that function auto-inlined. `fn_1_E7764` (phys.c) matches with plain calls to `fn_1_E5430`/`fn_1_E54A8` instead of
its private switch copies, and so do three more phys.c groups; mdlload, motasglist_b, spline_b and sel_static_disp_b
call their own functions instead of inline copies. Identical inline pairs were merged (sound.c's four wait loops,
screen_effect_b's clamp, bg_san's offset, sel_static_disp_b's mode test, rand/perp copies).

The game's random generator (`lbl_801A63C0 = lbl_801A63C0 * 0x676A4B6B + 0x33CB; (seed >> 16) & 0x7FFF`) was copied
into 26 helpers across 21 files; it is now `rand15()` in `include/game/rand.h`, and ten more files use it for
open-coded steps, float wrappers and macros. Left open-coded: sites that keep the seed's unsigned value (`u32 % n`
in live_camera `fn_1_107B8`/`fn_1_10AF0`, winning.c's retry loop, bit tests, stored raw seeds), where the signed
result would change the code. A file that uses `__LINE__` must keep its line count when the include is added
(screen_effect.c reuses a blank line).

## Volatile views and the CRI SJ files (2026-12-16)

A `*(volatile T *)&global` cast reproduces what declaring the object volatile does, so where every access is meant
volatile the declaration is the natural form: som.c's stream index and position (`lbl_1_bss_3B28`/`3B2C`) and
ghost.c's ARAM completion flag (`lbl_1_bss_7ECFC`, a `volatile s32`: retail compares it signed) now read plainly.
Try the declaration before keeping a view; test the plain object too, since an `addi; lwz 0(r)` access shape alone
does not prove volatility (the SJ init counters match as plain `s32`). sj_rbf.c and sj_mem.c (CRI SJ 6.14) were
rewritten from lifter output after the CC0 MK Deception 6.25 sources, minus the handle checks 6.14 lacks: one typed
object each, `void` SJCRS_Lock/Unlock with the volatile nesting level from CRI's sj_crs.c, and Create calling Reset
(auto-inlined, hence its nested lock). Shapes retail needs: `return !(size - n)` with a ternary clamp, empty
`if (channel == 0) {} else if (channel == 1) {}` arms (they compile to one `cmplwi 1`), and PutChunk's block-scoped
mirror address arithmetic. cftfx.c fn_12_3DBE0's carriers are the byte steps of a `u32 *` luma pointer; that form is
9 words (a rotation of r26..r28) and the carriers stay, measured in the source comment.

## Why the ADX escape devices work (2026-12-17, read from the CC0 MWCC source)

**Retired 2026-12-24.** The rule described here is now in the compiler model GC/1.3.2cri (docs/CRI_COMPILER.md), and the decoders are plain C.

The ADX decoders' devices (dead `(int)&param == x` compares, `ADX_COMPILER_DIFF_DEAD_WRITE`) put stack parameters
into MWCC's `worst_case` alias set. The prologue's register saves have no alias of their own, so they get
`worst_case` (`gather_instruction_alias`), and the final scheduler then keeps every load that may alias them,
the escaped parameters' loads included, after the saves (`serialize_load`/`may_alias`). Below 2.5 a local's
address escapes in `add_escaping_locals` (`.fzgx/mweppc/src/compiler/optimizer/Alias.c`) when the register
holding it is stored as a value, or used by a non-memory instruction whose first operand is a physical volatile
register: `mr r6, addr` (the dead write) and a compare (its first operand is CR0, register number 0) both
qualify, and both are deleted later. So the devices stand for **some use of the parameters' addresses** in the
original. Other routes into `worst_case`: one register holding the address of either of two objects
(`create_alias_union`), and an indexed access (`lhax rD, rA, rB`) to the object. Measured not to do it for
`ADX_DecodeSte4` (still 5 words, all regions): a K&R definition, the mono flag `volatile`, `(void)&param` and a
pointer local to a parameter. Probe with `tools/consolidate/tryfile.py FILE CANDIDATE --show FN`.
