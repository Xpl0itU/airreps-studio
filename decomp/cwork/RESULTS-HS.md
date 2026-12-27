# RESULTS-HS — Task HS (boot-region tranche 8): close the parser 0x08006ba8

## §0 Headline

The parser stays **asm**. Its gate baseline is raised from **159/401 to
288/401** (207 compared cases, 0 divergences), and both mechanism gaps HR
named are closed in `decomp/tools/bootregion_probe.py`. The 113 remaining
blocks are all classed (§5); none is a behaviour difference — the
differential agrees on every compared case.

Track after HS: **116 in C of 154** (9 C-byte + 107 C-semantic), 38 asm —
unchanged. `bootregion_build.py --verify` PASS; bootregion tests 3/3;
regression set reproduces every recorded outcome (§6).

## §1 The two mechanism gaps, as built

### Gap 1 — per-shape seed specification (+ a poke-order bug)

The directed-case loop in `semantic_check_nonleaf` ran every entry at one
fixed seed (12345), so an exploration shape that covered blocks only under
a different seed stream could not be expressed as a gate case. Directed
cases now accept a `"seed"` key (default 12345 — every pre-existing entry
is unchanged).

Seed sweep (orig-only, per (shape, case) gain against the gate-covered
set): all 116 seed-gap blocks were coverable; a greedy set cover picked
14 (shape, case) pairs (`boot-hs/seed_sweep.json`, `chosen_pairs.json`),
encoded programmatically (`boot-hs/gen_encoding_hs.py`) as seeded
directed entries.

**Poke-order bug found on the way** (part of HR's "seed variance" gap was
this): `diff_run` applied directed-case pokes *before* entry pokes, so
this entry's page-zeroing `ENTRY_POKES` wiped the segment table its
directed shapes plant inside the zeroed sysram pages (0x04015730 etc.).
With seeded entries in but the old order, the gate still measured
159/401. Entry pokes are the entry's baseline state and now land first;
directed pokes refine them. The only other `ENTRY_POKES` user (0x080068e0,
stack slots) has no overlapping directed pokes, and its re-probe
reproduces HR's figures exactly (§6).

### Gap 2 — even-target call abstraction (`CALL_ABSTRACT_EVEN`)

Design, stated before the verdict relies on it:

The apply body's copy/segment loop memsets the callback table at
0x040093B0 from 0x08008072 (each word becomes 0x04000400), overwriting
the planted pointers. The call at 0x08007DC8 then loads r3 = [sb+4] =
0x04000400 and does `blx r3`. A call target with bit0 clear is
architecturally non-executable on M-class (INVSTATE): no instruction at
the target can ever execute, on hardware or in the emulator, so there is
no real callee behaviour to approximate. The probe's arrival-based call
abstraction never sees the call — the emulator faults at the target
before any hook fires — and the whole case was lost, identically on both
sides.

The model: in `_run_stubbed`, when a run stops with UcError and **all**
of the following hold, the call is abstracted and execution resumes at
LR (bounded at 64 resumes per run):

1. the entry opted in via the module-level registry
   `CALL_ABSTRACT_EVEN = {0x08006BA8}` (other entries keep the fault
   behaviour exactly);
2. the faulting PC (the call target) has bit0 == 0;
3. the target is outside the baseline region span;
4. `is_call_exit(LR, PC)` confirms LR points back at a `bl`/`blx` to
   exactly that target in the side's own bytes.

The abstraction applies the standard stub contract — factored out of the
arrival hook into a shared `apply_contract` closure: callee-write
steering first (through argument registers), then r0 steering keyed
`(target, occurrence)` → `by_target` → default, identity if unsteered.

Soundness: the interception is a pure function of run state, applied by
the same code to both sides. The steering key is the target **value**,
which is state-determined: whenever the two sides' states agree at the
call — which the differential itself verifies on every completing case —
both take the same interception with the same key and occurrence index.
The track's non-leaf standard already abstracts every out-of-span call
with exactly this contract; an even-target call is a call whose callee
is unexecutable in principle, so abstracting it weakens nothing that was
previously checked. In the final gate run the mechanism fired 28 times
across the compared cases, all in agreeing runs.

Standalone check before the gate: the F100h-sb shape pair (orig +
candidate, 8 cases) with the new probe — 8/8 cases complete on both
sides (previously all faulted), 30 abstractions, 0 divergences, 171
blocks covered by that one shape.

## §2 The session magic-byte chain (HR's third named item)

Closed as a coverage matter — it did not need the gap-2 model:

- The chain (0x0800712E–0x08007152) tests sysram bytes
  [r4+0x19F] == 0xEF, [r4+0x1A0] ∈ {0x60, 0x80}, [r4+0x1A1] == 0x17
  (r4 = 0x04015000). It is reached from the record walk at 0x08006FD0
  when a type-1/2 sub-entry's third byte != 5.
- The walk's record index is the low halfword of the matched name
  pointer (the `strh`/`ldrsh` pun at 0x08006FD0) — for the encoded
  (regs, seed) pair the "session name len3" match gives index 28293, so
  the record sits at 0x040070F4 + 0x48×28293 = 0x041F865C. (The MMIO poke
  at 0xA007001C does not control the index; the code stores r1 there and
  reads it back.)
- Planting the record there with magic bytes 0xEF/0x60/0x17 covers
  0x8007136/142/14a/1ee; 0x80 in place of 0x60 adds 0x800713e; planting
  the sub-entry's third byte as 1 (it doubles as the r3 compared
  against 1 at 0x0800714A) adds 0x8007152 and 0x80071d4. HR's note that
  the bytes are "overwritten from the header buffer mid-run" does not
  hold on this path: nothing writes them before the check in these runs,
  and with entry pokes landing first the direct plants survive.
