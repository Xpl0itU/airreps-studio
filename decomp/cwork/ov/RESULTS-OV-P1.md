# RESULTS-OV-P1 — Task OV Phase 1: full-image campaign runs

Date: 2026-12-31. Worker 2 under coordinator OV. Runner:
`decomp/cwork/ov/ov_run.py`; per-leg per-image JSON under
`decomp/cwork/ov/runs/<tag>/` (artefact.json, boot.json,
nr.json, mp.json, audio.json) + `runs/boot-compare.json`.
Emulator/harness only; nothing flashed, no hardware, all
four packages read-only inputs (sha256 re-verified at
unpack: stock 47e72be0…, v5 2bf34988…, v7A ceb27866…,
v7B 7cc55944… — all match Phase 0).

Emulator generation: every leg below ran on the pre-OY
generation (Studio TS emulator + ft_formed/ae2run as on
main at f17cbfc17). OY re-check before this commit: branch
`oy-emulator` exists with Phase-0 state only; OY shard
prototypes (RESULTS-OY-A/B/C/D) sit in `~/workspace/
airreps/oy-scratch/`, not integrated into any worktree —
no landed OY leg strengthens a runnable OV scenario yet,
so nothing was adopted; the blocked legs (§6) name the
OY work in flight.

## 0. Daemon admission (one-time, Phase 0 prediction paid)

First `ae2run_host.ensure_binary()` in ov-wt rebuilt the
Blood daemon deterministically — md5
`3244bc5e4d067de62ddc5fd1552c4347`, the production pin —
then gv_admit REJECTED it: "parity sample too small (2)".
Root cause, found this run: gv_admit's parity sample is
built from `decomp/cwork/adjudication-*.json` probe
sources, and the candidate `.c` files it references are
untracked build outputs absent from this worktree (only
2 of 8 sample records resolvable). The 45 missing sample
sources were copied from os-wt (same programme, same
ledger), the sample rebuilt to 8, and admission then
PASSED (total ensure wall 1,649 s under load; cached
serves since: 0.03 s). The copied sources were deleted
again after the legs ran; the admission stamp and the
pin-identical binary remain as untracked build outputs.
No fallback was taken at any point; Python adjudication
was never used.

## 1. BOOT — boot to pinned endpoint (all 4 images)

Emulator generation: Studio TS emulator, pre-OY
generation (ov-wt has no node_modules; jv4-wt's vite-node
+ cli.ts used after verifying the two `emulator/` trees
byte-identical, `diff -rq` clean).

| image | instructions | cycles | end PC | IPSR | fault |
|---|---:|---:|---|---|---|
| stock | 24,002,595 | 50,000,001 | 0x4000920 | 5 | cycle 6,938,006, exc 5, read 0x1c20b608 @ PC 0x081e50d2 |
| v5 | 24,002,669 (+74) | 50,000,002 (+1) | 0x4000920 | 5 | cycle 6,938,000, same identity |
| v7A | 24,002,696 (+101) | 50,000,000 (−1) | 0x4000920 | 5 | cycle 6,938,003, same identity |
| v7B | 24,002,696 (+101) | 50,000,000 (−1) | 0x4000920 | 5 | cycle 6,938,003, same identity |

Every image boots to the pinned endpoint (BusFault-handler
spin after stock's own fault) — never "idle". The fault
identity (exc 5, unmapped read 0x1c20b608, faulting PC
0x081e50d2) reproduces identically in all four; only its
cycle shifts with the code on the boot path. Correction
to the charter figure: 6,938,003 is v7A/B's fault cycle;
stock's own is 6,938,006 (matches JV4's NR Gate-3 stock
boot), v5's is 6,938,000. v7A and v7B boot summaries are
identical in full (all compared fields incl. MMIO list).

Attribution of the instruction deltas: v7 +101 =
JV4's recorded attribution (ring-buffer trio +91,
relocation records "new-19" +10, 0x0828be94 0;
RESULTS-PACKAGE-JV4 §1) — reproduced exactly, and v7A's
numbers equal JV4's independent boot record field for
field. v5 +74 = JV2's recorded v5 boot trace, reproduced
exactly (24,002,669 / fault 6,938,000); JV2 attributes
+74 to the placed ports on the boot path (RESULTS-JV2
§4, via MS-F §7 / MS-G §5). MMIO first-touch: the touched
address SET is identical in all four images; the only
count differences are polls of the free-running timer
registers 0xa2130218 / 0xa2130418, which shift with the
instruction delta. No new MMIO, no new fault, no endpoint
change in any custom image.

## 2. NR image-level scenario (all 4 images)

