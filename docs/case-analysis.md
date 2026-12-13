# The TigerBuilder case — architecture, Apple comparison, and the sound/LED fixes

Scope: TB AirPods Pro 3 V7 (S865, AB1571AM) and Pro 2 V5.3 (S705) vs the retail
Apple Pro 2 / Pro 3 case. Analysis only — nothing run against hardware, nothing
flashed. Evidence detail lives in the two companion reports:
[case-analysis-tb-part.md](case-analysis-tb-part.md) (TB plaintext evidence) and
[case-analysis-apple-part.md](case-analysis-apple-part.md) (retail case evidence).
Confidence grades: **proven** (direct bytes/code) / **strong inference**
(converging indirect evidence) / **unknown**.

Two premise corrections from the Apple-side work, because they change earlier
project notes:

- The `.acsw` bundles on disk are the **buds'** assets, not case assets; the
  retail case firmware rides *inside* the bud OTA as the `CTAB`/`BAPP`/`STFW`
  payloads. The standalone Pro 3 case asset was never downloaded.
- **TMAP files are telemetry event maps, not tone maps.** There is no
  event→sound mapping table in them; the earlier comparison's candidate C7
  premise ("TMAP bplists map events→tones") is invalid and should be dropped.

---

## 1. TB case architecture

**The TB case is essentially a charger, not a computer. [PROVEN]**

- Every one of the 21 corpus FOTA packages (47 files incl. AB1562) contains
  exactly four segments — DSP0, CM4 bud app, NVDM, ROFS — with header target
  `AB1571AM_Earbuds`. Studio's FOTA writer targets only the agent bud and the
  partner bud (0x0D01 relay). **No case firmware image exists anywhere, and
  case firmware is not updatable via any evidenced path. [PROVEN]**
- The bud CM4 (S865/S705) contains **zero** occurrences of the string `case`,
  and no `lid` / `hall` / one-wire / case-protocol strings. The buds detect
  docking purely electrically, through their own charger/PMU block
  (`charger_detect`, `[BM_CHR] Vbus on/off`). There is no bud↔case data
  protocol in evidence. **[PROVEN]**
- The case is not purely passive either: case battery level + charging bit
  and a case firmware *major version* byte reach the host through the bud's
  YFY `CHECK_DEVICE` reply (payload[9..12] and payload[6]; Studio coerces a
  0 version byte to 1). So the case has at least charge/battery-reporting
  hardware; whether it also contains a small fixed-firmware MCU is
  **unknown** from bud-side evidence — what is proven is only that no case
  code ships in any update and the buds contain no case-management code.
- **Sounds:** every sound file in the TB system lives in the **bud's ROFS**
  (35 entries, byte-identical across all AB157x variants). There is **no
  pairing, charging, or lid sound file** — the nearest is
  `YFY_NT_Connect_or_InEar.mp3` (id 0xF2), the connect prompt. ROFS sounds
  can only be played by a bud. The V7 case is advertised with a Find-My
  speaker; if the physical case has one, whatever it plays is generated
  inside the case from case-local assets that exist in no package.
  **[PROVEN for ROFS; STRONG INFERENCE for the case-speaker corollary]**
- **LED:** no LED code or strings exist in bud firmware. FlyCC refers to
  "the case light" as autonomous case behaviour. The LED is driven by
  case-side hardware (charger IC / fixed case controller), not by the buds.
  **[STRONG INFERENCE; the actual TB patterns are UNKNOWN from disk]**
