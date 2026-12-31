# SPEC — bud↔case as a pair (PF Phase 1, worker C)

Date: 2026-12-31. Static analysis only; nothing executed from the archives,
nothing uploaded. Sources: bud FTAB segments
(`apple-firmware/ftab_Pro3_9B47/rkof.bin`, 2,546,848 B), case payloads from
the P0 carves (`pf-scratch/zip1_carved/`: `12_CTAB.bin` 6,530,464 B,
`10_BAPP.bin` 102,464 B, `16_STFW.bin` 624,192 B), Gen 3 case image
(`ftab_Gen3_6F21/case.bin`, readable, same codebase family), case/bud TMAPs.
Build 9B47 throughout (P0: both assets are that build; all code bytes
identical to corpus). Prior work built on, not redone:
`case-analysis-apple-part.md` (cited as CA), PA SPECs on branch `pa-apple`,
PE RTKit bounds on branch `pe-rtkit`. Grades: **PROVEN** = bytes/strings/
xrefs read this run or in cited prior work · **STRONG** = converging
indirect evidence · **INFERRED** = labelled interpretation · **UNKNOWN** =
not decidable from disk. Offsets are file offsets in the named file.
No Apple code reproduced beyond hashes, sizes, tags, short strings.

New this run (not in prior work): the Pro 3 **bud** carries a full B2P
stack (§1.1), and **BAPP and STFW are plain-string readable** — prior work
treated both as encoded; their CLI/log strings are in the clear and are
the richest case-side evidence available (CTAB remains encoded; worker A
owns its structure).

## 1. The bud↔case channel

### 1.1 Transport: B2P over UART, present on BOTH sides of Pro 3 [PROVEN]

Bud side (`rkof.bin`):

- `b2p_uart` at 0x250be1, `B2P UFCON FIFO Not Enabled` at 0x250bc6
  (UFCON = UART FIFO control — a hardware UART with FIFO, DMA-backed:
  the adjacent assert block 0x250b2b–0x250baa is the RTKit DMA descriptor
  setup for the same driver region).
- B2P engine error surface at 0x250d8d–0x250e1c: `B2P TX queue is full`,
  `B2P session not enabled`, `B2P not initialized`, `B2P engine busy`,
  `B2P bad argument`, `B2P unknown error: %d(0x%08x)` — a queued,
  session-gated, initialised-engine model: sends fail closed when no
  session is enabled.
- A `B2P Commands` CLI group at 0x256234 (`uart`, `cmd_w_cb`, `quality`,
  `prepend`, `fail` …) — the bud exposes B2P as a diagnosable subsystem.

Case side, same protocol, three independent witnesses:

- CTAB (encoded payload, legible string islands): `B2P UFCON FIFO Not
  Enab…` at 0x4dc66d, `bbuart` at 0x4db75c — the case's main bundle runs
  the same B2P/UART driver. [PROVEN as strings]
- STFW (case ST MCU, plain): `UART CLI -> B2P in %lums` 0x8b926,
  `Unhandled B2P err:%d tid:%s` 0x8de58, `!b2p: %s` 0x8de58 region,
  `b2p reset %d pkts` 0x8d2c6, `%s LCL_B2P appended` 0x8f0d9,
  `opt:e<b2p|hw>(b2p)` 0x8938a (a CLI transport selector: B2P is one of
  two transports the ST firmware can speak). [PROVEN]
- Gen 3 case (readable, CA §5.1): `transport:enum<uart|usb>`, DMA UART
  strings, endpoints `core:enum<case|right|left|b2c|b2b>`. [PROVEN Gen 3]

Shape: **one B2P protocol, UART physical layer, both directions, both
sides implement the same engine** (same error strings, same FIFO/DMA
driver). The `b2c`/`b2b` endpoint naming (Gen 3) says the case is a peer
node on the same fabric the buds use between themselves, not a peripheral
on a private bus. [STRONG for Pro 3: Gen 3 naming + identical Pro 3
driver strings]

