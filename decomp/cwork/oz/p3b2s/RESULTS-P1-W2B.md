# RESULTS-P1-W2B — 0x0828f5bc instrument mechanism proven,
# fix landed, census, re-gate

Branch `oz-v8`, worktree `~/workspace/airreps/oz-wt`.
Daemon for every verdict in this report: the production
Rust ae2run, `decomp/tools/ae2run/target-v2/release/ae2run`,
md5 **32ef6f1f67b95a773cbee8759916a6a1** (verified before
gating; resolver defaults to rust in oz-wt per P1-W0). Where
an older verdict's provenance matters it is named in full:
the B2S / P3-INC campaign verdicts were taken on the
outgoing daemon, pin md5 3244bc5e4d067de62ddc5fd1552c4347.

## HEADLINE: 0x0828f5bc — OUT

Re-gate at cave 0x838fc08 under the FIXED standard
instrument (§5): gate leg exact-hold **FALSE** (94/95,
1 failure, blocks 10/12) and fn_diff **DIVERGENT**
(comparable 237, 1 divergent case, joint_fail(a+b) 0),
reproduced identically on a second fn_diff run. The
record does **not** join the rebuild population (stays
578, not 579). The remaining divergence is a single
Rust-leg case, named in full in §5 — it is not the
NY_C_OPT artefact: that artefact's 16-case C-side shadow
is gone under the fix (17/16 divergent → 1), and the one
remaining case fails in the opposite direction
(c pass / r fail) in both the gate leg and fn_diff.

## 1. Mechanism recap

One fn_diff instrument (`cwork/tools/oa_fn_diff.py`); the
"cleanenv" runs differed only in process env.
`p3b2s/regate190.py:recipe_env()` sets `NY_C_OPT=-O2`
(0x0828f5bc's snapshot-6 C recipe) and passes it to
oa_fn_diff; `cwork/tools/cprobe.py:compile_obj()` lets
NY_C_OPT silently override every C compile in the
process, while `fn_diff_test.py:resolve_record()` declares
this record `gcc13@-Os` — so B2S's fn_diff C-reference leg
was compiled -O2 instead of -Os: the reference moved, not
the record. All 17 divergent cases in the B2S account are
corpus-a C-leg artefacts (1 real all-one C fail at -O2;
16 absent-shadow cases the failing C leg never steered);
C-leg solo: -O2 → 78 pass / 1 fail, clean env → 95/95
pass; fixed Rust source md5 763cb2f0… identical in oz-wt /
ph-wt / main, PH-gated IDENTICAL 237 standing (outgoing
daemon, pin 3244bc5e…). Full derivation: RESULTS-P1-W2.md.

## 2. Identity control (job 1)

Script `p1w2/identity.py` (stock bytes vs stock bytes at
cave 0x838fc08 through oa_fn_diff's relocation wrappers,
corpus-b case set), run pre-fix, clean env and with
`NY_C_OPT=-O2` (full logs
`p1w2b/identity-prefix-cleanenv.log`,
`p1w2b/identity-prefix-nyc.log`):

- clean env: in-place 142 cases, tally {(pass, pass): 142},
  divergent 0; at-cave 142, {(pass, pass): 142}, divergent 0.
- `NY_C_OPT=-O2`: identical output — in-place 142/142 pass,
  at-cave 142/142 pass, divergent 0.

No divergence in either env: the instrument invocation is
not convicted by the identity control (expected — the
identity pair bypasses compilation; the leak lives in the
compile path, proven by the C-leg solo control in W2 §2
and by control (iii) below). Post-fix identity under
deliberate `NY_C_OPT=-O2`: same clean output
(`p1w2b/identity-postfix-nyc.log`), §4(i).

## 3. The fix (job 2)

Commit `bdcb04e` on oz-v8. `cwork/tools/oa_fn_diff.py`
pops `NY_C_OPT` and `NY_C_EXTRA` from `os.environ` at
startup (module load, before fn_diff_test compiles
anything), with a comment naming the mechanism:

```diff
+import os
+
+# Task PR-P1-W2B instrument fix: fn_diff's C leg is a reference
+# compiled at the record's declared build (fn_diff_test
+# resolve_record). The snapshot-6 recipe env a caller passes
+# (NY_C_OPT / NY_C_EXTRA, e.g. regate190 recipe_env) must never
+# move that reference: cprobe.compile_obj lets NY_C_OPT silently
+# override every C compile in the process, which is how
+# 0x0828f5bc's C reference was compiled -O2 instead of its
+# declared gcc13@-Os and diverged from stock on its own. The
+# gate driver's own recipe-env compile is by design and is a
+# different process; here the env is dropped at startup.
+os.environ.pop("NY_C_OPT", None)
+os.environ.pop("NY_C_EXTRA", None)
+
 import fn_diff_test as fdt  # noqa: E402
 import oa_reloc  # noqa: E402
```

The GATE driver's intentional recipe_env use is untouched:
`oa_gate_driver.py` is a separate process and still
compiles the candidate under the snapshot-6 recipe env, by
design. Only fn_diff's independent reference declaration
is now immune to the caller's env. Runners (regate190.py
class) may keep passing the env; the instrument no longer
lets it move the reference.

