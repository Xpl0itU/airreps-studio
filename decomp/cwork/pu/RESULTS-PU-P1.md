# RESULTS-PU-P1 — Phase 1, tranche 1: the boot wall wired, the fault PC reconciled, engine hygiene audited

Coordinator synthesis of RESULTS-PU-P1-W1.md (fault-PC
reconciliation), RESULTS-PU-P1-W2.md (wiring + re-run +
re-pin + controls) and RESULTS-PU-P1-W3.md (engine
hygiene), all in this directory on branch pu-tooling.
Shard reports carry the full evidence; this file is the
verdict layer. Nothing flashed; no daemon pin/resolver,
no ledger, no PR files touched.

## Headlines

1. **There were never two fault PCs.** The "discrepancy"
   (0x081e50d2 vs 0x081E5A82) is a decimal→hex
   transcription error in report prose, born in
   RESULTS-NX-S1.md and propagated through LO, JV2, LX,
   MS*, OV and PU's own Phase 0. The harness's only fault
   PC is **0x081E5A82**. One wall, one name, from here on.
2. **The acceptance boot leg now runs the mapped
   configuration, declared in every trace.** The registry
   fault is absent on all four images run. Stock's new
   endpoint is the NVDM-scan line-501 assert crash at
   cycle 37,198,443 — the leg is re-pinned to it, with
   attribution, and the erased configuration survives
   only as an explicit opt-in that reproduces the old
   endpoint verbatim.
3. **The candidates do not reach stock's new endpoint —
   and that is a finding, not a pin defect.** v7 A/B
   fault earlier on a RAM2 read of unmapped 0x142C0000;
   v8 faults earlier still, executing erased bytes at
   0x240. Both are open adjudications (model gap vs
   candidate defect), handed to Task PR in W2 §6 and
   recommended as tranche 2's first work (below).
4. **No function-gate verdict moved.** Before/after
   controls are byte-identical (see Controls).
5. **Engine hygiene: both flagged traps are clean
   negatives on our engine/pattern, with the experiments
   shown.** Engine pinned and runtime-verified:
   Unicorn native **2.1.4** on both harness paths.

## Item 1(a) — fault-PC reconciliation (W1)

- Harness ground truth: the acceptance leg emits the
  fault PC as a JSON number: **136206978 = 0x081E5A82**,
  the binary search's probe load (`ldr.w r7, [r6, r4,
  lsl #3]` at 0x081E5A82; stacked PC 0x081e5a82, stacked
  LR 0x081e5c03, r12 = 0x1420B610 + 0xFFFFFF×8 =
  0x1C20B608, fresh-captured). 0x081e50d2 = 136204498
  appears in no machine output; at that address sits
  `ldr pc, [sp], #4`, a return-by-stack that reads SP,
  never 0x1C20B608, and is not on the faulting path.
- The harness samples `core.pc` in `onFault` before
  exception entry (machine.ts:357), so no
  stacked/return-PC reading exists in the harness —
  frame-accounting variants are excluded by
  construction; fresh runs of both the acceptance
  configuration and the dissection's erased
  configuration produce the identical event in every
  field. Verdict: category (i), stronger form — a
  prose transcription error, not two readings of one
  fault and not two faults.
- Erased-configuration fault event, exact, for any
  future citation: {cycle: 6938006, exc: 5, addr:
  0x1C20B608, pc: 0x081E5A82}. Downstream prose that
  repeats 0x081e50d2 (JV2/LO/LX/MS*/NX-S1/OV/P0/P0A) is
  flagged in W1, not edited — historical records stay
  as written; the correction lives here and in W1.

## Item 1(b) — wiring (W2)

- Step 0: `bootregion.bin` built via the standing path
  (81,920 B, sha256 f0860892…), byte-identical to the
  corrected re-capture (the --verify capture leg; the
  reconstruction leg could not run — reconstruction.bin
  absent in pu-wt, named). Mapped `bootregion.test.ts`
  un-skipped: 3/3 passed, registry fault absent, BEFORE
  any wiring.
- `emulator/cli.ts` boot mode now maps the source-built
  region by default; a missing bootregion.bin is a hard
  exit 2 (no silent erased fallback). The erased
  configuration is the explicit opt-in
  `--erased-boot-region`. `build_custom_firmware.py`'s
  `boot_trace()` rides the CLI default and
  `trace_summary()` carries the declaration into audits.