- **Case serial:** none exists in the YFY surface (Studio's "Case/L/R
  serials" line is the BullSuper/Huilian AT stack, a different vendor).
  Any case serial iOS shows for TB is part of the cloned AACP identity
  persona. **[PROVEN / STRONG INFERENCE]**

## 2. The retail Apple case, for contrast

The genuine case is a **four-processor computer**: Nordic nRF (BLE / Find My),
an ST MCU (charging, lid, pairing button), a BAPP board processor (update
bootloader, dual-bank), and Rose (UWB), on a Magnetite-class platform, with
its own signed firmware **version-locked to the bud build** and delivered
OTA → buds → case while docked ("Bud to case update from %s"), then
redistributed by BAPP with signature/hash validation. The case reports its
own version as `Case%d.%04d`. Case models: Pro 3 case = A3122, Pro 2 = A2700.
**[PROVEN from the case TMAP event schemas + CTAB + readable Gen 3 case
firmware, same codebase family]**

Case↔bud on retail is a dedicated **B2P protocol over UART** (PING,
IDENTIFICATION, LED_STATE, coupling check, battery sync — Gen 3 readable;
Pro buds carry the matching `CaseReq` / `CASE_LID_OPEN` machinery). The case
holds its own copies of settings because charging/low-battery sounds must
work with no host connected and the buds possibly removed; the bud is the
case's only path to the host (the case's own radio speaks BLE Find My, not
AACP). There is **no dedicated AACP case channel**: case data rides the
bud's AACP session (battery component 0x08, case identity/version fields).
**[PROVEN Gen 3; STRONG for Pro 2/3]**

### Retail sound triggers (case speaker)

| Trigger | Sound? | Gated by "Charging Case Sounds"? |
|---|---|---|
| Lid open (alone) | **No** | — |
| Lid close | No | — |
| Pairing enter/complete | Yes | No |
| Charging start — cable | Yes | **Yes** |
| Charging start — Qi / watch puck | Yes | **Yes** (case distinguishes all three sources) |
| Low case battery | Yes | Yes (case-tone class) |
| Find My chirp | Yes | **No — explicitly exempt** |
| Bud dock/undock | Unknown | — |

**[STRONG overall — Apple-documented triggers + case TMAP `AccessoryCase.*`
speaker/pairing/charging counters; per-file ls→event naming UNKNOWN]**

### Retail LED behaviour

One tri-colour LED (amber/green/white), per-colour calibrated brightness,
actions Off/On/Blink/Ramp/Dim scheduled in a **prioritised animation queue**.
**[PROVEN for Gen 3 case firmware; STRONG as Pro behaviour]**

| State / event | Retail LED |
|---|---|
| Lid open / pairing events | Brief **battery-based colour show**: green = good/full, amber = low/charging class; shown once per lid session, repeats suppressed |
| Charging (cable/Qi) | **Amber** while charging → **green** when full (classic documented pattern, consistent with all artefacts) |
| Pairing / out-of-box mode | **White blinking** |
| Error | **Amber blinking** |
| Tap on case | Tap-to-wake status LED show |
| Sync to buds | Case sends its LED state to the buds (`B2P_CMD_LED_STATE`) so host/buds stay consistent |

## 3. TB behaviour today, side by side

| Event | Retail | TB |
|---|---|---|
| Lid open | Silent; LED battery-colour show; buds wake | **Pairing/connect sound plays (D1)**; LED pattern unknown |
| Lid close | Silent | Silent (no lid concept in bud firmware) |
| Pairing entry | Case sound + white blinking LED | Connect prompt (same sound as lid-open wake) |
| Charging start | Case chime (if toggle on) | Lumped under the single CASE_CHIME flag (D2) |
| Sounds off | Only charging-class tones stop; pairing + Find My keep working | **Everything stops (D2)** |
| iOS "Charging Case Sounds" | Toggleable | **Greyed out (D3)** |
| LED charge states | Amber charging / green full, case-computed | Case-hardware-driven; patterns not in any file — **unknown** |

## 4. Root causes

### D1 — pairing sound on every lid open

**Root cause [STRONG INFERENCE]: there is no lid gate anywhere in the TB
system.** Lid state is not a bud-firmware concept (no `lid`/`hall` strings,
no state machine); a bud learns "lid opened" only as a charger/VBUS wake
transition, and wake-from-case is the *same* transition as entering the
connectable/discoverable state (`start_air_pair`, seg1 @0x145CCD; the
connect prompt is ROFS id 0xF2 — the platform has no separate pairing
prompt). So the connect/pairing sound fires on every lid open instead of
only on a deliberate pairing entry. Retail avoids this because the *case's
own* lid state machine gates sounds to actual pairing mode.

