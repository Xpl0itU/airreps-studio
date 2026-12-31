# ULTRA delta catalogue — every ULTRA change vs stock CC, evidence-based

Status: **complete for the packages in hand** (2026-12-13). The
maintainer's baseline is the ULTRA builds, not stock CC — this
catalogue is the evidence base for that baseline: every byte that
differs between the provenance-verified stock CC packages and the
shipped ULTRA packages, for both AB1571AM models (S865 = Pro 3 V7 TB,
S705 = Pro 2 V5.3 TB), classified by cause. **Result: zero unexplained
ranges in the ULTRA lineage, on either model.** The port layer that
reproduces this delta from source is `scripts/ultra/build_ultra.py`
(§9); its verification results are in §10.

Method: each package was decrypted and unpacked with the project's
proven tooling (`scripts/unpack_tb.py`; header SHA-256 and every
per-segment SHA-256 verified for every package), the unpacked images
split by the mover table into DSP0 / CM4 / NVDM / ROFS, and diffed
segment by segment. CM4 diff ranges were classified against the known
site tables (the upstream ULTRA builders' patch sites, the
MagicPairing module/hook tables from `scripts/magicpairing/`); NVDM
was compared at record level (320 records per image, checksums
verified); ROFS was compared at file-content level (entry records and
layout compared separately). Addresses below are flash addresses
(CM4 segment base `0x081CA000`) unless stated otherwise.

## 1. Packages in scope

| Package | Tag (TLV 0x0013) | Size | SHA-256 |
|---|---|---|---|
| S865 stock CC (repo `public/firmware/`, == FOTA-host stock) | `V310.1.865.10.CC` | 1,624,576 | `47e72be0…d44615` |
| S865 ULTRA, v1.4.x era (corpus) | `V310.1.865.10.ULTRA` | 1,615,616 | `46beacca…b9bfb0d66`¹ |
| S865 ULTRA v1.5.0 (repo `public/firmware/`) | `V310.1.865.10.ULTRA.v1.5.0` | 1,612,544 | `917cc531…24627e0` |
| S705 stock CC (repo `public/firmware/`, == FOTA-host stock) | `V310.1.705.59.CC` | 1,601,920 | `0fcdac7d…61d30d9` |
| S705 ULTRA, v1.4.x era (corpus) | `V310.1.705.59.ULTRA` | 1,593,600 | `a43d0cd0…837c2`¹ |
| S705 ULTRA v1.5.0 (repo `public/firmware/`) | `V310.1.705.59.ULTRA.v1.5.0` | 1,590,528 | `feea187a…9c84a4` |

¹ Full hashes: S865 v1.4.x ULTRA
`46beacca3cd23c6b1ad323ac5b915b372e1fcb8141e2efe40c3feb8b9bfb0d66`;
S705 v1.4.x ULTRA
`a43d0cd07319f135ac0eb8e1e49d7756487e684ef1abc587f383cced676837c2`.

Two sibling one-off builds ship in the repo for S865 only — `PATCH`
(`V310.1.865.10.PATCH`) and `ARCADE` (`V310.1.865.10.ARCADE`). They are
**not** part of the ULTRA lineage; §8 catalogues them for completeness
because they share most of the patch layer.

## 2. Headline numbers (stock CC → ULTRA v1.5.0)

| Segment | S865 | S705 | Verdict |
|---|---|---|---|
| Header (outside payload descriptor, version TLV, region hashes) | identical | identical | no other header change exists |
| DSP0 (688,128 B) | **byte-identical** | **byte-identical** | ULTRA never touches DSP0 |
| CM4 (1,691,648 / 1,658,880 B) | 143 ranges, 8,010 B | 136 ranges, 8,018 B | 100% classified (§3–§4) |
| NVDM (131,072 B) | 113 ranges, 1,290 B raw | 114 ranges, 1,316 B raw | exactly 4 records change (§5) |
| ROFS (204,800 B) | 1,928 ranges, 192,708 B raw | 1,928 ranges, 192,708 B raw | exactly 16 file-content changes (§6) |

The v1.4.x-era ULTRA is the same delta minus MagicPairing: CM4
10 ranges / 43 diff bytes on both models, NVDM 4 records, ROFS the
same 16 content changes with the v1.4.x chime encodes (§7).

## 3. CM4 code patches (the "builder" patches, both ULTRA generations)

Ported verbatim from the upstream builders
(`scripts/build_ultra_launch.py`, `scripts/build_pro2_705_ultra.py`),
which verified the stock bytes against the disassembly; this catalogue
re-verified every site against the shipped packages. All sites are
inside one function each; replacements are the same length as the
stock bytes.

### 3.1 Apple-mode gate unlock (NVKEY 0xFC04)

| Model | Site | Stock | ULTRA |
|---|---|---|---|
| S865 | `0x08263B0C` (function entry) | `73 b5 11 4c` (push {r0,r1,r4,r5,r6,lr}; …) | `01 20 70 47` (`movs r0,#1; bx lr`) |
| S705 | `0x0825FD84` (function entry) | `37 b5 11 4d` | `01 20 70 47` |

The gate getter is replaced by a constant-true stub: the Apple-mode
check (NVKEY 0xFC04, expected value 0x7A, read via the NVKEY reader
at `0x081E63E0` on S865) can never lock the popup off — in particular
after a Mover-2 NVDM wipe, which omits 0xFC04. The rest of the stock
function body remains in place, unreachable. The RAM cache byte
(S865 `0x142082F0`, S705 `0x14208680`) is referenced only inside this
function (upstream-verified).

### 3.2 Popup default-ON fallbacks (NVKEY 0xFB03 absent)

When 0xFB03 is absent, stock caches "popup off" and returns 0. ULTRA
flips both fallback sites (they share one RAM cache byte) to cache 0
(ON) and return 1 from the first. Explicit 0xFB03 values are
unaffected (0 = ON, 1 = OFF, 2 = conditional).

| Model | Site | Stock → ULTRA |
|---|---|---|
| S865 | `0x0825CE06` (10 B) | `2e 70 00 22 ac f0 29 fa 00 20` → `00 22 2a 70 ac f0 29 fa 01 20` |
| S865 | `0x0825CE62` (5 B) | `25 70 00 22` → `00 22 22 70` (4 diff bytes) |
| S705 | `0x08259822` (10 B) | `35 70 00 22 a8 f0 8f fd 00 20` → `00 22 32 70 a8 f0 8f fd 01 20` |
| S705 | `0x0825987E` (5 B) | `25 70 00 22` → `00 22 22 70` (4 diff bytes) |


### 3.3 Directional volume-swipe clicks

The volume-swipe handler (S865 `0x0824FE24`, S705 `0x0824C944`) is
re-routed so a non-limit swipe **up** plays the new prompt 0x2E
(ROFS `YFY_NT_Slide_Up.mp3`, rid 0x010E — the file §6 adds), swipe
**down** keeps prompt 0x32, and the min/max prompts 0x33/0x34 are
preserved, their branches re-aimed at the shared request path.

| Model | Site | Size | Notes |
|---|---|---|---|
| S865 | `0x0824FE40` | 21 B patch, 17 diff bytes in 3 ranges (`FE40–FE41`, `FE45–FE4E`, `FE4F–FE56`) | main re-route |
| S865 | `0x0824FE62` | 2 B, 1 diff byte | min branch → shared request |
| S865 | `0x0824FE7E` | 2 B, 1 diff byte | down branch → shared request |
| S705 | `0x0824C960` | 21 B patch, 17 diff bytes in 3 ranges | main re-route |
| S705 | `0x0824C982` | 2 B, 1 diff byte | min branch |
| S705 | `0x0824C99E` | 2 B, 1 diff byte | down branch |

### 3.4 Bluetooth default name (rodata)

One CM4 rodata occurrence of the stock default name is overwritten
in place (11 bytes; the trailing NUL is kept):

| Model | Address | Stock | ULTRA |
|---|---|---|---|
| S865 | `0x0831788C` | `cc ultimate` | `AirPods Pro` |
| S705 | `0x0830F7A0` | `cc ultimate` | `AirPods Pro` |

The other three occurrences of the stock name live in NVDM records
(§5) — four occurrences total, all accounted for.

## 4. CM4 MagicPairing (v1.5.0 only)

The iCloud Connect patch, analysed in full in
`docs/icloud-connect-analysis.md` and reconstructed in source in
`scripts/magicpairing/`. Its complete byte footprint vs stock:

| Item | S865 | S705 |
|---|---|---|
| Module region (0x1F80 B slot carved from stubbed stock AT-handler space) | `0x0822F300–0x08231280`; 123 diff ranges, 7,937 diff bytes | `0x0822F2E0–0x08231260`; 116 diff ranges, 7,945 diff bytes |
| Branch hooks (B.W) | `0x0825AA72`, `0x0825BAE0`, `0x0825F67C` | `0x08257526`, `0x0825851C`, `0x0825BD64` |
| Branch hooks (BL) | `0x0825AE30` (2 ranges — one encoding byte coincides with stock), `0x0825AFC8`, `0x0827B5F0` | `0x082578DC` (2 ranges), `0x08257A06`, `0x08277868` |
| Pointer patch — `bt_gap_get_link_key` literal pool | `0x0821E724` (3 diff bytes) | `0x0821E704` (3 diff bytes) |
| Pointer patches — ATCI table redirects to `mp_atci_stub` (finding F8) | `0x083118D0`, `0x08311950` (2 diff bytes each) | `0x08309A54`, `0x08309AD4` (2 diff bytes each) |

Nothing else in CM4 differs. The stock AACP 0x0002 capabilities
packet (S865 `0x0830AE32`, S705 `0x0830310B`) is **byte-identical**
in ULTRA — an upstream invariant this catalogue confirms, and the
port layer asserts (§9).

## 5. NVDM defaults — exactly 4 of 320 records

Record-level diff (both models, both ULTRA generations; all other
316 records byte-identical, all checksums valid):

| Record (group `AB15`) | Stock payload | ULTRA payload |
|---|---|---|
| `3901` | `cc ultimate` (11 B) | `AirPods Pro` (11 B) |
| `F202` | `cc ultimate` | `AirPods Pro` |
| `F203` | `cc ultimate` | `AirPods Pro` |
| `FC06` (firmware version) | `V310.1.865.10` / `V310.1.705.59` (13 B) | the build's version tag: `…ULTRA` (19 B, v1.4.x) or `…ULTRA.v1.5.0` (26 B, v1.5.0) |

The ~100 raw diff ranges in the segment are layout fallout, not
content: the builders rebuild every NVDM sector (records are
re-serialised in order with recomputed offsets and checksums), so a
longer FC06 payload shifts every subsequent record in its sector.
The record-level statement above is the complete semantic delta.

## 6. ROFS — exactly 16 file-content changes

Stock ROFS holds 34 entries (33 distinct names — `ui.lz4` appears
twice, rids `0x00FE` and `0xFFFF`); ULTRA holds 35. Entry records are
byte-identical to stock except their offset/size fields; contents not
listed here are byte-identical to stock (they move only because the
segment is repacked). The complete content delta, identical for both
models:

| File | Stock size | ULTRA v1.5.0 size | What |
|---|---|---|---|
| `YFY_NT_Connect_or_InEar.mp3` | 4,825 | 9,360 | replaced chime (48 kHz mono transcode) |
| `YFY_NT_Disconnected.mp3` | 5,017 | 9,120 | replaced chime |
| `Doorbell.mp3` | 4,557 | 11,328 | replaced chime (Find My) |
| `Failed.mp3` | 2,256 | 4,992 | replaced chime |
| `YFY_NT_Low_Bat.mp3` | 7,417 | 9,216 | replaced chime |
| `YFY_NT_Noise_Adaptive.mp3` | 4,825 | 10,752 | replaced chime |
| `YFY_NT_Noise_Anc_Off.mp3` | 5,689 | 8,256 | replaced chime |
| `YFY_NT_Noise_Anc_On.mp3` | 4,153 | 8,448 | replaced chime |
| `YFY_NT_Noise_Trans.mp3` | 4,249 | 7,872 | replaced chime |
| `mic-close-16kHz-16bit.mp3` | 3,264 | 3,648 | replaced chime (mic mute) |
| `YFY_NT_Slide_Max.mp3` | 1,152 | 2,400 | replaced click |
| `YFY_NT_Slide_Min.mp3` | 1,056 | 2,400 | replaced click |
| `YFY_NT_Slide_Normal.mp3` | 768 | 2,400 | replaced click (−1 st down-click) |
| `YFY_NT_Slide_Up.mp3` | — | 2,160 | **added** (rid `0x010E`, +1 st up-click for §3.3) |
| `en-US.bin` | 155 | 159 | prompt table: count 56→57, prompt 0x2E entry (`2e 01 0e 01`) inserted after prompt 0x29 |
| `zh-TW.bin` | 113 | 115 | prompt table: count 56→57, prompt 0x2E entry (`2e 00`) inserted after prompt 0x29 |

