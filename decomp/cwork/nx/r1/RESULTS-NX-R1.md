# RESULTS-NX-R1 — line-level semantic review, placed records 1–50 (S865, v5 placed set)

Audit only. Nothing fixed. Branch `nx-r1` at origin/main (ad6b6806a).
Population: lines 1–50 of `decomp/cwork/ns/placed-addrs.txt`.
Per-record rows: `nx-r1.csv` (this directory). Review packs, dossiers,
C twins and the CFG summary sit alongside this file.

## 0. Headline

- 50 records reviewed line by line: Rust port vs fresh stock disassembly
  vs the record's C twin.
- **28 clean. 22 records carry 23 demonstrated FINDINGS.**
- 21 of the 23 findings are one class: **a stock tail-branch
  (`b.w` / `bx reg`) out of the record to a real function was rendered
  in the C twin — and faithfully inherited by the Rust port — as a
  plain `return`.** The callee's side effects (and usually its return
  value) are silently dropped. Two findings are different: F17
  (frame-geometry: a caller's stack argument read from the port's own
  uninitialised frame) and F4 (a placed span overwriting a live
  neighbouring block).
- The Rust ports match their C twins in every finding: these are
  C-conversion defects the ports inherited, not porting slips. The
  class is invisible to the gate for a structural reason (§2).

## 1. Method

- Stock image: `firmware/unpacked_V310.1.865.10_fota.bin.raw`, CM4 app
  segment at raw offset 0xA8000, flash base 0x081CA000. Fresh Capstone
  (Thumb/M-class) disassembly of every record + every tail target
  (`gen_dossiers.py`, `dossiers/`).
- C twins recovered from git history with the `fn_diff_test.py`
  `recover_c_source` logic (`ctwins/`).
- Rust sources per the NS table (source column + generation config).
- Shipped-byte spot checks against the v5 package segments in
  `~/workspace/airreps/ns-scratch/up-v5/` (seg1 = CM4 app segment).
- Daemon cross-validation (NX v2 daemon,
  `~/workspace/airreps/nx-wt/decomp/tools/ae2run/target-v2/release/ae2run`):
  control `fn_diff_test.py 0x0834615c --corpora a` →
  `0x0834615c IDENTICAL [a:35]` — exactly the required control
  (`control-fndt.json`). No iv4-wt binary was used.
- CFG block counts are my own Capstone CFG (leaders = entry, branch
  targets, post-branch fallthroughs): 438 blocks / 4,060 stock bytes
  over the 50 records. TBB records' counts include table-byte
  pseudo-blocks; the gate's own CFG counts differ (§4).

## 2. Why the gate cannot see the main class

`decomp/tools/ae2run/src/runner.rs` (code hook): any PC that arrives at
an address in the function's modelled **callee set** — whether reached
by `bl` or by a tail `b.w` — is abstracted: the call model (if any) is
applied and PC is set to LR, i.e. the callee body never executes and
the run continues as if it had returned. Consequences:

- A tail-branch to a census-listed callee is indistinguishable from a
  call in both legs, so stock and candidate agree even when the
  candidate omits the call entirely (the modelled return value comes
  from the same abstraction in both legs).
- Tail targets the census never listed as calls (e.g. 0x081f8a20's
  eight handlers — census `calls=[]`) and continuation blocks inside
  another function (0x081d9e5c) are outside the modelled world
  entirely.
- NS's fresh fn_diff therefore reads IDENTICAL for all 22 affected
  records. That is consistent with everything below; it does not
  contradict it.

Also relevant: 0x08267e20 (target of F7/F9/F10) is the firmware's
error-report handler: if an internal check fails it does `cpsid i`,
sets a crash record (tag, file, line) and spins forever; if the check
passes it tail-calls a formatter at 0x0826774c and returns that
call's result. A port that "returns tag+0x40" instead diverges in
both branches: stock either never returns, or returns the
formatter's result after real work.

## 3. Findings (all demonstrated from disassembly + sources)

