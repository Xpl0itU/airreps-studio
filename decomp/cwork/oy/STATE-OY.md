# STATE-OY — Task OY coordinator state

Branch `oy-emulator` (worktree ~/workspace/airreps/oy-wt), base
origin/main f17cbfc17 (OS-adopted production daemon pin
3244bc5e4d067de62ddc5fd1552c4347, verified in
decomp/tools/ae2run-blood/build.sh:32).

## Phase 0 — inventory verified by the coordinator (2026-12-31)

- Harvest: ~/workspace/airreps/harvest-20261229/ present in full
  (both buds' 8 MB flash, NVDM areas, packet log, settings,
  stream-state, manifest). Analysis: analysis/RESULTS-NH.md.
  Privacy rule in force: structural use only, no unit-identifying
  values in any artefact.
- NI delta map: decomp/cwork/ni-delta-map.json — CM4 .8 vs .10:
  133,459 diff bytes, 99.8% in one ~192 KB region; census overlap
  computed over 11,650 ledger rows / 11,228 active.
- HCI docs: docs/hci-capture-2026-12-29.md (NF),
  docs/hci-capture-single-bud-2026-12-29.md (NN).
- JV4 artefacts: verified by OV Phase 0 (RESULTS-OV-P0 §1):
  stock .10, v5, v7 A (ceb27866…), v7 B (7cc55944…).
- Daemon/mirror: production Blood pin 3244bc5e… (cand_addr +
  tail-exec); ae2_probe.py mirror carries the OS repair.
- DSP annex: dsp-emu/docs/nc-dsp-annex.md; NH: DSP0 differs from
  corpus by 6 timestamp bytes only; 11 modules on the real pair.

## OV coordination

OV is at Phase 0 only (branch ov-proof, 2 commits: recon +
trial protocol). Its full-image scenarios (b), (d-image),
(f-image) are BLOCKED on named capabilities (no BT transport
model; boot dies at the 0x1c20b608 fault wall). OY does not
duplicate OV's campaign; OY's formed-state/RAM tooling lands on
this branch with named entry points for OV to adopt.

## Shards dispatched

- OY-A formed state (handler 0x08267e20 check; 5 OC + 2 OI records)
- OY-B RAM-resident code model (9 OC + 1 OI records)
- OY-C session coverage + Phase-2 sample (2,029 + 122 queue)
- OY-D DSP assessment (assessment only)

Scratch: ~/workspace/airreps/oy-scratch/{a,b,c,d}/.
Integration + RESULTS-OY.md by the coordinator after shards land.

## Closing state (2026-12-31)

All four shards landed; RESULTS-OY.md is the integrated report.
Tooling + shard reports + sample/coverage data committed under
decomp/cwork/oy/. Raw artefacts stay in ~/workspace/airreps/oy-scratch/.
No ledger change; proposals in RESULTS-OY.md §6 only.
