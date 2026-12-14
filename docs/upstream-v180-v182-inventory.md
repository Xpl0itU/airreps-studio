# Upstream v1.8.0 → v1.8.2 — Inventory, Firmware Catalogue & Dispositions

Scope: fork clone `~/workspace/airreps/fork-rewrite`, upstream range
`ea33e62` (v1.7.1, last integrated) → `8459557` (v1.8.2). Upstream commits:
`64498f1` (v1.8.0), `e0e6d7a` (v1.8.1), `8459557` (v1.8.2). Merged into fork
main as `46360b4` under the standing rule (always merge and adapt upstream
changes to our format). Range totals: 44 files, +10,036 / −84.

Method: `git diff --name-status ea33e62 8459557`, sizes and SHA-256 from the
merged tree, and package analysis with the repo's own unpacker
(`scripts/unpack_tb.py`: header TLV parse + LZMA1 decompress + per-segment
SHA-256 verification — every package below passes its header SHA and all
segment SHAs). No package was decrypted (all new packages are compression
type 1, LZMA only) and nothing was flashed.

Classification key: **UI/host** (presentation + host protocol code),
**FOTA tooling** (flash/dump machinery), **payload** (bundled firmware
binaries), **builder** (firmware-producing scripts).

---

## 1. The three releases at a glance

### v1.8.0 (`64498f1`) — Xtensa MagicPairing iCloud Connect beta, all remaining TB chipsets

| Class | Files |
|---|---|
| Payload | 17 new `public/firmware/*_icloud_beta_*` packages (§3) |
| Builder | 3 new trees: `scripts/magicpairing_xtensa/` (AB1561M), `scripts/magicpairing_xtensa_1562ae/`, `scripts/magicpairing_xtensa_1562e/` — 17 files, ~7,100 lines (§3) |
| Catalog data | `src/lib/models.ts` +198 (one entry per beta package), `src/i18n.tsx` +1 key (`firmware.badgeBeta`, EN+ZH) |
| UI/host | `src/tabs/FirmwareTab.tsx` +18 (beta surfacing) |
| Version | `package.json` → 1.8.0, bridge `BRIDGE_VERSION` bump |

### v1.8.1 (`e0e6d7a`) — AB1561M single-unit FOTA & 4 MB dump presets

| Class | Files |
|---|---|
| FOTA tooling | `src/lib/fota.ts`: `flashSingle1562Fota()` — the `libfota1562` single-unit wire protocol for AB1561M/AB1562/AB1563 (vs `libfota1568` for AB1568/AB157x), selected via the new `singleProtocol` option; `src/lib/dumper.ts`: chip-accurate full-4 MB flash dump presets (`DUMP_PRESETS_AB1561M`, `DUMP_PRESETS_AB1562`) |
| UI/host | `src/tabs/LabTab.tsx` (preset wiring), `src/tabs/FirmwareTab.tsx` +39 |
| Tests | `src/lib/hr-fota.test.ts`, `src/lib/protocol.test.ts` extended |

### v1.8.2 (`8459557`) — HR iOS 27 community patches & scrollable catalog

| Class | Files |
|---|---|
| Payload | 2 new HR packages (§4) |
| Catalog data | `src/lib/models.ts` +72: the `hrDeviceType` profile-lock field on catalog entries + the two HR entries |
| UI/host | `src/tabs/FirmwareTab.tsx`: catalog list becomes a scrollable region (`max-h-[540px] overflow-y-auto`); `src/components/HrFotaCard.tsx` reworked for profile-locked flashing |
| FOTA tooling | `src/lib/fota.ts`: HR profile-lock enforcement path |
| Tests | `src/lib/hr-fota.test.ts` extended (incl. `isCatalogEntryCompatible` HR cases) |
| Version | `package.json` → 1.8.2, bridge `BRIDGE_VERSION` → "1.8.2" |

No pre-existing bundled package was modified in the range: `public/firmware/`
gained 19 files, changed 0, removed 0.

---

## 2. Bundled packages added (19)

Whole-file SHA-256 (first 16 hex). Note: for the v1.8.0 entries, the
`sha256` field recorded in `src/lib/models.ts` is the package's **header
SHA-256 field** (SHA-256 over `file[0x100:]`), not the whole-file SHA —
verified against the S505 pair (models.ts `7d50a27f…` == header field;
whole-file is `9bb745b6…`). Both values are sound; they are different hashes
of different ranges, and confusing them will fail a file-integrity check.

| File | Model / chip (per models.ts) | Size (B) | SHA-256 (file) |
|---|---|---|---|
| `H20_V152.6.20.125_icloud_beta_fota.bin` | Max V2 (H20) / AB1561M | 809,732 | `c0ebb91a3953033f` |
| `H20_V152.6.20.126_icloud_beta_fota.bin` | Max V2 (H20) / AB1561M | 809,859 | `7236024575bf9faa` |
| `H230_V152.6.230.5_icloud_beta_fota.bin` | Max V3P (H230) / AB1561M | 798,798 | `aead7c704c1cb01d` |
| `H25_V310.6.25.13_icloud_beta_L_fota.bin` | Max V3 TB (H25) / AB1562AE | 1,355,360 | `c1e5ee0ee244c052` |
| `H25_V310.6.25.13_icloud_beta_R_fota.bin` | Max V3 TB (H25) / AB1562AE | 1,388,433 | `78b8ec51f0b88a1e` |
| `S505_V310.6.505.190_icloud_beta_L_fota.bin` | Pro 2 V5.2 TB (S505) / AB1562AE | 1,395,221 | `9bb745b6f71d8df7` |
| `S505_V310.6.505.190_icloud_beta_R_fota.bin` | Pro 2 V5.2 TB (S505) / AB1562AE | 1,395,056 | `fdbe8f5eec187b4c` |
| `S62_V31.6.62.15_icloud_beta_L_fota.bin` | AirPods 4 (S62) / AB1563E | 1,380,013 | `ab069bb605284b38` |
| `S62_V31.6.62.15_icloud_beta_R_fota.bin` | AirPods 4 (S62) / AB1563E | 1,380,013 | `cce01a6fa752c54a` |
| `S65_V31.6.65.6_icloud_beta_L_fota.bin` | AirPods 4 (S65) / AB1562E | 1,394,702 | `0552ae2e5b195527` |
| `S65_V31.6.65.6_icloud_beta_R_fota.bin` | AirPods 4 (S65) / AB1562E | 1,394,702 | `fc94da9735ead792` |
| `S45_V31.6.45.153_icloud_beta_L_fota.bin` | Gen 3 V1E TB (S45) / AB1562E | 1,385,239 | `6c8666891f40dcfb` |
| `S45_V31.6.45.153_icloud_beta_R_fota.bin` | Gen 3 V1E TB (S45) / AB1562E | 1,385,239 | `93da121aa444f5e8` |
| `S235_V31.6.235.138_icloud_beta_L_fota.bin` | Gen 2 V3E TB (S235) / AB1562E | 1,366,175 | `753c4567c36eb1a5` |
| `S235_V31.6.235.138_icloud_beta_R_fota.bin` | Gen 2 V3E TB (S235) / AB1562E | 1,366,175 | `1a81af43ce1e61f6` |
| `HR_M03_EQ2_V012_iOS27_fota.bin` | Pro 2 V5.3/V5.2 HR / AB1562AE (§4) | 1,054,442 | `324dd70fa0db8717` |
| `HRplus_V007_iOS27_fota.bin` | Pro 2 V5.3/V5.2 HR / AB1562AE (§4) | 1,054,473 | `e33a563c45a5a7ba` |

Observation: the H25 pair is size-asymmetric (R is 33,073 B larger than L)
where every other dual pair is equal-sized or within 165 B. Recorded as an
upstream packaging observation; the pair's segment SHAs verify internally,
and no conclusion is drawn from size alone.

---

## 3. Xtensa MagicPairing (v1.8.0) — catalogue

### 3.1 What it is