### 1.2 Message families

Named commands exist **only in the Gen 3 readable image** (CA §5.1);
Pro 3's command table is inside CTAB's encoded region. Families, with
the Pro-side corroboration that does exist:

| Family | Evidence | Direction | Pro 3 status |
|---|---|---|---|
| PING + protocol-version check | Gen 3 `B2P_CMD_PING`, `…protocol not supported. Received %d` (case.bin 0x54d1e) | either → peer | name not legible in Pro 3 CTAB [UNKNOWN ids] |
| IDENTIFICATION | Gen 3 `B2P_CMD_IDENTIFICATION %d` 0x54d4f | peer → requester | bud holds `caseInfo`/`caseDtls`/`case_sn` (§3) — the data this family carries [STRONG] |
| LOOPBACK | Gen 3 `B2P_CMD_LOOPBACK` 0x54d69 | diagnostic | UNKNOWN |
| LED_STATE | Gen 3 `B2P_CMD_LED_STATE` 0x57782, resent "when bud comms are enabled" | **case → bud** | CTAB `TWO_LED…LEDState = %d` fragment ~0x4d644a [STRONG] |
| COUPLING_CHECK | Gen 3 `B2P_CASE_COUPLING_CHECK_s` / `B2P_RSP_CASE_COUPLING_s` with strict length validation (0x54c43/0x54c90) | bud ↔ case | bud `caseCoup` NVRAM key, 4 literal-pool xrefs (§3) [STRONG] |
| Battery/charging sync | Gen 3 `BUD_MANAGER_SYNC_CHARGING_DATA`, `BUD_MANAGER_EVENT_POLL_SYS_INFO` | case → bud (queued) | STFW ULP status line carries the full case+bud state vector (§4) [PROVEN case-side] |
| Case requests to bud | bud `CaseReq` (rkof 0x24fcee, pool xref 0xb20a8) with values `UNDOCK` / `DOCK` / `DOCK_D` / `SHUTDOWN` (0x24fcf6–0x24fd09) | **case → bud** | [PROVEN bud-side] — the case can ask a docked bud to undock, dock, dock-dead, or shut down |
| Firmware update offer/transfer | §2 | bud → case | [PROVEN both sides] |
| Settings/state push | bud NVRAM `caseTone`/`caseVol`/`caseInfo`/`caseDtls`/`caseFmSt` (§3) must reach the case for offline action (CA §3.1) | bud → case | forwarding write inside encoded CTAB [STRONG] |
| L/R table exchange | CTAB `caseLRTAB` (Pro 3 0x4dc4c0) | case ↔ buds | [PROVEN as string; contents encoded] |

Numeric B2P command ids: **UNKNOWN** for all families on Pro 2/3 (Gen 3
names carry no numbers in strings; PE's bound applies by analogy — named
things confirmed, numeric ids not). Do not invent ids.

### 1.3 Who initiates what

- Case → bud: LED state (push, with retry until bud comms enabled),
  `CaseReq` dock/undock/shutdown requests, charging-data sync,
  coupling-check responses. The case is **not** a passive peripheral:
  it originates requests that change bud power state. [PROVEN/STRONG
  per family above]
- Bud → case: update offers (§2), identification/coupling queries,
  settings writes, PING. [STRONG]
- Session model: B2P sends require an enabled session (bud error
  strings, §1.1); the bud-side activity enum tracks the case as state,
  not events alone: `DOCKED`, `CASE_LID_OPEN`, `COUPLED` in the coarse
  enum at rkof 0x250505+ (PA SPEC-connection-pairing §1a), and
  `CASE_LID_OPEN` (0x250594) has a literal-pool xref at 0x2318d0 — it is
  consumed by code, not just named. [PROVEN]
- Bud-side diagnostic surface mirrors the state machine: `Case Commands`
  CLI (rkof 0x24f4fb, xref 0x21de4) with `batt`, `incase`, and state
  words `undocked / docked / docked_dead / closed / open`
  (0x24f509–0x24f541), plus `Case state` / `Lid state` / FSM-state
  printouts (0x24f3f0+). `docked_dead` = bud docked with a dead battery
  is a first-class state on the bud side. [PROVEN]

