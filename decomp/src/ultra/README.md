# src/ultra — the ULTRA delta in native source form

The maintainer's direction (2026-12-13): *"work upon ULTRA"* means
ULTRA's changes are ported into **our own native system** — the
recompiled source tree carrying ULTRA behaviour as ordinary native
code. The former patch builder is the verified specification of
that behaviour, not the destination: it now lives at
`decomp/tools/verify_ultra_oracle.py` as a verification oracle.

This directory (formerly `decomp/ultra-native/`, folded into the
source tree 2026-12-13, Task AD) is where the §3 code patches of
`docs/ultra-delta-catalogue.md` live in native form. The data ports
live in `decomp/src/data/`; the MagicPairing sources in
`decomp/src/magicpairing/`; the integration specification is
`decomp/magicpairing-native-integration.md`. **These forms are now
the build**: `decomp/tools/build_segment.py` (baselines `ultra` /
`ultra150`) selects the native forms by profile and places them
through the segment link — there is no patch step.

## 1. Layout

```
<model>/stock/func_<addr>.S     STOCK form of each patch-site function —
                                 the promotion base. Byte-identical to the
                                 stock image over the full span (code +
                                 literal pool), proven by the verifier.
<model>/native/<name>__<addr>.S NATIVE ULTRA form — the same function as
                                 written in our source system, with the
                                 ULTRA behaviour in it.
bt_name.S                        the ULTRA Bluetooth default name as a
                                 source data definition (rodata form).
did_legacy_vendor.S              the DID legacy PnP vendor byte (0x4C)
                                 as a source data definition; placed
                                 only under build_segment's opt-in
                                 --did-apple-vendor profile.
../../tools/verify_ultra_native.py
                                 the byte-proof gate (see §3).
../data/nvdm-defaults.json       native NVDM defaults (name + version).
../data/rofs/                    the ULTRA ROFS asset set as build inputs
                                 (16 files + manifest.json + extractor).
```

## 2. The three code patches, per patch

