# Assembly and compiler-diff device policy

Owner-directed source-faithful reconstruction standard, updated 2026-11-16.
This supersedes the blanket rules that whole assembly functions must be split into
`.s` files and that inline kernels must be moved out of C translation units.

The deciding questions are **what was the original implementation language and
organization, and what does this game's retail object prove?** A `.c` suffix does
not make a function natural C, and a matching hash does not prove source fidelity.
See [the pinned convention survey](RECONSTRUCTION_STANDARDS.md).

## 1. Evidence for original assembly

SDK, runtime, MetroTRK and middleware sources can legitimately contain whole
assembly functions and assembly blocks inside C functions. Reconstructing their
original form is not a compiler-diff device.

Record evidence next to the implementation and in reviewed provenance. Useful
positive evidence includes:

- a version-compatible SDK/middleware reference showing that routine or block as
  assembly, cross-checked against this game's instructions and relocations;
- copied or patched exception-vector/trampoline fragments, entry labels, privileged
  machine-state operations, or context saves that must precede a C prologue;
- an instruction form, register contract or update chain shown by a concrete MWCC
  probe not to arise from the proposed C or intrinsic implementation.

A tiny leaf with no stack frame, an unfamiliar instruction, a difficult allocation
mismatch, or another project's assembly workaround alone is not proof. Do not
classify every `mfspr`, carry operation or paired-single instruction as necessarily
hand-written: account for compiler intrinsics and generated forms.

Prefer a genuine compiler intrinsic when it fits the original source abstraction
and matches. Measure its effects on scheduling and registers. Do not split or
rewrite a known original mixed C/assembly routine solely to make it look like C;
do not replace ordinary compiler-generated C with assembly because it is easier.

## 2. Preferred reconstruction form

1. **Original C or C++:** reconstruct natural source in the original language, with
   shared types, meaningful operations and the measured compiler/ABI settings.
2. **Original CodeWarrior assembly functions in a C/C++ translation unit:** keep
   `asm` functions, `nofralloc`, operand parameters and entry labels alongside the
   related C when evidence supports that organization. Preserve static linkage and
   native data/literal ownership. Whole-TU fidelity is preferred over artificial
   splits; a split is an incremental build technique, not the final goal.
3. **Original inline assembly:** keep the block in its original C function. Use a
   shared header macro or inline helper where the original abstraction was shared
   or evidence supports it, not as a mandatory hiding place for all assembly.
4. **Original standalone assembler:** retain a `.s` unit with `asm: true` in
   `units.json`. Existing verified standalone reconstructions remain valid; migrate
   them only through a reviewed, compiler-backed change with positive evidence.
5. **Uncertain language or organization:** preserve the verified reconstruction,
   record the uncertainty and investigate. Another game's SDK version is a lead,
   not authority to copy its body, layout, pragma, assertion or compiler options.

Original assembly commonly appears in architecture-register helpers, cache and
context routines, runtime save/restore stubs, exception entry, and paired-single
math. This is a reason to investigate those families, not blanket approval of them.

### Scoped enforcement and OS.c

`config/original_assembly.json` records reviewed C-source assembly spans by source
path, enclosing function, form and SHA-256 of the comment/whitespace-independent
assembly tokens. A3 checks whole CodeWarrior asm functions as well as inline blocks.
An added, changed, moved, duplicated or missing registered body requires review;
there is no file-wide exemption and `fzgx-allow: A3` cannot authorize one.
This is a review guard, not an exhaustive C preprocessor or a replacement for the
compiler and retail oracle. Header kernels remain reviewed shared infrastructure.

The accepted OS.c form is one mixed translation unit: `__OSDBIntegrator`,
`__OSDBJump`, `__OSFPRInit`, `OSExceptionVector` and
`OSDefaultExceptionHandler` remain original assembly functions. `__OSPSInit`
retains its C calls/prologue/epilogue and original GQR-reset block. Their copied
fragment boundaries and the original small-data/literal layout remain intact.
No per-file lint exemption or artificial OS split is needed.

Runner-bound matchers still must not introduce assembly or modify the registry.
Original-assembly additions, migrations and header kernels are reviewed changes
made through a PR or an owner-directed manual session. Preserve attribution and
follow [the source-import policy](SOURCE_IMPORT_POLICY.md).

### Exception: the cftyp422_ppc.c converters

`CFT_Ycc420plnToArgb8888Tbl` and `CFT_Ycc420plnToArgb8888` are whole-function asm, although retail compiled them as C with asm statements. No C
form matches yet. They are a recorded exception, not evidence that the original was assembly.

