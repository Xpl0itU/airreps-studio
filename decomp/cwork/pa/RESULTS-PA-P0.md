# RESULTS-PA-P0 — Phase 0: corpus integrity + C1–C9 disposition audit

Date: 2026-12-31. Integrated by coordinator PA from the Phase 0 worker shard. Local analysis only; no
ledger change, no package, no flash, nothing committed to `pa-apple`.
Full per-file inventory (195 files, path / size / SHA-256):
`~/workspace/airreps/pa-scratch/p0/inventory.tsv` (sibling artefact).

## 1. Corpus inventory — `~/workspace/airreps/apple-firmware/`

195 files, 120,674,825 bytes total.

| Directory | Files | Bytes |
|---|---|---|
| `AirPodsPro3_9.1.47_9B47_A3064.zip` | 1 | 12,531,705 |
| `AirPodsPro2_9.1.47_9B47_A2968.zip` | 1 | 11,454,957 |
| `AirPodsGen3_6.5_6F21_A2564.zip` | 1 | 2,733,322 |
| `carved_Pro3_9B47/` | 19 | 17,869,642 |
| `carved_Pro2_9B47/` | 20 | 16,561,309 |
| `extracted_AirPodsPro3_9.1.47_9B47_A3064/` | 8 | 17,916,417 |
| `extracted_AirPodsPro2_9.1.47_9B47_A2968/` | 8 | 16,607,187 |
| `extracted_AirPodsGen3_6.5_6F21_A2564/` | 10 | 4,406,600 |
| `ftab_Pro3_9B47/` | 36 | 8,406,907 |
| `ftab_Pro2_9B47/` | 45 | 7,805,819 |
| `ftab_Gen3_6F21/` | 43 | 4,374,853 |
| `tools/` | 3 | 6,107 |

Verdicts vs `apple-vs-tb-comparison.md` §1–2:

- **OTA zips: all 3 SHA-256 MATCH the recorded values exactly, sizes match.**
  - Pro3: `cbfe1a82638fbc9a52f0f054b730bbc158fcf10745a68cb0dc705622ed1e9b2a`
  - Pro2: `687d1187aa785ba0ddcd68a24c36e9f58a2ec1d1e5c6088e7629a45aa836f870`
  - Gen3: `985d149af4fad218b83e35da1873e3a5908c103be5c356931a409e2a6faee1e9`
- **FTAB payloads: recorded prefixes MATCH; full recomputed values:**
  - Pro3 `carved_Pro3_9B47/13_FTAB.bin` (8,413,184 B):
    `28297df57fbca969bf9383c3362edc884b0e547ac58cf8723f9a4ac346631aa5`
    (recorded prefix `28297df5…` ✓)
  - Pro2 `carved_Pro2_9B47/12_FTAB.bin` (7,811,072 B):
    `cda2c5bd2726969d421c9b774e3b104fd03725eeca554a34717dfd51ea5b2f69`
    (recorded prefix `cda2c5bd…` ✓)
  - Gen3 FTAB (no hash recorded in §2; recomputed, for the record):
    `extracted_…Gen3…/Firmware.acsw/ftab.bin` (4,378,624 B):
    `28623a6e1112caf0b2a3bd28946c06bf9920377aa731a3585378763f90322859`
- **Bud segments: every key segment size in §2's table matches on disk
  exactly** — Pro3/Pro2 `rkos` 134,176; `rkof` 2,546,848 / 2,088,320;
  `aopf` 753,440 / 596,800; `rtpf` 238,176 / 201,312; `acib` 1,066,208;
  `phyb` 74,240; `sbd1` 1,582,080 / 1,462,016; `apmu` 5,372; `btpw` 2,823;
  `ls**` 13 files each. CTAB sizes match §2 (Pro3 6,530,464 B; Pro2
  5,898,355 B). Carved payload counts match §2 (Pro3 19, Pro2 20).
  Per-segment SHA-256 for all segments are in `inventory.tsv`.
