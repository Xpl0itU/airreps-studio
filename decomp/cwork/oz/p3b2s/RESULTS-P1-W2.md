# RESULTS-P1-W2 — 0x0828f5bc instrument discrepancy (CHECKPOINT, gate verdict deferred)

**Status: STOPPED at the daemon pin, per brief + coordinator
note (2027-01-01).** oz-wt's in-tree ae2run v2 binary is md5
`c5e6a0ff64a81e9cc23ff500632632c8`, not the production pin
`32ef6f1f67b95a773cbee8759916a6a1`. Cause, verified:
oz-wt's `decomp/tools/ae2run/src/runner.rs` predates PQ's
tail-exec landing (no `tail_exec` / `call_arrival_decode`,
diff vs the pin's source tree in fork-rewrite), so an
in-worktree `build.sh --v2` reproduces c5e6a0ff…, not the
pin. No gate verdict in this report is taken on c5e6a0ff….
The coordinator lands PQ's tail-exec source + resolver flip
into oz-v8 as a separate step; Step 2 re-dispatches on the
corrected tree. The mechanism work below does not depend on
the pin and stands; the two preliminary fn_diff runs noted
were taken with `AE2RUN_BIN` pointed at the pin binary
itself (fork-rewrite path, md5 verified 32ef6f1f… before
the run) and are labelled preliminary for that reason.

## Provisional verdict: A — the standard instrument, as invoked, is wrong

Mechanism is proven at code level (§1) and reproduced
(§2). Final A-confirmation (instrument fix + re-gate under
the fixed standard instrument on the corrected tree) is
the re-dispatch's job; the fix is specified in §4, not yet
applied.

## 1. Instrument diff — there are not two instruments

`oa_fn_diff.py` is the only relocated fn_diff. The
"cleanenv variant" is the same file run with a different
process environment. Concrete chain:

- `p3b2s/regate190.py`, `recipe_env()` (snapshot-6): for
  0x0828f5bc, rs=json / c=o2 → env `{RUSTC_BOOTSTRAP: 1,
  NY_RS_TARGET_DIR: …/ny-json-scratch, NY_C_OPT: -O2}`;
  `do_record()` passes that same env to BOTH
  `oa_gate_driver.py` and `oa_fn_diff.py`. B2S §3's
  "standard oa_fn_diff" run is this invocation
  (`p3b2s/rec190-0828f5bc.json`: `recipe_env.NY_C_OPT=-O2`).
- `p3inca/run_p3inca.py` used the identical ENV for its
  first runs (DIVERGENT 17, `p3inca/account.json:inplace` /
  `fndiff`) and no NY env for the "cleanenv" runs
  (IDENTICAL 237, `account.json:inplace_cleanenv` /
  `fndiff_relocated_cleanenv`). Same tools, same cave
  class; only env differs.
- The env bites in `cwork/tools/cprobe.py`,
  `compile_obj()` (~L105–115): `_ny_opt =
  os.environ.get("NY_C_OPT") or opt` — the env var
  silently overrides the opt level of EVERY C compile in
  the process. Its own comment: "Task NY (worktree-only
  experiment hook, NOT part of the standing recipe)".
- `cwork/tools/fn_diff_test.py`: `resolve_record()` L155
  declares the record's build `gcc13@-Os`;
  `compile_candidates()` passes that opt to the compile,
  and corpus-(a) `adjudicate()` compiles through the same
  cprobe path. With `NY_C_OPT=-O2` set, fn_diff's **C
  reference leg is compiled -O2 instead of its declared
  -Os** — the reference itself moves. The Rust leg is
  unaffected in kind (its recipe env is its own).
- `cwork/tools/oa_fn_diff.py` (114 lines) adds only the
  relocation wrappers (L34–95: `make_relocated_compile`,
  CAND_ADDR toggling); it does no env handling and
  inherits the caller's env verbatim.

Source form adjudicated: identical in every run. Fixed
Rust `decomp/src/rust/fn_0828f5bc.rs` md5
`763cb2f07130c73803982b345861825c` in oz-wt = ph-wt =
commit 193fe2378 (PH fix: tail-branch exit + arg3=0x102);
pre-fix form md5 `7941ec106552380ab4296ae83b0afd74`.
C twin unchanged by PH (md5
`b39f8c3466981a8f7dfe3410b8f05817`, INC-A). PH gated the
fixed source IDENTICAL 237/237 standing (no NY env) on
main — consistent with the cleanenv runs, not with B2S.

## 2. Divergent-case evidence (full)

All divergent cases are corpus a; corpus b 142/142 clean
in every run; joint_fail(a+b)=0 everywhere. Every case is
**C-leg fail/absent vs Rust-leg pass** — the Rust leg
passes all 237 in both envs, in-place and at the cave.

- The one real divergence: case `all-one`, c_status
  `fail`, c_detail `r0 differs`, r_status `pass`.
