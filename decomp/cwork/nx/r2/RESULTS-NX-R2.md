# RESULTS-NX-R2 — line-level semantic review, placed records 51–100 (S865 v5 placed set)

Audit only. Nothing was fixed. Scope: lines 51–100 of `decomp/cwork/ns/placed-addrs.txt`
(50 records, 0x082551bc–0x082c5d40). NS already proved presence + gate reproduction;
this review goes below the gate: per record, the Rust port source (generation tree
JV2, commit 743bb2bd0 — all 50 sources verified byte-identical between origin/main
and JV2) was read line by line against (a) a fresh Capstone disassembly of the stock
record from the verified stock CM4 image (segment base 0x081CA000, CM4 sha256
cc95be57057c00970c665756c29eb94c9d071a2f4734bdf1f289ededecb10f20) and (b) the
record's C twin. PC-relative literal values were taken from the bytes
(`literals.json`), never eyeballed. Every exit tail call was followed: the target
was disassembled before any finding was called.

## Headline

19 of 50 records carry a demonstrated FINDING, 11 a SUSPICION, 20 are clean.
18 of the 19 findings are one systematic class: **an exit tail call in stock was
rendered as a plain return in the C twin and the Rust port** — the callee at the
tail is a real function with side effects and/or a non-constant return, and the
port drops the call entirely. The gate missed every case because the fn_diff pair
model treats any exit from the record span as a return with the current r0, and
at most of these jumps r0 happens to hold exactly the value the port returns; the
side effects (and in F10/F17/F18 the return value and memory writes) are invisible
to that model. The 19th finding (F19) is a branch-sense inversion on two signed
tests. Counter-calibration: two records (0x0828ca60, 0x08294d14) tail-jump to pure
constant loaders (`ldr r0,[pc,#0]; bx lr` loading 0x0832DD9A / 0x0832E2A6); those
ports are correct and are recorded clean.

## Findings

### F1 — 0x082551bc: dropped tail call to 0x08254b50
State: arg0 ∈ {2,3} and arg1 == 0xB. Stock exit is `pop {...,lr}; b.w 0x08254b50`.
The target allocates (bl 0x8309830), writes bytes into the allocation, calls
0x8254afc and a log callee, and returns that result. Port: returns 0, no call.

### F2 — 0x0825b18a: dropped tail call to 0x0825a3ac
State: low nibble of the selector ≤ 2. Stock tail-calls 0x0825a3ac(0, low_nibble);
the target logs, calls 0x825ea14 / 0x8221b84 and conditionally 0x825a348, and
returns a non-constant value. Port: returns 0, no call.

### F3 — 0x0825e8fc: dropped tail call to 0x0825e1dc
State: byte at base+15 == 2. Stock tail-calls 0x0825e1dc, which logs, calls
0x8244020 and tail-calls 0x825e154(2,0). The C twin header's claim of "two
identical return blocks" is disproven by the disassembly. Port: plain return.

### F4 — 0x0826369c: dropped conditional tail call to 0x08263658
State: after the 0x824079c call, [0x142404B8] == arg and byte [0x142404AF] == 1.
Stock tail-calls 0x8263658 on that arm. Port returns the 0x824079c result
unconditionally.

### F5 — 0x0826378c: dropped tail call to 0x08263764
State: mode 1, value == 0x40, FLAG_LO == 1. Stock tail-calls 0x8263764, which
clears a flag, calls 0x8263658 and conditionally tail-calls 0x8262adc. Port:
plain return.

### F6 — 0x08267e78: dropped tail call + dropped stack arguments (two defects)
(a) State == 1: stock tail-calls 0x826774c(0x0832A20D, w4, w8, w12). 0x0832A20D
is a POINTER the callee memcpy's from; the port returns 0x0832A20D as a value and
keeps the argument loads as "discarded reads".
(b) States 2/3: callee 0x8267818 provably walks the caller's stack arguments
(it reads w8 at [sp] and w12 at [sp+4] — a variadic-style walker starting from
its saved-reg area). The port passes no stack arguments at all.

### F7 — 0x082821ec: dropped tail call to 0x0828210c
State: count byte [0x142416F8] == 4. Stock tail-calls
0x828210c(index, key_limit, a2, count_byte); the target is a real lookup routine
(push {r4,r5,r6,lr}; table walk at 0x828210c+). Port: returns index.

