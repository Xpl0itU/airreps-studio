# RESULTS-P1-W10 — Step 4: FULL ACCEPTANCE re-run on the v10 candidate's shipped bytes

Branch `oz-v8`, worktree `~/workspace/airreps/oz-wt`. Drivers and
accounts in `decomp/cwork/oz/p3b2s/p1w10/` (W8's drivers adapted
by artefact substitution only: v9 → v10 package, segment-w7 →
segment-w9, placed-w7/report-w7 → placed-w9/report-w9).
Acceptance ran on the shipped bytes only; nothing was fixed,
rebuilt into the candidate, published or flashed. Daemon of
record for every gate/fn_diff leg: the production binary, md5
**e906c9c621c55534af184225483eb8ea** (pin verified by direct
md5sum this run and asserted in the audio runner; control
0x0834615c fn_diff IDENTICAL 97 passed before the audio batch,
`p1w10/w10-control-audio.json`).

## 0. Subject identity (verified before any test)

| artefact | sha256 | bytes |
|---|---|---|
| `V310.1.865.10_custom_fota_v10.bin` | 86b8de6875b72662fbb44c6f29af24c1954077b879c39e0acdaace4e229618a4 | 1,670,400 |
| packaged CM4 segment (fresh unpack) | 5e09b923bfbec8d0cea0ea75a5fc923b8921377434445db68aea4a467bfe028c | 2,030,920 |

Both match the Step-1 commit (64b415cf4) and RESULTS-P1-W9B.
The packaged segment is byte-identical to `segment-w9.bin`.
Placed list `placed-w9.json`: 573 (99 in-span + 474 relocated).

## 1. Leg table

| # | leg | verdict | evidence |
|---|---|---|---|
| 1 | PRESENCE | **PASS** | §2 |
| 2 | CONFINEMENT | **PASS** | §3 |
| 3 | BOOT (mapped, re-pinned) | **PASS** | §4 |
| 4 | INSTALL-OVER | **PASS** | §5 |
| 5 | MAGICPAIRING | **PASS** | §6 |
| 6 | NR SCENARIO (image level) | **PASS** | §7 |
| 7 | AUDIO fn_diff (span-correct packaged) | **PASS** | §8 |
| 8 | W8 LEG-2 PAIR (cited, not re-run) | **PASS** (W9 re-gate) | §9 |
| 9 | BINDIFF vs stock .10 | **PASS** | §10 |
| 10 | PH AUDIT | **PASS** | §11 |
| 11 | WITNESS | **PASS as labelled substitution** (standing route does not cover this packaging) | §12 |

## 2. Leg 1 — PRESENCE: PASS

Independent from the package side (`p1w10/w10_bytes.py`): the
v10 package was unpacked fresh (fota_pack, extended bounds EXT
339,272); the packaged CM4 segment is byte-identical to
`segment-w9.bin` (sha256 5e09b923… above). Per record, on the
packaged segment: all **99/99 in-span** records carry non-stock
bytes over their build change-set span at the entry; all
**474/474 relocated** records have a 4 B B.W thunk at the entry
decoding to their placed cave and a non-erased body of exactly
`cave_span` at the cave. **573/573 present**, 0 exceptions
(`p1w10/w10-bytes.json`).

## 3. Leg 2 — CONFINEMENT: PASS

Recomputed on the shipped segment vs stock .10 segment
(`w10_bytes.py`, same run as §2): common-length diff **21,596 B
in 1,535 ranges, 0 ranges / 0 bytes outside the declared
change set** (1,069 regions); extension tail 339,272 B with
114,049 non-0xFF bytes, **0 outside the change set**. Total
21,596 + 114,049 = **135,645 diff bytes, all inside** — the W9
build-time standing figure, independently re-derived from the
packaged bytes, not copied.

## 4. Leg 3 — BOOT (mapped boot region, re-pinned): PASS

