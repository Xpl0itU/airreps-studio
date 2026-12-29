# RESULTS-NC0 — Programme NC Stage 0: the CM4 audio census

Date: 2026-12-29. Base: origin/main f67430f04. Census artefact:
`decomp/cwork/nc/nc-audio-census.json` (298 records with verdict, class,
per-record evidence note, derivation tiers, standing). Derivation scripts:
`decomp/cwork/nc/nc0_derive.py`, `nc0_refine.py`. Slice verdicts:
`nc0-class-1..4.json`; supplementary pass: `nc0-supp.json`.

## Method (evidence only; nothing forced)

Candidate derivation over the full 11,650-row ledger, in tiers:

- **T1a** — the function's own literal pool references an audio-keyword
  string (capstone scan of every census span; the matched string is
  recorded verbatim per record). 112 records. (First scan run silently
  produced zero T1a hits — a capstone operand-type mis-check; root-caused
  against the proven CCNI exception wrapper 0x081E4FA0 and fixed before
  any verdict used the data.)
- **T1b** — semantic C/Rust source name matches. 12 records.
- **T1c** — names.json summary/source matches under a strict
  word-boundary regex. 21 records. (The loose pass produced 507 hits,
  mostly substring false positives — "br**anc**h" — and was discarded.)
- **T1d** — functions proven in `dsp-emu/docs/cm4-dsp-boundary-cm4side.md`
  (the CCNI set). 12 records.
- **T2** — call-graph neighbours of T1, pruned by exclusivity (≥50% of a
  record's callers or callees in T1). 164 kept of 3,617 raw neighbours.
- **T3** — supplementary pass after verification: neighbours of the
  *verified* AUDIO set (≥75% caller exclusivity, or ≥2 verified callees
  at ≥50%). 9 candidates; coordinator-verified.

Every pooled record (289 + 9) was then verified against its actual code —
converted C source, Ghidra view, or a fresh capstone disassembly of the
span — and given exactly one verdict: AUDIO + path class, NOT-AUDIO
(reason), or UNCLASSIFIED (reason). Derivation evidence was treated as a
lead, never a verdict.

Exclusions, recorded in `nc0-held-out.json`: 12 pool records held by
Programme MU's in-flight population (not re-adjudicated); 9 dissolved
rows (not functions). NB's population (52) and NE's leads/frame-zero
family do not intersect the pool.

## Result

| Verdict | Count |
|---|---|
| AUDIO | **135** |
| NOT-AUDIO | 96 |
| UNCLASSIFIED | 67 |
| Total classified | 298 |

AUDIO by path class:

| Class | Count | of which asm |
|---|---|---|
| CONTROL | 100 | 21 |
| DSP-IPC | 17 | 7 |
| MIC-IN | 7 | 3 |
| CODEC | 7 | 1 |
| OUTPUT | 3 | 1 |
| ANC-MIC | 1 | 1 |
| **Total** | **135** | **34** |

AUDIO standings: C-semantic 100, asm 34, C-byte 1. The 34 asm records
are the Stage 1 population (list in the census artefact; includes the
CCNI ISR 0x081D0074, the audio-init 0x081D92F8, the +EAUDIO dispatcher
0x0822F0E0, the ANC gain/ramp set 0x082FBF0C–0x082FC8C0).

## What the shape means (and does not)

The census is control-plane heavy (CONTROL 100 of 135) and thin on the
sample paths (OUTPUT 3, ANC-MIC 1, MIC-IN 7). That is the CM4's actual
shape on the evidence: per the DSP annex (RESULTS of Task NC-DSP,
`dsp-emu/docs/nc-dsp-annex.md`), the sample-rate processing lives in the
DSP DSOs; the CM4 side configures, routes, dispatches and forwards —
which is what these 135 records do. The thin classes are a property of
the evidence, not a claim that no more such functions exist (below).

## False positives the verification caught (why verification was not optional)

- The 12-record **TxHDTMode cluster** (LC link control over the
  0x4026C30 link table): one shared debug string in neighbouring literal
  pools; all NOT-AUDIO. One member (0x082E405C) is additionally an
  invalid census record (size 153646 spanning unrelated code).
- **String-table entries filed as functions**: the A2DP name-table
  region (0x0830F7B0…) and the HFP indication-name table (0x08310BAE…)
  — 11 records whose "disassembly" is string bytes. Flagged here as
  census hygiene findings; dissolving them is a census-owner decision,
  not NC's.
- **Version/banner carriers**: "IoT_SDK_for_BT_Audio…" getters and AT
  handlers that merely copy the version string (0x0822BDD8, 0x081F52A4,
  0x08261B58, 0x0826B8AC) — NOT-AUDIO.
- **Substring matches**: "c**anc**elled" (0x081E6DC4, an NVDM write-user
  registry), "bt_timer_cancel" (0x08282B50) — NOT-AUDIO.
- **Poisoned T2 anchors**: the log function 0x08267E20 and the main init
  chain 0x08261B58 are T1 by string/name leads, so raw "caller/callee of
  T1" ties through them are meaningless; the exclusivity pruning plus
  per-record verification is what kept their neighbourhoods out.

## Known limitations (stated, not hidden)

1. **Derivation blind spot.** A function with no audio string in its own
  literal pool, no semantic name, no boundary-doc mention, and no
  exclusive graph tie to the evidenced set cannot enter the pool. The
  CODEC class (7) is the most likely undercount: codec internals called
  only from inside codec clusters with no string references would be
  missed. The census is a *verified floor*, not a proven-complete set.
2. **UNCLASSIFIED is a real residue, not a rounding error** (67 records,
  56 already C-semantic). Named follow-up candidates inside it:
  0x081D8F20 (592 B sole callee of the +EAUDIO dispatcher, routes into
  the unestablished 0x081D9428 cluster), the 0x081D75C4/0x081D9198 pair,
  and the DSP crash/assert cluster (0x082693B0, 0x082694A4, 0x0826AA5C —
  real DSP diagnostics, no audio class fits).
3. Three slice-1 records (0x081F915C/0x081F9176/0x081F91EC) are slices
  of one RACE audio-loopback-test handler body (jump-table cases) —
  counted as three census records because the ledger counts them so;
  Stage 1 must treat them as one body or adjudicate per-record with
  that fact in its brief.

## Next

Stage 1 converts the 34 asm AUDIO records under the full standing gate.
Stage 2 then ports all 135. Stage 3 benchmarks the set with OUTPUT /
MIC-IN / ANC-MIC subtotals as supported above (ANC-MIC subtotal will be
a single record — reported as such, not padded).
