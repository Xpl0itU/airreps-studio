# Task NE-T1 — double-connection bug: investigation

Investigation only. No firmware behaviour changed, nothing built or
flashed. Evidence: fresh Capstone disassembly of the stock S865 CM4
segment (image `unpacked_V310.1.865.10_fota.bin.raw`, flash→raw per
`decomp/harness.py`), pool-resolved, cross-checked line by line
against the C views in `decomp/src/`. Scripts + raw disassembly:
`decomp/cwork/ne/disasm_ne.py`, `xref.py` (BL-site scan of the whole
segment), `pools.py`, `dis-leads.txt`, `dis-aux.txt`.
Labels: **proven** = read off the stock bytes in this run;
**inferred** = consistent reading, not directly evidenced;
**unknown** = not established by anything in this run.

Symptom (standing record, `decomp/high-interest.md`): buds connect,
drop after ~1 s, reconnect and stay; iOS + Android; cause below AACP.

## 1. C-view vs disassembly verdicts (per lead)

| Function | Verdict | Notes |
|---|---|---|
| `aws_mce_role_scan` 0x082966B8 | AGREE | C (Task DN) matches bytes incl. pool values: count via 0x082757A0(buf,2); 13-callback table at 0x0832E37C; exit-path store to [0x14241950]; release call r0=0x40, r1=arg0+0x23, r2=r3=0, stack arg = 0x03FFFFF1. |
| `aws_mce_partner_state_update` 0x082954DC | AGREE | Embedded disassembly in the file header is exact; body matches: +8 byte = arg if lookup 0x082950F2(arg)≠0 else 0; 0x08277480(result); byte at 0x1424193C+8 stored for every arg; 0x082954B4(1) only for arg 0x34/0x38; tail to 0x082832EC. |
| `aws_mce_partner_state_query` 0x08295D64 | AGREE | Embedded disassembly exact; body matches incl. both release call sites' stack arg 0x03FFFFF1 (pool at 0x08295DEC) and the 0x03FFFFF9 compare. |
| `bt_hci_rho_rollback_rx_queue` 0x0826DF18 | **DISAGREE (1 point)** | See §1.1. Everything else agrees (queue word at 0x14241415, drain via 0x08281EBA, requeue via 0x08281EA4 to [0x142416FC]+0x20 under 0x0829688C/0x082968CC, teardown order, tail to 0x08283348). |
| `bt_hci_rho_release_rx_queue` 0x0826E2F8 | NO C VIEW TO CHECK | STAY asm (Task FM). No `src/` C file exists; the only C-like artefact is the unverified synth record `decomp/cwork/synth-fl/0x0826e2f8.json`, whose unsolved blocks are exactly 0x0826E374/37A/380 — the inline drain's flag-clear at node+0x12 (see §2.3). Worked from disassembly + `src/app/cluster_08268000.S` only. |
| `rho_state_dispatch` 0x082CA248 | AGREE | Spot-checked entry, guard, TBB range and all 5 case bodies against the C (Task DQ); no divergence found. Full re-verification was the DQ differential, not repeated here — **inferred** beyond the spot check. |
| `bt_l2cap_rho_update_context_internal` 0x0827CBD8 | AGREE | Embedded disassembly exact; body matches (see §2.5). |
| `rhos_retry_check` 0x081FA390 / `rhos_schedule` 0x081FA608 (supporting) | AGREE | Both match their pool-resolved disassembly (headers already record this; re-verified in this run). |
| tail target 0x08283348 (`app_fn_08283348`) | AGREE | Its C matches bytes; identity established in §2.3. |

### 1.1 The one disagreement — rollback flag-clear condition

- C (`src/app/0826/bt_hci_rho_rollback_rx_queue__0826df18.c`):
  `b = node[0x12]; if (b & 0x80) node[0x12] = b & ~1;` — and its
  header says "bit 0 … cleared when its bit 7 is set".
- Bytes (0x0826DF5C–0x0826DF66): `ldrb r3,[r4,#0x12]; lsls r2,r3,#0x1f;
  itt mi; bicmi r3,r3,#1; strbmi r3,[r4,#0x12]`. `lsls #0x1f` moves
  **bit 0** to the sign bit; the clear is predicated on bit 0, not
  bit 7. **Proven.**