## 2. Update flow as a pair

Hop-by-hop, each hop evidenced separately:

1. **Host → buds.** The whole-system UARP superbinary (19 payloads,
   9B47) is the bud asset A3064; the case asset A3122 is a second
   packaging of the *same* superbinary. Both bundles share ONE restore
   identity (`AirPods3,4` / `b788ap` / CPID 8214); the case has no
   restore identity of its own (P0 §2/§5, PROVEN). Therefore the case
   cannot be restored/updated by the host directly — every case byte
   transits the buds.
2. **Buds hold and offer.** Bud `rkof` embeds the UARP L3 accessory
   stack: source paths `…/AudioProductsFWUP/target/apuarplib/uarp/
   UARPL3Accessory.c`, `UARPL3Controller.c`, `UARPL3Personalization.c`
   (0x24e554/0x24e850/0x24f00f), log lines `%s Offered <%u> <Version
   %u.%u.%u.%u> Payloads<%d>` (0x24e62b), `UARPL3Controller_offerSBFile`,
   `UARPL3Controller_offerAsset`, `%s: Asset <%u> offered.` — the bud is
   a UARP **controller** that offers assets onward, not only an
   accessory that receives them. [PROVEN bud-side]
3. **Bud → case offer, case-side acceptance logic.** STFW receives
   offers: `fwupWorker`/`fwup_worker` (0x89d16/0x8b09d), `asset offer:
   %u` (0x8b0b2), `PENDING_OFFER` (0x8afb5), `%s state:%s host:%s in
   assetOffered` (0x8ae47), and a **deny path**: `Deny %s(%u) offer`
   (0x8ae0e). Offer gating is state-based and logged case-side:
   `fwup %sready, chrg:%d lid:%d s:%d%s` (0x8af32) — readiness is a
   function of charging state and lid state; `fwup cancelled %d`
   (0x8af56), `fwup: abort:%d` (0x8f2b8). [PROVEN case-side]
   Version comparison at offer time, both case processors:
   `offer:%d.%d.%d curr:%d.%d.%d %s` (STFW 0x8b294; extended form with
   `pend:` pending version at 0x8ba9c; short form
   `offer:%d.%d curr:%d.%d %s` at STFW 0x8f3c4) — offers are compared
   against current **and pending** versions before acceptance.
   [PROVEN]
4. **Case applies via BAPP, dual-bank everywhere.** BAPP is the case's
   update bootloader/coordinator, and it is *readable*: image metadata
   format at 0x1647b/0x16507 (`header_crc`, `payload_ver[4]`,
   `img_crc`, `img_len`, `gen`, `cert`, `active_bank`, per-image
   `img_state`, `update_avail` bitmask), bank selection at 0x165d1
   (`Img Selection: bank0:%u, bank1:%u, pending bank: %u => State %u …
   stfw_bank:%u`), failure handling `Bank %u Bootloop` (0x165b4),
   `Update pending but STFW Bank invalid!` (0x162b9), `Invalidating
   bank %u:%d` (0x1675c), `Erasing bank %u page %u` (0x16e86). The case
   `fwupdate` TMAP event (CA §1.3) completes the picture: per-component
   statuses (`nrf_status`, `st_status`, `bapp_status`, `r1_status`,
   `magn_status`, `audio_status`), BAPP bootloader error counters
   (`bl_header_sig_errors`, `bl_hash_errors`), dual-bank state fields
   for STFW images, transfer/apply timings, start/end SoC, charge
   source, and interrupt fields (`interrupt_lid`, `interrupt_charge`).
   [PROVEN]
