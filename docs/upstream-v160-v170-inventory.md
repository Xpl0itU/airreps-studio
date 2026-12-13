# Upstream v1.5.2 → v1.7.0 — Firmware-Change Inventory

Scope: fork clone `~/workspace/airreps/fork-rewrite`, range `e51b96d` (v1.5.2 merge)
→ `a5fec27` (v1.7.0 merge). Upstream commits in the range: `3e41b87` (v1.6.0),
`b1c63ff` (v1.6.1), `25c0dfa` (v1.7.0). The range also contains the maintainer's own
local commits (decompilation, DSP emulator, any-device MagicPairing); where a net
diff mixes local and upstream work, that is flagged explicitly.

**Headline:** `public/firmware/` went from 6 bundled packages at v1.5.2 to 25 at
v1.7.0 — **19 added, 0 changed, 0 removed** (22,987,889 bytes added). No pre-existing
package (the S865/S705 stock + ULTRA set) was touched byte-wise. Because nothing was
modified in place, the "changed AB157x package: full rebuild vs small patch" question
does not arise for bundled packages; the one meaningful stock↔ULTRA comparison
(S605, §2) is given there.

Method: `git diff --name-status e51b96d a5fec27 -- public/firmware/`, sizes and
SHA-256 computed from the `a5fec27` blobs (identical to the synced work copy), and
FOTA header TLV `0x0013` version tags parsed with the repo's own header parser
(`scripts/unpack_tb.py: parse_package`, header-only — nothing was decrypted).

---

## 1. Bundled firmware packages (`public/firmware/`)

### 1a. AB157x TB packages (S605) — 2 added

Both are for AirPods 4 V3 TB (S605, AB1571AM), the new model added by this cycle.

| File | Added in | Size (B) | SHA-256 (file) |
|---|---|---|---|
| `V310.1.605.27_fota.bin` | v1.6.0 (`3e41b87`) | 1,680,416 | `a7f2fe024271b0df3f1f760646da9ad94a3ea207690155368405ba96432dc0d8` |
| `V310.1.605.27_ultra_fota.bin` | v1.7.0 (`25c0dfa`) | 1,667,072 | `e7a3e5a0146f3d792704621a1bb9a87d39793f34463eb1db5d5ff86c6ba25cb8` |

No S865 or S705 package was added, changed, or removed in the range, and there is
no new S605-named file beyond this pair (the S605 project code also appears as a
FlyCC-OTA project alias for the S62/S65 models in `src/lib/models.ts`, but no
further S605 binaries are bundled).

Stock↔ULTRA relationship (S605): the ULTRA is 13,344 bytes smaller than stock and
differs at 1,656,512 byte offsets over the overlapping length — i.e. a **full
repack/rebuild** (re-encrypted + recompressed payload), not a small in-place patch,
even though its logical patch set is small and enumerated (see §3,
`build_airpods4_605_ultra.py`).

### 1b. Chime-pack packages — AB1562-family earbuds (dual L/R) — 10 added, all in v1.7.0

All are "Chime & Identity Packs": upgraded chimes in the ROFS partition plus a
default-Bluetooth-name fix, with zero executable-code changes claimed by the
catalog. L and R files are equal-sized within each pair but are **not** identical
files (different SHA-256; the catalog also records distinct per-side header SHAs).

