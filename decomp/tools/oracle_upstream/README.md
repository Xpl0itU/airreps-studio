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
  covers S865/S705. The census prerequisite landed 2026-12-13
  (Task BH): `decomp/census-s605.json` + `decomp/ledger-s605.json`
  (11,631 functions — 1,362 confirmed / 9,084 probable / 1,185
  heuristic; 91.4% of them content-match an S865 census function
  under the normalised instruction-stream metric), produced by
  `decomp/tools/census_s605.py` against the decrypted S605 image
  with the segment bounds proven by the package's region SHA-256s.
  The census cross-checks are clean: the registry scanner cluster
  is structurally identical to S865's (build_index counterpart at
  0x081E5B00), and every TARGET_605 address lands on a census
  function start except ADDR_L2CAP_WRITE_U32LE, a real leaf the
  census method misses on both models (recorded in the census).
  What remains before an S605 segment build, precisely:
  (1) a `605` entry in `build_segment.py`'s MODELS plus per-model
  APP_RAW — the S605 CM4 segment sits at raw 0xBE000, not the
  0xA8000 the tool's single constant assumes for 865/705;
  (2) the 605 ULTRA stock-form functions as source (gate
  0x08261EE0, the popup functions containing 0x0825B8B6 /
  0x0825B912, the swipe function at 0x0824E2CC) under
  `decomp/src/ultra/605/native/` with a NATIVE table entry — the
  §12 catalogue delta is their specification and the census now
  bounds their extents;
  (3) a `targets.json` placement entry in the 605 cave form
  (module linked at the AT+EAUDIO cave 0x0822FBF8, one ATCI
  pointer redirect at 0x0830D8CC) — structurally different from
  the 865/705 stub-and-branch form, so the placement machinery
  must learn it; the Unicorn harness already targets 605 and the
  module already compiles from `decomp/src/magicpairing/`;
  (4) a `fota_pack.py` MODELS entry for 605 (raw bounds
  0 / 0xBE000 / 0x257000 / 0x277000 / 0x2A9000, stock SHA-256
  a7f2fe02…, tag V310.1.605.27) and a `build_custom_firmware.py`
  605 model entry, including 605 NVDM defaults (357 records;
  stock names "cc ultimate" / "AirPods ") and the ROFS asset
  decision.
  The promotion tranche proper (census → promoted source at
  coverage) remains the long pole, shared with S705's own gap;
  a baseline build in the 705 mould does not require it (705
  builds at 4-function coverage), but coverage parity does.
  Until (1)–(4) land, the 605 ULTRA effect is specified by the
  catalogue and reproduced by the oracles, and **no source build
  claims it**.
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
