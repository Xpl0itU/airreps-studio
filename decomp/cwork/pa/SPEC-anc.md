# SPEC-anc — PA Phase 1 shard C: Apple ANC / adaptive / transparency data flow + parameterisation

Worker C under coordinator PA. Analysis local-only; no Apple binary left this box.
No coefficient values or tuning data are reproduced anywhere in this shard —
shapes, dimensions, indexing and update rules only.
Evidence base: Pro 3 9B47 FTAB segments (`~/workspace/airreps/apple-firmware/ftab_Pro3_9B47/`),
UARP payloads (`carved_Pro3_9B47/`, `carved_Pro2_9B47/`), Pro 2 / Gen 3 FTABs for
cross-model comparison. All Apple addresses below are **file offsets inside `rkof.bin`**
(2,546,848 B) unless stated. TB evidence: `pa-wt` branch `pa-apple`
(`dsp-emu/docs/anc-control-path.md`, `dsp-emu/docs/dsp-control-parameters.md`,
`decomp/cwork/RESULTS-NC0.md`, `decomp/src/include/nvkey.h`).

Legs run: strings with offsets (full `rkof`, 29,538 strings), targeted format
parsing (AUxx, L*, lpda, sbd1 header/entropy), Ghidra 11.4.2 headless load
attempt on `sbd1` (failed — see §2.4), cross-model hash comparison.
Legs NOT run: Ghidra/disassembly of `rkof` code (flat RTKit image, no loader
spec, no proven load base — string/property evidence only; code-level claims
are labelled as such), any `sbd1` disassembly (ISA unknown, see §2.4).

---

## 1. anc_manager data flow

### 1.1 Component map (evidence: source-file and class strings in rkof)

| Artefact | rkof offset | Role |
|---|---|---|
| `anc_manager.cpp` | 0x250EB9 | ANC manager (app layer) |
| `anc_manager_impl_rtk.cpp` | 0x251396 | RTKit implementation of the manager |
| `audiomgr_api_anc.cpp` | 0x251655 | Audio-manager API surface for ANC |
| `ANCClientMgrProxy.cpp` | 0x252087 | Cross-core client proxy (AP↔DSP) |
| `ANCWorkLoop` | 0x25209D | The work loop the manager's updates run on |
| `uplink_tuning.cpp` | 0x2515AB | Uplink (voice mic) tuning path |
| AACP handler groups: `ANC commands` (0x256043), `auto anc commands` (0x24F282), `Adaptive Volume commands` (0x24F2DE), `inears commands` / `wear state tracker commands` (0x2564A4 / 0x256952) | — | Host-facing command surface |

AP↔DSP link: `DSP1LeapEnClientMgrProxy.hpp` (0x252007),
`LEAPFirmwareControlSupervisorNodeW3.hpp` (0x251FDF), routes
`ap2dsp1-route` / `dsp1_system-ep` and `ap2dsp2-route` / `dsp2_system-ep`
(0x247D0C…0x247DDB). DSP2 exists as a route; its image segment `sbd2` is
empty in both Pro models (populated only in Gen 3, 53,312 B).

### 1.2 Inputs

Represented in the shared AP↔DSP property dictionary (contiguous key table,
rkof 0x253B00–0x254800 — this is the parameter namespace both cores use):

- **Mode/context in**: `kANCMode` (0x253C59 region; key at 0x253CD4 in the
  config-cache block), `kANCContext` (0x25462C), `kTransparencyConfig`
  (0x2543BF), `kANCConfigCache` (0x254318).
- **Mic/occlusion sensing**: `kMicOccEnable`, `kMicOccFlag`,
  `kMicOccFlagPhysAddr` (0x253C4B–0x253C65) — occlusion detection is a
  DSP-computed flag in shared memory, enabled and read by the AP side;
  `kErrMicStatus` (error-mic status, in the AANC block at 0x254688) — the
  feedback/error microphone is a named, status-reporting input.
