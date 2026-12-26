Starter notes on CodeWarrior for GameCube 1.x codegen at `-O4,p`. Grow this
file from what actually unblocked functions; keep each item one or two lines.

## Laws to apply first (probe-verified, 2026-09-15)

- **Compound assignments affect induction lifetimes.** `a[n - 2] -= rhs` closed
  `fn_1_F4F08`'s 39/340 register differences under GC/1.3.2. Contract only pure
  repeated lvalues at the RHS root: `x = x - a + b` is not `x -= a + b`.
  The compound form is its own IR shape, not sugar: `x op= e` keeps x in one web where
  `x = x op e` can split or reassociate it (`v %= 4`, `fn_1_13198C`; `x += k * e`,
  `fn_1_D2110`). For a float multiply, `x *= K` (or `x / 2.0f` for K = 0.5) puts the
  variable first in `fmuls`; `x * K` puts K first (`fn_1_229EC`). Under GC/2.5 the plain
  form can be the one retail used: `w = (w + f())` forwards an earlier `w += K` (`fn_1_1461C8`).

- **Paired-single vectors**: `psq_l f, off(rN), 0, qr0` / `psq_st` / `ps_sub` / `ps_add` /
  `ps_muls0` / `ps_madds0` / `ps_merge00` in retail are inline-assembly helpers. Write
  `#include "psvec.h"` and call `psvec_sub(a, b, out)`, `psvec_add(a, b, out)`,
  `psvec_scale(a, s, out)`, `psvec_scale_add(acc, v, s, out)` (out = acc + v*s),
  `psvec_sub_scale_add(a, b, s, d, out)` (d = a - b; out = b + d*s) and
  `psvec_set(out, z, y, x)` (note the z, y, x order) with `void *` addresses such as
  `&v->x`. Never write the three scalar component statements: MWCC can only produce
  the indexed `psq_lx` forms from C, so scalar or `__vec2x32float__` code can never match.
  Pass loads straight as `psvec_set` arguments; loading them into locals first changes
  the registers.
- **Fused multiply-add**: `a + b*c` in one expression gives `fmadds`; a product held in a
  temporary or wrapped in `(f32)` stays `fmuls` + `fadds`. Only the product that is a
  direct operand fuses: retail `fmuls; fnmsubs` for `x*y - z*w` is `(f32)(x*y) - z*w`;
  retail `fmuls x; fmadds y; fmadds z` for a squared length is `(f32)(x*x) + y*y + z*z`.
- **Signedness**: `cmpwi`/`lha`/`extsh`/`srawi` need a signed operand type (cast or
  declaration), `cmplwi`/`lhz`/`clrlwi`/`srwi` an unsigned one; flip the operand of that
  statement, not unrelated locals. `cmpw` vs `cmplw` on the same operands is a type error,
  not a strength-reduction difference.
- **Prologue form counts live values.** Retail uses `bl _savegpr_NN` far more often than
  `stmw`/`lmw` (21:5 across a 400-function matched sample), so a `stmw r27, 0x1c(r1)` where
  ours emits `_savegpr_27` is not a formatting difference -- per the rule above it says retail
  keeps **five or more** values live across every call in the body and ours keeps fewer. That
  is a control-flow-shape fact, not a register one: it usually means retail shares one loop
  across several call sites where ours repeats near-identical calls, each of which frees its
  registers at the call. `fn_12_23410` is the worked example (docs/history/findings/285).
- **Locked cache**: `lis rX, 0xe000` + `lfs f, 0xc(rX)` is `*(f32 *)(0xE0000000 + 0x0C)`
  (the current matrix); do not invent a symbol for it.
- **Evaluation order at a call**: a value produced by a call and consumed in an expression
  is evaluated first when written inline; holding it in a local moves the call and can
  swap `mullw`/`add` operands (fn_1_76704).

- **Loop pointers**: a pointer initialised straight into its callee-saved register
  (`addi r30, r3, sym@l`, no copy) and stepped by a constant is a strength-reduced
  induction shadow of an indexed access: write `base[i].f` or `*(T *)((u8 *)base + i * K + off)`
  with the loop counter, never `p = base; ... p = (T *)((u8 *)p + K)` (that lowers as
  `addi r0, ...; mr r30, r0`). Likewise `off += K` against `i * K`. Shadows are numbered
  above every declared local and coloured first (r31 downward); a constant base that
  retail keeps above them (`manager = lbl + 0x50000` in r31 with the induction shadows in
  r30/r29) is itself a shadow: hold it in a one-member struct (`struct { u8 *value; } mgr;`)
  so its load is the CSE'd value (fn_10_7130, capture-verified).

- **Literal pool base** (383 unmatched functions carry a private `lfd @N` where retail has
  `lfd f, off(r31)`): MWCC lays every `.rodata` object *defined in the unit* (the compiler's own
  float/double literals, including the 2^52 int-to-float constant, `static const` tables) in one
  section in definition/first-use order and, once a base register holds one of them, addresses
  the rest by displacement. An `extern` view of retail's pool can never join that base: the
  compiler's constants stay in the unit's private pool. So the whole retail pool region has to be
  defined inside the unit (`native_pool_objects` + `shared_pool_primer`). Two rules of that
  definition, probe-verified 2026-09-16: a `const f32` scalar definition folds into a literal
  (fine, it dedupes onto the primed slot) but a `const u32` scalar folds into `li` — integer pool
  words must be one-element arrays read as `[0]` (retail's `lwz r0, 0x490(r31)`); and the
  oracle's pool byte comparison must stop at retail's last displacement (the next word belongs
  to the following object). Refinement (probe `head.c`, 2026-09-16): the shared base is the
  *section symbol* `...rodata.0`, which MWCC CSEs across a function's own private literals; a
  user-declared `const` object (even `static`, even one defined in the unit) is addressed by its
  own symbol and never joins that base. So retail's `lfs f, 0x3c(r30)` reads are plain float
  literals in the source (`5.0f`), not fields of a pool object: bodies must spell pool reads as
  native literals (`native_pool_literals`), integer-read words as primer table entries, and the
  primer fixes the first-use order. `#pragma pool_data on` produces the same base-relative
  shape for a unit's own data but is not what retail used (retail leaf functions keep
  per-literal `lis`).

- **Parameter above a local** (capture-verified on fn_1_A358C, landed): parameters are
  numbered below every declared local (`arg0` is vr32 under every declaration order), so a
  parameter that retail keeps in a callee-saved register *above* a local's (`mr r28, r3` with
  the loop counter in r27) is a local copy of the parameter, `s32 id = arg0;`, declared where
  the register order puts it (after the locals retail colours above it). The copy is folded by
  copy propagation unless the body carries `#pragma opt_propagation off` or the copy has its own
  lifetime; 488 stuck bodies show the retail shape, 136 have ours below retail. Evidence family
  `retail parameter copy` (`fixup_evidence.parameter_copies`) reads both prologues and ranks the
  predicted position first; it reproduced every retail parameter register in 85 of 137 bodies.
- **Survivor order** (fn_1_76504, replay-verified): among callee-saved webs the first claims are
  not by vreg number but by *survival*: a web whose total interference degree stays >= K=29
  through simplification pops first (r31 downward, longest survivor first); only then does the
  descending vreg sweep colour the rest. A retail parameter in r28 above a constant-address
  shadow (r27) with identical code means the parameter interferes with ~4 more webs in retail
  (a longer lifetime or more temporaries in its range); declaration order and the struct
  wrapper cannot change it. `simplify_replay.py DIR 0001 32:+6` answers "how much more degree".
- **Lifter pool reads** (fn_1_53830, 405-body sweep 2026-09-16): the byte-addressed forms
  `*(f32 *)((u8 *)pool + 0x140)` and `*(u32 *)((u8 *)pool + 0x138)` through an alias of the pool
  object are pool reads too; `pool_scalar_reads` turns the float ones into native literals and
  the primer turns the integer ones into table entries. Each integer word the function reads
  must be its own one-element table object: `table[1]` materialises the table's address where
  retail has `lwz r0, 0x13c(r29)`. Native literals + primer over the 405 unprimed
  private-literal bodies: 5 matches, 258 improved (up to +31 points), 83 regressed, 97 s.
  The regressions were reads retail makes by the literal's own `lis`/`lo` pair or as a
  materialised single address (`addi r5, r3, sym@l; lfs f0, 0x0(r5)`): the extern declaration
  already reproduces both, and a native literal pools them behind a base instead. Only reads
  through a base that retail reads at several offsets convert (`memory_loads` records the
  form; `pool_scalar_reads` keeps multi-offset pool bases).

## Selection panel evidence (2026-09-15)

- Four-byte color structs reproduce pooled `lwz` initializers; scalar `const u32`
  colors can fold into immediates. Automatic struct initializers keep per-iteration copies inside loops.
- Separate initialized data objects establish MWCC's native data base. A pointer
  to an extern aggregate can change base setup and address lifetimes despite identical field offsets.
- Complete nested calls before binding a localized string table when retail does;
  an inline indexed lookup closed the last four register differences in `fn_10_1C2D8`.
- DTK `pad_` objects contained 93 of this panel's 867 data pointers. Pool proof
  must inspect their relocations, including unused slots, rather than assuming zero padding.
- Split grouped declarations before allocation analysis. On `fn_10_1D314`, this
  preserved the code and exposed ten locals; the resulting partial repairs remain unmatched.

## General observations

- Register allocation follows declaration order of locals and argument order.
  Reordering declarations moves registers; extra temporaries can force a spill
  or a different register.
- `int` vs `u8/s16` locals change sign/zero extension (`extsb`, `extsh`,
  `rlwinm ... 0xff`). Match the extension you see.
- A clamp that only matched under `opt_propagation off` was a `CLAMP(expression, lo, hi)` macro (effect_car.c `fn_1_6ED40`,
  2026-12-12). The macro repeats its expression, common-subexpression elimination holds it in a temporary assigned inside the
  condition (`(t = speed / 1250.0f) < lo ? ...`), and an expression that contains an assignment is never propagated into the
  next one. The result then gets its own register (`lfd f0 / fmr f0 / frsp f14, f0`). With the quotient in a named local the
  clamp is propagated and its arms are written straight into the destination (`lfd f14 / frsp f14, f14`).
  - Sign: a single-use value that retail keeps apart from its destination, next to a repeated quotient or product.
  - Stack slots: a conditional expression allocates its conversion slots without freeing earlier ones. An `if`/`goto` or an
    early return of an inlined helper frees them, so a frame 16 bytes short means `?:` in the original, not `if`.
- `opt_lifetimes off` around a loop whose constants were held in locals (effect_car.c `fn_1_68B6C`, removed 2026-12-12):
  write the literals inside the loop and let the compiler hoist them, use the mathutil kernels for the dot products, and keep
  `id` a local used at both call sites. The hand-hoisted constants were numbered as locals, which no pragma-free order fixed.
- **Auto-inline limit (measured on GC/1.3.2 -inline auto, 2026-12-12, car.c):** a function without `inline` is
  auto-inlined into later callers only if it has at most 30 lowered statements, the closing return included (each
  `goto`, `if` test and `return` counts; labels do not). It also keeps its out-of-line copy, which the retail link
  strips, and that copy creates its literals at the definition. `static inline` creates no copy. So:
  - unread literals just before a function can be the out-of-line copy of a plain `static` helper that the next
    functions inline. Compare the literals, in order, with the inlined code before writing a placeholder (car.c's
    four literal-order placeholders were a percentage, a clamp, a sign and a course-clearance helper).
  - if retail's pool has two constants in one order but loads or hoists them in the other, an out-of-line helper copy
    created them (effect_car.c `60 * (0.05 + 0.08 * k)`): within one function both orders are the same.
  - if retail inlines a function *and* keeps it on its own, and ours is too big to inline, do not copy its body into a
    `static inline`: parts of it were inlines themselves. rob.c fn_1_8F494 is inlined in both of its callers once its
    two loop bodies are helpers (2026-12-13);
  - if `-inline auto` inlines a function that retail calls, the source had more statements: look for a loop, a
    local or an assignment that the current body folds away, not for `-inline on,noauto`.
- `-inline auto`: small `static` functions in the same file are inlined into
  callers. If retail has the body inline, define the helper `static inline` in
  the same unit.
- Float compares: `fcmpu` + `cror` patterns come from `<=`/`>=`; a plain
  `fcmpo` from `<`/`>`. `frsp` appears when a double is narrowed to float:
  use `f32` literals (`1.0f`) to avoid double promotion.
- `switch` with dense cases produces a jump table (`.data`); sparse cases
  produce compare chains. A `default` placement can change the layout.
- Struct field access uses the field offset directly in `lwz r, off(base)`;
  when you see an offset, add the field at that offset in the struct.
- Loops: `bdnz` implies a counted loop the compiler could prove; `for (i = 0;
  i < n; i++)` with `n` loop-invariant. `mtctr` at loop entry.
- `stwu r1, -N(r1)` frame size N and `_savegpr_NN` tell how many non-volatile
  registers are live across calls: roughly how many values survive a call.
- String literals go to `.rodata` (`-str reuse` pools identical ones); float
  constants to `.rodata` in RELs (`-sdata2 0`) and `.sdata2` in the DOL.
- `lis/addi` (`@ha/@l`) is a normal address materialisation, not a constant:
  declare the symbol and take its address.
- A value loaded into `r4` (or `r5`...) right before a `bl`, while `r3` is left
  untouched, means the callee takes the caller's first argument as its own
  first parameter and the loaded value as the second: write
  `callee(arg0, table[idx])`, not `callee(table[idx])`. Register choice here is
  a signature question, never a compiler quirk.
- The same in reverse: if you need a parameter in `r4`, add the preceding
  parameter to the signature even when the function body ignores it.
- A missing return can look like register allocation: `fn_80069AE0` needs the
  loaded flags in r3 on one path and the callee's result on the other. Returning
  the flags after both paths incorrectly keeps them live across the call.
- (tooling, not codegen) RELs are linked without `-strip_partial` because retail
  kept unreferenced functions; with stripping on, a carved function nobody
  references vanishes from the link and every REL importing later symbols
  fails its hash.
- A value used both before and after a call is loaded once into a local (a
  non-volatile register, `r31` down); reloading it after the call gives a
  second `lwz` retail does not have. The reverse too: two loads in retail mean
  two expressions in the source, not one local.
- Argument materialisation follows source order: `f(1, 15, g)` loads `g`
  after `li r4, 15`; if retail loads `g` first, `g` came from a local set
  earlier in the function.
- Same asm modulo two swapped `li`/`lwz` rows is never a compiler quirk: it is
  statement order or an intermediate local.

## Rules the lifter learned (each verified byte-exact on retail functions, 2026-09-08)

- `p = (struct S *)&sym;` keeps the address in a saved register across calls; a plain
  `&sym` or `sym.field` is rematerialised (`lis/addi`) after every call. When retail
  holds a global's address in r31/r30 and uses `off(r31)` after calls, write the cast form.
- A loaded value that is read again after a store to the same location lived in a
  local: `v = x; x = v + 1; f(v, &x)`. A plain `x++` reuses the register instead.
- A value used twice (two reads of the same register before it is rewritten, a call
  argument plus a return, a field plus a compare) lived in a local; recomputing the
  expression twice gives extra loads or a different register.
- A value computed into a saved register (r14–r31) before a call and used after it is a
  local assigned before the call.
- The same expression passed as several arguments of one call (`f(v, v, v)`, three
  `fmr` from one `lfs`) is a local assigned right before that call, not a CSE across
  calls (which would land in f31 with `stfd f31` saves).