Each finding: input/state → stock behaviour → port behaviour.
"Port" = the Rust port; the C twin does the same thing in every case
(the port is faithful to the C).

### F1 — 0x081d1738: switch arms for a0 ∈ {0..6, 10, 11} drop a tail call; return value also wrong
Stock: `tbb` switch on a0 (table at 0x081d1742, base 0x081d1742,
entries verified byte by byte). Arms a0=0..6 set r0=a0, r1=1 and end
`b 0x081d1752` → `mov r2, r0; mov r0, r1; mov r1, r2` → `b.w 0x081d1608`.
a0=10, 11 reach the same tail (11 via the `movs r0,#0xb` block at
0x081d177c). 0x081d1608 is a real function (push {r4,lr}, own switch,
`strh r6,[r7,#0xa]`, calls 0x081d1588) whose exits return constants
(0x10c, 0x604, 0x11c, 0x18c, …), not a0. Arms a0 ∈ {7,8,9} branch to
`bx lr` (return a0) and a0>11 returns a0 — those paths match.
Port/C: `return a0` on every path.
Divergence: for a0 ∈ {0..6,10,11} the port drops the 0x081d1608 call,
all its side effects, and returns a0 instead of its result.
Shipped span is 6 bytes (v5 bytes verified): the stock body stays in
the image but is unreachable from the entry.
Census `calls` for this record is empty — the tail was never listed.

### F2 — 0x081d7508: unconditional tail call dropped on every path
Stock: after computing `w = (a0&0xffff) | (a1<<16)`, unconditional
`movs r0,#0x21; mov r2, w; movs r1,#0; mov r3, r2; b.w 0x081d9428`.
0x081d9428 is a real function (push.w of 12 registers, calls
0x081d6c00, compares, globals; exits at 0x081d950a/0x081d96d8).
Port/C: `return 0x21`.
Divergence: the call and everything it does never happen.

### F3 — 0x081d9e5c: the "record" is an internal block, not a function; the port returns from the enclosing function
Stock bytes at 0x081d9e5c are a 12-byte block inside a larger
enclosing function (the census's 516-byte span is that function's
body): `cmp r0,#1; ite eq; moveq r0,#4; movne r0,#-1; b 0x081d9dde`.
0x081d9dde is not an epilogue: it is a mid-function dispatch block
that uses the enclosing function's r5 (struct pointer) and r4
(running index), loops back to 0x081d9d16, and eventually dispatches
a handler with `blx r3` at 0x081d9f5a with r0 = this block's code.
The block is reached only from inside the enclosing function:
`beq 0x081d9e5c` at 0x081d9e22 (field code 0x306) and 0x081d9e94
(field code 0x706); word references 0x081d9e5d sit in the enclosing
function's literal pools (0x081d9d94, 0x081d9dbc). `caller_count=0`.
Port/C: a standalone function `return (a0==1) ? 4 : -1` (shipped:
push {r7,lr} … pop {r7,pc}, bytes verified in v5).
Divergence: on either real entry path, stock continues into the
dispatch (handler runs, enclosing epilogue at 0x081d9d16 restores
r4–r8 and the frame); the port returns to the enclosing function's
caller immediately, skipping the dispatch and the epilogue.

### F4 — 0x081d9e5c: the 16-byte placed span overwrites a live neighbouring block
The port's span is 16 bytes (0x081d9e5c..0x081d9e6c) but the stock
block is 12 bytes. Bytes 0x081d9e68..0x081d9e6c in stock are
`movw r3,#0x8041`, the head of the enclosing function's next
dispatch block — a live branch target (`bhi.w 0x081d9e68` at
0x081d9d4c). In v5 those bytes are the port's `movs r0,#4; pop {r7,pc}`
(verified: v5 span bytes `80b56f4601284ff0ff3008bf042080bd`).
Divergence: any enclosing-function flow that branches to 0x081d9e68
executes corrupted code in v5 even when the F3 path is never taken.

