# RESULTS-JV4 — Task JV4: .CUSTOM v7 generation (artefacts A + B), witness, close-out

Branch `jv4`, worktree `~/workspace/airreps/jv4-wt`, base
origin/main `2e444ad9a`. Emulator only; nothing flashed to
hardware; nothing published to main; `decomp/ledger.json`
untouched; v5 bytes frozen; JV3 untouched.

Phase records of authority (all under `decomp/cwork/jv4/`):
RESULTS-RECIPES-JV4.md (Phase 3a), RESULTS-SEGMENT-JV4.md
(3b), RESULTS-RELOCATION-JV4.md (3c) +
RESULTS-RELOCATION-JV4-ADDENDUM.md (3d),
RESULTS-PACKAGE-JV4.md (4), RESULTS-EXTENDED-JV4.md (5),
nr/RESULTS-NR-JV4.md (Phase 2), populations.json (Phase 0),
STATE.md (coordinator record).

## 1. Placed population, with authority trail

### Artefact A — 170 placed

| class | count | validation that cleared it |
|---|---|---|
| In-span at adopted recipes | 106 | NX / NX-2 / OE-CHECK clearance of the in-span set (below); per-record recipe re-gated in Phase 3a (full gate + LZ fn_diff IDENTICAL); joint build Phase 3b/3c |
| In-span standing-pinned from the relocation leg | 10 | Phase 3c: these 10 cleared the relocated gate and the Phase 3b standing control in-span; pinned standing in recipes-final.json (§3 of RESULTS-RELOCATION-JV4.md) |
| Relocated, rescue-44 | 44 | NXOA's 39 + OI's 5 fixed records (0x0821283c, 0x08298d18, 0x082d49f8, 0x082b3e56, 0x0825644c), joint segment validated by NXOI (segment sha 0360c19f…) |
| Relocated, from the guard-refused pool | 9 | Phase 3c relocated gate (comparable == Phase 3a in-span, 0 failures, LZ IDENTICAL) + Phase 3c joint build |
| Relocated, 0x0828be94 | 1 | Phase 3c relocated gate + Phase 3d twin-strip fix (RESULTS-RELOCATION-JV4-ADDENDUM.md) |
| **Total A** | **170** | = 116 in-span + 54 relocated |

### Artefact B — 171 placed