Competing hypothesis (case-local controller beeping autonomously on its
hall sensor) cannot be excluded from bud bytes, but it is unnecessary to
explain D1 and cannot explain D2 (a bud-side YFY setting turns the sounds
off, which would require a bud→case command path for which there is no
evidence at all). Exact trigger line (wake-connect vs explicit pair entry)
is **unknown** without disassembly of the VP trigger around `start_air_pair`.

Discriminator for a future hardware check (not run): open the lid with both
buds removed — a sound that persists is case-autonomous; one that vanishes
is the bud-played connect prompt.

### D2 — one switch kills all case sounds

**Root cause [PROVEN at the protocol level]: exactly one case-sound flag
exists in the entire TB system** — YFY setting id 23 `CASE_CHIME`, a single
bool in the bud's settings array (Studio `yfy.ts:63, 628–629, 1083`;
ControlsTab "Case Chime" toggle). FlyCC exposes the same single control,
labelled — tellingly — **"Enable Charging Case Sounds"**
(`arsc_strings_main.txt:316`): the vendor borrowed the iOS wording for a
master switch. No second flag exists in the settings array (ids 1–37), the
NVDM items, `vpConfig.bin`, or FlyCC. With one bool in front of every
case-associated prompt, turning it off necessarily silences pairing +
charging together. Retail splits them because the case firmware and AACP
expose separate controls (below). A host app cannot split what the
firmware exposes as one bool — **the fix is firmware-side**.

Corroboration: FlyCC's own help text says the setting takes effect only
after a dock cycle "until the case light turns off" — consistent with the
setting living bud-side and the audible behaviour being coupled to the
dock/wake cycle (which is also the D1 mechanism).

### D3 — iOS "Charging Case Sounds" greyed out

