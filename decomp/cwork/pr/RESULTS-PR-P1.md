# RESULTS-PR-P1 — Phase 1 complete: v10 accepted; Step 5 placed-inert

Campaign: PR (best firmware). Phase 1 closes with a fully accepted
successor candidate and a publish recommendation for it. Nothing was
published and nothing was flashed; both remain the maintainer's
separate calls.

## The candidate

`V310.1.865.10_custom_fota_v10.bin` — sha256
`86b8de6875b72662fbb44c6f29af24c1954077b879c39e0acdaace4e229618a4`,
1,670,400 B; segment sha256 `5e09b923…`, 2,030,920 B. Committed on
oz-v8 @ `64b415cf4` (the maintainer approved committing these exact
artefacts on 2027-01-02). Sole deliberate divergence from stock:
the NR double-connection fix. Rollback targets, per the OV trial
protocol: ULTRA 1.7.0 from the corpus (primary), stock .10
(fallback).

## How Phase 1 got here (one paragraph per verdict)

- **Step 1 ruling (DISAGREE) root-caused (R3/W4):** the production
  daemon's pair/pair_batch silently ignored `cand_addr`, so every
  relocated candidate executed at its entry address. One mechanism,
  all four failure families; the Python mirror shared the omission;
  the tail-exec seam was exonerated. No candidate was convicted.
- **The fix landed as production (PZ2):** daemon + client plumbing +
  mirror; production now serves md5 `e906c9c6…`, admitted, control
  IDENTICAL, relocated spot-check PASS.
- **Widened re-gate on the fixed engine:** set-(b) 33/33 PASS;
  recovery 186/186 PASS, 0 timeouts; set-(d) 0/3 (genuine coverage
  shortfalls, already out); census 287/287 (13 IDENTICAL /
  6 DIVERGENT belonging to records already out — population-neutral).
  **0x0828f5bc cleared** (gate 95/95 blocks 12/12, fn_diff IDENTICAL
  237, joint 0) and joined the population. **0x081cc2ac:** PU's OUT
  stands, artefact-proven unrelated to the fix.
- **v9 (573 placed) failed acceptance legs 2 + 8 only:** its branch
  had forked before PC's fix landings on main, so 4 records shipped
  pre-fix sources. The other 9 legs passed, boot included.
- **v10 repair (W9):** population-wide source audit (63 sources
  differ oz-wt vs main; 8 stale, 55 oz-ahead), 16 files synced from
  main and sha-verified, pre-build gates 8/8 PASS, 3 tail records
  relocated to fresh caves (gates 3/3 PASS).

## Acceptance on v10 — 11/11 PASS (RESULTS-P1-W10.md, oz-v8 @ 504284f2b)

All legs ran on the shipped package bytes, production engine pin
verified `e906c9c6…` before gating.

1. **Presence PASS** — 573/573 (99/99 in-span, 474/474 relocated,
   0 exceptions).
2. **Confinement PASS** — re-derived 135,645 B inside / 0 outside
   (1,069 declared regions).
3. **Boot PASS** — stock re-run reproduces the re-pinned endpoint
   field-for-field {cycle 37,198,443, exc 6, addr 0xFFFFFFF1,
   pc 0x08267E62}; v10 fault tuple {cycle 37,243,982, exc 6,
   addr 0xFFFFFFF1, pc 0x08267E62}, single fault event, +14,845 insns
   vs stock; neither the v7 (0x081CEE8C) nor the v8 (0x081CF064)
   convicted mechanism is present.
4. **Install-over PASS** — stock .10 → v10 and v5 → v10, both read
   back `V310.1.865.10.CUSTOM.v10`.
5. **MagicPairing PASS** — harness 93/93; extracted module
   byte-identical to the build module.
6. **NR scenario PASS** — refresh controls 192/192 clean, in-class
   5/5 diverged, out-of-class 187/187 identical; handler controls
   212/212, in-class 20/20, out-of-class 192/192.
7. **Audio fn_diff PASS** — 135 records: 55 identical-bytes +
   78 fn_diff IDENTICAL (joint_fail 0) + 2 attributed-contained
   (0x0822f0e0, 0x0828b2fc) + **0 divergent**. The four v9-convicted
   records at v10 geometry, all IDENTICAL joint 0: 0x0825e02c
   (comparable 233), 0x0828be94 (232), 0x0828d7dc (232),
   0x0828f5a4 (90). 0x0828f5bc remains clean (IDENTICAL 237, joint 0).
8. **W8 leg-2 pair PASS** — cited from W9, not re-run:
   0x0828bc80 IDENTICAL 233 joint 0; 0x08294ecc IDENTICAL 234
   joint 0.
9. **Bindiff PASS** — 0 unattributed bytes (CM4 21,596 B, all inside
   the change set, by class; extension 114,049 non-FF B, 0 outside;
   NVDM changed exactly {3901, F202, F203, FC06}, FC06 = the v10 tag).
10. **PH audit PASS** — Class-1 = 0.
11. **Witness PASS as a labelled substitution** — the standing
    `build_custom_firmware.py --check` route does not cover the
    ext_build/pack packaging (v10 is in no manifest; running it
    would witness another generation). Substitution, stated as such:
    deterministic rebuild reproduced the segment sha `5e09b923…`
    and the committed build report exactly; a repack reproduced the
    package sha `86b8de68…` exactly, round-trip asserted.

Disclosed in-report environment repairs (no code changed): a
node_modules symlink in pu-wt for the boot leg's CLI, and the
ov-wt stock segment restored by unpacking stock .10 (sha matched
the independently derived stock segment sha).

## Step 5 — PB modules: both PLACED-INERT, named partials (RESULTS-P1-W11.md, oz-v8 @ d7ebd2afa)

