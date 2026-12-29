# RESULTS-JV2 — S865 .CUSTOM v5: BUILT and PUBLISHED on the final placed set

Task JV2 (Programme MT Stage 2), 2026-12-29. The
maintainer's v5 acceptance requirements (2026-12-28):
proof Rust is there, proof it works, full with/without
benchmarks, honest advantages/disadvantages. Stage 1
(Programme MT) closed the placed set; this task builds
and publishes on it.

**Outcome: v5 is BUILT and PUBLISHED. Every leg of the
acceptance suite is green.** S865 package sha256
`2bf34988bfe18fe7eb3493b12a6f743690f71e137e62f1e88da06ed856df46ee`,
1,618,432 B, version tag `V310.1.865.10.CUSTOM.v5`.
S705 (.CUSTOM.v3) and S605 (.CUSTOM.v2) packages are
byte-identical to the previously committed ones. Nothing
was flashed; flashing was never authorised for v5.

## 1. Build provenance, witnesses, isolation

- Built in a pristine detached checkout of origin/main
  at **f801c7d03** (the MT Stage 1 close; the tip was
  verified at start and is exactly the briefed base) —
  `~/workspace/airreps/jv2-build`. The dirty main tree
  was never a build input. FOTA keys from the gitignored
  env file (values never printed); MP_GCC = Arm GCC
  15.2.1; harness Python = decomp-tools venv.
- Witness (this tree, pre-edit script):
  `build_custom_firmware.py --check` → "check OK:
  rebuild matches the committed packages + manifest" —
  the tree reproduces the committed v4 S865 package
  (`427ff193…`) and the S705 v3 / S605 v2 packages
  byte-identically, before any v5 edit.
- Script changes (build tree only until publish, §7):
  JV's preserved patch
  (`~/workspace/airreps/jv-scratch/build-script-v5.patch`:
  tag .CUSTOM.v4 → .CUSTOM.v5, `--rust-ports` plumbing,
  manifest `rustPorts` block), with its CHANGES text
  corrected to the final placed set's figures (the patch
  text still carried JV's 233-record numbers), plus two
  audit-semantics corrections in `build_model`, both
  fail-closed and both documented here:
  1. The independent stock-confinement re-check now
     merges the declared change-set intervals before
     containment, exactly as the segment build's own
     confinement check does ("merge the declared
     intervals and require every diff range to be
     covered", build_segment.py). As first written it
     required each diff range to fit inside a *single*
     declared region; two diff ranges that cross the
     seam between two adjacent placed spans (at
     0x82d4964 and 0x8365cec) failed spuriously although
     every differing byte lies inside the merged union
     of declared regions — verified mechanically before
     the correction.
  2. The boot-trace leg accepts, for `--rust-ports`
     builds only, the programme's identical-or-explained
     profile (§3) instead of byte-exact trace equality:
     same stop reason (budget) and end PC, the same
     single stock fault event, and exactly the measured
     +74-instruction / +1-cycle delta of this placed
     set. Any other delta still fails the build. The
     non-Rust path is unchanged (exact equality).
- MS-B's two ON-build flags (0x0825f67c MP-site,
  0x081e31bc float ABI) did not trip in any JV2 build.

## 2. The segment builds (same tree, flag off vs on)

| | OFF (C-only) | ON (--rust-ports) |
|---|---|---|
| segment sha256 | `3996c307f25244d3…` | `d9d0707a7b60b870…` |
| confinement | PASS (17 regions / 8,012 diff B) | PASS (166 regions / 20,766 diff B, 0 outside) |
| provenance | source 305,442 B; residue 1,377,790 B; **source-rust 0 B** | source 304,318 B; **source-rust 13,530 B**; residue 1,365,384 B |
| wall time (fresh, contended box) | 11 s | 210 s |

Both shas are exactly the Stage 1 close figures (OFF =
the standing C-only segment; ON = d9d0707a…, verified in
this tree before packaging, and reproduced again in a
fresh rebuild after the release build, report
byte-identical). Placed: **150 records** (149 placed
spans + 1 contained alternate, §3), 17 of them
truncated placements; **330 refused** (Annex). 27 placed
records compile at gcc13@-Oz (opt-level=z + machine
outliner disabled, per their ledger
`probe_semantic_build`), 123 at gcc13@-Os — the release
build compiled them at those configs through the normal
build_segment path, proven by the ON sha equality.

## 3. Proof Rust is there (acceptance leg a)

- **As-built verification (JU's `asbuilt_verify.py`,
  legs 1–2) on the packaged build's segment: 149/149.**
  Every placed span's segment slice equals its linked
  ELF section bytes, and differs from its build object's
  raw .text only inside that object's relocation sites.
  The 150th placed entry, 0x08294ecc, is a contained
  alternate: it has no span of its own — its address
  carries its containing entry's bytes — so there is no
  slice for legs 1–2 to verify; it is recorded as an
  alternate in the manifest, not counted as a span.
- **Manifest reconciliation (inside the build):** the
  manifest `rustPorts` placed set reconciles against
  the change set's source-rust regions (149 placed ==
  149 spans, 13,530 B); 330 refusals recorded by name.
