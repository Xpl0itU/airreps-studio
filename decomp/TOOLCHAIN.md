# Toolchain decision memo — what stands between us and full byte-matching

Phase 1, 2026-12-12. Question per chip: what would it take to
recompile decompiled C and get **byte-identical** output to the
shipped firmware — the maintainer's gate for source-level work.

## CM4 bud app — original toolchain: ARM Compiler family

Evidence: the prior fingerprint verdict (armcc 5 / armclang 6
family) stands. Phase-1 additions: Ghidra is **neutral** evidence
(it used `ARM:LE:32:Cortex` with the `default` compiler spec; no
ARM-Compiler-specific spec exists). Tranche idioms corroborate
(dense IT/ITTT predication, heavy `cbz/cbnz`, `ldr pc,[sp],#4`
returns, `__aeabi` soft-float helpers at the segment head), and the
observed GCC-vs-original diffs are single-byte encoding-class —
GCC-family C codegen will not byte-match this image. (Contrast: the
MagicPairing patch *was* GCC-built and GCC 15.2.1 reproduced it to
99.85 % — that says nothing about the AC-built stock app.)

### Options

1. **Acquire Arm Compiler 6 (armclang).** AC6 ships with Keil MDK /
   Arm Development Studio under commercial licence; evaluation
   licences exist. Two risks beyond cost: (a) the exact 6.x point
   release matters — codegen drifts between point releases, so
   matching may require a version search across several 6.x
   releases; (b) if the app is actually armcc **5** (legacy,
   DS-5-era, effectively EOL/unavailable), no purchasable toolchain
   reproduces it from C at all. A cheap discriminator before buying:
   the tranche's asm corpus already shows which idioms dominate;
   an AC6 evaluation build of a handful of semantically-verified C
   functions (starting with `nvdm_cksum_section`) would settle
   5-vs-6 and the point release quickly.
2. **Asm-exact reimplementation, function by function** (current
   route). GNU as assembles the capstone/Ghidra disassembly back to
   identical bytes for leaf code — **proven at scale this phase:
   441 functions byte-identical, pipeline-verified.** Costs scale
   with function size/complexity (literal pools, jump tables, and
   shared tail code are the friction classes), and the result is
   matching *assembly*, not yet maintainable C — but it is a true
   byte-match, and each function can later be lifted to C under the
   harness whenever a matching compiler exists.
3. **Semantically-verified C only.** Fastest comprehension, but by
   the maintainer's rule it can never open the modification gate on
   its own.

### Recommendation (CM4)

Continue option 2 as the production route and grow it tranche by
tranche (it is already industrialised and its output is exactly
what the byte-match gate accepts), keep option 3 running alongside
for comprehension, and run the small AC6-evaluation experiment
(option 1) once — if a 6.x point release byte-matches the C
candidates, the programme can switch its centre of gravity to C;
if not, nothing is lost. Do **not** block modification-gate
progress on acquiring AC6.

## DSP0 (Xtensa HiFi) — original toolchain: XCC, proprietary

The DSOs were built with XtensaTools-14.08 (clang 10.0.1-based
XCC). XCC is licensed by Cadence against a specific Xtensa core
configuration; there is no retail/evaluation channel that
realistically reaches this project, and even with XCC the exact
core config (HiFi DSP extensions, custom instructions) would have
to match. **Full byte-matching recompilation from C is not a
realistic goal on this chip.** Additionally there is no execution
route for semantic verification: Unicorn 2.1.4 has no Xtensa arch,
capstone 5.0.7 has no Xtensa backend, and no open Xtensa ISS with
HiFi extensions is on hand (the interface spec documents an
Xtensa-ISS registration trap as the closing step for identifying
the ANC per-frame entry — that needs an ISS we don't yet have).

### Realistic route (DSP)

- **Decompile to readable C for comprehension** (Ghidra Xtensa
  works well — the ANC set of 10 is done) — this is what feeds
  feature work and the ANC model.
- **Asm-exact reimplementation for any function we intend to
  modify**, verified *statically*: re-assemble (Ghidra's Xtensa
  assembler / binutils Xtensa-as where configurable) and byte-diff
  against the original extent. Static equivalence is weaker than
  the CM4 route's execution checks, so DSP modifications should be
  held to a higher review bar and smaller diffs.
- Revisit if a HiFi-capable ISS or XCC access ever materialises;
  record the gap rather than working around it silently.

## Bottom line

| Chip | C byte-match today | Matching route that works now | Gate status |
|---|---|---|---|
| CM4 app | No (needs AC6; version search; possibly armcc5 = impossible) | Asm-exact via pipeline — 441 functions proven | **Open and growing** on the asm route |
| DSP0 | No (XCC unobtainable) | Asm-exact + static byte-diff; C for comprehension only | Partial — comprehension yes, verified-modification route is static-only |

Neither gap blocks phase-2 work: CM4 tranches continue, the ANC
path is understood at the control level, and the two boundary specs
+ ANC audio interface spec give the integrated-emulator track its
contracts. The one purchase-shaped experiment worth doing is the
AC6 evaluation for CM4.
