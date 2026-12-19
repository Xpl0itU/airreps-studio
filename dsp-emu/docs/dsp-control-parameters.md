# Pro DSP Controls — parameter dictionary & DSP firmware cross-reference

Date: 2026-12-13. Task X5b. Scope: analysis only — nothing was exercised
against hardware. Host-side wire facts are taken from Task X5's
implementation (`src/lib/dspControls.ts`, `src/lib/peq.ts`, tests in
`src/lib/dspControls.test.ts` and `emulator/dspControls.test.ts`).
Firmware-side evidence is new in this task, from:

* the stock S865 NVDM region (unpacked `unpacked_V310.1.865.10_host-stock_fota.bin.raw`,
  NVDM at unpacked `0x245000–0x265000`),
* the CM4 application segment (`decomp/build/app_segment.bin`, flash XIP
  base `0x081CA000`),
* the DSP0 image (`dsp0_s865_V310.1.865.10.CC.bin`, mover segment 0) and
  its eleven embedded ELF DSOs,
* the existing DSP decompilation docs (`anc-control-path.md`,
  `anc-audio-interface.md`, `cm4-dsp-boundary.md`,
  `cm4-dsp-boundary-cm4side.md`).

Verdict grades: **PROVEN** = byte/structure-level evidence in the
firmware; **PLAUSIBLE** = consistent chain of proven facts, one link
not byte-proven; **NO MAPPING FOUND** = searched, no corresponding
DSP-side structure (with the search stated). Name similarity was never
used as evidence. No personal names are used; "the maintainer" is the
project owner.

---

## 1. Parameter dictionary (complete host-visible model)

### 1.1 Group ANC-GAIN — runtime ANC / transparency gain

| Parameter | Surface | Key / cmd | Layout | Units / scaling | Range (host-enforced) |
|---|---|---|---|---|---|
| ANC runtime gain | NVKEY persist + RACE live | NVKEY `0xE1E0` bytes 4–5; RACE `0x0E06` subcmd `0x0F` payload `[0x00, 0x0F, lo, hi]` | signed int16 LE | 0.01 dB (value/100) | −6.00 … +3.00 dB |
| PassThru (transparency) runtime gain | NVKEY persist + RACE live | NVKEY `0xE1E0` bytes 6–7; same RACE subcmd (single live gain slot; host picks ANC vs PassThru by the byte-1 selector, §1.2) | signed int16 LE | 0.01 dB | −6.00 … +6.00 dB |
| Live-gain response echo | RACE response | `0x0E06` subcmd `0x0F` resp `[status, 0x0F, lo, hi]` | status u8 + int16 LE | 0.01 dB | — |

### 1.2 NVKEY `0xE1E0` — full 12-byte record

Stock record **byte-verified in the stock NVDM dump** (record at
unpacked `0x245FE0`, payload size field 12): payload is exactly
`00 01 00 00 00 00 00 00 00 00 00 00`, i.e. identical to the host's
`DEFAULT_ANC_STATUS_RAW`. **PROVEN.**

| Byte(s) | Meaning (host model) | Evidence / notes |
|---|---|---|
| 0 | ANC enabled/status flag (0 in stock = off) | host default + stock bytes |
| 1 | "filter" selector (stock = 1). Host logic: `>= 5` ⇒ PassThru/transparency is the active mode for the single live-gain slot | host code (FlyCC-derived); firmware semantics §3.3 |
| 2–3 | mode / reserved (0 in stock) | stock bytes |
| 4–5 | ANC gain, int16 LE, 0.01 dB | §1.1 |
| 6–7 | PassThru gain, int16 LE, 0.01 dB | §1.1 |
| 8–11 | reserved (0 in stock) | stock bytes |

The host never writes factory calibration keys `0xE1E5` / `0xE1C0`
(safety invariant). Firmware-side: `0xE1E5` exists in the CM4 NVDM
registry table (§4) with an 8-byte default record; `0xE1C0` was not
found in the registry table or as an NVDM record name in the stock
dump (searched: no hits) — consistent with it being a runtime/factory
key outside the shipped defaults.

### 1.3 Group LATENCY — A2DP sink latency, NVKEY `0xE440`, 21 bytes

Stock record **byte-verified** (NVDM record at unpacked `0x24BE60`,
size 21): payload is exactly the host's `STOCK_A2DP_LATENCY_RAW`.
**PROVEN.**

| Byte(s) | Parameter | Units | Stock | Host bounds |
|---|---|---|---|---|
| 0 | reserved / flags | — | 0 | preserved |
| 1–2 | normalMs | u16 LE, ms; must be a 5 ms multiple (`(ms*1000) % 1250 == 0`) | 140 | 80–200 |
| 3–4 | normalExtMs | u16 LE ms | 140 | 80–200 |
| 5–6 | gameMs | u16 LE ms | 100 | 60–140 |
| 7–8 | gameExtMs | u16 LE ms | 140 | 60–200, ≥ gameMs |
| 9–10 | vendor normal | u16 LE ms | 240 | preserved |
| 11–12 | vendor normal ext | u16 LE ms | 240 | preserved |
| 13–14 | vendor game | u16 LE ms | 240 | preserved |
| 15–16 | vendor game ext | u16 LE ms | 240 | preserved |
| 17–18 | speaker | u16 LE ms | 190 | preserved |
| 19–20 | speaker ext | u16 LE ms | 400 | preserved |

### 1.4 Group CHIME — global voice-prompt / chime volume, NVKEY `0xE084`, 20 bytes

Stock record **byte-verified** (NVDM record at unpacked `0x24A92B`,
size 20): payload is exactly the host's `STOCK_CHIME_VOLUME_RAW`
(`10 0D 0F 00 | 00 07 0D 14 1B 21 28 2F 35 3C 43 49 50 57 5D 64`).
**PROVEN.** The CM4 NVDM registry table (§4) also carries a
default-data pointer for `0xE084` whose first bytes are the same
`10 0D 0F 00…` sequence.

| Byte(s) | Meaning |
|---|---|
| 0 | table header / version (`0x10` stock) — preserved |
| 1 | active level, 0–15 (stock 13) — the only host-written byte |
| 2 | max level (`0x0F` = 15 stock) — preserved |
| 3 | reserved (0 stock) — preserved |
| 4–19 | 16-step percentage curve (`00 07 0D 14 … 5D 64`) — preserved |

### 1.5 Group PEQ — 10-band parametric EQ

