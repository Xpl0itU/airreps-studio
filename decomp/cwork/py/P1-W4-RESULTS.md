# P1-W4 — warm persistent daemon + driver fixed-cost cut (Task PY Phase 1)

Answer first: the warm daemon is built and verdict-safe
(byte-identical proof below) but buys ≈0 CPU on the PX
binary — the re-translation tax is re-paid *inside* one
long-lived daemon because PX's memo caps evict a record's
entries under the 139 intervening jobs of the next control
invocation. Keep it env-gated, default off; the live lever
is warm **plus** W3's cap re-tune, not warm alone. The
driver compile cache (lever (e)) is a clean win: driver CPU
−0.18 s per control invocation (−14%), outputs
byte-identical, recommend the Phase 2 default flip.

All runs: PX binary md5 `8a6e785d4e6c602df627bb85d322375e`
via `AE2RUN_BIN` + `AE2RUN_HOST_OFF=1`, venv python, cwd
`decomp/`, serial under `batch-run`. Host was heavily
contended all session (fresh burst-of-10 wall 50.59 s vs
W2's 29.60 s; fresh control wall ranged 3.23–9.40 s), so
wall comparisons are reported with their spread and the
verdict rests on per-process CPU (rusage / `/proc` utime
deltas), which contention moves far less. Harness + raw
data: `decomp/cwork/py/p1w4/` (`bench.py`, `cc_micro.py`,
`slotprobe.py`, `bench-*.jsonl`, `log*.txt`).

## 1. Warm persistent daemon (lever (g)) — built, safe, no CPU win

Shape (commit 8731377, `decomp/tools/gl/ae2run_client.py`
only, +184/−10): env-gated `AE2RUN_WARM=1`, default off.

- A detached server (this module run as
  `ae2run_client.py --warm-server`, `start_new_session`)
  holds **one flock slot** via the existing `_acquire_slot`
  and one daemon child for its whole life, and serves
  sequential driver invocations over a unix socket. The
  wire protocol is the daemon's own JSON-lines protocol,
  forwarded verbatim; connections are serialised (one
  client, one job at a time — exactly the shape of one
  long driver session). No new service machinery.
- Socket dir `~/.cache/ae2run-warm-<key>` where key =
  sha256(binary path | binary mtime+size | image path)[:16]
  — a rebuilt binary never meets a stale warm daemon.
- Idle timeout `AE2RUN_WARM_IDLE_S`, default **60 s**:
  server exits, kills the daemon, unlinks the socket,
  releases the slot.
- Client duck-types the Popen subset `run_job` uses
  (stdin/stdout/kill over the socket). Failure modes:
  connect failure at `_get_daemon` → loud stderr notice +
  private spawn (the pre-existing path); daemon death
  mid-job → server exits, connection EOFs, `run_job`'s
  existing retry-once reconnects to a fresh server.
  Proven below (kill test).

### Isolation proof (the hard gate) — PASS

- 40-job list (`p0w2/growth-list.txt`, corpora a) through
  the warm path: full stdout **byte-identical** to the
  fresh-spawn log for the same binary (`diff` empty),
  including the pre-existing `0x081cae68 DIVERGENT
  [a:35] — 34 divergent case(s)`, exit code 1 both.
- Interleave: warm control → warm `0x081ca518`
  (IDENTICAL [a:46]) → warm control: both control outputs
  byte-identical to the fresh control log. No bleed.
- Kill test: `kill -9` on the warm daemon (verified child
  of the server): next warm control run exit 0, output
  byte-identical, a new server (new pid) had taken over,
  slot count unchanged (2 of 3 held before and after —
  warm's 1 + one foreign driver).
- Slot accounting: while the warm server lives it holds
  exactly 1 of the 3 flock slots (`slotprobe.py` probes).
  Idle-timeout test (`AE2RUN_WARM_IDLE_S=6`): after 10 s
  idle, 0 warm servers on the box, socket file removed,
  held slots dropped.

### Performance — REJECTED as a standalone CPU lever

Burst workload (10 sequential control invocations, warm;
fresh controls interleaved same session):

| measure | fresh | warm |
|---|---|---|
| daemon CPU per control invocation | 2.63–2.76 s (W2 method, `/proc` sampled, this session's baseline reps) | **2.58 s median, flat across reps 1–9** (exact `/proc` utime delta of the persistent daemon: 2.53–2.74 s) |
| wall per invocation, median | 8.19 s (fresh block 1), 5.64 s (fresh block 2) | 8.61 s |
| driver CPU per invocation | 1.20–1.42 s | 1.24–1.48 s (unchanged, as designed) |

The warm daemon's per-invocation CPU does **not decay**
across 10 identical invocations (rep deltas: 2.53, 2.74,
2.57, 2.56, 2.58, 2.59, 2.58, 2.59, 2.59 s). W2's ≈45%
ceiling assumed the warm floor (≈1.4 ms/job, measured on
an *immediate* repeat of one job) survives across
invocations; it does not — with PX's caps (wincache
48 MiB, ORIG_CACHE 128), a record's cached state is
evicted by the other 139 jobs before its next invocation
arrives, so the first-touch tax is re-paid inside the
daemon regardless of daemon lifetime. This is the same
cap tax W2 measured on session40 (PX daemon job sum
3.6× prod), now shown to also nullify lever (g) alone.

Memory side: warm daemon RSS after a control session
102,524 kB, creeping **+≈0.5 MB per control invocation**
(102,644 → 113,116 kB over the 10-rep burst — PX's
residual per-job creep, unbounded while the daemon
lives); server process 18,976 kB. Idle cost while held:
**≈121 MB total for up to 60 s** (the picked timeout)
after the last invocation, then fully released. Under
the 3-slot cap arithmetic that is one slot's daemon
sitting at its control peak — affordable, but it buys
nothing until caps move.

Recommendation: do **not** flip the default. Keep
`AE2RUN_WARM=1` available; re-measure warm **after** W3's
cap re-tune lands — if eviction between repeats drops,
the same code captures the reuse with no further change.

## 2. Driver fixed-cost cut (lever (e)) — compile cache landed

cProfile of the control invocation (driver side; daemon
wait excluded from the actionable items):

| consumer | evidence |
|---|---|
| daemon job waits (`run_job` readline) | 4.24 s cumulative — daemon time, not driver cost |
| `subprocess.run` ×15 | 1.27 s cumulative: candidate compile chains (cc/ld/objcopy), git recovery ×3, rustc leg |
| `recover_c_source` → git log/show | 0.906 s cumulative (contention-inflated) for records whose C source comes from git history — paid every invocation |
| imports | 0.12 s (W2) — left alone |

Cut landed (commit 8f4023b, `fn_diff_test.py` only,
env-gated `AE2RUN_CCACHE=1`, default off): a content-hash
disk cache over candidate compilation, both legs.

- C leg: `_cached_compile` replaces `ORIG_COMPILE`,
  installed into `ft_formed` + `gi_formed` (the bindings
  `corpus_a` saves/restores, so the restore keeps the
  cache). RS leg: `rs_compile_candidate` wrapped at
  `_load_rs_driver` time (its `_orig_compile_candidate`
  capture then also lands on the cached C path).
- Key: sha256 over kind salt, candidate **source bytes**,
  full cfg JSON, bytes of any `.h` in cfg `extra`
  (the `-include ghidra_types.h`), opt, symbol, addr,
  span, `cprobe.CPU_FLAGS`, `ft.PREFIX_MOD4_2`,
  `ft.VMA_LINK`, `ft.BUILD_EXTRA_FLAGS`; RS key adds the
  effective entry symbol (`RS_ENTRY_SYMBOL`) and rustc
  path+mtime+size. `tag` is excluded — it only names
  build temp files. Compilation is a pure function of
  these inputs (same memoisation argument as PX's caps),
  so a hit returns exactly the bytes a fresh compile
  produces.
- Store: `~/.cache/fn-diff-ccache` (`FDT_CCACHE_DIR`
  override), atomic tmp+rename writes, bounded to 512
  entries by mtime eviction. 2 entries per control
  invocation (C + RS); 26 after the 40-record list.

Proof + numbers:

- Micro (`cc_micro.py`): raw `compile_candidate` for the
  control C candidate 0.101 s → cache hit 0.000 s,
  identical bytes (sha256 prefix `5a8d426623eb9b4a` both).
- Byte-identical outputs: control with cold cache,
  control with warm cache, and the 40-record list with
  cache on — all `diff`-empty vs the uncached fresh logs
  (same logs as §1), exit codes equal.
- Per-invocation driver CPU (rusage children, interleaved
  off/on blocks of 4): median **1.29 / 1.26 s off →
  1.07 / 1.11 s on** (−0.18 s, −14% of driver CPU). Wall
  medians moved the same direction (5.76/6.16 → 5.69/5.64 s)
  but inside contention noise; the CPU delta is the claim.

Not cut, named: `recover_c_source`'s git log/show
(3 subprocesses per git-history record per invocation).
A safe memo key needs the state of *all* refs
(`git log --all`), and keying on it costs most of the
saving; expected margin after keying is small next to
the compile win. Residual for a later tranche if the
coordinator wants it.

Recommendation: proof is complete (byte-identical on
control + 40-list, both legs) — **flip `AE2RUN_CCACHE`
to default-on in Phase 2**.

## 3. Decided levers (recorded, not built)

- **(d) fork/CoW instance sharing — REJECTED** on Phase 0
  evidence: daemon startup (spawn+init+image load) is
  8 ms = 0.25% of the control job's wall (W2), and the
  image is 2.59 MiB (W1) — there is nothing material to
  share or pre-spawn.
- **(h) cross-process shared/persistent TB cache —
  PARKED.** The warm daemon was the in-session reuse
  vehicle; it is safety-proven but performance-rejected
  (§1), so (h)'s "revisit if warm is rejected" condition
  is technically met — but (h) still has no
  vendored-Unicorn support story and its correctness
  would be decided by a verdict proof it has not passed.
  It also does not address the convicted blocker (PX
  cap eviction, §1), which sits in the daemon's own
  memo caches, not the TB layer. Stays parked; the
  cap re-tune (W3) is the next lever either way.

## 4. Probe daemon accounting

`ae2run_probe.py` spawns its own daemon per driver
process (probe-kind jobs via its own `_spawn`), outside
the flock cap (PX residual) and **outside this warm
shape**: the warm server is reached only through
`ae2run_client._get_daemon`, which the probe does not
use for probe jobs (its semantic sub-jobs do flow
through `ae2run_client` and would use warm mode if
enabled). Measured: bare daemon idle-after-init RSS
**5,368 kB** (PX binary, direct spawn + init, this
session). Peak during probe jobs not measured — the
probe's compiler ladder runs inside the daemon, so its
peak is workload-shaped; cheap bound not available
without running a probe workload. Covering the probe
daemon is a probe-side change (route `_run_probe_job`
through a client transport); not attempted here.

## 5. Scope / gates respected

No production pin, resolver default, or cap number
changed. Both changes default-off and env-gated.
Nothing flashed, nothing published, no ledger changes.
The `decomp/tools/ae2run/src/*` modifications in this
worktree are W3's, untouched by W4.

Skipped / not checked: warm+ccache combined bench (warm
contributes ≈0 alone, §1 — the combination equals the
ccache numbers); prod-binary warm bench (charter says
PX); probe-job peak RSS (§4).

Token-savers: rtk 13 calls, ctx 0 calls
