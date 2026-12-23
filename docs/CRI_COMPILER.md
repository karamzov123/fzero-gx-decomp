# Missing CRI compiler behaviour

CRI built its libraries with its own CodeWarrior. In a few places retail shows a back-end decision that no compiler we
have makes from plain C. Each place keeps a small construct marked `MISSING CRI COMPILER BEHAVIOUR`, counted as
`cri_behaviour` in `tools/scope_metrics.py`, apart from devices.

**ADX decoders** (adx_dcd5.c, adx_bwav.c, adx_bsps.c). Retail loads the stack-passed parameters after the prologue's
`stmw`, or after a store through a pointer. MWCC does that only when the parameters' stack slots count as escaped, that
is, when their address reaches the back end as a call argument, a compare operand or an input of arithmetic other than
`add`. Retail has no such instruction, so we use a dead compare kept by `#pragma opt_dead_assignments off`. All shipped
compilers from GC/1.0 to 3.0a5.2 were tried. MK Deception's ADX_DecodeMono4 has the same source and matches its own
retail with a stock GC/2.7, so the compiler differed, not the source.

The compares at the end of ADX_DecodeSte4AsSte and ADX_DecodeSte4AsMono do more than this and are devices.

**Sofdec** (dct_fsri.c). The other CRI units of movie_module are built with GC/2.0. This one needs GC/2.5, which
hoists the load in DCT_FsriInitScanTbl's loop over the store before it.

The constructs go when a CRI build of the compiler, or evidence of another original form, turns up.
