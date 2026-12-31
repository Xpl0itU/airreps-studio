# RESULTS-OY-B — RAM-resident code model (research + prototype + re-gates)

Shard report for Task OY-B. Worker shard; nothing integrated into
the ledger. All artefacts in `~/workspace/airreps/oy-scratch/b/`
(`ram_model.py`, `ram_gate.py`, `run_batch.sh`, `raw/`).
Gates ran on the production Blood daemon (OS-adopted build,
md5 `3244bc5e4d067de62ddc5fd1552c4347`, via `AE2RUN_BIN`) through
`fn_diff_test` corpora a+b, unmodified except for the RAM overlay
in `model` mode. Scratch worktrees only (`wt-p1b/p1c/p1d`,
`wt-fix-p1b/p1c/p1d`); `oy-wt` untouched, nothing committed.

## 1. Where the RAM bytes live — the boot scatter-load (derived from the image)

The ae2 harness seeds the RAM windows with deterministic
pseudo-random bytes. The firmware does not execute that: the CM4
app's reset code at `0x081CA000` performs a hand-rolled
scatter-load before pre-main — helpers `scatter_copy`
(`0x081CA180`, word-copy loop) and `scatter_zero` (`0x081CA190`),
arguments taken from the literal pool at `0x081CA0D4+`, plus one
inline zero loop. Re-derived here from the reset disassembly
(`raw/scatter_verify.txt`); every (src, dst, end) triple in the
table below was verified present as a word in that literal pool
by `ram_model.py`'s self-check. The table agrees with the prior
static decode in `decomp/s865-app-map.md`.

| Op | Flash source | RAM destination | Size |
|---|---|---|---|
| copy | 0x08342828 | 0x04000000–0x040243CC | 0x243CC |
| copy | 0x08366BF4 | 0x040243CC–0x040244DC | 0x110 |
| zero | — | 0x040244DC–0x040286F8 | 0x421C |
| copy | 0x083394E0 | 0x14200000–0x14206D20 | 0x6D20 |
| copy | 0x08340200 | 0x14206D20–0x14208FC0 | 0x22A0 |
| copy | 0x083424A0 | 0x04249340–0x04249364 | 0x24 |
| copy | 0x083424C4 | 0x04290000–0x04290364 | 0x364 |
| zero | — | 0x14208FC0–0x14249324 | 0x40364 |
| zero | — | 0x04249364–0x0424B058 | 0x1CF4 |
| zero | — | 0x0424B058–0x0425CA70 | 0x11A18 |
| zero | — | 0x04290364–0x0429A2D8 | 0x9F74 |
| zero (inline) | — | 0x0402F000–0x04030000 | 0x1000 |

All five named RAM targets land inside copy ranges:

| RAM target | Flash source | Check |
|---|---|---|
| memcpy 0x04000378 | 0x08342BA0 | Disassembles to the ARM memcpy body: alignment head (`cmp r2,#3; bls`, unaligned byte fixups), word loop (`raw/verify_targets.txt`) |
| 0x040006D0 (via thunk 0x0833FEF0) | 0x08342EF8 | Real function prologue `push {r3,r4,r5,lr}` |
| 0x040039C4 (log fn, via veneer 0x08309260) | 0x083461EC | Real function: frame setup, flag-byte test, log call chain |
| 0x0401F3D8 (via thunk 0x08309200) | 0x08361C00 | Real code: header-halfword walk + tail `b.w` |
| ccni_send 0x14201E24 (veneer 0x08309870 `bx r12`) | 0x0833B304 | Message-id field validation (`and r3, r0, #0xFF000000; cmp #0x1000000`, sub-field checks) then send calls — ccni_send-shaped |

Two further targets reached by the re-gated records, same copy
range 1: 0x0401C400 (thunk 0x08309650, record 0x082d901c) and
0x040019F9-class veneer targets are likewise inside
`[0x04000000, 0x040243CC)`.

### .8 harvest cross-check

Copy-source extents compared byte-for-byte against the harvested
.8 full flash (local-only structural use; no unit-identifying
values used): at the same flash addresses the extents differ by
0–40 bytes total (0.0–0.5% per extent; the two small alias copies
and the 0x110 copy are byte-identical), and the 32-byte prologues
of all five target functions are byte-identical in .8 at the
same flash addresses (`raw/cross8.py`). So the copy sources are
effectively inside the .8↔.10 identical set — the RAM model
derived from the .10 image is also the .8 boot RAM image at
these targets, up to ≤40 data bytes across all extents.

## 2. Prototype

