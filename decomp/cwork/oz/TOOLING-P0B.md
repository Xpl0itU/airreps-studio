# TOOLING-P0B — gating tooling recon for relocated placement gates (Task OZ Phase 0-B)

READ-ONLY recon, 2026-12-31. No gate or build was run. All paths below are
worktree-relative to the named worktree; line numbers are as read.

Output location: `~/workspace/airreps/oz-wt/decomp/cwork/oz/` (oz-wt EXISTS,
branch `oz-expansion` @ f17cbfc17, the os-work lineage head; oz-scratch not used).

---

## 1. The OA relocation gate driver

### Where it lives
Branch `oa`, worktree `~/workspace/airreps/oa-wt` (683f45692). Three files,
all in `decomp/cwork/tools/`:

| file | lines | role |
|---|---|---|
| `oa_gate_driver.py` | 129 | relocated full gate (formed chain) |
| `oa_reloc.py` | 52 | shared relocation primitive (compile at cave) |
| `oa_fn_diff.py` | 114 | relocated LZ differential (see §5) |

Support hunks the driver depends on, also only on branch `oa`:
`decomp/cwork/tools/ft_formed.py` `CAND_ADDR` (declaration + doc at
ft_formed.py:1854-1863 in oa-wt; forwarded at :1751 and :1912) and
`decomp/tools/gl/ae2run_formed.py` `cand_addr` job field (:34, :56-62,
:99, :121-125).

**OZ gap:** oz-wt does NOT contain any of this. `oz-wt/decomp/cwork/tools/`
has `fn_diff_test.py`/`ft_formed.py` but no `oa_*` files, no `CAND_ADDR` in
its ft_formed.py, no `cand_addr` in its `decomp/tools/gl/ae2run_formed.py`.
OZ must cherry-pick/port the oa-branch hunks before any relocated gate runs
in oz-wt.

### What it is
`oa_gate_driver.py:1-23` (docstring): "fw_opt_driver_rs.py with exactly two
changes, both in oa_reloc / ft_formed.CAND_ADDR: (1) the Rust candidate is
LINKED at the record's cave address (oa_reloc.make_relocated_compile)
instead of at its stock entry; (2) the ae2run pair jobs execute the
candidate at the cave (ft.CAND_ADDR) while the original executes at the
entry, as in the deployed entry-thunk image. Everything else is the
standing chain: same hm_run configuration (via fw_opt_driver_rs's
import-time setup), same ha_produce analysis, same
gi_formed.adjudicate_sized, same verdict_of."

Mechanics (`oa_gate_driver.py:47-129`):
- Loads `decomp/tools/fw-opt/fw_opt_driver_rs.py` by file path (:30-39).
- `main()` argv (:52): `<addr> <size> <source-rel-to-decomp>
  <semantic-build> <entry-symbol> <cave>`.
- Sets `RS.RS_ENTRY_SYMBOL`, installs the relocated compile as both
  `ft.compile_candidate` and `gi_formed.compile_candidate`, sets
  `ft.CAND_ADDR = cave` (:55-58).
- `orig` = stock image bytes sliced from `ft.IMAGE` at
  `[addr-FLASH, +size)` (:62-64) — the original side is the STOCK bytes.
- `ha_produce.analyse(addr, size, img)` → `ft.HA_ENTRY`, `HA_EXT=True`
  (:66-71), then `gi_formed.adjudicate_sized(addr, prior, img, fwr.MD,
  size)` (:77-78) with `prior = {probe_source, probe_semantic_build}`.
- Recompiles the candidate blob once more through the same patched compile
  and compares `blob == orig` → `byte_identical` (:90-98). Verdict
  override: byte-identical + formed FAIL stays FAIL; byte-identical
  otherwise → `"C-byte"`; else the formed verdict (:100-105).

`oa_reloc.make_relocated_compile` (`oa_reloc.py:16-52`): for `.rs` sources
only (non-.rs delegates to the chain's original compile_candidate,
:28-30); compiles via `RS.rust_compile`, then `ft._link_extract(cfg, obj,
symbol, cave, span, tag, cave)` — link base = cave (:44-45); if
`PREFIX_MOD4_2` and `cave % 4 == 2`, uses the prefixed object and extracts
at `cave-2`, asserting and stripping the 2-byte `\x00\xbf` prefix
(:36-42).

