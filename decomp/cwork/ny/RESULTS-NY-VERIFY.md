# RESULTS-NY-VERIFY — Task NY BEFORE figures, too-good-to-be-true verification

Audit only. No source changed, nothing fixed. Branch `ny-verify` in
worktree `ny-v-wt`, based on `origin/ny-work` at 24fee89d9 (fast-forwarded
to take in `before-nv.json` / `before-snapshot5.json`; the previous
attempt's partial artefacts were only the NY selection/smoke files,
nothing under `decomp/cwork/ny/` needed salvage).

## Daemon

Built in-worktree: `bash decomp/tools/ae2run/build.sh --v2`.
Actual md5 `c5e6a0ff64a81e9cc23ff500632632c8`, hostsig
`ce3fd0536697590d`. Per the parent ruling (2026-12-30 12:13) the md5
differs from the 51ad2e04 reference because that build predates the
rust-src install on this box (std panic-path strings in .rodata);
daemon source, libunicorn.a and .text are byte-identical and the
hostsig matches. Controls reproduced digit-exact on this daemon
(ny_run, panel-sel, legs c-before,rs-before):

- 0x081d1738 → orig 185, C 38, RS 114 ✓
- 0x0828d724 → orig 3087, C 2571, RS 3497 ✓

Daemon trusted on that basis; all recounts below ran on it
(`NY_DAEMON` = the in-worktree target-v2 binary).

## Population (from before-snapshot5.json + before-nv.json, 666 records)

- (a) ratio RS/C ≥ 2.0: **5 records**, all snapshot 5, none in NV's 100.
  All 5 fully checked.
- (b) top 15 by |C − RS|: all 15 are sim-render class (see below).
  All 15 fully checked (stock disassembly + per-case reconciliation).
- (c) ratio ≤ 0.5: **96 records**. 93 are sim-render class (92 by C
  source pattern; 0x0834615c proved a member from its counted mj
  candidate `cwork/mj/csrc/fn_0834615c.c`, `_frame[2048]`). The 3
  non-members (0x08364062, 0x08202fd0, 0x0824b828) fully checked.
- (d) stratified sample of 10 sim-render records spanning the delta
  range (incl. 0x082d5550 and 0x0834615c): fully checked.
- (e) remaining 70 sim-render records: mechanical class confirmation
  per record (table in verify-before.csv, class `sim-render-frame`,
  mechanism prefixed MECHANICAL).

Fully checked: 31 records. Mechanical: 70. Total rows in
verify-before.csv: **101**.

## Verdicts

- CONFIRMED: 4 — 0x082131d4 (loop codegen), 0x08364062 (ctz
  intrinsic), 0x08202fd0 + 0x0824b828 (small-buffer wide stores).
- ARTEFACT: 97 — 93 sim-render-frame, 4 trivial-entry.
- WRONG: 0 so far (see recounts).
- CONVICTED: 0. No fully-checked record has the Rust port doing less
  stock work than the original. The one record with a known
  function-level defect in this area, 0x0834615c, was already
  convicted by Task LX (frame-model mistranscription; placement
  revoked) — the BEFORE RS figure (585) already counts the
  LX-corrected port, whose per-case counts sit at stock scale
  (stock o = 6..101/case; C candidate pays 6,157/case of render).

### Class 1: sim-render-frame — 93 records, ARTEFACT

The C candidates are gen_band register-machine renders. Every one
carries, before its transcribed body, a volatile byte loop that
zeroes a local `_frame` byte-by-byte: `_frame[2048]` with the loop
bound at 1024 bytes in most, the full 2048 in 0x082d5528,
0x082d5550, 0x08288a30 (the last three pay **two** renders per case
in the counted harness, ~12,310 insns/case). Per-case C counts land
at ~6,155–6,200 insns regardless of the record's real work
(1 render ≈ 2048 bytes × ~3 insns + body), while stock per-case
counts are 5–101 insns: the stock records do small real work (log
calls, descriptor staging, field setup, list walks — named per
record in the CSV) and **never** zero a frame byte-by-byte; the
frame is the render's model of the stock stack, not stock work.
The Rust ports (clean rewrites) contain no frame render (checked
per record: 0 of 93 RS sources carry it) and execute at stock
scale. The counted ratio therefore measures the C render scaffold
being removed, not a Rust optimisation of the stock work.

Per-case reconciliation (landed rows, nc3a/nu/mj/iu): e.g.
0x082d5550 stock o=10, C=12,310, RS=16 per case ×103;
0x081cffcc o=6, C=6,162, RS=10 ×103; 0x08309870 o=5, C=6,155,
RS=3 ×35; 0x0828e428 o=18, C=6,176, RS=159 ×103.