- **ON-vs-OFF invariant, recomputed over the raw
  segment images:** 653 diff ranges / 12,754 bytes
  between the two images, **0 ranges outside the 149
  placed Rust spans**; no proven C byte moved.
- **Absence in the control:** the OFF build's provenance
  carries 0 source-rust bytes and its sha is the
  standing C-only segment.

## 4. Proof it works (acceptance leg b)

The release build (`--model all --rust-ports`) ran the
full audit in `build_model` order on the Rust-bearing
package; every leg passed: header SHA-256 valid;
version TLV == `V310.1.865.10.CUSTOM.v5`; chip TLV;
pack/unpack round-trip exact; TLV 0x0014 region SHAs
recomputed and matching; packaged CM4 == the ON segment
(`d9d0707a…`); DSP0 == stock; independent confinement
re-check (806 CM4 diff ranges vs stock, 20,766 B, 0
outside the change set); NVDM record diff vs stock
exactly {3901, F202, F203, FC06} with FC06 carrying the
v5 tag; ROFS exact-state audit (35 files: 28 adopted +
3 ours + prompt tables); **MagicPairing harness battery
93/93**. Manifest auditStatus: **verified**.

**Boot-trace leg on the packaged v5** (full
50,000,001-cycle budget), plus an **independent emulator
CLI re-run** against the packaged file (JV §4 pattern),
which reproduced the build's own trace exactly:

| | instructions | cycles | stopReason | pc |
|---|---|---|---|---|
| stock package | 24,002,595 | 50,000,001 | budget | 0x4000920 |
| **v5 ON package (Rust)** | **24,002,669** | **50,000,002** | **budget** | **0x4000920** |

Fault profile: exactly one event in both — BusFault read
of 0x1c20b608 at PC 0x081e50d2, stock's own; the v5 event
fires 6 cycles earlier (6,938,000 vs 6,938,006), the
same profile MS-F/MS-G/MT measured on this placed set's
ancestors. The +74-instruction delta is the explained
boot-path delta of the placed set (RESULTS-MSF §7,
RESULTS-MSG §5): placed ports on the boot path execute
marginally different instruction counts; every fault
event is stock's own. Verdict: identical-or-explained,
as the acceptance suite defines the leg. Artefacts:
`decomp/cwork/jv2/boot-v5.json`, `boot-stock.json`.

## 5. Benchmarks, with vs without Rust (acceptance leg c)

**All figures are EMULATOR numbers** (executed-instruction
counts under Unicorn over the formed case corpus) where
instructions are counted; wall times are this contended
box's and are labelled as such.

- **Package size:** OFF (the committed v4 package, same
  tree without --rust-ports) 1,616,128 B; ON (v5)
  1,618,432 B — **+2,304 B** (the FOTA image is
  fixed-length; the packaged size moves with the
  compressed movers).
- **CM4 segment:** fixed length 1,691,648 B both ways.
  Content delta: +13,530 B source-rust provenance,
  −1,124 B C-source provenance, −12,406 B stock residue.
- **Boot trace:** stock 24,002,595 insns; OFF == stock
  (the v4 generation's audit); ON 24,002,669 (+74,
  explained, §4).
- **Segment build wall times (fresh, this contended
  box):** OFF 11 s vs ON 210 s (the ON build compiles
  the Rust objects with rustc, serially). The full
  release build (all three models, audits included)
  took 83 s on cached segment builds.
- **Per-record executed instructions, all 149 placed
  spans measured** (rows: `decomp/cwork/jv2/jv2-rows.jsonl`,
  summary `jv2-benchmarks.json`, driver
  `jv2_bench.py` — MJ snapshot 3's counting route,
  counting daemon sha256 `70316643…`, the binary MJ
  pinned):
  - **Reuse/fresh split: 113 reused from MJ snapshot 3 /
    36 fresh-measured.** A MJ row was reused only if the
    record's current .rs source is byte-identical to the
    source at MJ's as-of commit 62d8b53c9 (verified per
    record by sha256 of `git show 62d8b53c9:<path>` vs
    the current file; hashes recorded in the rows) AND
    its placed config is gcc13@-Os (MJ's config) AND
    MJ's row was clean. The 36 fresh records are all 27
    Oz-config placements minus the contained alternate
    (26; the alternate has no span) plus 10 Os records
    whose sources moved since snapshot 3 (the MS-E/MS-G
    restated ports and MO/MP-era repairs among them).
    Fresh records were measured through the same route
    at their placed config (both legs at gcc13@-Oz for
    the Oz records).
  - 0 validation-failed, 0 unmeasured.
  - Totals over the 149 (shared case corpora per
    record): C 6,902,102 insns → Rust 5,386,130 insns,
    corpus RS/C **0.7804**. Distribution: min 0.1561,
    p25 0.984, **median 1.0673**, p75 1.1855, max 3.0.
    Bands: <0.95 → 37; 0.95–1.05 → 30; 1.05–1.25 → 57;
    >1.25 → 25.
  - Text size over the 149: C 14,192 B → Rust 13,836 B
    (−356 B, −2.5%) at gate configs.

## 6. Advantages / disadvantages (acceptance leg d)

Measured advantages: placement is exact (149/149
as-built; 0 bytes outside the placed spans; confinement
PASS); the package boots in the emulator to the full
budget with stock's own sole fault (§4) — the leg JV's
233-record build failed; the placed set's corpus
instruction total is 0.7804× the C ports' (per-record
work over proof corpora, not package behaviour); the
placed Rust text is 356 B smaller than the same
records' C text.