- Call arguments are the argument registers written since the previous call; an
  untouched r3..r5 followed by a temporary in r6 means the function's own first three
  parameters are passed straight through: `void f(a, b, c) { g(a, b, c); }`.
- `crclr cr1eq` (`crclr 6`) right before a `bl` marks a variadic callee.
- A variadic entry saves r3-r10 and conditionally f1-f8 under `bne cr1`; these are
  the argument-save area, not sixteen fixed parameters. `fn_1_4AE0C` matches with
  `(const char *format, ...)`, a 512-byte character buffer and `__builtin_va_info`.
- Address arguments need pointer-typed prototypes; `(u32)&x` as an argument is hoisted
  into a saved register, `&x` with a `void *` parameter is recomputed per call.
- An address-taken scalar local stays a scalar (`f(&x)` recomputes `addi rN, r1, off` at
  each use); an array decays once into a saved register. A `u8` buffer is 16-byte
  aligned in the frame, a `u32` array or a struct is not.
- When fields match but a struct-copy loop starts four bytes early, check for a
  fake leading field plus an array-minus-four pointer. `fn_1_133BD8` needs an
  aggregate local with the prefix removed, preserving the union's copy extent.
- Signedness of a compare comes from the operand types: `cmpwi` needs a signed
  operand, `cmplwi` an unsigned one, whatever the width.
- Unsigned division by a constant: `mulhwu` with a magic multiplier, then
  `subf/srwi 1/add/srwi s` (or just `srwi s`); a following `mulli` by the divisor and
  `subf` is the remainder. Write `x / 360`, `x % 360`; never the magic number.
- int → float: `lis 0x4330; stw hi; (xoris x,0x8000;) stw x; lfd; fsub(s) <2^52 constant
  from the pool>` is `(f32)(s32)x` (with the xoris) or `(f32)(u32)x` (without). The
  constant is a pooled `lbl_*_rodata_*` symbol; float → int: `fctiwz; stfd; lwz low` is
  `(s32)f`.
- A struct assignment of 8×N bytes is a counted loop: `li rN, N; mtctr; lwz/lwzu/stw/stwu
  … bdnz` with both bases pre-decremented by 4. Write `dst = src;` with a struct of
  that size; never a loop.
- A `while` loop compiles to a jump to the test at the bottom; loop variables live in
  locals initialised before the loop. Registers assigned inside an `if` block and read
  after it are locals too; a flag set to 0 before an if-chain and to 1 inside is a
  local, not a constant.

## What closed the agents' plateaus (spelling search over 1,285 saved bodies, 2026-09-08)

Each line is a family that turned a 60–99% body into a match; the count is how many.
- Declaration order of locals (5) and moving one local into an inner block (2): the
  allocator follows declaration order, so a swapped r30/r31 is a swapped declaration.
- One extra unused trailing parameter (3): a function that ignores an argument still
  declared it; add `u32 unused` before rewriting anything else.
- Hoisting a call argument into a local right before the call (4), or inlining a
  single-use temporary (4): `f(a, p->x)` vs `t = p->x; f(a, t)` moves the load.
- Signedness of a local (3), a parameter (1), a struct field (2): `s32` vs `u32` changes
  `cmpw`/`cmplw` and `extsh`/`rlwinm`, nothing else; flip one at a time.
- `x == 0` -> `!x`, `x != 0` -> `x` (2), and commuted compare operands `2 == x` (2):
  the branch is the same, the register that holds the constant moves. They are not always
  the same IR: when an inlined callee repeats the test, `g == 0` lets MWCC fold the callee's
  test away and `!g` keeps both (`fn_1_3E6D8`).
- Two adjacent statements that share nothing, swapped (2): free order, different
  scheduling.

## Large saved bodies (2026-09-14)

- `fn_8_1394` (GC/2.0): assigning the zero operand inside a floating comparison
  gives it a separate scalar lifetime and reproduces the retail operand order.
- `fn_1_988DC`: completing a dead integer counter's square immediately after its
  definition changes the later register interference. Its floating clamp also
  needs the retail unordered branch behavior; positive nested tests and a
  min/max expression are not interchangeable for NaNs.
- `fn_1_13C1A0`: a 200-byte stack copy is ten rows of five words. Recovering the
  row shape reproduces the address arithmetic that a flat guessed table misses.
- `fn_1_13D460`: placing the count assignment before packet setup and forming
  the strip base plus width-times-index before the final displacement reproduces
  the allocation and operand order without declaration permutations.
- Shared BSS section bases do not emit relocations to every named object. Bind
  split definitions by measured module, section, address and owner bounds. Give
  interior pieces canonical `OWNER__fzgx_offset_HEX` names. Private primer storage
  can disappear only after its section base is proven and no live relocation
  reaches the remaining storage. This linked the 6,608-byte `fn_1_AD264`.

## Shared SDK state (2026-09-15)

- A code-complete function can still have a wrong unused data prefix. In VI
  configuration, reconstructing the retail prefix and symbolic switch pointers
  closed two unresolved base relocations without changing an instruction.
  Verify pointer relocation kind, module, section and destination as well as
  initialized bytes. A size-zero section symbol is not a relocation-free object.
- Keep section anchors that already have verified bindings. Rename remaining
  native BSS members from their measured positions, including SDK layout gaps.
  Missing BSS symbols can hide complete typed objects: the OS inquiry block and
  DVD workaround alarm/buffers accounted for 112 bytes of shared storage.
- MWCC emits unreferenced BSS definitions in reverse declaration order. Data-only
  grouped imports must reverse definitions and still prove every object offset,
  section extent and alignment. First-use order in a function primer is a
  different case; put such primers explicitly in `.fzgxpool`.
- MWCC numbers native section bases by earlier functions' first accesses,
  independently of the object ordering within each section. An SDK BSS primer
  alone can therefore produce the right offsets but swap every `.data`/`.bss`
  base register. In `SIInterruptHandler` (GC/1.2.5n), priming the three existing
  initialized objects before the BSS primer closed all 15 instruction-word
  differences. Keep both primers in discarded `.fzgxpool`, preserve the data
  definitions and their section order, and require the existing byte/relocation
  proofs and all 16 hashes. The `initialized_base_order` fixup family and
  `state/repairs/sdk-native-section-base-order.json.gz` reproduce this repair.
- Preprocessed C may contain spaces around `->`. Normalize the member-access
  token before the layout parser checks whether a base pointer escapes.

## Lost switch cases and string objects (2026-09-15)

- An integer interval recovered as `if (value < 2 && value >= 0)` can be a
  switch with cases 0 and 1. MWCC retains a different conditional/unconditional
  branch pair for the switch. Restoring contiguous cases exactly matched
  `fn_8002A74C`, `fn_8006BA74` and `fn_12_3256C`. This is a source control-flow
  distinction; disabling dead-code elimination did not repair these examples.
- A shifted sign-bit test can be an incorrectly lifted rotated low-bit test.
  Recover the retail `__rlwnm(value, amount, 31, 31)` expression before changing
  register allocation. This closed `fn_1_7F3AC`, `fn_1_557C4` and `fn_1_55A84`.
- **`li rN, C; rlwnm.` is a variable-amount bit helper inlined with a constant amount.**
  Call the TU's helper rather than writing the shift (`coli_bit`, `fn_1_1C0D0`). Conversely, a
  natural single-bit extract of one variable at two or more sites is CSE'd into `rlwinm.`
  at every site: such sites need the helper too.
- Error-string pools need separate native string objects. A pointer to one
  external character array changes both base initialization and offset-zero
  address formation. Recover each string, its terminating zero and measured
  padding, and reject any intersecting data relocation. This closed
  `fn_12_34390`, `fn_12_346BC` and `fn_12_34798` with the original compiler.
  The repair archive retains all nine inputs, outputs and compiler settings.

## Root causes measured over the whole stuck corpus (2026-09-15)

`fzgx stuck --min-percent 50` over 1,962 saved bodies, counting mnemonics per side
without row alignment (`retail - ours` net rows):

- `lis` -2073 / `addi` +1622 (731 functions): the TU section base and shared literal
  pool (existing primer/layout families).
- `psq_st` +608, `psq_l` +579, `ps_madds0` +148, `ps_sub` +111: 164 unmatched
  functions (244 KB) use paired-single vector kernels. **MWCC's `__vec2x32float__`
  only emits the indexed `psq_lx`/`psq_stx`; the displacement form `psq_l f, 0x10(r29)`
  comes only from inline assembly inlined into the caller.** `include/psvec.h` holds
  the helpers (sub, add, scale, scale_add, sub_scale_add, set), each byte-exact on
  retail: fn_1_FB50 and fn_1_7EB8C match with one call. An inlined asm block's
  register parameters take f0, f1, f2 in declaration order, which is why `psvec_set`
  declares (dst, z, y, x): retail merges x from f2 with y from f1 and stores z from
  f0. Loads passed straight as arguments keep that order; loading into locals first
  changes it (fn_1_2A694). The lifter recognises the kernels (`psvec.kernels`) and the
  engine rewrites per-component statement triples (`paired_vector_kernels`).
- `fmuls` +615 / `fmadds` -525 / `fadds` +318 (251 functions): retail keeps products
  separate where ours fuse. Probe law (GC/1.3.2): `a + b*c` fuses; a product held in a
  named temporary or wrapped in an explicit `(f32)` cast does not (`t = b*c; a + t`
  and `a + (f32)(b*c)` give `fmuls; fadds`), and only the multiply that is a direct
  operand of the add/sub fuses: `(f32)(a*b) - c*d` gives `fmuls; fnmsubs`, `a*b - c*d`
  gives `fmuls(c*d); fmsubs`. `x*x + y*y + z*z` accumulated from the first product
  (`fmuls x; fmadds y; fmadds z`) is `(f32)(x*x) + y*y + z*z`; the plain expression
  materialises `y*y` first. Family: `fusion_control`.
- `cmpwi` +764 / `cmplwi` -443 (460 functions) and `lha` +93: our bodies are
  unsigned where retail is signed. With `-sym on` MWCC emits a DWARF 1 `.line` table
  and byte-identical code, so every differing row names its statement
  (`tools/fzgx/linemap.py`); `attributed_type_flips` flips the casts and declarations
  of that statement's operands toward retail's signedness, `attributed_inlines` folds a
  single-use local read there back into its use (fn_1_76704: the call evaluated
  inside the multiply fixes `mullw` operand order), and the engine tries candidates
  that edit implicated statements before the rest.
- Epilogue `lwz r31; lwz r0` against `lwz r0; lwz r31` (10 functions): the scheduler
  hoists the LR reload only when nothing ties it; same instruction stream, different
  DAG, not closable by flags (`-O3` disables scheduling entirely).
- No other retail-only opcode family above 40 functions exists; the rest of the
  residuals are register allocation, frame layout and control-flow shape.

## Packed-time swaps and signed remainder (2026-10-19)

- `fn_1_2E3B4`'s packed-time difference keeps the smaller timestamp in its
  first parameter: `if (first > second) { larger = first; first = second; }
  else { larger = second; }`. Separate minimum/maximum locals change its
  copy webs. The previous high-scoring seed left the larger value uninitialized
  on one branch; reproducing missing instructions from that seed was not a match.
- The same function's automatic six-element penalty table is
  `{1000, -300, -400, -500, -500, -500}`. Priming those bytes separately and
  priming the trailing floats moved the real initializer past its retail pool
  position. Removing those redundant primer entries let the initializer and
  following literals establish their own measured order; all 349 words matched.
- In `fn_1_142BDC`, initialize the original x-coordinate before either display
  branch. Expressing the ordinal column as `(s32)index % 2`, rather than a
  manually expanded sign/xor/subtract sequence, reproduces the temporary ordering
  around the adjacent integer-to-double conversions. Direct x/y/z field
  assignments plus the signed remainder closed the final eight register-only
  differences; all 428 words matched under GC/1.3.2.

## Preserve measured pool primers during expression repairs (2026-10-19)

- `fn_1_1188CC` exposed a repair-order defect: float binding replaced literal
  assignments inside `.fzgxpool` primers with external field reads. Those reads
  no longer emit the constants that establish the measured pool order. The
  variant that retained a local pool pointer also used that pointer from the
  separate primer functions, where it was out of scope.
- Float repairs now preserve section-pragma regions and explicitly attributed
  primer functions, including constant tables inside the pragma regions. The
  real-function reproducer previously rewrote three of its 42 primer functions;
  the repaired candidates preserve all 42. The pointer-based candidate now
  compiles, but still has 44 differing rows and is not an accepted match.
- Read retail comparison idioms as operations before repairing allocation.
  In `fn_1_9C724`, `xor; cntlzw; slw; srwi` implements unsigned `value > 1`.
  Writing that comparison removes a manual C shift whose count becomes 32 at
  equality. This repaired two rows, but the function remains unmatched.

## Inlined-helper returns and the `cond; b target` branch pair (2026-10-19, fn_1_14F608)

- Retail's `cmp; bne +8; b <tail>` (a conditional branch whose taken path is a
  one-instruction unconditional jump to a shared tail) is the codegen of an
  **inlined helper's `return`**, not of a `goto`/`break` in the caller: the
  helper's `return expr` lowers to a jump to the caller's join block and the
  condition is emitted branch-over-branch because branch folding does not run
  across the inline boundary. ~113 sites across all modules carry the pair;
  matched exemplars: `fn_1_14F608` (landed 100% this way), `fn_12_2396C`'s
  inlined `find_start` (`if (fn_12_67A4(p) == 0x10000) return p;`) and
  `fn_8006A768`'s one-level self-recursion inline.
- Consequence: when a near-match differs **only** on such a pair (ours
  `beq <tail>` where retail has `bne +8; b <tail>`, all other words identical
  modulo the shift), stop searching loop spellings — `for`/`while`/`do`,
  `!=`+`continue`, empty then-arm, `-opt` levels and pragmas all fold to `beq`
  (measured: the branch shape is invariant for every spelling tried on
  `fn_1_14F608`). Move the search loop into a `static inline` helper and let its
  `return` feed the caller's tail.
- Keep the helper's result **inside the call expression**
  (`return base + find_ordinal(table, (s16)arg0) * 0xb4;`). Binding it to a
  local first (`index = find_ordinal(...); return base + index * 0xb4;`) keeps
  the branch pair but swaps the value/index registers and adds an `extsh`
  (measured 86.67% vs 100% on the same body).
- The helper must be `static inline` **in the unit**; a plain extern call in a
  separately compiled unit cannot be inlined by the oracle, so the body must
  carry the definition for `write-unit`/`check` to reproduce the inline.

## Compound `||` guards produce the same pair without a helper (2026-10-19, fn_1_426C)

- The `cond; b tail` pair is **not helper-specific**. A compound `||` guard whose
  second operand returns lowers the same way: with
  `if (arg0 < 32 || node->field_0 == 0) { return; }`, operand A's true path branches
  straight to the tail (`blt 0x88`), and operand B's true path — the shared return
  label — is materialised as an explicit jump with the condition branching over it
  (`bne 0x44; b 0x88`).
- Measured on `fn_1_426C`: two separate guards
  (`if (arg0 < 32) return; if (node->field_0 == 0) return;`) give 97.3% with the
  folded `beq 0x84`; merging them into one compound condition reproduces retail
  word-for-word (41/41). Matched reference in the same shape: `CARDCheck`
  (`if (result < 0 || &xferBytes == 0) { return result; }` → `blt 0x40` then
  `bne 0x38; b 0x40`).
- So for a pair-only near-miss, try both spellings before moving on: the inlined
  helper from the section above, and the compound `||` guard with the shared
  `return` tail. The pairs survive because branch folding does not run across the
  materialised join label in either case.
