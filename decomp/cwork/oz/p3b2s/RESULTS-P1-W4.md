# RESULTS-P1-W4 — Task PR-P1-W4: R3 root cause (candidate leg faults on the production Rust daemon, 18 records)

Branch `oz-v8`, worktree `~/workspace/airreps/oz-wt`. Worker artefacts in
`decomp/cwork/oz/p3b2s/p1w4/`.

## HEADLINE: runner convicted, one mechanism for all 18; fix landed at a scratch pin and cures 18/18 with no standing PASS moved

**Runner wrong. One mechanism, several faces.** The production daemon's
`pair` / `pair_batch` jobs silently ignore the job's `cand_addr` field:
`grep -rn cand_addr decomp/tools/ae2run/src/` returns nothing. The client
(`tools/gl/ae2run_formed.py` lines 56–62, 121–125) sends `cand_addr`
whenever `ft.CAND_ADDR` is set (the OA relocated gate: candidate linked at
its cave, original at the entry), and `formed::run_pair` runs the candidate
through `runner::run_vma_filled(image, cand, addr, …)` — at the **entry**
address, always. A cave-linked candidate therefore executes at the wrong
address:

- every PC-relative branch whose target leaves the blob (the stock tail
  `b.w` to a callee, sibling-call optimisations) lands shifted by
  (entry − cave): wild branch → `UC_ERR_EXCEPTION`, invalid instruction,
  or a runaway loop to the instruction cap, depending on what lives at the
  shifted target — families (i), (ii), (iii) are the same mechanism with
  different landing sites;
- a candidate whose placement-sensitive path is taken by only a few cases
  (e.g. one joint-steered case) diverges on just those cases — family (iv),
  div 1–7.

The Python mirror's `run_case` has the same omission (`ft_formed`'s Python
path never forwards `CAND_ADDR` to `ae2._run_vma`), which is why mirror
replays agreed with the daemon. Run at the true cave geometry
(`ae2._run_vma(cand, cave, …)`), every representative's first failing spec
compares **PASS** (full compare: r0, r4–r11, SP, memory) — §2.

## 1. Method

Per representative: captured every `ft.run_case` invocation of corpus (a)
(C leg then R leg) with full spec (regs, scratch image, pokes, call_model,
cap, candidate bytes) — `p1w4/capture_first.py`, captures in
`p1w4/capture-<addr>.{pkl,json}`, blobs in `p1w4/blob-<addr>-{orig,c,r}.bin`.
First R-leg non-pass spec replayed three ways: production daemon
(`p1w4/replay.py … daemon`), Python mirror (`… mirror`, self-declared
`AE2RUN_GROUND_TRUTH=1`, reference only), and traced
`ae2._run_vma` at the true candidate geometry (`p1w4/trace.py`,
`p1w4/compare_trace.py`).

## 2. Representatives — first divergent case, exact divergence point

### (i) 0x0825ef5c — UC_ERR_EXCEPTION (family i)

First failing spec: capture idx 113, case 1000, regs
`[0x30003800, 0x30003c00, 0x30004000, 0x30004400, 0…]`, pokes
`{0x1423B3A0: 00305000, 0x1423B3AC: 00}`, call_model None, cave
0x8327930. Daemon: identity pass, C pair pass, R pair
`nonreturn fault: Unhandled CPU exception (UC_ERR_EXCEPTION)` — reproduced
on replay. Mirror (candidate in-place at entry): same fault.
Trace at entry geometry: the blob's tail `b.w` at entry+0x38 targets
0x8193994 (= 0x0825C368 − (0x8327930 − 0x0825EF5C)) instead of
0x0825C368; execution runs away through 0x8193994… and faults at
0x8193A60. Trace at cave geometry (`compare_trace.py`): R@cave **PASS**,
exit regs identical to stock (r0 0x08339008, r1 0x060B7FD8, r2 2,
r3 0xFE00, SP 0x20008000), tail body 0x0825C368 executed from the image
exactly as on the stock side.

### (ii) 0x0828e328 — UC_ERR_INSN_INVALID (family ii)

First failing spec: capture idx 103, case 1000, cave 0x8326ABE.
Daemon R leg: nonreturn ×206 in capture (all cases), C leg 103/103 pass.
At-cave compare on the captured spec: R@cave **PASS** (the candidate
reaches its callee 0x81FC2E4 by a tail branch where stock calls it; the
executed body clobbers only non-compared registers r1–r3/r12; compared
registers, SP and memory all equal).

### (iii) 0x0822ba44 — total coverage collapse (family iii)