- Observable difference: node byte with bit0=1, bit7=0 → stock clears
  bit 0, C leaves it. Byte with bit7=1, bit0=0 → both leave it
  unchanged in effect. So the C view is wrong about the condition,
  mostly (not always) outcome-equivalent. The AE2 proof in the file
  header (8 seeded cases) evidently never seeded bit0=1/bit7=0 at
  node+0x12. Documented here as a suspected defect in the *C view*,
  not in stock; per task rules, not fixed.
- Same idiom in release's inline drain (0x0826E374–0x0826E37E):
  `lsls r2,r3,#0x1f; bpl skip; bic r3,r3,#1` on node+0x12 — also a
  bit-0 test. **Proven.**

## 2. Mechanism, end to end

### 2.1 Who calls `aws_mce_role_scan`, and when

- **Proven (BL scan, whole segment):** the only BL caller of
  0x082966B8 is 0x08295DAC, inside `aws_mce_partner_state_query`.
  Census pointer_refs for 0x082966B8 = 0, so no table/indirect caller
  is recorded either.
- **Proven:** the only BL caller of the query (0x08295D64) is
  0x081FA3CC, inside `rhos_retry_check` (0x081FA390). The only BL
  caller of `aws_mce_partner_state_update` sites: 0x081FE1AC,
  0x081FE216 (function at 0x081FE148), 0x08295CA0, 0x08295CFC
  (function at 0x08295C10).
- Chain: RHOS event/timer machinery → `rhos_schedule` (0x081FA608) /
  retry timer → `rhos_retry_check` → (gate below) → query → role
  scan. `rhos_retry_check` BL sites: 0x081FA652 (inside
  `rhos_schedule`'s zero-peer path), 0x081FA712, 0x081FAE30 (inside
  `rhos_event_handler` 0x081FAB14). **Proven.**
- `rhos_event_handler` dispatches event ids 0x50000001–0x50000009
  (TBH); one case (0x081FAB98 block) requires ctx+7==1,
  [ctx+8]==[msg], ctx+6==0x40, then calls 0x081FA404. What event
  first raises a RHOS event after host connect: **unknown** from
  this run (no dynamic trace reaches RHOS — §3).

### 2.2 The query gate and the role-table walk

`aws_mce_partner_state_query(arg0=ctx->field_8, arg1)` (ctx =
RHOS 0x142318B0; arg0 is the 32-bit peer field at ctx+8):

1. Reads AWS global 0x1424193C bytes +8 (call it `link`) and +9
   (`latch`), and `sb = [arg0+4]`.
2. Fail path (returns 0x03FFFFF1 after a log call) if ANY of:
   channel lookup 0x08282898(id 0xD, arg0) ≠ 0; `link != 0x40`;
   `latch != 0`. **Proven.**
   - `link` is written by `aws_mce_partner_state_update` (§1):
     `link` = the update's arg (a link-type code; 0x34/0x38 also set
     AWS ctx byte +0x10 via 0x082954B4) when its channel lookup
     succeeds, else 0. So `link==0x40` means an update with arg
     0x40 succeeded. Who passes arg 0x40, and when relative to host
     connect: **unknown** (callers listed in §2.1, bodies not read
     in this run).
3. Pass path: sets `latch` (+9) = 1, calls
   `aws_mce_role_scan(sb, 1)`.
4. Role scan (0x082966B8), **proven** from bytes:
   - `count = 0x082757A0(local_buf, 2)` fills a local array of
     record pointers.
   - For each record: walk the 13-entry callback table at
     0x0832E37C, calling each `cb(record + 0x23)`; first nonzero
     return → log (0x081FC310, id 0x06030FE2, level 3) and return
     that value immediately.
   - If every callback on every record returns 0: calls
     0x081FC7D8(), stores the result to [0x14241950], calls
     0x08296680(arg0) (builds a small query struct — halfword
     0xFDBA, type byte 3, byte = arg1^1 — and calls 0x0826BFB0);
     if that returns nonzero, calls
     `bt_hci_rho_release_rx_queue(0x40, arg0 + 0x23, 0, 0,
     stack = 0x03FFFFF1)` and returns the 0x08296680 result.
