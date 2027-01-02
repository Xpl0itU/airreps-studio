# RESULTS-P1-W8 — Step 4: FULL ACCEPTANCE on the v9 candidate's shipped bytes

Branch `oz-v8`, worktree `~/workspace/airreps/oz-wt`. Drivers and
accounts in `decomp/cwork/oz/p3b2s/p1w8/`. Acceptance ran on the
shipped bytes only; nothing was fixed, rebuilt into the candidate,
published or flashed. Daemon of record for every gate/fn_diff leg:
the production binary, md5 **e906c9c621c55534af184225483eb8ea**
(pin asserted in each runner before its control; control
0x0834615c fn_diff IDENTICAL 97 re-run and passed before the
leg-2 and leg-8 batches, `w8-control.json`, `w8-control-audio.json`).

## 0. Subject identity (verified before any test)

| artefact | sha256 | bytes |
|---|---|---|
| `V310.1.865.10_custom_fota_v9.bin` | 75f74e46f5f8bbb9803a36dd657314396eb7eba01278180fa3aa312b8d100c23 | 1,670,144 |
| `segment-w7.bin` | 39017a4decd740a44dfa46b00dda9c3848569310cae249edf2314508c1340d14 | 2,030,920 |

Both match the brief and RESULTS-P1-W7 exactly. Placed list
`placed-w7.json`: 573 (102 in-span + 471 relocated), as built.

## 1. Leg table

| # | leg | verdict | evidence |
|---|---|---|---|
| 1 | PRESENCE | **PASS** | §2 |
| 2 | 3 NO-ACCOUNT RECORDS | **FAIL** | §3 — 0x0828be94 convicted |
| 3 | CONFINEMENT | **PASS** | §4 |
| 4 | BOOT (mapped, re-pinned) | **PASS** | §5 |
| 5 | INSTALL-OVER | **PASS** | §6 |
| 6 | MAGICPAIRING | **PASS** | §7 |
| 7 | NR SCENARIO (image level) | **PASS** | §8 |
| 8 | AUDIO fn_diff (span-correct packaged) | **FAIL** | §9 — 4 divergent records named |
| 9 | BINDIFF vs stock .10 | **PASS** | §10 |
| 10 | PH AUDIT | **PASS** | §11 |
| 11 | WITNESS | **PASS as labelled substitution** (standing route does not cover this packaging) | §12 |

## 2. Leg 1 — PRESENCE: PASS

Independent from the package side (`p1w8/w8_bytes.py`): the v9
package was unpacked fresh (fota_pack, extended bounds EXT
339,272); the packaged CM4 segment is byte-identical to
`segment-w7.bin` (sha256 39017a4d… above). Per record, on the
packaged segment: all **102/102 in-span** records carry non-stock
bytes over their build change-set span at the entry; all
**471/471 relocated** records have a 4 B B.W thunk at the entry
decoding to their placed cave and a non-erased body of exactly
`cave_span` at the cave. 573/573 present. (W7's closing check
accounted 570/573 by gate-form byte-identity; presence in the
packaged bytes is 573/573 — the 3 it could not account are leg 2.)

## 3. Leg 2 — THE 3 NO-ACCOUNT RECORDS: FAIL

W7 carried 0x0828bc80, 0x0828be94, 0x08294ecc as "build-report
placed but no packaged Rust bytes at their entries (seg_equal
False already in B2)". That disposition is **wrong for v9** and
is corrected here on the shipped bytes:

- In B2's segment (`p3b2/segment-v8-ext.bin`), 0x0828bc80 and
  0x08294ecc held stock bytes at their entries and 0x0828be94
  held stock bytes at its entry. In **v9 all three carry Rust
  port bytes** at their entries: each packaged span (74 / 52 /
  56 B, the report's `source-rust` change-set spans) equals the
  record's build object `.text` section
  (`obj/src_rust_*_0828bc80/0828be94/08294ecc_rs.o`, section
  sizes 74 / 52 / 56 B) with link relocations applied — byte
  diffs vs the raw section only at branch/call relocation sites.
  Diff vs stock over span: 70/74, 50/52, 41/56 B. They are in
  `report-w7.json` `rust_ports.placed`, in no `oa_rescue` list,
  and were placed in-span by the W7 build, not carried residue.
- Gate evidence: the gate-form (bytecheck_inspan) compile does
  **not** equal the packaged bytes for any of the three
  (`bytecheck-inspan.json`: seg_equal False for bc80/94ecc;
  be94 has no in-span account at all — its only prior gate is
  JV4's *relocated* gate at cave 0x8340ab2, a different form).
  So at build time none of the three carried a gate account for
  the bytes shipped. This acceptance ran the missing account:
  the B2S build-form blob re-gate (`p1w8/w8_blobgate.py`;
  candidate = the exact packaged bytes; gate exact-hold vs the
  record's baseline + blob fn_diff IDENTICAL, joint_fail(a+b)=0;
  production daemon, control first). Results
  (`p1w8/w8-blobgate.json`):

| record | gate (comparable, failures, blocks) | fn_diff (verdict, comparable, joint_fail a+b) | blob-gate verdict |
|---|---|---|---|
| 0x0828bc80 | 103, 0, 3/3 (baseline 103/0 3/3) | IDENTICAL, 233, 0 | **PASS** |
| 0x0828be94 | 1, 102 ("case all-zero: r0 differs"), blocks partial | IDENTICAL headline, 232, **230** | **FAIL** |
| 0x08294ecc | 104, 0, 4/4 (baseline 104/0 4/4) | IDENTICAL, 234, 0 | **PASS** |

- **0x0828be94 is an acceptance failure, named as such**: the
  package ships its Rust build-form bytes in-span, no gate
  account covered them at build time, and the build-form blob
  gate convicts them (comparable 1/103, 102 failures; fn_diff
  joint_fail 230). Same signature class as B2S's 9 in-span
  build-form FAILs, which were taken OUT. Its v9 in-span form
  also overwrote cluster-source bytes at its entry (its stock
  source is `src/app/cluster_08288000.S`; JV4 had placed it
  relocated precisely to avoid the twin/cluster problem).
  0x0828bc80 and 0x08294ecc are covered as of this run by the
  blob-gate accounts above (post-hoc, build-form standard —
  the same standard B2S applied to its 33).

## 4. Leg 3 — CONFINEMENT: PASS

Recomputed on the shipped segment vs stock .10 segment
(`w8_bytes.py`): common-length diff **21,591 B in 1,540 ranges,
0 ranges / 0 bytes outside the declared change set** (1,066
regions); extension tail 339,272 B with 113,899 non-0xFF bytes,
**0 outside the change set** (`bindiff-w8.json`). Total
21,591 + 113,899 = **135,490 diff bytes, all inside** — exactly
W7's build-time figure, independently reproduced.

## 5. Leg 4 — BOOT (mapped boot region, re-pinned): PASS

Route: PU Phase 1's re-pin — `boot_trace()` from pu-wt's
`scripts/build_custom_firmware.py` (the Studio tree's standing
harness), emulator CLI boot mode mapping the source-built boot
region by default; both traces declare the mapped configuration
verbatim. Stock re-run this run; candidate = shipped v9 package
(`p1w8/w8_boot.py`, traces in `p1w8/w8-boot.json`). Budget
50,000,000 cycles both.

| field | stock .10 (this run) | v9 candidate (this run) |
|---|---|---|
| bootRegion | mapped (source-built boot region at flash phys [0, 0x14000): decomp/build/bootregion/bootregion.bin) | mapped (source-built boot region at flash phys [0, 0x14000): decomp/build/bootregion/bootregion.bin) |
| stop reason | budget | budget |
| cycles | 50,000,001 | 50,000,000 |
| instructions | 23,129,684 | 23,143,584 (+13,900) |
| fault events | 1 | 1 |
| fault cycle | 37,198,443 | 37,241,246 |
| fault exc | 6 | 6 |
| fault addr | 0xFFFFFFF1 (4294967281) | 0xFFFFFFF1 (4294967281) |
| fault info | Unaligned 32-bit write at 0xfffffff1 (UNALIGN_TRP set) | Unaligned 32-bit write at 0xfffffff1 (UNALIGN_TRP set) |
| fault pc | 0x08267E62 (136740450) | 0x08267E62 (136740450) |
| end ipsr | 6 | 6 |
| end pc | 0x4000a6a | 0x4000a6c (not an endpoint identity, per the re-pin) |
| end sp | 0x14240e90 | 0x14240e90 |

Stock reproduces the pinned endpoint field-for-field (cycle
37,198,443, fault {exc 6, addr 0xFFFFFFF1, pc 0x08267E62}, the
NVDM-scan assert). The candidate reaches the **same endpoint
class**: same budget stop, same single fault event identity in
(exc, addr, info, pc), same end exception context (ipsr 6). The
fault cycle shifts +42,803 with the placed code on the boot
path; cycle is not part of the re-pinned identity tuple.
**Neither convicted mechanism is present in the v9 trace**: no
RAM2 read of unmapped 0x142C0000 / BusFault at cycle ~27.8M
(the v7 0x081CEE8C class — that record is relocated and
gate-cleared in v9, and the trace shows no such event), and no
transfer to 0x240 / UsageFault at cycle ~6.93M (the v8
0x081CF064 class — that record is OUT of v9 entirely). The
candidate's only fault event is the endpoint assert itself,
42,803 cycles after stock's, with no earlier fault of any kind.

## 6. Leg 5 — INSTALL-OVER: PASS

JV4 acceptance route (NX-S2 method): `flashTwsFota` +
`RaceClient` + `VirtualTbDevice`, FC06 read-back after commit
(test adapted from JV4's `package/install-over.test.ts` to the
v9 package + tag; log `p1w8/install-over-w8.log`):
stock .10 → v9 **PASS** (24.5 s) and v5 → v9 **PASS** (24.4 s);
both read back firmwareVersion `V310.1.865.10.CUSTOM.v9` after
commit, stages included ready-to-commit and complete. 2/2.

## 7. Leg 6 — MAGICPAIRING: PASS

Module slot (0x0822F300, 8,064 B) extracted from the packaged
v9 segment: sha256
1b8615f43b43d0f2571cb59cadd1abf045ca6e8951f33a2ad9e32104f10d93a6,
**byte-identical to the build module** (`module.bin`, same
sha). The 93-step feature harness on the extracted bytes
(builder's exact flags): **93/93 PASS, 0 FAIL**, "RESULT: all
checks passed" (`p1w8/mp-harness-w8.log`).

## 8. Leg 7 — NR SCENARIO at image level: PASS

OV's route (`ov_run.py` nr leg; JV4's scenario corpus, 192
refresh + 212 handler cases per unit, run against the packaged
v9 segment slices; controls = stock-vs-stock). Route note: the
first attempt bound ov-wt's own retired-daemon path and every
case errored on its admission gate; the run of record binds
the production daemon (AE2RUN_BIN = the pinned production
binary), which is the daemon every other leg here used
(`p1w8/nr-w8.json`, copied from the run's `nr.json`):

| unit | controls | in-class diverged | out-of-class identical |
|---|---|---|---|
| refresh 0x081FA540 (192) | 192/192 comparable, 0 fail | **5/5** | **187/187** |
| handler 0x081FAB14 (212) | 212/212 comparable, 0 fail | **20/20** | **192/192** |

The fix fires in-class only; out-of-class identical to stock;
controls clean.

## 9. Leg 8 — AUDIO fn_diff, span-correct packaged: FAIL

The leg PC Phase 4 owed, run as specified (`p1w8/w8_audio.py`):
the 135-record NC audio census against packaged v9; candidate =
the exact packaged bytes sliced at the record's **correct**
span — in-span records at their build change-set span, relocated
records at their cave body/cave_span — never census size (OY's
truncation, PC P4's 10 false divergences, not repeated);
instrument blob_fn_diff on the production daemon, control
IDENTICAL 97 first. Per-record accounts `p1w8/audio-*.json`,
summary `p1w8/w8-audio-summary.json`.

Totals: **55 identical-bytes, 74 fn_diff IDENTICAL (joint_fail
0), 2 attributed-contained, 4 DIVERGENT.**

- attributed-contained: 0x0822f0e0 (MP module region record;
  6,066 diff bytes, 0 outside the change set) and 0x0828b2fc
  (not placed in v9; its over-large 5,912 B census span contains
  other records' declared changes; 140 diff bytes, 0 outside).
- **DIVERGENT — 4 records**, each fn_diff headline IDENTICAL
  with **0 divergent cases but joint_fail(a+b) ≈ all comparable
  cases** — the candidate leg joint-fails with the C-twin leg
  on effectively every case:

| record | route/span | comparable | joint_fail a+b | PC P4 pre-fix tally |
|---|---|---|---|---|
| 0x0825e02c | in-span, 42 B | 233 | **233** | 233/233 |
| 0x0828be94 | in-span, 52 B | 232 | **230** | 230/232 |
| 0x0828d7dc | in-span, 36 B | 232 | **230** | 230/232 |
| 0x0828f5a4 | in-span, 18 B | 90 | **90** | 90/90 |

  These are four of PC Phase 4's five "real defect" tail-class
  records (dropped exit tail call, C twin + Rust port). Their
  v9 packaged tallies reproduce PC's convicted pre-fix tallies
  exactly. Instrument check, run this run: the same blob
  construction with **stock bytes as candidate** gives
  joint_fail 0 on all four (R-leg pass; the run's DIVERGENT
  headline there is driven by the convicted C-twin leg) — the
  instrument forms these records fine; the joint-fail
  signature belongs to the packaged forms, not the harness.
  The fifth PC defect record, 0x0828f5bc, is clean in v9
  (relocated, IDENTICAL, joint_fail 0). Note 0x0828be94 is
  convicted by both leg 2 and this leg, on independent
  instruments (gate + fn_diff). No other audio record
  diverges; the 10 records OY's truncated slicing falsely
  diverged all read IDENTICAL at their correct spans.

## 10. Leg 9 — BINDIFF vs stock .10: PASS (0 unattributed)

Fresh unpack of both packages (`p1w8/w8_bindiff.py`,
`p1w8/bindiff-w8.json`): header 147 B / 8 ranges — header
SHA-256 (32 B @0x0), payload length (2 B @0x10b), version TLV
(9 B @0x121), and the TLV 0x0012 mover-table / segment-SHA
spans (@0x146, 0x14e, 0x15a, 0x18e, 0x1a7) rewritten for the
extended CM4 — named build structures. DSP0: **0 diff bytes**
(sha 3fcca1fd… both sides). CM4 common length: 21,591 B /
1,540 ranges, **0 outside the change set**, by covering class:
source-rust 10,757; module-c-source 7,899; source-oa-thunk
1,872; source-nr-divergent 702; seam-range inside merged
change set 280; source-native 32; source-hook 31;
source-data 11; source-pointer 7. Extension region: 113,899
non-0xFF bytes, **0 outside the change set**. NVDM: 320
records per side, payload-changed records exactly {3901,
F202, F203, FC06}, FC06 = `V310.1.865.10.CUSTOM.v9`. ROFS:
34 files, 193,821 B / 2,074 ranges inside file spans, 27
files differ from stock (the adopted set class of the v7
line: 26 adopted + 1 own). **Unattributed bytes: 0.**

## 11. Leg 10 — PH AUDIT: PASS

`ph-audit-w7.json` records `segment_sha256`
39017a4decd740a44dfa46b00dda9c3848569310cae249edf2314508c1340d14
== the shipped segment sha (§0), so the build-time audit ran
on the shipped bytes. It was additionally **re-run this run**
(`run_ph_audit_w7.py` verbatim): output byte-identical to the
committed `ph-audit-w7.json`; affected rows 13, all class
`entry-bytes-differ-inside-foreign-region` (4 inside
source-oa-thunk owners, 9 inside the MagicPairing module
region owner 0x0822f300); **Class-1 = 0** by the standing raw
row formula.

## 12. Leg 11 — WITNESS: PASS as labelled substitution

The standing route does **not** cover this packaging, stated
exactly: JV4's witness is `scripts/build_custom_firmware.py
--check` against the committed packages + manifest. That
builder's manifest on this branch is the .CUSTOM.v8 generation
(manifest tagSuffix `.CUSTOM.v8`, GENERATION_TREES pin for the
Studio-builder generations); the v9 package was produced by
the `ext_build.py` / `pack_w7.py` (pack_b2s) route, is in no
manifest, and `--check` neither rebuilds nor compares it.
Running `--check` would witness v8, not v9, so it was not run
as a substitute.

Substitution (the strongest available reproducibility
evidence, labelled as such): a deterministic rebuild from the
committed inputs, this run —
- segment rebuild with W7's exact invocation
  (`p3b2/ext_build.py 0x52D48 --model 865 --baseline custom
  --rust-ports --rust-allowlist p3b2s/allowlist-b2s.json
  --jv4-recipes p3b2/recipes-final-v8.json --oa-rescue
  p3b2s/rescue-b2s.json`, rc=0, log `p1w8/rebuild-w8.log`):
  rebuilt `segment.bin` sha256
  **39017a4decd740a44dfa46b00dda9c3848569310cae249edf2314508c1340d14**
  — identical to the shipped segment; rebuilt `report.json`
  sha256 e339070efd5fc86c35f3a4d0d7483b2b71c59d2490f51c3d2709e4997d26f079,
  also identical to its pre-rebuild value.
- repack (`pack_w7.py`, rc=0, log `p1w8/repack-w8.log`):
  package sha256
  **75f74e46f5f8bbb9803a36dd657314396eb7eba01278180fa3aa312b8d100c23**
  — identical to the shipped package, round-trip asserted in
  the pack leg itself.

Gap named: no manifest/`--check` witness exists for the
ext_build/pack_b2s line; the rebuild+repack identity above is
the substitute, not the standing witness.

## 13. Overall

**ACCEPTANCE: FAIL — legs 2 and 8 fail on one root population:
the v9 package ships pre-fix tail-class forms for 0x0825e02c,
0x0828be94, 0x0828d7dc and 0x0828f5a4 (0x0828be94 additionally
shipped with no build-time gate account and is blob-gate
convicted), while the other nine legs pass on the shipped
bytes, including the re-pinned mapped boot, which reaches
stock's endpoint class with neither the v7 nor the v8
convicted mechanism present.**

Named residuals for the coordinator (no fixes attempted):
the four records' clearing evidence in the population rests on
gate-form compiles of the fixed sources (PC Phase 1 landings);
the packaged in-span build forms do not carry those fixes —
the same build-form/gate-form split B2S closed for its 33
relocated records by blob re-gate, here convicted instead of
cleared for these four. 0x0828bc80 and 0x08294ecc, the other
two W7 no-account records, are cleared by this run's blob
gates (§3). Hardware behaviour is unproven as for every
generation on this line; nothing here is a flash
recommendation.

Token-savers: rtk 27 calls, ctx 0 calls