Emulator generation: ft_formed + ae2run production
daemon (pin above), pre-OY generation. Corpus/generators:
JV4's `nr_scenario_diff.py` imported unmodified from
jv4-wt, ft_formed pre-bound to ov-wt's engine; legs are
per-artefact CM4 segment slices (control stock-vs-stock,
test stock-vs-artefact), 192 refresh + 212 handler cases
per image, daemon that adjudicated = the admitted Blood
build (JV4 used the older v2 daemon pin; tallies agree).

| image | refresh control | refresh in-class diverged | refresh out-class identical | handler control | handler in-class diverged | handler out-class identical |
|---|---|---|---|---|---|---|
| stock | 192/192, 0 fail | 0/5 | 187/187 | 212/212, 0 fail | 0/20 | 192/192 |
| v5 | 192/192, 0 fail | 0/5 | 187/187 | 212/212, 0 fail | 0/20 | 192/192 |
| v7A | 192/192, 0 fail | **5/5** | 187/187 | 212/212, 0 fail | **20/20** | 192/192 |
| v7B | 192/192, 0 fail | **5/5** | 187/187 | 212/212, 0 fail | **20/20** | 192/192 |

The pre-registered pattern holds exactly: stock ≡ v5
(the NR fix is not in v5; zero divergence anywhere), and
v7 A/B diverge in-class only — every in-class case
diverges, every out-of-class case is identical, controls
clean. Attribution: (i) the NR fix, sole deliberate
divergence, in both v7 artefacts. No out-of-class
divergence was found in any image; there is no FINDING
from this leg.

## 3. MagicPairing (all 4 images)