- The other 16 (Blood daemon; B2S + INC-A accounts,
  identical lists): c_status `absent`, r_status `pass` —
  `joint@0828f60c:arg0=0xffffffff,arg1=0x60,fld2:140=0x0,
  fld2:41=0x1`; `joint@0828f620:arg0=0xffffffff,arg1=0x60,
  fld2:140=0x0,fld2:41=0x1,ret0x828f5a4=0x0`;
  `steer-scalar(2, 140)={0,1,16,3,32,5,8}` (7);
  `steer-scalar(2, 41)={0,1,16,3,32,5,8}` (7).
  Mechanism of "absent": corpus-a steering is generated
  only for a leg with no failure (PH RESULTS-PH.md §Item1:
  `gi_formed` gates steering on `fail_detail is None`).
  The -O2 C leg fails all-one, so its 16 steered/joint
  cases are never generated; the clean Rust leg generates
  and passes them. They are a shadow of the one failure,
  not 16 further divergences.
- C-leg solo control (preliminary, pin daemon via
  AE2RUN_BIN; script `p1w2/c_leg.py`): C twin adjudicated
  alone vs stock, in-place — with `NY_C_OPT=-O2`: 79 cases
  generated, 78 pass / 1 fail (`all-one`, `r0 differs`);
  clean env: **95/95 pass**. The -O2 C twin diverges from
  stock on its own; no Rust leg is involved.
- C compile evidence: standing -Os blob 196 B sha256
  `ce79323d26a7109b…`; NY_C_OPT=-O2 blob 196 B sha256
  `0e193393409a7bd1…`; 172 of 196 bytes differ (the cprobe
  object filename still says `_Os` in both — the override
  is invisible in artefacts). Input driving all-one: the
  formed all-ones profile (all scalar fields/args at
  all-ones values); on that input the -O2 codegen's
  returned r0 differs from stock's, the -Os codegen's
  does not.
- Preliminary reproduction (pin daemon, pre-fix
  instrument, recipe env, cave 0x838fc08;
  `p1w2/fndiff-cave-recipeenv-prefix.json`): DIVERGENT,
  comparable 237, joint 0, **16 divergent** — the same
  list minus `joint@0828f620` (a steering-generation
  difference between the Rust and Blood daemons; the
  all-one failure and the absent-shadow shape are
  identical). B2S's Blood count is 17.

## 3. Controls — designed, partly run, rest deferred

Designed for the re-dispatch, all at cave 0x838fc08 on
the corrected tree's pin daemon:

(i) Identity: stock bytes vs stock bytes through
    oa_fn_diff's relocation wrappers, corpus-b case set
    (script `p1w2/identity.py`, written, NOT run — daemon
    work stopped on the coordinator note). Any divergence
    convicts the instrument.
(ii) C twin vs stock: DONE solo (§2): -O2 fail / -Os pass.
    To be re-run as a pair leg under the fixed instrument.
(iii) Fixed Rust vs stock: passes all 237 in both envs
    in every fn_diff run on file (INC-A cleanenv at cave
    0x8375260 and in-place; B2S recipe-env run's r_status
    column at 0x838fc08). Formal re-gate at 0x838fc08 under
    the fixed instrument is the re-dispatch's verdict leg.
Known-divergent control for the fix proof (re-dispatch):
the pre-fix Rust source (md5 7941ec10…) at the cave under
the fixed instrument must still DIVERGE (PH baseline:
r-leg fails, opposite direction) — the fix must not make
everything pass.

## 4. Fix specified (not applied — proof needs the pin)

Verdict-A fix, minimal, in the instrument's own source:
`oa_fn_diff.py` pops `NY_C_OPT` and `NY_C_EXTRA` from
`os.environ` at startup (before `fn_diff_test` compiles
anything), with a comment naming this case. fn_diff's C
leg is a reference built at the record's declared build;
the NY recipe env is the gate driver's candidate-compile
input, never fn_diff's. Runners (regate190.py class) may
keep passing the env; the instrument stops letting it
move the reference. Re-gate then runs the exact B2S
invocation (recipe env present) at 0x838fc08: record
joins the rebuild population only on exact-hold TRUE
(already TRUE in B2S's gate leg) + fn_diff IDENTICAL +
joint 0 under the fixed instrument.

## 5. What is NOT claimed

No final PASS/FAIL for the record is delivered here. The
record stays OUT of the rebuild population until the
re-dispatch's fixed-instrument re-gate on the corrected
tree. No other record's clearing is impugned by this
mechanism unless its fn_diff leg also ran with
NY_C_OPT set — that census is the re-dispatch's first
step (regate190 ran all 190 under recipe env; any record
whose snapshot-6 c_recipe is o2/o3 and whose C twin is
opt-sensitive could carry the same shadow; passers are
unaffected in the safe direction only if their C leg
passed at the wrong opt level too — to be checked, not
assumed).

Evidence in `decomp/cwork/oz/p3b2s/p1w2/` (scripts +
preliminary run JSON). Daemon wall: §Status.