- `ram_model.py` — RAM-image builder: `build_overlay()` returns
  `{addr: bytes}` (copies, then zero ranges; copies win on
  overlap) from the raw .10 image; `ram_bytes()` for single
  ranges. Self-check (`python ram_model.py`): (a) all scatter
  (src,dst,end) triples present in the reset literal pool;
  (b) executing the built image's RAM memcpy at 0x04000379 in
  Unicorn on 5 cases (n = 0, 1, 37 unaligned, 255, 4099) copies
  byte-exactly. Observed convention of this implementation:
  r0 returns dst+n (end pointer), not dst — recorded, not
  assumed.
- `ram_gate.py` — harness path: wraps `ft_formed.run_case` /
  `gi_formed.run_case` (the same patch points the chain's own
  wrappers use) and merges the overlay into every case's
  `pokes`, applied after seeding, identically to both legs;
  per-case pokes win on overlap. `baseline` mode is the
  standing harness, untouched. No change to `ae2_probe.py` /
  `ft_formed.py` themselves.

Seeded behaviour retained (overlay does not cover): window
0x04000000 beyond the scatter extents — `[0x040286F8,
0x0402F000)`, `[0x04030000, 0x04800000)`; window 0x14000000:
`[0x14249324, 0x14400000)`; the whole 0x00000000+0x4000 window.
Those stay deterministic pseudo-random per (page, case), as
standing.

## 3. Re-gates

Sources: standing legs ran the oc batch branches as they stand
(fixes reverted there): `oc-p1b` (0x0823ca1c, 0x0825d514,
0x0823cce8, 0x082827a8), `oc-p1c` (0x082d901c), `oc-p1d`
(0x082deafc, 0x082dec90, 0x0833b188, 0x08309870), and
`nxoi-validation` (0x08294340, whose OI fix is committed in that
tree). Fixed legs re-apply the exact fix texts recorded in the
OC batch reports (they were written, gate-run and then reverted
on the branches) in scratch worktrees `wt-fix-*`; for fixed
legs the seeded-RAM baseline is OC's own recorded with-fix
tally, quoted per record, and the new leg is `model` mode here.

Tally format per corpus: comparable / divergent / joint_fail.
Verdicts use fn_diff's headline plus the comparable counts —
an IDENTICAL headline on a near-zero comparable count is not
counted as validated (see 0x0823ca1c baseline note).

Tally = cases / comparable / divergent / joint_fail, per corpus.
"Standing" = branch tree as it stands (OC fixes reverted).
"Fixed" = OC's recorded fix text re-applied in `wt-fix-*`
(patches in `raw/fix-*.patch`, full fixed lz sources in
`raw/fixed-src/`); fixed legs ran `model` mode only — their
seeded-RAM baselines are OC's own recorded with-fix runs,
quoted in the batch reports and in the artefacts cited there.

| Record | Baseline (standing, seeded) a / b | Model (standing) a / b | Model (fixed) a / b | Verdict |
|---|---|---|---|---|
| 0x0823ca1c | 103/5/0/4 · 130/4/0/3 | 104/104/0/0 · 130/130/0/0 | 104/104/0/0 · 130/130/0/0 | **Validated** on standing sources; the OC fix also passes identically — the gate cannot distinguish fix from standing here (the log callee's observable result equals the twin's constant on these corpora), named not hidden |
| 0x0825d514 | 103/5/0/4 · 130/4/0/3 | 103/103/0/0 · 130/130/0/0 | 103/103/0/0 · 130/130/0/0 | **Validated**, same gate-invisibility note as 0x0823ca1c |
| 0x0823cce8 | 115/6/0/1 · 130/4/0/0 | 107/107/0/1 · 130/130/0/0 | — (never edited) | **Validated** on standing sources (1 joint-fail, corpus a). The three F21 flash-tail transcriptions remain gate-invisible on these corpora — named residue, not cleared by this run |
| 0x082827a8 | 79/6/0/4 · 136/16/0/14 | 79/7/0/6 · 136/13/0/12 | 79/7/0/0 · 136/13/0/0 | **Validated with named residue**: comparable stays 20/215 in both modes — the remaining cases are both-leg stock skips driven by the *seeded data word* at ptr−4 (the memcpy length source), not by RAM code. On the comparable set the fix is exact (0 divergent, 0 joint-fail) where the standing twins joint-fail 18/20 |
| 0x082d901c | 29/1/0/1 · 63/3/0/3 | 29/29/0/29 · 63/63/0/63 | 29/29/0/0 · 63/63/0/0 | **Validated (fixed)**. Standing twins are convicted by the model: with real RAM code executing, every comparable case joint-fails; the re-applied OC fix passes all 92 |
| 0x082deafc | 58/2/0/2 · 63/0/0/0 | 29/29/0/29 · 63/55/0/55 | 29/29/0/0 · 63/55/0/0 | **Validated (fixed)**, same conviction pattern for the standing twins |
| 0x082dec90 | baseline leg **wedged**: daemon CPU-bound >31 min on seeded-RAM execution, killed (rc=143); OC's with-fix seeded artefact stands as the seeded baseline (DIVERGENT, comparable 48, 274.7 s) | 29/29/0/29 · 63/55/0/55 | 29/29/0/0 · 63/55/0/0 | **Validated (fixed)**. The wedge is itself seeded-model pathology: the model-mode run of the same standing sources finished in 200.5 s |
| 0x0833b188 | 35/1/0/0 · 62/3/0/2 | 35/35/0/34 · 62/62/0/61 | 35/35/0/0 · 62/62/0/0 | **Validated (fixed)** — both the F13a arg5 forwarding and the F13b RAM tail now gate |
| 0x08309870 | 35/1/0/0 · 62/4/0/4 | 35/35/0/35 · 62/62/0/62 | 35/35/0/0 · 62/62/0/0 | **Validated (fixed)**. The faithful form is new in this shard (OC never wrote it): C + Rust twins transfer all four arguments to `ext_14201e24` (ccni_send) and return its result. Standing twins (return a0) joint-fail every comparable case under the model |
| 0x08294340 | 79/3/0/0 · 130/5/0/0 (OI fixed tree, `nxoi-validation`) | 79/79/0/0 · 130/126/0/0 | — (fix already in that tree) | **Validated** — comparable 8 → 205, divergent 0, joint-fail 0. The OI fn_diff corpus-a asymmetry was the same RAM mechanism |

