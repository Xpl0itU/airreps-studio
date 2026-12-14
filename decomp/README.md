# Decompilation / binary-matching track — AB157x (TigerBuilder)

Goal (the maintainer's rule): reimplement the TB firmware so it can be
modified easily later, and **every compilation must byte-match the
original 100% until the moment we deliberately start modifying code.**
A reimplementation that does not byte-match is not "done" — it is a
documented approximation, and the harness says which kind it is.

## Safety constraints (standing rule — read first)

Real hardware must never be bricked or fried by bad code. For this
track that means, without exception:

1. **Offline only.** Reimplementation work never produces a flashable
   package as a "test", and nothing is ever flashed from this track.
   Analysis and builds run against local files only.
2. **The byte-match harness is the safety gate.** Any future modified
   build must first prove, through `harness.py`, that the
   reimplementation pipeline reproduces the stock firmware
   byte-for-byte. No byte-match proof, no modification work.
3. **Bootloader segment (mover 0) is untouchable** in early
   modification work.
4. Any rebuilt package (later phase) must **recompute the header and
   per-segment SHA-256** and pass Studio's model/chip match and
   dual-bud integrity checks before it is considered well-formed.
5. A **verified stock package is kept as rollback** at all times.
6. Any real-hardware flash requires the maintainer's **explicit
   per-step approval** — no blanket authorisation.
7. All development and testing happens in the emulator / virtual
   device first (see `emulator/`); ANC/PEQ/DSP gains stay within
   documented safe caps (driver overdrive and heating are real damage
   vectors).

## Layout

| Path | What |
|---|---|
| `s865-app-map.md` | Static map of the S865 CM4 app segment: entry, startup/scatter table, identified functions, compiler fingerprint verdict |
| `MODULES.md` | Module map: which original module each restructured function is attributed to, the evidence and the grade (known/evidence/locality/unassigned) |
| `harness.py` | Byte-match harness: extract original bytes → compile candidate → compare, writing verdicts to `build/results/` (generated, gitignored) |
| `src/` | **The source tree of record.** Candidate reimplementations in a module tree (`startup/`, `nvdm/`, `bt/dm2l/`, `bt/lc/`, `unassigned/`, shared headers in `include/`); `src/modules.json` is the manifest the pipeline resolves candidates through — see MODULES.md |
| `src/ultra/` | The ULTRA delta as native source: per model, `stock/` (byte-verified stock forms) and `native/` (ULTRA forms) of the three code-patch functions, plus `bt_name.S` and `did_legacy_vendor.S` data definitions — see `src/ultra/README.md` |
| `src/magicpairing/` | The MagicPairing module's C sources (`magicpairing.c`, `siv_crypto.c`, `trampoline.S`, targets header) + `targets.json` placement data consumed by the segment build |
| `src/data/` | Data ports as build inputs: `nvdm-defaults.json`, `rofs/` (the ULTRA ROFS asset set + manifest), `bootregion-registry.json` (the phys-0 resource registry as records — see `src/boot/`) |
| `src/boot/` | The flash phys [0, 0x14000) boot region as source (Task AU): `boot_*.S` — the first-stage bootloader code extent [0x3000, 0xC4F0), one file per 0x1000 band, functions at tier asm-bytes (recovered bytes as `.byte` rows, disassembly in comments; census `census-bootregion.json`, ledger `ledger-bootregion.json`) — plus `extents.json`, the declared layout (registry / erased / code / erased) the build composes. Reconstruction-only: never a flash target. Dossier: `docs/boot-region-dossier.md` |
| `src/reference/decompiled/` | Ghidra-exported C views (reference only — not build inputs; the pipeline marks ledger rows from their existence, and `tools/verify_c_cleanup.py` gates the cleaned subset) |
| `tools/build_segment.py` | **The build of record**: whole-segment CM4 build from source (stock / ULTRA v1.4.x / ULTRA v1.5.0 profiles) — see segment-build.md |
| `tools/verify_ultra_oracle.py`, `tools/verify_magicpairing_oracle.py`, `tools/oracle_upstream/` | Verification oracles (the former patch builders, demoted 2026-12-13): they reproduce the shipped patch forms so the source build can be diffed against them. **Not build paths** |
| `tools/restructure.py` | The Task Q migration that built the module tree + manifest from the flat layout (one-shot; refuses to re-run) |
| `tools/analyze_s865.py` | Capstone analysis of the app segment (reset path, helpers, checksum + CRC identification, boundary scan) |
| `tools/test_checksum_semantics.py` | Semantic ground-truth test: host-compiled C vs every real NVDM record in the image |
| `tools/bootregion_parse.py`, `tools/bootregion_recover.py` | Boot-region evidence side (not build paths): intake of the maintainer's phys-[0, 0x14000) capture (undoes the Studio dumper's frame defect, parses the registry) and hole recovery (211 of the 320 dumper-lost bytes proven; 109 enumerated with candidate sets) |
| `tools/bootregion_census.py`, `tools/bootregion_gen.py`, `tools/bootregion_build.py` | Boot-region source side: census → source generator (`src/boot/`, the registry asset, the ledger) → **the build of record for the region** (assembles the .S bands, emits the registry from the asset, composes exactly 0x14000 bytes; `--verify` gates byte-identity against the recovered reconstruction). The build reads no capture/corpus file |
| `ledger.json`, `names.json`, `census-s865.json` | Data of record: promotion ledger, name registry, S865 census. `census-s865.json` is consumed by the pipeline/build tools; do not hand-edit |
| `ledger-bootregion.json`, `census-bootregion.json` | The boot region's ledger and census (same schemas as the app segment's, kept separate: different evidence basis — a hardware capture with 109 not-uniquely-determined bytes, enumerated per function in the ledger) |
| `ledger-s605.json`, `census-s605.json` | The S605 CM4 app segment's ledger and census (same schemas as the S865 pair, kept per-model; produced by `tools/census_s605.py`, which shares census.py's traversal engine and validates it by reproducing `census-s865.json` exactly before writing) |
| `ledger-s705.json`, `census-s705.json` | The S705 CM4 app segment's ledger and census (same schemas as the S865 pair, kept per-model; produced by `tools/census_s705.py`, which shares census.py's traversal engine and validates it by reproducing `census-s865.json` exactly before writing) |
| `build/` | All generated output (segment builds, harness results, staging) — gitignored, never committed. There is no tracked `results/` directory anymore (removed 2026-12-13, Task AD) |

