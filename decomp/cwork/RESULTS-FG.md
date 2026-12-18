# RESULTS-FG — S865 cleanup phase, part 1 (2026-12-18)

Inventory, evidence-based rename map, structure + Makefile
design, and the (S) stem-swipe volume-memory field rename.
Design + one self-contained rename only; the tree-wide rename
is FG2, after the maintainer reviews the map.

## 1. Inventory (fresh counts, this run)

- `decomp/src/`: 4,842 files. `unassigned/` holds 4,623 of them
  (all models' conversions in one flat directory — the thing the
  cleanup exists to fix). Hand-written/organised areas already
  exist and stay: boot/ 65, bt/ 43, magicpairing/ 8, data/ 36,
  ultra/ 31, reference/ 25, startup/ 3, include/ 6, nvdm/ 1.
- S865 programme subset (ledger.json, tier
  `byte-identical-recompiled`): 999 rows — **821 in C**
  (286 C-byte + 535 C-semantic) in **819 unique source files**
  (one file carries two functions), 178 asm. Plus 5
  out-of-census C-semantic records outside the subset.
- The src tree is SHARED across models; models are kept apart
  by ledger, not by directory. Unique ledger-cited sources:
  S865 826, S705 1,888, S605 1,910, boot-region 53. Overlaps
  (one file serving two models' ledgers): S865∩S605 = 1 file
  (`field32_load_off0x50__081cc354.c`, same address both models),
  S705∩S605 = 10 files, S865∩S705 = 0. Model-divergent forms
  already carry `_s705`/`_s605` suffixes. Any S865 rename of a
  shared file must re-run the other model's gates — 11 files.
- Build path today: `scripts/build_custom_firmware.py` →
  `decomp/tools/build_segment.py --baseline custom`; link map
  generated from the ledgers; residue is generated output,
  never source. Proof headers in the sources and the ledgers'
  `proof` fields reference `verify_ej.py` / the EK ladder and
  source paths — the coupling FG2 must preserve (§4 of
  structure-plan.md).

## 2. Rename map (decomp/cleanup/rename-map-s865.md + .json)

All 821 S865 C conversions, grouped by subsystem (modules.json
attribution), each with current symbol, proposed name, and a
one-line evidence basis. Coverage, honestly:

| class | count | meaning |
|---|---|---|
| evidence | 36 (4%) | an established name exists (names.json known/evidence confidence) |
| pattern | 433 (53%) | names.json instruction-pattern name — descriptive of behaviour, not an identity |
| systematic | 352 (43%) | no honest name exists — subsystem prefix + address (`lc_fn_082xxxxx`, `app_fn_…`) |

That split IS the finding: for most of the tree the evidence
supports a pattern description or nothing, and the map says so
per record instead of inventing identities. Collisions were
disambiguated with address suffixes in the map itself.

## 3. Structure + Makefile design (decomp/cleanup/structure-plan.md)

- Keep `decomp/src/` as root; `unassigned/` dissolves into
  `bt/lc`, `bt/dm2l/<sub>` and `app/` (address-band groups) per
  modules.json attribution; organised areas unchanged;
  `reference/` stays unshipped; ledgers/names/cwork stay put as
  reachable evidence, outside the shipped tree.
- Makefile = a thin wrapper over build_segment.py /
  build_custom_firmware.py + the harness battery. A pure-make
  link was considered and rejected: the link map is
  ledger-generated, a second link implementation would be a
  second thing to keep in proof-sync.
- Proof-chain options costed in the plan: symbol aliases
  (rejected — fn_ names would persist in objects), runner
  updates via the map, and the recommended combination: a
  `symbol` field written into each ledger record at FG2 time,
  runners resolving symbol+source from the ledger. FG2's proof
  obligations are listed there (segment byte-compare x3,
  harness 93/93 x3, cross-era runner sample, `git mv`).

## 4. The (S) field rename — DONE, proven

Owed since catalogue §15.4: our port of the ULTRA v1.7.0 (S)
mechanism still labelled it a link-key record counter/checksum
(the §14.4 misreading). §15.4 proved from upstream's own source
that the hooked functions are the per-host **volume-level**
record read + level-default getter, and the two state bytes are
a remembered stem-swipe level + host tag. Renamed, mechanically,
in `decomp/src/magicpairing/` only for the (S) mechanism — the
genuine BT link-key code (`mp_kdf3_link_key`, `lk_cache`,
`mp_gap_get_link_key`) keeps its names, because those ARE link
keys:

- Fields: `lk_use_counter` → `swipe_level_stored` (level + 1;
  0 = none tracked), `lk_addr_checksum` → `swipe_host_tag`.
- Functions: `mp_lk_addr_hash` → `mp_swipe_host_tag`,
  `mp_lk_tracked_state` → `mp_swipe_tracked_state`,
  `mp_lk_read_hook` → `mp_swipe_read_hook`,
  `mp_lk_getter_hook` → `mp_swipe_getter_hook`; trampolines
  `mp_lk_*_trampoline` → `mp_swipe_*_trampoline`.
- Targets header: `ADDR_ORIG_LK_*` → `ADDR_ORIG_VOL_*`,
  `ADDR_LK_GATE_*` → `ADDR_VOL_GATE_*`, `ADDR_LK_COUNT_BYTE` →
  `ADDR_VOL_LEVEL_MAX`; `fw_orig_lk_*` → `fw_orig_vol_*`,
  `fw_lk_gate_*` → `fw_vol_gate_*`, `fw_lk_count_byte` →
  `fw_vol_level_max`. `targets.json` link_order/branch symbols
  updated in place.
- Comments rewritten to the §15.4 semantics in magicpairing.c
  (state fields + section header) and airoha_targets.h.
- Referencing code kept consistent (required for the proof to
  run at all): the harness battery
  (`scripts/magicpairing/unicorn_harness.py` — test renamed
  `test_swipe_volume_memory`, flag `--linkkey-counter` →
  `--swipe-volume-memory`, stub/attr names, check labels) and
  the package-audit labels in
  `scripts/build_custom_firmware.py` (feature list + the
  mechanism description string now read "(S) stem-swipe volume
  memory (§15.4; §14.4 as corrected)"). The historical catalogue
  (§14.4/§15) was NOT rewritten — it is the record of what was
  believed when, and §15.4 already carries the correction.
  scripts/magicpairing/*.c is upstream's shipped-form copy, a
  different file, untouched.

**Proof (fresh, this run, before vs after):**
- Baseline before the rename: segment build (865, custom)
  confinement PASS; harness **93 PASS / 0 FAIL**; module.bin
  SHA-256 `c6ad51bcf2050196…`.
- After the rename: build_segment custom for 865/705/605 all
  confinement PASS; **S865 module.bin byte-identical**
  (`c6ad51bcf2050196…` — symbol names and comments do not reach
  the linked bytes; link order preserved in targets.json);
  harness battery **93/93 PASS on each of 865, 705, 605** with
  the new flag; the before/after PASS lists differ only in the
  renamed check labels of the (S) group.
- Name scrub: no maintainer personal name in any touched file.
- Not run: the full `build_custom_firmware.py` package build
  (rebuilds all FOTA packages + boot traces) — the gates that
  touch this module (segment confinement x3, harness x3,
  module byte-identity) are the ones run; the package build is
  the parent's integration step.

## 5. FG2 work list (exact)

1. Maintainer reviews rename-map-s865.md (slices by subsystem).
2. FG2 rename script consumes rename-map-s865.json: `git mv`
   files into the §2 layout, rename symbols in sources +
   proof headers, write `symbol` into each ledger
   `c_conversion` record and update `source` paths (all three
   model ledgers where a shared file moves).
3. Runner updates per structure-plan §4 (ledger-symbol
   resolution in verify_ej / verify_ek / verify_band /
   pipeline + the cited carriers' derivation sites).
4. Create decomp/Makefile (§3 of the plan).
5. Proof set: segment byte-compare x3 models, harness 93/93
   x3, cross-era cited-runner sample, then commit.

Skipped by design (ponytail): no tree rename in FG (review
first), no pure-make linker, no S705/S605 rename maps (their
cleanups start when their ports close, per the per-model gate).
