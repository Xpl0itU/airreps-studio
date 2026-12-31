# NOTES-B2 — PB-B2: PA-2 + PA-15 (teardown reasons + sleep/wake log)

Worker B2, branch `pb-b2` off `pb-tranche1` (a0f8d9983).
Scope per INTEGRATION-MAP §8-B2. Specifications only — no
Apple code or bytes; the reason names transfer as
specification vocabulary (SPEC-connection-pairing §1c).

## What landed

- `decomp/src/rust/teardown_log.rs` — new Rust module,
  MagicPairing shape (one file = one crate, `#![no_std]`,
  idiom standard v2, `fw_*` boundary wrappers, `#[no_mangle]
  pub extern "C"` entries). Undefined-symbol surface of the
  compiled object is exactly the two declared boundary
  externs (`pb_syslog`, `pb_nvkey_write`) — no core helper,
  panic or memset symbols.
- Thin C calls in the 9 teardown records + the wfi record
  (table below): one call per site, immediately beside the
  existing syslog call, declaration beside the existing
  `ext_*` declarations. Pure insertions (git diff: 10 files,
  22 insertions, 0 deletions). No cluster `.S` file touched;
  `rhos_event_handler`'s NR-fix logic untouched — one added
  log call only, at the handler's entry syslog.
- `decomp/tools/build_segment.py` — `build_teardown_log_
  module_rust` + `TEARDOWN_LOG_RUST=1` switch, in its own
  region anchored after the MP builder functions (§8 serial
  order). See "Segment build" below.
- Harness battery: `decomp/cwork/pb/b2/harness.py` +
  `stub.c` (recording boundary stubs).

## PA-2 taxonomy + formatter

The 15 codes, names and storage order exactly as
SPEC-connection-pairing §1c (module constants
`REASON_*` = 0..14 in that order; `REASON_NAMES` table
holds the names in the same order — the harness reads the
table out of the built module image and compares it to an
independent transcription).

Formatter: `pb_log_teardown(reason, role, site_id)` emits
ONE syslog line through the stock logger (S865
0x081FC310, the logger every site already uses) with the
site-family tag and ONE new message id per family:

| Family | Tag (existing) | New message id | Sites |
|---|---|---|---|
| AWS  | 0x0832E2E4 | **0x0603FF01** | 4–9 |
| RHOS | 0x08338D4C | **0x0602FF01** | 1–3 |

