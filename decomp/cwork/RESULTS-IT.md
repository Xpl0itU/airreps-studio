# RESULTS-IT — Task IT: clean-name migration (registry, chain resolution, pilot)

Date: 2026-12-28. Scope: S865 converted population (7,238 records
in C/Rust of 11,228 active census rows). Directive (maintainer,
2026-12-28 09:20): clean names for everything, with no addresses —
no address suffixes in any source identifier (C entry symbols,
ext_<addr> callee bindings, Rust symbols, file names).

## 1. What was built

### 1.1 The registry

- `decomp/cleanup/name-registry.json` — generated, never hand
  edited. One entry per converted record: address → current
  symbol, clean name, source path, named flag, naming basis,
  disambiguation kind. Plus a `by_clean_name` index (clean name →
  address) holding only unambiguous names. The shipped registry
  is the post-pilot generation (§2): 7,238 entries — the full
  converted population, zero missing sources. (The first
  generation, at pilot freeze, covered 7,223: 15 ledger rows
  pointed at sources transiently removed by in-flight tranches;
  those files exist again, and the pilot's own 30 entries enter
  through the overlay generation described in §5.)
- `decomp/cleanup/gen_name_registry.py` — the generator (ledger +
  rename map in, registry out). Per-SYMBOL clean names (rows
  sharing a source file share its symbol and clean name):
  descriptive symbols strip their `__<addr>`/`_<addr>` suffix;
  the rename map's evidence/pattern name is the fallback basis.
  Collisions resolve deterministically in address order: bare
  base name, then base+subsystem (first path component under
  src/), then numeric suffixes; numeric directly when every
  group member shares one subsystem. Generation FAILS (nonzero
  exit, nothing written) on: an unextractable symbol in an
  existing source, a duplicate clean name across distinct
  symbols, a non-snake-case clean name.
- Census of the shipped registry (generator census in
  `decomp/cwork/it/registry-census-post.json`): 664 named rows /
  661 named symbols; 6,574 placeholder rows (current symbol maps
  to itself, flagged unnamed). 33 collision groups covering 291
  symbols. Named-symbol resolution: 370 clean (no collision),
  28 subsystem, 263 numeric. Largest groups: ret_const_0 ×101,
  lc_fn ×29, scan_loop ×28, word_copy_loop ×20, ret_const_1 ×18,
  struct_init_fields ×11, lm_fn ×10. Every numeric
  disambiguation is listed in the registry itself
  (disambiguation: "numeric") and in the census artefacts
  (collision_detail). At pilot freeze the same census read 639
  named rows / 34 groups / 294 symbols; the delta is the 30
  pilot landings plus concurrent tranches' own renames landing
  in the same window (§2).
- Two bare clean names are each defined by two symbols at two
  addresses and are therefore EXCLUDED from by_clean_name
  (binding by that name refuses, fail-closed): `scatter_copy`
  (0x081ca180, 0x081ca190) and
  `default_bt_a2dp_sink_vendor_frame_size_parser` (0x082d5528,
  0x082d5550).

### 1.2 Chain resolution (registry route)

- `decomp/cwork/tools/name_registry.py` — the loader/resolver
  used by the chain: `entry_for(addr)`,
  `addr_for_clean(name)` (by_clean_name only),
  `binding_for(sym, own_addr, own_symbol)` (legacy ext_<addr>,
  func_<addr> self-call, the record's own entry symbol, or a
  registered clean name → its address; None when unresolvable),
  `definition_names(src)` (shares the generator's definition
  scanner, so the chain and the generator can never disagree).
  Fail-closed contract: a missing registry file yields None
  (legacy behaviour, pre-IT trees unaffected); a present but
  corrupt or inconsistent registry raises at load.
- `gi_formed.adjudicate_sized`: after the legacy text
  derivation, the registry is authoritative when it covers the
  record — the registered symbol wins when the source defines
  it (unmigrated tree), the registered clean name wins when the
  source defines that instead (migrated source). A corrupt
  registry raises out of the derivation; nothing is swallowed.