The AB157x MagicPairing design (Apple iCloud Connect over L2CAP CID 0x0030,
RFC 5297 AES-SIV sessions, per-unit identity in NVKEY 0xFC20, AWS-MCE
partner sync, BLE RPA rotation) reimplemented in C for the Xtensa cores of
the remaining TB chipsets, plus the established ULTRA extras (48 kHz padded
chimes, default-name fix). Per the catalog notes, the AB156x variant wraps
the CID 0x0030 channel in a Flash CID 0x0001 InfoReq exchange. Upstream
labels every entry `experimental: true` ("Experimental Beta … Host & static
verified").

Three per-chip families, three builder trees:

| Tree | Chips | Targets | Module base | Stock layout (movers) |
|---|---|---|---|---|
| `scripts/magicpairing_xtensa/` | AB1561M | H230 (V152.6.230.5), H20 (V152.6.20.125/.126) — single-unit Max headsets | `CODE_BASE 0x08013000` | 3 movers: 0x12000 (0x1000), 0x13000 (main), 0x1E0000 (0xA000) |
| `scripts/magicpairing_xtensa_1562ae/` | AB1562AE | H25 (V310.6.25.13), S505 (V310.6.505.190) — dual L/R | `CODE_BASE 0x08015000` | 4 movers: 0x14000 (0x1000), 0x15000 (main), 0x19B000 (NVDM 0xB000), 0x1A6000 (ROFS 0x9C000) |
| `scripts/magicpairing_xtensa_1562e/` | AB1562E, AB1563E | S65, S45, S235 (E), S62 (63E) — dual L/R | `CODE_BASE 0x08015000`, relay at 0x080151C0 | same 4-mover layout |

### 3.2 Builder mechanics (all three trees, same pattern)

1. Compile the per-chip C module (`magicpairing_xtensa.c` /
   `magicpairing_1562ae.c` / `magicpairing_1562e.c`, 840–945 lines each)
   with the Xtensa ESP32 GCC from a local PlatformIO toolchain, `-Os
   -mlongcalls -mtext-section-literals`, linked at the fixed `CODE_BASE`
   (the AB1561M tree carries its own linker script, `ab1561m_mp.ld`).
   Module must fit `MP_EXPAND` = 0x2000.
2. **Flash expansion:** append 0x2000 bytes at the end of the stock main
   segment and place the module there (`CODE_BASE + len(stock main)`);
   later movers' source offsets shift by 0x2000. Nothing in stock code is
   overwritten by the module itself.
3. **In-place patches** inside stock code, addressed from per-chip target
   headers (`ab1561m_targets.h` 208 lines, `targets_1562ae.h` 248,
   `targets_1562e.h` 300): on AB1562AE these are five L2CAP getter
   trampolines (11–12 B each at fn+3: src/sink handler, remote CID, MTU,
   RX lock — redirecting ROM accessors at 0x0430B9A4… to the module), a
   27-byte AACP RX hook, a 38-byte AWS RX hook, two mid-segment blobs, and
   the BT-name rodata fix. The 1562E tree additionally hides a relay stub
   in boot-stub zero padding (`RELAY_BASE 0x080151C0`) and shifts a BSS
   word by 16 bytes so a boot-zeroed word anchors the module state
   (`mp_anchor_t` at 0x0420C750).
4. **Data patches** (1562 families, via the shared
   `scripts/build_max_chimes.py` helpers): NVKEY name records and the
   two-block ROFS chime replacement — the same chime/name content as the
   bundled `ultra_chimes` packs. AB1561M: name fix only
   (`cc pro max` → `AirPods Max`).
5. Recompute header + per-segment SHA-256s, set the version TLV
   (`…ULTRA_ICLOUD[_L/_R]`, S505: `…U_ICLOUD_L/R`), LZMA1 repack.
   Each tree also ships a `verify_*_icloud.py` and a host-side C test
   (`test_*_host.c`) — upstream's own static/host verification, not run
   against hardware.

### 3.3 Measured delta vs the bundled sibling packs

Each beta package was diffed against its same-base bundled sibling
(`ultra_chimes`, or `ultra_name` for H20), which shares the stock base and
the chime/name data changes — isolating the MagicPairing delta:

| Pair (L units) | Main-seg growth | Diff bytes in shared prefix | NVDM seg | ROFS seg |
|---|---|---|---|---|
| S505 (AB1562AE) | +0x2000 | 230 B / 10 ranges | identical | identical |
| H25 (AB1562AE) | +0x2000 | 214 B / 9 ranges | identical | identical |
| S45 (AB1562E) | +0x2000 | 217 B / 15 ranges | identical | identical |
| S62 (AB1563E) | +0x2000 | 212 B / 15 ranges | identical | identical |
| S235 (AB1562E) | +0x2000 | 217 B / 15 ranges | identical | identical |
| H20 (AB1561M) | +0x2000 | 184 B / 12 ranges | — (3-mover; tail seg identical) | — |

The prefix diffs land exactly where §3.2 step 3 says they should: a small
range at main+0x1C0 (segment bookkeeping), the getter/hook patch sites, the
two mid blobs, and a 1-byte range near the segment tail. The first segment
differs only in its version-string area (+0x13). **Zero unexplained ranges
on all six measured pairs** — the packages are precisely "sibling pack +
compiled module in an 8 KB expansion + the enumerated hook patches", which
matches the builders' claims.

L vs R (S505 beta pair, measured): the main, NVDM and ROFS segments are
byte-identical; the first segment differs in **exactly 1 byte** at +0x82B —
the same side-letter byte as the stock AB1562 L/R pairs in our corpus.

Version-string quirk: S235's header tag is `V31.6.235.138.ULTRAICLOUD_L`
(missing the underscore its siblings have). Cosmetic; recorded for
completeness.

### 3.4 Disposition (source-only rule)

- **The three builder trees are NOT adopted as build paths.** They are
  patch-style builders (binary insertion + in-place hook patches on a
  stock image) of exactly the kind the source-only rule retired for
  AB157x; there they survive only as oracles under `decomp/tools/`. The
  Xtensa trees land in the merge as upstream reference material with the
  same status: available for verification and study, never invoked by
  our build or CI.
- **The module C sources are genuine source** and are the porting basis —
  unlike the AB157x module, no decompilation step stands between us and
  the implementation. The protocol delta vs our CM4 module is small and
  identified (the CID 0x0001 InfoReq wrapper; per-chip ROM accessor
  tables; AWS sub-opcode 0x5A for key sync vs the CM4 build's event 0x5A
  path — same value, Xtensa-side framing).
- **Catalogued completely (§3.1–3.3). Port follow-ups, named plainly as
  NOT done in this merge:** (a) dynamic verification of the module
  placement and hook sites in our Xtensa emulator against the S505 .190
  image (our AB1562 images are plaintext and the emulator already loads
  this family); (b) bringing the three C modules under `decomp/src/`
  conventions with a harness battery comparable to the CM4 module's.
  Until (a) lands, the beta packages' correctness rests on upstream's
  host/static verification plus this catalogue's byte-level accounting.
  **Addendum (v1.10.1, see §18): upstream has since pulled the two
  AB1562AE beta builds after a live hardware report — that sentence is
  now historical for S505/H25, and follow-up (a) gains a second job:
  reproduce or refute the reported settings-channel loss with the
  module active.**
- **Addendum (Task BA, 2026-12-13): follow-up (a) is DONE for S505 —
  dynamic verification in our Xtensa core
  (`emulator/ab1562mp.test.ts`, 26 tests, all passing; beta + sibling
  images loaded at VMA 0x28015000, every ROM/firmware callee stubbed
  at its exact address with recording stubs).** Per-claim verdicts:

  *Placement (static claims, dynamically confirmed):* the shared-
  prefix diff re-measures at exactly **230 bytes**, and every diff
  byte falls inside the builder's enumerated patch sites (no
  unexplained ranges, again). The partition table pins the module
  extent at **0x1524 bytes** at VMA 0x28167000 (PT[1] size
  0x151F38 → 0x153524, CRC16 verified), followed by 0xFF padding.
  All five getter trampolines sit exactly at fn+3 behind the intact
  `entry`; the 9-byte hooks replaced whole stock instructions and
  resync cleanly; the 11-byte hooks are terminal (`retw.n`) — they
  need no fall-through boundary, and the 2 bytes after them are the
  dead tail of the replaced stock prologue, byte-identical to stock.
  All ten relay-bank entries decode as `l32r`/`jx` stubs whose
  literal words land inside the module on `entry` instructions.
  The three call-site retargets (AACP TX, link-key, BLE ADV encrypt)
  point at the relay entries; the AACP RX (27 B) and AWS RX (38 B)
  inline blocks decode as the builder's exact sequences with the
  catalogued drop labels.

  *Execution (the part the catalogue could not see):* every hooked
  path was run end to end — wrapper → trampoline → relay → module →
  stubbed ROM/firmware service → return. The module's getters answer
  CID 0x0030 from its own state (handler slot, MTU 672, remote CID
  0x0030, always-zero rx lock), capture the ROM CID 0x0001 handler on
  first source lookup and return the wrapper slot, and resolve
  dynamic CIDs 79..81 through the same RAM tables stock uses. For
  every unclaimed CID tested (0x0002, 0x0040, 0x1234, and the dynamic
  range), the beta image's answers are **identical to the stock
  image's** across all five getters. The module entry points execute
  their designs: the SendKeys hook generates/persists an AMP1 NVKEY
  record and answers with exactly those keys; the link-key hook
  falls through to the stock lookup on a cache miss and injects on a
  seeded hit; the BLE ADV encrypt hook runs its lazy init (ADV
  pause, HCI 0x2005 with an RPA-form address, ADV resume) and hands
  the crypto the byte-reversed generated EncKey; the AACP RX hook
  passes foreign packets and consumes/answers a RequestKeys; the
  CID 0x0030 handler answers an unprovisioned Msg1 with a
  KEY_NOT_FOUND status PDU. Both inline blocks, driven in situ,
  take the correct exit (consumed → drop label; foreign →
  fall-through), including the AACP block's conn+26 counter bump.

  *The settings-channel exercise (§17.4's second job):* the module's
  CID 0x0001 wrapper was fed live signaling traffic. InfoReq
  ExtFeatures/FixedChannels are answered by the module itself
  (bit 48 advertised), exactly as designed. Everything else —
  including a Connection Request, the PDU class that establishes
  every other L2CAP channel, the RACE/YFY bearers among them —
  forwards transparently to the captured ROM handler **once the
  capture has happened**, with the ROM handler's return value passed
  through untouched. **But on a fresh state, before any source-getter
  call has captured the ROM handler, the same Connection Request is
  silently dropped**: the handler creates its anchor, finds
  `orig_cid1_hdlr == NULL`, and returns "handled" without forwarding
  anything (dynamically confirmed; InfoReq answering is unaffected,
  it never needed the capture). That is a concrete candidate
  mechanism for the hardware report — a channel-establishment PDU
  that reaches the wrapper before the capture is lost, and the
  settings channel's bearer is established by exactly such PDUs.
  What emulation cannot decide is whether that ordering occurs on
  real hardware: it depends on the stock stack's call order during
  connection setup (whether anything resolves CID 0x0001's source
  handler before the first inbound signaling PDU is dispatched),
  which no package artifact records. The settling observation is a
  hardware one: a failing unit's early-connection signaling trace
  (or the stock stack's init order from a symbolised build). Within
  emulation's limits the verdict is therefore: **placement and
  pass-through verified; the reported loss is NOT reproduced in the
  steady state, and a precise pre-capture drop hazard is confirmed
  in the compiled artifact as the standing candidate.** Two
  adjacent observations for the record: the module's getters bypass
  the registered ops-callback indirection the stock getters use
  (see `dsp-emu/docs/xtensa-execution.md`, Task BA section) — a
  behavioural difference, not a defect on this evidence; and the
  BLE ADV hook performs full first-boot provisioning (NVKEY write,
  TRNG, RPA rotation with HCI traffic) inside an encryption
  callback on its first call — heavy work in a timing-sensitive
  path, noted as a candidate contributor to the reported
  *instability* (distinct from the settings loss), likewise not
  decidable in emulation.

  *Platform result:* the AB1562 loader was re-verified against the
  .190 packages; the stock image's stage-1 boot stub executes 403
  instructions on the current core and stops at a named core gap
  (region-1 TLB translation — see the xtensa-execution.md section),
  identically with and without the module. Follow-up (b) (the three
  C modules under `decomp/src/` conventions with a harness battery)
  remains open and is now the only unverified-by-us item for this
  family.

---

## 4. HR iOS 27 community patches (v1.8.2)

Two packages for the HR line (`pro2-v53-hr`, "Airoha AB1562AE · BullSuper
SPP" per the model record — an Airoha-chip board family with a BullSuper
host stack, distinct from both the TB/YFY and Huilian lines):

- Both are well-formed TB FOTA packages: compression type 1, the standard
  AB1562 4-mover layout (main segment 0x156000), header SHA and all
  segment SHAs verify with the repo unpacker.
- Both carry the literal placeholder string `version_string` in the
  version TLV 0x0013 — the header was produced from a template and never
  stamped; the real versions live only in the catalog metadata
  (`HR_M03_EQ2_V012.iOS27`, `HRplus_V007.iOS27`).
- Upstream's catalog describes the M03 package as a third-party community
  patch (author credit carried in the catalog entry) built on an official
  BullSuper base, applying a minimal 18-byte negotiation patch for iOS 27
  pairing/playback. That description is upstream's; no base package is
  bundled, so the 18-byte claim is **not independently verified here**.
- **Profile lock:** each entry carries an exact BullSuper `deviceType`
  (first five `VER=` segments, e.g. `A5G_BY_G23_M03_EQ2`), and the merged
  host code refuses non-matching devices. The lock is a host-side check
  in `fota.ts`/`HrFotaCard.tsx`, not a property of the packages.

Disposition: **catalogued only.** The HR line is outside our
decompilation/emulator programme (different host stack, third-party
binary patches with no source), so there is nothing to port; the packages
and their profile-locked UI ship as upstream catalog data, untouched.

---

## 5. Host-side changes (merged as the union)

- `src/lib/fota.ts` (+506 over the range): the `libfota1562` single-unit
  protocol (`flashSingle1562Fota`, status set {0, −48, −47} treated as
  success on erase/write/commit, one page per write frame) and the HR
  profile-lock path. Host code only; no interaction with our firmware
  build.
- `src/lib/dumper.ts`: 4 MB dump presets per chip family — the AB1561M's
  flash is 4 MB, so the previous generic presets under-read it.
- `src/tabs/FirmwareTab.tsx`: scrollable catalog region (v1.8.2), beta
  badge surfacing (v1.8.0), HR device-type-aware connected filter label
  (v1.8.2). Merged with the fork's custom-firmware section (§6).
- `src/tabs/LabTab.tsx`: dump-preset wiring.
- `src/lib/models.ts` (+270): all §2/§4 catalog entries; the fork's
  custom entries are generated from the custom manifest and do not live
  in this file, so there was no interaction.

---

## 6. Merge notes

- **One conflict**, `src/tabs/FirmwareTab.tsx`: upstream's refined
  connected-device filter label (HR device-type aware) vs the fork's
  `catalogAll` definition on the adjacent line. Resolved as a union —
  upstream's label expression kept verbatim, the fork's
  `catalogAll = [...COMMUNITY_FIRMWARES, ...CUSTOM_FIRMWARE_ENTRIES]`
  kept directly beneath it. The auto-merge had already taken the fork's
  `catalogAll` for every downstream use (model filter set, visible
  catalog, compatibility count), so upstream's catalog logic — including
  the new scrollable region — operates over community + custom entries
  exactly as the fork's did, and the fork's dedicated "Custom
  source-built firmware" section renders inside upstream's scroll
  container.
- **Fork features verified intact after the merge:** the custom
  source-built firmware section + `src/lib/customFirmware.ts`; the
  manifest twins `public/firmware/custom/manifest.json` and
  `src/lib/custom-manifest.json` are byte-identical to each other and
  untouched by the merge, as are both custom packages; the emulator
  tree, `decomp/` tree, `.github/workflows/pages.yml` (deploy gating +
  firmware witness jobs) and `scripts/ci/` staging are all untouched
  (the merge's changed-file list outside `public/firmware/` and the new
  `scripts/magicpairing_xtensa*/` trees is exactly upstream's own list).
- Upstream head after this merge: `8459557b6670764a38c8c34e67117dc99a83eaf7`
  (v1.8.2) — the sync state file's `last_integrated_upstream_sha` should
  advance to it.

---

# Part II — Upstream v1.9.0 → v1.9.1 + PEQ fix

Scope: upstream range `8459557` (v1.8.2, last integrated) →
`14acf9e5f39a14d597b4f5f796ed6bb53b67d414`. Upstream commits:
`1de5dea` (v1.9.0), `79cd71e` (v1.9.1), `14acf9e` (PEQ fix, PR #7).
Merged into fork main under the standing rule. Range totals:
17 files, +1,817 / −590. The ULTRA v1.6.0 firmware catalogue for
this range is in `docs/ultra-delta-catalogue.md` §13.

## 7. The three commits at a glance

### v1.9.0 (`1de5dea`) — ULTRA v1.6.0

| Class | Files |
|---|---|
| Payload | 3 replaced packages: `public/firmware/V310.1.{865.10,705.59,605.27}_ultra_fota.bin` (ULTRA v1.5.0 → v1.6.0; +1,024 / +1,024 / +768 bytes) |
| Builder | `scripts/build_ultra_v160.py` (+334), `scripts/verify_ultra_v160.py` (+506) — catalogued, not adopted (§9) |
| Builder source | `scripts/magicpairing/{magicpairing.c, siv_crypto.c, trampoline.S, airoha_targets.h}` — rename-merged by git into our `decomp/src/magicpairing/` (§8) |
| Catalog data | `src/lib/models.ts` (v1.6.0 version strings, release notes, header-SHA `sha256` fields) |
| Host | `bridge/macos/AirRepsBridge.swift`, `package.json` (version bumps) |

### v1.9.1 (`79cd71e`) — compact collapsible Firmware Catalog

| Class | Files |
|---|---|
| UI/host | `src/tabs/FirmwareTab.tsx` (562 lines changed: catalog groups become compact collapsible rows — chevron header, expand-on-click detail block) + version bumps |

### `14acf9e` — PEQ activation fix (PR #7)

| Class | Files |
|---|---|
| UI/host | `src/lib/peq.ts` (`saveCustomSlot()` now delegates to a new `saveCustomSlotDetailed()` returning `{ok, groupIndex, activated}`; activation failure is caught, not thrown), `src/tabs/EqTab.tsx` (save flow activates the registered hardware group and syncs the UI from the result), `src/lib/dspControls.test.ts` (+77), `src/i18n.tsx` (+3 keys) |

## 8. Merge notes (Part II)

Three content conflicts, all resolved as unions:

- **`src/tabs/FirmwareTab.tsx` (1 hunk).** Upstream's collapsible
  row header replaced our old card header mid-region, and our
  separate "Official Stock" list is superseded by upstream's
  unified groups (official is now a group). Resolution: upstream's
  structure taken whole; the fork's **Custom source-built
  firmware** section (200 lines: badges, audit block, changes
  listing, follow-ups, Load → flash path) re-inserted immediately
  after the unified groups list. Custom entries still join
  `catalogAll`, are split out by `isCustomFirmwareEntry` into
  `customCatalog` (excluded from `otherModCatalog`), and render
  only in the Custom section — no double rendering (custom entries
  are `channel: "community-mod"`, never `recommended`).
- **`decomp/src/magicpairing/magicpairing.c` (23 hunks) and
  `siv_crypto.c` (4 hunks).** Git rename-detected upstream's
  `scripts/magicpairing/` changes onto our relocated source —
  which is exactly the adaptation surface. The union is our
  815-line F3/F5/P1–P6 module **plus** upstream's case-sounds
  surface (+104 lines: `mp_case_tone_cfg/vol`,
  `mp_send_aacp_ctrl`, `mp_aacp_post_reg_hook`,
  `mp_aacp_handle_ctrl`, the 0x3A branch in
  `mp_aacp_handle_ext`), stored in the FC20 record's spare bytes
  so the 100-byte layout and `mp_prov_migrate` are untouched.
  Kept ours where upstream is a subset or older: the CID 0x0030
  handshake framing/status codes, scoped DeleteKeys + P6
  diagnostics, periodic RPA rotation, SIV entirely (upstream's
  `siv_crypto.c` change is cosmetic — comment wording and a
  ternary carry form; ours is the shipped-binary-verified form,
  kept byte-for-byte). Validation: segment build Gate 2 PASS on
  both models (module 5,052 B of the 8,064 B cave), Unicorn
  harness 66/66 on both models (incl. the 27 any-device + 4
  migration checks), targeted case-sound checks 7/7 per model
  (post-reg pushes defaults 0x31=0x01 / 0x40=100; writes echo,
  persist and AWS-sync; unknown ID falls back to stock; 0x3A
  bearer handled).
- **`airoha_targets.h` / `trampoline.S` auto-merged cleanly**:
  upstream's new case-sound addresses (`ADDR_AACP_POST_REG`,
  `ADDR_AACP_UNK_CTRL_RESUME/FMT` for all three targets) and
  trampolines landed; our DID legacy-vendor defines survived.

**Adaptation — v1.5.0 package preservation.** The merge replaced
the top-level `*_ultra_fota.bin` packages our tooling treats as
the shipped v1.5.0 (Gate-2 oracle baselines in
`decomp/tools/verify_ultra_native.py`, the oracle's default ROFS
asset source in `verify_ultra_oracle.py`, CI corpus staging in
`scripts/ci/stage_corpus.py`). The v1.5.0 packages are preserved
verbatim at `public/firmware/ultra-v150/` (SHA-256s match
catalogue §1: 865 `917cc531…`, 705 `feea187a…`, 605 `e7a3e5a0…`)
and all three consumers were repointed. CI staging and the custom
build therefore behave exactly as before the merge.

**Test adaptations (found by the post-merge suite run).** Two
fork test files pinned the v1.5.0 packages at their old paths:
`emulator/emulator.test.ts`'s Layer A goldens (version + CM4
region SHA for both `*_ultra_fota.bin` entries) were refreshed to
the v1.6.0 packages — the new CM4 SHAs (`1ae97082…` / `746d2689…`)
were computed independently with the Python oracle unpacker
before being written into the goldens, and the test's own
emu-vs-original-parser agreement checks anchor the rest;
`emulator/ab157x.test.ts`'s v1.5.0 Layer C suites now load the
preserved packages from `ultra-v150/` (their subject is the
v1.5.0 generation, unchanged). Both files pass standalone after
the fix; the remaining full-suite failures were the known
load-flaky fake-timer tests in `src/lib/protocol.test.ts`,
which pass standalone (53/53 together with emulator.test.ts).

**CUSTOM.v1 flags.** No claim in the CUSTOM.v1 listing changes
(it is a v1.5.0-baseline build and says so). Two consequences of
the union, stated plainly:
1. **The committed CUSTOM.v1 packages are now stale relative to
   source.** The CI custom witness (`build-custom-firmware.sh`,
   verified in local simulation after this merge) fails its
   byte-compare — "rebuilt package hash differs from the
   committed manifest" — because the source module gained the
   case-sounds code while the committed packages predate it.
   This is the expected result of the source change, not a build
   defect (the segment gates all pass; Gate 2 included). The
   witness is not in the deploy chain, so the site is unaffected.
   Resolution is a deliberate custom-package rebuild from current
   source (with the version-tag and listing decisions that
   deserves), not a silent re-stamp under the .CUSTOM.v1 tag.
2. **Hook placement follow-up.** The union put the case-sounds
   code in the module, but `build_segment.py` does not yet place
   the two new D3 hook sites (no `targets.json` entries), so a
   source-built package has the case-sound state machine and the
   0x3A bearer but not yet the post-registration push or the
   0x0009 write hooks (catalogue §13.3). Wiring those placements
   is named follow-up work for the port track, together with the
   Gate-2 oracle-baseline decision (v1.5.0 vs the new module) and
   the listing update (gain Charging Case Sounds) at the next
   custom build.

## 9. Dispositions (Part II)

- `build_ultra_v160.py` / `verify_ultra_v160.py`: **catalogued,
  not adopted** — reference/verification material under the
  source-only + independence rules, same status as upstream's
  other builders. (The verifier also cannot run against our union
  module as-is: it expects upstream's tree layout and Msg
  framing.)
- ULTRA v1.6.0 behaviours: Mac-first provisioning and
  Forget-Device rotation were already ours in superset form
  (catalogue §13.3); case sounds were **ported** by adopting
  upstream's implementation into our source module in this merge
  (it is our own D3 design, §13.3c) and harness-validated there.
- The three v1.6.0 packages ship as upstream catalog data,
  merged as-is.

## 10. PEQ fix (`14acf9e`) — virtual-device follow-up assessment

The fix is host-side orchestration: `saveCustomSlotDetailed()`
returns the registered 1-based group index (0xE402 table) and
whether activation via RACE `HOSTAUDIO_MMI_SET_ENUM` (payload
`[0,0,index]`, success = response `payload[2] === 0`) succeeded;
EqTab's save flow now activates and syncs from that result.

**No matching change is needed in our virtual device**
(`emulator/virtualDevice.ts`). It already models exactly this
surface: on `HOSTAUDIO_MMI_SET_ENUM` it stores `peqGroup =
payload[2]` and responds `[0,0,0]`; on `HOSTAUDIO_MMI_GET_ENUM`
it responds `[0,0,0,peqGroup]` (the ≥4-byte form
`PeqController.getGroupIndex` requires); the NVKEY coefficient
writes, 0xE402 group-table writes and peer relay that the save
path performs were already answered by the earlier DSP-controls
work. EqTab's new sync reads the activation result from the save
call's return value — it issues no new device traffic beyond the
SET_ENUM the device already handled. Upstream's own new
`dspControls.test.ts` mock implements the same SET_ENUM/GET_ENUM
behaviour, which cross-confirms the device model. Follow-up:
none.

# Part III — Upstream v1.9.2 (ULTRA v1.6.0 revert) + HR fixes

Scope: upstream range `14acf9e` (v1.9.1 + PEQ fix, last
integrated) → `4cf6c7ef34d8f4ca260aa80ac411062ae4c06be0`.
Upstream commits: `d5ee04b` (HR: keep the primary HR AT session
alive when opening the secondary RACE OTA channel), `dcda78d`
(test-only follow-up), `4cf6c7e` (v1.9.2 revert). Merged into fork
main under the standing rule. Range totals: 16 files,
+393 / −1,441.

## 11. The three commits at a glance

### v1.9.2 (`4cf6c7e`) — ULTRA v1.6.0 rolled back

Upstream's maintainer pulled ULTRA v1.6.0 after a hardware report
on real buds — "super buggy, won't connect properly, left bud
keeps disconnecting and playing that connection sound and static
is back" — and restored the proven v1.5.0 firmware:

| Class | Files |
|---|---|
| Payload | 3 restored packages: `public/firmware/V310.1.{865.10,705.59,605.27}_ultra_fota.bin` (ULTRA v1.6.0 → v1.5.0; −1,024 / −1,024 / −768 bytes) |
| Builder | `scripts/build_ultra_v160.py`, `scripts/verify_ultra_v160.py` deleted |
| Builder source | `scripts/magicpairing/{magicpairing.c, siv_crypto.c, trampoline.S, airoha_targets.h}` reverted to the v1.5.0-era state |
| Catalog/UI | `src/lib/models.ts` (v1.5.0 entries restored), version bumps (`package.json`, macOS bridge) → 1.9.2 |

### HR fixes (`d5ee04b`, `dcda78d`)

Host-side only: `src/lib/transport.ts` keeps the primary HR AT
session alive while the secondary RACE OTA channel opens;
`src/components/HrFotaCard.tsx` and the FirmwareTab load handler
follow the split (HR packages are parsed with `parseFotaPackage`
directly instead of the generic loader); `src/lib/hr-fota.test.ts`
gains the regression tests, minus an unused mock callback
(`dcda78d`). No firmware payload, no virtual-device surface —
merged as-is.

## 12. Merge notes (Part III)

- **Packages mirrored.** The top-level `*_ultra_fota.bin` are the
  v1.5.0 packages again. Our preserved `public/firmware/ultra-v150/`
  copies were checked byte-for-byte against the restored top-level
  set: identical on all three models (whole-file SHA-256 prefixes
  `917cc531…` / `feea187a…` / `e7a3e5a0…`, matching catalogue §1).
  Each location holds exactly one canonical v1.5.0 set — top level
  is upstream's shipped location, `ultra-v150/` is the preserved
  oracle location our tooling references — and the two agree, so
  the v1.9.x repoints (`scripts/ci/stage_corpus.py`,
  `decomp/tools/verify_ultra_native.py`,
  `decomp/tools/verify_ultra_oracle.py`) keep working unchanged.
- **Module sources: upstream's revert placed, ours kept.** Git
  rename-detected upstream's source revert onto
  `decomp/src/magicpairing/` (content conflict in `siv_crypto.c`,
  auto-merges in `airoha_targets.h` / `trampoline.S`). All of it
  was backed out: our module is byte-identical to its pre-merge
  state. Upstream's reverted sources were instead placed at
  `scripts/magicpairing/{magicpairing.c, siv_crypto.c,
  trampoline.S, airoha_targets.h}`, byte-identical to upstream
  (reference/oracle side, as upstream has them). Rationale: our
  F3/F5/P1–P6 module predates v1.6.0 and is ours — the hardware
  regression is in upstream's v1.6.0 implementation (its two new
  D3 hook sites and registration-tail placement), not in the
  earlier shared design. The shared-design risk is under diagnosis
  on a separate track; note the placement asymmetry — our segment
  build does not place upstream's two D3 hook sites yet, so the
  only live case-sounds path in our build is the `12 3A` bearer
  via the existing AACP hook (catalogue §13 banner).
- **FirmwareTab** auto-merged as a union: upstream's HR/non-HR
  parse split landed; the Custom source-built section and
  `catalogAll` are intact.
- **Test goldens** follow the packages back: `emulator.test.ts`
  Layer A ULTRA entries restored to the v1.5.0 version strings and
  CM4 SHA-256s (independently recomputed from the restored
  packages with the repo unpacker before being written).

## 13. Dispositions (Part III)

- ULTRA v1.6.0: **withdrawn upstream; catalogue §13 marked
  REVERTED.** It remains a behavioural reference only — it was
  never a build input, and the revert changes nothing about the
  independence direction.
- Upstream's `scripts/magicpairing/` sources: reference side,
  never a build path (unchanged rule).
- CUSTOM packages and manifest twins: untouched by this merge.

---

# Part IV — Upstream v1.10.0

Range `4cf6c7e` (v1.9.2) → `ddf3fd7` (v1.10.0): 31 files,
+7,291/−119. Host-side and catalog material only — no
TigerBuilder firmware payloads, no builder changes, nothing
that touches the source-only decomp programme.

## 14. The five commits at a glance

### `d1de9cd` — EQ import (AutoEQ / Squiglink / EqualizerAPO .txt)

`peq.ts` gains a pure text parser (`decodeEqImport` /
`decodeAutoEqText`, 128 KB cap, name sanitising) that turns
AutoEQ/Squiglink/EqualizerAPO exports into the existing
`EqBand[]` model; `EqTab.tsx` gains the paste/file import UI
(`autoEq.test.ts`, 150 lines). Imported bands enter the same
editor state as hand-edited bands and reach the device only
through the pre-existing save/apply path — **no new device
traffic**. One behavioural nuance: AutoEQ-format imports land
with bands disabled by default (`format === "autoeq"`), the
user enables them in the editor.

### `f6fd009` — one-click pre-flash settings backup & restore

New `settingsBackup.ts` (1,182 lines) + `SettingsBackupCard`
(rendered in the Firmware tab when a YFY session exists).
A backup is a JSON file (`airreps-studio-backup-v1`) capturing
YFY settings, Pro DSP NVKEYs (A2DP latency `0xE440`, ANC
runtime gain, chime volume — read/written via our existing
`dspControls.ts` helpers), the Bluetooth name, and the saved
custom PEQ coefficient slots (`0xE42C..0xE42F` AB157x /
`0xF27C..0xF27F` AB1562), each PEQ blob structurally validated
(`isValidAirohaPeqBlob`) before it is stored or restored.
Restore is settings-only and identity-guarded: it never
overwrites another unit's hardware identity, and PEQ slots are
restored only when the chip family matches.

Interaction with our custom firmware: **none adverse, by
construction.** Backup/restore is orthogonal settings handling
over the live YFY/RACE session; it is not hooked into any
catalog entry's flash path. Every entry — community, ULTRA,
and our Custom source-built packages — flashes through the
same `flashTwsFota` path as before, and the card is available
before/after regardless of which entry was chosen. Verified in
the merged tree: `catalogAll` still unions
`CUSTOM_FIRMWARE_ENTRIES`, the Custom section renders as
before, and the custom packages + manifest twins are untouched
by this merge.

Follow-up noted (not built): our virtual device has no
end-to-end coverage of the backup/restore flow (upstream's
`settingsBackup.test.ts` uses transport mocks). The flow reads
NVKEYs and YFY settings the virtual device already seeds, so
a device-level test is feasible when wanted.

### `374ffd2` — WebMCP optional agent tools

New `webmcp.ts` (1,659 lines) + tests. App.tsx registers the
tools in an effect via `registerWebMcpTools`. The surface is
**strictly opt-in by browser capability**: it feature-detects
`document.modelContext` / `navigator.modelContext` and is a
complete no-op when neither exists — no UI, settings, or
default behaviour changes. When present, it exposes a bounded
tool set (`airreps_get_device_status`, `airreps_get_dsp_tuning`,
`airreps_set_controls`, `airreps_set_dsp_tuning`,
`airreps_apply_eq`, `airreps_sync_bluetooth_name`, …) that
drives the same session state setters the UI uses.

### `e168583` — Huilian StarFun builds, safety gates, C0 83 dumper

Catalog/host material only; our Huilian stance is unchanged
(reference-only — `scripts/build_huilian_chimes.py` is
catalogued, never a build path here).

- **10 packages added** under `public/firmware/`: A10, A6 Pro,
  A8, H2S Pro, H2S Ultra — each in `stock` and `ultra_chimes`
  (48 kHz chime) variants (.up containers, SL6801).
- **Six brick-proof safety gates**, all host-side, enforced in
  `flashHuilianOta` via `checkHuilianSafetyGates`
  (`huilianFota.ts`): (1) live partition lock — the on-chip
  OTAP/PSMP offsets are read back (via the C0 83 dumper) and
  must match the image's, blocking 2 MB ↔ 1 MB cross-flashes;
  (2a) strict `product_mode` lock — image-declared mode must
  equal the device-reported mode (C0 04); (2b) SL6801 chip lock
  — image chip ID must be the supported SL6801 and must not
  conflict with the device-reported chip (377H3/H3 Pro units
  are refused with a pointer to the dumper); (3a) full container
  CRC integrity — HLKJ boot header + bootloader CRC-16, FIRM &
  OTAP 48-byte bootstrap CRCs, and all partition CRCs verified
  before flashing; (3b) StarFun `isVersionDateOk` floor — the
  device firmware date must exceed the per-model floor
  (> 220411 A10, > 220408 others). Flash-time enforcement also
  preserves the device's live EQ2P partition (read via C0 83)
  across the flash. `fota.ts` additionally gained a Huilian
  `product_mode` compatibility check in its entry/device
  matching, mirroring gate 2a at catalog level.
- **C0 83 dumper**: read-only SPI flash reads using StarFun's
  20-byte `C0 83` command (`[C0, 83, addr LE32, len LE32, 10
  zero bytes]`), exposed as `dumpHuilianFirmware` with three
  modes (partition-table / tone-eq / full-flash) and SHA-256 of
  the result — the same primitive the partition lock and EQ2P
  preservation consume.
- `huilian-fota.test.ts` grows by 416 lines covering the
  gates and parser; `HuilianFotaCard.tsx` carries the UI.

### `ddf3fd7` — version bump to v1.10.0

`package.json` + macOS bridge version strings only.

## 15. Merge notes (Part IV)

- **Zero conflicts.** The auto-merge took both sides cleanly in
  every overlapping file (FirmwareTab, EqTab, peq.ts, models.ts,
  i18n.tsx, App.tsx, protocol.test.ts). Post-merge union was
  verified by inspection, not assumed: `catalogAll` union and
  the Custom source-built section intact in FirmwareTab; the
  EQ import coexists with our PEQ/DSP state in EqTab/peq.ts
  (the DSP NVKEY helpers upstream's backup module imports live
  in our `dspControls.ts`, which the merge did not touch);
  Huilian models added alongside ours in models.ts.
- **Untouched by the merge** (verified by diff): the custom
  firmware packages + manifest twins, `src/lib/customFirmware.ts`,
  `emulator/`, `decomp/`, `scripts/ci/`, `.github/`, and our
  MagicPairing module.
- EQ-import device check: imported bands produce no new RACE
  or NVKEY traffic — they flow through the existing PEQ save
  path the virtual device already implements. No virtual-device
  change needed for the import itself (backup/restore coverage
  is the follow-up noted in §14).

---

# Part V — Upstream v1.10.1 + v1.10.2

## 16. The two commits at a glance

### v1.10.1 (`cd70531`) — AB1562AE iCloud beta pull, H23/H21 Max, single-unit UI

| Area | What landed |
| --- | --- |
| Catalog data | `src/lib/models.ts` −54: the two AB1562AE `icloud_beta` entries removed (`h25-25.13-icloud-beta`, the S505 Pro 2 V5.2 entry). The package binaries under `public/firmware/` are **not** deleted — only delisted. |
| Model recognition | H23/H21 (AirPods Max V2 TB, AB1561M): FlyCC OTA URL/worker mapping (`headset_fota_bin/H23` & `H21` in `fota.ts` + `workers/ota-proxy`), A2096/A3184 model-number fallback → `max-v3-tb`, 4 MB dump preset regex gains H21/H23 (`dumper.ts`). |
| UI/host | `deviceView.ts`: new derived `singleUnit` flag for over-ear headsets; DeviceHero / QcCard / IdentityTab render a single Headphones readout instead of bogus L/R/Case 0% and "Partner bud not linked" warnings. |
| Tests | `protocol.test.ts` +34 (H23/H21 URL, cross-model guard, dump preset, model resolution), `settings.test.ts` touch-ups. |

### v1.10.2 (`54fb4eb`) — Pro Live Tuning layout, press sensitivity, NVKEY 0xF204, spatial audio

| Area | What landed |
| --- | --- |
| Controls UI | `ControlsTab.tsx` reworked (+323/−…): press-sensitivity sliders gain a reset button, flush-on-commit, and toast confirmation with read-back verification; EMP diagram gains a "builtin" state for switch-less firmwares; spatial section gains in-ear guidance copy. |
| YFY client | `yfy.ts`: `readSettings()` falls back to NVKEY `0xF204` for EMP status when setting 36 is `0xFF`; `setHeadTracking()` now asserts a verified session and polls `readSettings()` (100 ms, 220 ms) until the mode settles. |
| Components | `ProDspControls.tsx`: Live Tuning card layout only (`min-w-0`, full-width span, chime slider end labels + how-to note). `YfyExtras.tsx`: in-ear sensitivity sliders flush on commit; i18n for "saving…/Reset". |
| i18n | EMP "built in" captions + notice, press-sensitivity copy corrected (see §17.2), spatial in-ear warnings. |
| Tests | `settings.test.ts`: new end-to-end test — EMP status from `0xF204` with setting 36 = `0xFF`, spatial settle polling (against upstream's DemoTransport). |

## 17. Reuse review (standing rule, extended)

Each v1.10.x item was read for material that helps our own tracks.
Dispositions: **adopted** (landed in our code/docs/tests in this
integration), **noted-only** (recorded, no code change — with the
reason), **not applicable**.

### 17.1 NVKEY `0xF204` — EMP live status — **adopted**

Semantics extracted from upstream's diff (`YFY_NVKEY.EMP_ENABLE`,
pre-existing constant; the v1.10.2 read path is new):

- Record: exactly 1 byte, `0x00` = multipoint off, `0x01` = on; any
  other value or length is ignored by the reader.
- It is a **status** record, not the switch. The host switch is YFY
  setting 36 (`EMP_MULTIPOINT`: 1 = on, 2 = off). Where setting 36
  reads `0xFF` — 865.10 / 705.59, multipoint built in — `empEnabled`
  is populated from `0xF204` and `empSwitchSupported` stays false;
  the Controls EMP diagram renders this as the new "builtin" state.
- **No host write path exists.** `setEmpMultipoint()` writes setting
  36 only and throws when the switch is not exposed; upstream's own
  test flips `0xF204` with a raw NVKEY write to simulate a
  firmware-side change.

Our side before this integration: `src/lib/dspControls.ts` has no
`0xF204` (correct — it is a YFY-domain record, not a Pro DSP
control); `dsp-emu/docs/dsp-control-parameters.md` does not cover
it (also correct scope); the virtual device already seeded
`0xF204 = [1]` and answers it via the generic NVKEY read — **but**
it reported setting 36 = `0x01` (switch exposed), diverging from
the real 865.10 profile upstream documents (DemoTransport seeds
`settings[36] = 0xFF` for every profile except the oldest 865.8).

Folded in (separate reuse commit):

- `emulator/virtualDevice.ts`: settings[36] `0x01` → `0xFF`, so the
  v1.10.2 fallback path runs against our device end to end.
- `emulator/yfySettings.test.ts` (new): EMP fallback both ways via
  unmodified `YfyDevice`, the `setEmpMultipoint` refusal (proving
  no host write path), spatial settle polling, press pass-through.
- `docs/firmware-analysis.md` §6 (NVKEY): the `0xF204` semantics
  paragraph above, in full.

### 17.2 Reversed press sensitivity — **noted-only (our side has no inversion)**

What was actually inverted upstream: **the UI end-labels, not the
wire value.** The percent semantics (FlyCC, per upstream's in-code
comment "verified on Pro 3 V7 TB") are 1% = firmest press,
100% = lightest press (higher % = more sensitive). The pre-v1.10.2
ControlsTab labelled the slider "Light" at the minimum end and
"Firm" at the maximum end — backwards. v1.10.2 swaps the labels to
"Firm (1%)" / "Light (100%)", corrects the description copy, and
hardens the UX (reset-to-75%, flush on commit, read-back toast).
`parseYfySettings` (raw byte) and `setPressSensitivity` (direct
clamped percent) are byte-identical before and after the release.

Our side, checked: the client code is the shared upstream code and
inherits the label fix through this merge; `src/lib/dspControls.ts`
carries no press-sensitivity surface; the virtual device stores
settings 17/18 as the raw percent (seed `0x4B` = 75 = default) and
its `0x0F` write path stores the value untransformed. A new test in
`emulator/yfySettings.test.ts` pins the pass-through at both ends
(write 1 → reads 1; write 100 → reads 100, device byte identical).
**No bug on our side; nothing to fix.**

### 17.3 Pro Live Tuning layout & other control changes — **noted-only**

`ProDspControls.tsx` in v1.10.2 is layout only (`min-w-0`,
`lg:col-span-12`, chime slider end labels, a how-to note) — no
change to any value, command, or NVKEY our `dspControls.ts`
implementation or the virtual device mirrors. The one semantic
nugget, the chime description now documenting NVKEY `0xE084`
"stock 13/15", matches our existing `STOCK_CHIME_VOLUME_RAW`
(level 13, max 15). The behavioural control change in this
release is the spatial settle polling (§17.1's test covers it
against our device, which applies `0x0F` writes synchronously, so
the first poll confirms).

### 17.4 AB1562AE iCloud beta pull — **adopted as evidence; follow-ups amended**

Upstream's stated reason (commit body, `cd70531`): a **live
hardware report showed instability and loss of the YFY
`0x2100`/`0x0A` settings channel**; both pulled builds (S505 Pro 2
V5.2 TB and H25 Max V3, the two AB1562AE entries) **shared the
L2CAP CID `0x0001` signaling wrapper**. The zero-code-edit ULTRA
Chime & Identity packs for those models remain listed and
recommended. The AB1561M (H20/H230) and AB1562E/AB1563E
(S62/S65/S45/S235) beta entries were **not** pulled.

Against our §3 catalogue: the byte-level accounting stands (the
delta is confined to the appended module + enumerated hooks;
NVDM/ROFS identical to the sibling packs) — but a byte catalogue
cannot see a runtime interaction, and upstream's report names
one: with the module active, the stock YFY settings channel
(the buds' `0x2100` vendor channel, the very channel Studio's
controls ride on) is lost on real hardware. That is consistent
with the module's design surface — its AACP/L2CAP hooks sit on
the signaling path the settings channel shares — and it is the
second hardware data point (after the v1.6.0 session rewrite)
that static + host verification did not catch.

Consequences for our queued Xtensa follow-ups (§3.4):

- Follow-up (a) — dynamic verification in our Xtensa emulator
  against the S505 .190 image — gains a concrete target: beyond
  placement/hooks, exercise the **`0x2100` settings read/write
  path with the module loaded** and check it survives; a pass on
  placement alone no longer counts as verification of this
  module family.
- The pulled builds' binaries remain in `public/firmware/`
  (upstream delisted the catalog entries only), so the S505 .190
  image is still available locally for that work.
- Nothing in our own shipping paths changes: the beta packages
  were never a build input, and our AB157x module (different
  design, v1.5.0-lineage framing) is untouched by this report.

### 17.5 H23/H21 Max support & single-unit UI — **noted-only**

Host-side throughout: model recognition (FlyCC URLs, A2096/A3184
fallback, dump-preset regex) and a derived `singleUnit`
presentation flag in `deviceView.ts`. Our model/emulator code
shares none of these paths — the virtual device models AB1571AM
buds only, and our FOTA/catalog code does not resolve Max
headsets. The dump-preset change is a separate regex branch
(AB1561 4 MB family) and does not interact with our boot-region
preset (AB1571AM 8 MB family). No fold-in; if a Max model ever
enters our emulator scope, `deviceView.singleUnit` is the
upstream contract to mirror.

## 18. Merge notes (Part V)

- **Zero conflicts.** None of the 20 upstream files overlaps a
  fork-only feature file except `src/lib/dumper.ts` (upstream's
  H21/H23 preset regex; our `BOOT_REGION_*` block auto-merged and
  was verified present post-merge) — the Custom firmware section
  + manifest twins, `emulator/`, `decomp/`, `scripts/ci/`,
  `.github/`, `pages.yml`, our MagicPairing module, the
  settingsBackup device tests and the boot-region button are all
  untouched by the merge (diff-verified).
- Commits on fork main: the 2-parent merge, then the reuse
  fold-in (§17.1/§17.2 tests + device profile + docs) as a
  separate commit, then this inventory.
- New upstream head: `54fb4eb292ce97d45cb8fb5aa8ef6f9fcad2cb2a`
  (v1.10.2).

# Part VI — Upstream v1.10.3

## 19. The two commits at a glance

### `3af9d66` — dumper: hardware-true 8-byte RACE `0x0403` page-read header

| Area | What landed |
| --- | --- |
| Parser | `src/lib/dumper.ts`: page-read response gate `7 + 256` → `8 + 256`, page data read at `subarray(8, 8 + 256)`; comment records the reserved byte at offset 7. |
| Demo device | `src/lib/transport.ts` (`DemoTransport`): emits the 264-byte response, `out[7] = 0`, "ROFS" marker at offset 8. |
| Tests | `protocol.test.ts`: the DemoTransport dump test captures the response frames and asserts payload length 264 + `payload[7] === 0x00`. |

This is the **same bug our Task AY fixed independently** (fork
`ba11a48`), from the two real S865 captures (dossier §2.5/§9).
Upstream converged on the identical layout; §20 reconciles the
two fixes line by line.

### v1.10.3 (`4b97dac`) — Pro 3 V6 TB, macOS picker guidance, ROFS-only post-flash note

| Area | What landed |
| --- | --- |
| Model support | `models.ts`: new `pro3-v6-tb` entry (AirPods Pro 3 V6 TB, AB1563E · YFY, full capability surface claimed). `util.ts` `resolveModel()`: model numbers A3063/A3064/A3065 + an AB1563 chip string → `pro3-v6-tb`. `settings.test.ts`: resolution tests for both identification paths. |
| FOTA | `fota.ts`: `isRofsOnlyFotaPackage()` (single mover to a ROFS base, or version string ending in `FS`). `FirmwareTab.tsx`: post-flash completion message + toast for ROFS-only packages — the OS version string (`0x1C07`) intentionally stays unchanged; verify via the ROFS hash (`0x0431`) or the new chimes. `protocol.test.ts`: parse-all asserts the predicate against every bundled catalog entry (`=== entry.id.endsWith("-fs")`). |
| Connect UX | `session.tsx`: `macPickerHint` state, set when a Web Serial connect attempt ends unconnected on macOS (+ a bridge probe). `ConnectPanel.tsx`: notice offering Bridge / BLE (Beta) connect. `i18n.tsx`: EN + ZH copy. |
| Meta | `package.json` → 1.10.3. No `public/firmware/` changes: no packages bundled. |

## 20. Dumper reconciliation — **semantically identical; our proof wording and broader tests kept**

The overlap was reconciled by hand against the hardware-proven
layout (payload 264 bytes: status@0, storage@1, count@2,
addr@3–6 LE, reserved `0x00`@7, page data@8–263), proven by two
real S865 captures (dossier §2.5/§9):

- **Parser** (`dumper.ts`): upstream's gate
  (`payload.length < 8 + 256 || payload[0] !== 0`) and data slice
  (`subarray(8, 8 + 256)`) are byte-for-byte the same code as
  Task AY's. The only difference is the comment: upstream calls
  offset 7 "reserved"; ours documents the proof (0x00 in every
  page of both captures, dossier pointer). Ours kept, with a
  line noting upstream's independent convergence in `3af9d66`.
- **DemoTransport** (`transport.ts`): identical emission —
  264-byte buffer, `out[7] = 0` set explicitly over the 0xFF
  fill, "ROFS" marker written at offset 8. Comment-only
  conflict; ours kept.
- **Tests** (`protocol.test.ts`): unioned. Upstream's frame
  capture + length/byte-7 assertions are in, alongside our
  pre-existing "ROFS"-at-payload-offset-8 assertion (upstream
  has no equivalent). `dumper.test.ts` is untouched by upstream
  and continues to pin the full wire format — all 320
  boot-region response frames byte-by-byte, parser-only
  synthetic frames, and loud rejection of the old 7-byte layout
  (mutation-verified in Task AY). **Nothing upstream's fix
  covers is missing on our side; our coverage is strictly
  broader.**
- **Virtual device**: upstream has none; ours
  (`emulator/virtualDevice.ts`) already emits the true layout
  since `ba11a48` and is untouched by this merge.

## 21. Reuse review (standing rule, extended)

### 21.1 Pro 3 V6 TB support — **adopted into docs; no emulator/custom scope change**

What upstream actually added (from the diff): a host-side
recognition entry only — `pro3-v6-tb` in `SUPPORTED_MODELS`
(chipset `airoha-yfy`, chipLabel "Airoha AB1563E · YFY",
capabilities popup/serial/eq10Band/empMultipoint/ancControls/
stemRemap/fota/findMe all claimed true) and a `resolveModel()`
rule keyed on Apple model numbers **A3063 / A3064 / A3065**
plus an `AB1563` chip string (their tests resolve via
`fotaModule: "AB1563E"` and `sdkVersion: "AB1563E_YFY"`).

Folded in (reuse commit):

- `docs/model-map.md`: the V6 TB master-table row's chip
  corrected `1563E` → `AB1563E`; the per-model note — which
  previously recorded that Studio had **no** V6 entry at all —
  updated with the v1.10.3 facts (entry, model numbers,
  identification paths). Project code remains **UNKNOWN** and
  no firmware is in hand; both labels stay.

Not adopted / no action, with reasons:

- **No package, no download path.** The release bundles no
  V6 firmware (no `public/firmware/` changes) and adds no OTA
  path: `getFlyccFotaUrls()` is keyed by project code and V6
  has none. There is nothing to catalogue; if a V6 package or
  project code surfaces later, it enters the corpus process
  then. The entry's "official FlyCC OTA" capability wording is
  upstream's claim, not a verified path.
- **Scope check: V6 does not join anything of ours.** It is
  AB1563E (the Xtensa AB156x family), not AB1571AM — outside
  the CM4 emulator, the virtual device, and the custom
  firmware (S865/S705). Nothing in those tracks keys off
  `SUPPORTED_MODELS`.
- **Flagged follow-up (not done here):** the model map's
  machine-readable twin, `emulator/models.ts`, still carries
  chip `"1563E"` for the V6 row. Syncing it to `"AB1563E"` is
  a one-line change for the emulator track next time that tree
  is touched (it was another track's live work area during
  this integration, so it is deliberately left alone here).

### 21.2 ROFS-only post-flash note — **adopted via the shared path; fact recorded in our docs**

Behavioural fact: a ROFS-only package writes only the
chime/voice-prompt partition; the CM4 partition — and with it
the device-reported OS version string (`0x1C07`) — is
intentionally unchanged by the flash. Verify via the `0x0431`
ROFS digest or by listening for the new chimes. Upstream's
detector: single mover with dst ∈ {`0x46F000` (AB1571AM),
`0x1EA000` (AB1561M), `0x1A6000` (AB1562)} — the same ROFS
bases as our dump presets — or a version string ending in
`FS`.

Our side: the messaging lives in the shared `FirmwareTab`
completion path, so it now fires correctly for the catalog's
ROFS-only chime packs (the Max data-only packs among them) —
and, verified by the parse-all assertion running over the
fork's full bundled catalog (preserved `ultra-v150/` set
included), it does **not** fire for our Custom packages (four
movers each; tags end `.CUSTOM.v2`). The fact is also recorded
in `docs/firmware-analysis.md` §6 (ROFS-only packages). No
device or emulator change is implied: the predicate is
host-side messaging only.

