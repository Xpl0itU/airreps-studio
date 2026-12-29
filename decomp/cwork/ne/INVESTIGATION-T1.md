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

## 6. Addendum, 2026-12-29 (evening): single-bud field evidence

Investigation record only. No new code evidence was produced in
this pass: §6.1 is field evidence, §6.2 and §6.3 reason over §2's
proven facts plus that evidence (inferences labelled as such),
and §6.4 specifies the capture that discriminates the survivors.
§4's ranking is the pre-evidence record; the ranking in §6.2
supersedes it. The mechanism sections (§2) are unchanged.

### 6.1 The evidence

On 2026-12-29 the maintainer reported, of his real pair (Pro 3
V7 TB, stock V310.1.865.8, the Task NH harvest pair): the
double-connection bug **happens when he uses only one bud at a
time**. His words: "Double pair/disconnect bug happens when you
only use one bud at a time if that helps, I can get some logs
too from my android". He offered Android logs; §6.4 is written
against that offer.

Scope, stated plainly: this establishes **occurrence under the
absent-partner condition** (one bud in use, the other not
participating). It does not establish non-occurrence in dual-bud
use: no dual-bud repro has been logged either way, and the only
dual-bud capture on record (Task NF's first-pairing capture)
held one clean 95.7 s connection with no repro in it. The
re-ranking below rests on occurrence in single-bud use, which
holds under either reading.

Carry-over of the code evidence: §2 was read off the .10 image
and his pair runs .8. Per Task NI's delta map and per-record
classification, every §2 function (0x081FA390, 0x081FA608,
0x0826DF18, 0x0826E2F8, 0x0827CBD8, 0x08283348, 0x082954DC,
0x08295D64, 0x082966B8, 0x082CA248) is classified **identical**
between .8 and .10: all ten lie outside the changed core
(VMA [0x082429DA, 0x082650C8)), none is among the 88
scattered-diff records, and none straddles. The §2 mechanism
evidence therefore applies to his pair's build on the same
footing as to .10. **Proven** as a lookup in NI's published
classification, re-checked in this pass.

### 6.2 What the absent partner does to the proven machinery

**The retry path's home is the absent-partner condition.**
`rhos_schedule` runs `rhos_retry_check` exactly on its
zero-peer path (peer field +0x1C/+0x20 == 0, §2.6), and the
retry loop's exit is the peer field landing. In dual-bud use
that state is transient: the partner is awake nearby, the AWS
link forms, the peer field lands, the 5000 arm takes over. In
single-bud use the peer field has nothing to land from, so the
zero-peer regime is not a transient around first connect, it
is the steady state for the whole window in which the bug
fires. Whatever the retry/query machinery can do wrong,
single-bud use gives it the most opportunities to do it, at
exactly the symptom's moment. Branch structure **proven**
(§2.6); the regime reading is **inferred**.

**The query gate's partner-free satisfiability is now the
decisive open question.** The gate (§2.2) needs the channel
lookup (id 0xD, on the peer field) to return 0, `link` (+8) ==
0x40, and the latch (+9) == 0. None of the three is proven to
require a live partner: both lookups (0x08282898 in the query,
0x082950F2 in the update) are table lookups whose behaviour on
a partner-less state is **unknown**, and `link` == 0x40
requires an `aws_mce_partner_state_update` call with arg 0x40
whose own lookup succeeded, from one of two caller functions
whose bodies were not read (§5). If those callers are driven
by partner-link events, the gate can never pass in single-bud
use and H1/H2 are dead. If either can run on local state, the
gate passes with no partner present. The field evidence
promotes this §5 item from background to decisive, and it is
settleable on paper (read 0x081FE148 and 0x08295C10) without
any capture.

**The scan's fall-through points at the release branch when
nobody answers.** Role scan walks a record table
(0x082757A0(buf, 2)) and a 13-entry callback table per record
(§2.2). The values that take the copy path (0 / 0x03FFFFF9,
latch left set) come out of that walk. If the table holds
partner/AWS records and the partner is absent, the walk has
nothing to resolve against, and the scan falls through to
0x081FC7D8() and 0x08296680's query-struct call toward the
peer (0x0826BFB0); a nonzero return there makes role scan
itself call release(0x40, ..., 0x03FFFFF1), the full rollback.
The record table's identity and 0x0826BFB0's no-peer return
value are **unknown**, so this is a shape, not a proof. But
the shape is that an absent partner routes the scan toward
its release branch, not away from the chain: the naive
objection to H1 ("no partner, no AWS activity, chain inert")
is not supported by the code as read.

**The partner-state writers lose their subject.** H3's flap
needs `aws_mce_partner_state_update` calls interleaving with
the query. In single-bud use there is no partner state to
report; any update traffic that remains is local-state driven
(same two unread caller bodies). The proven facts under H3
(unconditional +8 write, no recheck in the query) stand, but
the flap's original fuel, partner-state churn during first
connect, is absent exactly where the bug is now known to fire.

### Re-ranked hypotheses

| # | Hypothesis | Was | Effect of the field evidence |
|---|---|---|---|
| 1 | H1 AWS-triggered rollback on first role resolution | 1 | Strengthened |
| 2 | H2 RHOS retry loop | 2 | Strengthened |
| 3 | H6 Late role promotion of the lone bud (new, §6.3) | n/a | New |
| 4 | H3 Partner-state flap | 3 | Weakened |
| 5 | H4 LM dispatch mis-step | 4 | No bearing |
| 6 | H5 L2CAP republication race | 5 | No bearing; overtaken |

Per hypothesis (mechanism statements remain §4's; this is the
delta reasoning only):

- **H1 (rank 1, strengthened).** The chain's trigger
  conditions are the zero-peer regime's own machinery (§6.2):
  the retry path that reaches the query is the path taken
  when the peer field is zero, and the scan's no-answer
  fall-through ends at the release call. Single-bud use is
  the condition that holds the firmware in that regime
  longest. The one-shot shape still fits: after the drop, the
  reconnect is built on whatever the first pass settled, and
  §2.2's latch asymmetry gives the machinery a way to not
  repeat itself. Residual weaknesses unchanged: no byte in
  §2.3 disconnects anything, and the gate's partner-free
  satisfiability is the open question above.
- **H2 (rank 2, strengthened).** The retry loop's exit
  condition is the peer field landing; in single-bud use it
  never lands, so retries accumulate around first connect
  instead of ending after a pass or two. This also gives H2 a
  dual-bud reading consistent with the field report: the
  partner lands the field early, the 5000 arm takes over, and
  the window in which a retry pass can take the release
  branch closes before it is used. The ~1 s accounting is
  unchanged and still conditional (timer unit unknown,
  0x03FFFFFA producer unknown).
- **H6 (rank 3, new).** See §6.3.
- **H3 (rank 4, weakened).** Per §6.2: the flap's fuel is
  gone under the condition where the bug fires. It survives
  only in a local-writer form (two local callers racing the
  query), which is a different and less motivated claim than
  the original. The bodies of 0x081FE148 / 0x08295C10 decide
  both this and the gate question.
- **H4 (rank 5, no bearing).** The field evidence adds no
  path from the rollback globals into `rho_state_dispatch`'s
  inputs, and takes none away. Its weakness was never
  partner-related.
- **H5 (rank 6, no bearing; overtaken).** The republication
  fan-out runs on the used bud with or without a partner, so
  the evidence neither feeds nor starves it. It falls to last
  because H1/H2 gained and H6 entered above it, and because
  its kill test remains a paper read (0x0827CA40 / 0x0827CAA4)
  that needs no capture and still has not happened.

### 6.3 H6: late role promotion of the lone bud (new)

Mechanism: the bud he takes out is, at connect time, holding
the secondary (partner-side) role, either because roles in
this pair are elected and the election has not run yet, or
because the bud that stayed in the case is the pair's
designated agent. The lone bud accepts the phone connection
in that unresolved state; its role resolution then completes
late (driven by the same RHOS retry machinery of §2.6, now
resolving with no peer to consult), it promotes itself to
agent, and the connection built against the old role is torn
down and rebuilt under the resolved role. The second connect
holds because the role is settled and, if stored, stays
settled.

For: it is the only hypothesis that explains single-bud
specificity by itself rather than by degree. In dual-bud use
the agent bud is present and takes the phone link from the
start, so no promotion is needed and no drop occurs. The RHOS
context carries role as acquired state (ctx+6, "0x40 = role
held", §2.6), and the L2CAP layer republishes role to two
different per-role appliers (§2.5), so a mid-connection role
change has real, divergent work attached to it.

Against: no byte read so far shows a promotion path, a stored
per-bud role, or the first connection being accepted in the
secondary role. If roles are fixed per bud (one bud always the
agent), H6 predicts the bug follows one physical bud, which
the maintainer's report does not say: he reported the
condition, not a bud. If he reproduces with either bud alone,
the fixed-role form of H6 dies, and only a dynamic-election
form survives; that form then owes an explanation of why
election completes late only when the peer is absent, at
which point H6's mechanism collapses into H1/H2's regime with
a different teardown step.

Kill/confirm tests: the bud-identity contrast and the Role
Change observables in §6.4 (items 5 and 3). A Role Change
event (0x12) on the phone link at the drop, present across
repros, promotes H6 into contention for rank 1. Either-bud
reproduction with no role change anywhere kills the
fixed-role form and demotes the rest.

### 6.4 Discrimination spec: the Android HCI capture

Purpose: one capture, taken under the setup below, settles or
kills most of the table in §6.2. The existing capture (Task
NF) cannot be mined for this: it is a dual-bud pairing session
with no repro in it. A new capture is required.

Setup (all of it matters):

- HCI snoop log: Enabled (full), then Bluetooth off/on so the
  setting takes effect, as before.
- ONE bud out and in use; the other bud in the closed case in
  another room. The partner must be unable to form the AWS
  link; a partner in a closed case on the same table may still
  wake and participate, which would silently void the
  condition.
- Note which physical bud (left or right) for every run.
- At least 3 repros with one bud, then at least 3 with the
  OTHER bud alone (item 5 is void without this).
- Two blocks: block A, consecutive repros without returning
  the bud to the case between attempts; block B, the bud
  returned to the case (case closed, a few seconds) between
  attempts (item 7).
- If feasible, 2 dual-bud control runs (both buds out): the
  signature's absence there is what would upgrade "happens in
  single-bud use" to "only in single-bud use".
- Optional, if timing allows: one run where the partner is
  brought out about 5 s after the first connect (item 8).

Observables, and what each decides:

1. **Who ends the first connection, and with what reason.**
   Read whether an HCI Disconnect command (0x0406) from the
   host precedes the Disconnection Complete event (0x05), and
   the event's reason code. A host Disconnect command first
   means the phone ended it: all six firmware hypotheses die
   together and the investigation moves to the phone stack. No
   host command, with an orderly remote reason (0x13 Remote
   User Terminated Connection, or its orderly neighbours
   0x14/0x15): the bud's stack closed the link deliberately,
   consistent with H1/H2/H6's state-reset shape. Reason 0x08
   (Connection Timeout) or 0x22 (LMP Response Timeout): the
   bud stopped answering, a reset/wedge-class event; H1 then
   survives only in a form where the rollback's downstream
   effect wedges the link, and a controller-reset mechanism
   enters the table.
2. **Drop latency.** Connection Complete (0x03) to
   Disconnection Complete, per repro. A tight cluster at one
   constant (about 1 s, spread of tens of ms) points at a
   timer or budget expiry: supports H2, and bounds the timer
   unit (if the acting expiry is the first retry, the unit is
   about latency/101, the 10 ms reading of §2.6). A wide
   spread (a few hundred ms to about 2 s) points at
   event-driven resolution: supports H1/H6 over H2.
3. **Role Change events (0x12).** Any Role Change on the
   phone link between connect and drop, or between drop and
   reconnect, supports H6's phone-link form. None across all
   repros kills that form of H6 (its AWS-role form is then
   decided by item 5 alone). Compare the second connection
   too: a role change appearing only around the first
   connection is the H6 signature; identical (absent) role
   behaviour on both connections is neutral.
4. **Inter-connection gap.** Disconnection Complete to the
   next Connection Complete. Sub-second, with the bud
   immediately connectable again: the bud stayed alive and
   reset state, not silicon (supports H1/H2/H6 as state
   mechanisms). Several seconds with a cold re-setup:
   consistent with a bud reboot, and would reopen the reset
   question alongside item 1's timeout reasons.
5. **Bud identity.** The bug follows the CONDITION (either
   bud alone reproduces): H1/H2 gain, H6's stored-role form
   dies. The bug follows ONE BUD (only one of them, used
   alone): H6 gains decisively, and H1/H2 owe an explanation
   of why the absent-partner condition bites on one bud only,
   which is H6's claim restated.
6. **Second connection's build-up vs the first.** Compare the
   L2CAP/profile sequence channel by channel (SDP, RFCOMM,
   AVDTP, AVCTP, HFP, and any AACP channel on PSM 0x1001,
   which NF's capture showed an Android host does not open). A
   step the first connection attempts and stalls at, at about
   the drop point, or a channel that only the second
   connection establishes: the first connection was built on a
   different, pre-resolution state (supports H1/H6). Identical
   sequences, the second simply surviving: a one-shot state or
   timer event on the first pass (supports H2, or H1's latch
   asymmetry).
7. **Case-return contrast (block A vs block B).** If the bug
   recurs on every block-B first connect but not within
   block-A sessions, the state that protects later connects
   is volatile (RAM): consistent with the +9 latch and RHOS
   RAM-state readings in H1/H2. If it does not recur even in
   block B once the pair has connected that day, the
   resolution persists somewhere; no proven step in §2 writes
   it to NVDM, so that outcome would push toward H6's stored
   form or an unexamined persistent record, and would itself
   be a finding.
8. **Late-partner control (optional run).** Partner brought
   out about 5 s after the first connect. If its arrival
   before the usual drop point prevents the drop, the absent
   partner is causally on the path (H1/H2 gain decisively).
   If the drop happens anyway at the usual latency, the
   trigger was already committed before the partner could
   matter (weakens the pure absent-partner readings; favours
   H6 or a first-connect-local mechanism).

What this capture cannot show, stated once so nobody asks it
to: the firmware log ids used in §4's kill tests (0x0603119A,
0x06030FE2, 0x06040FA8, 0x06041201, 0x06026F0B, 0x06026F55,
0x06031933) are internal debug-log lines; they do not traverse
HCI and will never appear in btsnoop. Only a UART/debug
capture from the bud itself would show them, and no such route
is established for a retail pair. LMP is below HCI: the
role-switch negotiation itself, and any LMP-level rejection,
are invisible except through their HCI shadows (items 1 and
3). The AWS bud-to-bud link is a separate radio link the phone
is not a party to: whether the partner woke, what the scan's
record table held, and all partner-directed traffic are
invisible from the phone, inferable only from the used bud's
phone-side behaviour. The timer unit and the 0x03FFFFFA
producer stay invisible; item 2 can bound the unit but cannot
name it. Btsnoop timestamps are the phone controller's and are
good to the millisecond class, which is sufficient for every
item above.

## 7. Addendum, 2026-12-29 (late evening): the two caller bodies, the gate verdict, and the wear-trigger correction

Investigation record only; no firmware behaviour changed.
Method: fresh Capstone disassembly of the stock .10 CM4
segment (same image and mapping as §1), pool-resolved, this
run. C views were read where they exist and are labelled as
views; bytes win on any disagreement, and the load-bearing
tests below were verified against bytes (the §1.1 lesson).
§6.2 named the decisive open question: can the query gate
(§2.2) pass at all with no partner present? That hinges on
the two unread caller bodies of
`aws_mce_partner_state_update` (0x082954DC): 0x081FE148 and
0x08295C10. Both are now read, plus one level deeper where
the bodies pointed (the update's and the query's lookup
helpers, the latch writers, the registration tables).

### 7.1 Corrections to §2's vocabulary (bytes over views)

- The update's "channel lookup" 0x082950F2 is not a channel
  lookup. It is a pure arithmetic classifier of the update's
  own argument — no memory access, no state: it returns
  nonzero iff arg ∈ {0x10, 0x30, 0x34, 0x38, 0x40} (bit test
  on (arg − 0x34) against mask 0x1011, plus the
  (arg & 0xDF) == 0x10 case). So `update(x)` stores `x` to
  the link byte (+8) iff x is in that set, else stores 0 —
  deterministically, in every machine state. **Proven.**
- The query's "channel lookup" 0x08282898(id, ptr) is a
  sentinel compare: it returns 1 iff [ptr+4] ==
  0xFFEEDD00 | id (for the query, id 0xD → 0xFFEEDD0D), else
  0 (rsbs/adcs equality idiom, byte-verified). The gate's
  first leg therefore fails only when the peer record's +4
  word holds exactly that sentinel. **Proven** as bytes;
  what [peer+4] holds when the partner is absent is
  **unknown** (see 7.3).

### 7.2 The two caller bodies

**0x081FE148 — a local app-module event handler; can never
set link = 0x40.**

- Shape: arg0 is an event id 1–4 (TBB dispatch; out-of-range
  returns 0x03FFFFF1). arg1 is an event message pointer.
  Registration: a single pointer at 0x081FEA60 in a module
  descriptor record alongside the module's own state byte
  (0x14231EE8) and its log string table (0x08338C50); no BL
  callers (BL scan re-run this pass: none). **Proven.**
- Case 0 (id 1) is the only case that calls update. It reads
  r4 = the byte at [0x14234842 + 0x1C] via getter 0x08221B84
  — a byte of the locally held **partner-info record**: the
  0x08221xxx cluster mirrors the local bud-info record
  (0x14234812) into it (0x08221DF8 seeds +0x1C/+0x1D from the
  local record's +0/+0x27 bytes; setter 0x08221B50 writes
  +0x1C from seven app-space call sites). Nothing in any of
  the four cases reads the AWS link, the AWS global, or any
  partner-arrival state; the callees are local getters, list
  walks over the event message, struct copies from local
  records, and log calls. The handler **can execute with the
  partner absent** — that is a code property, **proven**. Who
  posts event ids 1–4 to it is **unknown**.
- Its two update sites: 0x081FE1AC passes arg = 0 always
  (the r4 == 0 branch) — it can only clear the link byte.
  0x081FE216 passes 0x30 if r4 == 0x20, else r4 itself, and
  is reached only when r4 ≠ 0 **and** (r4 & 0x30) ≠ 0.
  r4 == 0x40 fails that mask test (0x40 & 0x30 == 0) and is
  diverted to the plain return before the call. So this
  function can store link ∈ {0, 0x10, 0x30, 0x34, 0x38}
  (whichever its byte takes) but **can never store 0x40** —
  **proven** from bytes, independent of the byte's runtime
  values. Cases 1–3 (0x081FE280 / 0x081FE2A0 / 0x081FE2FC)
  contain no update call (consistent with §2.1's
  segment-wide BL scan) and only manipulate local module
  state. **Proven.**

**0x08295C10 (`aws_mce_sync_proc`) — the AWS sync-state
processor; holds the only update(0x40) call site in the
image.**

- The C view (Task DQ) **agrees** with the bytes on every
  load-bearing point checked this run: the entry bail set,
  the bit-5 branch, both update call arguments, the latch
  clear. Labelled a view; the statements below are from
  bytes.
- Registration: a single pointer at 0x0832C9F8 in a dispatch
  record at 0x0832C9E8 — {9, 8, 0x08295A79, 0x08296039,
  0x08295C11, 9, 0x08295A79, 0, 0} — grouping it with
  0x08295A78 and 0x08296038. No BL callers (**proven**).
  Pool references to the record base come from L2CAP-layer
  functions 0x0827B7FC / 0x0827B830 (and to the neighbouring
  field from 0x0827A800 / 0x0827A830 / 0x0827B6B0): the
  record is consumed by the L2CAP/RHO layer, i.e. this is a
  channel-registration record, not an app-task subscription.
  **Proven** as references; the dispatcher's exact call
  conditions are **unknown** (see 7.3).
- Entry behaviour: reads the current link (+8) and latch
  (+9). Returns immediately if link ∈ {0, 0x34, 0x38}. Its
  arg0 is a message struct (payload at +0x23, type byte at
  +0x18, halfword at +0x14); arg1 selects a sub-path.
- update(0x40) at 0x08295CA0 — the **only** call site in
  the image that passes 0x40 to update (the other three
  sites are accounted for above and in §2.1). Its path
  conditions, all read at entry: link has bit 5 set — and
  since update can only have stored {0, 0x10, 0x30, 0x34,
  0x38, 0x40}, bit-5-set at entry means **link == 0x30** —
  latch ≠ 0, and arg1 == 0. Before the call it forwards the
  message payload through 0x08296418 / 0x08296578 and
  dereferences the record pointer at [global +4]. After
  the call, on the latch == 2 branch, it runs the block at
  0x08295D16 which sets latch := 0 (see 7.3). **Proven.**
- Its second site, update(0x30) at 0x08295CFC, requires
  link == 0x40 already and latch == 2: a downgrade step
  inside the established-0x40 state. It cannot bootstrap
  link = 0x40. **Proven.**

### 7.3 The gate, leg by leg, with the partner absent

Writer census (this run): a pool-reference scan for the
AWS global base 0x1424193C finds 27 references in 24
functions. Among them, **update is the sole writer of +8**
(every other function only loads it), and the complete set
of +9 (latch) writers is: the query itself (:= 1 on its
pass path; := 0 restored on its direct-release path),
0x08295C10 (:= 0), 0x08296038 (:= 0), 0x08295158 (:= 0,
twice), and 0x08296238 (:= 2 — the only nonzero writer
besides the query). **Proven** within the pool-reference
evidence class (a writer computing the base arithmetically
without a literal would escape the scan; none is known).

- **Leg 1 — sentinel compare on the peer record.**
  Passes for every value of [peer+4] except 0xFFEEDD0D.
  What an absent partner leaves in that word (zero, a stale
  record pointer, or the sentinel) was not established by
  anything read in this pass: **unknown**. This leg is not
  proven to block a partner-free pass, and not proven to
  allow one.
- **Leg 2 — link == 0x40.** Equivalent to "the most recent
  update call had arg 0x40", which happens at exactly one
  site, behind this conjunction: (a) link == 0x30 already —
  settable partner-free by 0x081FE148 (r4 ∈ {0x20, 0x30}),
  a local code path (**proven** possible; whether the byte
  takes those values in single-bud use is a runtime fact,
  **unknown**), the only other source being sync_proc's own
  downgrade, which presupposes 0x40; (b) latch ≠ 0 at
  sync_proc entry — for latch == 2 the sole source is
  0x08296238, called from exactly one site (0x08295B0A in
  0x08295A78) on a record-stream parse path (record type
  0x87, a byte == 0x11 inside), which also stores the
  record pointer sync_proc dereferences; (c) sync_proc
  itself invoked with arg1 == 0 in that state. On the
  latch == 2 route, sync_proc's own flow then clears the
  latch to 0 immediately after setting link = 0x40,
  leaving exactly the gate's required state (link 0x40,
  latch 0) — a coherent designed sequence: 0x08295A78 /
  0x08296238 prepare (latch 2, record stored), sync_proc
  converts (0x30 → 0x40, latch → 0), the query may pass.
  **Proven** as code; the sequence's coherence is
  **inferred**.
- **Leg 3 — latch == 0.** The resting state; no writer is
  needed to satisfy it, and the nonzero writers are
  accounted for above. It blocks only a query that arrives
  while a previous pass left the latch at 1 (the §2.2 copy
  path) or a 0x08296238-set 2 has not yet been consumed.
  **Proven.**

**Verdict: conditional.** The gate is **not** structurally
partner-locked: leg 2's precondition (link = 0x30) has a
purely local writer, leg 3 is the resting state, and leg 1
blocks only on one sentinel value. But a complete
partner-free pass routes through the AWS sync cluster —
0x08295A78's record stream (for latch = 2 and the stored
record) and sync_proc's invocation — and the provenance of
that cluster's input is where this pass's evidence runs
out. The cluster's registration record is consumed by
L2CAP-layer code (7.2), which points to channel-driven
invocation (**inferred**: partner AWS traffic); no local
generator of the 0x87/0x11 record stream was found in the
functions read, but the cluster's send side
(0x08296418 / 0x08296578) shares the same channel
abstraction, so a locally originated stream entering the
same handlers is not excluded (**unknown**). Decisive
next evidence, either of: (i) one more paper level — read
how 0x0827B7FC / 0x0827B830 consume the record (receive
only, or also local channel events such as channel-open);
(ii) a UART/debug capture showing whether sync_proc's log
id 0x06031200 fires in single-bud use before a drop. If
the cluster is partner-traffic-only, the gate never passes
in single-bud use and H1/H2 (in any form that runs through
the query) are dead there; if any leg of it is locally
drivable, the gate passes partner-free and they live.

