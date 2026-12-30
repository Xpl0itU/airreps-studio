# RESULTS-NX-R3 — line-level semantic review, placed records 101–150

Scope A of Task NX (the maintainer's exhaustive-audit order of 2026-12-30).
Population: lines 101–150 of `decomp/cwork/ns/placed-addrs.txt` (v5 placed
set, S865): 0x082cab84 … 0x08365cf4, 50 records. Audit only; nothing fixed.

## Method

Per record: fresh Capstone disassembly of the stock record from the unpacked
stock image (`~/workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw`,
CM4 app segment base 0x081CA000, via the chain's `decomp/tools/analyze_s865.py`
Image class), read against (a) the Rust port source named in
`ns/ns-ws2-rust-table.csv` (generation config per that table) and (b) the C
twin source of record (`decomp/cwork/lb/csrc/`, `ij*/variants/`, `is/variants/`,
`mj/csrc/` — the `src/app/` copies were removed when the Rust ports landed).
NS's presence/gate reproduction was not repeated. Extents are the
census/ledger sizes (identical in both for all 50). Callees were disassembled
wherever a call's argument passing, stack use, or return decided a verdict.
No executions were needed, so the NX v2 daemon was not used and its control
check was not run. Per-record rows: `nx-r3-per-record.csv` in this directory;
working notes: `NOTES-interim.md`.

## Headline

- 23 of 50 records carry at least one demonstrated semantic divergence
  (25 findings, F1–F25 with F14/F16 counting once each).
- 5 records are clean of findings but carry a recorded suspicion.
- 22 records are clean: no divergence found, stated plainly per record in
  the CSV.
- Dominant class: the gen_band C render dropped stock **tail calls**
  (`b.w` after the epilogue) and a few mid-body calls; the Rust ports
  transcribed the C, so the omissions carried over. In every such case the
  C twin shares the defect (noted per finding); the gate could not see it
  because fn_diff stubs callees and the stub returns make the values
  coincide.

## Findings (demonstrated: stock behaviour vs port behaviour, with evidence)

### The dropped-tail-call class

For each: stock ends the named path with `pop {…, lr}; b.w TARGET` after
setting argument registers; the C twin and the Rust port instead return a
value directly and never call TARGET. Stock's return value on that path is
TARGET's return value, and TARGET's side effects happen; the port's do
neither. Disasm addresses are the `b.w` sites.

- **F1 — 0x082cab84** (`append_two_trailer_bytes`): tail-calls
  0x082D11A0(buf, 1, e1, e2) at 0x082CABAA. Evidence: disasm 0x082CABA2
  `mov r0, r4 / movs r1, #1 / pop {r4, lr} / b.w #0x82d11a0`; the record's
  ledger `calls` = [0x082CAB0C, 0x082D11A0]; the port declares only
  ext_082cab0c and returns `buf`. 0x082D11A0 is a real function (branches on
  arg1, reads [buf], [buf+0x10]).
- **F3 — 0x082d4914**: tail-calls 0x082D11A0(a1, 6, 0x17, inner_halfword)
  at 0x082D498C. Port returns a1.
- **F4 — 0x082d4994**: tail-calls 0x082D11A0(a1, 6, \<r2 leftover from
  0x081FD344\>, inner_halfword) at 0x082D49EE. Port returns a1.
- **F5 — 0x082d4b00** (`get_buffer_write_header`), success path: tail-calls
  0x082ABC2C(p, \<r1 leftover\>, hw, p+12) at 0x082D4B26. Port returns p.
  (Null path returns 0 in both.)
- **F6 — 0x082d901c**: tail-calls thunk 0x08309650 → RAM function
  0x0401C401 at 0x082D9044, with r0 = 0x081FD344's return value. Port
  returns 0x081FD344's result directly, so even the return value differs
  whenever the RAM function returns anything else.
- **F7 — 0x082deafc**: tail-calls thunk 0x08309200 → RAM 0x0401F3D9(a0, 0,
  …) at 0x082DEB22. Port returns a0.
- **F8 — 0x082dec90** (`copy_halfwords_to_indexed_slot`): tail-calls thunk
  0x08309200 → RAM 0x0401F3D9(a0, 0, slot_base, second_halfword) at
  0x082DECB4. Port returns a0.
- **F9 — 0x082eb60e**, \>8 path only: after the (correctly modelled) normal
  call to 0x082EB4F2, stock computes `a1 & ((1<<sh)-1)` and tail-calls
  0x082EB59E(a0, masked, sh, …) at 0x082EB64C. Port returns the
  0x082EB4F2 result. The ≤8 path's tail call is modelled correctly as
  `return ext_082eb4f2(...)`.
- **F10 — 0x082ec204**: **every** exit path (null input, loop-exit,
  normal) converges on 0x082EC280 and tail-calls 0x082EB51C(a0, r4_out,
  r4_out + r2_out, 15) at 0x082EC28A. Port returns a0 on every path and
  never calls it.
- **F11 — 0x082eb4f2**: both paths tail-call 0x082EB490(a0, a1,
  new_word28, a3) at 0x082EB510. Port returns a0 after the stores.
- **F14 — 0x0833f324**: two of three exits tail-call 0x0833BC24 (a real
  function the census missed: `cmp r2, #0x13; push {r4, r6, r7, lr}; …`) at
  0x0833F390 — in-range path args (contents of 0x04024644, contents of
  STATE_B before zeroing, contents of 0x04024648 before increment, 0);
  not-in-range path args (decremented, decremented, decremented, 0). Both
  paths first clear BASEPRI (`msr basepri, r3` with r3=0 at 0x0833F386);
  the port never touches BASEPRI and returns `measured` / 0 directly.
- **F15 — 0x0833fa28**: (a) both exits tail-call 0x0833BCE4 at 0x0833FA50 —
  a function that takes a BASEPRI critical section, calls 0x08340180 and
  0x0833C87C, and writes ICSR (0xE000ED04) when a result is nonzero (a
  PendSV/schedule request). Port returns without calling it. (b) FP
  argument: stock loads s0 from the float cell at 0x14206DA0
  (`vldr s0, [r3]` at 0x0833FA40) before calling 0x0833F950; that callee
  multiplies s0 (`vmul.f32 s0, s15, s0` at 0x0833F992) and stores the
  result. The port contains no FP code and never sets s0, so the callee
  consumes whatever the port's caller left in s0.
- **F16 — 0x08357fac**: the single converged exit tail-calls
  0x08363D10(state, r5_computed, …) at 0x0835800E (0x08363D10 is a real
  106-byte function). Port returns state; it even computes r5's value
  (`_discarded`) and throws it away.
- **F17 — 0x0835be7c** (`init_fixed_struct`): tail-calls thunk 0x08366578 →
  0x082665C0(base+0x1AD, 0, 0x28, halfword) at 0x0835BEA4. Port returns
  base+0x1AD.
- **F18 — 0x08361c0c**: tail-calls 0x0835EE90(a0, 7, [a0+0xC], block_ptr)
  at 0x08361C54 (0x0835EE90 writes two bytes into the block and tail-calls
  onward). Port returns a0.
- **F19 — 0x08361df4** (`append_byte_pair_at_offset`): success path
  tail-calls 0x0835EE90(p, 7, length_halfword, …) at 0x08361E14, port
  returns p. Null path tail-calls thunk 0x08366848 → logger 0x08267DD4
  (0x0832E881, 0x0833158E, 0x86B, …) at 0x08361E24; C and Rust instead
  `return 0x0832E881` — the logger's first **argument**, presented as its
  return value. The logger does not return that value in general (one of
  its paths tail-calls elsewhere; another writes a record and spins).
- **F20 — 0x0836248c**: tail-calls 0x0835EE90(a0, 7, copied_byte, end_ptr)
  at 0x083624B0. Port returns a0.
- **F21 — 0x082d4e24** (`lookup_code`): every in-range path tail-calls
  thunk 0x08309900 → RAM 0x040052A5(code, code, …) at 0x082D4E3E. Port
  returns the code directly. (The case mapping itself was verified
  correct by decoding the TBB table by hand: d=3 enters mid-block at
  0x082D4E32, skipping the two table-region halfwords.)

### Other demonstrated divergences

- **F2 — 0x082cacec** (`state_byte_transition`), state-1 path: stock
  stores the state value 1 at [sp] (`str r4, [sp]` at 0x082CAD18) as the
  5th stack argument to 0x082D31C8. That callee reads it back
  (`ldrb r1, [sp, #0x20]` at 0x082D323E — its push is 32 bytes, so this is
  exactly the caller's [sp]) and stores the byte into the object it builds
  (`strb r1, [r4, #0x19]` at 0x082D3242). The port declares ext_082d31c8
  with 4 arguments; the byte the callee picks up is uncontrolled
  port-frame content, not 1. The record's other callees (0x082D32DC,
  0x08267DD4) were checked over their full census bodies and read no
  stack arguments.
- **F12 — 0x08308ad0** (`grow_buffer`), grow path: stock calls thunk
  0x08309DE0 → RAM 0x04000379(new+size, new, size) at 0x08308B36 (the
  copy that duplicates the first half into the grown second half) between
  the realloc call and the descriptor stores. C and Rust omit the call
  entirely; all stores and the other path match.
- **F13 — 0x0833b188**: (a) the record is a stack-argument forwarder: it
  reads its own incoming arg5 halfword (`ldrh r6, [sp, #0x28]` at
  0x0833B190) and places it at [sp] for the call to 0x0833A40C, which
  reads it (`ldrh r6, [sp, #0x28]` at 0x0833A414; its push is 40 bytes)
  and stores it to 0xA0070014. The port passes no stack argument, so the
  callee reads port-frame content and writes that to the hardware block.
  (b) stock then tail-calls thunk 0x0833FEF0 → RAM 0x040006D1(v1, …) at
  0x0833B1B4; the port returns v1.
- **F22 — 0x083652c8**: entry guards inverted. Stock: `ldrb r3, [mode]`;
  `lsls r2, r3, #0x1a; bpl exit` — it exits when bit 5 (0x20) is **clear**,
  and likewise when bit 7 (0x80) is clear (`lsls r3, r3, #0x18; bpl
  exit`). C and Rust return early when the bits are **set**
  (`if (mode & 0x20) return; if (mode & 0x80) return;`). On the common
  case (both bits clear) stock does nothing and the port executes the
  whole body (a call, header rewrites, a state flag store).
- **F23 — 0x083652c8**: the call to 0x08364E74 at 0x083652F4 receives
  r2 = x (the word at obj+0xB8; no instruction between its load at
  0x083652DC and the call writes r2). C and Rust pass x − y.
- **F24 — 0x082f3108** (`fixedpoint_transform3`): stock writes the
  GAINS+0x50 (g20) pair on both paths — accumulate: `[dest+0x10] +=
  mulhi(d1+d2+d3, hi(g20))`, `[dest+0x14] += mulhi(d1+d2+d3, lo(g20))`
  (SMLAW at 0x082F31B6/0x082F31BC); plain: SMULW stores at
  0x082F3218/0x082F321C. Neither C nor Rust reads GAINS+0x50 or writes
  dest+0x10/dest+0x14 at all. The other ten output words and the return
  value were verified instruction-by-instruction and match.
- **F25 — 0x08357fac**: on the gate-clear path, stock's 4th argument to
  0x0835E6C4 is r3 = gate_byte << 31 (`lsls r3, r3, #0x1f` at
  0x08357FE2), which is exactly 0 for every byte with bit 0 clear — the
  only way to reach the call. C and Rust pass the raw gate byte (2, 4,
  0x80, … give a nonzero argument stock never passes).

## Suspicions (not demonstrated; what would settle each)

- **Class V — dropped 0x081FD344 stack varargs.** 0x081FD344 forwards a
  pointer to its caller's r3 slot and following stack slots through thunk
  0x08309560 to a handler dispatched from a table in RAM (0x040243C0), so
  whether the slots are read is decided by runtime-registered code the
  flash image cannot show. These records build deliberate stack varargs
  (values loaded only for the stores) that C and Rust drop:
  0x082d17e0 (2 slots), 0x082d4914 (2), 0x082d4994 (2), 0x082d901c (2),
  0x082dc4ec (5, on the second call), 0x082dd6a0 (7/6/8/2 across its four
  calls), 0x0835b94c (1, via thunk 0x08366168 = 0x081FD344). Settle by:
  an LZ-style differential run with the real RAM handler active, or a
  boot-time RAM dump identifying the handler registered for slot 1 and
  its vararg reads. The C twins' header claim that these stores are
  "dead spills" is asserted, not proven, and is exactly what the handler
  question decides.
- **S1 — 0x082d17e0**: at `bl 0x082D1710` (0x082D1812), stock's r2 is
  whatever the claim thunk 0x083095B0's target left (0xCA on the
  flag-logged path); C/Rust pass c2. Settle by executing stock with the
  real claim target and reading r2 at the call site.
