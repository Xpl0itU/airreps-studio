# STATE-PO — Task PO Phase 1: mimalloc host trial in Rust ae2run daemon

Branch po-mimalloc, worktree ~/workspace/airreps/po-wt, base origin/main 193fe2378.
Production daemon (resolver default, untouched): Blood 3244bc5e4d067de62ddc5fd1552c4347 (os-wt/oz-wt target-blood).
Boundaries: no Blood sources touched, no pin/resolver change, no ledger, no package, no flash.

## Phases
- [x] Setup: skills read, RESULTS-OS read, build.sh/gv_admit/ae2run_host read.
- [x] 1 baseline build: 2371976 B md5 c5e6a0ff64a81e9cc23ff500632632c8
- [x] 2 mimalloc build: 2635864 B md5 c773273a09f52bae71c906ef70ee0fa8, mimalloc 3.7.3 resolved
- [x] 3 admission: mimalloc REJECTED at 0x081cb500 (verbatim); baseline control REJECTED identically
- [x] 4 shadow (gr_bench workload): mim vs prod Blood 5/6 verdicts, divergence 0x081cb500 only; baseline vs prod identical 5/6 pattern; mim vs baseline 6/6
- [x] 5 benchmark: steady sem+cov mim slower both paired runs; RSS -9% consistent; wall split
- [x] 6 ctab-tool (pn-wt copy): cargo check with same integration EXIT 0
- [ ] Report ~/workspace/airreps/po-scratch/SHARD-P1.md