### F5 — 0x081dbf6c: one path drops a tail call that sets a flag bit
Stock: when `flag_byte & 1` and the loaded value byte == 0:
`mov r0, ctx; b.w 0x081dbaa0`. 0x081dbaa0 is a real leaf: if its
argument is 0 it does `word[base+0x4c] |= 0x100000`, stores it back,
returns 0.
Port/C: `return 0` without the call.
Divergence: the 0x100000 flag-bit store never happens on that path.
All other paths verified clean.

### F6 — 0x081dec34: a0 ∈ {0,1,2} drops a tail call that sets a global bit
Stock: for a0 ∈ {0,1,2} the paths end `b.w 0x081de118`, a
mid-function block that does `word[glob+0x74] |= 1` (global from the
literal pool) and continues `b.w 0x081de0a4`, a real function
(push, calls 0x0830a0c0).
Port/C: `return w0`.
Divergence: the bit-set store and the whole 0x081de0a4 body are
skipped. The a0 ∉ {0,1,2} path is clean.

### F7 — 0x081df6e0: both exits drop tail calls
Stock: in-range (a1 ≤ a0 as signed, a2 in table): `b.w 0x081df604`
with (a0, a1, a2, a0) — a real bitfield-table function (push, loops
over table entries). Out-of-range: `b.w 0x08267e20` (the §2 error
handler) with the tag in r0.
Port/C: in-range `return a0`; out-of-range `return tag + 0x40`.
Divergence: both callees dropped; on the error path stock either
hangs with a crash record or returns the formatter's result — never
tag+0x40.

### F8 — 0x081e31bc: unconditional tail call through a veneer to a ROM function dropped
Stock: computes a field value, then `b.w 0x0830a170` with
(r0=a0, r1=new_field). 0x0830a170 is a veneer (push {r0}; ldr
target; bx ip) to literal target 0x04002ec5 — a ROM function.
Port/C: `return a0`.
Divergence: the ROM call never happens, on every path.

### F9 — 0x081e4da8: success path drops the error-handler tail
Stock: if the inner callee returns nonzero, `b.w 0x08267e20` with
r2 = 0x3d8 or 0x3dd (two line-number variants).
Port/C: `return tag + 0x40`.
Divergence: per §2 — stock never returns tag+0x40 on this path.

### F10 — 0x081e61a8: success path drops the error-handler tail
Same shape as F9: callee-nonzero path ends `b.w 0x08267e20`
(r2 = 0x21a). Port returns 0x0601B4BE + 0x36. Same divergence.

### F11 — 0x081f4838: tail call that registers a handler dropped (return value coincidentally right)
Stock: unconditional `b.w 0x081ebdfc` with (r0=0xd, r1=handler).
0x081ebdfc verified: since 0xd ≤ 0xf it stores r1 into
`table[0xd]` and returns 0xd.
Port/C: `return 0xd`.
Divergence: return value matches; the handler-table registration
store never happens.

### F12 — 0x081f2e9c: success path drops a tail call and substitutes the return value
Stock: on allocation success, `b.w 0x081ecd40` with the new pointer
— a real function (push, log call, calls 0x081ed06a, compares); its
result is the function's return.
Port/C: `return v` (the allocation pointer).
Divergence: the 0x081ecd40 processing and its return value are
replaced by the raw pointer.

### F13 — 0x081f41bc: both accept paths drop tail calls to the real processors
Stock: header 0x210 → `b.w 0x081f4050`; header 0x211 →
`b.w 0x081f3ff8`, both with (a0, a2). Both targets are substantial
real functions (push.w of 8 registers, call 0x081f424a, read record
fields).
Port/C: `return a0` for both.
Divergence: all record processing for the two accepted header
values is skipped. (Census `calls` does not list either target.)