The thunk itself is NOT built by the gate driver. The gate only simulates
the deployed geometry (candidate at cave, original at entry). The real
4-byte `B.W` thunk at the stock entry is emitted at segment-build time by
`build_segment.py::oa_rescue_entries` (see §3).

### Per-record invocation (as run by the pilot/tier1 runners)
Runner: `decomp/cwork/oa/pilot/run_gates.py` (pilot, 9 records) and
`decomp/cwork/oa/tier1/run_gates.py` (61-record packing set). Both run,
per record, the gate leg then the fn_diff leg, with the decomp-tools venv
python (`~/workspace/airreps/decomp-tools/venv/bin/python`; runners use
`PY = sys.executable`, run_gates.py:14) and `AE2RUN_BIN` pinned (see §2).

Gate leg (run_gates.py:37-42):

```
oa_gate_driver.py <addr> <census_span> <source> <config> <entry_symbol> <cave>
```

fn_diff leg (pilot run_gates.py:61-68; includes the LZ harvest for corpus c):

```
oa_fn_diff.py <addr> <cave> --harvest decomp/cwork/lz/harvest-boot.json --out fndiff-<tag>.json
```

Exact-hold check is the RUNNER's, not the driver's (oa_gate_driver.py:17-20;
pilot run_gates.py:52-57): `comparable >= baseline.comparable AND
failures == 0 AND blocks_covered == blocks_total AND blocks_total >=
baseline.blocks_total AND verdict == baseline.tier`.
`rescued = gate_exact_hold AND fndiff_verdict == "IDENTICAL"`
(run_gates.py:74-76).

### Inputs
- Manifest record (pilot: `decomp/cwork/oa/pilot/pilot-manifest.json`;
  tier1: `decomp/cwork/oa/tier1/tier1-manifest.json`). Per record:
  `entry, cave, cave_len, cave_source, class, subclass, source (.rs path
  rel. to decomp), entry_symbol, config (e.g. "gcc13@-Os"), census_span,
  text, extra_sections[], baseline{comparable, failures, blocks_covered,
  blocks_total, tier}`. The baseline is the record's LEDGER baseline parsed
  from the ledger proof text (tier1 runner docstring; oa_gate_driver.py:
  17-20).
- Stock image via `ft.IMAGE` (chain config), the `.rs` source, the ledger
  baseline inside the manifest.

### Outputs
- Driver: exactly ONE flat JSON object on stdout (oa_gate_driver.py:22-23,
  :107-124). Fields: `address, cave, verdict, formed_verdict,
  byte_identical, comparable, failures, fail_detail, blocks_total,
  blocks_covered, cand_blob_bytes, orig_bytes, secs, secs_adjudicate`.
  Example (pilot `gate-082aeb40.json`):
  `{"address":"0x082aeb40","cave":"0x8310430","verdict":"C-semantic",
  "formed_verdict":"C-semantic","byte_identical":false,"comparable":80,
  "failures":0,"fail_detail":null,"blocks_total":9,"blocks_covered":9,
  "cand_blob_bytes":41,"orig_bytes":50,...}`.
- Runner: `gate-<tag>.json`, `gate-<tag>.log`, `fndiff-<tag>.json`,
  `fndiff-<tag>.log`, and the account file `verdicts.json` (pilot) /
  per-record `row-<tag>.json` + merged `verdicts.json` (tier1). Account row
  fields (run_gates.py:33-76): `entry, class, subclass, cave, baseline,
  gate{...driver fields}, gate_exact_hold, fndiff_verdict,
  fndiff{corpora, comparable_total, divergent_cases, reason}, rescued`.

### Corpora a/b/c — belong to fn_diff, not the gate driver
The gate driver runs the single formed-chain corpus (gi_formed). The
a/b/c corpora are `fn_diff_test.test_record`'s (see §5): (a) the gate
corpus re-run per leg through adjudicate_sized, (b) directed boundary
cases, (c) trace-harvest replay. OA's relocated fn_diff runs all three by
default (`--corpora a,b,c`).

