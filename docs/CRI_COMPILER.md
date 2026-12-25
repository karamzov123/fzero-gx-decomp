# Missing CRI compiler behaviour

## Build settings

Retail's version strings date every CRI library to 9 May 2003 and carry `MW2407 GC05Sep2002Patch3`. The second part is almost certainly
the Dolphin SDK, not the compiler: the game's own SDK libraries are stamped `Sep  5 2002`, and the ADX library says
`ADXGCSDK Ver.05Sep2002Patch2`. Only `MW2407` describes the compiler. 0x2407 is
`__MWERKS__` of GC/1.3.2 to 2.7; 2.6 and 2.7 are dated later, which leaves 1.3.2, 2.0 and 2.5.

Sofdec (movie_module, 79 files; `_prolog.c` is the game's) is built with `-str reuse,readonly -use_lmw_stmw on -inline auto,deferred`.
The sfd and mwsfd files show it: they contain inlined bodies of functions that come later in `.text`. The other
files match either way, so their functions are written in the reverse of the `.text` order, which puts Init and Finish first.
What still differs, measured 2026-12-23:

- mwsfdcre.c, mwsfdply.c, mwsfdsvr.c, sfd_mpv.c, sfx_cnv.c: `noauto`. Retail calls a function that automatic inlining expands in our
  source, because ours is under the size limit (docs/MWCC_IDIOMS.md, "What MWCC inlines automatically"). In sfd_hds.c, sfd_mps.c and
  mpv_vlc.c the cause was the source: helpers or loops written differently.
- cftyp422_ppc.c: no `deferred`. Its two whole-function asm converters would be emitted ahead of the compiled functions.
- _prolog.c: no flags. `-use_lmw_stmw on` changes 295 of its words and `deferred` its function order; it also matches with the settings
  of the other game RELs (GC/2.5 `-fp_contract off`).
- dct_fsri.c: GC/2.5, see below. (mwsfdsfx.c needed `-opt nopropagation` until 2026-12-25; its source was wrong: the converters take
  enums, and one pointer local serves all planes.)

ADX and AHX share one setting (GC/1.3.2cri, the compiler model below). They match with plain automatic inlining, except adx_mgc.c and ahx_bits.c, which need `deferred`. Most of
their files also match with `deferred` when their functions are reversed.

CRI built its libraries with its own CodeWarrior. In a few places retail shows a back-end decision that no compiler we
have makes from plain C. The constructs that stand in for it are compiler-diff devices (owner, 2026-12-24), marked
`suspected CRI compiler difference` and counted in `devices`; `cri_behaviour` in `tools/scope_metrics.py` is that subset.
The different compiler is likely, not proven.

## The compiler model: GC/1.3.2cri

`tools/cri_compiler.py` makes GC/1.3.2cri from the stock GC/1.3.2 by changing one alias rule. **It is a model inferred from
retail, not CRI's binary.** Which build CRI used is unknown: `MW2407` fits GC/1.3.2 to 2.7, and none of the known ones behaves like retail here.

The rule: the home slot of a stack-passed parameter belongs to MWCC's `worst_case` alias set, as a global's does. The stock compiler
puts a local there only once its address escapes, so its scheduler moves the load of a stack parameter across a store through a
pointer or the prologue's `stmw`. CRI's does not. In the recovered source (doldecomp/mweppc) it is one more case in `make_alias`
(Alias.c); in the binary it is 26 bytes and one jump table entry.

Evidence (2026-12-24):

- The six functions that needed a device (ADX_DecodeSte4, ADX_DecodeSte4AsSte, ADX_DecodeSte4AsMono, ADX_DecodeMono4,
  ADX_DecodeInfoWav, ADX_DecodeInfoSpsd: 3 to 12 words off under every stock compiler) all match from plain C, using their parameters directly.
- Nothing else in the CRI code changes: all 57 ADX and AHX files match, and so do the 79 Sofdec files that match under stock GC/1.3.2.
- The rule is CRI's alone. In the 346 game, SDK and runtime files that could be compared it changes 17 functions; retail is the stock
  output in 12 and neither output in 5, never the rule's.
- GC/2.0 with the same rule, and without its assumption that a store cannot reach what a `const` pointer parameter points to, also
  matches all 57 files. A wider rule (every local) breaks 23 files.

What it does not prove: where the rule sat in CRI's compiler, or that nothing else differed. Sofdec keeps GC/2.0, because no Sofdec function
tells the two apart. Earlier attempts to explain the loads (all stock compilers from GC/1.0 to Wii/1.7, 11 `-proc` values, about 235 options
and pragmas, 341 scheduling values, other declarations) all failed.

**Test on another game (Sonic Heroes, USA, 2026-12-24).** Heroes links the same CRI libraries: all build stamps the two games share are
equal, and 447 of our 528 ADX and AHX functions are in it byte for byte. Those are no new evidence. Heroes also keeps CRI functions that F-Zero's link
dropped, and one of them takes a parameter on the stack while another parameter has its address taken (file offset 0x20DC80 of its
main.dol, 592 bytes, a partition loader of adx_fs.c). The rule had not been derived from it. Written in C with the flags of adx_fs.c:

- GC/1.3, 1.3.2, 2.0, 2.0p1, 2.0p2, 2.5, 2.6 and 2.7 all load the stack parameter as instruction 6; Heroes loads it as instruction 14,
  after the store of the parameter whose address is taken.
- GC/1.3.2cri loads it as instruction 14. The size is equal and everything else agrees except the two instructions that form the string
  table's address, which Heroes places later. 162 source variants do not move them, and none makes GC/1.3.2 match.

So the rule predicts new code, but one function is a small test, and the two instructions show that either our C or the model is
not exact. No byte of Heroes is in this repository.

## Constructs

**ADX decoders** (adx_dcd5.c, adx_bwav.c, adx_bsps.c): solved 2026-12-24 by the compiler model below. They are plain C now.

**Inlining without size limits** (the MPV library: mpv*.c). MWCC has two inliners. Top-down (GC/1.0 to 1.2.5n, or
`#pragma inline_bottom_up off`) has no size limit: a call written in the function is always expanded, a nested one when
it is short or `-inline level=N` allows it. Bottom-up (the default from GC/1.3 on) refuses a function above
`inline_max_size` (512) and halves that limit while the caller is above `inline_max_total_size` (7000).
MPVABDEC_NintraBlock contains an inlined function far above both limits, proven by its parameter copies (2026-12-23,
`MWCC_PCODE` dump, docs/IROLOG.md), so the limits were not in force. CodeWarrior's project settings have a "Bottom-up
Inlining" switch and an "Inline Depth" of up to 8. The 17 files are built that way (`LIBRARIES` in tools/fzgx/project.py: `-pragma "inline_bottom_up off"
-inline level=8`) and mpvabdec.c needs no pragma of its own. Evidence that it is the library's setting and not one file's
(2026-12-24, all three regions): every MPV file gives the same object with it; levels 3 to 8 are equivalent for
mpvabdec.c and lower ones are not; and MPV is a library of its own with its own build stamp (`CRI MPV/GC Ver.1.852`).
The other 16 files match with either inliner, so they allow the setting and do not prove it. The SFD and MWPLY
libraries differ: sfd_adxt, sfd_con, sfd_ply, sfd_tim and mwsfdsfx match only with the bottom-up inliner.

**Sofdec** (dct_fsri.c). The other CRI units of movie_module are built with GC/2.0. This one needs GC/2.5, which
hoists the load in DCT_FsriInitScanTbl's loop over the store before it.
Checked again 2026-12-25. With GC/1.3.2, GC/1.3.2cri or GC/2.0 for the whole module, the other 79 files match and that loop is
2 words off (the load and the store swapped); 4,354 spellings of the loop, its helper and its parameters do not change that. With
GC/2.5, 2.6 or 2.7 for the whole module, dct_fsri.c matches and mwsfdcre.c (9 words) and sfd_tst.c (4 words in two functions) do
not: there retail moves a load over the store of a struct copy, and these compilers do not. So no compiler we have fits all 80
files. All CRI code but this one function fits GC/1.3.2cri, so one CRI compiler for the ADX, AHX and Sofdec libraries is possible.

The constructs go when a CRI build of the compiler, or evidence of another original form, turns up.
