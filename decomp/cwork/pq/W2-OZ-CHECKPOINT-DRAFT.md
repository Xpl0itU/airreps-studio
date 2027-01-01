# STATE-OZ — cold-restart checkpoint (DRAFT, drafted by Task PQ W2)

Drafted 2027-01-01 ~14:19 CET from disk + process evidence in
`~/workspace/airreps/oz-wt` only. OZ's own coordinator had NOT
landed a STATE-OZ file or any checkpoint commit as of drafting:
branch `oz-v8` still at HEAD `737290b66`, `origin/oz-expansion`
still at `2602b75e3`, no `STATE-OZ*` file in `decomp/cwork/oz/`.
This draft is the content a successor needs cold; OZ's
coordinator should adopt/replace it, not treat it as OZ output.

## Identity / position

- Worktree `~/workspace/airreps/oz-wt`, branch `oz-v8`,
  ahead 7 of `origin/oz-expansion` (`2602b75e3`), HEAD
  `737290b66`.
- Charter: placement expansion toward ALL unplaced ports
  (666-record population), most-gain/least-risk first;
  builder guards unioned to every census entry; post-build
  PH `audit_entries.py` Class-1 count must be 0. Nothing
  published, nothing flashed; publish/flash stay the
  maintainer's separate calls.

## Phases / blocks done, with commit ids

On `oz-expansion` (pushed):

- P1 J/L/K shards 1-7 + L8: Block-4 extended-segment
  assignment + relocated gating, asm/blob audits, defect
  fixes and PULLED reverts (full chain in git log;
  tip-side commits: `19567c50e` P1-J7, `e7c67990e` P1-K6,
  `98267d77e` P1-K7, `19301f83d`/`3adc0ae29`/`4d35d0656`
  P1-L7, `6bde822dd` P1-L8).
- `ebd22ef2d` + `2cb84dc7c` P3-LEDGER: P1-I payloads
  integrated into `decomp/ledger.json` (0x081ec024 baseline
  restated 35->29).
- `1302f8c3b` + `5b9d1f3f8` P3-INC-A: 0x0828f5bc PH fix
  re-proved in-place IDENTICAL 237.
- `6f1e58b0a` P3-INC-B sources + `2602b75e3` P3-INC-B gates:
  28 incorporated OC fixes gated relocated — 19 CLEARED /
  9 FAILED (testability coverage shortfall).

On `oz-v8` (ahead 7, NOT pushed beyond oz-v8's own remote
tracking shown at drafting; remote tip = local tip
`737290b66` per ls-remote):

- `c76b8a064` P3-B1: v8 population assembly (631+35=666) +
  JV4 machinery port with PH guard + joint segment build.
- `a562f1fc0` P3-B1 token-saver correction.
- `8dd81799e` P3-B2: v8 candidate — extended block build,
  leftover gates, packaging. Candidate
  `V310.1.865.10.CUSTOM.v8`, sha256 db039284…, segment
  sha 0c9f3406… (RESULTS-OZ-P3B2 §6). Population at B2:
  401 placed + 265 out = 666.
- `858833d4c` P3-B2: pin S865 generation tree to the v8
  candidate commit.
- `107ab2e88` P3-B2: generation pins + read-back in RESULTS.
- `d7d375358` P3-B2R: STOP at step-1 corollary — placed
  rs=json build blobs differ from gate blobs (7/7
  byte-verified). 190 layout>cave mechanism diagnosed exact:
  caves sized from standing compile size, gates/build used
  NY recipe layout; for 190/190, build `layout needs` ==
  clearing gate `cand_blob_bytes`. Recovery caves start at
  0x0837B3E8 (B2 leftover end).
- `737290b66` P3-B2R token-saver correction (HEAD).

## P3-B2S — IN FLIGHT at drafting (untracked, uncommitted)

Artefacts: `decomp/cwork/oz/RESULTS-OZ-P3B2S.md` (draft,
§1/§2/§4 written; §3 and §5 "appended on completion") +
`decomp/cwork/oz/p3b2s/` (all untracked).

Done inside B2S:

- §1 exhaustive byte-check of placed set: relocated with
  gate account 232 checked — 199 byte-identical, 33
  differing; relocated no-account 45 (JV4 evidence stands);
  in-span 114 checked — 103 identical, 11 differing (2 of
  the 11 have no packaged Rust bytes at all: 0x0828bc80,
  0x08294ecc, form-of-record corrected, not placements).
- §2 build-form re-gate of the 42 differing (segment-
  extracted bytes as candidate, `p3b2s/regate-*.json`):
  33 PASS / 9 FAIL — all 33 relocated PASS (corollary
  closed for them, form-of-record = build-form); all 9
  in-span FAIL and come OUT of the population (entries
  revert to stock in the rebuild).