- **Wear state**: state enum strings at 0x25054C ff. include `IN_EAR`,
  `ON_HEAD`, `TABLE_TOP`, `COUPLED`, `CASE_LID_OPEN`, `DOCKED` — wear/
  placement state is an explicit input to the audio state machine, tracked
  by a dedicated wear-state tracker (`wearstate`, 0x256948).
- **Feed paths**: `kDLFeed`, `kDLConfigure`, `kDLGain` (downlink feed/gain),
  `kUplinkMode`, `kUplinkCfg`, `kConfigUplink`, `kSecondChannelID`,
  `kApplyGainTo2ndChan` (uplink = mic/voice path is separately configured).
  Mic/speaker calibration surface: `ConfigureMicGains`,
  `ConfigureSpeakerGain`, `ConfigureSpeakerEQ` (0x251352–0x251383),
  `setMicSpeakerGain`, `setSpeakerEQ`, `kBSSMicGain_dB`.
- FF/FB as such: no literal `feedforward`/`feedback` strings exist in rkof.
  The FF/FB split lives inside the DSP graph (sbd1 + L* profiles, §2);
  the AP side sees it only as tuning objects and the error-mic status
  above. Stated plainly: **the AP↔DSP contract is graph + tuning +
  scalar state, not per-path FF/FB signals.**

### 1.3 Mode / state machine

- Request arbitration string (0x252B20): `Aud mode req while CB pending.
  AudCurr=%u, AudNew=%u, ANCCur=%d, ANCNew=%d, Ref Cnt=%d` — audio mode
  and ANC mode are **separate state variables**, changed through a
  callback-pending arbitration with a reference count; a new request
  during a pending change is a logged, handled case, not a race.
- Mode values are host-set over AACP (`ANC commands` group) and cached:
  `kANCMode` + `kANCConfigCache` (config cache = last-known config kept
  in the property store, survives the DSP side being reconfigured).
- Listening-mode names present as state strings: `TRANSPARENCY` (0x25054C),
  `A2DP`, `LIVE_LISTEN` in the same enum block. ANC on/off/adaptive are
  the `kANCMode` value space plus the separate AutoANC config (§1.4) —
  adaptive is an **overlay on ANC**, not a fourth peer mode in the AP
  state machine. (Code-level enum values not recovered; shape only.)

### 1.4 AutoANC — what it adjusts, on what cadence

Property block (rkof 0x25462C–0x25470F, contiguous):

`kANCContext`, `kAANCStrength`, `kANCOcclusionModelVersion`, `kAANCCfg`,
`kAANCAtten`, plus host commands `cfgAutoANC` / `Set AutoANC Cfg` /
`setAutoANCCfg` (0x252578, 0x252583, 0x253045) and the `auto_anc` /
`auto anc commands` group (0x24F279).

Shape of the mechanism, from the keys:

- AutoANC adjusts **two scalars**: a strength (`kAANCStrength`) and an
  attenuation (`kAANCAtten`), under a config object (`kAANCCfg`) set from
  the host. It does not swap coefficient sets — coefficient selection is
  the tuning-object path (§2.1); AutoANC is a gain/attenuation overlay
  driven by context (`kANCContext`, sound-sensor context:
  `kSoundSensorContext`, `kSoundSensorContextV2`, `kEnableSoundSensorContext`
  in the same block) and the error-mic/occlusion inputs of §1.2.
- Cadence: updates run on `ANCWorkLoop`; the manager exposes
  `cancelUpdateAndStop` / `cancelUpdateAndPause` (0x25289A, 0x2528AE) —
  i.e. there is a **cancellable/pausable periodic update task**, not a
  per-frame AP-side loop (per-frame work is DSP-side). **No numeric
  period is present in the string/property evidence; none is claimed.**
  Any TB port must pick its own cadence and prove it in emulation.
- Pro 2 parity: identical AutoANC key set at rkof(Pro2) 0x1E46F1–0x1E6862
  (`cfgAutoANC`, `kAANCStrength`, `kANCOcclusionModelVersion`, `kAANCCfg`,
  `kAANCAtten`) — the mechanism is not Pro-3-only.

### 1.5 Occlusion model role (structural)

