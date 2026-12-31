# STATE-B — Task OJ Worker B — FINAL HANDOVER

## Verdict: port EQUIVALENT on all legs run. No divergence attributable to the OJ port.

## Phase 3 — build
- GAP: STATE-A.md / DELTA-A.md named in brief do not exist on disk.
- Fix #1 (only fix): blood-candaddr/main.blood was byte-identical to
  pristine — Worker A's patch had not been applied to the working copy.
  Applied blood-candaddr.patch to the oj-scratch copy only (clean).
  Built sources == patch exactly; no regeneration needed.
- Build: cd blood-candaddr && ~/workspace/tools/blood-0.0.28/blood build --release
  -> clean first try. Binary: blood-candaddr/ae2run, 1,996,480 B,
  md5 3244bc5e4d067de62ddc5fd1552c4347,
  sha256 b1540270ab5ca28ea19ad962c0e3012c55519f81d8e6928a57c764b4773e95b6.
  Detail: BUILD-A.md. env -i exit 0; ldd libm/libc only.
- Smoke: in-place pair pass; relocated pair (cand_addr=0x0832641e) pass.
- Composed audit daemon: nxoa-daemon-src/target-v2/release/ae2run,
  md5 44506103fee29d3fa5b60304ab0f8e9c verified on disk (no rebuild).

## Phase 4 — differential (artefacts: oj-scratch/diff/)
1. NZ workload (nz5.jsonl, 474,071,360 guest insns/pass): 5 passes per
   daemon, OD compare.py ALL EQUAL 5/5; raw bytes differ ONLY in
   elapsed_ms values (elapsed-normalised raw identical 5/5).
2. Shadow: P3A real-stream (init + 94 jobs: default22 cover22 pair22
   pair_batch22 probe6 over 22 records, production harness construction),
   fresh-daemon-per-job (drive2.py), both daemons. 88/94 identical; the 6
   probe jobs differed ONLY in spawn-error text (llvm-nm absent from
   driver PATH): Rust "No such file or directory (os error 2)" vs Blood
   "io error" — proven pre-existing in the UNMODIFIED pristine Blood
   binary (same text) and a documented RESULTS-OD/OH exception class.
   Re-run with llvm-nm on PATH: probe 6/6 EQUAL raw-identical.
   Net substantive: 94/94.
3. Relocated gates (oa_gate_driver.py + tier1-manifest, AE2RUN_BIN swap
   only): run in oa-wt (branch oa 683f45692) because nxoa-wt's manifest
   sources for convicted records are OI's FIXED sources (both daemons
   pass those, 7/7 matched there too — artefacts gates-nxoifix/).
   In oa-wt with ORIGINAL convicted twins, BOTH daemons, identical:
   - 0x081ddc9c C-semantic comp35 fail0 blocks5/5
   - 0x081ecfe8 C-semantic comp29 fail0 blocks11/11
   - 0x08202fd0 C-semantic comp103 fail0 blocks4/4
   - 0x0820ebcc C-semantic comp87 fail0 blocks5/5
   - 0x0821283c FAIL comp79 fail24 blocks5/5, "case all-one: memory writes differ (['win_00000000'])" — matches NX-OA §3 exactly
   - 0x08298d18 FAIL comp0 fail18 blocks0/3, "case all-one: r0 differs" — matches NX-OA §3 exactly
   - control 0x0834615c fn_diff IDENTICAL [a:35] under both.
   Leg3: 7/7 match, convictions reproduced in the same way.

## Commands (exact)
- NZ: rawdrive.py <bin> nz-scratch/od/p2b/diff/nz5.jsonl (run_nz.sh); Rust env AE2RUN_POOL=0 AE2RUN_JOBS_PAR=0.
- Shadow: drive2.py <bin> nz-scratch/od/p3a/jobs/real-stream.jsonl (run_shadow.sh); probe rerun run_probe.sh with PATH+=decomp-tools/llvm-et-arm-19.1.5/bin.
- Gates: run_gates.py <bin> <tag> <worktree> (PYTHONPATH=~/.local/lib/python3.12/site-packages; first attempt without it died on capstone import — environment only, discarded).

## Trial hygiene
Nothing written to oh-wt, any decomp/tools/ae2run-blood/, or resolver
files. Gate drivers ran in oa-wt/nxoa-wt exactly as NX-OA/OI ran them
(their own build artefacts only); tracked files in both trees verified
clean (git status, no modified tracked entries from this task).
Production untouched.