### 21.3 macOS picker guidance — **noted-only**

Host-side connect UX: `macPickerHint` session state (set when
a Web Serial attempt ends unconnected on macOS, plus a bridge
probe), a `ConnectPanel` notice offering Bridge / BLE (Beta),
EN + ZH copy. It touches no flow we share — the emulator
toggle connects through `DemoTransport`, not Web Serial, and
the hint is keyed to the webserial path on macOS only. No
fold-in.

## 22. Merge notes (Part VI)

- **Conflicts: 3 files, all in the dumper overlap** —
  `dumper.ts` and `transport.ts` were comment-only (identical
  code both sides); `protocol.test.ts` was assertion-structure
  only and was unioned (§20). All other upstream files
  auto-merged (`package.json`, `ConnectPanel.tsx`, `i18n.tsx`,
  `fota.ts`, `models.ts`, `settings.test.ts`, `session.tsx`,
  `FirmwareTab.tsx`, `util.ts`).
- Diff-verified untouched: the Custom firmware section +
  manifest twins, `emulator/` (merge side), `decomp/`,
  `scripts/ci/`, `.github/`, our MagicPairing module, the
  settingsBackup / yfySettings device tests, the boot-region
  dump button + sources, and the dumper wire-format tests.
  Other tracks' uncommitted `emulator/*` / `dsp-emu/*` work in
  this tree was not touched, staged, or committed.
