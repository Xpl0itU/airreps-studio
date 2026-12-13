# Whole-segment CM4 build — M3 scaffolding and first no-op round-trips

Task Y (2026-12-13), extended by Task W (2026-12-13). This is the
M3 build of `../docs/firmware-dev-loop.md` §4 at the fidelity
current tranche coverage allows: a census/manifest-generated link
map plus residue assembly, proving the no-op round-trip (Gate B)
for the CM4 segment on both models, stock and ULTRA baselines.
Task W adds the ULTRA v1.5.0 baseline (Gate 2, MagicPairing
included), a per-byte provenance accounting for every build, and
the Gate R wiring: the Gate-2 segment is repackaged into a complete
FOTA package and boot-verified in the integrated emulator (see the
Task W section below). Nothing here is flashed; the build produces
files only, and flashing stays gated by the standing safety rule.

## How it works (`tools/build_segment.py`)

1. **Promoted set.** S865: every manifest entry whose ledger row is
   byte-compare PASS (999 functions; the one manifest entry excluded
   is `nvdm_cksum_section`, semantically-verified-only, whose bytes
   stay residue until its C form byte-matches or an asm-exact form
   is promoted). S705: the four ultra-native functions — the only
   S705 promotions that exist; there is no S705 census or ledger yet.
2. **Link map.** A linker script is generated, never hand-written:
   each promoted function's own `.text.func_<addr>` section is
   placed at its stock flash VMA (placement is part of byte-identity
   for pc-relative code), and `ext_<addr>` / `fn_<addr>` /
   `<name>__<addr>` undefined symbols are bound by address, exactly
   as in the per-function VMA gate (`tools/pipeline.py`).
3. **Residue.** Every byte not covered by a promoted span is carried
   as residue: gap chunks extracted from the baseline image, emitted
   as `.incbin` sections, placed at their VMAs by the same script.
   Residue is byte-exact by construction and shrinks as tranches
   promote; it is generated build output (`build/segment/`,
   gitignored), never source.
4. **Section-size audit.** Actual compiled section sizes win over
   census spans where they differ (one case: `scatter_copy`, census
   14 B, section 16 B). The byte-compare against the baseline
   segment is the gate; any mismatch is reported as diff ranges.
5. **Contained alternate entries.** The leaf tranche contains 11
   overlapping alternate entries (individually byte-verified, e.g.
   `0x082184F8` contains `0x08218500`). A whole-segment link places
   each byte once, so contained spans are dropped from placement
   (their bytes are emitted by the containing span) and listed in
   the build report; coverage is the union, never double-counted.
   Unplaced module-file sections are `/DISCARD/`ed, never
   orphan-placed.
6. **ULTRA baseline.** Residue is taken from the shipped ULTRA
   (v1.4.x) image and the three §2.5 code patches are swapped to
   their native source forms (`ultra-native/native/<model>/`): the
   popup and swipe functions whole-span, the gate as its 4-byte
   native stub with the rest of its span residue. Everything else
   ULTRA changed in CM4 (the rodata default-name string, version
   bytes) is still residue in this build. MagicPairing is a v1.5.0
   feature and is **not** in this baseline; no v1.5.0 claim is made.

Per-model stock differences are never normalised away: each model
builds from its own image, spans and native forms (e.g. S705's
popup function is 124 B with an S705-only cache value; S865's is
116 B).

## Measured results (2026-12-13, Task Y)

| Build | Promoted placed | Promoted source | Residue | Residue chunks | Byte-identical |
|---|---|---|---|---|---|
| S865 stock | 988 of 999 ledger functions (11 contained) | 306,700 B / 1,691,648 B = **18.130 %** | 1,384,948 B = 81.870 % | 668 | **yes** (SHA-256 `cc95be57…`) |
| S865 ULTRA v1.4.x | 992 (native gate adds one placed span) | 307,000 B = **18.148 %** | 1,384,648 B = 81.852 % | 671 | **yes** (`a6e196e5…`) |
| S705 stock | 4 | 392 B / 1,658,880 B = **0.024 %** | 1,658,488 B = 99.976 % | 4 | **yes** (`540a8375…`) |
| S705 ULTRA v1.4.x | 4 | 308 B = **0.019 %** | 1,658,572 B = 99.981 % | 4 | **yes** (`c6030816…`) |

