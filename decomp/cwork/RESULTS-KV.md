# RESULTS-KV — boot-region ledger audit for the Python paths JR closed (U1–U3)

Task KV asks KQ's historical question of the boot track: KQ
(RESULTS-KQ §4) flagged that `decomp/ledger-bootregion.json`
carries its own frame-address caveat entries
(results-bootregion-ce.json, results-bootregion-cn.json). Does
any boot standing rest on one of the three Python adjudication
paths Task JR closed (RESULTS-JR §3)?

**Headline: yes — exactly 1 standing, convicted by daemon
re-adjudication. The boot headline after the proposed
correction: 134 in C of 154 (9 C-byte + 125 C-semantic),
20 asm** (was 135 of 154: 9 + 126, 19 asm). The fq_steer
class is empty on this track; the U1 class is empty as far as
the artefacts can show, with the structural bound stated
in §3.

Re-adjudication ran on the ae2run daemon only
(`ae2run_client.semantic_check_vma_rs`, default daemon mode —
the run's recorded env has AE2RUN_GROUND_TRUTH and
AE2RUN_CHAIN both unset), with inputs taken from the boot
track's own sanctioned artefacts: original bytes from
`decomp/build/bootregion/probe-baseline.bin` (the pre-tranche
source build; `bootregion_build.py --verify` re-run this
task: PASS, byte-identical to the corrected re-capture),
the standing candidate's shipped source compiled exactly as
bootregion_probe.py compiles it (gcc13@-Os, VMA-linked at
the real address), and the callee set from the tranche
manifest / ledger. bootregion_probe.py was used solely as a
compiler driver; no Python differential adjudicated anything.
Run artefacts: `decomp/cwork/kv/` (driver + daemon output).
Neither ledger was touched.

## 1. Census (deliverable, regardless of outcome)

### U2 — the frame-address caveat (verify_band classifier class)

Method: the literal `frame_caveat_delta` field across every
boot results file (by/ce/cn/hn/ho/hp/hr/hs/hu/hv), the
"frame-address caveat" narrative string in results and
ledger proofs, and every row's full c_conversion prior chain.

The boot track never called `verify_band.classify_frame_address`
(or its verify_dn/verify_do inheritors — zero mentions of any
of the three anywhere in the boot ledger or results). What it
has instead is a **port of the same acceptance rule inside its
own sanctioned tool**: bootregion_probe.py's stubbed runner
accepts a sole r0 divergence when r0 holds a stack-window
address on both sides and the orig−cand delta is a single
constant across every case — its code comment names it "the
CM4 programme's verify_band case". That is the classifier JR
closed, re-implemented in the boot tool, and it promoted
exactly one standing:

| address | by | delta | evidence |
|---|---|---|---|
| 0x08004a00 | Task CE (restated Task CN) | 0x418 (1048) | `frame_caveat_delta: 1048` in results-bootregion-ce.json and results-bootregion-cn.json (the only non-null value in any boot results file); ledger proof cites "frame-address caveat: r0 is the function's own frame address on both sides, constant orig-cand delta 0x418 (verify_band model)" |

Census count: **1 row**, standing C-semantic. No prior in any
other row's chain cites the caveat.

### U3 — fq_steer / steered confirmations

`fq_steer` proper: **0 rows.** The string appears nowhere in
the boot ledger, the boot results files, or the boot tranche
manifests; fq_steer never ran on this track.

The boot probe's **native steering** is a different class and
is censused as such, not folded into U3: **71 current
C-semantic standings** cite steering or directed cases in
their proofs. This is not the U3 defect, for the reasons KQ's
standard requires stating plainly: U3's defect was a *side
path* — fq_steer's steered confirmations were produced by
Python strict compares *instead of* the standard chain's
daemon verdict. Boot steering is inside the track's one
sanctioned tool, has been part of its standard gate since
Task CE, and its steered cases are compared by the same
differential as the seeded cases, with coverage gated on the
original's blocks. The class is named here so the count is on
record; no row in it is impugned by this audit. (The residual
structural fact about the whole boot semantic tier is §3.)

