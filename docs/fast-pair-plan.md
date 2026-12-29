# Fast Pair (Google Fast Pair Service) — implementation plan

**Status: PLAN ONLY (Task JG, 2026-12-28). No code written, nothing
built, nothing flashed.** This document drafts how Google Fast Pair
("nearby pairing") support would be added to our source-built custom
firmware as a proper source module — fully integrated, cleanly
enable/disable, no byte patches and no build-path hacks, under the
standing source-only rule. The architectural precedent is the
MagicPairing module (`decomp/src/magicpairing/`): own directory, own
NVDM record, own placement data, harness battery as the proof gate.

Claim grading used below: **[spec]** = the public GFPS specification
(developers.google.com/nearby/fast-pair); **[sdk]** = google/nearby's
own embedded SDK material; **[tree]** = proven from our decompiled
tree/docs; **[paper]** = the WhisperPair security analysis (IEEE S&P
2026, CVE-2025-36911); **[community]** = community-reported behaviour.

---

## 1. What Fast Pair requires of a provider

### 1.1 The google/nearby material

google/nearby (Apache License 2.0) is a collection: Nearby
Connections, Nearby Presence, and — the part that matters here —
**Nearby for Embedded Systems** (`embedded/`): "a lightweight
implementation of Fast Pair intended for embedded systems" **[sdk]**.
The embedded SDK is C, built around a platform HAL:

- Client API: `nearby_fp_client_Init()`,
  `nearby_fp_client_SetAdvertisement(NEARBY_FP_ADVERTISEMENT_DISCOVERABLE)`,
  etc.
- The port supplies the HAL in `nearby_platform_*.h` (BLE control,
  GATT events, timers, storage, crypto); feature switches live in
  `nearby_config.h`.
- Threading model: single-threaded — all client calls, BLE callbacks
  and timers on one thread or under a mutex.
- Optional mbedtls module implements the SHA-256 / AES-128 HAL and
  the secp256r1 secret generation (`gen_secret`) for platforms
  without a secure element.
- Google's own porting checklist starts with "register a Model Id
  for your device", and ends with self-verification using the Fast
  Pair Validator app.

Two ways to use it (decision in §5.1):

- **Route V (vendor the SDK core):** adopt the SDK's protocol core
  as source in our tree and write the HAL against verified stock
  entry points. Less protocol-misreading risk; more foreign code
  (~10 KB class, plus its crypto unless the HAL maps to stock), and
  every byte of it still has to pass our proof gates.
- **Route N (native implementation):** implement the spec in our
  own module, in the MagicPairing mould, using the SDK and the spec
  as the behavioural reference. The provider state machine is
  genuinely small; the bulk is secp256r1, which we may already have
  on-device (§4.5). Full control of size and of the proof surface.

### 1.2 The GFPS provider surface [spec]

**Advertising** (BLE, service `0xFE2C`):

- *Discoverable* (pairing mode): service data for `0xFE2C` is
  exactly 3 bytes — the 24-bit **Model ID**. The advertisement also
  carries the Tx Power Level data type; the Seeker judges proximity
  from it (the registered TxPower is declared to Google at model
  registration).
- *Not discoverable* (already paired): service data is a frame with
  a flags byte, an **account key filter** (a salted Bloom filter
  over the stored account keys; the salt rotates so passive
  listeners cannot correlate), and optionally battery values. A
  Seeker whose account key matches the filter shows the
  subsequent-pairing popup ("your device", with battery levels).
  There is no Model ID in this frame — reading one out of it is a
  category error.
- Advertising uses a resolvable private address (RPA), rotated at
  least every 15 minutes and on every advertising start.

**GATT** — the Fast Pair Service `0xFE2C` with 128-bit
characteristic UUIDs under the `FE2C123x-8366-4814-8EB0-01DE32100BEA`
base:

| Characteristic | UUID suffix | Properties | Mandatory |
|---|---|---|---|
| Model ID | `…1233` | Read (3-byte uint24) | yes |
| Key-based Pairing | `…1234` | Write + notify | yes |
| Passkey | `…1235` | Write + notify | yes |
| Account Key | `…1236` | Write | yes |
| Additional Data | `…1237` | Write + notify | if naming supported |
| Message Stream PSM | `…1239` | Read (encrypted link) | only for Message Stream |
| Additional Passkey | `…123A` | Read/write/notify | dual-component cases |
| FP Device Action | `…123B` | Write + notify | dual-component cases |

The provider must also expose the **Device Information Service
`0x180A`**; the Seeker uses **Firmware Revision `0x2A26`**. ATT MTU
83 should be used where possible (23 allowed).

**Key-based pairing procedure** [spec]:

1. Seeker sees the discoverable advertisement, looks the Model ID
   up in Google's registry (name, icon, instructions — and the
   model's anti-spoofing **public** key), and shows the popup.
2. On tap, the Seeker connects over BLE, generates an ephemeral
   secp256r1 key pair, and writes the Key-based Pairing request:
   16 bytes AES-encrypted under
   *K* = first 128 bits of SHA-256(ECDH shared-secret x-coordinate),
   optionally followed by its 64-byte public key. The plaintext
   request carries the provider's own current BLE (or identity)
   address in bytes 2–7, flags (incl. "provider shall initiate
   bonding" + the Seeker's BR/EDR address; "notify existing name";
   retroactive account-key), and a random salt.
