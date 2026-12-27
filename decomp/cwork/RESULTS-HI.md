# RESULTS-HI — cross-record parallelism in the chain drivers

The last lever named in RESULTS-HF §5: records still
processed serially in verify_band / fp_probe / ft_formed.
Built: `cwork/tools/pool_run.py`, a record-parallel runner
over the three drivers' existing subset mechanisms
(fp_probe per-lane population files, verify_band --addrs,
ft_formed --addrs), reusing the probe-lane shape (env-set
lane count, one driver subprocess per lane, each lane with
its own ae2run_host-resolved daemon, deterministic
assembly in the serial driver's own output order). The
resolver is warmed once in the parent before fan-out; no
admission stampede was observed in any run.

Contention note: this session ran on a quiet box (load
~0.4 at start, no concurrent tranche, no emulator) on the
~1.5-core quota (sharedCpuMillis 1500). Totals on
identical record sets are the paired claims.

## 1. Composition measurements — lanes × within-job knobs

Total concurrent Unicorn work is bounded by the quota;
lanes and the within-job knobs (AE2RUN_JOBS_PAR,
AE2RUN_PROBE_PAR) multiply, they do not compose for free.

**fp_probe, 100 band-1 records** (wall, daemon RSS peak):

| config | wall | s/record | daemon RSS |
|---|---|---|---|
| serial, PROBE_PAR=4 (live) | 101.9 s | 1.02 | 712 MB |
| 2 lanes, PROBE_PAR=2 | 106.6 s | 1.07 | 1,266 MB |
| 2 lanes, PROBE_PAR=4 | 106.7 s | 1.07 | 1,287 MB |
| 4 lanes, PROBE_PAR=1 | 110.9 s | 1.11 | 1,575 MB |

No composition gains anything. The probe job is
daemon-bound and its ladder lanes already saturate the
quota; cross-record lanes only split the same CPU and
add a daemon per lane. **Verdict: leave fp_probe serial
on this box.**

**verify_band, 99 eligible records** (of the 100 probed;
97 confirmed C-semantic, 2 downgraded):

| config | wall | s/record | daemon RSS |
|---|---|---|---|
| serial, JOBS_PAR default (live) | 115.3 s | 1.16 | 1,826 MB |
| serial, JOBS_PAR=1 | 120 s | 1.21 | — |
| 2 lanes, JOBS_PAR default | 147.1 s | 1.49 | 3,601 MB |
| **2 lanes, JOBS_PAR=1** | **98.7 s** | **1.00** | 3,515 MB |
| 4 lanes, JOBS_PAR=1 (capped to 3) | 109.0 s | 1.10 | 5,276 MB |

One composition is convicted: **2 lanes × serial jobs,
−14% against the live serial configuration, −18%
against its own serial configuration.** Mechanism: with
jobs serial, a record's daemon bursts alternate with
Python-side segments (candidate compile, coverage
accounting, frame-address classification); the second
lane's daemon fills those gaps. 2 lanes × parallel jobs
(8 workers on 1.5 cores) is the worst configuration
measured, +28%. pool_run therefore applies the
composition rule itself: verify_band lanes > 1 with
AE2RUN_JOBS_PAR unset run at JOBS_PAR=1 (printed, never
silent; an explicit env setting wins).

**ft_formed, 120 records** (the driver's full default
population minus one: 83 FAIL, 19 no-comparable, 13
full-coverage, 5 coverage-partial):

| config | wall | s/record |
|---|---|---|
| serial | ≈229 s | 1.91 |
| 2 lanes | 230.5 s | 1.92 |
| 4 lanes (capped to 3) | 228.4 s | 1.90 |

No gain at any lane count. The expectation that
Python-side derive/solve would parallelise into a win
does not survive measurement on this box: per record the
daemon stages dominate the wall the Python runs under,
and the quota is already the binding constraint. (The
24-record FAIL-heavy subset told the same story smaller:
19.4 / 21.0 / 26.5 s.) **Verdict: leave ft_formed serial
on this box.** On an unquota'd host the formed chain is
the one that should gain most from lanes — the runner
supports it; that value is portability, named here, not
silently built for.

## 2. Memory discipline

A lane's daemon peaks at 1.83 GB (verify) to 2.06 GB
(formed) RSS — HF's ~1.8 GB wincache peak, per daemon.
pool_run caps lanes by budget: AE2RUN_RECORD_RSS_MB
(default 4608) / AE2RUN_RECORD_LANE_MB (default 2048),
hard cap 4. The cap fired in the benches (4 requested →
3 ran). Even so, the exec cgroup recorded 3 OOM kills
during the 3-lane formed run (verdicts unaffected — the
GV layer respawns a dead daemon — but the pressure is
real, and it is the same failure shape HF recorded with
an emulator co-resident). This is the main reason for
the default decision in §4.

## 3. Parity gate (forced-fresh, serial vs parallel)

Every bench run above was a fresh run against a fresh
output file, and every parallel payload was compared
entry-for-entry against its serial counterpart:

- fp_probe ×100: L2/P2, L2/P4, L4/P1 payloads identical
  to serial (99 C-semantic, 1 asm).
- verify_band ×99: L2, L2/J1, L4/J1 payloads identical
  to serial; L1/J1 also identical to L1/default (the
  within-job knob alone changes no payload, as HH
  established).
- ft_formed ×120 and ×24: L2 and L4 payloads identical
  to serial, across FAIL / no-comparable / full-coverage
  / coverage-partial classes.

Lane-death test: a 2-lane ft_formed run with lane 1
SIGTERM'd mid-run produced exactly its 20 unprocessed
records as loud ERROR entries in the assembled payload
(`ERROR: lane 1 (rc=-15) produced no entry…`), 20 ERROR
lines on the runner's output, and exit code 1. No
silent skips; the GT strip-and-re-run contract is the
operator's, the ERRORs are unmissable.

## 4. Default decision: OFF

AE2RUN_RECORD_PAR unset (and no --lanes) ⇒ 1 lane ⇒
pool_run execs the serial driver directly, today's
behaviour byte for byte. Justification: on this box the
only convicted gain is one stage of one chain (−14%
verify stage, ≈−7.5% end-to-end on the std chain), and
it costs ~2× daemon RSS (3.5 GB vs 1.8 GB peak) on a box
with a recorded OOM history. Opt-in for pool runs:

```
AE2RUN_RECORD_PAR=2 pool_run.py --driver verify_band -- …
```

(the composition rule sets JOBS_PAR=1 for the lanes).
fp_probe and ft_formed lanes are supported and
parity-exact but measured net-negative to neutral here;
use them on bigger hosts, not this one.

## 5. Projections (measured rates, this box)

Per-record: probe 1.02 s; verify 1.16 s serial-default /
1.00 s at 2 lanes × J1 (eligible records only); formed
1.91 s. For a 1,026-record pool:

| stage | serial | with HI opt-in |
|---|---|---|
| probe ×1,026 | 17.4 min | 17.4 min (no gain) |
| verify ×1,026 (all-eligible bound) | 19.9 min | 17.0 min |
| formed ×1,026 | 32.6 min | 32.6 min (no gain) |
| std chain (probe+verify) ×1,026 | ≈37 min | ≈34.5 min |

## 6. What was built / skipped

- `cwork/tools/pool_run.py` — the runner (drivers:
  fp_probe, verify_band, ft_formed; RSS lane cap;
  resolver warm-up; serial-order assembly; loud ERROR
  entries; verify_band composition rule).
- `cwork/tools/hi_bench.py` — the bench harness used
  for every figure above.
- Skipped, per the measurements: no lanes for the
  gi_formed/hb_run-style embedded drivers (not CLI
  drivers; the tranche drivers that wrap ft_formed
  inherit pool_run through ft_formed's own CLI when
  they shell out, and embedding a fan-out inside
  hb_run would duplicate this runner for a chain that
  measured no gain). No daemon changes; no proof
  strength changes anywhere (case counts, compare
  rules, seed streams untouched — parity in §3 is the
  evidence).