5. Back in the query, on role-scan result `r`:
   - `r == 0` or `r == 0x03FFFFF9`: calls 0x08283798 — a 4-byte thunk
     to 0x081FC7C8 — with (dst = 0x14241946 = AWS global +0xA,
     src = arg1, len = 6): a 6-byte copy into the AWS global
     (**inferred**: memcpy-style thunk; 6 bytes at +0xA is the
     shape of a BD_ADDR field, identity not proven). `latch` stays
     1. Returns `r`.
   - `r` any other nonzero: calls
     `bt_hci_rho_release_rx_queue(link /* = 0x40 */, sb + 0x23,
     latch_old /* = 0 */, latch_old, stack = 0x03FFFFF1)` directly,
     then restores `latch` (+9) = 0. Returns `r`.
   **Proven** (bytes 0x08295DA6–0x08295DDE).
   - Note the asymmetry: the direct-release path clears the latch
     (scan may run again on a later retry); the 0/0x03FFFFF9 path
     leaves it set. Who ever clears +9 after that: **unknown**.

### 2.3 Release → rollback → teardown

`bt_hci_rho_release_rx_queue` (0x0826E2F8, 528 B, from disassembly):

- Entry, **for every handle value**: logs (0x081FC2E4, tag
  0x0830F7B1, id 0x06040FA8, level 4) and zeroes the bytes at
  0x1424141A and 0x14241419. **Proven** (0x0826E31A–0x0826E324).