| File | Project / model (per `src/lib/models.ts` + `src/lib/fota.ts`) | Chip | Size (B) | SHA-256 (file, first 16) |
|---|---|---|---|---|
| `S505_V310.6.505.190_ultra_chimes_L_fota.bin` | S505 — Pro 2 V5.2 TB | AB1562AE | 1,390,695 | `a797c235b91c162b` |
| `S505_V310.6.505.190_ultra_chimes_R_fota.bin` | S505 — Pro 2 V5.2 TB | AB1562AE | 1,390,695 | `dc3c09dd28e6ce03` |
| `S62_V31.6.62.15_ultra_chimes_L_fota.bin` | S62 — AirPods 4 V2 TB | AB1563E | 1,375,546 | `a5531d8a09fc565e` |
| `S62_V31.6.62.15_ultra_chimes_R_fota.bin` | S62 — AirPods 4 V2 TB | AB1563E | 1,375,546 | `c38380ef50435425` |
| `S65_V31.6.65.6_ultra_chimes_L_fota.bin` | S65 — AirPods 4 V2 TB | AB1562E | 1,390,359 | `83efdc6c7ef9fdb7` |
| `S65_V31.6.65.6_ultra_chimes_R_fota.bin` | S65 — AirPods 4 V2 TB | AB1562E | 1,390,359 | `3c2eaae30893bfde` |
| `S45_V31.6.45.153_ultra_chimes_L_fota.bin` | S45 — AirPods 3 V1E TB | AB1562E | 1,380,470 | `a46037e156fc3779` |
| `S45_V31.6.45.153_ultra_chimes_R_fota.bin` | S45 — AirPods 3 V1E TB | AB1562E | 1,380,470 | `51a9a2e10b19e383` |
| `S235_V31.6.235.138_ultra_chimes_L_fota.bin` | S235 — AirPods 2 V3E TB ("Classic") | AB1562E | 1,361,604 | `28b273a47fbe47da` |
| `S235_V31.6.235.138_ultra_chimes_R_fota.bin` | S235 — AirPods 2 V3E TB ("Classic") | AB1562E | 1,361,604 | `147ffa1ca4ff6e4d` |

### 1c. Chime-pack packages — AirPods Max headsets (AB1561M / AB1562AE) — 7 added, all in v1.7.0

Note: the `H…` prefix here is an Airoha headset project code, **not** Huilian.

| File | Project / model | Chip | Size (B) | SHA-256 (file, first 16) |
|---|---|---|---|---|
| `H25_V310.6.25.13_ultra_chimes_L_fota.bin` | H25 — AirPods Max V3 Metal, dual L/R pack | AB1562AE | 1,350,880 | `c3e73c9cb62de85d` |
| `H25_V310.6.25.13_ultra_chimes_R_fota.bin` | H25 — AirPods Max V3 Metal, dual L/R pack | AB1562AE | 1,384,137 | `6640e56c0034f5c3` |
| `H230_V152.6.230.5_ultra_chimes_fs.bin` | H230 — AirPods Max V3P USB-C, standalone ROFS (`_fs`) | AB1561M | 351,206 | `ddf43f941cc8c154` |
| `H230_V152.6.230.5_ultra_name_fota.bin` | H230 — AirPods Max V3P, OS FOTA (name fix only) | AB1561M | 794,905 | `8a34dc00e0ce2936` |
| `H20_V152.6.20.126_ultra_chimes_fs.bin` | H20 — AirPods Max V2 Lightning, standalone ROFS (shared by .125/.126) | AB1561M | 350,598 | `794cd57fbc7b8f59` |
| `H20_V152.6.20.126_ultra_name_fota.bin` | H20 — AirPods Max V2, OS FOTA (name fix, .126 branch) | AB1561M | 805,516 | `7861427fa1726a86` |
| `H20_V152.6.20.125_ultra_name_fota.bin` | H20 — AirPods Max V2, OS FOTA (name fix, .125 branch) | AB1561M | 805,811 | `9a99bb177b9d372e` |

### 1d. Huilian / other-ecosystem packages — 0

No Huilian (`.up` / StarFun) or HR-ecosystem firmware binaries were added, changed,
or removed in `public/firmware/` in this range. Huilian-side changes in v1.6.0/v1.7.0
are code/catalog-only (OTA client and FOTA cards, §4), not bundled packages.

### 1e. Cross-check note — catalog SHA vs file SHA

For every new package, the `sha256` / `rightSha256` value recorded in
`src/lib/models.ts` equals the package's **FOTA header SHA-256** (SHA-256 of the
payload from offset `0x100`, stored in the first 32 bytes), **not** the SHA-256 of
the whole file. All 19 packages pass that header check (`sha256Valid = True` when
parsed). Anyone verifying a download against the catalog must therefore use the
header hash, not `sha256sum` of the file; the whole-file hashes are the ones in
the tables above.

---

## 2. Version tags (FOTA header TLV `0x0013`)

Extracted from all 19 new packages with `scripts/unpack_tb.py`'s header parser.
The two AB157x packages also carry TLV `0x0020` chip tag `AB1571AM_Earbuds` and
board `earbuds_ref_design`, compression type 2; all 17 chime/headset packages are
compression type 1 (LZMA only) and carry no chip/board TLV.