User parameters per band (10 bands, defaults 32/64/125/250/500/1k/2k/
4k/8k/16k Hz): centre freq 20–20 000 Hz, gain −12…+12 dB, Q 0.3–10,
type peaking / lowshelf / highshelf (RBJ cookbook), enabled flag.

Coefficient packing (per sample rate; verified format, §3.1):

* stream of int16 LE shorts: `[bandCount u16]` then per band 10 shorts
  = five fixed-point values each split (hi16, lo16):
  `b0` Q31, `b1` Q30, `b2` Q31, **`+a1` Q30, `+a2` Q31** (denominator
  coefficients stored *positive* — the v1.6.0 sign fix; the DSP form
  is `1 + a1·z⁻¹ + a2·z⁻²` with the stored sign),
  then master rescale gain Q26 split (hi16, lo16).
* Total shorts per rate = `10 × numBands + 3` (10 bands ⇒ 103 shorts
  = 206 bytes). Per-band numerator scale (to keep b0/b2 in Q31, b1 in
  Q30) is folded into the Q26 master gain, as in `libnative-peq.so`.
* Default master gain when unspecified: −min(maxBoost, 12) dB
  anti-clipping headroom.

Surfaces:

| Surface | Detail |
|---|---|
| Live preview | RACE `0x0E03` (`DSP_REALTIME_PEQ`): payload `[phaseId=0][numRates u16=2][reserved 2]` then per rate `[rateId u16][shortCount u16][coef bytes]`; rateId 1 = 44.1 kHz, 2 = 48 kHz |
| Persisted coefficients | NVKEY save payload = the live payload minus phaseId (424 bytes for 10 bands / 2 rates). AB157x custom slots: `0xE42C…0xE42F` (slots 1–4 = base `0xE410` + 28); preset base `0xE410`. AB1562 family: `0xF27C…0xF27F`, base `0xF260` |
| Audio-path map | NVKEY `0xE401` (AB1562: `0xF233`): `[numPaths u16][pathId u16, subsetNvkey u16]…`; pathId 0 (A2DP) → subset key. Stock record **byte-verified**: `01 00 00 00 02 E4` (1 path, A2DP → `0xE402`), size 6 |
| Group / subset table | NVKEY `0xE402` (AB1562: `0xF234`): `[numSets u16]` then per set `[numPhases u16][phaseId u16, coefNvkey u16]…` |
| Group activation | RACE `0x0900` set-enum payload `[0x00, 0x00, index]` (0 = off, 1…N = group); query `0x0901` |

### 1.6 Group FIT — ear-tip leakage test, RACE `0x0E13` / `0x0E14`

* Start/stop frame `0x0E13`: payload `[mode=0x00, enable=0x01/0x00]`.
* Result indication `0x0E13` (15-byte payload): `[status, mode=0, …,
  agentCode @13, partnerCode @14]`; compact status frame `0x0E14`:
  `[status, agentCode, partnerCode]`.
* Sealing codes: 0 = good seal; 1/2/3 = adjust; 4 timeout, 5 terminate,
  6 absent, 0xFF = unknown. No numeric score beyond the code.

### 1.7 Group ENV — environment / wind telemetry, RACE `0x0E15`

Query payload is a single type byte: `0x02` = wind, `0x03` = ambient.

* Ambient response (11 B): `[status=0, type=3, ffGain i16, fbGain i16,
  level u8, agentNoise i16, partnerNoise i16]`; gains in 0.01 dB,
  noise fields raw int16 (host does **not** scale them by 100).
  Indication form drops the leading status byte (10 B).
* Wind response (4 B): `[status=0, type=2, windGain i16]` in 0.01 dB;
  indication form 3 B. Host derives `windDetected = |gain| > 0.01 dB`.
* `level` is an unscaled u8 environment class.

---

## 2. Method for the firmware-side mapping

1. **NVDM ground truth.** Every host NVKEY that exists in the stock
   dump was read out of the actual stock NVDM records (name field
   `AB15\0<KEY>\0`, 20-byte header, size field at header +8) and
   compared byte-for-byte with the host model (§1: all matched).
2. **DSP0 string/format scan.** Full printable-string scan of the DSP0
   image plus L32R literal-pool scans under the three proven address
   view deltas from `anc-control-path.md`.
3. **CM4 scans.** u32 literal scan of the whole CM4 app segment for
   every key id; dump of the NVDM item registry table the scan
   surfaced; the CCNI facts are from `cm4-dsp-boundary-cm4side.md`.

---

## 3. Mapping verdicts (host parameter → DSP firmware)

### 3.1 PEQ coefficients → DSP PEQ engine — **PLAUSIBLE (format identity PROVEN)**

* **PROVEN — the host packing is the firmware's own format.** Stock
  NVDM records parse exactly under the host layout:
  * `0xE410` (record size 424): `[numRates=2][reserved][rateId=1]
    [shortCount=103][bandCount=10][coef shorts…]` — 103 = 10×10+3 and
    424 = the host's two-rate 10-band save-payload size, exactly.
  * `0xE42B` and `0xE449` (record size 64 each): same header with
    shortCount 13 (= 10×1+3) and bandCount 1 — 64 = the host's
    two-rate 1-band payload size, exactly. (`0xE449`'s first rateId is
    3, i.e. a third rate table exists firmware-side that the host
    model doesn't emit — noted, not explained.)
  * The stock coefficient bytes do **not** occur anywhere in the DSP0
    image (searched) — coefficients live in CM4-owned NVDM, not baked
    into the DSP.
* **PROVEN — a DSP-side PEQ engine exists.** DSP0 DSO #10 (seg0 offset
  `0x94978`, 2 988 B) is a PEQ module: its only strings are
  `PEQ_SVN_version`, `get_PEQ_memsize`, `PEQ2_INIT`, `PEQ2_PROC`.
  DSO #05 separately carries `get_LEQ_gain` / `store_LEQ_gain` (an LEQ
  gain surface in the INS/compander module).
* **Not proven:** `PEQ2_PROC`'s internals were not decompiled (the DSO
  ships without symbols), so consumption of the Q30/Q31/Q26 packing
  *inside* the DSP is not byte-proven; and the exact CM4→DSP delivery
  message is not isolated (§4). Hence PLAUSIBLE overall, with the
  record-format identity itself PROVEN.

### 3.2 ANC / PassThru runtime gain → DSP ANC gains — **PROVEN (delivery path; DSP-side landing PLAUSIBLE)**