SHA-256 prefixes are of the built segment, verified equal to the
baseline image's CM4 segment slice (raw offset `0xA8000`) in each
case. Reproduce with:

```bash
python3 decomp/tools/build_segment.py --model 865 --baseline stock
python3 decomp/tools/build_segment.py --model 865 --baseline ultra
python3 decomp/tools/build_segment.py --model 705 --baseline stock
python3 decomp/tools/build_segment.py --model 705 --baseline ultra
# Gate 2 (Task W) + Gate R repackage:
python3 decomp/tools/build_segment.py --model 865 --baseline ultra150
python3 decomp/tools/build_segment.py --model 705 --baseline ultra150
set -a; . ./fota-keys.env; set +a
python3 decomp/tools/repack_gate2.py --model 865
python3 decomp/tools/repack_gate2.py --model 705
```

Each run writes `build/segment/<model>-<baseline>/` (generated
linker script, residue blobs, objects, ELF, `segment.bin`,
`link-map.txt`, `report.json`).

## Task W — Gate 2 (ULTRA v1.5.0), provenance, repackage, boot

`--baseline ultra150` assembles the segment **from the stock image**
(residue and promoted forms are stock bytes) and applies the ULTRA
v1.5.0 delta as a declared layer of the build, in this order: the
three §2.5 code patches in native form (as in the v1.4.x build);
the MagicPairing module compiled from its C source
(`scripts/magicpairing/build_magicpairing.py: build_module`, Arm
GCC 15.2.1) placed at its slot; its six branch hooks and three
pointer patches written by the proven branch encoder
(`apply_patches`); and the BT-name rodata port. Before any delta
site is written, the build asserts the bytes under it are still the
stock bytes — the delta layer never masks a build error underneath.
The module is placed in its patch form (fixed slot, hooks): the
native-integration spec's placement freedom and trampoline
retirement are M5 steps (§"What M5 still needs" below), and this
build is the segment-scale host they land in.

**Verdict (both models): Gate 2 PASS.** Every diff against the
shipped ULTRA v1.5.0 segment falls inside the characterised
MagicPairing envelope — the same classification
`scripts/ultra/build_ultra.py --verify-against` applies:

| Build | Built segment SHA-256 | Shipped v1.5.0 SHA-256 | Diff bytes in module envelope | At hook sites | Outside envelope |
|---|---|---|---|---|---|
| S865 ultra150 | `029b5ef9…` | `3b9599af…` | 4,114 B | 21 B / 11 ranges | **0** |
| S705 ultra150 | `fc9e61da…` | `9ee2c4ef…` | 4,112 B | 19 B / 9 ranges | **0** |

The module-envelope bytes are the characterised differences of the
from-source module: compiler near-match residuals plus the F3/F5
fixes and the P1–P6 any-device implementation, each documented in
`docs/icloud-connect-analysis.md`. Hook-site bytes differ only
because branch encodings name our module's symbol addresses. The
stock→v1.5.0 delta the layer reproduces is exactly the catalogue's:
143 ranges / 8,010 B (865), 136 ranges / 8,018 B (705) — module,
hooks, pointers, the three code patches, the name rodata; nothing
else exists to reproduce.

**Provenance accounting.** Every build now reports a per-byte
provenance partition (residue / promoted source / native-form
source / module C source / delta sites) that is asserted to cover
the segment exactly — zero gaps, zero overlaps:

| Build | Residue | Source | Native source | Module (C) | Delta sites |
|---|---|---|---|---|---|
| S865 ultra150 | 1,377,798 B (81.441 %) | 305,438 B | 300 B | 8,064 B | 48 B |
| S705 ultra150 | 1,650,460 B (99.492 %) | — | 308 B | 8,064 B | 48 B |

(1,262 B of S865 promoted source sits under the module slot — the
stock AT-handler stubs the module was carved over — and is
accounted as module bytes in the final image.)