- `fn_1_1420E0` is another measured closure (62/62 instructions):
  `if (flag >= 1) { if (bits & mask) { ... } }` folds the second guard into
  `beq tail`. The equivalent early return
  `if (flag < 1 || !(bits & mask)) return;` retains retail's `bne body; b tail`.
  Keep the original value/mask calculations and compiler profile; this repair
  needs neither a helper nor a code-generation carrier.
- `#pragma opt_propagation off` was required for the landed `fn_1_426C` body: with
  propagation on, MWCC copies the loaded global into a fresh temporary
  (`lwz r5, ...; mr r31, r5`) instead of keeping the global load's web.

## Pool `L` rows: the whole pool region must be byte-identical (2026-10-19, fn_1_FE644)

- A body whose instruction rows all match can still report `no match` when the two
  base rows (`lis rB, <pool>@ha; addi rB, rB, <pool>@l`) are `L` rows: ours reaches
  the private pool through the anonymous section symbol (`...rodata.0`), retail
  through the named pool object (`lbl_1_rodata_76A8`).
- `_pool_rows` accepts the base rows as pool rows only when the bytes from our pool
  start to the last pooled literal equal retail's bytes at the named object for the
  **whole region**. One wrong initializer word keeps every literal read an accepted
  `p` row but fails the base proof, so `real_rows > 0` and the unit is no
  `MATCH (pool)`. The guessed constant value is codegen-neutral, so objdiff stays
  green while the pool byte is wrong.
- Read retail's actual bytes (`project.symbols(module)[name]`, `_raw_section`,
  `_section_base`) before choosing the constant, not after. `fn_1_FE644`'s
  `lwz r0, 0x4(r31)` reads zero, not the fleet's guessed `0x000000FF`; with the byte
  fixed the whole 0x28-byte pool maps to `lbl_1_rodata_76A8`
  (`lbl_1_rodata_76A8=initializer[40]`) and the unit lands as a pool match.
- A zero-valued `static const u32 arr[1] = {0};` read as `arr[0]` still emits the
  pool load (`lwz r0, 0x4(r31)`), it does not fold to `li` — verified word-for-word
  on the landed `fn_1_FE644` body.

## Byte swaps, add association and template ports (2026-10-19, 22 landed)

- **u32 byte swap without `stwbrx`.** GC/1.3.2 turns any byte swap it recognises (all
  permutations, masked or not, through inlines, locals or casts) into `stwbrx` when the
  result is stored. Retail's `rlwinm 8,8,15; rlwimi 24,0,7; rlwimi 24,16,23; rlwimi 8,24,31`
  + `stw` chain is a swap whose low half is narrowed first:
  `u32 low = (u16)value; return (low << 24) | ((low << 8) & 0xFF0000) | ((value >> 8) & 0xFF00) | (value >> 24);`
  Closed the six movie header getters (`fn_12_321E8` ...) and `fn_12_31CA4`.
- **Add association is a tree shape.** MWCC reassociates flat sums; the retail add order
  survives only as parentheses. Compile every binary tree of the terms in one file and
  word-compare (30,240 trees for six terms compile in seconds): the drop-frame timecode
  converters are `(h * K1 + m * K2 + m / 10 * 2 + s * fps + (frames + extra)) * 1000`.
  GC/2.5 reassociates `(a + b) + K` so the constant joins the later operand: retail's
  `add; addi K` is source `a + K + b` (`fn_1_146B5C`, `fn_1_147A04`).
- **Dual induction variables are lifter output.** `src = base + 0x28 + i; ... i += 2; n += 1`
  is retail's strength-reduced shadow of `base + 0x28 + n * 2`; writing the scaled index
  reproduced the `mr`-initialised offset and its register (`fn_4_D420`).
- **Square in place before the next constant.** `inv = 1 - t; inv *= inv;` then
  `scale = 1 + (f32)(2 * t)` gave retail's float register reuse in `fn_14_D600`; the
  order of the 0.07f store relative to `scale` decided the remaining two rows.
- **A mask local fixes bit-clear scheduling.** `u32 mask = 0x80000000 >> n; word &= ~mask;`
  put the address before the shift amount like retail (`fn_1_F9888`).
- **Templates:** option/title/sel share menu code (`fn_4_D420` = `fn_8_FC5C` =
  `fn_10_25888`), and spline/pilotpoint have getter/setter families. An opcode-sequence
  clone scan (unmatched vs matched, then unmatched vs unmatched) found 9 of today's
  matches; porting the matched sibling and renaming symbols beat repairing the saved body.
- **Unsolved here, measured:** GC/1.3.2 -O4 folds a held member pointer (`p = &s->m` kept
  in a saved register, `fn_12_2E7C8`, `fn_12_2E8C8`) in every form tried (inline, casts,
  arrays, all opt pragmas); only -O2 or GC <= 1.2.5n keep it, and those change the rest
  of the function. `fzgx search` can "match" by inventing a return value (`fn_1_4DE04`
  returned its loop pointer); reject that and check what search changed before `verify`.

## Movie bit-reader fields and consumed chunks (2026-10-19)

- `fn_12_9D08` and `fn_12_8BD8` decode the same packed run/level table. The
  secondary table index is `code >> 6`. Its `lhax` offset is the retail
  `rlwinm ...,27,5,30`; using the low five bits or adding another pointer
  indirection changes the decoder's meaning.
- Keep the packed run-code byte separate from the decoded run:
  `u8 run_code = (entry >> 2) & 0xFF; run = run_code >> 2;`.
  GC/1.3.2 emits the retail eight-bit extraction followed by `srawi ...,2`.
  A single reused signed local chooses a different intermediate register.
- Stuffing (`0x22`) and escape (`0x23`) codes retry inside the decode loop,
  after the original block index is saved. Retrying the outer delimiter check,
  or saving the block index again after an escape, changes behavior.
- `SJCK.len` is signed. The split size is the consumed prefix,
  `position - chunk.data`; the refill test uses `chunk.len - consumed`.
  Reversed subtraction can look like register allocation in an object diff.
  Trace both `subf` inputs before changing declarations or compiler settings.
- The continuation variant consumes exactly one bit after each block and exits
  when it is zero. Both variants preserve the residual bit offset with `& 7`.
  Shared `SJ`/`SJCK` declarations and ordinary field accesses match without
  volatile qualifiers or identity read wrappers. Both functions passed the
  complete retail hash gate; sequence/slice-header frontiers remain partials in
  `state/repairs/movie-bitreader-frontiers-20261019.json.gz`.

## BSS primer arrays and symbol extents (2026-10-23)

- A primer-only array spanning several retail objects cannot bind as one
  subobject. Split it at measured symbol boundaries, preserving its element
  type and first-access order. Each resulting definition must independently
  fit a named object in the same module and BSS section. Unknown intervals
  are not proof of padding. `fn_3_83CC` needs the original 16-byte array split
  into the retail 4-byte and 12-byte objects.
- MWCC four-aligns file-scope byte arrays and byte-only structs. At an
  unaligned boundary, scalar elements can occupy the leading bytes before
  the next array. `fn_17_3410` needs byte scalars at offsets 0xD6, 0xD7,
  0xFA and 0xFB; an array can then begin at 0xFC. The whole function and
  linked targets must still match after the compiler measures this layout.
- Do not widen a retail symbol merely to fit a candidate definition.
  `fn_1_83070` provides direct extent evidence: four explicit byte stores
  cover `lbl_1_bss_6D868` through +3, and the next symbol starts at +4.
  Its inferred one-byte size was corrected to four, with the retail
  instructions recorded in `state/repairs/bss_extents.json`. Existing
  scalar header views remain unchanged.
- BSS objects used only by discarded layout primers can keep their original
  declarations and first-access order while being named as private pool copies.
  `unused_bss_primer_objects` checks every source use against emitted primer
  functions and excludes known retail objects. It does not infer padding from
  gaps or externalize live members. The existing relocation guard must still
  prove the entire private section can disappear. This closes the otherwise
  unbound one-byte primer objects in `fn_1_A1DCC` and `fn_1_A1964`.
- Generated live BSS members need not be static or named `fzgx_obj_*`.
  `bss_member_bindings` can name a globally bound member such as `sprite_8_344`
  from its measured section offset, provided its complete extent fits one
  retail object. The oracle independently checks module, section, address and
  size before accepting that binding.
- An oversized view can include a neighboring object's storage only through
  unused trailing padding. In `fn_1_31C3C`, the last live `GameState` field
  ends at 0x1464, within `lbl_1_bss_3C30`'s measured 0x14BC bytes. Reducing
  its trailing padding from 0x1508 to 0x14BC and keeping the remaining 0x4C
  bytes as a separate primer-only array preserves MWCC's section layout and
  allows the live definition to pass the existing object-bounds proof.

## Unused compiler strings after data binding (2026-10-24)

`fn_1_EB4BC` binds its two live compiler strings (`@12` and `@26`)
to retail data, leaving thirteen unused compiler strings in the private
`.data` section. These copies need no anonymous `...data` binding to be
removed. Data cleanup uses the same whole-section relocation guard as
rodata: every remaining object must be compiler-private, and no incoming
relocation, including one against the section base, may survive. Named
owned data and live strings remain intact. The function then matches fully
without any changes to its machine instructions.

## Extra helper bodies in accepted pool sources (2026-10-24)

MWCC can inline every use of a static helper while retaining an unused
out-of-line copy. `fn_3_23724`'s clamp and `fn_1_5D378`'s random helper
already generate matching caller instructions; declaring those helpers
`static inline` removes the extra bodies. Pool upgrades use the existing
inline-helper family only for helpers the compiled object actually emits.
The full oracle must still prove that the target instructions are unchanged.

An uncalled legacy `primer` is different: its accesses establish the BSS
order, so retain its body in `.fzgxpool` rather than removing it. This closes
`fn_1_384E8`; its definition is the identifier's only source occurrence.
For `fn_17_3090`, the last BSS view's unused trailing array rounded its size
from the retail object's 0x76 bytes to 0x78. Keeping only the live fields
makes the view fit the measured owner without changing later layout.

Old standalone sources can also contain generated global BSS copies that
their functions never reference. `fn_1_FC760` and `fn_3_17098` use the
header-declared retail objects, leaving nine and twenty unused definitions.
Their function diffs match even though the extra BSS breaks module hashes.
`unused_bss_definitions` removes only generated, unowned aliases whose sole
source occurrence is a file-scope declaration and which have no ELF
references. Retail exports, owned storage and referenced definitions stay.
The repair engine excludes these storage-bearing object-only matches until
the copies are removed; the complete link/hash gate remains mandatory.

## Empty case labels change switch tree selection (2026-10-23)

MWCC selects a `switch` binary-search tree from the *distinct* case labels, and
an empty `case N:` that falls into `default:` is not distinct. `fn_12_27884`
needs the retail pivot order (`cmpwi 4` then `cmpwi 2`), which only appears when
`case 4` has a body — the redundant `case 4: result = 0;` is load-bearing — and
`case 5` is written as `case 5: break;` rather than sharing `default:`'s label.
Folding either one into `default:` selects a three-case tree that pivots on 3
and emits 246 words instead of 247. Always compare the pivot order before
attributing a switch body's row diff to allocation.

## Unused BSS definitions can outlive their layout primers (2026-10-24)

A static-inline layout primer that is never called or emitted can keep BSS
copies alive in the source after MWCC has discarded the primer. Remove the
uncalled primer and unused, unowned definition copies together. Keep an
`extern` declaration for an ordinary retail name; keep definitions whose range
belongs to the current unit. `fn_1_32600`, `fn_1_7E8F4` and `fn_1_C6F8C` reproduce
this with unchanged function bodies and exact MWCC object matches.

Primer-only private copies also occur when the oracle binds every live BSS
object by name, without an anonymous `...bss` section-base binding. Either kind
of verified BSS binding can anchor the cleanup. Restrict uses to emitted
`.fzgxpool` functions, retain known retail definitions, and leave poolfix's
incoming-relocation and complete-section checks in place.

A primer-only BSS copy may also use an ordinary retail symbol name. Its spelling
is not an ownership proof: preserve it when the current unit owns its range;
otherwise only uses inside emitted `.fzgxpool` functions may be privatized.
`fn_800756B0` and `fn_8005A24C` reproduce this case without changing their live
function bodies. All live relocations and complete-section cleanup remain gated.

Oversized saved live declarations can include later layout objects. In
`fn_1_30054`, bound `BurnerSub` to `lbl_1_bss_3C30`'s measured 0x14BC bytes and the
buffer pointer to `lbl_1_bss_523C`'s 0x20 bytes; retain the previous section extent
and first-access order with discarded primer-only tails. `fn_17_3C5C` explicitly
clears eight object slots, proving the eight-entry object view used by
`fn_17_3A28`; its value table is also eight entries at `.bss+0x34`.

An initialized section copy needs its real pointers as well as its bytes.
`fn_3_130C8`'s saved data contains a 60-pointer manual/help table, not zero-filled
string placeholders. Recover it with `dataimport.pool_objects` and `payload`,
and express its pointers as symbolic relocations. Retain anonymous padding
objects in that proof, even when their measured bytes happen to be zero.

### Non-owning section views and scheduling (2026-10-24)

- A section-base symbol declared as a short scalar or prefix can distort MWCC's
  memory dependencies even when every cast access computes the right address.
  `fn_1_45E98` needs the non-owning load-state view through `+0x586c`;
  `fn_1_7ACDC` needs the course-load view through `+0x19c`. In both, correcting
  the declaration extent removes the final two differing instruction words.
  Preserve recovered member types and all individual object definitions and
  ownership; a larger external section view does not allocate or transfer data.
  Proofs and reproducible C are in `state/repairs/*load_state_view_20261024.json`
  and `state/repairs/fixup_imports.json`.

### Enum-biased callback tables and high BSS scalars (fn_1_37E98)

An `addi` of `0x38c`, a 16-byte indexed add, and a load at `-0x238`
represent `modes[mode - 36].cleanup`: the callback is eight bytes into each
entry. The table starts at data base plus `0x38c`; folding the negative load
displacement into the table base would put it among preceding strings and
lose the enum bias. Native
initialized entries reproduce the original address calculation, whereas a
byte pointer into a larger word array adds another instruction.

Separate native scalar objects in the high part of the BSS section let MWCC
reuse its low section base with `addis ..., ..., 2`. A single aggregate or
explicit high-address pointer produces different addressing. Preserve each
member's measured owner and bounds, including interior aliases, and discard
primer-only copies through the existing binding checks. An obsolete string
primer can leave extra initialized bytes and prevent an otherwise exact
native data section from binding. Full source and the 25 live member proofs
are in `state/repairs/game_shutdown_20261025.json.gz` and
`state/repairs/game_shutdown_layout_20261025.json`.

### Global address CSE and rematerialisation (probed 2026-10-25, GC/1.3.2)

Probes compiled with the project flags (`-O4,p -inline auto -sdata 0 -sdata2 0`),
`extern S g;` and a `call(&g)` between the uses:

- **Straight line, one use per statement, a call between them**: the base is
  re-materialised for *every* statement (`lis r3, g@ha; addi r3, r3, g@l;
  lwz r3, off(r3)`), whether the source spells `g.field`, `db->field` through a
  pointer local, `*(u32 *)((u8 *)&g + off)` or `((u32 *)&g)[i]`. No parking.
- **Loop body, no call between the uses**: the base is parked once in a
  callee-saved register in the prologue and every access in the body reads
  `off(rN)`, including accesses spelled through different typed views
  (`S **`, `u32 **`, `u32 *`) in the same body.
- **Address live across a call** (the same `&g` passed to two calls, or a
  global read before and after a call in a loop): the base is parked and reused
  on both sides of the call.