### 7.4 The wear-trigger correction (field evidence, 2026-12-29 21:09)

The maintainer corrected NN's timeline the same evening:
"The disconnect and connect happened right after I put the
earbud in my ear, and I did put the bud back in the case
before stopping." Re-reading NN's capture
(`docs/hci-capture-single-bud-2026-12-29.md`) with that:
connect at t≈3.4 s with the bud out of the case **in his
hand**; ~26 s of stable link while held; the bud-initiated
orderly teardown at t≈33.7–34.0 (reason 0x13, no host
Disconnect command) fired **right after in-ear insertion**.
The measured 30.609 s is therefore **not** the bug's
latency — it is hand-time plus insertion. The effective
latency is insertion → drop: not precisely measured
(the insertion instant is not in the log), "right after"
per his report, consistent with the ~1 s of the original
description — in normal use, out-of-case and in-ear are
seconds apart, which is why it read as connect-then-drop.
NN's §6.4-item-2 scoring (the 30.609 s point matching
neither predicted band) is superseded by this reading.
**Field evidence + NN's measurements; the insertion
instant's placement is inferred from his report.**

Wear reachability of the chain, as far as this pass read:

- Neither caller body is an ear-state writer or reader:
  0x081FE148's input byte is the partner-info record byte
  (7.2), and 0x08295C10's body contains no sensor or wear
  reference. No function read for this section (the query,
  role scan, release, rollback, RHOS check/schedule, the
  sync cluster, the 0x08221xxx cluster) references any
  ear/wear state, and the corpus names table contains no
  wear/ear entry at all. The two raw "IN_EAR" byte hits in
  the full image (0x08399874, 0x083AD82C) sit in identical
  binary, non-CM4 data — coincidences, not strings.
  **Proven** for the bodies read; a negative over the whole
  image is not claimed.