| File | TLV `0x0013` version tag | Catalog version string (`src/lib/models.ts`) |
|---|---|---|
| `V310.1.605.27_fota.bin` | `V310.1.605.27.CC` | `V310.1.605.27.CC (Official Stock)` |
| `V310.1.605.27_ultra_fota.bin` | `V310.1.605.27.ULTRA.v1.5.0` | `V310.1.605.27.ULTRA.v1.5.0 (iCloud Connect + Popup + Chimes)` |
| `S505_…_ultra_chimes_L/R_fota.bin` | `V310.6.505.190.ULTRA_L` / `.ULTRA_R` | `V310.6.505.190.ULTRA (Pro 2 V5.2 TB · Chimes + Name)` |
| `S62_…_ultra_chimes_L/R_fota.bin` | `V31.6.62.15.ULTRA_L` / `.ULTRA_R` | `V31.6.62.15.ULTRA (AirPods 4 V2 TB AB1563E · Chimes + Name)` |
| `S65_…_ultra_chimes_L/R_fota.bin` | `V31.6.65.6.ULTRA_L` / `.ULTRA_R` | `V31.6.65.6.ULTRA (AirPods 4 V2 TB AB1562E · Chimes + Name)` |
| `S45_…_ultra_chimes_L/R_fota.bin` | `V31.6.45.153.ULTRA_L` / `.ULTRA_R` | `V31.6.45.153.ULTRA (AirPods 3 V1E TB · Chimes + Name)` |
| `S235_…_ultra_chimes_L/R_fota.bin` | `V31.6.235.138.ULTRA_L` / `.ULTRA_R` | `V31.6.235.138.ULTRA (AirPods 2 V3E TB · Chimes + Name)` |
| `H25_…_ultra_chimes_L/R_fota.bin` | `V310.6.25.13.ULTRA_L` / `.ULTRA_R` | `V310.6.25.13.ULTRA (AirPods Max V3 Metal · Chimes + Name)` |
| `H230_…_ultra_chimes_fs.bin` | `V152.6.230.5.ULTRA_FS` | `V152.6.230.5.ULTRA_FS (AirPods Max V3P · Chimes Pack)` |
| `H230_…_ultra_name_fota.bin` | `V152.6.230.5.ULTRA` | (name-fix OS FOTA entry for H230) |
| `H20_…_ultra_chimes_fs.bin` | `V152.6.20.126.ULTRA_FS` | `V152.6.20.126.ULTRA_FS (AirPods Max V2 · Chimes Pack)` |
| `H20_V152.6.20.126_ultra_name_fota.bin` | `V152.6.20.126.ULTRA` | (name-fix OS FOTA entry, .126 branch) |
| `H20_V152.6.20.125_ultra_name_fota.bin` | `V152.6.20.125.ULTRA` | (name-fix OS FOTA entry, .125 branch) |

New TB ULTRA version tag of the cycle: **`V310.1.605.27.ULTRA.v1.5.0`** — the ULTRA
mod version stays at v1.5.0 (same mod generation as the existing S865/S705 ULTRA
packages); the app releases v1.6.0–v1.7.0 did not bump it. Mover counts from the
headers: 4 movers for all dual-bud/AB157x packages, 3 for the H20/H230 OS FOTAs,
1 for the standalone `_fs` ROFS packs.

---

## 3. Builder changes (`scripts/`)

Net diff `e51b96d..a5fec27 -- scripts/`: 10 files, +3,430 / −26. All genuinely new
builder/verifier scripts arrive in the single upstream commit `25c0dfa` (v1.7.0);
v1.6.0 and v1.6.1 change **no** files under `scripts/`.

### New builders / verifiers (all v1.7.0)

