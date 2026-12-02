# USA completion audit (GFZE01)

This is a living checklist for finishing the USA reconstruction. Update the relevant row in the same change that resolves it, with a commit or PR link and the evidence used to close it. A passing retail hash is required, but it does not by itself establish original source form or the absence of compiler workarounds. See [assembly policy](ASM_POLICY.md).

## Measured baseline

Source baseline: `cf69ca45b2de3c6c7120f4fcf546ef1d4d8c70c9` plus the conversion of four DOL `mixed-review` standalone `.s` units (`PPCMffpscr`, `PPCMtfpscr`, `fn_800071B8`, `fn_80007664`) to genuine mixed C + inline `asm` in this batch, built against the original USA inputs. All 16 targets match (`16 files OK`); 7,159 of 7,351 functions have compiled C credit (`192` functions outside C credit: `mixed=5`, `original-assembly=5`, `standalone-assembly=182`), with 13 of 16 modules at full C credit and zero functions credited without compiled C credit. C credit is not a certified device-free natural-C total.

| Module | Blocked (`C` suspect) | `evidenced-assembly` (reviewed + manifest) | `mixed-review` (C + inline `asm`) | `needs-origin-review` |
| --- | ---: | ---: | ---: | ---: |
| `main` (DOL) | 0 | 175 | 3 | 0 |
| `movie_module` | 0 | 4 | 3 | 0 |
| `main_rel` | 2 | 1 | 0 | 0 |
| Other 13 modules | 0 | 0 | 0 | 0 |
| Total | 2 | 180 | 6 | 0 |

In the `fzgx devicecensus` run after retiring all 6 `.fzgxpool` primer blocks in `bg_san.c` and all 8 `mwcc_pool` maps (`1,373 -> 1,365`): `marked-warning` has 104 explicit spots (61 owner functions, 1 unassigned), `layout-primer-function` has 9,581 spots (858 owner functions across 133 files, down from 864 across 134 files), and the known marked/dead-write/primer/tagged-staging owner-function union is 918 (down from 924). Counts overlap and are not an exhaustive device backlog. Ordinary uses of `volatile`, pragmas, or one-field types are review signals, not defects by themselves. Data ownership and native translation-unit boundaries are separate review tracks; this baseline does not certify their completion.

## Worklist