Route: PU Phase 1's re-pin — `boot_trace()` from pu-wt's
`scripts/build_custom_firmware.py`, emulator CLI boot mode
mapping the source-built boot region by default; both traces
declare the mapped configuration verbatim. Stock re-run this
run; candidate = shipped v10 package (`p1w10/w10_boot.py`,
traces in `p1w10/w10-boot.json`). Budget 50,000,000 cycles
both. Environment note: pu-wt has no `node_modules` on this
box, so its vite-node runner fell back to `npx` and failed
with ERR_MODULE_NOT_FOUND on the first attempt; a
`node_modules` symlink to jv4-wt's tree was added in pu-wt
(environment repair only, no code changed) and the run of
record used pu-wt's own cli.ts under that runner.

| field | stock .10 (this run) | v10 candidate (this run) |
|---|---|---|
| bootRegion | mapped (source-built boot region at flash phys [0, 0x14000): decomp/build/bootregion/bootregion.bin) | mapped (same) |
| stop reason | budget | budget |
| cycles | 50,000,001 | 50,000,000 |
| instructions | 23,129,684 | 23,144,529 (+14,845) |
| fault events | 1 | 1 |
| fault cycle | 37,198,443 | **37,243,982** |
| fault exc | 6 | 6 |
| fault addr | 0xFFFFFFF1 (4294967281) | 0xFFFFFFF1 (4294967281) |
| fault info | Unaligned 32-bit write at 0xfffffff1 (UNALIGN_TRP set) | Unaligned 32-bit write at 0xfffffff1 (UNALIGN_TRP set) |
| fault pc | 0x08267E62 (136740450) | 0x08267E62 (136740450) |
| end ipsr | 6 | 6 |
| end pc | 0x4000a6a | 0x4000a70 (not an endpoint identity, per the re-pin) |
| end sp | 0x14240e90 | 0x14240e90 |

Stock reproduces the pinned endpoint field-for-field (cycle
37,198,443, fault {exc 6, addr 0xFFFFFFF1, pc 0x08267E62}, the
NVDM-scan assert). The candidate reaches the **same endpoint
class**: same budget stop, same single fault event identity in
(exc, addr, info, pc), same end exception context (ipsr 6).
**v10 fault tuple: {cycle 37,243,982, exc 6, addr 0xFFFFFFF1,
pc 0x08267E62}** — the fault cycle shifts +45,539 vs stock
with the placed code on the boot path; cycle is not part of
the re-pinned identity tuple. No earlier fault of any kind in
the candidate trace: neither the v7 RAM2/0x142C0000 BusFault
class (~27.8M) nor the v8 transfer-to-0x240 UsageFault class
(~6.93M) is present.

## 5. Leg 4 — INSTALL-OVER: PASS

JV4 acceptance route (NX-S2 method): `flashTwsFota` +
`RaceClient` + `VirtualTbDevice`, FC06 read-back after commit
(test adapted from JV4's `package/install-over.test.ts` to the
v10 package + tag, kept at
`jv4-wt/decomp/cwork/jv4/package/install-over-w10.test.ts`;
log `p1w10/install-over-w10.log`): stock .10 → v10 **PASS**
(31.8 s) and v5 → v10 **PASS** (30.8 s); both read back
firmwareVersion `V310.1.865.10.CUSTOM.v10` after commit,
stages included ready-to-commit and complete. 2/2.

## 6. Leg 5 — MAGICPAIRING: PASS