---

## 2. Daemon selection: OA / NX-OA / NX-OI vs OS production

### The selection point (all routes)
`decomp/tools/gl/ae2run_client.py` (main, identical lineage in oa/nxoa wts):
- :35 `BIN = Path(os.environ.get("AE2RUN_BIN", str(_CANONICAL_BIN)))`,
  `_CANONICAL_BIN = decomp/tools/ae2run/target-blood/release/ae2run`
  (:32-34).
- `_resolve_bin()` (:40-44): if `BIN != _CANONICAL_BIN` OR
  `AE2RUN_HOST_OFF` is set → the pinned `AE2RUN_BIN` is used AS-IS
  (harness property, no stamp/admission check). Otherwise →
  `ae2run_host.ensure_binary()`.

So pinning `AE2RUN_BIN` to ANY non-canonical path bypasses
ae2run_host entirely. That is how every OA-family run selected its daemon.

### OA (original)
- Pilot runner docstring (run_gates.py:5-8): "AE2RUN_BIN pinned to the OA
  daemon build (target-v2 in this worktree)".
- Tier1 runner asserts it: `run_gates.py:39-40` (oa tier1):
  `assert ENV["AE2RUN_BIN"].endswith("target-v2/release/ae2run")`.
- That binary: `oa-wt/decomp/tools/ae2run/target-v2/release/ae2run`,
  md5 `33bd44ee9f52ccd771f67f87f69d3bb1` (Rust daemon, v2 variant, WITH
  the cand_addr job support from oa-branch ae2run_formed).

### NX-OA / NX-OI (independent re-gates)
- Runners: `nxoa-wt/decomp/cwork/nxoa/g1/run_g1.py`,
  `nxoa-wt/decomp/cwork/nxoa/g2/run_g2.py`,
  `nxoa-wt/decomp/cwork/nxoi/run_nxoi.py` (+ `run_nxoi_newcaves.py`).
  Same two legs per record (oa_gate_driver + oa_fn_diff, corpora a,b,c),
  same exact-hold formula (run_g2.py:113-118; run_nxoi.py inline).
  g2 adds one retry per leg and INCONCLUSIVE on second error
  (run_g2.py:8-11); account files `g1/g2-account.json`,
  `nxoi-account-{origcaves,newcaves}.json`,
  `nxoa-master-account.csv` / `nxoi-master-account.csv`.
- Daemon: g2 asserts only that AE2RUN_BIN is set (run_g2.py:82); the
  actual pin was the COMPOSED Rust daemon:
  `AE2RUN_BIN=/home/hatch/workspace/airreps/nxoa-daemon-src/target-v2/release/ae2run`
  (nxoa `ref/run_fuzz.sh:11`, `seg/run_tier2_gates.sh:3`), md5
  `44506103fee29d3fa5b60304ab0f8e9c` (verified on disk;
  `ref/fuzz-results.json:7` records the same md5; run_nxoi.py:5 names it
  "the composed daemon (md5 44506103fee29d3fa5b60304ab0f8e9c)").
  "Composed" = the Rust ae2run with cand_addr + tail-exec composed in —
  the daemon class that could see NX's tail-call convictions at a cave.
- Note: NX-OA g2's fn_diff leg passes NO `--harvest`
  (run_g2.py:64-67), so corpus (c) is untestable in that leg; NX-OI's
  run_nxoi.py fn_diff leg likewise passes no harvest.

### OS production daemon (current, for OZ)
- Source: `decomp/tools/ae2run-blood/` (Blood port), binary at
  `decomp/tools/ae2run/target-blood/release/ae2run` = ae2run_client's
  `_CANONICAL_BIN`, so NO pin is needed on the managed path.
