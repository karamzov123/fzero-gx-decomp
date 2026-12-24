# Missing CRI compiler behaviour

## Build settings

Retail's version strings date every CRI library to 9 May 2003 and name the compiler `MW2407 GC05Sep2002Patch3`. 0x2407 is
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
- mwsfdsfx.c: `-opt nopropagation`. dct_fsri.c: GC/2.5, see below.

ADX and AHX share one setting (GC/1.3.2). They match with plain automatic inlining, except adx_mgc.c and ahx_bits.c, which need `deferred`. Most of
their files also match with `deferred` when their functions are reversed.

CRI built its libraries with its own CodeWarrior. In a few places retail shows a back-end decision that no compiler we
have makes from plain C. The constructs that stand in for it are compiler-diff devices (owner, 2026-12-24), marked
`suspected CRI compiler difference` and counted in `devices`; `cri_behaviour` in `tools/scope_metrics.py` is that subset.
The different compiler is likely, not proven.

## Constructs

**ADX decoders** (adx_dcd5.c, adx_bwav.c, adx_bsps.c). Retail loads the stack-passed parameters after the prologue's
`stmw`, or after a store through a pointer. MWCC does that only when the parameters' stack slots count as escaped, that
is, when their address reaches the back end as a call argument, a compare operand or an input of arithmetic other than
`add`. Retail has no such instruction, so we use a dead compare kept by `#pragma opt_dead_assignments off`. All shipped
compilers from GC/1.0 to 3.0a5.2 were tried. On 2026-12-23 the plain source was also compiled with 11 `-proc` values, old-style and
`const` parameter declarations, and about 235 other options and pragmas on five versions: ADX_DecodeMono4 never gets
closer than 3 words, ADX_DecodeSte4 5, ADX_DecodeSte4AsSte 117 and ADX_DecodeSte4AsMono 139. MK Deception's ADX_DecodeMono4 has the same source and matches its own
retail with a stock GC/2.7, so the compiler differed, not the source.

The compares at the end of ADX_DecodeSte4AsSte and ADX_DecodeSte4AsMono do more than this and are not in the subset.

**Inlining without size limits** (mpvabdec.c, marked as a device). MWCC has two inliners. Top-down (GC/1.0 to 1.2.5n, or
`#pragma inline_bottom_up off`) has no size limit: a call written in the function is always expanded, a nested one when
it is short or `-inline level=N` allows it. Bottom-up (the default from GC/1.3 on) refuses a function above
`inline_max_size` (512) and halves that limit while the caller is above `inline_max_total_size` (7000).
MPVABDEC_NintraBlock contains an inlined function far above both limits, proven by its parameter copies (2026-12-23,
`MWCC_PCODE` dump, docs/IROLOG.md). With `inline_bottom_up off` and `-inline level=8` the file matches without
`always_inline`. No shipped compiler has the old inliner and the right code generation: 1.2.5n and older differ in all
three functions, GC/1.3 and later refuse the helpers. A CRI build between the two would explain it.

**Sofdec** (dct_fsri.c). The other CRI units of movie_module are built with GC/2.0. This one needs GC/2.5, which
hoists the load in DCT_FsriInitScanTbl's loop over the store before it.

The constructs go when a CRI build of the compiler, or evidence of another original form, turns up.