- The plumbing for a wear trigger exists but its poster is
  unidentified: if an ear-detection transition is among the
  events that invoke 0x081FE148 (ids 1–4, poster
  **unknown**) or among the seven callers of the
  partner-info setter 0x08221B50 (none identifiable as
  ear-detection from the evidence read), a wear transition
  flows straight into update() and can set leg 2's
  precondition at insertion time. Likewise, a wear-driven
  RHOS event would start the retry/query machinery — the
  RHOS event ids' poster census is incomplete (0x50000001 /
  0x50000002 are posted by 0x08296038, 0x50000007 by
  0x08295158, both AWS cluster; the rest **unknown**).

Re-scored under the wear-triggered reading (mechanisms
unchanged from §4/§6.3; this is the trigger delta):

- **H1 — trigger re-based, standing kept.** The
  first-connect form is dead: 26 s of post-connect
  stability with no drop is not a first-connect resolution.
  The wear-triggered form — insertion starts the
  resolution machinery, whose release/rollback tears the
  link ~1 s later — keeps every proven link of §2.1–2.3,
  but it inherits §7.3 whole: if the drop runs through the
  query gate, the conjunction must be satisfiable at
  insertion time, and its sync-cluster legs are the open
  question. A wear event supplies candidate local drives
  for the FE148/RHOS legs; it supplies none, on evidence
  read, for the sync-cluster legs.
- **H2 — strengthened back to its §4 standing.** NN's
  timing objection (30.609 s) dissolves under the
  corrected timeline: the loop would start at insertion,
  not at connect, and insertion → drop ≈ one retry period
  at the 10 ms-unit reading (101 units ≈ 1.01 s). The
  timer unit and the 0x03FFFFFA producer remain
  **unknown**, and H2 inherits the same §7.3 conjunction
  as H1 (its retries run the same query).