5. **Redistribution inside the case.** Case external flash holds
   dual-bank images for BAPP, STFW, BLE (nRF) and Rose, plus the ten
   AU** audio blobs (case TMAP `st_lifetime` layout, CA §1.3): after
   transfer, BAPP fans the superbinary out to the case's own
   processors. The bud never addresses nRF/ST/Rose in the case
   directly — its peer is the case as one accessory. [PROVEN layout;
   STRONG fan-out order]

**Version-locking.** Bud and case payloads share one UARP version tuple
`(91, 224854062, 4194304, 29)` and one build (9B47); there is no
independently-numbered case release (CA §1.1, PROVEN). Case-side offer
comparison (hop 3) is the enforcement point visible in firmware: an
offer is checked against current/pending before acceptance, and can be
denied. Whether an offer from a *different* build train is always
denied, or accepted as an upgrade/downgrade, is **UNKNOWN** — the deny
log exists, its policy does not.

**Failure/rollback.** Dual-bank with pending-bank selection, CRC +
signature validation before selection, bootloop detection, and bank
invalidation (BAPP strings above) = rollback is **fallback to the
previous bank**, not re-download. [STRONG: all mechanisms named in
BAPP strings + TMAP fields; no execution observed] Interrupts: a case
update can be interrupted by lid or charge events (TMAP
`interrupt_lid`/`interrupt_charge`), and STFW logs cancellation/abort
(hop 3) — an interrupted update leaves the pending bank unselected.
[STRONG] Bud-side session failure handling for a case that stops
responding mid-transfer: **UNKNOWN** (no legible bud string names it).

## 3. Pairing and Find My as a pair

**Where functions live:**

| Function | Bud | Case | Evidence |
|---|---|---|---|
| Host pairing (AACP/BT) | owns it | contributes the trigger | ST MCU owns `button_press_cnt`/`gesture_pairing_cnt` (case TMAP); STFW `Pairing start, intent:%d` 0x8ca63, `Pairing Hold` 0x8b4d6 [PROVEN case-side] |
| Pairing state machine | peer | **runs one of its own** | STFW: `pairing state: %s` 0x8cb0d, `%s pairing criteria met` 0x8cb20, `Pairing done` 0x8cb43, `Pairing TO, HW reset` 0x8cb50 (TO = timeout → hardware reset), `UNDO PAIRING` 0x8cb00, `Pairing undo` 0x8cb65, `SBP: Pair` / `SBP: Pair fail` 0x8ca98/0x8caa2 [PROVEN] |
| Coupling (this case ↔ these buds) | `caseCoup` NVRAM (rkof 0x2427b0; xrefs 0xa393c, 0x16ff8c, 0x175930) | coupling-check responder (Gen 3 structs) + STFW status word `coup_st:%d` in `S1:…` line 0x8c318 | [PROVEN both sides] |
| Find My BLE advertising | when buds present, joint states | **case advertises alone** | case TMAP `findmy_daily`: `case_only_adv_s` vs `case_l_adv_s`/`case_r_adv_s`/`case_l_r_adv_s` (CA §5.2) [PROVEN] |
| Find My sound | — | case speaker, own trigger class | `findmy_daily` sound counters (`bt_finding_sound_cnt`, `ranging_sound_cnt`, `owner_sound_cnt`); STFW tone enum head value `find` (§4) [PROVEN] |
| Find My keys/identity | bud fmns service (PA) | case holds an iCloud identity | STFW `ICLOUD_ID_SET: %svalid` 0x8b99a, `iCloud ID[%u]:%c` 0x8df02 [PROVEN case-side] |
| Case serial | bud relays: `case_sn` (rkof 0x24f34f; xrefs 0x8c7d8, 0x173d6c, 0x175558) | case owns it: STFW `Serial Number: %s`, `Get Serial Number` / `…Complete` (0x78f6d/0x790ce/0x790e0) — a request/response exchange, i.e. the serial is *fetched from the case*, not stored as a bud constant | [PROVEN both sides] |
| UWB ranging | ROSE payload is bud-side in the superbinary | case also holds Rose images (dual-bank `rose_firm0/1` in case flash, CA §1.3) | [PROVEN] |