Derivative copy: `p3b2s/blob_fn_diff.py` (the campaign's
blob-form variant of the same instrument, used by
regate_build legs) does not import oa_fn_diff, so the
identical pop + comment was applied there too (same
commit); without it the §6 census re-runs of the
build-form legs would still leak.

## 4. Fix proof on controls (job 3)

All at cave 0x838fc08, production Rust daemon pin
32ef6f1f…, evidence in `p1w2b/`.

(i) **Identity under the fixed instrument with
    `NY_C_OPT=-O2` deliberately set**: clean — in-place
    142/142 (pass, pass), at-cave 142/142, divergent 0
    (`identity-postfix-nyc.log`).

(ii) **Known-divergent control still diverges**: the
    PRE-FIX form of 0x0828f5bc's Rust port (md5
    `7941ec106552380ab4296ae83b0afd74`, taken from
    `193fe2378^:decomp/src/rust/fn_0828f5bc.rs`, the form
    PH convicted; saved as `p1w2b/fn_0828f5bc-prefix.rs`),
    swapped in as the standing source and run through the
    fixed oa_fn_diff with `NY_C_OPT=-O2` set: **DIVERGENT**,
    comparable 237, 16 divergent cases, joint 0 — direction
    r-leg (all-one: c pass / r nonreturn
    `UC_ERR_INSN_INVALID`, plus its 15 absent-shadow cases).
    The fix does not make everything pass. Standing source
    restored and re-verified md5 763cb2f0… after the run
    (`fndiff-prefix-control.json`).

