# RESULTS-P1-W7 — Step 3: rebuild at the re-gated population, with the two binding pre-build audits

Branch `oz-v8`, worktree `~/workspace/airreps/oz-wt`. Artefacts in
`decomp/cwork/oz/p3b2s/` (drivers in `p1w7/`, accounts `w7-*.json`).

## HEADLINE

- Guard union verified in the code that ran (§0).
- Audits (§1): (a) 9 census-DIVERGENT members re-gated PASS on the
  production daemon; (b) 12 oversize-in-span violators with unguarded
  victims named — 9 relocated and gate-cleared, 3 failed their
  relocated gates and are OUT; (c) 1 lone tail-call record
  (0x081cf064) — relocated gate FAIL, OUT.
- Two further build-mechanics OUTs at Step 3 (§3): 0x0825f67c,
  0x08230c26.
- **Final population: 573 placed / 93 out = 666** (brief's 579/87
  restated: −4 audit OUTs, −2 build-mechanics OUTs; every delta
  named below).
- Build (§3): package `V310.1.865.10_custom_fota_v9.bin`,
  sha256 **75f74e46f5f8bbb9803a36dd657314396eb7eba01278180fa3aa312b8d100c23**,
  1,670,144 B; segment sha256
  **39017a4decd740a44dfa46b00dda9c3848569310cae249edf2314508c1340d14**,
  2,030,920 B; placed as built **573** (102 in-span + 471 relocated);
  confinement **PASS**.
- Post-build (§4): PH audit **Class-1 = 0**; closing byte-check
  **570/573 accounted**, 3 named no-account (standing B2S anomaly
  class); population.json updated 573/93/666.
- All W7 gate verdicts on the fixed production daemon, md5
  **e906c9c621c55534af184225483eb8ea** (pin verified before the
  run; control 0x0834615c fn_diff IDENTICAL 97 first,
  `bfndiff-w7-control.json`).

## 0. Step 0 — guard verification

`decomp/tools/build_segment.py` blob hash
**6105afbb41b2d012883a4cd5084e6fc22b0dad61** (git hash-object on
the file the build ran). PT's landed fix blob
3543eb2c91bf1002cf136efa7d25f591b19e325b is in this file's history
on this branch (`git log --find-object` → PR-P0-A commits
25f435ba5 / 33799fb2a / 9473a938e). Union present in the running
code, read directly:

- Displacement guard A (build_segment.py ~L1598–1645): victims =
  the census-span sweep over the non-Rust promoted set
  (`placed_addrs`) **plus every other Rust candidate** in
  `rentries` — attempted or not, the hit list is computed over
  all `rentries`.
- Contained-entry guard (~L1646–1662, `contained_entry_violations`
  L934): victim set = **any census entry** strictly inside an
  accepted Rust entry's audited span (`census_addrs` iterated
  with no form/Rust exclusion; header comment L848–858 states the
  union explicitly: "the two guards' victim sets now union to
  every census entry").

Verdict: guard union PRESENT. Build proceeded.

## 1. Step 1 — pre-build audits (drivers `w7_audit.py`, `w7_audit2.py`, `w7_audit3.py`, `w7_spans.py`, `w7_sizes.py`)

Population as constructed: 401 B2 placed − 9 step-2 in-span FAILs
+ 187 recovery PASS at latest verdicts (186 W5b + 0x0828f5bc W6)
= **579** (`w7-audit.json`).

### (a) Census cross-check — 9 flagged, all re-gated PASS, all stay in

Census accounts `p1w2b/census/acc-*.json` (287 legs): 9 population
members carried a standing census DIVERGENT (p3incb camp, run on
the retired broken daemon) with no W5/W6 PASS superseding. Per
the brief, each was re-gated clean on the production binary
before the build — OA relocated gate at its build cave
(`p1w7/regate_w7.py`, accounts `w7-<tag>.json`). All 9 PASS:

