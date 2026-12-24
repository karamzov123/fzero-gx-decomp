# Missing CRI compiler behaviour

CRI built its libraries with its own CodeWarrior. In a few places retail shows a back-end decision that no compiler we
have makes from plain C. The constructs that stand in for it are compiler-diff devices (owner, 2026-12-24), marked
`suspected CRI compiler difference` and counted in `devices`; `cri_behaviour` in `tools/scope_metrics.py` is that subset.
The different compiler is likely, not proven.

**ADX decoders** (adx_dcd5.c, adx_bwav.c, adx_bsps.c). Retail loads the stack-passed parameters after the prologue's
`stmw`, or after a store through a pointer. MWCC does that only when the parameters' stack slots count as escaped, that
is, when their address reaches the back end as a call argument, a compare operand or an input of arithmetic other than
`add`. Retail has no such instruction, so we use a dead compare kept by `#pragma opt_dead_assignments off`. All shipped
compilers from GC/1.0 to 3.0a5.2 were tried. On 2026-12-23 the plain source was also compiled with 11 `-proc` values, old-style and
`const` parameter declarations, and about 235 other options and pragmas on five versions. The plain source stays at 3 words in
ADX_DecodeMono4, 5 in ADX_DecodeSte4, 6 in ADX_DecodeSte4AsSte, 7 in ADX_DecodeSte4AsMono and 4 in ADX_DecodeInfoSpsd, all of
them the position of those loads. MK Deception's ADX_DecodeMono4 has the same source and matches its own retail with a stock
GC/2.7, so the compiler differed, not the source.

Until 2026-12-24 the two stereo decoders were thought to need more (117 and 139 words). They did not: the source was wrong. A
stereo decoder clamps each sample in one shared variable, then shifts the history (`older = previous; previous = decoded;`),
and reads through a local copy of the input pointer. The shape was found by compiling the Shadow the Hedgehog decomp's
decoders (dev-camo/shadow-decomp, plain C, marked matching there) against our retail; the text here is our own. One stand-in now
serves all six functions: copies of the stack parameters and `escaped = &a ^ &b ^ &c;`.

A scheduler for another processor is not the explanation (2026-12-24, 341 pragma values on GC/1.3.2). `#pragma scheduling
7450` makes the plain ADX_DecodeInfoSpsd match, and it is the only value that does, but it takes ADX_DecodeMono4 from 3
words to 21 and ADX_DecodeInfoWav from 12 to 20, leaves ADX_DecodeSte4 at 5, and breaks two other functions of
adx_bsps.c. One function agreeing is a coincidence, so the pragma is not used.

**Inlining without size limits** (the MPV library: mpv*.c). MWCC has two inliners. Top-down (GC/1.0 to 1.2.5n, or
`#pragma inline_bottom_up off`) has no size limit: a call written in the function is always expanded, a nested one when
it is short or `-inline level=N` allows it. Bottom-up (the default from GC/1.3 on) refuses a function above
`inline_max_size` (512) and halves that limit while the caller is above `inline_max_total_size` (7000).
MPVABDEC_NintraBlock contains an inlined function far above both limits, proven by its parameter copies (2026-12-23,
`MWCC_PCODE` dump, docs/IROLOG.md), so the limits were not in force. CodeWarrior's project settings have a "Bottom-up
Inlining" switch and an "Inline Depth" of up to 8. The 17 files are built that way (`-pragma "inline_bottom_up off"
-inline level=8`) and mpvabdec.c needs no pragma of its own. Evidence that it is the library's setting and not one file's
(2026-12-24, all three regions): every MPV file gives the same object with it; levels 3 to 8 are equivalent for
mpvabdec.c and lower ones are not; and MPV is a library of its own with its own build stamp (`CRI MPV/GC Ver.1.852`).
The other 16 files match with either inliner, so they allow the setting and do not prove it. The SFD and MWPLY
libraries differ: sfd_adxt, sfd_con, sfd_ply, sfd_tim and mwsfdsfx match only with the bottom-up inliner.

**Sofdec** (dct_fsri.c). The other CRI units of movie_module are built with GC/2.0. This one needs GC/2.5, which
hoists the load in DCT_FsriInitScanTbl's loop over the store before it.

The constructs go when a CRI build of the compiler, or evidence of another original form, turns up.
