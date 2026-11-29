# Shared data imports

`uv run tools/fzgx.py data-import --inventory --module profile` lists unowned
objects, existing declarations and function references. Import explicit symbols
with `data-import SYMBOL ... --apply`. Without `--apply`, the same generator and
MWCC object checks run in `.fzgx/dataimport/` without transferring ownership.

Definitions live in `src/<module>/data/`; recovered aggregate types live in
`include/<module>/data/`. Contiguous symbols compile together. Existing generated
units can grow to include adjacent members without waiting for any function.
`state/dataimports/GFZE01.json` records declarations, references, retail payload
hashes, symbolic relocations, source ownership and any measured layout recipe.

Reproduce every saved definition and verify the result:

```sh
uv run tools/fzgx.py data-import --regenerate \
  --recipes state/dataimports/recipes.json --apply
```

The importer checks each compiled symbol's size and offset, section size and
alignment, exact initialized bytes, and every relocation's module, section,
target address and addend. BSS must be NOBITS. Extra allocated sections are
rejected. Applying runs configure, Ninja, and the explicit 16-target hash check,
then checks the actual Ninja objects too. Failed integration restores the files
it changed and rebuilds the previous tree. Commit the tooling, source, headers,
splits, units and provenance together; never push.

## Group retries (2026-11-04)