- `ft_formed._link_extract` and `cprobe.vma_bytes` /
  `cprobe.linked_bytes`: undefined symbols resolve through
  `binding_for` — a caller may now bind a clean callee name,
  resolved to its address through the registry. (Consistency
  widening, noted: vma_bytes previously lacked the func_
  self-call case that linked_bytes had; both now share the one
  resolver.)
- The Rust adapter (`fw_opt_driver_rs.py`) already takes the
  entry symbol by argv (RS_ENTRY_SYMBOL); it needed no change.
- Safety proof that the registry route changes no live
  adjudication (`decomp/cwork/it/derivation_sweep.py` +
  `derivation-sweep.json`): all 7,074 C records checked; 101
  derivation differences vs the legacy route, and ZERO where
  the legacy route found a real symbol. Every difference is a
  record whose legacy derivation produced the undefined
  fn_<addr> default (which the formed chain refuses today):
  bare evidence names, names outside gi_formed's two suffix
  patterns, shared-file member rows, and the `None`-entry
  renders (§5). The registry route only widens the chain from
  refusal to adjudication for those 101.

## 2. Pilot

Selection (mechanical, `decomp/cwork/it/select_pilot.py` +
funnel in `pilot-candidates.json` / `pilot-closed.json`):
named in the registry; legacy-derivable (not in the 101);
outside the IJ6/IR4-active/IS2 sets; git-clean; EVERY ext_
callee named in the registry (callee-closed — a migrated source
must contain no address-shaped binding); Rust records also
deep in the IU queue or already IU-measured (IU interaction,
§5). 30 records: 27 C + 3 Rust.

| address | clean name | kind | verdict | cases | .text B | clean callees bound |
|---|---|---|---|---|---|---|
| 0x081cd39c | hw_channel_kick_wait_clear | c | C-semantic | 11 | 56 | — |
| 0x081ceac8 | table_bit_mask_apply | c | C-semantic | 91 | 64 | — |
| 0x081cf78c | init_struct_fields | rs | C-semantic | 29 | 92 | — |
| 0x081d1738 | return_first_arg | c | C-semantic | 38 | 2 | — |
| 0x081d7228 | set_register_field_from_arg | c | C-semantic | 35 | 44 | — |
| 0x081d7508 | bitmask_gated_byte_stores | c | C-semantic | 28 | 60 | — |
| 0x081d7d6e | return_first_arg_2 | c | C-semantic | 103 | 2 | — |
| 0x081e31bc | advance_wrapping_cursor | c | C-semantic | 28 | 30 | — |
| 0x081ec024 | list_find_node_by_probe | c | C-semantic | 35 | 42 | scan_loop_app |
| 0x081fc234 | parallel_table_first_mismatch | c | C-semantic | 103 | 84 | scan_loop_app_2, scan_loop_bt_11 |
| 0x081fcb3c | find_nearest_entry_above | c | C-semantic | 35 | 56 | — |
| 0x08209d9c | mode_set_state_byte | c | C-semantic | 31 | 64 | build_and_send_record_3 |
| 0x08230b68 | ret_const_neg1_app_5 | c | C-byte | 35 | 6 | — |
| 0x08230c26 | bytes_to_hex_ascii | c | C-semantic | 7 | 56 | — |
| 0x082383c8 | header_check_map_byte_outputs | c | C-semantic | 33 | 64 | — |
| 0x0823f23c | sum_strided_words | c | C-semantic | 7 | 48 | — |
| 0x082454dc | stride_record_fields_fill | c | C-semantic | 38 | 144 | fill_loop_app_2 |
| 0x08298d18 | hw_block_init_wait_ready | c | C-semantic | 18 | 52 | — |
| 0x082aeb40 | index_code_table_write | c | C-semantic | 80 | 28 | — |
| 0x082b5eee | distribute_offsets_four_records | c | C-semantic | 22 | 74 | — |
| 0x082b7c4c | record_field_product_sum | c | C-semantic | 28 | 44 | — |
| 0x082d4d18 | init_fixed_struct_links | c | C-semantic | 35 | 56 | — |
| 0x082dde84 | init_hw_limit_registers | c | C-semantic | 35 | 92 | — |
| 0x082ddf38 | init_pointer_table_slots | c | C-semantic | 35 | 52 | — |
| 0x082e8c66 | copy_strided_word_pairs | c | C-semantic | 7 | 38 | — |
| 0x0834312a | leaf_movs_ldr_ldr_subs | c | C-semantic | 21 | 12 | — |
| 0x083445d8 | ring_buffer_push_word | c | C-semantic | 36 | 46 | — |
| 0x0835be7c | init_fixed_struct | rs | C-semantic | 35 | 46 | — |
| 0x08364062 | first_set_bit | rs | C-semantic | 35 | 62 | — |
| 0x083644d0 | indexed_entry_flag_check | c | C-semantic | 29 | 48 | — |