* **NO MAPPING FOUND** for a DSP-side structure with the `0xE1E0`
  layout: no DSP code reads NVKEY at all (§4, proven negative), and no
  0.01 dB int16 gain pair exists in any decompiled DSP structure. If
  the gain reaches the DSP, the 0.01 dB → DSP fixed-point conversion
  happens on the CM4.
* **PLAUSIBLE** that it scales DSP ANC output gain: the DSP-side
  machinery it would land on is real and decompiled — gain ramps are
  applied from DSP timer context under a mutex (`anc-control-path.md`
  §§1/5), the ADAP_PT log format names live gain globals
  `iir1_current_gain_value` / `fir1_current_gain_value`, and the OMIX
  switch tail programs a gain triple consistent with Q28
  (`0x10000000` = 1.0). The host gain range (−6…+3 / −6…+6 dB) is a
  small trim around unity, consistent with a post-selection trim on
  those gains rather than a coefficient change. The dispatch link
  (which CCNI msgid carries it) is not isolated — §4.
* **Update (msgid isolation pass, §9): the dispatch link is now
  isolated and PROVEN end-to-end on the CM4 side.** RACE `0x0E06`
  subcmd `0x0F` is parsed by fn `0x0824D820` (gain = `ldrsh
  [pkt+0xC]`, selector byte = `[pkt+0xE]`) and applied by fn
  `0x0824D420`, which posts the gain into the audio-common ANC event
  machinery (event 8 via fn `0x082FBECC`, or queued event `0x6B`
  while streaming); the `anc_control` apply function (`0x082F981C`,
  driven by `audio_common_ANC_handler`) then reads the current gain
  set from the ANC context (`0x142470A4`) via getter `0x082F83E0`
  and sends **CCNI msgid `0x0D33`, param `0x063F`, word1 → 12-byte
  block of six s16 gain values** to the DSP, waiting for its ack.
  The CM4 RX handler has an explicit `0x0D33–0x0D35` case
  (`0x081DA5A6`), so the DSP speaks this family back. What remains
  PLAUSIBLE is only the last hop: which DSP-side gain the six s16
  values land on (§9.5).

### 3.3 `0xE1E0` byte-1 "filter" selector → OMIX / config-code selection — **NO MAPPING FOUND**

Searched and rejected: the DSP OMIX switch (`0x29880`) selects among
eleven config tables (`0x060073E0…0x06007650`) with config codes
`0x21 / 0x2B / 0x97 / 0x98 / 0x9A`, driven by (event ∈ {5,7}) ×
(OMIX sub-state ∈ {0,1,2}) — a routing-state machine, not a small
integer filter index. The host selector's value space (1 in stock,
`>= 5` treated as transparency) has no counterpart in that code, in
the config-table set, or in any decompiled DSP field; and the DSP
never sees the `0xE1E0` record itself (§4). The selector is a CM4-side
ANC-mode/filter index; any correspondence to OMIX states would be a
CM4-side translation table, which was not found in this pass. Name
similarity ("filter") is the only link, and it is not evidence.

### 3.4 Host parameters → `hal_audio_device_set_anc` w1–w4 descriptor fields — **NO MAPPING FOUND**

The four wrappers (`0x2B0D8` family) write single u32 values into a
per-device HAL descriptor table of stride `0x4C` (76 B; in the
wrappers' `+0x841F0000` address view — the task brief's CM4-harness
base `0x8428F220` is that table as seen from the CM4 side). The
underlying HAL call's documented parameter set (format string at DSP
file `0x9F239`) is power-detect enable, smoothing flag, THD threshold,
and analogue/ramp gains `a_gain_r / r_gain_r / a_gain_s / r_gain_s /
max_gain_s`. No host parameter matches any of these fields in type,
unit, or provenance: the host gains are 0.01 dB user trims, the PEQ
data is biquad coefficients, and neither is a per-device analogue
gain. The descriptor layout beyond the stride remains unrecovered, so
this is "no mapping found", not "proven disjoint" — but there is no
positive evidence for any landing here, and the ANC-lab should not
treat w1–w4 as a host-reachable surface.

### 3.5 A2DP latency (`0xE440`) → DSP — **NO MAPPING FOUND (CM4/BT-side by construction)**

The DSP image contains no sample-rate or latency constants at all
(rates appear only as runtime `%d` variables, `anc-audio-interface.md`
§6.1); A2DP sink latency is a CM4 Bluetooth-stack buffering parameter.
Nothing in the DSP consumes it. Host-side only.

### 3.6 Chime volume (`0xE084`) → DSP — **NO MAPPING FOUND (CM4-side)**

Voice prompts/chimes are ROFS assets played on the CM4 audio path;
no DSP0 structure references the 20-byte table or its curve. The
`0xE084` default in the CM4 registry table (§4) confirms CM4
ownership. Host-side (CM4) only.

### 3.7 Leakage (`0x0E13`) & env detect (`0x0E15`) → DSP — **PLAUSIBLE (DSP-originated telemetry)**

These are not stored parameters but live DSP measurements surfaced
through the CM4: the env-detect response carries FF and FB gain
values in 0.01 dB — the same quantities the DSP's ADAP_PT path
maintains as its adaptive gains (§3.2) — and leakage detection is an
ANC-mic measurement only the DSP side can perform. The RACE handlers
are CM4-side and the DSP dispatch opcode is not isolated (§4), so the
grade is PLAUSIBLE, not PROVEN. For the optimization loop these are
read-only observables, not tuning inputs.

### 3.8 PEQ group activation (`0x0900`, `0xE401`/`0xE402`) → DSP — **CM4 bookkeeping (PROVEN); its resolved output IS delivered (PROVEN, §9)**

The audio-path map and subset table are CM4-side registries that
decide *which* coefficient record the CM4 loads/forwards; the DSP
receives coefficients (§3.1), not group indices. No DSP-side group
structure was found. **Update (§9):** the resolution happens at
apply time inside `aud_set_peq_param` (`0x08229A98`) via the
`0xE401` manager (`0x08229784`) and serializer (`0x08229728`), and
the resolved set is pushed to the DSP as **CCNI msgid `0x0052`**
with a 16-byte descriptor staged in shared RAM, keyed by `0xE401` —
so the group tables themselves stay CM4-side, but the delivery they
gate is a real, isolated DSP message.

---

## 4. The CM4 side of the path (how parameters would reach the DSP)

**Proven negatives that bound the answer:**

1. **The DSP never reads NVKEY/NVDM.** Full string scan of the DSP0
   image: zero occurrences of `nvkey`, `NVKEY`, `nvdm`, `NVDM`. All
   host parameters live in CM4 NVDM space; the DSP can only receive
   them from the CM4.