- **Missing/extra/changed, plainly:**
  - No file recorded in §1–2 is missing; no recorded hash or size differs.
  - Segment-count arithmetic: §2 says 37 / 46 / 43 FTAB entries; on-disk
    files are 36 / 45 / 43. Explained, not a loss: `sbd2` is empty in both
    Pro models (§2 itself records it empty) and an empty segment carves to
    no file. Gen3's `sbd2` is populated (53,312 B) and present.
  - One extra file not named in the report: `tools/__pycache__/uarp_parse.cpython-312.pyc`
    (3,337 B) — a Python bytecode cache beside the two named parsers
    (`tools/uarp_parse.py`, `tools/ftab_parse.py`, both present). Benign.

## 2. Candidate dispositions C1–C9

### C1 — Defer/sequence post-connect topology change — **SUPERSEDED**
The programme did **not** land Apple's design rule as written (no
post-connect stability window delaying RHO/MCSync, no teardown reason
log). It landed a **different fix for the same bug**, at the convicted
decision point:
- `nr-fix:decomp/cwork/RESULTS-NR.md`: NR convicted unconditional
  role-state adoption from a local mirror with no partner present. Fix =
  one added test in each of two units (refresh `0x081FA540`,
  `rhos_event_handler` `0x081FAB14` id-9): adopted value `0x40` ∧ no AWS
  link (link byte != `0x40`) → skip the role-adoption finalising writes.
  Scenario differential: refresh 192 cases (in-class 5/5 diverged,
  out-of-class 187/187 identical); handler 212 (20/20, 192/192).
  Maintainer-approved 2026-12-29 as a deliberate divergence.
- `jv4:decomp/cwork/RESULTS-JV4.md` §4: the NR fix is in the v7 candidate
  as its **sole deliberate divergence** (702 B, class
  `source-nr-divergent`), realised in `cluster_081f8000.S`; §2 acceptance
  legs pass on both artefacts. v7 not published, nothing flashed.
- Honest residual: the Apple-rule components (deferral window, reason-coded
  teardown logging) remain unimplemented; they are moot only if the NR
  fix's hardware verdict (still owed) confirms the bug dead.

### C2 — AACP stream-volume + loudness layer — **STILL OPEN**
- Rescoped, not done. `librepods-aacp-reference.md` §8/§11: no AACP
  "Set Stream Volume" exists in the public host contract; the actionable
  form is control-command **state echo for the volume family**
  (0x1F chime volume, 0x23/0x25 volume swipe, 0x26 adaptive volume,
  0x27 software mute) after 0x000F registration, coherent with AVRCP.
- No such work in current sources. Nearest precedent is MagicPairing
  (`pa-wt:decomp/src/magicpairing/magicpairing.c:583-646`): it implements
  exactly this push/echo pattern — but only for case-tone identifiers
  0x31/0x40, and its comment states every other identifier, explicitly
  "the buds' own chime volume 0x1F", returns 0 so stock handling is
  untouched. Volume family: zero implementation.

### C3 — Per-unit ANC tuning as NVKEY data — **STILL OPEN**
Infrastructure exists, the move does not:
- PEQ is already data: `pa-wt:src/lib/peq.ts:349-360,529` (AB157x custom
  coef NVKEYs `0xE42C..0xE42F`; AB1562 `0xF27C..0xF27F`), and Studio has a
  working NVKEY lab (`src/device/lab/NvkeyInspector.tsx`,
  `src/device/lab/nvkey.ts`).
- No evidence ANC gain/tuning deltas were moved into NVKEY records:
  no ANC NVKEY scheme in `src/` or `decomp/src/`; `decomp/src/nvdm/`
  holds only `nvdm_cksum.c`. ANC tuning remains code/DSP-side as in the
  original comparison.

### C4 — Transactional pairing-record persistence — **STILL OPEN**
No two-phase (temp → flush/commit → load) persistence for pairing/link-key
records found in `decomp/src/` or `src/`. Searches for temp/commit pairing
patterns hit only unrelated items: FastPair plan comments
(`decomp/src/include/fastpair.h:105,267`, reuse-after-attempt wording),
Studio FOTA dual-bud commit tests (`src/lib/fotaInstall.test.ts` etc. —
firmware install, not pairing records), and MagicPairing's single NV
record + AWS partner sync (in-place, not transactional). Link keys /
EMP `0xF204` remain in-place NVDM writes as far as current sources show.