### U1 — ae2run_probe Python fallback (via fp_probe / probe_fn_rs)

Census: **0 enumerable rows.** The boot track never used
ae2run_probe, fp_probe, or probe_fn_rs — every boot tranche's
recorded tool is bootregion_probe.py (BY/CE/CN) and its later
extensions (HN–HV). bootregion_probe has no fallback tier:
C-byte only on byte equality, C-semantic only on a semantic
PASS, INCONCLUSIVE never counts (its docstring's gate
discipline). There is no side path in this track for a U1 to
hide in. The residual risk is structural, not enumerative —
see §3.

### Adjacent items examined and excluded (named, not silent)

- **0x08008a28** (Task HV): its proof contains the words
  "_frame address" — but that is the dual-slot stack-argument
  steering mechanism (caller stack-arg slots poked at the
  original's real-stack address and the candidate's _frame
  address), not an r0 frame-address caveat. No caveat is
  cited; the differential itself passed 17/17. Excluded.
- **0x0800c140** (Task HV2): an "assembled proof" — the
  record's own proof discloses that the standard gate FAILs
  on exactly one word (a frame-layout-dependent store) and
  that a bespoke differential + a dead-arm proof carry the
  standing (51/52 + 0x800c272 unreachable). Not U1–U3-shaped:
  no closed path produced it, and its non-standard shape is
  disclosed in its own proof text. Named here for the parent
  (the KQ §4 treatment of 0x081e64c0 is the precedent);
  this audit takes no action on it.

## 2. Re-adjudication — per-row outcomes

### Route control — 0x08005dc6: PASS (the route is live)

Before the census row was read, a clean boot standing was run
through the identical construction (Task CN record: plain
PASS proof, coverage 16/16, no steering, no caveat; shipped
source, gcc13@-Os VMA-linked, callees [0x080045e0, 0x08005118,
0x08005658]): **daemon PASS, 128 seeded cases, registers +
non-stack memory writes identical (callee-stub model)**. The
daemon route adjudicates boot spans; a verdict against the
census row is the record's, not the route's.

### U2 census row — 0x08004a00: CONVICTED (daemon FAIL)

Daemon, standing candidate, gcc13@-Os, 128 seeded cases,
callees [0x0800495a, 0x080049b0] (`cwork/kv/kv-daemon-out.json`):

> FAIL: case 0: r0 differs (orig r0=0x20007FEC cand r0=0x20007BD4)

The divergence is the frame-address echo at exactly the
era's recorded constant delta: 0x20007FEC − 0x20007BD4 =
0x418 = 1048. Without the caveat acceptance, the daemon
verdict is FAIL — the same shape as KQ's 13 U2 convictions.
Daemon-proven tier: **asm** (the raw differential tier).
The payload carries the demotion in the brief's prescribed
shape (asm + the daemon figures).

Diagnostic only (not the verdict): the daemon's
`relativize_frame` compare (the Task DY rule) PASSes this
candidate with the single delta class 0x418 — confirming
the sole divergence is the frame echo. As KQ §3 said of the
main-ledger family: the candidate is not shown to be wrong
code; what is convicted is the *proof route*. Re-earning
this standing needs the relativized compare adopted as a
declared mechanism for the boot track — verify_band does not
use it and no boot-track policy declares it today; that is a
programme decision for the parent, not this audit's.

### Tally

Census rows re-adjudicated: **1 — convicted-FAIL.**
Payload `decomp/cwork/adjudication-kv.json`: 1 correction
entry (form asm, `kv_outcome: convicted-FAIL`). Like KQ's 17,
it is a deliberate demotion of a row currently in C; at
integration it needs the parent's explicit handling, since
the standing merge guard refuses to let a stay-shaped entry
overwrite a C row.

**Build impact of the correction: none.** The boot build
compiles only the 9 C-byte rows (`src/boot/cbuild.json`);
0x08004a00 is not among them. A C-semantic row's source
lands alongside with its .byte body kept as the build input
either way, so demotion changes ledger truth only;
`bootregion_build.py --verify` is unaffected (PASS this run).