## 3. Compiler-diff devices

A device is a construct whose sole purpose is to steer compiler output and that
the original plausibly did not contain: dead compares/stores, inert identity
helpers, fake parameter/local copies, value-preserving bit tricks, unjustified
`volatile`, padding or pragmas used solely to force an allocation/schedule.
An original ABI declaration, SDK `register` operand, hardware `volatile`, genuine
representation union or evidenced SDK pragma is not a device merely by spelling.

- New device-free reconstruction is the preferred deliverable. A matching device
  is not natural-C completion. Do not weaken guards or relabel debt to claim it.
- Existing accepted devices remain tracked debt; do not regress a verified match
  simply to remove a marker. A reviewed debt change must be explicitly identified
  as a device, not ordinary source progress.
- Every device has a comment starting `WARNING: compiler-diff device, not original
  code`, giving the honest form and measured residual (rows or words). Device
  changes identify themselves in commit and PR titles.
- Assembly inserted solely to steer the compiler, such as dead register writes,
  is not original assembly. A scoped original-assembly entry cannot legitimize it.
- A dead compare that stands in for a suspected difference in CRI's compiler is a device too (owner, 2026-12-24). Its
  marker says `suspected CRI compiler difference`; see [CRI_COMPILER.md](CRI_COMPILER.md).
  None is left: the ADX decoders are plain C under the compiler model GC/1.3.2cri, which is inferred and disclosed there.
- Removing a device is real remaining work. Replacements still need the full
  compiler, object, relocation, lint and sixteen-target hash gates.

Inventory both `WARNING: compiler-diff device` and `WARNING: device` in `src/` and
`include/`. Marker counts are not a count of distinct devices or affected functions;
unmarked constructs still need review.

## 3a. Stripped-function stand-ins (owner decision, 2026-12-17)

The original linker removed functions that nothing called, but their literals, strings and data order stayed in
retail. A stand-in that only reproduces those leftovers is **not** a compiler-diff device; it is how other
matching decompilations handle the same loss (TWW's `static void dummy()` and `DEAD_STRING`, SMS, MKDD, Sonic
Heroes, MK Deception) and it counts as finished source. It is reported as its own number, never as natural C
and never as a device. A stand-in must:

- be `static` (or file-local) and unreferenced, so the link strips it as the original was stripped
  (`strip_allow.txt` where our linker needs to be told);
- contain only what retail leaves (the literals, strings, objects and their order), with no claim about what
  the original did; its name says it is a stand-in (`<file>_stripped_*`, `*_layout_*`);
- carry a comment starting `LOST CODE (docs/LOST_CODE.md)` with the marker
  `STRIPPED-FUNCTION STAND-IN, not original code` and the evidence searched (other modules, regions, F-Zero AX);
- be replaced by a real body as soon as evidence for the original appears.

This does not cover anything that steers the code of a function that retail keeps: that stays a device under 3.

## 3b. The documented devices and the inferred `volatile` variables (owner, 2026-12-25)

Two places have no known natural form. They stay marked and counted as devices and are never reported as natural C:

| Place | Device | Other compilers get |
|---|---|---|
| `enemy_ctrl_d.c` `enemy_ctrl_update_scripted_mode` | an inferred, unread squared distance | nothing |
| `cftfx.c` `CFTFX_Ycc420plnToZ32` | one step value computed twice, another in two assignments | the plain two lines |

`include/must_match.h` confines them to the matching build, so a port never compiles them.

The second row is not new code. It was marked `COMPILER STAND-IN` and counted apart, so "one device" left it out; it only steers the
compiler and is a device by section 3 (corrected 2026-12-25; the owner has approved the first row and has not yet reviewed this one).
Its search, about 160,000 forms with GC/2.0: a `u32 *` luma pointer with the step in words gives every instruction and leaves the row
skip, the step and the rewind rotated in r26 to r28 (9 words). Those three are values the compiler moves out of the loops itself. No
declaration order, statement order, spelling of the skip, loop kind, reassigned local or inlined helper changed their order, and
byte steps without the device are worse (34 words or more).