- Verification (scoped per the maintainer's process change —
  the full suite runs once, centrally, at integration):
  `tsc --noEmit` clean; targeted suites — dumper + settings +
  settingsBackup + yfySettings + dspControls + customFirmware
  (src + emulator) **36/36**, `protocol.test.ts` standalone
  **41/41** (incl. the unioned wire test and the
  `isRofsOnlyFotaPackage` parse-all assertion over the fork's
  full catalog); CI staging simulation (fresh temp HOME,
  env-only keys, pinned toolchains): `verify-source-firmware.sh`
  exit 0 — reference report **26/26**, "Source firmware build
  verified."; `build-custom-firmware.sh` exit 0 — "check OK:
  rebuild matches the committed packages + manifest" from a
  stock-only staged corpus.
- Commits on fork main: the 2-parent merge, then the reuse
  fold-in (model-map + firmware-analysis + this inventory) as
  a separate commit.
- New upstream head: `4b97dacd2a19423319fd7e0a341a434f423fab85`
  (v1.10.3).

---

# Part VII — Upstream v1.10.4

Scope: upstream range `4b97dac` (v1.10.3, last integrated) →
`e25f36b`. Upstream commits: `9bfea91` (v1.10.4), `e25f36b`
(CodeRabbit chore). Merged into fork main as `5aaf6aa` under the
standing rule (always merge and adapt upstream changes to our
format), at the maintainer's direct request. Range totals:
6 files, +110 / −9. No `public/firmware/` changes: no packages
added, modified, or removed; no protocol, dumper, or NVKEY
changes.

