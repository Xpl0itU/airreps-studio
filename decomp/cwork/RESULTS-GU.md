# RESULTS-GU (draft — pool numbers pending)

## §1 Daemon admission (host-CPU incident, handled per the override)

The shipped ae2run binary (GT's on-host rebuild, md5
4126a8c3) SIGILLed on the first smoke job on the current
host (AMD EPYC 7D13 exposing avx/avx2 only, no AVX-512 —
the third host-flag change in two days). Per the
maintainer override (no Python fallback for
adjudication): the binary was rebuilt on-host with the
crate recipe (decomp/tools/ae2run/build.sh --pgo; fresh
target dir), new md5 c3f1f863, and re-admitted only
after the full gate: GL parity 46/46 forced-fresh
(5,888 per-case outcomes, zero disagreements) + GM fail
probe 36/36 (zero mismatches). During the first parity
run the daemon process died at record 35 of 46 (box
memory pressure: the daemon's RSS plateaus ~1.24 GB and
the box was fully loaded); the 12 affected records were
re-run on a fresh daemon and parity completed 46/46.
Fresh-daemon repetition of the slowest record class
(15/15 jobs) confirmed the death was environmental, not
a binary defect. Task GV's structural layer landed
mid-run (fork 606ab8fd: ae2run_host resolver, gv_admit,
daemon respawn/retry in the shims, chain guard refusing
Python adjudication) and was adopted at the fix-set
stage boundary; every GU verdict rests on daemon runs.
A runtime restart mid-pool killed both shard processes;
both resumed from their per-record checkpoints with no
verdict lost.

## §2 Item 1 — formed-chain tooling fixes

Three deterministic classes from GJ §6 / GT, all fixed
in decomp/cwork/tools/ft_formed.py, all
regression-proven on the 16 known records (GJ 12 + GT
4, deduplicated):

(i) __aeabi FP helpers — ROOT CAUSE: the originals are
HARD-FLOAT (VFP instructions inline, verified by
disassembly of all 7 records); the formed chain built
their candidates soft-float, so GCC emitted __aeabi_*
calls that exist nowhere in the image and the link
step raised. FIX: compile_candidate now detects the
generator's FP bit-view render (_f32/_u32f helpers) in
the candidate source and builds it with the FP_HARD
flag swap (the verify_band/verify_dn mechanism), with
the nm libcall check enforced. Records: 0x081dd6e8,
0x082452a4 PROMOTE C-semantic; 0x081e1900, 0x082440f8,
0x0825f434, 0x082613ec, 0x0833f590 adjudicate to
coverage-partial on the merits.

(ii) '0x-000000N' negative-literal parse — ROOT CAUSE:
derive() formatted globals keys from negative gaddr
values (base 0 + negative displacement, unmodelled by
the sweep) without masking, and int(gkey, 16) raised at
the parse sites. FIX: mask to 32 bits at the format
site and at the four solver lookup sites; wrapped
addresses are neither RAM nor flash, so case formation
skips them like any unseedable global (verified: the
wrapped keys are produced and handled). Records:
0x0823ae2a, 0x082c3a3c PROMOTE C-semantic; 0x0823d41c,
0x08246e18 coverage-partial; 0x0830fb50 FAIL (a genuine
formed divergence on the merits); 0x081f3d74
coverage-partial.

(iii) UC_ERR_WRITE_UNMAPPED as exception — CONVICTED
SHAPE: the formed scratch image for 0x0820ca18 is
65,537 bytes, one byte past the 64 KB modelled
VMA_SCRATCH window; the setup write faults identically
in both backends (Python ae2._run_vma mem_write and
the daemon job). FIX: in run_case's daemon branch, that
error with an oversize image converts to the run
outcome "skip" (the image is shared by both sides; the
case is unrunnable by construction); any other job
error, and this error with an in-bounds image, stays
loud. Records: 0x0820ca18 no-comparable (every formed
case carries the oversize image); 0x08303d38
coverage-partial on the merits.

Runaway: 0x08294f04's formed run still does not
terminate; contained by the per-record 360 s wall clock
in the fix-set driver and classed as a tooling-limit
stay, as in GJ.

Sweep (no-regression): 12 previously-green formed
records re-run through the fixed chain — all 8 records
whose origin promotion came from the formed chain
re-verify C-semantic identically; 3 records in the
sample had been promoted by the STD chain in their
origin tranches (0x081cced4, 0x081cd028, 0x081cc814)
and return coverage-partial under the formed chain,
which is a different, coverage-gated test and does not
contradict their std promotions (they are already in C;
GU does not touch them). GL parity + the GM fail probe
on the admitted daemon cover the runner side.

## §4 Item 3 — the 0x082355bc divergence: CONVICTED

