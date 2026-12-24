# RESULTS-GS — optimisation programme end to end (maintainer directive 2026-12-25)

Directive: port the hot paths to Rust after deciding the best
flag combination, benchmark, deliver numbers; the finished
job DONE, AUDITED, VERIFIED, TESTED, WIRED, PROVEN. No new
decomp tranche until this completes. GJ's files untouched
throughout.

Discipline: isolated measurement per item, parity gate per
item, full battery on the final daemon, wiring last, proof
on real adjudicated records through the wired chain.

## Phase 0 — flags decision

GR's matrix (RESULTS-GR §1): (e) -march=native + C-side PGO
7.39 s/record vs (a) baseline 13.87 (−47%); (c) native-only
8.85 (−36%); -Ofast variants measure nothing beyond their
non-Ofast counterparts ((f) −5% noise, (g) == (c)).

GR battery state at GS start (2026-12-25 ~00:47):
- (e) COMPLETE + GREEN: GL parity 46/46 (0 bad of 46,
  detail_equal all), GM fail probe 36/36, GN mutation
  battery semantic 240 / pair 320 / cover 640 — every row
  mismatches=[] (verified from gr-scratch/results-e/*.json
  directly, not from a summary).
- (g2) parity in flight under GR's own agent (gr_gate.py
  running since 23:40); (f2) battery not started.
- §2 of RESULTS-GR not yet written.

(pending GR §2 landing; if GR's agent dies with the battery
unfinished, GS finishes it with gr-scratch/run-battery.sh.)

## Phase 1 — hot-path ports (pending)

## Phase 2 — audit + full verification (pending)

## Phase 3 — wiring (pending)

## Phase 4 — proof on real work (pending)

## Final table (pending)
