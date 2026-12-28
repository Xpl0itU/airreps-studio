# RESULTS-LD — boot caveat acceptance closed (JR treatment) + daemon-route boot sweep census

Task LD does the two things KV's report left open. Part 1
gives the boot track's frame-address caveat acceptance the
JR treatment: the acceptance KV found still live in
`bootregion_probe.py` (RESULTS-KV §2, live-tool warning) is
closed — in the tool's normal mode a frame-caveat divergence
is a FAIL, full stop. Part 2 is the feasibility census for
KV §3's structural bound: of the 125 post-LC C-semantic boot
standings, how many a daemon-route sweep could adjudicate
with the daemon's seeded generator alone, how many need the
probe's directed/steering corpora bridged in, and what that
bridge concretely requires. Part 2 re-adjudicates nothing
and impugns no standing: a coverage shortfall under a
different case corpus measures the corpus, not the
candidate.

Neither ledger was touched.

## Part 1 — the live caveat path is closed

### What was live

`semantic_check_nonleaf`'s stubbed runner carried a port of
verify_band's frame-address classifier (its comment named it
"the CM4 programme's verify_band case"): a sole r0
divergence was accepted when r0 held a stack-window address
on both sides and the orig−cand delta was a single constant
across every case. KV showed it promoted exactly one
standing (0x08004a00, delta 0x418), that the daemon convicts
that candidate (FAIL: r0 differs), and that the acceptance
remained live code any future boot tranche could re-promote
on. It was the only caveat acceptance in the tool (the leaf
runner `semantic_check` has none).

Pre-fix behaviour re-verified on this tree before the fix
(driver: `bp.probe()` exactly as the tranches call it,
gcc13 ladder + semantic, baseline bytes):

- 0x08004a00: tier **C-semantic**, verdict PASS, "steering
  contributed via 2 plan(s); full block coverage 6/6; …
  frame-address caveat: … constant orig-cand delta 0x418
  (verify_band model)", `frame_caveat_delta: 1048`.
- 0x08005dc6 (route control): PASS, 16/16, no steering, no
  caveat — unchanged then and now.

### The fix (bootregion_probe.py only, +54/−14)

- The caveat branch in the stubbed runner now returns
  **FAIL** on a frame-caveat-shaped divergence exactly as on
  any other divergence. The only sanctioned way to pass
  such a record is the ae2run daemon's `relativize_frame`
  compare, which lives outside this tool; no boot-track
  policy declares it, and this change does not create one.
- The old acceptance survives only behind the explicit
  research flag **`BOOTREGION_CAVEAT_RESEARCH=1`**, for
  diagnosis: each accepted case logs loudly to stderr
  (`[LD] CAVEAT RESEARCH MODE: … NOT a standing; the
  normal-mode verdict is FAIL`), and a run that used it is
  downgraded to **INCONCLUSIVE** — which never counts in
  this tool's gate discipline, so a research-mode result
  can never be written as a standing through the tool's own
  tier assignment (`probe()` maps only PASS to C-semantic).
  Non-constant deltas FAIL even in research mode, as
  before.
- Nothing else changed: the `frame_caveat_delta` coverage
  field is retained (always null in normal mode) so the
  results schema — and KV-style censuses over it — keep
  working. Historical tranche drivers that call
  `semantic_check_nonleaf` (boot-ho, boot-hp, boot-hs,
  boot-hv work dirs) inherit the refusal; any re-run of
  them now FAILs a caveat-shaped record instead of
  promoting it.

### Post-fix behaviour (same driver)

- 0x08004a00, normal mode: tier **asm**, verdict **FAIL**,
  detail `r0 differs (orig r0=0x20007FEC cand
  r0=0x20007BD4)` — the daemon's own figures from KV,
  reproduced by the fixed tool. No research logging.
- 0x08004a00, research mode: verdict **INCONCLUSIVE**,
  tier asm, delta 0x418 and 6/6 coverage reproduced as a
  diagnosis, 112 loud log lines (one per accepted case),
  detail stating the result is a research result, never a
  standing.
- 0x08005dc6, normal mode: PASS, C-semantic, 16/16 —
  normal adjudication untouched.

### Regression tests — `decomp/cwork/tools/test_ld.py`, 3/3

JR style (subprocess driver, venv python, `--only`/`--keep`):

- T1: the seeded caveat case (0x08004a00 itself, the only
  record the acceptance ever promoted) refuses in normal
  mode: FAIL, tier asm, no `frame_caveat_delta`, no
  research logging.
- T2: research mode reproduces the era diagnosis (delta
  1048, 6/6) but returns INCONCLUSIVE with tier asm and
  the loud per-case log — it cannot stand.
- T3: route control 0x08005dc6 adjudicates normally
  (PASS, C-semantic, 16/16, delta null).

### Adjacent item, named not touched

`decomp/cwork/tools/cp_recovery.py` (a main-track recovery
script, not the boot tool) carries its own caveat-shaped
acceptance (`caveat_deltas`, ~line 2273). It is outside
this task's brief — the live path in the sanctioned boot
tool is the one KV flagged — and its behaviour is
unchanged. Flagged here for the parent: if cp_recovery is
still a live route to any standing, it wants the same
treatment; nothing in this task's evidence says it is.

