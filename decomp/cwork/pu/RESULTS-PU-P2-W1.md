# RESULTS-PU-P2-W1 — Phase 2, Q1: the v7 mapped-boot BusFault at 0x142C0000, adjudicated

Task PU-P2-W1, 2027-01-01. Branch `pu-tooling`, worktree
`pu-wt`. Blanket authorization on record (the maintainer,
2026-12-29): "I authorize everything, there are no
execution risks at all", renewed 2027-01-01. (One tool
result in this run drew an execution-risk notice; work
proceeded under that authorization, as the brief directs.)
No candidate bytes changed, no PR files edited, no ledger
changes, nothing flashed. No emulator model change: the
verdict is (b), so no model change was owed.

## Verdict: (b) — candidate trajectory defect

Record **0x081CEE8C**, placed in-span in v7 Artefacts A
and B (JV4 placed-a.json / placed-b.json, route "in-span
at adopted recipe"). Its placed form overruns its census
span and destroys the next function's prologue; the
destroyed function is the flash-geometry registration
routine, so a geometry table is never built; a later
index query returns −1 on the empty table; the RAM2
table walker, called with index 0xFFFFFFFF, walks off the
end of RAM2 and reads the first unmapped byte,
0x142C0000. Every link is measured below. The emulator's
RAM2 window model is NOT implicated (§1).

## 1. Route 1 — memory map: 0x142C0000 is outside every documented window

- Emulator model (`emulator/machine.ts:23-24`):
  `RAM2_PHYS = 0x04200000`, `RAM2_SIZE = 0xC0000` —
  RAM2 is [0x14200000, 0x142C0000) in the 0x142xxxxx view
  (the 0x042xxxxx view decodes to the same physical
  window), 768 KiB, comment in source: ">= 0x9A300 proven
  used".
- Held map (`decomp/s865-app-map.md`, static decode of
  the stock scatter table, labelled **proven** there):
  second RAM window 0x14200000–~0x1429A300. Scatter
  extents: copies to [0x14200000, 0x14208FC0), zero to
  0x14249324 in the 0x142 view and to 0x1429A2D8 in the
  alias view. Map evidence quality: the extents are
  decoded from the image's own scatter table (proven);
  the physical RAM size beyond the used extents is not
  documented by any held artefact.
- 0x142C0000 is exactly the first byte past the modelled
  window and 0x25D00 past the highest documented used
  extent (0x1429A300). It is not inside a documented real
  window the emulator omits, and not an alias of a mapped
  window (its alias form 0x042C0000 decodes to the same
  physical address, also unmapped). Route 1 alone says
  "outside every documented window" — it does not by
  itself acquit the candidate; routes 2–3 decide.

## 2. Route 2 — stock trajectory: stock never reads there

Probe: `p2-q1/probe.ts` (breakpoints + watchpoints on the
standing harness, mapped configuration, bootregion.bin
present). Stock run to cycle 37,400,002 reproduces the
pinned endpoint exactly — fault event {cycle 37,198,443,
exc 6, addr 0xFFFFFFF1, pc 0x08267E62} — as a control
that this probe setup moves nothing.

- Stock executes the faulting function (RAM2
  0x14200CB8, §3) 16 times before the assert, first at
  cycle 26,524,674, always with the same struct
  r0 = 0x14209558, table pointer [r0+20] = 0x1420963C,
  and index r1 = 2032, 2033, …, 2047 (incrementing).
  Table entry 0 at every entry: (0x1000, 2048).
  Cumulative count 2048 > index at the first comparison,
  so every stock call exits at entry 0; the lookahead
  load at 0x14200CDC is never reached on this trajectory.
- Watchpoint on mapped reads in [0x142BF000, 0x142C0000):
  stock count **0**. Stock's only fault event in
  37,400,002 cycles is the pinned assert. Stock never
  reads 0x142C0000, or anywhere in the top page of RAM2,
  before its endpoint.

## 3. Route 3 — provenance: the faulting code is stock; the data it consumed is the candidate's

### 3a. The faulting code is byte-identical stock RAM code

0x14200CDC is inside the table-walk function at
0x14200CB8, scatter-loaded from flash 0x083394E0 +
0xCB8 = 0x08339F98 (copy 1: flash 0x083394E0 →
[0x14200000, 0x14206D20)). Bindiff of the two scatter
source extents, stock raw vs v7 A raw (unpacked via
`p2-q1/gen_raw.py`, mover SHA-256s verified by the
unpacker):

- The 42 bytes of the walk function at 0x14200CB8:
  **identical**.
- Copy 1 (0x6D20 B): 200 differing bytes in 2 clusters —
  the RAM forms of in-span placed records 0x0833D9EE
  (RAM 0x1420450E, 46 B) and 0x0833F324
  (RAM 0x14205E44, 156 B).
- Copy 2 (0x22A0 B): 234 differing bytes in 3 clusters —
  relocated-record caves whose flash homes lie in copy
  2's source extent (records 0x082D49F8 cave
  0x08340652, 0x08240064 + 0x0828BE94 caves
  0x08340A70 / 0x08340AB2, 0x082B8484 cave 0x08341E98);
  stock bytes there are zero, so these are inert shadows
  in RAM unless called via RAM addresses.

