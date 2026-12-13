# Ghidra P-code differential harness for DSP0 (Xtensa)

Runs a single DSP0 function under Ghidra's P-code emulator
(`ghidra.pcode.emu`, concrete bytes) and dumps the final machine state as
JSON, so the TypeScript DSP core can be diffed against Ghidra's SLEIGH
semantics instruction-for-instruction. It does not touch the TypeScript
emulator; it is an independent oracle.

## Files

- `../ghidra_scripts/PcodeDiffHarness.java` — the headless Ghidra script
  (machine, Xtensa userop library, spec parser, stub interception, JSON
  dump). Read its header comment: it documents the register convention
  and the window-userop findings in full.
- `run_pcode_diff.sh <spec> <out.json>` — driver. Opens the census
  project `dsp-emu/census/ghidra_proj_main` (program `DspMain`) only to
  obtain the Xtensa language; emulation memory is built from the flat
  image named in the spec, and the program database is not modified by
  the harness (headless may re-save the project file, as the census
  scripts also do).
- `specs/*.spec` — test inputs (line-based `key=value`; grammar in the
  script header). `results/*.json` — outputs of the runs in RESULTS.md.

## Register convention (caller window)

Spec `reg.*` values are the register state in the **caller's** window,
immediately before the function's `ENTRY` executes, for a windowed call
with `callinc = n` (2 = CALLX8, the norm in this image):

- argument k (callee `a2+k`) is passed in caller `a(2+4n+k)`
  (`a10`, `a11`, … for CALLX8);
- `caller_sp` goes in `a1` (Ghidra's ENTRY p-code captures pre-rotation
  `a1` and sets callee `a1 = a1 - frame_size`);
- the harness itself writes the return register `a(4n)` =
  `(sentinel & 0x0fffffff) | (n << 30)` and `PS = (n << 12) | (1 << 14)`
  (CALLINC + WOE), exactly as a real `CALLn` leaves them, so `RETW`
  returns to the sentinel address, where the harness stops.

Stubs (`stub.<addr>=<canned return>`): when the PC reaches a stub
address, the harness records the caller-window argument registers
`a(2+4n)`/`a(3+4n)` (n recovered from the return register's top bits),
writes the canned value into `a(2+4n)` — where `RETW`'s window restore
would have placed callee `a2` — and resumes at the return address in
`a(4n)`. No window rotation or stash push happens for a stub, matching
the fact that the stubbed callee's `ENTRY` never runs.

## Window userops: the key unknown, resolved

The SLEIGH spec declares `swap4/8/12`, `restore4/8/12`,
`rotateRegWindow`, `restoreRegWindow` as bodiless CALLOTHER ops.
Ghidra's own implementations live in
`XtensaEmulateInstructionStateModifier` (old `Emulate` framework), whose
`OpBehaviorOther.evaluate()` receives the **full** CALLOTHER input
array including the userop-id constant at index 0
(`RotateRegWindow` requires length 2, `RestoreRegWindow` length 1).
The new `PcodeEmulator` framework strips input 0 before dispatch
(`PcodeUseropDefinition.execute`: `subList(1, numInputs)`), and
`ModifiedPcodeThread`'s glue forwards the stripped list — so in Ghidra
11.4.2 the stock `PcodeEmulator` **cannot execute an Xtensa ENTRY**:
this harness's first run died at step 0 with
`PcodeExecutionException: rotateRegWindow: missing required CALLINC input`.
Shadowing the modifier's ops is impossible too
(`PcodeUseropLibrary.compose` throws on duplicate names).

The harness therefore builds an `AbstractPcodeMachine` with plain
`DefaultPcodeThread`s (no modifier glue) and its own
`AnnotatedPcodeUseropLibrary` that ports the modifier's semantics to
the new convention: `rotateRegWindow` stashes caller `a0..a(4n-1)` and
rotates `a(4n)..a15` down; `restoreRegWindow` (CALLINC from `a0>>30`)
rotates back up and restores the stash; `swap*`/`restore*` are NOPs
(their effect is the rotate pair's, as in the modifier);
barrier/cache ops (`memw`, `dsync`, …) are NOPs. `WindowBase` /
`WindowStart` SRs are **not** modelled by this scheme (the window lives
in the a-register rotation, exactly as in Ghidra's modifier) and are
dumped as stored — normally 0.

## Output JSON

`function`, `callinc`, `termination` (`sentinel` | `step_limit` |
`exception` + `error`), `steps`, `final_pc`, `stub_hits[]`
(target, callinc, arg0/arg1 with register names, return value,
return_to), `registers` (a0–a15), `srs` (SAR, LBEG, LEND, LCOUNT, PS,
WindowBase, WindowStart), `memory[]` (requested dump ranges, hex),
`trace[]` (executed instruction addresses, capped at 100000).

## Known limits

- Only the userops listed in `XtensaWindowLibrary` are implemented; any
  other CALLOTHER (e.g. `nsa`, `s32c1i`, `rsr`/`wsr` forms) aborts the
  run with a recorded `exception` termination — that is the signal to
  extend the library, not a silent wrong answer.
- Stub callinc recovery assumes exactly one of a4/a8/a12 holds a
  CALLn-encoded return address at the stub hit (true for the direct
  `callxN` sites in this image).
- One thread, no interrupts, no HiFi/Bool/FP register dump yet
  (a-regs + listed SRs only, per spec).