Structural facts, all verified byte-level: the Slide_Up entry record
is the stock Slide_Normal record with rid and name replaced (exactly
the upstream builders' construction), inserted immediately before
`vpConfig.bin` so resource IDs stay sorted; `vpConfig.bin` content
is unchanged; the repack layout (16-byte header, 72-byte entries,
4-byte-aligned contents, 0xFF fill, header used-fields =
round-up-to-4K of the content end) is the builders' algorithm and
reproduces the shipped segment exactly (§10).

**Chime provenance.** The shipped encodes are the upstream builders'
level-matched 48 kHz transcodes of AirPods Pro chime sources (the
`CHIME_MAP` parameters in `build_pro2_705_ultra.py`). The MP3 files
under `public/chimes/ultra/` are Studio **web assets**, not the
shipped encodes: same durations/sizes for most files but different
bytes (a different encode of the same audio) — only the three Slide
files byte-match the shipped ROFS contents. The port layer therefore
takes ROFS contents from the shipped packages themselves (§9), which
are the authoritative build inputs.

## 7. What v1.5.0 added over the v1.4.x-era ULTRA

Diffing the two ULTRA generations against each other separates the
functional patch from packaging churn:

- **CM4:** the complete MagicPairing footprint of §4 (module, 6
  branch hooks, 3 pointer patches) — and nothing else. The builder
  patches of §3 and the name rodata are byte-identical across
  generations.
- **NVDM:** only the FC06 payload grows (`…ULTRA` → `…ULTRA.v1.5.0`)
  plus sector-layout fallout.
- **ROFS:** the same 34→35 file set, but 14 files were re-encoded
  between generations (the v1.4.2 chime-tail revision: fade/tail
  changes — Doorbell, Failed, Low_Bat, the three Slide clicks and
  Slide_Up change bytes at identical sizes; Connect, Disconnected,
  the four Noise chimes and mic-close grow slightly). Everything else
  is content-identical.
- **Header:** version TLV follows the tag; nothing else.

One inconsistency worth recording: the in-repo upstream builders as
committed carry `VERSION_TAG = …ULTRA.v1.4.2`, which matches
**neither** shipped generation (v1.4.x-era packages carry the plain
`…ULTRA` tag). The committed builder scripts are a later revision
than the shipped v1.4.x packages. In the port layer the tag is a
build parameter, never a constant (§9).

## 8. Sibling variants (S865 only): PATCH and ARCADE

Both share: the §3.1 gate site, §3.2 popup sites, §3.4 name rodata,
and the §5 NVDM records (with their own FC06 tags). Neither has the
§3.3 swipe patch or MagicPairing. PATCH keeps the stock ROFS;
ARCADE replaces 8 chime contents with the arcade set (the assets in
`public/chimes/arcade/` byte-match its ROFS exactly).

Both also carry one delta ULTRA does **not** have — three extra
ranges inside the orphaned stock gate-function body, all
**unreachable** because the §3.1 stub returns at the function entry:

| Address | Stock | PATCH/ARCADE | Reading |
|---|---|---|---|
| `0x08263B16–0x08263B1B` | `00 23 23 70 00 20` (movs/strb/movs — the "cached ≠ 0xFF" path) | `7a 3b 58 42 58 41` | dead-code overwrite; first byte is 0x7A, the expected 0xFC04 value — consistent with a patch-tool marker/filler, not code |
| `0x08263B40–0x08263B42` | `25 70 ea e7` (`strb r5,[r4]`; `b 0x8263B1A`) | `bf 00 e5 e7` (`nop`; `b 0x8263B10`) | cache-store neutralised and branch re-aimed — inert in dead code |
| `0x08263B50` | `e3` | `de` | one byte of a further branch in the dead body, re-aimed |

Classification: an earlier patch tool's belt-and-braces neutralisation
of the gate body. It has no behavioural effect (the stub precedes
it), and the ULTRA baseline deliberately keeps the stock body bytes —
**not ported**, recorded here so the ranges are never mistaken for an
ULTRA change or an unexplained diff.

## 9. The port layer — `scripts/ultra/build_ultra.py`

The complete delta above is implemented as one generalised build over
the stock CC package, generalising the two upstream per-model
builders and the MagicPairing reconstruction. Every port is
individually toggleable; profiles set the defaults and flags
override them:

| Toggle | Default (ultra150) | Implements |
|---|---|---|
| `--gate` / `--no-gate` | on | §3.1 |
| `--popup` / `--no-popup` | on | §3.2 |
| `--swipe` / `--no-swipe` | on | §3.3 |
| `--bt-name-port` / `--no-bt-name-port` | on | §3.4 (name string via `--bt-name`) |
| `--magicpairing` / `--no-magicpairing` | on (ultra150), off (ultra14) | §4, compiled from `scripts/magicpairing/` source (F3/F5 fixes included) |
| `--nvdm-name` / `--no-nvdm-name` | on | §5 name records |
| `--nvdm-version` / `--no-nvdm-version` | on | §5 FC06 (tag via `--version-tag`) |
| `--rofs` / `--no-rofs` | on | §6; contents extracted from a shipped ULTRA package (`--rofs-assets-from`; for ultra150 the default is the committed `public/firmware/` ULTRA package of the same model) |

Profiles: `ultra150` (all on, tag `…ULTRA.v1.5.0`), `ultra14` (no
MagicPairing, tag `…ULTRA`), `stock` (all off — the no-op
round-trip). Every patch site asserts its stock bytes before writing;
the NVDM port asserts the 320-record set and the exact changed-record
set; the build asserts the AACP caps invariant implicitly (it never
writes outside its sites) and the pack step round-trips through the
verifier. Keys come from the environment only, as everywhere in this
project. The script needs no third-party Python packages (AES via
`scripts/unpack_tb.py`); the MagicPairing module build needs Arm GCC
15.2.x (`MP_GCC`) for the characterised near-match.

## 10. Verification of the port (2026-12-13)

Built from stock CC with `scripts/ultra/build_ultra.py` (packages are
local-only, in the firmware corpus, never in git):

| Build | Result vs shipped |
|---|---|
| S865 `ultra14` profile | **whole package byte-identical** to the shipped v1.4.x ULTRA (SHA-256 `46beacca…`, §1) |
| S705 `ultra14` profile | **whole package byte-identical** to the shipped v1.4.x ULTRA (SHA-256 `a43d0cd0…`) |
| S865 `ultra150` profile | DSP0 / NVDM / ROFS byte-identical to shipped v1.5.0; CM4 differs in 97 ranges / 3,413 B, **all inside the MagicPairing envelope** (module region + hook sites — the known near-match + F3/F5 source fixes); the whole package is byte-identical to the project's established F3/F5-fixed rebuild (`12e316ee…`) |
| S705 `ultra150` profile | same shape: non-CM4 segments byte-identical; CM4 95 ranges / 3,412 B, all inside the envelope; package byte-identical to the F3/F5-fixed rebuild (`376fbbd3…`) |
| S865 `stock` profile (no-op) | all four segments byte-identical to stock CC (package bytes differ only in the LZMA stream — Airoha's packer is not the builders' packer; the unpacked image is the identity that matters) |

Further checks on the from-source v1.5.0 builds:

- **Unicorn harness** (`scripts/magicpairing/unicorn_harness.py`,
  modules taken from the built packages, `--expect-deletekeys fixed
  --expect-f5 fixed`): **all checks passed, both models**.
- **Integrated emulator boot** (S865 build): the boot trace is
  indistinguishable from stock CC — identical instruction count
  (26,233,745), identical cycle count (60,524,623), identical MMIO
  first-touch sequence, and the same known peripheral wall (unmapped
  read at `0x00800000` from `0x081CB186`, fault escalation to lockup
  reproduced). The boot path reaches `main` and never executes a
  patched region before the wall, so identity is the expected — and
  strongest available — result.
- **Repo test suite:** 229/230 (the one failure is the known
  load-flaky fake-timer test in `src/lib/protocol.test.ts`; it passes
  35/35 standalone. This task changed no TypeScript.)

## 11. What is not ported, and why

- **PATCH/ARCADE gate-body edits (§8):** behaviourally inert dead
  code; the ULTRA baseline does not contain them. Recorded, not
  ported.
- **A native-source form of the §3 patches:** the ports above are the
  patch/port layer (site tables + the MagicPairing C). Their
  native form — ordinary source edits inside the recompiled CM4
  segment — still waits on the whole-segment source build
  (`docs/firmware-dev-loop.md` §4, M3), whose no-op target is now
  defined against this catalogue: stock segments with this port
  layer applied must equal the shipped ULTRA segments.
- **DSP0:** nothing to port — ULTRA never modifies it (verified
  byte-identical in every pair diffed, including across ULTRA
  generations).

## 12. Addendum (2026-12-13): S605 ULTRA — upstream v1.7.0

Upstream v1.7.0 added the third AB157x ULTRA: **S605 (AirPods 4 V3 TB),
`V310.1.605.27.ULTRA.v1.5.0`** (shipped package SHA-256 `e7a3e5a0…`;
stock `V310.1.605.27` SHA-256 `a7f2fe02…`, the provenance-verified
corpus package, also now bundled by Studio). S605's identity is
settled in `docs/model-map.md` (CONFIRMED: AirPods 4 V3 TB). The delta
was catalogued with the same method as §2–§6; **zero unexplained
ranges**:

| Segment | Stock → shipped ULTRA | Classification |
|---|---|---|
| DSP0 (0xBE000) | **byte-identical** | ULTRA never touches DSP0 — holds on the third model too |
| CM4 (0x199000) | 119 ranges / 7,011 B | MagicPairing cave + 8 sites; gate; popup ×2; swipe ×3; name rodata ×2 + 4 NAME_RESET immediates |
| NVDM (0x20000) | 258 ranges / 2,556 B raw | exactly **4 of 357 records** (3901/F202/F203 name, FC06 tag); the rest is sector-rebuild layout fallout, as on 865/705 |
| ROFS (0x32000) | 1,928 ranges / 192,708 B | wholesale segment replacement — see below |

Model-specific shape, vs the 865/705 pattern:

- **MagicPairing placement differs structurally:** no carved stub
  region — the module compiles into the **AT+EAUDIO `.text` cave at
  `0x0822FBF8..0x08231774` (7,036 B)** and only ONE ATCI table entry
  (`0x0830D8CC`) is redirected. Eight patch sites total (link-key
  table `0x0821F224`, AACP unknown-op `0x08259590`, AACP send
  `0x08259944`, init call `0x08259A3E`, AWS RX `0x0825A560`, BLE ADV
  `0x0825DEC0`, InfoRsp `0x082799C8`, ATCI `0x0830D8CC`). The AACP
  0x0002 caps packet is deliberately kept 100% stock (upstream
  builder asserts its header/tail).
- **Name port:** ULTRA name is **"AirPods"** (not "Pro"). Stock
  carries two default-name strings — mode-1 `"AirPods "` (trailing
  space is stock's own) at `0x083136A4` and mode-0 `"cc ultimate"` at
  `0x083136AD` — plus four NAME_RESET write-length immediates
  (`0x0825A872/87E` from 8, `0x0825A8A8/8B2` from 11, all → 7).
- **Code patches:** gate at `0x08261EE0` (same 4-byte unlock; its
  0xFC04 cache is `0x14208080`), popup fallbacks at `0x0825B8B6` /
  `0x0825B912`, swipe/volume-click handler at `0x0824E2E8` +
  branches `0x0824E30A` / `0x0824E326` — same classes as §3.
- **ROFS is a transplant, not an entry-level rebuild:** the shipped
  segment is the shared ULTRA chime ROFS (SHA-256 `82edc4e2…`, the
  same segment the 705 ULTRA carries) replacing the stock segment
  verbatim. The §6 entry-level method does not apply here and the
  port layer does not pretend otherwise.

### 12.1 Reconciliation + port verification (2026-12-13)

- **TARGET_605 addresses verified independently** against the
  decrypted stock image (`scripts/magicpairing/verify_605_targets.py`,
  all checks pass): every patch site's stock bytes, both pointer
  sites, the three decodable BL targets vs `airoha_targets.h`, and
  function-entry disassembly for the 11 sampled `ADDR_*` values.
- **One source, three targets:** the merged tree's MagicPairing
  source (F3/F5 fixes + P1–P6 any-device) now builds for 605 too.
  One reconciliation fix was needed: upstream's 605 compile uses
  `-Werror`, which rejects the intentional `mp_state_t` overlay cast
  in `mp_get_state`; the cast is now wrapped in a scoped
  `-Waddress-of-packed-member` pragma (diagnostics only, no codegen
  effect). Our module occupies 4,704 of the 7,036 cave bytes.
- **Harness:** `unicorn_harness.py` gained the 605 target (single
  ATCI field; `load_symbols` now anchors ELF symbols at the model's
  module base — the 605 link orders functions by source file, so
  the old `xor16` anchor pointed mid-module). The full battery
  (crypto, F5-fixed, handshake, any-device, BLE ADV, DeleteKeys-fixed,
  ATCI, migration) **passes on 605**; 865/705 batteries re-run
  unchanged and pass, and diff confinement vs the shipped v1.5.0
  CM4s is again 0 ranges outside module + hook sites.
- **Port:** `scripts/ultra/build_ultra.py` gained the 605 model
  (per-model raw/flash mapping, 357-record NVDM, 605 name port,
  605 MagicPairing port, ROFS transplant). The `ultra150` build is
  **byte-identical to upstream's own model builder run on the same
  source** (package SHA-256 `29727a39…` from both paths), and vs the
  shipped ULTRA package: DSP0 / NVDM / ROFS byte-identical, CM4
  160 ranges / 4,558 B **all inside the MagicPairing envelope**
  (cave + 8 sites — our source fixes + local toolchain codegen).
  The 865 `ultra14` byte-exactness gate was re-run after these
  changes: still byte-identical (`46beacca…`).
- **CI note (superseded by Task AD, 2026-12-13):** the CI firmware
  job no longer rebuilds packages at all. `scripts/ci/verify-source-firmware.sh`
  runs the source build's gates (`decomp/tools/build_segment.py`)
  plus the oracle checks in their checking role and produces no
  packages; `build_magicpairing.py` and upstream's
  `build_airpods4_605_ultra.py` are oracles now
  (`decomp/tools/verify_magicpairing_oracle.py`,
  `decomp/tools/oracle_upstream/`). The 605 source build itself is
  named exception E-605 in `decomp/tools/oracle_upstream/README.md`.

## 13. Addendum (2026-12-13): ULTRA v1.6.0 — upstream v1.9.0

Upstream v1.9.0 replaced the three top-level `*_ultra_fota.bin`
packages with ULTRA **v1.6.0** (whole-file SHA-256: S865
`ffb9b5fb…`, S705 `a276647f…`, S605 `0b0fe392…`; sizes 1,613,568 /
1,591,552 / 1,667,840). Header TLV 0x0013 and NVDM FC06 both read
`…ULTRA.v1.6.0`. Measured with the repo unpacker (header + segment
SHAs verify on all three). The v1.5.0 packages are preserved at
`public/firmware/ultra-v150/` — our Gate-2 oracle, CI staging and
the CUSTOM.v1 build inputs still reference that generation, and
`scripts/ci/stage_corpus.py`, `decomp/tools/verify_ultra_native.py`
and `decomp/tools/verify_ultra_oracle.py` were repointed at the
preserved copies in the same merge.

> **REVERTED UPSTREAM (v1.9.2, 2026-12-13).** Upstream restored
> the v1.5.0 packages and deleted the v1.6.0 builder/verifier after
> a hardware regression report on real buds: the buds would not
> connect properly, the left bud kept disconnecting and replaying
> the connection sound, and static returned. Everything in this
> section is therefore a catalogue of a withdrawn build, kept as
> the behavioural reference it was measured as — it is not a
> shipping baseline. The shared-design risk is under diagnosis on
> a separate track: the case-sounds design is common to upstream's
> v1.6.0 and our module, but the hook placement differs — upstream
> placed two new D3 hook sites (the post-registration push and the
> 0x0009 write hook, §13.1), while our segment build does not
> place those sites yet, so in our build the only live case-sounds
> path is the `12 3A` bearer via the existing AACP hook. Our
> `decomp/src/magicpairing/` module was deliberately **not**
> reverted with upstream's `scripts/magicpairing/` sources: our
> F3/F5/P1–P6 work predates v1.6.0 and is ours; the regression is
> in upstream's v1.6.0 implementation, not in the shared design's
> earlier form.

Headline: **v1.6.0 is a MagicPairing-module-only release.** DSP0 and
ROFS are byte-identical to v1.5.0 on all three models (ROFS SHA-256
`82edc4e2…`, the §6 chime set); NVDM differs from v1.5.0 in exactly
**2 bytes** (the FC06 version-tag digit `5`→`6` plus the record's
checksum byte, +1). Everything else is the recompiled module and
its hook sites.

### 13.1 CM4 delta vs v1.5.0 (S865 / S705)

- Module cave (0x1F80 at 0x0822F300 / 0x0822F2E0): recompiled from
  the v1.6.0 source — 4,757 B (865) / 4,758 B (705) differ inside
  the cave.
- Outside the cave, **only hook sites**: the nine v1.5.0 sites with
  retargeted branch/pointer encodings (1–3 B each, incl. the two
  ATCI stub pointers), plus **two new D3 sites**:
  - BL at 0x0825AA46 (865) / 0x082574FA (705): stock instruction
    (`01f0e3fb` / `01f0a3fb`) → `mp_aacp_post_reg_hook`.
  - B at 0x0825AB06 (865) / 0x082575B2 (705): stock bytes
    `31490097` → `mp_aacp_ctrl_trampoline`.
- Vs stock the totals are 8,028 B / 141 ranges (865) and 8,024 B /
  145 ranges (705): the §3 + §4 v1.5.0 delta with the module
  recompiled and the two D3 hooks added. The three code patches
  (gate / popup / swipe) and the name rodata are unchanged from
  v1.5.0 — no outside-cave diff beyond the hook sites.

### 13.2 CM4 delta vs v1.5.0 (S605)

4,770 B total, again module + hooks only. The 605 module lives in
the AT+EAUDIO `.text` cave at flash 0x08171BF8 (§12); upstream's
v1.6.0 builder mixes two address spaces: the cave base is expressed
in unpacked-raw-image space ("cave 0x0822FBF8" = flash 0x08171BF8;
0xBE000 is the CM4 segment's offset within the raw image), while
the hook sites are expressed in true flash VMAs. Correction (per
docs/v160-regression-analysis.md): both D3 hook words sit at their
intended flash VMAs (0x08259564 / 0x0825961A) with correct in-cave
targets — there is no +0xBE000 misplacement in the packages; an
earlier phrasing of this section conflated the two spaces. The module
**grew**: v1.5.0 occupied up to ~0x081729DA (0xFF beyond), v1.6.0
extends to ~0x08172F2C, still inside the cave's free space. Eight
v1.5.0 hook sites retargeted (2 B each: gap-key pointer
0x08161224, AACP trampoline 0x0819B592, send-0031 0x0819B946,
init 0x0819BA40, AWS RX 0x0819C562, BLE adv 0x0819FEC2, info-rsp
0x081BB9CA, ATCI pointer 0x0824F8CC) plus the two new D3 sites
(BL 0x0819B564, was `01f084fb`; B 0x0819B61A, was `31490097`).

### 13.3 The three headline behaviours

**(a) Mac-first iCloud Connect.** The v1.6.0 SendKeys handler
accumulates provisioning TLVs across multiple 0x0031 packets /
connections (accKey-only → inert, accHint-only → provisioned),
adopts the host ratchet TLV in all forms, keeps scoped DeleteKeys
and the complete RequestKeys mask handling. This is our P1–P4
design, re-implemented upstream (the builder docstring credits
it). Divergences from our P1–P6 source: upstream's CID 0x0030
Msg1→Msg3 handshake keeps the v1.5.0-era framing and status
numbering (ours was reworked and is the harness-proven superset);
upstream has no P6 diagnostics (NVKEY 0xFC21 event mirror); record
migration exists on both sides (theirs `mp_prov_migrate`, same
shape); link-key cache is 8 slots (theirs) vs 4 (ours). No
Mac-first case was found that our implementation lacks.

**(b) Forget-Device BLE ID rotation.** On a full DeleteKeys
(0x0032, untyped / full class): zero the FC-cloud wire key and
master address, regenerate IRK + EncKey (the F3 behaviour), clear
the link-key cache, and rotate the current BLE RPA from the new
IRK (`mp_rotate_ble_rpa`: fresh 3-byte prand, `ah(IRK, prand)`,
set random address). The BLE identity rotation is a direct
consequence of IRK regeneration — there is no separate identity
record or store. Trigger is host Forget; scoped (P4) deletes do
not rotate. Our F3 already did all of this, plus periodic RPA
rotation ours adds in `mp_ble_adv_encrypt`; nothing new to port.

**(c) iOS Charging Case Sounds — our D3, implemented upstream.**
Upstream implemented exactly the mechanism our
`docs/case-analysis.md` §4/D3 root-caused and §5/B1 + §7 designed
(the builder docstring credits the "D3 surface fix"):

- **State push:** a BL hook at the tail of the AACP 0x000F
  notification-registration path calls `mp_aacp_post_reg_hook`,
  which runs the stock post-reg routine, then pushes AACP control
  packets for **0x31** (case-tone config) and **0x40** (case-tone
  volume) in the format `04 00 04 00 09 00 <id> <val> 00 00 00` —
  byte-for-byte the shape our emulator model
  (`emulator/aacpCaseSounds.ts`) specified. This is the push whose
  absence greyed out the iOS toggle.
- **Writes:** a B hook on the AACP 0x0009 unknown-control fallback
  (`mp_aacp_ctrl_trampoline` → `mp_aacp_handle_ctrl`): 0x31 accepts
  0x01 (on) / 0x02 (off) — any other value re-pushes the current
  state; 0x40 clamps 0..100. Writes apply, echo in genuine style,
  persist, and AWS-sync to the partner bud. Unknown control IDs
  fall through to the stock unknown-control path.
- **Second bearer:** opcode 0x3A in `mp_aacp_handle_ext` accepts
  the direct case-sound packet — both the short form and the long
  `12 3A 00 01 00 08 [setting]` form from the protocol record —
  with 0x00 = on / 0x01 = off mapped onto the same 0x31 state and
  echoed on the control bearer: the cross-bearer sync our model
  required.
- **State:** the FC20 record's spare bytes, as our §7 proposed —
  `reserved[1]` = tone config (0/1 = on, 2 = off), `pad[0]` =
  volume + 1 (0 = default 100). The record stays exactly 100
  bytes, so v1.5.0 records are compatible and zero-filled legacy
  bytes read as the defaults (on / 100).

**Verdict: this validates the D3 analysis** — the root cause (no
post-registration 0x31/0x40 state push), the packet bytes, the
values, both bearers, and the persistence design all match.
Differences are of degree, not kind: (1) hook point — upstream
hooks the registration tail and calls the stock routine first,
where our §7.2 sketched appending to the stock push blob; the
wire result is the same and upstream's is cleaner; (2) upstream
AWS-syncs tone state to the partner bud, which our design left
local; (3) scope — v1.6.0 fixes the iOS *surface* only. The
audible gating of our B2 (per-event VP gating on 0x31) and B3
(lid-open silence) is **not** in v1.6.0, exactly the limit §7.4
stated for a B1-only fix; B2/B3 remain design-only on both sides.

**Port status:** the case-sounds surface was adopted into our
source module (`decomp/src/magicpairing/`) as part of the v1.9.x
merge union and validated there (Gate 2 PASS, harness 66/66,
targeted case-sound checks 7/7 per model) — our tree now carries
D3 as source, and the segment build compiles it into the module
(the 0x3A bearer is live through the already-hooked
`mp_aacp_handle_ext` path). One wiring step remains for the port
track: the two **new hook sites** (post-reg BL, ctrl-trampoline
B) are not yet placed by `build_segment.py` — `targets.json` has
no entries for them — so a source-built package does not yet
perform the post-registration push or the 0x0009 write handling
until those placements (and the Gate-2 envelope's hook list) are
added. The rest of v1.6.0 needed no port: (a) and (b) were
already ours in superset form.

### 13.4 Dispositions

- `scripts/build_ultra_v160.py` / `scripts/verify_ultra_v160.py`:
  catalogued reference only, never build paths (source-only rule).
  Note the verifier targets upstream's own tree layout and Msg
  framing, so it cannot verify our union module as-is; the fork's
  segment build + Unicorn harness are the applicable gates.
- `models.ts` `sha256` for the v1.6.0 entries is again the package
  **header SHA field**, not the whole-file SHA-256 (verified on
  all three) — the v1.8.0 quirk persists upstream.
- CUSTOM.v1 is unaffected: it is a v1.5.0-baseline build and its
  listing says so; no claim in it changes. Two flags for the next
  custom build: its listing should gain case sounds (now in our
  source), and the Gate-2 oracle baseline (v1.5.0 vs the new
  module) needs a conscious decision, since the module envelope
  now legitimately differs from v1.5.0 by the D3 additions.

## 14. Addendum (2026-12-15): ULTRA v1.7.0 — Studio v1.11.0

Upstream Studio v1.11.0 (fork merge `833775f`) ships ULTRA
**v1.7.0** for S865 only, as the recommended Pro 3 V7 TB build;
v1.5.0 stays in the catalog as the rollback. The shipped package
is **revision 5** (whole-file SHA-256
`a850748433a7964193827d4a6d7c744f2268cc19f2bb91d478219970c91ad252`,
1,615,360 B; corpus copy `V310.1.865.10_ultra_v170_fota.bin`).
Measured with the repo unpacker; header SHA-256 and every
per-segment SHA-256 verified after decryption (all valid).
Identity is from the package itself, not the catalog text:
header TLV 0x0013 reads `V310.1.865.10.ULTRA.v1.7.0` and the
target-chip TLV reads `AB1571AM_Earbuds` — S865 / AB1571AM.
The mover table is identical to v1.5.0/stock. An earlier internal
test build reports the same version string with a different CM4;
identification is by hash, as the catalog itself does.

**Revisions.** v1.7.0 went through (at least) revisions 1, 4 and
5 in the merge history. CM4 and NVDM are **byte-identical across
all three revisions** (CM4 `6268a8a6…`, NVDM `d46d0050…`); only
ROFS changes: rev 1 → rev 4 replaces the four Slide prompt
contents (the "AirPods-style volume swipe ticks"), rev 4 → rev 5
replaces exactly three prompt contents (§14.5). Everything below
about CM4/NVDM is therefore a single v1.5.0 → v1.7.0 step.

### 14.1 Segment delta (S865)

| Segment | vs v1.5.0 | vs v1.6.0 | vs stock |
|---|---|---|---|
| DSP0 (688,128 B) | **byte-identical** | **byte-identical** | **byte-identical** (`3fcca1fd…`) |
| CM4 (1,691,648 B) | 110 ranges, 3,128 B | 137 ranges, 4,840 B | 145 ranges, 8,044 B |
| NVDM (131,072 B) | 2 B (FC06 digit + checksum) | 2 B (FC06 digit + checksum) | the v1.5.0 four-record delta (§5) |
| ROFS (204,800 B) | new chime encode set (§14.5) | differs (v1.6.0 ROFS was v1.5.0's) | the §6 set, re-encoded (§14.5) |

NVDM in detail (record-level parse, 320 live records on every
image): v1.7.0 vs v1.5.0 and vs v1.6.0 differ in exactly one
payload byte — the FC06 version digit (`5`→`7`, resp. `6`→`7`)
— plus that record's checksum byte. **No NVDM default changed
in v1.7.0.** Against stock, the delta is v1.5.0's exactly
(3901/F202/F203 name records + FC06).

CM4 against stock is the §3 + §4 v1.5.0 delta (gate stub at
0x08263B0C, popup fallbacks, swipe re-route, name rodata — all
byte-identical to v1.5.0 at those sites) plus the new hook layer
of §14.2. The release claim "iCloud Connect, the popup and
audio are the same as v1.5.0" is verified for popup (sites
unchanged) and audio (DSP0 identical; ROFS is assets, §14.5);
for iCloud Connect see §14.3(a).

### 14.2 CM4 delta vs v1.5.0 — the cave recompile + six new hooks

Of the 3,128 diff bytes, **3,088 B are inside the module cave**
and **40 B are 20 outside-cave ranges**. Inside the cave:

- `0x0822F300–0x0822F6D0` and `0x0822F6D6–0x0822F7A4` are
  **byte-identical to v1.5.0** — this span carries the CID 0x0030
  session dispatcher (§14.3(a)).
- `0x0822F7A4–0x08230418` is recompiled: it shares **no** ≥32 B
  identical span with v1.6.0's compiled code (the first
  v1.6.0/v1.7.0 common span is the stock tail at 0x08230634).
  v1.7.0's module is a new compile on the v1.5.0 lineage, not a
  continuation of v1.6.0's.
- The tail `0x08230418–0x08231280` is shared stock code, as in
  both earlier generations.

Outside the cave, nine sites are the known v1.5.0 hook set with
encodings retargeted to the new cave layout (AACP send-0031
B.W at 0x0825AA72 → 0x08230250; BL at 0x0825AE30 → 0x0822FEE8;
literal bytes at 0x0825AFCA / 0x0825BAE2 / 0x0827B5F2; the
0x0825F67E halfword; ATCI pointer words at 0x083118D0 /
0x08311950 → 0x0823004D). The remaining sites are **new in
v1.7.0** — none of them exists in v1.5.0 or v1.6.0:

| Site | Stock → v1.7.0 | Target | What it is |
|---|---|---|---|
| 0x0821E720 / 0x0821E724 (table words) | `0x0821E74D` / `0x0821E66D` → `0x082300D1` / `0x08230079` | cave | Two-entry function-pointer table: v1.5.0 hooked only entry 1; v1.7.0 hooks both. Entry 0's target (0x082300D0) is a table search by 6-byte address (memcmp of 6 B against entry+0xDA) — the link-key table lookup (§14.4) |
| 0x08219038 (in fn 0x08219020) | BL 0x08218F68 → BL 0x08230408 | wrapper → cave 0x08230360 | Stock record-read on the GAP link-key path (§14.4) |
| 0x08219246 (in fn 0x082191D8) | BL 0x082191A8 → BL 0x08230412 | wrapper → cave 0x082303B4 | Stock byte-getter on the same path (§14.4) |
| 0x08259C9E (in fn 0x08259C64) | BL 0x08259AE4 → BL 0x082302D4 | cave | AACP-area predicate: the replacement calls two function pointers and tests `(result & 0x1FF0) == 0x100`. The caller first consults the §3.1 gate getter and walks a GAP list — a feature/capability predicate by construction; which named feature is not proven from the binary |
| 0x0825CEF8 (in fn 0x0825CEEC) | BL 0x0825BF00 → BL 0x08230130 | cave | First callee of the settings/identity init function (the one that loads NVKEY 0xFE00 / 0xFB05 / 0xFB06 into the device object and calls the 0x0825E9EC… init battery). The replacement is a full module function with its own persistent state byte |
| 0x081E59B8 (in the 0x081E597C dispatcher loop) | BL 0x08231268 → BL 0x0823024C | cave stub `movs r0,#1; bx lr` | One dispatch case's call replaced by a constant-true stub. The stock callee (tail-region stock code) is an NVKEY-record processing routine (reads via the 0x081E6320 helper, builds a record, calls 0x0822B200 / the 0x081E77B8–0x081E79F0 NVKEY helpers); its return was discarded by the caller, so the stub removes the routine's side effects, not a checked result |

### 14.3 The three headline claims

**(a) Session exposure — the v1.6.0 rewrite is GONE; v1.7.0
keeps the v1.5.0 wire protocol.** Proven at byte level: the
cave span carrying the CID 0x0030 dispatcher
(`0x0822F300–0x0822F6D0`, which contains the dispatcher
Task AP localised at 0x0822F600) is byte-identical to
v1.5.0's. v1.6.0's dispatcher at the same address opens with
the version-gate load (`ldrb r2,[r3]; cmp r2,#1` — dispatch on
`payload[1]`); v1.7.0 has v1.5.0's bytes there, i.e. the
op-first dispatcher, the `{0xFF, 0x01, code}` status PDU and
the original status numbering. No compiled segment is shared
with v1.6.0 beyond the stock tail, so no other part of the
rewrite (Msg2/Msg3 construction, KDF3 inputs, `send_cid30`
headroom) can be present either. **Disposition:
guardrail-relevant — the standing guardrail (adopt no part of
the v1.6.0 session rewrite) needs no action; our module is
already on this framing, and v1.7.0 is upstream converging
back to it. Catalogued as the regression's closure.**

**(b) Mac-start pairing — claimed, mechanism not identifiable
from the binary; lead.** The release text claims "pairing
that can start on a Mac". v1.6.0's Mac-first mechanism was
provisioning accumulation inside the SendKeys handler
(§13.3(a)); that compiled code is **not** in v1.7.0 (no shared
segments), and the SendKeys/DeleteKeys handlers sit inside
v1.7.0's recompiled span `0x0822F7A4–0x08230418`, whose
function-level behaviour cannot be read off a binary diff
alone. None of the six new stock-side hooks is in the AACP
provisioning path; the identity-path hooks of §14.4 are
adjacent to the claim but are link-key machinery, not
provisioning. **Disposition: lead for the MagicPairing track
— our Mac-first locus A stays open on v1.5.0-lineage evidence;
the settling observation is the fork's Unicorn harness run
against v1.7.0's cave with the P1–P4 Mac-first provisioning
vectors (accKey-only / accHint-only / split-TLV cases), which
reads the behaviour directly instead of inferring it.**

**(c) Forget This Device — claimed ("a working Forget This
Device"), rotation not proven from the binary; lead.** Same
evidentiary position as (b): the DeleteKeys handler is in the
recompiled span. What the binary does prove is that v1.7.0's
identity path changed substantially (§14.4) — but a
counter/checksum on link-key records is not identity
rotation, and the two must not be conflated. Whether a full
DeleteKeys regenerates IRK + EncKey and rotates the RPA (the
F3 behaviour our module already implements) is decidable by
the same harness run as (b), observing FC20 writes and the
`ah()` call on a full-delete vector. **Disposition: lead for
the MagicPairing track; our F3 stands unchanged either way.**

### 14.4 The real identity-path change: link-key record counter + checksum

The tranche of new code the hooks of §14.2 serve is a
mechanism on the stock GAP link-key table (the same stock
helpers — 0x082186B0 / 0x082186B8 — that the module's own
link-key hook has always fronted):

- Records are located by their 6-byte address (entry+0xDA)
  via the hooked lookup (cave 0x082300D0, also the E720 table
  entry).
- Each record carries a **use counter at +0x136** and a
  **checksum byte at +0x137**: a rolling hash (seed 0x5A,
  `h = h*31 + byte`, low byte kept) over the 6 address bytes.
- The hooked record-read (cave 0x08230360, replacing stock
  0x08218F68) increments the counter and rewrites the
  checksum after a successful read.
- The hooked getter (cave 0x082303B4, replacing stock
  0x082191A8) recomputes the checksum and only returns the
  record's value when it matches; on mismatch it falls back
  to the caller's original value.

So v1.7.0 adds integrity + usage accounting over cached link
keys where v1.5.0 (and v1.6.0) had none. Which failure this
fixes is not stated in the release text; it sits on the path
of all three headline claims (iCloud-connected swipe fix,
Mac-start, Forget) without being identical to any of them.
**Disposition: lead for the MagicPairing/session track —
catalogued mechanism; adoption is a separate gated decision,
and our cache-first link-key hook (Task AP §4) is untouched
by it.**

### 14.5 Chimes — the ring-out change is ROFS data only

ROFS content-level compare (35 entries on every ULTRA image;
entry records/layout shift with contents, contents compared by
hash):

- **rev 4 → rev 5 (the shipped step): exactly three contents
  change** — `YFY_NT_Connect_or_InEar.mp3` (9,360 → 10,248 B),
  `YFY_NT_Disconnected.mp3` (9,120 → 9,912 B),
  `YFY_NT_Noise_Trans.mp3` (7,872 → 7,344 B) — the claimed
  natural-decay tails on Connect, Disconnect and Transparency.
  CM4, NVDM and DSP0 are byte-identical between rev 4 and
  rev 5, so **the ring-out change lives entirely in the ROFS
  samples; no playback code changed.**
- rev 1 → rev 4: only the four Slide contents change
  (`Slide_Up` / `Slide_Normal` / `Slide_Min` / `Slide_Max`,
  same sizes, new encodes) — the rev-4 swipe ticks.
- v1.5.0 → v1.7.0 (any revision): a **new encode set** — 23 of
  the 35 contents differ, including every `YFY_NT_*` prompt,
  the Doorbell/Failed/Pressed/Successed prompts, both gyro
  prompts, the game and incoming-call prompts and the three
  mic-test prompts, mostly at unchanged sizes (the "quieter
  chimes" of the release text). Identical to v1.5.0: `Double`,
  `Twc_Incoming_Call`, `Touch_Up`, `leakage-detection`,
  `ui.lz4`, `ui.nvr`, `vpConfig.bin`, and the two language
  files (those two are v1.5.0-era changes already).
  **Disposition: catalogued-only (assets are never a build
  input; our ROFS is generated from our own recipe).**

### 14.6 Case sounds — upstream's D3 surface is absent again

Both v1.6.0 D3 hook sites hold **stock bytes** in v1.7.0
(0x0825AA46 = `01f0e3fb`, the stock BL; 0x0825AB06 =
`31490097`, the stock displaced instructions). v1.7.0 places
neither the post-registration push nor the 0x0009 write hook,
matching its release text's stated limit ("no Case Sounds").
Our module keeps the D3 surface adopted in the v1.9.x union —
a deliberate divergence, unchanged by this catalogue.
**Disposition: catalogued-only.**

### 14.7 Dispositions

- Session (§14.3(a)): **guardrail-relevant, closed** — the
  v1.6.0 rewrite is absent from v1.7.0; nothing to adopt,
  nothing to defend against. No separate v170 analysis doc
  was needed: the question collapsed to byte identity.
- Mac-start (§14.3(b)) and Forget (§14.3(c)): **leads for the
  MagicPairing track**, one harness run settles both; locus A
  and F3 are otherwise unchanged.
- Link-key counter + checksum (§14.4): **lead for the
  MagicPairing/session track** — catalogued mechanism, no
  adoption without a gated decision.
- The AACP predicate hook and the settings-init hook
  (§14.2): **catalogued-only** — mechanisms described;
  attribution to the "unknown model" / swipe claims is
  plausible but unproven, and neither is on a path our
  module hooks.
- The stubbed NVKEY-record routine (§14.2): **catalogued-only**
  — a side-effect removal in a dispatcher loop; flagged here
  because stubbing stock routines is the class of change the
  safety review reads first. Its stock routine remains in
  the image (tail region), uncalled from that case.
- Chimes (§14.5): **catalogued-only.**
- `models.ts` `sha256` for the v1.7.0 entry is again the
  package **header SHA field** (`9b81948c…`), not the
  whole-file SHA-256 (`a8507484…`) — the v1.8.0 quirk
  persists upstream, and the catalog block carries the file
  hash separately (`S865_ULTRA_V170_BUILD`), as with v1.6.0.
- CUSTOM builds are unaffected: they build from stock + our
  source only; v1.7.0 is a behavioural reference, never a
  build input.

### 14.8 Per-delta recommendations (standing adoption rule, 2026-12-15)

Per the maintainer's rule — implement new ULTRA changes in our
code by default, unless they would remove our changes we know
work — each v1.7.0 delta carries one disposition. The
implementation task is scoped from this table.

| Delta (§) | Recommendation | Reason |
|---|---|---|
| Session layer = v1.5.0 framing; v1.6.0 rewrite absent (§14.3(a)) | **KEEP-OURS** | No delta to port: upstream converged back to the framing our module already runs (v1.5.0 lineage + P1–P6, harness-proven). The v1.6.0 rewrite stays out, per the standing guardrail |
| Link-key record counter + checksum (§14.4) | **PORT** | Genuinely new behaviour, absent from our module, displaces nothing of ours: implement in our source on the link-key cache path (our cache-first hook stays as-is), gated by the Unicorn harness |
| Mac-start pairing (§14.3(b)) | **PORT — identify first** | Mechanism not identifiable from the binary. Run the harness identification (§14.3(b)); port whatever exceeds our behaviour. If it proves to be the accumulation design of §13.3(a), this collapses to KEEP-OURS (our P1–P6 is the superset) |
| Forget This Device (§14.3(c)) | **KEEP-OURS** | Our F3 already implements full-delete identity rotation (IRK + EncKey regeneration, RPA rotation) and is proven; upstream's claim is unverified from the binary and would at best duplicate it |
| Case sounds: upstream D3 surface absent (§14.6) | **KEEP-OURS** | v1.7.0 removes a surface our module carries and we know works (D3 as adopted in the v1.9.x union). The canonical exception: their removal does not displace ours |
| Chime encode set, "quieter chimes" (§14.5) | **CATALOGUE-ONLY** | Binary assets are never a build input (independence rule); our ROFS is generated from our own recipe |
| Rev-4 Slide swipe ticks (§14.5) | **CATALOGUE-ONLY** | Same as above — sample data, not code |
| Rev-5 natural-decay tails (§14.5) | **CATALOGUE-ONLY** | Sample data. (The *idea* — decay tails instead of cut-off — is noted for our own chime recipe; that is a recipe change of ours, not a port of their assets) |
| AACP-area predicate hook (§14.2, 0x08259C9E) | **CATALOGUE-ONLY** | Attribution unproven (feature/capability predicate by construction, named feature unknown); not on a path our module hooks. Revisit if a harness or hardware observation identifies it |
| Settings/identity-init hook (§14.2, 0x0825CEF8) | **CATALOGUE-ONLY** | A full replacement function whose semantics are not identifiable from the diff; cannot port unknown semantics. Lead only |
| NVKEY-record routine stubbed (§14.2, 0x081E59B8) | **CATALOGUE-ONLY** | A side-effect removal against a stock routine we have not characterised; porting a blind stub is exactly what the safety review exists to stop. Revisit only with a characterised mechanism |
| NVDM FC06 version digit (§14.1) | **CATALOGUE-ONLY** | Their build's version tag; our builds carry their own tags. No behavioural content |
| §3/§4 patch sites (gate, popup, swipe, name) | — | No delta: byte-identical to v1.5.0. Nothing to port, nothing displaced |

## 15. Addendum (2026-12-16): ULTRA v1.7.0 for S705 — Studio v1.11.1

Upstream Studio v1.11.1 ships ULTRA **v1.7.0** for S705
(Pro 2 V5.3 TB); the S865 analysis is §14, this section is the
same catalogue step for the second model. The shipped package
(whole-file SHA-256
`24dcbdd8f5d242f9708578276eb83927bc08bdd95dac3a97c091a7431d4b79c7`,
1,593,600 B; corpus copy `V310.1.705.59_ultra_v1.7.0_fota.bin`)
decrypts with the repo unpacker; header SHA-256
(`b2d50976374b9a7a2c861a5e8c33248d39b90361c1720d16d9031869be91d6d3`)
and every per-segment SHA-256 verified after decryption (all
valid). Identity is from the package itself: header TLV 0x0013
reads `V310.1.705.59.ULTRA.v1.7.0`, target chip
`AB1571AM_Earbuds` — S705 / AB1571AM. No v1.6.0 package for
S705 exists in the corpus (upstream's v1.6.0 was an S865
episode; §13), so the comparisons are v1.5.0 and stock.
Upstream now ships the v1.7.0 MagicPairing **source** in its
repo (merged with v1.11.1); where the source states a mechanism
and the binary can be checked, this section says which agrees.

### 15.1 Segment delta (S705)

| Segment | vs v1.5.0 | vs stock |
|---|---|---|
| DSP0 (688,128 B) | **byte-identical** | **byte-identical** (`086610e8…`) |
| CM4 (1,658,880 B, `1790124e…`) | 109 ranges, 3,126 B | 145 ranges, 8,044 B |
| NVDM (131,072 B) | 2 B (FC06 digit + checksum) | exactly the v1.5.0 delta — the v1.7.0-vs-stock and v1.5.0-vs-stock range lists are **identical** (114 ranges, 1,316 B) |
| ROFS (204,800 B) | new encode set | differs — and the segment is **byte-identical to S865 v1.7.0's ROFS** (`b35fefee…`) |

The CM4 counts are the S865 step's counts to within 2 bytes
(§14.1: 110 ranges / 3,128 B vs v1.5.0; 145 / 8,044 vs stock):
this is the same patch set compiled for the second model, not
a second design. NVDM: **no default changed in v1.7.0**, and
no S705-specific data delta exists outside ROFS (DSP0 is
untouched; NVDM is v1.5.0's delta verbatim).

### 15.2 CM4 delta vs v1.5.0 — same cave, same shape

The module cave is `0x822F2E0–0x823125F`. Against v1.5.0:

- `0x822F2E0–0x822F6AF` and `0x822F6B6–0x822F783` are
  **byte-identical** (one 6-byte site at 0x822F6B0 aside) —
  the head span carries the CID 0x0030 session dispatcher
  (§15.3(a)).
- `0x822F784–0x82303F7` is recompiled (a 3,188-byte span;
  the whole v1.5.0 → v1.7.0 CM4 diff is 3,126 B) — the
  SendKeys/DeleteKeys handlers plus the v1.7.0 additions,
  whose shims sit at the very end of the span (the source's
  `.mp_tail` placement: the last cave bytes before the
  0xFF padding at 0x82303F8).
- The tail `0x82303F8–0x823125F` is shared stock code, as on
  S865.

Outside the cave, the sites **new in v1.7.0** (stock bytes in
v1.5.0 at every one) mirror §14.2 one-for-one:

| Site | Stock → v1.7.0 | What it is |
|---|---|---|
| 0x0821E700 / 0x0821E704 (table words) | `0x0821E72D` / `0x0821E64D` → `0x082300B1` / `0x08230059` | The get-link-key function-pointer pair: v1.5.0 hooked entry 1 only; v1.7.0 hooks both, as on S865 |
| 0x08219018 (in the level-store fn 0x08219000) | BL 0x08218F48 → BL 0x082303E8 | The (S) record-read hook (§15.4) |
| 0x08219226 (in the level-read fn) | BL 0x08219188 → BL 0x082303F2 | The (S) default-level hook (§15.4) |
| 0x082567B2 (in fn 0x08256778) | BL 0x082565F8 → BL 0x082302B4 | The (V) hook: replaces the stock "is Mac" test call inside the volume-pin predicate (§15.4) |
| 0x081E59B0 (dispatcher loop) | B.W 0x08230A48 → B.W 0x0823022C | Cave stub `movs r0,#1; bx lr` (`01207047` verified at target) — the const-true stub of §14.2, same class |

The remaining outside-cave ranges are the v1.5.0 hook set
with encodings retargeted to the new cave layout, as on S865.

### 15.3 Session, Mac-start, Forget — the S865 findings hold

**(a) Session — v1.5.0 framing.** The cave span carrying the
CID 0x0030 dispatcher is byte-identical to v1.5.0's (§15.2),
and the shipped source's session code is the v1.5.0 lineage
(the v1.7.0 changes in it are the lettered additions C1/C2/C3,
S and V, all outside the session path). There is no S705
v1.6.0 to converge back from. **Disposition: KEEP-OURS, as
§14.8.**

**(b) Mac-start — the accumulation design, now source-proven.**
What §14.3(b) could not identify from the S865 binary, and
the harness later settled there as the §13.3(a) accumulation
design, upstream's own v1.7.0 source states outright (its C3
block): a SendKeys handler that completes provisioning once a
key and a hint are **held**, even when they arrived in
separate packets ("Mac first"), where v1.5.0 stayed at
KEY_NOT_FOUND. The source is one shared source for both
models and the 705 cave's provisioning handlers sit in the
recompiled span, consistent with it; source and binary agree
where both can be checked (§15.4). **Disposition: KEEP-OURS —
our P1–P6 is the superset; the lead is closed on source
evidence, no harness run needed for 705.**

**(c) Forget This Device — rotation, materially our F3.**
The source's C2 block: a type-less DeleteKeys (6-byte packet,
or 7 bytes with a zero count) additionally zeroes the FC
cloud IRK + master address and **regenerates IRK + EncKey**;
longer packets keep v1.5.0 behaviour. That is the F3
behaviour our module already implements and the S865 harness
run already measured (theirs rotates; its scoped delete is
the sloppier one). Shared source, same verdict for 705.
**Disposition: KEEP-OURS.**

Case sounds (the source's C1 block): the source carries the
D3 surface behind a compile switch; §14.6 showed S865's
shipped binary compiled it out. The 705 hook sites were not
separately site-checked in this catalogue — the disposition
does not depend on it: our D3 surface stays either way
(KEEP-OURS, §14.8).

### 15.4 The §14.4 mechanism on S705 — present, byte-verified, and correctly identified

The hooked read/getter pair exists on S705 at the analogous
sites (§15.2) and disassembly of the cave targets verifies
the mechanism instruction-for-instruction:

- Read hook (cave 0x82303E8 shim → 0x8230340): the stock
  record read runs first; the state update fires only when
  it **returns 0**, the selector argument (`which`) is 0,
  and the level byte is ≤ the stock maximum — the exact
  condition DU's correction established from the S865 bytes.
  The host gate follows (no stock link key for the address;
  DID VendorID 0x004C; the volume-pin predicate holds).
- On a qualifying read it stores level+1 at **state +310
  (0x136)** and the address hash at **state +311 (0x137)**:
  seed 0x5A, `h = h*31 + byte` over the 6 address bytes
  (the disassembly's `rsb r3, r3, r3, lsl #5` loop, six
  iterations) — identical layout, identical hash.
- Getter hook (cave 0x82303F2 shim → 0x8230394): the stock
  default is computed first; the remembered level is
  returned only when the stored byte is non-zero and the
  recomputed hash matches the stored one, bounded by the
  stock maximum; otherwise the stock default stands.

**Identification correction (applies to §14.4 as well):**
upstream's in-repo source names this mechanism — it is
**(S), stem-swipe volume memory for hosts that reach the buds
only through the MagicPairing (iCloud) key**: the hooked
stock functions are the per-host **volume-level** record read
(705: 0x08218F48) and the level-default getter (705:
0x08219188), and the two state bytes are a remembered swipe
level (`s_level1`) and its host tag (`s_tag`) in the module's
own state — not a use counter and integrity checksum on GAP
link-key records, which is how §14.4 read the same code from
the S865 binary alone. The (V) hook of §15.2 is the
companion piece: it widens the "is Mac" test inside the
volume-pin predicate by Class of Device, which is what
§14.2's unidentified "AACP-area predicate" was. §14.4's
byte-level facts (offsets, hash, update condition, getter
fallback) all stand; its semantic label does not, and this
section supersedes the label.

**Adoption state:** our S705 .CUSTOM.v3 build already
carries DU's port of this mechanism, wired at the 705 stock
sites (record read 0x08218F48, getter 0x08219188, per
`airoha_targets.h` TARGET_705) with the gates DU verified per
model; its behaviour is the mechanism's behaviour, harness-
pinned at exactly the conditions above. What the port does
not carry is the name — its state fields are labelled as a
link-key counter/checksum after §14.4. Renaming them to the
(S) semantics is a cleanup-pass item, not an adoption gap.

### 15.5 Chimes and data

The ROFS segment is byte-identical to S865 v1.7.0's
(`b35fefee…`, §15.1): the v1.7.0 chime encode set is one set
for both models. DU's adoption took the contents from the
S865 package into our generated ROFS with provenance; since
the 705 package carries the identical segment, **the adopted
set already covers S705 — no new data to adopt, no second
provenance record needed.** NVDM carries nothing beyond
§15.1. **Disposition: ALREADY-ADOPTED.**

### 15.6 Per-delta recommendations (standing adoption rule, 2026-12-15)

| Delta (§) | Recommendation | Reason |
|---|---|---|
| Session layer = v1.5.0 framing (§15.3(a)) | **KEEP-OURS** | No delta to port: the dispatcher span is byte-identical to v1.5.0 and our module already runs this framing (v1.5.0 lineage + P1–P6) |
| (S) swipe-level memory — the §14.4 mechanism (§15.4) | **ALREADY-ADOPTED** | Present in the 705 binary with semantics identical to S865's (byte-verified: state +310/+311, seed 0x5A ×31 hash, return-0/selector-0/level-bound update condition, tag-verified getter fallback); our .CUSTOM.v3 S705 build already carries DU's port at the 705 sites. Only the port's field labels still say "link-key counter/checksum" — a cleanup rename, not a port |
| (V) volume-pin "is Mac" widening (§15.2, §15.4) | **CATALOGUE-ONLY** | Identified (CoD-based Mac acceptance inside the gain-pin predicate) but it changes stock volume behaviour for a host class our module does not hook, and upstream's own source keeps its aggressive half (the 0x0001 ProductID rule) off pending a capture. Revisit with the audio/volume track, not the pairing track |
| Mac-start pairing = accumulation design (§15.3(b)) | **KEEP-OURS** | Source-proven to be the §13.3(a) design our P1–P6 supersedes; the canonical exception — porting it would remove behaviour we know works |
| Forget This Device rotation (§15.3(c)) | **KEEP-OURS** | Materially our F3, already implemented and proven; theirs adds nothing and its scoped delete is worse (S865 harness evidence) |
| Case sounds: source carries C1 (§15.3) | **KEEP-OURS** | Our D3 surface stays regardless of whether the 705 build compiled theirs in (not site-checked; S865's did not) |
| Chime encode set (§15.5) | **ALREADY-ADOPTED** | The ROFS segment is byte-identical to S865 v1.7.0's; DU's adopted contents + provenance already cover S705 |
| Dispatcher-loop const-true stub (§15.2, 0x081E59B0) | **CATALOGUE-ONLY** | Same class as §14.8: a side-effect removal against an uncharacterised stock routine; no blind stubs |
| NVDM FC06 version digit (§15.1) | **CATALOGUE-ONLY** | Their build's version tag; ours carry their own |
| §3/§4 patch sites as compiled for 705 | — | No new delta: the v1.5.0 patch set at 705 addresses. Nothing to port, nothing displaced |

**Follow-on: none.** Every S705 v1.7.0 delta is already
adopted, deliberately kept-ours, or catalogued with a named
revisit condition. The only residue is cosmetic — the (S)
field labels in our module — which belongs to the cleanup
pass, not to an implementation task.

## 16. Addendum (2026-12-24): ULTRA v1.8.0 Test 1 — Studio v1.17.1

Upstream Studio v1.17.1 (fork merge `9fd89f36`) adds ULTRA
**v1.8.0 Test 1** for S865 only, as a tester package
("testers wanted"; the catalog entry records it had never
run on real earbuds when added). Measured with the repo
unpacker; the package (whole-file SHA-256
`0f8a1a067f21837c1894e274e8042b2ee6ea7ee741f62a8161452a7cacbdab1e`,
1,616,128 B; in-tree copy
`public/firmware/V310.1.865.10_ultra_v1.8.0_TEST1_fota.bin`)
decrypts and verifies end to end: header SHA-256
(`788f82d29a00b65fb585c2f7f0fade5b8bc1e2a96d990b59c88fbc7d5173b926`)
and every per-segment SHA-256 valid after decryption.
Identity is from the package itself, not the catalog text:
header TLV 0x0013 reads `V310.1.865.10.ULTRA.v1.8T1` and the
target-chip TLV reads `AB1571AM_Earbuds` — S865 /
AB1571AM. The mover table is identical to v1.7.0's. The
catalog block (`S865_ULTRA_V180_TEST1_BUILD`) carries the
file, header and CM4 hashes separately, as with v1.6.0 and
v1.7.0 (§14.7); all three match the measured values, and
its ROFS field references the v1.7.0 block — which the
segment comparison below confirms is exact.

### 16.1 Segment delta (S865)

| Segment | vs v1.7.0 | vs stock |
|---|---|---|
| DSP0 (688,128 B) | **byte-identical** | **byte-identical** (`3fcca1fd…`) |
| CM4 (1,691,648 B, `4b7435ad…`) | 104 ranges, 2,951 B | 143 ranges, 8,048 B |
| NVDM (131,072 B, `da203c3e…`) | 5 B, one range (FC06, §16.4) | the §5 four-record delta with the FC06 string updated |
| ROFS (204,800 B) | **byte-identical** (`b35fefee…`) | the §6 set as re-encoded in §14.5 |

The catalog claim — "made from v1.7.0: same sounds and
DSP, only the CM4 code and the version text differ" — is
**verified**, with one refinement: the version text lives
in two places, the header TLV and the NVDM FC06 record
(§16.4), and the CM4 delta is a cave recompile plus exactly
one new hook (§16.2). A set comparison of the
outside-cave diff ranges against stock proves the "made
from v1.7.0" direction mechanically: every v1.7.0 patch
site is present in v1.8.0, **none was dropped**, and
exactly one outside-cave range is new.

### 16.2 CM4 delta vs v1.7.0 — the cave recompiled again, one new hook

The shape is §14.2's step repeated. Of the 2,951 diff
bytes, all but a handful of retargeted hook encodings are
inside the module cave:

- The session span `0x0822F300–0x0822F6CF` is
  **byte-identical to v1.7.0** — the CID 0x0030 dispatcher
  (Task AP's site, 0x0822F600) included. The two words at
  0x0822F6D0 / 0x0822F6D4 are cave-internal pointers,
  retargeted +0x8C with the layout. The v1.6.0 session
  rewrite remains absent; §14.3(a)'s closure stands.
- The span `0x0822F9FE–0x08230647` is recompiled (the
  v1.7.0 compile spanned `0x0822F7A4–0x08230418`; the
  cave tail `0x08230648–0x08231280` is byte-identical to
  v1.7.0). Every §14.2 hooked function is present at a
  shifted address with an instruction stream identical
  modulo branch and literal-pool targets:

  | Function (§14.2) | v1.7.0 | v1.8.0 |
  |---|---|---|
  | (S) link-key-table lookup (E720 entry 0) | 0x082300D0 | 0x08230154 |
  | (S) second table function (E720 entry 1) | 0x08230078 | 0x082300FC |
  | Settings/identity-init replacement | 0x08230130 | 0x082301B4 |
  | Dispatcher-loop const-true stub | 0x0823024C | 0x082302D8 |
  | AACP send-0031 hook | 0x08230250 | 0x082302DC |
  | (V) volume-pin predicate hook | 0x082302D4 | 0x08230504 |
  | (S) record-read | 0x08230360 | 0x08230590 |
  | (S) level-default getter | 0x082303B4 | 0x082305E4 |

  The §14.4 / §15.4 (S) mechanism is verified unchanged
  in the new compile, constants and all: remembered
  level at state +0x136, host tag at +0x137, seed 0x5A,
  `h = h*31 + byte` over the 6 address bytes (the
  `rsb r3, r3, r3, lsl #5` loop), the same update
  condition in the read and the same tag-verified
  fallback in the getter. The settings/identity-init
  replacement keeps its gate (body runs iff its state
  byte at +0x9C is 0; it reads NVKEY 0xFB00 / 0xFB01 /
  0xFB02 and loops 7 entries) — the new compile reaches
  its exit through a shared tail trampoline at
  0x082303A8 where v1.7.0 returned inline; the
  instruction stream is otherwise identical. The stub
  at 0x082302D8 is still `movs r0,#1; bx lr`
  (`01207047` verified at target). All outside-cave
  §14.2 hook encodings are retargeted to the new layout
  (+0x84 early cave, +0x8C the stub, +0x230 the late
  cave functions).
- The cave function at v1.7.0 0x082301DC →
  v1.8.0 0x08230268 — no stock-side hook in either
  generation — is likewise instruction-identical: it
  builds a 16-byte buffer on the stack from a global
  struct (byte at +0x93, halfword at +0x94), calls
  session-span helpers, tests a byte at object +0xD8,
  and on that path increments a counter at object
  +0xD4, capped at 0xFF. It matters here only because
  of §16.3. [Correction (2026-12-27, §16.7.2): the
  "no stock-side hook" aside is wrong — the function
  is the §4 B.W whole-function replacement at
  0x0825F67C, hooked since v1.5.0; and the counter
  is the RPA rotation tick count, §16.7.2.]

As in §14, the unhooked handlers inside the recompiled
span (SendKeys / DeleteKeys) cannot be read off a binary
diff; nothing in this section claims their behaviour
changed or did not. The session layer — the
guardrail-relevant part — is byte-identical, not merely
instruction-identical.

### 16.3 The one new delta: a stock call wired into the cave counter block

The BL at **0x08261C8A**, inside stock function
**0x08261B58** (494 B; it builds a stack table of
6-byte-address entries and iterates it), calls stock
**0x08262624** in stock, v1.5.0, v1.6.0 and v1.7.0
alike. In v1.8.0 it calls **0x082302BC**. Both callees,
as measured:

- Stock 0x08262624: an NVKEY reader — `movw r0,#0xF082`,
  reads via the 0x081E63E0 / 0x081E649C helpers, then
  tests a returned byte against 0x55.
- Cave 0x082302BC: not a function entry — it is the
  counter-increment block of the §16.2 cave function
  (entry skips the `ldr.w r3,[r0,#212]` at 0x082302B8):
  `adds r3,#1; cmp r3,#255; str.w r3,[r0,#212]`, then
  control continues into that function's shared tail
  (0x08230296 / 0x0823029C). The hook therefore routes
  this stock call site into the middle of the
  pre-existing cave function, at its +0xD4 counter.

What the +0xD4 counter governs, what object the caller
is expected to present in r0, and whether the mid-body
entry is a deliberate second entry point are **not
identifiable from the binary** — the same evidentiary
position as §14.3(b)/(c). The byte-level facts above
are the whole of what this catalogue claims.
**Disposition: CATALOGUE-ONLY, and a lead for the
MagicPairing/session track** — a harness run against
the v1.8.0 cave (or the upstream source, if a v1.8.0
source drop follows the v1.7.0 one) is the settling
observation. Porting an uncharacterised mid-body entry
is the class of change the safety review exists to
stop (cf. §14.8 on the stubbed NVKEY routine).

**Correction (2026-12-27, §16.7): the BL target above
is misdecoded.** Hand-decoding the BL at 0x08261C8A
(`f7ce fc17`) and re-reading the image give the target
as **0x082304BC**, not 0x082302BC — a transposed digit.
0x082302BC is indeed the counter block's second
instruction, as described above, but no branch reaches
it; the actual target is a proper function entry, a
pre-hook wrapper (§16.7.1). The §16.3 lead is closed
by §16.7, which also identifies the counter.

### 16.4 NVDM — the FC06 version string only

Against v1.7.0 the NVDM delta is exactly 5 bytes in one
range, all inside the FC06 record: the version string
`V310.1.865.10.ULTRA.v1.7.0` → `V310.1.865.10.ULTRA.v1.8T1`
(3 characters) plus the record's 2 checksum bytes.
**No NVDM default changed in v1.8.0.** Against stock,
the delta remains the §5 four-record set (3901 / F202 /
F203 name records + FC06) with the FC06 string updated.

### 16.5 The Apple-mode gate at 0x08263B0C — three states, follow-up closed

The v1.15.0 sync flagged an upstream-documented ULTRA
delta this catalogue had not recorded at the site
itself. All three states, measured at the function
entry (§3.1):

| State | Bytes at 0x08263B0C |
|---|---|
| Stock | `73 b5 11 4c 23 78 ff 2b 04 d0 00 23` — the real gate getter (push {r0,r1,r4,r5,r6,lr}; ldr r4,[pc,#0x44]; ldrb r3,[r4] — the RAM cache byte; …) |
| ULTRA v1.7.0 | `01 20 70 47` (`movs r0,#1; bx lr`), stock body intact from +4, unreachable |
| ULTRA v1.8.0 Test 1 | **byte-identical to v1.7.0** |

So the gate getter is replaced by the constant-true
stub in both ULTRA generations measured here: on ULTRA
builds the function at 0x08263B0C returns 1
unconditionally, which is what lets NVKEY 0xFB00 = 0x01
activate the AACP 0x1D path cleanly; stock runs the
real FC04 check (§3.1). v1.8.0 changes nothing at this
site. The follow-up is closed.

### 16.6 Per-delta recommendations (standing adoption rule, 2026-12-15)

| Delta (§) | Recommendation | Reason |
|---|---|---|
| Cave recompile; every hooked function instruction-identical (§16.2) | **KEEP-OURS** | No behavioural delta to port: the recompile moves code without changing any measured mechanism. Our source already implements the (S) mechanism (§14.8 PORT, §15.4) and the session framing |
| Session layer = v1.5.0 framing, dispatcher span byte-identical (§16.2) | **KEEP-OURS** | The v1.6.0 rewrite stays absent and stays out, per the standing guardrail; nothing to adopt, nothing displaced |
| (S) stem-swipe volume memory (§16.2) | **ALREADY-ADOPTED** | Mechanism verified unchanged in the new compile (state +0x136/+0x137, seed 0x5A ×31 hash, same conditions); DU's port already carries it |
| New hook at 0x08261C8A (§16.3, corrected §16.7.1) | **CATALOGUE-ONLY** | Characterised in §16.7: a pre-hook wrapper that deletes NVKEY FC20 when the stock provisioning marker F082 reads exactly {0x55}, then runs the stock callee in full. An identity-reset trigger on a provisioning path; our MagicPairing already regenerates identity under our own Forget semantics, and what sets F082 in the field is outside the binary. The §16.3 counter is a separate, older mechanism — the RPA rotation tick count, **ALREADY-ADOPTED** as part of the §4/§14 port (§16.7.2) |
| Apple-mode gate stub (§16.5) | — | No delta: byte-identical to v1.7.0. The three-state record closes the v1.15.0 follow-up |
| Chimes / ROFS (§16.1) | **ALREADY-ADOPTED** | Segment byte-identical to v1.7.0's; the adopted set in `decomp/src/data/rofs/` (provenance `adopted-ultra-v170.json`, segment `b35fefee…`) remains byte-current — nothing to re-adopt |
| NVDM FC06 version string (§16.4) | **CATALOGUE-ONLY** | Their build's version tag (`v1.8T1`); our builds carry their own tags. No behavioural content, and no other NVDM byte moved |
| DSP0 (§16.1) | — | No delta in any generation: byte-identical to stock |

**Package consequence: none.** No delta carries a PORT
recommendation, so the S865 custom package stays at
**.CUSTOM v3** (`032b10df…`) — no rebuild, no manifest
change, no new audit. The one open item the release
leaves is the §16.3 lead, which is a characterisation
task, not an adoption gap.

**Follow-on: one lead** — the §16.3 hook, queued for the
MagicPairing/session track's harness work. Everything
else in v1.8.0 Test 1 is already adopted, deliberately
kept-ours, or catalogued with its revisit condition
named.

### 16.7 The §16.3 lead, closed (2026-12-27): an identity-reset hook, and the counter is the RPA tick count

Measured by full disassembly of the S865 stock, v1.7.0
and v1.8.0 Test 1 CM4 images (packages decrypted and
SHA-verified as in §16.1), literal pools decoded, and
image-wide xref scans — the §17.5 method. The lead
splits in two, because §16.3 joined two things that
are not joined in the binary: the new hook at
0x08261C8A, and the +0xD4 counter in the §16.2 cave
function. Each is characterised below; the headline
is that the hook does not touch the counter, and the
counter was never a v1.8.0 delta.

#### 16.7.1 The hook at 0x08261C8A — a pre-hook that deletes FC20 on the provisioning marker

The BL's real target is **0x082304BC** (§16.3
correction, above): a proper function entry
(`push {r0, r1, r2, lr}` — it preserves the argument
registers across its own work), not a mid-body entry.
Its whole body, measured:

1. Read NVKEY **0xF082**, exactly 1 byte, via the
   stock read wrapper 0x081E63E0 (out byte and a
   length word preset to 1 on its stack frame).
2. Iff the read succeeds, the length reads back 1,
   and the byte is **0x55**: call **0x081E649C**
   with r0 = **0xFC20**.
3. Unconditionally, call the stock callee
   **0x08262624** (the literal at 0x08230500 is
   0x08262625) and return its result.

So the original callee still runs, in full, after the
wrapper; nothing is skipped, reordered or given
different arguments. The delta is purely additive:
one conditional call ahead of the stock processing.

0x081E649C is the NVKEY family's per-key **delete**
operation. The wrapper row at 0x081E63E0–0x081E649C
is read (63E0), write (640C), a fourth op (643C),
length (6474 — `ADDR_NVKEY_LEN` in our own
`airoha_targets.h`), and 649C, whose inner function
(0x81E7538) rewrites the key's NVDM item headers via
0x81E685C and returns a zero/nonzero status. Every
stock call site treats it as record removal: stock
0x08262624 itself reads F082 and then applies it to
F082 (read-and-clear, proceeding only when it
returns 0); a state machine at 0x8254DA8 applies it
to 0xF304 on a transition, result discarded; a caller
at 0x82FF66C applies it to 0xE1E5, result discarded.
Residual: the v1.5.0 source drop never names it (the
module does not use it), so the identification rests
on the binary and the call sites, not on a source
symbol.

The trigger is a stock provisioning marker. Stock
**0x0824B828** writes exactly the record the hook
tests for — one byte, 0x55, to F082, via the write
wrapper 0x081E640C — and stock 0x08262624 is the
provisioning-path processor of that record: it reads
the byte and branches on it (0x55 into one processing
flow, 0x56 into a second that applies 0x081E649C to
0x1818 / 0x1836). The function the hook wraps,
0x08261B58, is an initialisation routine (called from
0x08261ABE) whose F082 call is one step in a long
init sequence.

**What the hook therefore does:** when the
provisioning marker F082 = {0x55} is present, the
bud's MagicPairing identity record **FC20 — the
per-unit IRK + EncKey of §14 — is deleted** before
the stock provisioning processing runs. On the next
state construction the record is regenerated fresh:
the constructor (§16.7.2) takes its invalid-record
path, generates new key material and saves a new AMP1
record. It is an identity-reset trigger wired into
the provisioning path — the same theme as ULTRA's
Forget work (§14/§15: type-less DeleteKeys also
regenerates IRK + EncKey), driven by a stock marker
record instead of an AACP command. What sets F082 in
the field (which host tool, under what policy) is
outside the binary and is not claimed here.

#### 16.7.2 The +0xD4 counter — BLE RPA rotation, counted in ADV-encrypt invocations

The §16.2 cave function (v1.8.0 0x08230268) is
`mp_ble_adv_encrypt`, the module's whole-function
replacement of stock **0x0825F67C** — the §4 B.W hook,
present since v1.5.0 (target 0x08230004; v1.6.0
0x0822FF88; v1.7.0 0x082301DC; v1.8.0 0x08230268),
which `docs/icloud-connect-analysis.md` §4.2 already
records as the BLE adv-encryption replacement. Our
reconstructed module source
(`scripts/magicpairing/magicpairing.c`, from the
v1.5.0 source drop) names every piece, and the T1
binary matches it in each relevant path:

- **Object.** `mp_state_t`, the type-0x30 singleton
  tagged "AMP1": the getter 0x822F774 walks the L2CAP
  fixed-channel list for a node whose halfword at +4
  is 0x30 and whose word at +0x0C is the AMP1 magic.
  The constructor (0x8230018; allocates 412 B in the
  T1 build) loads the FC20 record image at +0x10 and
  generates + saves a fresh record when the stored
  one is absent or fails its checks. T1 field map:
  +0x10 the 100-byte FC20 record (`acc_irk` at
  +0x1C = record +0x0C, `acc_enc_key` at +0x2C =
  record +0x1C); **+0xD4 = `adv_ticks` (u32);
  +0xD8 = `rpa_initialized` (u8)** — the same pair,
  in the same order, as the source struct's tail.
- **The function.** It builds the 16-byte ADV
  plaintext {0, adv[0x10..0x12]} from the BLE ADV
  payload buffer (0x14208183 in T1 — the cave reads
  the three bytes at 0x14208193–95 and writes the
  ciphertext at adv +0x0F = 0x14208192, the same
  buffer and offsets the replaced stock function
  used), encrypts under `acc_enc_key` through the
  session transform 0x822F39C (AES-128; with no state
  object, the key input falls back to the stock
  flash table at 0x08317FCA — the cave's null-object
  path), and stores the 16-byte result. The replaced
  stock function is the stock adv-payload encryptor:
  same three input bytes, same transform primitive
  (0x081FC5BC), same output slot. ULTRA's replacement
  keys the encryption on the pairing record and adds
  the rotation below; it is called from the stock
  function's two call sites (0x825F7E0, 0x825F8C8,
  inside the stock function at 0x825F750).
- **The counter's exact role.** Before encrypting:
  `if (!rpa_initialized || ++adv_ticks >= 256)
  mp_rotate_ble_rpa(st)` — the source line, with
  `MP_RPA_ROTATE_TICKS` = 256. The binary is exact:
  +0xD8 == 0 → call the rotate function (0x822F900);
  +0xD8 != 0 → pre-increment +0xD4, store, and call
  rotate iff the new value exceeds 0xFF (the
  `cmp #255; bhi` at 0x082302BE/C4 — the "cap" §16.2
  reported is the rotation threshold, not a clamp;
  the store is unconditional). `mp_rotate_ble_rpa`
  (0x822F900): returns at once if `acc_irk` is all
  zero; otherwise draws 4 bytes from the crypto
  block's generator (0x081FC4FC, `ADDR_GEN_RANDOM`),
  derives the 6-byte RPA as ah(acc_irk, prand)
  (0x822F70E: prand's first byte shaped 01xxxxxx,
  hash = the transform's last 3 output bytes, RPA =
  hash ‖ prand — §14's construction), hands it to
  the stock set-random-address routine (0x08273CDC,
  `ADDR_BLE_SET_RAND_ADDR`), then writes
  `rpa_initialized` := 1 and `adv_ticks` := 0 (the
  two writes at 0x822F92E/932).

**Verdict: the +0xD4 counter governs BLE
resolvable-private-address rotation.** It counts
`mp_ble_adv_encrypt` invocations since the last
rotation; on the 256th, a fresh RPA is derived from
a fresh prand and the count restarts at 0. It gates
nothing else — the ADV encryption runs on every
invocation regardless — and nothing else reads it:
an image-wide scan for +0xD4/+0xD8 accesses on this
object finds only the constructor's memset,
0x822F900's two writes, and this function's
read/increment pair (the many other +212/+216
accesses in the image are other structs' fields; in
stock the object does not exist). One bound: the
counter's unit is invocations, not time — what
drives the caller at 0x825F750, and so the wall-clock
rotation period, was not characterised; a harness
counting adv-encrypt entries per advertising
interval is the deciding observation.

#### 16.7.3 Cross-build verdict

| Mechanism | S865 | S705 |
|---|---|---|
| Counter / RPA rotation (this section) | Every generation measured: v1.5.0, v1.6.0, v1.7.0, v1.8.0 T1–T7 (identical hook encodings at both sites in T1/T2/T3/T5/T6/T7) | Present in v1.8T1: cave function at 0x8230248, entry hook at stock 0x825BD64, same code shape (ADV buffer offsets +0x23/+0x24 vs S865's +0x93/+0x94 — a different buffer placement, not a different mechanism) |
| F082 → FC20 hook (§16.7.1) | **v1.8.0 test line only**: T1, T2, T3, T5, T6, T7 all carry the identical BL encoding (target 0x082304BC in every build — the cave did not move across the line). Absent in v1.5.0 / v1.6.0 / v1.7.0 (the BL calls stock) | **Absent** in v1.8T1 and v1.8T2: the reader's only call site (0x825DF02) calls the stock reader 0x825E89C directly, and no F082/FC20 wrapper exists in the S705 cave |

So §17's S705 test packages do not carry the
identity-reset hook; whether a later S705 build adds
it is open. The counter question §16.3 posed is
closed on both models: it was never part of this
delta.

#### 16.7.4 Disposition and harness lead

**The F082 hook stays CATALOGUE-ONLY** (§16.6 line
updated) — now on characterised grounds, not
unidentifiability: it is a pairing-identity deletion
trigger on a provisioning path. Our MagicPairing
source already regenerates identity under our own
Forget semantics (the F3 fix); adopting ULTRA's
trigger means adopting the provisioning-marker
policy around F082, whose writer-side behaviour in
the field the binary cannot show. No port is built.
**The counter/RPA mechanism is ALREADY-ADOPTED**: it
is core §4/§14 MagicPairing, in our source as
`mp_ble_adv_encrypt` / `mp_rotate_ble_rpa`.
**Package consequence: none** — no PORT, the S865
custom package stays at **.CUSTOM v3**.

**Harness lead for the MagicPairing/session track**
(the §16.3/§17.5 pattern): (i) the F082 trigger is
directly testable — write F082 = {0x55} (1 byte),
drive the 0x08261B58 path, and observe FC20 absent
at the next state construction with a fresh AMP1
record generated; negative controls are F082 length
≠ 1, byte ≠ 0x55, and the S705 v1.8T1 image, which
has no hook, as the differential control. (ii) RPA
rotation is observable without instrumentation:
`fw_ble_set_rand_addr` (0x08273CDC) receives a fresh
6-byte address on the 256th adv-encrypt invocation
and `adv_ticks` resets — counting entries to
0x08230268 against calls to 0x08273CDC verifies the
cadence on the T1 image. (iii) The constructor's
invalid-record path is the regeneration oracle both
leads share: whatever deletes FC20, the next
construction must produce a well-formed AMP1 record
or the session layer has nothing to key on.

## 17. Addendum (2026-12-26): ULTRA v1.8.0 test line, Tests 2–7 — Studio v1.22.1 / v2.0.0

The v1.8.0 test line kept moving after Test 1 (§16). Tests 2–3
(S865) and Tests 1–2 (S705) arrived with the v1.21.1 sync as
catalogue-only packages (file/header pins SHA-verified there);
Tests 4–7 arrived with the v1.22.1 line merged into Studio
v2.0.0 (fork merge of upstream `4cd809e4..dca8a571`). This
section measures the lineage from Test 4 onward — the builds
whose deltas were not yet catalogued — with the repo unpacker.

Verification, all six measured packages (S705 T4/T5/T6, S865
T5/T6/T7): every bundled file in the tree matches its
`fileSha256` pin in `models.ts` (12 of 12 build consts), and
each package decrypts and verifies end to end (header SHA-256
and per-segment mover SHA-256s asserted by the unpacker).
Measured CM4 segment SHA-256s match the catalog pins exactly
(e.g. S865 T6 `3b297d96…`, S865 T7 `cd584350…`, S705 T6
`5981760e…`). Headline packages: S705 Test 6 (whole-file
`e57f5087…`, 1,595,904 B), S865 Test 6 (`0e48e2e08…`,
1,617,408 B), S865 Test 7 (`ce6d1ddb…`, 1,617,920 B).

### 17.1 Lineage and segment deltas

Upstream's own lineage (catalog comments in `models.ts`):
S705 T4 = T2 + three changes; S705 T5 = T4 + one change;
S865 T5 = the unpublished S865 T3 + T4's three changes;
S865 T6 = T5 + S705 T5's one change; S705 T6 = T5 + one new
change (#84); S865 T7 = T6 + that same #84 change. The
measurements agree with the lineage at every step:

| Step | DSP0 | CM4 | NVDM | ROFS |
|---|---|---|---|---|
| S705 T4 → T5 | identical | 818 B differ | 2 B | identical |
| S865 T5 → T6 | identical | 819 B differ | 2 B | identical |
| S705 T5 → T6 | identical | 1,010 B differ | 2 B | identical |
| S865 T6 → T7 | identical | 1,010 B differ | 2 B | identical |

The two ~818 B steps are the same source change on both
models (the #76 volume-keep, §17.3); the two 1,010 B steps
are the same source change on both models (the #84
sound-hold, §17.2) — identical byte counts, same change
shape, per-model recompile. DSP0 is byte-identical to stock
on both models across the whole line. ROFS is byte-identical
across the whole test line and equal to v1.7.0's segment
(`b35fefee…`) — the adopted chime set stays byte-current.
NVDM moves exactly 2 bytes per step, at 0x408816 / 0x408818
(the FC06 version text and its checksum, the §16.4 pattern).

### 17.2 The #84 delta: the second-device sound-hold (S705 T6, S865 T7)

Characterised from upstream's catalog text (issue #84) and
the measured change shape; the block's internal state
machine was not disassembled in this pass. It has since
been disassembled in full — see §17.5, which supersedes
the behaviour summary below where the two differ.

Behaviour: while music plays from one connected device, a
stream starting on a second device is held for up to
1.75 s before it may pause the first. A stream that ends
inside the hold never pauses the first device at all.
Packets that are true silence do not count toward the hold,
up to 10 s in all, if they reach the main processor. Calls
and voice assistants do not wait. For the log only, vendor
status `0D 42` reports how each wait ended.

Shape: one contiguous cave block of ~995 B (S865:
0x08230DE0–0x082311C8; S705: 0x08230D74–0x0823115C — the
usual per-model cave shift), two 4-byte branch sites
(0x0821DC6A, 0x08222812 on S865), and small patches at
0x0823002E/0x0823003C and 0x0828E0DC. The block sits in the
same cave region as the §16.3 counter block.

Real-hardware status (upstream's record): S705 Test 6 was
installed on one real pair on 2026-12-26 with the Studio 2.0
preview, both buds in one go; the two-device change itself
is untested (it needs two devices). S865 Test 7 had never
run on real earbuds when added. Both were emulator-checked
upstream.

### 17.3 The #76 steps (T4, T5): Apple TV volume, round two

T4's three changes (issue #76): an Apple TV reporting
product 0x7511, or a known device class with major class 0,
sets the volume itself (the §16 noted-only Apple TV target,
now with its trigger conditions named); feature 0x22
(Apple's high-quality microphone) is announced as off,
because the firmware never answered when the phone asked
for it; and a write to setting 33 also sends vendor status
`0D 41` carrying gravity and the strongest turn since the
last one, when the phone asked for head movement (log only).

T5's one change: the firmware keeps a volume only for hosts
in its own link-key list; an Apple TV paired through iCloud
is not in it, so every stream start, swipe and reconnect
took the default level (13 of 15). The level is now kept in
RAM per address, copied to the other bud, and carried over
a role switch; an unknown Apple TV starts at 8. Vendor
status `0D 40` with last byte 04 names, for the log only,
the host disconnected because a fourth one connected. One
owner confirmed the Apple TV part on real hardware on
2026-12-25.

### 17.4 Per-delta recommendations (standing adoption rule, 2026-12-15)

| Delta (§) | Recommendation | Reason |
|---|---|---|
| #84 second-device sound-hold (§17.2, §17.5) | **CATALOGUE-ONLY** | State machine now fully measured (§17.5): a self-contained timer-and-counters arbitration over appended session-object tail fields, entered only through three call-through wrappers. Still not ported: our tree has no stream-takeover arbitration for it to land in, and adopting it means growing our session object by ULTRA's tail layout. Revisit only as a deliberate new-feature build on our own arbitration, specified in §17.5.6 — never as a blind port (the §16.3 discipline) |
| #76 T4/T5 Apple TV volume steps (§17.3) | **CATALOGUE-ONLY** | Extends the §16 noted-only Apple TV volume target with trigger conditions and the per-address RAM volume-keep now named; recorded as target behaviour for our own AACP track, not ported (independence rule: ULTRA code is never a build input) |
| Feature 0x22 announced off (§17.3) | **CATALOGUE-ONLY** | A one-bit advertisement change whose premise (the firmware never answers the phone's 0x22 ask) is upstream's observation, not ours; revisit if our AACP track measures the same gap |
| Head-movement log statuses `0D 40`/`0D 41`/`0D 42` (§17.2, §17.3) | **CATALOGUE-ONLY** | Log-only vendor statuses; useful as observation hooks for the session harness, nothing to port |
| Chimes / ROFS (§17.1) | **ALREADY-ADOPTED** | Byte-identical to v1.7.0's segment across the whole test line; the adopted set in `decomp/src/data/rofs/` remains byte-current |
| NVDM FC06 version bytes (§17.1) | **CATALOGUE-ONLY** | Their builds' version tags; our builds carry their own. No other NVDM byte moved |
| DSP0 (§17.1) | — | No delta in any generation: byte-identical to stock |

**Package consequence: none.** No delta carries a PORT
recommendation, so the custom packages stay at
**.CUSTOM v3 / v3 / v2** — no rebuild, no manifest change,
no new audit.

**Named remainder:** the step-level diffs of S865 Tests 2–3
and S705 Tests 1–3 were not measured in this pass (they
remain catalogue-only from the v1.21.1 sync, pins verified
there). The #84 block's internal state machine, named here
as the remaining item, is closed by §17.5 below.

### 17.5 The #84 sound-hold, disassembled (2026-12-26)

Measured by disassembling the #84 step on both models
(S865 T6→T7, S705 T5→T6; packages decrypted and
SHA-verified as in §17). The step is exactly five sites:

| Site (S865 / S705) | Before | After |
|---|---|---|
| Cave block 0x08230DE0–0x082311C8 / 0x08230D74–0x0823115C | 1,000 B of 0xFF (erased cave) | the machine below |
| Takeover-gate call 0x08222812 / 0x082227F2 | `bl 0x0822254C` (stock verdict) | `bl` gate function |
| Stream-event call 0x0821DC6A / 0x0821DC4A | `bl 0x08216720` / `bl 0x08216700` (stock) | `bl` start-hook function |
| Packet-dispatch call 0x0828E0DC / 0x0828A354 | `bl 0x081FD558` / `bl 0x081FD538` (stock dispatcher) | `bl` packet-hook function |
| Session-object constructor 0x0823002C+0x0823003A / 0x0823000C+0x0823001A | alloc + memset size 460 (0x1CC) | 488 (0x1E8) |

The constructor is the older cave's session-object
builder (the one that reads NVKEY 0xFC20, §14): ULTRA
grows its object by 28 bytes and the machine lives in
the appended tail. No other byte of the step exists —
an xref scan of the T7 image finds the block entered
only through the three replaced call sites above.

#### 17.5.1 Layout — six functions, one state block

Addresses S865 (S705 in brackets, block shifted −0x6C):

| Function | Address | Role |
|---|---|---|
| start | 0x08231014 [0x08230FA8] | Zero the state block, cancel any pending tick, arm the tick, record the held device, set its hold bit |
| gate | 0x08231068 [0x08230FFC] | Wrap of the stock takeover verdict 0x0822254C: decides whether a new stream starts a hold instead |
| start-hook | 0x082310FC [0x08231090] | Wrap of stock 0x08216720: calls it through, then starts a hold for the event's device if its flags qualify |
| tick | 0x08230EA8 [0x08230E3C] | The 250-unit delayed callback (stock post 0x081FCD20, cancel 0x081FCE0C, handle 0x88015A00): advances the counters, ends the hold |
| report | 0x08230DE0 [0x08230D74] | Ends the hold: clears the hold bit and the held pointer, snapshots state, sends vendor status 0x42, arms phase 2 on odd outcomes |
| packet hook | 0x08231130 [0x082310C4] | Wrap of the stock packet dispatcher: accounts type-10 packets from the held device, then tail-calls the stock dispatcher unchanged |

State is a 28-byte tail on the session object (the
type-0x30 singleton the stock getter 0x822F774 returns),
fields at object +0x1CC..+0x1E8:

| Offset | Type | Meaning as measured |
|---|---|---|
| +0x1CC | ptr | Phase-2 device (set by report on odd outcomes) |
| +0x1D0 | u8 | Phase-2 tick counter, release above 50 |
| +0x1D1 | i8 | Weighted hold counter W (below); 0xF4 is the phase-2 completion stamp |
| +0x1D2 | u8 | Phase-2-armed flag |
| +0x1D4 | ptr | Held (second) device object; nonzero = hold active |
| +0x1D8/+0x1DC | pair | Last matched packet address hash + derived value |
| +0x1E0 | u16 | Type-10 packets seen from the held device |
| +0x1E2 | u16 | Of those, packets matching the stored address pair |
| +0x1E4 | u16 | Last packet's field, carried into the status |
| +0x1E6 | u8 | Tick counter N, cap 40 ticks |
| +0x1E7 | u8 | Per-tick packet-evidence flags (bit0 seen, bit1 unmatched); tick reads and clears it |

One stock-visible write exists: start sets bit 30 of
the held device's +0x16 flags word, report clears it.
A set/clear scan for that mask over the whole image
finds no other new site in T7 — the pair are the only
writers, and nothing stock-side in the wrapped
functions or their callers tests the bit.

#### 17.5.2 The machine

**Start.** The gate wraps the stock priority verdict
(0x0822254C compares two device records and answers
whether the new stream takes over). It resolves both
records to device objects (stock table getter
0x082186B8, type 14); same object → the stock verdict
stands. A hold starts only if the *current* device's
stream-state byte (+0x7C) reads 1 and its +0x7D flag
reads 1; then any existing hold is first reported out
(outcome 4 if it was a different device, 2 if the
same), start runs for the new device, and the gate
returns 0 — the caller's verdict-0 path — so the new
stream waits. If start's timer post fails, the gate
falls back to the stock verdict. One shortcut: if a
hold for the *same* device is already active, phase 2
is not armed, and the requesting record's +0x16
halfword bit 1 reads set, the gate returns 0 at once —
the hold is neither restarted nor reported out. The
start-hook is a second, event-side entry to the same
start, gated on bit 31 of the device's +0x16 flags
word.

**Tick.** While a hold is active the tick re-posts
itself at delay 250 and advances two counters:

- N (+0x1E6) counts every tick in the sounding branch.
  Above 39 — the 40th tick — the hold ends (outcome 3).
- W (+0x1D1, signed) is the hold-progress counter. Per
  tick it grows by **0** if the packet hook reported
  address-matched type-10 traffic from the held device
  that tick (the +0x1E7 flags read exactly 1), by **1**
  if the current device's +0x7C byte reads 1, else by
  **4**. Above 6 the hold ends (outcome 0).

So the hold's whole life is bounded by 40 ticks; a
genuinely sounding second stream walks W at +1 and
ends it on the 7th tick; a stream producing only
matched packets (the silence case) never advances W
at all and is bounded by N alone; a stream with no
evidence walks W at +4 and ends on the 2nd tick.

**End.** Report clears the held device's hold bit and
the +0x1D4 pointer, snapshots {1, outcome, N, W, packet
counts, both devices' +0x7C bytes, last packet field}
and sends it as the 12-byte payload of vendor status
**0x42** — but only when the global state byte (stock
getter 0x08221B84) reads exactly 0x40. Outcome codes
at report's call sites: 0 = W completed; 2 = state
rejection or the non-sounding tick cap, and gate
re-entry (same device 2, pre-emption 4); 3 = sounding
tick cap or timer-post failure. On odd outcomes report
additionally calls the stock release function
0x08219FB0 on the held device (gated on its +0x7D
byte), stores the current device at +0x1CC, sets the
+0x1D2 flag and, when the current device resolves,
re-posts the tick at delay 50:
**phase 2**, a bounded post-release watch (release
when its counter passes 50 ticks, or immediately when
the global state byte stops reading as music) that
stamps W = 0xF4 when the watched singleton's state
(+0x7C reads 2 and its +0x24 word equals the current
handle) fires the stock marker 0x082177E8. Outcome 1
is computed in the tick (global-state collapse) but no
delivery path from there to report was traced.

**Exemption.** Calls and voice assistants are exempt
by construction, at both ends: a hold only starts
when the current device presents the music stream
state (+0x7C = 1, +0x7D = 1, or the start-hook's flags
bit), and an active hold collapses at the next tick
when the global state byte reads as anything but the
0x40 music value — the tick computes that collapse
first, before any packet evidence. The call/assistant
encodings of those stock bytes are stock-side and are
not named here; what the cave proves is that no other
state starts or sustains a hold.

#### 17.5.3 Constants — claimed vs measured

| Upstream claim (§17.2) | In the code | Verdict |
|---|---|---|
| Hold up to 1.75 s | Tick delay 250; W exits above 6 at +1/tick → 7 ticks | 7 × 250 = 1,750 — exact if the post delay is in ms |
| Silence excluded up to 10 s | N exits above 39 → 40 ticks at +0 growth | 40 × 250 = 10,000 — exact on the same unit |
| A stream ending inside the hold never pauses the first | Gate returns 0 while holding; report only logs and, on odd outcomes, releases the *held* device | Consistent |
| Calls and assistants do not wait | Start gates + global-state collapse (§17.5.2) | Mechanism measured; byte encodings stock-side |
| Vendor status `0D 42` reports how each wait ended | Status 0x42, 12-byte payload with the outcome code at byte 1, sent only in the 0x40 state | Measured |

The two time figures are not transcribed: both land
exactly on upstream's numbers under one assumption
(the stock post's delay unit is milliseconds) and
under no other single unit. The code constants are
250 / 6 / 39 / 50 regardless of that assumption.

#### 17.5.4 Cross-model verdict

**Same machine, recompiled — and the strongest form of
it this catalogue has measured.** With literal pools
masked, the S705 block's code stream is
instruction-identical to S865's: 357 of 357 code
lines, zero differing lines, identical immediate
multisets (every constant in §17.5.3 included). Only
the cave placement (−0x6C), the literal addresses and
the three call sites' stock targets (per-model stock
addresses) differ. The constructor patch is the same
460 → 488 change on both.

#### 17.5.5 Interaction with the connection path

What the machine touches, exhaustively: reads of the
session singleton and of device-object fields (+0x7C,
+0x7D, +0x16, +0x24, +0x60, +0x08); writes to its own
appended tail fields; the one hold bit above; calls
to stock helpers (table getter, state getters, the
timer post/cancel pair, the release and marker
functions, the status sender). All three wrappers
call through to the stock originals — no stock path
is removed, reordered or given different arguments.

Against the double-connection symptom (connect, drop
after ~1 s, reconnect; firmware-internal, below AACP):
the machine reads and writes no link, role, pairing
or NVKEY state. Its state lives in the session object
that also carries the FC20 record, but at tail offsets
the machine's own constructor extension created; it
never touches the FC20 offsets. It exists only in
ULTRA Test 6/7, while the symptom is reported on stock
and 5.2 TB builds with no cave at all. **Verdict: no
plausible interaction.** The §17.2 flag ("same ground
as the double-connection investigation") was about
dual-device state in the loose sense; the disassembly
retires it — the shared ground is one object, not any
state the lifecycle reads.

#### 17.5.6 Disposition and harness lead

**Recommendation stays CATALOGUE-ONLY** (the §17.4
line is updated, not reversed). The mechanism is now
fully characterised, but a port has nowhere to land:
our source has no stream-takeover arbitration, so
"porting" #84 means building a new feature, and doing
it ULTRA's way means growing our session object by
ULTRA's tail layout and hanging three wrappers on
stock call sites our build does not patch. If the
feature is ever wanted, the build is ours, from this
spec: append the §17.5.1 field block to our session
object; implement start/gate/tick/report with the
§17.5.2 rules and §17.5.3 constants; gate start on
our own stream-state equivalents. Harness tests it
would need first: the two-device takeover sequence
(first device sounding, second starts, hold expires,
takeover proceeds), the silence bound (matched silent
packets to the 40-tick cap), the exemption collapse
(state byte leaving the music value mid-hold), and
the 0x42 payload byte-for-byte against this section.

**Harness lead for the MagicPairing/session track**
(the §16.3 pattern): four observation points this
machine proves out — (i) the delayed-post pair
0x081FCD20/0x081FCE0C with handle 0x88015A00 is the
cave's only timing primitive; a harness that models
it can drive every cave timer, this machine's tick
included; (ii) the packet hook is a pure observer —
accounting, then an unchanged tail-call into the
stock dispatcher — the shape to copy for harness
instrumentation of the packet path; (iii) the global
state byte behind 0x08221B84 (music value 0x40) is a
single-byte observable for stream state; (iv) hold
activity is externally visible without instrumentation:
bit 30 of a device's +0x16 word is set exactly while
that device is held, and the 0x42 status payload
(§17.5.2) is a complete per-hold log record.

## 18. Addendum (2026-12-27): ULTRA v1.8.0 finished (S705) + Tests 8/9/10, S865 Test 9 — Studio v2.1.0–v2.1.5

Upstream 297e566b (75 commits, dca8a571..297e566b). All new packages byte-verified
against the `fileSha256` values declared in `src/lib/models.ts` (SHA-256 of the
bundled file itself, recomputed locally):

- S705 finished v1.8.0 `V310.1.705.59_ultra_v1.8.0_fota.bin` — 04fc3137…b5881.
  CATALOGUE-ONLY. Upstream states its CM4 code is Test 5 bit-for-bit; only the
  version text and its check bytes differ (CM4 hash = Test 5's c9801508…,
  ROFS = v1.7.0's). No new mechanism to port; .CUSTOM stays v3/v3/v2.
- S705 Test 9 RC1 `…v1.8T9_RC1_fota.bin` — b40ba33f…72023, CM4 8f21514b….
  CATALOGUE-ONLY: two two-device fixes from Test 6's line (a re-reported
  "playing" device counts as a new start; a device starting its own sound no
  longer receives our "play"), full reset clears the iCloud record as on S865,
  log line `0D 41` removed, `0D 40` stays. Withdrawn as a release candidate
  upstream; mechanism not disassembled.
- S705 Test 8 `…v1.8T8_TEST8_fota.bin` — 5fa8565c…0d6, CM4 88a5c870….
  CATALOGUE-ONLY: Test 5 plus head-nod correction for iOS head gestures
  (host side in `src/lib/nodCorrection.ts`, one angle per bud + upright mode,
  off after every start). Not a v1.8.0 candidate.
- S705 Test 10 `…v1.8T10_TEST10_fota.bin` — 405baaaf…a33, CM4 6844a217….
  CATALOGUE-ONLY: finished v1.8.0 code plus Test 9's two changes, gated one by
  one from Studio (`src/lib/twoDevices.ts`), plus a vendor-status `0D 44` log
  line for every connected-device step. Measurement build only, will not
  become a release. The `0D 44` / two-device measurement protocol is the most
  directly reusable item in this batch for the double-connection track:
  NOTED for the emulator/virtual-device work, not ported (no source delta
  exists to port; the mechanism lives in the closed ULTRA build).
- S865 Test 9 RC1 `V310.1.865.10_ultra_v1.8T9_RC1_fota.bin` — 5de676ae…73ed,
  CM4 d9fee7a1…. CATALOGUE-ONLY: S865 Test 6 plus the S705 Test 9 changes,
  from the same source; withdrawn with it.
- S52 (non-TB, Huilian-class) iOS 27 Test 1 L/R packages — ca3fd4a5… / d5458e36….
  OUT OF TB SCOPE, noted-only: the guided S52 page backs up the older chime
  set before any erase (297e566b hardens this: never erase an older set
  without a copy, also once an install has begun or the journal moves to
  another pair). That backup-before-erase pattern matches our own
  sound-restore safety posture; nothing to port into the TB source system.

No PORTs in this batch: every firmware delta is a closed ULTRA/S52 package
with no source delta, so the source-only rule leaves them catalogued, not
adopted. .CUSTOM packages unchanged (v3/v3/v2).

## 19. Addendum (2026-12-28): ULTRA v1.9.0 finished + Test 1 / Test 2 (S705), v1.8.0 Test 11 (S705) — Studio v2.2.0–v2.4.3

Upstream 3b157267 (43 commits, 297e566b..3b157267). All new packages byte-verified
against the `fileSha256` values declared in `src/lib/models.ts` (SHA-256 of the
bundled file itself, recomputed locally):

- S705 ULTRA v1.9.0 Test 1 `V310.1.705.59_ultra_v1.9T1_TEST1_fota.bin` —
  596a28e6…344f. CATALOGUE-ONLY: v1.8.0 plus the Test 8 nod correction, now
  saveable in the earbuds (NVKEY `FC23`, five bytes; host commands in
  `src/lib/nodCorrection.ts`: `NOD_SAVE` 0xc1, `NOD_CLEAR` 0xc2, report
  `0D 43`). Superseded by the finished v1.9.0 below.
- S705 ULTRA v1.9.0 finished `V310.1.705.59_ultra_v1.9.0_fota.bin` —
  111d3347…02c. CATALOGUE-ONLY: Test 1's code, DSP and sounds bit-for-bit;
  only the version text (and its check bytes) changed. Now the recommended
  S705 build upstream. One owner runs it (#76).
- S705 ULTRA v1.9.0 Test 2 `V310.1.705.59_ultra_v1.9T2_TEST2_fota.bin` —
  6a228acf…1722. CATALOGUE-ONLY: v1.9.0 plus a third nod formula, `matched`
  (also allows for the iPhone turning the movement by the head position that
  comes along; belongs with both angles at 0). On the first real pair no nod
  got through with it while the left earbud was main; upstream took it off
  the offered list again (`supersededBy` the finished v1.9.0).
- S705 ULTRA v1.8.0 Test 11 `V310.1.705.59_ultra_v1.8T11_TEST11_fota.bin` —
  a110f024…3287. CATALOGUE-ONLY: v1.8.0 (Test 5 code line, Apple TV volume as
  Test 4) plus two two-device repairs gated one by one from Studio
  (`src/lib/twoDevices.ts`), with the `0D 44` line in its v2 format
  (`0D 44 02`, 18 bytes: per-device control/link state, step codes, repair
  A/B question/answer codes). Takes Test 10's place; will not become a
  release as it is. First-owner result (#84, iPhone + Windows PC): neither
  repair had anything to do there — a paused device keeps its sound open
  another 5–10 s and a play press in that window did nothing 11 times out of
  11; after the window the earbuds switched at once, every time. Upstream
  notes the stock firmware behaves the same. NOTED for the
  double-connection track: this is a host-side audio-focus hold, distinct
  from the bud-to-bud link/role bug we track; the `0D 44` v2 line format is
  the reusable part, folded into the host code by the merge itself.

No S865 or S605 firmware deltas in this batch, and no .CUSTOM change:
.CUSTOM stays v3/v3/v2. No PORTs: every firmware delta is a closed ULTRA
package with no source delta, so the source-only rule leaves them
catalogued, not adopted.

## 20. Addendum (2026-12-29): ULTRA v1.8.0 Test 12 (S705) — Studio v2.4.4–v2.5.1

Upstream 14fc7776 (49 commits, 3b157267..14fc7776). One new package,
byte-verified against the `fileSha256` declared in `src/lib/models.ts`
(SHA-256 of the bundled file itself, recomputed locally):

- S705 ULTRA v1.8.0 Test 12 `V310.1.705.59_ultra_v1.8T12_TEST12_fota.bin` —
  7ef28771…018b, 1,596,416 bytes. CATALOGUE-ONLY: takes Test 11's place.
  Repair B (the silent-earbud retry) is removed — it never had anything to
  do — and its letter is not reused; repair A is kept; two new repairs,
  C (play pressed on a device that still has its stream open) and D (a
  paused video that starts at a notification sound), both off until Studio
  switches them on (`src/lib/twoDevices.ts`, the `0D 44` line now carries
  repair letters A/C/D). An Apple TV behaves as with Test 11. It will not
  become a release as it is. First-owner result (iPhone + Windows PC,
  2026-12-29): repairs C and D work on one real pair; a Mac is still open.
  NOTED for the double-connection track: repair C aims at the same
  paused-device stream-open window as the Test 11 (#84) finding, from the
  firmware side this time; it stays distinct from the bud-to-bud link/role
  bug we track, and the repairs live in the closed ULTRA build, so there
  is no source delta to port.

No S865 or S605 firmware deltas in this batch, and no .CUSTOM change from
it (S865 v4 stands as built 2026-12-28; S705 v3 / S605 v2). No PORTs: the
one firmware delta is a closed ULTRA package with no source delta, so the
source-only rule leaves it catalogued, not adopted. The rest of the batch
is host/UI work merged normally (German i18n, Mac Bridge 1.15.0 texts and
offers, connect fixes); the reuse review for this batch is recorded with
the sync state (reuse-review-2026-12-29-v251.md).

## 21. Addendum (2026-12-29): no firmware deltas — Studio v2.5.2–v2.5.3

Upstream 19f50f03 (19 commits, 14fc7776..19f50f03). No firmware packages
in this batch at all (`public/firmware/` untouched): no ULTRA deltas, no
S865/S705/S605 package changes, .CUSTOM unchanged. Nothing to byte-verify
and no PORTs — there is no firmware delta, closed or otherwise. The batch
is host work, merged normally:

- Settings offer and name handling: a new name that reached one earbud is
  not replaced by the old one; the name is offered again when an update
  put back only part of it; "Hey Siri" counts as saved only when the
  earbuds have confirmed it, and an earlier Hey Siri change does not vouch
  for the next one. Upstream also records, from owner reports, that the
  earbuds drop the link a good second after "Hey Siri" is switched on
  (Pro 2 V5.3 TB and Pro 3 V7 TB pairs; `HEY_SIRI_DROPS` in
  `src/lib/yfy.ts`). NOTED for the double-connection track: that is a
  settings-triggered drop documented host-side, a distinct shape from the
  connect-time drop we track; nothing in it changes the firmware picture.
- Adaptive on the Pro 2 V5.2 TB now follows the noise around you (host
  fix); the HR board is named `A5G_BY_G25_M05_ST`, and Studio says when
  nobody has an update.
- Huilian naming: the Pro 2 V5.4 that reports `H3sProMax.` on a 377H3 is
  named as such. Host-side naming only, out of TigerBuilder scope — the
  same noted-only class as the "247" naming in §20.
- i18n: German fixes (a short drop, and noise-mode labels breaking
  mid-word on phones); the fork's German `lab.*` keys survived the merge
  (verified in the merged tree).
- Docs-only notes: Siri/dictation behaviour on Pro 2 V5.3 TB, a fifth
  real pair on iCloud Connect (Pro 2 V5.2 TB), longer chimes on one real
  pair (Pro 2 V5.2 TB).

Fork-feature unions verified in the merged tree: `models.ts` keeps the
manifest-driven custom-build wiring, `yfy.ts` carries both the fork's
setting map and upstream's additions, and `race.ts`, `fota.ts`,
`firmwareVerify.ts` and `customFirmware.ts` are untouched by this batch.
The reuse review for this batch is recorded with the sync state
(reuse-review-2026-12-29-v253.md).

## 22. Addendum (2026-12-30): no new firmware packages — Studio v2.6.0–v2.7.0

Upstream 513bd1dd (14 commits, 19f50f03..513bd1dd). 79 files, +1,630/−396
upstream (+1,641/−398 as merged, the difference being the fork-union
resolutions below). NO new firmware packages: `public/firmware/` is
untouched and no `.bin` file changes anywhere in the batch, so there is
nothing new to byte-verify and no new PORT candidates. The one catalogue
entry whose status changes was already bundled and hashed in §-earlier
rounds. The batch, per delta:

- **Pro 2 V5.2 TB (S505) iCloud Connect graduates** (52e07fb2): the
  `s505-505.190-icloud-tester` entry (sha256 7d50a27f…, right d2c859209…)
  is finished since 2026-12-30 — all five real pairs run it (#65). Same
  bundled files, same hashes; the entry drops `experimental`/`tester`
  for the new `onlyFrom: ["31.6.505.190"]` form (a finished build that
  has only ever gone on top of one version), the advisory is renamed
  `testerRoughStart` → `roughStart`, and the id stays because owners'
  browsers remember it. Host-side, `models.ts` generalises the tester
  machinery: `startVersions` / `runsStartVersion` / `limitedBuildForSha`
  cover both `tester` and `onlyFrom` builds, and the recommendation
  gains a `chosen` state (a finished iCloud build is not traded away for
  the catalogue pick). CATALOGUE-ONLY status change; no package delta,
  .CUSTOM unchanged.
- **iPhone check + Apple mode for the Pro 2 V5.2 TB on 505.190**
  (a6ab4156, 78bc876d, 513bd1dd parts): the identity check now applies
  to S505 units running 505.190 (both spellings, `31.6.505.190` /
  `310.6.505.190`; the version number also keeps out the S52 board
  listed under the same model). One real pair proved the switch: Apple
  mode on for both buds, two iPhones showed model and serial without
  re-pairing (#65). That firmware sends built-in defaults for missing
  records and truncates over-long ones, so only the switch itself is
  needed; S505 keeps no partner version in `0xFC06`, so the repair gate
  is single-bud there. MERGE NOTE (fork union): upstream renamed the
  hint gate to `appleModeWorthAHint` (unasked hints only where Apple
  mode hides features: S865/S705) and refactored `IdentityRules` from
  the fork's `fillsGaps` boolean to a `needed` set. The merged tree
  keeps both: `repairFirmwareOk` gains upstream's S505 early return on
  top of the fork's ULTRA-or-.CUSTOM repairable checks, `IdentityRules`
  carries `needed` AND the fork's `fillsGaps` (identical semantics:
  `needed` is {mode, serial, model} exactly when `fillsGaps` is true;
  .CUSTOM stays `fillsGaps: false` — it loads records with the stock
  code), and `canRepairAppleModeOn` survives as the fork's name for
  `appleModeWorthAHint`. Three files conflicted
  (`appleModeBuilds.ts`, `iphoneIdentity.ts`, `iphoneIdentity.test.ts`)
  and were resolved as these unions by hand.
- **Test versions that start switched off lead to their settings**
  (ee112a2a): ULTRA v1.9.0 and v1.8 Test 12 (both already catalogued,
  §19/§20) change nothing until the owner sets something in the
  Advanced Lab; one owner took v1.9.0, found no difference and went
  back (AR-KEDRE6). The receipt and firmware page now say so and open
  the Lab (`TestSetup.tsx`, gated on the nod / two-devices test-build
  recognisers). Host UX only; no firmware delta. The same commit adds
  the hiss note to the v1.8.0/v1.9.0 build notes and help: some owners
  hear a faint hiss or short chirps in a quiet room while nothing
  plays, one of them on official firmware too; the DSP part is the
  same in every version, so another version most likely won't change
  it (#12) — upstream softened that wording again in 513bd1dd. NOTED
  for our DSP track: consistent with our own finding that DSP0 is
  byte-identical across stock/ULTRA versions on S865; the hiss is not
  a per-version DSP delta and there is nothing to port.
- **"Build on the original sound" for Huilian** (081a086a, plus the
  8261f7f0 and 513bd1dd sound fixes): a Studio curve no longer silently
  replaces the maker's own tuning. The maker's standard sound is the
  first list in the partition EQ2P, in the same kind of file as the
  owner's curve, readable with `C0 83` from the running firmware
  (owner-found, #141); Studio now draws the sum of both with the bands
  the earbuds have and keeps the maker's level or goes below it.
  Read-only; an unexpected value leaves everything as before; not yet
  tested on a real pair. The companion fixes: some Huilian firmware
  answers 1 to every stored curve even on success, so a save is now
  verified by re-reading (up to 3 tries) and reported as unverifiable
  rather than refused when nothing comes back (8261f7f0); a curve sets
  the quieter level first and never trusts an unconfirmed level
  (513bd1dd). NOTED-ONLY for our tracks: Huilian protocol, not
  TigerBuilder/Airoha — no RACE/NVKEY consequence for TB. The reusable
  pattern is generic and worth remembering: read the device's own
  baseline before layering a user curve on top, and verify a store by
  re-reading it, not by trusting the store's answer code. Our TB EQ
  path already reads live coefficients back (`peqDecode`), so no code
  was folded in.
- **Reports ask which earbuds did not connect** (17e22992): the model
  question is now required for failed-connection reports, and "not in
  this list" / "I'm not sure" are answers that offer a shop-name line.
  Host/reporting only. NOTED for the double-connection track: future
  failed-connection reports upstream will carry a model, which makes
  them usable evidence; nothing to fold in.
- **Test-pattern deltas** (fed6df23, 50ff7aa4, 382493fc): the e2e word
  test hunts hyphen-less word breaks in all seven languages and waits
  for a late-arriving language; the S505 demo now ships with Apple
  mode off, as every real pair does (`src/lib/demo/airoha.ts`) — the
  demo-fidelity rule we also hold for the virtual device: the demo
  must match the real pair's default state, not the convenient one.
  Folded in by the merge itself.
- **CodeRabbit review fixes** (78bc876d for v2.6.0, 513bd1dd for
  v2.7.0): the small correctness/wording fixes listed inside each
  commit (identity texts per record-source, S505 truncation instead of
  replacement, one readable file sufficing to believe a refused save,
  Huilian level ordering, hiss wording, required-model label). Merged
  normally.
- **Version chores** (947f6c4f v2.6.0, 07718114 v2.7.0) and the pr-140
  merge (a5b19479): no content beyond the above.

Fork-feature unions verified in the merged tree: `src/i18n/de.ts`
keeps the fork's German `lab.*` keys (204 `lab.` matches, as in §21);
`models.ts` keeps the manifest-driven custom-build wiring; `race.ts`,
`fota.ts` and `firmwareVerify.ts` are untouched by this batch (zero
diff vs the fork parent). The reuse review for this batch is recorded
with the sync state (reuse-review-2026-12-30-v270.md).

## 23. Addendum (2026-12-31): no new firmware packages — Studio v2.7.1

Upstream 060fd675 (4 commits, 513bd1dd..060fd675). 28 files, +117/−62,
merged as a true git merge (51c17717) with zero conflicts. NO new
firmware packages: `public/firmware/` is untouched and no `.bin` file
changes anywhere in the batch (verified by name-only diff), so there is
nothing new to byte-verify, no new PORT candidates and no .CUSTOM
changes. The batch, per delta:

- **S52: the iOS 27 test version also starts from .27** (f482ca78):
  130.6.52.27 joins the tester build's `fromVersions` (`models.ts`, one
  line — the fork's manifest-driven custom wiring is untouched by it)
  and `KNOWN_VERSIONS` (`s52/files.ts`). Studio holds no file of `.27`
  (or `.29`); the fact that makes this safe is recorded in the code:
  `.27`/`.29` report the same build time as the maker's `.127`, the
  `.128` files have the same memory layout, a real pair on `.27`
  (AR-GVK3X4) answers like one on `.128`, and the maker's own server
  sends `.27` pairs the same `.27`→`.128` step with the same files. The
  bundled `.128` package is unchanged (sha256 ef100cf8…), so .CUSTOM
  and the catalogue's S52 entries stand as they were. Nobody has yet
  started the guided flow from `.27` (build notes say so).
- **Update-note 0x0222: chimes restored on ONE earbud** (f482ca78,
  `soundRestore.ts` / `s52/inspect.ts`): the maker's app writes its
  "sounds put back" note at the very end of a restore — `0x0322` when
  both earbuds were restored together, `0x0222` when one earbud was
  restored on its own (the second value is proven by the real AR-GVK3X4
  pair, which carries all its sounds). Either note counts as finished
  ONLY when the chimes are actually present; a note with missing chimes
  still reads "chimesBack". Upstream exports this as
  `SOUNDS_PUT_BACK = [0x0322, 0x0222]`. REUSED for our tracks: this is
  S52 update-state semantics the emulator/virtual device must reproduce
  — a single-bud restore is a distinct terminal note, not a partial
  `0x0322`. Folded in by the merge itself; no fork code of ours
  duplicates the table.
- **Reports: scope note for unlisted earbuds** (f9344c14): when a
  reporter picks "not in this list", the form now states what Studio
  works with (`ReportForm.tsx`, `reports2.model.otherBrand` in all
  languages). Host UI only. NOTED-ONLY: no protocol, device or emulator
  consequence.
- **Offline-copy test waits for the service worker to settle**
  (30459de5, `e2e/platform.e2e.ts`): a new `settled()` gate — exactly
  one registration, no installing/waiting worker, active worker
  `activated` — before the offline copy is exercised. Root cause
  recorded upstream: a page that loaded while a worker was taking over
  got no answer (seen in the v2.7.0 checks). REUSED as a test pattern:
  folded in by the merge; it is the standing answer to the
  SW-takeover flake class behind part of §22's timeout residue.
- **Version chore** (060fd675): package.json/package-lock 2.7.0 →
  2.7.1 only.

Fork-feature unions verified in the merged tree: the merge conflicted
nowhere; `src/i18n/de.ts` keeps the fork's German `lab.*` keys (204
`lab.` matches, as in §21/§22); `models.ts` differs from the fork
parent by exactly the one `fromVersions` line; `race.ts`, `fota.ts`,
`yfy.ts` and `firmwareVerify.ts` are untouched by this batch (zero diff
vs the fork parent), and `emulator/` has zero files in the merge diff.
Tests: full suite 207 files — 196 passed / 9 skipped / 2 failed; 3,631
tests — 3,594 passed / 34 skipped / 3 failed. All 3 failures are
pre-existing on the pre-merge fork head and byte-identical there
(verified by a control run on 2e444ad9: same 3 failed / 14 passed in
the two files): the known `race.test.ts` H22 diagnostic-handoff
failure (§21/§22), and two `decomp/cwork/nx/s2/install-over.test.ts`
assertions that expect a `.CUSTOM.v6` package where the fork carries
only v5 (v6 publication is cancelled; the merge touches no `decomp/`
file). ZERO assertion failures in merge-changed logic; every
merge-changed test file passed. Residue named, not hidden. The reuse
review for this batch is recorded with the sync state
(reuse-review-2026-12-31-v271.md); full run record in
`decomp/cwork/RESULTS-NM.md`.
