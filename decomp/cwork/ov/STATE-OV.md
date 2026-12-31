# STATE-OV — Task OV coordinator/worker state

Phase 0 (recon + capability verdicts): DONE 2026-12-31 by worker 1.
Record: RESULTS-OV-P0.md (this directory).

## Standing facts

- Worktree ~/workspace/airreps/ov-wt, branch ov-proof, base
  origin/main f17cbfc17. jv4-wt is READ-ONLY for OV.
- All four campaign artefacts located and sha256-verified
  (table in RESULTS-OV-P0 §1). v5 has two byte-identical
  copies on disk.
- Emulator stack: Studio TS emulator (emulator/, real CM4 +
  Xtensa DSP SoC) boots every package to the same pinned
  endpoint; ae2run Blood daemon (pin 3244bc5e…) is the
  function-level engine; its binary is NOT present in ov-wt
  (build output, present in os-wt/oh-wt/ok-wt) — first use
  in ov-wt pays the deterministic rebuild + admission via
  decomp/tools/gl/ae2run_host.py ensure_binary().
- Scenario verdicts (RESULTS-OV-P0 §3): (a) runnable as-is
  with a naming caveat, (b) BLOCKED full-image, (c) glue,
  (d) split protocol-model vs image-level BLOCKED,
  (e) glue, (f) split function-level glue vs full-image
  BLOCKED.

## Phase 1 (DONE 2026-12-31, worker 2)

Record: RESULTS-OV-P1.md (this directory); runner
ov_run.py; per-leg JSON in runs/<tag>/.

- Boot (pre-OY Studio TS emulator): all 4 images to the
  pinned endpoint; stock 24,002,595 insns / fault cycle
  6,938,006; v5 +74 (JV2 attribution reproduced); v7A/B
  +101 (JV4 attribution reproduced: ring trio +91,
  relocation +10); fault identity identical in all four;
  v7A ≡ v7B in full.
- NR: stock ≡ v5 (0 divergence); v7A/B in-class only
  (refresh 5/5, handler 20/20; out-of-class 187/187,
  192/192 identical; controls clean). Sole divergence =
  the NR fix.
- MP: stock absent; v5 C module and v7 Rust module both
  byte-bind to their build modules from the packaged
  segments and pass the 93-step harness 93/93.
- Audio (NC census, 135 records): v7A 115 identical-
  bytes / 14 identical-formed / 4 attributed-contained /
  2 attributed-contained-relocated (method limit named)
  / 0 divergent; v5 134 identical-bytes / 1 attributed-
  contained (MP region); stock 135 identical-bytes.
- ae2run in ov-wt: rebuilt pin-identical (md5 3244bc5e…)
  and admitted after restoring the 45 gv_admit sample
  sources from os-wt (copies removed afterwards).
- Blocked legs (b), (d-image), (f-image) remain blocked
  on the pre-OY generation; OY shard prototypes exist in
  oy-scratch (not integrated) — see RESULTS-OV-P1 §6.
- FINDINGS: none (no unattributed divergence in any leg).

Nothing flashed, no hardware touched, no package bytes
modified. Emulator/harness/document work only.
