# RESULTS-NX-M1 — Task NX Scope B stateful legs (2026-12-30)

Stateful sequence stress for the two stateful surfaces named
in Task NX: the MagicPairing Rust module (Leg 1) and the
handover cluster's landed keeps (Leg 2). TEST ONLY — nothing
was fixed; a divergence counts as a finding only when
reproduced minimized and deterministic. **No divergence was
found in either leg, so there are no findings and no
minimized divergence sequences to record.** Volumes and the
exact reach of each leg are stated below, including what was
not exercised.

Worktree: `nx-m1-wt` at origin/main (ad6b6806a), branch
`nx-m1`. Artefacts in this directory: `mp_random_diff.py`
(Leg 1 driver — a copy of `decomp/cwork/tools/mp_diff_test.py`
extended with the randomized machinery; the original is
untouched), `nx_handover_seq.py` (Leg 2 driver),
`build_mp_modules.py`, per-leg result JSONs (`leg1-s865.json`,
`leg1-s705.json`, `leg1-s605.json`, `leg2-handover.json`),
daemon cross-validation reports (`xval-0834615c.json`,
`xval-081d1738.json`), module builds under `builds/`.

## Daemon + cross-validation (before either leg)

- The NX x86-64-v2 ae2run daemon at
  `~/workspace/airreps/nx-wt/decomp/tools/ae2run/target-v2/release/ae2run`
  was used for Leg 2 (pinned via `AE2RUN_BIN`,
  `AE2RUN_HOST_OFF=1`, NR's pattern). Hostsig verified: this
  host computes `c9b9d56074ffdc1d` (`ae2run_host.hostsig()`),
  exactly the hostsig recorded in the binary's
  `ae2run.hostsig.json` (md5 `51ad2e046334ba7131a94dbae42a9a86`,
  built 2026-12-30T05:36:20Z). No iv4-wt pinned binary was
  used anywhere.
- fn_diff cross-validation on that daemon:
  `0x0834615c` → **IDENTICAL**, corpus (a) **35 comparable**
  (matches the specified control exactly). `0x081d1738` →
  **IDENTICAL**, corpus (a) **38 comparable** — the specified
  "C 38" reproduces; the specified "RS 114" does **not**
  appear anywhere in the fn_diff report for this record
  (fn_diff runs both candidates over the same corpora:
  (a) 38, (b) 62, both legs IDENTICAL), and no 114 figure
  was found in the record's ledger/adjudication entries
  either (38 comparable in GU and IR7). Corpus (c) is
  untestable for both records (no harvest file supplied —
  the tool's own statement).
- Leg 1 engine cross-validation: the six freshly built
  modules reproduce RESULTS-NT §3's recorded sha256 exactly
  (C: 865 `c6ad51bcf2050196…`, 705 `738135ca76cc1ab…`, 605
  `8de322be612608…`; Rust: 865 `1b8615f43b43d0f2571…`, 705
  `8355e2236a9eb9b3a1d…`, 605 `d31fd97f3dd130…`; full hashes
  in `builds/modules.json`), and NT's scripted 134-step
  battery re-ran **IDENTICAL on all 134 steps on all three
  models** before any randomization.

## Leg 1 — MagicPairing randomized sequences

Engine: the stock Unicorn harness
(`scripts/magicpairing/unicorn_harness.py`, Python mocks for
the stock functions) — the same engine NT's gate used, not
the ae2run daemon. Driver: `mp_random_diff.py`, which extends
NT's driver copy with a step alphabet covering the full
battery surface — init, the crypto surface (SIV
encrypt/decrypt at lengths 0–200 including the >80 F5 path
and tampered-ciphertext decrypts, KDF1/2/3, RPA, ECB, memory
primitives), SendKeys in randomized TLV forms (incl.
truncated/unknown/ratchet-too-far), RequestKeys, the 0x0031
send hook, the handshake (same-ratchet and host-ahead
0/1/3/17/200), the CID 0x0030 surface (Msg1/Msg3/Ratchet/
Ping/unknown-op/bad-version plus fully random PDUs), AWS RX
with randomized field mutations, case tones (both bearers +
control + short packets), scoped + full DeleteKeys, the
swipe hooks (getter/read with randomized selector, value,
result, max-level, DID vendor and gate mocks), the link-key
hook, InfoRsp, ATCI, BLE advertisement encryption — with the
full observable state (return values, NV store, every mock
interaction log, allocator cursors, and the heap/conn/buf/
local/packet-pool/list-head/adv memory regions, with NT's
node.cb masking) compared after **every** step, C module vs
Rust module. Random modes rotate uniform / delete-heavy /
init-heavy / crypto-heavy; every third sequence starts with
50 pre-init steps. Four adversarial sequences per model:
60 pre-init steps then init (`adv_preinit`), 30
DeleteKeys→re-init→RequestKeys cycles
(`adv_del_reinit_req`), double-init bursts interleaved with
state ops (`adv_double_init`), and interleaved scoped
deletes + reprovisioning (`adv_scoped_deletes`).

| Model | Random sequences | Adversarial sequences | Steps executed | Findings |
|---|---|---|---|---|
| S865 | 10 × 1,000 | 4 (834 steps) | **10,834** | 0 |
| S705 | 5 × 1,000 | 4 (834 steps) | **5,834** | 0 |
| S605 | 5 × 1,000 | 4 (834 steps) | **5,834** | 0 |

Total: **22,502 steps, 0 divergences.** Every sequence ran
its full planned length (no early termination, no
identical-exception stops). S705/S605 ran at reduced volume
(5 random sequences vs 10) as a wall-clock choice — measured
throughput was ~15 ms/step and would have allowed full
volume; the reduction is stated here per the task's terms,
not hidden. Seeds: 20261230 (S865), 20261231 (S705/S605);
per-sequence detail in the `leg1-s*.json` files. The
minimizer (ddmin-style chunk removal + greedy single-step
removal over fresh harness pairs) was implemented and
armed but never triggered, because no sequence diverged.

## Leg 2 — handover cluster joint sequences

Records under test (landed NE-T3 keeps, **stock-faithful
ports on main — NOT the nr-fix units**; NR's role-adoption
fix is not in these sources):

- `0x082954dc` aws_mce_partner_state_update (C twin
  `src/app/0829/…`, Rust `src/rust/…`)
- `0x08295d64` aws_mce_partner_state_query
- `0x0827cbd8` bt_l2cap_rho_update_context_internal

Driver: `nx_handover_seq.py`, built on NR's scenario-driver
pattern (branch `origin/nr-fix`,
`decomp/cwork/nr/nr_scenario_diff.py`): every step is an
`ft_formed.run_case` daemon pair job (C-twin blob vs
Rust-port blob, gcc13@-Os chain recipe / rustc via
`fw_opt_driver_rs.rs_compile_candidate`) over state poked
at the records' real addresses. Steps are chained into
joint sequences over shared state: the tracked regions
(AWS global at 0x1424193C, RHOS context at 0x142318B0, two
scratch buffers) are harvested after each step from the
chain's Python ground-truth engine (`ae2_probe._run_vma` —
used only to carry state forward, never to adjudicate; the
daemon is parity-proven against it) on the C-twin side and
re-poked into the next step identically for both sides; the
Rust side's Python post-state (tracked regions + r0) is
cross-checked against the C side's after every step as a
secondary signal. Per step, the environment (the rest of
the firmware, between cluster calls) may rewrite the link
byte (0x00/0x10/0x20/0x30/0x34/0x38/0x40/0xFF), the scan
latch, the 6-byte partner-info mirror, and the RHOS ctx
fields (+4 peer word, +6 role byte, +7, +8, +0x14 gate
byte); callee returns are steered per step through
`run_case`'s call_model (update's channel lookup
0x082950F2 ∈ {0,1,2}; query's gate lookup 0x08282898 ∈
{0,1} and role scan 0x082966B8 ∈ {0, 0x03FFFFF9,
0x03FFFFF1, 0x1234, 1} — including the partner-absent
combinations NR's fix targets: link byte ≠ 0x40 with latch
and mirror in all states). In half the scenarios (even
indices) the peer-copy thunk 0x08283798 is modelled with
its 6-byte side effect into AWS+0xA via a call_model
abs_writes spec; in the other half it is left as the pure
callee abstraction (no side effect) — an environment
modelling choice, applied identically to both sides either
way.