## 23. The two commits at a glance

### v1.10.4 (`9bfea91`) — primary BLE Connect on mobile browsers + mobile guide

| Area | What landed |
| --- | --- |
| Connect UX | `ConnectPanel.tsx`: when Web Serial is unsupported but Web Bluetooth is supported, the primary Connect button now routes to BLE (`preferBle`) with the BLE label/ready copy; iOS detection (incl. iPad "MacIntel + touch") shows a Bluefy guidance notice when neither transport exists on iOS. Rides the pre-existing `webbluetooth` connect kind — `session.tsx` and the transport layer are untouched. |
| Copy | `i18n.tsx`: new keys `connect.readyInBleBrowser`, `connect.iosBluefyTitle/Body/Cta` (EN + ZH); `connect.unsupportedBrowser` reworded to cover Android/Bluefy. `README.md`: per-platform Quick Start (desktop / Android Chrome / iOS Bluefy), noting BLE FOTA ≈15–20 min vs ≈8 min on desktop RFCOMM. |
| Version | `package.json` → 1.10.4; macOS bridge `BRIDGE_VERSION` 1.10.2 → "1.10.4" (the bridge constant had lagged the app version by one release; now aligned). |

### `e25f36b` — CodeRabbit PR review configuration

`.coderabbit.yaml` only (33 lines): upstream's hosted PR-review
automation config. Inert in the fork (we do not run CodeRabbit;
fork work lands by direct push, no PRs). Kept as merged — it is
part of upstream's tree and costs nothing.