- `decomp/tools/gl/ae2run_host.py` (main): header :37-48 (Task OH) —
  production daemon is the Blood port; `ensure_binary()` serves ONLY the
  Blood binary by default: usable (stamp md5 + host ISA, :127-136) +
  admitted (admitted.json keyed by (md5, hostsig), :145-155), else on-host
  rebuild via `ae2run-blood/build.sh` (hash-pinned output), else
  RuntimeError — NO silent fallback. `flavour()` (:207-215):
  `AE2RUN_DAEMON` env, default `"blood"`; `AE2RUN_DAEMON=rust` is the
  only flavour switch (deliberate rollback to the Rust daemon resolution).
  `ensure_binary()` at :265-274. `AE2RUN_HOST_OFF=1` disables all of it
  (header :50-52).
- OJ/OS build: Blood source WITH cand_addr (13 `cand_addr` refs) +
  tail-exec. Source md5s: patched `main.blood` = `a17d337c…`;
  `build.sh` pin `EXPECTED_MD5=3244bc5e4d067de62ddc5fd1552c4347`
  (os-wt/oz-wt `ae2run-blood/build.sh:32`); built binary md5
  `3244bc5e4d067de62ddc5fd1552c4347`, 1,996,480 B, stamp v2
  (os STATE.md:124-137; OJ BUILD-A.md:10).
- OS E2 proof (e) re-ran the relocated gates THROUGH this daemon by
  pinning `AE2RUN_BIN=<os-wt target-blood binary>` into the oa-wt
  manifest/driver (STATE.md:148-156) — i.e. pinning to the canonical
  path's CONTENT but from another worktree, which takes the
  pinned-as-is branch of `_resolve_bin`. Validated 4/4 pass;
  convicted 0x0821283c FAIL 79/24 and 0x08298d18 FAIL 0/18 at NX-OA
  tallies.
- **Correction to the task premise:** the 3244bc5e pin is NOT on `main`.
  On main (a0f239b24) `ae2run-blood/main.blood` has 0 cand_addr refs and
  `build.sh` pins the pristine OH build `EXPECTED_MD5=49a1eb8e8a109655f680bd8d696bbef8`;
  main has no `target-blood` binary and no 3244bc5e admission entry.
  The OJ/OS adoption lives on the os-work lineage branches (`os-work`,
  `ov-proof`, `ow-rebuild`, `ox-analysis`, `oy-emulator`, `oz-expansion`)
  — commits 1d942fd00 + f17cbfc17. oz-wt (oz-expansion) HAS the patched
  source + pin, but NO built binary yet: first managed use triggers
  build.sh + gv_admit via ensure_binary (OS E2 cold admission took
  588.4 s; warm serve 0.019 s).

### How OZ selects the production daemon
Either (a) managed: run in oz-wt with NO `AE2RUN_BIN` and no
`AE2RUN_HOST_OFF` → ae2run_client resolves canonical target-blood →
ensure_binary builds (build.sh, pin-checked vs 3244bc5e…) + admits it;
or (b) pinned: `AE2RUN_BIN=$HOME/workspace/airreps/os-wt/decomp/tools/ae2run/target-blood/release/ae2run`
(the already-built/admitted 3244bc5e binary; pinning bypasses the stamp
check, so verify the md5 yourself first). Do NOT pin target-v2 (that is
the superseded OA/NX-OA Rust route).

---

## 3. build_segment.py --oa-rescue

File: `decomp/tools/build_segment.py` (oa-wt; 2,241 lines). JV4 imported
it wholesale (see below).

