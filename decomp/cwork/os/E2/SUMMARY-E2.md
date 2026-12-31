# SUMMARY-E2 — Phase 2 Worker E2: OJ daemon adoption, re-run after source correction — ADOPTED, all proofs green

**Verdict: ADOPTED.** The OJ Blood daemon (md5
`3244bc5e4d067de62ddc5fd1552c4347`, 1,996,480 B) is built
from the corrected tree source, byte-identical to OJ's
binary, admitted through the standing resolver path, and
serving as os-wt's production daemon. All after-switch
proofs (a)–(f) pass. Nothing committed or pushed.

Blanket authorization on record (the maintainer,
2026-12-29): "I authorize everything, there are no
execution risks at all" — no runtime gate halted this run.

## Tree verification (corrected state, all confirmed)

- Worktree `~/workspace/airreps/os-wt`, branch `os-work`,
  HEAD `1d942fd001cd539e968a5181fe268b67d38cf91f`.
- `decomp/tools/ae2run-blood/main.blood` md5
  `a17d337c901bcdf1a752f2dad46c3e77` (OJ's actual built
  source), 13 `cand_addr` references.
- `build.sh` pin `EXPECTED_MD5=3244bc5e4d067de62ddc5fd1552c4347`.
- OJ's binary `~/workspace/airreps/ok-wt/decomp/tools/ae2run/target-blood/release/ae2run`:
  md5 `3244bc5e…`, 1,996,480 B.
- os-wt fresh at start: no `target-blood/`, no stamp, no
  `admitted.json`; gv_admit corpora (fp-band1/fv) present
  untracked; vendored Unicorn set present (build.sh
  re-verified its hashes on the no-harvest path).

## Step 1 — BUILD: PASS, byte-identical

`./build.sh` in `decomp/tools/ae2run-blood/`, exit 0,
42.4 s wall. Log: `E2/build.log`. Verbatim tail:

```
=== blood build --release ===
ok: built ae2run.main -> ae2run
-rwxrwx--- 1 root nogroup 1996480 Dec 31 15:58 .../ae2run/target-blood/release/ae2run
3244bc5e4d067de62ddc5fd1552c4347  .../ae2run/target-blood/release/ae2run
{"variant": "v2", "required_flags": ["pni", "ssse3", "sse4_1", "sse4_2", "popcnt"], "md5": "3244bc5e4d067de62ddc5fd1552c4347", "hostsig": "ce3fd0536697590d", "built_at": "2026-12-31T15:58:10+0000"}
```