## Toolchain (as installed 2026-12-12)

| Tool | Version | Source |
|---|---|---|
| arm-none-eabi-gcc / objdump | 13.2.1 (15:13.2.rel1-2) | system package |
| Python + capstone | 3.12.3 / 5.0.7 | system / pip |
| OpenJDK (for Ghidra) | 21.0.13 | apt |
| Ghidra | 11.4.2 | download staged in `~/workspace/airreps/decomp-tools/` (outside the repo); capstone mapping was sufficient for the first pass, Ghidra is for later deep dives |

Note: `/tmp` on this machine is a 512 MB tmpfs — set `TMPDIR` to a
home-disk directory for large tool work.

## Method

1. **Ground truth first.** Targets are chosen where an independent
   check exists: builder-script patch records (known stock bytes),
   the builder-cited NVDM checksum address, the CRC-8 whose table and
   semantics Studio already implements.
2. **Extract → compile → compare.** `harness.py` pulls the original
   bytes straight from the verified plaintext image, compiles the
   candidate with `arm-none-eabi-gcc`
   (`-mcpu=cortex-m4 -mthumb -mfloat-abi=soft`, all of
   `-Os/-O2/-O1/-O0` for C), and reports MATCH or the exact differing
   offsets.
3. **Two acceptance levels.**
   - *Byte-exact* — required for the modification gate. Assembly
     reimplementation is the reliable route for small leaf functions
     (the original toolchain is ARM Compiler; GCC's C code generation
     does not reproduce it — see `s865-app-map.md`).
   - *Semantic* — C reimplementations that differ in bytes must pass
     a ground-truth behavioural test (e.g. all 320 NVDM records)
     before they count as understood.

## Current status (2026-12-12)

| Target | Kind | Byte result | Semantic result |
|---|---|---|---|
| `scatter_copy` @ `0x081CA180` (16 B) | asm (`src/scatter_copy.S`) | **PASS — byte-identical** | — |
| `scatter_copy` (same) | C, register-pinned | FAIL (first diff +0x2 at `-Os`; loop body converges, frame/branch shape differs) | equivalent by construction |
| `nvdm_cksum_section` @ `0x081E64C0` (0x42 B) | C | FAIL (first diff +0x0 at all opt levels; GCC emits a tighter 38 B loop vs the original's 66 B) | **PASS — 320/320 NVDM records** vs stored checksums and the builder's Python ground truth |

Compiler verdict (detail in `s865-app-map.md`): the CM4 app is an
**ARM Compiler (armcc/armclang)** build. Full byte-matching from C
would need that toolchain; the working strategy is asm-exact for
small leaf functions plus semantically-verified C for comprehension,
with the harness gating everything.

## Running

```bash
python3 decomp/harness.py                 # all targets, all opt levels
python3 decomp/tools/test_checksum_semantics.py
python3 decomp/tools/analyze_s865.py      # regenerate the analysis dump
```