### Consumes
- CLI: `--oa-rescue <file>` (argparse :1294-1303). Guard (:1305-1309):
  S865 + `--baseline custom` ONLY, else SystemExit ("the cave inventory
  and eligibility census are S865 stock facts").
- Manifest format: a JSON LIST of objects with exactly
  `{"entry", "cave", "cave_len"}` — hex strings + int
  (oa_rescue_entries docstring :1108-1123). JV4's instances:
  `decomp/tools/jv4/oa-rescue-jv4.json` (54 records),
  `oa-rescue-44.json`, `oa-rescue-45.json`, `oa-rescue-jv4-ext.json`.
  Nothing else is read from the manifest: source/config come from the
  LEDGER row for the entry (`c_conversion.source` must end `.rs`,
  `probe_semantic_build` or default `gcc13@-Os`), span from the CENSUS
  (oa_rescue_entries :1124-1150).
- Fail-closed per record (refusals, :1129-1243): standing placement
  refusal on the ledger row (Task MS-F); not Rust-sourced; source missing;
  not in census; rustc failed; != 1 defined text symbol; undefined symbols
  not matching `(ext|fn)_[0-9a-f]{8}` / `*__[0-9a-f]{8}`; allocated
  sections besides `.text.<entry>` + `.rodata*` (`.bss`/`.data` refuse —
  no flash home); layout (text at cave, each .rodata after at its own
  alignment) exceeding `cave_len`.

### Emits
- In-memory promoted entries (:1244-1268): for each layout section a
  source-rust row at the CAVE address (`addr=cave offset, span, file,
  section, cls="source-rust", rust=True, obj, entry, oa_entry=<stock
  entry>`), plus ONE thunk row per record: `addr=<stock entry>, span=4,
  file=<work>/oa_sites.S, section=.oa_thunk_<addr08x>,
  cls="source-oa-thunk", asm=[".section .oa_thunk_…, \"ax\", %progbits",
  "b.w <entry symbol>"]`.
- Main flow (:1804-1816): records loaded, `oa_sites.S` written
  (`.thumb`/`.syntax unified` header + all thunk asm), entries merged
  into the promoted set and re-sorted; `oa_report = {"placed": oplaced,
  "refused": orefused}`. Placed rows carry
  `{addr, entry, source, config, cave, cave_span, layout[[section,
  hex addr, size]]}`.
- Post-audit kill switch (:1940-1952): if any placed OA section was
  dropped by the overlap audit → SystemExit naming the addresses.
- Span-envelope check (:1836): any promoted span outside
  `APP_BASE .. APP_BASE+seg_len` → SystemExit.
- Final report: `report["oa_rescue"] = oa_report` added at :2221-2222;
  the whole report is written to `<work>/report.json` and printed
  (:2231-2232). Standing report fields (:2186-2213): `model, baseline,
  segment_base, segment_len, promoted_functions, promoted_source_bytes,
  promoted_pct, residue_chunks, residue_bytes, residue_pct,
  provenance_bytes/pct, skipped_manifest_entries,
  contained_alternate_entries_not_placed, native_forms_swapped_in,
  placed_ultra_sites, promoted_superseded_by_module, did_apple_vendor,
  fast_pair, span_adjustments_census_to_section, built_len,
  built_sha256, baseline_sha256` + confinement block. Segment bytes go
  to the standing output (`OUT/<model>-<baseline>/` work dir; segment
  file per the standing build). Off by default; off must reproduce the
  standing segment byte-for-byte (:1294-1303 help text).

### JV4's extension of it
Branch `jv4` (worktree `~/workspace/airreps/jv4-wt`), diff vs main for
this path:
- `05b757268` "build_segment — OA's --oa-rescue entry-thunk machinery
  (from oa 5d79e92e3; one conflict resolved as the union: OA object
  dedupe + JV3 twin strip)" — +222/-2 in build_segment.py. The rescue
  path itself is OA's, unmodified in semantics.
- `875b11ad7` Phase 3a `--jv4-recipes` machinery and `3c8807903` Phase 3d
  "twin strip extended to OA rescue entries" touch how rescue entries
  are compiled/stripped under JV4 recipes, not the rescue layout.
- Extended segment (Tier-2, artefact B) is NOT a build_segment.py edit.
  Two wrapper scripts in `decomp/cwork/jv4/extended/`:
  - `ext_build.py` (:1-35): imports build_segment as a module and does
    exactly one in-process change before `main()`:
    `bs.MODELS["865"]["seg_len"] += EXT` (default EXT=132). The Tier-2
    record 0x082a13e4's layout (132 B at cave 0x08367000 ==
    APP_BASE+0x19D000, first byte past the standing segment end) covers
    the whole extension contiguously, so no residue chunk reads stock
    past the standing end. Usage: `ext_build.py [ext-bytes]
    [build_segment args...]`.
  - `pack_ext.py` (:1-82): inserts `segment-ext.bin` (0x19D000+132)
    into artefact A's raw image at the CM4 raw slot (later segments
    shift by EXT), rewrites header TLV 0x0012 (at hdr 0x12E:
    type 0x0012, len 0x34, count 4; entries at 0x136, 12 B each):
    entry[1] length (CM4 mover length) 0x19D000 → 0x19D084;
    entry[2] and entry[3] srcOffset += EXT; dstAddresses unchanged.
    Packs via `fota_pack.pack()` under ext bounds
    `(b0, b1, b2+EXT, b3+EXT, b4+EXT)`, asserts
    `unpack(pkg, ext_bounds) == raw`, writes `pack-leg.json`
    {ext, ext_bounds, stock_bounds, a_pkg_sha256, raw_len_a/b,
    segment_ext_sha256/len, mover_table_before/after, b_pkg_sha256/
    bytes, roundtrip_unpack_equals_raw}. Requires FOTA_KEY_HEX /
    FOTA_IV_HEX in env (values never printed). Result (commit
    aa0ea4849): pkg B sha 7cc5594498354df9…, 1,621,504 B, branch
    artefact only, not in the manifest.