**Gate R — repackage + boot** (`tools/repack_gate2.py`). The Gate-2
segment replaces the CM4 slice of the verified stock package;
`build_ultra.py`'s NVDM name/version port and ROFS port (assets
from the shipped v1.5.0 package) complete the image; `pack()`
recomputes the header and mover SHA-256s. Verified for both
models: pack/unpack round-trip exact (unpack asserts header SHA
and mover hashes), CM4 slice byte-identical to the Gate-2 segment
build, DSP0/NVDM/ROFS slices byte-identical to the shipped v1.5.0
package's. Packages (local build output only):
S865 `f91a24a5…` (1,613,312 B), S705 `726a3002…` (1,591,552 B),
tag `….ULTRA.v1.5.0`. Booted in the integrated emulator, both
packages produce boot traces **identical in full** (every reported
field, including the MMIO sequence) to the shipped v1.5.0
packages': S865 26,233,745 instructions / 60,524,623 cycles to the
established peripheral-wall lockup at the same PC and fault;
S705 1,058,009 instructions / 1,789,000 cycles to the same lockup
state (its boot path leaves the modelled region earlier — the
shipped package does exactly the same).

**Residue burn-down (the decomp programme's headline number).**
S865: 1,377,798 B of the segment (81.441 %) is still residue;
999 functions are byte-identical source (988 placed + 11 contained
alternates), 10,638 census entries remain at identified/bounded
(≈1,244 confirmed real functions among them, per `COVERAGE.md`'s
counting method). S705: 1,650,460 B (99.492 %) residue, 4 functions
promoted, no census yet — a census run against the S705 image is
the prerequisite, and the machinery above accepts it unchanged.

**What M5 still needs** (per
`ultra-native/magicpairing-native-integration.md` §4, unchanged by
this build): the six branch-site containing functions promoted to
editable tier; conversion of the seven hook/pointer sites to
ordinary source constructs and retirement of the two trampolines;
the §3 ATCI restore executed (stock AT+ENVDM/AT+EVIB handlers back
in the tree, table entries repointed); module placement freedom
(the fixed 0x1F80 slot retires); the Unicorn harness battery run
against the natively-built module; and the CI firmware job pointed
at the native build. Gate 2's result is what makes those steps
auditable: each one must keep the whole-segment diff confined to
its declared list.

## What this proves, and what it does not

Proven: the whole-segment link machinery — generated placement,
residue carriage, external binding, native-form swap — round-trips
byte-identical on both models and both baselines. A deliberate
change to any promoted function now has a build that confines its
diff to that function's span (plus mechanical consequences), which
is the M3 founding property.

Not proven / not claimed:

- **Coverage is 18.1 % (S865) and 0.024 % (S705).** The rest is
  residue: byte-exact, but not editable source. M3's machinery is
  done; M1 coverage is the long pole, exactly as the plan says.
- **Repack is wired for the Gate-2 build only** (Task W, above):
  Gate R runs on the ultra150 segment through `build_ultra.py`'s
  machinery and the package boot-verifies. The stock/v1.4.x segment
  builds do not need it (they are byte-identical to already-shipped
  segments), and NVDM/ROFS are still *ported* by that machinery,
  not yet *assembled from source* (plan M4). Flashing stays gated
  by the standing safety rule regardless.
- **Other segments are untouched.** DSP0 (carried through
  byte-identical by design), NVDM defaults and ROFS (plan M4) are
  not assembled here.
- **MagicPairing is in the segment build in patch form** (fixed
  slot + hooks, Task W). Its *native* landing — ordinary source
  unit, trampolines retired, ATCI handlers restored — remains M5
  work on top of this machinery, per the checklist above.
- **S705 has no census, ledger or tranche pipeline.** Its 0.024 %
  is four hand-promoted functions. A census run against the S705
  image is the prerequisite for S705 coverage work; the machinery
  above already accepts it unchanged.

## Task AD — the source build of record (2026-12-13)

The maintainer inspected the repo and called out that the ULTRA
port still ran as hardcoded byte patches (`build_ultra.py`'s
`patch_code_sites` writing into a raw image, and this build's own
post-link "delta layer" doing the same for MagicPairing). Task AD
removes every patch step from the build. The sections above are the
historical record of Tasks Y/W; where they describe the delta
layer or `scripts/ultra/build_ultra.py` as a build component, this
section supersedes them.

**How the v1.5.0 segment is built now** (one paragraph, verifiable
from `tools/build_segment.py`): the segment is produced by a single
link. Inputs are the promoted byte-identical source forms, the
residue (stock bytes for not-yet-promoted spans, generated
`.incbin` sections), the three code patches as the native source
forms in `src/ultra/<model>/native/` selected by profile, the
BT-name rodata from the tree source file `src/ultra/bt_name.S`,
and the MagicPairing module compiled in-build from its C sources
(`src/magicpairing/magicpairing.c`, `siv_crypto.c`, `trampoline.S`;
GCC 15.2.1, layout data in `src/magicpairing/targets.json`) and
linked standalone at its slot. The module binary enters the
segment link as a placed `.incbin` section; its symbol table is
imported with `--just-symbols`; the six branch hooks and three
pointer sites are generated assembly sections that reference the
module's symbols by name and are placed at their flash addresses
by the generated linker script, with the residue carve leaving
exactly those spans out. Promoted functions fully inside the
module slot are superseded by the module placement and reported
(`promoted_superseded_by_module`). The DID legacy vendor byte is
the tree data definition `src/ultra/did_legacy_vendor.S`, placed
only under the opt-in `--did-apple-vendor` flag. **No step writes
bytes into a built image** — the former delta layer is deleted,
and `build_ultra.py` / `build_magicpairing.py` / upstream's
builders survive only as oracles (`tools/verify_ultra_oracle.py`,
`tools/verify_magicpairing_oracle.py`, `tools/oracle_upstream/`)
that the source build is diffed against. CI
(`scripts/ci/verify-source-firmware.sh`, Pages workflow) runs this
build's gates plus the oracle checks in their checking role and
produces no packages.

**Gate results after the landing** — see the Task AD report for
the run of record: stock and ULTRA v1.4.x segment builds
byte-identical (hashes in the Task Y table above); Gate 2
(ultra150) diff vs shipped v1.5.0 confined to the MagicPairing
envelope + hook sites, 0 bytes outside; Gate R repackage
(`tools/repack_gate2.py`, a verification harness — its NVDM/ROFS
slices are borrowed from the oracle solely to reproduce the
shipped slices it verifies against; NVDM/ROFS assembly from
source remains M4) round-trips and boot-verifies as in Task W.

**Named exceptions** (bounded, with unblocks — a silent patch
layer would be failure; these are neither silent nor a layer):

1. **Hook sites are placed sections, not call-site edits.** The
   six branch sites' containing functions (AACP dispatch, AACP
   send, AWS RX, BLE adv-encrypt, init caller, L2CAP info-response
   caller) and the `bt_gap_get_link_key` dispatch are still
   unpromoted residue — there is no promoted source file in which
   to write the ordinary call the native-integration spec §2
   prescribes. The sites therefore enter the link as generated
   assembly sections (branch/pointer encodings resolved by the
   linker from the module's symbols). Unblock: promotion tranches
   for those seven containing functions to byte-identical tier,
   then the §2 conversions and trampoline retirement proceed
   exactly as specced.
2. **ATCI entries still name `mp_atci_stub`.** Restoring the stock
   AT+ENVDM/AT+EVIB handlers (the recorded §3 decision) requires
   the module to vacate the slot their bodies lived in —
   placement freedom — which moves the module and breaks Gate 2's
   shipped-envelope confinement by design. The restore is a
   separate gated step after exception 1, not something to smuggle
   into this landing. The two pointer sections are, however, now
   linker-placed source like every other site.
3. **S605 / Max & AB1562 packs have no source build** — see
   `tools/oracle_upstream/README.md` (exceptions E-605, E-MAX).

## Task AG — ultra150 defects fixed, full gate list run (2026-12-13)

The first full gate run of the AD build exposed two ultra150
defects; both are fixed in `tools/build_segment.py`, and exception
1 above is corrected in one particular:

* **One hook site lives inside a promoted function.** The branch
  site at 0x0827B5F0 (`bl mp_write_info_rsp_hi`) falls inside
  `bt_l2cap_signal_handle` (0x0827B32C, promoted byte-PASS) — in
  the shipped layout that site's 4 bytes are the ONLY
  stock→ULTRA diff inside the function's span (the stock
  `bl ext_08281b3c` was replaced in place). A standalone section
  cannot overlap the host span in one link, so the overlap audit
  correctly refused it. The build now realises such in-span sites
  as a **hooked variant of the host source**
  (`realise_in_span_sites`): the site instruction — located
  exactly via the assembler's debug line info — is replaced by
  the branch/pointer to the module symbol in a generated copy of
  the host file, and the variant is byte-verified at build time
  against the stock source's sections outside the site ranges.
  The audit was not weakened; the report records the site as
  `realised: in-span-variant` with its host section. The other
  five branch sites' containers are indeed unpromoted residue
  (exception 1 stands for them).