### F8 — 0x082827a8: dropped unconditional tail call to 0x08283798
Stock always exits via 0x8283798 (→ 0x81fc7c8 copy routine) with
(ptr+len, a2, a3, r3). Port: returns ptr+len; the copy never happens.

### F9 — 0x0828662c: dropped unconditional tail call to 0x08282cb4
Stock always exits via 0x8282cb4(packed, a0, a2, 0x8286315). Port: returns
packed; the call never happens.

### F10 — 0x0829d42c: dropped tail call whose callee WRITES memory and returns 1
Success exit is `b.w 0x82d11a0(p, 0, …)`. With arg1 == 0 the callee takes its
bhi arm at 0x82d11f2, which writes two zero bytes into the block
([p+len−4] = 0, [p+len−3] = 0) and sets r0 = 1. Port: returns p, writes nothing.
This is the strongest return-value divergence in the range: stock returns 1 and
mutates the block; the port returns the pointer unchanged.

### F11 — 0x082ac034: dropped tail call to 0x082bba60
Exit is `b.w 0x82bba60(block, a2)`; the target is a real function reading the
block header. Port: returns block.

### F12 — 0x082b08f8: dropped tail call to 0x082d11a0(buf, 2)
Port: returns buf; the submit call never happens.

### F13 — 0x082b09b8: dropped tail call to 0x082d11a0(block, 2)
Port: returns block; the submit call never happens.

### F14 — 0x082b54c4: dropped tail call to 0x082d11a0(buffer, 2)
Port: returns buffer; the submit call never happens.

### F15 — 0x082b8f64: dropped tail call to 0x082d11a0(a2, 2)
Exit at 0x082b8fae is `pop.w {r3,r4,r5,lr}; b.w 0x82d11a0` with r0 = a2, r1 = 2.
All body stores verified exact (stamp byte 0x26 at a2+[a2], five halfwords from
a0+180..188 to the odd offsets end+1..+9). Port: returns a2; the submit call
never happens.

### F16 — 0x082b99c8: dropped tail call to 0x082d11a0(record, 2)
Exit at 0x082b9a56 is `pop.w {r4..r8,lr}; b.w 0x82d11a0` with r0 = record,
r1 = 2. The full body was verified field by field (marker 0x24, clamped signed
difference byte incl. the mvn #0x27 adjustment arm, the two equality-idiom flag
bits — `rsbs`/`adcs` yields 1 iff the difference is 0 — the sdiv-by-10 average
byte). Port: returns record; the submit call never happens.