- Handle == 0x40 (0x0826E322):
  - 5th (stack) arg ≠ 0 → `bl bt_hci_rho_rollback_rx_queue`
    (0x0826E3A2), then the shared slot-free at 0x0826E34A.
    Both AWS call sites (§2.2) pass stack arg 0x03FFFFF1 ≠ 0, so
    **the AWS-triggered path always takes the full rollback**,
    never the inline drain. **Proven.**
  - 5th arg == 0 → inline drain (0x0826E332 loop): same queue word
    at 0x14241415, nodes via 0x08281EBA, but node-type byte is
    +0x13 (≠ rollback's path): type 2 or 4 → clear flag bit 0 at
    node+0x12 (bit-0 test, §1.1) and requeue via 0x08281EA4 to
    [0x142416FC]+0x20; other types → free via 0x082824B0 (tag
    0x0832C034, line 0xCB). Then falls into the same post-drain
    block: zero the queue word byte-wise at 0x14241415, and if
    [[0x142416FC]+0x20] ≠ 0 call 0x08283348; then slot-free.
- Handle ≠ 0x40 (0x0826E3A8): if 5th arg ≠ 0 → jump to the
  post-drain block above (0x0826E33E: conditional 0x08283348 call +
  slot-free; queue NOT drained). If 5th arg == 0 and arg3 ≠ 0 and
  arg2 ≠ 0 → the remap/requeue walk at 0x0826E3D0 (matches queued
  nodes against a list from 0x082752BC/0x08281AC4, rewrites node
  bytes +1/+2, requeues). Otherwise → free the slot buffer only
  (0x082824B0, tag 0x0832C08D, line 0x1F9) and clear the slot.
  **Proven** as control flow; the remap walk's semantics are
  **inferred** from its shape.
- Other BL callers of release in the image (beyond the two AWS
  sites): 0x0829524C, 0x082952EE (fn 0x08295158), 0x08295E48
  (fn after the query, ~0x08295DF8), 0x0829649C, 0x08296532
  (fn 0x08296418), 0x0829661E (fn 0x08296600). Their argument
  patterns were not read in this run: **unknown** whether any pass
  handle 0x40 with a nonzero 5th arg.
- Rollback callers besides release: 0x0826D1EC (fn 0x0826D180),
  0x0826E1AE (fn 0x0826E178). **Proven** (BL scan).

`bt_hci_rho_rollback_rx_queue` (0x0826DF18) teardown, **proven**:
drains the queue word at 0x14241415 — per node: log, clear flag
bit 0 at node+0x12 if set (§1.1), requeue the node via
0x08281EA4 to [0x142416FC]+0x20 bracketed by 0x0829688C/0x082968CC
(**inferred**: lock/unlock pair). When the word reads 0: clear byte
0x1424141A, load the buffer at 0x1424141C, clear byte 0x14241419,
free the buffer via 0x082824B0 (tag 0x0832C050, line 0xE1) if
nonnull, clear the slot, and tail-call 0x08283348.
So the rollback does **not** free queued RX nodes — it moves them
to the [0x142416FC]+0x20 list and resets the RHO RX state
(word + two flag bytes + slot buffer). What the receiving side
loses is the pending RX queue contents in place; whether the host
link itself is dropped by this is **not** shown by these bytes —
the disconnect, if this path causes it, must be a downstream
effect of the state reset / notify below.

Tail target 0x08283348 **identified (proven bytes, inferred
names)**: push {r0,r1,r2,lr}; r0 = sp+4 → 0x081FC7C0; then
`[0x142418C4] |= 2`; 0x081FC7C4; 0x081FCA18(0); return. I.e. it
sets bit 1 of the word at 0x142418C4 between a paired
enter/exit (0x081FC7C0/0x081FC7C4 — **inferred** critical-section or
log lock pair, same pair used around other flag sets) and calls
0x081FCA18(0) (**inferred**: a notify/post that wakes a consumer of
that flag word). The word at 0x142418C4 is a different global from
both the RHOS context and the AWS global.

### 2.4 What `rho_state_dispatch` does with the resulting state

0x082CA248, pointer-referenced only (census pointer_refs=1, **no BL
callers — proven** by the scan): an LM-side state machine invoked
through a table/callback. It takes a state record (arg0) and the
object pointer at [0x14242DCC]:

- Guard: `0x082D2D38([obj+4]) == 0` → return 1 immediately.
- Log (0x081FD344, id 0x060C971E); state byte = [arg0]; state > 4 →
  assert helper 0x08267DD4 (file 0x0832E881, line 0xF9) and return 0.
- Cases (state stored back at [arg0], halfword result stored at
  [arg0+8]):
  - 0: if [obj+5]==1 → hw = 0x082CF654(9), state stays 1, return 1;
    else fall to the common step: hw = 0x082CF654(5), state = 2,
    return 1.
  - 1: 0x082CF614([obj+4], 0, 9, [arg0+12]); 0x082D2E18;
    0x082CA1E8; then common step (state = 2, return 1).
  - 2: 0x082CF614(..., 5, ...); 0x082D2E18; 0x082CA21C; hw = the
    smaller of 0x0829B5D8(8) / 0x082ABD62(8) (re-queried on the
    taken branch); state = 3, return 0.
  - 3: lookup 0x082D2854(obj+0x334, [arg0+1], 0x13): hit →
    0x0829B5CE, 0x082D2E18, 0x0829BD84, free via 0x08309150,
    hw = 0x082ABD62(8), state = 4, return 0; miss → second lookup
    0x082D2868: hit → copy a byte from the found entry to
    [obj+591], free, return 2; miss → return 0, state unchanged.
  - 4: lookup 0x082D287C(obj+0x334, 0xF, 6): miss → return 0;
    hit → value byte at entry+u16(entry)+1 mapped
    {0→0, 4→0x35, 5→0x28, 6→0x3A, other→assert line 0xEF} and
    stored at [obj+591]; free; return 2.
  **Proven** as control flow from the C + spot-checked bytes;
  callee identities are **unknown** (all `fn_*`/unresolved in
  names.json).
- Relevance: this is the LM RHO state progression (states 0→2→3→4
  with a side byte at obj+591 written in states 3/4). Nothing in it
  issues a disconnect; it consumes state produced elsewhere. No
  code path from §2.3's globals (0x14241415/19/1A, 0x142418C4) into
  this function's inputs was established in this run: **unknown**
  whether the rollback's flag word feeds this dispatch.

### 2.5 What `bt_l2cap_rho_update_context_internal` republishes

0x0827CBD8 (role = arg0, ctx = arg1), **proven**:

- arg1 == 0 → log-format call 0x081FC7FC(str 0x060DBAE4+0x4E,
  0x70, 0).
- Always: 0x081E4E00(0x0832CAC0, role) — 0x081E4E00 references
  `__wrap_printf` (**inferred**: this emits the
  `bt_l2cap_rho_update_context_internal, role:0x%x` log line with
  format at 0x0832CAC0).
- role == 0x40 → 0x0827CA40(ctx), return 0. role == 0x20 →
  0x0827CAA4(ctx), return 0. Any other role → log-format call
  0x081FC7FC(str 0x060DBB5A+0x4E, 0x78, 0), return 0.
- 11 BL call sites (0x08270A1E … 0x08292944). It republishes the
  role value to the log/printf path and fans out to one of two
  per-role context appliers; it does not itself touch the HCI RX
  queue or the AWS global. **Proven** (bytes); applier semantics
  **unknown** (bodies not read).

### 2.6 RHOS side and the ~1 s scale

- Context 0x142318B0: +6 state byte (0x40 = role held, per the
  Task U record), +7, +8 peer field (32-bit here; the +0x1C/+0x20
  pair is the 64-bit peer field used by `rhos_schedule`), +0x14
  gate byte, timer slots at +0x24 (schedule) and +0x28 (retry).
- `rhos_retry_check`: gate is exactly `ctx+0x14 == 0x60`; on query
  return 0x03FFFFFA it re-arms the retry timer via 0x081FA320(slot
  ctx+0x28, delay 100). Any other return (incl. 0x03FFFFF1 from the
  query's fail path) is returned with **no re-arm in this
  function**. **Proven.**
- `rhos_schedule`: if the 64-bit peer field (+0x1C/+0x20) ≠ 0, arms
  0x081FA320(slot ctx+0x24, delay 5000) and returns 0; else runs
  `rhos_retry_check` and, on a return that is nonzero and ≠
  0x03FFFFFA, calls 0x081FA404. **Proven.**
- Timer arm helper 0x081FA320, **proven**: creates the timer via
  0x08309920(name, 0xFFFF, …) if the slot is empty, then calls
  0x08309850(handle, mode = 4, **delay + 1**, 0). Both callees live
  in the 0x08309xxx import region (OS services outside the CM4 app
  image; unresolved in names.json).
- **Timer unit: unknown from the code in this image.** The unit
  lives in the external OS behind 0x08309850. The delays that reach
  it are 101 and 5001 units. Consequences, both **inferred**:
  unit = 10 ms → retry period 1.01 s, schedule period 50.01 s;
  unit = 1 ms → 101 ms / 5.001 s (a ~1 s drop would then need ~10
  retry cycles, but the re-arm only happens on the 0x03FFFFFA
  return, whose producer inside role scan's callback table /
  0x08296680 was not identified — **unknown**).
- No other ~1000-valued timer exists in the promoted CM/GAP set
  (standing record, Task U) and `docs/firmware-analysis.md` records
  a segment-wide scan finding no ms-valued connection timer. The
  ~1 s scale is therefore accounted for only conditionally: the
  100-unit RHOS retry at a 10 ms unit, or an event count/peer-side
  timeout not in this image. **Unknown** which.

## 3. Emulator reproduction attempt

Attempted in this worktree (2026-12-29): ran the existing lifecycle
tests `emulator/d3Lifecycle.test.ts` and
`emulator/dlConnectionAttempt.test.ts` under vitest (node_modules
borrowed from the main checkout; a fresh worktree has none).

- Result: **no reproduction, and no completed run.** The 270 s
  timeout killed the run with no test output (these tests drive
  hundreds of millions of cycles; the standing audit's runs are
  far longer). This attempt adds no new dynamic evidence.
- Standing evidence (docs/emulator-completeness-audit.md, D3):
  over 700M cycles the accepted idle never enters any AWS/RHOS/GAP
  event entry (entry counts 0, no writes to the AWS global or RHOS
  context after instruction ~20M); D3 (virtual-host lifecycle) is
  **not claimed**. The block is interrupt-shaped host-connection
  arrival behind a BASEPRI mask the honest trajectory never lifts.
- Missing pieces, named exactly:
  1. **A second bud instance** — no paired-bud execution exists;
     the AWS link's far end (the partner bud whose state
     `partner_state_update` reports) has no model at all.
  2. **AWS link transport** — nothing delivers AWS-MCE frames
     between two instances (or injects them into one), so
     +8/+9 of 0x1424193C can never change in emulation.
  3. **HCI RHO command/event path** — no model feeds HCI RHO
     commands/events into the CM4; the RX queue at 0x14241415 is
     never populated dynamically.
  4. **Host connection arrival** — baseband/aggregator interrupt
     source model (audit model 14's named gap) plus the B-1
     host-init completion that unmasks interrupts; without these
     no connect event reaches LC/DM2L/GAP/AWS at all.
  5. **Timer service model for 0x08309850/0x08309920** — the RHOS
     retry/schedule timers are external OS calls; no tick source
     with a known unit drives them in the emulator, so even a
     hand-seeded RHOS state could not be shown to fire at 100 or
     5000 units.
  6. **Radio link / supervision** — no model of the BR/EDR link to
     a host, so "drop" and "reconnect" are not observable events
     in emulation even if the firmware state moved.

## 4. Hypotheses (ranked)

### H1 — AWS-triggered RHO rollback on first role resolution (rank 1)

Mechanism: shortly after first host connect, the AWS partner link
comes up (update arg 0x40 succeeds → AWS +8 = 0x40), RHOS reaches
state +0x14 = 0x60, and `rhos_retry_check` runs the query. The
query's role scan either returns an "other" status (→ query calls
release(0x40, …, stack 0x03FFFFF1) directly) or exhausts its table
with 0x08296680 nonzero (→ role scan calls release itself). Either
way release takes the full rollback: the HCI RHO RX queue is
drained/reset, flag bytes 0x14241419/1A clear, the slot buffer is
freed, and bit 1 of [0x142418C4] is set with a notify. If that reset
lands while the host link's RHO context is still being established,
the link drops; the peer/host then reconnects into an already-
resolved role state (latch +9 / role state settled), so the second
connect holds.
For: every link in the chain is **proven** in code (§2.1–2.3),
including that both AWS call sites force the rollback branch; the
mechanism needs no host involvement, matching iOS+Android; a
one-shot-after-first-connect shape matches "reconnect stays".
Against: no byte in §2.3 disconnects anything — the drop must be a
downstream effect of the RX-queue/state reset, not yet traced to
an LM disconnect path; the trigger timing (why ~1 s, why only the
first connect) is not in these functions; role-scan's return value
on a real first connect is **unknown**.
Kill/confirm test: maintainer UART/btsnoop capture during a repro
— needs to show, in order: AWS link-up, the query's log ids
(0x0603119A fail / role-scan log 0x06030FE2), release's log
0x06040FA8 and rollback's node log 0x06041201, then the HCI/L2CAP
disconnect, all inside the ~1 s window; absence of the rollback
logs before the disconnect kills H1. Emulator: blocked (§3).

### H2 — RHOS retry loop drives a delayed, repeated role renegotiation (rank 2)

Mechanism: RHOS sits in the +0x14 = 0x60 state with the peer field
unresolved; each retry (delay 100) re-runs the query; a
0x03FFFFFA return keeps the loop alive until the peer field lands,
at which point `rhos_schedule` arms the 5000 delay and the handover
completes — but the intervening release/rollback activity (H1's
path, taken on some retry) drops the host link once, ~1 s after
connect (100 units at a 10 ms tick = 1.01 s, or ~10 retries at
1 ms).
For: the retry re-arm and the 100/5000 pair are **proven**; this is
the only in-image timing source that can produce a ~1 s scale at
all (§2.6); `rhos_schedule`'s branch structure (peer field zero vs
nonzero) is exactly a "wait for partner, then proceed" shape.
Against: the timer unit is **unknown** — at 1 ms the first retry
fires at 101 ms, not ~1 s, and the loop only continues on the
0x03FFFFFA return, whose producer was not identified; nothing
shows the query is even entered before the drop.
Kill/confirm test: UART log timestamps — RHOS log ids 0x06026F0B /
0x06026F55 (retry_check) repeating at a fixed period before the
drop would both confirm H2 and measure the timer unit directly
(period = 101 units). A single retry entry, or none, kills it.

