# STATE-PO — Task PO Phase 1: mimalloc host trial in Rust ae2run daemon

Branch po-mimalloc, worktree ~/workspace/airreps/po-wt, base origin/main 193fe2378.
Production daemon (resolver default, untouched): Blood 3244bc5e4d067de62ddc5fd1552c4347 (os-wt/oz-wt target-blood).
Boundaries: no Blood sources touched, no pin/resolver change, no ledger, no package, no flash.

## Phases
- [x] Setup: skills read, RESULTS-OS read, build.sh/gv_admit/ae2run_host read.
- [ ] 1 baseline build (build.sh --v2, scratch copy)
- [ ] 2 mimalloc build
- [ ] 3 admission gv_admit (candidate + baseline control)
- [ ] 4 shadow vs production Blood
- [ ] 5 benchmark baseline vs mimalloc x2 runs
- [ ] 6 ctab-tool compile-check note
- [ ] Report ~/workspace/airreps/po-scratch/SHARD-P1.md
