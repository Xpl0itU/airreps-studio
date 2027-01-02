# RESULTS-P1-W6 — the two named re-checks on the FIXED production daemon

Branch `oz-v8`, worktree `~/workspace/airreps/oz-wt`.
Artefacts in `decomp/cwork/oz/p3b2s/` (drivers in `p1w6/`,
accounts `rec190-w6-*`, `bfndiff-w6-control.json`).

## HEADLINE

- (a) 0x0828f5bc **CLEARS and joins the population**:
  gate exact-hold TRUE + fn_diff IDENTICAL + joint_fail 0
  on the production binary (§1).
- (b) 0x081cc2ac: **no leg PU ran carried a relocated
  candidate** — the cand_addr fix does not touch them;
  PU's OUT stands untouched, nothing re-run (§2).

## 0. Production binary + control (before any ruling)

Production binary `decomp/tools/ae2run/target-v2/release/ae2run`,
md5 **e906c9c621c55534af184225483eb8ea** — verified before
the first verdict and after the last run, identical both
times (also identical at the fork-rewrite pin path).
No admission refusal was hit.

Control first: 0x0834615c fn_diff (`p1w6/control_w6.py`,
the regate_build control-step form, pin asserted in-process):
**IDENTICAL, comparable 97** (a: 35 cases / 35 comparable /
0 divergent / 0 joint_fail; b: 62 / 62 / 0 / 0; c:
untestable, no harvest file). Account
`bfndiff-w6-control.json`. The control passes, so the
rulings below stand on an admitted instrument.

## 1. (a) 0x0828f5bc — both legs re-run at cave 0x838fc08

Driver `p1w6/regate190_w6.py`: the W5 recovery-form driver
(the regate190 driver W2B's §5 re-gate used, with only the
pin assert, daemon md5 and `AE2RUN_BIN`/`AE2RUN_HOST_OFF`
pointing at the production pin) with w6 account names; no
pz/w2b/w5 account overwritten. Same cave (0x838fc08), same
recipe env as W2B (`RUSTC_BOOTSTRAP=1`,
`NY_RS_TARGET_DIR`, `NY_C_OPT=-O2`), standard instrument,
candidate = the standing Rust source
`src/rust/fn_0828f5bc.rs`, config gcc13@-Os, span 116,
baseline comparable 95 / blocks 12 / tier C-semantic.
Account `rec190-w6-0828f5bc.json`:

- **Gate leg** (oa_gate_driver): comparable **95** /
  baseline 95, failures **0**, blocks **12/12**,
  verdict **C-semantic** (= baseline tier), fail_detail
  null, cand_blob_bytes 166. Exact-hold **TRUE**.
  (W2B on the cand_addr-broken daemon: FALSE, 94/95,
  1 failure at 0x0828f620, blocks 10/12.)
- **fn_diff leg** (oa_fn_diff, corpora a,b,c):
  **IDENTICAL**, comparable_total **237** — a: 95 cases /
  95 comparable / 0 divergent / 0 joint_fail; b: 142 / 142 /
  0 / 0; c: untestable (no harvest file supplied).
  divergent_cases: none. **joint_fail(a+b) 0**.
  (W2B: DIVERGENT, comparable 237, exactly 1 divergent
  r-leg case — corpus a
  `joint@0828f620:arg0=0xffffffff,arg1=0x60,fld2:140=0x0,fld2:41=0x1,ret0x828f5a4=0x0`,
  c pass / r fail `r0 differs`. That case is gone: corpus a
  is 95/95 clean.)

Ruling, in the brief's words: gate exact-hold TRUE +
fn_diff IDENTICAL + joint_fail 0 → **the record CLEARS
and joins the population**. The W2C residue does not
reproduce on the fixed daemon at all — no residue to
match against its instrument-side mechanism; consistent
with W4 §3's note that the residue was observed through
pair jobs carrying a relocated candidate and the
cand_addr class was a plausible root (the gate leg's
joint-steering failure and the fn_diff r-leg failure were
both at the same joint@0828f620 case, and both are clean
now that pair jobs honour cand_addr). Cross-check: the
independent W5b account for this record
(`rec190-w5-0828f5bc.json`, same pin) reads identically —
gate 95/95 exact-hold true, fn_diff IDENTICAL 237,
joint 0, PASS.

