# RESULTS-NE-T3 — handover cluster (RHO + AWS-MCE) Rust port

Task NE-T3, 2026-12-29. Branch `ne-t3-handover-port` in the
ne3-wt worktree (base origin/main 8e3cd0234). Ports written
for all seven records as ONE cluster module; the gate is
BLOCKED at daemon admission in this worktree (see §4) — no
record is claimed as gated, no ledger standing is changed,
and the C/asm sources of record stay in place. Nothing was
built into a package, nothing flashed, bootloader untouched.

## 1. Module layout

- `decomp/src/rust/shared/handover_cluster.rs` — the
  cluster module: the recovery table (§2) as its header,
  all shared constants, `AwsMceState` (the AWS global's
  proven prefix), `AwsLinkUpCode`, `RhoDispatchState`.
  Ports import it with
  `#[path = "shared/handover_cluster.rs"] mod` + `use`,
  and the JD shared volatile helpers from
  `shared/mod.rs` (checked first; no helper was
  duplicated).
- One crate root per record (the chain's shape), in
  `decomp/src/rust/`:
  `aws_mce_partner_state_update__082954dc.rs`,
  `aws_mce_partner_state_query__08295d64.rs`,
  `aws_mce_role_scan__082966b8.rs`,
  `bt_hci_rho_rollback_rx_queue.rs` (entry symbol has no
  address suffix in the ledger, so neither does the
  file), `bt_hci_rho_release_rx_queue.rs` (same),
  `bt_l2cap_rho_update_context_internal__0827cbd8.rs`
  (entry `bt_l2cap_rho_update_context_internal__0827cbd8`;
  the C symbol carries no suffix, the Rust entry adds it
  under the naming rule and ir_run's `rs_symbol`),
  `rho_state_dispatch__082ca248.rs`.
- Cluster boundary (per NE-T1's call graph): the seven
  records only. The thunk 0x08283798, the tail target
  0x08283348, the channel lookup 0x08282898 and all log
  functions stay `ext_` bindings, as tasked. Sibling
  records called inside the cluster (release from
  query/scan, rollback from release, scan from query)
  are also `ext_` bindings — each record keeps its own
  ledger identity.

## 2. Recovery table (compressed; full form in the
cluster module header)

AWS global 0x1424193C: +8 u8 link-up code (written by
update: arg if lookup succeeds else 0; gate value 0x40;
0x34/0x38 also set +0x10 via 0x082954B4) — proven. +9 u8
scan latch (set by query pre-scan; restored only on the
other-nonzero path; clearer after the 0/0x03FFFFF9 path
unknown) — proven/unknown. +0xA [u8;6] peer field (6-byte
thunk copy; inferred BD_ADDR shape, identity not proven).
+0x14 word at 0x14241950 receives 0x081FC7D8 result —
proven. Bytes 0..8 untouched in-cluster — unknown.
RHOS ctx 0x142318B0: +6 state (0x40=role held), +7, +8
u32 peer field (query reads the word at ITS arg+4: the
caller's ctx+8), +0x14 gate 0x60, +0x1C/+0x20 64-bit
peer field, +0x24/+0x28 timer slots — proven offsets,
roles beyond use unknown.
RHO queue globals: 0x14241415 u32 queue word (unaligned;
nonzero=nonempty; byte-wise zero after release's inline
drain) — proven. 0x14241419 / 0x1424141A u8 flag bytes
(zeroed by release for every handle at entry and by
rollback at teardown; roles unknown) — proven writes.
0x1424141C u32 slot buffer (freed via 0x082824B0, tags
0x0832C050/0xE1 rollback, 0x0832C08D/0x233+0x1F9
release) — proven. 0x142416FC list-head cell, head =
[cell]+0x20 — proven. 0x142418C4 state word bit 1 (set
by ext_08283348 with notify; consumer unknown). RX
node: +0x12 flag byte (bit 0 = drain-clear bit, stock
bytes), +0x13 type byte (inline drain: 2/4 requeue,
other free) — proven.
Role table: 13 callback words at 0x0832E37C, called as
cb(record+0x23); records from 0x082757A0(buf, 2) —
proven.
Dispatch record (arg0): +0 state enum 0..4, +1 key byte,
+8 u16 result, +12 u32 forwarded word. Object
[0x14242DCC]: +4 guard byte, +5 state-0 flag, +584 u32,
+591 side byte (states 3/4), +0x334 lookup table —
proven offsets/uses, deeper roles unknown.
Sentinels: 0x03FFFFF1 (fail / release stack arg),
0x03FFFFF9 (copy-peer path), 0x03FFFFFA (retry re-arm;
producer not in this cluster).

## 3. Preserved suspected bugs / divergences (as landed
in comments)

1. Rollback flag clear follows the STOCK BYTES (bit 0,
   `lsls #0x1f` at 0x0826DF5C), NOT the C view's bit-7
   predicate — NE-T1 §1.1 suspected C-view defect,
   documented in the port header; the C view itself is
   not changed. Diverges observably at bit0=1/bit7=0.
2. Release always takes the full rollback from both AWS
   call sites (5th arg 0x03FFFFF1 != 0) — preserved in
   query and scan ports (NE-T1 §2.3, H1).
3. AWS +9 latch never cleared on the scan-copy path
   within this cluster — preserved in query; clearer
   unknown (NE-T1 §2.2).
4. Release zeroes 0x14241419/1A for every handle at
   entry, before the handle test — preserved (NE-T1
   §2.3).
5. Rollback requeues nodes to [0x142416FC]+0x20 instead
   of freeing them — preserved (NE-T1 §2.3).
6. Dispatch state-4 assert path (value byte not in
   {0,4,5,6}): after the assert helper the C frees the
   entry and returns 2 WITHOUT storing the side byte —
   preserved.
7. Release remap walk: a null node from 0x08281AC4 logs
   and retries the same step with step/count unchanged
   (the asm's loop-back) — preserved.
No optimisation or behaviour-changing fix beyond the
tasked bit-0 bytes-first divergence was made; none was
authorised. One further observation for the parent:
NE-T1 §2.4 calls dispatch state 2's result "the smaller
of" the pair, but the C's compare (v1 <= v2 -> re-query
the second callee, else re-query the first) is what the
port transcribes; the wording tension is noted in the
port, the C's branch structure governs.

## 4. Gate: BLOCKED at daemon admission (worktree state,
not a port verdict)

Chain attempted exactly as tasked: daemon built
in-worktree via `tools/ae2run/build.sh` (native binary
built and stamped, md5 b60b61ae9db3ddc3597253cd809880b7;
the script's later --pgo/--v2 phases produced the v2
binary, md5 51ad2e046334ba7131a94dbae42a9a86, stamped
v2). Cross-validation (fw_opt_driver_rs.py on the
shipped `build_and_send_message__0820c358`, recorded
standing C-semantic 103 comparable / 0 failures /
blocks 4/4) never reached adjudication: the chain's
`ae2run_host.ensure_binary` enters its recovery path
and `gv_admit.py` rejects every candidate in this
worktree. Direct run, recorded verbatim:

  gv_admit: REJECTED .../target-v2/release/ae2run:
  parity sample too small (2)

Root cause, measured: gv_admit's parity sample
(`tools/gl/parity.py build_sample`) draws records from
the GI/GE/FZ/FX/GC/FQ/FR adjudication payloads whose
recorded C sources must still exist in the tree. In
this worktree (origin/main 8e3cd0234) the sample is 2
records (both class nocomp); in the maintainer's main
checkout (5f0c0201d + dirty tree) the same call returns
8 (2 per class). The gate's <4 hard fail fires before
the daemon is ever run. The recovery loop therefore
rebuilt the daemon repeatedly (--pgo, --v2) and
re-failed identically; the loop was stopped manually
after the direct gv_admit run isolated the cause. No
gate file was edited, nothing was skipped, no Python
adjudication was substituted, the iv4-wt pin was never
used. AE2RUN_HOST_OFF was NOT used to bypass admission:
that would not be the standing gate.

Per-record verdicts: NONE — all seven records are
gate-blocked by this single cause, including
0x0826E2F8, whose own FM blocker (Unicorn UC_ERR_MAP
artefact + uncovered blocks 0x0826E374/37A/380) is
therefore not even reached; FM's + NE-T1's evidence for
it stands as recorded in the port header.

What IS verified for the ports, fresh in this run:
all seven compile under the chain's rustc configuration
(edition 2021, thumbv7em-none-eabi, opt-level=s,
codegen-units=1, panic=abort, overflow-checks=off,
target-cpu=cortex-m4) to objects of 1244 / 1412 / 1312 /
1356 / 2352 / 1252 / 2328 bytes (update / query / scan /
rollback / release / l2cap / dispatch), and the
undefined-symbol audit of each object shows only
`ext_<addr>` bindings (no core helper, no panic symbol)
— the chain's Tier B object-level check, not a verdict.

Unblock path for the parent: run the gate in a tree
whose parity sample is whole (the main checkout's
state, or a worktree at a commit where the GI-era
sample sources still exist at their recorded paths),
with the selection at `decomp/cwork/ne3/selection.json`
(baselines: each record's C-semantic standing at
gcc13@-Os; release's baseline is the stock bytes via
the FM route). Ledger payloads are withheld until then:
no standing in `ledger.json` was touched.

## 5. Commits (branch ne-t3-handover-port)

Itemised in the branch log: (1) the shared cluster
module, (2) the AWS trio, (3) the RHO pair, (4) the
L2CAP republisher + dispatch, (5) this RESULTS +
selection (the gv_admit log is quoted in §4; the
file itself is gitignored). The C sources of record
and the asm for 0x0826E2F8 are untouched (a keep would
replace them only after a gate verdict, per the
standing route).

## 6. Completion addendum (Task NE-T3C, 2026-12-29)

The §4 blocker is resolved and the gate has run. No gate
file was edited; no admission bypass was used.

### 6.1 Parity sample provisioning

Mechanical resolution of every entry of the seven
payloads (adjudication-{gi,ge,fz,fx,gc,fq,fr}.json)
against this tree: 5,864 recorded sources present, exactly
ONE missing — `cwork/fy/cand/fn_0833f2ac__0833f2ac.c`
(the fz payload's probe source for 0x0833f2ac, tier asm) —
and zero recorded sources absent from the main checkout
as well. The one missing file was copied from the main
checkout at the same relative path under `decomp/`
(provisioned recorded source, left untracked like the
earlier fp-band1/ + fv/ provisioning). Sample size
(`parity.build_sample(2)`): 8 before the copy and 8 after
(the earlier fp-band1/ provisioning is what restored the
sample from 2 to 8; all eight sample rows resolve under
`cwork/fp-band1/`; the fy file changes no sample row).

### 6.2 Admission + cross-validation

`gv_admit.py` on the in-worktree v2 daemon
(`tools/ae2run/target-v2/release/ae2run`): first two fresh
runs (native, then v2) were REJECTED with the daemon
killed mid-job (EOFError, "ae2run daemon closed the job
channel") under box-wide memory exhaustion (the exec
sandbox recorded OOM kills; sibling worktrees were running
their own gv_admit/daemon processes concurrently; the
death point differed per run — after parity record 5 on
native, after record 3 on v2 — i.e. not record-specific).
Third fresh run, v2, verbatim tail:

  parity 0x0828e88e ok
  parity 0x082ba8f8 ok
  parity 0x081cb500 ok
  parity 0x081cba16 ok
  parity 0x081cb512 ok
  parity 0x081cbca4 ok
  parity 0x081cb26c ok
  parity 0x081cb2d4 ok
  fail probe ok: 36 comparisons, 0 mismatches
  gv_admit: ADMITTED .../target-v2/release/ae2run

Admission recorded via `ae2run_host._record_admission`;
`ae2run_host.ensure_binary()` now resolves the v2 binary
(usable: True, admitted: True). The native binary was not
re-admitted; the chain dispatches to the admitted v2.

Cross-validation before trusting the daemon:
`fw_opt_driver_rs.py` on the shipped port 0x0820C358
reproduced its recorded verdict exactly — C-semantic,
103 comparable, 0 failures, blocks 4/4, 182 B.

### 6.3 Gate verdicts (ir_run.py, selection.json, fresh)

KEEPS (port holds the baseline standing exactly):

- 0x082954dc base C-semantic 104/0 4/4 104B -> rs
  C-semantic 104/0 4/4 114B (+10) keep
- 0x08295d64 base C-semantic 102/0 10/10 192B -> rs
  C-semantic 102/0 10/10 210B (+18) keep
- 0x0827cbd8 base C-semantic 105/0 8/8 112B -> rs
  C-semantic 105/0 8/8 128B (+16) keep

BASELINE EXCLUSIONS (the C baseline leg did not reproduce
the ledger standing, so per ir_run's rule the variant leg
never ran; these are not port verdicts and no ledger
standing changed):

- 0x082966b8 baseline coverage-partial 105/0 != standing
  C-semantic — excluded (baseline detail: comparable 105,
  failures 0, blocks 9/11, C .text 240 B)
- 0x0826df18 baseline FAIL 0/1 != standing C-semantic —
  excluded (baseline detail: comparable 0, failures 1,
  fail_detail "case all-zero: r0 differs", blocks 0/6,
  C .text 140 B; the C baseline itself diverges from
  stock on the all-zero case — consistent with, not
  proof of, the NE-T1 §1.1 suspected C-view defect this
  record's port documents)
- 0x082ca248 baseline coverage-partial 97/0 != standing
  C-semantic — excluded (baseline detail: comparable 97,
  failures 0, blocks 26/32, C .text 636 B)

Table: `decomp/cwork/ne3/ir-table.json` (wall 213.5 s,
3 keeps of 6 rows).

### 6.4 0x0826E2F8 (FM stock-bytes route)

Ran `fw_opt_driver_rs.py 0x0826e2f8 528
src/rust/bt_hci_rho_release_rx_queue.rs gcc13@-Os
bt_hci_rho_release_rx_queue` (baseline = the stock bytes;
the record has no C source). Fresh verdict, verbatim:

  {"address": "0x0826e2f8", "verdict": "coverage-partial",
   "formed_verdict": "coverage-partial",
   "byte_identical": false, "comparable": 1, "failures": 0,
   "fail_detail": null, "blocks_total": 41,
   "blocks_covered": 7, "cand_text_bytes": 910,
   "orig_bytes": 528}

No UC_ERR_MAP fault occurred in this run, but coverage
7/41 is far below FM's recorded 38/41 (uncovered blocks
there: 0x0826e374, 0x0826e37a, 0x0826e380; std
INCONCLUSIVE on the UC_ERR_MAP artefact). The port does
NOT keep; the record stays asm, gate-blocked on the FM
condition as recorded — not forced, no ledger change.
The port source stays as an unlanded source on the
branch.

### 6.5 Payload integrations

Payload `decomp/cwork/adjudication-ne3.json` (3 rows)
merged into `decomp/ledger.json`, one commit per record,
each verified by diff to touch exactly that record's
`c_conversion` (by/date/form/proof/source only):

- 0aab045a5 — 0x082954dc
- 4429143a6 — 0x08295d64
- 489519d4b — 0x0827cbd8

Headline unmoved: 7,330 in C of 11,228 (standings
restated to the Rust ports, forms unchanged). The three
baseline-excluded records and 0x0826E2F8 keep their
existing ledger standings and their C/asm sources of
record; their ports remain unlanded sources on this
branch. Nothing was built into a package, nothing
flashed, bootloader untouched, branch not pushed.