Log arguments are (reason, role, site_id), level 2 (the
level the sites' own failure logs use). Id choice: both
ids verified absent from every converted source file
(tree-wide search for 0603FF01 / 0602FF01 / 0603FF02 over
`decomp/src` + `decomp/cwork`, 2026-12-31 — zero hits
before this change). An out-of-range reason is recorded
as REASON_NOT_APPLICABLE (14) instead of inventing a code
outside the specified 15.

Role argument: every site passes `PB_ROLE_UNKNOWN` (0).
Evidence: the shared state model
(`decomp/src/rust/shared/handover_cluster.rs`) knows a
single RHOS role-held byte (ctx +6 == 0x40) and AWS
link_up_code values 0x34/0x38/0x40 — no primary/secondary
split is evidenced at any site, so no site claims one.
The taxonomy codes themselves are role-qualified;
`PB_ROLE_PRIMARY`/`PB_ROLE_SECONDARY` constants exist in
the module for the first site that can evidence one.

## Per-site mapping table (evidence)

All sites pass REASON_NO_SPECIFIC (0) except site 9.
Rationale, applied uniformly: the taxonomy's non-zero
codes are role-family-qualified (SECONDARY_* /
PRIMARY_*) and precondition-specific. No site evidences
(a) which role family it is in, or (b) the specific ULLA
precondition a family code names (role-not-initiated,
disallowed activity, UTP-not-in-active-mode,
illegal-num-connections, invalid-source-connection,
snoop/ulla-lite disconnect). Picking a family code would
invent both. Where a site's own semantics come close to
a precondition, that is recorded in the Evidence column
as *not sufficient* — the mapping stays NO_SPECIFIC.

| # | Site (file, record) | Call placement | Reason | Evidence |
|---|---|---|---|---|
| 1 | rhos_event_handler__081fab14.c (0x081FAB14) | After the first `ext_08309260` syslog (L081fab34 entry log, id 0x06027697) | NO_SPECIFIC | Handler is the NR-fix role-adoption site (map §4), but this log point is the generic entry log, reached for every dispatched command; no teardown outcome or precondition is decided there. One call only, per brief; NR-fix logic untouched. |
| 2 | rhos_schedule__081fa608.c (0x081FA608) | After the `ext_08309260` log (id 0x0602715F) | NO_SPECIFIC | Log fires on the prepare==0 path with ctx +0x1C/+0x20 as args; both the retry arm and the timer arm follow it. A scheduling outcome, not a role-family teardown. |
| 3 | rhos_retry_check__081fa390.c (0x081FA390) | In the gate-fail arm, after `ext_08309260` (id 0x06026F55) | NO_SPECIFIC | Arm fires when ctx byte +0x14 != 0x60 and returns the fail sentinel 0x03FFFFF1. Close to "role not initiated" in spirit, but the 0x60 gate byte's semantics are "gate byte (0x60)" only (handover_cluster: proven as offset/use, role beyond that unknown) and the role family is unevidenced — not sufficient. |
| 4 | aws_mce_partner_state_update__082954dc.c (0x082954DC) | After the closing `ext_081fc310` (id 0x06031933) | NO_SPECIFIC | Function writes link_up_code (arg on lookup success, else 0; values 0x34/0x38/0x40). A stored 0 means the channel lookup 0x082950F2 failed — close to "invalid source connection", but the lookup is a channel lookup, not a source-connection validation, and the role family is unevidenced — not sufficient. |
| 5 | aws_mce_role_scan__082966b8.c (0x082966B8) | After `ext_081fc310` (id 0x06030FE2) in the nonzero-callback-result arm (L08296724) | NO_SPECIFIC | Log fires when a role-table callback returns nonzero during the scan; which precondition that represents is not recorded anywhere in the record. |
| 6 | aws_mce_link_proc__08295a78.c (0x08295A78) | In the failure branch, after `ext_081fc310` (id 0x0603138B) | NO_SPECIFIC | Branch fires when the state byte is 0 or the lookup result is nonzero, and returns 0x03FFFFF1. State byte 0 = link not up — close to "role not initiated", but the state byte is the AWS ctx +8 link_up_code (0 = no code stored), not a role-initiation flag, and the family is unevidenced — not sufficient. |
| 7 | aws_mce_conn_proc__08296038.c (0x08296038) | After the first `ext_081fc310` (id 0x060312C9) | NO_SPECIFIC | Entry log of the connection-processing path (fires unconditionally at entry with the looked-up object); no outcome is decided at this point. |
| 8 | aws_mce_channel_event__0829552c.c (0x0829552C) | After `ext_081fc310` at the shared log tail L08295550 (ids 0x060318EA / 0x060318A2 arms) | NO_SPECIFIC | Both arms reaching the tail are failure outcomes returning 0x03FFFFF1: state byte != 0x40, or state == 0x40 with a nonzero event result. The != 0x40 arm is close to a precondition failure (link_up_code not at the gate value), family unevidenced — not sufficient. One call at the shared tail covers both arms. |
| 9 | aws_mce_context_reset__0829548c.c (0x0829548C) | After the body's sole `ext_081fc310` (id 0x06030F27) | **NOT_APPLICABLE (14)** | The whole body is the teardown-reset log point: it unconditionally clears the 20-byte AWS context and logs. No outcome, no precondition, no failure mode — the taxonomy's "no reason applies" code is the exact fit, and the one site where it is. |

No site was skipped: every one of the 9 took the call
without any behaviour change (the call is a statement
beside the existing log call; it writes no local, returns
nothing, and no branch was added anywhere).

## PA-15 (sleep/wake)

- Registry: `pb_register_sleep_wake(cb, id) -> u32` +
  `pb_notify_sleep_wake(event) -> u32` in the same Rust
  module. Fixed capacity 8. Register returns 0 = ok,
  1 = full (refused **and logged** — no silent drop),
  2 = null callback (refused and logged). Notify walks
  in registration order. Duplicates are allowed and
  notify once per registration (documented in the
  module header).
- **The registry is NEW mechanism.** No TB sleep/wake
  registration list, PM hook struct or retained-register
  abstraction exists in converted code (INTEGRATION-MAP
  §5, gap §9.3); this is not a hook into an existing TB
  registration list, and nothing in the tranche registers
  a callback yet — registration is offered to future
  converted code.
- Wake-cause enum: `PB_WAKE_CAUSE_UNKNOWN` (0, the
  honest default) and `PB_WAKE_CAUSE_INTERRUPT` (1).
  Only evidenced values: the sleep site is a `wfi` arm,
  so reaching the post-wfi code means an interrupt woke
  the core; *which* interrupt is recorded nowhere in the
  converted code, so no finer cause is claimed. Causes
  above the max clamp to UNKNOWN.
- Hook in `app_fn_08344e98.c`: `pb_sleep_enter()` at the
  head of the wfi arm (L08344ea8, before the pre-wfi
  calls) and `pb_wake(1)` immediately after the wfi/isb
  model comments. Cause = INTERRUPT, per the paragraph
  above. The record's own gates (ext_08366a38(0x17) /
  (0x1A)) answer sleep-entry predicates only — they are
  not re-queried after the wfi and say nothing about the
  wake cause, so they support no other value. (In the
  runner's environment model the wfi arm is modelled
  with the gates answering 0; the added calls sit inside
  the arm the model does not steer into — see fn_diff
  verdict for 0x08344E98 below.)
