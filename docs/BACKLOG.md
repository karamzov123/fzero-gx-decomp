# Backlog: what is open, and why

The current list of open work and the blocker of each item. History and evidence live in
[TU_COLLAPSE.md](TU_COLLAPSE.md); this file only names what is left. Counts come from
`uv run tools/fzgx.py scope` (`--list` names every remaining data unit); quote them from there.

Update this file in the same commit that closes or blocks an item: delete closed rows, add a row
for every newly measured blocker.

## Data ownership (R2): data units

All 7 remaining data units are hand-owned, typed data-only TUs (zero generated `src/**/data/` or `include/**/data/` files remain):

| Module | Unit | Notes |
|---|---|---|
| main | `src/dol/ahx/ahx_table.c` | Typed AHX synthesis tables (`AhxSynthFn[16]`, `f32[544]`) shared across `ahx_bits.c`, `ahx_decode.c`, `ahx_synthobj.c` |
| main | `src/dol/locale.c` | Real data-only TU |
| main | `src/dol/sasnd/sasnd_table.c` | Typed sound driver tables |
| main_rel | `src/rel/main_rel/bitmap_asset_table.c` | Typed bitmap asset table |
| main_rel | `src/rel/main_rel/bitmap_index_table.c` | Typed bitmap index table |
| main_rel | `src/rel/main_rel/custom_parts_table.c` | Typed custom parts table |
| main_rel | `src/rel/main_rel/machine_table.c` | Typed `MachineParameterRecord` table |

## Open R5–R7 items

- **R5 (`unk_views`: 1):** `src/rel/main_rel/memcard.c:10237` (`fn_1_B40C0`); removing the cast shrinks `fn_1_B40C0` by 8 bytes due to MWCC CSE.
- **R6 (`devices`: 101, `pragma_setters`: 20 — 3 SDK + 17 non-SDK):** all 17 non-SDK pragmas audited on shipped MWCC compilers (6 CRI ADX, 2 CRI Sofdec, 3 DOL AV/THP, 6 `main_rel`); remaining devices are lost-code stand-ins (`docs/LOST_CODE.md`), CRI ADX compiler-diff workarounds, and documented scheduling/regalloc sites.
- **R7 (naming & interfaces):** 5,527 of 7,384 functions still `fn_` named; pasted `/* begin ... */` header blocks in `src/` are now at 0.

## Tools for this work

- `tools/consolidate/rel_define.py MODULE TU SECTION LO HI [--apply | --apply-only]`: defines a REL
  TU's data from its import units and retires them; `--apply-only` keeps hand-written definitions.
  Its docstring records the `.bss` layout rules.
- `tools/consolidate/README.md`: every other consolidation tool.
- `uv run tools/fzgx.py asm SYMBOL`: retail disassembly from the active split.
- `uv run tools/donors_fetch.py SDK`: a donor decomp at the revision our imports cite
  (`state/sdkimports/donors.json`).