### H3 — Partner-state flap: `link` byte rewritten under the query (rank 3)

Mechanism: `aws_mce_partner_state_update` is called from two
unrelated functions (0x081FE148, 0x08295C10); if, during first
connect, an update with a different arg (or a failing lookup,
which stores 0) lands between the query's gate check and the role
scan, the AWS state the scan acts on is not the state the gate
validated — a stale-role release/rollback fires against a link
that has already moved on, dropping it; the settled second connect
sees a stable byte.
For: the +8 byte is written unconditionally on every update call
(**proven**), the query reads +8/+9 once at entry with no recheck
(**proven**), and the two lock helpers (0x082832D0/0x082832EC)
bracket only parts of each function. Against: no evidence any
update actually interleaves (single-threaded message dispatch
would serialise them — **unknown**); no observed second arg value.
Kill/confirm test: UART capture showing update log id 0x06031933
with arg ≠ 0x40 (or a failed lookup) timestamped between the
query's entry and the release log 0x06040FA8 during a repro.

### H4 — LM `rho_state_dispatch` mis-step on the post-rollback state (rank 4)

Mechanism: the rollback's notify (bit 1 of [0x142418C4]) wakes an
LM consumer that runs `rho_state_dispatch` with a state record the
rollback just invalidated; a case-3/4 lookup miss or the case-4
value-byte assert path (lines 0xEF/0xF9) leaves the LM RHO state
half-advanced, and the link is torn down by LM supervision and
rebuilt cleanly on reconnect.
For: dispatch is table-invoked with no BL callers (**proven**), so
its trigger being the notify word is plausible; cases 3/4 write
the side byte at obj+591 from parsed entries — a stale entry would
corrupt exactly one handover. Against: **no code path** from
0x142418C4 or the rollback globals into dispatch's inputs was
found; dispatch itself contains no disconnect; this is the least
evidenced hypothesis.
Kill/confirm test: btsnoop/UART showing an LM assert
(0x08267DD4, file string 0x0832E881) or a state regression
(3→2, 4→2 returns) at the drop; a clean 0→2→3→4 progression
through the drop kills it.