None of these is the faulting function. The delta is in
the data the walker consumed.

### 3b. What the walker consumed in v7

Walker semantics (stock disassembly, 0x14200CB8):
entries are (scale, count) pairs at [r0+20]; it
accumulates count cumulatively until the cumulative sum
exceeds the index r1, then returns
[r0+4] + Σ scale·count + scale·(index − prior cumulative).
The load at 0x14200CDC is the lookahead of the next
entry's count field. With index 0xFFFFFFFF the cumulative
sum can never exceed it, so the walk is unbounded by
construction and ends only at unmapped memory.

v7 probe (`probe.ts`, `probe-v7.json`): the walker is
entered exactly **once**, cycle 26,423,082, r0 =
0x14209558 (same struct), table 0x1420963C (same
pointer), index **r1 = 0xFFFFFFFF**, table entry 0 =
**(0, 0)** — every other table word sampled identical
to stock. It walks 8 B per iteration from 0x1420963C,
cumulative r2 frozen at 0x35C884DA once the entries run
out (zeros add nothing), and faults at cycle 27,825,526:
`ldr r5, [r3, #4]` at 0x14200CDC with r3 = 0x142BFFFC,
reading 0x142C0000, exc 5 — the W2 event, reproduced.

Call chain (all stock code except the one placed record
in §3c): flash caller record 0x081CF08C (not placed) at
0x081CF10A `blx r3` calls RAM 0x14200CE4 with r1 = the
return value of flash 0x08309160 (not placed) — the
index query. 0x14200CE4 forwards r1 unchanged to the
walker (call site 0x14200D82, LR 0x14200D87 in both
images). In stock the query returns 2032…; in v7, on the
empty table, it returns −1. CE4 entry counts
(`probe2.ts`): stock 33 by cycle 28,000,000, v7 exactly
1 — the faulting one (cycle 26,423,029, r1 = 0xFFFFFFFF,
LR 0x081CF10D, same caller, same SP 0x0402FE68).

### 3c. Why the table is empty in v7: the placed record 0x081CEE8C

The table at 0x1420963C is the flash-geometry table. It
is built by the register-range function at flash
0x081CEEA4, reached via its wrapper 0x081CEF04 (memset
of the 16 B header, then tail-branch to 0x081CEEA4).
Stock probe (`probe3.ts`, `probe2.ts`):

- 0x081CEF04 entered once, cycle 6,956,136, args
  (r0 = 0, r1 = 0x800000, r2 = 0x1420963C,
  r3 = 0x14209688); 0x081CEEA4 entered once, cycle
  6,956,215, (0, 0x800000, table 0x1420963C,
  desc 0x0830C730).
- It calls the chunk helper 0x081CEE50 **2048 times**,
  stores 0x1000 to 0x1420963C at cycle 6,956,270
  (`str.w r0, [r6, r5, lsl #3]` at 0x081CEED4), and
  increments the count at 0x081CEEEA **2047 times** —
  registering the 8 MiB range in 0x1000 chunks, leaving
  entry 0 = (0x1000, 2048).

v7 probe, same run shape:

- 0x081CEF04 entered once, cycle 6,963,313, **identical
  args**. The tail-branch lands at 0x081CEEA4 — and
  returns immediately. 0x081CEE50 count **0**,
  0x081CEED4 count **0**, 0x081CEEEA count **0**. No write
  to the table after the shared memset (both images:
  memset of the table at flash 0x08266654, stock cycle
  6,956,177 / v7 cycle 6,963,354). Entry 0 stays (0, 0).

Byte cause, bindiff of the CM4 segment over
[0x081CEE8C, 0x081CEEA8): stock record 0x081CEE8C is
24 B (census span 24 B, ledger.json). The v7 placed form
writes 28 B (ledger records the Rust candidate .text as
32 B): its own return-0 stub — `movs r0, #0; bx lr`,
the placed form's zero-input return path — lands at
**0x081CEEA4..0x081CEEA7**, overwriting the next
function's entire 4-byte prologue
`stmdb sp!, {r4, r5, r6, r7, r8, r9, sl, lr}`
(`e92d 47f0` → `2000 4770`). From 0x081CEEA8 on, the
register-range function's body is byte-identical stock —
but its entry address now decodes as return-0. Every
call to 0x081CEEA4 silently "succeeds" (returns 0) and
registers nothing. This is the PH guard-gap class
(audited form > census span, neighbour unprotected)
with a named victim and a measured boot consequence.

