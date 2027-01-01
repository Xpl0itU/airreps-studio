# SHARD-PZ-S1 — wincache shrinker signal: own-population hybrid (Task PZ Step 1)

Answer first: DONE, both directions proven on the experimental pin.
Branch `pz-signal` (off py-opt 3bfee8519). Experimental binary
md5 `04d1e0385d22b83848f9284b2d49307e`, pinned non-canonically at
`~/workspace/airreps/pz-scratch/ae2run-v2-pz-signal` (+ .hostsig.json,
x86-64-v2 stamp from build.sh --v2). Production pin untouched
(py-final still md5 50897a933dba8910075f87d5e991efa4). Nothing
landed on origin/main; Steps 2-3 not touched.

## 1. Signal survey (2027-01-01 ~22:57-23:00 CET, measured live)

- Own population via /proc: READABLE. Method: scan /proc/<pid>,
  daemon = exe basename starts with "ae2run", driver = cmdline
  mentions fn_diff_test.py / ae2run_client / capture.py; sum VmRSS.
  At survey time: 0 processes, 0 kB (AirReps idle).
- Own cgroup: DOES NOT EXIST as a signal. /proc/self/cgroup =
  "0::/"; /sys/fs/cgroup has no memory.current and no memory.max;
  cgroup.controllers is empty. No memory controller is delegated
  in this cell (confirms the prior record; verified, not assumed).
- Global MemAvailable: READABLE (/proc/meminfo). Tonight it read
  5,804,236 kB then 6,406,672 kB minutes apart (8,190,780 kB total;
  swap 1,048,572 kB total, ~726 MB free) — NOT the chronic
  1.4-1.6 GiB of the charter's 22:51 read; it swings with cache.
  The wart stands regardless: the old signal keys on other
  tenants' behaviour, not on AirReps' own footprint.

## 2. Design

Auto mode only; cover.rs wincache, no new deps, no new unsafe.
HIGH iff BOTH:
- own_pop_rss + 652 MB (one more full-size daemon allowance)
  <= 2,000 MB (AirReps total budget), AND
- MemAvailable >= 512 MiB emergency floor.
LOW otherwise.

Floor justification (from tonight's + PY's measurements): the
N=2 low-gear footprint is 2 x (135 MB measured low-mode session
peak [134,600 kB] + 115 MB driver) = 500 MB. 512 MiB is that
footprint rounded up: below it the host cannot even guarantee
the low gear's own N=2 working set, so a MemAvailable collapse
(swap thrash, another tenant's runaway) must force LOW even
when our own population is small. Above it, the own-population
term is authoritative — the chronic 1.4-1.6 GiB other-tenant
occupancy no longer blocks the fast gear.

Fail-safe: own-population signal (or meminfo) unreadable =>
LOW, logged once. This deliberately reverses PY's fail-HIGH
for meminfo: for the OWN signal, unreadable means headroom
cannot be proven, and memory is the resource the cap protects
— fail-closed for memory. Exercisable via AE2RUN_PROC_ROOT
(default /proc), which indirects both /proc reads.

Unchanged: AE2RUN_WINCACHE_MODE=high|low force exactly as
before; AE2RUN_WINCACHE_MIB nominal-cap override; throttled
re-read (<= once per 1,024 inserts or 5 s); lazy shrink via
existing LRU eviction; N=2 client cap.

Gear log line format (auto, on determination/change):
`[ae2run] wincache cap {cap} MiB (auto, own_pop={own} MiB, avail={avail} MiB, budget_ok={bool}, floor_ok={bool})`
Fail-safe line:
`[ae2run] wincache cap 48 MiB (auto, own-pop signal unreadable, failing to LOW)`

## 3. Proof (measured, this binary, tonight)

HIGH direction — session40 (40 records / 2,350 jobs / one daemon,
PY p1w3 harness shape via pz sess_pz.py), auto mode, AirReps idle:
- rep1: daemon CPU 14.68 s, peak RSS 636,284 kB, wall 33.2 s,
  job median 5.11 ms. rep2: CPU 15.04 s, peak 637,276 kB,
  wall 29.26 s.
- Gear line (both reps): `[ae2run] wincache cap 576 MiB (auto,
  own_pop=115 MiB, avail=5546 MiB, budget_ok=true, floor_ok=true)`
  (rep2 avail=3946 MiB).
- Reading: CPU sits at the top of PY's own forced-high spread
  (9.68-15.14 s on the identical cap config; tonight's host is
  contended) and is ~3x away from the low class (43.48 s);
  job median 5.11 ms vs low-mode 10.92 ms (PY). Peak RSS
  636-637 MB = one high daemon, inside the N=2 arithmetic
  (2 x (652+115) = 1,534 MB <= 2,000 MB).

LOW direction — own-population pressure: two filler sessions
(pz filler.py: session40 forced-high, then hold 150 s) ran
concurrently; measured own population while holding =
1,475,760 kB (2 daemons 629,668 + 629,756 kB + 2 drivers
~108 MB each). A fresh auto control then logged:
`[ae2run] wincache cap 48 MiB (auto, own_pop=1353 MiB, avail=3159 MiB, budget_ok=false, floor_ok=true)`
(own_pop as read by the fresh daemon at its first insert:
fillers + its own driver/daemon.) Verdict unaffected:
0x0834615c IDENTICAL [a:35]. (The fresh run used
AE2RUN_MAX_DAEMONS=4 to bypass the client slot cap — the
daemon-side gear is the unit under test; the client cap is
unchanged and would normally queue it.)

Fail-safe — AE2RUN_PROC_ROOT=/nonexistent-pz-proc, auto control:
`[ae2run] wincache cap 48 MiB (auto, own-pop signal unreadable, failing to LOW)`,
verdict IDENTICAL [a:35], exit 0. Chosen gear (LOW) proven
in a live run, not only by inspection.

Verdict spot-check — control 0x0834615c corpora a, clean auto
(AirReps idle): gear line `own_pop=124 MiB, avail=4089 MiB,
budget_ok=true, floor_ok=true` -> 576 MiB, verdict
**IDENTICAL [a:35]**, exit 0.

Raw outputs: ~/workspace/airreps/pz-scratch/out/{high,high2,
low-control.*,failsafe.*,spot2.*} (scratch, not committed).

## 4. Commits
- 31c250388 STATE + survey
- 8772a6b89 cover.rs signal change
- this shard + STATE update

Skipped / not checked: full 40-job diff and fresh admission
(Step 3's job on the production binary, per charter); floor
crossing proven by construction + the floor_ok field in every
log line (no live host emergency was manufactured); warm-daemon
interaction unchanged from PY (gear logic is per-daemon).

Token-savers: rtk 2 calls, ctx 0 calls