- **H6 — strengthened most; rises to joint contention
  with H1.** In-ear insertion is precisely when a lone bud
  would finalise a pending role: carried/idle state ends,
  in-use state begins. The promotion itself is an AWS-side
  act (the inter-bud role state, RHOS ctx +6's "role
  held"), which has no HCI shadow — matching NN's capture
  exactly: no phone-link Role Change (0x12) anywhere
  before the drop, and a deliberate bud-initiated orderly
  teardown (0x13), which is what a bud rebuilding its link
  under a resolved role looks like from the phone. The
  corrected timeline also removes H6's only awkwardness
  (why ~30 s after connect: it wasn't — it was right after
  insertion). Crucially, H6 does **not** need the §7.3
  conjunction: its teardown step is the promotion's own
  link rebuild, not the query's release/rollback — so if
  the sync cluster proves partner-only and the gate dies
  in single-bud use, H6 is the surviving shape, and if the
  gate proves passable, H1 and H6 differ only in what runs
  before the teardown (rollback of an established role vs
  completion of a pending one) and are not separable on
  current evidence. Its fixed-role form still predicts the
  bug follows one physical bud; §6.4 item 5 (the left-bud
  block) remains the test, still owed.
- **H3 — unchanged, still weakened.** The timeline
  correction gives it nothing; its fuel (partner-state
  churn) is still absent in single-bud use, and a
  wear-driven local-write interleave is possible via the
  plumbing above but unevidenced.
- **H4 / H5 — no bearing**, as in §6.2.

Updated standing: **H1 ≈ H6 (joint lead, trigger:
in-ear insertion) > H2 > H3 > H4 > H5.** The fork between
them is now §7.3's question, not a capture observable:
whether the AWS sync cluster can be driven without a
partner decides if the query gate is in the mechanism at
all. What would decide the rest: the §7.3 paper level or
UART leg; the left-bud capture block (§6.4 item 5) for
H6's fixed-role form; and, for any future capture, an
insertion timestamp (e.g. repros where the bud is held in
hand for a fixed long interval before insertion, which
would separate hand-time from insertion latency directly).

§5's item "who calls update with arg 0x40, and the bodies
of 0x081FE148 / 0x08295C10" is **closed** by this section.
Still open from §5: the timer unit, the 0x03FFFFFA
producer, the non-AWS release callers' argument patterns
(partially advanced: 0x08295158 calls release with handle
0x40 and a status-valued stack arg, and clears the latch —
its full argument semantics were not read), who clears +9
after the query's copy path (advanced: the +9 writer
census in 7.3 bounds it to the listed functions), and the
[0x142418C4] bit-1 consumer.

## 8. Addendum, 2026-12-29 (night): the sync cluster's input provenance — the fork decided

Investigation record only; no firmware behaviour changed.
Method: fresh Capstone disassembly of the stock .10 CM4
segment (same image and mapping as §1), pool-resolved,
this run; caller censuses by BL-encoding scan plus
literal-pointer scan over the whole image — the same
evidence class §7.3 used, with its standing caveat (a
call through a pointer computed arithmetically and never
stored as a literal in the image would escape both
scans; none is known). §7.3 left one question open: can
the AWS sync cluster's record stream be driven without
a partner? Its decisive evidence item (i) was to read
how 0x0827B7FC / 0x0827B830 consume the dispatch record
at 0x0832C9E8. Both are now read, plus every consumer of
the record and every route into the cluster.

### 8.1 What the two named functions do with the record

Neither function dispatches anything. Both are
accessors of a RAM registry whose capacity constant
happens to be the record's first word:

- The word at 0x0832C9E8 is 9 — a capacity. The handler
  table proper starts at 0x0832C9EC: four entries of
  16 bytes, {u32 key, +4 handler, +8 handler, +0xC
  handler}, with the entry count held in the byte at
  0x0832CA2C (= 4): key 8 → {0x08295A78 (the parser),
  0x08296038, 0x08295C10 (sync_proc)}; key 9 →
  {parser, 0, 0}; key 0x23 → {0x0827C8B0, 0x0827C89C,
  0}; key 7 → {0x08281808, 0x082818C4, 0}. **Proven**
  (bytes dumped this run).
- The RAM registry sits at 0x142086E0: slots of
  {u16 id, u16 value}. 0x0827B7FC is its setter (find
  slot by id, store the value halfword; returns
  0x03FFFFF1 when the table is empty; BL callers
  0x08286B0A, 0x08286D76, 0x08286DD2, 0x0828DCB8).
  0x0827B830 is a multi-source getter: the same
  registry first, then a second flash table at
  0x0832CA30 (stride 0x1C, count byte at 0x0832CABC),
  then a RAM pointer array at 0x142414B8, then a list
  built by 0x081FD9D0 — returning a per-object field
  for a 16-bit key (BL callers 0x0827B984, 0x0827BB32,
  in the channel-object helpers). **Proven.**
- §7.2's statement that the record is consumed by the
  L2CAP/RHO layer stands; the two named functions'
  share of that consumption is the capacity byte, not
  a dispatch read. The table's real consumers are the
  three functions of 8.2–8.3. **Proven.**

### 8.2 The parser's input graph — partner-RX only

Every hop has exactly one caller; the chain was walked
end to end this run.

- **0x0827B6B0, the stream dispatcher** (the function
  whose entry fragment sits at 0x0827B68C): walks a
  buffer by the cursor halfword at buf+6; each record's
  type halfword is at rec+2. Types 1 and 2 are handled
  inline (1 = a counted-list parse via 0x08281B4C /
  0x0827B32C; 2 = return 0). Types 3..0x3F are matched
  against the table keys and tail-dispatched to the
  entry's +4 handler — keys 8 and 9 land in the parser.
  A pre-check (0x0827E674 on the context's +0x16
  halfword and the type) gates the walk. **Proven.**
- The dispatcher's only caller is **0x0826C95C**, the
  connection-frame processor (BL sites 0x0826CCDE,
  0x0826D0AA — two phases). It validates a received
  frame's header (first byte 2, PB-flag bits == 0x20,
  the halfword at +3 == 1 on the first phase), resolves
  the connection object by handle, and its first
  dispatcher call is additionally gated on
  [conn+0x14] != 3. **Proven.**
- The processor's only caller is **0x0826DBF8**, the
  queue drain (BL site 0x0826DDA6): it pops buffers
  from the list at (*[0x142416FC])+0x20 via 0x08281EBA
  and routes on the class byte at buf+0x13 — class 2
  to the processor, class 4 to 0x0826D180. The drain's
  only caller is the event dispatcher 0x082836E0 (8.4).
  **Proven.**
- **Producers of that list — the census that decides
  the fork.** Every insert (0x08281EA4) into
  (*[0x142416FC])+0x20 in the image was classified by
  its list-head computation: exactly one independent
  producer exists. **0x08296BC0** (52 bytes): under the
  cluster lock (0x0829688C / 0x082968CC) it inserts its
  buffer argument into the list and calls
  0x08282A38(1, buf). It has **no BL callers**; its
  address appears as a literal exactly once in the
  image — in the pool of the cluster's registration
  function (window at 0x08296988), which builds a
  callback struct on the stack {0x08296BC1, …,
  0x08296BBD, 0x08296BFD, 0x08296BBD, 0x08296D31} and
  passes it to the registration call 0x082E6588. One
  struct field is a 4-byte callback at 0x08296BBC
  returning 0x13 — the buffer-header length every
  consumer of these buffers assumes (role **inferred**,
  bytes **proven**). 0x08296BC0 is therefore the
  cluster's registered receive upcall: the lower layer
  invokes it when a frame arrives on the channel.
  **Proven** as registration and sole-producer status;
  that its invoker is the lower layer's RX delivery is
  **inferred** from the registration pattern (no
  in-image local caller exists — proven).
- The remaining inserts into the same list are all
  requeues of buffers already received, from inside
  RX processing itself: the processor re-inserts its
  current buffer when the dispatcher returns
  0x03FFFFF2 (retry) (sites 0x0826CCF8, 0x0826CD76);
  the class-4 processor 0x0826D180 does the same after
  a table callback returns 0x03FFFFF2 (0x0826D624);
  and release (8.4) moves held received buffers into
  the list during its 0x40 path. None originates a
  record. **Proven.**
- The send side never touches this list. The
  cluster's TX inserts target different lists under
  different context pointers — ([0x14241898])+4
  (0x082970BA, 0x0829744E; buffer base = payload −
  0x13, one path assembling header bytes inline) and
  ([0x142418B4])+4 (0x08297A80). No loopback, no
  self-post, no locally built buffer enters the
  drain's list anywhere in the image. **Proven**
  within the census evidence class.

**Classification: the parser's record stream is
partner-RX. The latch=2 leg of the gate (0x08296238,
sole BL caller 0x08295B0A inside the parser — re-verified
this run) can only be produced by a partner frame.**

### 8.3 sync_proc's and 0x08296038's input graphs

- sync_proc's address, and the parser's, appear as
  literals **only** in the handler table (0x0832C9F0,
  0x0832CA00, 0x0832C9F8 — full-image scan this run).
  The table's +0xC slot is exercised by exactly one
  function: **0x0827A800**, a broadcast that calls
  every entry's +0xC handler with (arg0, arg1); its
  only BL callers are the two sites inside
  **0x08276C1C** (0x082770BE, 0x082770E2). **Proven.**