Two variables are plain `volatile` and do not count as devices (owner's decision). That is inferred from the evidence
below, not proved, and a `REVIEW NOTE` at each says so:

| Place | Variable | Other form that matches |
|---|---|---|
| `_prolog_c.c` `timer_slot_elapsed_us` | the parameter `timer_index` | a cast of the parameter's own address |
| `sound.c` `sound_stream_fade` | the local `truncated_step` | the same local inside an inline helper |

This is no licence for `volatile` elsewhere: another one needs its own search, note and the owner's approval.

What other projects do (21 repositories read at their heads on 2026-12-25):

- Melee guards such code with `#ifdef MUST_MATCH` (143 source files) and also has a `volatile` parameter
  (`it_279C.c`) and `volatile` locals. The guard is the practice adopted here.
- Super Monkey Ball, this engine's earlier game, has the same timer function with `volatile /* why ?*/ int timerId`
  (`src/perf.c`). Pikmin does it in three functions of `jaudio/bankdrv.c`.
- Twilight Princess, The Wind Waker, Majora's Mask, Mario Sunshine and ogws keep forms they call fake and mark them in comments.
- Mario Sunshine's guide is stricter: leave a function nonmatching when only an obviously artificial form matches.
  That is not used here, because each executable has to be rebuilt byte for byte from source; the guard gives a reader the
  honest form all the same.
- No project was found with a natural form for any of the shapes.

What the compiler's own source says (doldecomp/mweppc, read 2026-12-25): a parameter or local lives in the frame only when its type
is `volatile` or when its address is still taken after optimization (`noregister` in CFunc.c, COptimizer.c, IroVars.c and IrOptimizer.c).
Retail stores and reloads both variables (the timer index and the sound step), so the original had one or the other. Helpers that take the
address do not do it: the optimizer folds them away (22 more forms for the timer, 9 for the sound step). `volatile` is the only plain
declaration left. The timer has the same spill in F-Zero AX and in Super Monkey Ball 1 and 2, whose decompilations both declare it `volatile`;
the sound step also matches as an inline helper with a `volatile` local, the way MSL writes `sqrtf`. The AX main program has
neither the sound step nor the scripted driving, so it cannot decide those two.

Second pass over all three (2026-12-25, about 20,000 forms compiled):

- **Sound step.** 1,150 forms with one-member structs, unions, arrays and mixed read and write types. Whole-aggregate copies get
  the right size but store the value twice (6 words off); everything else is folded away, a `volatile` pointer to a plain
  local included. Only a local declared `volatile`, in the function or in an inline helper, gives retail's single slot.
- **Timer.** Besides `volatile`, only reading the parameter through a cast of its own address matches.
- **Scripted driving.** The smallest dropped code that fits loads six floats and multiplies. Of seven library calls on 56 pairs
  of points at five places, only the three squared-distance helpers fit. No order of the seven statements (5,040), alone or
  with a combined scale-and-add kernel, and none of 3,456 such kernels matches without it.
- Metrowerks' `math.h` has no rounding inline with a `volatile` integer, and a GitHub code search found no other use of the pattern.

So the first two are probably what the original said, and the third stands for a real lost statement whose operands are unknown.
The owner decided on 2026-12-25 to write the first two as plain `volatile` and to keep the third marked and counted.

The fourth, `gxutil_set_fog_color`, was solved on 2026-12-25: `include/dol/gx_pipe.h`.

Do not search these again without new evidence: the original source of a relative, a debug build, or a new fact about the
compiler. A new device is not covered by this section; it needs its own search, marker and review.

## 4. What "done" means

The active target is USA GFZE01. Completion requires:

1. all functions and data in its sixteen executables match;
2. natural C/C++ wherever the original used C/C++;
3. original assembly only with evidence and an appropriate reconstruction form;
4. no compiler-diff devices except the two of 3b, with readable shared types and reproducible ownership (stripped-function
   stand-ins under 3a are not devices).

Other regions require their own legally obtained inputs and separate verification.
Executable parity alone does not prove source-owned data or reconstructed assets.

## 5. Metrics

Report binary matching, source form and device debt separately:

- **Binary match:** regenerated objdiff report and all sixteen independent hashes;
  identify any retail fallback objects rather than treating them as authored source.
- **C-authored credit:** `fzgx sync`, then `fzgx honest`; this excludes registered
  original asm functions, mixed functions and standalone assembly. It can still
  include unclassified header kernels and compiler-diff devices, so it is not a
  certified device-free natural-C total.
- **Assembly/mixed source:** the current configured function inventory, ledger
  `asm` status and per-function `source_form`. Mixed C/assembly is distinguished
  from whole-function and standalone assembly, regardless of file suffix.
- **Device debt:** marked spots and files, plus any audited unmarked debt. Stripped-function stand-ins
  (3a) are counted separately (`lost_code` in `tools/scope_metrics.py`). A
  device-free total needs a separate audit; do not infer it from C file counts.

Historical ledger rows include retired symbols. Use the current retail-function
inventory for denominators, and preserve all historical provenance when syncing.