---

## 4. Triple-source question — which legs actually exist

**Answer: the standing relocated gate has exactly ONE comparison axis —
candidate vs STOCK — run twice with two different candidates. There is no
direct C-vs-Rust leg anywhere in the relocated gate, and no asm leg.**

Evidence:

1. Pair primitive. `ft_formed.run_case(orig, cand, addr, …)`
   (main ft_formed.py:1691-1700): "(status, detail): pass / fail / skip
   (original malformed) / nonreturn (candidate did not return)". It runs
   `orig` and `cand` under identical inputs and compares exit registers
   (CMP_REGS), SP, and non-stack memory writes (:1796-1827 Python
   reference; daemon path delegates to `ae2run_formed.run_case_rs` with
   the same orig/cand pair, :1741). In every caller, `orig` is the STOCK
   image slice: oa_gate_driver.py:62-64 (`img[addr-FLASH:+size]` from
   `ft.IMAGE`); fn_diff_test.compile_candidates :243 (same slice).
2. Gate driver (formed chain): `gi_formed.adjudicate_sized` adjudicates
   ONE candidate source per call against the stock original inside the
   pair jobs. The OA driver calls it once, with the Rust source
   (installed relocated compile + CAND_ADDR=cave). Leg = **stock-vs-Rust,
   relocated**. (Calling the same driver with a .c source would give
   stock-vs-C in-place, but the OA runners never do: manifest sources
   are all `.rs`, and oa_reloc delegates non-.rs to the standing
   in-place compile — oa_reloc.py:28-30.)
3. fn_diff corpus (a): `corpus_a` (fn_diff_test.py:216-239) calls
   `adjudicate()` twice — once with `rec["c_src"]`, once with
   `rec["rs_src"]` — each leg independently stock-vs-candidate, then
   `test_record` (:577-596) aligns the two legs' case lists BY CASE NAME
   and feeds the (c_status, r_status) pair to `case_outcome`. Legs =
   **stock-vs-C** and **stock-vs-Rust**, compared only transitively
   through their separate verdicts vs stock.
4. fn_diff corpora (b)/(c): `compile_candidates` returns
   `(orig, c_bytes, r_bytes)` (:241-270, orig = stock slice); exec loops
   run `run_pair(orig, c_bytes, …)` and `run_pair(orig, r_bytes, …)`
   with the SAME case id (:401-404, :515-517). Again two stock-vs-X
   pairs; C and Rust never execute against each other.
5. `case_outcome(sc, sr)` (fn_diff_test.py:344-356) is explicit: it
   compares the two legs' PASS-NESS vs stock. Both-fail is agreement
   (joint_fail, §5), NOT a C-vs-Rust divergence.

So the three candidate legs decompose as:
- stock-vs-C: EXISTS (fn_diff corpus a/b/c C leg; in-place, at entry).
- stock-vs-Rust: EXISTS (gate driver + fn_diff Rust leg; relocated to
  cave in the OA variants).
