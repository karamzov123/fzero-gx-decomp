# MWCC IR optimizer log (`tools/capture/irolog.py`)

Shipped MWCC builds have the IR dumper compiled out. The CC0 recovered compiler source
(doldecomp/mweppc, pinned commit 919828d) keeps it behind `IRO_Log`. `irolog.py` fetches that
source into `.fzgx/mweppc`, applies two small patches (`MWCC_IROLOG=1` turns the log on,
`MWCC_IROGRAPH=1` dumps the flowgraph after every phase), builds the native Linux compiler and
compiles a unit with its exact `build.ninja` flags:

    uv run python tools/capture/irolog.py src/rel/main_rel/motasglist_b.c fn_1_4247C --body VARIANT.c
    uv run python tools/capture/irolog.py src/rel/main_rel/sel_static_disp.c fn_1_13EA9C --version GC_2_5

Output goes to `.fzgx/irolog/FUNC/`: `FUNC.events` (the decisions: `Found expression propagation at
U from D`, `Removing dead assignment`, `Splitting range for variable`, loops, CSE), `FUNC.phases` (only the
phase dumps that changed the IR) and the whole log.

mweppc models GC 2.0 to 2.7. The tool checks the native build against the shipped compiler of that
version, and FUNC's bytes against the unit's own compiler. A log is evidence only when both checks
hold; the tool warns and exits 1 otherwise. GC 2.6 gave GC/1.3.2's bytes for fn_1_4247C, and GC 2.5
gave the shipped 2.5 bytes for fn_1_13EA9C.

Needs clang, ld.lld, uv and ninja (Linux x86-64). The first run takes a few minutes, later runs
seconds.

With `MWCC_PCODE=FILE` in the environment the same native compiler appends every function's instruction stream (virtual
registers before colouring) to FILE, before and after both scheduling passes. Compare a matching variant with a near
miss when their registers agree and only the order differs: the scheduler still sees copies that colouring removes later.

## Rules read from the source and confirmed in logs (2026-12-16)

- `IRO_CopyAndConstantPropagation` treats only integer, float and vector literals as constants
  (`IRO_IsConstant`). An address such as `p = local_array` is forwarded by `IRO_ExpressionPropagation`.
  That pass works inside one basic block. There it forwards a plain operand whatever the use count,
  and any expression with one use when the variable is used in no other block. It skips a definition whose value is used (`IROLF_Reffed`) and a variable that is not a register
  candidate.
- The code generator's `combine` (Operands.c) keeps `x + c` as register plus offset, so
  `p += (a + 1)` is emitted as `add; addi` whatever the source grouping. `addi; add` needs `a + 1`
  in a variable that was not forwarded.
- `IRO_SplitLifetimes` (IROUseDef.c) never splits a variable that is volatile, not a register
  candidate, a bit-field replacement, defined or used by asm, or (C++ only) used at a call with
  exception actions. A compound assignment ties a definition to the previous value and keeps one range.
- `-inline always` (undocumented driver option) sets the same flag as `#pragma always_inline on`.
- Copies between locals of an inlined function (and its parameters) are coalesced; copies between two locals declared in
  the function itself never are (`coalescenodes`, InterferenceGraph.c). They survive as `mr` unless both happen to get
  the same register.