- `kANCOcclusionModelVersion` is a **versioned model object**, separate
  from the occlusion *flag*: DSP computes occlusion (`kMicOccFlag` at a
  physical address, gated by `kMicOccEnable`); the AP/manager consumes
  it through a model whose version is a first-class property — i.e. the
  interpretation of the flag is versioned independently of firmware,
  same pattern as AUxx tuning versioning (§2.1). Role in the flow:
  occlusion state feeds (a) ANC adaptation (seal/ fit changes the
  effective plant) and (b) own-voice/transparency behaviour via the
  sound-sensor context. No model internals are recoverable from the
  property surface, and none are claimed.

---

## 2. Parameterisation

### 2.1 Tuning objects: (Type, Id, Len) + physical-address delivery

The universal tuning handle in the property dictionary:

- DSP tuning: `kDspTuning` with `kDspTuningVoice`, `kDspTuningType`,
  `kDspTuningId`, `kDspTuningLen` (0x253B7C–0x253BA8), delivered via
  `kDspAPTuningBinPhyAddr` / `kDspAPTuningBinSize` (0x253BC3, 0x253BDA).
- ANC tuning: `kAncTuning` with `kAncTuningType`, `kAncTuningId`,
  `kAncTuningLen` (0x254426–0x25444D) — a parallel, ANC-specific instance
  of the same triple.
- Graph selection: `kDSPGraphPkgAddr`, `kCurrentDSPGraph`,
  `kDSPGraphCount` (0x253BEE–0x253C10) — the DSP graph itself is a
  selectable, counted package, loaded by address.
- Runtime replacement: `kTuningBufferAddress`, `kTuningBufferMaxSize`,
  `kTuningBufferUpdated` (0x2542D9–0x254303) and `kRunTimeTuningPhysAddr` /
  `kRunTimeTuningSize` (0x254B1C) — tuning can be pushed into a bounded
  buffer at runtime and flagged updated; it is not flash-only.
- Static register sets are written from config at graph setup:
  `_writeStaticRegs(mConfig.mTunings.mData, mConfig.mTunings.mSize)`
  (0x249F09).

Update rule: **static tables, selected by (type, id), delivered whole by
(physaddr, size), replaced atomically via an Updated flag.** Adaptation
(the AutoANC overlay, §1.4) is scalar state on top, not table mutation.

### 2.2 AUxx UARP payloads (per-model tuning blobs)

Header, parsed from all 19 payloads (offsets in bytes, little-endian):

| Field | Offset | Value/shape |
|---|---|---|
| format | +0 | u16 = 1 |
| payload words | +2 | u16; file length = 2·value + 40 (verified on all 10 Pro 3 payloads) |
| variant/check word | +4 | u32, varies per payload (AUFM/AUUT nonzero high bits; not decoded further) |
| self-name tag | +8 | 4-char lowercase tag = payload tag (`auch`, `audt`, …) |
| reserved | +12 | u16 = 0 |
| version | +14 | two bytes major.minor (AUCH 3.3, AUER 3.2, AUFM 2.3, AUDT 1.0, AUUF 1.0) |
| identity/hash | +16 | 8 bytes, per-payload |
| reserved | +24 | 16 bytes zero — total header 40 B |

Payloads (Pro 3): AUCH 50,776 B; AUDT 12,758; AUER 16,696; AUFM 42,718;
AUFR 20,890; AULB 45,876; AUPC 16,788; AUPS 31,276; AUUF 23,394;
AUUT 35,460. Entropies 2.87–6.48 (structured data, not ciphertext;
AUFM is 73% zero bytes — sparse table). No plaintext strings inside.

Sharing: 7 of 9 common payloads are **byte-identical between Pro 2 and
Pro 3** (AUCH, AUER, AUFR, AULB, AUPC, AUPS, AUUT — SHA-256 verified this
pass); AUFM and AUUF differ (and AUFM differs in size: 37,864 B Pro 2 vs
42,718 B Pro 3); AUDT exists only on Pro 3. So tuning is shared at
*component* granularity across models where the hardware path matches,
and forked per model where it doesn't — with the version carried inside
the blob, independent of the firmware version (UARP descriptor carries
its own version too; the two agree in role: per-component versioning).