- The configuration statement, verbatim in every trace:
  `mapped (source-built boot region at flash phys
  [0, 0x14000): decomp/build/bootregion/bootregion.bin)`.
- Boundary respected: the registry model was NOT
  modified — it proved right against stock evidence
  (stock crosses the registry and reaches the
  Phase-0-named wall).

## Item 1(b) — boot leg re-run, mapped configuration

Via the leg's own `boot_trace()`, 50M-cycle budget,
package hashes verified against the JV4/OZ published
values (W2 §3 carries the full table + trace paths).

| image | insns total | insns past cycle 6,938,006 | registry fault | endpoint / next blocker |
|---|---|---|---|---|
| stock .10 | 23,129,684 | 19,736,902 | ABSENT | Line-501 assert crash {exc 6, addr 0xFFFFFFF1, pc 0x08267E62} @ cycle 37,198,443; handler cycles to budget (end pc 0x4000A6A, ipsr 6). Next past it: the B-1 accepted unknown — stands, no new blocker on stock. |
| v7 A | 23,091,725 | 19,697,901 | ABSENT | BusFault @ cycle 27,825,526: RAM2 code at 0x14200CDC reads unmapped 0x142C0000; ends in BusFault context (0x08309B52, ipsr 5). Never reaches stock's assert. Model gap vs trajectory defect NOT adjudicated (W2 §6 Q1). |
| v7 B | 23,091,725 | 19,697,901 † | ABSENT | Identical to A in every trace field. |
| v8 | 24,195,325 | 20,801,941 | ABSENT | UsageFault @ cycle 6,929,369 — 8,637 cycles BEFORE the old erased fault point: execution transfers to 0x240, inside the boot region's erased extent, and executes 0xFFFFFFFF (end 0x40005F6, ipsr 6). What transfers it there is NOT adjudicated (W2 §6 Q2). |

† v7 B's past-cycle count inferred from a full trace
identical to A's in every reported field; the @-cycle
measurement ran on A only. Stated in W2, not hidden.

Erased opt-in regression (stock): 24,002,595 insns,
end pc 0x4000920, fault event exactly {6938006, 5,
0x1C20B608, 0x081E5A82} — the old endpoint reproduced
verbatim under its declared configuration.

## Item 1(c) — re-pin (W2 §5)

- `build_model()`'s boot comparison now requires both
  traces to declare "mapped" (fails closed otherwise)
  and pins stock's mapped endpoint: same "budget" stop,
  same single stock fault event in (exc, addr, info,
  pc) — the line-501 assert crash — same end exception
  context (ipsr). The end PC is explicitly NOT an
  endpoint identity (it is the handler's phase at the
  budget cut). The +74/+1 insn delta of the erased era
  is recorded as superseded, not pinned: it was
  measured on the erased trajectory and does not
  transfer.
- Attribution is written in place in the comparison
  block: configuration, fault identity, why it changed,
  citation to the W1 reconciliation.
- Consequence, plain: on current evidence v7-class and
  v8-class candidates do NOT meet the re-pinned
  profile. The hand-off to Task PR is W2 §6 (report
  text only; no PR files touched). Flagged-not-fixed:
  `src/lib/custom-manifest.json` still carries a past
  build's erased-configuration audit — a generated
  record, rewritten by the next build, not hand-edited.

## Controls — the boot change moved no function-gate verdict

Standing sample, before (untouched tree) vs after
(wired tree), identical invocations:
- `fn_diff_test.py 0x0834615c --corpora a` →
  UNTESTABLE on BOTH sides, byte-identical verdict
  text: the daemon admission gate fails first
  (hostsig 999f08362a63de18) — a pre-existing PQ-lane
  state, present before the change and unmoved by it.
  Honest limit: this leg proves "no delta", not "the
  sample passes" — the sample cannot pass while the
  daemon lane is in that state, which is PQ's to close.
- `cm4.test.ts` AH4: 4 passed / 65 skipped, both sides.
- Delta: **none.** Expected and obtained — the wiring
  touches only cli.ts boot mode and the build script's
  boot leg, neither of which the function gates import.

## Item 2 — engine hygiene audit (W3)

