# RESULTS-FG2 — S865 cleanup landed: tree-wide rename + restructure

Task FG2, 2026-12-18/19. Executes Task FG's approved rename map
(`decomp/cleanup/rename-map-s865.json`) + structure plan
(`decomp/cleanup/structure-plan.md`) in the fork working tree.
Discipline: ponytail ultra (no structure beyond the plan), superpowers
checking (every proof below is fresh, this run), caveman reporting.

## 1. What moved

- **4,649 files moved with `git mv`** (history follows): `src/unassigned/`
  is dissolved. Placement is the plan §2 rule mechanised: a file goes to
  its `modules.json` attribution dir (`bt/lc`, `bt/dm2l/<sub>`,
  `startup`, `nvdm`); attribution `unassigned` goes to
  `src/app/<band>` (band = address >> 16, 27 band dirs). The 28
  whole-band `cluster_*.S` files moved to `src/app/` unchanged in name.
  Final tree: app/ 4,487 files, bt/ 170, boot/ 65, startup/ 12, data/ 36,
  nvdm/ 1, magicpairing/ 8, reference/ 25, ultra/ 31, include/ 6.
  `src/bt/dm2l/` gained the seven `<sub>` dirs of the plan layout; the
  submodule `.S` anchors (dm2l_command.S, ll.S, lm.S, …) stay flat —
  they are the submodule files, named for their submodule.
- **785 C symbol renames** inside the moved/kept files (word-boundary,
  definition + header + self-references; `ext_<addr>` callee
  declarations never touched). **821 `.S` files edited**: the
  `func_<addr>` label + `.text.func_<addr>` section of every map record
  renamed to its final symbol (labels/section names emit no bytes —
  proven by §3a). `modules.json` updated to match (symbols + the
  cluster file paths).
- **Ledgers**: every `c_conversion.source` in all three model ledgers
  rewritten to the new paths (S865 843, S705 1,888, S605 1,910 updates);
  the plan's ledger `symbol` field added — S865: 826 records (all 821
  map records + the 5 completions of §2); S705/S605 records gained a
  symbol field only where their own cited file defines that symbol
  (3 records — see §4). S865 ledger row-level `source` (the `.S` paths)
  updated for the moved clusters. Closing sweep over all four ledgers:
  **0 unresolved source paths; every `symbol` field is defined in the
  file its record cites.**
- **Reference tier**: per plan, `src/reference/` does not move. 9 map
  entries cite it; only one file actually defined a placeholder symbol
  (`fn_0833d9d2` → `field32_store_off0x10__0833d9d2`, renamed in place).
  For all 9 the ledger `symbol` field records the file's actual final
  symbol.
- **`decomp/Makefile`** landed (plan §3 thin wrapper): `segment-865/
  705/605`, `custom`, `harness`, `verify`. Smoke-tested end to end:
  `make harness` rebuilds all three segments and runs the battery —
  279 [PASS], 3× "RESULT: all checks passed", rc 0.
- **`cwork/tools/stage_ek.py`** patched: future EK/EO staging writes to
  the FG2 placement dir (modules.json attribution, else `app/<band>`)
  instead of the dissolved `src/unassigned/`; the staged header's
  Module line follows the placement.
- **FG miss fixed**: `scripts/build_custom_firmware.py` still passed
  `--linkkey-counter` to the MagicPairing harness, whose CLI only
  accepts `--swipe-volume-memory` (FG's (S) rename updated the harness
  and the tree but missed this caller; FG's own proof ran the harness
  directly, never the package build). Fixed to `--swipe-volume-memory`;
  the argument list is exactly the one proven in §3b.

## 2. Where the map met the tree (defects + completions)