### F14 — 0x081f8a20: dispatcher drops 7 of its 8 handler dispatches
Stock: `tbb` switch on d ∈ [0,8] (table at 0x081f8a34, entries
verified: d=0→0x081f8a7e, 1→0x081f8a3e, 2→0x081f8a46, 3→0x081f8a4e,
4→0x081f8a56, 5→0x081f8a5e, 6→0x081f8a66, 7→0x081f8a6e,
8→0x081f8a76). d=0 is a log call (`bl 0x08267e20`) + return 0 —
the port keeps this one. d=1..8 are `pop; b.w` tails to real
handlers 0x081f85e8, 0x081f8688, 0x081f8778, 0x081f88c0,
0x081f8926, 0x081f8978, 0x081f89ba, 0x081f89de with (a0, a2, a2, d);
the first two verified substantial (push.w 8 registers, calls,
stores).
Port/C: `return a0` for all d ∈ 1..8.
Divergence: seven handler dispatches (d=1..7) and the eighth
(d=8) never run. Census `calls=[]` — the census missed every tail.

### F15 — 0x0820fc80: indirect tail call through a function pointer dropped
Stock: when descriptor byte 14 bit1 is clear: loads r3 = word at
[v+16] (a function pointer), sets (r0=4, r1=v, r2=a1, r3=ptr-copy in
r3 slot via the pointer itself) and ends `bx r3`. If v == 0 the same
path is taken with v=0 (stock then branches through whatever the
pointer slot at 0x10 holds).
Port/C: loads the word at [v+16] into a dead local and `return 4`.
Divergence: the pointed-to function never runs; its return value
is replaced by 4.

### F16 — 0x082131d4: match path drops a tail call that clears the matched entry
Stock: on a table match, `b.w 0x0820e48e` = `b.w 0x082665c0` with
(entry, 0, 0x18, entry+0x18). 0x082665c0 is the same clear routine
used as (dst, 0, len) by 0x081f7074 and 0x08210a60; it clears the
0x18-byte entry and (memset-shaped) returns its first argument.
Port/C: `return entry`.
Divergence: return value matches; the 0x18-byte clear of the
matched table entry never happens — the entry stays live.

### F17 — 0x08226c14: the port reads the caller's 5th argument from its own uninitialised frame
Stock: after `push {r4,r5,r6,r7,lr}; sub sp,#0x68`, it executes
`ldr r3, [sp, #0x78]` — entry sp + 0 — i.e. the caller's first
**stack argument** (5th AAPCS argument). It stores that word in the
descriptor at +928 and passes it as r3 to 0x08226b20.
The sole caller proves the argument is real: thunk 0x8235bd4 is
`push {r0,r1,r4,lr}; ldr r4,[sp,#0x10]; str r4,[sp]; bl 0x08226c14`
— it explicitly forwards its own stack word into the callee's
stack-argument slot.
Port/C: a 4-argument function that reads `frame[1024]` — a word in
the upper half of its own 2048-byte frame array, which nothing in
the port writes. In the port's own stack layout that address is not
the caller's stack slot.
Divergence: descriptor field +928 and the r3 argument to
0x08226b20 carry whatever the port's frame happens to contain
instead of the forwarded caller value. The gate cannot catch this:
its frame model seeds the slot identically in both legs.

### F18 — 0x0823ca1c: a tail call was misread as a return constant
Stock: v != 0 path ends `b.w 0x08309260` (log) with literals loaded
from the pool (verified): r0 = 0x08339238, r1 = 0x0609D290, r2 = 0,
r3 = 1. The function's return is the log call's result.
Port/C: `return 0x08339238` — the tail call's first argument
constant, with no call.
Divergence: no log call happens, and the returned value is a code
address instead of the callee's result. (v == 0 path returns 0 in
both — clean.)

### F19 — 0x08240a0c: both early-return paths drop a tail call
Stock: if the first callee returns nonzero, or the second does,
the path ends `b.w 0x082409c8` with (result, a1, a2, a3).
0x082409c8 is a real function (calls 0x081d6ed4, 0x08240914,
0x081df490, 0x08308fc0, stores a byte).
Port/C: `return result` directly on both paths.
Divergence: the 0x082409c8 finalisation never runs.