### H5 — Profile/L2CAP republication race (rank 5, weakest)

Mechanism: `bt_l2cap_rho_update_context_internal` fans the new
role out to the per-role appliers (0x0827CA40 for 0x40, 0x0827CAA4
for 0x20) from 11 call sites; if a profile reconnect driven by one
applier lands while the H1 rollback is in flight, the profile
layer tears the link down and re-establishes it.
For: the fan-out and call-site count are **proven**; the standing
record notes partner-detach surfacing to the sink/profile layer.
Against: this function only logs and calls the two appliers —
their bodies were not read, and nothing connects them to a
disconnect; kept for completeness, not because evidence points
here.
Kill/confirm test: read 0x0827CA40/0x0827CAA4 (next tranche) — if
neither can reach a disconnect or the rollback, H5 dies on paper
without a capture.

## 5. Open items handed forward

- Timer unit behind 0x08309850 (blocks the ~1 s accounting).
- Who calls `aws_mce_partner_state_update` with arg 0x40, and the
  bodies of 0x081FE148 / 0x08295C10.
- Argument patterns of the six non-AWS release callers (§2.3).
- Producer of the 0x03FFFFFA return (role-scan callback table at
  0x0832E37C / 0x08296680's callee 0x0826BFB0).
- Who clears AWS +9 after the query's 0/0x03FFFFF9 path.
- Consumer of [0x142418C4] bit 1 (the rollback notify target).
- The §1.1 C-view defect in the rollback conversion (documented,
  not fixed, per investigation-only scope).
