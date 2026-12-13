# oracle_upstream — upstream's builders, demoted to oracles

These are upstream's vendored patch builders and their verify twins,
moved here 2026-12-13 (Task AD) under the maintainer's source-only
rule: **no build path in this repo writes patch bytes into a firmware
image.** These scripts do exactly that (they are upstream's patch
mechanism), so they are no longer build paths. They are kept —
unmodified except for this relocation — as **oracles**: reference
implementations whose outputs the source build of record
(`decomp/tools/build_segment.py` + the source tree in `decomp/src/`)
is diffed against, and as the specification of effects not yet
landed as source (the named exceptions below). Do not build firmware
with them, and do not add behaviour to them.

## Disposition per script

| Script | Its firmware effects | Where the effect lives as source now |
|---|---|---|
| `build_ultra_launch.py` (S865 ULTRA v1.4.x) | gate, popup, swipe code patches; BT name (rodata + NVDM); version tag; ROFS chime set | Code: `decomp/src/ultra/865/native/` (byte-proven native forms, placed by `build_segment.py --baseline ultra`). Name: `decomp/src/ultra/bt_name.S` + `decomp/src/data/nvdm-defaults.json`. ROFS: `decomp/src/data/rofs/` asset set. Version tag: a build parameter (see `nvdm-defaults.json`), never a stored constant |
| `build_pro2_705_ultra.py` (S705 ULTRA v1.4.x) | same set for S705 | Same, under `decomp/src/ultra/705/` |
| `build_airpods4_605_ultra.py` (S605 ULTRA v1.5.0) | MagicPairing into the AT+EAUDIO cave (TARGET_605) + gate/popup/swipe/name/version/ROFS for S605 | **Named exception E-605** (below). Its delta is catalogued to zero unexplained ranges (`docs/ultra-delta-catalogue.md` §12) and reproduced byte-identically by the ULTRA oracle (`decomp/tools/verify_ultra_oracle.py`), but there is no S605 source segment build yet |
| `build_max_chimes.py` (AirPods Max + AB1562/AB1563 earbud packs) | ROFS chime contents + NVKEY default-name only; zero code patches (its own header states this) | **Named exception E-MAX** (below) |
| `build_directional.py` (S865 directional-click candidate) | name records + swipe click ROFS for an experimental DIR1 tag | Superseded experiment: its name effect is the same source data as above and its click set is in `decomp/src/data/rofs/`; the DIR1 candidate tag was never a shipped profile. Oracle only |
| `verify_*.py` (five twins) | — | Checking role only; they import their builder from this directory |

## Named exceptions

- **E-605 — S605 has no source segment build.** `build_segment.py`
  covers S865/S705. S605 (AirPods 4 V3 TB) has no census, no ledger
  and no promoted source yet — the same prerequisite S705 already
  passed through (census first). Until an S605 census + promotion
  tranche exists, the 605 ULTRA effect is specified by the catalogue
  and reproduced by the oracles, and **no source build claims it**.
  Unblock: S605 census run against the decrypted S605 image, then
  the standard tranche pipeline; the MagicPairing TARGET_605 module
  already compiles from the same `decomp/src/magicpairing/` sources.
- **E-MAX — the Max / AB1562 / AB1563 chime & name packs are
  data-only packs for models with no source build.** Their effects
  are ROFS file contents and NVKEY default-name records — data, not
  code — but the per-model ROFS asset sets and NVDM defaults for
  H25/H230/H20/S505/S62/S65/S45/S235 have not been extracted into
  `decomp/src/data/` yet, and those models (AB1561M/AB1562/AB1563,
  Xtensa app CPUs) are outside the AB1571 CM4 source programme.
  Unblock: extract each pack's ROFS contents + name records into
  `decomp/src/data/` as assets (the extraction pattern is
  `decomp/src/data/rofs/extract_rofs_assets.py`), after which a
  data assembler — not this patch script — can emit the packs.

Nothing in this directory is referenced by any build path, CI job,
or the Studio app. References in prose docs are historical and are
being updated to point here.
