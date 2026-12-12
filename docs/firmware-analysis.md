# TigerBuilder / Airoha Firmware Analysis — AirReps Studio

Scope: **TigerBuilder (TB) / Airoha only** (YFY, AB1571AM / AB1562AE). Huilian and HR are out of scope.
Date: 2026-12-12. All findings are from the sources cited inline; unknowns are marked as such.

## Baseline

- Fork baseline: **`Xpl0itU/airreps-studio` @ `91a25b34ba93d39cb809973dd64386c14415047b`** (v1.4.0, same as upstream `airpodsreplicas/airreps-studio` at fork time). All emulator work is in new files under `emulator/` and `docs/` to minimise conflicts with the daily upstream sync; no `src/` files were modified.
- Upstream sources analysed: `src/lib/race.ts`, `fota.ts`, `yfy.ts`, `models.ts`, `firmwareVerify.ts`, `dumper.ts`, `transport.ts` (DemoTransport), `peq.ts`, `battery.ts`, `src/demoFota.ts`, `src/session.tsx`, and `scripts/build_*.py` / `verify_*.py`.

## 1. Firmware inventory (org hunt)

The GitHub org `airpodsreplicas` has exactly **3 public repos**. Only one contains firmware:

| Repo | Firmware? |
|---|---|
| `airpodsreplicas/airreps` (guide, ~467 MB) | **None.** Complete recursive tree (1,441 entries, not truncated): 0 `.bin`, 0 `.dfu`, 0 `.zip`, 0 `fota`/`AB157`/`v7tb` paths. 18 `firmware` hits are all a how-to article + OG images. No releases. |
| `airpodsreplicas/airreps-popup` | **None.** Pure-Python RACE settings tool (popup setting id 3, serial NVKEY 0xFB01) for Pro 3 V7 TB. No binaries, no releases. |
| `airpodsreplicas/airreps-studio` | **6 FOTA packages** in `public/firmware/` (below). 7 releases (v1.0.0–v1.4.0) carry only app dist zips + SHA256SUMS — no standalone firmware assets. |

External reference found in code (not in the org): the official FlyCC FOTA server `http://twsfota.198509.xyz/tws_fota_bin/AB157x/<project>/<chip>/…` (`src/lib/fota.ts`), and a referenced full dump name `v7tb-reference-8B41-full.bin` (bootloader reference, **not present in any org repo — missing**).

### The 6 packages (copies in `~/workspace/airreps/firmware/`, outside this repo)

Whole-file SHA-256 / size, plus the catalog identity. Note: `models.ts` `sha256` is **not** the whole-file hash — it equals the header field, i.e. SHA-256 of `file[0x100:]` (verified for all 6).

| File | Size (B) | Whole-file SHA-256 | Header SHA-256 (= catalog `sha256`) | Version (TLV 0x0013) | Project |
|---|---|---|---|---|---|
| V310.1.705.59_fota.bin | 1,601,920 | `0fcdac7dcb2796e792811268cc6e22719f26db4f516f4b474ae1f727161d30d9` | `65fed16752268def939662fa419bb23eb45925d910f79778bae5c8b106a7613e` | V310.1.705.59.CC | S705 |
| V310.1.705.59_ultra_fota.bin | 1,593,600 | `a43d0cd07319f135ac0eb8e1e49d7756487e684ef1abc587f383cced676837c2` | `8662ea874617c5e1c5e734a0430f4071a14024f4408efd26dfc347183e0dce9d` | V310.1.705.59.ULTRA | S705 |
| V310.1.865.10_fota.bin | 1,624,576 | `47e72be03d235be7607bf3ec632df9a8120a7c6a1815623709a33dbfcad44615` | `501929cdaa99ecb82fff7d6f1c1aef5aee372d15c0bd63cc085697d2c9ecd89b` | V310.1.865.10.CC | S865 |
| V310.1.865.10_ultra_fota.bin | 1,615,616 | `46beacca3cd23c6b1ad323ac5b915b372e1fcb8141e2efe40c3feb8b9bfb0d66` | `5b514ba4f12ba3656da176453e1bafd862d4f3d646082973c33744f4f82a1e41` | V310.1.865.10.ULTRA | S865 |
| V310.1.865.10_popup_patched_fota.bin | 1,577,216 | `9a5ae6ac338787737ace649ad05a1aea0a105fdc632fc82d3cd62df38aefea8b` | `38793ed3141774f75d27fd039815ceca15a1539c0a24161f38970a4d51b44f99` | V310.1.865.10.PATCH | S865 |
| V310.1.865.10_arcade_fota.bin | 1,584,128 | `b2f6a7cd3b7befba480566ea50d7f9c60f8e5fe52b8884c5044e1aad0e9ddd73` | `1f5ba9c5954fcf07886fbdeceb82b477767630ce07a52792c7494c4ae1d13ae6` | V310.1.865.10.ARCADE | S865 |

