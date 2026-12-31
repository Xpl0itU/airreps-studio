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

## Next phases (not started)

- Phase 1: build the glue named in RESULTS-OV-P0 §4
  (ov_run.py orchestrator, NR image-level wrapper, MP
  module extraction, NC corpus re-pointing).
- Blocked scenarios (b), (d-image), (f-image) stay blocked
  unless the coordinator charters the named missing
  capabilities; no silent downgrade to model-level proof.

Nothing flashed, no hardware touched, no package bytes
modified. Emulator/harness/document work only.
