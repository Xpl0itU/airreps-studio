# Native Android experience for the Pro 3 V7 TB buds: route evaluation (Task NG)

Date: 2026-12-29. Scope: research only. No code changed, no package built, nothing flashed.
Subject: S865, Pro 3 V7 TB, AB1571AM, currently on stock TB firmware, paired to a Pixel 7a
running LineageOS 24 (Android 17) with GApps, rooted (Magisk, Zygisk Next, Shamiko).

Question, in the maintainer's words: by "fast pairing" he means the full native experience,
the Android popup plus native management of ANC mode and all settings like on an iPhone,
the way Pixel Buds or Samsung Buds behave.

Claims are labelled proven (source cited), predicted, or unknown.

## Verdict in one paragraph

No single route delivers the full Pixel Buds shape today. FlyEQ delivers ANC, EQ and most
settings today, on stock firmware, with no root, through the Airoha RACE channel, but inside
its own app, widget and Quick Settings tile, with no system popup. LibrePods upstream is
predicted to fail on these buds because it is AACP-only and the TB AACP control surface is
largely unproven; a very new unofficial fork, LibrePods-Universal, adds a RACE path for
TigerBuilder buds and is the only LibrePods-family candidate, untested on S865. Google Fast
Pair can deliver a genuine Play Services popup plus battery UI plus one native ANC toggle,
but only after own-brand registration and paid third-party certification, and our module
cannot ship until the P3 state-home blocker lands. Recommendation: staged pair. Now: FlyEQ
test, then the LibrePods-Universal probe in the same session. Later: GFPS only if the true
system popup is worth the registration and certification path.

## Route 1: LibrePods (AACP client)

Sources: github.com/librepods-org/librepods (README, android/README.md, AndroidManifest.xml),
Google Issue 371713238, local clone and `librepods-aacp-reference.md`.

- Mechanism (proven): three layers. BLE proximity broadcasts (passive battery and ear
  status). AACP over L2CAP PSM 0x1001 (handshake, feature flags 0x4D, notification register
  0x0F, control opcode 0x09) for active control. ATT over L2CAP PSM 0x001F for hearing-aid
  and transparency tuning.
- Features on genuine AirPods, Android (proven, upstream table): listening modes
  Off/ANC/Transparency/Adaptive plus one-bud ANC, battery L/R/case, ear detection,
  conversational awareness, head gestures, rename (re-pair required on Android), press
  configuration, personalised volume. Its popup is its own overlay UI, not the Android
  system popup. Battery inside Android Settings and widgets only with the root system-app
  module. Hearing aid, transparency customisation and multipoint need the VendorID hook
  (root) on top. Find My is not implemented. EQ is not in the upstream stable feature table.
- Requirements (proven): Android 13+. On most devices root plus an LSPosed/Vector module
  scoped to com.android.bluetooth, working around the Fluoride L2CAP flow-control bug.
  Upstream states the fix should reach all devices in Android 17, and Pixel on Android 16
  QPR3 already works rootless for most features. VendorID features always need root.
  Upstream troubleshooting warns that a root-hiding module must not hide the Bluetooth app
  from the hook, which is directly relevant to the Shamiko setup here.
- This phone (predicted): LineageOS 24 is Android 17, so a rootless first try is legitimate.
  Whether LineageOS carries the AOSP fix is unknown until an on-device PSM 0x1001 attempt.
  Root is available as fallback.
- Clone compatibility (the decisive cell): upstream has no documented genuine-Apple
  whitelist for basic features; it speaks AACP to anything answering on PSM 0x1001. But
  local evidence (NG-C, below) shows the TB buds' proven AACP surface is narrow, so upstream
  is predicted to fail or degrade on these buds for protocol reasons, not identity reasons.
  No upstream issue or report covers TigerBuilder buds either way.