- 0x08276C1C is a stack event-code handler: its second
  argument is a 32-bit code in the 0x0C000xxx family
  (range checks against 0x0C000C52 and below, a TBB
  sub-dispatch for one band), its fourth a context
  pointer. It has no BL callers; its address is
  registered in a flash id→handler table (0x0832BEA0
  region: ids 0x02FF and 2 map to it, alongside
  0x08276205 and 0x0826BA2B for other ids). At the two
  broadcast sites it passes (r6, r7), where r6 is a
  message object obtained from the registry lookup
  0x082752BC — the same object shape sync_proc reads
  (type at +0x18, halfword at +0x14). The arg1 == 0
  case sync_proc's update(0x40) path needs **is
  reachable**: site 0x082770E2 passes r7 unchanged on
  a path where r7 == 0 is admitted (the r7 == 0 branch
  at 0x082770AA routes there when 0x08296644 returns
  nonzero and [msg+0x14] != 3); site 0x082770BE always
  passes r7 != 0, and the [msg+0x14] == 3 sub-case
  passes the sentinel 0x03FFFFF1 instead. **Proven**
  as code. Classification of the invoker: stack-event
  layer — event codes in this namespace are posted by
  local state machines (timers, connection management,
  API paths) as well as by air-driven ones, so
  sync_proc's *invocation* is **not** bound to partner
  byte traffic (**inferred** — the posting census for
  the specific codes reaching the broadcast sites was
  not taken). It does not matter for the gate: without
  latch = 2, sync_proc cannot set up the query's pass
  state, and latch = 2 is partner-only (8.2).
- 0x08296038 (the table's +8 slot for key 8) is
  exercised by **0x0827A830**, the matching broadcast
  for +8 handlers, from five sites (0x082736DE in
  0x08272E54, 0x08275760 in 0x0827570C, 0x08275E44 in
  0x08275D80, 0x082764D4 in 0x08276204, 0x082780B8 in
  0x0827801C) — all in the same message layer. The one
  read in full, 0x0827570C, is a message-lifecycle
  function: it runs the cluster helpers 0x082953FC /
  0x08295434 on the message, sets [msg+0x14] := 2,
  calls 0x0827A8A0 and then the broadcast, clears
  [msg+0x14], and hands the payload out through the
  OS stub 0x08309DE0. 0x08296038's own body (read in
  full this run) matches §7.3's census: with arg1 != 0
  it posts the RHOS event struct {0x50000001, payload
  = msg+0x23, …} via 0x081FD558, calls 0x08295FF8,
  clears the latch (+9 := 0) and frees the stored
  record ([global+4] via 0x0826BE5C); with arg1 == 0
  it allocates an object via 0x082953B0, stores the
  message pointer at [obj+4] and links the object
  into the list rooted at the AWS global itself via
  0x08281EA4. It neither sets latch = 2 nor link =
  0x40 on any path read. **Proven.**

### 8.4 Incidental closures from this pass

- **The [0x142418C4] bit-1 consumer (§5 open item) is
  0x082836E0**: under a critical section
  (0x081FC7C0 / 0x081FC7C4) it reads the word, clears
  it, and dispatches on its bits — bit 6 → 0x0826D700;
  bit 0 → 0x08282BF4; bit 1 → 0x082972F0 and the queue
  drain; bit 2 → the drain again; bit 4 → the block at
  0x08283728 (which reads the byte at 0x1424142B);
  bit 5 → 0x08281B94. Its only BL caller is
  0x081FC9A0, in the OS-trampoline region. Who *sets*
  the bits remains **unknown**. **Proven** as the
  consumer.