3. The provider decrypts with its **anti-spoofing private key**,
   verifies the embedded address is its own, and notifies the
   encrypted response (type `0x01`: its public BR/EDR address +
   salt; an extended response `0x02` exists for dual-address/LE
   cases).
4. If bonding needs a passkey, the Passkey characteristic carries
   encrypted passkey blocks both ways (Seeker's, then Provider's)
   so the BR/EDR numeric-comparison value can be checked against
   the BLE channel.
5. The Seeker initiates BR/EDR pairing/bonding to the provider's
   BR/EDR address (or the provider initiates, if flagged).
6. After pairing, the Seeker writes an **Account Key** (encrypted
   under *K*, first byte `0x04`; `0xFF` marks a temporary session
   that must not be stored). The provider persists it in its
   account key list (spec: at least 5 keys, LRU eviction). That key
   is what later powers subsequent pairing and account-key-based
   key-based pairing (Case 2) from any device on the same Google
   account.

**Extensions** [spec]: personalized name (via Additional Data,
AES-CTR + truncated HMAC-SHA256, Data ID `0x01`), battery
notifications (in the not-discoverable frame and device details),
retroactive account-key write, audio switching and hearable
controls (Message Stream), and Find Hub / FMDN — a *separate*
extension (service `0xFEAA`) with its own provisioning and
certification. FMDN and Message Stream are **out of scope** for
this plan's first delivery (§6).

### 1.3 Security requirements are part of the spec, not polish

WhisperPair (CVE-2025-36911) **[paper]** showed that shipping
providers accepted key-based pairing writes while **not in pairing
mode** and skipped checks, letting an attacker in radio range force
pairing and inject account keys into earbuds that were never in
pairing mode. The checks are the security property:

- accept a key-based pairing request **only in pairing mode**
  (Case 1) or against a stored account key (Case 2);
- verify the decrypted address field is the provider's own address
  — a Seeker without the real anti-spoofing public key derives a
  different *K*, so its address field decrypts to noise and a
  correct provider stays silent;
- gate the Account Key write on the completed passkey step for
  bonding-required flows, and never reuse *K* after the pairing
  completes;
- reject replayed/stale requests (fresh salts, per-attempt state).

Our module implements these as stated invariants, and the harness
battery (§6, Phase 1) carries a negative-test group for exactly
these classes. The WhisperPair team's public harness exists as an
external cross-check for later, hardware-side testing.

---

## 2. The model ID problem — stated honestly

Fast Pair identity is **issued by Google, per model**:

- Registration is through a Google Cloud project + the Nearby
  (Device) console: register the device, and Google distributes a
  24-bit **Model ID** and the model's **anti-spoofing key pair**
  (private key: a secp256r1 scalar in [1, n−1], to be persisted on
  every unit of the model, ideally in a secure element) **[spec]**.
- A company name registered with the **Bluetooth SIG** is required
  for a new device in the console **[spec, FAQ]**, and project
  activation takes days. The full partner flow adds a business
  proposal, self-tests with the Validator app, and — before the
  model's anti-spoofing **public key is published** to Seekers via
  Google's API — certification (self-test results + a third-party
  lab) **[paper][spec]**.
- Airoha is one of Google's named Fast Pair system-integrator/SoC
  partners **[spec]** — the silicon vendor has a Fast Pair program;
  that does not transfer any rights or identity to a firmware built
  on TB clone hardware.

What each route actually gets us:

| Route | Popup on consumer Android | Key-based pairing | Account-key sync / subsequent pairing | Find Hub |
|---|---|---|---|---|
| **A. Register our own model** (maintainer's own product identity) and certify | Yes, after certification publishes the public key | Yes | Yes | Only via the separate FMDN extension + its certification |
| **A′. Registered but not (yet) certified** | Not reliably — the Seeker cannot fetch the anti-spoofing public key until certification, so initial pairing cannot complete as designed | Blocked at the same step | No | No |
| **B. Debug model ID** (development programme; Google unlocks an account for debug-model devices after registration + proposal form) **[community]** | Only on phones whose Google account is accept-listed / debug-enabled | Yes, for those test phones | Test-scope only | No |
| **C. Self-chosen unregistered ID** | No. No registry entry → no name/icon, no public key → the Seeker ignores it as a Fast Pair device | No | No | No |
| **D. Borrowed ID + extracted anti-spoofing key** (what clone firmware in the wild does) **[community]** | Yes — by impersonating the donor model | Yes — as the donor model | Bound to the donor model's identity; the donor's real users and ours collide in one identity | No |

Route D is excluded outright: it is another vendor's identity and
extracted secret, it pollutes that model's account-key semantics,
and it is not a lawful basis for a feature we ship. Route C is a
dead end functionally (the module would be present but invisible).
**The realistic plan is A as the goal, B as the development
vehicle**: build and prove the module against debug model IDs and
test phones, and let the maintainer decide whether to pursue full
registration + certification under his own product identity
(§8, Q1). Until that decision lands, no phase of this plan promises
a popup on a stock consumer phone.

One more honesty note: the anti-spoofing private key is a
**per-model** secret that ships inside every unit. Without a secure
element it is extractable from any unit's flash — Google's own spec
says exactly this. Our handling (§5.3) keeps it out of the public
repo, but cannot make it un-extractable from a flashed device; that
is inherent to GFPS on this hardware, not a defect of our design.

---

## 3. Scope of the first delivery

In scope: discoverable + not-discoverable advertising, the four
mandatory GATT characteristics, key-based pairing (Cases 1 and 2),
passkey flow, account key list with LRU, personalized name
(Additional Data), battery values in the not-discoverable frame,
the clean toggle (§5.4). Out of scope: FMDN/Find Hub, Message
Stream (audio switching, hearable controls), LE Audio variants,
Additional Passkey / FP Device Action (revisit if the TWS evidence
in §4.7 demands them).

---

## 4. Our firmware's surface — evidence map

### 4.1 Advertising path [tree]

- The stock BLE advertising payload lives in a known RAM buffer
  per model — `BLE_ADV_PAYLOAD_BUF_ADDR` (S865 `0x14208183`,
  S705 `0x14208513`, S605 `0x14207F13`;
  `decomp/src/magicpairing/airoha_targets.h`) — and our
  MagicPairing module already runs on the stock advertising
  cadence: `mp_ble_adv_encrypt` is branch-hooked from a stock site
  per model (`decomp/src/magicpairing/targets.json`), rewrites the
  payload buffer, rotates the RPA with `fw_ble_set_rand_addr`, and
  counts rotations in `adv_ticks` (256 ticks per rotation).
- A verified stock advertisement builder also exists on the DSP
  side (docs/firmware-analysis.md): it composes the Apple
  proximity-pairing advertisement from canned templates (company
  `0x004C`) and **switches construction on state flags** — i.e.
  advertising content that changes with device state is already
  how this firmware works.
- **E1 — RESOLVED (Phase 0, Task JL; detail in
  `decomp/cwork/RESULTS-JL.md` §E1): design lands on option (a),
  a second concurrent advertising set.** The CM4 adv-buffer
  writers are the converted cluster `fn_0825f67c` /
  `fn_0825f724` / `fn_0825f750` (S865): `fn_0825f750` writes the
  same three status bytes into three buffers at
  `0x14208183` / `+0x1F` / `+0x34` — consistent with
  adv-data / scan-response / staging copies, so a scan-response
  channel (option b) also has a concrete staging buffer. The
  `mp_ble_adv_encrypt` hook site sits at the tail of
  `fn_0825f724`, the cadence function. A real multi-set facility
  exists in the GAP layer: `bt_gap_le_allocate_adv_set` /
  `bt_gap_le_free_adv_set` / `bt_gap_le_clear_adv_set` sit beside
  the legacy `bt_gap_le_set_advertising_single` path the Apple
  payload uses; the allocator is stock record `fn_08274788`
  (598 B), which allocates a 624-byte per-set context from a
  heap pool against a handle bitmap in the GAP context, and it
  is called from converted app-layer code (`fn_08274a30`), so it
  is reachable from module-level code. **Named sub-risk carried
  into Phase 1 (a P1 gate, not an assumption):** the LC's true
  concurrent-set capacity on this build is unmeasured, and
  whether the stock app ever exercises a second set is unproven;
  P1 proves a second set on the emulator before the design
  relies on it. Fallbacks if capacity is 1: option (b) via the
  staging buffer above, then option (c).

### 4.2 GATT [tree]

- Stock firmware **does** run a BLE GATT server: the Airoha
  RACE-over-GATT service (`5052494d-2dab-0341-6972-6f6861424c45`,
  TX/RX characteristics; `src/lib/transport.ts`, verified live on
  AB1571AM) and a **Device Information Service `0x180A`** exposing
  at least `0x2A24` (Model Number) and `0x2A50` (PnP ID)
  (`src/lib/bluetrum.ts` reads them from real buds).
- There is **no Fast Pair service in stock**: no `0xFE2C` service
  or characteristic exists anywhere in the tree (the single
  `0xFE2CE6E0` hit is a hash round constant in a converted app
  function, `decomp/src/app/0823/app_fn_0823b1f4.c` — not the
  UUID).
- **E2 — RESOLVED (Phase 0, Task JL; detail in
  `decomp/cwork/RESULTS-JL.md` §E2): both halves exist, and the
  dynamic route is real, so the plan does NOT stop.** Service
  *definitions* are static flash tables (per-service descriptor +
  characteristic records in rodata; the DIS table is decoded in
  full in RESULTS-JL §E3, and GAP/GATT/Battery service material
  sits in the same region around `0x08310190`–`0x08310370`), with
  attribute handles pre-assigned in the tables. But the GATTS
  manager is a runtime system on top of them: converted record
  `bt_gatts_service_get_attribute_value` @`0x082065c0` (name
  proven from its own literal pool) is a message dispatch over a
  runtime-built service-node array — message `0x1000000a`
  **registers** a service by copying the caller's descriptor
  into a free slot of the RAM slot table at `0x14232566`
  (9 slots × 12 B), and message `0x1000000d` **unregisters**
  (match handle, clear the slot). What a new `0xFE2C` service
  requires under this model: (i) a service definition table in
  the FP module's own source form (stock-format descriptor +
  characteristic records), (ii) its own block of attribute
  handles (stock handles are pre-assigned — DIS occupies
  `0x62`–`0x72`; the full stock handle map is censused in
  Phase 1/2 to allocate a collision-free range), (iii)
  enrollment via the stack's own register operation at module
  init, (iv) characteristic value handling via the
  type-descriptor mechanism the walker uses. **Toggle truth:**
  because enrollment is a runtime operation with a matching
  unregister, §5.4's "service not registered when disabled" can
  be literally true. **Named sub-risk carried into Phase 1:**
  whether any stock service ever unregisters at runtime (vs
  init-only) is unproven, and whether the module can post the
  GATTS register message from its hook context is a Phase 1
  integration proof, not a Phase 0 fact. No stock records need
  converting for the static-table route, because that route is
  not the one being taken.