- LibrePods-Universal fork (proven as a claim, narrowly tested):
  github.com/ghuyphan/LibrePods-Universal, created 2026-12-19, unofficial, single
  maintainer, low maturity. It keeps the genuine AACP path and adds a rootless Airoha
  RACE/YFY path over RFCOMM, auto-selected when PSM 0x1001 is rejected and the buds
  advertise the Airoha SPP UUID 00000000-0000-0000-0099-aabbccddeeff. AB1571AM (S865) is
  listed; live testing is only on AB1563E. Its TB feature set: battery L/R/case, listening
  modes, ear-detection toggle and state, conversational awareness, adaptive ANC level,
  press and chime settings, device info, and a notification with ANC actions. Explicitly
  not exposed on the TB path: EQ presets, hearing aid, transparency tuning.

### What our buds are proven to answer (NG-C, local evidence)

- Proven in firmware or harness: a live AACP handler exists (MagicPairing hook site proves
  the unknown-opcode path); a recorded session blob at flash 0x0830AE32 carries a 0x0002
  feature list, a battery template (L 98 percent, R 96 percent, case disconnected; live
  patching unproven) and a canned 0x0031 keys response; a dedicated volume-swipe handler
  (control 0x25) at 0x0824FE24; MagicPairing opcodes 0x0030/0x0031/0x0032 proven by executing
  the module under the Unicorn harness and in the Bumble fake-bud suite. Stock alone serves
  a canned 0x0031 with a fixed key.
- Not proven on TB: handshake requirement, 0x004D flags, notification pushes after 0x000F,
  ANC write (control ID 0x0D), ear detection (0x0A), conversational awareness (0x28), rename
  (0x001A), EQ (0x0053). LibrePods' map for those is behaviour-tested only against genuine
  AirPods. Case sounds are proven absent on AACP (YFY setting only). The ATT side channel
  has no TB evidence.
- Task NF's capture (docs/hci-capture-2026-12-29.md) proves stock Android opened no AACP
  channel at all during pairing: no PSM 0x1001, no AACP header in 357 reassembled frames.
- ANC, EQ presets, conversational awareness and in-ear detection are real device settings,
  proven through the RACE/YFY channel Studio already speaks. That is the proven control
  surface, and it is why the RACE-based routes below outrank the AACP route for these buds.

## Route 2: Google Fast Pair (firmware route)

Sources: developers.google.com/nearby/fast-pair (introduction, hearable feature
requirements, Hearable Controls extension, companion apps, model registration,
certification process, FAQ), whisperpair.eu paper, Nordic nRF Connect SDK docs, Google and
Samsung support pages.

- Delivers (proven): initial-pairing half-sheet, account association, subsequent-pairing
  notifications, personalised name, battery notifications (L, R and case levels with
  charging status are mandatory for TWS certification), device details, basic lost-headset
  locate, optional Audio Switch. Crowdsourced offline finding needs the optional Find Hub
  Network extension.
- ANC (proven, and narrower than assumed): the optional Hearable Controls extension
  (v3.1.1, Message Stream group 0x08, Get/Set/Notify ANC state 0x11/0x12/0x13) renders
  exactly one native toggle, the ANC slice, in Device details. Console option name:
  "Support ANC Slice on Fast Pair". It requires Message Stream, which our Fast Pair plan
  scoped out of the first delivery.
- Does not deliver (proven by spec scope): EQ, ear detection, touch customisation,
  multipoint configuration, conversation detection, firmware update itself (only an intent
  to a companion app).
- How Pixel Buds and Galaxy Buds actually do it (proven): a vendor companion app. Pixel
  Buds settings are the Pixel Buds app surfaced as a Settings page on Pixel phones.
  Samsung uses Galaxy Wearable plus per-model plugins, SmartThings for the popup on Galaxy
  phones, and One UI integration only Samsung can ship. GFPS alone replicates neither.
- Model ID reality (proven): business proposal approval first, then a Google Cloud project
  and a Nearby console device; Google issues a 24-bit Model ID and an anti-spoofing key
  pair. Every new console device needs a company name registered with the Bluetooth SIG.
  The registered name must incorporate the registrant's own OEM or brand name; generic
  product names alone are not approved. Certification is Validator self-tests, technical
  approval, then a third-party lab with 3 samples; the partner bears lab and shipping
  costs. Google publishes no console fee; total cost is therefore partly unknown, not zero.
  A clone presenting as "AirPods Pro3" with Apple manufacturer ID 0x004C cannot honestly
  pass: 0x004C is Apple's assigned ID, the name is Apple's brand, and the popup renders the
  registered name and image. The only honest shape is registration under the maintainer's
  own brand, and the popup would then show that name and image.