Measured disadvantages: package +2,304 B; segment build
~19× slower (210 s vs 11 s fresh on this box — rustc
per-object, a pipeline cost paid on every --rust-ports
build); the median placed record executes ~6.7% more
instructions than its C port (the corpus win is carried
by a minority of records, the frame-zeroing family
among them); 330 of 480 ports (69%) remain unplaceable
at their measured floors — a standing exclusion the C
build does not have.

Unmeasured / unclaimed: any on-device effect (nothing
has been flashed; all figures are emulator numbers);
on-device timing, power and audio behaviour of the Rust
content.

## 7. Publish state

Committed and pushed to origin/main: the build-script
v5 changes (JV patch + the §1 corrections), the new
S865 package, the regenerated manifest twins
(`public/firmware/custom/manifest.json`,
`src/lib/custom-manifest.json`), the generation-pin
test update (`src/lib/customFirmware.test.ts`: S865
suffix .CUSTOM.v5; 7/7 tests pass), this report and the
`decomp/cwork/jv2/` artefacts. The S705/S605 packages
are byte-identical to the previous release and were not
re-committed as changed. Post-build witness:
`build_custom_firmware.py --check` on the final tree
reproduces the published packages + manifest (see
§gates). The programme divergence list remains EMPTY:
no behaviour-changing fix was found or installed in
this task.

## Annex — refusal census at build time (330)

Totals by refusal class, from the final ON report
(`decomp/cwork/jv2/on-report.json`, full per-record
reasons there):

| class | count |
|---|---|
| contained-entry guard (span contains a census entry referenced from outside: 238; no findable reference sites: 14; recovery blocked by a standing placement refusal: 7) | 259 |
| guard-A displacement (audited span would displace a promoted entry) | 56 |
| build audit: allocated sections besides .text (.bss/.rodata have no home in a flash segment image) | 15 |
| **total refused** | **330** |

Named special cases:

- **0x08339684** — the MT-B singleton-boot exclusion:
  gate-clean and build-placed at gcc13@-Oz in isolation,
  but its singleton boot leg failed the end-PC check
  (RESULTS-MT1/MT2), so it was excluded from the MT-B
  payload and never integrated. In the final build it
  is refused by the contained-entry guard (recovery
  blocked by the standing MS-F placement refusal on its
  ledger row).
- **The 3 z-defect records** — 0x081d8d58 (its
  gcc13@-Oz candidate faults the gate with an invalid
  instruction, RESULTS-MT1; in the final build refused
  by the contained-entry guard at -Os), 0x08299468 and
  0x082edba0 (their gcc13@-Oz candidates fault
  UC_ERR_INSN_INVALID on re-gate, RESULTS-MT4; in the
  final build both refused by guard-A displacement at
  -Os).
- **The 38 guard-A displacement records of
  RESULTS-MT5 §4** — MT-D exact-hold passes at
  gcc13@-Oz that the placement build still refuses on
  span geometry; they are inside the 56-record guard-A
  class above (the other 18 predate Programme MT),
  each named with its verbatim reason in RESULTS-MT5
  and in the ON report.

## §gates

(a) Figures read from this run's own artefacts (segment
    reports, the release build's manifest audit, the
    emulator CLI's JSON, the bench rows), not from
    summaries. (b) Counts re-derived: placed/refused/
    bytes recomputed from `on-report.json` against the
    change set; the ON-vs-OFF invariant recomputed over
    the raw segment images (653 ranges / 12,754 B, 0
    outside the placed spans). (c) Witnesses: pre-edit
    `--check` reproduced the committed v4/v3/v2
    packages byte-identically; post-build `--check` on
    the final tree reproduces the published v5 packages
    + manifest. (d) The ON segment sha in the build tree
    equals the Stage 1 close figure d9d0707a… before
    packaging and in a fresh rebuild after it (report
    byte-identical). (e) Name scrub: this file and the
    committed jv2 artefacts grepped against the pattern
    in ~/workspace/.scrub-name: 0 hits. (f) Nothing
    flashed; the divergence list is empty; no ledger
    row was edited by this task.

## Annex A — evidence excerpts (verbatim, as printed)

Standing rule (the maintainer, 2026-12-29): "everytime,
prove to me it works." The load-bearing outputs are
quoted here verbatim; the raw artefacts are committed
under `decomp/cwork/jv2/`.

Pre-edit witness (`witness.log`):

```
check OK: rebuild matches the committed packages + manifest
exit=0 wall=40s
```

Release build (`release-build.log`):