- **Release is 0x0826E2F8** — identity confirmed from
  bytes this run: entry zeroes the flag bytes at
  0x14241419 / 0x1424141A (§2.3's observation), logs
  id 0x06040FA8 (the §2.1 H1 sequence's third id), and
  branches on handle == 0x40. In that path it pops
  held buffers from the list headed at 0x14241415
  and, for class 2 (clearing the flag bit at
  buf+0x12 first) and class 4, inserts them into the
  drain's list, logging 0x0604124F per buffer — i.e.
  a release re-feeds previously received traffic to
  the processor. **Proven.** (This also confirms the
  record NE's Task 3 excluded on a baseline-leg FAIL
  is the teardown executor itself; nothing in this
  pass bears on that exclusion.)

### 8.5 Verdict and re-score

**Verdict: partner-only — on the leg that decides it.**
A complete partner-free pass of the query gate needs
latch = 2 with the record stored, and that state has
exactly one producer in the image, inside the parser,
whose entire input graph bottoms out at a registered
receive upcall fed by the partner channel. No local
generator of the record stream exists. sync_proc's
invocation leg is locally reachable in principle
(8.3), but on its own it cannot create the gate's
pass state; its designed latch==2 route starts from
the partner's record. **The gate cannot pass in
single-bud use. Proven within the census evidence
class; the one residual unknown is whether the lower
layer ever invokes the upcall for locally originated
data — no in-image route does, and the UART leg
(§7.3 item ii) is now moot for this fork.**

Re-scored for the single-bud drop (the maintainer's
field condition, §6.1 / §7.4; trigger: in-ear
insertion):

- **H1 — dead in its query-routed form.** Every form
  of H1 runs the teardown through the query's
  release/rollback (§7.4), and the query cannot pass
  partner-free. The mechanism chain of §2 remains
  proven code; it is not available in single-bud use.
- **H2 — dead as the drop mechanism, same reason.**
  Its retries run the same query (§7.4). The retry
  loop itself may well spin at insertion — nothing
  here speaks against the loop running — but it
  cannot produce the release partner-free.
- **H6 — stands alone, strengthened by elimination.**
  It never needed the gate: the promotion's own link
  rebuild is the teardown, it predicts the
  bud-initiated orderly 0x13 with no phone-link role
  change (NN's capture), and insertion is when a lone
  bud would finalise a pending role. Its standing
  weakness is unchanged and now load-bearing: the
  promotion path itself is still not traced to
  specific functions, and its fixed-role form still
  predicts the bug follows one physical bud (§6.4
  item 5, the left-bud block, still owed).
- **H3 — unchanged, still weakened** (no partner-state
  churn exists in single-bud use to flap; its
  local-writer form remains speculative). **H4 / H5 —
  no bearing**, as before.

Updated standing for the single-bud condition:
**H6 > H3 > H4 > H5, with H1 and H2 removed.** (H1/H2
remain live mechanisms for a hypothetical dual-bud
form of the bug, where the gate can pass; no such
report exists — the only field condition on record is
single-bud.)

**Fix targets under H6** (scoping for a future
tranche; no fix is designed here):
1. Trace the promotion path — the tranche's first
   job. Entry points on current evidence: the RHOS
   schedule/retry pair (rhos_retry_check 0x081FA3CC
   and its schedule counterpart) as the role-state
   machinery live at insertion, and the still-unknown
   posters of the app-module events into 0x081FE148
   (§7.4) as the candidate wear-trigger input.
2. The role-state byte itself — RHOS ctx +6, the
   "role held" byte of §6.3/§7.4 — and its writers:
   where a lone bud's pending role gets finalised.
3. The teardown executor the promotion rides:
   release (0x0826E2F8) — specifically its **non-query
   callers'** argument patterns (§5 open item; §7.3
   advanced one: 0x08295158 calls it with handle 0x40
   from inside the cluster). A promotion-driven
   release call needs no query gate, so the surviving
   mechanism, if it uses release at all, enters here.

§7.3's decisive evidence item (i) is **closed** by
this section. Still open from §5: the timer unit, the
0x03FFFFFA producer, the non-AWS release callers'
argument patterns (now the H6 fix-tranche's item 3),
who posts the [0x142418C4] event bits, and H6's
promotion path itself.

## 9. Addendum, 2026-12-29 (night): the H6 promotion path, traced

Investigation record only; no firmware behaviour changed.
Method: fresh Capstone disassembly of the stock .10 CM4
segment (same image and mapping as §1), pool-resolved,
this run; censuses by BL-encoding scan, literal-pool
scan, and ldr-literal load scan over the whole segment —
the evidence classes of §7/§8, with their standing
caveat. §8 left H6 standing alone with its promotion
path untraced and named three scoping areas. All three
are now read. Two corrections to earlier sections fall
out along the way (9.3, 9.5).

### 9.1 The RHOS pair's event inputs, and the flag consumer

`rhos_event_handler` (0x081FAB14) is now decoded in
full. Its TBH (table at 0x081FAB6E, index = id − 1)
maps the nine RHOS event ids to cases:

- **id 1** → peer-field update via 0x081FA2C4.
- **id 2** → the resolution-complete check of §2.1
  (ctx+7 == 1, [ctx+8] == [msg], ctx+6 == 0x40 →
  0x081FA404; peer mismatch → clear [ctx+8] and
  [ctx+0x14], call 0x082665C0).
- **ids 3, 4, 5** → return 0 (no-ops in this handler).
- **id 6** → gate-byte adoption: [ctx+0x14] :=
  [msg+4]; on the transitions detailed in 9.2 it sets
  the toggle flag ([ctx+0xC] bit 2) and posts the
  notify 0x081FCA18(0).
- **id 7** → the 0x08295DF8 transaction (9.3): on a
  0x03FFFFFA return it decrements the retry counter
  [ctx+0x2C] and re-arms the retry timer (slot
  ctx+0x28, delay 100) while the counter lasts — the
  event-side half of the §2.6 retry loop.
- **id 8** → on arg1 == 0x03FFFFFA, the same retry
  re-arm.
- **id 9** → the role-byte refresh (9.2, writer 3).

**Poster census — proven posters only** (a post is
proven where the id is loaded into r0 for the post
call 0x081FD558; every other pool reference to these
ids found this run is a consumer-side compare or a
dispatcher range check — the 0x5000000x family has
several subscribers, at 0x08217xxx, 0x0821D094,
0x0821A79C and 0x08227586 among them, and
`rhos_event_handler` is one):

- id 6 ← **0x08295124**, the record-byte-change
  notifier: when a record's +0xC byte changes it
  stores the new byte and posts id 6 with
  msg = {record, new byte at +4}. Its only callers
  are inside sync_proc (0x08295CAC, 0x08295CE4, and
  the tail at 0x08295D44). **Proven.**
- id 7 ← **0x08295158**, the AWS stack-message
  handler (9.3). **Proven.**
- ids 8 and 9 ← **0x08296578**, sync_proc's snapshot
  poster: arg1 bit 5 set (the link == 0x30 route) →
  it copies a field block from the record-table area
  at 0x14241954 into a stack struct and posts id 9;
  bit 5 clear (the link == 0x40 routes, incl. the
  0x08296600 wrapper's tail) → id 8. **Proven.**
- ids 1 and 2 ← 0x08296038 (§8.3). ids 3, 4, 5 ←
  the parser 0x08295A78 (pool loads at 0x08295BA8 /
  0x08295BE4 / the template word at 0x08295B4C);
  immaterial here — the handler no-ops all three.

**The flag consumer is 0x081FAE08.** It read-and-
clears the RHOS flag word [ctx+0xC] under the
critical-section pair and dispatches its bits:
bit 0 → `rhos_retry_check`, with 0x081FA404 on a
nonzero, non-0x03FFFFFA result; bit 1 →
0x081FA404(0x03FFFFF3); **bit 2 → 0x081FA448(0)**,
the role toggle (9.2). Its only BL caller is
0x081FC99A, in the OS-trampoline region — the
deferred-work consumer woken by the notify, the
same pattern as §8.4's 0x082836E0 (**proven** as
code; the notify→trampoline linkage is **inferred**
from the shared idiom).

**The posters of the app-module events into
0x081FE148 remain unknown — and the gap is now
exact.** This pass ran both reference scans over
the whole segment: no literal word and no
PC-relative add anywhere references its module
descriptor (0x081FEA54); the handler pointer
0x081FE149 occurs only in the descriptor itself.
The dispatching framework therefore reaches the
descriptor by a walk this evidence class cannot
see (a runtime-built table, or a section walk whose
base is computed, not stored). What the module does
with the byte once invoked is known (§7.2); its
sibling entry 0x081FE4C0 is one of the partner-info
setter's callers (9.2). Who posts to either entry
is the named missing link of this area.

### 9.2 The role byte (ctx+6): complete writer census

The ctx base 0x142318B0 occurs as a literal at 21
pool sites, **all** inside the RHOS cluster
(0x081FA0C8–0x081FB1D0); no literal for ctx+6
(0x142318B6) exists. Stores to [ctx+6] occur in
exactly three places — the complete census within
this evidence class (a writer reaching ctx through
a passed pointer would escape it; the functions
that receive ctx as an argument were read and
store nothing at +6):

1. **The toggle, 0x081FA448.** With arg == 0 only:
   if [ctx+6] == 0x40 it first calls 0x081FA404
   (the session reset: clears the 64-bit peer field,
   [ctx+7], [ctx+0xC], [ctx+0x2C]; calls 0x081FA298
   on a nonzero argument), else 0x081FA1A8 (the
   partial reset: frees the [ctx+0x30] and
   [ctx+0xF8] objects, clears [ctx+7] and
   [ctx+0xC]); then it writes [ctx+6] := 0x20 if
   the old value was 0x40, else := 0x40. With
   arg != 0 it performs the pre-call only and
   never writes. Callers: the flag consumer above
   (arg 0 — the toggle runs), the id-6 case at
   0x081FAC8C (arg = the event's arg1, nonzero
   there — no toggle), and the handler entry's
   [ctx+0xC]-bit-2 pre-check at 0x081FAB60
   (arg 0 — the toggle runs). **Proven.**
2. **The refresh, 0x081FA540.** Under the cluster
   lock it writes [ctx+6] := the partner-info byte
   (via the thunk 0x081FDB00 → getter 0x08221B84,
   [0x14234842+0x1C]). If the adopted value is
   0x40 it sets [ctx+7] := 1, seeds the retry
   budget [ctx+0x2C] := 10, computes the peer
   payload pointer via 0x08295E70([ctx+8]) and
   hands it to the OS stub 0x08309DE0(ctx, ptr, 6)
   (the stub's semantics are outside the image:
   **unknown**); a non-0x40 adoption returns a
   status (0xF8300000-class) after a 0x081FAF9C
   call. Its three BL callers are all in stack
   regions: 0x0824B7C6 (runs only when the byte
   already reads 0x40 and [ctx+7] == 0),
   0x08264D94 (a state dispatcher's state-1 arm),
   0x08265AC0 (a TBB state machine's arm, gated on
   the byte == 0x40). **Proven** as code; the
   callers' own triggers were not traced to any
   wear or connection event (**unknown**).
3. **The id-9 case itself** (0x081FAD48): writes
   [ctx+6] := the partner-info byte directly, and
   on arg1 == 0 runs the same adoption sequence
   as the refresh ([ctx+7] := 1, 0x08295E70,
   0x08309DE0(ctx, ptr, 6), the common tail
   0x081FA0C8), then processes the message's
   +0x24/+0x28 fields into [ctx+0x30]/[ctx+0x34].
   **Proven.**

**The byte's source is entirely local.** The
partner-info record (0x14234842) is a local
record: the mirror 0x08221DF8 seeds its +0x1C
byte from the local bud-info record's +0 byte
(0x14234812), and the setter 0x08221B50 writes
+0x1C from seven call sites — 0x081FDBF8 and
0x081FE466 (the app module's own region; the
second is inside the sibling handler 0x081FE4C0,
copying a byte from its local struct), four in
the 0x0820xxxx app region (0x08201D02, 0x0820242A,
0x08202762, 0x0820280A), and 0x08221D7C
(cluster-internal). No partner input reaches the
byte on any of these paths. **Proven.**

**What runs immediately after an adoption to
0x40:** [ctx+7] set, retry budget seeded (refresh
path), the OS-stub hand-off above, and the common
tail 0x081FA0C8, which fans out to a
**runtime-registered subscriber table** at
0x142313B0 (entries of 0x14 bytes; the callback
at entry+0x10, when nonzero, is called with
(ctx, [ctx+6], arg0, arg1); the loop bound is
0x41 entries). The subscribers register at
runtime; the static image does not name them.
**Proven** as mechanism; membership **unknown**.

**The L2CAP role republish is not on this
chain.** All eleven BL sites of
`bt_l2cap_rho_update_context_internal`
(0x0827CBD8) pass a constant role argument
(0x40 or 0x20, per site) from L2CAP-internal
state machines; none loads the role from ctx+6
or from the partner-info byte. Its appliers
issue no disconnect: the 0x40 applier
(0x0827CA40) validates the context object and
calls 0x08279EA2; the 0x20 applier (0x0827CAA4)
looks up/creates channel objects and copies a
parameter block into one. **Proven** for the
sites read (9 of 11 windows decoded cleanly;
the remaining two are in the same two functions
as their neighbours).

So the promotion sequence, as far as the bytes
trace it, **ends at RHOS role state plus a
subscriber fan-out whose membership is not in
the image**. No traced hop calls release, the
rollback, or any L2CAP/ACL disconnect function.

### 9.3 Release's non-query callers — the full argument census

§5's open item, closed. Release (0x0826E2F8) has
eight BL sites in the image; the two query-routed
ones are §2.2's (the query itself at 0x08295DD8,
and role scan at 0x082966F8 — both handle 0x40,
r1 = peer+0x23, r2 = r3 = 0, stack = 0x03FFFFF1).
The six non-query sites, all read this run:

| Site | Caller | Handle | r1 | r2/r3 | Stack (5th) | Release path |
|---|---|---|---|---|---|---|
| 0x0829524C | 0x08295158, code 0x0C00FDBA | 0x40 | [rec+4]+0x23 | 0/0 | status r4 (≠ 0 guaranteed; 0x84/0x22 normalised to 0x03FFFFFA) | rollback |
| 0x082952EE | 0x08295158, code 0x0C0100FC | 0x40 | obj+0x23 (obj = 0x08275274 of the message's u16) | 0/0 | status r4 | rollback if r4 ≠ 0; inline drain if r4 == 0 (reachable when the 0x0826E178 probe returns nonzero) |
| 0x08295E48 | 0x08295DF8 | 0x40 (= link) | [arg0+4]+0x23 | 0/0 | 0x03FFFFF1 | rollback — but the caller returns the sentinel at entry unless link == 0x40 already |
| 0x0829649C | 0x08296418, record walk, tag == 1 | **0x20** | 0 | rec+2 / next byte | 0 | non-0x40 path (remap walk or slot-free) |
| 0x08296532 | 0x08296418, record loop, tag == 1 | 0x40 | rec+0x23 | 0/0 | 0 | inline drain |
| 0x0829661E | wrapper 0x08296600 | 0x40 | caller's arg1 | 0/0 | caller's arg2 | caller's choice — see below |

The callers, in brief:

- **0x08295158** is a stack-message handler for
  codes 0x0C01xxxx (handled: 0x0C0100FC,
  0x0C0103FF, 0x0C00FDBA, 0x0C0100ED), registered
  in the stack's id→handler table (slots at
  0x0832BFE4/0x0832BFEC/0x0832BFFC) and also
  passed as a callback by 0x08296578's sibling
  region (pools at 0x08295F40, 0x08295FCC,
  0x0829667C, 0x082966B4). It is invoked by the
  stack message layer, not by partner frames.
  Its two release sites are the **only non-query
  callers in the image that pass handle 0x40 with
  a (conditionally) nonzero stack argument** —
  the rollback-capable pattern — and neither is
  gated on link == 0x40. Both are gated on the
  arrival of their message codes, whose posters
  were not identified (the codes occur in no
  pool but the handler's own compares; they are
  materialised as immediates by their posters).
  After each release the handler clears the
  latch and posts RHOS id 7 (0x50000007) with the
  status. **Proven** as code; code provenance
  **unknown**.
- **0x08295DF8** (§2.3's unread "fn after the
  query") is the cluster's 0x87-record
  transaction: gated on link == 0x40 at entry, it
  sets latch := 2, builds a 0x87 record on the
  stack ({0x87, arg2 halfword, arg1 word}), feeds
  it to the record processor 0x0829597C, and on
  a nonzero result runs 0x08296680 and the
  sentinel-pattern release above, then clears
  the latch. Its only BL caller is the
  rhos_event_handler id-7 case (0x081FACEC),
  with (arg0 = [ctx+8], arg1 = [ctx+0x30],
  arg2 = 0x081FB03C's result). **Proven.**
- **0x08296418** is the record walker sync_proc
  forwards payloads through (its two release
  sites are the 0x20 remap pattern and the
  stack-0 inline drain — neither is a teardown
  of the link). **Proven.**
- **Wrapper 0x08296600** sequences 0x08282E60,
  release, and a tail to 0x08296578, all with
  (0x40, arg1, 0, 0, stack = arg2). Its only BL
  caller is sync_proc at 0x08295D34, on the
  arg1 != 0 + link == 0x40 + latch == 2 route,
  passing stack = sync_proc's arg1 ≠ 0 — so this
  site does take the rollback, inside the
  established-0x40 designed sequence. **Proven.**

**Verdict for this area:** every rollback-capable
non-query release call is either gated on
link == 0x40 (0x08295DF8, the wrapper — both
inside the partner-fed designed sequence, so
unreachable in single-bud use per §8), or gated
on the 0x0C01xxxx stack messages reaching
0x08295158, whose single-bud provenance is
unknown. No non-query caller fits a
promotion-driven teardown on current evidence —
and the promotion sequence of 9.2 never calls
release at all.

### 9.4 The assembled chain, the trigger, and fix scoping

The promotion sequence, hop by hop:

1. The partner-info byte takes a new value —
   written by the setter 0x08221B50 from a local
   app caller, or re-seeded by the mirror
   0x08221DF8 from the local bud-info record.
   **Proven** (mechanism); which caller fires at
   insertion: **unknown**.
2. A refresh runs — 0x081FA540 from one of its
   three stack callers, or the id-9 event posted
   by 0x08296578 — and [ctx+6] adopts the byte.
   **Proven** (mechanism); the firing at
   insertion: **unknown** (no traced input reads
   wear/in-ear state; §7.4's negative stands —
   the names table has no wear/ear entry, and no
   function read for §§7–9 references ear state).
3. On adoption of 0x40: [ctx+7] := 1, the retry
   budget is seeded at 10 (refresh path), the
   peer payload is handed to the OS stub, and
   the common tail fans the new role byte out
   to the runtime subscriber table.
   **Proven** as code.
4. A subscriber (or the OS post's consumer)
   rebuilds the phone link under the resolved
   role — the bud-initiated orderly teardown,
   reason 0x13, that NN's capture shows.
   **Unknown**: this hop is not in the traced
   chain. The exact missing link is the
   membership of the 0x142313B0 subscriber table
   (runtime-registered, not enumerable from the
   static image) and the consumer of the
   0x08309DE0 post. The alternative executor,
   release's rollback, is excluded for the
   promotion on the evidence of 9.3.

The toggle path (event 6 → flag bit 2 →
0x081FA448) is a second, complete role-flip
mechanism, but its proven poster chain runs
through sync_proc's notifier, whose firing
states are the partner-fed ones of §8; it is
the weaker single-bud candidate of the two.

**Fix scoping** (scoping only; no fix is
designed or written here, per the maintainer's
rules — a behaviour-changing fix needs its
demonstrated-bug case flagged to him as an
exact list before any build includes it):
the decision point the traced chain convicts
is the **refresh path's unconditional adoption
of the partner-info byte into [ctx+6]** —
rhos_event_handler's id-9 case (0x081FAD48)
and 0x081FA540. The byte they adopt is a local
mirror with no partner behind it in single-bud
use, yet adoption of 0x40 finalises role state
on the spot ([ctx+7] set, retry budget seeded,
subscribers notified) with **no partner-presence
condition anywhere on the path** — where the
query gate (§§7–8) at least required the sync
sequence to have produced link == 0x40 first.
A fix would change the decision at that
adoption point: whether a refresh sourced from
the local mirror may finalise role state while
no AWS link exists. The case evidence assembled
for that flagging is: NN's capture (a
bud-initiated orderly 0x13 teardown ~1 s after
in-ear insertion, no phone-link role change),
§8's elimination of the query-routed
mechanisms, and this section's trace. What the
case still lacks, stated plainly: a dynamic
observation tying insertion to the refresh —
the trigger hop (step 2) is unproven, and §3's
emulator gaps (no second bud, no AWS transport,
no host-connection arrival) still block one.

### 9.5 Corrections and closures recorded by this pass

- §7.3's latch-writer census and §8.5's "exactly
  one producer" phrasing: latch := 2 has a
  **second writer**, 0x08295DF8 (strb at
  0x08295E14). It is gated on link == 0x40 at
  entry, so §8's verdict — the gate cannot pass
  single-bud — is unaffected; the census line
  is corrected, not the conclusion.
- §2.3's "fn after the query (~0x08295DF8)" is
  identified (9.3), and §5's "argument patterns
  of the six non-AWS release callers" is
  **closed** by 9.3.
- §7.4's "RHOS event ids' poster census is
  incomplete" is **closed** for proven posters
  by 9.1 (ids 1/2: 0x08296038; 3/4/5: the
  parser; 6: 0x08295124; 7: 0x08295158; 8/9:
  0x08296578).
- Still open: the timer unit; the 0x03FFFFFA
  producer; who posts the [0x142418C4] event
  bits; the posters of the 0x0C01xxxx codes and
  of the 0x081FE148 module events; the
  0x142313B0 subscriber membership; the left-bud
  capture block (§6.4 item 5), which remains
  the field test of H6's fixed-role form.

## 10. Addendum, 2026-12-29 (night): the role-adoption fix — approved, implemented as gated source, staged for the next build (Task NR)

The fix §9.4 scoped is implemented. This section is
both the investigation's close-out for the fix and the
per-record divergence entry the next build (JV3)
inherits. No package was built, nothing was placed,
nothing was flashed; the .CUSTOM v5 package and its
manifest are untouched (neither unit is in v5's placed
set — both are C-semantic records with no Rust port).

### 10.1 The flagged item and the approval

Flagged item, as put to the maintainer: in the
refresh adoption path (rhos_event_handler's id-9 case
at 0x081FAD48 and the refresh function 0x081FA540), a
refresh sourced from the local partner-info mirror may
not finalise role state while no AWS link exists.
Case evidence: NN's capture
(`docs/hci-capture-single-bud-2026-12-29.md` — a
bud-initiated orderly teardown, reason 0x13, right
after in-ear insertion, single-bud), §8's elimination
of every query-routed mechanism, and §9's trace of
the unconditional adoption. The maintainer approved
it for the next build on 2026-12-29 21:51: "Approve
the role-adoption fix for the next build." All three
legs of his behaviour-change rule are satisfied:
demonstrated case, flagged exact list, his approval
before any build includes it.

### 10.2 Field evidence update: the left bud (2026-12-29 21:53)

The maintainer reported the same evening that the
disconnect/connect chimes also happen on the LEFT
bud. Consequences, recorded:

- H6's fixed-role / stored-role form is **dead**:
  the bug does not follow one physical bud. (§6.4
  item 5 is thereby answered by report; no left-bud
  capture block is owed any more.)
- The condition-driven form is **strengthened**:
  both buds carry the same unconditional-adoption
  path over a local mirror, so whichever bud is
  alone runs it. That is the form §§8–9 convicted.
- The fix of 10.5 is **symmetric by construction**:
  the same code ships in both buds, so no per-bud
  variant exists or is needed, and the differential
  scenario class of 10.6 is bud-agnostic.

### 10.3 Conversion state found

No conversion step was needed. Both containing
units were already in C, stock-faithful, before this
task: the refresh 0x081FA540 as C-semantic by Task
CP (2026-12-14, `src/app/081f/app_fn_081fa540.c`,
9/9 blocks) and rhos_event_handler 0x081FAB14 as
C-semantic by Task FA2 (2026-12-18,
`src/app/081f/rhos_event_handler__081fab14.c`,
69/69 blocks). The fix therefore landed as two
commits on the faithful sources — one per unit,
separate from the historical conversion commits,
per the separate-commits discipline. The sources'
headers carry a Task NR addendum stating that the
conversion proofs cover the pre-fix sources and are
not restated for the modified ones.

### 10.4 The condition: "no AWS link exists"

Defined from a proven in-code observable only: the
AWS link byte L at 0x1424193C + 8 (0x14241944).

- L == 0x40 is stored only by update() called with
  argument 0x40, whose sole call site is in
  sync_proc (0x08295CA0) — §7.2, **proven**.
- That site requires latch ≠ 0 at sync_proc entry
  with link == 0x30. The latch's nonzero writers
  are the query (:= 1 on its own pass path, which
  itself first requires L == 0x40 — it cannot
  bootstrap), 0x08296238 (:= 2, sole caller inside
  the parser 0x08295A78 on the partner-frame record
  path), and 0x08295DF8 (:= 2, gated on link ==
  0x40 at entry — also cannot bootstrap) —
  §7.3 census as corrected by §9.5, **proven**
  within the census evidence class.
- The parser's input graph bottoms out at a
  registered receive upcall fed by the partner
  channel; no local generator of its record stream
  exists — §8.2, **proven** within the census
  evidence class.
- The local handler 0x081FE148, the only other
  update() caller, can store link ∈ {0, 0x10, 0x30,
  0x34, 0x38} but can never store 0x40 — §7.2,
  **proven** from bytes.

Therefore L == 0x40 implies a partner frame has
been received this session: the designed sync
sequence ran and the AWS link exists. In the
partner-absent state L ≠ 0x40 always. **The fix's
condition is: no AWS link exists ⟺ L ≠ 0x40.** It
is also the firmware's own established-link
predicate — the query gate's leg 2 (§7.3) tests
exactly this byte for exactly this value. One
honesty note: L is sticky — it proves the link was
established, not that the partner is still in range
at the adoption instant; the fix claims the
established-link predicate, which is the meaning of
"AWS link exists" the code itself uses.

### 10.5 The change (minimal, per unit)

**Refresh 0x081FA540** (commit 6755a49a2). The
function's own structure separates the adoption
write from finalisation: the write ([ctx+6] :=
mirror byte) happens early and also precedes all
three non-finalising stock exits (0xF8300001
already-finalised, 0xF8300002 no peer field /
no payload, 0xF8300000 adopted value ≠ 0x40), so in
the code's own terms the write is state sync, not
finalisation. Finalisation is the block behind the
[ctx+6] == 0x40 compare at 0x081FA58E: [ctx+7] := 1,
[ctx+0x2C] := 10, the 0x081FA0C8 subscriber
fan-out, and the success return via 0x081FAF9C.
(The OS post 0x08309DE0 sits before that compare
and also fires on the non-finalising 0xF8300000
exit, so it is not finalisation-specific and is
left alone.) The change inserts one test at that
compare point: if the adopted byte is 0x40 and
L ≠ 0x40, branch to the existing 0xF8300002
epilogue (cluster unlock + the function's existing
precondition-failure code) instead of entering the
finalise block. Nothing else moves: the [ctx+6]
write, the log call, the post, and every other
exit are byte-for-byte the stock flow.

**rhos_event_handler id-9 case** (commit
fbf739679). Here the finalise block is the
arg1 == 0 sequence after the payload check:
[ctx+7] := 1, the OS post, the fan-out, and the
message-field processing into [ctx+0x30] /
[ctx+0x34] — in this case the post sits inside the
block, after the [ctx+7] store. The change inserts
one test between the payload check and the
[ctx+7] store: if the adopted byte (re-read from
[ctx+6], as the refresh's own compare does) is
0x40 and L ≠ 0x40, return 0 — the same value as
this case's other early exits — skipping the whole
block. Non-0x40 adoptions, the arg1 ≠ 0 exit, and
all other event ids are untouched.

In both units the deferral is self-healing in
dual-bud use: the state that blocked finalisation
([ctx+7] still 0, role byte still adopted) is the
state the units' callers re-present on later
invocations (the refresh's caller 0x0824B7C6 is
gated on the persistent condition byte == 0x40 ∧
[ctx+7] == 0), so once the sync sequence sets
L == 0x40 a subsequent refresh finalises exactly
as stock. In single-bud use L never reaches 0x40
(10.4), so finalisation never happens. **Inferred**
from the caller gates read in §9.2; the static
evidence cannot show a re-invocation actually
occurring on hardware.

### 10.6 The gate (Task NR evidence, decomp/cwork/nr/)

- **fn_diff_test.py proper: UNTESTABLE** for both
  records — "no Rust port for this record" (run
  2026-12-29, output in the task record). The
  tester requires a Rust leg; neither record has
  one, and its auto-derived corpora have no axis
  for absolute-address global state, so it cannot
  construct the partner-absent scenario. The legs
  below are the strongest constructible evidence,
  run on the tester's own execution engine.
- **Scenario differential** (`nr_scenario_diff.py`:
  ft_formed.run_case daemon pair jobs — the
  tester's engine and compare semantics — over a
  directed corpus poking the ctx object and the
  AWS link byte at their real addresses, with the
  getter and payload-lookup returns steered via
  call_model; same case id on both legs):
  - Refresh: 192 cases. Control (faithful C vs
    stock bytes): 192/192 comparable, 0 failures.
    Fixed vs stock: in-class (adopted 0x40 ∧
    L ≠ 0x40 ∧ [ctx+7] == 0 ∧ [ctx+8] ≠ 0 ∧ payload
    ≠ 0): **5/5 diverged**. Out-of-class: **187/187
    identical**, including every L == 0x40 control.
  - Handler: 212 cases (192 id-9 + 20 control ids
    1/2/6/7/8). Control: 212/212 comparable, 0
    failures. Fixed vs stock: in-class (id-9 ∧
    arg1 == 0 ∧ adopted 0x40 ∧ L ≠ 0x40 ∧ payload
    ≠ 0): **20/20 diverged**. Out-of-class:
    **192/192 identical**.
  - Full-diff inspection of one in-class case per
    unit (ground-truth backend, inspection only —
    no verdict taken from it; `nr_diff_probe.py`):
    the refresh diverges on r0 (0xF8300002 vs the
    stock success-path result), [ctx+7] (stock 1,
    fixed 0) and [ctx+0x2C] (stock 10, fixed 0) —
    exactly the finalising writes, nothing else;
    the handler on [ctx+7] alone in the inspected
    case (message fields zero on both sides).
    Named model boundary: the pair model abstracts
    callee effects, so the skipped OS-post and
    fan-out calls are not themselves compared
    state — they are the fix's mechanism, and the
    unit's own observable writes are what diverge,
    as designed.
- **Corpus (a), the chain's formed + steered
  adjudication** (fn_diff_test's corpus_a C leg,
  `nr_corpus_a.py`): refresh 132/132 pass on both
  the faithful and the fixed source; handler
  111/111 pass on both; **zero per-case status
  flips**. (The formed corpus never presents a
  divergent state for these units — consistent
  with CP/FA2 having needed bespoke machinery to
  reach the finalise blocks at all.)
- **Confinement / boot**: `build_segment.py
  --model 865 --baseline custom` on the fixed
  tree: built segment sha256
  3996c307f25244d30b1203a457f44abb0a5c29f3b6bf5d3087e59e3e681a2148
  — identical to the standing figure; stock
  confinement 8,012 diff bytes, all inside the
  change set, 0 outside, confinement_pass true.
  The changed sources are C-semantic and feed no
  segment or package build, so the built segment
  — and any boot trace over it — is byte-identical
  by construction: **boot unchanged, proven by
  segment identity**, not merely untested.
- The records' standing conversion harnesses
  (Task CP's cp_recovery runs; Task FA2's
  verify_ej HAND cases) were **not** re-run: their
  presented link state is uncontrolled (emulator
  RAM initialises to 0, a single point on the axis
  the scenario differential sweeps in full). The
  ledger standings for both records are untouched
  by this task and now describe the pre-fix
  sources; any future re-adjudication of these
  records must run against the fixed sources with
  this section's scenario class as the
  expected-divergence set.

### 10.7 Divergence entry for the next build (JV3)

Programme divergence list — one entry, two records,
staged as source only, in no package:

- **0x081FA540 (refresh) and 0x081FAB14
  (rhos_event_handler, id-9 case)** — deliberate
  divergence from stock: finalisation of a
  local-mirror role adoption (adopted byte 0x40)
  is deferred while the AWS link byte
  (0x1424193C + 8) is not 0x40, i.e. while no AWS
  link exists. Stock finalises unconditionally;
  the fixed units return their existing
  non-finalising exits (0xF8300002 / 0) with
  [ctx+7], the retry budget and the subscriber
  fan-out suppressed. Failing case: the
  maintainer's single-bud captures and reports
  (NN's capture, `docs/hci-capture-single-bud-
  2026-12-29.md`; both buds affected, §10.2) —
  the lone bud's unconditional adoption rebuilds
  its phone link ~1 s after in-ear insertion.
  Evidence: §§8–9 (mechanism elimination + trace),
  §10.4 (condition proof), §10.6 (differential:
  divergence confined to the partner-absent
  finalisation class; link-present paths
  identical). Approval: the maintainer,
  2026-12-29 21:51. Symmetry: the same code ships
  in both buds; the divergence is bud-agnostic.
  Residual, stated plainly: the dynamic hop from
  in-ear insertion to the refresh firing remains
  unproven (§9.4) — the fix removes the convicted
  decision point's partner-absent finalisation
  whichever poster fires it; hardware verdict
  awaits a build the maintainer chooses to flash.