**Root cause [STRONG INFERENCE; TB-side absence PROVEN]:** the toggle is
AACP control command **0x31 "In Case Tone config"** (bool), with **0x40
"In Case Tone Volume"** as companion. Genuine bud firmware persists them
as NVRAM keys `caseTone` / `caseVol` — in one cluster, distinct from
`chimeVol` (control 0x1F, the *buds'* chime volume — a different feature).
A second bearer for the same setting exists in the protocol record:
LibrePods documents the direct packet `12 3A 00 01 00 08 [setting]`
(00=on / 01=off) for speaker cases. iOS enablement, constrained by the
firmware + protocol record, is three-legged:

1. **Model identity** — the host maps the AACP 0x001D model number to a
   speaker-case capability locally (no accessory caps list exists to fake).
   TB presents a Pro 3 identity, so this leg is satisfied.
2. **State push** — after the 0x000F notification registration, genuine
   buds push their current value for every supported control identifier;
   iOS builds its settings UI from that push. **TB never pushes 0x31/0x40**
   — its canned AACP blob carries control state for only 0x17/0x18 — so
   iOS has nothing to attach the toggle to: the classic grey-out shape.
3. **A coupled, communicating case** — bud reports case identity/version
   and battery component 0x08. TB partially satisfies this via its persona
   (fixed template battery packet) — the leg that matters least here.

On the TB side the absence is total: no `12 3A` packet pattern, no 0x31 /
0x40 control-state packets anywhere in the S865/S705 plaintexts (verified
by direct byte search), no AACP handler strings in the bud image at all,
and the only real case-sound control is the proprietary YFY id 23, which
iOS cannot see. The exact iOS gating code is Apple's host-side logic and
is **unknown** from local files; no evidence supports a numeric
case-firmware-version gate.

## 5. The retail-matching plan (borrow list)

| # | Behaviour to match | Class | Status |
|---|---|---|---|
| B1 | Push AACP 0x31 + 0x40 state after 0x000F registration; accept 0x31/0x40 writes with echo; accept the `12 3A` charging-sound packet and keep both bearers in sync; persist in NVKEY | **CODE** (bud AACP patch, MagicPairing-style hook) | **Modelled + tested** in the emulator layer (see §6); **C implementation landed** in the MagicPairing module source as part of the fork's .CUSTOM.v2 build, harness-verified against the model (§7 status) |
| B2 | Split the sound gate: charging-start + low-battery tones governed by the AACP case-tone toggle (0x31); pairing + Find My not governed by it; YFY id 23 remains the vendor master mute | **CODE** (bud VP trigger gating) + YFY semantics documented | **Modelled + tested** (§6); firmware gating is design-only (§7) |
| B3 | Lid open/close never plays a sound; the connect prompt fires only on genuine pairing entry, not on the wake transition | **CODE** (bud wake/VP trigger differentiation around `start_air_pair`) | Design-only (§7); needs VP-trigger disassembly first |
| B4 | Case version byte: report the real case version if the case provides one | NVKEY/reporting | **UNKNOWN** whether the byte is case-read or a bud constant — undecidable from disk (cross-model case-swap discriminator, hardware check) |
| B5 | LED: amber charging / green full, white blink in pairing, battery-colour show on lid events, amber blink on error | **Case-firmware-unreachable** | **Impossible from the bud side**: no LED code in bud firmware, no bud→case control channel, no case firmware to patch, case firmware not updatable. Only a different case hardware revision could change TB LED behaviour |
| B6 | Find My case chirp + case-only BLE advertising | Case-firmware-unreachable | Out of reach for the same reasons as B5; TB's case has no evidenced BLE of its own |
| B7 | Studio: label the existing "Case Chime" toggle honestly as the master switch (it is not the iOS charging-sounds toggle) | YFY-setting (UI copy only) | Ready-to-implement in Studio; cosmetic, changes no behaviour |

What cannot be borrowed at all: the retail case's B2P bud↔case protocol,
its LED animation queue, and its per-source charging detection (cable vs
Qi vs watch puck) all live in case firmware TB does not have and cannot
receive. Behaviour-level parity is achievable for **sounds heard through
the buds and for the iOS settings surface (B1–B3)**; the case's own LED
and speaker behaviour (B5–B6) are hardware-fixed.

## 6. Implemented in the fork's work copy (protocol-surface model + tests)

`emulator/aacpCaseSounds.ts` (+ `aacpCaseSounds.test.ts`, 16 tests, all
passing; emulator suite 103/103, `tsc -b` clean) — a reference model in
the same style as `emulator/magicpairing.ts`, specifying the bud-side
AACP case-sound behaviour the patch must implement:

- Packet builders with exact wire bytes: 0x31 config
  (`04 00 04 00 09 00 31 [01|02] 00 00 00`), 0x40 volume (clamped 0–100),
  and the `12 3A 00 01 00 08 [00|01]` bearer (note its inverted polarity).
- `buildCaseSoundStatePush()` — the post-registration 0x31 + 0x40 push
  whose absence is the D3 mechanism.
- `handleCaseSoundPacket()` — write handling with genuine-style echo, and
  cross-bearer sync (a `12 3A` write updates the 0x31 state and vice
  versa).
- `caseSoundPlays()` — the per-event gate encoding the retail rules and
  the D1/D2 fixes: lid open/close always silent; pairing only in pairing
  mode and never gated by the charging toggle; charging-start/low-battery
  gated by master **and** 0x31; Find My exempt from 0x31. Tests include
  the D1 regression shape (lid-open silent in and out of pairing mode;
  the sound attaches to the pairing-enter event, not the lid) and the D2
  split (0x31 off silences charging/low-battery only; YFY 23 off still
  mutes everything).

This is a model/spec, not shipped firmware behaviour — TB buds do not do
any of this until the §7 patch is built. **Update (Task AK scope
addition):** the §7 B1 patch has since been built from this model into
the fork's custom firmware (.CUSTOM.v2); the model remains the spec,
and the Unicorn harness asserts the C module's wire bytes against it
(`--case-sounds`). Stock TB buds still do none of this.

## 7. Patch design (firmware side)

**Status:** steps 1–3 and 5 are **implemented** in
`decomp/src/magicpairing/magicpairing.c` as part of the fork's
.CUSTOM.v2 build (Task AK scope addition, from the §6 model):
case-tone state in the 0xFC20 record's `reserved[1]`/`pad[0]` bytes
with in-place migration of pre-feature records; the state push
appended on the SendKeys-response send hook
(`mp_aacp_send_0031_hook`), which runs in the post-registration
phase of the AACP session; 0x31/0x40 writes and the `12 3A` bearer
handled in `mp_aacp_handle_ext` (other control identifiers are not
claimed); the Unicorn harness asserts the wire bytes against the
§6 model (`--case-sounds`, part of the custom build's gate).
Step 4 (the B2 audible gating) remains design-only, blocked on the
VP-trigger disassembly as stated there. One reachability caveat
stands: whether stock's AACP dispatcher routes control writes for
unknown identifiers to the module's unknown-opcode hook cannot be
observed from disk; the push path rides a proven send hook.

Against the MagicPairing patch infrastructure (`scripts/magicpairing/`,
hook `mp_aacp_handle_ext` on the AACP unknown-opcode path, NVKEY 0xFC20
record with reserved bytes):

1. **State:** add `case_tone_enabled` (default on) + `case_tone_volume`
   (default 100) to the patch's persistent state (NVKEY 0xFC20 reserved
   bytes, or a sibling NVKEY). Mirror writes to the YFY CASE_CHIME
   semantics as follows: YFY 23 stays the vendor master; the AACP toggle
   is a *separate* flag — do **not** alias them, or D2 is re-created.
2. **Push:** hook the AACP send path (same site class as
   `mp_aacp_send_0031_hook`) so that after the host's 0x000F registration
   the bud's control-state push includes 0x31 and 0x40 with current
   values. This is the D3 fix; risk: the stock push is a recorded genuine
   fragment, so the patch must *append* two control packets in the same
   format rather than regenerate the blob.
3. **Writes:** in `mp_aacp_handle_ext`, handle opcode 0x0009 identifiers
   0x31/0x40 (apply + echo) and the `12 3A`-prefixed packet (apply + keep
   0x31 state in sync), per the emulator model's semantics and tests.
4. **Gating (D2/D1, harder):** the AACP flag only matters if the bud's VP
   trigger consults it per-event. That requires locating the VP trigger
   that selects prompt id 0xF2 on the wake transition (disassembly around
   `start_air_pair`) and (a) suppressing it when the wake is a plain lid
   open rather than a pairing entry, (b) gating any charging-confirmation
   prompt on the 0x31 flag. Until that disassembly is done, B1 alone
   fixes the *iOS surface* (D3) but the *audible* D1/D2 behaviour stays
   stock. Stated plainly: D3 is patch-ready; D1/D2 are patch-designed
   but blocked on one disassembly step; B5/B6 are unreachable.
5. **Verification:** extend the Unicorn harness pattern — emulate the
   AACP handler with a registration + push sequence and assert the
   0x31/0x40 packets and write echoes byte-for-byte against the emulator
   model; keep the safety rule (emulator-only, per-step approval before
   anything approaches real hardware, fixed packages local-only).

## 8. Open items / discriminators (hardware checks, none run)

- Buds-out lid-open test → settles whether the D1 sound is bud-played or
  case-autonomous (would re-route the D1 fix).
- Cross-model case swap (S865 buds in an S705 case) → settles whether the
  case-version byte is case-read or a bud constant (B4).
- Bud UART/log capture during lid open → identifies the exact VP trigger
  selecting prompt 0xF2 (unblocks §7 step 4).
- A genuine-session AACP capture → would confirm the iOS grey-out leg
  weights in §4/D3 (in particular whether iOS also probes the `12 3A`
  bearer directly).