- Installed binary: md5 `3244bc5e4d067de62ddc5fd1552c4347`,
  1,996,480 B, sha256
  `b1540270ab5ca28ea19ad962c0e3012c55519f81d8e6928a57c764b4773e95b6`
  (matches RESULTS-OJ §3's recorded sha256 for the OJ binary).
- `cmp` vs OJ's binary in ok-wt: **clean, byte-identical**.
- Stamp: variant `v2`, hostsig `ce3fd0536697590d`.

## Step 2 — ADMISSION: ADMITTED and served

Fresh python process (`E2/admit_step2.py`, venv python):
`ae2run_host.ensure_binary()` → gv_admit parity vs the
repaired mirror + fail probe → served. Log:
`E2/admission.log`, verbatim:

```
SERVED /home/hatch/workspace/airreps/os-wt/decomp/tools/ae2run/target-blood/release/ae2run
MD5 3244bc5e4d067de62ddc5fd1552c4347
ELAPSED 588.418s
HOSTSIG ce3fd0536697590d
```

588.4 s cold under load average ~5 (one-time admission;
OH's unloaded figure was ~110 s). `admitted.json`:
absent before → after, exactly one entry:

```json
{"md5": "3244bc5e4d067de62ddc5fd1552c4347", "hostsig": "ce3fd0536697590d", "variant": "v2", "at": "2026-12-31T16:08:08+0000"}
```

Admission output verbatim, captured by a standalone
`gv_admit.py <os-wt binary>` run (`E2/gv_admit-standalone.log`):

```
parity 0x0828e88e ok
parity 0x082ba8f8 ok
parity 0x081cb500 ok
parity 0x081cba16 ok
parity 0x081cb512 ok
parity 0x081cbca4 ok
parity 0x081cb26c ok
parity 0x081cb2d4 ok
fail probe ok: 36 comparisons, 0 mismatches
gv_admit: ADMITTED /home/hatch/workspace/airreps/os-wt/decomp/tools/ae2run/target-blood/release/ae2run
```

Parity 8/8 (including 0x081cb500, the record the old
mirror mishandled), fail probe 36/0.

## Step 3 — After-switch proofs

### (a) Warm cache + formed smoke — PASS

Second fresh process (`E2/proof_a.py`, log `E2/proof-a.log`):

```
WARM SERVED /home/hatch/workspace/airreps/os-wt/decomp/tools/ae2run/target-blood/release/ae2run
WARM MD5 3244bc5e4d067de62ddc5fd1552c4347
WARM ELAPSED 0.019s
SMOKE run_case_rs addr=0x0828e88e -> status='pass' detail='' (0.698s)
```

Served from cache in 0.019 s; one
`ae2run_formed.run_case_rs` smoke call on a real parity
record returns `pass`.

### (b) Control 0x0834615c — PASS

`fn_diff_test.py 0x0834615c --corpora a`, no `AE2RUN_BIN`
pin, through the production resolver → daemon
(`E2/proof-b.log`), verbatim:

```
0x0834615c IDENTICAL [a:35]
```

Identical to OH's leg B and OJ's leg 3 control.
Deviation on method, recorded in §Deviations: the brief's
`AE2RUN_CHAIN=0` parenthetical names the Python
ground-truth mode, not the daemon path; the run above is
OH's method exactly.

### (c) NZ workload parity — PASS, figure matches OH

OH's figure (RESULTS-OH leg C): nz5 stream (5 jobs,
474,071,360 guest insns/pass) driven to both binaries →
"5/5 replies raw-identical, `RESULT: ALL EQUAL`"
(elapsed_ms the only raw difference class, stripped by
the compare rules).

Mine (`E2/proof-c.log`): the same nz5 stream driven fresh
to the os-wt production binary and to the composed Rust
reference (nxoa-daemon-src, md5 `44506103fee29d3fa5b60304ab0f8e9c`)
with OD's `drive.py` + `compare.py`:

```
rust replies: 5, blood replies: 5
  [1] EQUAL (raw-identical)
  [2] EQUAL (raw-identical)
  [3] EQUAL (raw-identical)
  [4] EQUAL (raw-identical)
  [5] EQUAL (raw-identical)
RESULT: ALL EQUAL
```

5/5 raw-identical — the same figure as OH. Walls under
load average ~3–5: production total 55.7 s (jobs
10.1–12.5 s), composed Rust total 22.6 s (jobs 3.1–7.9 s);
both contention-inflated against OH's unloaded ~2.5 s/job
Blood walls, quoted for the record, not as a ratio claim.
A stricter literal-capture pass (rawdrive.py, no
re-serialisation) also gave `RESULT: ALL EQUAL` (5/5
canonical-equal; raw lines differ in key order/format —
the Blood daemon's own serialisation, normalised away by
drive.py's canonical form in the OH/OJ method).

### (d) Fresh real-traffic shadow, 94 jobs — PASS, 100%

OD/OH harness: P3A's `real-stream.jsonl` (init + 94 jobs:
default 22, cover 22, pair 22, pair_batch 22, probe 6;
22 records), driven fresh-daemon-per-job (`drive2.py`,
4 retries) to the production binary and to the composed
Rust reference, compared with P3A `compare.py`
(`E2/proof-d.log`, reply files `E2/shadow-prod.jsonl`,
`E2/shadow-rust.jsonl`):

```
RESULT: ALL EQUAL
```

94/94 identical, 0 DIFF, compare exit 0. No
elapsed_ms-class exceptions were needed: with an
`llvm-nm` shim (`/usr/bin/llvm-nm-23`, E2/bin) on PATH
for both sides — the fix OJ's re-run applied — the 6
probe jobs are raw-identical too (OJ's first run's only
divergence class, spawn-error text with llvm-nm absent,
did not arise). Drive walls under load: production side
~14 min, Rust side ~5 min for the 94 fresh spawns.

### (e) Relocated-through-production sample — PASS

OJ's gate machinery (`oj-scratch/diff/run_gates.py`,
adapted copy `E2/run_gates_e2.py` with output root moved
to `E2/gates/`; nothing written outside E2), daemon =
os-wt's production-served binary via `AE2RUN_BIN`,
OJ's conviction-leg configuration (oa-wt tier1 manifest
+ `oa_gate_driver.py`, the original twins NX-OA gated).
Log: `E2/proof-e-oa.log`, account `E2/gates/account-prod-oa.json`:

| record | result through production daemon | NX-OA/OJ expectation |
|---|---|---|
| 0x081ddc9c (validated) | C-semantic, comparable 35, fail 0, blocks 5/5 | identical |
| 0x081ecfe8 (validated) | C-semantic, comparable 29, fail 0, blocks 11/11 | identical |
| 0x08202fd0 (validated) | C-semantic, comparable 103, fail 0, blocks 4/4 | identical |
| 0x0820ebcc (validated) | C-semantic, comparable 87, fail 0, blocks 5/5 | identical |
| 0x0821283c (convicted) | **FAIL, comparable 79, fail 24**, "case all-one: memory writes differ (['win_00000000'])" | §3: comp 79/103, 24 fail, same detail |
| 0x08298d18 (convicted) | **FAIL, comparable 0, fail 18**, "case all-one: r0 differs" | §3: comp 0/18, 18 fail, same detail |
| 0x0834615c (control) | fn_diff IDENTICAL [a:35] | identical |

4 validated pass (≥2 required), 2 convicted FAIL with
RESULTS-NXOA §3 tallies and details reproduced exactly
(≥1 required): the production daemon now executes the
tail body and does not pass everything. nxoa-wt and
oa-wt tracked files verified clean afterwards (the only
untracked items there, `lz/csrc/app_fn_0834615c.c` in
both trees, predate this run — OJ-era timestamps).

First attempt note: the same script pointed at nxoa-wt
(whose manifest sources are OI's fixed twins) passed all
6 records — that is OJ's `gates-nxoifix` leg, not the
conviction leg; it is recorded in `E2/proof-e.log` /
`E2/gates/account-prod.json` and not counted above.

### (f) Self-heal — PASS

Binary + stamp moved aside inside os-wt's crate
(`E2/aside/ae2run.hidden`, `ae2run.hostsig.json.hidden`),
then a fresh process ran `ensure_binary()`
(`E2/proof_f.py`, log `E2/proof-f.log`):

```
HEALED SERVED /home/hatch/workspace/airreps/os-wt/decomp/tools/ae2run/target-blood/release/ae2run
HEALED MD5 3244bc5e4d067de62ddc5fd1552c4347
HEALED ELAPSED 179.388s
```

The resolver rebuilt via `ae2run-blood/build.sh`
(stamp re-written 2026-12-31T16:36:10Z), re-ran
admission (`admitted.json` entry re-recorded
2026-12-31T16:39:08Z, same md5/hostsig/variant), and
served `3244bc5e…`. The healed binary is byte-identical
(`cmp` clean) to the hidden original. 179.4 s end to end
at load average ~2–3 (build ~42 s + one-time re-admission).

## Deviations

1. **(b) method note.** The brief's parenthetical
   "(OH method, AE2RUN_CHAIN=0)" is internally
   inconsistent: in `ft_formed`, `AE2RUN_CHAIN=0` selects
   the Python ground-truth path (and refuses without
   `AE2RUN_GROUND_TRUTH=1`); it is not a daemon mode.
   OH's leg B — the method the brief names — ran
   `fn_diff_test.py 0x0834615c --corpora a` unpinned with
   default env, adjudicating through resolver → admission
   → daemon. That is what was run; the expected result
   (IDENTICAL [a:35] via the production daemon) holds
   exactly.
2. **(e) sample-source selection.** First run used
   nxoa-wt as the gate-machinery tree and reproduced
   OJ's fixed-twins leg (all pass). The conviction leg
   was then run in OJ's own configuration (oa-wt tree,
   per `run_gates_oa.sh`). Both runs are on disk; only
   the oa-wt run is counted as proof (e).
3. **(c) literal-capture note.** A rawdrive literal pass
   reports key-order/format raw differences (Blood's own
   serialisation); the OH/OJ canonical-drive figure
   (raw-identical, ALL EQUAL) reproduces exactly. No
   behavioural difference is hidden by this: the
   canonical compare is deep-equality after elapsed_ms
   stripping, and it passed on both capture methods.
4. No other deviations. No other worktree's tracked
   state touched (nxoa-wt/oa-wt read + gate-machinery
   execution only, tracked files verified clean).
   ledger.json and v5 untouched. Nothing packaged or
   flashed. Nothing committed or pushed; the only
   tracked modification in os-wt is the STATE.md
   checkpoint appends this task instructed.