Composition vs the brief:
- Evidence-named records stripped to clean names: all 30.
- Callers migrated to clean callee calls: 4 pilot records bind
  named callees (0x081ec024 → scan_loop_app; 0x081fc234 →
  scan_loop_app_2 + scan_loop_bt_11; 0x08209d9c →
  build_and_send_record_3; 0x082454dc → fill_loop_app_2) — the
  cprobe binding proof: these callers adjudicate exactly with
  clean-name bindings resolved through the registry.
- Rust ports through the adapter: 3 (0x081cf78c
  init_struct_fields, 0x0835be7c init_fixed_struct, 0x08364062
  first_set_bit), symbols cleaned via RS_ENTRY_SYMBOL.
- Colliding stripped names disambiguated: the pair
  return_first_arg (0x081d1738) / return_first_arg_2
  (0x081d7d6e) are both pilot records; the scan_loop collision
  family is exercised through bindings (scan_loop_app vs
  scan_loop_app_2 vs scan_loop_bt_11); ret_const_neg1_app_5
  (0x08230b68) carries a numeric disambiguation.
- Two pilot records (0x08230b68, 0x0834312a) are in the
  byte-PASS promoted set. build_segment does NOT read the C
  conversion tree: promoted sections come from src/modules.json
  (file = the stock-layout .S cluster file, symbol = the
  manifest label). Their C sources were renamed without
  touching modules.json; the built segment is unaffected (§4).

Gate: every pilot record re-gated baseline vs variant through
the standard drivers (`decomp/cwork/it/it_run.py`, rows in
`it-rows.jsonl`): baseline reproduces the standing form at equal or stronger
tier (zero failures, full block coverage); variant
matches baseline exactly on verdict, comparable, failures,
block coverage and candidate .text bytes. Registry derivation
asserted in-process per C record (baseline → shipped symbol,
variant → clean name).

Result: 30 of 30 records hold exactly (baseline == variant on verdict, comparable, failures, block coverage and candidate .text bytes; 1,103 comparable cases in total; verdicts 29 C-semantic + 1 C-byte — 0x08230b68, whose ledger form stands C-semantic while its source proves C-byte in fact, an IJ5-era restatement pattern; the variant matches the baseline at the stronger tier).

Registry-consistency gate over the pilot sources (grep-proven):
no `_[0-9a-f]{8}` token and no `ext_[0-9a-f]` binding remains
in any of the 30 migrated sources (the only address-shaped
tokens the mechanical pass could not rewrite were 4 header
provenance citations, rewritten as documented per-file
substitutions in make_variants.py EXTRA_SUBS — three cite C
twin paths that no longer exist on disk, one cites a cwork
candidate artefact; the information is kept, the address-shaped
file name is not).

Post-staging registry regeneration: the pilot's clean names
are STABLE, verified two ways. (i) At pilot freeze, an offline
simulation of the generator's resolution over the
post-staging symbol set reproduced the then-current registry
exactly and changed no record's clean name anywhere
(`regen-stability.json`). (ii) The shipped regeneration
(overlay ledger, §5; census in `registry-census-post.json`)
lands all 30 pilot entries exactly on their assigned names
(symbol == clean_name, by_clean_name indexed —
`regen_final.py` verification, zero problems). Between the
two generations, 24 NON-pilot clean names changed; every one
traces to a concurrent tranche's own source rename or
subsystem move in the same window (21 changed their own
symbol/source; 3 are collision-group siblings of a moved
record), and none shares a collision-group base with any
pilot record — the pilot renumbered nobody.