| Patch (catalogue) | Containing function | Stock form (promotion) | Native form | Byte proof |
|---|---|---|---|---|
| §3.1 gate unlock | `apple_mode_gate` — the function *is* the site (entry) | 865 `func_08263b0c.S`, 705 `func_0825fd84.S` — both promoted (see §3) | `native/<m>/apple_mode_gate__<addr>.S`: the two-instruction constant-true getter, with the stock body documented in its header | stub assembles to exactly the patch layer's bytes (`01 20 70 47`) and to the shipped bytes at the site in **both** ULTRA generations |
| §3.2 popup fallbacks | `popup_is_enabled` (site 1) and `popup_mode_is_conditional` (site 2), sharing the mode cache byte | 865 `func_0825cdb4.S` + `func_0825ce28.S`; 705 `func_082597c8.S` + `func_08259844.S` — all promoted | the `.Lkey_absent` block written as the natural default: cache 0 (ON); site 1 also returns 1, site 2 changes only the cached default | native assembly == shipped ULTRA over the **whole span**, both generations, both build paths (§3) |
| §3.3 swipe re-route | `volume_swipe_prompts` (handler entry 865 `0x0824FE24` / 705 `0x0824C944`) | 865 `func_0824fe24.S`, 705 `func_0824c944.S` — both promoted | prompt choice as a labelled dispatch: `.Lrequest_up` selects prompt 0x2E (Slide_Up); min/down branches enter the shared request block at its head; the request build is written as plain field stores (same stack bytes as stock's strd/strh sequence) | same whole-span proof as popup |

Per-model stock differences the native forms preserve (found by
the promotion disassembly, recorded here so they are not
"normalised" away later): the S865 stock gate returns 0 on every
path (the gate never passes in that build), while the S705 stock
gate is a working getter returning (cached 0xFC04 byte != 0); the
S705 `popup_is_enabled` additionally treats cache value 0x71 as ON.
The native gate is the constant-true stub on both models, as
ULTRA specifies.

## 3. Promotion and the byte proof

The four S865 functions were at *identified/bounded* tier. They
are non-leaf functions with external BL calls and literal pools,
which the batch pipeline's object-only compile path
(`decomp/tools/pipeline.py`) cannot express (no VMA, no relocation
resolution) — its generator (`gen_asm.py`) skips exactly this
class. The promotion therefore extends the asm-exact route with a
VMA-linked assembly: each source is assembled, linked at the
function's real flash address with its external callees bound to
their flash addresses, and byte-compared over the full span
(code + pad + literal pool). All eight stock forms (4 functions ×
2 models) are byte-identical to the stock images; the four S865
ledger rows are promoted to *byte-identical-recompiled* (445 total)
with the verifier cited in their detail fields, and `names.json`
gained the four evidence-graded names. The S705 forms carry the
same proof against the S705 image (the ledger covers S865 only).

```
python3 decomp/tools/verify_ultra_native.py          # 26/26
python3 decomp/tools/verify_ultra_native.py --full   # 38/38
```

`--full` additionally builds both models with the ULTRA oracle
(`decomp/tools/verify_ultra_oracle.py`, ultra14 profile — the
oracle in its checking role) and unpacks the
established from-source ultra150 packages, and compares every span
against the native forms. The three code patches are byte-identical
across ULTRA generations (catalogue §7), so the native forms are
checked against the shipped v1.5.0 **and** v1.4.x images as well.

**Generation pitfall (recorded so it is not rediscovered):** the
firmware-corpus files named `unpacked_*_ultra_fota.bin.raw` are
the **v1.4.x-era** ULTRA (NVDM tag `…ULTRA`), not v1.5.0. The
verifier unpacks the shipped v1.5.0 packages from
`public/firmware/` itself; the corpus raws serve as the v1.4.x
reference. The same pitfall applies to the ROFS assets (§4) — the
v1.4.x chime encodes differ from v1.5.0 for 14 files.

## 4. Data ports — native homes

| Data port (catalogue) | Native home | Form |
|---|---|---|
| BT default name "AirPods Pro" — NVDM records 3901/F202/F203 (group AB15) + the CM4 rodata occurrence (865 `0x0831788C`, 705 `0x0830F7A0`) | `../data/nvdm-defaults.json` + `bt_name.S` | The defaults the NVDM defaults builder (plan M4) emits; the rodata occurrence is the placed data section in `bt_name.S`. No patch step remains |
| NVDM FC06 firmware-version record | `../data/nvdm-defaults.json` | A build parameter (the tag), shared with the FOTA header TLV 0x0013; never a stored constant |
| ROFS chime set — 13 replaced chimes/clicks, `YFY_NT_Slide_Up.mp3` added (rid 0x010E), `en-US.bin`/`zh-TW.bin` prompt tables (prompt 0x2E inserted) | `../data/rofs/` (16 files + `manifest.json`) | Build inputs in the tree, extracted from the shipped v1.5.0 packages by `../data/rofs/extract_rofs_assets.py`; the manifest carries rid, size, stock size and SHA-256 per file. The ROFS assembler step (M4) consumes this set; the other 19 stock entries are carried from stock. `public/chimes/ultra/` MP3s are Studio web assets and are **not** these bytes (catalogue §6) |

## 5. MagicPairing

Its C source lives in `decomp/src/magicpairing/` and is compiled by
the segment build, which places the module and its hook/pointer
sections through the link (Task AD). `decomp/magicpairing-native-integration.md`
is the site-by-site specification (9 sites: 6 branch hooks,
1 literal-pool pointer, 2 ATCI table entries) for the remaining
step — converting the placed hook sections into call-site edits in
their containing functions, which are still unpromoted residue (the
named exception in segment-build.md) — including the decision on
the displaced AT+ENVDM/AT+EVIB handlers (**restore** the stock
handlers once placement is ours; the stub was a space accident of
the patch form, not an ULTRA feature) and the verification gates
(Unicorn harness + TS reference model) the landing must pass.

## 6. Future module homes (for the decomp restructure)

| Here | Future home in the restructured tree |
|---|---|
| `apple_mode_gate`, `popup_is_enabled`, `popup_mode_is_conditional` (both models) | the popup / Apple-mode configuration module — the AACP-adjacent config getters (popup_is_enabled is called from the AACP/popup path and itself calls the gate) |
| `volume_swipe_prompts` (both models) | the voice-prompt trigger module (it builds prompt requests for the VP request function) |
| `<model>/stock/` forms | each merges with its native form's file as the function's provenance base — the stock form is the byte-verified reference the native form's diff is audited against |
| `../data/` | the segment assembler's data inputs (M4): ROFS asset set + NVDM defaults |
| `../../magicpairing-native-integration.md` | retires when the call-site landing completes; its checklist outcomes are recorded in the plan |

## 7. Status after the Task AD landing (2026-12-13)

- **The whole-segment landing is done.** These native forms are
  build inputs of `tools/build_segment.py` (baselines `ultra` /
  `ultra150`); the patch layer is an oracle, not a build path.
- **MagicPairing is compiled and link-placed by the segment
  build.** What remains is the call-site conversion of its hook
  sections (containing functions still unpromoted) and the ATCI
  restore — the named exceptions in `../../segment-build.md`.
- **Our own changes ride the same source:** F3/F5 and any-device
  P1–P6 are ordinary code in `../magicpairing/magicpairing.c` /
  `siv_crypto.c` (verified — see the file headers and
  `docs/icloud-connect-analysis.md` §11), compiled by both the
  segment build and the oracle.
- **Case D3 (AACP case-sounds push) is NOT landed firmware.** It
  exists as an analysis, a reference model
  (`emulator/aacpCaseSounds.ts`) and tests — a spec for a future
  source change, deliberately not counted as a build input here.