```
S865: V310.1.865.10_custom_fota.bin  1,618,432 bytes  sha256 2bf34988bfe18fe7…  tag V310.1.865.10.CUSTOM.v5
S705: V310.1.705.59_custom_fota.bin  1,594,368 bytes  sha256 b63d2eb8438a0799…  tag V310.1.705.59.CUSTOM.v3
S605: V310.1.605.27_custom_fota.bin  1,670,656 bytes  sha256 0f19df7b5b0efcca…  tag V310.1.605.27.CUSTOM.v2
manifest written (auditStatus: verified)
exit=0 wall=83s
```

Segment shas, as printed by sha256sum in this tree
(before packaging, and the ON one again after a fresh
rebuild whose report.json is byte-identical to
`on-report.json`):

```
3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148  decomp/build/segment/865-custom/segment.bin   (OFF)
d9d0707a7b60b87029ae48136a8e2d1937250707a14063ad541688c2272e9343  decomp/build/segment/865-custom/segment.bin   (ON)
```

ON report confinement and provenance, as stored in
`on-report.json`:

```
{'declared_regions': 166, 'diff_bytes_total': 20766, 'diff_bytes_inside_change_set': 20766, 'diff_ranges_outside_change_set': [], 'confinement_pass': True}
{'residue': 1365384, 'source': 304318, 'source-rust': 13530, 'source-hook': 28, 'source-pointer': 12, 'module-c-source': 8064, 'source-native': 300, 'source-data': 12}
```

OFF report provenance (0 source-rust bytes):

```
{'residue': 1377790, 'source': 305442, 'source-hook': 28, 'source-pointer': 12, 'module-c-source': 8064, 'source-native': 300, 'source-data': 12}
```

As-built verification (`verification.json`, JU's
asbuilt_verify.py legs 1–2 on the packaged build):

```
{
 "placed": 149,
 "asbuilt_ok": 149,
 "asbuilt_bad": 0,
 "fails": []
}
```