## Part 2 — daemon-route sweep census (125 standings)

Method: every post-LC C-semantic row of
`decomp/ledger-bootregion.json` (the on-disk ledger still
shows the pre-LC 126 including 0x08004a00; this census
follows the brief's post-LC population, 126 − 1 = 125) is
classified by what its governing proof consumed — the
ledger proof text (standing of record) plus the governing
`results-bootregion-*.json` record (latest tranche file
carrying a semantic PASS for the address; its
`coverage.steered_plans` labels split directed vs steering
contributions exactly: directed cases are labelled
`directed: …` / `directed HU: …`, steering plans
`steer …`). Script + per-row evidence:
`decomp/cwork/ld/ld_census.py`, `decomp/cwork/ld/ld-census.json`.
Every row carries its evidence line; the classes below were
hand-checked against the proofs, including all 23 C rows
and all 7 rows with no results record.

### Counts

| class | n | meaning |
|---|---|---|
| A-seeded | 34 | non-leaf standings at full block coverage on the seeded differential alone |
| A-leaf | 11 | leaf-runner standings (the leaf differential has no corpora at all; seeded agreement only) |
| **A total** | **45** | **daemon-seeded-generator candidates** |
| B-directed | 23 | full coverage needed directed cases only |
| B-steer | 2 | full coverage needed steering plans only |
| B-both | 8 | both corpora contributed |
| B-corpora-unsplit | 24 | corpora contributed; the governing record (HO/HV-era, no coverage dict) lumps both under "steering contributed via N plan(s)", split indeterminate from the record |
| **B total** | **57** | **need the directed/steering corpora bridged** |
| C-unit | 7 | shared-body unit members; feasibility is the head's (6 heads are B-class, 1 A-class), and a member is not an independently callable span |
| C-interior | 7 | interior entries whose own coverage is partial by construction, carried by entry-state invariants + the head's proof (the soft-float head 0x08005e64 is itself B-directed) |
| C-mmio | 3 | declared MMIO poll models (0x0800b8d4, 0x0800bb28, 0x0800c008) |
| C-assembled | 2 | assembled proofs (0x080068e0, 0x0800c140) |
| C-deadarm | 2 | dead-arm landings (0x08004fe8, 0x08005780) |
| C-entrymodel | 1 | bespoke entry model (0x08006424) |
| C-dualstack | 1 | dual-slot stack-argument steering (0x08008a28) |
| **C total** | **23** | **beyond case corpora entirely** |
| **Total** | **125** | |

Reconciliation with KV §1: KV counted 71 standings
*citing* steering or directed cases in their proofs (a
citation count over the then-126). This census classifies
by governing mechanism over 125: 57 B rows rest on the
corpora, plus corpora-citing specials inside C
(0x08008a28's 8 steering plans, 0x08006424's steered
family, 0x0800c008's steering label, the interior
entries' directed sets). The two counts measure different
things; the class table is the finer instrument.

Caveats that bound what "A" means, stated plainly:

- A is a *population*, not a prediction. The probe's seeded
  generator and the daemon's are different generators, and
  the memory models differ (the probe seeds demand pages
  from (seed, page) over a whole-region overlay; the
  daemon fills out-of-image pages with zeros — KV §3).
  Whether the daemon's generator reaches full coverage on
  each A record is what a sweep measures; this census
  establishes only that no A proof depends on a corpus the
  daemon lacks. KV demonstrated the construction on two
  records (the A-class control 0x08005dc6 PASSes; the
  caveat row FAILs).
- The daemon route as built (KV's construction via
  `ae2run_client.semantic_check_vma_rs`) returns a verdict
  and gates on the daemon's own compare; it does not
  reproduce the probe's block-coverage accounting. An
  A-sweep verdict is therefore a daemon PASS/FAIL per
  record, KQ-style: a FAIL would convict, a PASS
  re-verifies agreement — neither is coverage-identical
  to the probe's proof.

### What a directed-case bridge concretely requires

The daemon job today (via `semantic_check_vma_rs`) takes:
orig/cand span bytes, addr, a case *count* (the daemon
generates its own seeded cases), `returns_value`, a callee
set under an identity stub model, `call_model` (per-callee
`{ret, writes, abs_writes}` specs), `std_pokes` (constant
per-job pokes), `saved_push`, `env_advance`,
`cand_sp_shift`, `relativize_frame`. Missing for the B
class, itemised:

1. **An explicit-case channel.** Directed cases are
   (regs[13], pokes, plan, seed) tuples — 1,367 cases over
   83 entry keys in `DIRECTED_CASES` alone, several
   families built programmatically. The job must accept
   cases as data, applied identically to both sides. The
   tables stay single-sourced in bootregion_probe.py; the
   bridge exports them (KV's driver already imports the
   module as a compiler driver — the same import carries
   the tables).
2. **Occurrence-keyed and default steering.** `call_model`
   expresses by-target return/write specs. The probe's
   plans additionally need by-key (target, occurrence)
   keying (its round-2 search exists precisely because
   by-target plans cannot see Nth-call arms), a default
   plan steering every call exit (the indirect-call form),
   and write-plans keyed by (target, occurrence). Winning
   plans are recoverable from results labels only where a
   coverage dict exists; for the 24 B-corpora-unsplit rows
   the winning plans were never recorded beyond a count,
   so the bridge must either port the probe's plan search
   daemon-side or re-derive plans per row.
3. **Page-seed parity.** Directed cases were derived
   against the probe's seeded page contents; under the
   daemon's zero-fill model some cases will not reach
   their blocks (a corpus difference, not a candidate
   difference). The bridge must give boot jobs the probe's
   (seed, page) page-content function, or re-derive the
   affected cases and record the substitution.
4. **A coverage readout.** The probe gates on full block
   coverage of the original's CFG, unioned across plans,
   with CFG-completeness handling. The client surface
   returns verdict + detail only. The bridge needs per-job
   hit-block reporting against a supplied block map (or an
   equivalent covered/total the driver can union), or B
   verdicts cannot be gated the way the track's proofs
   are.
5. **Entry and return-shape fields.** Interior entries
   (start ≠ span start, separate candidate placement) for
   the C-interior/C-unit rows if they are ever attempted;
   `returns_pair` gating (the job has `returns_value`
   only). ENTRY_POKES-shaped constant pokes are already
   expressible via `std_pokes`. MMIO poll models have no
   daemon analogue at all.
6. **A driver with provenance.** A generalised
   kv_readjudicate.py reading tranche manifests + the
   probe's tables, emitting boot-results-schema records
   with JR-style provenance binding before any output may
   feed a standing.

Items 1–4 are daemon-side (Rust) job-schema work plus
client support; item 2's search port is the largest single
piece. The C class (23 rows) is not a corpus problem —
assembled proofs, dead-arm proofs, entry invariants, MMIO
models and unit structure do not become daemon-adjudicable
with any bridge; they stay on the probe and their bespoke
proofs regardless.

### Costed recommendation

- **Sweep the A class now (45 rows).** The construction
  exists and is validated (KV); the work is generalising
  KV's driver to the tranche manifests and running 45
  daemon jobs at the KV case count, with KQ-style per-row
  treatment of any FAIL. One small tranche. It converts
  KV's structural bound into verified daemon coverage for
  36% of the boot semantic tier — every row whose proof
  never needed a corpus the daemon lacks.
- **Defer the bridge.** It is several tranches of
  daemon-side engineering (items 1–4 + 6) to move 57 rows
  from one sanctioned engine to another, and it buys
  corpus parity, not evidence the probe lacks: the
  corpora are the track's sanctioned standard, HV
  re-probed every promotion from shipped source, and the
  HP regression set (3,110-case class) stands as the
  track's own no-flip evidence. With Part 1 done, no known
  unsound acceptance remains live in the probe, so
  deferral leaves no open unsound path. The bridge pays
  for itself if the boot track reopens for new promotions
  (it would retire the dual-engine split); scope it then,
  against this census.
- **Leave the C class on the probe permanently** (23
  rows): bespoke proofs, not corpus gaps.
- The leave-everything option is not recommended: it
  would keep KV's §3 bound standing over all 125 rows
  when 45 of them can be settled at the A sweep's price.

## §gates

- Name scrub over all LD files (bootregion_probe.py,
  test_ld.py, ld_census.py, ld-census.json, this file):
  0 matches (pattern from ~/workspace/.scrub-name, read by
  grep -f, never printed).
- Ledgers untouched: `git status` on
  decomp/ledger-bootregion.json and decomp/ledger.json
  clean. This task wrote only decomp/tools/
  bootregion_probe.py (the fix), decomp/cwork/tools/
  test_ld.py, decomp/cwork/ld/{ld_census.py,
  ld-census.json} and this file. (Build artefacts under
  decomp/build/bootregion-probe are the probe's own
  outputs; bootregion_build.py --verify regenerates its
  own sanctioned outputs.)
- Boot build unaffected: `bootregion_build.py --verify`
  PASS this run (byte-identical to the corrected
  re-capture, 0x14000 bytes) — the tool change is confined
  to the probe's semantic runner; no build input moved.
- Regression evidence: test_ld.py 3/3 PASS post-fix
  (T1 refusal, T2 research-mode containment, T3 route
  control); pre-fix promotion of the T1 case re-verified
  on this tree before the fix (tier C-semantic, delta
  1048) so the refusal is measured against the real
  behaviour, not the record alone.
- Counts re-derived: census population 126 C-semantic on
  disk − 1 (0x08004a00, post-LC) = 125; classes
  A 45 (34 + 11), B 57 (23 + 2 + 8 + 24), C 23
  (7 + 7 + 3 + 2 + 2 + 1 + 1); 45 + 57 + 23 = 125.
  Headline after LC stands as KV computed it: 134 in C
  of 154 (9 C-byte + 125 C-semantic), 20 asm — this task
  changed no standing.