- **E3 — RESOLVED (Phase 0, Task JL): stock DIS DOES expose
  Firmware Revision `0x2A26`.** The full stock DIS set is nine
  characteristics (`0x2A23` System ID, `0x2A24` Model, `0x2A25`
  Serial, `0x2A26` Firmware Revision, `0x2A27` Hardware Revision,
  `0x2A28` Software Revision, `0x2A29` Manufacturer, `0x2A2A`
  IEEE cert, `0x2A50` PnP ID) at pre-assigned value handles
  `0x62`–`0x72` (even), decoded from the static tables at
  `0x08310240`–`0x08310370` (S865). Our app code reading only
  `0x2A24`/`0x2A50` was an app-side subset, not a firmware
  limit. Phase 2 does not need to add `0x2A26`.

### 4.3 Pairing and bonding hooks [tree]

- MagicPairing already hooks the Classic side:
  `bt_gap_get_link_key` (`ADDR_ORIG_GET_LINK_KEY` per target) with
  dynamic link-key injection, and the AACP unknown-opcode path.
  Fast Pair's post-handshake BR/EDR bonding lands on this same
  stack; the provider side mostly has to *accept* bonding and
  supply the passkey comparison.
- **E4 — OPEN (Phase 0, Task JL; named unknown, carried as a
  Phase 2 input, not a Phase 1 blocker).** The BR/EDR GAP auth
  surface in the image's name tables is exactly four functions —
  `bt_gap_auth_param`, `bt_gap_cancel_auth`,
  `bt_gap_send_auth_operation`, `bt_gap_write_stored_link_key` —
  and there is **no "passkey" string anywhere in the entire raw
  image** (whole-image ASCII census: zero hits), nor any
  user-confirm / IO-capability / simple-pairing event names. So
  no passkey-specific named entry exists; if a passkey value
  ever surfaces it must ride inside the generic
  `bt_gap_auth_param` event struct — and whether it does, and
  whether this build enables SSP passkey entry at all vs
  Just-Works-only (the buds have no display/keyboard; IO
  capability is plausibly NoInputNoOutput), is not determinable
  from held static evidence. **Settling observation:** an
  HCI-level capture of a real stock-bud↔phone pairing showing
  whether a passkey-carrying auth event occurs — via the Bumble
  host route (the vehicle evaluated in the Bumble research
  report, 2026-12-28) or the refined parity harvest when the
  maintainer's pair arrives; alternatively, driving the GAP auth
  path in the emulator if the connection lifecycle becomes
  drivable (currently behind the accepted idle unknown). If the
  stack proves Just-Works-only, the FP Passkey characteristic
  flow follows the spec's conditions for that case — Phase 2
  decides with the capture in hand.
  - **E4 capture checklist (added 2026-12-28, Task KG-2, from the
    Linux kernel survey).** A standards-following host/controller
    split surfaces passkey entry as *dedicated* HCI events, never as
    a field inside a generic auth struct: `HCI_EV_USER_PASSKEY_REQUEST`
    (0x34) and `HCI_EV_USER_PASSKEY_NOTIFY` (0x3b), with dedicated
    reply commands (`HCI_OP_USER_PASSKEY_REPLY` / `_NEG_REPLY`); the
    notify event carries the passkey value plus a digit-entry counter
    incremented per keypress (reference: Linux `net/bluetooth/
    hci_event.c`, handlers at :6173/:6184, counter at :6226-6248;
    surfaced to userspace via mgmt). So on the settling capture,
    look for exactly: event codes 0x34/0x3b, and a notify stream
    whose entry counter advances digit by digit. Their absence on a
    capture that otherwise shows a complete stock pairing is positive
    evidence for the recorded prior: **this stock build is
    Just-Works / numeric-comparison only** (no passkey-entry surface
    exists for a value to ride in on, generic struct or otherwise).
    The prior does not settle E4 — in the buds, controller and host
    are one firmware, so there may be no HCI boundary to capture —
    and the settling observation is unchanged (a real-pair capture
    via the Bumble host route or the refined harvest).
  - **E4 settling observation — made (2026-12-29, Task NF).** The
    maintainer's phone-side HCI capture of the real first pairing of
    his Pro 3 V7 TB pair (full note:
    `docs/hci-capture-2026-12-29.md`): the buds declare IO capability
    **NoInputNoOutput**; the association ran as User Confirmation
    (event 0x33) and produced an **unauthenticated P-192**
    combination key (Link Key Notification type 4 — Secure
    Connections not used); event codes 0x34/0x35/0x3B and the
    passkey reply commands are **entirely absent**. A real first
    pairing is therefore passkey-free: no passkey value surfaces at
    HCI for a Fast Pair implementation to consume, and with
    NoInputNoOutput declared the Passkey Entry model is not
    selectable for this peer. E4 is settled on the design question —
    the FP Passkey characteristic flow follows the spec's
    Just-Works conditions. The buds' internal `bt_gap_auth_param`
    surface remains unobservable from outside (no HCI boundary
    inside the buds) and is no longer load-bearing.
