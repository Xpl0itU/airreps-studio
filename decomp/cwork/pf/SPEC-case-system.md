# SPEC-case-system — the retail Pro 3 case firmware as a system (CTAB / BAPP / STFW)

Task PF Phase 1, worker A. Date: 2026-12-31. Static analysis only; nothing
executed from the archives, nothing uploaded, nothing flashed. Material:
corpus carves `apple-firmware/carved_Pro3_9B47/` (build 9B47, same build as
Phase 0 proved for both new archives) and `carved_Pro2_9B47/` as cross-check.
Payload hashes (SHA-256): CTAB (zip2/corpus copy)
`c59717601d30663c5ea19a27481ef64c12b1615ea83262ca1fa45850f2e992fe`
(6,530,464 B; zip1 copy `1a4c5aa3…8c4f`, differs only in trailing IM4M, PF-P0 §4);
BAPP `9917b117e4cdfdc4062457559a192e6df291d8544cdc88cd02a11feead3cc606`
(102,464 B); STFW `f00db358e4d029b204b764b192a9b59f5efc1c962467eac2b74e8223bad0af42`
(624,192 B). Confidence: **proven** = bytes cited; **inferred** = labelled.
This spec describes behaviour/structures only; no Apple code reproduced
beyond hashes, sizes, tags, short strings and format markers.

Corrections to prior work (`case-analysis-apple-part.md`), from this run:

- §1.2 said CTAB's payload "is packed/encoded" and its segment table is in
  "nibble/varint-style" form. Refined and largely solved in §1 below: the
  table is the FTAB table under a substring-deduplication packing, and its
  decoded values are the bud FTAB's layout values. The payload is **not**
  uniformly encoded: long regions (rkos code, most strings, one full RIFF)
  are stored as literals.
- §1.3's "BAPP and STFW payload heads show the encoded form too" is
  **wrong for the bodies**: BAPP and STFW strings are overwhelmingly clean
  plaintext (e.g. BAPP `Juicebox initializing %s(%d)` at 0x16232 region;
  STFW 3,861 strings ≥6 chars). Only their first word is 0x00000000 before
  the address tables (see §2). The packing documented in §1 is a **CTAB-only**
  property as far as this run established.
- Prior work called STFW "ST case-MCU firmware". STFW's own strings show it
  is a full RTKit application image for the case's ST-side processor
  (RTKit_release string, lid/pairing/charging state machines, B2P, UARP —
  §2.3), not a bare MCU blob. BAPP is the RTKit **BootApp** (bootloader /
  update agent), not the case coordinator application per se (§2.2).

---

## 1. CTAB internal structure — the named blocker, attacked

### 1.1 Verdict

**Partially decoded.** CTAB is a plain FTAB-format bundle (same container
family as the bud FTAB) stored under a **substring-deduplication packing**:
byte substrings that have already occurred earlier in the stream are
deleted from the stored stream and represented by token data carried in
separate binary blobs interleaved in the stream. The segment table's
offsets/lengths refer to the **unpacked** layout. The exact token-blob
format was **not** reversed (see §1.5), so a full mechanical unpack is
still blocked; but the segment map itself is recovered (§1.4) because the
table values that survive as literals are legible and cross-validate.

Ruled out by direct test this run: raw LZVN (a faithful reimplementation
of Apple's `lzvn_decode_base.c` opcode table — jump table and L/M/D
extraction transcribed from the Sleuth Kit port of Apple's source — was
run from every start offset 0–0x2000 and 0x4DB000–0x4DB400; no start
produced >400 B of valid output; decoder verified on a synthetic stream),
LZ4 (min-match 4 cannot delete single bytes; token bytes would interleave
literals — contradicted by contiguous deletions), zstd frame (libzstd
`ZSTD_getFrameContentSize` = error at offsets 0, 0xD, 0x10, 0x38; `zstd -d`
"unsupported format"; no `28 b5 2f fd` magic anywhere), LZFSE (no
`bvx$`/`bvxn`/`bvx1` magic anywhere), zlib (no header; bit-oriented codecs
contradict the long clean literal runs).

### 1.2 Evidence for the dedup-packing model