* **The binding audit ignored `--just-symbols` imports.** The
  undefined-symbol scan rejected `mp_aacp_hook_trampoline` (S705
  surfaced it first; S865 was masked by the defect above): the
  symbol IS defined in the module ELF, which the segment link
  imports with `--just-symbols`. The scan now counts the module
  ELF's defined symbols as definitions.

**Gate results (this run):** stock `cc95be57…` (865) /
`540a8375…` (705) and ultra `a6e196e5…` / `c6030816…`
byte-identical, diff 0; ultra150 Gate 2 PASS on both models —
865: 4,135 diff bytes (4,114 module envelope, 21 at 11 hook
ranges, 0 outside), built `029b5ef9…`; 705: 4,131 (4,112, 19 at
9 ranges, 0 outside), built `fc9e61da…` — both matching the
Task W reference exactly. `--did-apple-vendor` (865): exactly 1
diff byte outside the envelope at 0x0832938D, as designed.
`verify_ultra_native.py` 26/26, `--full` 38/38.
`repack_gate2.py`: packages `f91a24a5…` (865) / `726a3002…`
(705), round-trip exact, all slices verified. The Task AF custom
build (`scripts/build_custom_firmware.py`, its oracle imports
and TS-runner invocation repaired at the AD seam) then produced
the `.CUSTOM.v1` packages with `auditStatus: verified`:
865 `91450cd0…`, 705 `3526544b…`.