- `pb_sleep_enter()` logs the SLEEP transition
  (SPEC-power §2: transitions logged at transition time)
  and notifies the registry with event 0; `pb_wake`
  persists the cause, logs the wake (event 1) and
  notifies with event 1. Sleep/wake lines use the
  module's own tag string (`PB_SLEEPWAKE`) and new
  message id **0x0603FF02** — no tag family is evidenced
  for the idle record, and borrowing a connection family
  would misattribute the line.
- Wake-cause record: NVKEY **0xFC27** (name
  NVKEY_PB_WAKE_CAUSE; the nvkey.h define is B1's serial
  edit per §8 — this module uses the numeric id with the
  name in a comment and does not edit nvkey.h). Layout
  (4 bytes): [0] cause, [1] format version 1,
  [2..4] wake counter u16 LE. Encoded as one word
  `cause | version<<8 | count<<16` via `to_le_bytes`.

## Gates

### Harness battery (new, MagicPairing shape)

`decomp/cwork/pb/b2/harness.py` builds the real Rust
module with the recorded MP recipe, links it with the
recording stubs in `stub.c`, runs it on Unicorn
(Cortex-M4) and asserts against an independent Python
reference model written from the specs. Verbatim tail:

```
checks: 72, failures: 0
RESULT: all checks passed
```

Coverage: all 15 codes format correctly in both
families (30 checks) + role pass-through; out-of-range
reason clamping (2); site-id coverage for sites 1..9
(9); taxonomy name table order read from the module
image (2); registry register x8, capacity edge (rc=1 +
log line), null refusal (rc=2 + log line), notify count
+ registration order (10); sleep-enter log + tag
ownership + notify order (3); wake record encode +
wake log + notify order for causes 1, 0, 99 (clamped),
1 with counts 1..4 (12); register entries (8) and
misc — 72 checks total, 72 passed.

### fn_diff (production daemon, standing resolver)

Command: `fn_diff_test.py 0x081fab14 0x081fa608
0x081fa390 0x082954dc 0x082966b8 0x08295a78 0x08296038
0x0829552c 0x0829548c 0x08344e98` (decomp-tools venv,
one run, no re-runs). Verdicts verbatim:

```
0x081fab14 UNTESTABLE [] — no Rust port for this record
0x081fa608 UNTESTABLE [] — no Rust port for this record
0x081fa390 UNTESTABLE [] — no Rust port for this record
0x082954dc UNTESTABLE [a:error: RuntimeError: undefined symbol pb_log_teardown is not an ext_<addr> binding, a registered clean name, or the record's own func_ self-call b:error: …same… c:error: …same…] — no comparable case in any corpus
0x082966b8 UNTESTABLE [a:error: RuntimeError: undefined symbol pb_log_teardown …same…] — no comparable case in any corpus
0x08295a78 UNTESTABLE [] — no Rust port for this record
0x08296038 UNTESTABLE [] — no Rust port for this record
0x0829552c UNTESTABLE [] — no Rust port for this record
0x0829548c UNTESTABLE [] — no Rust port for this record
0x08344e98 UNTESTABLE [] — no Rust port for this record
```

(Full per-corpus error text for 0x082954DC / 0x082966B8
is in the run's JSON; the bracketed text above abbreviates
the identical b:/c: repetitions with "…same…". The one-line
summary output of the tool itself is reproduced exactly.)

Why, named plainly:

