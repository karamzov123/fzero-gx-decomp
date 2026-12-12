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
| customize | `rel/customize/data/*` (14 units) | `.rodata` 0x288..0x4E0, `.data` 0x1A40..0x3360 and `.bss` 0x7EDC0..0xA1768 lie between `emb_memcard.c` and `emblem.c`: `emb_paste_editor.c`'s data, which needs that TU (12 block units) to build whole |
| main_rel, title | see `fzgx scope --list` | not yet surveyed |

`main`'s fourth data unit, `dol/locale.c`, is a real TU whose functions are all data.

## Tools for this work

- `tools/consolidate/rel_define.py MODULE TU SECTION LO HI [--apply | --apply-only]`: defines a REL
  TU's data from its import units and retires them; `--apply-only` keeps hand-written definitions.
  Its docstring records the `.bss` layout rules.
- `tools/consolidate/README.md`: every other consolidation tool.
- `uv run tools/fzgx.py asm SYMBOL`: retail disassembly from the active split.
- `uv run tools/donors_fetch.py SDK`: a donor decomp at the revision our imports cite
  (`state/sdkimports/donors.json`).