## 3. fw-opt: what is and is not converted

fw-opt (the Rust binary, decomp/tools/fw-opt) is NOT converted
to the registry, for two measured reasons:

1. Rename A/B jobs cannot be expressed. fw-opt derives ONE
   symbol from the shipped source (`entry_symbol`, main.rs)
   and adjudicates BOTH legs with it (the variant leg is
   invoked with the shipped-derived symbol). A variant whose
   entry is renamed therefore fails adjudication. Measured on
   pilot record 0x081ec024 with the migrated source as
   variant_source: exit 1, table {"complete": false}: `driver failed for 0x081ec024: ... RuntimeError: section .text.list_find_node_by_probe__081ec024 empty/not found in object` (cprobe.py section_bytes) — the variant leg was adjudicated under the shipped-derived symbol, which the migrated source no longer defines. The same run's baseline segment build reported confinement_pass true at the standing sha (3996c307…), and fw-opt's restore verification left the shipped source byte-identical (git-clean after the run). Full table: decomp/cwork/it/fwopt-demo-table.json. Operational note, also measured: fw-opt's segment_build() spawns a bare `python3` (main.rs), unlike its driver invocation, which resolves the venv interpreter explicitly; with the system python3 (no capstone) the same job aborts earlier with `build_segment failed: ` and an empty detail — the demo above ran with the venv on PATH, as IJ6 invokes it.
   Consequence: renames gate through the driver route (as IS
   established and this pilot does), never through fw-opt.
2. `entry_symbol` anchors on the literal text
   `uint32_t <name>(uint32_t a0` and prefers a name ending in
   the record's address hex; the fallback is the first such
   definition. A migrated source whose entry keeps a0..a3
   parameter names adjudicates through the fallback: an exact
   transcription of entry_symbol over the staged
   list_find_node_by_probe.c yields `list_find_node_by_probe`
   via the fallback, and a post-staging fw-opt --self-check
   run (exported post-integration tree: HEAD export + overlay
   ledger) was observed live invoking its driver as
   `fw_opt_driver.py 0x081ec024 42
   src/app/081e/list_find_node_by_probe.c gcc13@-Os
   list_find_node_by_probe` — fw-opt derived the clean name
   itself and adjudicated under it. (The run's identity-variant
   table had not landed when this file was written: the
   export's driver first rebuilds the ae2run/unicorn host
   binary into the shared target dir, a one-off cold-cache
   cost under tranche contention. The derivation — the only
   name-sensitive step — is the part proven above.) A source
   whose entry parameters are renamed
   descriptively yields no match at all and the run aborts
   with `<addr>: no entry definition found in <src_rel>`
   (main.rs, verbatim string). Converting fw-opt means
   teaching it the registry; that is a separate, deliberate
   change (it is IJ6's active tool — this task does not touch
   it mid-flight).

The segment build has the same class of site
(`build_segment.py`, the undefined-symbol binding loop parses
`(?:ext|fn)_([0-9a-f]{8})` / `.*__([0-9a-f]{8})`): it binds only
symbols of objects IT compiles — the promoted .S sections, the
MagicPairing module (hand-written, already clean-named) and
residue. No converted C/Rust source is an input, so no
converted record's migration can reach it; it converts when
and if the .S/manifest layer migrates (§4, batch M).

## 4. Migration plan (the whole converted population)