- Debug and unregistered IDs (proven): an unregistered ID shows nothing; the Seeker looks
  the ID up server-side. A self-registered pending ID shows half-sheets only with debug
  results enabled on the Seeker (Settings, Google, Devices and sharing, Devices, Include
  debug results, with Developer options), and Find Hub additionally needs the account
  allowlisted via the proposal form. Root changes none of this; the gate is Google's
  registry plus a Play Services toggle. With GApps present, his phone behaves as a GMS
  phone for this purpose (predicted for LineageOS specifically; no LineageOS primary
  source exists).
- Our module's status: P1 and P2 are done at gate level. P3 must not ship: the module's
  state is linked into a flash carve slot whose .bss is not writable RAM on hardware
  (RESULTS-KX item 4). The decided home (fw_malloc block, MagicPairing-pattern rediscovery)
  is blocked on one unproven write-footprint bound. No package proposal is made here.
  Task NF settled E4: pairing is passkey-free, User Confirmation, link key type 4, so the
  Fast Pair passkey flow follows the spec's Just Works conditions.

## Route 3: FlyEQ (RACE client)

Sources: github.com/janhurn9400/FlyEQ (README, docs/protocol.md, Android source and
manifest, shared fixtures, releases), repo at 5947c53, latest described release 0.9.24.

- What it does (proven): not EQ-only. Battery L/R/case, noise control
  Off/ANC/Transparency/Adaptive, ANC filter, conversation awareness, low-latency mode,
  wear detection, wind noise and sensitivity, press sensitivity and timing, end-call, head
  tracking. EQ: factory presets, 3-band, 10-band (32 Hz to 16 kHz, plus or minus 12 dB),
  parametric up to 10 bands, four custom slots saved on the buds with read-back, personal
  tuning, preset sharing. Android shape: native Kotlin app, home-screen widget (battery
  plus EQ), Quick Settings tile cycling noise control. No system popup and no Android
  Settings integration.
- Protocol (proven, code-cited): Airoha RACE over Classic RFCOMM/SPP to the Airoha SPP
  UUID above, buds already paired and connected for audio. Not AACP, not BLE GATT on
  Android. FlyCC vendor channel 0x2100: sub-opcode 0x09 device info, 0x0A read all
  settings, 0x0D status pushes, 0x0F set setting (noise control is setting 0x09, values
  1 to 4). Live EQ is RACE 0x0E03 (DSP_REALTIME_PEQ, RAM only). Slot saving uses NVKEY
  commands 0x0A00/0x0A01/0x0A03 restricted to keys 0xEF00 to 0xEF03, 0xEF10 to 0xEF13,
  0xE42C to 0xE42F and 0xE402, with the partner bud written through the 0x0D01 relay, every
  key read back. Settings backing record is NVKEY 0xFB05. Every outgoing frame passes an
  allowlist guard; no firmware update, no flash erase, no RAM writes.
- Requirements (proven): Android 12+, APK from GitHub releases, self-updating with
  checksum and signing verification. Permissions: Nearby devices (BLUETOOTH_CONNECT),
  foreground service for the tile and widget, camera on demand for QR import. No root, no
  location. Nothing in his LineageOS, root or battery-module setup conflicts in code;
  FlyEQ holds no persistent background connection.
- Stock compatibility (proven for the family, predicted for S865 specifically): the README
  states AB1571/AB157x is tested with all features and names the Pro 3 V7 TB as the
  example; the model fixture lists project 865 with EQ, custom EQ, ANC, touch, pressure
  sensitivity, head tracking and ANC balance. Byte-level verification in the repo is
  mostly on S705 (same chip, project 705). No repo issue reports an AB1571AM or S865
  failure. His buds are unflashed, so this route is testable today against stock.