## Task AK — the `custom` baseline (independence)

`build_segment.py` gained a fourth baseline, `--baseline
custom`: the ultra150 construction (stock residue, native
forms, compiled MagicPairing module, BT-name source file) with
the shipped ULTRA image never opened — the stock image is the
only firmware input, and the verdict is **stock-confinement**
instead of Gate-2 parity: the report carries the declared
change set (every region placed from non-stock source — 15
regions per model: 4 native-form functions, the module slot, 6
hook sites, 3 pointer sites, the name rodata) and requires
every diff byte vs stock to lie inside it (865: 8,012 B, 705:
8,023 B, 0 outside). Result: the stock-only segment is
**byte-identical to the Gate-2 segment on both models**
(`029b5ef9…` / `fc9e61da…`) — the ULTRA image was only ever the
comparison target for the CM4, never an input. The custom
firmware (`.CUSTOM.v2`, `docs/custom-firmware.md`) ships this
baseline; Gate 2 remains available as a non-gating reference
check.

## Exact remaining gap list

1. S865 residue 1,384,948 B in 668 chunks; largest gaps are the
   unpromoted bulk of the app (10,638 census entries still at
   identified/bounded, of which 1,244 confirmed, 8,275 probable,
   1,119 heuristic — the probable/heuristic tiers are mostly not
   distinct functions, see `COVERAGE.md` counting method).
2. Tranche RESIST classes from Task Y (staging reports in
   `build/pipeline/tranche-y/`): uncorroborated entries (probable
   tier, no Ghidra function) 527; structural extent below census
   size (census extent absorbs neighbours/data) 158; no return path
   decoded 35; unaccounted gaps 21; jump-table sizing 4;
   byte-compare FAIL 3 (GNU-as encoding choices vs ARM Compiler).
   Each class needs its own route; none was forced.
3. Census misses: the 13 neighbouring functions the held tranche
   trimmed against (e.g. `0x082927A0`, which carries the
   `bt_avrcp_partner_set_rho_data` name string) are Ghidra functions
   absent from the census, so the pipeline cannot verdict them.
   They stay residue until a census revision admits them.
4. `nvdm_cksum_section` (66 B) is semantic-only; excluded from
   placement.
5. 11 contained alternate leaf entries are placed via their
   containing spans only.
6. S705: everything except 392 B (stock) is residue; no census.
7. Repack/Gate R wiring, NVDM/ROFS assemblers (M4), MagicPairing
   native landing (M5), DSP edit path (M6/M8) — plan milestones,
   unchanged by this build.