Role inference (names only, labelled as inference): the AUxx set covers
the audio feature components (ANC-adjacent calibration, uplink, FM/UF
paths) as data; the manager/DSP consume them through the (Type, Id, Len)
mechanism of §2.1. Per-payload internal layout was not decoded and no
coefficient content is reported, per shard rules.

### 2.3 L* LEAP profile sets (FTAB segments)

Organisation: `L` + 2-letter feature code + index digit. Sets:

| Model | Sets (files per set) |
|---|---|
| Pro 3 | `Ldn`×5 (0–4), `Ldo`×3, `Lho`×3 |
| Pro 2 | `Ldn`×5, `Ldo`×3, `Lho`×3, plus `Lpn`×5, `Lpo`×4 (Pro-2-only) |
| Gen 3 | 7 features × 3 files each: `Lao, Lia, Lid, Lii, Lil, Lim, Llb` |

Within-set structure is consistent across sets (sizes Pro 3):

- **index 0 — descriptor/graph records**: sequences of 8/12-byte records
  (u16 fields + u32 values; e.g. Ldn0 8,192 B, Ldo0 6,944 B, Lho0 2,336 B;
  low entropy 2.5–2.7). Reads as a node/parameter descriptor list for the
  LEAP graph of that feature.
- **index 1 — data bank**: the large member (Ldn1 8,192 B of offset-pair
  records; Ldo1 64,992 B; Lho1 51,008 B — dense numeric banks; coefficient
  *content* not examined/reported).
- **index 2 — small parameter/register map**: 8-byte records
  (offset, mask/value shape); Ldo2 and Lho2 are only 32 B.
- **higher indices where present** (`Ldn3` 68,224 B second data bank,
  `Ldn4` 64 B terminal map): sets grow by adding banks, not by changing
  the record shapes.

So a set is organised **per feature** (the 2-letter code), with the
n/o-style paired codes (`dn`/`do`, `pn`/`po`, Gen-3 `ia`/`id`/`ii`/`il`…)
suggesting per-feature variants (mode or direction pairs — the pairing
is structural fact; the semantic of the pair is **not** proven from the
artefacts and is not claimed). Index = role within the set, uniformly.

Selection/loading: rkof carries the LEAP loader on the AP side —
`LEAPLoaderNode.cpp` (0x24A142), `LEAPClusterNode.cpp` (0x24A2F1),
`LEAPCommand` subcommand tables (`subcmd_fn_tables/reads/writes/lists`,
0x24A1E8–0x24A25F), node names `anc1`, `anc2`, `anc_var` (0x24A2E7,
0x24A2EC, 0x230407), and `dstn` (0x2515BD) as the destination/tuning
segment reference. The loader is supervised by
`LEAPFirmwareControlSupervisorNodeW3.hpp`. Combined with §2.1: rkof
selects a graph package + tuning objects, the LEAP loader instantiates
the profile set on the DSP, and `lpda` (1,152 B text manifest) pins a
SHA-256 (hex, 96 chars per line as stored) for every `L*` segment —
integrity is manifest-checked per set member at the package level.

Update rule: L* sets are **static, versioned-by-package data**; runtime
change = selecting a different graph/tuning object or pushing a runtime
tuning buffer (§2.1), never in-place table edits.

### 2.4 sbd1 — Ghidra loadability verdict (honest)

- Ghidra 11.4.2 headless (JDK 21) AutoImporter on `sbd1.bin` (1,582,080 B):
  **"No load spec found for import file"** — import failed (log:
  `ghidra-sbd1.log` in this scratch dir). No ELF/Mach-O/fat magic anywhere
  in the image (searched). Forcing a processor would be guessing: the DSP
  is Apple's Kessel (`kessel` string in rkof, 0x2506DB region; MoPED
  command set names it), a proprietary ISA with no Ghidra processor
  module on this box. **Verdict: not meaningfully loadable. Format
  analysis only — as the task's fallback anticipated.**