- Pairing-mode state: the buds' Apple popup machinery is gated by
  stock state (the popup/NVKEY `0xFB03` behaviour and the popup
  feature functions in the custom build's change set,
  docs/ultra-delta-catalogue.md §3.2). The FP module needs the
  same predicate — "in pairing mode" — both for the discoverable
  advertisement and for the §1.3 security invariant. Reusing the
  stock predicate (rather than inventing a parallel one) is a
  design requirement; identifying its CM4 form is part of E1/E4.

### 4.4 NVDM storage [tree]

- Precedent: MagicPairing's record at NVKEY `0xFC20` (100-byte
  packed record, magic `AMP1`), plus the analysis-only diag record
  at `0xFC21` (never in release builds). Reads/writes go through
  verified stock entries (`ADDR_NVKEY_READ` / `ADDR_NVKEY_WRITE`
  per target; `fw_nvkey_read` / `fw_nvkey_write`).
- FP record plan: a new NVKEY in the `0xFC2x` block adjacent to
  MagicPairing's. **Collision check DONE (Phase 0, Task JL;
  detail in `decomp/cwork/RESULTS-JL.md` §NVDM): the FP record
  takes `0xFC22`.** The check covered the attributed-key header
  (`decomp/src/include/nvkey.h`: only `0xFC06` and our `0xFC20`
  in the FC group), the stock package NVDM defaults region (the
  only FC item name present is `FC06`), stock code immediates
  for `0xFC22`–`0xFC2F` (zero in code; one coincidental data hit
  for `0xFC24` in a high-entropy trailing region, not a key
  reference), and the real-bud evidence dumps (the only FC2x
  item attested anywhere is `FC20` itself). `0xFC21` remains the
  analysis-only MagicPairing diag record. The residual caveat is
  the same one the `0xFC20` precedent carried: a vendor key
  written only at factory time and absent from defaults cannot
  be excluded from held evidence alone.
  Layout (working name `struct fp_nv_record`, magic `AFP1`):
  header + enable byte + model-visible state, account key list
  (budget 10 keys × 16 B with LRU metadata — spec floor is 5),
  personalized name (up to 64 B UTF-8). Total ≈ 256 B; if a single
  record cannot hold it (record-size limits are a Phase 1 check
  against the NVDM format, docs/firmware-analysis.md §3), split
  into a state record + a key-list record. The anti-spoofing
  private key does **not** live in NVDM (§5.3).

### 4.5 Crypto inventory [tree]

Fast Pair needs AES-128, SHA-256, HMAC-SHA256, and secp256r1 ECDH.

