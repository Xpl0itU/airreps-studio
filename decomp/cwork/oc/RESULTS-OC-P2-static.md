# RESULTS-OC-P2 (static leg) — the exit-tail-call class across the C census

Task OC Phase 2 (static leg), 2026-12-30. Detector:
`decomp/cwork/oc/detect.py`; per-record output:
`decomp/cwork/oc/phase2-census.csv` (7,441 rows); run stats:
`decomp/cwork/oc/phase2-stats.json`. Method per the OC brief:
stock-span block graph per record, exit tail branches classified
by target (real callee / constant loader / mid-function block /
RAM-ROM veneer / unknown), C twin checked for any call to the
tail target (twin sources in-tree or recovered from git history —
42 records took the recovery route, listed in
`decomp/cwork/oc/need-recovery.json`).

## Denominators

| Population | n |
|---|---|
| In-C census (ledger rows with a c_conversion standing) | 7,441 |
| Records with ≥1 exit tail branch | 2,431 |
| **Affected** (≥1 exit tail to a real-callee / mid-function / veneer target the C twin never calls) | **2,095** |
| — of which already NX-convicted | 66 |
| — of which NEW (not in NX's FAILED set) | 2,029 |
| Rendered clean (every exit tail target is called by the twin, or loader-class only) | 204 |
| Records with ≥1 UNKNOWN-class exit (register-indirect target, runtime-decided; not counted affected) | 122 |
| Twin source not found anywhere | 1 |

The 2,095 is a STATIC candidate population, not 2,095 proven
defects: the detector cannot see reachability of the exit under
the gate corpora, nor whether a dropped callee is a no-op on
every reachable state. It is the queue-by-name for dynamic
confirmation under the Phase-0 fixed runner. NX's proven
convictions inside it: 66 of its 77 FAILED (the other 11 are
non-tail classes: branch inversions, the fuzz fault, the
frame-geometry and placement singles, missing-argument/mid-body
cases).

## Control-set check (known positives)

Control = NX's placed tail-class convictions. Of the 59
FAILED-and-placed records outside the six named non-tail
singles, 3 are §1.2 missing-argument/mid-body cases
(0x082cacec, 0x08308ad0, 0x0833f324) — not exit tail calls,
correctly not flagged. Of the remaining 56 true tail-class
convictions the detector flags **54 affected**, and the 2
exceptions are explained, not silent:

- 0x0820fc80 — exit is `bx r3` (register-indirect); target
  runtime-decided, classified UNKNOWN per the precision rule.
- 0x08222f38 — exit is `bx ip` (veneer-indirect); same class.

Both stay visible in the CSV's UNKNOWN rows and belong to the
dynamic-confirmation queue with priority, since NX already
proved them by hand.

## What this means for sequencing (parent's call, stated here)

Phase 1 fixes the 77 NX-convicted records. The 2,029 new static
candidates are NOT fix-first: each needs a dynamic run under
the fixed runner (stock vs C twin, fn_diff corpora) to move
from candidate to convicted-or-cleared. The natural batching
is by NX's severity shape first (targets that write state /
submit / return values), then the long tail. The 122 UNKNOWN
records need the register-indirect resolution NX did by hand
for its two exemplars.

## Limits

Static only — no dynamic runs in this leg (the patched runner
lands in OC Phase 0; spot-confirmation is a separate step).
Target classification is heuristic at the margins: UNKNOWN was
preferred over a guessed class in every uncertain case (122
records carry it). One record's twin was never found in tree
or git history (counted in the table above, named in the CSV
notes).