**Case swap / bud swap.** Coupling is a checked, persistent relation on
both sides (bud NVRAM `caseCoup`, case `coup_st`), and B2P has a
dedicated coupling-check exchange — so a swapped case is *detected* by
protocol, not silently adopted. [STRONG] What the firmware then does
(re-pair flow, host prompt, refusal) is **UNKNOWN** from strings.
Bud-side, `BUD_SWAP_IN_PROGRESS` is a first-class activity state
(PA §1a) — bud swap is handled at the bud↔bud layer; no case-side
string names a bud-swap procedure, only per-bud validity/presence
fields (STFW `CLHRM, L bud valid:%d, R bud valid:%d …` 0x8bfc4).
[UNKNOWN beyond detection]

## 4. Power / charging interaction

- **Who measures:** the case. ST owns charging: STFW state lines carry
  the full vector — `%s ULP %s: Bud: oob:%d, obc_rdy:%d, data_valid:%d,
  chg_st_rdy:%d, bt:%d, ba:%d, my_bud:%d, sbp:%d; Case: pwr:%d, lid:%d,
  ggSoC:%d, uiSoC:%d, fwup:%d, ttr:%d` (0x8ccc5) and the readiness line
  at 0x8cd72 (`30s Met: lid… fwup… bt… pwr… in_case_2_hr:%d`). Two SoC
  values exist case-side: `ggSoC` (fuel-gauge) and `uiSoC` (the value
  shown/reported) — measurement and presentation are separate numbers
  inside the case. [PROVEN]
- **Bud charging from the case is a negotiated boost rail:** `[CHG_MON]
  Idummy Set: Case SoC: %u%%, Buds Charged: %u ILOAD: %u:%u` (0x8a5c1),
  `CurrentBoost(mV) / TargetBoost(mV)` (0x8bfc4), charger states
  `PMU_CHARGER_DETECTED`, `PMU_IN_PRECHARGE` (0x8aa71/0x8aa8d),
  `In Precharge %d`, `Charger Det %d` (0x8a688/0x8a678). The case
  raises/lowers a boost voltage to charge the buds and tracks per-bud
  charged state. [PROVEN case-side]
- **Charge-source discrimination is case-local:** wired / Qi / watch
  puck / china puck counters (case TMAP `st_platform_daily`), puck
  identification machinery in STFW (`Puck ID: Legacy Metal / Phoenix
  MFi / Legacy Plastic / 128 kHz WP / B937 FCS`, `Get Puck ID Phase`,
  0x790fb–0x791e3), `Welcome to Asgard | Qi:%u C26:%u | Ragnarok:%u`
  (0x78aaa). [PROVEN]
- **Who reports to the host:** the bud, relaying. No AACP exists
  case-side; case battery reaches the host as AACP battery component
  **0x08** in the bud's session (LibrePods record + bud TMAP fields,
  CA §5.2), and case identity/version ride the same session
  (`case_product_id`, `case_sw_version`, `case_sn` as bud TMAP fields;
  case formats its own version `Case%s%d.%04d`, CTAB 0x4d66b3).
  [PROVEN]
- **Lid/event signalling:** lid is an ST interrupt
  (`wake_from_lid_count`, `lid_cycle_cnt`, `interrupt_lid`); case-side
  `LidFSM` (CTAB 0x4db37c) and the lid constant cluster `IN_CASE /
  LID_CLOS / OPEN` (CTAB 0x4d6437); STFW logs `LID OPEN` (0x8be3b),
  `lid closed` (0x8c053), `%s recovered %ums after lid close`,
  `%s removed %ums after lid close` (bud-removal timing measured from
  lid close). Bud-side mirror: `CASE_LID_OPEN` activity state (§1.3).
  Path: ST detects → case FSM → B2P → bud state. [PROVEN ends, STRONG
  middle hop]
