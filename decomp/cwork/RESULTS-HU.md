# RESULTS-HU — boot-region tranche 9: the peripheral/dispatch models (Task HU, 2026-12-27)

**Outcome: 2 promotions, 1 evidence-wall record. Boot track:
118 in C of 154 (9 C-byte + 109 C-semantic), 36 asm** — was
116/154 (38 asm) at tranche start; both figures re-derived from
`decomp/ledger-bootregion.json` after integration.

| Row | Outcome |
|---|---|
| 0x0800bb28 (MMIO busy-bit polls) | **C-semantic PASS** — 128 cases, 81/81 blocks |
| 0x0800c008 (GPT counter poll) | **C-semantic PASS** — 72 cases, 11/11 blocks |
| 0x080045e0 (sysram jump-table dispatch) | stays asm — **evidence-walled**, writer named |

Gates: `bootregion_build.py --verify` **PASS** (byte-identical
to the re-capture and the reconstruction, 0x14000 bytes);
emulator bootregion tests **3/3**; name scrub clean; boot
ledger only — the main census ledger is untouched. Both
promotions were re-probed from their shipped sources
(`decomp/src/boot/boot_0800bb28.c`, `boot_0800c008.c`) and
reproduce the working-copy figures exactly
(`decomp/cwork/boot-hu/probe-hu-shipped.json`).

## The model (one mechanism, two contracts)

`bootregion_probe.MMIO_POLL_MODELS` — declared per record,
default-off; every record not listed runs with static memory
exactly as before. In `_run_stubbed`, a `UC_HOOK_MEM_READ` hook
serves the declared addresses. The hook fires **before the load
latches** (verified empirically, `boot-hu/hooktest.py`: a write
inside the callback is the value the current read observes), so
the transformation is a pure function of (stored word, per-run
read count), applied by the same code to both sides — the EX
precedent's discipline (a labelled, per-record, evidence-derived
contract, never a blanket stub).

- **Settle** (`clear_mask`, `clear_after`): reads observe the
  stored word; from read `clear_after + 1` on, the declared mask
  bits read back cleared (and are written back cleared). Only
  the declared bits are ever touched; the function's own writes
  and all other bits pass through unchanged.
- **Advance** (`advance_step`): read *k* (0-based) observes
  `base + k·step`, base being the stored word at the first read.
  Monotone, so an elapsed-time poll exits exactly when the
  accumulated stride crosses its target, as on hardware.

## 0x0800bb28 — pinmux/GPIO configuration (PROMOTED)

Characterisation: op selector in r0 (TBH, 22 cases), pin/value
in r1. A descriptor table at sysram 0x04006F00 (stride 14) gates
entry per (op, pin). The register block is 0xA2020000 with a
uniform field layout — 4 fields at bit offsets 0/8/16/24 in
every register (the ubfx/bfi patterns): config +0x230/234/238,
command +0x250/254/258, status +0x260/264/268, control
+0x270/274/278. Each poll case: if the config field already
equals the requested value, return; else set the control bit,
write the field, set the command trigger bit, then **poll A**
reads the command register until the trigger bit reads 0, and
**poll B** reads the status register until the same field bit
reads 0 and commits that 0 into the control field. The exit
value of both polls is consumed (poll B's bit is written to the
control register — and the loop only exits once it is 0, so the
model's cleared bit is the only value that can be committed).

Why the old runner stalled: the function *sets* the bit it then
polls, so no poke or seed can clear it — the bit must clear
between reads, which is precisely the settle contract. Model
declared: mask 0x01010101 at all six polled addresses,
`clear_after = 2` (an RMW preload read and the first poll read
observe the stored word — the loop body executes — the second
poll read observes the cleared bit and the loop exits).

Candidate corrections (both recorded in the shipped source
header): the CN SIM render's loads of the six polled registers
are volatile-qualified — unpatched, gcc13 proved the poll loops
cannot exit and emitted `b .` at 11 sites (verified by
disassembling the compiled candidate); and CN's directed
descriptor family, recorded only in its results notes and never
committed, was reconstructed from the code and committed as
`DIRECTED_CASES[0x0800BB28]` (per-op full-path + early-exit
cases, the call-chain case, the byte-clear-arm case, class-0
and class-2 descriptor cases, the op-22..30 and op->30 arms).

Verdict: PASS, 128 seeded cases compared (26 skipped — the
class-2 descriptor cases hang by design at the `b .` at
0x0800bb42; their pre-hang hits cover that block), AAPCS
registers + non-stack memory identical, full block coverage
**81/81**.

## 0x0800c008 — calibrated delay (PROMOTED)

Characterisation: one-time init (flag byte at 0x04021D30; GPT
base 0xA2130400: writes 0x10 to +8, 0x301 to +0), a calibration
recompute behind callee 0x08008af8's result > 3000 (the
0x0800bab4/60dc/6424/61d0/65f4 chain stores a new tick-rate
word at 0x0401546C), then the wait: start = counter at
**0xA2130418**, target = f32_to_u32((cfg/1000.0f) · req) with
cfg the word at 0x0401546C and req the r0 input, looping on
`elapsed = counter − start` until `elapsed > target`; returns
0. The counter is free-running — static seeded memory never
advances it, so the old runner completed 0 cases. Model
declared: advance, step 0x100000 — any reachable target (an
f32-converted count, at most 0xFFFFFFFF) is crossed within the
instruction cap; a target of exactly 0xFFFFFFFF cannot be
exceeded by any u32 elapsed and does not return on hardware
either — those inputs are among the 40 skipped (cap), the
runner's standing treatment of non-completing cases.