## 2. (b) 0x081cc2ac — relocation determination: NO leg was relocated

Determination from PU's own artefacts (pu-wt @ 26cf789d4:
RESULTS-PU-P2.md §3, RESULTS-PU-P2-W3.md §§2,4; evidence
`decomp/cwork/pu/p2-i3/`; drivers and state in
`~/workspace/airreps/pu-scratch-p2i3/`, tree
`~/workspace/airreps/pu-p2i3-wt`). PU ran exactly two leg
shapes for this record:

1. **The §2 verdict-delta control fn_diff legs**
   (BEFORE/AFTER): plain `fn_diff_test.py … 0x081cc2ac
   --corpora a,b` (`pu-scratch-p2i3/run_before.sh`,
   `run_after.sh`). In the PU tree, `fn_diff_test.py`
   contains no `CAND_ADDR`, `cand_addr`, cave or relocation
   reference at all (grep: 0 hits); `test_record` compiles
   the candidates in place at the entry address. Outcome
   for this record: UNTESTABLE on both sides (a: 206 cases
   / 0 comparable, b: 130 / 0).
2. **The §4 formed re-gate + 2×2 matrix (cells A–D)**:
   `probe_cc2ac_proto.py` / `probe_cc2ac_cell{B,C,D}.py`
   call `fdt.test_record(0x081CC2AC, …)` with only a
   call_model merge monkeypatched in
   (`{0x081E4F7A:[0]}` into `ft_formed`/`gi_formed`
   run_case). No probe sets `CAND_ADDR` or any cave
   (grep over all `probe_cc2ac*.py`, RESUME-W4.md,
   RESUME-W5.md, W3B-STATE.md: 0 hits for
   cave/CAND/relocat). The formed path itself cannot
   relocate in that tree: `ft_formed.run_case(orig, cand,
   addr, …)` (ft_formed.py line 1751) takes a single
   `addr` for both sides, and its daemon twin
   `ae2run_formed.run_case_rs` builds the pair job with
   only `"addr"` — no `cand_addr` field exists in the PU
   tree's client (contrast oz-wt
   `decomp/tools/gl/ae2run_formed.py` lines 56–62, 121–125,
   where the field was added for the OA relocated gate).
   The p2-i3 account JSONs confirm the shape: fields are
   `address`, `corpora`, `record{size, build, c_src,
   rs_src, rs_symbol}`, `comparable_total`, `verdict`,
   `secs` — no cand_addr, no cave
   (`cc2ac_proto_after_py.json`, `cc2ac_cell{B,C,D}.json`).

So no leg PU ran carried a relocated candidate
(`ft.CAND_ADDR` never set; no pair job carried
cand_addr). The cand_addr fix — which changes only how
pair/pair_batch jobs execute a candidate linked at a
cave address different from the entry — plausibly touches
none of these legs: every candidate PU ran was linked
and executed at its entry address, the geometry the
broken daemon already handled identically.

Disposition: **PU's OUT stands untouched — nothing was
re-run.** PU's matrix is cited, not re-litigated:
comparable 233 (a 103, b 130), divergent 0,
joint_fail 233/233, field-identical in all four
binary × declaration cells; fn_diff UNTESTABLE. The
formed-model question is not re-opened here.

## 3. Files

- `p1w6/regate190_w6.py` — (a) driver (pin-asserted).
- `p1w6/control_w6.py` — control driver.
- `rec190-w6-0828f5bc.json` — (a) account (gate +
  fn_diff legs, full numbers).
- `recfndiff-w6-0828f5bc.json` — (a) fn_diff report.
- `bfndiff-w6-control.json` — control account.
- Gate/fn_diff/control logs (`recgate-w6-*.log`,
  `recfndiff-w6-*.log`, `bfndiff-w6-control.log`) are
  gitignored by the campaign's standing pattern.

Token-savers: rtk 7 calls, ctx 0 calls