| record | cave | gate (comp/base, fail, blocks) | fn_diff (verdict, comp, joint) | verdict |
|---|---|---|---|---|
| 0x081dbf6c | 0x8378dc4 | 113/113, 0, 5/5 | IDENTICAL 243, 0 | PASS |
| 0x081f41bc | 0x83791a8 | 97/97, 0, 6/6 | IDENTICAL 239, 0 | PASS |
| 0x08267e78 | 0x83790e0 | 114/114, 0, 5/5 | IDENTICAL 244, 0 | PASS |
| 0x0829d42c | 0x8379128 | 45/45, 0, 7/7 | IDENTICAL 107, 0 | PASS |
| 0x082b08f8 | 0x8379698 | 28/28, 0, 1/1 | IDENTICAL 89, 0 | PASS |
| 0x082b99c8 | 0x8378fb4 | 36/36, 0, 4/4 | IDENTICAL 109, 0 | PASS |
| 0x082bb9d0 | 0x83796e0 | 37/37, 0, 6/6 | IDENTICAL 117, 0 | PASS |
| 0x08308ad0 | 0x83795c8 | 37/37, 0, 8/8 | IDENTICAL 104, 0 | PASS |
| 0x08357fac | 0x837953c | 22/22, 0, 7/7 | IDENTICAL 84, 0 | PASS |

The 6 standing census DIVERGENTs from W5A §3 (0x0828b2fc,
0x082abf16, 0x0833d9ee, 0x083555cc, 0x0835e978, 0x08364062) are
not population members (they are among the 9 step-2 in-span
FAILs / out set) — no member rides on an unsuperseded census
DIVERGENT after this re-gate.

### (b) Oversize-in-span class — 12 violators, 9 relocated-clear, 3 OUT

Method: audited spans measured with the build's own instrument
(`build_segment.rust_port_entries`, `w7_spans.py`): 77 of the 115
in-span records have audited size > census span — that alone is
not the defect (the link map + guards carry those). The defect
shape (0x081CEE8C → 0x081CEEA4, PU P2 Q1) is narrower: the
overshoot region [entry+census_span, entry+audited_span) holds a
function start that NO guard covers — not a census entry (the
contained-entry guard covers those; 4 such census-covered
overshoot victims were found and are guard-carried), with a
push/stmdb prologue in stock bytes and a direct-branch reference
from outside the audited region (`w7_audit3.py`, reference index
verbatim from build_segment). **12 violators** on that test:

| record | audited/census | unguarded victim | disposition |
|---|---|---|---|
| 0x081cee8c | 32/24 | 0x081ceea4 (stmdb; branch site 0x81cef24) | RELOCATED, gate PASS |
| 0x081cb26c | 196/82 | 0x081cb310 (push; sites 0x81cb508, 0x81cc2e2) | RELOCATED, gate PASS |
| 0x081e05d8 | 364/230 | 0x081e06d8 (stmdb; site 0x81e0c7e) | relocated gate FAIL → OUT |
| 0x082111b0 | 56/22 | 0x082111d0 (push; site 0x8212278) | RELOCATED, gate PASS |
| 0x08240a0c | 80/52 | 0x08240a44 (push; site 0x8240ace) | relocated gate FAIL → OUT |
| 0x0824b16c | 148/74 | 0x0824b1d0 (stmdb; site 0x8249ab4) | RELOCATED, gate PASS |
| 0x0827de70 | 206/130 | 0x0827def8 (push; site 0x827e098) | RELOCATED, gate PASS |
| 0x0828d8c8 | 188/110 | 0x0828d944 (stmdb; site 0x8216d04) | RELOCATED, gate PASS |
| 0x0828e4fc | 250/172 | 0x0828e5b8 (push; site 0x828e72a) | RELOCATED, gate PASS |
| 0x08295d64 | 210/124 | 0x08295df8 (stmdb; site 0x81facec) | RELOCATED, gate PASS |
| 0x082adf1c | 148/70 | 0x082adf80 (push; site 0x82ac342) | RELOCATED, gate PASS |
| 0x082eb4f2 | 52/42 | 0x082eb51c (push; site 0x82ec28a) | relocated gate FAIL → OUT |

Relocated gates (OA relocated gate on the production daemon,
fresh caves, accounts `w7-<tag>.json`) — the 9 PASS:

| record | cave | gate (comp/base, fail, blocks) | fn_diff (verdict, comp, joint) | verdict |
|---|---|---|---|---|
| 0x081cee8c | 0x83905f8 | 28/28, 0, 4/4 | IDENTICAL 81, 0 | PASS |
| 0x081cb26c | 0x83906b8 | 103/103, 0, 6/6 | IDENTICAL 233, 0 | PASS |
| 0x082111b0 | 0x83912b8 | 103/103, 0, 1/1 | IDENTICAL 233, 0 | PASS |
| 0x0824b16c | 0x8391eb8 | 113/113, 0, 5/5 | IDENTICAL 243, 0 | PASS |
| 0x0827de70 | 0x83924b8 | 79/79, 0, 7/7 | IDENTICAL 227, 0 | PASS |
| 0x0828d8c8 | 0x8392ab8 | 79/79, 0, 7/7 | IDENTICAL 209, 0 | PASS |
| 0x0828e4fc | 0x83930b8 | 80/80, 0, 10/10 | IDENTICAL 210, 0 | PASS |
| 0x08295d64 | 0x83936b8 | 102/102, 0, 10/10 | IDENTICAL 232, 0 | PASS |
| 0x082adf1c | 0x8393cb8 | 113/113, 0, 3/3 | IDENTICAL 243, 0 | PASS |