- C-vs-Rust: DOES NOT EXIST as a direct execution leg. It is inferred
  transitively: IDENTICAL verdict = both legs pass the same cases vs
  stock; exact-hold = the Rust leg's comparable/failures/blocks vs the
  record's LEDGER baseline (which was itself earned by the C leg in the
  standing chain).

**Asm leg: none.** No leg disassembles or executes against a
stock-assembly reference distinct from the stock image bytes; "stock" in
every leg IS the raw stock bytes executed in the pair model. **OZ must
add the asm leg itself** if it wants triple-source (stock-asm vs C vs
Rust) evidence: e.g. a stock-asm-derived expectation (disassembly-level
invariants / tail-target census from the stock span) checked
independently of the pair verdicts. The pair gate cannot see a defect
class that the C twin and the Rust port inherited identically from a
misread of the stock asm AND that the formed inputs don't distinguish —
that is precisely the NX tail-call lesson.

---

## 5. LZ fn_diff for a relocated candidate (NX-OA's method) + joint_fail

### Invocation
`oa_fn_diff.py` (oa-wt `decomp/cwork/tools/oa_fn_diff.py`, 114 lines) =
`fn_diff_test.py` with only the Rust leg relocated (docstring :1-22):
- Installs `oa_reloc.make_relocated_compile(RS, cave)` as
  `RS.rs_compile_candidate` BEFORE fn_diff loads it (:48-51).
- Wraps `fdt.adjudicate` (corpus a): `ft.CAND_ADDR = cave` while the
  probe source ends `.rs`, else None (:55-63).
- Wraps `fdt.compile_candidates` + `fdt.run_pair` (corpora b/c):
  tracks the Rust blob by object identity; `ft.CAND_ADDR = cave` only
  when the candidate blob IS the Rust blob, else None (:65-84). C leg
  and original always run at the entry.
- CLI (:26-27, :38-46): `oa_fn_diff.py <addr> <cave> [--harvest h.json]
  [--corpora a,b,c] [--max-b 160] [--out report.json]`. Exit code 1 iff
  verdict == DIVERGENT (:110). Output report gains `"cave"` and
  `"tool": "oa_fn_diff (fn_diff_test, Rust leg relocated)"` (:101-102);
  `--out` writes `{"tool":"oa_fn_diff","results":[r]}`.

NX-OA's actual per-record call (run_g2.py:64-67; run_nxoi.py inline):

```
<venv-python> decomp/cwork/tools/oa_fn_diff.py <addr> <cave> --corpora a,b,c --out fndiff-<tag>.json
```

with `AE2RUN_BIN` pinned to the composed daemon (§2) and NO `--harvest`
(so corpus c reports untestable: "no harvest file supplied",
fn_diff_test.py:487-488). OA's own pilot passed
`--harvest decomp/cwork/lz/harvest-boot.json` (run_gates.py:64-66).

Corpora (fn_diff_test.py): (a) gate corpus — per-leg adjudicate_sized
case lists aligned by name (:544-596); (b) directed boundary cases from
the derived struct: scalar field bounds, null pointers, arg sweeps,
stack-gradient fills, gradient×count combos, capped by `--max-b`
(default 160) (:274-331, :610-617); (c) trace-harvest replay cases,
windows restricted to SRAM/sysram/scratch ranges (:466-541, :621-641).

Verdict (test_record :643-652): any divergent case → `DIVERGENT`
(+ `divergent_cases` list); else comparable_total > 0 → `IDENTICAL`;
else `UNTESTABLE` (+ reason). Report fields per record: `address,
record{size, build, c_src, rs_src, rs_symbol}, corpora{a/b/c:
{cases, comparable, divergent, joint_fail} or {status}}, 
comparable_total, verdict, divergent_cases?, reason?, secs`
(tally :536-541).

### joint_fail semantics
`case_outcome(sc, sr)` (fn_diff_test.py:344-356), verbatim logic:
- both sides skip/error/absent → not comparable, not divergent, not
  joint_fail.
- BOTH sides non-pass (fail/nonreturn), neither absent → comparable,
  NOT divergent, **joint_fail = True**: "fail/nonreturn on both sides is
  agreement against stock (a joint finding, not a Rust-vs-C
  divergence)".
- otherwise comparable; divergent iff exactly one side passes.