- 8 of 10 records: fn_diff's own precondition — it only
  adjudicates records that have both a C candidate and a
  Rust port; these have no Rust port in the ledger, so it
  returns UNTESTABLE before compiling anything. This is
  independent of this change (ledger-derived; see the
  comparison note below).
- 2 of 10 records (0x082954DC, 0x082966B8 — the two that
  DO have Rust ports): the chain's candidate linker binds
  undefined symbols only as `ext_<addr>`, a registered
  clean name, or the record's self-call (ft_formed
  `_link_extract`). `pb_log_teardown` is a new module
  entry with no stock address — it cannot be an
  `ext_<addr>` binding honestly, and the name registry
  only registers record names with a single defining
  stock address, which a new module function does not
  have. The C leg therefore refuses to compile under
  fn_diff and no corpus produces a comparable case.
  This is a real, named cost of the prescribed call
  shape: these two records lose fn_diff adjudication of
  their C candidates until the chain learns a binding
  for module entries (a chain/registry change, outside
  B2's file ownership). The behaviour claim itself —
  log-only, no state, no branch — is by construction
  (statement beside the log call, no local written, no
  return consumed) and is what the harness battery +
  the segment confinement below cover. NOT hidden, NOT
  re-run.

Comparison run (pristine tree): a pristine-tree run of
the three fn_diff-able records (0x082954DC, 0x082966B8,
0x0829548C) on pb-b1-wt @ a0f8d9983 was started as a
comparison but was interrupted by a runtime restart
after ~23 minutes with no output written (fn_diff
writes its JSON only at the end; the run's scratch
lived on the /tmp tmpfs and is gone). It was NOT
re-run: the verdicts above stand on their own, and the
8-record reason needs no comparison run — it is
ledger-derived (fn_diff checks `rs_src` before
compiling anything; the record entry for 0x0829548C
shows `"rs_src": null`, `"c_src":
"src/app/0829/aws_mce_context_reset__0829548c.c"`), so
the identical UNTESTABLE verdict follows on any tree
whose ledger is unchanged, and this change does not
touch the ledger. The pristine verdicts of the two
Rust-port records are therefore NOT claimed here —
only that on this branch their C legs refuse to
compile under fn_diff for the binding reason named
above, which is a property of the added call, not of
the pristine sources.

### Segment build (model 865, --baseline custom)

- Pre-change baseline (pb-b1-wt @ a0f8d9983):
  segment.bin sha256
  `3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148`
- This branch, switch OFF: sha256 identical
  (`3996c307…a2148`) — byte-identical segment.
- This branch, `TEARDOWN_LOG_RUST=1`: builds;
  `teardown_module.bin` produced (1,032 bytes,
  sha256 `154c74bc1dc0d59e1777edd098f109d6312908cb497dad3344a58bc28e268ec9`);
  segment.bin sha256 still `3996c307…a2148` — the module
  is build-proven only and NOT placed (no slot allocated
  in this tranche; STATE-PB builds no package), so the
  confinement set is empty: 0 segment bytes differ, which
  is inside "module slot + declared hook sites only"
  vacuously for the segment and exactly for the source
  tree (the declared hook sites are the C-source calls).
  Build's own verdict: `"confinement_pass": true`.
- The builder binds the module's two boundary externs to
  their S865 stock addresses in its link script (Thumb
  bit set); other models refuse loudly (S865-only
  bindings evidenced). First attempt linked with
  `--unresolved-symbols=ignore-all` and ld refused the
  BL-to-undefined relocations ("dangerous relocation:
  unsupported relocation") — fixed by the address
  bindings, not by weakening the link.

## Named gaps

1. fn_diff cannot adjudicate the 10 touched records
   (reasons above): 8 by its no-Rust-port precondition
   (pre-existing), 2 by the chain's symbol-binding rule
   vs a new module entry name (new, named cost).
2. The teardown module is build-proven, not placed: no
   segment slot, no package. Placement (slot choice +
   the per-target boundary bindings for 705/605) is a
   package-phase decision for the coordinator.
3. No callback is registered with the PA-15 registry
   yet — no converted code exists that could register
   honestly (INTEGRATION-MAP §5). The wfi-site pair logs
   and notifies an empty registry today.
4. Role argument is PB_ROLE_UNKNOWN at every site (no
   primary/secondary evidence anywhere in the cluster).
5. `pb_wake`'s NVKEY write result is intentionally
   unchecked (log-only module; a failed diagnostic
   write must not steer the wfi arm's flow).