- **`scripts/build_airpods4_605_ultra.py`** — NEW, 470 lines.
  Builds `V310.1.605.27_ultra_fota.bin` (AirPods 4 V3 TB, S605/AB1571AM).
  Inputs: stock `V310.1.605.27_fota.bin` (verified against the official FlyCC
  SHA-256), a verified ULTRA chime ROFS source (an existing v1.5.0 ULTRA FOTA whose
  mover[3] matches the known ROFS hash, or a raw 0x32000-byte ROFS image), output
  paths for the FOTA and optionally the unpacked image; `FOTA_KEY_HEX`/`FOTA_IV_HEX`
  from the environment; needs `cryptography` + `arm-none-eabi-gcc/nm/objcopy`.
  Patch classes (summary): (1) MagicPairing iCloud Connect module compiled with
  `-DTARGET_605` into the 7,036-byte AT+EAUDIO `.text` cave, with 7 hook sites
  (link-key table, AACP unknown-op, AACP 0x0031 send, sub-init call, Partner AWS RX
  prologue, BLE ADV encrypt prologue, L2CAP InfoRsp write) plus one ATCI table
  redirect; (2) 0xFC04 Apple-mode gate unlock (force-return-1); (3) default-ON
  popup fallback at two sites; (4) directional volume-click prompt remap;
  (5) default Bluetooth name → "AirPods" across rodata, NAME_RESET length
  immediates, and NVDM 3901/F202/F203 with recalculated checksums; (6) version tag
  `V310.1.605.27.ULTRA.v1.5.0` in TLV `0x0013` and NVDM 0xFC06; (7) ROFS mover[3]
  replaced with the verified 48 kHz chime ROFS. Explicit non-patches: stock AACP
  0x0002 capability packet untouched, DSP mover[0] and all ANC/acoustic/calibration
  NVDM kept bit-identical.
- **`scripts/verify_airpods4_605_ultra.py`** — NEW, 1,090 lines.
  Unicorn ARM Thumb-2 verifier for the S605 ULTRA: header/TLV/mover SHA checks,
  DSP-mover identity vs stock, CM4 diff confined to the verified patch ranges,
  full MagicPairing handshake emulation (AES-SIV, ratcheting, AWS sync, RPA),
  288 directional-click cases, name-reset branches, popup state matrix, NVDM
  record/checksum audit (diff limited to {3901, F202, F203, FC06}), and ROFS
  file/chime decode checks.
- **`scripts/build_max_chimes.py`** — NEW, 829 lines.
  Builds all 17 chime-pack binaries of §1b/§1c. Inputs: official stock packages
  (pinned by SHA-256 in its `STOCK_SOURCES` table, fetched from the FlyCC OTA
  server or read from `--stock-dir`, default `/tmp/max-rd`), the chime masters in
  `public/chimes/ultra/`, `--out-dir` (default `public/firmware`); `--max-only` /
  `--classic-only` subsets. Patch classes (summary): **zero Xtensa/ARM instruction
  edits** — ROFS chime replacement only (48 kHz packs for the dual-bud AB1562x/63E
  models; 16 kHz 64 kbps packs for the AB1561M Max models, incl. standalone `_fs`
  ROFS packages), plus default-name fixes confined to NVKEYs {0xF202, 0x3900,
  0x3901} and, for H25/H230, the single NUL-padded rodata name slot. mover[0],
  ROFS Block 0, per-side `ui.nvr.lz4`, and all ANC/DSP/calibration NVKEYs are kept
  bit-identical by construction.
- **`scripts/verify_max_chimes.py`** — NEW, 335 lines.
  Verifier for all 17 packs against their stock FlyCC baselines: outer/header
  SHA + TLV checks, LZMA round-trip, mover[0] identity, mover[1] 0-byte diff (or
  name-slot-only for H25/H230), mover[2] NVKEY audit (only {0xF202, 0x3900, 0x3901}
  may change; ANC/DSP/calibration keys bit-identical), ROFS block/padding checks,
  and `ffmpeg`/`ffprobe` validation of every upgraded chime MP3.

### Listed for completeness — no change in this range

- `scripts/build_pro2_705_ultra.py` (424 lines) — **unchanged** (`e51b96d..a5fec27`
  diff is empty).
- `scripts/build_ultra_launch.py` (315 lines) — **unchanged**.
- `scripts/verify_pro2_705_ultra.py` (500 lines) and
  `scripts/verify_ultra_launch.py` (384 lines) — **unchanged**.
- `scripts/ultra/build_ultra.py` and `scripts/unpack_tb.py` — **unchanged**.

### `scripts/magicpairing/` — listed with line counts (deep coverage is another track's)

Line counts are at `a5fec27`. Attribution matters: the **upstream v1.7.0 commit
contributes only** the new S605 target support — `airoha_605.ld` (new, 18 lines),
`airoha_targets.h` (+26: the `TARGET_605`/`TARGET_S605` symbol/address block), and
`trampoline.S` (+7/−1). The remaining net changes in this directory
(`build_magicpairing.py` +51/−…, `magicpairing.c` +333/−…, `unicorn_harness.py`
+281/−…) come from the maintainer's local any-device-pairing commit `d6943ae`,
which sits between the v1.5.2 and v1.7.0 merges in this repo's history — they are
**not** upstream v1.6.x/v1.7.0 changes.

