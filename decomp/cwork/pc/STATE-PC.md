# STATE-PC — Phase 1 landing (worker, branch pc-landing, base f17cbfc17)

Status: IN PROGRESS — inventory phase.
Done: seeding read; RESULTS-OY + OY-A + OY-B read in full.
Findings so far:
- (a) 0x081d014c authoritative = oy-scratch/a/wt-p1afix files (C e3d5d581…, Rust bdb6e4e6…); main differs.
- (b) 0x082aeb40 authoritative = branch oi-fix (= nxoi-validation): src/app/082a/index_code_table_write.c e4b2ef17…, src/rust/index_code_table_write.rs 0f29273b…; main carries unfixed a8e1bda8…/436923b9….
- (c) 0x0823cce8: OC PULLED it, never edited (RESULTS-OC-P1B) — no OC fix text exists; GAP, land nothing.
- (c) other RAM records: authoritative = oy-scratch/b/raw/fix-p1b/p1c/p1d-tracked.patch + raw/fixed-src/*.c (C twins for 0823ca1c, 082827a8, 082d901c, 082deafc, 082dec90).
- Job 2 defect: fn_diff_test.py recover_c_source checks only src/app/<bank>/app_fn_<addr>.c, then stale lz cache, then git history. Named-clean C files (index_code_table_write.c) never reached; cache beats history.
Next: hash inventory for (d) oi-fix records + 0x08294340 + (e) tooling; then land per record-group commits; then Job 2 repair + proof; then push + verify.