- Format facts: word 0 = 0x140000A5; bytes 0x04–0x1FF zero (sparse
  header); at 0x200 a second header block: 0x14000000, then ASCII `uuid`
  tag (0x204), a small count/version word (5), then address/length-class
  words (0x10CD78, 0x11CC28, 0x1138C8, 0x118000, 0x40, 0x113B30 …)
  interleaved with 32-byte hash-class fields — a segment/section table
  with per-section digests, UUID-identified build. Entropy 6.62 overall;
  per-64 KiB blocks 6.3–7.4 for the first ~1 MiB (dense code/data), with
  lower-entropy regions at 1.0–1.25 MiB (4.3, 1.5 — data/zero-heavy) and
  at the tail (3.0). ~1,238 strings ≥8 chars, all numeric-table noise —
  no symbol/log surface. How rkof references it: by segment name `sbd1`
  (0x24A499, adjacent to `sbd2`) in the FTAB load path, plus the
  `DSP1`/`DSP2` service names (0x2296F8) and the §1.1 routes/proxies;
  the DSP-side consumer of L*/AUxx is inside sbd1 and unreachable by
  this pass. That is the hard boundary of Apple-side evidence.

---

## 3. Transfer map to AB1571AM (TB)

TB baseline facts used: CM4 audio census 135 verified AUDIO functions,
control-plane heavy (CONTROL 100, DSP-IPC 17, MIC-IN 7, CODEC 7, OUTPUT 3,
ANC-MIC 1 — RESULTS-NC0); sample-rate ANC processing lives in the HiFi
DSP image, CM4 configures/dispatches (anc-control-path.md). DSP ANC shape:
6 mic/device channels (hw indices {0,1,2,3,6,7}), timer-driven mode/gain
changes with ramped transitions, OMIX table+code selection (11 config
tables, codes 0x21/0x2B/0x97/0x98/0x9A), CCNI CM4→DSP path, ANC gain msgid
0x0D33, PEQ msgid 0x0052. **Safety caps (programme-documented,
dsp-control-parameters.md §5/§10.3): ANC trim −6…+3 dB, PassThru trim
−6…+6 dB, 0.01 dB steps; PEQ per the proven packing. Every item below is
checked against these caps; nothing proposed exceeds them.**