- **S2 — 0x0833f324**: arg4 of `bl 0x08340150` is 0x0833FD60's r3
  leftover in stock; the port passes ctx. Settle the same way.
- **S3 — 0x083439e0**: stock zeroes its out-cell slot before
  `bl 0x08342DD8`; the port passes an uninitialised `MaybeUninit` cell.
  Matters only if that callee reads the cell before writing it; settle
  by reading 0x08342DD8's body for a read-before-write of its pointer
  argument (not done here).

## Coverage accounting

Blocks total per record comes from this review's own Capstone CFG
(leaders = entry, branch targets, call/branch fall-throughs). The gate
artefacts support per-block accounting only where the ledger proof text
carries a block fraction — 11 of 50 records (fractions in the CSV; the
ledger's block definition is coarser than this CFG: e.g. 0x082cacec is
9/9 in ledger accounting against 12 CFG blocks here). For the other 39
records the artefacts do **not** support per-block accounting; the CSV
says so per record and gives the strongest honest statement instead (NS
fresh A/B comparable-case counts, all with 0 divergent). No
per-address-range uncovered-block list is derivable from the artefacts
for any record: the ledger fractions carry no address mapping. That gap
is itself the coverage result — and the findings above live exactly in
it: every demonstrated divergence sits on a path or a call the gate
corpora structurally cannot observe (stubbed callees, stack slots,
BASEPRI/FP state, dropped tail calls whose stub returns coincide).