Ordering constraint (the pilot's lesson): a source migrates
when every callee it binds is named — leaves and closed
subgraphs first, hubs last. A source with any unnamed callee
keeps its ext_ bindings and waits; the registry route makes
mixed trees safe at every step (legacy ext_ and clean bindings
resolve side by side, per-symbol).

State at the shipped registry (`closure-census.json`,
recomputed against it): 664 named rows; of the 634 non-pilot
named rows, 395 are callee-closed now, 238 wait on unnamed
callees, 1 source is transiently missing (in-flight tranche).
A handful of hub callees blocks most of the waiters — naming
0x08309260 alone unblocks 46 records; the top 8 hubs
(0x08309260, 0x08309de0, 0x081fc7fc, 0x082665c0, 0x081fd344,
0x08267dd4, 0x081fc2e4, 0x081fc310) unblock 263 record-callee
edges. Naming order should follow hub-first order, not address
order. (At pilot freeze the same census read 390 closed / 217
blocked of 609; the named population grew in the window as
concurrent naming work landed.)

Batches (each batch: regenerate registry → build variants →
driver-gate baseline==variant per record → stage → regenerate
registry → confinement build; the per-batch gate set is the
pilot's, §gates):

- B1 (next): the 395 callee-closed named rows, split by
  subsystem: src/bt (150 named rows, nearly all closed),
  src/reference + src/startup + src/ultra + src/nvdm (19),
  src/rust named remainder (38), src/app named remainder.
  Expected size ~395 records ≈ 6–8 driver-hours at pilot
  rates; split into ~60-record sub-batches per subsystem.
- B2: hub naming + closure wave: name the top hub callees
  (evidence work, IS2's programme), then migrate the records
  they unblock (238 rows at the shipped census, shrinking as hubs
  land).
- B3: the placeholder population (6,574 rows at the shipped
  registry): names arrive
  through the naming programme; each newly named, newly closed
  record joins the next migration batch. Placeholder rows are
  already registry-resolvable (fn_<addr> maps to itself), so
  the chain is never blocked waiting for B3.
- B4: the 101 registry-only records (bare evidence names,
  shared-file members, suffixed names outside the old
  patterns): migratable only through the registry route; gate
  is the registry derivation + driver pair as in the pilot.
  The 3 `None`-entry renders (0x081fcec4, 0x08265624,
  0x08342fe0) need source repair before they can join any
  batch (their entry is literally named `None`).
- M (manifest layer, separate decision): src/modules.json
  labels and the .S cluster files still carry address
  suffixes. They are the stock-layout manifest, generated
  (gen_asm.py), not conversion sources. Migrating them means
  regenerating the .S tree from clean manifest labels and
  converting build_segment's binding loop to the registry in
  the same step. Not required by the C/Rust end state; listed
  so the tree-wide grep below can scope honestly.
- File names: a record's file is renamed to <clean_name>.<ext>
  in the same directory at staging (the pilot's 30 moves are in
  stage-moves.json). Directory names (address-band folders like
  src/app/081c/) are NOT renamed by this plan — they are
  address-band organisation, not identifiers; renaming them is
  a separate cosmetic decision for the maintainer.
- End-state verification: tree-wide grep over src/**/*.c and
  src/**/*.rs for identifier tokens matching `_[0-9a-f]{8}`,
  `ext_[0-9a-f]{8}`, `(fn|func|app_fn)_[0-9a-f]{8}` definitions,
  plus a file-name scan for `*_[0-9a-f]{8}.*` under src/ —
  zero hits outside batch M's scope; registry regeneration
  with zero placeholder rows among NAMED-eligible records and
  zero clean-name changes vs the previous regeneration
  (stability diff empty, as proven for the pilot).

What does NOT change:
- The ledger stays keyed by address. It is a census, not code;
  its rows gain new `source` paths via the restatement payloads
  (adjudication-it.json for the pilot) and nothing else.
- Docs and evidence keep address citations (0x… forms in
  prose, RESULTS files, header comments). The rule is about
  identifiers and file names, not about citing addresses.
- The boot-region ledger/track is out of scope (separate
  census, separate sources).
- modules.json is untouched by C/Rust migration batches (its
  symbols must keep matching the .S labels it indexes).

## 5. Known limitations

- fw-opt: §3 (one-symbol A/B refusal, measured; a0-anchor
  refusal for descriptively-renamed entry parameters, verbatim
  from main.rs). The driver route and the Rust adapter are
  fully registry-clean; fw-opt converts in its own step.
- build_segment's binding loop still parses addresses out of
  the symbols of the objects it compiles (§3); unreachable
  from converted sources today.
- Registry generation vs a moving tree: at pilot freeze, 15
  ledger rows pointed at sources transiently removed by
  in-flight tranches (0x081d5808, 0x081dab64, 0x0820c2ec,
  0x0821480c, 0x08238dbc, 0x08255668, 0x08255fd8, 0x0828ca60,
  0x082cacec, 0x082ee9f8, 0x0833bed8, 0x0834460e, 0x08346da8,
  0x0835e978, 0x08364e20); the generator skips and census-lists
  such rows (documented deviation from fail-on-missing: the
  rows are the ledger's, integrated by the parent). At the
  shipped generation all 15 files exist again and
  missing_source_rows is empty. The pilot's own entries are
  generated from an overlay ledger (tree ledger + the
  restatement payload's source repoints) because the tree
  ledger is repointed only when the parent merges the payload;
  the parent's post-merge regeneration from the real ledger
  reproduces the shipped registry (same inputs, deterministic
  generator).
- 2 ambiguous bare clean names (§1.1) resolve for derivation
  (per-record, via the entry) but refuse for binding
  (by_clean_name excludes them) until one of each pair is
  renamed or merged.
- 3 records' entries are literally named `None`
  (0x081fcec4, 0x08265624, 0x08342fe0 — gen_band sim renders);
  they hold placeholder entries and need source repair before
  migration.
- 1 named candidate is not a valid identifier:
  0x083046e8's `leaf_vsqrt.f32_bx` (dotted FP name) stays a
  placeholder until a snake-case name is chosen.
- IU interaction: pilot Rust records 0x0835be7c and 0x08364062
  sit deep in IU's queue (114 and 119 unmeasured records ahead
  of them at pilot freeze). If IU's in-flight run reaches them
  before the parent merges adjudication-it.json, it records
  self-healing "error" rows (its runner does not skip error
  rows and rebuilds its selection from the merged ledger on
  resume). 0x081cf78c was already IU-measured before the pilot.

## §gates

(a) Proofs vs raw tables: the §2 pilot table is generated from
    the raw gate rows (`it-rows.jsonl`, last row per address);
    baseline vs variant keysets were compared equal
    programmatically for all 30 records (verdict, comparable,
    failures, blocks_covered, blocks_total, cand_text_bytes,
    byte_identical). Every new-mechanism record is individually
    tabulated: the 4 clean-binding callers, the 3 Rust ports,
    the collision pair, the 2 byte-PASS-manifest records.
(b) Counts re-derived: registry census from the generator's
    own census output (`registry-census-post.json`): 7,238
    entries, 664 named rows, 33 collision groups, 0 missing
    sources. Pilot counts from `it-rows.jsonl`: 30 done of 30,
    1,103 comparable cases, verdicts 29 C-semantic + 1 C-byte.
    Sweep counts from `derivation-sweep.json`: 7,074 checked,
    101 differences, 0 real-symbol changes. Closure census
    recomputed against the shipped registry
    (`closure-census.json`): 395 closed / 238 blocked of 634.
(c) Staged sources syntax-checked as a set: the 27 staged C
    files pass `-fsyntax-only` under gcc 13.2.1 AND gcc 15.2.1
    with the chain's CPU flags (fail=0 under both). The 3 pilot
    Rust ports compile under the Makefile's rustc
    configuration, and the full `make rust` set passes: exit 0,
    254 ports, "rust: all ports compile" (run with
    RUSTC=$HOME/.cargo/bin/rustc; the Makefile's default RUSTC
    probe misses ~/.cargo on this box — pre-existing, unrelated
    to the pilot).
(d) Name scrub: the maintainer's personal name greps to 0
    matches over every Task IT deliverable (registry, generator,
    chain tools, cwork/it artefacts, payload, this file) and
    over the 30 staged sources.
(e) Confinement: post-staging
    `build_segment.py --model 865 --baseline custom`:
    confinement_pass true, built_sha256
    3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148
    (unchanged). The fw-opt demo run's segment_baseline
    independently reports the same sha with confinement_pass
    true.