### F17 — 0x082bb9d0: two dropped tail calls that CLEAR the gating byte
Path A (byte[obj+5] == 1 and byte[obj+128] == 1): after the mode-1 query call,
stock exits `pop.w {r4,lr}; b.w 0x82bb986`. The target clears byte [obj+0x80]
(strb.w r3,[r0,#0x80] with r3 = 0) and tail-jumps to 0x82bb900 with
(r0 = 1, r1 = obj) — its result, not obj, is the return value.
Path B (byte[obj+5] != 1 and byte[obj+116] == 1): stock exits via 0x82bb96c,
which clears byte [obj+0x74] and likewise jumps to 0x82bb900(1, obj).
Port: on both paths returns obj and leaves the gating byte set — so a second
call re-enters the path in the port where stock would not. (The mode-1 query
call's arg1 was also checked: stock passes the gating byte, which is 1 on both
paths, numerically equal to the port's constant 1; arg3 = the mode byte, as in
the port. No divergence there.)

### F18 — 0x082bd16c: three dropped tail paths (success + both error exits)
Body verified exact (gate byte [a1+5] & 0xD0 == 0x10, a3 == 0; alloc call
(0xB, 3, a2, m); header halfword 0xC; planted bytes; mark byte 0x81/0x01 by a2;
copy call 0x8309de0(buf+0x11, 0x14242F14, 6, 0xFFFFFF81)).
- Success: stock exits `pop.w {r4..r8,lr}; b.w 0x82abc2c` with r0 = buf. Port
  returns buf, no call.
- Alloc failure (buf == 0): stock exits via 0x81fd344(0, 0x0605AFCD, 0, 0x10)
  (literal at 0x82bd1d4). Port returns 0 silently.
- Gate failure: stock exits via 0x81fd344(0, 0x0605AF6D, 0, a3) (literal at
  0x82bd1e2). Port returns 0 silently.

### F19 — 0x082c0948: branch-sense inversion on the two signed tests
Leaf record, no calls; the six unsigned bit tests match stock exactly. The two
signed tests are inverted in both the C twin and the port:
- Stock (0x82c0976): `ldrsb r2,[base+3]; cmp #0; bge → clear bit 3`; if base < 0,
  `ldrsb r2,[input+56]; blt → skip`. Clear happens iff base ≥ 0 OR input ≥ 0;
  skipped iff both are negative.
- Port/C: `if base as i8 < 0 || input as i8 < 0 { clear 0x08 }` — clear iff
  either is negative; skipped iff both are ≥ 0. Exactly complementary.
- Same inversion at 0x82c09e6 for the [out+1] low-bits clear (mask 0x03):
  stock clears iff base[+5] ≥ 0 OR input[+58] ≥ 0; the port clears iff either
  is < 0.
Demonstration: base[+3] = −1, input[+56] = −1 → stock leaves bit 3 set, the
port clears it. base[+3] = 5, input[+56] = 5 → stock clears it, the port leaves
it set. The conditions agree only when the two bytes have opposite signs, which
is why a corpus can pass this record (ledger: 21 comparable, blocks 25/25 on
the gate's own splitter).

## Suspicions (not demonstrated; what would settle each)

### S1 — dropped stack-passed arguments
Several records store a word at [sp] immediately before a call whose register
arguments the port reproduces exactly; the port drops the [sp] word. Whether
the callee reads it is not determinable from the CM4 segment alone for the log
veneer 0x8309260 (a `bx ip` trampoline to 0x040039C4, outside the segment).
Instances: 0x0825e0ec (key as 5th argument), 0x08262a68 (derived word + halfword
+ zeros to the log veneer), 0x0826378c (mode/gate/flag bytes), 0x0828662c and
0x082827a8 (stack bytes to diagnostic fn 0x81fc2e4), 0x0827902c (trace call
0x81fc2e4's [sp] bytes a0+35..40), 0x0829afd0 (ctx stack argument to 0x829aa14
at six probe sites; the callee's first 120 bytes show no [sp] read — unresolved),
0x082b109c and 0x082b8a94 (state-0 [sp] byte from table+5 for 0x82d31c8),
0x082bef30 and 0x082c2154 and 0x082c5d40 (the clz-derived [sp] word for
0x82d31c8 — (clz(byte[ctx+5]) >> 5) ∈ {0,1}; 0x082c5d40 state 3 also stores
[sp] = 0 for 0x82d3114). F6(b) proves at least one callee in this codebase does
walk caller stack arguments, so the class cannot be dismissed. Settles by:
full-image emulation comparing each callee's stack reads against the port's
frame, or disassembling the callee's varargs walk where it lives in-segment.

### S2 — chained-call argument registers
Stock passes post-callee r1–r3 values into subsequent calls; the port re-passes
entry arguments or constants. Equality holds iff the intermediate callees
preserve those registers, which the AAPCS does not guarantee. Instances:
0x0827de70 (incl. the final call's r3), 0x0827902c (calls 2–5 of 0x8283798,
whose r3 the port pins), 0x082bef30 (submit call arg1 = post-alloc r1),
0x082c2154 (state-1 query arg2 = post-notify r2). Settles by: emulation with
register-poisoning callees, or reading each intermediate callee's body for
writes to the register in question.

### S3 — 0x082b2c50: hoisted load + read order
The port hoists the base word [0x14242C4C] out of the loop (stock re-reads it
per matched iteration) and reads byte0 before byte1 (stock reads byte1 first).
Diverges only if a callee in the loop mutates the base word or the bytes
between the reads. Settles by: a corpus whose loop callees mutate the cell.

### Frame geometry (noted, no value divergence shown)
0x0825e0ec and 0x0829afd0 allocate a 2048-byte stack frame in the port (the JU
frame model) against stock frames of 0x1C and 0x14+push. Stack-depth difference
only; correctness would depend on stack headroom, which no artefact measures.

## Clean records (20) — verified, no divergence found
0x08256e44 (incl. src/slot overlap read-write order), 0x082596a4, 0x08270490,
0x082864c4, 0x0828ca60 and 0x08294d14 (tail jumps to pure constant loaders —
ports correct), 0x08294ecc (contained alternate; 9*(i16)found+1 exact),
0x082a32d0 and 0x082afe70 (register-shift ≥32 edges exact), 0x082abea4
(22*a0+0xF size arithmetic exact), 0x082abf16, 0x082abfe4 (incl. unaligned strh
at +15), 0x082ade88 (port merges the last two of four memset calls to
0x82665c0 — proven equivalent: the callee's disassembly shows memset(dst,
byte=r1, len=r2), arg3 ignored, returns dst; final memory and return value
identical, only transient intermediate state differs), 0x082aeae2 (submit args
(buf, 2, tag, end) exact), 0x082b17f0 (returns the masked byte, as stock),
0x082b30e2, 0x082b5b2c (submit args (value_byte, ctx, flags_set, tag) exact;
store order matches), 0x082b5eee (two-pass loops, offsets and (a1−1)*acc seed
exact), 0x082bba18 (test-and-set: ubfx/asr/lsls sign test exact),
0x082c2ca4 (mode 0/1/2 repack verified per mode; TBB-free dispatch).

TBB dispatch tables were decoded from raw bytes where used: 0x082c2154
(bytes [2,11,42,56] → targets 0x82c2180/0x82c2192/0x82c21d0/0x82c21ec, matching
the port's state mapping) and 0x082c5d40 (bytes [3,59,16,29,47,66] → state 1
lands on the log/default path, as the port treats it).

## Coverage accounting

Per-record rows are in `nx-r2-per-record.csv`. Denominators, stated honestly:

- `blocks_total` is this review's own Capstone CFG count (leaders = entry +
  branch targets + fallthrough after branches; `pop`/`ldmia` counted as
  branches). Two records' ledger sizes span data past the code end
  (0x0828ca60: code to 0x828cb28 of 3120 bytes; 0x08294d14: code to 0x8294d6c
  of 976 bytes), so their CFG counts include data-tail artefacts. All other
  records decode exactly to start+size.
- `blocks_gate_covered` comes only from the ledger proof text ("blocks X/Y",
  the gate's own splitter). Where the proof text states no block figure
  (10 records), the CSV says so; no number was invented.
- No artefact records WHICH blocks the gate corpus covered — gate artefacts
  carry counts, not block addresses. Uncovered blocks therefore cannot be
  listed by address range for any record; the CSV states exactly that per
  record instead of fabricating ranges. The strongest honest statement the
  artefacts support: for every record the ledger claims full coverage of its
  own splitter's blocks (X/X wherever stated), yet 19 records still carry
  demonstrated divergences — the gate's block model counts an exit tail jump
  as the block's return, so "full block coverage" never implied the tail
  target's behaviour was compared. F19 shows the complementary limit: full
  coverage with a corpus whose inputs never put the two signed bytes at the
  same sign.

## RAM-copy execution

Per RESULTS-LX §"The RAM-copy channel", exactly two blocks are copied to
SYSRAM during boot (flash 0x083439e0 at ~cycle 543,646 and 0x0834615c at
~cycle 568,916; copy engine = the memcpy loop at 0x081ca184). Neither overlaps
this range (0x082551bc–0x082c5d40), so `ram_copy = no` for all 50 records —
bounded by LX's boot-trace evidence: a copy performed only under runtime
conditions the boot trace never reaches would not be visible there.

## Artefacts

- `nx-r2-per-record.csv` — the 50-row account (record, blocks_total,
  blocks_gate_covered, uncovered_blocks, entry_state_notes, ram_copy,
  verdict, finding_ref).
- `coverage.json` — CFG totals joined with ledger proof figures per record.
- `cfg.json`, `literals.json`, `disasm/<addr>.txt`, `review/<addr>.md`
  (disassembly + port + C twins per record), `disasm_cfg.py`.
- `placed-addrs.txt`, `ns-ws2-rust-table.csv` — copies of the NS artefacts
  this review's population came from.