- The maintainer's tweaking question (predicted, from the v5 diff evidence; never
  hardware-tested, since nothing has ever been flashed): .CUSTOM v5 should need no FlyEQ
  tweak and FlyEQ should need no .CUSTOM tweak. The v5 NVDM diff set is exactly
  {3901, F202, F203, FC06}; it touches neither 0xFB05, nor the PEQ keys
  (0xE401/0xE402/0xE410+, 0xEFxx, 0xE42C+), nor the RACE 0x2100 handler. The placed Rust
  ports are behaviour-exact under the gate, with zero diff bytes outside placed spans.
  MagicPairing adds NVKEY 0xFC20 and AACP key opcodes, a different surface. The DID vendor
  correction is an opt-in build flag, not in v5, and FlyEQ does not use the SDP DID record
  for detection anyway; it reads chip identity over RACE (NVKEY 0x1002 must keep its
  AB157 prefix, and 0xFC06 must keep the 865 project field, or FlyEQ drops to read-only or
  experimental mode). Preservation rule for future tranches: do not move the RACE 0x2100
  handler, the 0xFB05 settings layout, the PEQ NVKEY keys, the Airoha SPP SDP record, or
  the 0x1002/0xFC06 identity formats without re-verifying against FlyEQ's allowlist frames.
  One one-way interaction is proven in FlyEQ's protocol notes: the firmware's AACP layer
  is authoritative for the device name and press-hold behaviour, so AACP-side changes can
  supersede FlyEQ-set values, not the reverse.

## Route 4: our own Android AACP client (fallback, scoped)

Only worth building if the probes below show the TB live AACP handler answering the
standard init sequence. The protocol base exists: LibrePods' protocol facts (opcodes and
layouts may be reimplemented; its code is GPL-3.0 and the repo rule is not to copy it into
the fork), the hidden-constructor L2CAP socket approach, and the Bumble fake-bud suite,
which proves only the MagicPairing flows in-process and does not plug into a phone's
Bluetooth stack. First unknowns, in order: does the live handler answer after init; which
control IDs it pushes after 0x000F; whether writes to ANC, ear detection, conversational
awareness, rename and EQ take effect; whether there is a host-DID gate; whether battery
levels are live or the canned template. Until those are probed, every AACP feature beyond
the proven set is inference, and RACE remains the proven fallback.

## Feature matrix

Legend: proven / predicted / unknown / unavailable. "Native" means Android system surface.

| Feature | FlyEQ (stock, today) | LibrePods upstream | LibrePods-Universal | GFPS registered | GFPS debug ID | Own AACP app |
|---|---|---|---|---|---|---|
| Pairing popup | unavailable (own app only) | own overlay popup, proven on genuine | own notification/popup, predicted | native half-sheet, proven | native, debug toggle only, proven | own overlay only |
| Battery L/R/case | proven (family), in app/widget | proven on genuine; TB unknown | proven on AB1563E; S865 unknown | native, proven (certification-mandatory) | same, debug only | unknown (template risk) |
| Battery in Android Settings | unavailable | proven only with root system module, genuine | unavailable | native device details, proven | debug only | unavailable |
| ANC mode switching | proven (family), app + QS tile | proven on genuine; TB predicted fail | proven on AB1563E via RACE | native ANC slice only, proven; needs Message Stream | debug only | unknown |
| EQ | proven (family), best in class | unknown in stable | unavailable on TB path | unavailable | unavailable | unknown |
| Rename | unavailable in app (CLI only) | proven on genuine, re-pair needed | listed, S865 unknown | personalised name only | debug only | unknown |
| Ear detection | wear-detection setting proven; live state via RACE predicted | proven on genuine; TB unknown | listed, S865 unknown | unavailable | unavailable | unknown |
| Conversational awareness | proven (family) setting | proven on genuine; TB unknown | listed, S865 unknown | unavailable | unavailable | unknown |
| Find My / Find Hub | unavailable | unavailable (not implemented) | unavailable | basic locate proven; crowdsourced needs Find Hub extension | allowlist-gated | unavailable |
| Full settings surface | most settings, own app | full, genuine only | partial, RACE set | unavailable (companion app required) | unavailable | unknown |
| Works on stock TB today | yes, predicted for S865 | predicted no | unknown for S865 | no (no module in stock) | no (no module in stock) | no (does not exist) |
| Root needed | no | usually, LSPosed; maybe not on Android 17 | no (claimed) | n/a (firmware route) | n/a | probably, if DID gate exists |