The 3 FAILs (full accounts in `w7-<tag>.json`):
- 0x081e05d8 @ 0x8390cb8: gate coverage-partial 86/105, failures
  0, blocks 5/20; fn_diff IDENTICAL 222, joint 0. No fitting
  form known → OUT.
- 0x08240a0c @ 0x83918b8: gate comparable 0, 34 failures;
  fn_diff IDENTICAL 97, joint_fail 97/97 → OUT. (Its ledger
  baseline text is unparseable; the account records the named
  case-set substitution in `p1w7/regate_w7_cf064.py` — the FAIL
  does not turn on it: comparable is 0 with 34 failures.)
- 0x082eb4f2 @ 0x83942b8: gate no-comparable; fn_diff IDENTICAL
  24, joint_fail 15 → OUT (same named baseline substitution).

### (c) Tail-call truncate class — exactly 1 hit: 0x081cf064, OUT

Stock-span decode over the whole 115-record in-span set
(`w7_audit.py`): exactly one record's stock span substance is a
lone branch — **0x081cf064**, census span 4, stock bytes
`fff77ebf` = one B.W. It was truncate-placed in-span in v8; in
these inputs it is not. Disposition: OA relocated gate at fresh
cave 0x8390658 on the production daemon **FAIL** — gate
comparable 0, 35 failures ("case all-zero: r0 differs"),
cand_blob_bytes 296; fn_diff IDENTICAL 97 but joint_fail 97/97.
A lone tail-call record does not survive the relocated geometry
→ **OUT**, entry reverts to stock. (Ledger baseline text
unparseable; same named substitution as 0x08240a0c — again the
FAIL is on the gate leg's own numbers, not the substitution.)

### Population restated after Step 1

579 − 4 OUT (0x081cf064, 0x081e05d8, 0x08240a0c, 0x082eb4f2)
= **575 placed / 91 out**.

## 2. Step 2 — build inputs (`w7_build_inputs.py`)

make_build_inputs.py logic adjusted for the 579 + Step 1
dispositions (script's own caveat honoured: both lists verified
against the audit outcomes before building):

- `rescue-b2s.json`: **486 entries** at this step (481
  rescue-final − refusals + 187 recovery at recovery-assignment
  caves + 9 W7 relocations; 0x0828f5bc IN at cave **0x838fc08**,
  asserted in the script — its cave is inside the B2S recovery
  range, highest recovery cave end 0x83905f8 unchanged).
  (486 → 485 after the Step 3 removal of 0x08230c26, §3.)
- `allowlist-b2s.json`: **150** (172 JV4 − 9 step-2 in-span
  FAILs − 9 W7 relocations − 4 W7 OUTs).
- EXT: highest placed cave end 0x8393d48 (0x082adf1c cave end)
  → minimum EXT 0x4CD48 on the RESULTS-OZ-P3B2S §5 convention;
  the build as run used **EXT = 0x52D48** (minimum + 0x20000,
  the §5 figure's own slack over its highest cave end).

## 3. Step 3 — build (v9)

Invocation (from `decomp/`, under batch-run, B2's reconstructed
form): `p3b2/ext_build.py 0x52D48 --model 865 --baseline custom
--rust-ports --rust-allowlist p3b2s/allowlist-b2s.json
--jv4-recipes p3b2/recipes-final-v8.json --oa-rescue
p3b2s/rescue-b2s.json`. Package name **v9** — v8 was B2's
package on this line; the tag is `.CUSTOM.v9`.

Build attempts, honestly: attempt 1 (EXT 0x4CD48, all 575 in
inputs) failed at link — `.oa_thunk_0825f67c` orphan overlap;
attempt 2 (EXT 0x52D48, 0x0825f67c removed) failed at link —
`.oa_thunk_08230c26` orphan overlap; attempt 3 (both removed)
**rc=0**. The two build-mechanics OUTs:

- **0x0825f67c** — its entry is an mp_hook site
  (`.mp_hook_0825f67c` at the entry in the link map); the OA
  thunk entry is dropped by the overlap sweep and its orphan
  section overlaps the tail residue at link. B2 never oa-placed
  it either (layout refusal at its rescue-final cave). OUT.
- **0x08230c26** — same orphan-thunk link failure; the PH audit
  (§4) identifies the coverer: its entry lies inside the
  MagicPairing module region (owner 0x0822f300, module-c-source,
  span 8064). OUT.

Final population: **573 placed / 93 out = 666**
(575 − 2 build-mechanics OUTs; out 91 + 2).

Build report (`report-w7.json`): rust_ports placed **102**,
oa_rescue placed **471**, total **573** — the placed set is
exactly the restated population (set-compared in this run: no
population member unplaced, no non-member placed). The 14
oa_rescue refusals are rescue-final rows outside the 666
population (10 with `.bss …FRAME` sections, 4 standing MS-F
placement refusals: 0x081e4fc8, 0x081d1138, 0x081d6a90,
0x08339684), refused by name, same class as B2.
**Confinement: PASS** — diff_bytes_total 135,490, all inside the
change set, diff ranges outside the change set: none.

Pack (`pack_w7.py`, pack_b2s.py with v9 tag): round-trip
unpack(pkg) == raw asserted in the pack leg.
Named deviation: oz-wt's `public/firmware/custom/…` path now
holds B2's v8 output (sha db039284…), so the v5 base package
(sha **2bf34988bfe18fe7eb3493b12a6f743690f71e137e62f1e88da06ed856df46ee**,
the exact base B2 packed from, per `p3b2/pack-leg.json`) was
read from the fork-rewrite public path; recorded in
`pack-leg-w7.json`.

- Package: `p3b2s/V310.1.865.10_custom_fota_v9.bin`,
  sha256 **75f74e46f5f8bbb9803a36dd657314396eb7eba01278180fa3aa312b8d100c23**,
  **1,670,144 B**.
- Segment: `p3b2s/segment-w7.bin`, sha256
  **39017a4decd740a44dfa46b00dda9c3848569310cae249edf2314508c1340d14**,
  **2,030,920 B**.

## 4. Step 4 — post-build checks

- **PH audit** (`run_ph_audit_w7.py`, PH `audit_entries` over
  the built segment, `ph-audit-w7.json`): **Class-1 = 0**.
  Affected rows: 13, all class
  `entry-bytes-differ-inside-foreign-region` (non-Class-1):
  4 sub-entries inside source-oa-thunk owners, 9 inside the
  MagicPairing module region owner 0x0822f300 (including
  0x08230c26, §3).
- **Closing byte-check** (`w7_closing_check.py`, closing_check.py
  adapted: recovery class B + W7-relocated class B via gate-form
  recompiles at cave; OUT-set assertion built in):
  **570/573 accounted**. The 11 dual-route in-span records the
  prepared script could not see were closed with
  bytecheck_inspan gate-form compiles (seg_equal vs the B2
  segment + B2→W7 byte identity over gate_len, recorded per
  record in `closing-check-w7.json`). **3 named no-account**:
  0x0828bc80, 0x0828be94, 0x08294ecc — build-report placed but
  no packaged Rust bytes at their entries (seg_equal False
  already in B2); the standing B2S anomaly class, carried named,
  not introduced by W7.
- **Population update** (`w7_update_population.py`):
  `p3b1/population.json` now reads **573 placed / 93 out /
  check 666**; by_route: in-span 93, in-segment-relocated 88,
  extended 392. Every placed record carries form_of_record;
  every W7 OUT carries its named blocker.

## 5. Handover to Step 4 (acceptance)

- Package: `decomp/cwork/oz/p3b2s/V310.1.865.10_custom_fota_v9.bin`
  sha256 75f74e46f5f8bbb9803a36dd657314396eb7eba01278180fa3aa312b8d100c23
- Segment: `decomp/cwork/oz/p3b2s/segment-w7.bin`
  sha256 39017a4decd740a44dfa46b00dda9c3848569310cae249edf2314508c1340d14
- Placed list: `p3b2s/placed-w7.json` (102 in-span + 471 relocated)
- Build report: `p3b2s/report-w7.json`; pack leg:
  `p3b2s/pack-leg-w7.json`; PH audit: `p3b2s/ph-audit-w7.json`;
  closing check: `p3b2s/closing-check-w7.json`
- Population: `p3b1/population.json` (573/93/666)
- Known named gaps for acceptance: the 3 no-account records
  (§4); the 6 W7 OUTs (§1/§3) revert to stock bytes.

Token-savers: rtk 20 calls, ctx 0 calls