### C5 — Feature gating for caps — **STILL OPEN**
- MV's .CUSTOM configurability audit: **not findable** in `pa-wt`
  (no `RESULTS-MV*`, no configurability audit under `decomp/cwork/`).
- No caps generation: `scripts/build_custom_firmware.py` contains no
  capability-packet generation; the static opcode-0x0002 feature-list
  blob documented in `librepods-aacp-reference.md` §9 stands unchanged.
  The reframed discipline (§11 of that reference: trim the list to what
  the live handler services, honour host 0x004D flags) is not implemented.
- Adjacent precedent only: MagicPairing advertises/pushes state solely
  for identifiers it actually services (0x31/0x40) — the discipline
  applied inside one module, not to the caps packet.

### C6 — Heart-rate data path — **STILL OPEN** (declarations only in-tree)
- `decomp/src/`: zero hits for heart / PPG / pulse / HRM across all
  converted C, Rust and `.S` sources.
- `decomp/ledger.json`: zero HR-related entries in 11,650 records
  (searched name/standing text for heart, hrm, hrnn, pulse).
- `decomp/names.json`, `decomp/tags-high-interest.json`: no HR hits.
- The HR strings the comparison found (`HeartRate`, `HeartRateService`,
  `com.apple.hid.heartrate-access`) live in the **stock image**, not in
  any traced programme source. Verdict: no traced sensor-driver →
  reporting path, not even a partial one, in the current S865 source
  tree; the trace/compare work C6 asks for has not been done.
  (Studio-side `src/controls/hr.tsx`, `resolveHrModel` are Huilian "HR"
  model-line code, unrelated to heart rate.)

### C7 — Event tone maps as data — **STILL OPEN**
No TMAP-like declarative event→tone table in NVKEY/ROFS or sources;
tone selection remains code-bound (only hit: MagicPairing case-tone
diagnostic events). Low value per the original candidate; untouched.

### C8 — Hearing health — **INVALID** (as a programme candidate)
The source candidate itself classifies it [DSP] / effectively [NO]
("not a realistic near-term port", comparison §7). Nothing has changed:
no hearing / audiogram / hearing-aid code in `decomp/src/`; LibrePods
§6 shows the Apple features sit behind an ATT side-channel (handle
0x2A) with no TB evidence. Keep recorded, do not queue.

### C9 — Find My network / UWB — **INVALID**
[NO] in the source candidate and still [NO]: needs Apple's network keys
and a UWB radio (ROSE/R1FW class) that AB1571AM hardware does not have.
TB's ceiling remains RACE FindMe `0x2C01` sound. Note for precision:
MagicPairing's proximity-key work (AACP 0x0030/0x0031) is iCloud pairing
material, **not** Find My network epochs or UWB precision finding, and
does not change this disposition.

## 3. Summary table

| Candidate | Disposition |
|---|---|
| C1 post-connect sequencing | SUPERSEDED — different fix (NR role-adoption gate) landed, in v7; Apple deferral/reason-log rule not implemented |
| C2 AACP volume | STILL OPEN — rescoped to volume-family state echo; none implemented |
| C3 ANC tuning as NVKEY data | STILL OPEN — PEQ/NVKEY-lab infrastructure only |
| C4 transactional pairing records | STILL OPEN — no two-phase persistence found |
| C5 feature gating | STILL OPEN — MV audit not findable; caps still static |
| C6 heart-rate path | STILL OPEN — declarations in stock image only; zero traced path in sources/ledger |
| C7 tone maps as data | STILL OPEN — untouched, low value |
| C8 hearing health | INVALID — effectively [NO] by its own classification |
| C9 Find My network / UWB | INVALID — [NO], hardware absent |

Corpus integrity: **clean** — all recorded zip hashes exact, both FTAB
prefixes match with full values now recorded above, all §2 segment sizes
match; only extra file is a `.pyc` cache.

Skipped/not checked: CTAB internals (out of scope in the source report,
still); opcode-level AACP diff (impossible from these artefacts, per §8
of the source report). Risk: dispositions C3–C5 rest on absence-of-evidence
searches over `pa-wt` at `b839abbc9`; work living only on unmerged side
branches not checked out in this worktree would not be seen.

Token-savers: rtk 5 calls, ctx 0 calls
