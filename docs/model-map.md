# TigerBuilder Model Map

Which retail AirPods model each TigerBuilder (TB) variant clones, its FlyCC/YFY
project code, chip, and firmware — with a confidence label per mapping.
Machine-readable version: `emulator/models.ts` (same data, same labels).

Researched 2026-12-12; S605 settled 2026-12-13 from upstream v1.7.0.
**CONFIRMED** = a named source explicitly states it ·
**INFERRED** = deduced, reasoning given · **UNKNOWN** = searched, not found
(searches noted). Nothing here is guessed.

## Headline correction to the assumed pattern

the maintainer's rule of thumb (V7 = Pro 3, V5.x = Pro 2, V1E = Gen 3) is mostly right
but **not a clean rule**: AirReps' version-info pages state the community
numbering *continued across Pro generations rather than restarting* — so
**V4.9 is AirPods Pro (1st gen)**, V5.2/V5.3 are Pro 2, but **V5.5, V6 and V7
are all Pro 3**. "V5.x = Pro 2" fails for V5.5 (Pro 3, Bluetrum — not TB anyway).

## Master table

| TB name | Retail model cloned | Project | Chip | App | Firmware known | Confidence |
|---|---|---|---|---|---|---|
| V7 TB | AirPods Pro 3 | **S865** | AB1571AM | FlyCC | V310.1.865.8, V310.1.865.10 (CC stock; ULTRA/PATCH/ARCADE community) | **CONFIRMED** |
| V5.3 TB | AirPods Pro 2 | **S705** | AB1571AM | FlyCC | V310.1.705.59 (CC stock; ULTRA) | **CONFIRMED** |
| V5.2 TB | AirPods Pro 2 | **S505** | AB1562AE | FlyCC | V310.6.505.133/.135/.152/.153 (per-side L/R) | **CONFIRMED** |
| V4.9 TB | AirPods Pro (1st gen) | **S305** | AB1562AE | FlyCC / CloudCC | V31.6.305.162 (per-side L/R) | **CONFIRMED** (two sources combined) |
| V1E | AirPods (3rd gen) | **S45** | AB1562E | FlyCC | V31.6.45.144 (per-side L/R) | **CONFIRMED** |
| V3 TB | AirPods 4 | **S605** | AB1571AM | FlyCC | V310.1.605.27 CC (in hand; + ULTRA v1.5.0 community) | **CONFIRMED** (upstream v1.7.0 — see S605 note) |
| V6 TB | AirPods Pro 3 | — none found | AB1563E | FlyCC | — none in hand | Retail+chip CONFIRMED; project UNKNOWN |
| V2 TB | AirPods 4 | **S62 / S65** | 1563E / 1562E | FlyCC / CloudCC | V31.6.62.15 (S62), V31.6.65.6 (S65) | **CONFIRMED** per upstream v1.7.0 catalog (see AirPods 4 note) |
| V3E | AirPods (2nd gen) | — none found | 1562E | FlyCC | — | Retail+chip CONFIRMED; TB attribution **INFERRED** |
| V3 TB (Max) | AirPods Max | — none found | AB1562AE | FlyCC | — | Retail+chip CONFIRMED; project UNKNOWN |
| V2 TB (Max) | AirPods Max | — none found | 1561M | FlyCC | — | Retail+chip CONFIRMED; project UNKNOWN |
| V3P (Max) | AirPods Max | — none found | 1561M | FlyCC | — | Retail+chip CONFIRMED; TB attribution ambiguous |
| V5.3 Lite (TB) | AirPods Pro 2 | — none found | 1563E | FlyCC | — | Retail CONFIRMED; chip **INFERRED** by elimination |
| — (code-path only) | UNKNOWN | **F01** | AB1571 (per code) | — | — | **UNKNOWN** — only a special case in Studio's `extractProjectCode()` |

## Per-model notes

### V7 TB — Pro 3 — S865 — CONFIRMED
Studio `src/lib/fota.ts` comment: "S865 for Pro 3 V7 TB, S705 for Pro 2 V5.3 TB";
`models.ts` entry `pro3-v7-tb` with `yfyProject: "S865"`. AirReps FlyCC guide
chipset table: "Airoha 1571AM | Pro 3 V7 TB, Pro 2 V5.3 TB, AirPods 4 V3 TB".
FOTA host manifest: devices on V310.1.865.3–.9 upgrade to .865.10; the host
stock package is byte-identical to Studio's bundled CC build.