2. **The CM4 never writes the DSP's shared ANC structs.** From
   `cm4-dsp-boundary-cm4side.md` §4: no CM4 app reference to the DSP
   sysram ANC state addresses (`0x04561E7C` etc.) exists; the only
   CM4↔DSP shared RAM the app demonstrably touches is the CCNI window
   `0x0428FC5C–0x0428FD5C`.
3. Therefore **CCNI channel 0 is the only CM4→DSP control path**:
   2-word messages, `msgid = word0 >> 16` (all proven, ibid. §3).
   DSP-side, the AUDIO CCNI callback machinery is at file `0x322F4`
   (`anc-control-path.md` §5). **Correction to the earlier reading
   of the ID space (§9):** the `0x8000–0x8Cxx` range visible in the
   channel-0 handler `0x081DA06C` is the DSP→CM4 *report* family.
   CM4→DSP **sends** use a small message enum (observed
   `0x0002–0x0D35`): one funnel function builds
   `word0 = id << 16 | param16`, `word1 = arg`, and the RX handler
   dispatches the same small IDs (explicit cases incl. `0x0D05`,
   `0x0D07`, `0x0D33–0x0D35`) alongside the `0x8xxx` reports.

**CM4-side readers (this task):** a u32 literal scan of the CM4 app
segment surfaced the firmware's NVDM item registry table (raw offset
`0x15EA38`, 102 entries of `{default-data ptr, key u32, size u32}`),
which contains entries for `0xE084` (20), `0xE401`, `0xE402`, `0xE410`,
`0xE411`, `0xE42B`, `0xE449`, `0xE1E5` (8) and the neighbouring volume
tables `0xE080–0xE085` — i.e. these keys are first-class CM4 audio
configuration items with flash-resident defaults. Two further facts:

* `0xE42C…0xE42F` do **not** appear as registry entries or stock NVDM
  records (searched: absent) — the custom PEQ slots are runtime-created
  items; they *do* appear in the packed u16 factory-reset item list at
  raw `0x15F10C` (`…E42C E42D E42E E42F…`, beside the
  `factory_reset_nvdm_item_list_check` string), so the CM4 knows them
  as erasable user items. The preset/coef records that *do* ship are
  `0xE410`, `0xE42B`, `0xE449` (§3.1).
* `0xE1E0` and `0xE440` have stock NVDM records (§1) but no registry
  table entry found — they are likewise runtime-managed items rather
  than flash-default items. **The exact msgids are now isolated
  (§9): PEQ = `0x0052`, ANC gain/config = `0x0D33`** — both in the
  small send enum, not the `0x8xxx` space (that space is the
  DSP→CM4 report direction).

**Conclusion:** the host controls are **not** a CM4-side post-gain
only. The PEQ surface terminates in a real DSP-side PEQ engine and the
ANC gain surface has a real DSP-side ramped-gain mechanism to land on;
both traverse CM4→CCNI channel 0 on the isolated msgids in §9.
Latency and chime are genuinely CM4-only.

---

## 5. What this defines for the ANC lab / optimization loop

Tuning surface established by this cross-reference (all within the
maintainer's safety bounds already enforced host-side; ANC/PEQ gains
stay inside the documented safe caps):