Engine exercised: the Python gate harness (fn_diff /
ft_formed / pipeline) on the venv Unicorn binding, plus
a source audit of the Rust runner. The retired
production daemon was not run (PQ's lane).

(a) **Version pin: Unicorn native 2.1.4, runtime-
verified on both paths.** Python: venv wheel 2.1.4,
`uc_version()` → (2, 1, 33621247). Rust ae2run:
Cargo.toml range "2.1", Cargo.lock crate 2.1.5 whose
vendored native library tops at 2.1.4. Recorded: the
pin is a range on the Rust side, an exact wheel on the
Python side; the native version actually executed is
2.1.4 in both cases.

(b) **TB-cache invalidation: the trap is real on this
engine; our standing harness does not stand in it.**
Smallest experiment (committed: hygiene_exp.py): on a
reused instance, host-writing `movs r0,#2` over
previously executed code leaves stale code running
(r0=1); `uc_ctl_remove_cache` restores correctness
(r0=2). Exposure audit: `ae2_probe._run_vma` and
`pipeline._run_one` build a fresh Uc per run with all
code writes before the single emu_start; mid-run host
writes are data-only environment modelling on an
instance that is then discarded. The Rust runner's
pooled path already restores + remove_caches
host-written image pages and the per-run code overlay
(runner.rs `Ctx::host_img`). Exposure-scope
statement: **no standing verdict class ran under the
affected pattern** — the exposure requires instance
reuse across host code writes, which no standing
runner does. No fix applied (none owed); the
future-reuse rule is recorded in W3: any future pooled
or reused-instance runner must remove_cache every
host-written code range before re-execution.

(c) **Exec-page store tax: clean negative.** All
regions in both harnesses are mapped PROT_ALL today.
Interleaved A/B on the venv engine (clean-load final
run; contended runs discarded as noise and named as
such): same-address 5M-store loop, EXEC vs RW —
0.94× median / 1.04× min; walking 2M-store loop —
1.08× / 0.99×. Inside noise; the reporter's ~15× is an
x86-loop figure and does not reproduce on this
engine/arch/pattern. No marking change: expected gain
~0, and demoting demand/RAM pages carries fetch-fault
verdict risk. Named limit: long Unicorn runs here are
gate batches dominated by fresh-instance 16 MB image
setup, not guest stores — the tax, if it ever applies,
does not apply there. Revisit only if the engine is
upgraded.

## What moved, what can now be proven, what's next

- **Which wall moved:** the boot wall moved from cycle
  6,938,006 (erased-registry fault) to cycle
  37,198,443 on stock (the NVDM line-501 assert) —
  19,736,902 more instructions of real boot are now
  inside the acceptance leg's evidence. The B-1
  accepted unknown still stands past the assert.
- **What can now be proven that couldn't before:**
  every acceptance boot claim is about one named,
  declared configuration; the erased endpoint is
  reproducible on demand under its opt-in; stock's
  mapped endpoint is pinned with attribution for PR's
  successor acceptance to cite; and two suspected
  silent-wrongness/slowdown traps in the engine layer
  are closed with experiments, one with a binding rule
  for any future runner design.
- **What the next tranche should be:** first, the two
  adjudications W2 §6 leaves open — (Q1) v7's RAM2
  read of 0x142C0000: emulator window-model gap or
  placed-set trajectory defect; (Q2) v8's transfer to
  0x240 in the boot region's erased extent. These
  decide whether the mapped-boot faults belong to PU
  (model) or PR (candidates), and PR's successor
  acceptance cannot close until they are answered.
  Then backlog item 3 (tail-target callee declaration
  in the formed harness), with item 7 (per-access MMIO
  classification at the assert wall) as the follow-on
  if the assert wall itself is to be crossed rather
  than pinned.

Artefacts: wiring + re-pin on pu-tooling (fd264edc5),
boot traces decomp/cwork/pu/w2/, hygiene experiment
decomp/cwork/pu/hygiene_exp.py. bootregion.bin is a
git-ignored build output — present in pu-wt; any other
worktree must build it (decomp/tools/bootregion_
build.py) before the mapped leg runs there, and the
leg now fails closed (exit 2) if it is absent.

Token-savers: rtk 38 calls, ctx 0 calls (workers W1 18,
W2 8, W3 12; coordinator synthesis used direct reads).