Tallied per corpus as `joint_fail = count of comparable rows with
joint_fail` (:541) for b/c, and in the corpus-a rows (:587).
Consequence for gating: a record can be fn_diff `IDENTICAL` while
carrying joint_fail > 0 (both ports fail the same cases vs stock — the
shared-defect signature). NX-OI therefore required it explicitly:
disposition FIXED-and-provable iff `exact_hold AND verdict==IDENTICAL
AND joint_fail_total == 0`, where `joint_fail_total = sum of joint_fail
over corpora a+b` (run_nxoi.py, the `jf` computation and disposition
lines). NX-OA g2's disposition used only exact_hold + IDENTICAL +
divergent==0 (run_g2.py:119-133) — **OZ should use the NX-OI form
(joint_fail == 0 required); joint_fail > 0 with IDENTICAL means both
ports agree against stock, which is a finding, not a pass.**

---

## Copy-paste-ready command templates (per record)

Placeholders: `<addr>` stock entry hex (0x…), `<cave>` cave hex (0x…),
`<span>` census span decimal, `<rs_src>` Rust source rel. to decomp/,
`<c_src>` C source rel. to decomp/, `<sym>` entry symbol,
`<cfg>` semantic build (e.g. gcc13@-Os), `<tag>` = addr without 0x.

```sh
# Environment (run from the OA-capable worktree; oz-wt needs the §1 port first)
WT=$HOME/workspace/airreps/oa-wt
PY=$HOME/workspace/airreps/decomp-tools/venv/bin/python
# Production daemon, pinned route (verify md5 = 3244bc5e4d067de62ddc5fd1552c4347 first):
export AE2RUN_BIN=$HOME/workspace/airreps/os-wt/decomp/tools/ae2run/target-blood/release/ae2run
# …or managed route: unset AE2RUN_BIN in a worktree whose ae2run-blood/build.sh
# pins 3244bc5e… (oz-wt/os-wt lineage) and let ae2run_host.ensure_binary build+admit.
cd $WT/decomp

# Leg 1 — relocated full gate (stock-vs-Rust at cave), one JSON on stdout
$PY cwork/tools/oa_gate_driver.py <addr> <span> <rs_src> <cfg> <sym> <cave> \
  > gate-<tag>.json

# Leg 2 — relocated LZ fn_diff (stock-vs-C at entry + stock-vs-Rust at cave; corpora a,b,c)
$PY cwork/tools/oa_fn_diff.py <addr> <cave> --corpora a,b,c \
  --harvest cwork/lz/harvest-boot.json --out fndiff-<tag>.json
# NX-OA/NX-OI variant (no harvest; corpus c untestable):
$PY cwork/tools/oa_fn_diff.py <addr> <cave> --corpora a,b,c --out fndiff-<tag>.json

# Leg 2b — standing in-place fn_diff on the C twin alone (stock-vs-C reference only;
# <c_src> is resolved from the registry/ledger by fn_diff_test, not an argv)
$PY cwork/tools/fn_diff_test.py <addr> --corpora a,b,c \
  --harvest cwork/lz/harvest-boot.json --out fndiff-inplace-<tag>.json

# Segment build with the rescue set (S865/custom only; manifest = [{entry,cave,cave_len}])
$PY tools/build_segment.py --model 865 --baseline custom \
  --oa-rescue tools/jv4/oa-rescue-jv4.json
# Extended-segment variant (JV4 artefact B route):
$PY cwork/jv4/extended/ext_build.py 132 --model 865 --baseline custom \
  --oa-rescue tools/jv4/oa-rescue-jv4-ext.json
```

Exact-hold acceptance for Leg 1 (runner formula, §1): comparable >=
ledger baseline, failures == 0, blocks_covered == blocks_total >=
baseline, verdict == baseline tier. Acceptance for Leg 2 (NX-OI form,
§5): verdict IDENTICAL and joint_fail total (a+b) == 0.

Skipped: no gate/build executed (read-only task). Risk: line numbers are
from the worktrees as read today; oa and jv4 worktrees are detached from
main and drift independently — re-check before OZ pins commands.
