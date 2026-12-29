# RESULTS-NE — Work Order NE (2026-12-29)

Three tasks in order: (1) investigate the double-connection bug,
(2) optimize frame zeroing, (3) port the handover cluster to Rust.
Detail files: `decomp/cwork/ne/INVESTIGATION-T1.md` (Task 1),
`decomp/cwork/RESULTS-NE2.md` (Task 2),
`decomp/cwork/RESULTS-NE-T3.md` (Task 3, incl. §6 completion
addendum). Every claim below is labelled proven / inferred /
unknown. No firmware behaviour was patched for the bug; no
package was built for flashing; the bootloader was not touched;
no harness or gate was edited, weakened or skipped anywhere in
this programme.

## Task 1 — double-connection investigation (no fix, by order)

**Changed:** nothing in the firmware. One investigation file +
support scripts/disassembly under `decomp/cwork/ne/`.

**C views vs disassembly (fresh Capstone, pool-resolved, stock
S865 image) — proven:**
- AGREE: `aws_mce_role_scan` 0x082966B8,
  `aws_mce_partner_state_update` 0x082954DC,
  `aws_mce_partner_state_query` 0x08295D64,
  `rho_state_dispatch` 0x082CA248,
  `bt_l2cap_rho_update_context_internal` 0x0827CBD8; supporting
  checks (`rhos_retry_check`, `rhos_schedule`, tail target
  0x08283348) also agree.