## 24. Reuse review (standing rule, extended)

### 24.1 Primary BLE connect — **adopted via the merge; adapted to the emulator toggle**

Host-UX only: no wire-format, command, or settings change rides
with it — the BLE-primary button calls the same
`connect("webbluetooth")` the Beta button already used, so the
virtual device, the DSP-control surface, and every emulator
track see the identical session surface as before. The one
adaptation is ours (§25): upstream's `preferBle` is gated on
`!emulatorOn` so the virtual device keeps precedence over the
new BLE preference, exactly as it already took precedence over
bridge/serial in the label and readiness lines (the session
layer's `selectConnectKind` would override the kind anyway;
the gate keeps the button's label/disabled logic honest).

Practical note for our own testing: the Android-Chrome path
upstream describes is the same no-computer route the
maintainer's phone uses — Studio on Android Chrome can now be
the primary connect surface there, with the Lab evidence dump
(Task CJ) one tab away once connected.

### 24.2 Everything else — **noted-only**

- The README's BLE FOTA timing figures (~15–20 min BLE vs
  ~8 min desktop RFCOMM) are upstream's; recorded here as the
  expectation to set when flashing from a phone, not a measured
  figure of ours.
- `.coderabbit.yaml`: no fork action (§23).
- Nothing in this range touches the firmware images, the
  storage/dumper surface, NVKEY semantics, or the YFY channel —
  so there is no material for the emulator, decomp, DSP, or
  MagicPairing tracks to fold in, and no catalogue entries to
  add (no packages shipped).