Summary: **9 validated, 1 validated with named comparable
residue (0x082827a8), 0 still blocked, 0 convicted** among the
fixed/standing-best sources. The model's other effect: five
records' *standing* twins (0x082d901c, 0x082deafc, 0x082dec90,
0x0833b188, 0x08309870) move from "untestable because stock
faults on seeded RAM" to cleanly convicted (joint-fail on
essentially every comparable case) — the RAM blocker was
masking real twin defects, and the re-applied OC fixes are
what pass.

Raw artefacts: `raw/gate-*.json` + `.log` per run (27 runs;
0x082dec90 baseline absent — wedged and killed, see its row),
`raw/verify_targets.*`, `raw/scatter_verify.txt`, `raw/cross8.py`,
`raw/scan1.*`. Scratch worktrees were removed after extracting
the fix patches; gate inputs are reproducible from the branch
tips + `raw/fix-*.patch` + `raw/fixed-src/`.

## 4. Honest limits

- **Boot state only.** The overlay is the scatter-load image at
  reset. Code or data the firmware builds or patches in RAM
  later (registered handler tables written by init code,
  runtime-filled descriptors) is not modelled: every gate case
  starts from boot state + the case's own formed state, exactly
  as the standing harness starts from seed + formed state.
- **Alias coherence unmodelled.** The scatter table writes
  both the 0x042xxxxx and 0x142xxxxx views, which the app map
  flags as probable aliases of one physical RAM. The harness
  keeps the two windows as separate memories; a runtime write
  through one view is not visible through the other, in either
  mode. Boot state is correct in both views because the
  scatter-load itself writes both.
- **Uncovered RAM stays seeded** (ranges listed in §2). Any
  record whose execution reaches code there is still decided
  by seeded bytes; no target named in OC §3 or OI is in those
  ranges.
- **DSP side out of scope.** The Xtensa DSP modules (region-0
  ELF DSOs) execute on the DSP core, not in these CM4 windows.
  ccni_send itself is CM4 code in the 0x142 window and *is*
  modelled; the DSP's own subsequent handling of a sent message
  is not observable in this harness in either mode.
- **Self-modifying code:** no evidence found — no scatter
  source overlaps a destination, and no re-gated record's RAM
  callee writes its own code page in the modelled runs. Not
  proven absent firmware-wide.
- **Daemon note:** baseline tallies here are the current
  production daemon's; OC's 2026-12-31 batch tallies for the
  same standing sources differ in comparable counts on some
  records (their runs used the then-pinned daemon and the
  with-fix sources). Baseline↔model comparisons below are
  same-daemon, same-source pairs and are the valid axis.

Token-savers: rtk ~27 calls (own session, all `rtk git`/`rtk grep`/`rtk git log` heavy commands; box-wide audit for the task window reads RTK calls=815, VERDICT: USAGE OK — that total covers all concurrent agents), ctx 0 calls — bulk gate output stayed in on-disk log/JSON files and was read back in small slices; no ctx routing was used.
