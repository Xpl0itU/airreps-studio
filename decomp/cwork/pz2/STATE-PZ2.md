# STATE-PZ2 — land cand_addr runner fix, switch production

Charter: PZ pattern run 2. Fix proven by PR-P1-W4 (oz-v8 @ 084038a94):
daemon pair/pair_batch ignored job cand_addr; relocated candidates ran
at entry. Fixed binary (oz-v8 sources, scratch pin) md5
5414df0a9e4949219504ede17fd57ad7. Production pin at charter time:
04d1e0385d22b83848f9284b2d49307e (PZ build = main sources; landed PZ2
binary will differ from 5414df0a because main carries PX/PY/PZ changes
oz-v8 lacks — fresh admission mandatory).

## Recon (coordinator, done)
- Fix commit 084038a94; src files only: ae2run/src/formed.rs, main.rs.
  Diff base 6ef5cb833.
- origin/main formed.rs == 6ef5cb833 formed.rs (byte-identical).
  origin/main main.rs vs base: only PY malloc_trim block (~L621+).
- Mirror: decomp/cwork/tools/ft_formed.py Python path never forwards
  CAND_ADDR to ae2._run_vma (W4 §1/§3). Client ae2run_formed.py already
  sends cand_addr in RS jobs.
- Production pin: fork-rewrite/decomp/tools/ae2run/target-v2/release/ae2run
  (untracked binary+stamp+admitted.json in main checkout).
- 40-job harness: fn_diff_test.py --list cwork/py/p0w2/growth-list.txt
  --corpora a; baseline log ~/workspace/airreps/px-scratch-w1/growth.log
  md5 42996cc033743e896eadd75e8fa6f767; pre-existing 0x081cae68
  DIVERGENT at line 37 must reproduce exactly.
- Concurrency harness pattern: ~/workspace/airreps/pz-scratch/capproof_pz.py.
- Relocated spot-check candidate: one of W4's 18 (build-form 7 via
  regate_build_w4.py / recovery 11 via regate190_w4.py, decomp/cwork/oz/
  p3b2s/p1w4/ on oz-v8) re-pointed at the production pin.

## Steps
- [x] W1 landing (daemon + mirror) — DONE. origin/main 19162d99c →
  90c5eb77e (d94ca677e daemon fix, 90c5eb77e mirror fix), ff, no force.
  formed.rs landed md5 323553f57247b2831ff63f6855ac99a6 = 084038a94's.
  main.rs landed 720f456100e5d71b33ae0ab35b5f435f; diff vs W4's = only
  PY malloc_trim block. cargo test --release arrival: 4 passed.
  FINDING: on origin/main the client plumbing was ALSO missing
  (ft_formed CAND_ADDR global, ae2run_formed cand_addr param) — W1
  ported oz-v8 Task OA plumbing verbatim (ae2run_formed.py landed
  byte-identical to oz-v8's) + Python-path mirror fix.
  Mirror before/after on 0x0825ef5c case 1000 cave 0x8327930: BEFORE
  R pair nonreturn UC_ERR_EXCEPTION (agrees broken daemon); AFTER
  R pair pass (agrees fixed daemon). Evidence: decomp/cwork/pz2/
  mirror-before.txt, mirror-after.txt, mirror_replay_0825ef5c.py.
  Spec rebuilt from capture JSON + pickletools-parsed scratch image
  (pickle itself not executed — execution-risk check).
- [x] W2 build + fresh admission + switch + proofs — DONE. Built
  e906c9c621c55534af184225483eb8ea (sha256 b2a2c844…, hostsig
  ce3fd0536697590d; ≠ R3's 5414df0a, source-explained). gv_admit
  ADMITTED (parity 8/8, fail probe 36/0), wrapper ADMIT_OK True in
  landed + production trees. Outgoing 04d1e038… preserved at
  pz2-scratch/ae2run-outgoing-04d1e038…. Proofs: control IDENTICAL
  [a:35]; 40-job diff EMPTY (0x081cae68 DIVERGENT line 37 exact);
  concurrency max 2 daemons, 1,317,496 kB, kill -9 queue proceeds;
  env -i ensure serves e906c9c6 from both pins + control IDENTICAL;
  relocated spot-check 0x0825ef5c PASS on production pin (exact-hold
  113/113, fn_diff IDENTICAL, joint 0; accounts in 095e89760).
- [x] RESULTS-PZ2.md + STATE-PZ2.md on origin/main (decomp/cwork/pz2/)