**Result: 24 seeded scenarios × 100 steps = 2,400 joint
steps, 0 daemon divergences, 0 non-comparable stops, 0
Python cross-check mismatches.** Seed 20261230; per-scenario
detail in `leg2-handover.json`. The scenario minimizer was
implemented and armed but never triggered.

### Cluster members outside this leg (no landed port)

Per RESULTS-NE / RESULTS-NE-T3 §6.3–6.4, the cluster's
other four members have no landed Rust port and are
therefore **not** units under test here; in this leg they
appear only as modelled callees of the three keeps (scan
and release are steered through call_model):

- `0x082966b8` aws_mce_role_scan — NE-T3 baseline
  exclusion: the C baseline leg reproduced only
  coverage-partial (105 comparable, 0 failures, blocks
  9/11) ≠ its standing C-semantic, so the port leg never
  ran; the port source remains unlanded.
- `0x0826df18` bt_hci_rho_rollback_rx_queue — NE-T3
  baseline exclusion: the C baseline itself FAILED against
  stock (comparable 0, failures 1, "case all-zero: r0
  differs", blocks 0/6); NE-T1 §1.1 records a suspected
  C-view defect for this record (the C view predicates the
  node+0x12 flag clear on bit 7; the stock bytes test
  bit 0).
- `0x082ca248` rho_state_dispatch — NE-T3 baseline
  exclusion: baseline coverage-partial (97 comparable,
  0 failures, blocks 26/32) ≠ standing C-semantic; port
  unlanded.
- `0x0826e2f8` bt_hci_rho_release_rx_queue — no C view
  exists (STAY asm from Task FM); the Rust port run
  through the stock-bytes route reached only
  coverage-partial (1 comparable, blocks 7/41, vs FM's
  recorded 38/41), does not keep, and the record stays
  asm, gate-blocked on the FM condition.

## Unexercised / untestable, named

- Leg 1 runs on the stock harness's Python mocks for the
  stock functions (NT's engine); it is not a daemon or
  hardware run. Module behaviour that only manifests
  through real stock-function implementations (e.g. the
  real AES/RNG/NV backends) is outside both NT's gate and
  this leg.
- Leg 2's state chaining inherits the formed model's
  callee abstraction: out-of-span callees have no side
  effects except where call_model specifies them (the
  copy-thunk modelling above). Real scan/release/rollback
  internals are the excluded members' own records, above.
- fn_diff corpus (c) (trace-harvested entry states) was
  untestable for both cross-validation records — no
  harvest file was supplied to this task.
- The specified counting control "RS 114" for 0x081d1738
  could not be reproduced from any artefact available to
  this leg (see cross-validation above); the "C 38" half
  and both IDENTICAL verdicts reproduce exactly.
- Nothing was built into a package, nothing flashed,
  bootloader untouched. This is a test-only task: no
  source outside `decomp/cwork/nx/m1/` was modified.