- **Address passed as an argument of an inlined function** (`f(at_d(&g))`):
  parked like any other live-across-call value; the inline boundary does not
  force rematerialisation.
- `#pragma opt_common_subs off` disables far more than these address CSEs: on
  `fn_17_3E08` it cost the whole `_savegpr_26` prologue (99.1 -> 83.0).

So a retail `lis/addi` on a symbol the function already addresses elsewhere
does *not* imply a second symbol or a different expression type. Within a
function that parks the base, it means the parked value was not available at
that point, i.e. a rematerialisation/spill decision under a different live set.
Chase the surrounding pressure (values live across the calls in that region)
rather than another spelling of the access.

### Register homes are coupled, so a one-row fix can move another (fn_12_7870, 2026-10-25)

`fn_12_7870` (80 B, 98.5%) is a three-way colour permutation around one
address computation: retail `slwi r4` (the incoming `arg1`), `lha r0` (the
scalar), `addi r7` (the entry); ours `slwi r7`, `lha r4`, `addi r7`. Giving the
shift its own local declared before the scalar (`u32 scaled; s16 x;`) produces
retail's `slwi r4` but moves the entry into r4 and the scalar into r7 (97.5),
and *removing* the scalar local flips the shift back to r7. So the shift's home
is conditioned on whether that local exists at all, not on how the shift is
spelled (`<<=`, `*= 2`, `arg1 + arg1`, an inline expression: all identical).

Practical rule: when a residue is a permutation, score each row's home against
the other values' homes before editing - a candidate that fixes one row without
fixing the set is not progress, and the score will happily rise or fall for the
wrong reason.

### The return value is pre-coloured to r3, and its absence is a signature (2026-10-25)

Retail bodies that end in the epilogue with **no** conversion into `r3` are
`void` functions whose callers discard the result, even when a reconstructed
header spells a return type. `fn_12_3A64` (movie_module, 0x354) and its sibling
`fn_12_3710` are the same case: retail's last write to `r3` is `lis r3, 0x4330`
(the u32->double bias inside the inlined table builder), the only caller
(`fn_12_A5C`) drops the value, and the saved bodies carry `s8`/`u16` returns.

Measured on `fn_12_3A64`, same body otherwise:

| return shape | instructions | residue |
|---|---|---|
| `s8` + `return (u32)far_z;` | 214 | one trailing `extsb r3, r29`; every other row matches |
| `u32` + `return far_z;`    | 214 | one trailing `mr r3, r29` |
| `void`, no return          | 213 | retail's instruction count, 20 rows of callee-saved rotation |

Two consequences:

- MWCC pre-colours the returned expression to `r3`, so *any* value-returning
  shape adds exactly one trailing copy. A diff whose only residue is a final
  `extsb`/`clrlwi`/`mr` into `r3` is evidence about the signature, not about the
  last statement. The score cannot see this: the wrong `s8` body reads 99.5.
