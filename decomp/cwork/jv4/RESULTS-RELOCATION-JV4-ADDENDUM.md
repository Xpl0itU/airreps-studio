# RESULTS-RELOCATION-JV4-ADDENDUM — Task JV4 Phase 3d: twin-strip extension to OA rescue entries; 0x0828be94 placed; artefact A joint segment rebuilt

Branch jv4, worktree ~/workspace/airreps/jv4-wt. Guard logic,
allowlist logic and recipes logic untouched; recipes files and
ledger.json untouched; no package built; nothing flashed.

## 1. The fix (decomp/tools/build_segment.py, +60 lines)

Phase 3c §3 named the blocker: 0x0828be94 cleared its relocated
gate (json recipe, cave 0x8340ab2, cave_len 70) but was refused
at the joint build — its C twin
hfp_channel_clear__0828be94 in app/cluster_08288000.S is not
stripped for OA entries, so the link saw the symbol twice.
be94 is the only one of the 54 rescue records with a byte-PASS
C twin in the promoted set (verified against promoted_865()).

Three OA-scoped pieces, all inert when --oa-rescue is off:

1. **Twin record + strip (the tasked fix).** In the OA block,
   oa_twins is built exactly as rust_twins is for in-span
   entries: for each placed OA record, the (file, section) of
   its byte-PASS promoted C entry, where one exists. At the
   JV3 twin-strip stage, an OA text row (keyed on its oa_entry
   stock address, since the row sits at its cave) adds its
   twin's section to twin_strip, so the shared cluster object
   is stripped of the twin section + symbol with the same
   objcopy mechanism.
2. **Twin supersede (found necessary, same treatment as the
   in-span route).** On the in-span route the Rust entry
   REPLACES the twin's promoted entry; on the OA route the
   twin entry stayed live, so it (a) won the overlap audit
   over the 4-byte thunk at the same address and (b) referenced
   the stripped section name, which the OA object's identically
   named section then satisfied at the stock address. The OA
   block now drops the twin's promoted entry on an exact
   (file, section) match (a live Rust entry at the same
   address is never matched); the thunk row takes its place
   and the rest of its span falls to residue — byte-identical,
   the twin is byte-PASS.
3. **Thunk vs census-span containment (found necessary).**
   0x0828be94's stock entry lies inside the census span
   (5,912 B) of the in-span Rust port 0x0828b2fc, whose audited
   span (112 B at its standing pin) never reaches it. The
   first overlap audit dropped the thunk as "contained" by
   that census span; the dropped section then orphan-placed
   at link (0x8366fe0, overlapping residue — the first failure
   seen once the duplicate symbol was gone). The audit now
   keeps an OA thunk when its coverer is a Rust entry whose
   audited span does not reach it (Task JU's audited-span
   rule, as in guard A); covered_end is unchanged, so every
   other entry's audit outcome is identical.

Flag-off proof (final code, this run): a build with no Rust/OA
flags reproduces
f920b27bdd8e0cc145253fe722cff72fb917abe042ad99e55c62de328bcdf1af
exactly, confinement PASS (8,714 B inside / 0 outside). The
strip and both companion pieces are inert with no OA entries
in play.

## 2. Rebuild

Rows added: {"entry": "0x0828be94", "cave": "0x8340ab2",
"cave_len": 70} (its Phase 3c assigned cave, assignment.json
recipe_audited 70) —
decomp/tools/jv4/oa-rescue-jv4.json 53 → 54 rows;
decomp/tools/jv4/oa-rescue-jv4-ext.json 54 → 55 rows.

Command: build_segment.py --model 865 --baseline custom
--rust-ports --rust-allowlist
decomp/tools/jv4/inspan-allowlist.json --oa-rescue
decomp/tools/jv4/oa-rescue-jv4.json --jv4-recipes
decomp/cwork/jv4/recipes-final.json. Exit 0.

**New joint segment sha256:
815cd3b5b921d645c70d3e0e6cd1e65bd0a302f478e3cc993e786cbb4c9ac348**
(Phase 3c: 8b69f550…). Artefacts in decomp/cwork/jv4/reloc3d/.

## 3. Gates (all fresh, this run)

- Rescue block: **54 placed / 0 refused**. In-span accounting
  unchanged: **116 placed** (rust_ports report, same as 3c).
- Confinement PASS: 22,300 B diff, all inside the declared
  change set (241 regions), **0 outside**. (3c: 22,228 B;
  +72 B = be94's thunk + cave diff, see below.)
- Segment diff vs the Phase 3c joint segment: **72 B in
  exactly 4 ranges, all inside be94's span + cave** —
  [0x0828be94, 0x0828be98) thunk 4 B, and
  [0x8340ab2, 0x8340af8) cave 68 of 70 B (2 B coincide with
  stock). No range anywhere else: the recipe-vs-standing
  classification is therefore 3c's plus these ranges;
  redone in full (reloc3d/audit.py, 3c's audit adapted):
  **818 ranges / 15,355 B, 0 unclassified** (3c: 815 / 15,283;
  delta +3 ranges / +72 B, exactly be94).
- Thunk confinement: **54/54 PASS** — for every rescue record,
  span bytes beyond the 4 thunk bytes == stock, thunk decodes
  B.W to its assigned cave, cave tail beyond cave_span ==
  stock. New row: thunk at 0x0828be94 decodes to 0x8340ab2.
- Reference audit (rescue scope, reference_site_index):
  **0 bare-interior violations** (reloc3d/audit.json).

## 4. Boot (revert method, reloc3d/attribute.py)

Joint segment: **24,002,696 instructions / +101 vs stock**,
PC 0x4000920 — **identical to Phase 3c's profile; no delta
change.** Attribution: revert-all placed → stock exactly
(delta 0); revert-new-19 → +91 (the Phase 3b trio profile);
revert-trio → +10 (the new-19 contribution); revert-be94 →
+101, i.e. be94 contributes **0** to the boot delta.
**Phase 4 pin stands at 24,002,696 instructions** (this
addendum's segment supersedes Phase 3c's as the pin's artefact,
at the same profile).

## 5. Artefact A final population (restated)

**In-span 116 + relocated 54 = 170 placed.**
(Chartered 216; shortfall 46 = the 47 named in Phase 3c §0
minus be94, now placed: 42 no-cave + 4 blob-overflow remain
refused, named there.)