### V5.3 TB — Pro 2 — S705 — CONFIRMED
Same fota.ts comment + `models.ts` `pro2-v53-tb` (`yfyProject: "S705"`).
AirReps Pro 2 page: V5.3 TB = Airoha 1571AM (vs V5.2 TB 1562AE, V5.3 Huilian
277, V5.4 Huilian 377). Host manifest: .705.11–.58 → .705.59, byte-identical
to the bundled CC build.

### V5.2 TB — Pro 2 — S505 — CONFIRMED
AirFirmwareDL inventory (script + checksums + backups agree). The unpacked
S505 image itself contains `S505_cc ultra`, `PRODUCT_TYPE:AB1562AE`
(docs/firmware-analysis.md §D–E). FlyCC guide: "Airoha 1562AE | Pro 2 V5.2 TB,
AirPods Max V3 TB, Pro 1 V4.9". Not a substitute for V5.3 TB — different chip
generation, and its payload is LZMA-only (no AES).

### V4.9 TB — Pro (1st gen) — S305 — CONFIRMED (combined)
AirFirmwareDL gives V4.9 TB ↔ S305 ↔ AB1562AE but doesn't name the retail
model; the FlyCC guide explicitly lists "Pro 1 V4.9" and the Pro 1 version
page describes V4.9 (TB/HR, 1562AE, FlyCC/CloudCC) as the peak of the original
Pro lineup. Combined, the mapping is explicit. **Do not file V4.9 under Pro 2.**

### V1E — AirPods 3rd gen — S45 — CONFIRMED
AirFirmwareDL: V1E ↔ S45 ↔ AB1562E (ENC). AirReps Gen 3 page: "the V1E (Airoha
1562E) was the definitive AirPods 3 replica"; seller TWSFactory agrees. The
project code is literally **S45** — the version field is `45`, not `045`
(V31.6.45.144). Unpacked side string: `AB1562E_ENC+_L`.