1. **Fragment-on-unit records (13)**. Thirteen map records are
   fragments whose staged C source is an enclosing unit's file (e.g.
   record 0x081ca190 cites the file defining `func_081ca180`). The map
   proposes the *fragment's* name (`scatter_zero`, `app_fn_08221b84`, …)
   — correct for the record's own `.S` section (its stock bytes are a
   genuine separate section, byte-PASS in the build), wrong for the
   unit's C symbol. Resolution, applied uniformly: **the C side follows
   the unit** (ledger symbol + file symbol + filename = the unit's
   final name; twin staged forms of one unit get the same symbol, the
   fragment-cited twin's filename takes an `_alt` suffix on collision),
   **the `.S`/modules side keeps each record's own proposed name**.
   Units: 0x081ca180, 0x08221b50, 0x082709d4, 0x0827522c, 0x08275298,
   0x08275ff8, 0x0828a3dc, 0x08291764, 0x082d447c, 0x082d5528,
   0x0831bbaa.
2. **Map completions (5)**. 0x082016fc was excluded from FG's map only
   because its ledger form field wrongly read `asm` at map time (the
   FE/FG recount artefact); it is renamed by the map's own method
   (names.json name + address suffix). Four unit records the map never
   listed (0x082709d4, 0x08275298, 0x0828a3dc, 0x082d447c — each cited
   only via a fragment record) got systematic names by the same method
   (`app_fn_<addr>`; no names.json name exists for them).
3. **Map `current_symbol` is unreliable** ('of', 'Original',
   'conversion' artefacts of names.json). The executor parsed each
   file's actually-defined symbol (comment-stripped) instead of
   trusting the map; two reference-tier proposals were worse than the
   names the files already carried and were not applied
   (0x0826b9d4 keeps `read_pair__0826b9d4`, 0x082d55d0 keeps
   `pair_compute__082d55d0`).
4. **Four ledger paths** carried a bogus `decomp/` prefix
   (0x08202988, 0x082824b0, 0x082b7028, 0x082df6c8); normalised during
   resolution and written back corrected.
5. **Plan §3's Makefile toolchain paths** (`../../airreps/decomp-tools/
   …`) are wrong for this repo layout; corrected to
   `../../decomp-tools/…` (the sibling toolchain dir). Only the path
   root changed; the wrapper design is the plan's.
6. **25 uncited `_s605` variant files** (stale alternate forms; the
   cited S605 form for those addresses is a different file) were placed
   by the same address rule, filenames unchanged, as the plan's
   placement is tree-wide.

## 3. Proofs (all fresh, this run)

### (a) Segment byte-compare, before/after the rename — IDENTICAL

Baselines captured on the pre-rename tree; rebuilt after the rename
(`build_segment.py --model <m> --baseline custom`, confinement PASS
×3). The link map of the rebuilt 865 segment references the new symbols
(e.g. `scan_loop__081cb184` ×4, `func_082016fc` ×0):

| model | segment.bin | module.bin |
|---|---|---|
| 865 | `3996c307f25244d3…` | `c6ad51bcf2050196…` |
| 705 | `c34efeb20466718c…` | `738135ca76cc1adb…` |
| 605 | `e34ddece8c44ddc0…` | `8de322be61260894…` |

Full hashes equal the baselines byte for byte on all six files. No
loaded byte differs; the rename touched only symbol names in
non-loaded metadata (section names, symtab, link map).

### (b) MagicPairing harness — 93/93 × 3 models

`unicorn_harness.py --expect-deletekeys fixed --expect-f5 fixed
--anydevice --case-sounds --swipe-volume-memory` (the fixed flag):
865/705/605 each 93 [PASS], 0 [FAIL], "RESULT: all checks passed".
Repeated via `make harness`: 279 [PASS] total.

### (c) Cross-era runner sample — verdicts identical to ledger proofs

Method: `verify_ej`'s own module chain (it loads verify_ec→verify_dz
via importlib — a plain `import verify_dz` is a *different instance*
without the era registries; the first sample attempt used it and is
superseded by this one), with `verify_dn.build_cand` redirected to
compile each record's ledger-cited **renamed** source under its ledger
**`symbol`** field — the plan's resolution path, no shim. All runs:
std PASS, gen 148 compared / 0 fail, gen2 96 / 0 fail.

| record | era | bespoke | blocks | ledger claim |
|---|---|---|---|---|
| 0x081d20bc | CQ | — | 9/9 | CQ machinery PASS, full coverage |
| 0x081f0f90 | EJ | 62 / 0 fail | 74/74 | EJ hand-steering promotion |
| 0x08272e54 | FA | 114 / 0 fail | 159/159 | FA 159/159 |
| 0x082eea78 | dead-arm (FB) | 0 / 0 fail | 37/41 | dead-arm gate; the 4 uncovered are exactly the proven-dead blocks 0x082eeb8c, 0x082eebd8, 0x082eed8a, 0x082eedea |
| 0x0826d180 | INDIRECT_CALL (FC) | 20 / 0 fail | 94/95 | FC: promoted at 94/95, sole uncovered = proven-dead 0x0826d5e6 — reproduced exactly |
| 0x081cb184 | C-byte | byte gate: gcc13@-Os VMA bytes **byte-identical** to stock + semantic PASS 128/128 | — | byte-identical at 6 compiler/opt pairs (spot-rechecked at gcc13@-Os) |

### (d) The 11 dual-model files — re-gated on both models (22/22 PASS)

Each shared file's records were re-gated per model with the ae2
differential core (128 seeded cases, era parameters: leaf extraction
and returns-value from the winning batch record), and the EK/EO
ladders were re-run end-to-end over the winning batch records
(original batch for EK; regen batch + regen dispositions for ET/EU
records): EK spot 0x081ccc78 (S705) PASS; regen ladder S705 4/4 PASS,
S605 6/6 PASS, all "confirmed C-semantic".

The re-gate exposed a **pre-existing EK/EU staging defect** (not an
FG2 effect — the citations at git HEAD already had it): for 11
records the staged model-variant file (`fn_<addr>__<addr>_s705.c` /
`_s605.c`) carries the model's proven body, but the model's ledger
cited the *shared* file, which carries the sibling model's body
(different table addresses/codegen). Proof of which file is the
proven source: the variant's body is byte-identical to the winning
batch candidate's body (10/11 checked directly; the 11th,
S605 0x081cc354, carries the EU proof header naming the S605 ladder
run and the regen candidate). **Citations corrected** to the variant
files (S605: 0x081cc354, 0x081ccc78, 0x081ccce0, 0x081d4e88,
0x081d6e64, 0x081d7418, 0x081d7694; S705: 0x081dbac0, 0x081dbae0,
0x081dca88, 0x081e8c0c; the S605 0x081cc354 record's symbol field
corrected to `fn_081cc354` to match). All 11 then re-gated against
their corrected sources: **PASS, 128/128 each** (several with stack
bytes also identical). No form, proof text, or verdict changed — only
the cited path now names the file that was actually proven. The same
scan over all 138 `_s705`/`_s605` variant files found no other
mis-citations (127 variant bodies equal their records' cited bodies).

A first FG2 pass also wrote S865-map symbol fields onto 58 S705/S605
records whose own files define different symbols; self-caught by the
defined-in-file sweep and removed — the final ledgers carry symbol
fields only where the cited file defines the symbol (see §1).

### (e) Host test suite — not triggered, with evidence

The rename touches nothing the host build reads: the only
`decomp/src/…` references in host code and scripts are
`decomp/src/data/…` and `decomp/src/magicpairing/…`
(`scripts/build_custom_firmware.py`); neither directory moved or
changed (git status clean for both). Host TS has no decomp path
references. Per the obligation's own condition, `npm test` was not
required; the grep evidence above is the basis.

## 4. Commit slicing for the parent

The working tree diff is coherent in four slices (FH's unrelated
cwork dirt — `adjudication-dz.json`, `cwork/dp/*` — is not FG2's):
1. `decomp/src/` renames + symbol edits + `modules.json` (the 4,649
   git-mv moves; 3,838 R + 811 RM in git's accounting).
2. `decomp/ledger.json`, `ledger-s705.json`, `ledger-s605.json`
   (path rewrites, symbol fields, the 11 citation corrections).
3. `decomp/Makefile`, `decomp/cwork/tools/stage_ek.py`,
   `scripts/build_custom_firmware.py` (flag fix).
4. This RESULTS file.

## 5. What remains of cleanup

- **S705/S605 rename maps** when their ports close (per-model gate):
  their files are placed in the new layout but keep `fn_<addr>`
  symbols and filenames by design; FG's map covered S865 only.
- A small residue of S865-ledger records outside the approved map's
  population (out-of-subset/unit rows, e.g. 0x081ca42e, 0x081ca44e,
  0x08252600) moved directory-only and keep `func_<addr>` symbols —
  they were never in the map's scope.
- `decomp/tools/restructure.py` still describes the pre-FG2 layout
  (historical DZ-era generator; left as-is, superseded by this
  restructure). `names.json` and `modules.json`'s decompiled_views
  keep historical names as evidence, per plan.
- Task FH was running concurrently throughout; no FH-staged files
  appeared under `src/` during FG2 (its work stayed in cwork), and
  nothing of FH's was swept into the FG2 staging.