Contiguous unowned objects are grouped into one compile, so one bad member used
to reject its whole run. A failing group is now retried as independent chunks,
each beginning at an 8-byte-aligned member (MWCC's minimum section alignment):
runs that crossed two TUs' headers with conflicting typedefs, or that started off
alignment because their predecessor belongs to a function unit, import in pieces.
Every chunk is still compiled, validated and hash-checked on its own; `--regenerate`
keeps the recorded groups and never splits. A BSS chunk that still fails because a
header type does not reproduce the retail extent is retried with that member as an
opaque `u8[size]` (method `opaque-bss-header-mismatch`). Measured on the whole tree:
screened importable data 481 KB -> 1.2 MB (the second figure includes regrouped
existing units).

## Layout rules recovered from real imports

- Existing BSS header declarations retain their structs and pointer fields.
  Unrecovered BSS uses an explicitly opaque byte array of the retail extent.
- Finite floats use decimal constants checked against their exact retail bits.
  Float-tagged pools with non-finite words use a union of raw bits and float
  values; the annotation alone does not establish that every word is a float.
- Strings retain terminators and interior padding. Fixed-width octal escapes
  preserve Shift-JIS bytes without depending on source-file encoding.
- Relocated table fields use function pointers and byte pointers with symbolic
  offsets. Code-interior pointers and jump tables are excluded from independent
  data import. Unsupported layouts are reported, not dumped as arbitrary assets.
- MWCC initialized sections have a minimum 8-byte alignment. Group contiguous
  members to preserve symbols at 4-byte offsets. Owned trailing zero padding
  extends splits to DTK's word boundary; the linker supplies those padding bytes.
  A separate C padding array would introduce another alignment gap.
- DTK can omit an isolated zero-only auto range, including its named symbol.
  Include adjacent zero objects and all members of an affected generated unit.
  `#pragma explicit_zero_data on` keeps initialized scalar zeros out of BSS.
- REL offsets overlap across sections. Padding and relocation checks must use
  the named section, not the first raw section containing that numeric offset.

## Profile text layout

`lbl_16_data_0` is 535,296 bytes, entirely fixed-capacity text:

| Offset | Layout | Bytes |
| --- | --- | ---: |
| `0x00000` | 41 pilots × 6 language slots × 2,048-byte biographies | 503,808 |
| `0x7B000` | 41 machines × 2 text fields × 6 language slots × 64 bytes | 31,488 |

The two machine fields contain engine and maker strings. Language slot 0 is
English, slot 5 contains Shift-JIS text, and slots 1–4 are empty in GFZE01.
Every cell has a terminator followed entirely by zero padding. The generator
checks all 738 cells rather than inferring padding from a sample.

`profile:_prolog` builds biography addresses at `0x3000` strides.
`fn_16_1038` uses a `0x3000` pilot stride and `0x800` language stride for
`lbl_16_bss_B0B8`, the corresponding 503,808-byte working buffer. The recovered
headers expose both layouts; recipes retain the evidence used to select them.

## Interview camera tracks (2026-11-04)

`include/rel/interview/camera_track.h` declares 656 tracks (`InterviewCameraMove[]`,
403 KB with the adjacent text) recovered from `fn_17_7A74` and `fn_17_7728`:
`lbl_17_data_63190` holds 41 sets of 16 track pointers. Each 0x54-byte move holds a
frame count, a blend rate, two 0x24-byte camera keys (flags, eye, target, fov, roll) and a mode
(0 linear, 3 ease, 2 blend). All 4,623 retail moves have zero padding, zero flags, finite floats
and one of those three modes. A recovered header outside `data/` is how unreferenced
objects get a type: `declarations()` picks up its externs and `declared_record_initializer`
emits the typed initializer. Two fixes came with it. `is_text_pool` accepts U+3000
(the ideographic space, which `str.isprintable()` rejects). Grouping now lets padding owned by
either neighbour's unit join them. Two unnamed per-language string-pointer tables
(`lbl_17_data_6282C`, `lbl_17_data_6288C`) were named in `symbols.txt`.

## main trig tables and BSS isolation (2026-11-04)

dtk's 0x28068-byte `lbl_801327F8` is four tables, now split in `symbols.txt`:
the 10 weights `fn_8006C7E8` reads (`f32[10]`), sin(k·π/32768) for k = 0..16384
(`f32[0x4008]`, ending 1.0 and padded with seven zeros), tan over the same range (`f32[0x4008]`,
ending at +inf), and 4,096 atan (value, derivative) pairs (`f32[0x2000]`). The four sizes add up
exactly to the dtk symbol. Infinities are emitted as `(1.0f / 0.0f)`, which MWCC folds to the exact
IEEE bits; only NaNs still need the bits union. dtk ends a DOL section at its last symbol
(main `.data` ends at 0x8015B919), so a DOL section's tail object is not word-rounded.

Not imported: `lbl_80095EC0` plus `lbl_8011851B` span exactly 0x8C000 bytes (640×448×2). That is one
image-sized buffer, about 90 KB of it CMPR-like blocks and the rest zero. Splitting the zeros off
would invent object boundaries, and dumping it would be an asset blob.

dtk drops any unowned BSS run boxed in by splits, even from an 8-aligned start. The guard
withdraws one chunk per step and the rescue retries the exposed run in between. Rescued lone
bytes and halfwords are scalars, because MWCC 4-aligns every array (even `u8[1]`) and every struct.
Two dtk symbols that are really one object with an interior reference cannot both be emitted:
`lbl_1_bss_4E6D0` (0x16002) and the 2-aligned `lbl_1_bss_646D2` that follows it.

## Extracted assets (2026-11-11)

Game assets (texture, image or audio payloads, not tables the code indexes) follow the
dtk-template convention instead of the importer: list the symbol under `extract:` in
`config/GFZE01/config.yml` (`header_type: raw`), and define it in a data unit whose initializer
is `#include "assets/<symbol>.inc"`. dtk writes that header from the user's own disc during the
split, into `build/GFZE01/include/assets/`, so the repository never contains the bytes and a clean
`configure.py && ninja` regenerates them before anything compiles. The data matches by
construction, and the 16 hashes stay the gate.

First use: `lbl_80095EC0`, the 0x8C000-byte (640 x 448 x 2) initialized buffer in main `.data`
(about 90 KB of CMPR-like blocks, the rest zero, unreferenced by code). dtk had cut it at an
invented boundary (`lbl_8011851B`), so the two symbols are now one object. The preceding string
unit `lbl_80095EA0` owns the 0x11 bytes of padding up to the 32-aligned buffer (split end
0x80095EC0): without that, dtk emits a gap symbol that overruns the 16-byte split and objdiff's
report fails. Main data went from 44.4% to 94.5%.

Use this only for payloads with no relocations and no structure the code reads field by field;
typed tables still go through `data-import`.

## Interior slices (2026-11-11)

MWCC 4-aligns every array and every struct, and only scalars take 1- or 2-byte alignment. A
multi-byte dtk "object" at a 2- or 1-aligned address therefore cannot be compiled as its own
definition: it is a field of a larger object that dtk cut at a code reference (for example
`lbl_3_bss_A23DA` is `+2` of the emblem canvas struct that `fn_3_14778` already casts
`lbl_3_bss_A23D8` to). These slices made the importer's layouts come out a few bytes long and,
through the isolation guard, stranded every neighbour: 260 KB of `.bss` sat behind 25 slices.

`uv run python tools/manualkit/interior.py MODULE SLICE OWNER` folds a slice back: `symbols.txt`
drops it and grows the owner, blocks that use it name `OWNER__fzgx_offset_D`, and their pool maps
retarget that to `OWNER+D` after compile, so code bytes and relocations do not change. Fold into
the nearest 4-aligned owner (walk back over odd-addressed owners, folding them too). After a
fold, also repoint every existing pool-map key or value that names the slice, and give blocks
that saw the slice only through a generated header an alias declaration of that header's type.
A data initializer that points at a slice becomes `(u8 *)&OWNER + D`. Verify with the 16 hashes
and objdiff's function count; then import the module's `.bss` as usual.

Result: all of customize, main_rel and sel `.bss` imported; data 89.4% -> 94.6%.

## String literals restored (2026-11-29)

The importer cut every string literal of a pointer table into its own object and, because split units start
8-aligned, into its own unit: 2,169 of `main_rel`'s 2,504 data units were strings that no code names.
`tools/consolidate/data_strings.py MODULE [--apply]` merges contiguous `.data` units and writes the strings back
into the initializers (`char *t[] = {"a", "b"}` makes MWCC emit the strings, then the table; equal strings of a
file are shared). A string stays a named object when anything outside the merged unit refers to it or when the
emission order would not put it at its retail address. Each merged unit must reproduce the old units' bytes and
relocation targets. Result: 2,366 units -> 63 and 5,147 strings literal again (all modules); the records of
merged units carry `literals` and `--regenerate` skips them.
