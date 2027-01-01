# OZ P3-INC-A — 0x0828f5bc: PH fix incorporated into oz-expansion and re-proved

Verdict: **PASS — the record joins the Phase-3 population at its shard-5 cave 0x8375260.**

## What was incorporated

Commit 193fe2378 (Task PH, on main) changes exactly one file: `decomp/src/rust/fn_0828f5bc.rs`
(19 insertions, 6 deletions; keep 0x0828f5a4 a `bl` call out of exit-tail position via an
unconditional volatile re-read of the +140 halfword, and arg3=0x102 on the zero-halfword path).
No C change in that commit.

Verified, not assumed:
- On-branch C twin `decomp/src/app/0828/app_fn_0828f5bc.c` md5 **b39f8c3466981a8f7dfe3410b8f05817** —
  byte-identical on oz-expansion, at 193fe2378, and on origin/main. Delta is Rust-only, as expected.
- On-branch Rust was the pre-fix form, md5 **7941ec106552380ab4296ae83b0afd74** (matches ASM-AUDIT-P1K5).
- Incorporated by targeted checkout of that one file from 193fe2378 (no merge of main).
  Resulting file md5 **763cb2f07130c73803982b345861825c** = 193fe2378's version, byte-identical.
  `p3inca/incorporated.diff` equals PH's own diff for the file (diff-verified, index lines excluded).

Concurrency note: the staged checkout was swept into the concurrent P3-LEDGER commit **ebd22ef2d**
on oz-expansion before this task's own commit. Verified by content, not by assumption:
`git show origin/oz-expansion:decomp/src/rust/fn_0828f5bc.rs` md5 = **763cb2f07130c73803982b345861825c**,
identical to 193fe2378's version. The fixed source stands on the branch; this task's commit carries
only this report and its evidence. No history rewritten, nothing reverted.

## Re-proof on this branch

Production Blood daemon pin re-verified before gating:
`decomp/tools/ae2run/target-blood/release/ae2run` md5 **3244bc5e4d067de62ddc5fd1552c4347**. ✓

### Leg (a) — in-place, PH's standing route (fn_diff_test, standing config gcc13@-Os, corpora a,b,c)

**IDENTICAL — 237 comparable, 0 divergent, 0 joint_fail.** Corpus a: 95 comparable / 0 divergent /
0 joint_fail. Corpus b: 142 / 0 / 0. Corpus c: untestable, no harvest file supplied (standing).
This reproduces PH's standing on main exactly (95+142=237). Evidence: `p3inca/fndiff-inplace-cleanenv.json`.

### Leg (b) — relocated at shard-5 cave 0x8375260 (ext-assignment-shard5.json, cave_len 154, span 116)

- Gate, P1-J5 method (NY recipe env rs=json c=o2, `oa_gate_driver`): **exact-hold PASS** —
  comparable **95** ≥ baseline 95, failures **0**, blocks **12/12**, verdict C-semantic
  (baseline: 95 comparable, 0 failures, blocks 12/12, tier C-semantic). Pre-fix P1-J5 measure was
  78/95, 1 failure, blocks 4/12. Evidence: `p3inca/gate.log`, `p3inca/account.json`.
- Gate, standing config (clean env): also exact-hold PASS — 95 / 0 / 12/12 (`p3inca/gate-cleanenv.log`).
- fn_diff at the cave, standing config (`oa_fn_diff`, corpora a,b,c): **IDENTICAL — 237 comparable,
  joint_fail(a+b) == 0** (a 95/0/0, b 142/0/0, c untestable). Evidence: `p3inca/fndiff-relocated-cleanenv.json`.

### One adjudicated artefact (reported, not hidden)

The first runs used the NY recipe env for fn_diff as well and returned DIVERGENT 17 in corpus a
(in-place and at the cave; `p3inca/fndiff-inplace.json`, `p3inca/fndiff-relocated.json`). Every one of
the 17 divergent cases is **C-leg fail/absent vs Rust-leg pass** — the Rust leg passes all cases
including all-one; the C twin built with NY_C_OPT=-O2 fails all-one vs stock (r0 differs) and is absent
on the 16 steering/joint cases around offsets +140/+41. The C twin's standing config is gcc13@-Os
(the fn_diff record block itself declares `build: gcc13@-Os`), and under that config the C leg passes
all 237 in both positions. The -O2 C build is a build artefact of the fn_diff leg, not a defect in the
incorporated source and not a contradiction of PH's proof: PH's route is the standing config, and it
reproduces exactly here. (The recipe-env tally 95/17/0 coincidentally equals PH's pre-fix tally in
count; the direction is opposite — pre-fix the Rust leg failed those case slots, here the -O2 C leg does.)

## Disposition

Every leg passes on the fixed source. Under the maintainer's automatic-inclusion rule
(2026-12-31 23:38), **0x0828f5bc joins the Phase-3 build population at its shard-5 cave 0x8375260**.
P1-J5's FAIL for this record was measured on the pre-fix source and is superseded by this re-proof.
Ledger untouched. Nothing published, nothing flashed.

Evidence: `decomp/cwork/oz/p3inca/` (account.json, run_p3inca.py, incorporated.diff, gate/fndiff
JSON for both env variants; the raw .log files are gitignored by repo convention and remain in the
worktree only — every tally they contain is carried in account.json and the JSON outputs).