## 25. Merge notes (Part VII)

- Conflicts: one file, `src/components/ConnectPanel.tsx`,
  two hunks — both union cases against our emulator toggle:
  (1) the disabled-state definitions (ours: `serialDisabled`
  accounts for `emulatorOn`; upstream adds `preferBle`) —
  resolved as both, with `preferBle` gated on `!emulatorOn`
  (§24.1); (2) the primary button's label ternary (ours: the
  "Connect virtual earbuds" branch; upstream: the BLE
  connecting/label branches) — resolved as the full union,
  emulator label first, then bridge, then BLE, then serial.
  All other upstream files auto-merged (`package.json`,
  `i18n.tsx`, `README.md`, `AirRepsBridge.swift`,
  `.coderabbit.yaml`).
- Diff-verified untouched by the merge (delta vs pre-merge
  main is exactly the 6 upstream files): the emulator tree,
  the Custom firmware section + manifest twins,
  `scripts/build_custom_firmware.py` + `scripts/ci/`,
  `.github/workflows/pages.yml`, the source-only `decomp/`
  tree, the boot-region sources, the Lab-tab evidence dump
  button + `src/lib/dumper*` + `zipStore`, and the dumper
  wire-format tests. Our MagicPairing module tree
  (`decomp/src/magicpairing/**`) verified byte-identical
  before/after the merge (tree hash
  `d81ede8fed97339e…` both sides) — no rename-detection
  carry-over. The maintainer's personal name appears nowhere
  in the merged delta.
- Verification (scoped per the process rule; the full suite
  runs once, centrally, at integration): `tsc -b` clean;
  targeted suites — dumper + zipStore + LabTab + i18n +
  session **30/30** (i18n parity confirms our Lab evidence
  keys and upstream's new connect keys coexist EN+ZH);
  `scripts/ci/build-custom-firmware.sh` exit 0 — "check OK:
  rebuild matches the committed packages + manifest" for all
  three models from the stock-only corpus.
- Other tracks' uncommitted work in this tree (a CM4 decoder
  differential in `emulator/cm4.ts` + `emulator/tools/`) was
  not touched, staged, or committed by this merge.
- Commits on fork main: the 2-parent merge (`5aaf6aa`), then
  this inventory as a separate commit.
- New upstream head: `e25f36bf4f12ee06aa18b9af12597724eca3acd1`
  (v1.10.4 + CodeRabbit chore).