- 0x80070F4 is covered by a callee-write steering case: the walk's ==5
  arm calls 0x0800A40C with arg2 = sp+0xB0; a plan write of byte 1
  through arg2 makes the byte read at 0x080070EA equal 1.

## §3 Gate progression (gate figures only; exploration figures separate)

| stage | cases compared | divergences | coverage |
|---|---|---|---|
| HP baseline | seeded families | — | 91/401 |
| HR gate | 188 | 0 | 159/401 |
| HS seeded entries, old poke order | 202 | 0 | 159/401 |
| HS gate 1 (+ poke order, + abstraction) | 202 | 0 | 277/401 (26 abstractions) |
| HS gate 2 (+ session entries) | 206 | 0 | 285/401 |
| **HS final gate** | **207** | **0** | **288/401 (28 abstractions)** |

The final addition: steering the [sb]-table call at 0x08007D10 (target
0x08004A3E, occurrence 2 in the F100h-sb run) to 0 covers 0x8007D16,
0x8007D1C and 0x8007E2E. Recorded in `boot-hs/gate-hs3.json` and
`results-bootregion-hs.json`.

Exploration figures (never gate evidence): HR's orig-only union was
275/401; HS orig-only per-case searches additionally measured the
session arms, the 0x80070F4 arm and the 0x8007D30/7D72 pass (already
gate-covered) before encoding.

## §4 Searches that found nothing (recorded so they are not re-run)

- `boot-hs/apply_search.py`: 9 apply shapes × 104 seeds × regs variants
  {0, 3} against the 277-gate — zero gains.
- `boot-hs/apply_search2.py`: 13 shapes × 104 natural (regs, seed)
  pairs — zero gains against the same gate.
- `boot-hs/apply_search3.py`: mixed multi-segment tables (5-record,
  mode-2 variants), the by-target 4A3E→0 variant — zero apply gains;
  the session callee-write variant in the same batch found 0x80070F4.

## §5 Remainder — 113 blocks, classed

1. **Model-unreachable (4):** 0x80071BA/1C4/1C8/1E2. The arm's gate is
   the MMIO status word [sl] (0xA0070800) read at 0x080071A0 after the
   abstracted 0x800B5E8 call. The only writer between the caller's own
   store of 5 (0x0800718E) and the read is that abstracted callee, and
   no argument register at the call (r0 = 0, r2 = 1, r3 = 1) can
   address [sl] for a plan write — a steering attempt via a forged
   frame pointer failed because r0 is 0 at the call, not the pointer.
   Under the model the read-back is deterministically 5, so
   ([sl]>>8)&0x24 == 0x24 cannot hold. A model-class limitation, not a
   behaviour difference.
2. **Foreclosed from this entry (6):** 0x8007D80, 0x8007DA4, 0x8007E32,
   0x8007E3C, 0x8007E62, 0x8007EAC. The `ldrd` pair compared at
   0x08007D76 is written as unequal constants (0xD, 0x100) by the
   `strd` at 0x08007D52 in the only setup that reaches the compare, so
   the equal arm (0x8007D80) and everything hanging off it cannot be
   taken from this entry. The cluster continuation at 0x8007ED0 *is*
   covered via the unequal arm.
3. **Unformed field combinations (2):** 0x8007CF6 ([sp+0xC0] != 0 with
   sl != [sp+0xC4] at the first apply pass) and 0x8007D2C
   (sl >= 0x40000000 out of the segment size computation) — not formed
   by any run in the §4 searches. Named, not proven unreachable.
4. **Phase evolution (101):** 0x8007FCE and 0x8008024–0x800847C. The
   phase field [sp+0xF4] is written 0x114 by the only entry setup that
   reaches the phase test (0x08007D56); the remaining arms need phase
   <= 0x112 (0x800807A), == 0x112 at the loop head (0x8007FCE),
   > 0x114 (0x800804C), or the body-internal phase writes
   (0x08008110/81A2/81D8) under segment data the directed shapes do
   not form.

## §6 Regression discipline

Probe changes in this tranche: the `"seed"` key (default preserves all
existing entries), the diff_run poke order, the `apply_contract`
factoring (semantics-identical extraction from the arrival hook), and
the opt-in even-target abstraction (registry-gated to this entry).

- HP's `boot-hp/regress.py` set: 0x08003110 PASS, 0x0800A360 PASS,
  0x08005E64 PASS, 0x080060DC INCONCLUSIVE 6/12 (verbatim — its
  union-coverage promotion stands as recorded by HO), 0x080048C0 PASS,
  0x080065F4 PASS. No flips.
- HR's 0x080068E0 shipped-source re-probe
  (`decomp/src/boot/boot_080068e0.c`): 212 cases, 0 divergences, 65/72
  — HR's figures reproduced exactly, including the same uncovered set.
- `bootregion_build.py --verify` PASS; emulator bootregion tests 3/3.

## §7 Gates

(a) The promotion standard does not apply — no promotion; the ledger
row carries the raised gate baseline and the §5 classes.
(b) Counts re-derived from the raw gate file (`gate-hs3.json`):
207 cases, 0 divergences, 288/401.
(c) No new shipped sources; the probe compiles and the full regression
set above ran on it.
(d) Name scrub: no personal name anywhere in this tranche's files.
(e) `bootregion_build.py --verify` PASS on the final tree.