| Surface | Parameters the loop can sweep | Units | Grade |
|---|---|---|---|
| PEQ (music path, DSP DSO #10) | 10 bands × (freq, gain, Q, type) per rate (44.1/48 kHz), packed Q31/Q30/Q31/+Q30/+Q31 with Q26 master | exact fixed-point shorts | format PROVEN, DSP delivery PROVEN (msgid `0x0052`, §9) |
| ANC trim | ANC gain −6…+3 dB, PassThru gain −6…+6 dB, 0.01 dB steps, live via `0x0E06/0x0F` or persisted via `0xE1E0` | 0.01 dB | delivery PROVEN (msgid `0x0D33`/`0x063F`, §9); landing on DSP ramped gains PLAUSIBLE |
| Observables | env level (u8), FF/FB gain (0.01 dB), wind gain (0.01 dB), leakage seal codes per bud | as §1.6/1.7 | PLAUSIBLE DSP-originated |

Explicitly **not** a tuning surface: the OMIX config tables/codes
(no host path found, §3.3), the w1–w4 HAL descriptors (§3.4), and the
factory calibration keys `0xE1E5`/`0xE1C0` (never written, by design).

## 6. Calibration/tuning-upload candidate mechanism (ANALYSIS ONLY)

The endgame upload path, as evidenced — **analysis only; nothing here
was exercised against hardware, and any future use stays gated by the
maintainer's per-step approval and the project's hard safety rule:**

1. Host computes parameters (PEQ biquads in the §1.5 packing, or ANC
   trims in 0.01 dB) — exactly the `src/lib/peq.ts` /
   `src/lib/dspControls.ts` encoders.
2. Host → CM4 over RACE: live PEQ via `0x0E03`, live ANC gain via
   `0x0E06` subcmd `0x0F`; persistence via NVKEY writes (`0x0A01`) to
   `0xE42C…0xE42F` + group registration in `0xE402` (resolved through
   `0xE401`), or `0xE1E0` bytes 4–7 — dual-bud via relay `0x0D01`,
   with read-back verification (already the host implementation's
   behaviour).
3. CM4 stores/loads the NVDM records (registry-proven items, §4) and
   forwards the live values to DSP0 over CCNI channel 0 (the only
   path, §4) on the isolated msgids: PEQ `0x0052`, ANC `0x0D33`
   (§9).
4. DSP applies: PEQ2 DSO processes the coefficient set; ANC gains are
   applied through the timer-context ramp machinery.
   Factory ANC calibration (`0xE1E5`, `0xE1C0`) is **not** on this
   path and must stay off it: the host controls were verified to
   never write those keys, and the stock `0xE1E5` record is an 8-byte
   factory item, structurally unrelated to the `0xE1E0` user record.

## 7. Emulator wiring — follow-up (not implemented)

`emulator/virtualDevice.ts` already seeds/answers all of §1 and
records the live gain in `liveAncGainDb`, but nothing consumes it:
there is no TS-side DSP audio endpoint with a gain input
(`emulator/dspCore.ts` / `audioBridge.ts` expose none), and the real
DSP path is the Python/Xtensa side (`dsp-emu/dsp_emu`,
`dsp-emu/anc_lab`). Wiring `liveAncGainDb` (and the PEQ coefficient
payloads, currently ack-only in the virtual device) into the ANC lab
model as a post-selection trim in dB is a small, well-defined change
once the lab's gain stage is the agreed landing point — filed as a
follow-up rather than implemented here, because choosing that landing
point is a modelling decision (it must not be wired into the w1–w4
descriptor model, §3.4).

## 8. Open items

1. ~~Per-parameter CCNI msgids (ANC gain, PEQ coef)~~ — **isolated,
   §9** (PEQ `0x0052`; ANC `0x0D33` family). Remaining on this axis:
   the DSP-side consumers — what the DSP's `0x0052` handler does
   with the staged descriptor's second-level pointer, and which
   DSP gain fields the `0x0D33`/`0x063F` six-s16 block lands on
   (§9.5).
2. `PEQ2_PROC` coefficient consumption (Q-format inside DSO #10) →
   decompile DSO #10's `.text` (it is a standalone ELF with sections).
3. `0xE449`'s rateId-3 table and the `0xE410` vs `0xE42B`/`0xE449`
   record roles (preset vs path-specific) → CM4 PEQ manager cluster.
4. Whether the CM4 translates the `0xE1E0` byte-1 selector into OMIX
   states → same cluster as (1); DSP-side correspondence is
   NO MAPPING FOUND regardless (§3.3).

---

## 9. CCNI message map — ANC gain & PEQ isolated (msgid isolation pass)

All addresses are S865 flash XIP (`0x081CA000` base). Every claim
below is from direct disassembly of the stock image this pass; the
functions named were read in full or at every relevant call site.

### 9.1 The send machinery (PROVEN)

Three layers, all CM4-side:

* **Funnel** — fn `0x081D92F8` is the *only* builder of channel-0
  audio messages. It forms `word0 = (r0 << 16) | r1`,
  `word1 = r2`, and calls `ccni_send` (veneer `0x08309870`) with
  event word `0x01020000` (channel 0). A raw BL scan of the whole
  segment finds exactly **one** caller of the funnel.
* **Wrapper** — fn `0x081D9428(id, param, word1, wait_flag)` is that
  caller. It classifies the id into slots of the session state
  struct at `0x14206D78` with per-class in-flight flag bytes at
  `0x1420A264 + 0x108…`, forwards the id **unchanged** to the
  funnel, and if `wait_flag ≠ 0` polls the class flag with a
  millisecond timeout (udiv-by-1000 loop) until the DSP's reply
  clears it. 116 call sites segment-wide.
* **Staging helper** — fn `0x081D96B0(src, len ≤ 0x200, class)`
  memcpy's a bulk payload into the shared sysram window at
  **`0x04258500 + class_offset`** (class 7 → +0x200, 6 → +0x400,
  2 → +0x600, default → +0) and returns that address, which becomes
  the message's word1. It refuses (logs + returns 0) if the class's
  in-flight flag is still set. So bulk data does **not** travel in
  the 2-word message: the message carries a shared-RAM address and
  the DSP reads the block itself.

**ID space (corrects the earlier reading):** CM4→DSP ids are a
small enum — observed sends: `0x02, 0x10, 0x12, 0x13, 0x20–0x25,
0x40–0x42, 0x4B, 0x50, 0x52, 0x54, 0x55, 0x58, 0x70, 0x72, 0x201,
0x301, 0x401, 0x409, 0x501, 0x601, 0x701, 0x704, 0x806, 0x807,
0xC01, 0xC04, 0xD31, 0xD33`. The RX handler `0x081DA06C` dispatches
the same small ids (explicit cases `0x0D05`, `0x0D07`,
`0x0D33–0x0D35` at `0x081DA5A6`, …) **plus** the `0x8000–0x8Cxx`
family, which is therefore the DSP-originated report space, not
the send space. **ELIMINATED:** any ANC/PEQ send in the `0x8xxx`
space; the three direct `ccni_send` users outside the funnel
(`0x082327BC`, `0x08232FB0` — a channel-5 send, `0x082350FC`) for
these two parameters (no path from the ANC/PEQ code reaches them).

### 9.2 PEQ — msgid `0x0052` (PROVEN)

| Field | Value |
|---|---|
| msgid | `0x0052` |
| word0 | `0x0052 << 16 \| param16` — param = caller-supplied phase/context id (the PEQ apply caller's arg) |
| word1 | shared-RAM address returned by the staging helper (`0x04258500` for the class used), pointing at a **16-byte descriptor** |
| descriptor | `{+0: ptr to serialized coefficient block, +4: u16 0xE401 (path-map key), +6: u8 1, +7: u8 phase, +8: u32, +0xC: u8 enable}` — built by `aud_peq_realtime_update` from its ctx struct; `aud_set_peq_param` builds the same shape on its stack |
| senders | `aud_peq_realtime_update` `0x08229930` (site `0x08229A06`); `aud_set_peq_param` `0x08229A98` (sites `0x08229AC4` — word1 = 0, enable/disable-only form — and `0x08229B2C` — full form) |
| wait | `wait_flag = 1` at all three sites (ack-tracked) |
| trigger | **Live, on parameter set.** `aud_set_peq_param` is called from the audio command layer (sites `0x082240DC`, `0x0825832`, `0x0825852`, `0x0825B78`, `0x082A472`); it resolves the active group at apply time via the `0xE401` manager (`0x08229784`) and serializer (`0x08229728`), then chains into `aud_peq_realtime_update` (site `0x08229B72`). Not boot-only; nothing in the path defers to stream start. The log strings in both functions (`PEQ phase:%d enable:%d realtime` / `… nvkey:0x%x`) confirm the realtime-vs-persisted split. |
| coefficient format | The serialized block behind the descriptor pointer is built from the resolved `0xE402` coef record — the §1.5/§3.1 packing (PROVEN format). The descriptor's first word pointing into CM4 heap, and the DSP dereferencing it, is PLAUSIBLE (heap is sysram; the first-level staging is PROVEN). |

The persisted side stays as §3.8 described: NVKEY writes to
`0xE42C…0xE42F` are performed by the PEQ persistence functions
(`0x0822A10C` family); the slots are never named by immediate in
the apply path — resolution goes through `0xE401`/`0xE402`, which
is why no `0xE42C` literal exists anywhere in the image.

### 9.3 ANC gain — msgid `0x0D33` family (PROVEN sends; landing PLAUSIBLE)

The RACE chain, every link disassembled:

1. **Parse** — fn `0x08252064` accepts RACE cmd `0x0E06` and routes
   payload-bearing subcmds `0x0A/0x0B/0x0F` to fn `0x0824D820`.
   Subcmd `0x0F` branch (`0x0824D8F8`): `gain = ldrsh [pkt+0xC]`
   (the int16 0.01 dB value), selector = byte `[pkt+0xE]`; calls
   the apply fn with `(state->ctx, gain)`; the response echoes
   `[status, 0x0F, gain_lo, gain_hi, selector]` — matching §1.1.
2. **Apply** — fn `0x0824D420(ctx, gain)`: gated on a busy byte in
   the DSP-control state struct (`0x1423AF58 + 0xA`; nonzero →
   reject). Stores the gain at `state + 8` (the same field subcmd
   `0x0A` reads back as "current gain"). Then either (streaming
   state `0x40` active) posts queued event `0x6B` carrying
   `{ctx, gain}` via fn `0x0825576C`, or calls fn `0x082FD8AE`
   directly.
3. **Event** — fn `0x082FD8AE(gain, ctx)`: gain `0x7FFF` is a
   no-op sentinel; otherwise fn `0x082FBECC` builds the 0x54-byte
   audio-common event struct (event id **8**, subtype 3, gain as
   s16 at struct `+0x1C`) and dispatches it through the callback
   pointer at `0x14208D18` — the same dispatcher the rest of the
   ANC event family uses.
4. **DSP push** — the `anc_control` apply function `0x082F981C`
   (called 7× from `audio_common_ANC_handler` `0x082FDC7C`)
   collects the current gain set from the ANC context
   (`0x142470A4`) via getter `0x082F83E0` and sends:

| Field | Value |
|---|---|
| msgid | `0x0D33` |
| param (runtime gain) | `0x063F` |
| word1 | pointer to a 12-byte block: **six s16 gain values** for getter indices `{0, 1, 2, 3, 6, 7}` (heap block in shared sysram; sent when the ANC state byte `[ctx+0x1A9] ≠ 1`) |
| sender | fn `0x082F981C`, site `0x082F9BC4`; `wait_flag = 1` |
| trigger | **Live, event-driven**: on the ANC event flow (mode/gain changes, stream RESUME) — not deferred to next boot; if ANC is inactive the gain simply sits in the context (and in the persisted `0xE1E0` record, written by the flash-helper family, not by the gain handler itself) and is included in the next apply. |

Sibling `0x0D33` uses (same family, context for the emulator):
param `0xB000` + word1 = staging-helper address of a **0x1E0-byte
ANC config block** sourced from NVKEY `0xE1E8` (fn `0x082FBF0C`,
site `0x082FBF86`; called from the calibration/init flow
`0x082FF52C`); and the per-item upload loop fn `0x082F8B70`, which
sends five `0xBC`-byte config items with param `0x1000 | item-bits`
and word1 = item block address. Fn `0x082FBBB0` sends the related
msgid `0x0D31` (site `0x082FBC90`) from the same handler flow.

**Grades:** the full CM4 chain and both `0x0D33` payloads —
**PROVEN**. DSP consumption of the family — **PROVEN** at the
protocol level (explicit `0x0D33–0x0D35` case in the CM4 RX
handler; all sends wait for ack). Which DSP-side gain fields the
six s16 values land on — **PLAUSIBLE** (§3.2's ramped-gain
machinery is the only candidate landing; the values are read from
the same ANC context tables the getter exposes, in the DSP's
fixed-point, not in 0.01 dB — the conversion lives in the
`anc_control` context maintenance, not in the send path).

### 9.4 Emulator consequence — CCNI model spec

For the integrated emulator (`emulator/soc.ts` / `dspCore.ts`) so
the optimization loop can drive tuning into the Xtensa core:

1. **Message format:** channel-0 sends are 2 words:
   `word0 = id << 16 | param16`, `word1 = arg`. Implement the id
   space as the small enum (§9.1), *not* `0x8xxx`; reserve
   `0x8000–0x8Cxx` for DSP→CM4 reports.
2. **Ack semantics:** sends with `wait_flag = 1` (all ANC/PEQ
   sends) must complete only when the DSP side posts a reply with
   the same id, clearing the sender's per-class in-flight flag
   (`0x1420A264 + 0x108…` classes: default class for `0x0D33`,
   class of id-range `0x600–0x61F` etc. per the wrapper table);
   the CM4 wait loop times out in ms — the model must reproduce
   the timeout, not block forever (fail-faithful: a DSP that
   never replies must surface as the firmware-visible stall).
3. **Shared staging window:** implement `0x04258500 + {0, 0x200,
   0x400, 0x600}` as DSP-readable shared RAM with the helper's
   rules: ≤ 0x200 bytes per message, one in-flight block per
   class. word1 values in this window are addresses the DSP
   dereferences; word1 values elsewhere in sysram (the
   `0x0D33`/`0x063F` gain block, the `0xBC` item blocks) are
   likewise direct pointers — the DSP model needs read access to
   the whole shared sysram range, not just the CCNI window.
4. **Loop entry points:** to sweep ANC gain, drive msgid
   `0x0D33`, param `0x063F`, word1 → six-s16 block (indices
   0,1,2,3,6,7 of the gain table — the loop must work in the
   firmware's fixed-point gain units, calibrated against the
   0.01 dB host value via the context tables, not assume 0.01 dB
   on the wire). To sweep PEQ, drive msgid `0x0052` with the
   16-byte descriptor staged at `0x04258500`, its first word
   pointing at a coefficient block in the §1.5 packing. Both are
   **live** (no stream restart needed in the model), matching the
   firmware's event-driven apply.
5. **Do not model** the w1–w4 HAL descriptors (§3.4) or the OMIX
   config codes (§3.3) as loop inputs; they are not on this path.

**Status (Task CG, 2026-12-14): IMPLEMENTED** — the model
exists (`emulator/peripherals.ts` model 8, the machine's
CCNI link, the SoC's service points, and the DSP-side
registration-table dispatch in `emulator/dspCore.ts`;
contract and evidence in `emulator/docs/ccni-model.md`,
proof pinned in `emulator/ccni.test.ts`). Two corrections
the implementation evidence makes to this spec:

- Point 2's per-message reply-ack is not what the funnel
  waits on. The funnel's (`0x081D92F8`) actual waits are
  (a) the channel-1 link-state byte: the registration
  function (`0x081D053C`) writes 1 into the channel's
  shared registration word (`0x0428FCDC + 4`), the query
  (sysram `0x040019F8`) reads its low byte, and the funnel
  sends only when it reads 2 or 3 — values no CM4 code
  writes; the DSP-side CCNI driver advances the byte in
  the shared window, and the model performs that
  transition by its observable effect; and (b)
  `ccni_send`'s busy-bit retry (the CM4 block's +0x0C bit
  retires when the DSP side consumes the message). The
  in-flight flags cited in point 2 belong to the wrapper's
  callers, above the funnel layer this model implements.
- Point 3's whole-sysram sharing is implemented scoped:
  the payload/registration window
  (`0x0428FC00–0x0428FE00`) and the staging window
  (`0x04258500–0x04258D00`) are shared with the DSP core;
  the rest of its sysram space stays core-local (recorded
  as unmodelled in the model doc).

### 9.5 The DSP-side consumers (Task AV — PEQ settled, ANC gain dispatch settled, gain leaf narrowed)

The DSP CCNI dispatch is a **registration table**, not a
switch: the registrar at DSP file `0x322F4` (the function
previously characterised as the callback-pool init — it lazily
allocates the 0x600-byte pool at ctx+0x24 on first use) is
called ~100 times by the registration builder at file
`0x31408` with (msgid, handler, class) triples, class ∈ {0,1,2}.
The ctx is the static struct at DSP RAM `0x04557E90`.

* **PEQ `0x0052` — SETTLED.** Registered handler: file
  `0x30068`, class 2. The handler independently confirms the
  §9.4 descriptor format from the DSP side: it reads the
  payload's +4 u16 (the `0xE401` header word), +6 u8, +7 u8
  (phase), +12 u8 (enable) and +13 u8. It does **not**
  dereference the descriptor's coefficient pointer (offset +0)
  itself. On phase == 1 it first calls a RAM framework function
  (0x04684394) with two pointers taken from a global struct
  (0x04557C9C +72/+76) — by its arguments, the staged-block
  activation step (the coefficient block itself reaches the DSP
  through the shared staging documented in §9.4). It then calls
  the apply function at file `0x401A4` with the unpacked fields
  (desc+6, desc+12, desc+13, a code derived from the phase byte
  ∈ {0,1,3,8}, and the `0xE401` word), which writes the PEQ
  control struct at DSP RAM `0x045427D4`: four 12-byte records
  at +0/+12/+24/+36 (fields +0 = desc+6, +5 = desc+13), and on
  the enable path latches the `0xE401` header word at +8. So
  coefficients take effect through the phase-1 activation call
  plus this control-state update, on receipt — live, as §9.4
  inferred from the CM4 side. (The activation call's body is
  RAM-resident framework code, characterised by its arguments
  only.)
* **ANC gain `0x0D33` — dispatch SETTLED, leaf narrowed.**
  Registered handler: file `0x4918C`, class 2 (neighbour
  `0x0D31` → file `0x4CFBC`, class 1). The handler extracts
  bits[15:12] of the message word (EXTUI pos 12, size 4) and
  jumps through a 16-entry table at file `0x9EF00` (11 live
  leaves at files `0x491C8`–`0x493AC`, five slots to the
  default/error body at `0x4959F`). The first leaf (file
  `0x491C8`) bit-routes further — to the function at file
  `0x48034` on one bit, else to the ANC control-state body at
  file `0x49480`, which operates on the ANC control struct at
  DSP RAM `0x04561BD0` (fields +44/+48, +88, +108, +112, +124).
  Which leaf copies the six s16 gain values for param `0x063F`,
  and whether any fixed-point rescaling happens there, is NOT
  pinned: it depends on the DSP-side message-word layout at
  callback time (which delivered field lands in a2/a3), which
  the static trace does not determine. No rescaling was
  observed in any dispatch layer read — the values route
  unchanged as far as traced. Settling observation: trace one
  delivered `0x0D33`/`0x063F` message through the DSP CCNI
  receive path, or execute the handler chain on the booted
  core with a constructed callback frame once that frame's
  layout is pinned.
  **Task CG (2026-12-14) — the execution half of that
  observation has landed.** The builder's own execution
  (registrar stubbed) pins the registered handler pointer
  for `0x0D33` as runtime `0x0805D18C` (file `0x4918C` at
  the +0x08014000 view delta), class 2. Delivered a genuine
  `0x0D33`/`0x063F` message through the modelled CCNI
  (CM4 funnel → dispatch → handler, `emulator/ccni.test.ts`),
  the handler **returns** (621 instructions by single-step
  trace): it extracts the param fields and hands
  (param>>8 = 6, param&0xFF = 0x3F, the gain-block pointer,
  length 12) to its framework apply function at file
  `0x3A9BC` (runtime `0x0804E9BC`). No fixed-point
  rescaling happens in the handler itself, and the handler
  does not copy the six s16 values — it forwards the
  pointer + length, so the values are consumed behind that
  framework function. The PEQ handler's apply path, by
  contrast, is now dynamically shown to be evidence-gated:
  the registered thunk (file `0x30068`) forwards the
  descriptor pointer to its RAM callee at `0x04280884`,
  which executes and returns, and the body that follows
  the thunk begins with the unidentified r=9 density word
  (halfword `0x927D` at runtime `0x08044073`) — the same
  TIE evidence set that gates the DSP boot.
* The queued event `0x6B` consumer (fn `0x0825576C`'s queue) was
  identified but not traced to its handler; the direct path
  (event 8) proves the same endpoint, so this does not gate the
  message map.
* The RACE `0x0E03` parser itself was not disassembled; the PEQ
  apply mechanism and its command-layer callers are proven, the
  last hop from the `0x0E03` frame to `aud_set_peq_param` is
  PLAUSIBLE (caller sites sit in the same command module, in
  per-rate pairs consistent with the §1.5 payload).
* No functions were promoted to byte-identical in this pass
  (ledger delta 0): the traced functions live in census gaps
  (`0x08229930`, `0x08229A98`, `0x082F981C`) or heuristic extents,
  and the message map — this section — was the deliverable. The
  disassembled set (`0x081D92F8`, `0x081D9428`, `0x081D96B0`,
  `0x08229930`, `0x08229A98`, `0x0824D820`, `0x0824D420`,
  `0x082F83E0`, `0x082F8B70`, `0x082F981C`, `0x082FBF0C`,
  `0x082FBECC`, `0x082FD8AE`) is the promotion candidate list for
  the next decomp tranche.

---

## 10. Stream-layer buffer formats — pinned for the audio loop (Task FN)

This section discharges prerequisite 2 of
`docs/audio-optimisation-loop.md` §5: the stream-layer facts the
audio harness (`dsp-emu/audio-loop/`) may rely on, each cited to
its evidence in the tree. Anything the evidence does not pin is
marked **UNPINNED** — the harness treats UNPINNED items as
labelled harness parameters, never as firmware facts. Grades
follow this document's discipline (PROVEN / PLAUSIBLE / UNPINNED).

### 10.1 The AFE register block (harness contract)

| Fact | Value | Grade | Source |
|---|---|---|---|
| Block window | `0xC9010000`–`0xC9012000` | PROVEN | `dsp-emu/docs/peripheral-model.md` §1 (Task CB census: 239 L32R refs, offsets `0x0000`–`0x1638`) |
| Contract | store-and-return, zero-initialised, access-logged; **no completion contract** — no firmware code polls any register for completion | PROVEN | `peripheral-model.md` §1; `anc-audio-interface.md` §1.2 (Task CB entry) |
| Config getter reads | `*(0xC9010000) & 0x3F`; `*(0xC9010400)` (FP use); `(*(0xC9010014) & 0x000F0F0F) + ((*(0xC9010900) & 0xA) << 23)` | PROVEN | `anc-audio-interface.md` §1.2 (Task CB entry), fn `0x0805D92C` |

### 10.2 Stream buffers (the feeder/capture surface)

| Fact | Value | Grade | Source |
|---|---|---|---|
| Stream | hw_vivid_passthru, registration id `0x89` | PROVEN | `anc-audio-interface.md` §1.2 |
| Process entry (fnB) | XIP `0x08067608` (file `0x53608`) | PROVEN | ibid. |
| Stream init (fnA) | XIP `0x08067368` (file `0x53368`) | PROVEN | ibid. |
| Port buffer bases | three pointers in the stream ctx at `ctx+76`, `ctx+80`, `ctx+84`, each plus a shared u16 offset/index at `ctx+126` (getters at RAM `0x0468B854`/`0x0468B864`/`0x0468B874`) | PROVEN | ibid. |
| Port buffer **addresses** | assigned by the stream framework at stream-open; no static address exists | UNPINNED | `anc-audio-interface.md` §2 (locations UNKNOWN, framework-assigned) |
| Sample carriage on the process path | **32-bit words** (`s32i` stores; word-pair copies with `<<1`); MAC16 `mul.ad.ll` accumulates over **16-bit multiply operands** | PROVEN | `anc-audio-interface.md` §1.2, §2 |
| Sample signedness / Q-format of the stored words | — | UNPINNED | `anc-audio-interface.md` §2 ("still UNKNOWN") |
| Inner kernel iteration count | 64 (zero-overhead LOOP over `mul.ad.ll` in the process entry) | PROVEN | `anc-audio-interface.md` §1.2, §6.2 |
| **Period size** (samples per audio period) | 64 is an *inner-kernel* count, **not** a proven period size | UNPINNED | `anc-audio-interface.md` §6.2 (frame/block size UNKNOWN) |
| **Sample rate** | no constant exists in the DSP0 image; rates are CM4/codec-side runtime values | UNPINNED | `anc-audio-interface.md` §6.1 |
| **Channel layout / interleaving** of sample buffers | — (control side is pinned: six device channels, hw indices `{0,1,2,3,6,7}`; which two are the ANC FF/FB mics is not) | UNPINNED | `anc-audio-interface.md` §2 |
| Full-adapt work buffer | DSP RAM `0x04563020`, 38,556 B (`0x969C`), zeroed at init, guard at `0x0456C6C0 + 0x31C`; required-size compare `0x969D` | PROVEN | `anc-audio-interface.md` §2, §7 |
| ANC control structs | A `0x04561E7C`/796 B, B `0x04562E20`, C `0x04562B30`/376 B | PROVEN | `anc-audio-interface.md` §7 |

Harness consequences, stated once: the harness feeder writes
into **constructed** ctx port buffers (the Task AA/DJ labelled
construction: bases at `ctx+76/+80/+84`, offset 0 at `ctx+126`)
because the real addresses are framework-assigned at a
stream-open the harness cannot yet drive (see §10.4). The
harness's sample encoding (float → s32 word) and its working
sample rate (48,000 Hz for corpus/plant arithmetic) are
**harness parameters, labelled as such in every harness
artefact** — they are not pinned firmware facts.

### 10.3 Mode-drive messages (CCNI channel 0)

Pinned in §9 of this document and restated here as the loop's
drive surface: ANC gain = msgid `0x0D33`, param `0x063F`, word1 →
12-byte block of six s16 gains (getter indices `{0,1,2,3,6,7}`,
firmware fixed-point — the 0.01 dB host value is converted on the
CM4, §9.3); PEQ = msgid `0x0052`, word1 → 16-byte descriptor
staged in the shared window at `0x04258500` (§9.2). DSP-side
registered handlers: `0x0D33` → runtime `0x0805D18C` (file
`0x4918C`), class 2; `0x0052` → file `0x30068` thunk (runtime
`0x08044068`), class 2 (§9.5). Host-side sweep caps stand: ANC
trim −6…+3 dB, PassThru trim −6…+6 dB in 0.01 dB steps (§1.1) —
the harness parameterises nothing outside them.

### 10.4 Where the stream path stops (the harness's wall)

Measured on the labelled-assumption track (Task DJ/DK;
`dsp-emu/docs/assumption-track.md`, "Distances"):

- `stream_init` **returns** (value 1) after 278,932 instructions
  from the completed PISPLIT load state — under assumptions A2,
  A3, A5 (A3's result is dead at its site; A5 fires once at the
  vivid site, result not observably consumed).
- The **process entry stops at the A5 wall**: with A4 live the
  MAC word executes, the FE word `0xFE860F` executes under A5
  (identity), and the kernel body's first store (`s32i.n` at XIP
  `0x08067656`) faults on address **1** — the store's base
  register holds the constant 1 the pre-loop `movi` put there,
  and Task AV's store-addressing puzzle stands: no evidence
  supports any address computation A5 could assume. 232
  instructions from the constructed ctx.
- Consequence for the loop: **no firmware audio period completes
  on either track today.** Per-mode signal metrics (§3 of the
  loop spec) that need a captured DAC block are therefore
  BLOCKED at this wall in the harness's run record — named, not
  skipped — until a settling observation (hardware differential
  or vendor TIE reference, per `assumption-track.md`) resolves
  the kernel's store addressing.
