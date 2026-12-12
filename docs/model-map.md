# TigerBuilder Model Map

Which retail AirPods model each TigerBuilder (TB) variant clones, its FlyCC/YFY
project code, chip, and firmware — with a confidence label per mapping.
Machine-readable version: `emulator/models.ts` (same data, same labels).

Researched 2026-12-12. **CONFIRMED** = a named source explicitly states it ·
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
| — (no TB name found) | **UNKNOWN** | **S605** | AB1571AM | FlyCC (host) | V310.1.605.27 CC (in hand) | Project/chip/firmware CONFIRMED; retail **UNKNOWN** |
| V3 TB | AirPods 4 | — none found | AB1571AM | FlyCC | — | Retail+chip CONFIRMED; project UNKNOWN |
| V6 TB | AirPods Pro 3 | — none found | 1563E | FlyCC | — | Retail+chip CONFIRMED; project UNKNOWN |
| V2 TB | AirPods 4 | — none found | 1563E (AirReps) | FlyCC / CloudCC | — | Retail CONFIRMED; chip CONFIRMED per AirReps, conflicted in Studio (see note) |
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

### S605 — retail model UNKNOWN
Confirmed facts only: project S605 exists on the FlyCC FOTA host as AB1571AM
(Studio's `getFlyccFotaUrls()` groups "S865 || S705 || S605 → AB1571AM");
manifest: devices on V310.1.605.2–.26 → V310.1.605.27; the package is in hand,
header SHA valid, chip/board `AB1571AM_Earbuds / earbuds_ref_design` — the same
board string as S865/S705. **No source found names a retail model or TB name
for S605.** Searches run: `"S605" AB1571AM firmware TigerBuilder AirPods`,
`"605" "V310.1.605" AirPods FlyCC`, and every AirReps version-info page
(pro / pro-2 / pro-3 / airpods / airpods-3 / airpods-max / general) plus the
FlyCC guide — none mention 605. Deliberately **not** inferred from the numeric
sequence: the shared board string proves only that it is an AB1571AM earbud
project. Identifying it needs a real S605 device, a FlyCC device-info capture,
or a seller/community source naming it.

**Lead (2026-12-12, from the maintainer — unconfirmed):** S605 might be a
Gen 2 / Gen 1 model (standard AirPods, non-Pro). Recorded as a hypothesis to
test against a device-info capture or seller source, NOT as an identification:
the retail model stays UNKNOWN above until a source confirms it.

### AirPods 4 — V3 TB / V2 TB — retail CONFIRMED, projects UNKNOWN
AirReps: V3 TB = Airoha 1571AM ("best overall" AirPods 4), V2 TB = Airoha
1563E, both FlyCC(/CloudCC). Studio has one combined entry `airpods4-v3-tb`
("AirPods 4 V3 / V2 TB", chipLabel "Airoha AB1571AM / 1562E", **no
`yfyProject`**) — its 1562E conflicts with AirReps' 1563E for V2 and the label
doesn't split which chip belongs to which version. Flagged as a Studio-side
ambiguity, not resolved here. No Sxxx code found for either.

### Pro 3 V6 TB — 1563E — retail/chip CONFIRMED, project UNKNOWN
AirReps Pro page + seller pages (Jenny/Earhive): "Pro 3 V6 TB — Airoha 1563E",
FlyCC. Studio has **no** V6 TB entry at all; no project code found anywhere.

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

Web (airpodsreplicas.com unless noted, fetched/searched 2026-12-12):
5. /articles/flycc-app-guide — chipset table (1571AM / 1562AE / 1563E+1562E / 1561M rows).
6. /useful-apps#tigerbuilder — TB/Airoha row → FlyCC.
7. /version-info/pro — Pro 3 (V7 TB, V6 TB) + Pro 1 (V4.9) tables.
8. /version-info/airpods-pro-2 — V5.3 TB, V5.2 TB, V5.3 Lite.
9. /version-info/airpods-3 — V1E = Airoha 1562E.
10. /version-info/airpods — AirPods 4 V3/V2 TB; Gen 3 V1E; Gen 2 V3E.
11. /version-info/airpods-max — Max V3 Metal/V3P/V2 Metal.
12. /version-info/general — numbering continues across Pro generations.
13. Sellers: jenny.airreps.info, earhive.com (Pro 3 V6 TB = 1563E);
    hicitypods.com (V5.3 TB Lite, Gen 3 V1E, Max V2/V3 TB); twsfactory.net (Gen 3 V1E).