### F20 — 0x08245604: final tail call dropped on every path
Stock: unconditional `b.w 0x08244bec` with (0, 1, a1, 0);
0x08244bec is a real function.
Port/C: `return 0`.
Divergence: the callee and its side effects never happen.

### F21 — 0x0823cce8: three paths drop tail calls
Stock: v == 3 → `b.w 0x0823c9b4` with (3, 5); v == 5 → stores 7 at
state+32, then `b.w 0x0823c9b4` with (5, 0x14). 0x0823c9b4 is real:
it stores r1 at a state block +0x23, logs, calls 0x08309850 /
0x08309ec0. v == 0x14 → after the (kept) `bl 0x0823cc20`, tail
`b.w 0x0823cc90` (real function) whose result is the return.
Port/C: returns 3, 5, and the 0x0823cc20 result respectively.
Divergence: the state-byte store at +0x23, the log calls, and the
0x0823cc90 body are all skipped. (The default path's tail to
0x08309260 is kept in the port as a call — clean.)

### F22 — 0x08254a7c: a tail call was misread as a return constant (v == 0 path)
Stock: v == 0 path ends `b.w 0x08309e10` (log) with pool literals
(verified): r0 = 0x08339008, r1 = 0x060AFBDD, r2 = 0, r3 = 0; the
return is the callee's result.
Port/C: `return 0x08339008` with no call.
Divergence: same shape as F18. The v != 0 path is clean.

### F23 — 0x08222f38: claim path drops an indirect tail call
Stock: the claim path loads ip = word at [node+0x24] (a function
pointer) and ends `bx ip` with (r0 = sign-extended type byte,
r1 = 1, r2 = 0x81, r3 = 0); the call's result is the return value.
Port/C: `return type_byte`.
Divergence: the pointed-to function never runs and its return
value is replaced by the type byte.

## 4. Suspicions (not demonstrated; what would settle each)

- **S1 (0x0823cce8, one argument on one path):** the port passes
  `u` (the 0x081d0f02 result) as r1 to `ext_081d0efe`. In stock,
  r1 at that call site still holds 0x0609D4FC (loaded for the
  preceding log call) unless the callee chain rewrites it.
  0x081d0f02 is itself a thunk (`b.w 0x081d341c`), so the question
  is 0x081d341c's exit r1. Settle by: disassembling/tracing
  0x081d341c's exit register state.
- **S2 (class-level, affects C and Rust identically):** several
  ports inherit the C twins' gen_band register-flow assumption
  that caller-saved registers keep tracked values across a `bl`
  (e.g. 0x081e05d8's c1/c2/c3 across `bl 0x08309260`; 0x08248088's
  argument build across `bl 0x08309ea0`). Stock makes the same
  assumption about the real callees, so this is not a port-vs-C
  divergence; whether the real callees preserve those registers
  is a stock-level property outside this scope. Settle by:
  per-callee exit-register audit of 0x08309260 / 0x08309ea0.
- **S3 (0x082476bc, discipline only):** the Rust port reads the
  source table with plain reads where the C twin uses volatile
  reads. The table is RAM (0x1423AD10), not MMIO; no observable
  difference is expected. Noted for completeness.

## 5. Clean records (28)

Reviewed line by line; no divergence found:
0x081cb26c, 0x081cc090 (tbb table decoded: cases map exactly to
(a0&1, a0>>1) for a0 = 0..5), 0x081cf78c, 0x081d7228 (the
read-before-OR of the flag word is preserved in the port),
0x081dbc1c, 0x081e05d8 (S2 caveat only), 0x081e3044, 0x081ed070
(the port's `value & 3` restatement verified against the stock
branch tree), 0x081f2210, 0x081f7074, 0x081fc234, 0x08206cd0,
0x082097c8, 0x08210a60, 0x082110e0 (all eight callee argument
flows verified register by register), 0x08217578, 0x08218c38,
0x08219bf4, 0x08220c20, 0x08233574, 0x082383c8, 0x0823abf4
(the 0xFF-as-key match case is handled equivalently),
0x0823d668, 0x082476bc (S3 note only), 0x08248088, 0x0824b16c,
0x082511b4, 0x08251f08.