Compare-environment shape. The record (population-B,
not a census row) is an 816-byte function whose entry
at 0x082355bc is a trampoline (body at 0x08235834);
the GI population carried a truncated 194-byte span.
The pipeline/formed FAIL (case 0: orig r0=0xFFFFFFF1,
cand r0=0x20007B60) reproduces exactly when the
function's two in-range callees (0x08235620,
0x082357f0) are NOT declared: the original executes
the real callee code in-image while the candidate's
ext_ bindings take the harness stub, whose modelled
return is the buffer pointer 0x20007B60. Under GH's
declared model (816-byte span, linked candidate,
callees declared, frame relativized) the record
PASSes identically on BOTH backends — 109 comparable
cases, 19 skipped, detail equal to
adjudication-gh-x.json. Not a candidate defect (the
candidate matches on every comparable case under the
declared model) and not original-side behaviour (the
original is consistent; the environment changed
around it). The candidate is exonerated; the record's
standing verdict remains the GH coverage-partial stay
under the declared model.

## §3 Item 2 — the coverage-partial pool

Population derived from the ledger (gu_population.py):
every asm row whose recorded reason is a coverage-
partial stay — 2,256 rows; 2,115 with a harvestable
candidate prior (GJ 1,047, FZ 472, GI 346, FR 113, GT
94, FS 32, FQ 5, FT 4, FW 2) and 141 without (65 unit
rows, 76 whose origin tranche recorded no prior).

Main run (gu_run.py, GI steering vocabulary + GI_EXT,
wired daemon, two shards, per-record checkpoints):

  2,115 records: 96 PROMOTE C-semantic; 2,006
  coverage-partial; 11 FAIL (divergence stays, named
  in the payload with their fail details); 2 contained
  non-terminating records classed as tooling-limit
  stays (0x0826f72c, 0x08282810 — drivers contained
  after >1,500 s each, checkpoints intact, shards
  resumed past them). 158,648 comparable formed cases,
  29,644 steering tries, 5,932 joint tries. Block
  coverage across the pool: 22,477 of 35,177 blocks.

No-prior 76: candidates recovered from the on-disk
generator output (all 76 in cwork/dp/; the origin
tranches had recorded no prior). The dp/ vintage names
its entry func_<addr>; gi_formed now honours the
candidate's own definition name (narrow, general:
existing fn_ candidates are unaffected). Outcomes:
52 coverage-partial, 12 FAIL, 12 no-comparable — all
honest verdicts on the merits. The 65 unit rows follow
their unit heads (head addresses verified against the
ledger reasons 65/65; where the head ran in GU its
outcome is quoted in the unit entry).

The ceilings stand. Diagnosis over the pool's
uncovered blocks (joint_diag): no-operand provenance
5,673; no path within 12 edges 1,465; fixed-value
gates 1,190; joint draws where the original does not
complete 1,164; predicate sets with no common value
1,101; logic/shift gates the solver does not invert
151; the named remainder under 100 each. No new
mechanism was introduced: the run's yield came from
re-running the whole pool cleanly on the admitted
daemon with the full vocabulary (GJ/GT-era runs had
finished parts of the pool under daemon-death/Python
weather). The one named unbuilt mechanism remains
GI's M1 (per-target call_model ambiguity) — it
changes the runner contract in both ae2_probe and the
Rust daemon and was out of scope here; it is named
again for the successor.

## §5 Census effect

Promotions: 96 (pool) + 4 (fix set) = 100, all
C-semantic. Payload: 2,273 entries (2,115 pool + 16
fix set + 141 no-prior + 1 item-3 record). S865 moves
from 6,991 in C of 11,276 active census (62.0%) to
7,091 in C of 11,276 (62.9%) on the parent's
integration; 4,185 asm rows remain, every one
class-diagnosed. Stays re-classed with current
reasons: 2,058 coverage-partial (2,006 pool + 52
no-prior), 24 divergences (11 pool + 12 no-prior + 1
fix set), 13 no-comparable (12 no-prior + 1 fix set),
65 unit, 3 tooling-limit (2 pool + 0x08294f04).

## §gates

(a) Promotion headers vs raw chain output: checked
    14 promotions (>=10% sample of 100, plus all 4
    fix-set promotions): comparable counts, block
    coverage and staged bodies all equal the raw
    runs — PASS.
(b) Counts re-derived from the raw files: payload
    promotions (100) == raw promotions (100),
    symmetric difference empty; every census payload
    entry has a raw run except the contained-timeout
    record 0x08294f04 (classed, §2) — PASS.
(c) Staged sources syntax-checked as a set: 100/100
    clean under arm-none-eabi-gcc -fsyntax-only
    (also checked individually at staging) — PASS.
(d) Name-scrub: payload, staged sources and this
    file scanned — 0 hits — PASS.
(e) Confinement build with the sources staged:
    build_segment.py --model 865 --baseline custom
    reports confinement_pass: true, all 8,012 diff
    bytes inside the change set, none outside —
    PASS (pre-integration; the parent's
    post-integration rebuild decides).

Incidents: §1 (daemon SIGILL + on-host rebuild +
admission; one environmental daemon death during the
parity run, records re-run; one runtime restart
mid-pool, both shards resumed from checkpoints; two
non-terminating records contained and classed).
No Python adjudication anywhere: every verdict in
this payload rests on a daemon run (the Python
runner served only as the parity/fail-probe
reference in the admission gate and the item-3
investigation, where it agreed with the daemon on
every configuration tested).