(iii) **C-leg solo under the fixed instrument with
    `NY_C_OPT=-O2` set** (`p1w2b/c_leg_fixed.py`: imports
    oa_fn_diff — applying the startup pop — then runs
    W2's `c_leg.py c` unchanged): **95/95 pass**, all-one
    pass (`cleg-postfix-nyc.log`). The declared -Os
    reference is restored; contrast W2 §2 pre-fix:
    -O2 → 78 pass / 1 fail.

## 5. Re-gate of 0x0828f5bc (job 5)

Exact B2S invocation form at cave 0x838fc08, recipe env
present (`RUSTC_BOOTSTRAP=1`, `NY_RS_TARGET_DIR`,
`NY_C_OPT=-O2`), fixed instrument, production Rust
daemon (evidence `p1w2b/regate-gate.log`,
`p1w2b/regate-fndiff.json`, repeat `regate-fndiff2.json`):

- Gate leg (oa_gate_driver, recipe env by design):
  comparable **94** / baseline 95, failures **1**,
  blocks **10/12**, verdict FAIL — fail_detail:
  `joint steering joint@0828f620:arg0=0xffffffff,
  arg1=0x60,fld2:140=0x0,fld2:41=0x1,ret0x828f5a4=0x0:
  r0 differs`. Exact-hold **FALSE** (B2S had TRUE 95/95
  on the outgoing daemon, pin 3244bc5e…).
- fn_diff leg (fixed oa_fn_diff): **DIVERGENT**,
  comparable 237, divergent **1**, joint_fail(a+b) **0**.
  The single divergent case, in full:
  corpus a, case
  `joint@0828f620:arg0=0xffffffff,arg1=0x60,fld2:140=0x0,
  fld2:41=0x1,ret0x828f5a4=0x0` — c_status **pass**,
  r_status **fail**, r_detail `r0 differs`.
  Reproduced byte-identically on a second run.
- Verdict: **OUT**. Not a full clean PASS, so the record
  does not join the rebuild population (population stays
  578 placed). What changed vs B2S: the NY_C_OPT artefact
  is eliminated (16 C-side shadow cases gone, C leg
  passes all 95 corpus-a cases including all-one), and
  what remains is one genuine Rust-leg divergence on
  this production daemon, visible independently in both
  legs (gate joint-steering and fn_diff corpus a fail
  the same case with the same detail). On the outgoing
  daemon (pin 3244bc5e…) the same Rust form passed this
  case (PH IDENTICAL 237; B2S cleanenv IDENTICAL) — the
  divergence is daemon-visible; the verdict here is
  taken on the production pin, per the brief. Root-cause
  of the single-case r0 difference is not adjudicated
  in this task; it is named, reproducible, and blocks
  clearing.

## 6. Census — blast radius (job 4)

Derivation. A record's fn_diff leg is affected iff the
runner passed a `NY_C_OPT` that differs from fn_diff's
own declared recipe for that record. Declared recipe:
`fn_diff_test.resolve_record()` — the ledger proof's
`chain recipe <cc>@<opt>` when present, else
`gcc13@-Os`. Runner env: `recipe_env()` in
regate190.py / regate_build.py / p3incb/run_gates.py sets
`NY_C_OPT=-O2` / `-O3` exactly when the snapshot-6
`c_recipe` is o2 / o3, and nothing when it is
standing / recipe-noop. No runner in scope sets
NY_C_EXTRA. Counted over the campaign populations:

- rec190 (190): **188 affected, 2 unaffected by
  construction** — unaffected: 0x081eb1b8 (c_recipe
  standing), 0x0835e2b0 (recipe-noop); neither run set
  NY_C_OPT at all.
- regate_build (42): **37 affected, 5 unaffected** —
  unaffected: 0x081d4440, 0x081dc1c0 (standing),
  0x0828ca60, 0x08294d14, 0x082ddb98 (recipe-noop).
- regate_build_rust (12 further legs of regate_build
  records, re-run later under the same recipe env on the
  production Rust daemon): **12 affected**.
- p3incb (28 records): **25 affected, 3 unaffected**
  (0x081e61a8 standing; 0x081f4838, 0x08254a7c
  recipe-noop). Plus the p3incb control 0x0834615c, not a
  population record: its in-place fn_diff_test leg also
  ran under NY_C_OPT=-O2 (affected by construction);
  re-run under the fixed instrument in §6 note.
- p3inca: the single record 0x0828f5bc, affected; it is
  the §5 re-gate itself.

Total affected legs re-run under the FIXED instrument,
same candidate form / cave / recipe env as the original
leg (gate-form oa_fn_diff for rec190 + p3incb;
blob-form blob_fn_diff for regate_build +
regate_build_rust): **263 legs** (188 + 37 + 12 + 25
p3incb + 1 p3incb control leg), runner
`p1w2b/census.py`, accounts `p1w2b/census/acc-*.json`.

CENSUS_TABLE_HERE

Token-savers: rtk N calls, ctx M calls

---

# CHECKPOINT ADDENDUM — PR-P1-W2C (2027-01-01, PAUSE)

**This addendum supersedes §6's census status and the
"root-cause not adjudicated" note in §5. The campaign is
PAUSED by the maintainer's order (2027-01-01 20:41 CET):
no new gate runs, no new ae2run launches. All of this
task's in-flight drivers were stopped; the state below is
the exact on-disk state a successor picks up cold.**

## 7. Census — exact state at pause

Scope correction to §6: `census.py:legs()` enumerates
299 legs today, of which 11 are exact duplicates (the
rec190-rust-* accounts re-state 11 rec190 legs, same
cave/env) and 1 is the p3incb control 0x0834615c, whose
account carries no cave (its original leg was in-place;
handled separately below). **Unique runnable legs: 287**
(rec190 188, regate_build 37, regate_build_rust 37,
p3incb 25). §6's "263" undercounted regate_build_rust
(37 rust-daemon accounts exist, not 12).

- **Final verdicts on disk: 268 of 287.**
  By camp: rec190 184/188, regate_build 37/37,
  regate_build_rust 22/37, p3incb 25/25.
- **Remaining: 19 legs, no verdict.** rec190 (4, all
  1,200 s timeouts under host contention, no verdict
  produced): 0x081ce5f4 (its solo re-run was the leg
  killed by this pause; its timeout acc is preserved in
  `p1w2b/census/acc-concurrent/` and deliberately NOT
  restored, so the leg reads as unfinished),
  0x081ff6d4, 0x08277cc4, 0x082840a4.
  regate_build_rust (15, never run): 0x081cd37e,
  0x081ec070, 0x0820fc80, 0x0822f010, 0x0826c8e8,
  0x0828b2fc, 0x082abf16, 0x082c0948, 0x082cacec,
  0x082d5528, 0x082de898, 0x0833d9ee, 0x083555cc,
  0x0835e978, 0x08364062.
  Resume command (when the pause lifts), serial, skips
  every leg that already has a verdict:
  `census_solo.py` with no args (driver:
  `p1w2b/census_solo.py`; run under batch-run from
  `decomp/` with the decomp-tools venv python).
- **Verdict pairs over the 268 completed legs**
  (old → fixed-instrument, production Rust daemon pin
  32ef6f1f…): IDENTICAL→IDENTICAL 182,
  IDENTICAL→DIVERGENT **76**, DIVERGENT→DIVERGENT 10,
  DIVERGENT→IDENTICAL 0. **Population-relevant flips:
  76, all in the losing direction** — 76 records that
  held IDENTICAL under their original (env-affected,
  mostly outgoing-daemon) fn_diff legs are DIVERGENT
  under the fixed instrument on the production daemon.
  Per-record adjudication of these 76 has NOT been done
  and must not be assumed to be one mechanism (the
  §8 adjudication shows at least one daemon-side
  artefact class exists). This is the census's headline
  open item, ahead of the 19 unfinished legs.
- Control leg: 0x0834615c re-run under the fixed
  instrument at its own entry as cave, recipe env
  {NY_RS_OPT=3, NY_C_OPT=-O2} present: **IDENTICAL,
  comparable 97** (`p1w2b/census/control-0834615c.json`).
  The env leak does not move this control either way.

## 8. 0x0828f5bc re-gate residue — ADJUDICATED

§5's single remaining divergence is taken to ground
truth. Verdict for the record stays **OUT** (see the
clearing rule at the end of this section).

The case (both legs, same case, same detail):
corpus a, `joint@0828f620:arg0=0xffffffff,arg1=0x60,
fld2:140=0x0,fld2:41=0x1,ret0x828f5a4=0x0` — c pass /
r fail, `r0 differs`. Joint target 0x0828f620 is the
stock `cmp r5, #0` after the initialiser call at
0x0828f618; the case steers the initialiser
0x0828f5a4's return to 0, with arg0=0xffffffff,
arg1=0x60, struct (arg2) byte +41 = 1 and halfword
+140 = 0. On that input stock stores 0x102 at +140,
calls the initialiser, and on its steered 0 return
stores byte 1 at +142 and returns 0.

Evidence (all in `p1w2b/`):
- **Confirmation re-runs reproduce it.** Gate leg
  (oa_gate_driver, recipe env, cave 0x838fc08):
  FAIL, comparable 94/95, failures 1, blocks 10/12,
  fail_detail identical to §5
  (`regate-gate-confirm.log`). fn_diff corpus a via the
  capture harness: C leg 95/95 clean, R leg fails only
  this case (`capture-joint.log`, `capture-joint2.log`,
  `capture-joint3.log`).
- **Captured spec** (capture_joint.py): regs
  r0=0xffffffff, r1=0x60, r2=0x30003000,
  r3=0x30005900; call_model `{0x0828f5a4: [0]}`
  (per-target, no site keys); pokes {}.
- **Identity replay passes**: the captured spec replayed
  stock-vs-stock through the same daemon run_case:
  PASS. Pair replay (stock vs relocated Rust): FAIL
  `r0 differs`. Pair replay with model `[0, 0]`: FAIL.
  Pair replay with the Rust blob compiled IN-PLACE
  (entry-linked, CAND_ADDR unset): FAIL. So the failure
  is candidate-side and not relocation-specific.
- **Ground truth, independent of the daemon**
  (probe_joint.py, Unicorn, stock bytes at entry vs the
  oa_fn_diff-compiled Rust blob at the cave, callees
  abstracted identically on both sides — 0x0828d860 →
  0x1234, log callees → 0, 0x0828f5a4 → 0 steered):
  **fully equal** — r0 = 0 both sides, +140 = 0x102,
  +142 = 1, identical call sequences, on both the
  report branch (struct 0x20001000) and the no-report
  branch (struct 0x20000000). The compiled Rust blob
  (blob-0828f5bc-rust-cave.bin, 172 B, disassembled in
  this task) calls the initialiser with BL at both of
  its two callsites (0x838fc7a, 0x838fc96) — no tail
  branch — and returns the initialiser's result on
  every path; under a steered 0 it returns 0.
- **Classification: remaining instrument artefact.**
  Mechanism, as far as the evidence reaches: the
  production daemon applies the per-target
  callee-return model {0x0828f5a4: [0]} to the original
  side (identity passes; the C candidate, whose source
  has a single callsite to the initialiser like stock,
  passes) but the steered return does not reach the
  Rust candidate's executed callsite — the Rust form
  splits the initialiser call into two callsites
  (had-halfword path and stored-0x102 path), a shape
  neither stock nor the C twin has — so the candidate
  side runs with an unsteered initialiser return and
  its r0 differs. On the outgoing daemon (pin
  3244bc5e…) the same source passed this case (PH
  IDENTICAL 237; B2S cleanenv IDENTICAL): the artefact
  is production-daemon-visible. It is NOT record
  sensitivity: with the model applied to both sides
  (Unicorn ground truth) the record is identical on
  the case, in full (r0 and both writes).
- **Clearing rule applied, no special-casing**: the
  brief clears the record only if both legs come back
  fully clean under the fixed standard instrument on a
  confirmation re-run. They do not (gate 94/95, fn_diff
  1 divergent case, reproduced). **0x0828f5bc stays
  OUT; the rebuild population stays 578.** The residue
  is named exactly: one corpus-a joint case,
  joint@0828f620 (above), a daemon call-model artefact
  against a two-callsite candidate. Clearing path for a
  successor: fix or work around the daemon's
  candidate-side per-target call-model application for
  multi-callsite candidates, then re-run both legs
  under the fixed standard instrument; no record-side
  change is indicated by any evidence in this task.

## 9. What is next (successor, after the pause lifts)

1. Finish the 19 census legs (§7 list;
   `census_solo.py` no-args under batch-run).
2. Generate the full census table (every leg: camp,
   addr, declared recipe, NY_C_OPT it ran under, old
   verdict, fixed-instrument verdict, flip flag) from
   `p1w2b/census/acc-*.json` — NOT yet generated; §7's
   counts are computed from those accs and are the
   interim table.
3. Adjudicate the 76 IDENTICAL→DIVERGENT flips
   per record (ground-truth first, as in §8; expect at
   least the §8 artefact class and the r-nonreturn
   class to appear; do not bulk-flip standings without
   per-class proof).
4. 0x0828f5bc: instrument-side fix per §8, then
   confirmation re-gate; record stays OUT until both
   legs are fully clean.

Token-savers: rtk 7 calls, ctx 0 calls