| # | Apple shape | TB landing | Class | Safety-cap check |
|---|---|---|---|---|
| T1 | ANC tuning as data: (Type, Id, Len) objects + per-component internal version (AUxx pattern, §2.1/§2.2) | NVKEY records beside the existing PEQ slots (0xF27C+slot, 10 slots × 10 int16/band): add ANC-delta records keyed by an id byte + version byte, applied CM4-side via existing CCNI ANC-gain msgid 0x0D33. Direct realisation of comparison candidate C3. | NVKEY + CM4 code (no DSP change) | Deltas must be **clamped at write time and at apply time** to ANC trim −6…+3 dB; version byte prevents stale-delta application. Within caps by construction if the clamp is in both places. |
| T2 | AutoANC scalar overlay: strength + attenuation under a host-set config, driven by context/err-mic/occlusion inputs (§1.4) | CM4-side adaptation task adjusting the same 0x0D33 ANC trim within the T1 clamp, inputs = TB's existing observables (env level u8, FF/FB gain readback, leakage/seal codes per bud — dsp-control-parameters.md §5 lists these as PLAUSIBLE DSP-originated). DSP-side adaptive gain already exists in TB (ADAP_PT `iir1/fir1_current_gain_value`); do **not** duplicate it — CM4 overlay must be the only writer, or the two loops fight. | CM4 code; DSP-side work = none if TB observables confirmed, else DSP readback plumbing | Overlay output range ⊆ ANC trim cap (−6…+3 dB) and PassThru cap (−6…+6 dB) for the transparency branch; ramp through the existing DSP ramp mechanism (no step changes). Cadence is a TB design choice (Apple's is not in evidence) — pick slow vs the DSP's own adaptation and prove non-interaction in emulation. |
| T3 | Occlusion as versioned model + DSP-computed flag in shared memory (§1.5) | TB analogue: seal/leakage codes already surface per bud (§5 observables). Shape to adopt = the *versioning*: tag the seal-code interpretation with a model-version byte stored next to the T1 records, so interpretation can change without reflash. No new DSP sensing claimed. | NVKEY + CM4 code | No gain surface; no cap impact. |
| T4 | Mode-change arbitration: separate audio/ANC state vars, callback-pending arbitration, refcount (§1.3) | TB `anc_control` lineage: ANC mode arrives CM4→CCNI; adopt the arbitration shape in the CM4 ANC control records (the census CONTROL class, incl. ANC gain/ramp set 0x082FBF0C–0x082FC8C0) — queue mode requests behind in-flight ramp completion instead of applying mid-ramp. | CM4 code | Reduces transient overdrive risk during ramps; gains unchanged, caps untouched. |
| T5 | Per-feature DSP profile sets, role-indexed members (graph descriptors / data bank / register map), manifest-hashed (§2.3) | TB DSP already selects among 11 pre-built OMIX config tables by (table, code) — same shape, smaller scale. Adopt only the *organisation*: name TB's tables as profile sets with role indices in the DSP build, and pin them in the package manifest (TB FOTA already SHA-256s its 4 mover regions; per-table hashing is a build-time addition). No new tables, no new coefficients. | DSP build organisation only | No runtime change; caps unaffected. Explicitly NOT a port of Apple's L* content — shapes only. |
| T6 | Runtime tuning buffer: bounded buffer + (physaddr, size) + Updated flag (§2.1) | TB already has the live path: RACE live ANC gain 0x0E06/0x0F and live PEQ 0x0E03, landing on CCNI 0x0D33/0x0052. Apple's shape adds one discipline TB should copy: a single bounded staging buffer with an explicit updated flag (TB's PEQ path already stages a 16-byte descriptor in the shared window at 0x04258500 — generalise that pattern to ANC). | CM4 code | Live values pass the same clamps as T1 before staging; caps enforced at the staging boundary. |
| T7 | Full DSP graph replacement / LEAP-style loadable profile engine (§2.1 graph packages, §2.3) | **Does not map.** TB's HiFi DSP has no loadable-graph loader in evidence; its ANC is fixed stream functions + table selection. Building a LEAP analogue is a DSP-side research programme, not a transfer item. | DSP-side work — NOT proposed | — |
| T8 | Hearing-health / sound-sensor context stack (keys in §1.4 block) | No TB audiogram/SPL pipeline (comparison C8 stands). Out of scope. | NO | — |

### 3.1 Net assessment

- Apple's advantage over TB in this area is **parameterisation
  discipline**, not a different ANC topology: both are FF/FB DSP ANC
  with table-selected configurations and ramped scalar gains. Apple
  versions every tuning component, addresses tuning by (type, id, len),
  stages runtime tuning through one flagged buffer, and keeps adaptive
  behaviour as a clamped scalar overlay (strength/attenuation) on top of
  static tables. Every one of those shapes maps onto TB structures that
  already exist (NVKEY, CCNI msgids 0x0D33/0x0052, DSP ramp mechanism,
  seal-code observables) — T1–T6 need **no new DSP code** except
  confirming the §5 observables' DSP origin for T2.
- The one DSP-side unknown that gates T2: whether TB's env/FF/FB/wind/
  seal observables are truly DSP-originated and readable at a usable
  cadence (graded PLAUSIBLE in dsp-control-parameters.md). Verify in
  the DSP emulator before any overlay is written.
- Nothing in this shard proposes gain, coefficient or table content
  beyond the documented caps; Apple's coefficient content was not
  extracted, decoded or reproduced.

## Artefacts in this scratch dir

- `SPEC-anc.md` — this deliverable.
- `analyze.py` / `analyze-out.txt` — AUxx/L*/sbd1/rkof format probe output.
- `rkof-strings.txt`, `rkof-anc-full.txt`, `rkof-pro2-strings.txt` — string evidence with offsets.
- `ghidra-sbd1.log` — Ghidra headless load attempt (§2.4 verdict evidence).

Token-savers: rtk 6 calls, ctx 0 calls