B = A + Tier-2 record **0x082a13e4** relocated at cave
0x08367000 in the extended segment (validation: OA's Tier-2
probe + Phase 5 acceptance on B's own bytes). Placed total
**171** = 116 in-span + 55 relocated.

### Authority trail for the in-span set

JV3 placed 189. NX classified them: 85 VALIDATED + 28
VALIDATED-WITH-RESIDUE + 76 FAILED. Of the 76 FAILED, 59
return with FIXED sources via the NX-2 / OE-CHECK placeable
set (the 60 placeable = those 59 + 0x082d4e24, whose OE fix
OE-CHECK validated); the other 17 (OC's 16 PULLED + blocker
0x082d4b00) stay out. In-span charter S_in = 85 + 28 + 59 =
**172** (populations.json).

**Named non-placement:** 0x0822f010, the 60th placeable
record, was never in JV3's in-span set and is in no
relocation list: NOT placed in JV4. Port-level clearance
only; no validated placement route.

### Machine-readable placed lists

- `decomp/cwork/jv4/placed-a.json` — 170 records (116
  in-span + 54 relocated, each with route, cave where
  relocated, rs/c recipes), sha256
  c9d882779a9abf1a1d084abb4fd9f10a9f8f65c4cc3e7b05fb6d8c6ee4e6886d.
- `decomp/cwork/jv4/placed-b.json` — 171 records (116
  in-span + 55 relocated), sha256
  3f1dc98298de0e429e61e8939068acc1ea2c68e6aae24f79ab53ab7d70770b0c.

Both lists were generated from the shipped builds' own
reports (reloc3d/report-joint.json for A,
extended/report-ext.json for B) in this closing run and
cross-checked against the Phase 4 builder audit (114 spans
+ 2 contained alternates = 116 in-span; oaRescue 54 / 0
refused).

### Reconciliation (whole arithmetic, one table)

| line | count |
|---|---|
| Rust port pool (wider context) | 666 |
| JV3 placed | 189 |
| NX classes on the 189: validated / residue / failed | 85 / 28 / 76 |
| Placeable after NX-2 + OE fix (of the 76 failed) | 60 (59 into S_in + 0x0822f010, not placed) |
| Chartered in-span S_in | 172 |
| Chartered relocated (rescue-44) | 44 |
| **Chartered total** | **216** |
| A placed: in-span | 116 (of S_in; 10 further S_in records place relocated) |
| A placed: relocated | 54 (44 rescue + 9 guard-pool + 0x0828be94) |
| **A placed total** | **170** |
| Validated but unplaced | **46** = 42 no-cave-fit + 4 cave-too-small |
| Check: 170 + 46 | 216 ✓ |
| B placed total (A + Tier-2 0x082a13e4) | 171 |

The 46 unplaced are every one named in
RESULTS-RELOCATION-JV4.md §2: 42 REFUSED-NO-CAVE (recipe and
standing layouts fit no free in-segment fragment; pool after
rescue-44 exclusion was 6,815 B in 181 fragments, largest
118 B) and 4 REFUSED-GATE cave-too-small (relocated-gate
blob overflow with no larger fragment: 0x081fc234,
0x08256e44, 0x082864c4, 0x082afe70).

## 2. Acceptance legs, per artefact (all on shipped bytes)

### Artefact A (RESULTS-PACKAGE-JV4.md)

- **Presence: PASS.** Packaged CM4 segment sha256 =
  815cd3b5b921d645c70d3e0e6cd1e65bd0a302f478e3cc993e786cbb4c9ac348,
  byte-identical to the Phase 3d joint segment.
- **Confinement: PASS.** 22,300 CM4 diff bytes vs stock in
  1,014 ranges, 0 ranges / 0 bytes outside the declared
  change set (241 regions); round-trip exact; header SHA-256
  valid.
- **Boot: PASS, two runs.** Builder audit + independent
  emulator trace, both 24,002,696 instructions / 50,000,000
  cycles / PC 0x4000920 (stock: 24,002,595 / 50,000,001;
  pinned delta +101 insns / −1 cycle, attributed in Phase
  3b–3d: ring-buffer trio +91, new-19 +10, 0x0828be94 0);
  sole fault is stock's own BusFault at cycle 6,938,003.
- **Emulator smoke flash: PASS** (builder boot audit ran on
  the packaged image).
- **Bindiff vs stock .10 (NS method): 0 unattributed
  bytes.** Header 138 B / 4 ranges; DSP0 0 B; CM4 22,300 B
  by class (source-rust 13,098; module-c-source 7,899;
  source-nr-divergent 702; seam 309; source-oa-thunk 211;
  source-native 32; source-hook 31; source-data 11;
  source-pointer 7); NVDM 1,283 B, payload-changed records
  exactly {3901, F202, F203, FC06}, FC06 =
  "V310.1.865.10.CUSTOM.v7"; ROFS sha256
  f4cca883c08e1e9a98e8a4f4a2039652d93a1a2c03e9d36257988a601cf596e7,
  34 files = 26 ULTRA / 7 stock / 1 ours.
- **Install-over: PASS both** — stock .10 → A (23.9 s) and
  v5 → A (23.8 s), FC06 read-back = v7 after commit.
- **MagicPairing harness: PASS 93/93** (builder audit).

### Artefact B (RESULTS-EXTENDED-JV4.md)

- **Presence: PASS.** Packaged CM4 segment sha256 =
  28310fdbab68af1e03dbe43c9a882a3fee10e2a519be9f05f3a6c92d803166a1,
  1,691,780 B = 0x19D000 + 132; oa-rescue 55 placed / 0
  refused.
- **Confinement: PASS.** 0 bytes outside the declared
  change set (22,304 B over the common length + the 132 B
  Tier-2 tail); B vs A CM4 = the 4 B B.W thunk at the
  Tier-2 entry + the extension region, nothing else; pack
  round-trip exact under the extended bounds.
- **Boot: PASS, identical in full to A** — 24,002,696
  instructions / 50,000,000 cycles / PC 0x4000920, fault
  cycle 6,938,003 (delta 0; the Tier-2 record is not a
  boot-path record). This packaged-image boot is also B's
  emulator smoke-flash leg.
- **Bindiff vs stock .10 (NS method, extended bounds): 0
  unattributed bytes.** Header 141 B / 7 ranges (A's 138 B
  plus 3 B in 3 ranges classified explicitly as the TLV
  0x0012 mover-table rewrite); DSP0 0 B; CM4 classes as A
  except source-oa-thunk 215 B (A's 211 + Tier-2 thunk 4 B)
  plus the 132 B extension region classified as the Tier-2
  block; NVDM and ROFS segments byte-identical to A's.
- **Install-over: PASS both** — stock .10 → B (23.96 s)
  and v5 → B (23.83 s), FC06 read-back = v7.
- **MagicPairing harness: PASS 93/93**, run standalone
  against B's own build module.

No acceptance leg was skipped or substituted on either
artefact.

## 3. Recipe reporting

Adopted recipes are NY snapshot-6's per-record best gated
recipes, re-gated for the whole population in Phase 3a
(RESULTS-RECIPES-JV4.md); a record ships its recipe build
only where the full gate + fn_diff IDENTICAL passed there,
else standing, fallback named.

### Artefact A — counts per recipe (placed 170, from
recipes-final.json as shipped)

| route | rs json | rs o3 | rs standing | c o2 | c o3 | c standing |
|---|---|---|---|---|---|---|
| in-span (116) | 97 | 7 | 12 | 95 | 4 | 17 |
| relocated (54) | 48 | 1 | 5 | 40 | 5 | 9 |
| **A total (170)** | **145** | **8** | **17** | **135** | **9** | **26** |

The 12 in-span rs-standing = the 10 relocation-leg pins of
§1 + two Phase 3a fallbacks (0x082eb4f2, gate vacuous at
0 comparable on all legs, ships standing on fn_diff
IDENTICAL + NX-2's directed-leg residue; 0x0835b94c,
candidate gate failure). The 5 relocated rs-standing = the
four Phase 3b cave pins (0x0821a27a, 0x082431ae, 0x081fcb3c,
0x08244bec — recipe `o3` layouts outgrew their NXOI caves,
standing layouts are the NXOI-validated ones) + 0x081cf064
(relocated at standing, Phase 3c pin). Full rs-standing
name list (17): 0x081cb184, 0x08206cd0, 0x082097c8,
0x08217578, 0x0823abf4, 0x0828b2fc, 0x0828ca60, 0x08294d14,
0x082abf16, 0x082b2c50, 0x082eb4f2, 0x0835b94c, 0x0821a27a,
0x082431ae, 0x081fcb3c, 0x08244bec, 0x081cf064.
C-standing name list (26): 0x081e31bc, 0x081f2e9c,
0x081f8a20, 0x08218c38, 0x08240a0c, 0x08245604, 0x082511b4,
0x082551bc, 0x0826378c, 0x082821ec, 0x0828662c, 0x082b8f64,
0x082d4914, 0x082d4994, 0x082eb4f2, 0x0835b94c, 0x0836248c,
0x08298d18, 0x0821283c, 0x082d49f8, 0x082b3e56, 0x0825644c,
0x0825b18a, 0x082ac034, 0x082b09b8, 0x082cab84 (per-record
failing numbers at candidate recipes in
RESULTS-RECIPES-JV4.md §3). Shipped C forms are byte-PASS
promotions whose recipe is fixed by the byte-identity gate,
so the C policy's shipped-byte effect is nil by
construction; the counts below are the Phase 3a counting
leg applied to the placed set.

**Placed-170 aggregates (169 measured; 0x082eb4f2
unmeasured, ships standing, excluded), executed
instructions, seconds = insns / 208 MHz at CPI 1.0:**

- Rust: 3,902,701 → 2,887,769 insns, **−26.0%**
  (0.01876 s → 0.01388 s).
- C twins: 12,506,549 → 7,616,912 insns, **−39.1%**
  (0.06013 s → 0.03662 s).

Direction: adopted executes fewer instructions than
standing in both languages (faster on this basis). Strip
was measured a no-op by NY; no machinery built for it.

### Artefact B — delta vs A

One record differs: Tier-2 **0x082a13e4 pinned to standing**
(rs), c stays o2. Reason: its snapshot6 rs `o3` layout
needs **140 B > cave 132 B** at 0x08367000, and the Tier-2
charter fixes the extension at 132 B (mover 0x19D000 →
0x19D084); standing is the layout OA's Tier-2 probe
validated at this exact cave (132 B; relocated gate
exact-hold 30/0, blocks 8/8 + fn_diff 91 comparable
IDENTICAL). B rs counts: json 145, o3 8, standing 18;
c counts: o2 136, o3 9, standing 26. The pin lives in
extended/recipes-ext.json (`rs_ext_fallback` field); the
tools/ copy of recipes-final.json is untouched.

## 4. Deliberate divergences — the complete list

**One item: the NR role-adoption fix** (Phase 2,
nr/RESULTS-NR-JV4.md), realised in byte form in
`decomp/src/app/cluster_081f8000.S` within the two units'
spans (sizes unchanged: 136 B / 756 B): refresh
0x081FA540 and handler 0x081FAB14 skip the role-adoption
finalising writes when the adopted value is 0x40 and no
AWS link exists (byte at 0x14241944 != 0x40).

Phase 2 scenario differential against the built segment
(NR's directed corpus, control legs clean 192/192 and
212/212): refresh **192 cases** — in-class 5/5 diverge,
out-of-class 187/187 identical; handler **212 cases** —
in-class 20/20 diverge, out-of-class 192/192 identical.
The divergences are exactly the finalising writes:
refresh on r0 (0xF8300002 vs stock 0), [ctx+7] and
[ctx+0x2C]; handler on [ctx+7] alone.

**One named residual:** in the refresh unit's re-encoding,
one never-read stack-slot store (`str r3, [sp, #4]`, the
old [ctx+6] copy) was dropped to make room; the slot is
part of the unit's own pushed frame, never read by the
unit, discarded at return. Named risk: if the log callee
reads caller stack slots as variadic arguments, one printed
log value would change; no functional state is affected,
and the differential shows zero out-of-class divergence
through that position.

**Nothing else diverges deliberately.** This list was
checked against the bindiff classification of §2: on both
artefacts the only deliberate-divergence class is
source-nr-divergent, **702 B**; every other differing byte
is attributed to a placed port, the MagicPairing module,
or the package-format classes enumerated there, with 0
unattributed bytes on both artefacts.

## 5. The packages

| | A | B |
|---|---|---|
| tag | V310.1.865.10.CUSTOM.v7 | V310.1.865.10.CUSTOM.v7, extended variant |
| file | `public/firmware/custom/V310.1.865.10_custom_fota.bin` | `decomp/cwork/jv4/extended/V310.1.865.10_custom_fota_v7-extended.bin` |
| sha256 | ceb2786692f056dfa6b84ff805bac95475301c494d770c692ce9770e2652c471 | 7cc5594498354df92c0d055a4e81f7c6ae018384cf5f850e81998b36529f8429 |
| size | 1,621,504 B | 1,621,504 B |
| CM4 segment sha256 | 815cd3b5b921d645c70d3e0e6cd1e65bd0a302f478e3cc993e786cbb4c9ac348 | 28310fdbab68af1e03dbe43c9a882a3fee10e2a519be9f05f3a6c92d803166a1 |
| manifest | **published on the branch** (S865 entry = v7; S705 v3 / S605 v2 entries + packages byte-untouched; both manifest copies identical) | **branch artefact only, NOT in manifest** (both copies byte-identical to Phase 4's) |

Both package sha256s and both segment sha256s were
recomputed from the files on disk in this closing run and
match the Phase 4 / Phase 5 records exactly. A's
GENERATION_TREES["865"] is pinned to the candidate-landing
commit 0c7de9819 (pin commit cc8052141).

## 6. Witness (Phase 6)

Run identity: `python3 scripts/build_custom_firmware.py
--check` (all models), FOTA keys sourced from the
workspace fota-keys.env (values never printed), run in
`~/workspace/airreps/jv4-wt` on branch `jv4` at tip
aa0ea4849bf7c8c57fdcca0904e429bc96941793, started
2026-12-31T18:38:22Z. First run, exit 0 — no timeout-class
failure occurred, so no solo re-run was needed. JV3 never
obtained its branch's full line; this branch lands it:

> check OK: rebuild matches the committed packages + manifest

Full log committed at `decomp/cwork/jv4/witness/witness.log`
(Phase 6 commit 8367333db).

## 7. Publish readiness — standing residuals, restated

This generation is a branch candidate. It is **not**
hardware-proven, and no flash decision is made or implied
by this document; that decision stays the maintainer's
separate, per-step call.

- **Never hardware-tested.** Every leg above ran in the
  emulator or on shipped bytes; no artefact of this
  generation has run on real buds.
- **Rollback in hand is stock .10** — no native popup, and
  **no path back to .8** (no .8 package exists).
- **Post-commit boot-failure fallback is UNKNOWN.**
- **Artefact B additionally:** the on-device FOTA mover's
  behaviour with a CM4 mover length above the old 0x19D000
  (B's is 0x19D084) is proven by no artefact; emulator
  viability is not device validity.

Population honesty: the candidate places **170 of the 216
chartered validated records**. The 46 unplaced are named
with mechanism in RESULTS-RELOCATION-JV4.md §2 —
in-segment cave exhaustion under the generalised
contained-entry guard (42 fit no free cave fragment at
either recipe; 4 cleared records' blobs exceed every
remaining fragment). Their route is the extended-segment
block build — the mechanism artefact B proves for one
record (Tier-2 0x082a13e4) — not any in-segment route
measured in this generation.