- Dropping the return does **not** simply remove that instruction. `/tmp` probe:
  `void` reached retail's exact instruction count but permuted three
  callee-saved homes, because the returned web had been pinning the numbering.
  When two shapes differ only in a colouring rotation, the cheaper of the two
  (the one with matching instruction count) is not automatically forgivable:
  check whether retail shares one register between two *roles* (here the call
  argument and the inlined loop's destination pointer), which is a web-sharing
  question no return-type edit can express.

### Declaration order: real but weak, and exhausted by permutation (2026-10-25)

All 720 permutations of the seven locals of `fn_12_3A64` compile to **12
distinct objects** (so declaration order does reach the allocator), yet every
one of them scores the same 90.61% with the same 20 differing rows, and a full
5040-permutation sweep of the same body never beat it. On `fn_12_3710` the same
scan gives 6 distinct objects and one score.

So `fixup`'s declaration-order family is a genuine lever, but when it reports
`no-predicted-declaration-repair` after enumerating the orders, the residue is
*not* an ordering problem: retail is reusing one register for two roles (or
keeping one less web live), and no permutation expresses that.

### Zero-cost self-assignment barriers (`v = v;`) for coloring, inlining, and loop propagation (2026-10-26)

Implemented in `fixup_source.self_assign_barriers`:

- **User-local barrier (`v = expr; v = v;`, `fn_1_CDC8C`)**: A single-definition scalar local
  is normally folded by IRO into its downstream use, turning its value into a high-numbered
  expression temporary colored *before* IRO CSE `@` temporaries in `SelectColors`. Adding
  `v = v;` immediately after `v = expr;` prevents single-definition folding while coalescing
  the self-copy to zero instructions. The value remains in its user-local vreg (`v32..vK`),
  which is popped *after* IRO CSE `@` temporaries (`@101` in `fn_1_CDC8C` claims `f0` first).
- **Inline parameter barrier (`param = param;`, `fn_4_28FC`)**: Inside a `static inline`
  helper (`draw_marker` / `draw_marker2`), MWCC's AST inliner substitutes the caller's argument
  expression directly into uses of `param`, changing top-down expression lowering order
  (`320.0f + 2.0f * pos` vs `2.0f * pos + 320.0f`). Placing `param = param;` at the start of the
  helper body stops AST argument substitution and coalesces to zero instructions.
- **Loop-step barrier (`for (...; ...; step, v = v)`, `fn_1_22F90`)**: When `v = 0.0f;` is set
  before a `for` loop and read inside the loop without modification, `opt_propagation`
  constant-propagates `0.0f` into the loop. Appending `, v = v` to the `for` step creates a
  loop-carried reaching definition that blocks constant propagation for `v` alone without
  needing `#pragma opt_propagation off`.
- **Limit (measured on `fn_12_3A64`, 2026-10-29)**: the barrier does *not* extend a web's
  liveness to the epilogue, so it cannot substitute for a `return` when the question is a
  callee-saved *panel* rank. Every tail form - `far_z = far_z;`, `far_z = (u32)far_z;`, with
  `opt_dead_assignments`/`opt_lifetimes` off, and the same for `near_z`/`table`/`object` -
  is byte-identical to the body without it (213 words, the same 20 rows). `opt_propagation off`
  on top of a self-assign is catastrophic there (216 words, 130 rows). Use the barrier for
  single-definition folding, not for liveness.

### `extern const` read-only arrays unlock pre-RA load scheduling across stores (`fn_8006953C`, 2026-10-26)

Implemented in `fixup_source.const_array_qualifiers`:

- An unqualified `extern u16 table[];` is treated by MWCC's pre-RA scheduler as potentially
  aliasing preceding byte/halfword/word stores (`stb`, `sth`, `stw`), preventing `lhz`/`lwz`
  from being hoisted across the store. Qualifying read-only tables as `extern const u16 table[];`
  proves non-aliasing and unlocks pre-RA load scheduling across stores (`fn_8006953C`).

### `local_var_Scalarize` struct grouping and entry first-access order (`fn_1_4BD4C`, 2026-10-26)

Implemented in `fixup_source.scalarized_loop_structs`:

- Grouping unescaped loop locals into a local `struct { ... } lp;` causes MWCC's
  `local_var_Scalarize` pass to replace each member with a synthetic `@` variable numbered in
  *first-access order* (above ordinary user locals, so colored before them in `SelectColors`).
- Placing zero-cost `(void)lp.member;` statements at function entry controls the exact `@`
  numbering order without emitting instructions or requiring `#pragma opt_dead_assignments off`.

### Dual `.data` + `.bss` section bases and high-offset `.data + 0x10000` (`fn_7_520`, 2026-10-26)

Implemented in `fixup_layout.tu_section_layout`:

- When a function accesses both `.data` (including offsets `>= 0x8000` via `addis rH, rD, 1`,
  i.e. `...data.0 + 0x10000`) and `.bss` globals defined in the TU, `PPC_FindBaseRegisters`
  allocates `...data.0@ha/@l` (`v38, v39`), `...bss.0@ha/@l` (`v40, v41`), and
  `...data.0 + 0x10000` (`v42`). Defining both the `.data` and `.bss` TU objects in the unit
  gives `...data.0 + 0x10000` the highest virtual register (`r31`) while keeping `...data.0` in
  `r4` and `...bss.0` in `r3`/`r30`.

### Measured TU `.data`/`.bss` section-base reconstruction with `.fzgxpool` primers (deep40k, 2026-11-01)

Observed across 93 functions in PR #164 (`interview.c`, `cloth.c`, `sel.c`):

- **Section-base addressing in large TUs**: MWCC generates base-relative addressing for `.data` and `.bss` references using a shared TU section base register. In split single-function units, declaring globals as external symbols fails because MWCC cannot resolve base-relative offsets across translation unit boundaries.
- **Measured gap layout**: Reconstructing the retail TU's preceding objects and gaps (`fzgx_obj_...`, `fzgx_pool_gap_...`) up to the target function's accesses preserves exact member offsets. Nonzero initializers (e.g. `{1}`) keep `.data` objects in `.data` without landing in `.bss`.
- **`.fzgxpool` primer functions**: Placing primer routines (`fzgx_data_prime`, `fzgx_bss_prime`) inside `#pragma section code_type ".fzgxpool"` that touch each object sequentially via `fzgx_touch(obj)` forces MWCC to emit base-relative offsets matching retail layout. The linker (`tools/fzgx_pool.py`) strips or rebinds `.fzgxpool` at link time.

### Anonymous single-member struct wrappers for stack spill and allocator control (`fn_1_10DDE4`, 2026-11-01)

- Wrapping an otherwise scalar variable in a single-member anonymous struct (`struct { s32 value; } cols;`) forces MWCC's stack allocator and register coloring to treat the variable as an aggregate. This prevents inappropriate scalar promotions, unwanted register reuse across loop boundaries, and rotation of callee-saved homes without modifying runtime behavior or incurring extra instructions.

### Retail `.rodata` pool gap alignment via raw pool bytes (`cloth.c`, `fn_10_1A760`, 2026-11-01)

- When a function reuses literals at specific module pool offsets that are difficult to synthesize via C literals, raw retail rodata words can be declared in `.fzgxpool` using the linter-approved annotations:
  - `/* fzgx-allow: A1 retail pool bytes */` for static const u32 arrays.
  - `/* fzgx-allow: S2 pool primer sink */` for volatile keep/prime functions.
- This places retail rodata constants at exact offsets within the compilation unit while remaining fully compliant with `fzgx lint`.

### Instruction scheduling for vector/struct member stores via typed array casting (`fn_10_1A760`, 2026-11-01)

- When retail instruction scheduling loads struct/vector members in one order (e.g., `x`, `z`, `y`) and stores them in another (e.g., `y` first, then `x` and `z`), normal C assignment statements reorder stores to match declaration order. Casting through `u32 *` arrays and ordering the explicit array element copies reproduces retail's exact interleaved load/store schedule without inline assembly.



### Scalar induction coordinates, call-site `extsh`, and GX field order (`fn_3_1ADA4`, `fn_80072014`, 2026-11-06)

- **A stepped coordinate argument is `base + i`, not a second counter.** Retail
  `extsh r30, r5` straight into a callee-saved register, `addi r30, r30, 1` per iteration
  and `extsh r5, r30` at the call is the strength-reduced shadow of
  `for (i = 0; (s16)i < half; i++) f(..., top + i, ...)`. Writing `y = top; ... y++` instead
  adds an `extsh r8, r5; mr r29, r8` copy and shifts the entry schedule; 4,000+ declaration,
  statement-order, scope and pragma permutations of the two-counter body never closed the
  residual (five rows, 34/39 words), and the natural spelling matched outright. This is the
  scalar counterpart of the loop-pointer and dual-induction rules above: an unexplained
  `mr rX, rT` right after a definition of a stepped local points to an induction shadow.
- **Call-site extension follows the callee prototype, not the argument.** With an `s16`
  parameter the caller re-extends a value it computed (`extsh r5, r30`, `extsh r8, r0`); an
  `s32`/`int` parameter passes the register raw (`mr r4, r26`). Retail passing one value raw
  and another extended to the same callee means the prototype mixes the two; give the block
  its own `extern` with those types rather than adding casts.
- **`s16` parameters versus `s32` with casts.** GC/1.3.2 trusts an `s16` parameter's
  extension when forwarding it but re-extends it for arithmetic only sometimes; an `s32`
  parameter read as `(s16)p` always gives `extsh` at the use. Retail `extsh rN, rP` before a
  subtraction plus the same parameter forwarded raw is the `s32`-with-cast spelling.
- **GX register fields: put the inserted value first.** Under GC/1.3.2,
  `reg = (v << s) | (reg & ~M)` lowers as retail's `rlwinm rT, reg, 0, mask; rlwimi rT, v, s, ...`
  for every field. `(reg & ~M) | (v << s)` lets the compiler fold the first field's mask
  away when `reg` is a zero-extended byte load (`slwi; rlwimi 0,24,31`).
- **Unsolved here, measured (`fn_80072014`, 72%):** a cached `GXSetFogColor`-style setter.
  Bit operations, the `rlwinm r0; mr r10, r0` copies (`opt_lifetimes off`) and all first-block
  registers reproduce, but retail schedules `lwz gx` after the cache store of the red byte
  while every spelling tried (statement permutations, pointer views, integer-cast addresses,
  `const gx`, FIFO object forms, scheduling pragmas, compiler versions) hoists it to the start
  of the block.

### Constant propagation of `local = literal` and what blocks it (accessory.c collapse, GC/1.3.2, 2026-11-24)

Measured with about 80 probe functions and checked against the reconstructed optimizer's propagation
pass (mweppc `IroPropagate.c`, `IroVars.c`). Under `-O4,p` a local assigned a float literal is replaced
by the literal at every use, and the literal is loaded at the first use, not at the assignment. There
is no threshold on use count, number of definitions, block count, loop depth, float versus double, or
`register`. Only these stop it:
- **More than one definition reaches the use**: if/else (even with the same literal in both arms), a
  ternary, a loop-carried or one-path redefinition. The variable is then loaded at its definition, in
  definition order. The extra definition is real code: it leaves reloads in the loop, or loads that are
  not hoisted, so it cannot reproduce a single hoisted load.
- **The variable is an inline-asm operand anywhere in the function**, even on a conditional path.
- **The value comes from asm, or the address is taken and live across a call or pointer store**
  (gives a stack home). A dead or folded `&x` stops counting after the first pass.
- **The right-hand side is a copy from global data or from an address-taken local**, or a copy into a
  deeper loop. Copy chains that start from a literal collapse in the same walk.
- `#pragma opt_propagation off`.

Shapes that still propagate: declaration initializers, `register`, f64/int literals, a dead earlier
definition, unions, Vec3 or `f32[3]` members (split into scalars), `static const` objects (folded into
the pool literals), literals returned by or passed to inline helpers (old-style or prototyped), `if(1)`,
`do{}while(0)`, comma expressions, and turning off opt_common_subs, opt_lifetimes or opt_loop_invariants.

A literal folds in the front end; the same constant in a local is only propagated later, after those
folds have run. So `x * 1.0f` vanishes while `x * one` keeps the multiply (`fn_1_662D8`), and under
GC/1.3.2r a float literal passed to an `int` parameter becomes `li` while an `f32` local keeps
`lfs; fctiwz` (`fn_1_49778`). Retail's surviving trivial operation is a local, not a literal.

**Diagnostic signature:** retail loads constants in an order that differs from their store order (for
example a sphere centre loaded z, y, x but stored x, y, z), hoisted out of the loop into callee-saved
FPRs. That is an unpropagated variable. `#pragma opt_propagation off` around the function confirms it
(use it as a probe only). The accessory.c sphere family (fn_1_11A774, fn_1_11F250, fn_1_123050,
fn_1_124AD4, fn_1_1256EC, fn_1_12744C) is the worked case: no natural C was found, and the functions
landed with the kernel `vec_set_xyz` (include/psvec_set_xyz.h), whose operands are not propagated. It is
accepted as an original helper (2026-12-13): F-Zero AX's debug modules have it as a function of its own.
Its assembly body is inferred. The whole-TU `-opt nopropagation` and the compilers 1.3, 1.3.2r
and 1.2.5n were measured and are wrong for this TU (21/99 match, 57, 49 and 101 failures).

Levers from the same collapse that removed devices without new ones:
- **Write the product inline instead of a temp local** when a temp turns into an `fmr` copy or a late
  temporary: `psvec_sub_scale_add(..., k * f(r), ...)` instead of `scale = k * f(r);` (fn_1_10AD18 and
  the sphere family).
- **Pass the constant to the existing engine kernel** instead of hand-written locked-cache code:
  `mathutil_mtxA_translate_z(0.049f)` closed fn_1_10CC38 and removed its `opt_lifetimes off`.
  For open-coded locked-cache matrix work, check the existing `mathutil` kernels before adding
  a volatile, carrier or pragma. Match the address and operand order: three stores into the
  translation column can be `mtxA_set_translate`; in-place column 0/2 can be
  `translate_x`/`translate_z`. Six coli_b devices and shadowmap's `fn_1_56D4C` went this way.
  There is no `translate_y` kernel in the current tree; the tested column-1 cases stay devices.
- **A block-scope initialized local reproduces an anonymous non-const .rodata initializer**:
  `{ Word3 zero = {0, 0, 0}; g->c34 = zero; }` puts the initializer in .rodata at the retail offset and
  copies it without a stack slot. Because the object is not const, its loads stay after earlier stores
  (fn_1_10846C; no section device needed).
- **Accumulate a squared length** as `d = x*x; d += y*y; d += z*z; len = d;` instead of one expression.
  That fixed a 2-word store/fmadds order and removed `opt_common_subs off` from seven functions
  (fn_1_10AD18, fn_1_10D7D4, fn_1_1132E4, fn_1_1192D0, fn_1_11B958, fn_1_11C440, fn_1_126774).
  The cause: with CSE on, `p->x * p->x` shares one load; loading the components into locals first and
  then accumulating reproduces retail (`fn_1_2BBD0`).
- **New inline in a shared header renumbers `@N` literals** of every unit that includes it and can
  break their literal-pool maps. Put a new kernel in its own header. Any change to the declarations
  before a function (including an existing header, dropping an anonymous struct, moving a declaration)
  renumbers them too: update the unit's pool map and compare `.rodata` bytes, not only code.

## Device-removal levers (2026-11-25)

Measured on collapsed units, GC/1.3.2 unless noted. The named functions are witnesses;
the numbers describe the tested variants, not guarantees for other TUs or profiles.

- **Test an ordinary call before duplicating a same-TU body.** The original compiler can inline it
  with `-inline auto`. If the inlined copy differs, test changes to the callee's natural form and
  verify both the standalone body and its call sites (`fn_14_4008` calls `fn_14_316C`;
  `fn_1_8E728` uses `idx %= 4`).
- **A callee's form can matter only where it is inlined.** Two bodies that compile to the same
  standalone function can inline differently, and sites may disagree (`fn_1_584AC`: no single body fits
  all twelve sites).
- **Pragma state is file-scoped.** `#pragma optimization_level N` ... `reset` restores the command-line
  optimizer for every later function, which silently drops `-opt nocse` (`fn_4_C768`); an inner
  `off`/`reset` inside an outer `off` does nothing (`fn_8_704`). Read the nesting before measuring.
- **When removing a view changes code, check the definition's layout.** Some views of TU-owned
  objects are codegen-neutral. For the others, use retail access width, signedness and stride to
  distinguish a missing member from a real alternate view (`lbl_1_bss_6D848` is `s16`;
  `u8 done[4]` in `fn_1_F326C` also removed `opt_strength_reduction off`). Compare private
  record strides and offsets before unifying them (car.c `Car`/`CarBody`).
- **Typed indexing and byte stepping are different IR.** `&base[j]` and `(u8 *)base + j * K` can
  allocate differently (`fn_1_85688`), and retail's `lbzx` with the field offset folded into the scaled
  index needs the byte form (`fn_1_86A10`). Keep whichever matches; neither is a device.
- **Index the real table.** Lifter arithmetic `(i & 0xFF) << 2` against a table is `table[i]`
  (`fn_1_B4AC0`).
- **Call-site prototypes order the argument registers.** A wrong parameter type or order renumbers
  everything after it; a `&local` formed between two float arguments signals the wrong order
  (`fn_1_4CE48` is float-first, `fn_1_141A80` 60 -> 4 words).
- **A repeated-expression macro is a CSE object.** Retail computing a difference twice, or a ternary
  coalesced into a constant's FPR, is a `MIN`/`CLAMP` macro, not an if or a temp (`fn_1_508C4`).
- **Statement order sets the order of FPR temps in straight-line code**, and storing a value before
  forming the pointer to its record removes the carrier that held it (`fn_14_CC70`, `fn_13_0`).
- **Reuse the existing counter** where retail copies a zero out of a loop counter (`mr rX, rI`)
  (`fn_4_D1A8`).
- **Increments in the `for` header** (`i++, p++`) give retail's 8x unroll without
  `opt_unroll_loops off` (`fn_1_4DDC0`).
- **Keep narrow values narrow.** A `u16` mask copied into a `u32` moves its `clrlwi` (`fn_1_58994`).
- **Convert a function's pad tests together.** Mixing `PAD_BIT` with shift forms changes CSE at the
  other sites (`fn_1_9012C`).
- **Inline home order.** Frame homes are created function locals, then argument copies, then inline
  homes; same-depth inline homes in site order, deeper ones later, at descending addresses
  (`fn_1_B6B28`).
- **GC/1.3.2r pools aggregate initializers.** Three or more plain `T c = {...}` initializers in one
  function go through one `...rodata.0` base; block `static const` objects copied into the local avoid
  it outside loops, but inside a loop their loads are hoisted where retail reloads (`fn_1_139440`).
- **Compiler-version signature.** Every 1.3.x hoists a block-move tail `lhz`; 2.0-2.6 keep
  `lwz; stw; lhz; sth` (`fn_1_141A80`). No spelling changes it.

**Measured dead ends** (do not retry without a new idea):
- The tested shift, mask and rotate forms did not recover retail's `rlwnm` in GC/1.3.2 or
  2.x (`fn_1_635BC`; 20 forms over objput's 14 sites). Try the existing bit helper where
  the TU has one, and verify whether it matches before assuming a device is necessary.
- A 0.0f/1.0f literal that retail loads at its definition, ahead of neighbouring loads, needs
  `opt_dead_assignments off`; no store order, chain or helper moves it (`fn_1_14DE8`).
- FPR numbering of copy-propagated scalars ignores declaration and copy order (`fn_1_892FC`, 800
  permutations).
- A constant retail keeps as one low-numbered web cannot be protected from propagation by `const`,
  `static const`, type or placement (`fn_1_147508`).
- A volatile snapshot read: every non-volatile spelling moves the load (`fn_1_48D80`, `fn_1_53830`).
- Spelling one field two ways, or casting at one site, can match but is itself a device; not taken
  (`fn_1_D47F0`).

## `.bss` and literal order without primers (2026-12-01, Sofdec)

- `s32 a = 0;` is emitted to `.bss` at its definition, in definition order, ahead of the tentative definitions (first-access order).
- A `static` function that MWCC inlines everywhere is still emitted and later stripped by mwld; its literals and first accesses keep their place.
  Look for a missing static helper before adding a primer, and list it in the module's `strip_allow.txt`.
- A `const` pointer parameter lets the scheduler move loads past stores; drop it before trying another compiler version.

Evidence: `docs/history/TU_COLLAPSE.md`, "Sofdec has one compiler profile".

## `-inline auto,deferred` (2026-12-01, CRI MWPLY)

- Signs of it: a function contains the inlined body of one that is later in `.text`; assert or error numbers fall as addresses rise.
- MWCC compiles the last function of the file first: write the file in the opposite order of `.text`. Strings and other literals are in compile
  order (from the first use in the last function), initialized `.data`/`.rodata` objects are in definition order, and tentative `.bss`
  definitions are in the opposite of definition order.
- A `#pragma dont_inline on` region acts on the functions defined in it (they are not expanded elsewhere), not on the calls in it.
- The register order of a whole function can depend on a helper nested in an inlined helper: splitting the arena branch out of
  `mwsfcre_Malloc` gave `fn_12_36208` (68 register words) with no pragma. `const` removed from a helper's pointer parameter gave `fn_12_3B2EC`;
  an untyped (`void *`) parameter copied to a typed local gave the extra `mr` of every inlined copy of `mwSfdDestroy` and `mwPlyStartSub`.
- A helper that returns the switch result (`mwl_convFrmStruct`) replaces a one-field struct carrier.

Evidence: `docs/history/TU_COLLAPSE.md`, "CRI MWPLY uses deferred inlining".

## More on `-inline auto,deferred` (2026-12-01, CRI SFD core)

- `-inline auto` judges a callee by the statements it has in the source. If a helper is factored out of a function that retail calls, the function can
  become small enough to be inlined: write it in full. If retail has it inlined, factor more.
- A value that retail loads again in a join needs no volatile view if the source fetches the structure again there (`handle->seek_state.work`, `fn_12_2D008`).
- A `volatile` member, for a field that another context writes, replaces `opt_propagation off` (`fn_12_2E490`, `fn_12_2EAC4`).
- A `long` index keeps the `cmpwi 32; bge` guard of an unrolled loop of known length.
- `return a < b ? a : a - b` in an inlined helper gave the registers of `fn_12_2CF20`; the same choice written with an `if` differs in 6 words.
- An inlined `(float)x` helper moves the conversion constant ahead of the literal of the statement that calls it.
- An address that is passed to an inline helper (`&handle->buffers[i].work.ring.pts_queue`) folds into each load; the same address in a local does not.
- A loop over two pointers, with one of them used after the loop: declare the loop pointer first (`fn_12_2F63C`, no `opt_propagation off`).

Evidence: `docs/history/TU_COLLAPSE.md`, "The SFD core uses deferred inlining too".

## Array elements of a handle (2026-12-01, CRI sfd_buf/sfd_con)

- `T *items = handle->items; T *item = &items[i];` (two steps) computes `handle + i * size` and folds the array's offset into each displacement; `item = &handle->items[i]`
  in one step adds the offset first. The two-step form replaces "shifted handle" casts (`sfd_buf.c`, nine functions).
- `data = &data[n + 1]` gives `add data, n, data; addi data, data, 1` (the order that `data += n` does not give) with no integer cast.
- A difference that is used several times (`first - data`) can be left as an expression: as a named local it takes another register, and the whole permutation moves (`fn_12_2396C`, 32 words).
- A pointer local to a static structure is folded away if it is passed to an inlined helper, and kept if the helper's code is in the same function.
- A word-by-word score must add the difference in size: a wrapper that was not inlined scored 6 on a 0x324-byte function.

Evidence: `docs/history/TU_COLLAPSE.md`, "sfd_buf, sfd_con and sfd_mps build whole".

## `.rodata` that retail does not pool (2026-12-02)

- A file that defines an `extern inline` (or `inline`) function with a function-local `static const` object, used or not, gets a weak object at the start of `.rodata`, and MWCC then loads every
  literal, string and constant of that section by itself. `.data` and `.bss` are still addressed off one base. `static inline`, a non-`const` local or a later definition of the function has no effect.
- MSL's `math.h` has such a function (`sqrtf`). So unpooled `.rodata` with pooled `.bss`/`.data` means that the file includes `<math.h>` (`include/msl/math.h`); it is not `-pool off`, an optimizer pragma
  or a set of external constants. The weak names (`_half$localstatic3$sqrtf`, `_three$localstatic4$sqrtf`) go in the module's `strip_allow.txt`.
- Test: compile the file with the header; `-pool off` gives the same `.rodata` code but changes `.bss`/`.data` too.
- An `s64` to `double` cast calls `__cvt_sll_dbl`; an explicit call in lifted code is that cast. `__div2i` is a 64-bit division.
- A value that is assigned from a ternary in an inlined helper (`return a > b ? a - 1 : a;`) takes another register than the same choice with two returns (`fn_12_2FE60`).

Evidence: `docs/history/TU_COLLAPSE.md`, "sfd_adxt, sfd_tst and dct_ac build whole".

## `-inline auto` budgets and the saved-copy layout (GC/1.3.2, 2026-12-11, phys.c)

Measured with probe compiles under the main_rel flags (`-O4,p -inline auto`):

- **A function that is an auto-inline candidate is compiled from its saved copy.** Its block layout keeps
  unmerged branch chains (the loop preheader placed after the loop, reached by `b` hops). A function that is
  not a candidate (`#pragma auto_inline off` or `dont_inline on` at its definition, or over the size cap)
  gets the straight layout. So a retail function with the chained layout was a candidate, whether or not
  its callers inlined it (`fn_1_E1934`).
- **Callee cap:** a small loop function stops being auto-inlined at about 19 extra call statements. Dead code
  inside the callee (`if (0) { ... }`) counts toward the cap.
- **Caller budget:** about 7000 units by default (`#pragma inline_max_total_size(N)` sets it; one `h(i);`
  statement is about 3 units). Dead code in the caller does not count. Over budget, statement-bodied callees
  are dropped and expression-bodied helpers (a single `return` expression) still inline. The order is not the
  callee size or definition order: in phys.c `fn_1_E1934` is always kept before a smaller explicit
  `inline` cross-product helper.
- `#pragma auto_inline off` is read at the callee's definition; placed before a caller it does nothing.
  `#pragma dont_inline on` before a caller turns off all inlining, explicit `inline` included.
  `inline_max_auto_size` is ignored, `inline_depth`/`inline_bottom_up` do not single out one callee, and
  1.3.2 rejects `__declspec(noinline)` and `__attribute__((noinline))`.
- A call through a local function pointer (`void (*f)(...) = g; f(...);`) is propagated back to a direct `bl`
  after the inliner has run, so `g` stays a call. In a loop the pointer can instead be hoisted into a
  callee-saved register and the call becomes `bctrl`. A cast in the call expression (`((T)g)(...)`) is always
  `bctrl`.
- Float arguments: a non-prototype call with `320.0f` still becomes an `lfd` of a double literal. Retail's `lfs`
  of `f32` pool entries for a callee that converts with `fctiwz f1` means the callee's parameters are `f32`
  (its own code is the same for `f32` and `f64` parameters: `fn_1_E87A4`).
- Argument extension follows the prototype: `int` into `u16` gets `clrlwi`, `u16` into `s16` gets `extsh`, and
  `s16` locals into an `(s16, s16)` prototype pass raw. A raw `mr` of a parameter into a call means the
  parameter's type equals the callee's (`fn_1_E4A38`'s are `s16`, not the header's `u16`).

Evidence: `docs/history/TU_COLLAPSE.md`, "phys.c is one unit that owns its data".

Also measured while installing phys.c as one unit:

- **An unused initialized aggregate local still emits its `.rodata` image** and leaves the code unchanged.
  An image that no code reads, in the middle of a function's literals, is a dead local of that function.
  This is not a device.
- **A block-scope `extern` at the call site keeps a direct `bl`** to a same-TU auto-inline candidate. The
  inliner does not see through the redeclaration. It is a device: retail's call was probably a plain call
  that the budget kept.
- **The callee's declaration in the caller steers register allocation.** Pointer and return types change
  how the result web is numbered (`fn_1_E3C38`: `CarBody *` and `s8` results, not the defining TU's
  `void *` and `u8`).
- **A compound-literal assignment `v = (Vec3){...}` keeps the image copy at its use**, where a
  declaration-time initializer moves it to the declaration.

## Laws measured 2026-12-12 (overnight device campaign)

Measured with probe compiles and allocator captures (waves 10-12). The optimizer rules were read from the recovered
GC 2.x compiler source (`IrOptimizer.c`, `IroPropagate.c`, `IROUseDef.c`, `CodeGen.c`). `coli.c`, `car.c` and
`sprite.c` compile the same under GC/2.0, 1.3.2 and 2.5 apart from the pragma-dependent functions, so the rules
hold for the versions we use. Evidence is per function, as rows differing from retail.

### Which pass forwards a single-use local (w11aq)

- **The IRO pipeline at -O4 runs two passes.** Each pass is: scalarize members, constant/copy propagation,
  expression propagation, use-def (dead stores), fold, (pass 0 only) loop invariants, copy propagation, CSE,
  then a cleanup loop. **Expression propagation runs only at the start of each pass**; the later loops only copy
  and constant propagate. `opt_propagation`, `opt_common_subs` and `opt_dead_assignments` switch these IRO steps.
  The PCode optimizer (value numbering, code motion) ignores them.
- **Constants** (`x = 4.0f`) are forwarded to every use on all paths. Only a redefinition, a join of two defs,
  `volatile` or an unordered def in the use's own statement blocks it. Loop depth, call count and use count do not.
- **Plain copies** (`x = y`) are forwarded globally only when `y` has the identical type (any conversion makes the
  right side an expression), is not volatile, is not a global or address-taken local while `x` is a register
  local, and is not redefined before the use.
- **Expressions** (`x = E`) are forwarded only inside one flow node, and only when `x` has exactly one use after
  the def, no use in another node is reached, nothing between kills `E`, and `E` has no call, assignment or
  volatile access. An operand-valued `E` (an address, a symbol) skips the use-count test and is forwarded to every
  use in the node. Any indirect store, call or storing asm instruction kills every pointer load.
- **What forwarding leaves behind:**
  - With dead assignments on, `x = E` is deleted and `E` is lowered at the use into a codegen temp. That temp has
    the highest vreg and is coloured first.
  - With dead assignments off and CSE off, the dead def stays and PCode value numbering merges the forwarded copy
    into `x`'s def. The value stays in `x`'s named web, which is retail's look.
  - With dead assignments off and CSE on, IRO CSE makes a temp `@N = E`. That web sits above every named local
    and below every inline object.
- **Consequence:** in straight-line code a single-use load local `x = p->f; ... use(x)` is always forwarded,
  unless `x` is read twice in the node or in another reached node, or an indirect store, call or storing asm sits
  between def and use. Retail's interleaved straight-line schedules in phys `fn_1_DEDC4`/`DFBBC`/`DF6AC`/`E07B8`,
  coli `16BA0`/`16E68`/`210A8`/`216F0` and car `892FC` have none of these. Their named-web colouring is reachable
  by switching the pass off, or by an embedded assignment whose value is used (`db = px * (n2x = sb->unk_28.x)`:
  `fn_1_892FC` 16 rows -> 0), and only where dead assignments stay off, since a reffed dead store is deleted.
  The embedded assignment writes a variable that is never read, so it is a steering construct, not a fix.
  Measured on `fn_1_892FC`: moving the loads above the `psvec_set` kernel 32 rows, reusing one variable 47.
  `fn_1_16BA0` with the reffed form and dead assignments on: 32, unchanged.
- **`register`** changes none of these passes. Address-taken locals are not expression-forwarded but keep a stack
  home, so they are not a lever.
- **Late blockers do not count.** Forwarding is decided at the two expression-propagation points. A blocker that
  disappears after that (a branch folded away in the cleanup loop) leaves the local named. That is the only way a
  dead `bl` survives, as in coli `163BC`: the dead arm must only become constant during the IRO loop, not at
  parse time (`if (1)` and an inline helper with a constant argument fold earlier).
- **An inline asm instruction with side effects turns the whole IRO optimizer off for the function**
  (`DisableDueToAsm`): `sync`, `isync`, `eieio`, the `dcb*`/`icbi` family, `mtmsr`, `mtfsf`/`mtfsb*`, `tw`/`twi`,
  `sc`, `nop`, `lswi`/`lswx`, `tlb*`, and asm branches with unmodelled flow. That is propagation, CSE, dead stores,
  lifetime splitting and loop optimizations at once. Before calling a multi-pragma function a device, check
  whether retail holds such an instruction.

### The vreg numbering ladder (w11aq, with w11w, w11aj and cap1)

Virtual registers are numbered lowest first, and the highest are coloured first:

    args < named locals (last declared lowest) < split-lifetime ranges < pass-1 CSE < pass-1 scalarized
         < pass-0 CSE/loop temps < pass-0 scalarized < inline objects (deepest and latest lowest) < codegen temps

Every local, user or compiler-made, is prepended to the list, so the last one created gets the lowest number.
This one ladder is the source of "the first declared local is highest", "inline locals sit above CSE temps" and
the two laws below.

- **Inline nesting depth orders inline objects (w11w, `fn_1_DE180`).** Inline parameter and local objects are
  numbered in reverse creation order, and expansion goes level by level, so an object two inline levels down is
  created after every object one level down. Deeper means a lower vreg and a later (lower callee-saved)
  colour. Evidence: with `-1.0f`, `side_scale` and damping all at inline depth 1, `-1.0f` took f31 (12-18 rows).
  A `flip()` helper called from a `side()` helper (depth 3 for `-1.0f`, depth 2 for `side_scale * s`, depth 1
  for the damping) gives f31/f30/f29 as in retail: 0 rows. **Lever:** a constant or expression fed to an asm
  kernel is coloured too early: move its call one inline level deeper, into a helper the code could plausibly
  have. Too late: move it shallower or into a declared local.
- **A common subexpression of a declared copy is coloured last among inline locals (w11aj,
  `fn_1_A0D7C`, 56 rows -> 0).** Write `len_bin = info.length;` and use `(len_bin + 31) & ~31` at both uses.
  The rounded value becomes a pass CSE temp, below every inline object, so it takes r27 after the paths take
  r28. A nested inline `round()` also lowers it (registers right) but moves the expression out of the call's
  argument list and un-folds a global load in that call (70 rows). `len_bin = (len_bin + 31) & ~31` in the
  call: 60 rows. Recomputing `(info.length + 31) & ~31` at both uses: 152.
- **A struct delta built first, then read back, orders unnamed temps (w11ae, `fn_1_6AF70`, 4 rows -> 0).**
  Unnamed minuend temps are numbered in statement order, so the first-written delta is coloured first. Write
  `delta.x = a - b; delta.y = ...; delta.z = ...;` and then `dx = delta.x` etc. Store-forwarding turns the reads
  into registers and the colours match. Declaring `dx`, `dy`, `dz` in the other order moves the temps but then
  swaps dx/dy (6 rows).
- **A chain through a call's argument or result is pinned to the argument register (w11ae, `fn_1_6B8A4`, 6 rows
  -> 0).** A value that is also the argument or result of a call, and chains through it, is pinned to f1, which
  can block another web from f1. Give the chain its own local and use the operand order retail has
  (`vel.z + chain`, not `chain + vel.z`: 1 row).

### Kernel parameters, lifetimes and constant bases (w11x)

- **An inline asm kernel's parameter types must equal the argument types exactly, or the lifetime splits.**
  `IRO_SplitLifetimes` skips any local that is read or written by an asm statement. A plain-variable argument is
  copy-propagated into the asm operand only if the types are identical. With `const void *` parameters the
  inline-argument copy is a conversion, so it is not propagated, and the walker is an ordinary local that gets
  split. Retail kept the walker in one callee-saved register across two loops. Evidence: coli `fn_1_14F18` and
  `fn_1_15248` (`opt_lifetimes off` removed) with `include/psvec_sub_vec3.h`, whose parameters are `Vec3 *`.
  `const Vec3 *` is still a conversion (68 and 24 rows). **Lever:** any `opt_lifetimes off` where retail holds a
  pointer or walker in one register across loops and passes it to a `psvec_*` or `mathutil_*` kernel: use a
  kernel whose parameter type matches the argument.
- **A constant base that is an asm operand stays one web.** Propagation forwards the constant into a late
  temp (r5 for `fn_1_18784`, retail's base is the low web in r6). Putting the base in the asm
  (`include/mathutil_mtxA_get_translate_vec.h`, with the merge in the same asm) keeps it one web, with the ternary
  `p = cond ? &probes[total] : NULL` (4 rows without).

### `.rodata` objects and literal pools (w11z, w10c)

- **A `.rodata` aggregate that is only copied whole is a block-scope initializer, not a named object (w11z, car
  `fn_1_862D4`, `fn_1_8658C`).** `Vec3 zero = {0.0f, 0.0f, 0.0f}; *out = zero;` in the fallback branch emits the
  anonymous initializer at the retail offset and copies it with retail's `lwz r3,0 / lwz r0,4` order, replacing
  `__declspec(section ".rodata") static Vec3`. At function scope it is copied to the stack first (67 rows).
- **Retail data that is a run of 4-aligned strings in first-use order is the TU's function literal pool (w10c,
  interview `.data` 0x63E50..0x64164).** Write the strings as real literals in the function bodies. MWCC emits the
  pool in retail order and addresses it from the single `.data` base register, so base-offset views like
  `(u8 *)&lbl_data_0 + 0x60000` disappear. Built `.data` was byte-identical (0 differing bytes of 0x6455E).
  Two tables that look like one array may be two objects: `lbl_17_data_62C34[84]` was `s16[42]` at 62C34 and 62C88,
  and indexing them separately matched `fn_17_66C0`, `6B2C` and `6D60` with no pragma.
- **A literal-order placeholder can come from stripped code (w11z, car `3A50`).** MWCC creates literals in text
  order, including local aggregate initializers. `fn_1_80294` reads its own `100.0f` through the pool base, but its
  `ids[6]` initializer is read first, so the `100.0f` must have been created by earlier text in the original that
  the link dropped, or by code optimized away. Rewriting the body cannot reorder it. The placeholder stays,
  recorded as an unknown retail object.
- **The `degree >= 29` early-claim rule (w11z, car `fn_1_8DBB0`).** A web whose interference degree is at least
  K=29 stays out of the early simplify sweeps and is coloured among the first callee-saved claims. A
  redundant-looking tail cast `lod = (u32)got` keeps `got` live past the row-index computation, which gives the
  web degree 30 (r26). Without it, `lod = got` is removed as a redundant copy (58 rows). Forms that keep `got`
  live naturally have degree 29 and colour late (r23, 53-61 rows).

### Zeros, blocks and the scheduler (w11af, w11ah)

- **A non-literal zero survives where `x + 0.0f` folds (w11af, font `fn_1_4A0D8` J, 110 -> 64 rows).** A literal
  `+ 0.0f` folds in the front end. A zero that is not a literal at parse time survives to emit `fadds u, prod, 0`:
  an `f32` local set to `0.0f`, an `s32` local set to 0, an inline returning `0.0f`. Retail's `fadds` is the
  evidence that the original had such a zero. Operand order: a zero that becomes constant only after propagation
  is placed first when `u` is a temp, and second (`prod, zero`) when `u` is a declared local. A declared `cell_w`
  numbered below `u` (declared after it, assigned after `u = font->cell_w * col`) gives the last colour: 0 rows.
- **`newstatement()` splits a basic block after 100 PCodes, counted at codegen (w11ah, sprite `fn_1_5233C`
  P).** At each statement start, if the current block has more than 100 PCodes, codegen opens a new block. The
  count is taken before the PCode optimizer, so it includes the per-store `lis` that CSE later removes. The
  scheduler works one block at a time (`schedule_factor` 2, and again after allocation), so an instruction with
  no dependences (`li r0,0`, call-argument `li`, an alpha `stb`) can move up only to the start of its own
  block. **Lever:** when retail's late-schedule instructions sit at a different statement than ours, the block
  split lands elsewhere. A direct `GXWGFifo.f32 = x` costs 2 PCodes (split at v7). A store through a pointer local
  that is not propagated costs 1 (split at v11). A non-zero `&arg1[k]` pointer costs one `addi` each that is later
  folded away. `fifo = &GXWGFifo` is forwarded into every use in its node, whatever the use count. A cast
  `(volatile f32 *)&GXWGFifo` is not forwarded. Inline argument copies add no PCodes. Residue after this: 20
  lines. Not landed, because the FIFO cast and the per-vertex pointer would be devices.

### Capture addresses for GC/2.0 (w11an)

The allocator capture works for GC/2.0 (`bg_win_c` J: replay colours 1363/1363, simplify 1361/1363). The
addresses were byte-pattern matched from the GC/2.5 functions and their data references; every pattern matched one
place. Layouts are the same as 1.3.2 and 2.5. The GC/2.5 profile (`wsl_cap.py`) is not on this branch, so the
profile entry is recorded here for whoever adds it:

    "GC/2.0": CLASS_BYTE=0x5EA299, COUNTS=0x5E9B04, AVAIL=0x5E9800, GRAPH=0x5E9858, BLOCKS=0x5E9838,
              OPTAB=0x5BFF48, ALLOC=0x508680, SELECT=0x508900, FINAL=0x434078

## The Japanese C library is built at `-O0` (2026-12-12, lane r14c)

USA and PAL build the Metrowerks C library (MSL) with GC/2.6 `-O4,p -inline auto,deferred -use_lmw_stmw on`. Japan
builds the same sources with `-O0,p -opt schedule,peephole -inline off,deferred -use_lmw_stmw on`. All 28 units
match in all three regions from one source, so this is the library's build setting and not a per-file choice.
The floating-point library (`e_acos.c`, `e_pow.c`, `math_api.c`) and `global_destructor_chain.c` are other
libraries and are optimized in Japan too.

Evidence in the Japanese code:

- Parameters and locals whose address is taken are reloaded after every store, and globals are read again straight
  after they are written. No expression is shared between statements.
- A local that is initialized and never read still gets its store (`zero` in `strncpy`).
- The small functions that USA inlines (`isdigit`, `__init_uart_console`, `__exit`, `FixBlock_construct`,
  `get_malloc_pool`, ...) are real functions, and they sit in exactly reversed source order (`deferred`).
- Both passes named in `-opt` are needed: with scheduling and peephole off, or with `-O4,p`, the sampled files
  (arith, ctype, alloc, file_io, string, strtoul, rand) do not match in Japan; `-O4,p` gives the USA sizes.

What decides registers and instructions at this setting:

- Saved registers go by use count. Equal counts go by declaration order, first declared highest.
- An assignment used as a condition or an argument differs from the same assignment as a statement:
  `if ((c = *++p) == '%')`, `(proc = file->proc) != 0`, `for (i = 0, p = q; ...)`.
- `a = b = c = 0` is evaluated right to left, and each copy comes from the inner result. The order is visible:
  `count = value = *chars_scanned = 0` is the only order that fits `__strtoull`.
- A postfix `++` inside a comma list saves the old value on the stack; a prefix `++` does not.
- A macro that writes two fields as one comma expression keeps its zero in a saved register. As two statements it
  uses a volatile one (`FixSubBlock_construct`).
- `x | 2 | 1` stays two instructions; the compiler does not fold it into `x | 3`.
- A copy that is never needed still costs a saved register (`result = __flush_buffer()`,
  `(position = ftell(file)) < 0` with an unsigned `position`).
- `static` functions are emitted in source position. `static inline` ones are emitted after their first user.

Use this build to check a shared library source. At `-O0` the compiler keeps nearly every choice of the source,
so a form that matches both here and at `-O4,p` is close to the original text.

## Parameter order is decided by the callers (2026-12-13, lane e24b, GC/1.3.2)

Integer and float arguments travel in separate registers, so a function that only passes its parameters on compiles the
same for `(s32 n, T *p, f32 t)` and `(f32 t, s32 n, T *p)`. The order still shows at the calls: it is the order in which
MWCC creates the argument loads, and the scheduler keeps it where nothing else decides. `fn_1_9E14C` was defined with the
time last. With the time first every caller is exact, and two need it: phys.c `fn_1_E2DCC` (12 rows) and operation.c
`fn_8_B380` (8 rows, hidden until then by two pointers to the curve table).

- `fn_1_9E194` (the curve's slope) is the same case: coli.c `fn_1_1C0D0` needs the time first (2 rows), phys.c fits both.
- When a near-miss is a few swapped argument loads before a call, change the order of the callee's parameters first.
- It explains argument loads only. A sweep over every mixed callee and inline helper of ten marked near-misses (and over
  pairs of them) brought none of them closer: about 1,600 variants.
- Two inline helpers that differ only in how they read one value are one helper that takes the value as an argument
  (interview.c `fn_17_50F0`: the table's count, read through the slot for one object and through the object for others).
- A `(s16)` at every use of a result means the callee returns s16 and the result is an s16 local. With an s32 prototype
  MWCC needs the casts (profile.c `fn_16_1F1C`, `fn_16_23A8`, `fn_16_14D4`).
- A loop over `(&array[1])[i]` means the first record is a member of its own (profile.c: one pilot, three partners).

## Source shapes read from F-Zero AX's debug modules (2026-12-13, lane x25a)

The `fzD.*.rel` modules of F-Zero AX (disc GFZJ8P Rev C) are barely optimized, so they show the statements, the
locals and the helper calls of functions GX shares. AX is evidence only: the C is written for GX, and it stays only
if GX's own bytes ask for it.

- Array slots held in locals. `second = 2; third = second + 1;` and `slots[third]` makes GC/2.5 take the address of
  `slots` again for the third slot, while `slots[3]` reuses the register (interview.c `fn_17_3E08`).
- A clamp macro evaluates its value more than once. `CLAMP(x - 2.0f, 1.5f, 2.0f)` creates 1.5f before 2.0f in the
  pool; with the difference in a local, or with an inline clamp helper, 2.0f comes first (spline_b.c `fn_1_F5D94`).
- `.bss` order. A definition with a zero initializer takes its place where it stands in the file. One without takes
  it at its first use. A variable out of first-use order needs an initializer, not a stripped function
  (customize.c `lbl_3_bss_20840`).
- `vec_set_xyz` (`include/psvec_set_xyz.h`) is an original helper: three debug modules have it as a function.
- `FLAG_BIT` (`include/game/flag_bit.h`) is an original macro: the debug modules test single bits with a one-bit
  rlwinm and compare the result as signed. Its name is ours.
- A section base that needs a carrier can mean a wrong file boundary. face.c fn_1_D19B8 read its strings from a base owned
  by two data units. The function before face.c, then in enemy_ctrl_c.c, used the same base, and all its strings in `.data`
  order: it was face.c's loader. With it and the `.data` in face.c every string is a literal and the base appears unasked.
  The reverse holds too: fn_1_D2FC0 has a base of its own, so the file ended before it.
- `FLAG_CLEAR` (same header) is inferred, not an accepted original. `word &= ~MASK` is the normal spelling. The
  macro is for the sites where retail loads the pointer again between the read and the store (the three
  name_entry.c files), or uses rlwinm although the mask constant is in a register (coli.c `coli_test_cylinder_road`). Each use
  needs a ruling. F-Zero AX has the same reload in its name entry code; that supports the macro but does not
  prove it.

## Two levers found with F-Zero AX at hand (2026-12-13, lane d20a, GC/2.0 and GC/2.5)

- A parameter that points to const lets the scheduler move its loads past volatile stores. font.c `fn_1_48D80` reads
  `sprite->flags` after the last FIFO write in the source; retail has the load before the second one. With
  `const T *sprite` that is what MWCC does. A const cast at the read, a const local copy, a const member and
  `__restrict` do not do it.
- A call through a function-pointer cast, `((T)fn_1_86254)(x)`, makes one more register candidate than the plain call,
  and leaves no instruction. In a function with many long-lived locals that alone can change which local gets which
  saved register (bg_win_c.c `fn_1_15C6C0`, 123 rows). Declare the function and call it plainly before anything else.
  Do not keep a variable that two unrelated blocks share only because a pragma needed it.

## Two more levers from the near-miss pass (2026-12-13, lane n28, GC/1.3.2 and GC/2.5)

- `char *p = buf;` with `buf` a local array is folded to `addi r3,r1,off` at each use only inside one basic block. Any
  block boundary between the definition and the use keeps `p` in a register, even when the branch that made the boundary is
  deleted later: `if (c) goto next; next:`, `while (1) { ...; break; }` and a one-iteration `for` all do it and leave no
  instruction. `do { } while (0)`, `if (1)`, an empty `if (c) { }` and inline functions do not. That is what retail shows in
  sel_static_disp.c `sels_disp_own_player_name`: there it is a switch on a local that holds a constant.
- Look for `extern` declarations inside functions that disagree with the definition. sasnd_voice.c declared `SndCalcSlotVolume` as
  `s32 (..., u32, ...)` in two callers and defined it as `s16 (..., u8, ...)`; with the one true prototype the callers also
  need no `(s16)` re-assignment of the result.
- Spill choice, GC/1.3.2: copies merged before colouring still count as neighbours. A callee whose result is assigned
  without a conversion gives each value live across the call one more of them than a callee whose result needs `extsh`.

## Literal and aggregate shapes from the merged selection display (2026-12-14, GC/2.5)

Measured while `custom_memcard_b.c` and `sel_static_disp.c` became one compilation (`docs/history/TU_COLLAPSE.md`, "sel_static_disp.c
absorbs custom_memcard_b.c"). Each was checked against retail in the whole TU.

- `x = x * K` with a literal `K` compiles as `fmuls fD, fK, fX`; `x *= K` keeps retail's `fmuls fD, fX, fK`. 24 statements
  in the TU needed the compound form.
- `pulse / 2.0f` matches where `pulse * 0.5f` does not: the division is folded to a multiply by 0.5 but keeps its
  operand order and creates no new pool word.
- A 4-byte colour that retail repeats in `.rodata`, one copy per function, is an aggregate initializer: `GXColor c =
  {..}` as a local. A `static const` scalar of the same bytes folds into `li/lis`, and a `static const` object is
  shared and scheduled once.
- A local aggregate initializer declared inside a loop body (`GXColor hi = {..}` or a block-local `ButtonLabels tab =
  {..}`) reproduces retail's copy in every iteration and its scheduling. Hoisted out of the loop it is copied once.
- When retail converts a float constant at run time (`fctiwz`, `__cvt_fp2unsigned`, an unfolded `x * 1.0f` or
  `x * 0.0f`), the source held the constant in a named `f32` local. The front end folds only literal expressions.
- An `f32` variable passed to a `double` parameter loads with `lfs`; the literal `4.0f` in the same place becomes an
  `lfd` of a double constant (`pow(v, 1.5)` in `fn_1_133E04`).
- `limit = c ? 0.0f : 20.0f;` lets the 0.0 share one register with other zero stores in the loop, where `if (c) limit =
  0.0f; else limit = 20.0f;` gives the limit its own web. Two loops of `fn_1_133E04` matched only with the ternary.
- A regional value that a data unit used to provide as a named object (`rgn_lbl_1_rodata_8EF0`) is a literal once the
  TU owns its `.rodata`: PAL's `308.0f`, `18.0f` and `0.8333333f` then fall at retail's pool offsets.

## What a dead statement really changes: four laws of the optimizer's pass order (2026-12-14, GC/1.3.2)

Found while looking for the cause of the dead-store devices. Read from the recovered MWCC source and measured with an
instrumented native build that logs every instruction it deletes or inserts, with the phase. That build is for
diagnosis only; every result was then checked with the real GC/1.3.2 on the function named.

### A block is scheduled twice only if an instruction left or entered it in between

`-O4` schedules each block before register colouring and once more at the end. The second pass skips a block that
still carries the first pass's mark. Deleting an instruction or inserting one before or after another clears the mark;
appending to the end of a block does not; a block of one or two instructions is never scheduled. So the second schedule,
the one that sees physical registers, runs only where something changed after the first.

- What changes a block on its own: a copy to or from an argument or result register that colouring merges, a copy
  between two temporaries (`?:`, an inline function's return value), a narrowing `rlwinm/extsb/extsh` before a narrow
  store, an `addi` folded into a displacement by the last peephole pass (a float literal's `lis/addi/lfs`, when the two
  registers agree), `cmpwi` folded into a record form, and a load or extension that value numbering removes after
  colouring.
- A bare expression statement without effect never reaches the back end. A dead inline-assembly result does.
- Sign in retail: two instructions in an order that the first schedule cannot give (both values are loaded before
  either is used, so they have different registers, and the final order still interleaves them), or the reverse.
  car.c `car_update_progress` is the first case: retail scheduled the block of the first distance twice. Its distance helper
  supplies the deleted instruction: `if (!out_pos) return 0.0f;` with the address of a local (next rule).
- Forcing the second schedule in the instrumented build shows at once whether this is the cause; it is not a way to
  find the statement.

### `!p` on an inlined pointer parameter folds late

If a static function is inlined and the argument is the address of a local, MWCC (GC/2.5) folds `if (!p)` only after
its dead-code passes. The branch goes, but it leaves a trace: an instruction that only the first schedule sees, or an
empty arm (`bge +8; b`) that is not turned round. `p == NULL`, `p != NULL` and `if (p)` keep the compare in the code. A
float parameter tested for truth (`if (f)`) with a constant argument also folds late. Many bodies leave the same trace,
so the trace shows that something was folded, not what.

### A loop constant in the lowest saved FPR: `vec_set_xyz` in the loop

In coli_b.c `car_phys_reset` retail keeps the loop's `0.0f` in f22, which the matrix kernels also use. Three plain stores
to `corner->force` give f31 (22 lines). `vec_set_xyz` there gives 0; on `sub->push` alone, still 22. The function's other
vector clears match either way. F-Zero AX shows inline stores and no call, which an expanded helper would also leave.

### One more copy propagation, if constant propagation changed anything

After the loop transformations MWCC forwards copies once. It cannot forward a parameter copy `mr vreg, rN` while one of
the vreg's uses is itself a copy, and the counted-loop conversion makes such a use (`mr tmp, count`). A second
forwarding pass runs only if the constant-propagation pass in between changed something, or if late value numbering
removed something. What counts as a change: a copy of a register set by `li`; an `rlwinm` mask of a value that `lbz` or
`lhz` loaded, or that has the same mask already; `extsb/extsh` of a value loaded by `lha` or already extended; **`frsp`
of a value made by a single-precision instruction**; `addi x, y, 0`; `add/or/subf` with an `li` operand.

- Sign in retail: a parameter is used from its argument register in the entry block, although a loop counter is set
  from it.
- Solved without a trigger (2026-12-24): `spline_squad_eval` counts its keys with `i` and carries the key found in a
  second variable, `for (i = 0, index = 0; i < count; i++, index++)`. The loop converts to `mtctr` on `i`, the dead
  counter disappears, and `li index, 0` follows the copy of the array pointer. With one variable doing both jobs the
  two rows are swapped, and only an unrelated `f64` local (now removed) turned them round. When a counted loop's
  entry rows are out of order, try a second induction variable before anything else.

### The same conversion twice is removed in the source-level optimizer, two different ones are not

`s8 -> s32` twice (also through another `s32` variable) is one conversion. `s8 -> s16` and `s8 -> s32` of the same
value are two; so are `s8 -> s32` and `s8 -> u32`. The second `extsb` keeps the narrow value live until then, across
calls if there are any, and is deleted after colouring because the target register already holds the value.

- Sign in retail: a narrow value sits in a saved register across calls and nothing visible uses it afterwards.
- car.c `fn_1_8DBB0`: the helper's `s8` result is kept across three calls. The level it is copied to is `s16` (as
  `Car.lod` is) and the loop counter is set from the result after the calls. With an `s32` level the result dies
  before the calls (62 rows).

### No source-level optimization in a function that contains mtfsf

MWCC's source-level optimizer (dead assignments, propagation, common subexpressions, loop unrolling and strength
reduction, lifetime splitting) is switched off for a whole function when any inline-assembly statement in it, after
inlining, is one of the instructions the compiler treats as a barrier. Measured with GC/1.3.2 and GC/2.5 (same result):
`mtfsf`, `mtfsfi`, `mtfsb0`, `mtfsb1`, `mcrfs`, `sync`, `isync`, `eieio`, `mtmsr`, `dcbz`, `dcbf`, `dcbt` and a `bl` written
in assembly switch it off; `mffs`, `mfcr`, `mtcrf`, `mfmsr`, `mfspr`, `mtspr`, `mftb`, `fctiw`, `fctiwz`, `frsqrte`,
`fres`, `fsel`, `stfiwx`, `lwbrx`, `lwarx`, `psq_l`, compares and ordinary arithmetic do not. The back end still does its own work.

- Every function that inlines `fpscr_floorf` (`mffs; mtfsb1; mtfsb1; fctiw; mtfsf`) is such a function.
- In such a function an unread assignment is compiled and lasts until the back end's dead-code pass or until
  colouring, so it can change the first schedule; an `if` whose body is dead keeps its test; a short loop is unrolled
  by the back end and not by the source-level unroller. The two unrolled shapes differ: the back end's has
  `srwi. r0, rN, 3` before the loop and `andi. rN, rN, 7` after it and steps an index by 4 with `lwzx`; the source
  level's has `addi rM, rN, -8`, displacements 0..28 and one `addi` of 32.
- coli.c `fn_1_163BC` (inlines `cell_index`, which uses the floor): the unused bounds check is compiled, and so is an
  unread `m = 1.0f`. No pragma is involved. Whether that statement is original is a separate question; see the note
  in the source.
- `#pragma optimizewithasm off` extends this to every assembly statement. It is not what retail used: car.c
  `fn_1_8A1B4` and enemy_ctrl_d.c `fn_1_12F4A8` are 1684 and 846 rows off with it.

## More laws from the device work (2026-12-14): stores, memory homes, increments, sums, and lg.c's compiler

### Stores to one global keep source order only if they are volatile or reach past the object's end

The scheduler picks among the ready instructions by, in this order: how many instructions the pick makes ready, the
length of the path behind it, and the opcode's rank. A store makes something ready only through an alias, a volatile
or a register dependence. Stores to different parts of one declared object do not alias each other, so the scheduler
is free to reorder them. A store at an offset beyond the end of the declared object has no alias information, counts
as "may touch anything", and stays behind the stores before it. Measured with GC/1.3.2 on three stores at +0, +0x80
and +0x84 of one global: declared smaller than 0x80 bytes, source order; declared 0x80 bytes or larger, or as an
incomplete array, the second store comes first; declared volatile, source order. An update-form store at a symbol
(`stbu r0, sym@l(r5)`) is the final peephole merging `addi` and the store, which needs the store to be the first user
of the register. A function that uses fewer than three objects its file defines addresses each by its own symbol;
with three or more it goes through the section base.

### What keeps a scalar local or parameter in memory

Retail stores a parameter to the frame and loads it back after a call instead of keeping it in a saved register
(_prolog_c.c fn_1_3C18). Measured with GC/1.3.2:

- Not enough: taking its address with the same type (`*(&x)`, a pointer local, an inline helper with a pointer
  parameter, `(void)&x`), a one-member struct or one-element array local, a struct or union parameter, `register`, a
  K&R definition, any optimization level, any compiler build from 1.0 to 3.0a5.2.
- Enough: `volatile`; a read through a pointer to another type of the same size (`*(u32 *)&x` for an `s32 x`); a
  local union written through one member and read through another.

So a one-use value that goes through the frame was volatile or was read as another type.

### `x += constant` is folded into what follows unless its value is used

The source-level optimizer folds an increment by a constant (also `++`, `--`) into every use it reaches and deletes
it (IROUseDef.c, PropagateIncsAndDecs) when: the increment's own value is unused; x is an integer or pointer and not
volatile; and every use it reaches is reached by it alone and is a plain read of x or another such increment of x.
Increments merge with each other this way: `p += 4; ... p += 16; ... p += 28;` becomes one `p += 48` and shifted
displacements. A following `x += n` with a non-constant n stops the chain. To keep increments apart (retail's
`addi r30,r30,4 ... addi r30,r30,16`) the value of the increment must be used: `q = p += 4;`. Passing the cursor by
reference to an inline helper does not help (pointer analysis sees through it); advancing through casts makes the
optimizer split the cursor into several registers; a struct or union cursor is further off still (not examined).

### `g + (x + c)` is always add, then addi

The code generator keeps `x + constant` as a register-plus-offset operand and applies the offset last (Operands.c,
combine): `p += n + 1` gives `add t,n,p; addi p,t,1` whatever the grouping, and so does `p += (m = n + 1)`. Retail's
`addi t,n,1; add p,p,t` therefore means n + 1 was a variable of its own when code was generated. The optimizer
forwards `v = expr` into its use when v has exactly one use in the block and none in another block reached by the
same assignment (IroPropagate.c), so a plain one-use temporary never survives; motasglist_b.c fn_1_4247C is open on
exactly this.

### Three objects of one section through a base: evidence for file boundaries

MWCC reaches the data a file defines through one base register as soon as a function uses three objects of one
section (the rule above). The reverse is evidence: a function that addresses three objects of one section each by
its own symbol, in a file whose other functions do use a base, shows that at most two of them are defined in that
file. With deferred code generation the place of the definitions in the file does not matter, and file-level
statics, function-level statics and external definitions in the same file all count (measured, GC/1.3.2). An array
of two structures in place of two objects is addressed as one address plus an offset, which retail would show.
MWCC aligns a file's .rodata, .data and .bss to 8 bytes, so the other file can only start at an object on an 8-byte
boundary. sfd_mpv.c's time code function gave its three tables away like this: they are a table file of their own
(sfd_mpv_tables.c), and the `pool_data off` pragma it carried is gone. sasnd's tables were split off earlier on the
alignment alone.

### What MWCC inlines automatically

With `-inline auto` a function is expanded at its calls when it has at most 30 statements, at most 1024 bytes of
locals and no variable arguments (CInline.c of the CC0 MWCC decompilation; the limit on locals confirmed with
GC/1.3.2: an unused 1028-byte local stops the expansion and leaves no other trace, a 1016-byte one does not). With
deferred inlining the order of caller and callee does not matter. Nothing at the call changes it: an implicit or
unprototyped declaration, a K&R definition, the call in a `?:` arm, a result variable, `level=`, `all`, `smart`.
A file whose public functions are expanded in their callers was built with automatic inlining; one small function
that is still called then had a pragma or was over one of the limits in the original. The size limit (512) counts
the automatic candidates a function calls, so a small function around a large one is kept too
(sfd_tim.c SFTIM_IsGetFrmTimeTunit).
Measured with GC/2.0 on toy files: a function is a candidate up to 30 statements, counted before its own calls are expanded. An assignment,
call or return counts 1, `if` 1, `else` 1 more, each `&&` or `||` 1, `while` 2, `for` 4, each plus its body. Its size estimate then includes
every candidate it calls, also one that is itself over 512; a callee over 30 statements adds only the call. So a small function
stays a call when it has over 30 statements (mpv_vlc.c, fills as `for` loops) or calls a large function of few statements (sfd_mps.c).

A constant in `.rodata` ahead of its place comes from a function the linker dropped: sfd_tim.c's int-to-float
constant precedes 10000.0f because the static function that judges the tolerance converts it first.

### Two reads that are not merged were two different expressions

MWCC merges two reads of one expression when nothing is stored between them. Retail code that loads the same
field twice in a row therefore had two expressions: one read through the function's pointer to the object and one
through the object's name, or through another function's pointer. With the name used everywhere the function
loses its base register and is far off, so the pointer is real (rep_memcard.c fn_1_155120: 36 lines with one
expression, 0 with the object named in that one read, 190 with the name everywhere).

### The address of a local kept in a register

MWCC forms the address of a local where it is used (`addi r3,r1,40` at the call). A pointer variable that holds
such an address is replaced by it, across any number of calls, by the passes behind `opt_propagation`; pointer
analysis off alone does not stop that (GC/2.5), and passing the pointer through an inline function's parameter
does not either. Only a basic-block boundary between definition and use keeps the pointer; see "Two more levers from
the near-miss pass" for one that leaves no instruction (sel_static_disp.c sels_disp_own_player_name, a switch on a local constant).

### lg.c was built by a compiler we do not have, and a model of it exists

All six devices of src/dol/lg/lg.c reproduce one thing: the compiler treated small-data globals and float literals
like memory behind a pointer (a literal is reloaded inside a loop, a small-data global is reloaded after a store, and
the scheduler orders such loads like loads through a pointer). No shipped build does this: 1.3.2, 2.0, 2.5, 2.6 and
2.7 each leave ten of the file's 37 functions different. GC/2.0p1, which built the file until then, is a binary patch of
2.0 made for the decompilation of another game whose retail code shows the same behaviour; it has part of it, and the
devices supplied the rest. The CC0 decompilation of MWCC carries a fuller source-level model of that compiler ("2.0p2").
Built natively for diagnosis, the model gives retail's instructions in all 37 functions and retail's literal pool
from source without any device (plain member, plain state words, 4096.0f and 1024.0f as literals, the sine in a
temporary of its own). The owner accepted the model (DECISIONS.md C71, C72): lg.c now builds with the published
GC/2.0p2 binary and has no devices. The three other units that were on GC/2.0p1 (MWTrace.c, e_acos.c, MWCriticalSection_gc.c; now GC/2.0) match under the plain 2.0
model too.

### An asm function reads struct fields by name, and one pragma pair disappears with it (THPBits.c)

In a CodeWarrior `asm` function (`nofralloc`) the operands `THPDecoder.bitPos(r3)` give the field offset of a typed
struct (`decoder->bitPos(r3)` does not parse). A retail leaf whose shape comes from the original having been assembly
(a jump into the middle of its own loop, cursor steps around fixed load offsets, result copied to r3 at one exit) needs
no optimizer pragma as an asm function: THPBits.c fn_8003D42C had `opt_propagation off` and `peephole off` over a C
body and is 0 rows as asm with the unit's own flags. GC/1.2.5n stops with an internal error (LoopDetection.c) when the
same jump-into-loop is written as C at -O3 and -O4.

### An initialised definition fixes the .bss place, so no helper is needed (toolkit_b.c)

`T x = 0;` at the point of the file where the owning code stands puts x there in .bss; writing the definition without
the initialiser places it at its first use, which is why a helper that touched it first was used as a device.

### Lifetime splitting is switched off by an asm statement that names the variable (gxutil.c fn_80072014)

`#pragma opt_lifetimes off` keeps a variable from being split into one web per assignment. The same effect comes
from the source: with `register u32 reg;` and `asm { mr reg, reg }` anywhere in the function the register-word chain
(`rlwinm r0; mr r10,r0; rlwimi r10`) of fn_80072014 is retail's, 0 rows in USA, Japan and PAL, with no pragma. An asm
statement that emits an instruction but does not name reg disables splitting for the whole function too, with a
different allocation; an empty `asm { }` does nothing. The statement that names reg is the register write itself:
with the two pipe stores in an inline assembly helper (`include/dol/gx_pipe.h`) the file matches in all regions without a flag (2026-12-25).

### An enum parameter of an inlined function keeps its own register (mwsfdsfx.c, GC/2.0)

MWCC substitutes the argument of an inlined call into the body when both have the same type. An `int` passed to an enum parameter is not
substituted: the parameter stays a variable with a low number, which takes conflicts off the values that live across it.
MWSFSFX_CnvFrmInfToSfx was 45 words off with `int` parameters (its string base had 32 conflicts, over the limit of 29) and had been
built with `-opt nopropagation`; three enum parameters bring it to 2 words. `unsigned`, `long`, `short` and `const int` change nothing.
Look for a type name in the messages: this file's own error text says "MwsfdBufFmt value is invalid".
A local assigned more than once is not substituted either: one pointer reused for each plane gave the last 2 words.

### `#pragma always_inline on` replaces the two inline limits (mpvabdec.c, GC/1.3.2)

MWCC does not expand a function declared `inline` that exceeds `inline_max_size` / `inline_max_total_size`, whatever the
`-inline` flag says (`all`, `on`, `deferred`, `noauto`, `level=8` all give the same as no pragma). `#pragma always_inline on`
lifts both limits for every `inline` function defined after it: mpvabdec.c's single pragma gives the same 4390-instruction
MPVABDEC_NintraBlock and MPVABDEC_IntraBlockDc11 as the earlier pair of 100000 limits, 0 differing lines. It must stay on to
the end of the file (a reset before Dc11 gives 7870 lines). It explains the mechanism only: no reference decompilation
uses it. mpvabdec.c no longer does: the MPV library is built with the top-down inliner (docs/CRI_COMPILER.md).

### A volatile local is the only forced reload of a converted value (sound.c fn_1_A2A70)

A plain, union-punned or pointer-punned `s32` slot keeps a dead store and forwards the load; no compiler build from 1.1 to
2.7 and no `-opt` switch changes that. The SDK's own MSL `sqrtf` uses `volatile float y` for the same kind of round trip.

## Rules from the device campaign (2026-12-19 to 12-21)

Read from the CC0 compiler source (doldecomp/mweppc) and checked with `irolog.py` and allocator captures.

**Inlining**
- `-inline auto` expands a same-file function of at most 30 statements. The count is taken before its own calls are
  expanded, so wrapping open code in helpers can push a function under the limit. Empty SDK assertions count too.
- A call is expanded only if the callee's estimate, with everything it would expand itself, is within
  `inline_max_size` (512). No `-inline` option changes that limit.
- Under `-inline auto` an expanded helper keeps its out-of-line copy. An `inline` helper that is never called does not.
  If retail calls a small same-file function, automatic inlining was off for that file or the function was larger.
- An inline function's body is branch-optimized before the IR optimizer. A loop-invariant block placed after its loop
  means that the function was an inline candidate.

**Register numbering** (higher numbers are coloured first)
- Named locals < split lifetimes < strength-reduced pointers < scalarized struct members < inlined locals and
  parameters. An inlined function's locals are numbered in reverse declaration order.
- Split lifetimes are numbered by the variable's first appearance, not by declaration.
- A variable shared by two loops is split into temporaries. Declared in each loop's block, it stays a named local.
- The first definition of a named local from a call result is a copy that does not coalesce; later ones do.
- A volatile read held in a local and passed as an argument adds one to the degree of every register live there.

**Propagation and folding**
- Only `x = e` is forwarded. `x += e` with a variable `e` is not; `x += c` folds into its readers unless its value is
  used (`q = p += 4`).
- Integer constants fold after every propagation pass. A literal stays unfolded only as an intrinsic's argument.
- `cond ? 1 : 2` on ints is branch-free. The same with two enumerators keeps the branch.
- An `s16` call result is extended at each use that needs an int, not at the call. Check that the caller's prototype
  has the definition's return width before steering a register.

**Loads and stores**
- The scheduler orders two loads only when both are volatile, or when one produces the other's base register.
- A store followed by a reload of the same slot loses the reload unless the access is volatile.
- GC/1.2.5n gives a frame home to an inlined call's result that is assigned to a local, even when it is never read.
- In `(a << 16) | (b & 0xFFFF)` the load of `b` comes first; building the word in `b` before the store reverses it.

### Search small spelling axes together (2026-12-23)

Five wrapper devices fell in one session to products of ordinary choices, after single changes had failed on each:

- pilotpoint.c `pilotpoint_draw_machine_specs`: the zeros of three out-parameters written as one chain after the first load, and the last
  part of the drawing in a helper that owns its colour constant. The out-of-line function and three inlined copies agree.
- bg_san_d.c `bg_for_draw_green_light`: an `s16` for a value the callee returns as `s16`, **and** `if/else` for a sign instead of `?:`.
  Each alone leaves 13 to 15 words.
- car.c `car_calc_load_size`: a late `extsb` of an `s32` parameter is the `s8` parameter of an inlined helper.
- mmu.c `mmu_set_write_protect`: flags computed after the page count, and a base variable besides the running address.
- mpv_cdec.c `read_block`: every row read the same way; folding the last step into `s + st` changed the schedule.

`tools/consolidate/fastscore.py` ranks such products (about 7,000 candidates a minute).

## A copy across a signedness change is not propagated (2026-12-23)

`u32 p = param;` with an `s32` parameter keeps its own register (GC/2.5 `-O4,p`); with a `u32` parameter the copy is
propagated and the parameter's register is used. `sels_load_player_robs` needed the surviving copy: the earlier source got it by
assigning an unrelated argument to the parameter afterwards, and the real cause was only `s32 priority` in the
prototype. When retail copies a parameter that is never changed, try the other signedness before anything else.

### Before a register search, compile the donor (2026-12-24)

When another project has the same library file in plain C, compile its text with our compiler against our retail object first,
even if its game used another compiler. The two ADX stereo decoders sat at 117 and 139 words through thousands of forms and
needed devices; a donor's plain source gave 6 and 7 at once, and the words left named the real cause. Look at what the
shape does, write it in our own terms, and credit the project. The same day the debug SDK (doldecomp/dolsdk2001, dolsdk2004)
explained filler locals: a frame slot nobody reads is often a flag that only an `ASSERT` used (`err_flag`, `rc`, `enabled`).

### Question the inline helpers you added, not only the device (2026-12-24)

Two devices that thousands of spellings had not removed fell when the inferred helpers around them changed.

- `profile_draw_title_bar` (profile_b.c): with the right argument to `bitmap_get_image_height`, 68 words were a pure
  permutation of five saved registers. The file had its own inline `profile_chara_name(table, car)`. Written out as
  `table[sels_get_car_chara_id(car)]`, everything matches. An inlined parameter that holds a table's address makes a new
  web, and that changes the order in which the section bases are coloured.
- `subtitle_type_next` (rep_memcard.c): retail loads a value again directly after a load of the same field. The first read goes
  through a pointer local, the second reads the object by name (MWCC does not merge the two). The second belongs in an inline
  helper that reads the current item itself, not in the argument its caller passes.

So put "written out" and "helper reads it itself" on the axes of a search, for every helper that retail has no evidence for.

## The order of mixed integer and floating-point parameters is only visible in the callers (2026-12-24)

`void f(s32 type, f32 start, f32 end)` and `void f(f32 start, f32 end, s32 type)` have the same body: `r3`, `f1`, `f2`. A caller evaluates
and loads its arguments in the declared order, so `lbz r3; lfs f1; lfs f2` shows the first form. When one caller needs a private prototype with
the parameters in another order, change the definition, the header and all calls to that order and compare every caller. All
eight cases in the project were wrong definitions; none was a caller with a prototype of its own.