### Class 2: trivial-entry — 4 records, ARTEFACT (the ratio ≥ 2 tail)

0x081d1738, 0x081d7d6e, 0x0828ca60, 0x08294d14. Bodies are 1–2
instruction constant/identity returns (two are trampoline or
alternate entries into neighbouring code; the wide ledger extents
cover data/neighbouring bodies, not the entry's work). Per-case
C = 1–2 insns, RS = 3–5 insns: the entire ratio (2.5–3.0×) is the
Rust entry/prologue overhead on a body with no work to measure.
No stock work differs between the legs.

### CONFIRMED records

- 0x082131d4 (ratio 2.51, the only non-trivial ratio ≥ 2): stock
  scans a fixed 4-entry table (~40 insns/case). GCC unrolls the C
  scan into 4 probes (15/case); the Rust loop form pays an index
  multiply + bookkeeping per probe (35–38/case). Same 4 volatile
  probes, same order, same log call on match. The RS excess is
  real loop codegen (documented in the port's own header, Task MO).
- 0x08364062 (ratio 0.156): first-set-bit scan over 5 bytes. Stock
  and C scan bit-by-bit (o=377, C=276 per case); RS returns
  `trailing_zeros` for the lowest set bit and skips zero bytes
  exactly as the scan does. Same result on every case including
  all-zero (0xFF). The saving is one intrinsic replacing the bit
  loop — the loop's result, not skipped work.
- 0x08202fd0 (0.236) and 0x0824b828 (0.246): small **real** buffers
  (8 / 16 bytes, addresses escape to callees). C zeroes them with
  a volatile byte loop (54 / ~90 of its per-case insns); stock
  itself uses word stores (0x08202fd0: `str` + `strh`); RS writes
  the identical bytes with 2 / 4 word stores plus the payload
  stores. Same bytes, same calls; saving real.

## Triple-check recounts (fresh, this daemon, ny_run c-before/rs-before)

Controls: digit-exact (above). Population recounts: **all 31
fully-checked records recount digit-exact against the landed
BEFORE figures — 31/31 agree, 0 disagreements** (recount1.jsonl
18, recount2.jsonl 7, recount2b.jsonl 6; the batch-2 run was
killed once by a runtime restart at 7/13 and its remaining 6
records were re-run as recount2b, all agreeing). Includes the
NVB-basis record 0x081cc2ac (691277/2493 ✓) and 0x0834615c
(215782/585 ✓). 0x081e672c excluded per brief (harvested-state
route, no formed cases). The 70 mechanical rows carry no recount
by design (class confirmation only); their class siblings in the
fully-checked set recount exact at every sampled point.

Note on basis differences that are **not** errors: mj-rows carry
older RS figures for 0x082131d4 (3,919) and 0x08364062 (9,093)
than snapshot 5 (4,252 / 1,225) because snapshot 5 re-counted
later RS sources (MO/MS-G restatements). The BEFORE figures are
the snapshot-5 ones and the recounts above confirm the current
sources reproduce them.

## Set-level implications (BEFORE pool, 666 records)

- Pool totals: C = 120,764,492; RS = 58,940,514; ratio 0.4881;
  delta 61,823,978 insns (~0.297 s est. at 208 MHz).
- The 93 sim-render records are 14.0% of the pool but carry
  C = 39,718,715 (32.9% of pool C) against RS = 156,178 (0.26% of
  pool RS): **64.0% of the entire pool delta (39,562,537 insns,
  ~0.190 s est.) is the C render scaffold, not stock work.**
- Excluding the sim-render class, the pool ratio is **0.7253**
  (C 81,045,777 / RS 58,784,336 over 573 records), not 0.4881.
- The audio set is inside this class almost entirely (the
  gen_band/NC audio candidates are renders of this shape), so the
  audio ratio (~0.03 in snapshot 5) is the same artefact at
  maximum concentration; the frame-zero family **is** the
  sim-render class.
- The headline "Rust is ~2× faster than C" (0.4881) does not
  survive removing the scaffold; "Rust ≈ 0.73× of C on
  non-scaffold records, median ordinary port ~9% slower" (NU's
  hand-written subset figure) is the defensible statement. Any
  AFTER-side recipe gains measured against sim-render C legs
  will inherit the same artefact.

## Files

- `verify-before.csv` — per-record table: address, class, verdict,
  mechanism, landed C/RS, recount C/RS, agree?.
- `recount-controls.jsonl`, `recount1.jsonl`, `recount2.jsonl`,
  `recount2b.jsonl` — fresh ny_run rows on this daemon.
- `cap/` — IU capture JSONs for the recount legs.