| File | Lines at `a5fec27` | Net change in range |
|---|---|---|
| `scripts/magicpairing/airoha_605.ld` | 18 | NEW (upstream v1.7.0) — linker script placing the module in the 605.27 AT+EAUDIO cave (origin `0x0822FBF8`, 7,036 B) |
| `scripts/magicpairing/airoha_targets.h` | 175 | +42 net (+26 upstream v1.7.0: TARGET_605 block; remainder local) |
| `scripts/magicpairing/build_magicpairing.py` | 431 | modified (local commit only) |
| `scripts/magicpairing/magicpairing.c` | 806 | modified (local commit only) |
| `scripts/magicpairing/trampoline.S` | 64 | +7/−1 (upstream v1.7.0) |
| `scripts/magicpairing/unicorn_harness.py` | 978 | modified (local commit only) |
| `scripts/magicpairing/airoha_705.ld` / `airoha_865.ld` | 18 / 18 | unchanged |
| `scripts/magicpairing/siv_crypto.c` | 276 | unchanged |

---

## 4. Non-firmware changes — one line per release (file level)

- **v1.6.0 (`3e41b87`) — unified catalog / multi-ecosystem OTA + Pro DSP Controls:**
  new OTA client and Cloudflare proxy worker (`src/lib/otaClient.ts` +167-line test,
  `workers/ota-proxy/src/index.ts`), new Pro DSP controls (`src/lib/dspControls.ts`,
  957 lines + 790-line test; `src/components/ProDspControls.tsx`, 577 lines — deep
  track covers these separately), PEQ rework (`src/lib/peq.ts`), unified-catalog
  rewrite of the firmware tab (`src/tabs/FirmwareTab.tsx`, ~862 lines changed) and
  model catalog (`src/lib/models.ts`), Huilian/HR FOTA cards updated
  (`HuilianFotaCard.tsx` new file form, `HrFotaCard.tsx`), transport/session tweaks
  (`src/lib/transport.ts`, `src/lib/race.ts`, `src/session.tsx`), and the bundled
  stock S605 package of §1a. App version 1.5.2 → 1.6.0.
- **v1.6.1 (`b1c63ff`) — AB1562 / FlyCC OTA fixes:** FOTA parsing and AB1562 version
  handling fixes (`src/lib/fota.ts`, ~71 lines), official FlyCC OTA path fixes
  (`src/lib/otaClient.ts` + test), Pro 2 V5.2 TB (S505) recognition
  (`src/lib/models.ts`, `src/deviceView.ts`), RACE/transport additions for AB1562
  (`src/lib/race.ts`, +115 lines; `src/lib/protocol.test.ts`, +158),
  `src/lib/yfy.ts` and `src/util.ts` fixes, firmware-tab follow-ups
  (`src/tabs/FirmwareTab.tsx`), and macOS Bridge hints. **No bundled packages and
  no `scripts/` changes.** App version → 1.6.1.
- **v1.7.0 (`25c0dfa`) — S605 ULTRA, chime packs, Simplified Chinese UI:** catalog
  expansion for the 17 chime packs + S605 ULTRA (`src/lib/models.ts`, +344 lines),
  full Simplified Chinese localization (`src/i18n.tsx`, 2,198 lines, + 140-line
  test; string pass through `App.tsx`, all tabs, and most components), chime-pack /
  identity UI flow changes across `ControlsTab.tsx`, `IdentityTab.tsx`,
  `EqTab.tsx`, `LabTab.tsx`, `FirmwareTab.tsx` and the model/device components,
  and the builders + 19 packages of §1/§3. App version → 1.7.0.

---

## Appendix — verification notes

- Counts: added 19 (2 AB157x S605 + 10 AB1562-family earbud chime packs + 7 Max
  headset chime/name packs), changed 0, removed 0; Huilian/other-ecosystem
  bundled packages: 0 in all three categories.
- All hashes/tags above were recomputed from the `a5fec27` tree during this
  inventory; the work copy at `~/workspace/airreps/work` matches those blobs for
  every new package spot-checked (S605 pair, H25 pair, S235 pair — whole-file
  SHA-256 identical).
- Nothing was decrypted for this inventory; version tags come from the plaintext
  FOTA header TLVs only.