1. **Table = plain FTAB entries with deletions.** The CTAB segment-table
   stream (Pro 3 from 0x3B, Pro 2 from 0x3D) is a *subsequence* of the
   corresponding plain FTAB header+table byte stream for its first 64
   bytes (Pro 2, tested programmatically), i.e. plain bytes in order with
   deletions only, until the first token blob (at Pro 2 sbd1's entry).
   Entry fields survive as minimal little-endian values with trailing
   zero bytes and repeated substrings deleted (§1.4).
2. **String-table cluster = plain text with previously-seen substrings
   deleted.** The cluster at CTAB 0x4DB340 is the same string cluster as
   bud FTAB `rkof` at 0x24F3A0 (both contain the case-CLI group
   `…pushinfo / CMADeviceClient / rsv_gen / PDR… / antenna / Side /
   Case state / Lid state / FSM state / FSM enable / ODL enable /
   Timestamp latest optical sample / …`). Byte-level diff (difflib,
   scratch `ctab13.py`): every deletion from the plain text is a substring
   that occurs earlier in the plain stream — `C` (of the second
   `DeviceClient`), `en` (`rsv_g`+`en`), the whole repeated string
   `DeviceClient\0`, ` stat`, ` state`, `a` (in `enable`, `Timestamp`,
   `optical`), ` enable\0` (second occurrence), `s` (in `sample`,
   `am_dsp`), the repeated `\0Timestamp latest ` + `sample\0` block, `e`
   (in `Done`). No counterexample found in the aligned window.
3. **Token blobs sit where the plain stream has dense repeats.** Binary
   blobs (19–39 B in the sampled cluster; e.g. CTAB 0x4DB380 area
   `7f fe 84 04 80 fd 01 7e ff 7f fb fc 80 f7 ef ff ff b7 0b`, and a blob
   whose tail reads as u16 pairs `(0x000b,0x0012) (0x03a5,0x000c)
   (0x03bc,0x0014) (0x006b,0x0022)` — plausible (distance,length) token
   values, **inferred**) replace/interleave plain content at repeat-dense
   points: the FTAB header's zero field, sbd1's entry, ls04's entry, the
   ls17/Ldn region, and inside the string cluster. Blob byte values are
   dominated by `07 7f ff 03 3f 37 0f` patterns.
4. **Literal regions are byte-exact.** A complete RIFF/WAVE header parses
   at CTAB 0x4E6780 (`RIFF`, size 97,022 B = bud `ls00` length 0x17AFE,
   `WAVEfmt `). Later `ls**` RIFFs show the packing mid-stream: at
   0x4FA8E1 the header reads `RIFF` + size bytes `70 73 01 57` + `AVEf…`
   — the `W` (0x57) of `WAVE` has been pulled into the size field's top
   byte because the size's own top byte (0x00) and the `W` position were
   consumed by deletions of previously-seen bytes; `ls04`'s RIFF at
   0x5231B5 shows two deletions (`VEfm`). This is the visible signature of
   the same mechanism inside segment data.
5. **Offsets are unpacked-layout offsets.** Pro 3 table: first segment
   `rkos` offset field = 0x280 = exactly the plain FTAB table end
   (0x30 + 37×16). Pro 2: `rkos` offset = 0x310 = 0x30 + 46×16 (its plain
   table end). The CTAB *stream* position of rkos data is ≈0x280 in both
   files only coincidentally ( Pro 2's packed table happens to end there);
   segment data does **not** sit at the table offsets in the packed stream
   (checked: bud `ls00` offset 0x55F034 in CTAB Pro 2 contains packed data,
   not `RIFF`).

### 1.3 CTAB outer header

16 bytes, distinct from FTAB's header: Pro 3
`00 01 00 00 | 00 00 35 58 | 40 00 ff ff | 08 00 00 00`; Pro 2 identical
except field 2 = `00 00 35 2b`. **Proven** as bytes. Interpretation
**inferred**: field 1 = version 0x100 (LE u32 256) or format marker;
field 2 (0x3558 / 0x352B, BE reading) differs per model and does not equal
either file size or the unpacked size (bud FTAB is 8,413,184 B) — role
unknown; field 4 = 8. After the 16-byte header, the packed stream begins
with the plain bundle's bytes starting at plain offset 1 (`11 00 09 ff ff
ff ff…` = FTAB header bytes 1–7), i.e. the plain bundle's first byte
(0x00) is absorbed into the container header. The plain bundle's own
header fields (segment count etc.) follow in packed form; the
`rkosftab` pseudo-entry appears at stream 0x3B (Pro 3) / 0x3D (Pro 2)
with a 1-byte count (0x25 = 37 Pro 3; 0x2E = 46 Pro 2 — matching the bud
FTAB entry counts of the same models, **proven**).

### 1.4 Decoded segment map

Rule used: entry = 4-char tag (first character deletable by the packing)
+ offset (minimal LE, trailing zeros deletable) + length (same), values
referring to the unpacked layout; a token blob may sit between offset and
length (sbd1, ls04). Every entry below was read directly from the CTAB
table stream and equals the same model's bud FTAB value — the case bundle
reuses the bud bundle's fixed-slot layout (bud FTAB segment sizes are
slot-like: Ldn0/Ldn1 = 0x2000, Ldo2/Lho2 = 0x20). **Proven** for the
entries listed with stream offsets (Pro 3 CTAB); the remaining entries
sit inside token-blob regions of the table and are taken from the bud
FTAB table of the same model — **inferred** (same layout, count byte
matches), not independently read.

Pro 3 CTAB (count 37 + trailing `uuid` entry, see note):

| tag | unpacked off | len | read at (stream) |
|---|---|---|---|
| rkos | 0x280 | 0x20C20 | 0x44 |
| aopf | 0x20EA0 | 0xB7F20 | 0x4D (off stored 4 B incl. trailing 00) |
| rtpf | 0xD8DC0 | 0x3A260 | 0x58 (tag stored `tpf`) |
| acib | 0x113020 | 0x1044E0 | 0x61 (tag stored `cib`) |
| phyb | 0x217500 | 0x12200 | 0x6A |
| sbd1 | 0x229700 | 0x182400 | 0x74 (token blob between off and len) |
| sbd2 | 0x0 | 0x0 | 0x92 |
| apmu | 0x3ABB00 | 0x14FC | 0x9A (mid-field 00 deleted: bytes `bb 3a fc 14`) |
| rkof | 0x3ACFFC | 0x26DCA0 | 0xA3 |
| btpw | 0x61AC9C | 0xB07 | 0xAD |
| ls00 | 0x61B7A4 | 0x17AFE | 0xB6 |
| ls01 | 0x6332A4 | 0x17378 | 0xC0 |
| ls02…ls21, dstn | bud FTAB values (0x64A61C…0x7C0E2C) | — | inside token region 0xCA–0x13D |
| Ldn0 | 0x7CF6E0 | 0x2000 | 0x149 (preceding dstn stored `dtn`, fields `2c 0e 7c b4 e8` = bud dstn) |
| Ldn1 | 0x7D16E0 | (0x2000, inferred) | 0x153 (off read; len inside token region) |
| Ldn2…Lho2, lpda region | bud FTAB values | — | token region |
| lpda | 0x804540 | 0x480 | 0x19D (fields `40 45 80 80 04`) |
| bver | 0x8049C0 | not cleanly read (bud: 0x40) | 0x1A6 |
| uuid | — | — | 0x1E4 (extra entry after bver; not in bud FTAB) |

Note on count: pseudo-entry count byte = 37 (Pro 3) equals the bud FTAB
entry count, yet a `uuid` entry follows `bver` in the CTAB table — so
either the count excludes one entry class or `uuid` replaces an entry
whose tag is inside a token region. **Unresolved**, recorded as-is.
Pro 2 CTAB (count 46) shows the same pattern: entries read directly
(rkos 0x310/0x20C20, aopf 0x20F30/0x91B40, rtpf 0xB2A70/0x31260, acib
0xE3CD0/0x1044E0, phyb 0x1E81B0/0x12200, sbd1 0x1FA3B0/0x164F00 with
token blob, apmu 0x35F2B0/0x14FC, rkof 0x3607AC/0x1FDD80, btpw
0x55E52C/0xB07, ls00 0x55F034/0x17AFE, ls01, ls02, ls05–ls10, ls16,
ls17 read; Lpn0/Lpn1 present as in bud FTAB Pro 2; `dstn` stored `dtn`;
`uuid` after `bver`).

### 1.5 Where decoding stalls (precise)

- The **token-blob format is not reversed**: blob length is variable
  (18–39 B sampled), no length prefix or terminator was identified, and
  no standard codec (LZVN/LZ4/zstd/LZFSE/zlib) matches. Without it, the
  packed stream cannot be expanded mechanically, and table entries
  inside blob regions (ls02–ls21 lengths, Ldn1 length, bver length,
  Ldn2–Lho2, the `uuid` entry's fields) cannot be read from CTAB itself.
- Because offsets are unpacked-layout offsets, **packed-stream offsets
  of segments after the first blob cannot be computed** from the table;
  segment contents were therefore analysed only where they are legible
  in the stream (literal regions) — which proved sufficient for §2's
  string evidence but not for disassembly-grade work.
- Next step for a successor (not attempted): the blobs' u16-pair tails
  (§1.2.3) suggest (distance,length) tokens; a decoder could be built by
  aligning the packed stream against a *known* plain bundle — the bud
  FTAB is **not** byte-equal to the case bundle's plain form (case rkof
  differs), so alignment anchors exist only per-segment (ls** WAVs,
  string clusters), not globally.

---

## 2. Case system specification

### 2.1 Component inventory (all proven from strings/headers cited)

| Component | Processor / OS evidence | Role |
|---|---|---|
| CTAB main image (`rkos`+`rkof` in the bundle) | RTKit: `RTKit_release-3514.0.15` (CTAB stream 0x13C33), `RTKitOSPlatform-3431.46.4~000…` (0x154A8 area); `SDK version 9B46` (0x1BD15A area) | Case application processor image: lid FSM, speaker, B2P, UARP client, settings |
| BAPP | RTKit BootApp: `RTKit_release-3514.0.15.release` (0x1617C), `%s BootApp v%d.%d.%d`, `BootApp Service Start`; codename `Juicebox` (`Juicebox initializing %s(%d)`, build tag `b747.release`, HW stages `DVT.EVT.RSV3.P2.DEV2.DEV1.P1.A_MP.A_PRE_DVT`); head = word 0x00000000 then Thumb addresses in 0x2000xxxx RAM (0x20001909, 0x200019F1, 0x200019A1…) — a RAM-loaded RTKit image, no inline SP word | Bootloader / update agent: bank selection, pending-bank validation, QSPI flash, redistribution to STFW et al. |
| STFW | RTKit application: `RTKit_release-3514.0.15` (0x88A7C); head = 0x00000000 then Thumb addresses in 0x08005xxx flash (0x08005109, 0x080051F1, 0x080051A1…); model strings `A3465`, `A3122` (0x88F87 area); codenames `Asgard`, `Ragnarok` (`Asgard | Qi:%u C26:%u | Ragnarok:%u`) | ST-side processor full image: charging/PMU, lid, pairing SM, B2P peer, UARP service, telemetry |
| nRF (BLE/Find My) | Not a payload in this UARP; existence from case TMAP `nrf_platform_daily` + STFW `nrf boot OK` / `NRF pend` strings (§2.4) | BLE / Find My radio, separate image (BLE dual-bank in case flash per TMAP `ble_img0/1`) |
| Rose (UWB) | UARP payload `ROSE` (not analysed here); case flash layout in TMAP (`rose_firm0/1`) | UWB ranging |

### 2.2 Processor/OS notes

- All three case images are RTKit-based (same release train
  `3514.0.15` as each other; CTAB rkos additionally carries the
  platform build string above). This corrects any "bare-metal ST MCU"
  assumption: the ST-side image is an RTKit app with tasks, CLI and
  telemetry.
- PE bounds applied (RESULTS-PE, branch pe-rtkit): RTKit endpoint
  *names* are confirmed bud-side, numeric endpoint ids are **not**
  confirmed, and the Linux crashlog container (`CLHE` + `Cstr`/`Cver`/
  `Cmbx`/`Crg8` sections) was not found in bud segments. Case-side
  check this run: `CLHE`, `Cstr`, `Cver`, `Cmbx`, `CrgA`, `Crg8` are
  **absent from CTAB, BAPP and STFW as plain strings** (and from bud
  FTAB) — consistent with PE; not a new finding. `Crashlog`/`crashlog`
  strings do exist in all three case images (CTAB 0x143C5, BAPP
  0x17555, STFW 0x958F2), i.e. an RTKit crashlog endpoint/service is
  present, but its container format is not evidenced in the clear —
  and CTAB's packing could hide a FourCC in a token region, so absence
  is **proven only for the literal regions**.
- BAPP module list (string at 0x16D33 area): `et.ui.adc.uart.batman.
  locust.fwup.pmu.…bud.awd.charge.ble.audio.log_mgr.cras…` and
  `main.b2p.spmi.inductive.system…` (0x16CC7) — BAPP links B2P, SPMI,
  inductive-charge and PMU services even though it is the bootloader;
  `locust` matches the Gen 3 case platform name in prior work.

### 2.3 Charging and power management

Owner: **STFW** (PMU/charger state machine), with BAPP aware
(`pmu`, `inductive`, `batman` modules) and CTAB's rkof holding a
charge/sound policy layer (`DISCHARGING` states at CTAB 0xA2385;
`charge…Override` at 0xA0C9C).

- Charge-source detection is ST-side and per-source: STFW CLI/state
  strings `[SOST] PMU_CHARGER_DETECTED`, `[SOST] PMU_IN_PRECHARGE`,
  `PMU_IN_PRECHARGE`, `Charger Det %d`, `On Mat: %u` (wireless mat),
  `In Precharge %d`; BAPP detects attach at the USB level: `PDET`,
  `SDET`, `CDPDET`, `USB Connected1/2`, `USB Disconnected…`, `NO ADAM`,
  `VBUS edge %d`, fault flags `vbus1_ov.vbus2_ov.buck1_ov.buck2_ov`
  (BAPP 0x168F4–0x16980). Prior TMAP evidence (case `st_lifetime`:
  `wired_cnt`, `qi_cnt`, `watch_puck_cnt`, `china_puck_cnt`) matches:
  the case distinguishes cable / Qi / watch puck / China puck.
  **Proven** (strings + TMAP schema).
- Battery gauge: STFW hosts the gas-gauge algorithms — `mugello`
  (codename) `GasGaugeTriggerAction`, `InitGGAlgs`, `GGCSC:
  BATT_EVNT_ERR_RANGE`, SoC tracking strings `ggSOC:%d%%`,
  `SOC:…ChgRmATB:%…`, `Set for GGSOC`, `SOC…CuveTrackChange`
  (CTAB rkof region 0xA17E6–0xA2533 mirrors the same gauge vocabulary —
  the CTAB processor runs a second gauge/policy instance for the buds'
  batteries, **inferred**); live values logged as
  `Vbatt:%dmV, Ibatt:%dmA, Tbatt:%dC` (STFW 0x88C0D). CTAB-side gauge
  string `SWGauge` at 0xA1F8C. Bud charge state is aggregated case-side:
  STFW `Buds Charged: %u`, `%s Batt Health recv len %u` (0x891DE area).
- Power states: STFW owns sleep/wake — `Sleep: wake in %d sec`,
  `Sleep in %dms (quiet %dms)`, `ULP.SLEEP.AWAKE` (ULP = ultra-low-power
  state), wake sources enumerated in strings: lid (`Wake from %s,
  li…`), RTC/AOP (`AOP.RTC.Lid %s`), charger, button; BAPP reports
  `Sleep Count: %llu / Wake Count: %llu / Duty Cycle…` (0x17C82).
  Lid state machine (STFW): `LID OPEN`, `LID…EXIT`, `Lid %s: Opened /
  Closed`, `LP Lid clsd TO`, `LP chg src TO` (LP = low-power timeouts),
  plus the CTAB-side `LidFSM` (CTAB 0x4DB37C) and lid constants
  `IN_CASE / LID_CLOS / OPEN` cluster (CTAB 0xD6437, packed form) —
  i.e. lid state is maintained on **both** the ST processor and the
  CTAB main processor. **Proven** as strings; exact state graph is in
  packed/code regions and not extracted.

### 2.4 Pairing / Find My — what the case itself implements

- **Pairing is case-implemented (STFW)**, not relayed: STFW pairing
  state machine strings `PAIRING MODE %s`, `PAIRING SM state: %s`,
  `Pairing start` (in the `…TIMER.EXIT,LID.EXIT,SOC.Pairing start,…`
  event list at 0x8CA56), `UNDO PAIRING`, `pairing state: %s`,
  `Pair stat %s (0x%X)`, button handling `Button Press / Button Hold /
  Case Hw Reset`, `Pairing Hold` (0x90701, 0x8B4D6 areas). CTAB mirrors
  pairing state (`PairStte…`, `prox_pairing…mismatch`, CTAB 0x4C8FDA /
  0x4D6A00 areas) — the main processor tracks pairing for host
  reporting while ST owns the button/lid-driven SM. **Proven** as
  strings; trigger graph not extracted.
- **Find My is case-implemented on the nRF**, with STFW supervising:
  STFW strings `findmy_daily` (telemetry), `nrf boot OK`, `CRC miss %d
  exp…` (nRF image check at boot), `NRF pend` (update pending flags:
  `R1 pend.NRF pend.ST pend.min pend…` at 0x8F7DE); CTAB has a
  `findmy` sound/force string (`…dplay.forcfindmy.short…`, 0x4DB9D4,
  packed region — reading **inferred**). Advertising-state accounting
  (case-only vs case+bud states) is in the case TMAP `findmy_daily`
  (prior work). The case therefore originates Find My advertising and
  sounds itself; the buds/host only configure it. **Proven** (TMAP +
  strings); the nRF image itself is not in this UARP, so its internal
  protocol is out of scope of the local material.

### 2.5 Update mechanics, case-side

Flow (all **proven** from strings/TMAP unless noted): host → buds (UARP
superbinary) → case while docked → BAPP validates and redistributes →
per-processor dual-bank apply.

- CTAB main image is the case-side UARP *client*: strings
  `/apuarplib//UARP…`, `UARPL3Personalization` (personalization = the
  per-asset IM4M difference PF-P0 found), `kUARPStatus…`,
  `FWUP/t/apuarplib` (CTAB 0x4DAA6C–0x4DB080, packed region, readings
  partly **inferred** where garbled). STFW also embeds a UARP service:
  `uarpL4Service`, `REQUEST_UARP.PENDING_APPLY.APPLY…`, `Apply ST in…`,
  `uarpFwup unhdl %u` (STFW 0x8AF68–0x8F690) — i.e. STFW can receive and
  apply its own image over the internal link, with BAPP as boot agent.
- BAPP is the boot/update authority: `BootApp v%d.%d.%d`, bank logic
  strings `active_bank:%u`, `bank0:%u, bank1:%u, pending…`,
  `Bank %u Bootloop…Override`, `Update pending but STFW Bank invalid!`,
  `read pending bank failure`, `Invalid HW version: %d`, erase errors
  (`erase failure`), QSPI manager (`qspiManager.preventNap`, `QSPI
  commands`, `Dis QSPI (0x%x)`) — external flash holds the banks
  (matches TMAP `st_lifetime` layout: `bapp_img0/1`, `stfw_img0/1`,
  `ble_img0/1`, `rose_firm0/1`, AU** set, `crashlog`, `ext_header`).
  STFW mirrors the pending-bank protocol: `Set pend gen to %d`,
  `pend bank %d`, `seq_no:0x%llx`, `bank: %d` (0x8F436 area) — a
  generation/sequence-numbered pending-bank handshake between the
  running image and BAPP. **Proven** as strings.
- Version-locking: (a) bundle level — CTAB/BAPP/STFW ride in the same
  9B47 superbinary with the bud FTAB version tuple (PF-P0 §3); (b)
  case level — BAPP rejects mismatched hardware (`Invalid HW
  version: %d`, HW-stage list `DVT/EVT/…` in its init string) and
  invalid bank metadata; (c) the case reports its own version in the
  `Case%s%d.%04d` format (CTAB 0xD66B3, prior work). No numeric
  case-version gate for host features was found (prior work, stands).

### 2.6 Case communication interfaces (case-side endpoints)

Deep protocol-shape work is worker C's; case-side endpoints found here:

- **B2P (bud↔case)**: present on all three images. CTAB: `B2P UFCON
  FIFO Not Enab…` (0x4DC671 — UFCON is the UART FIFO control register
  name, i.e. B2P runs over a UART peripheral), `B2P TX quue i[s] full`
  [sic, packed], `b2p_uart.cmd.cmd_w_cb`, `b2p_u…SendData` (0x4E0081
  area). STFW: `UART CLI -> B2P in %lums`, `Unhandled B2P err:%d
  tid:%s`, `LCL_B2P appended`, `DMA_TX_stat…` (0x8B926–0x8F101) — B2P
  over UART with DMA, task-id (`tid`) framed. BAPP links a `b2p`
  module (0x16CC7). Gen 3 command set (`B2P_CMD_PING`,
  `B2P_CMD_IDENTIFICATION`, `B2P_CMD_LED_STATE`,
  `B2P_CASE_COUPLING_CHECK`) is prior work, **not** re-proven here for
  Pro 3 (CTAB packed regions may contain them; not legible).
- **Internal buses**: SPMI (BAPP module list — power-management bus to
  the PMU), I2C (STFW CLI `i2c read reg8.bus:e<i2c0|i2c1>`, `I2C
  mailbox fail`; CTAB `Smb…i2cdevi…ClientMux`, `I2CSCMMailbox` —
  SMBus/I2C device clients incl. the gauge), QSPI (external flash,
  BAPP + STFW), SPI flash (`SPI flash…Mfgr`, CTAB 0x14962).
- **Bud contacts**: STFW state list names the bud-facing power
  channels: `L_BUD.R_BUD.L_FUN_5V.R_…` (0x90013 area) — per-bud 5 V
  charge outputs; `buddetect` (`A3465.A3122.buddetect`, 0x88F87);
  inductive/wireless power is a BAPP+STFW function (`inductive`
  module; `On Mat`).
- **Host path**: the case has no AACP of its own (prior work, stands);
  host-visible case data rides the bud AACP session. Case-side, the
  CTAB image holds the settings copies (`caseTone`, `caseVol`,
  `caseInfo`, `caseDtls`, `caseCoup` — prior work in bud rkof; the
  same cluster exists in CTAB's packed rkof, partly legible) and the
  `caseLRTAB` L/R table (CTAB 0x4DC4C0 area, prior work).

### 2.7 Speaker / LED (case-side, brief)

- Speaker is a CTAB/STFW-shared function: CTAB `soundplay` (0x4DB9C6),
  `SpeakerGain`/`EQ48` (0x4DCAFC area, packed), STFW sound-type list
  fragment `…|low_batt|pairs|pairc|pwr|miss|err|fac…` (0x8992C — the
  AU** event-tone names, matching the case TMAP `speaker` event's
  `sound_type` field). LED: STFW `LED cal fail` / `LED cal…` (LED
  calibration is read at wake: `Sleep: wake in %d sec.LED cal fail.`,
  0x88F10), CTAB `TWO_LED` + `LEDState = %d` fragments (0xD6437 area,
  packed) — consistent with prior work's Gen 3 LED model; Pro 3
  animation timings remain inside packed/code regions, **not
  extracted**.

---

## 3. Open items

1. Token-blob format (§1.5) — the one remaining blocker to a mechanical
   CTAB unpack and to reading the table entries inside blob regions
   from CTAB itself (their values are currently inferred from the bud
   FTAB layout).
2. `uuid` entry semantics and the count-byte discrepancy (§1.4 note).
3. CTAB header field 2 (0x3558 / 0x352B) semantics.
4. Whether BAPP/STFW payloads use any packing in non-string regions —
   their strings are clean, but no byte-level diff against a known
   plain form was possible (no plain form exists locally).

Scratch (scripts + outputs): `~/workspace/airreps/pf-scratch/p1a/`
(`ctab*.py`, `lzvn*.py`, `kw.py`, `scope.py` and `.out` files).