## Entry state and RAM-copy notes (all 50)

- No record's stock body reads r4–r11 before defining them (linear scan
  plus manual check of the six heuristic hits, all push-first). The
  0x082F85F8-class assumption does not occur in this population. Ports
  assume only the standard r0–r3 argument registers — except
  0x0833b188, where **stock itself** reads an incoming stack argument
  (F13) and the port's failure to read/forward it is the defect.
- Frame geometry: 0x083635d8 passes a pointer to its own stack copy of
  the arguments; contents match the port's local array — clean.
  0x08346da8 spills/reloads its arguments through a temp frame; the port
  models the values directly — clean.
- RAM copy: all 50 records are flash-XIP CM4 functions reached by flash
  call/pointer targets in the census. None of the 50 addresses is a
  RAM-thunk target. Several records **call** RAM-resident functions
  through 10-byte thunks (targets 0x04000379, 0x040006D1, 0x040052A5,
  0x0401C401, 0x0401F3D9) — those calls are findings F6–F8, F12, F13,
  F21 where dropped. Whether any record itself also executes from a RAM
  copy (the LZ harvest blind spot) is **not settled** by the artefacts:
  NS's fresh-C column reports every one of the 50 as absent from the
  harvest, so harvest absence cannot distinguish them.

## Clean records (22 — no divergence found)

0x082d4d18, 0x082d5760, 0x082d591c, 0x082ddb98, 0x082dde84, 0x082ddf38,
0x082ee9f8, 0x08303694, 0x0833d9ee, 0x083445d8, 0x0834460e, 0x08346da8,
0x083484c0, 0x083555cc, 0x0835e978, 0x0835ead4, 0x083635d8, 0x08364062,
0x083644d0, 0x0836341c, 0x08365c28, 0x08365cf4.

Checked-and-cleared near-misses (so they are not re-litigated):
0x082dc4ec's second logger call r3 is the byte at q+1, reloaded at
0x082DC572 — C/Rust are right; 0x0835b94c's slot index is the loaded slot
word, not the third argument; the ring-buffer negation idiom in
0x083445d8/0x0834460e resolves to (x+1)&0x1F because the AND encodings
are non-flag-setting (0xF004/0xF003, S=0 — verified from the raw bytes),
so the conditional rsb never executes; 0x082dec90's merged word store
replaces two halfword stores to plain RAM at the same addresses with the
same final bytes.