- §4 named refusals adjudicated, both OUT: 0x0833fa28
  (intrinsic — VFP/hard-float vs soft-float segment link),
  0x0827cbd8 (no non-disturbing route — entry inside hooked
  cluster span 0x08278000). Not attempted, stays out: 10
  .bss FRAME statics + 4 standing placement refusals
  (lists verbatim in RESULTS-OZ-P3B2S §4 / P3B2R §3).

Mid-flight (§3, the 190 recovery re-gate):

- Driver: `p3b2s/regate190.py`, 3 shards `shard:0/3`,
  `shard:1/3`, `shard:2/3` (PIDs 1922/1923/1924, started
  2027-01-01 12:33:24 UTC), assignment
  `p3b2s/recovery-assignment.json` = 190 records at fresh
  extended caves from 0x0837B3E8, shard sizes 64/63/63
  (order % 3). Candidate = gate-form blob via the shard
  gates' own compile path (NY recipe env, snapshot-6).
  Standard: exact-hold AND fn_diff IDENTICAL with
  joint_fail(a+b)==0; per-leg cap 1,200 s; skip-done on
  existing `rec190-<tag>.json` (safe to resume by simply
  re-running the same 3 shard commands).
- At 2027-01-01 13:18 UTC: 109/190 accounts on disk —
  108 PASS / 1 FAIL; per shard done 32/64, 40/63, 37/63.
  At 13:19 UTC: 110/190 — 109 PASS / 1 FAIL, 80 remaining.
  Sole FAIL so far: 0x081f8d70 —
  gate_exact_hold false while fn_diff IDENTICAL 229,
  joint_fail_ab 0 (gate-leg failure, not an fn_diff
  divergence; adjudication owed, do not silently drop).
- Live children at last check: `oa_fn_diff.py` jobs
  spawning oz-wt's `target-blood/release/ae2run` daemon —
  gating actively progressing (~1 account/min aggregate).

## What remains, in charter order

1. Finish §3: remaining 80 of 190 regate190 accounts
   (count at 13:19 UTC; recount from `rec190-*.json`);
   adjudicate FAILs (0x081f8d70 first).
2. §5 rebuild: population = B2's 401 placed − 9 in-span
   build-form FAILs + 190-recovery PASSes (count lands
   when §3 completes); 0x0828bc80 / 0x08294ecc stay
   corrected to non-placements. Re-run packaged-byte
   proofs on the rebuilt segment, incl. PH
   `audit_entries.py` with Class-1 count 0 and the unioned
   guard victim sets.
3. Append §3 + §5 to RESULTS-OZ-P3B2S.md; commit + push
   the B2S round (report + p3b2s artefacts) on oz-v8.
4. B3 (from RESULTS-OZ-P3B2 §7): acceptance suite +
   witness + boot leg on the packaged candidate; manifest
   auditStatus stays "pending" until B3 runs. Un-run legs
   named in the candidate's audit block: boot, witness,
   install-over, MagicPairing harness.
5. Standing out-list, unchanged: 10 .bss FRAME statics
   (need a flash-home decision), 4 standing placement
   refusals (0x081e4fc8, 0x081d1138, 0x081d6a90,
   0x08339684), 0x0833fa28, 0x0827cbd8, the 12 group-(a)
   comparable-collapse records (harness/testability
   question, not a port verdict), 9 P3-INC-B coverage
   FAILED records.
6. Named residual: on-device FOTA mover behaviour above
   CM4 length 0x19D000 is proven by no artefact; emulator
   viability is not device validity.

## Daemon pin at stop

- oz-wt `decomp/tools/ae2run/admitted.json`: one entry —
  Blood md5 `3244bc5e4d067de62ddc5fd1552c4347`, hostsig
  `ce3fd0536697590d`, variant `v2`, admitted
  2027-01-01T02:09:32+0000. Binary on disk at
  `oz-wt/decomp/tools/ae2run/target-blood/release/ae2run`
  md5-verified 3244bc5e… during the PQ watch. B2S control:
  0x0834615c fn_diff IDENTICAL 97 on this pin
  (`p3b2s/bfndiff-control.json`).

## Resume precondition (binding)

Before trusting ANY prior OZ verdict after a cold restart:
re-gate comparability on the Rust daemon — i.e. confirm
the adjudicating daemon chain is the one the verdicts were
produced under. The production Blood pin above is the
daemon of record for the B2S campaign; if the resolver
default or the admitted pin has changed since this
checkpoint (check `admitted.json` md5/hostsig and the
resolver default in `decomp/tools/gl/ae2run_host.py`
against §Daemon pin), prior gate/fn_diff verdicts are NOT
portable across that change: re-run the campaign control
(0x0834615c, expect fn_diff IDENTICAL 97) and re-gate a
sample before resuming the batch, and never mix verdicts
from two daemon pins in one population count.