Entry-state: no clean or finding record's head block reads
callee-saved r4–r11 live-in at entry (linear scan of every stock
disassembly); the only entry-state defect in the set is F3/F17.
Frame-geometry: several records use the gate's 2048-byte frame
model; only 0x08226c14 (F17) reads outside its own written frame.

## 6. Coverage account

Denominators: my Capstone CFG = 438 blocks total over the 50
records (per-record counts in `nx-r1.csv`). The gate's own CFG
counts are a different accounting (e.g. 0x081cb26c: gate 6 blocks,
audit CFG 9 blocks) and the two cannot be reconciled block by
block from the surviving artefacts.

- 17 records have a block-coverage figure in the ledger proof text
  (via the NS table): all read full coverage of the gate CFG —
  6/6, 1/1, 3/3, 5/5, 4/4, 7/7, 10/10, 8/8, 3/3, 6/6 (×3), 5/5,
  4/4, 1/1 — total 84/84 gate blocks. For these, the honest
  uncovered statement is: none per the gate CFG; the mapping from
  gate blocks to audit-CFG address ranges was not recorded.
- 33 records have **no** block-coverage figure in any artefact
  ("not-in-ledger-proof-text"). For those the strongest honest
  statement is the comparable-case evidence from NS's fresh
  fn_diff: corpus (a) 12–114 comparable cases per record, corpus
  (b) 31–142, 0 divergent in both, corpus (c) untestable (record
  absent from the harvest) for nearly all 50. Per-block coverage
  for these 33 cannot be derived and is not claimed.
- Structural caveat that dominates both groups: the gate's span
  model ends at the record boundary. Every finding above lives in
  code the gate treats as an abstracted callee arrival or never
  models at all (§2), so "full block coverage" of a record's own
  span says nothing about the dropped callees' blocks. The
  uncovered-by-construction set is: the bodies of 0x081d1608,
  0x081d9428, 0x081dbaa0, 0x081de118→0x081de0a4, 0x081df604,
  0x08267e20/0x0826774c, the ROM target 0x04002ec4, 0x081ebdfc,
  0x081ecd40, 0x081f4050, 0x081f3ff8, the eight 0x081f8a20
  handlers, the two indirect-call targets (0x0820fc80, 0x08222f38),
  0x082665c0 (via 0x0820e48e), 0x0823c9b4, 0x0823cc90, 0x082409c8,
  0x08244bec, the log callees of F18/F22, and 0x081d9e5c's
  enclosing-function continuation 0x081d9dde..0x081d9f5a.

## 7. RAM-copy execution

None of the 50 records executes from a RAM copy, as far as static
evidence can show: a segment-wide scan for aligned
(source, destination, length) copy descriptors with an SRAM
destination (0x20000000–0x24000000) found **0 hits in the whole
segment**, and every call/branch target of every record is a flash
VMA. LZ's harvester absence (corpus (c) "record absent") is the
known blind spot and is recorded as such in the CSV; it is not
evidence of RAM execution for any of these records. F3 is the
inverse case: a record whose *neighbours* are live code inside
another function.

## 8. Artefacts

- `nx-r1.csv` — per-record account (blocks, gate coverage,
  uncovered, entry-state notes, RAM-copy, verdict, finding ref).
- `dossiers/<addr>.txt` — stock disassembly + CFG blocks + census
  and ledger context per record; `cfg-summary.json`.
- `ctwins/<addr>.c` — recovered C twin sources; `meta.json` —
  NS-table row + ledger proof excerpt per record.
- `pack1.txt`..`pack5.txt` — combined review packs (stock + C +
  Rust) used for the line review.
- `control-fndt.json` — daemon control run (§1).
- `gen_dossiers.py`, `disasm_at.py`, `build_csv.py` — generators.
