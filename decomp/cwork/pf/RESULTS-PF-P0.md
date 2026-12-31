# RESULTS-PF-P0 — Phase 0: inventory + identification of the two new Apple firmware archives

Date: 2026-12-31. Local analysis only; nothing executed from the archives, nothing uploaded, no ledger/package change, nothing flashed. Tooling: `apple-firmware/tools/uarp_parse.py` format logic reused (reimplemented inline in scratch scripts `pf-scratch/pf0.py`, `pf1.py`); plists parsed with Python `plistlib`. Every identification below carries its evidence; inferred items are labelled **inferred**.

## 0. Headline verdicts

1. **zip2 is not new.** `aec064f2…_1_wvm9.zip` is **byte-identical to the standing corpus Pro 3 bud OTA**: zip SHA-256 `cbfe1a82638fbc9a52f0f054b730bbc158fcf10745a68cb0dc705622ed1e9b2a` = corpus `AirPodsPro3_9.1.47_9B47_A3064.zip` (PA-P0 record), size 12,531,705 B both. Its `firmware.uarp` SHA-256 `816e1850…` also equals the corpus extracted UARP.
2. **zip1 is the standalone Pro 3 CASE asset — the asset the prior programme never had.** `7eb62b86…_0_1qhy.zip`, SHA-256 `3ad0de779ca60540795e96388d29193ff7963be3f24b832d2cb711b2a5046201`, 12,531,641 B. Evidence §2.
3. **The two `.uarp` files are NOT byte-identical** despite equal length (17,887,014 B): zip1 `aaac905b1a41fb87ac0677274b1c6c566c7e8c5a02bdcafc6fca243f5a520079` vs zip2 `816e1850d861bdad1d5cb063ca6d62ac2e17bb65b55cdef118807c3e3ac17190`. Difference is confined to the FTAB and CTAB payloads, and inside those to their trailing IM4M regions — all firmware code/data segments are byte-identical (§4).
4. **Same build, not a new build.** Both bundles: build `9B47`, train `GongB`, superbinary version 9.1.47.0, board `b788ap`, CPID 8214 (`0x2016`), platform `t2016`, `SupportedProductTypes = AirPods3,4`. This is the corpus 9B47 component set, plus the case-asset packaging of it.

## 1. Archive inventory (every contained file)

### zip1 — `7eb62b86ae8a9c7296800febac6905cc93badba6_0_1qhy.zip` (12,531,641 B, sha256 `3ad0de77…46201`)

| `Info.plist` | 1011 | `7c846cd43f384d23d4dc3054925d6b9eed16a38360da89662e252807522f09b9` |
| `version.plist` | 482 | `568265692abf62b95d21c75c7013a9ca9d67bf99d126ecd14bee97b9c5de6fd0` |
| `META-INF/com.apple.ZipMetadata.plist` | 173 | `6fc1cf712697f86cd8e110fa7c2e6e768bb5283fa1e67a6481322186baf466e3` |
| `AssetData/Firmware.acsw/BuildManifest.plist` | 25634 | `b2459d19136762df311df60a287ec11f1078eef1a700c6b649725217ef415a64` |
| `AssetData/Firmware.acsw/Info.plist` | 524 | `d771771610a0207cedf36eef3fe72b921ef2de94797e2ffd72b177a44f252381` |
| `AssetData/Firmware.acsw/Restore.plist` | 965 | `a28ed6cd70b794125a04e9a022dbe6da15f61c9bebc381aad7ff86bf91d99271` |
| `AssetData/Firmware.acsw/firmware.uarp` | 17887014 | `aaac905b1a41fb87ac0677274b1c6c566c7e8c5a02bdcafc6fca243f5a520079` |
| `AssetData/Firmware.acsw/version.plist` | 482 | `568265692abf62b95d21c75c7013a9ca9d67bf99d126ecd14bee97b9c5de6fd0` |

### zip2 — `aec064f25e2331e51875936ad5cf7dcd3e9c196d_1_wvm9.zip` (12,531,705 B, sha256 `cbfe1a82…9b2a` = corpus Pro 3 OTA)