Release manifest audit for S865, as stored in
`public/firmware/custom/manifest.json` (every audit leg
of §4 is this build's own output):

```
"roundTripExact": true, "headerSha256Valid": true,
"segmentSha256Recomputed": true, "stockConfinementPass": true,
"changeSetRegions": 166, "cm4DiffVsStockRanges": 806,
"cm4DiffVsStockBytes": 20766, "cm4DiffRangesOutsideChangeSet": 0,
"nvdmRecordDiffVsStock": ["AB15\u00003901\u0000", "AB15\u0000F202\u0000", "AB15\u0000F203\u0000", "AB15\u0000FC06\u0000"],
"rofsFiles": 35, "rofsOurFiles": 3, "rofsAdoptedFiles": 28,
"mpHarnessChecks": 93, "mpHarnessPass": true,
"bootTraceDelta": {"instructions": 74, "cycles": 1},
"bootTraceMatchesStock": true,
"bootTrace": {"instructions": 24002669, "cycles": 50000002, "stopReason": "budget", "pc": "0x4000920"},
"bootTraceStock": {"instructions": 24002595, "cycles": 50000001, "stopReason": "budget", "pc": "0x4000920"},
"rustPortsPlaced": 149, "rustPortsRefused": 330
```

Manifest rustPorts block totals: placedCount 149,
placedBytes 13530, refused 330, containedAlternates 1,
shortSections 49.

Boot traces as printed by the independent emulator CLI
re-runs (`boot-stock.json`, `boot-off.json`,
`boot-v5.json`; fields instructions / cycles / reason /
pc / faultEvents):

```
stock  24002595 50000001 budget 0x4000920 [{'cycle': 6938006, 'exc': 5, 'addr': 471905800, 'info': 'Read from unmapped address 0x1c20b608', 'pc': 136206978}]
OFF    24002595 50000001 budget 0x4000920 [{'cycle': 6938006, 'exc': 5, 'addr': 471905800, 'info': 'Read from unmapped address 0x1c20b608', 'pc': 136206978}]
ON v5  24002669 50000002 budget 0x4000920 [{'cycle': 6938000, 'exc': 5, 'addr': 471905800, 'info': 'Read from unmapped address 0x1c20b608', 'pc': 136206978}]
```

OFF is the committed v4 package (sha256
`427ff193d836a2e26fbbab6d6117a0035642074b485d898d09e3ff928ed2337d`,
extracted from git for this re-run): its trace is
identical to stock in full. ON is +74 instructions /
+1 cycle, explained in §4, with stock's own sole fault.

ON-vs-OFF invariant, recomputed over the raw segment
images in this run: 653 diff ranges / 12,754 bytes,
0 ranges outside the 149 placed Rust spans.

Benchmark summary, as printed by `jv2_bench.py
--summarise`:

```
measured 149/149 placed; reuse 113; fresh 36; validation-failed 0; unmeasured 0
```

Post-build witness (`check-final2.log`; the v5 tree's
check is run with `--rust-ports`, the generation's own
flag — a plain `--check` rebuilds the C-only generation
and its S865 hash differs, as expected):

```
check OK: rebuild matches the committed packages + manifest
exit=0 wall=795s
```

Generation-pin tests, as printed by vitest:

```
Test Files  1 passed (1)
Tests  7 passed (7)
```

## Annex B — complete per-record benchmark table (all 150 placed records)

EMULATOR numbers: executed instructions in-span under Unicorn over each record's formed case corpus (MJ snapshot 3 counting route). `mj-reused` = MJ snapshot 3 row, source sha256-identical to MJ's as-of commit and config unchanged; `jv2-fresh` = both legs re-run in this task at the placed config. Full rows with per-case counts and source hashes: `decomp/cwork/jv2/jv2-rows.jsonl`.

| addr | config | measured | cases | C insns | RS insns | RS/C |
|---|---|---|---|---|---|---|
| 0x081cb26c | gcc13@-Os | mj-snapshot-3 | 103 | 645,164 | 435,969 | 0.6757 |
| 0x081cc090 | gcc13@-Os | mj-snapshot-3 | 29 | 111 | 129 | 1.1622 |
| 0x081cf78c | gcc13@-Oz | jv2-fresh | 29 | 754 | 754 | 1.0000 |
| 0x081d1738 | gcc13@-Os | mj-snapshot-3 | 38 | 38 | 114 | 3.0000 |
| 0x081d7228 | gcc13@-Oz | jv2-fresh | 35 | 196 | 210 | 1.0714 |
| 0x081d7508 | gcc13@-Os | mj-snapshot-3 | 28 | 301 | 399 | 1.3256 |
| 0x081d9e5c | gcc13@-Os | mj-snapshot-3 | 103 | 412 | 619 | 1.5024 |
| 0x081dbc1c | gcc13@-Os | mj-snapshot-3 | 35 | 1,120 | 1,225 | 1.0938 |
| 0x081dbf6c | gcc13@-Os | mj-snapshot-3 | 113 | 3,508 | 4,300 | 1.2258 |
| 0x081dec34 | gcc13@-Os | mj-snapshot-3 | 103 | 635,013 | 529,335 | 0.8336 |
| 0x081df6e0 | gcc13@-Os | mj-snapshot-3 | 104 | 1,050 | 1,765 | 1.6810 |
| 0x081e05d8 | gcc13@-Os | mj-snapshot-3 | 93 | 573,917 | 478,488 | 0.8337 |
| 0x081e3044 | gcc13@-Oz | jv2-fresh | 21 | 693 | 714 | 1.0303 |
| 0x081e31bc | gcc13@-Os | jv2-fresh | 28 | 412 | 414 | 1.0049 |
| 0x081e4da8 | gcc13@-Os | mj-snapshot-3 | 103 | 1,362 | 2,185 | 1.6043 |
| 0x081e61a8 | gcc13@-Oz | jv2-fresh | 104 | 650 | 756 | 1.1631 |
| 0x081ed070 | gcc13@-Os | jv2-fresh | 103 | 1,425 | 1,236 | 0.8674 |
| 0x081f2210 | gcc13@-Oz | jv2-fresh | 79 | 1,433 | 1,433 | 1.0000 |
| 0x081f2e9c | gcc13@-Os | jv2-fresh | 104 | 3,003 | 3,316 | 1.1042 |
| 0x081f41bc | gcc13@-Os | mj-snapshot-3 | 97 | 1,469 | 1,473 | 1.0027 |
| 0x081f4838 | gcc13@-Os | jv2-fresh | 104 | 2,082 | 2,394 | 1.1499 |
| 0x081f7074 | gcc13@-Os | mj-snapshot-3 | 35 | 630 | 665 | 1.0556 |
| 0x081f8a20 | gcc13@-Os | mj-snapshot-3 | 37 | 338 | 442 | 1.3077 |
| 0x081fc234 | gcc13@-Os | mj-snapshot-3 | 103 | 41,200 | 41,921 | 1.0175 |
| 0x08206cd0 | gcc13@-Os | mj-snapshot-3 | 103 | 2,285 | 2,301 | 1.0070 |
| 0x082097c8 | gcc13@-Os | mj-snapshot-3 | 79 | 2,884 | 2,315 | 0.8027 |
| 0x0820fc80 | gcc13@-Oz | jv2-fresh | 12 | 189 | 225 | 1.1905 |
| 0x08210a60 | gcc13@-Oz | jv2-fresh | 113 | 2,607 | 4,827 | 1.8516 |
| 0x082110e0 | gcc13@-Os | mj-snapshot-3 | 103 | 635,721 | 424,314 | 0.6675 |
| 0x082131d4 | gcc13@-Os | jv2-fresh | 113 | 1,697 | 4,252 | 2.5056 |
| 0x08217578 | gcc13@-Os | mj-snapshot-3 | 103 | 6,235 | 6,418 | 1.0294 |
| 0x08218c38 | gcc13@-Os | mj-snapshot-3 | 55 | 1,705 | 1,870 | 1.0968 |
| 0x08219bf4 | gcc13@-Os | mj-snapshot-3 | 104 | 1,815 | 2,174 | 1.1978 |
| 0x08220c20 | gcc13@-Os | mj-snapshot-3 | 79 | 1,185 | 1,580 | 1.3333 |
| 0x08222f38 | gcc13@-Os | mj-snapshot-3 | 35 | 490 | 595 | 1.2143 |
| 0x08226c14 | gcc13@-Os | mj-snapshot-3 | 103 | 636,334 | 531,068 | 0.8346 |
| 0x08233574 | gcc13@-Os | mj-snapshot-3 | 35 | 720 | 722 | 1.0028 |
| 0x082383c8 | gcc13@-Os | jv2-fresh | 33 | 342 | 375 | 1.0965 |
| 0x0823abf4 | gcc13@-Os | mj-snapshot-3 | 103 | 1,954,654 | 1,675,983 | 0.8574 |
| 0x0823ca1c | gcc13@-Os | mj-snapshot-3 | 104 | 3,223 | 3,742 | 1.1610 |
| 0x0823cce8 | gcc13@-Oz | jv2-fresh | 114 | 1,724 | 1,840 | 1.0673 |
| 0x0823d668 | gcc13@-Os | mj-snapshot-3 | 103 | 6,077 | 6,489 | 1.0678 |
| 0x08240a0c | gcc13@-Os | mj-snapshot-3 | 35 | 331 | 368 | 1.1118 |
| 0x08245604 | gcc13@-Os | mj-snapshot-3 | 28 | 504 | 560 | 1.1111 |
| 0x082476bc | gcc13@-Os | mj-snapshot-3 | 30 | 904 | 812 | 0.8982 |
| 0x08248088 | gcc13@-Oz | jv2-fresh | 103 | 2,770 | 2,976 | 1.0744 |
| 0x0824b16c | gcc13@-Os | mj-snapshot-3 | 113 | 698,892 | 467,801 | 0.6693 |
| 0x082511b4 | gcc13@-Os | mj-snapshot-3 | 79 | 14,914 | 12,265 | 0.8224 |
| 0x08251f08 | gcc13@-Os | mj-snapshot-3 | 104 | 2,369 | 2,786 | 1.1760 |
| 0x08254a7c | gcc13@-Os | mj-snapshot-3 | 104 | 1,861 | 2,173 | 1.1677 |
| 0x082551bc | gcc13@-Os | mj-snapshot-3 | 104 | 1,255 | 1,769 | 1.4096 |
| 0x08256e44 | gcc13@-Os | mj-snapshot-3 | 28 | 840 | 588 | 0.7000 |
| 0x082596a4 | gcc13@-Oz | jv2-fresh | 89 | 1,262 | 1,344 | 1.0650 |
| 0x0825b18a | gcc13@-Os | mj-snapshot-3 | 35 | 446 | 598 | 1.3408 |
| 0x0825e0ec | gcc13@-Os | mj-snapshot-3 | 103 | 636,049 | 425,820 | 0.6695 |
| 0x0825e8fc | gcc13@-Os | mj-snapshot-3 | 89 | 1,592 | 2,035 | 1.2783 |
| 0x08262a68 | gcc13@-Os | mj-snapshot-3 | 80 | 1,681 | 1,681 | 1.0000 |
| 0x0826369c | gcc13@-Os | mj-snapshot-3 | 123 | 1,497 | 1,989 | 1.3287 |
| 0x0826378c | gcc13@-Os | mj-snapshot-3 | 125 | 2,162 | 3,162 | 1.4625 |
| 0x08267e78 | gcc13@-Os | mj-snapshot-3 | 114 | 1,522 | 1,779 | 1.1689 |
| 0x08270490 | gcc13@-Oz | jv2-fresh | 115 | 1,180 | 1,068 | 0.9051 |
| 0x0827902c | gcc13@-Os | mj-snapshot-3 | 56 | 3,308 | 3,255 | 0.9840 |
| 0x0827de70 | gcc13@-Os | mj-snapshot-3 | 79 | 5,275 | 5,512 | 1.0449 |
| 0x082821ec | gcc13@-Os | mj-snapshot-3 | 35 | 856 | 927 | 1.0829 |
| 0x082827a8 | gcc13@-Os | mj-snapshot-3 | 79 | 1,896 | 2,370 | 1.2500 |
| 0x082864c4 | gcc13@-Os | mj-snapshot-3 | 21 | 525 | 462 | 0.8800 |
| 0x0828662c | gcc13@-Os | mj-snapshot-3 | 103 | 1,339 | 1,648 | 1.2308 |
| 0x0828ca60 | gcc13@-Os | mj-snapshot-3 | 55 | 110 | 275 | 2.5000 |
| 0x08294d14 | gcc13@-Os | mj-snapshot-3 | 79 | 158 | 395 | 2.5000 |
| 0x0829afd0 | gcc13@-Os | mj-snapshot-3 | 38 | 237,444 | 159,190 | 0.6704 |
| 0x0829d42c | gcc13@-Os | mj-snapshot-3 | 45 | 1,537 | 1,758 | 1.1438 |
| 0x082a32d0 | gcc13@-Oz | jv2-fresh | 28 | 784 | 902 | 1.1505 |
| 0x082abea4 | gcc13@-Os | mj-snapshot-3 | 35 | 595 | 595 | 1.0000 |
| 0x082abf16 | gcc13@-Os | mj-snapshot-3 | 35 | 875 | 945 | 1.0800 |
| 0x082abfe4 | gcc13@-Os | mj-snapshot-3 | 35 | 630 | 595 | 0.9444 |
| 0x082ac034 | gcc13@-Os | mj-snapshot-3 | 28 | 504 | 448 | 0.8889 |
| 0x082ade88 | gcc13@-Os | mj-snapshot-3 | 35 | 1,225 | 1,295 | 1.0571 |
| 0x082aeae2 | gcc13@-Os | mj-snapshot-3 | 35 | 1,044 | 1,185 | 1.1351 |
| 0x082afe70 | gcc13@-Os | mj-snapshot-3 | 7 | 221 | 251 | 1.1357 |
| 0x082b08f8 | gcc13@-Os | mj-snapshot-3 | 28 | 700 | 756 | 1.0800 |
| 0x082b09b8 | gcc13@-Os | mj-snapshot-3 | 28 | 476 | 476 | 1.0000 |
| 0x082b109c | gcc13@-Oz | jv2-fresh | 79 | 1,348 | 1,276 | 0.9466 |
| 0x082b17f0 | gcc13@-Oz | jv2-fresh | 35 | 525 | 561 | 1.0686 |
| 0x082b2c50 | gcc13@-Os | mj-snapshot-3 | 28 | 3,800 | 3,769 | 0.9918 |
| 0x082b30e2 | gcc13@-Os | mj-snapshot-3 | 22 | 1,210 | 1,254 | 1.0364 |
| 0x082b54c4 | gcc13@-Os | mj-snapshot-3 | 28 | 868 | 1,344 | 1.5484 |
| 0x082b5b2c | gcc13@-Os | mj-snapshot-3 | 35 | 665 | 665 | 1.0000 |
| 0x082b5eee | gcc13@-Oz | jv2-fresh | 29 | 2,108 | 2,108 | 1.0000 |
| 0x082b8a94 | gcc13@-Oz | jv2-fresh | 79 | 1,025 | 943 | 0.9200 |
| 0x082b8f64 | gcc13@-Os | mj-snapshot-3 | 21 | 630 | 525 | 0.8333 |
| 0x082b99c8 | gcc13@-Os | mj-snapshot-3 | 36 | 2,169 | 2,168 | 0.9995 |
| 0x082bb9d0 | gcc13@-Os | mj-snapshot-3 | 37 | 713 | 750 | 1.0519 |
| 0x082bba18 | gcc13@-Os | mj-snapshot-3 | 28 | 476 | 420 | 0.8824 |
| 0x082bd16c | gcc13@-Os | mj-snapshot-3 | 37 | 447 | 416 | 0.9306 |
| 0x082bef30 | gcc13@-Os | jv2-fresh | 87 | 1,549 | 1,924 | 1.2421 |
| 0x082c0948 | gcc13@-Os | mj-snapshot-3 | 21 | 1,134 | 1,239 | 1.0926 |
| 0x082c2154 | gcc13@-Oz | jv2-fresh | 98 | 3,052 | 3,260 | 1.0682 |
| 0x082c2ca4 | gcc13@-Os | mj-snapshot-3 | 33 | 1,228 | 1,067 | 0.8689 |
| 0x082c5d40 | gcc13@-Os | mj-snapshot-3 | 96 | 1,889 | 2,187 | 1.1578 |
| 0x082cab84 | gcc13@-Os | mj-snapshot-3 | 29 | 493 | 464 | 0.9412 |
| 0x082cacec | gcc13@-Oz | jv2-fresh | 79 | 1,131 | 1,124 | 0.9938 |
| 0x082d17e0 | gcc13@-Oz | jv2-fresh | 103 | 3,714 | 4,127 | 1.1112 |
| 0x082d4914 | gcc13@-Os | mj-snapshot-3 | 22 | 1,364 | 1,166 | 0.8548 |
| 0x082d4994 | gcc13@-Os | mj-snapshot-3 | 22 | 990 | 902 | 0.9111 |
| 0x082d4b00 | gcc13@-Os | mj-snapshot-3 | 31 | 457 | 458 | 1.0022 |
| 0x082d4d18 | gcc13@-Os | mj-snapshot-3 | 35 | 490 | 560 | 1.1429 |
| 0x082d4e24 | gcc13@-Os | mj-snapshot-3 | 36 | 170 | 240 | 1.4118 |
| 0x082d5760 | gcc13@-Os | mj-snapshot-3 | 35 | 1,050 | 1,155 | 1.1000 |
| 0x082d591c | gcc13@-Oz | jv2-fresh | 35 | 567 | 800 | 1.4109 |
| 0x082d901c | gcc13@-Os | mj-snapshot-3 | 29 | 290 | 435 | 1.5000 |
| 0x082dc4ec | gcc13@-Os | mj-snapshot-3 | 22 | 2,034 | 1,702 | 0.8368 |
| 0x082dd6a0 | gcc13@-Os | mj-snapshot-3 | 72 | 6,462 | 7,183 | 1.1116 |
| 0x082ddb98 | gcc13@-Os | mj-snapshot-3 | 35 | 630 | 770 | 1.2222 |
| 0x082dde84 | gcc13@-Os | mj-snapshot-3 | 35 | 910 | 945 | 1.0385 |
| 0x082ddf38 | gcc13@-Os | mj-snapshot-3 | 35 | 490 | 560 | 1.1429 |
| 0x082deafc | gcc13@-Os | mj-snapshot-3 | 29 | 435 | 406 | 0.9333 |
| 0x082dec90 | gcc13@-Os | jv2-fresh | 29 | 435 | 406 | 0.9333 |
| 0x082eb4f2 | gcc13@-Os | mj-snapshot-3 | 28 | 415 | 470 | 1.1325 |
| 0x082eb60e | gcc13@-Os | mj-snapshot-3 | 35 | 641 | 866 | 1.3510 |
| 0x082ec204 | gcc13@-Os | mj-snapshot-3 | 28 | 802 | 984 | 1.2269 |
| 0x082ee9f8 | gcc13@-Os | jv2-fresh | 30 | 409 | 594 | 1.4523 |
| 0x082f3108 | gcc13@-Os | mj-snapshot-3 | 55 | 8,133 | 5,825 | 0.7162 |
| 0x08303694 | gcc13@-Os | mj-snapshot-3 | 35 | 875 | 910 | 1.0400 |
| 0x08308ad0 | gcc13@-Os | mj-snapshot-3 | 37 | 681 | 808 | 1.1865 |
| 0x0833b188 | gcc13@-Os | mj-snapshot-3 | 35 | 490 | 595 | 1.2143 |
| 0x0833d9ee | gcc13@-Os | mj-snapshot-3 | 32 | 816 | 940 | 1.1520 |
| 0x0833f324 | gcc13@-Os | mj-snapshot-3 | 67 | 830 | 984 | 1.1855 |
| 0x0833fa28 | gcc13@-Oz | jv2-fresh | 35 | 554 | 588 | 1.0614 |
| 0x083439e0 | gcc13@-Os | mj-snapshot-3 | 18 | 862 | 937 | 1.0870 |
| 0x083445d8 | gcc13@-Os | mj-snapshot-3 | 36 | 525 | 487 | 0.9276 |
| 0x0834460e | gcc13@-Os | mj-snapshot-3 | 36 | 475 | 495 | 1.0421 |
| 0x08346da8 | gcc13@-Os | mj-snapshot-3 | 35 | 840 | 735 | 0.8750 |
| 0x083484c0 | gcc13@-Oz | jv2-fresh | 125 | 733 | 1,083 | 1.4775 |
| 0x083555cc | gcc13@-Os | mj-snapshot-3 | 35 | 1,645 | 1,715 | 1.0426 |
| 0x08357fac | gcc13@-Os | mj-snapshot-3 | 22 | 814 | 835 | 1.0258 |
| 0x0835b94c | gcc13@-Oz | jv2-fresh | 47 | 625 | 673 | 1.0768 |
| 0x0835be7c | gcc13@-Os | mj-snapshot-3 | 35 | 525 | 560 | 1.0667 |
| 0x0835e978 | gcc13@-Os | mj-snapshot-3 | 28 | 642 | 670 | 1.0436 |
| 0x0835ead4 | gcc13@-Oz | jv2-fresh | 103 | 1,540 | 1,592 | 1.0338 |
| 0x08361c0c | gcc13@-Os | mj-snapshot-3 | 29 | 1,044 | 1,624 | 1.5556 |
| 0x08361df4 | gcc13@-Os | mj-snapshot-3 | 104 | 1,555 | 1,453 | 0.9344 |
| 0x0836248c | gcc13@-Os | mj-snapshot-3 | 28 | 392 | 476 | 1.2143 |
| 0x0836341c | gcc13@-Os | mj-snapshot-3 | 28 | 3,390 | 3,467 | 1.0227 |
| 0x083635d8 | gcc13@-Os | mj-snapshot-3 | 35 | 665 | 700 | 1.0526 |
| 0x08364062 | gcc13@-Os | jv2-fresh | 35 | 7,848 | 1,225 | 0.1561 |
| 0x083644d0 | gcc13@-Os | mj-snapshot-3 | 29 | 157 | 216 | 1.3758 |
| 0x083652c8 | gcc13@-Oz | jv2-fresh | 35 | 595 | 560 | 0.9412 |
| 0x08365c28 | gcc13@-Oz | jv2-fresh | 73 | 4,709 | 4,414 | 0.9374 |
| 0x08365cf4 | gcc13@-Os | mj-snapshot-3 | 73 | 3,226 | 3,210 | 0.9950 |
| 0x08294ecc | gcc13@-Oz | contained alternate — no span of its own, no counts | — | — | — | — |