| Status | Work | Evidence / next action |
| --- | --- | --- |
| Verified | USA binary parity | Keep all 16 checks green on each landed change (`16 files OK`). |
| Blocked | `main_rel` font: `fn_1_4B6D4`, `fn_1_4B788` | [Font probe](findings/gfze01-main-rel-assembly-frontier.md#font-pair-follow-up). Reopen on evidence of how the entry scheduler moves an independent `lis` before `stwu`; do not repeat ordinary source spelling or compiler-flag sweeps. |
| Closed (`evidenced-assembly`) | `main_rel` curve: `fn_1_9DFB8` | [Origin audit](findings/gfze01-main-rel-assembly-frontier.md#curve-evaluator-fn_1_9dfb8-origin-audit-evidenced-assembly): six `bCC+` hints (`0/7,159` in C), two `xor rX, rX, rX`, locked-cache `0xE000019C` reads via clobbered `r6`, dead branch preserved after `b`. Retain `.s`. |
| Closed (`evidenced-assembly`) | `movie_module`: `fn_12_52E8`, `fn_12_12564`, `fn_12_33664`, `fn_12_33698` | [Movie GQR audit](findings/gfze01-assembly-origin-audit.md#movie-gqr): frameless `GQR2`–`GQR7` `mtspr`/`mfspr` leaves (`li; oris; mtspr`); MWCC `GC/1.3.2` has no `__mtspr`/`__mfspr` builtins. |
| Audited (`mixed-review`) | `movie_module`: `fn_12_D0B8`, `fn_12_3CB74`, `fn_12_3D144` | [Movie middleware audit](findings/gfze01-assembly-origin-audit.md#movie-middleware): MWCC C prologues and outer loops wrapping inline `asm` (`HID2`/`dcbi`/`dcbz_l` locked-cache setup; `GQR4` + `dcbz` + paired-single YCC420->ARGB8888 kernels). `fn_12_D0B8` already calls `DCT_FsriInit` cleanly on `main`. |
| Audited (170 `evidenced-assembly`, 2 `mixed-review`, 4 closed) | `main`: 176 standalone assembly functions | [DOL origin audit](findings/gfze01-assembly-origin-audit.md#main-dol-176-audited---170-evidenced-assembly-6-mixed-review) and [symbol inventory](US_ASSEMBLY_INVENTORY.csv): 0 `needs-origin-review` remaining; `PPCMffpscr`, `PPCMtfpscr`, `fn_800071B8`, and `fn_80007664` converted to verified mixed C + inline `asm` registered in `config/original_assembly.json`; 2 `mixed-review` candidates remaining (`fn_8003AB08`, `fn_8003B010`), 170 `evidenced-assembly` across 14 SDK/TRK/runtime/AV/audio families. |
| Baseline recorded | `main`: five original-assembly and five mixed functions | Maintain the scope and evidence in [the original assembly manifest](../config/original_assembly.json). Do not count these as missing C by default. |
| Open | Marked devices and literal-pool primers | Start with an explicit warning or a small owner group with shared evidence. Remove a device only when retail code and relocations survive; record failed hypotheses rather than relabeling a workaround. Prioritize real literal/data ownership over mechanical primer removal. |
| Open | Unmarked compiler-device review | Triage census signals by subsystem, starting with shared helpers and directives that affect multiple functions. Confirm intent and codegen before classifying them. |
| Closed (R1/R2/R3 scope; adds 10 devices) | `effect_car.c` whole-TU build and literal-pool ownership | [Range, object and relocation evidence](TU_COLLAPSE.md#effect_carc-builds-whole-and-owns-its-literal-pool): `fn_1_680F8`–`fn_1_723E0` (37 functions) are one direct GC/1.3.2 unit owning `.rodata 0x2D70..0x3180`, `.data 0x1D8A8..0x1D960` and `.bss 0x6C878..0x6C8D8` (USA; Japan/PAL keep retail objects, `region_config` refuses: `.text: symbols move apart`). Retired 18 `pool` maps, 70 `.fzgxpool` primers, 76 pool tables and two `lbl_1_rodata_2D70` import records. Added marked devices `effect_car_stripped_0`–`7` (unread literals of stripped code) and `effect_car_order_6AF70`/`6B8A4` (coupled literal order no spelling reproduced), all in `strip_allow.txt`: open until the stripped code and the coupled-order source shape are recovered. |
| Closed (R1 scope) | `bg_for.c` / `phys.c` TU boundary | [Pool-base and data evidence](TU_COLLAPSE.md#bg_forc-is-the-spotlight-group-its-other-functions-belong-to-physc): `fn_1_DCE60` uses pool base 0x6750, while every pool reader from `fn_1_DCFA4` to `fn_1_E95B4` uses 0x6780 (one TU pool); the PYLON name table at `.data 0x3DC98` is read by phys functions. `bg_for.c` is now a direct 4-function GC/1.3.2 unit (`.text 0xDCBF4..0xDCFA4`) owning `.rodata 0x6750..0x6780`, `.data 0x3DC78..0x3DC98` and `.bss 0x7ADE8..0x7AE88`; 15 functions moved to `phys.c` (82 functions, `.text 0xDCFA4..0xE9680`). `noprologue` count unchanged (22). Open: the `phys.c` collapse (28 units, 21 pool maps) and proof that `phys.c` names the whole file. |
| Closed (R1 scope) | `spline.c` split into three TUs | [Pool-base, alignment and data evidence](TU_COLLAPSE.md#splinec-was-three-tus-splinec-spline_bc-spline_cc): pool bases 0x6D88 (`fn_1_F5B88`..) and 0x6E20 (`fn_1_F75D8`..), each after a zero alignment word, and disjoint `.data`/`.bss` users put `fn_1_F4E3C`..`fn_1_F5B84` (`"spline.c"`), `fn_1_F5B88`..`fn_1_F7578` and `fn_1_F75D8`..`fn_1_FA69C` in separate TUs. `fn_1_F4E3C` moved from the `replay.c` map to `spline.c`. Coverage per function unchanged in all regions. Open: names of `spline_b.c`/`spline_c.c`, prologue pruning, data ownership, collapse. |
| Closed (R1/R2 scope only) | `bg_lig.c` direct build and private data | [Object and relocation evidence](TU_COLLAPSE.md#bg_ligc-direct-tu-owns-its-menu-label-and-byte-table): all 14 functions build directly in USA and Japan and own their byte table and Shift-JIS label. PAL source selection is unchanged. This supersedes the older `bg_lig.c` split count below, not the portable renderer audit. |
| Closed (initialized data only) | `live_camera.c` / `som.c` data boundary | [Object and relocation evidence](TU_COLLAPSE.md#live_camerac--somc-recover-the-initialized-stream-data-boundary): the USA stream TU builds directly and owns its two buffer-size words and filename. The preceding data import remains byte-exact; shared BSS ownership and portable source review are still open. |
| In progress | Native TU and data ownership | [`bg_san.c` & `bg_lig.c` consolidation](TU_COLLAPSE.md#bg_ligc--bg_sanc-boundary-realignment-and-73-function-bg_sanc-native-ownership-consolidation): realigned `fn_1_D720C`–`fn_1_D8F4C` from `bg_lig.c` into `bg_san.c` (`bg_lig.c`: 16 fns / 3 units / 1 primer, `fzgx tu-check` OK) and consolidated all 73 `bg_san.c` functions (`fn_1_D720C`–`fn_1_DCB9C`) into 4 primer-free native-ownership units owning `.rodata 0x6490..0x6750`, `.data 0x3DC50..0x3DC78`, and `.bss 0x7AD78..0x7ADE8` (retiring all 6 primers, 8 `pool` maps, and 17 external data-import records). `bg_tow` is the 16-function whole-TU control. Track this separately from C coverage. |
| Closed (R1/R2/R3 scope; adds 1 device) | `bg_aur.c` retail boundary and whole-TU build | [Boundary, object and relocation evidence](TU_COLLAPSE.md#bg_aurc-takes-its-retail-boundary-and-builds-whole-in-all-regions), `fb79b86de`: handler table `lbl_1_data_2A9B8`, `bl` graph and `bg_aur.c` assert strings put `fn_1_150500`–`fn_1_15176C` (19 functions) in one direct GC/1.3.2 unit owning `.rodata 0xCF40..0xD048` and `.data 0x463C8..0x46408`, in USA, Japan and PAL. Retired 3 `pool` maps and 5 `.fzgxpool` primers. Added marked device `bg_aur_stripped` (22 unread literals of stripped code, `strip_allow.txt`): open until the stripped function is recovered. `fn_1_151AF0` placement (`bg_aur.c` tail vs `bg_aur_b.c`) and the `bg_aur_b.c` filename remain unknown. |

## Refreshing and editing the audit

From the built GFZE01 checkout being audited:

```sh
python3 configure.py
ninja build/GFZE01/ok
build/tools/dtk shasum -q -c config/GFZE01/build.sha1
python3 tools/fzgx.py lint
python3 tools/fzgx.py honest --snapshot --closure
python3 tools/fzgx.py devicecensus
```

Record the audited commit before changing counts. In the symbol inventory use `needs-origin-review`, `blocked`, `evidenced-assembly`, `mixed-review`, or `closed`; retain closed rows with a link or commit in the evidence column, and keep the headline counts tied to a fresh build rather than the number of rows. When picking up work, note the module-qualified symbols and discovery or compiler experiment you are testing. To close an item, record the chosen source form and origin evidence, exact object/relocation results where applicable, sibling/TU checks, the linked hashes, lint, and the landing commit. For device families, record which functions remain affected, not just the number of warning comments removed.