| `Info.plist` | 1065 | `ed23ed1764e0e84a8d4f704051ffe054a3c1fb24abb00a982a3553df671de878` |
| `version.plist` | 500 | `5f277ab4fcf300854595d4c7eef2b327c78db90d14ae070b62b9475d3210ae4e` |
| `META-INF/com.apple.ZipMetadata.plist` | 173 | `dbd08328c378566d8868776b8d5d5b31d9293657b3b7e5f3f5ae79e23aec6a11` |
| `AssetData/Firmware.acsw/BuildManifest.plist` | 25629 | `357514fda888968e8e1b70b2a72a996128d3c5e7ff3afd30e1f2c74707ee6f31` |
| `AssetData/Firmware.acsw/Info.plist` | 571 | `7de5f340a73e2b460beb77cc4d9f75c152f00ee24cca994e96371bca7fd27c06` |
| `AssetData/Firmware.acsw/Restore.plist` | 965 | `a28ed6cd70b794125a04e9a022dbe6da15f61c9bebc381aad7ff86bf91d99271` |
| `AssetData/Firmware.acsw/firmware.uarp` | 17887014 | `816e1850d861bdad1d5cb063ca6d62ac2e17bb65b55cdef118807c3e3ac17190` |
| `AssetData/Firmware.acsw/version.plist` | 500 | `5f277ab4fcf300854595d4c7eef2b327c78db90d14ae070b62b9475d3210ae4e` |

Zip-entry CRCs and the full machine record are in `~/workspace/airreps/pf-scratch/report.json`.

## 2. Identification — which archive is what, proved how

### zip1 = standalone AirPods Pro 3 charging-case asset (model A3122) [PROVEN from plists]

Quoted verbatim from zip1's plists:

- Top-level `Info.plist`: `CFBundleIdentifier = com.apple.MobileAsset.UARP.A3122`; `CFBundleName = A3122-FirmwareUpdate-9.1.47.0`; `MobileAssetProperties.DeviceName = A3122`; `Build = 9B47`; `FirmwareVersionMajor/Minor/Release = 9/1/47`.
- Bundle `AssetData/Firmware.acsw/Info.plist`: `CFBundleDisplayName = AirPodsCase`; `CFBundleIdentifier = com.apple.accessory.updater.payload.A3122`; `CFBundleShortVersionString = 9.1.47.0`; `FirmwareImageFile = firmware.uarp`.
- `version.plist` (both copies identical, sha256 `56826569…e6fd0`): `ProjectName = UARPSuperBinaryRTKitOS`, `BuildVersion = 1824`, `SourceVersion = 127040003000001` — a different project/build line from the bud asset's `RTKitOSPlatform` / `29` / `3431046004000000`.
- `BuildManifest.plist` `Info.ImageName = B788_b747AccessoryFirmwareAsset` (bud asset: `B788AccessoryFirmwareAsset`). All 296 flattened manifest keys otherwise equal, **including every component digest** — the manifest's FTAB component digests (ACIBT/AOP/BVER/…) are identical between the two bundles.
- A3122 is the Pro 3 case model number (prior evidence: case-keyed CMAP/TMAP inside the bud UARP, `case-analysis-apple-part.md` §0.3/§1.3; re-verified here: this bundle's CMAP and small TMAP contain only `A3122`, §3).

### zip2 = AirPods Pro 3 bud asset (model A3064), duplicate of corpus [PROVEN]

- Whole-zip SHA-256 equals the corpus OTA on record (PA-P0). Its plists read `com.apple.MobileAsset.UARP.A3064`, `DeviceName = A3064`, bundle display name `Bluetooth Headset Firmware Update`, identifier `com.apple.accessory.updater.payload.A3064`.

### Shared restore identity [PROVEN]

Both bundles' `Restore.plist` are byte-identical (sha256 `a28ed6cd…9271`, 965 B): `SupportedProductTypes = AirPods3,4`, DeviceMap `b788ap`, CPID 8214, platform `t2016`, `ProductBuildVersion = 9B47`. Even the case asset restores against the **bud SoC identity** — consistent with the case being updated via the buds; there is no separate case restore identity in either bundle. BuildManifest in both contains only `AudioAP1,*` FTAB components, no case identity (same finding as prior work).

## 3. UARP superbinary parse (both bundles)

Format v3, header 44 B, payload table ends at offset 804, `payloadsDataLen = 17881231`, superbinary version `(9, 1, 47, 0)`, **19 payloads**, identical table (tag/version/offset/length) in both bundles. Payloads of zip1 (= zip2 except FTAB/CTAB hashes, §4):

| Tag | Version | Offset | Length | SHA-256 | Head (16 B, hex) |
|---|---|---|---|---|---|
| AUCH | (0, 0, 3, 3) | 11589 | 50776 | `c920afa3647a5018810de183bd3213b85ced581730fe19b4f72052ab9c1bb42a` | `01001863000000006175636800000303` |
| AUDT | (0, 0, 1, 0) | 62365 | 12758 | `b83b0a3e7d92771410d1f69a1bfbe3a5504a4d2fa80b6c6d72efdf5a4d46e585` | `0100d71800c800006175647400000100` |
| AUER | (0, 0, 3, 2) | 75123 | 16696 | `516d6365aa11a56e9933d25ea5fe4a7df51be22dc8e82abdba15bb01f9f776fa` | `01008820000000006175657200000302` |
| AUFM | (0, 0, 2, 3) | 91819 | 42718 | `f01a900c5b094f91ed5cf2b0982f030e1693511b8b7dfbb3523c92c92f444424` | `01005b5303ae03006175666d00000203` |
| AUFR | (0, 0, 3, 2) | 134537 | 20890 | `e1eb518e6cc843c89364109d4788226427f374b4400c0cce7e5df49035cce6a9` | `0100b928000000006175667200000302` |
| AULB | (0, 0, 3, 2) | 155427 | 45876 | `6c4c1091982dcb3e35c8bac990e5f157b20a5a7488ee27dfc39954335f063578` | `010086590000000061756c6200000302` |
| AUPC | (0, 0, 3, 2) | 201303 | 16788 | `72636592086ec055ff3156d9ecd4f748afce299643dbdd4ac984688e6b8cf0bf` | `0100b620000000006175706300000302` |
| AUPS | (0, 0, 3, 2) | 218091 | 31276 | `1203cbab86cb94276c2a99e4c01d3d2fd879dd54fcbd190b37dfe5c034ea7cad` | `0100023d000000006175707300000302` |
| AUUF | (0, 0, 1, 3) | 249367 | 23394 | `b3c0a5958b69d9afbd98203954f025e075e0e72243000e2f7ce27823e9d92e7b` | `01009d2d03c800006175756600000103` |
| AUUT | (0, 0, 3, 3) | 272761 | 35460 | `4fb1059b85f9cbf1d1686f1b7dc74da427debd120f9a94084259aafecc048fca` | `01002e45021f03006175757400000303` |
| BAPP | (91, 2, 0, 0) | 308221 | 102464 | `9917b117e4cdfdc4062457559a192e6df291d8544cdc88cd02a11feead3cc606` | `0000000009190020f1190020a1190020` |
| CMAP | (91, 224854062, 4194304, 29) | 410685 | 1116 | `f7a7fee4d1117efd41f9bb3f9d923c8af11f2ad3faddf56cee863818c79f19a7` | `62706c6973743030d401020304050607` |
| CTAB | (91, 224854062, 4194304, 29) | 411801 | 6530464 | `1a4c5aa353d39efab9025b53221930b829b33f8314feed3243e1657cd2008c4f` | `00010000000035584000ffff08000000` |
| FTAB | (91, 224854062, 4194304, 29) | 6942265 | 8413184 | `0d5690145dfc01febae88beb697d4175243429aa012051d250923a44b9959009` | `00110009ffffffff0000000000000000` |
| NERF | (91, 2, 0, 0) | 15355449 | 402712 | `f0b305ad7c5f67104217a2a1165411b01af7f09f2df0f6868002741b72e8ae4b` | `00040020810a000015070000610a0000` |
| ROSE | (91, 224854062, 4194304, 29) | 15758161 | 896868 | `c810bf5482c390a04f8eccecbf524382d6c1968990b4178dd68f6d2c36b98f37` | `00000000010000000000000000000000` |
| STFW | (91, 2, 0, 0) | 16655029 | 624192 | `f00db358e4d029b204b764b192a9b59f5efc1c962467eac2b74e8223bad0af42` | `0000000009510008f1510008a1510008` |
| TMAP | (91, 224854062, 4194304, 29) | 17279221 | 69454 | `858f40f260ccfab3ef4b91616270f9577e29c5b08a201b484b6400a265cb027c` | `62706c6973743030d400010002000300` |
| TMAP | (91, 224854062, 4194304, 29) | 17348675 | 532556 | `41562884119bbcc907a387b5814f0548ba48c47fd6754cd8a39f1f8d2c66b1d2` | `62706c6973743030d400010002000300` |

Format markers: CMAP/TMAP heads `62706c6973743030` = `bplist00` (binary plists). FTAB head `00110009ffffffff…`; BAPP head words in `0x2000xxxx` RAM range and STFW in `0x08005xxx` flash range (Cortex-M vector-table form, as prior work found). AU** heads embed their lowercase names (`auch`, `audt`, …) at +8.

Model keys inside the maps (string scan, this run): CMAP (1,116 B) contains only `A3122`; TMAP #1 (69,454 B) only `A3122` (case telemetry map); TMAP #2 (532,556 B) contains `A3063`, `A3064`, `A3065` (bud map). Same as corpus (payloads byte-identical).

## 4. Bundle-vs-bundle and corpus comparison

- zip1 FTAB segments: segment table identical to zip2/corpus (38 entries incl. the `rkosftab` pseudo-entry; 37 real segments `rkos…bver`); **every segment byte-identical** (per-segment SHA-256 compared, zero differing segments). Last real segment `bver` ends at 8,407,552; the appended IM4M begins at 0x804A06 = 8,407,558.
| FTAB | zip1 `0d5690145dfc01febae88beb697d4175243429aa012051d250923a44b9959009` vs zip2/corpus `28297df57fbca969bf9383c3362edc884b0e547ac58cf8723f9a4ac346631aa5` | 403 B differ, ranges 8407756-8407775, 8409150-8409264, 8409266-8409533 (3 ranges) |
| CTAB | zip1 `1a4c5aa353d39efab9025b53221930b829b33f8314feed3243e1657cd2008c4f` vs zip2/corpus `c59717601d30663c5ea19a27481ef64c12b1615ea83262ca1fa45850f2e992fe` | 403 B differ, 6 ranges, all within final 2,716 B (first diff at 6527748 of 6530464) |
| all other 17 payloads | identical SHA-256 zip1 = zip2 = corpus Pro 3 carves | 0 B differ |
- FTAB diff location: first differing byte 8,407,756 — **inside the trailing IM4M** (198 B after its start), i.e. in manifest/signature bytes after the last segment. No code or data byte differs.
- CTAB diff location: confined to the final 2,716 B; CTAB's internal segment table is in the encoded form prior work documented and was not decoded here, so the sub-region is **inferred** to be the analogous trailing manifest/signature region (evidence: position only — final 0.04% of the payload, first 6,527,747 B identical).
- Corpus: zip2 = corpus exactly (whole-zip hash). zip1 vs corpus carves: 17 of 19 payloads byte-identical to `carved_Pro3_9B47/`; FTAB/CTAB differ only as above. Corpus FTAB prefix on record `28297df5…` (PA-P0) is zip2's FTAB, not zip1's (`0d569014…`).
- Zip-level size delta (zip1 64 B smaller compressed) and the uncompressed delta (extracted sums 17,916,285 vs 17,916,417 = −132 B; ZipMetadata `TotalUncompressedBytes` 17,916,112 vs 17,916,244, each exactly 173 B less = the ZipMetadata file itself, uncounted) are fully accounted for by the plist differences: top `Info.plist` −54 B, `version.plist` −18 B in each of its two copies, bundle `Info.plist` −47 B, BuildManifest +5 B. The UARP payloads are equal-length throughout.

## 5. Case payloads

Present in **both** bundles (they ride inside the bud superbinary, as prior work proved): `CTAB` (6,530,464 B, case firmware bundle), `BAPP` (102,464 B, case board-application processor), `STFW` (624,192 B, ST case-MCU). No `STFC` (that was Pro 2-only in the corpus). All three were **already in the corpus** — BAPP and STFW byte-identical in zip1, zip2 and corpus; CTAB identical except the trailing-region bytes in zip1 (§4).

**What is new to the programme is not a payload — it is the packaging:** the standalone A3122 MobileAsset (zip1) whose entire payload set is the 9B47 set. No new case component, tag, or build appears in either archive. The case asset's UARP still contains the full bud FTAB and all bud payloads; a case-only payload subset does not exist in this material [PROVEN by the payload table, §3].

## 6. Verdict on the prior case-analysis premise

**CONFIRMED, with one refinement.**

- Confirmed: the `.acsw` bundles previously on disk are the buds' assets (A3064); retail case firmware rides inside the bud OTA as CTAB/BAPP/STFW; the standalone Pro 3 case asset had never been downloaded. zip2 re-proves the first two (it *is* that corpus bundle, byte-for-byte).
- Refinement: the standalone case asset now exists (zip1, A3122), and it is **not** a case-only firmware image. It is a second MobileAsset packaging of the *same* 9B47 superbinary — same 19 payloads, same segments, same restore identity (`AirPods3,4`/`b788ap`) — differing only in asset metadata (A3122 identifiers, `AirPodsCase` display name, `UARPSuperBinaryRTKitOS` version line, `B788_b747` image name) and in the IM4M trailing bytes of FTAB/CTAB. So "buds vs case" framing is right at the *asset* level and wrong at the *payload* level: both assets deliver the whole system.
- Nothing in either archive contradicts the prior findings on TMAP (telemetry maps), version-locking of case and buds, or the absence of a case restore identity.

## 7. UNIDENTIFIED (listed, not guessed)

- The exact IM4M sub-field(s) differing in FTAB/CTAB trailing regions (signature vs manifest property bytes) — not decoded; only the region and byte count (403 B each) are established.
- CTAB internal segment-level diff — impossible until CTAB's encoded segment table is decoded; payload-level position evidence only.
- Why two separately-signed IM4M variants of the same segments exist (per-asset personalization is the obvious candidate) — **inferred, not proven**; no field in the plists/manifests names a reason. The one manifest difference, `ImageName …_b747…`, is recorded as a fact without interpretation.