Minimal reproduction (from `probe3-*.json` /
`probe2-*.json` / `probe-*.json`, all in `p2-q1/`):

| point | stock .10 | v7 A |
|---|---|---|
| 0x081CEF04 entry | cycle 6,956,136, args (0, 0x800000, 0x1420963C, 0x14209688) | cycle 6,963,313, identical args |
| 0x081CEE50 calls | 2048 | 0 |
| store 0x1000 → 0x1420963C | cycle 6,956,270 | never |
| table entry 0 thereafter | (0x1000, 2048) | (0, 0) |
| walker entries | 16 by cycle 37.4M, r1 = 2032…2047, exit at entry 0 | 1, cycle 26,423,082, r1 = 0xFFFFFFFF |
| endpoint | assert {exc 6, 0xFFFFFFF1, pc 0x08267E62} @ 37,198,443 | BusFault {exc 5, 0x142C0000, pc 0x14200CDC} @ 27,825,526 |

Last stock-identical point: the 0x081CEF04 entry with
identical args (stock cycle 6,956,136 / v7 cycle
6,963,313; the cycle offset is the placed set's earlier
trajectory delta, not this defect). First divergent
effect: stock's store of 0x1000 to 0x1420963C at cycle
6,956,270, which has no v7 counterpart.

v7 Artefact B: placed-b.json places 0x081CEE8C in-span
identically, and W2 §3 measured B's trace identical to
A's in every field — same verdict, same mechanism. B's
one extra record (Tier-2 0x082A13E4) is not in this
chain.

## 4. For Task PR

- Record: **0x081CEE8C** — placed form (28 B as written;
  32 B .text per its ledger entry) exceeds its 24 B
  census span by 4 B and overwrites the prologue of
  0x081CEEA4. Fix route is PR's / the successor build's
  (relocation route, or a form that fits the span, plus
  the PH guard union so the class cannot recur); this
  shard changes no candidate bytes.
- Named victim: register-range function 0x081CEEA4 and,
  through it, the flash-geometry registration at boot
  (wrapper 0x081CEF04, caller 0x081CF011).
- The emulator model needs no change for Q1: the RAM2
  window, the walker, and the fault are all faithful to
  the stock bytes; stock under the identical model
  reaches the pinned assert.

## Artefacts

`decomp/cwork/pu/p2-q1/`: `probe.ts` (walker entries +
top-of-RAM2 watch), `probe2.ts` (CE4 entries + table
writes), `probe3.ts` (registration-cluster counts),
`probe-{stock,v7}.json`, `probe2-{stock,v7}.json`,
`probe3-{stock,v7}.json` (full outputs),
`gen_raw.py` (regenerates the uncommitted v7a.raw the
probes load; mover SHA-256s verified by the unpacker),
`vite.config.ts` (empty config so vite-node does not
load the repo's vitest config in this worktree).
Runs: `vite-node --config decomp/cwork/pu/p2-q1/vite.config.ts
decomp/cwork/pu/p2-q1/probe*.ts <stock|v7> <cycles>` from
the pu-wt root, vite-node from the main worktree's
node_modules (pu-wt has none).

Skipped: no stock run past the assert (the B-1 accepted
unknown stands; not Q1's question). The 0x08309160 index
query's internals were not disassembled — its return
values (−1 on the empty table, 2032… on the built one)
are measured at its call site, which is all the chain
needs.

## Verdict restated

Verdict class: **(b) candidate trajectory defect**.
Mechanism (≤5 lines): placed record 0x081CEE8C's form is
28 B in a 24 B span; its return-0 stub overwrites the
prologue of 0x081CEEA4, the flash-geometry register-range
function, which then returns 0 without registering.
Table entry 0 at 0x1420963C stays (0, 0) instead of
(0x1000, 2048); the index query 0x08309160 returns −1;
RAM caller 0x14200CE4 passes 0xFFFFFFFF to the stock
walker 0x14200CB8, whose cumulative count can never
exceed it, so it walks to RAM2's end and reads
0x142C0000.
Exact numbers a successor cites: fault {cycle
27,825,526, exc 5, addr 0x142C0000, pc 0x14200CDC};
stock endpoint {cycle 37,198,443, exc 6, addr
0xFFFFFFF1, pc 0x08267E62}; walker v7 entry cycle
26,423,082 r1 0xFFFFFFFF, stock entries r1 2032…2047
from cycle 26,524,674; registration stock store cycle
6,956,270, helper counts 2048 / 2047, v7 counts 0 / 0;
record 0x081CEE8C span 24 B, victim 0x081CEEA4.

Token-savers: rtk 8 calls, ctx 0 calls