All 6: chip TLV `AB1571AM_Earbuds`, board `earbuds_ref_design`, compression type **2**, NVDM-incompatible flag `0x00F0 = 1`.

## 2. FOTA package format (header layout, byte-exact)

Parsed by `parseFotaPackage()` (`src/lib/fota.ts`); independently reimplemented in `emulator/fotaPackage.ts` and byte-matched on all 6 samples (see §7).

| Offset | Size | Meaning |
|---|---|---|
| `0x000` | 32 | SHA-256 of `file[0x100:]` (header TLV block + payload) |
| `0x020–0x0FF` | 224 | Padding (0xFF in samples) |
| `0x100` | … | TLV records `[type u16 LE][len u16 LE][value]`, terminated by type `0x0000`/`0xFFFF` or `0x1000` bound |
| `0x106` (inside TLV 0x0011's value area as stored in the raw header block) | 8 | Payload descriptor used by the community builders: `[payloadOffset u32 = 0x1000][payloadLength u32 = fileSize − 0x1000]` (`scripts/build_ultra_launch.py: unpack()`) |
| `0x1000` | rest | Payload: **AES-CBC encrypted, then LZMA** (see §3) |

TLVs observed in every sample, in order:

| Type | Len | Content |
|---|---|---|
| `0x0011` | 10 | Basic info; byte 0 = compression type (**2** = LZMA+AES, corroborated by unblob's Airoha handler: 0=NONE, 1=LZMA, 2=LZMA_AES) |
| `0x0013` | 28 | Version string, NUL/0xFF padded (e.g. `V310.1.865.10.CC`) |
| `0x0012` | 52 | Mover table: `count u32` + per mover `[srcOffset u32][length u32][dstAddress u32]` × 4 |
| `0x0014` | 132 | Region SHA-256s: `count u32 (=4)` + 32-byte digest per mover region (of the **unpacked** regions) |
| `0x0020` | 16 | Target chip ASCII: `AB1571AM_Earbuds` |
| `0x0021` | 18 | Target board ASCII: `earbuds_ref_design` |
| `0x00F0` | 1 | NVDM-incompatible flag (=1 in all samples) |

### Mover table (identical structure in all 6; lengths differ S705 vs S865 only in mover[1])

| # | TLV srcOffset | Unpacked offset (src − 0x1000) | Length | Dst (flash, masked) | Region |
|---|---|---|---|---|---|
| 0 | `0x1000` | `0x000000` | `0xA8000` | `0x014000` | Bootloader / FOTA mover region |
| 1 | `0xA9000` | `0x0A8000` | `0x19D000` (S865) / `0x195000` (S705) | `0x1CA000` | **CM4 application** |
| 2 | `0x246000`/`0x23E000` | `0x245000` | `0x020000` | `0x408000` | NVDM (settings/serial/ANC) |
| 3 | `0x266000`/`0x25E000` | `0x265000` | `0x032000` | `0x46F000` | ROFS (MP3 chimes & voice prompts) |

Unpacked image total: `0x297000` (S865) — exactly the segment bounds `BOUNDS = (0, 0xA8000, 0x245000, 0x265000, 0x297000)` in `scripts/build_ultra_launch.py`, whose `mover_hashes()` SHA-256s those 4 segments and compares them to header bytes `0x16E–0x1EE` (= TLV 0x0014 digests). Region SHA-256s per file are asserted in `emulator/emulator.test.ts` (e.g. stock 865.10 CM4 = `cc95be57…ecb10f20`, ROFS = `2f7b8123…5777dde1`).

## 3. Payload protection — why there is no plaintext code in the .bin

- Whole-file entropy ≈ **8.000 bits/byte**; per-mover entropy 8.000 for movers 0–1 (movers 2–3 in *file* space are beyond EOF — TLV offsets are unpacked-space, §2). No meaningful strings in the file body (only the header TLV strings); no ID3/ZIP/XZ/Zstd magics; `file(1)` reports just "data".
- `scripts/build_ultra_launch.py: unpack()` shows the transform: `payload = AES-CBC-decrypt(file[0x1000:])`, then `lzma.decompress(payload, FORMAT_ALONE)`. `pack()` re-encrypts an LZMA1 stream (lc=3, lp=0, pb=2, dict 0x4000, `FORMAT_RAW` with a hand-built 13-byte ALONE header `5D 00 40 00 00 <unpackedLen u64>`) padded with 0xFF to a 256-byte multiple.
- **The AES key/IV are not in this repo.** All three builder scripts read `FOTA_KEY_HEX` / `FOTA_IV_HEX` from the environment ("Supply the local FOTA packer's … through the environment"). Plain LZMA decompression of the payload fails, as expected.
- **Consequence:** without the community packer's key/IV (or a flash dump taken over RACE 0x0403 from a running bud, cf. `dumper.ts`), the CM4 code cannot be recovered from these packages, and CPU-level execution/emulation of the real firmware is blocked. This is the single biggest blocker for "100 % accurate" execution emulation.

## 4. What the unpacked image contains (from the builder scripts — disassembly-derived)

The `scripts/build_*.py` files are the community's own byte-patch record against the *unpacked* 865.10 / 705.59 images, with flash addresses (XIP base 0x08000000; `BASE = 0x08122000` maps unpacked offset 0):

- **ISA: ARM Cortex-M4, Thumb-2.** Patches are Thumb-2 code, e.g. popup gate at `0x08263B0C`: stock `73B5114C` → `01207047` (`movs r0,#1; bx lr`). `build_ultra_launch.py` also mentions an optional unpacked output "for Unicorn ARM verification" — i.e. the community verifies patches with the Unicorn (ARM) emulator.
- **NVDM region** (unpacked `0x245000–0x265000`): 32 sectors × 4 KiB, each starting `NVDM`, containing 320 records. Record header 20 B (`<BBBBHBBHBBII`), names like `AB15\0FC06\0` (group `AB15`, item = NVKEY id), payload, 2-byte checksum (separate even/odd byte sums per section, verified by firmware at `0x81E64C0` in builder comments). Keys patched there: 0x3901/0xF202/0xF203 (names), 0xFC06 (version).
- **ROFS region** (unpacked `0x265000+`): header `ROFS` + `[used, used, fileCount]` u32s, 35 files, 72-byte directory entries (resource id u16 @0, name 32 B @4, offset/length @40), 4-byte-aligned contents — stock MP3 chimes (`YFY_NT_*.mp3`), `en-US.bin`/`zh-TW.bin` voice-prompt tables, `vpConfig.bin`.
- **CM4 code landmarks (865.10):** AACP capability packet at `0x0830AE32`, volume-swipe handler at `0x0824FE24`, default-name rodata at `0x0831788C` ("cc ultimate", 4 occurrences total incl. NVDM).
- **DSP:** a second core (Cadence Tensilica HiFi Mini per Airoha's product page; Airoha's list page inconsistently says HiFi 5 — unresolved) runs ANC/audio; no DSP binary is separately identified in the FOTA regions analysed. Unknown.

## 5. Flash / memory layout (as evidenced, not from a datasheet)

Internal SPI flash, 8 MB (`dumper.ts` full-8mb preset). RACE addresses mask bit 27 (`0x08000000`); build scripts use the unmasked XIP form.

| Address (masked) | Region | Evidence |
|---|---|---|
| `0x000000` | Bootloader & partition table (80 KiB preset) | dumper.ts |
| `0x014000` | Mover region 0 dst (0xA8000) | TLV 0x0012 |
| `0x1CA000` | CM4 application (active) | TLV 0x0012; models.ts activePartitions |
| `0x408000` | NVDM (mover dst, 128 KiB) | TLV 0x0012 |
| `0x46F000` | ROFS (active, 0x32000; dumper preset reads 0x30000) | TLV 0x0012; dumper.ts |
| `0x4A0000` | FOTA staging partition (len 0x260000) | DemoTransport 0x1C14 reply |
| `0x7E0000` | NVDM/settings dump region (128 KiB) | dumper.ts preset (note: differs from mover NVDM dst 0x408000 — two distinct regions are referenced in code; which is authoritative per-model is **unknown**) |
| RAM / MMIO map | **Unknown** — no public source; builder scripts reference RAM caches (e.g. `0x142082F0`) without a map | — |

## 6. Protocol summary (RACE + YFY) — what Studio speaks

### RACE frame (`src/lib/race.ts`)
`[0]=0x05 head (0x15 in FOTA mode) · [1]=type 0x5A req / 0x5B resp / 0x5D indication · [2..3]=length u16 LE (=2+payload) · [4..5]=command u16 LE · [6..]=payload`. **No CRC on RACE frames** (framing is by head/type/length; the stream parser resyncs on junk and caps length at 4096). The only CRC in the system is the per-page CRC-8 in 0x0402 (below). This matches ERNW's public RACE description (6-byte header, 0x05/0x15 heads, 0x5A/0x5B types).

Command IDs used by Studio (all in `RACE_CMD`): SDK version `0x0301`; storage page program `0x0402`, page read `0x0403`, partition SHA-256 `0x0431`, dual erase `0x0432`, erase status `0x0433`; HostAudio MMI enum `0x0900/0x0901`; NVKEY read/write/reclaim `0x0A00/0x0A01/0x0A03`; battery `0x0C02`, TWS battery `0x0CD6`; relay `0x0D00` (get destinations) / `0x0D01` (pass to dst, AWS peer = type 5); DSP realtime PEQ `0x0E03`; FOTA `0x1C00–0x1C1C` (partition info, integrity, commit, stop, write state, get version, start, start transaction, TWS start/commit/query-state/write-state/query-partition/cancel, query transmit interval); build info `0x1E08`; YFY vendor `0x2100`; FindMe `0x2C01` (in yfy.ts).

### NVKEY
Read: payload `[key u16][maxLen u16]` → response `[len u16][value]`. Write: `[key u16][value]` → status byte 0 = OK. Partner bud is reached by wrapping the whole inner frame in `0x0D01` with the AWS destination from `0x0D00`; the reply arrives as a `0x5D` indication embedding the inner response frame at payload offset 2 (inner payload usable from offset 8). TB keys: name `0xF203/0xF202/0x3901`, EMP `0xF204`, serials `0xFB01` (main) / `0xFB17` (L) / `0xFB18` (R), model `0xFB02`, FW version `0xFC06`, PEQ slots `0xF27C+slot` (peq.ts).

### YFY vendor channel (`0x2100`, yfy.ts)
Subcommands: `0x09` CHECK_DEVICE (payload `"DEVICE"` magic after sub byte; reply carries project id, capability flags 1/2, chip model code 34 = AB1571, case version, and battery bytes R/L/Case/status at payload [9..12]), `0x0A` GET_SETTINGS (38+-byte settings array, index = setting id), `0x0B` legacy whole-array set, `0x0D` status events (ANC/game/EMP/gyro), `0x0F` SET_SETTING `[sub][id][0][0][value][0]`. Setting ids 1–37 (+ gyro actions 100/101) are enumerated in `YFY_SETTING_ID` — ANC mode id 9 (1=off, 2=ANC, 3=transparency, 4=adaptive), popup-off id 3, etc. Writes are gated in Studio behind a verified `0x0A` response.

### PEQ (peq.ts)
10-band RBJ biquads, coefficients packed as 10 int16 per band (Q31/Q30 splits) + master gain Q26; sent live via `0x0E03`, persisted to NVKEY `0xF27C+slot`, group selected via `0x0900/0x0901`.

### FOTA flow (`flashTwsFota`, fota.ts) — the sequence the emulator reproduces
Preflight (parse + SHA + chip + project match + battery ≥ 20 % + peer present) → `0x1C14` TWS query partition → `0x1C08` start [3, mode=1 active] (head switches to 0x15) → `0x1C1C` transmit interval → `0x0433` erase-status bitmaps → `0x1C0A` + `0x1C10` start transactions → write state `0x0300` (agent `0x1C06`, TWS `0x1C13`) → `0x0432` dual erase, one 4 KiB sector per command per bud → states `0x0301`, `0x0310` → `0x0402` page program to agent only, 2 pages/command, page = `[crc8][addr u32][256 B]`, CRC-8 poly 0x31 init 0 with **bit-reversed** result (FlyCC `CRC8`) → read-back via `0x0431` SHA-256 over staging (64 KiB blocks, sector-level repair, ≤ 3 passes) → partner programmed via `0x0D01`-relayed `0x0402` → `0x1C01` integrity checks (partner [1,1,storage], then agent [1,0,storage]; only status 0 valid) → states `0x0311` → `0x1C12` TWS query state (both must be 0x0311) → user-confirmed `0x1C11` TWS commit → buds reboot (disconnect = success).

### Firmware verification (firmwareVerify.ts)
Read-only: `0x0431` `[storageType=0][role][addr u32][len u32]` → 1-byte 0x5B status, then 43-byte 0x5D `[status][storage][role][addr][len][sha256×32]` over the *active* CM4/ROFS partitions, matched against `models.ts` catalog fingerprints (which equal TLV 0x0014 region digests — cross-checked in tests).

## 7. Clean-room reimplementation plan (binary matching)

Goal: reimplement the firmware tooling so it can be developed/tested without hardware, proving equivalence by output equality on every available sample ("binary matching" at the data level — the same discipline as matching-build decompilation projects, applied to parsers/state machines).

**Already done (this delivery):**
- `emulator/fotaPackage.ts` — independent reimplementation of `parseFotaPackage` + `extractProjectCode` + partition table. **Golden harness:** `emulator/emulator.test.ts` compares its full output (header/computed SHA, version, chip/board, compression, movers, region SHAs, payload descriptor) against the original parser on **all 6 real packages**, plus hardcoded golden values (version, movers, CM4 SHA) recorded from an independent Python analysis. All match.
- `emulator/virtualDevice.ts` — independent RACE endpoint; Studio's own unmodified `RaceClient`, `YfyDevice` and `flashTwsFota` run against it in tests (see emulator README).

**Pure functions that can be byte-matched next, in order:**
1. `crc8Airoha` (fota.ts) — table vs bitwise reference implementation; exhaustive test over all 256-byte inputs of each byte value + random pages vs the page-program path.
2. `buildRaceFrame` / `RaceStreamParser` (race.ts) — property tests: random payloads, random fragmentation/junk, round-trip equality.
3. `parseFotaPackage` TLV edge cases — synthetic packages (demoFota.ts builder) with truncated/overlapping TLVs, compared emu vs original.
4. `parseYfySettings` / `parseYfyCheckDevice` / `parseYfyBattery` — fixture payloads from DemoTransport + FlyCC-derived constants in protocol.test.ts.
5. `parseFlyccFotaManifest`, `getFlyccFotaUrls`, `extractProjectCode` — string-level golden tests (already partly in protocol.test.ts).
6. PEQ coefficient packing (peq.ts) — match against FlyCC `libnative-peq.so` behaviour as encoded in existing tests; floating-point tolerance must be exact-int16 after packing.

**Harness:** `npx vitest run emulator` (golden + device tests) runs in CI alongside `npm test`. To extend the corpus: any new `.bin` dropped into `public/firmware/` + a catalog entry automatically enters the existing bundled-binary test in protocol.test.ts; add its golden row to `emulator.test.ts` from an independent (Python) parse, never by copying the TS parser's output.

**Not reimplementable yet:** the firmware *itself* (CM4/DSP code). That requires (a) the AES key/IV or a 0x0403 flash dump to obtain plaintext, then (b) disassembly (the community already patches by address — §4). A matching-build reimplementation of the on-bud firmware would start from the SDK (NDA-gated, §8) — out of reach of public sources today.

## 8. Datasheet / SDK availability (public sources)

Full research with URLs: `~/workspace/airreps/datasheet-research.md` (kept alongside this work). Headlines:

- **No public datasheet PDF** (pinout/registers/memory map/electricals) exists for AB1562/AB1565/AB1571/AB1571AM. Airoha publishes only marketing product pages. The BT-audio SDK is customer-gated (Airoha security bulletin 2025 names branches: IoT SDK for BT Audio v5.5.0, AB156x SDK v3.3.1; ERNW reports the June 2025 SDK went to customers).
- **CPU (sourced):** AB157x + AB1565 = ARM Cortex-M4F application processor + Cadence Tensilica HiFi Mini DSP (Airoha detail pages; Airoha's list page says HiFi 5 — inconsistency unresolved). AB1562's host CPU is **not named** on its official page (unknown). AB1571AM has no separate page; a third-party patent's "M4F + M0" claim is low-confidence.
- **Flash:** AB1571/AB1565 official "Embedded Flash 4MB/8MB" options; the TB product is the 8 MB variant (retail + 8 MB dump map in code). RAM sizes / official memory map: **unknown**.
- **RACE spec:** none published by Airoha. Public knowledge is reverse-engineered — ERNW's Dec 2025 disclosure (insinuator.net) + `auracast-research/race-toolkit`, `ramikg/airoha-firmware-parser` (FOTA parser/decryptor — needs per-vendor key), and this repo's own code. ERNW also documents RACE commands Studio doesn't use: RAM read/write `0x1680/0x1681`, BD_ADDR `0x0CD5`.
- Security context: CVE-2025-20700/20701/20702 (unauthenticated RACE over BLE/BR-EDR) — relevant when designing any emulator network exposure; the emulator here is in-process only.

## 9. Apple firmware comparison — what it would need (later, out of scope now)

Per the maintainer's queued work: comparing Apple's own AirPods firmware behaviour (double-connection handling, stability) against TB would need (1) an Apple firmware sample or behavioural captures (AACP traffic) — none are in the org/repos; (2) the TB plaintext (blocked, §3) or at least black-box RACE/AACP captures from real TB buds to compare connection state machines; (3) a defined comparison surface (AACP capability packet is the one concrete artefact already documented here, §4). Nothing in the current corpus supports starting that analysis yet.

## 10. Blockers & unknowns (plain list)

1. **AES-CBC key/IV for FOTA payloads** — held by the community packer, env-only; blocks decryption, disassembly, and CPU execution of real firmware.
2. `v7tb-reference-8B41-full.bin` (full flash reference named in fota.ts) — not in any org repo.
3. No datasheet / register / memory map, no public AB156x/AB157x SDK (§8).
4. DSP (HiFi Mini vs HiFi 5) firmware role and binary location — unidentified in the packages.
5. NVDM address discrepancy (mover dst 0x408000 vs dumper preset 0x7E0000) — unresolved in source.
6. AB1562AE (Pro 2 V5.2 TB / Max) FOTA: Studio gates it read-only; no AB1562 packages in the corpus at all.

## Addendum (2026-12-12, later): AirFirmwareDL history verdict + stock AB157x host probe

### A. AirFirmwareDL — history completeness (supersedes the earlier "history not checked" caveat)

Full history checked: 11 commits, single branch `main` (only ref: origin/main), **no tags**. `git grep` across **all refs** for `V7TB`, `V5.3`, `S705`, `S865`, `AB157`, `1571`, `AB1571AM`, `Pro 3`: **zero hits in any revision**. Case-insensitive `v7`/`V7` and one `5.3` hit occur only as coincidental byte sequences inside the encrypted/compressed backup `.bin` payloads (they match essentially every bin), not as text, filenames, or model entries in any commit. The complete file list across all history contains only the 3 known models. **Verdict confirmed: V7TB and V5.3TB are absent from AirFirmwareDL entirely — working tree, all branches, all history, no tags/releases.**

Correction/confirmation on model mapping: Studio's own `src/lib/fota.ts` states it explicitly in source comments — `S865` = Pro 3 **V7 TB**, `S705` = Pro 2 **V5.3 TB** ("which share AB1571AM silicon"). The S705↔V5.3TB mapping is therefore no longer inference-only; it is documented in Studio/FlyCC-derived code.

### B. AB1562 backup corpus (AirFirmwareDL Firmware-backup/) — NOT YET PARSED

Hashing/parsing/copying the 12 AB1562 backup packages was **not completed in this pass**: a fresh system execution-risk flag re-triggered on the AirFirmwareDL clone's tool output during the history search, and processing of that clone's own files was stopped pending re-confirmation. The bins, their `checksums.json` verification, L/R-difference analysis, and the AB1562-vs-AB1571AM header comparison remain outstanding (blocker list §10 item 6 stands). No data about those bins is claimed here beyond the earlier inventory (filenames, sizes ~1.37–1.39 MB, models S505/S305/S45).

### C. Stock AB157x probe of the FlyCC FOTA host (twsfota.198509.xyz) — SUCCESS

Used Studio's documented layout only (`src/lib/fota.ts`: `FLYCC_AB157X_BASE_URL = http://twsfota.198509.xyz/tws_fota_bin/AB157x/`, `getFlyccFotaUrls()` → `{base}{project}/{chip}/fota` manifest, build bin at `{base}{project}/{chip}/{folder}/{short}_fota.bin`, chip `AB1571AM` for S865/S705/S605). HEAD first, then GET; negative control behaved correctly (non-existent `V310.1.865.99_fota` → 404).

| URL | Result |
|---|---|
| `…/AB157x/S865/AB1571AM/fota` | 200, 466 B manifest: devices on V310.1.865.3–.9 → folder `V310.1.865.10_fota` |
| `…/AB157x/S705/AB1571AM/fota` | 200, 2,779 B manifest: devices on V310.1.705.11–.58 → folder `V310.1.705.59_fota` |
| `…/AB157x/S605/AB1571AM/fota` | 200 manifest: devices on V310.1.605.2–.26 → folder `V310.1.605.27_fota` |
| `…/S865/AB1571AM/V310.1.865.10_fota/V310.1.865.10_fota.bin` | 200, 1,624,576 B — downloaded, header SHA **valid** |
| `…/S705/AB1571AM/V310.1.705.59_fota/V310.1.705.59_fota.bin` | 200, 1,601,920 B — downloaded, header SHA **valid** |
| `…/S605/AB1571AM/V310.1.605.27_fota/V310.1.605.27_fota.bin` | 200, 1,680,416 B — downloaded, header SHA **valid** |

Downloaded packages (saved in `~/workspace/airreps/firmware/` as `*_host-stock_fota.bin`, parsed with the same header method as §1):

| File | Size (B) | Whole-file SHA-256 | Version | Chip / board | Notes |
|---|---|---|---|---|---|
| V310.1.865.10_host-stock_fota.bin | 1,624,576 | `47e72be03d235be7607bf3ec632df9a8120a7c6a1815623709a33dbfcad44615` | V310.1.865.10.CC | AB1571AM_Earbuds / earbuds_ref_design | **Byte-identical to Studio's bundled `V310.1.865.10_fota.bin`** — the host's stock S865 (V7 TB) package *is* the CC build Studio bundles |
| V310.1.705.59_host-stock_fota.bin | 1,601,920 | `0fcdac7dcb2796e792811268cc6e22719f26db4f516f4b474ae1f727161d30d9` | V310.1.705.59.CC | AB1571AM_Earbuds / earbuds_ref_design | **Byte-identical to Studio's bundled `V310.1.705.59_fota.bin`** — same for S705 (V5.3 TB) |
| V310.1.605.27_host-stock_fota.bin | 1,680,416 | `a7f2fe024271b0df3f1f760646da9ad94a3ea207690155368405ba96432dc0d8` | V310.1.605.27.CC | AB1571AM_Earbuds / earbuds_ref_design | **New to the corpus** (S605, not bundled in Studio); compression type 2, same mover structure (bootloader 0xA8000-ish region, CM4 app, NVDM 0x20000, ROFS 0x32000) |

Conclusions: (1) There is no separate "stock vs community" AB157x firmware on this host — the FlyCC server serves exactly the CC packages Studio already bundles, so **stock V7TB (S865) and stock V5.3TB (S705) firmware is now provenance-verified in hand**, not just inferred. (2) The host serves single dual-bud `_fota.bin` packages for AB157x (manifest-driven), not AirFirmwareDL-style per-side `*_FotaPackage.bin` files — that per-side layout is an AB1562-era pattern. (3) Remaining blockers for V7TB/V5.3TB are unchanged: payloads are still AES-CBC+LZMA with the key/IV unavailable (§10.1), so decryption/disassembly/CPU execution still needs the key or a RACE 0x0403 hardware dump.