First failing spec: capture idx 113, case 1000, cave 0x838F914.
Daemon R leg: nonreturn ×206 (`did not return (instruction cap or wild
branch)`). At-cave trace: candidate completes, exit registers identical
to stock (r0 0xFFFFFFFF, r1 0x06091589, r2 3, r3 0x30003800, SP same);
full compare R@cave **PASS**.

### (iv) 0x081ce5f4 — div 1 (family iv)

Single divergent case in the whole corpus: capture idx 207, joint case
20000, call_model `{0x81E63E0: [0]}`, cave 0x8380AEC. Daemon: `fail r0
differs`. At-cave full compare on that exact spec: R@cave **PASS**.

## 3. Mechanism in runner-source terms

- Client contract: `ae2run_formed.run_case_rs` / `run_cases_rs` put
  `cand_addr` in the pair/pair_batch job when the candidate is relocated
  (Task OA), and compute `it_arms_cand` at that address.
- Daemon: `main.rs::pair_opts` / `run_pair_job` / `run_pair_batch_job`
  never read `cand_addr`; `formed::run_pair` and `run_pair_counted` pass
  the single `addr` for both sides. The field is dropped silently — no
  error, no log.
- The gate leg shares the fate: `oa_gate_driver` / `blob_gate_driver` set
  `ft.CAND_ADDR = cave`, and the gate's adjudication runs through the same
  pair jobs — hence gate comparable collapses (0/103 etc.) alongside the
  fn_diff faults.
- Relation to the adjacent findings: W2C's 0x0828F5BC residue (§8/§9 of
  RESULTS-P1-W2B) and PU Phase 2's 0x081CC2AC tail-exit attribution were
  both observed through pair jobs carrying a relocated candidate; this
  mechanism is a candidate root for both, but neither record is
  re-adjudicated here — stated as consistency, not proof.

## 4. Fix — landed in-tree, binary at a scratch pin (NOT production)

Minimal fix at the mechanism, in `decomp/tools/ae2run`:

- `src/formed.rs`: `run_pair` / `run_pair_counted` take a separate
  `cand_addr`; the candidate side runs
  `run_vma_filled(image, cand, cand_addr, …)` /
  `run_vma_counted(image, cand, cand_addr, …)`. Original side unchanged.
- `src/main.rs`: `run_pair_job` and `run_pair_batch_job` parse the job's
  `cand_addr` (default: `addr` when absent — non-relocated jobs behave
  exactly as before) and pass it through.
- No other job kind carries `cand_addr` in the client protocol; the
  semantic job is untouched.

Build discipline: source tree copied to
`~/workspace/airreps/oz-w4-scratch/build/tools/ae2run`, built there with
`build.sh --v2` (x86-64-v2 stamp, hostsig ce3fd0536697590d). **Fixed
binary: `~/workspace/airreps/oz-w4-scratch/build/tools/ae2run/target-v2/release/ae2run`,
md5 5414df0a9e4949219504ede17fd57ad7.** The production pin was never
overwritten (re-verified after all runs: 04d1e0385d22b83848f9284b2d49307e).
Production switch is a separate step owned elsewhere — not done here.

Proof package (all on the fixed binary unless stated):

- **Admission**: `gv_admit.py <fixed binary>` → **ADMITTED** (mini-parity
  8 records × 128 cases equal to the Python reference on every record;
  GM fail probe 36 comparisons, 0 mismatches).
- **Minimal reproduction**: the captured 0x0825EF5C case-1000 spec
  (§2(i)) — production daemon: R pair `nonreturn UC_ERR_EXCEPTION`;
  fixed daemon: identity pass, C pair pass, **R pair pass**
  (`p1w4/replay.py` both ways).
- **Control**: 0x0834615C fn_diff **IDENTICAL, comparable 97** on the
  fixed binary (regate_build_w4 control step).
- **Unit tests**: `cargo test --release arrival` on the fixed tree —
  4 passed, 0 failed.
- **40-job log-diff control**: no harness under that name exists in-tree
  (searched `tools/gl/`, RESULTS-GV) — not run; gv_admit's parity +
  fail-probe legs and the two controls below carry that load.

## 5. Generalisation — all 18 re-run on the fixed binary: 18/18 PASS

Drivers: `p1w4/regate_build_w4.py` (build-form 7) and
`p1w4/regate190_w4.py` (recovery-form 11) — the pz drivers with only the
pin assert, the daemon md5 and `AE2RUN_BIN`/`AE2RUN_HOST_OFF` pointing at
the scratch binary, and w4 account names. Standard unchanged: gate
exact-hold AND fn_diff IDENTICAL with joint_fail(a+b) == 0. Accounts:
`regate-w4-<tag>.json` ×7, `rec190-w4-<tag>.json` ×11 in p3b2s (plus
their `bgate-w4-*` / `bfndiff-w4-*` / `recgate-w4-*` / `recfndiff-w4-*`
artefacts; no pz account overwritten).