- **Case speaker power coupling:** the case `speaker` TMAP event logs
  `battery_level`, `start/end_volt_mv`, `start/end_curr_ma` per play —
  sound playback is metered against the case battery by the case
  itself. STFW tone command enum (0x89911):
  `tone:e<find|track|low_batt|pairs|pairc|pwr|miss|err|factory|uf|dt>`
  with `gain:f<-80,0>` — the complete case-local sound trigger set:
  Find My, tracking, low battery, pairing-start, pairing-complete,
  power, missed?, error, factory, update?, double-tap. (Glosses for
  `miss`/`uf` are INFERRED from abbreviations.) This is the case-side
  counterpart of the bud's `caseTone`/`caseVol` NVRAM pair (rkof
  0x230536/0x23053f, xrefs 0x97150 / 0xb99d8+0x175904): the bud stores
  the host-facing setting, the case owns the enumerated sounds it
  gates. [PROVEN enum + keys; STRONG gate linkage per CA §3.1]
- **Long-dwell behaviour:** `bud_in_case_threshold(sec):u32(7200)`
  (STFW 0x896e1) + `in_case_2_hr` in the ULP line — the case changes
  behaviour after a bud sits in-case for 2 h (deep-sleep class).
  [PROVEN parameter; exact behaviour change UNKNOWN]

## 5. Joint-only findings (neither side shows alone)

1. **The case asset is a packaging fiction at the payload level**
   (P0): A3122 and A3064 assets carry the identical superbinary; the
   "case firmware" and "bud firmware" are one signed, version-locked
   deliverable, split only at runtime by BAPP's in-case redistribution.
2. **STFW runs a shadow of the bud's world model:** its status words
   (`S0:… pair:%d, role:%s, oob_mode:%d, utp_conn:%d, conn_cnt:%d …
   msmat_act:%d`, 0x8c2b8; `S1:… coup_st… radio_trn… pair_trn…
   flash_pnd…`, 0x8c318) track bud pairing state, role, UTP connection
   and mismatch activity — the case monitors the buds' link state,
   presumably to time its own advertising/sound/LED behaviour.
   [PROVEN strings; purpose INFERRED]
3. **Update readiness is a three-party condition:** host offers → bud
   offers onward only as UARP controller → case accepts only when its
   own charge/lid state allows (§2 hop 3). A stalled case update can
   be gated at any of the three; the firmware logs exist at all three.
4. **PE bound, pair view:** PE confirmed bud RTKit endpoint *names*
   (`crashlog-ep`, `maag-ep`, `io-ep2`, `mment-ep`) with numeric ids
   unconfirmed, and no `CLHE` container in bud FTAB segments. Pair
   addition: the case TMAP/CMAP are keyed A3122 and shipped *in the
   bud asset* — case crashlogs/telemetry are designed to flow out
   through the bud, consistent with the case having no host path of
   its own. The B2P layer (§1) is a separate, older-style UART
   protocol, not RTKit endpoints; do not conflate the two fabrics.
   [PROVEN shipping fact; flow INFERRED]

## 6. One-sided / not evidenced (named, not filled in)

- Numeric B2P command ids, frame format, CRC: UNKNOWN (encoded CTAB;
  Gen 3 names only).
- Bud-side B2P message *table*: the bud's B2P engine + CLI are proven;
  its command handlers were not enumerated (no legible table in rkof
  strings; would need disassembly).
- Case-swap / bud-swap *consequences*: detection proven, policy UNKNOWN.
- Whether cross-build offers are denied: deny path proven, policy UNKNOWN.
- BAPP↔STFW and BAPP↔nRF internal case buses: only the STFW `opt:e<b2p|hw>`
  selector and BAPP's bank coordination are visible; the internal bus
  protocol is UNKNOWN.
- `magn_status` (Magnetite) has no decoded role beyond a fwupdate
  component status (CA §1.3).

Scratch (strings extracts + xref script output):
`~/workspace/airreps/pf-scratch/p1c/` (`rkof/ctab/bapp/stfw/gen3case
.strings.txt`).