## Recommendation

Staged pair.

Now (no firmware work, both testable against stock today):
1. FlyEQ first. It is the only route proven on this chip family with ANC, EQ and settings
   together, it needs no root, and a failure would be decisive evidence about the RACE
   surface itself.
2. LibrePods-Universal second, same session. It is the only candidate that adds a
   connection popup/notification and the broader RACE settings set in one app. Treat it as
   an experiment: unofficial, days old, S865 untested. Also run the short upstream
   LibrePods probe first inside that step, because its HCI log settles whether the buds
   accept PSM 0x1001 at all, which decides whether Route 4 is ever worth building.

Later (only on an explicit decision): GFPS for the true Play Services popup, under the
maintainer's own brand, accepting the Bluetooth SIG company registration, proposal,
Message Stream scope addition (for the ANC slice) and paid lab certification. It cannot
start shipping until the Fast Pair P3 state-home blocker lands, and it will never show
Apple branding.

## First test, exact steps for the maintainer

Part A, FlyEQ (about 10 minutes):
1. Do not update the buds' firmware in any vendor app.
2. On the phone, pair the buds in Android Settings as usual and play any audio so they are
   connected for sound.
3. Install FlyEQ from its GitHub releases page (github.com/janhurn9400/FlyEQ, latest
   release APK). Grant the Nearby devices permission. No root, no other permission needed
   except camera if you later scan a preset QR.
4. Open FlyEQ. It should find the already-connected buds. Screenshot the main screen.
5. Check the battery numbers for left, right and case against what the buds report
   elsewhere, and note any mismatch.
6. Switch noise control through Off, ANC, Transparency, Adaptive. Confirm each change is
   audible, then close and reopen the app and check the shown mode matches the last one
   you set.
7. Set one custom EQ (for example a small bass lift in the 10-band EQ), save it to slot 1,
   disconnect and reconnect the buds, and check the slot is still there.
8. Add the FlyEQ Quick Settings tile and switch noise control once from the tile.
9. Send back: the main-screen screenshot, the firmware version string the app shows, and
   one line per step above: worked, wrong, or failed, with what you saw.

Part B, LibrePods probe (about 20 minutes, after Part A):
1. Turn on HCI snoop logging (Developer options, Bluetooth HCI snoop log: Enabled (full)),
   then toggle Bluetooth off and on.
2. Install upstream LibrePods from its GitHub releases APK (not the Play build). Grant
   Bluetooth, notifications and display-over-other-apps. Do not enable any Xposed module
   yet.
3. Open it with the buds connected. Screenshot whatever it shows (connected, spinning, or
   an error). Try one ANC switch. Note the result.
4. Uninstall upstream. Install LibrePods-Universal from
   github.com/ghuyphan/LibrePods-Universal (release APK).
5. Open it. Expected on these buds: a banner saying third-party Airoha/TigerBuilder buds
   were detected. Screenshot the device page (chip, firmware, battery).
6. Test: ANC switch through all four modes, take one bud out and check playback pauses,
   rename the buds inside the app and re-pair if it asks.
7. Send back: both apps' screenshots, one line per feature (worked, wrong, failed), and
   the HCI snoop log file (on the phone at /data/misc/bluetooth/logs/btsnoop_hci.log;
   with root, copy it to Downloads and send that copy). The log settles whether the buds
   accept the AACP channel at all, which decides the next step.

Still unproven after both parts: everything about FlyEQ or LibrePods against a
.CUSTOM-flashed pair (nothing has ever been flashed), GFPS on this phone in any form, and
the TB live AACP handler's full extent if Part B step 3 fails.
