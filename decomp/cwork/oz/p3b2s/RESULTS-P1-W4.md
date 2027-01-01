# RESULTS-P1-W4 — Task PR-P1-W4: R3 root cause (candidate leg faults on the production Rust daemon, 18 records)

Branch `oz-v8`, worktree `~/workspace/airreps/oz-wt`. Worker artefacts in
`decomp/cwork/oz/p3b2s/p1w4/`.

## HEADLINE (state: mechanism PROVEN for all 4 representative families; fix in progress)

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

## 4. Fix (in progress)

STATE NOTE (successor pickup): mechanism proven §2; fix = honour
`cand_addr` in `formed::run_pair` / `run_pair_counted` + parse it in
`main.rs` pair jobs (default = `addr` when absent, so non-relocated jobs
are byte-identical in behaviour). Then: scratch build (build.sh --v2 in a
copied tree, never the production pin), gv_admit, control 0x0834615C
IDENTICAL 97, re-run all 18 + a passing control sample on the fixed
binary. Sections below are filled as that lands.