Candidate corrections (recorded in the shipped header): the
two counter loads volatile-qualified (unpatched render compiled
the wait loop to a `b .` spin), and `u32_to_f32`/`s32_to_f32`
marked `always_inline` — as plain statics gcc emitted them
outside the `.text.func` section `vma_bytes` extracts and the
candidate called one byte past its own image, into the
original's neighbouring bytes; invisible until now only because
the original never completed a case.

Verdict: PASS, 72 seeded cases compared (40 skipped),
registers + memory identical, full block coverage **11/11**.

## 0x080045e0 — sysram jump-table dispatch (stays asm, evidence-walled)

Characterisation: a printf-like formatter (stack varargs, output
cursor in sysram at 0x04015245). On `%` + a specifier in
['c', 'x'] it dispatches at 0x0800465c,
`ldr.w pc, [r2, r3, lsl #2]`, through a 22-entry table at
0x08004660 whose entries are Thumb addresses in **sysram**:
0x0400164d (the default target, 13 specifiers), 0x040016b9
(d), 0x040016d7 (o), 0x040016f9 (x), 0x04001715 (u),
0x040017c1 (p), 0x040017dd (c), 0x040017eb (f), 0x0400187f (s).

The sysram targets sit at a uniform delta of −0x7C030000 from
this function's own flash-resident case arms ('d' at flash
0x080046b8, 'c' at 0x080047dc, 's' at 0x0800487e — spot-verified
semantically): the sysram block is the same source linked a
second time for sysram execution. Its bytes are **not** a
verbatim copy (its bl offsets would resolve to sysram-local
helpers — the 'd' arm's printer call would land at 0x0400026c,
not at the flash printer 0x0800326c) and they are present in no
capture this track holds.

**The writer**: no instruction in flash phys [0, 0x14000)
writes that sysram range as code — a literal scan finds the
dispatch table itself as the only reference to the target
addresses, and the build's declared extents
(`decomp/src/boot/extents.json`) contain no sysram code extent.
The sysram case-body image is populated by the **pre-boot
sysram load (the mask-ROM/preloader stage) before this
region's code runs**. That stage would have to run, or its
sysram image be supplied as evidence, before any dispatch case
can be adjudicated. The wall is structural in the runner too:
the dispatch leaves the span with LR holding the entry
sentinel, which the stub runner's call-exit abstraction cannot
distinguish from a return — a differential through a dispatch
case would silently compare the wrong thing. No run was
attempted; CN's generator refusal (load into r15) is the
candidate-side statement of the same wall. Out of scope and
unchanged: 0x0800b5e8 (device busy-wait on the 0xA0070000
block) is a different row with a different recorded blocker
(the emulator's peripheral model 7); the HU models are declared
for the two HU rows only and do not extend to it.

## Regression

- HP's `regress.py` set, verbatim: 0x08003110 PASS,
  0x0800a360 PASS, 0x08005e64 PASS, 0x080060dc INCONCLUSIVE
  6/12 (its HO union-coverage standing unchanged), 0x080048c0
  PASS, 0x080065f4 PASS. No flips.
- HR/HS shipped-source re-probe of 0x080068e0 (via
  boot-hp/reprobe68.py): 212 cases, 0 divergences, 65/72 —
  HS's recorded figures exactly; 0x080068b0 PASS 5/5 (HP's
  record). The probe changes are inert for records without a
  declared model (the hook is installed only when a record
  declares one; the new DIRECTED_CASES entry is keyed to
  0x0800BB28), and the re-probes cover the shared stubbed-runner
  paths empirically.

## Files

- `decomp/tools/bootregion_probe.py` — MMIO_POLL_MODELS +
  hook + `DIRECTED_CASES[0x0800BB28]` (checkpoint 8ff8b611).
- `decomp/src/boot/boot_0800bb28.c`, `boot_0800c008.c` —
  shipped candidates (correction headers inside).
- `decomp/cwork/results-bootregion-hu.json` — per-row records;
  `decomp/cwork/boot-hu/` — manifests, probe runs
  (probe-hu-2 / probe-hu-bb28-1 / probe-hu-shipped), the hook
  timing experiment, candidate patch script, ledger integrator.
- Dossier §9.10.