- AES-128 encrypt: verified stock entry per target
  (`ADDR_AES_ENCRYPT`; MagicPairing's `fw_aes_encrypt` wraps it).
- Random: verified stock entry (`ADDR_GEN_RANDOM`).
- SHA-256: **E5a — RESOLVED (Phase 0, Task JL): a complete
  software SHA-256 exists in stock and is called from elsewhere
  in the firmware, so the module does not carry its own.** The
  SHA-256 K table sits at `0x08315838` (single instance in the
  app segment); its only referencer is the compression core
  `fn_0823be6c` (1,780 B), wrapped by the records at `0x0823c564`
  / `0x0823c5de`, inside a self-contained crypto cluster at
  `0x0823b1f4`–`0x0823c564` with external callers (e.g.
  `0x081fd25e`, `0x082630ac`). The plan's earlier candidate
  `0x0823b1f4` is a sibling in the same cluster, not the
  compression core. The exact one-shot/init-update-final entry
  and its calling convention are a Phase 1 verification item
  (the cluster is mostly C-semantic already; the module calls
  stock entries by address under the MagicPairing pattern once
  the harness verifies the ABI). The ~1 KB carry fallback is
  not needed.
- secp256r1: **E5b — RESOLVED (Phase 0, Task JL): a complete
  P-256 implementation exists in stock — a micro-ecc (uECC)
  build — so the module does not carry its own P-256, and the
  plan's biggest size variable lands on the favourable
  branch.** The uECC curve descriptor sits at `0x0830F6FC`
  (function pointers + p / n / Gx / Gy / b for secp256r1, LE
  limb order); the core cluster is `0x081FB0D4`–`0x081FBF30`,
  with SMP-facing glue records at `0x081FD16C` / `0x081FD190` /
  `0x081FD21C` / `0x081FD240` calling the core — the natural
  candidates for the make-key / shared-secret entries. As with
  E5a, pinning the exact public entry and ABI (parameter order,
  curve argument) against uECC test vectors is a Phase 1
  verification item, gated before the module relies on it. With
  both E5a and E5b landing on stock entries, the SDK's crypto
  advantage (its mbedtls `gen_secret` route) is moot and the
  Route N vs V question in §6 Phase 0 is settled for **Route N
  (native module)**, as the plan recommended.

### 4.6 Placement and size [tree]

- MagicPairing's cave on S865 is `0x1F80` (8,064 B) at
  `0x0822F300`, carved from stubbed stock AT-handler space, and it
  is substantially occupied by the MagicPairing module itself
  (docs/ultra-delta-catalogue.md §12/§14: the reference module's
  diff is 7,937 B of the slot; our source build's module is
  smaller but the slot is its home, with per-feature tail sections
  appended deliberately). **Fast Pair does not share this cave.**
- FP module size: **revised budget ≈ 10 KB (Phase 0, Task JL).**
  Both carry branches are closed (E5a/E5b: stock entries), so
  the module is the plan's 1,500–2,500 lines of protocol + GATT
  + advertising C and nothing else. The figure is derived from a
  measured density, not a guess: our MagicPairing module is
  1,314 lines of C compiling to 5,288 B of Thumb-2 text at -Os
  (≈ 4.0 B/line, measured from the shipped build's objects),
  which puts FP at ≈ 6.0–10.1 KB. The plan's original SDK
  gLinux build measurement was not run: building google/nearby
  is third-party code execution outside the approvals the
  maintainer has given for other repos, and the density figure
  makes it unnecessary for the budget decision; it remains
  available if he wants it. The 12–20 KB working budget is
  retired.
- **E6 — RESOLVED as a survey (Phase 0, Task JL; detail in
  `decomp/cwork/RESULTS-JL.md` §E6): the FP slot is a second
  carve from the ATCI engineering-handler field — the only
  proven cave class — with the exact stretch fixed as a Phase 1
  placement decision.** Findings: (i) no padding-style cave
  exists — a run scan of all three stock images finds no run
  ≥ ~1.6 KB inside the placed app segment (the stock MP cave
  itself is live-code-shaped, so padding scans cannot find its
  siblings); (ii) the ATCI engineering table is now fully mapped
  per model — S865: table `0x0831187C`, 37 entries, handler
  field `0x0822BC44`–`0x08235100`; S705: table `0x08309A00`, 38
  entries, field `0x0822BC24`–`0x082350DC`; S605: table
  `0x0830D808`, 38 entries, field `0x0822C75C`–`0x08235D08` —
  roughly 38 KB of handler code per model, of which the MP cave
  took the AT+EAUDIO tail + AT+EVIB + AT+ENVDM stretch (per the
  module linker script's own comment); (iii) the existing cave
  has a measured free tail of 2,776 B on S865 (module 5,288 B of
  8,064 B) — not enough alone for ≈ 10 KB. Phase 1 picks the
  carve stretch (adjacent handlers for features this product
  does not expose are the conservative candidates) under the
  same unreachability basis that justified the EAUDIO carve,
  or splits placement across the cave tail + a second carve;
  per-model placement data lands in `fastpair/targets.json`
  mirroring MagicPairing's.

### 4.7 Bud-to-bud (TWS) [tree]

MagicPairing syncs its NV record to the partner bud over AWS-MCE
(event `0x5A`, `ADDR_AWS_SYNC_SEND`). FP state that must agree
across the pair — enable flag, account key list, personalized
name — follows the same pattern with its own AWS event ID, so
either bud can answer a Seeker after a role handover. Whether the
spec's dual-component characteristics (Additional Passkey / FP
Device Action) are needed on top is a Phase 2 question; the buds
have a real internal channel, which is the case those
characteristics exist to work around.

### 4.8 Emulator and harness [tree]

The MagicPairing proof shape: a TypeScript reference model
(`emulator/magicpairing.ts`) + a Unicorn harness that drives the
compiled module and asserts wire bytes against the model; the
custom build's gate battery stands at 93 checks. Fast Pair mirrors
it: `emulator/fastpair.ts` reference model + harness groups (§6).

---

## 5. Architecture

### 5.1 Module layout (mirrors MagicPairing)

```
decomp/src/fastpair/
    fastpair.c          protocol state machine, GATT handlers, adv logic
    fastpair_crypto.c   K derivation, AES/SHA/HMAC glue, P-256 (if carried)
    trampoline.S        hook trampolines (only if branch hooks are needed)
    targets.json        per-model placement + hook sites (build consumes this)
    airoha_865.ld / airoha_705.ld / airoha_605.ld
decomp/src/include/fastpair.h     NV record layout + module constants
```

Working name: **FastPair module** (`fp_*` symbols, NV magic
`AFP1`). Route decision (§1.1): **Route N (native)** is the
recommendation — our gates prove our functions, the crypto glue
calls verified stock entries directly, and the code volume is
small. The google/nearby embedded SDK is the behavioural
reference and test-vector source. Phase 0's E5b finding can reopen
this: if P-256 must be carried anyway, vendoring the SDK core
(Route V) gets a second look at the Phase 0 gate, with the
trade-off stated in the gate report.

### 5.2 Interfaces to stock

Exclusively through verified stock entry points, wrapped as
`fw_*` functions in the module's own targets header (the
`airoha_targets.h` pattern), per model: NVKEY read/write, AES,
random, BLE set random address, AWS sync send, malloc — plus
whatever E1/E2/E4/E5 add (adv writer, GATT registration, SSP
passkey event, SHA-256/P-256 entries). Hook sites (branch or
pointer entries) are declared in `fastpair/targets.json` exactly
like MagicPairing's; the build consumes that file and nothing
else. No stock record is edited except, if E2 lands on the static
table, the GATT table's owning record(s) — converted to source
form and changed in source, like the name rodata precedent.

### 5.3 Provisioning story

- **Anti-spoofing private key + Model ID:** build-time inputs,
  never committed. Precedent: the FOTA key/IV live only in the
  gitignored `fota-keys.env`. The FP build reads its key + model
  ID from an equivalent gitignored source and generates a header
  at build time; the key lands in the module image as data
  (persisted on the provider, per spec). A build without the
  secret input builds the module **without an identity** (debug
  model ID path only) — it must never fall back to a placeholder
  key that looks real.
- **Account keys:** only ever written by a Seeker over the air
  during pairing (that is the protocol). Our Studio app has **no
  role** in the standard flow and cannot read account keys back
  (write-only by design). For development, a host-side test Seeker
  (the Bumble research, Task JE, is the candidate vehicle) drives
  the harness-level flows against the emulator, not against the
  module's production provisioning.
- **Partner bud:** account keys and state reach the second bud via
  the AWS sync in §4.7, not via a second Seeker write.

### 5.4 The clean toggle — two layers

**(a) Build-time.** A `--fast-pair` flag in
`decomp/tools/build_segment.py`, mirroring the existing
`--did-apple-vendor` opt-in (default off, per-model gating,
recorded in the build manifest). With the flag off: the module is
not compiled or linked, no hook sites are applied, no NVDM
default record is emitted — the segment-confinement delta of the
FP change set is **empty**, and the package audit asserts exactly
that. With it on: the confinement delta must be exactly the FP
cave ranges + the declared hook sites + the FP NVDM default —
asserted the same way the ROFS set is asserted today.

**(b) Runtime.** The enable byte in the FP NVDM record, checked by
the module at boot and on every advertising tick. Default state is
the maintainer's call (§8, Q2); the plan's recommendation is
**default OFF** in FP builds until the model-ID route (§2) is
resolved, so an FP build is observably identical to a non-FP build
until switched on. "Disabled" means, observably:

- no `0xFE2C` service data in any advertisement, in either mode —
  the Apple/AACP advertising path is byte-for-byte untouched;
- the FP GATT service is not registered (dynamic-registration
  outcome of E2) or, under the static-table outcome, present but
  inert: key-based pairing and account-key writes are rejected and
  no notifications are emitted;
- stored account keys and the personalized name are **retained**
  (re-enabling restores subsequent pairing); they are wiped by
  the existing identity-reset/forget path, alongside MagicPairing's
  material — disable is a switch, forget is an erasure, and the
  two stay distinct.

Toggling at runtime takes effect without reflashing (next
advertising restart at the latest); toggling the build-time layer
is a rebuild, as with `--did-apple-vendor`.

---

## 6. Phases and gates

**Phase 0 — evidence and decisions (no firmware code).**
Close E1 (adv writer + second-set question), E2 (GATT
registration route), E3 (DIS `0x2A26`), E4 (SSP passkey path),
E5 (SHA-256 / P-256 callable entries), E6 (second placement slot
per model, with sizes). Build the google/nearby embedded SDK for
its gLinux target and measure it; settle Route N vs V on the
measured numbers. Maintainer decides the model-ID route (§2) and
the runtime default (§8).
*Gate:* every E-item answered in writing or explicitly carried as
a named risk; if E2 has no workable answer, the plan stops here
and reports that — Fast Pair is not buildable on this stack until
the GATT question moves.
*Size:* research only; 0 firmware records touched; est. 2–4
working sessions, mostly disassembly of the adv/GATT regions.
***Status: CLOSED (Task JL, 2026-12-28) — gate met, verdict GO
for Phase 1.*** E1, E2, E3, E5a, E5b, E6 and the NVDM collision
check are resolved in §4 with evidence pointers to
`decomp/cwork/RESULTS-JL.md`; E4 stands OPEN as a named Phase 2
input with its settling observation named (§4.3). The E2
plan-stopper does not trigger: the dynamic registration route
exists. Route N vs V settled for **Route N** (E5a/E5b both landed
on stock crypto entries, so the SDK's crypto route buys nothing;
§4.5). The SDK gLinux build measurement was not run — the
revised size budget rests on our own measured code density
(§4.6), and building third-party code was outside the approvals
given. Model-ID route decided by the maintainer: Route B (§8).
Two named sub-risks are carried into Phase 1 as gates, not
assumptions: second-adv-set capacity (E1) and module-side GATTS
registration posting (E2).

**Phase 1 — module core, emulator-first.**
`fastpair.c` + `fastpair_crypto.c` (protocol state machine,
account key list, NV record), `emulator/fastpair.ts` reference
model, Unicorn harness battery v1: discoverable and
not-discoverable advertisement bytes (incl. account key filter
construction and salt rotation), key-based pairing against spec
test vectors, passkey flow, account key write rules (incl. the
`0xFF` temporary case and LRU eviction), and the **negative
group**: request while not in pairing mode, wrong address field,
replayed request, account-key write before the passkey step —
the CVE-2025-36911 classes. Runtime toggle semantics proven at
this level (module inert when disabled).
*Gate:* battery green against the compiled module for S865;
module compiles for S705/S605 targets (behaviour proof follows
their own harness runs).
*Size:* new code est. 1,500–2,500 lines of C (plus 2,000–4,000 if
P-256 is carried); harness est. 40–60 checks; 0 stock records
modified.

**Phase 2 — integration surfaces.**
GATT registration (per E2), advertising emission (per E1),
pairing-mode predicate wiring, SSP passkey hook (per E4), AWS
partner sync, personalized name + battery extensions, DIS
`0x2A26` if E3 requires it.
*Gate:* harness battery extended to parity with the MagicPairing
battery (~93+ checks) and green; segment-confinement delta equals
the declared FP set exactly; emulator boot trace identical to
stock; the MagicPairing battery still green (no interference with
the Apple path — including adv-cadence measurements if E1 lands
on payload alternation).
*Size:* hook sites est. 4–8 per model (branch/pointer entries in
`fastpair/targets.json`); 1–3 stock records converted to source
form **only** if the static-GATT-table route requires it;
battery +30–60 checks over Phase 1.

**Phase 3 — package inclusion.**
FP enters a package only through the maintainer's
flag-before-package rule: the exact change list is presented
before any build. Recommendation: ship FP as a **separate .CUSTOM
variant** (FP build alongside the standard build, same version
line, variant-marked), not as a change to the default build, until
the maintainer says otherwise. Package audit gains the FP
assertions (§5.4a). The Fast Pair Validator app self-test is a
hardware-phase activity for the maintainer's own bench; **this
plan authorises no flashing and no hardware step** — those stay
behind the standing per-step approval gate.
*Size:* build flag + manifest plumbing + docs; ~6 new package
audit assertions; 0 new firmware code.

---

## 7. Risks

- **E2 is a plan-stopper.** If the stack offers no way to add a
  GATT service (no dynamic API, and the static table cannot be
  extended as a source form within confinement), Fast Pair cannot
  be built on this firmware. Phase 0 exists to find out cheaply.
  **RETIRED (Phase 0, Task JL): the dynamic registration route
  exists (§4.2); the risk does not materialise. What remains is
  the narrower integration risk that the module cannot post the
  GATTS register message from its hook context — a Phase 1 proof
  item, carried in §4.2.**
- **Advertising contention.** If E1 lands on payload alternation,
  the Apple popup and the Fast Pair popup share one radio window;
  discovery latency for both must be measured in the harness, and
  a bad interaction is a reason to prefer the scan-response or
  second-set design even at higher implementation cost.
  **Phase 0 update: E1 landed on the second-set design (§4.1);
  contention is now conditional on the Phase 1 capacity proof
  failing, in which case this risk re-opens with the
  scan-response fallback first.**
- **Identity dependency.** Everything user-visible waits on
  Google's registration + certification pipeline (§2), which is
  outside our control and may simply decline. The module is still
  worth building behind the toggle (debug route, future identity),
  but nobody should mistake a finished module for a working
  consumer popup.
- **Key secrecy.** §2's note stands: per-model private key,
  no secure element, public source tree. The gitignored build
  input keeps the key out of git; it cannot keep it out of a
  flashed device's memory.
- **TWS asymmetry.** If the secondary bud cannot serve the FP
  GATT service after a role handover, subsequent pairing may only
  work through the primary. Phase 2 measures; the plan does not
  promise dual-bud FP symmetry.
- **NVDM budget.** 320 stock records in a fixed region; our
  records (FC20, FC21-diag, FP) are additions the NVDM assembly
  already accommodates for MagicPairing — the FP record's size
  and the region's headroom are confirmed in Phase 1, not assumed.

## 8. Open questions — only the maintainer can answer

- **DECISION (2026-12-28): Q1 is decided — Route B.** The
  model-ID route is **debug model IDs only, for development**.
  Registration and certification (Route A) are not pursued at
  this time; Route D (borrowed IDs) remains excluded outright.
  Consequences per §2: the module is built and proven against
  debug model IDs and accept-listed/debug test phones only; no
  phase promises a popup or pairing on a stock consumer phone
  under this route. Q2 (runtime default OFF) and Q3 (separate
  .CUSTOM variant) stand as the plan's recommendations, not yet
  maintainer-decided.
- **Q1. Model-ID route (§2):** pursue full registration +
  certification under your own product identity (Route A, the
  only route to a consumer popup — needs a Bluetooth-SIG
  registered company name), develop against debug model IDs only
  (Route B), or build the module dark with no identity decision
  yet (Route C posture)? **DECIDED: Route B (see above).**
- **Q2. Runtime default:** in FP builds, should the runtime
  switch default to OFF (plan's recommendation) until Q1 resolves?
- **Q3. Packaging posture:** FP as a separate .CUSTOM variant
  (plan's recommendation) or folded into the main build once
  proven?
- **Q4. Registration feasibility:** is a Bluetooth-SIG registered
  company name available to register under? (Determines whether
  Q1's Route A is even open.)

---

*Sources: GFPS specification and model-registration/FAQ pages
(developers.google.com/nearby/fast-pair), google/nearby embedded
SDK README and porting guidelines, "One Tap to Hijack Them All"
(WhisperPair, CVE-2025-36911), Nordic DevZone Fast Pair threads
(debug model IDs), and this repo's tree and docs as cited inline.*