Step-5 artefact (new, distinct from the accepted v10):
`V310.1.865.10_custom_fota_v10pb.bin`, sha256
`aec3f13f71458d97e9475f7dbc5bafe647f98a0a184c3f03458a4a81930e3e5a`,
1,671,168 B. The accepted v10 package and its population record are
untouched (re-verified after the step).

- **teardown_log — placed-inert.** Slot 0x08394000, span 0x400,
  binary 1,016 B (sha256 `0bb2b0a5…`), boundary externs bound to the
  real stock addresses. Not bound-live, for two named reasons:
  (1) all 10 PB call-site records ship as stock bytes in v10 —
  binding means placing those records compiled with the module
  call, which fn_diff cannot adjudicate until the chain learns
  module-entry bindings (PB §5.3/§6); shipping them unadjudicated
  would break the line's admission standard; (2) its state block
  sits in flash, so the registry/wake paths need a RAM-state
  assignment before any execution. Unblock: the chain module-entry
  binding extension, then a gated placement tranche for the 10
  records. The module itself needs no change.
- **aacp_caps — placed-inert by design.** Slot 0x08394400, span
  0x100, binary 236 B (sha256 `922f358d…`). Default flag state =
  the stock advertised set exactly, trim OFF. Inert because the
  capability-blob replay site is unconverted (PB's own finding) —
  no shipped-form site exists to bind to. Unblock: conversion of
  that replay site.
- **Mini-leg on the v10pb bytes:** presence PASS (both binaries
  verbatim at their slots); confinement PASS (136,890 B in /
  0 out = v10's 135,645 + 1,245 module bytes); boot PASS (same
  endpoint class; fault tuple {cycle 37,244,039, exc 6,
  0xFFFFFFF1, 0x08267E62}; no module code on the boot path);
  bindiff vs v10 PASS (segment diff 1,245 B, all inside the two
  module spans, 0 unattributed). Harnesses re-run in module form
  only, stated as such: teardown battery 72/72, caps battery 49/0 —
  no placed-form execution is claimed, and no fn_diff leg exists
  for this step.

## The maintainer's table

| Measure | Number |
|---|---|
| Rust port pool | 666 |
| Placed in v10 | **573** (99 in-span + 474 relocated) |
| Out | 93, every one named in population.json / the W7–W9 records |
| In-C census (programme denominator) | 7,441 of 11,228 (66.3%) |
| Acceptance | 11/11 legs PASS on the shipped bytes |
| Deliberate divergences from stock | exactly 1 (the NR fix) |

Out-set composition, by named class (full per-record account in
`decomp/cwork/oz/p3b1/population.json` as committed): the 3
coverage-shortfall records (0x081f8d70, 0x082d0d90, 0x082d1942);
3 oversize records with no honest route (0x081e05d8, 0x08240a0c,
0x082eb4f2); the tail-call record 0x081CF064 (relocated gate FAIL
joint 97/97 — out, never truncate-placed); 2 build-mechanics outs
(0x0825f67c, 0x08230c26); 0x081cc2ac (PU's ruling); the 10 `.bss`
statics and 4 standing refusals carried from OZ; the remainder are
the standing never-placed / gate-refused records enumerated in the
population file.

Benchmarks (snapshot-6 basis, 588 comparable of the 666 pool;
placed-573-specific sums were not computed and are not invented):
executed instructions at 208 MHz, CPI 1.0 — seconds are lower-bound
estimates; hardware wall-clock is unmeasured until something is
flashed. Pool totals: C 0.55323 s → 0.29295 s est. (−47.05%);
Rust 0.27543 s → 0.08059 s est. (−70.74%). NY's caveat stands:
~99% of both deltas are the harness frame-zero preamble getting
cheaper under the adopted recipes, not the port code; the ordinary
per-record remainder is C −2.92%, Rust −14.49%.

## What you would actually notice

- **Connection stability:** the double-connection drop fix is in,
  firing only in its convicted class. On the emulator it changes
  exactly the faulty scenario and nothing else; whether it cures
  the drop on your real pair is a hardware question no emulator
  leg can answer.
- **Pairing:** MagicPairing is present (stock has none) and passes
  its full 93-step harness on the shipped bytes — the feature
  behind the macOS volume fix you confirmed.
- **Everything else: you wouldn't notice, and that is the point.**
  573 stock functions are replaced by ports the gates cannot tell
  apart from stock (0 divergent across the audio census and the
  acceptance suite); ANC/EQ behaviour, the Studio's FineLevel
  gains, and FlyEQ's RACE surface are untouched by construction
  (0 unattributed bytes in the bindiff).
- **The two Step-5 modules: you wouldn't notice.** They ship inert
  in the separate v10pb artefact — groundwork placed and proven
  confined/boot-clean, with the exact unblockers named above. They
  are not a reason to prefer v10pb over v10.

## Recommendation

**Publish v10** (`V310.1.865.10_custom_fota_v10.bin`, sha256
`86b8de68…`) as the successor candidate: it is the first build on
this line whose every acceptance leg passes on its own shipped
bytes, with 573 of 666 ports placed, both historical boot-defect
classes audited out before building, and its population re-gated
end to end on the fixed engine. Publishing and flashing remain
your separate calls; the OV trial protocol (ULTRA 1.7.0 primary
rollback, stock .10 fallback) frames the flash if you take it.

Open items after Phase 1: WS1 tranche 1 (the 52-record port
worklist, incl. the banked Kuna yield 0x082c0b84 under the
conversion line's own discipline) — not started, per charter;
the Step-5 unblockers (chain module-entry bindings; the
capability replay-site conversion); hardware proof of everything
above, which only a flash decision can produce.