**Live-tool warning for the parent:** the caveat acceptance
is still live code in the sanctioned boot tool
(bootregion_probe.py, the stubbed runner's caveat block).
Any future boot tranche run with the current tool can
re-promote on the caveat. JR closed the main programme's
classifier in the tool; the boot port wants the same
treatment (refuse, or gate behind an explicit declared
mechanism) — a tooling change outside this audit's brief,
named here so it is not lost.

## 3. The class the census cannot see (step 3) — bound, not hidden

The honest structural fact: **every boot C-semantic standing
(126 rows) rests on bootregion_probe.py's Python Unicorn
differential**, because that is the boot track's only
sanctioned semantic engine. The ae2run daemon was built
against the app image (its FLASH_OF_RAW0 is 0x08122000 —
above the entire boot region [0x08000000, 0x08014000)), and
no daemon route exists in the boot track's tooling. This is
not a U1–U3 finding: no side path bypassed a daemon standard
that existed for this track; the probe is the track's
standard gate, applied uniformly from BY through HV, with
INCONCLUSIVE never counting as a pass. But the audit does
not pretend the daemon has re-verified the boot tier. What
bounds the risk:

- This task constructed a daemon route from the sanctioned
  inputs (span bytes supplied explicitly; the daemon fills
  out-of-image pages with zeros, a model difference from the
  probe's whole-region overlay) and it adjudicated both
  records run: the clean control PASSes, the one caveat row
  FAILs. The route is demonstrably usable for boot spans
  whose proofs rest on the seeded differential alone.
- A full 126-row daemon sweep is **not** claimed and would
  not be meaningful as-is: many boot proofs reach full
  coverage only through the probe's directed-case and
  steering corpora (the 71-row class in §1), which the
  daemon's seeded case generator does not reproduce. Such
  rows would return coverage-partial for corpus reasons —
  the KQ "convicted-partial" shape would measure the case
  corpus, not the candidates. Extending the daemon route
  with the boot corpora is a separate tranche decision.
- HV's integration re-probed every promotion from its
  shipped source, and the HP regression set (3,110-case
  class) stands as the track's own no-flip evidence; both
  are recorded in RESULTS-HV §Gates.

Within the audit's actual scope — standings resting on the
three closed paths — the census is complete: those classes
are enumerable on this track (a results-file field, a proof
citation, a tool name), and all of them are now
re-adjudicated or shown empty above.

## §gates

- Name scrub over RESULTS-KV.md, adjudication-kv.json and
  the cwork/kv/ artefacts: 0 matches (pattern from
  ~/workspace/.scrub-name, read by grep -f, never printed).
- Ledgers untouched: `git status` on
  decomp/ledger-bootregion.json and decomp/ledger.json
  clean; this task wrote only cwork/kv/*,
  adjudication-kv.json and this file. (The build directory
  artefacts bootregion_build.py --verify regenerates are
  the sanctioned tool's own outputs.)
- Daemon-mode evidence: kv-daemon-out.json records
  AE2RUN_GROUND_TRUTH and AE2RUN_CHAIN both unset for the
  run; the only engine that returned a verdict is the
  ae2run daemon (the relativize run is labelled diagnostic
  in the artefact and in §2).
- Sanctioned-input evidence: bootregion_build.py --verify
  PASS this run (byte-identical to the corrected
  re-capture, 0x14000 bytes); original bytes read from
  probe-baseline.bin, never from the capture.
- Counts re-derived from raw outputs: census = 1 U2 row
  (frame_caveat_delta non-null in exactly 2 results
  entries, both 0x08004a00) + 0 fq_steer rows + 0 U1 rows;
  outcomes: 1 convicted-FAIL, 0 stands, 0 partial,
  0 unverifiable among census rows; control 1 PASS.
  Headline arithmetic: 135 − 1 = 134 in C of 154
  (9 C-byte + 125 C-semantic), asm 19 + 1 = 20.
  Payload rows: 1, matching the tally.
