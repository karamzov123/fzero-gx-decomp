# Backlog: what is open, and why

The current list of open work and the blocker of each item. History and evidence live in
[TU_COLLAPSE.md](TU_COLLAPSE.md); this file only names what is left. Counts come from
`uv run tools/fzgx.py scope` (`--list` names every remaining data unit); quote them from there.

Update this file in the same commit that closes or blocks an item: delete closed rows, add a row
for every newly measured blocker.

## Data ownership (R2): data units

| Module | Unit | Blocker |
|---|---|---|
| main | `dol/data/lbl_80095EC0.c` | the boot picture: a disc asset, extracted at split time, never committed |
| main | `dol/data/lbl_8012D9B8.c` | 18,600 bytes of AHX tables after `ahx_synthobj.c`'s data, interleaving objects `ahx_bits.c`, `ahx_decode.c` and `ahx_synthobj.c` read: a data-only TU whose name is unknown |
| main | `dol/data/lbl_801A6D30.c` | `.sbss`, read by `avframe.c`/`avsystem.c` but placed between `gxutil.c` and `gxcache.c`, neither of which uses it |
| movie_module | `rel/movie_module/data/lbl_12_rodata_2E10.c` | CFT banner and float pool shared by `cftyp422_ppc.c` and `fn_12_3D624.c`; the paired-single units `fn_12_3CB74`/`fn_12_3D144` sit between them in `.text`, so one object needs those two as C |
| main_rel | see `fzgx scope --list` | `rel_define` (direct neighbours, `slot` placement for `.bss`) applied where it passes (TU_COLLAPSE 2026-12-13); `.rodata` runs are literal pools whose order it cannot reproduce, `.data` runs need typed definitions matching the TU headers, Japan has a 0x14 gap before `lbl_1_bss_7AC20` that prevents folding the two memory-card objects into `memcard.c`. The other remaining `.bss` runs fail on layout or need their neighbour TU collapsed first |

`main`'s fourth data unit, `dol/locale.c`, is a real TU whose functions are all data.

## Tools for this work

- `tools/consolidate/rel_define.py MODULE TU SECTION LO HI [--apply | --apply-only]`: defines a REL
  TU's data from its import units and retires them; `--apply-only` keeps hand-written definitions.
  Its docstring records the `.bss` layout rules.
- `tools/consolidate/README.md`: every other consolidation tool.
- `uv run tools/fzgx.py asm SYMBOL`: retail disassembly from the active split.
- `uv run tools/donors_fetch.py SDK`: a donor decomp at the revision our imports cite
  (`state/sdkimports/donors.json`).