Module slot (0x0822F300, 8,064 B) extracted from the packaged
v10 segment: sha256
1b8615f43b43d0f2571cb59cadd1abf045ca6e8951f33a2ad9e32104f10d93a6,
**byte-identical to the build module** (`module.bin`, same
sha). The 93-step feature harness on the extracted bytes
(builder's exact flags: `--model 865 --expect-deletekeys
fixed --expect-f5 fixed --anydevice --case-sounds
--swipe-volume-memory`, module ELF from the build tree):
**93/93 PASS, 0 FAIL**, "RESULT: all checks passed"
(`p1w10/mp-harness-w10.log`).

## 7. Leg 6 — NR SCENARIO at image level: PASS

OV's route (`ov_run.py` nr leg; JV4's scenario corpus, 192
refresh + 212 handler cases per unit, run against the packaged
v10 segment slices; controls = stock-vs-stock), bound to the
production daemon (AE2RUN_BIN = the pinned production binary)
(`p1w10/nr-w10.json`, copied from the run's `nr.json`; log
`p1w10/nr-w10.log`). Harness-input note: ov-wt's
`runs/stock/segment.bin` was absent this run; it was restored
by unpacking the stock .10 package (sha256 cc95be57…, equal
to the stock segment sha derived independently in §2/§3), and
`runs/v10/segment.bin` was written from the shipped segment.

| unit | controls | in-class diverged | out-of-class identical |
|---|---|---|---|
| refresh 0x081FA540 (192) | 192/192 comparable, 0 fail | **5/5** | **187/187** |
| handler 0x081FAB14 (212) | 212/212 comparable, 0 fail | **20/20** | **192/192** |

The fix fires in-class only; out-of-class identical to stock;
controls clean. Numbers identical to the v9 run.

## 8. Leg 7 — AUDIO fn_diff, span-correct packaged: PASS

Run as specified (`p1w10/w10_audio.py`, W8's driver): the
135-record NC audio census against packaged v10; candidate =
the exact packaged bytes sliced at the record's **correct**
span — in-span records at their build change-set span,
relocated records at their cave body/cave_span — never census
size; instrument blob_fn_diff on the production daemon,
control IDENTICAL 97 first. Per-record accounts
`p1w10/audio-*.json`, summary `p1w10/w10-audio-summary.json`.

Totals: **55 identical-bytes, 78 fn_diff IDENTICAL (joint_fail
0), 2 attributed-contained, 0 DIVERGENT.**

- attributed-contained: 0x0822f0e0 (MP module region record;
  6,066 diff bytes, 0 outside the change set) and 0x0828b2fc
  (not placed in v10; its over-large 5,912 B census span
  contains other records' declared changes; 94 diff bytes,
  0 outside — v9 read 140 on the same record; the v10 figure
  is this run's re-derivation).
- **The four records convicted in v9, adjudicated record by
  record at their v10 packaged geometry** — all four now read
  fn_diff IDENTICAL with joint_fail(a+b) = 0 (v9 tallies in
  brackets):

| record | route/span (v10) | comparable | joint_fail a+b | v9 tally |
|---|---|---|---|---|
| 0x0825e02c | relocated @0x8393d48, 54 B | 233 | **0** | 233/233 |
| 0x0828be94 | relocated @0x8393e48, 70 B | 232 | **0** | 230/232 |
| 0x0828d7dc | in-span, 54 B | 232 | **0** | 230/232 |
| 0x0828f5a4 | relocated @0x8393f48, 26 B | 90 | **0** | 90/90 |

  The fixed sources' packaged forms clear the leg that
  convicted their pre-fix forms. The fifth PC defect record,
  0x0828f5bc, remains clean (relocated @0x838fc08, IDENTICAL,
  comparable 237, joint_fail 0). No other audio record
  diverges.

## 9. Leg 8 — W8 LEG-2 PAIR: PASS (cited from W9, not re-run)

Per the brief, cited without re-run: RESULTS-P1-W9 §6,
`p1w9/w9-byteacct.json` `leg2_regate` — blob re-gate on the
v10 segment (production daemon), both PASS:

| record | gate (comparable, failures, blocks) | fn_diff (verdict, comparable, joint_fail a+b) |
|---|---|---|
| 0x0828bc80 | 103, 0, 3/3 | IDENTICAL, 233, 0 |
| 0x08294ecc | 104, 0, 4/4 | IDENTICAL, 234, 0 |

## 10. Leg 9 — BINDIFF vs stock .10: PASS (0 unattributed)

Fresh unpack of both packages (`p1w10/w10_bindiff.py`,
`p1w10/bindiff-w10.json`): header 149 B / 7 ranges — header
SHA-256 (32 B @0x0), payload length (2 B @0x10b), version TLV
(10 B @0x121 — one byte longer than v9's, the 24 B v10 tag),
and the TLV 0x0012 mover-table / segment-SHA spans (@0x146,
0x14e, 0x15a, 0x18e) rewritten for the extended CM4 — named
build structures. DSP0: **0 diff bytes** (sha identical both
sides). CM4 common length: 21,596 B / 1,535 ranges, **0
outside the change set**, by covering class: source-rust
10,750; module-c-source 7,899; source-oa-thunk 1,884;
source-nr-divergent 702; seam-range inside merged change set
280; source-native 32; source-hook 31; source-data 11;
source-pointer 7. Extension region: 114,049 non-0xFF bytes,
**0 outside the change set**. NVDM: 320 records per side,
payload-changed records exactly {3901, F202, F203, FC06},
FC06 = `V310.1.865.10.CUSTOM.v10`. ROFS: 34 files, 193,821 B
/ 2,074 ranges inside file spans, 27 files differ from stock
(the adopted set class of this line: 26 adopted + 1 own).
**Unattributed bytes: 0.**

## 11. Leg 10 — PH AUDIT: PASS

`ph-audit-w9.json` records `segment_sha256`
5e09b923bfbec8d0cea0ea75a5fc923b8921377434445db68aea4a467bfe028c
== the shipped segment sha (§0), so the build-time audit ran
on the shipped bytes. It was additionally **re-run this run**
(`p1w10/run_ph_audit_w10.py`, the W9 runner verbatim with the
output path moved): output byte-identical to the committed
`ph-audit-w9.json`; affected rows 13, all class
`entry-bytes-differ-inside-foreign-region` (inside the
MagicPairing module region owner 0x0822f300 and source-oa-thunk
owners); **Class-1 = 0** by the standing raw row formula.

## 12. Leg 11 — WITNESS: PASS as labelled substitution

The standing route does **not** cover this packaging, stated
exactly as in W8: JV4's witness is
`scripts/build_custom_firmware.py --check` against the
committed packages + manifest. That builder's manifest on
this branch is an earlier .CUSTOM generation; the v10 package
was produced by the `ext_build.py` / `pack_w9.py` (pack_b2s)
route, is in no manifest, and `--check` neither rebuilds nor
compares it. Running `--check` would witness another
generation, not v10, so it was not run as a substitute.

Substitution (the strongest available reproducibility
evidence, labelled as such): a deterministic rebuild from the
committed inputs, this run —
- segment rebuild with W9's exact invocation
  (`p3b2/ext_build.py 0x52D48 --model 865 --baseline custom
  --rust-ports --rust-allowlist p3b2s/allowlist-b2s.json
  --jv4-recipes p3b2/recipes-final-v8.json --oa-rescue
  p3b2s/rescue-b2s.json`, rc=0, log `p1w10/rebuild-w10.log`):
  rebuilt `segment.bin` sha256
  **5e09b923bfbec8d0cea0ea75a5fc923b8921377434445db68aea4a467bfe028c**
  — identical to the shipped segment; rebuilt `report.json`
  sha256 eef29b4c0715d224c8ce573ad55993b1ba9c5190425fec2dd26aab534b51c7f8,
  also identical to the committed `report-w9.json`.
- repack (`p1w10/w10_repack.py` = `p1w9/pack_w9.py` with only
  its output paths moved into p1w10/, rc=0, log
  `p1w10/repack-w10.log`; rebuilt package written beside the
  evidence, sha-compared, then deleted as a byte-duplicate):
  package sha256
  **86b8de6875b72662fbb44c6f29af24c1954077b879c39e0acdaace4e229618a4**
  — identical to the shipped package, round-trip asserted in
  the pack driver itself.

Gap named: no manifest/`--check` witness exists for the
ext_build/pack_b2s line; the rebuild+repack identity above is
the substitute, not the standing witness.

## 13. Overall

**ACCEPTANCE: PASS — all 11 legs pass on the shipped v10
bytes** (leg 11 as the labelled deterministic-rebuild
substitution, the standing `--check` route not covering this
packaging, exactly as in W8). The v9 acceptance failures are
closed on the packaged bytes: the four pre-fix tail-class
records (0x0825e02c, 0x0828be94, 0x0828d7dc, 0x0828f5a4)
adjudicate fn_diff IDENTICAL with joint_fail 0 at their v10
geometry (§8), and 0x0828be94 additionally carries its W9
relocated gate PASS (§4b of RESULTS-P1-W9) and byte-account
(§6 of RESULTS-P1-W9). The re-pinned mapped boot reaches
stock's endpoint class with neither the v7 nor the v8
convicted mechanism present. Hardware behaviour is unproven
as for every generation on this line; nothing here is a flash
recommendation.

Token-savers: rtk 9 calls, ctx 0 calls