Emulator generation: Unicorn module harness
(`scripts/magicpairing/unicorn_harness.py`), pre-OY
generation. Method: the module slot (0x0822F300, 8,064 B)
was extracted from each artefact's packaged CM4 segment
and byte-bound to its build module by hash before any
harness run; the harness then ran on the EXTRACTED bytes
with the builder's exact flags (`--expect-deletekeys
fixed --expect-f5 fixed --anydevice --case-sounds
--swipe-volume-memory`, ELF symbols from the build).

| image | packaged module | byte-bind | harness |
|---|---|---|---|
| stock | absent — slot holds stock bytes (sha256 a19c524f…), no module exists | n/a | not run (recorded as absent, not a failure) |
| v5 | C module, md5 ec0e6885… | YES, == fork-rewrite build module.bin | **93/93 PASS**, rc 0 |
| v7A | Rust module, md5 95ab7cc6… | YES, == JV4 build module.bin | **93/93 PASS**, rc 0 |
| v7B | Rust module, md5 95ab7cc6… | YES, same module as A | **93/93 PASS**, rc 0 |

Behavioural delta v5-vs-v7 on this suite: none — the C
module in v5 and the Rust module in v7 pass the same 93
steps with zero failures on either. (The two modules are
different bytes and different implementations; the suite
proves behavioural equivalence on its 93 steps, nothing
wider.)

## 4. AUDIO function-level (stock, v5, v7A)

Emulator generation: ft_formed + ae2run production
daemon, pre-OY generation. Population: NC audio census
records with verdict AUDIO (135 records: CONTROL 100,
DSP-IPC 17, MIC-IN 7, CODEC 7, OUTPUT 3, ANC-MIC 1).
Method, after two convicted method errors (below):
byte-identical slices are reported as such; differing
records run ft_formed's 6 formed profiles with a
stock-vs-stock control per profile, at the PLACED span
(JV4 build report change_set, section span) for v7
in-span records; region records that are not single
functions get byte-containment attribution (every
differing byte inside the declared change set / MP
ranges), never a whole-region formed verdict.

| image | identical-bytes | identical-formed (6/6 profiles, control clean) | attributed-contained | attributed-contained-relocated | divergent |
|---|---:|---:|---:|---:|---:|
| stock | 135 | 0 | 0 | 0 | 0 |
| v5 | 134 | 0 | 1 | 0 | 0 |
| v7A | 115 | 14 | 4 | 2 | 0 |

v7A identical-formed (placed audio ports, proven
behaviourally identical to stock on the formed corpus):
0x081e4fa0 (DSP-IPC, relocated — cave body), 0x082111b0,
0x08239030 (CODEC), 0x0825dc38, 0x0828d724, 0x0828d7dc,
0x0828d8c8, 0x0828e2e8, 0x0828e4fc, 0x0828f16c,
0x0828f2d0, 0x0828f5a4, 0x082adf1c, 0x082fbd28.
Attributed-contained (region records; all differing
bytes inside declared changes): 0x0822f0e0 (contains
the MP module slot + hook sites — in v5 this is its
only differing record: 6,091 diff bytes, 100% inside
the MP slot), 0x0828b2fc, 0x0828d720 (contains placed
records 0x0828d724/0x0828d7dc), 0x0828f5bc.
Attributed-contained-relocated: 0x0825e02c and
0x0828be94 — cave bodies whose PC-relative calls are
cave-based; loaded at the stock address in the formed
model the calls are delta-shifted (UC_ERR_INSN_INVALID
on all profiles, control clean), so the formed-at-stock-
address method cannot adjudicate them. Their differing
bytes are fully inside the declared change set, and
their placement-level validation stands on OA/NX-OA/OI
(JV4 placed-a.json). This is a named method limit, not
a measured divergence and not a pass.

Attribution summary for the leg: every v7A difference
in the audio census is (ii) a named placed port's proven
effect or the MP module placement; v5's only difference
is the MP module region (v5 carries no placed audio
ports in this census — its 3 census records that v7
relocates are byte-identical to stock in v5). Zero
unattributed divergences; no FINDING from this leg.

Method errors convicted and corrected during this leg
(kept in the open, per the proof rule): (1) the first
audio run executed placed ports at CENSUS extents,
which truncate several ports mid-stream (e.g.
0x082111b0 census 22 B vs placed span 46 B) and
produced 16 false "divergent" verdicts — discarded,
re-run at placed spans with controls; all 16 resolved
to identical-formed or attributed-contained. (2) The
first run had no stock-vs-stock control; the re-run
adds one per profile per record (all controls clean in
the final tallies above).

## 5. Attribution summary (all legs)

- v7-vs-stock divergences: exactly two kinds — (i) the
  NR fix (NR leg in-class only, §2) and (ii) named
  placed ports / the Rust MP module, proven identical
  or contained (§§3–4); boot delta +101 attributed per
  JV4 (§1). Nothing else.
- v7-vs-v5 divergences: the NR fix (absent in v5,
  present in v7) and the port placement difference
  (v7 places audio-census ports that stand stock in
  v5); MP module implementation differs (C vs Rust)
  with zero behavioural delta on the 93-step suite.
- FINDINGS (unattributed divergences): **none.** No
  divergence was silently dropped; the two
  method-limit records (0x0825e02c, 0x0828be94) are
  named with their raw rows preserved in
  `runs/v7a/audio.json`.

## 6. BLOCKED legs — not run, not substituted

**BT connection establishment + teardown cycles
(full-image).** Blocked on the current generation; OY
leg in flight. Missing, exactly (Phase 0): (1) a
Bluetooth controller / HCI / UART transport model in
`emulator/peripherals.ts` (none exists); (2) any
host-event injection path into a running image; (3)
boot never reaches a BT service anyway — it stops at
the 0x1c20b608 fault wall at cycle ~6.9M. OY's
capture-shaped session coverage leg (shard C,
RESULTS-OY-C, prototype in oy-scratch) is the work in
flight aimed at this class of gap; it has not landed
as integrated tooling, and function-level formed cases
on individual BT functions would not be connection
establishment, so none were run as a substitute.

**Image-level RACE surface exercise (0x2100, 0xFB05
read-backs).** Blocked on the current generation; OY
legs in flight. Missing, exactly (Phase 0): the same
transport-injection capability as BT above — no path
exists to inject RACE frames into a running image, and
boot stops at the fault wall before any RACE service
runs. The protocol-model leg (VirtualTbDevice +
RaceClient) was NOT run: it executes no artefact bytes
and would prove nothing about these four images, so
it is skipped rather than presented as evidence. OY's
formed-state-from-harvest leg (shard A) and RAM-resident
code model (shard B) are the in-flight work that could
eventually form the in-image dispatch state; neither
has landed integrated.

**Full-image audio render.** Blocked on the current
generation; OY leg in flight. Missing, exactly
(Phase 0): an audio stream source/sink model for the
SoC — `soc.ts`/`dspCore.ts` step the Xtensa DSP but no
artefact ever renders a frame end-to-end, and boot
stops at the fault wall before the audio path runs.
OY shard D (RESULTS-OY-D) is an assessment of DSP
assurance (no engine work); the function-level audio
leg in §4 is the strongest artefact-byte evidence the
current generation supports, and it is not a render.

## 7. Boundaries held

Nothing flashed; no hardware touched; no package bytes
modified (all four artefacts hashed before and after —
read-only throughout); jv4-wt and os-wt read-only (the
45 admission sample sources were copied FROM os-wt,
never written there, and the copies were removed from
ov-wt afterwards). The only ov-wt writes are
`decomp/cwork/ov/ov_run.py`, `runs/`, this file and
STATE-OV.md, plus untracked ae2run build outputs
(binary + admission stamp) under `decomp/tools/ae2run/`.