### S605 — AirPods 4 V3 TB — CONFIRMED (settled 2026-12-13, upstream v1.7.0)
**Verdict: S605 is the AirPods 4 V3 TB project.** Upstream v1.7.0 (the synced
tree's `package.json` is version 1.7.0; its headline feature is "AirPods 4
V3 TB iCloud Connect ULTRA") names the mapping explicitly and consistently
in three independent places, and nothing in the tree names S605 as anything
else:

1. **Catalog (`src/lib/models.ts`):** the `airpods4-v3-tb` entry ("AirPods 4
   V3 / V2 TB") now carries `yfyProject: "S605"`. Its two firmware entries
   are bound to that entry (`modelId: "airpods4-v3-tb"`,
   `targetProject: "S605"`): `s605-605.27-official` — "Untouched official
   FlyCC/CloudCC release for AirPods 4 V3 TB (S605)", chip
   `AB1571AM_Earbuds` — and `s605-605.27-ultra` — "Built natively from
   official AirPods 4 V3 TB (S605) 605.27". The entry's capabilities include
   `ancControls: true`, with the note "ANC (V3 TB)" — matching AirPods 4
   (ANC model), not a non-ANC Gen 1/2 design.
2. **Builder (`scripts/build_airpods4_605_ultra.py`):** docstring "Offline
   AirPods 4 V3 TB (S605 / AB1571AM) V310.1.605.27.ULTRA.v1.5.0 builder";
   it accepts only the verified stock package (full SHA-256
   `a7f2fe02…`, header SHA-256 `2a5f3630…` — both match the bundled stock
   package, see below) and writes the version tag
   `V310.1.605.27.ULTRA.v1.5.0` into TLV 0x0013 / NVDM 0xFC06.
3. **MagicPairing targets (`scripts/magicpairing/airoha_targets.h`):**
   header comment "TARGET_605 / TARGET_S605: AirPods 4 V3 TB
   (V310.1.605.27)"; the `TARGET_605` block's addresses were derived from
   the 605.27 disassembly (the builder verifies every hook byte against
   stock 605.27 before patching), so the target is this package, not a
   label reused for another model.
4. **Package (bundled `public/firmware/V310.1.605.27_fota.bin`, parsed with
   `scripts/unpack_tb.py`'s `parse_package`):** header SHA-256 valid
   (`2a5f3630…`); TLV 0x0013 version `V310.1.605.27.CC`; TLV 0x0020 chip
   `AB1571AM_Earbuds`; TLV 0x0021 board `earbuds_ref_design`. The bundled
   ULTRA package parses the same way (version
   `V310.1.605.27.ULTRA.v1.5.0`, header SHA-256 `be717533…`, matching the
   catalog's `s605-605.27-ultra` entry). Chip/board are the same AB1571AM
   family strings as S865/S705 — consistent with, but on their own not
   proof of, the retail model (see caveat).
5. **Chip cross-check against the previously independent mapping:** the
   2026-12-12 AirReps evidence already had V3 TB = AirPods 4 on Airoha
   1571AM with no project code (below). S605's TLV chip is exactly
   AB1571AM, closing that gap from the other side. The same v1.7.0 catalog
   splits the sibling projects by chip: S62 = AirPods 4 **V2** TB on
   AB1563E and S65 = AirPods 4 **V2** TB on AB1562E (both under the same
   `airpods4-v3-tb` card) — so upstream distinguishes V3 from V2 inside
   AirPods 4, and S605 is the AB1571AM/V3 one, not a V2 project.
6. **Unpacked stock image (corpus
   `unpacked_V310.1.605.27_host-stock_fota.bin.raw`):** NVDM 0xFC06 holds
   `V310.1.605.27`; the stock Bluetooth names are the generic `AirPods `
   (mode 1, rodata) and `cc ultimate` (mode 0 / NVDM) — no "Pro", "Max",
   or generation string anywhere. This is neutral-to-supporting only: the
   builder changes the name to plain "AirPods" (7 bytes), as the catalog's
   ULTRA notes also state; the package itself names no retail model.

**Old lead refuted:** the maintainer's 2026-12-12 unconfirmed hypothesis
that S605 might be a Gen 2 / Gen 1 (standard, non-Pro) model does not
survive: Gen 2's TB line is already separately mapped in the same catalog
(`airpods2-v3e-tb`, V3E, `yfyProject: "S235"`, AB1562E, `ancControls:
false`), S605 is an AB157x (type-2, AES+LZMA) AB1571AM project with ANC
controls, and no file, package string, or catalog entry anywhere in the
tree assigns 605 to Gen 1, Gen 2, or any other model. **No conflicting
evidence was found.**

**Caveat (evidence discipline):** the identification rests on upstream
v1.7.0's explicit naming (catalog + builder + targets header), corroborated
by the chip match. The FOTA package's own TLVs prove only project, version,
and AB1571AM chip/board — a package-only reading could not distinguish
AirPods 4 from the Pro models sharing that chip/board.

### AirPods 4 — V3 TB / V2 TB — retail CONFIRMED, projects CONFIRMED (v1.7.0)
AirReps: V3 TB = Airoha 1571AM ("best overall" AirPods 4), V2 TB = Airoha
1563E, both FlyCC(/CloudCC). Upstream v1.7.0 resolved the project codes and
the old Studio chip ambiguity: the combined `airpods4-v3-tb` entry now has
`yfyProject: "S605"` (V3 TB, AB1571AM — see the S605 note above), and its
firmware entries split V2 TB into S62 (AB1563E, V31.6.62.15) and S65
(AB1562E, V31.6.65.6) — so AirReps' 1563E and Studio's 1562E were both
real, for two different V2 projects, not a conflict over one.

### Pro 3 V6 TB — AB1563E — retail/chip CONFIRMED, project UNKNOWN
AirReps Pro page + seller pages (Jenny/Earhive): "Pro 3 V6 TB — Airoha 1563E",
FlyCC. Upstream Studio v1.10.3 added a first-class entry (`pro3-v6-tb`,
"SUPPORTED_MODELS" + `resolveModel()`): chip stated as **AB1563E · YFY**,
identified by Apple model numbers **A3063 / A3064 / A3065** together with an
AB1563 chip string (fotaModule / sdkVersion, e.g. `AB1563E_YFY`), with the
full YFY capability surface claimed (popup, serial, 10-band EQ, EMP
multipoint, ANC controls, stem remap, FOTA, Find Me). Still **no project
code** (no S-code) and no firmware package bundled or in hand; upstream's
`getFlyccFotaUrls()` is keyed by project code, so v1.10.3 adds no OTA
download path for V6 either. (The machine-readable twin,
`emulator/models.ts`, still carries the older "1563E" chip string for
this row — sync flagged for the emulator track.)

### Gen 2 V3E — 1562E — retail CONFIRMED, TB attribution INFERRED
AirReps: "the V3E (Airoha 1562E) is the only remaining actively produced
AirPods Gen 2 replica — FlyCC app EQ". Its Useful Apps page groups "AirPods 2
V3E" inside the **TigerBuilder / Airoha** FlyCC row — that grouping is the
only TB link and the name carries no "TB" suffix, hence INFERRED.

### AirPods Max — V3 TB / V2 TB / V3P — retail/chip CONFIRMED, projects UNKNOWN
AirReps Max page: "V3 Metal, sold as Max V3 TB" = Airoha 1562AE; V3P = Airoha
1561M (plastic-steel, no head tracking); V2 Metal = Airoha 1561M; V2 TB
supports FlyCC EQ + firmware updates. Studio's combined `max-v3-tb` entry
("AB1562AE / 1561M", no `yfyProject`, FOTA capability false) is consistent
with the AirReps split but doesn't make it. V2.5 is Realtek 8763ESE/KKX —
**not** TB.

### Pro 2 V5.3 Lite (TB) — chip INFERRED
AirReps Pro 2 page lists "V5.3 Lite" at "$31 (TB) / $43 (Huilian)" with
chipset "Airoha 1563E / Huilian 227" without saying which chip is the TB
build; assigning 1563E to TB is by elimination (227 is the Huilian build).
HiCity confirms the TB Lite exists. No project code found.

### F01 — UNKNOWN (code-path artefact)
Studio `fota.ts`: `extractProjectCode()` returns "F01" when a version's third
field is "1", and `getFlyccFotaUrls()` maps F01 → chip "AB1571". No firmware
package, device, seller listing, or AirReps page mentioning F01 was found.
Treat as a defensive code branch, not a verified model.

### Explicitly not TB (checked, to prevent mis-filing)
Pro 3 V5.5 = Bluetrum 8922, no app · Pro 3 SE = XiaoBai · Pro 2 V5.4 / V5.3
Huilian = Huilian 377/277, StarFun · Pro 2 V5.3/V5.2 HR = Airoha 1562AE but
HR/BullSuper · Max V2.5 = Realtek/KKX · Gen 3 V1.3 = BES, V1.2 = Huilian.

## Sources

Local:
1. `src/lib/models.ts` — SUPPORTED_MODELS + COMMUNITY_FIRMWARES.
2. `src/lib/fota.ts` — header comment (S865/S705), `extractProjectCode()`,
   `getFlyccFotaUrls()`, FLYCC_AB157X_BASE_URL.
3. `~/workspace/airreps/airfirmwaredl-inventory.md` — AirFirmwareDL table
   (V5.2 TB/S505, V4.9 TB/S305, V1E/S45 + versions).
4. `docs/firmware-analysis.md` §C–E — FOTA-host manifests (S865/S705/S605),
   stock-package verification, AB1562 unpack plaintext strings.
5. Upstream v1.7.0 (synced tree, `package.json` 1.7.0) — `src/lib/models.ts`
   `airpods4-v3-tb` entry + `s605-605.27-official` / `s605-605.27-ultra` /
   `s62-…` / `s65-…` firmware entries; `scripts/build_airpods4_605_ultra.py`;
   `scripts/magicpairing/airoha_targets.h` TARGET_605 block; bundled
   `public/firmware/V310.1.605.27_fota.bin` + `…_ultra_fota.bin` header TLVs
   via `scripts/unpack_tb.py`; corpus unpacked stock S605 image.

Web (airpodsreplicas.com unless noted, fetched/searched 2026-12-12):
6. /articles/flycc-app-guide — chipset table (1571AM / 1562AE / 1563E+1562E / 1561M rows).
7. /useful-apps#tigerbuilder — TB/Airoha row → FlyCC.
8. /version-info/pro — Pro 3 (V7 TB, V6 TB) + Pro 1 (V4.9) tables.
9. /version-info/airpods-pro-2 — V5.3 TB, V5.2 TB, V5.3 Lite.
10. /version-info/airpods-3 — V1E = Airoha 1562E.
11. /version-info/airpods — AirPods 4 V3/V2 TB; Gen 3 V1E; Gen 2 V3E.
12. /version-info/airpods-max — Max V3 Metal/V3P/V2 Metal.
13. /version-info/general — numbering continues across Pro generations.
14. Sellers: jenny.airreps.info, earhive.com (Pro 3 V6 TB = 1563E);
    hicitypods.com (V5.3 TB Lite, Gen 3 V1E, Max V2/V3 TB); twsfactory.net (Gen 3 V1E).