- **DISAGREE — `bt_hci_rho_rollback_rx_queue` 0x0826DF18, one
  point:** the C view predicates the node+0x12 flag clear on
  bit 7 (`b & 0x80`); the bytes at 0x0826DF5C test **bit 0**
  (`lsls r3,#0x1f`). Diverges observably when bit0=1/bit7=0
  (stock clears, C doesn't). The AE2 gate's 8 seeded cases
  evidently never seeded that combination. A suspected
  **C-view defect** — documented, not fixed (out of scope).
  Corroboration (inferred, not proof): in Task 3's gate runs the
  record's C baseline leg itself FAILED against stock on the
  all-zero case (`case all-zero: r0 differs`, blocks 0/6),
  consistent with the C candidate diverging from stock.
- 0x0826E2F8 `bt_hci_rho_release_rx_queue` has no C view
  (STAY asm, Task FM); worked from disassembly.

**Mechanism trace — proven from bytes:** role_scan's only
caller is the query (0x08295DAC); the query's only caller is
`rhos_retry_check` (0x081FA3CC). The chain is RHOS-gated:
ctx+0x14==0x60 → query → scan. Query gate: channel lookup 0xD
== 0 AND AWS global+8 == 0x40 AND +9 == 0; sets +9=1 and scans.
Scan result "other nonzero" → the query calls
release(0x40, …, stack arg 0x03FFFFF1) directly and restores
+9=0; result 0/0x03FFFFF9 → 6-byte copy into AWS global+0xA,
+9 stays 1 (its later clearer is **unknown**). Both AWS release
call sites pass 5th arg 0x03FFFFF1 ≠ 0, so release's
handle==0x40 path **always takes the full rollback**, never the
inline drain. Release also zeroes bytes 0x14241419/1A for
*every* handle at entry. Rollback drains the queue word at
0x14241415 but *requeues* nodes to [0x142416FC]+0x20 (does not
free them), clears the two flag bytes + slot buffer, and
tail-calls 0x08283348 (identified: sets bit 1 of the word at
0x142418C4 between the 0x081FC7C0/0x081FC7C4 pair and calls
0x081FCA18(0) — a notify; the names are inferred).
`rho_state_dispatch` has no BL callers (pointer-only); no path
from the rollback globals into its inputs was established.
The L2CAP function only logs the role and fans out to
0x0827CA40 (role 0x40) / 0x0827CAA4 (role 0x20).
**Timer unit: unknown** — the arm helper passes delay+1
(101/5001) to an external OS stub (0x08309850) whose unit
lives outside the image; the ~1 s scale is accounted for only
conditionally (100 units @ 10 ms ≈ 1.01 s, or ~10 retries
@ 1 ms, but re-arm needs the unidentified 0x03FFFFFA
producer).

**Hypotheses (ranked; full for/against + tests in
INVESTIGATION-T1):**
1. **H1 — AWS-triggered rollback on first role resolution.**
   The full chain is proven in code; a one-shot on first
   connect matches the symptom. Against: no byte in the path
   disconnects anything — the drop must be downstream of the
   state reset. Test: UART/btsnoop showing query log
   0x0603119A → scan log 0x06030FE2 → release log 0x06040FA8
   → rollback log 0x06041201 → disconnect inside the ~1 s
   window; absence kills it.
2. **H2 — RHOS retry loop.** The 100-unit retry is the only
   in-image ~1 s-capable timing source. Against: unit unknown,
   0x03FFFFFA producer unidentified. Test: repeated
   retry_check log ids 0x06026F0B/0x06026F55 at a fixed period
   before the drop (also measures the unit).
3. **H3 — Partner-state flap.** +8 is written unconditionally
   by two unrelated callers; the query never rechecks.
   Against: no interleaving evidence. Test: update log
   0x06031933 with arg ≠ 0x40 between query entry and the
   release log.
4. **H4 — LM dispatch mis-step on post-rollback state.**
   Weakest code support; no input path found. Test: LM assert
   (0x08267DD4) or a state regression at the drop.
5. **H5 — Profile/L2CAP republication race.** Fan-out proven,
   no disconnect link. Lives or dies on reading 0x0827CA40 /
   0x0827CAA4 (open item).

**Emulator reproduction: FAILED (no repro).** The TS lifecycle
tests were run and timed out at 270 s with no output under box
contention — no new dynamic evidence either way. The standing
audit position is unchanged (D3 not claimed; AWS/RHOS/GAP
entries at 0 over 700M cycles). **What the emulator is
missing, named:** (1) a second bud instance, (2) an AWS link
transport, (3) the HCI RHO command/event path, (4) host-
connection interrupt arrival (aggregator model + B-1 host-init
completion), (5) a timer service model for
0x08309850/0x08309920 with a known unit, (6) a radio-link /
supervision model that makes drop/reconnect observable at
all. Until at least (1)(2)(3)(6) exist, an emulator repro of
this bug is not possible — that is a proven statement about
the current tooling, not an inference.

**Still unsure:** the timer unit and the 0x03FFFFFA producer;
who clears AWS +9 on the copy path; the bodies of the six
non-AWS release callers, 0x0827CA40/0x0827CAA4 and the
0x0832E37C callback table (listed open in INVESTIGATION-T1
§5).

## Task 2 — frame-zeroing optimization

**Changed: nothing. The hot set is empty — proven for the
boot path, unknown beyond it — and the work order's rule is
that unknown is not hot.**

**Verified:** the family was re-derived from mj-rows.jsonl by
MZ §2's rule: 73 records, C 31,239,325 / RS 20,922,779
executed instructions, ratio 0.6698 — identical to MZ's exact
sums (proven). Hotness evidence: trace-prof's CM4 boot-path
per-PC histogram (21,122,284 boot instructions) re-attributed
by census range — **71 of 73 members execute 0 instructions**
(entry PC never hit); the family total on the boot path is 27
of 21,122,284 instructions. Two single-entry exceptions, both
still cold: 0x08266A08 (entry ×1, 18 insns) and 0x081D5808
(entry ×1, 9 insns). LO's full-boot entry attribution
corroborates (the boot's only placed-span entry is
0x08267e78, not a family member; all 54 family members in the
233-span set recorded zero entries). Post-boot paths
(pairing/connection/streaming): **unknown** — no instrumented
CM4 trace of them exists in the artefacts; gate-corpus
instruction mass was explicitly NOT used as frequency
evidence (the corpora re-run each frame ~100×; the firmware's
own boot does not call these functions).
Instruction counts are reported as counts only; nothing was
converted to time.

**Failed / not attempted:** no optimization was attempted and
none was discarded — there was no eligible target. The
optimization material is real but stays unapplied: 64 of 73
family ports match the byte-by-byte volatile zeroing pattern
exactly; ME's wide-store proof stands on 0x082075e8, which is
not a family member, untouched here.

**Still unsure / risk:** if a post-boot trace (connected or
streaming session) is ever captured, the hot/cold
classification must be re-run against it; the family's
hotness on those paths is unproven in both directions.

## Task 3 — handover cluster Rust port

**Changed:** one shared module
`decomp/src/rust/shared/handover_cluster.rs` (recovery table
as its header, all shared constants, `AwsMceState`,
`AwsLinkUpCode`, `RhoDispatchState`; JD shared volatile
helpers reused from `shared/mod.rs`, nothing duplicated) +
one crate root per record under `decomp/src/rust/` for all 7
cluster records. Struct/enum recovery, per field with
evidence and confidence (full table in the module header and
RESULTS-NE-T3): AWS global 0x1424193C (+8 link-up byte —
proven; +9 scan latch — proven, its later clearer unknown;
+0xA [u8;6] peer field — inferred BD_ADDR shape; +0x14 word
— proven; bytes 0..8 — unknown), RHOS context 0x142318B0
(+6/+7/+8/+0x14 gate 0x60/+0x1C/+0x24/+0x28 — proven
offsets), RHO queue state (queue word 0x14241415, flags
0x14241419/1A — roles unknown, slot 0x1424141C, head cell
0x142416FC, state word 0x142418C4 bit 1 — consumer unknown,
node +0x12 flag bit 0 / +0x13 type — proven), the 13-word
role table at 0x0832E37C (proven), the dispatch record
(+0 state 0–4 / +1 key / +8 u16 / +12; obj +4/+5/+584/+591/
+0x334 — proven). Cluster boundary per NE-T1: the thunk
0x08283798, tail target 0x08283348, channel lookup and log
functions stay `ext_` bindings; sibling cluster records are
also `ext_` bindings so each keeps its ledger identity.

**Preserved suspected bugs (in port comments, cross-
referencing Task 1):** (1) rollback's flag clear follows the
stock bytes' bit-0 test, not the C view's bit-7 — the NE-T1
divergence, documented in the port header, C view untouched;
(2) release always takes full rollback from both AWS call
sites (5th arg 0x03FFFFF1); (3) the +9 latch is never cleared
on the scan-copy path within the cluster; (4) release zeroes
0x14241419/1A for every handle at entry; (5) rollback
requeues nodes instead of freeing them; (6) dispatch state-4
assert path frees and returns 2 without storing obj+591;
(7) release's remap null-node retry loops with step/count
unchanged. One tension recorded in-source: NE-T1 §2.4's
"smaller of the pair" wording vs the C's state-2 compare
structure — the port transcribes the C.

**Gate (existing chain, unmodified; daemon admitted after
the parity-sample provisioning below):**
- **KEEPS (3)** — port holds the C-semantic standing exactly,
  payloads integrated into `decomp/ledger.json` with
  record-diff verified to exactly that record's
  `c_conversion`:
  0x082954DC (104 comparable, 0 failures, blocks 4/4;
  C .text 104 B → Rust 114 B), 0x08295D64 (102/0, 10/10;
  192 B → 210 B), 0x0827CBD8 (105/0, 8/8; 112 B → 128 B).
  Headline unmoved: 7,330 in C of 11,228.
- **BASELINE EXCLUSIONS (3) — not port verdicts:** the C
  baseline leg failed to reproduce the ledger standing, so
  the variant leg never ran (ir_run's rule) and no ledger
  row changed: 0x082966B8 (baseline coverage-partial 105/0,
  blocks 9/11 ≠ standing C-semantic), 0x0826DF18 (baseline
  FAIL 0/1 — the C candidate itself diverges from stock on
  the all-zero case; see Task 1), 0x082CA248 (baseline
  coverage-partial 97/0, blocks 26/32 ≠ standing). The ports
  exist on the branch, unlanded in the ledger. Unblocking
  needs a baseline-side decision (this is the
  recipe-sensitivity class) — outside this work order's
  scope; the figures above are the evidence.
- **GATE-BLOCKED (1):** 0x0826E2F8 ran clean this time (no
  UC_ERR_MAP) — coverage-partial, comparable 1, failures 0,
  blocks 7/41, candidate .text 910 B, vs FM's recorded 38/41
  (the FM route's remaining uncovered blocks are
  0x0826e374/37a/380). Does not keep; not forced; the record
  stays asm and the port stays unlanded.
- All 7 ports compile under the chain's rustc config and
  pass the Tier B object audit (undefined symbols only
  `ext_<addr>` bindings) — an object-level check, not a
  verdict, and labelled as such.
- Confinement after integration: `build_segment.py --model
  865 --baseline custom` → `confinement_pass: true`, 8,012
  diff bytes inside the change set, 0 outside (the standing
  figures) — proven in the integration tree.

**Failed along the way (recorded, worked around without
touching any gate):** daemon admission in a fresh worktree —
`gv_admit` rejected the in-worktree daemon ("parity sample
too small (2)") because the parity sample's recorded sources
survive mostly as untracked files. Provisioning the recorded
material (the fp-band1/ corpus, which carries all 8 sample
rows, + exactly 1 missing source,
`decomp/cwork/fy/cand/fn_0833f2ac__0833f2ac.c`, copied from
the main checkout at its recorded path) raised the sample to
8; gv_admit then ADMITTED the v2 daemon (8/8 parity ok, fail
probe 36 comparisons / 0 mismatches) after two earlier
attempts died to box-wide memory exhaustion (OOM kills under
concurrent programmes — death points differed per run, not
record-specific). Cross-validation: the shipped port
0x0820C358 reproduced its recorded verdict exactly
(C-semantic, 103 comparable, 0 failures, blocks 4/4,
182 B). Two child runs were also lost to runtime restarts
before producing work; their tasks were re-dispatched and
completed.

**Still unsure:** whether the three baseline exclusions are
recipe drift or genuine standing errors — each needs its own
baseline-side re-certification decision; 0x0826E2F8's
coverage gap (7/41 on this route vs FM's 38/41 — the routes
form different corpora; which corpus is authoritative for
this record is an open question for the FM line); the
unknown-confidence fields in the recovery table (AWS global
bytes 0..8, the 0x14241419/1A flag roles, the 0x142418C4
bit-1 consumer, the +9 clearer).

## Commit separation (standing rule, kept)

Investigation (Task 1) commits carry no code changes;
Task 2 produced no code commits (report only); Task 3's
faithful ports are in their own commits (shared module, AWS
trio, RHO pair, L2CAP + dispatch), and the three gate-PASS
payload integrations are one commit per record, separate
from the port sources' commits. No optimization or bug-fix
commit exists in this programme, because none was made.