| record | family | gate (comp/base, fail, blocks) | fn_diff |
|---|---|---|---|
| 0x081cd37e | iv | 35/35, 0, 7/7 exact | IDENTICAL 97, joint 0 |
| 0x081d4440 | i | 122/122, 0, 13/13 exact | IDENTICAL 252, joint 0 |
| 0x0825ef5c | i | 113/113, 0, 4/4 exact | IDENTICAL 243, joint 0 |
| 0x0826c8e8 | iv | 97/97, 0, 6/6 exact | IDENTICAL 232, joint 0 |
| 0x0828d694 | ii | 35/35, 0, 1/1 exact | IDENTICAL 97, joint 0 |
| 0x0828e328 | ii | 103/103, 0, 1/1 exact | IDENTICAL 233, joint 0 |
| 0x082de898 | ii | 28/28, 0, 1/1 exact | IDENTICAL 89, joint 0 |
| 0x081ce5f4 | iv | 104/104, 0, 4/4 exact | IDENTICAL 234, joint 0 |
| 0x081d5cf0 | iv | 56/56, 0, 5/5 exact | IDENTICAL 118, joint 0 |
| 0x081e7abc | iv | 63/63, 0, 10/10 exact | IDENTICAL 125, joint 0 |
| 0x081fea6c | iv | 108/108, 0, 14/14 exact | IDENTICAL 238, joint 0 |
| 0x082156e4 | iv | 82/82, 0, 6/6 exact | IDENTICAL 212, joint 0 |
| 0x0822ba44 | iii | 113/113, 0, 9/9 exact | IDENTICAL 243, joint 0 |
| 0x08255fd8 | iii | 87/87, 0, 5/5 exact | IDENTICAL 222, joint 0 |
| 0x08257b20 | iv | 83/83, 0, 8/8 exact | IDENTICAL 212, joint 0 |
| 0x082603a0 | iii | 103/103, 0, 3/3 exact | IDENTICAL 233, joint 0 |
| 0x082a0d20 | iv | 40/40, 0, 9/9 exact | IDENTICAL 101, joint 0 |
| 0x082d5f30 | iii | 35/35, 0, 8/8 exact | IDENTICAL 97, joint 0 |

Accounting note: on 5 records the fn_diff comparable total is lower than
the pz account's (e.g. 0x0828E328: 233 vs 336). That is the pz count
inflating, not the fix losing cases: corpus (a) rows merge the two legs
by case name (`fn_diff_test.test_record` `by_name`); under the fault the
R leg's case names diverged from the C leg's, so each name counted once
per leg (206 rows for a 103-case corpus). On the fixed binary the names
align 1:1 (103). Divergent is 0 on every corpus of every record.

**No-regression sample**: the 26 set-(b) PASS records' fn_diff legs
re-run on the fixed binary (`p1w4/pass_sample_w4.py`, accounts in
`p1w4/passcheck/`): **26/26 IDENTICAL, comparable equal to the W1B
account on every record, joint_fail 0** — no standing PASS moved.

## 6. Verdicts per signature family

- (i) nonreturn UC_ERR_EXCEPTION, (ii) UC_ERR_INSN_INVALID, (iii) total
  gate-coverage collapse, (iv) small divergences div 1–7: **runner
  wrong, all four families, one mechanism** (§3). No candidate of the
  18 is convicted: every one passes the full standard on the fixed
  binary, and each representative passes the full compare at true cave
  geometry on the exact spec the production daemon faults (§2).
  Unexplained residue: **none** among the 18.
- The same dropped field is a candidate root for W2C's 0x0828F5BC
  residue and PU-P2's 0x081CC2AC tail-exit attribution (§3) — not
  re-adjudicated here.

**Populations the fix re-opens** (parent's rule): every verdict taken
through pair/pair_batch jobs with a relocated candidate on the broken
daemon — i.e. all OA relocated-gate verdicts (gate + fn_diff) produced
since the daemon took over the pair path, including FAILs beyond these
18 and any PASS whose candidate's placement-sensitive paths the entry
geometry happened not to exercise. Non-relocated (in-place) verdicts are
unaffected: absent `cand_addr`, behaviour is byte-identical, and the
26/26 sample above confirms it for the build-form PASS population.
The widened re-gate itself is NOT started here (per charter).

Token-savers: rtk 12 calls, ctx 0 calls
