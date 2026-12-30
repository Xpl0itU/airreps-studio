# RESULTS-NX-R4 — line-level semantic review of the 40 records JV3 newly placed in the v6 candidate

Scope C(i) of Task NX (the maintainer's exhaustive-audit order of
2026-12-30 06:31). Population: the 40 records in JV3's
`placed-set-2.json` (branch `jv3`) that were not in v5's placed set.
Audit only; nothing was fixed. Every defect below is reported with
reproducing evidence.

## Method

Per record: fresh Capstone disassembly of the stock record from the
unpacked stock image (`decomp/cwork/nx/r4/stock-unpacked.raw`, CM4 app
segment base 0x081CA000, via the chain's `decomp/tools/fota_pack.py`
model bounds — same extraction as the R2 shard), read against (a) the
Rust port source named in JV3's `on-report-2.json` (all 40 placed at
config **gcc13@-Os**; all 40 sources verified byte-identical between
origin/main `ad6b6806a`, this worktree's base, and the `jv3` generation
tree) and (b) the C twin source of record (`decomp/src/app/…`, or git
history where the twin was removed at port landing). PC-relative
literal values were taken from the bytes (`literals.json`), never
eyeballed. Every exit tail call was followed: the target was
disassembled before any finding was called. JV3's presence/gate
reproduction was not repeated. No executions were needed, so the NX v2
daemon was not used (its binary was md5-verified present,
51ad2e04…; the control check was not run, as in R3). Per-record rows:
`nx-r4-per-record.csv` in this directory; disassemblies: `disasm/`;
CFG counts: `cfg.json`; placement data: `placement.json`; gate proof
extracts: `gate-proof.json`.

## Headline

- **12 of 40 records carry at least one demonstrated semantic
  divergence (12 findings, F1–F12).**
- 12 records are clean of findings but carry a recorded suspicion
  (S1–S4; S3 is R3's class V, dropped stack varargs).
- 16 records are clean: no divergence found, stated plainly per
  record in the CSV.
- Dominant class, as in R1–R3: a stock exit **tail call** (`pop {…,lr};
  b.w` / plain `b.w` / veneer `bx r12`) rendered in the C twin as a
  plain return, dropping the callee; the Rust ports transcribed the
  C, so the omissions carried over. In every such case the C twin
  shares the defect (spot-checked per finding below). The gate could
  not see it: fn_diff stubs callees and treats any arrival at a
  modelled callee address identically, so the dropped callee's side
  effects (and, in F3/F5/F11, its return value) are invisible.
- Counter-calibration: 0x0828b2fc's entry tail-branches to a pure
  constant loader (0x0828CA10: `ldr r0,[pc]; bx lr`, word
  0x0832DC34); its port returns that constant and is **correct** —
  recorded clean.

## Findings (demonstrated: stock behaviour vs port behaviour, with evidence)

### The dropped-tail-call class

For each: stock ends the named path with a tail branch to TARGET after
setting argument registers; the C twin and the Rust port instead
return a value directly and never call TARGET. Stock's return value
on that path is TARGET's return value, and TARGET's side effects
happen; the port's do neither. Disasm addresses are the branch sites.

- **F1 — 0x081cc2ac**: the TBB dispatch on the class returned by
  ext_081cc254 (table decoded from the bytes at 0x81CC2CC: classes
  0–8 → 0x81CC33A, 0x81CC2F0, 0x81CC2DA, 0x81CC2FA, 0x81CC33A,
  0x81CC304, 0x81CC320, 0x81CC316, 0x81CC2E6). Classes 0 and 4 return
  the class directly in both. Every other class tail-calls a real
  function with r0 = index: class 1 → 0x081CB510 at 0x81CC2F6, class 2
  → 0x081CB310(index, 1) at 0x81CC2E2, class 3 → 0x081CB558 at
  0x81CC300, class 5 → (after the correctly modelled bl
  ext_081CB3E8) 0x081CBCA4 at 0x81CC312, class 6 → 0x081CB5B0 at
  0x81CC326, class 7 → 0x081CB598 at 0x81CC31C, class 8 → 0x081CB580
  at 0x81CC2EC. The >8 path tail-calls 0x08267E20(0x06000D25,
  0x06000CEB, 0x9A) at 0x81CC336. All eight targets were disassembled:
  each is a real function (table lookups, calls, an indirect `bx r2`
  dispatch in 0x081CB580) — none is a constant loader. The port
  returns `index` for classes 1,2,3,5,6,7,8 and the constant
  0x06000D25 for >8, calling none of them. Reproduction: any input
  with a0 ∉ {5,6} and table entry classifying to 1 (e.g. class 1):
  stock runs 0x081CB510(index) and returns its result; the port
  returns index immediately.
- **F2 — 0x081cf064**: the entire record is one unconditional tail
  branch, `b.w 0x081CEF64` at 0x081CF064 (census size 4; JV3 placed
  span 4). The target is a large real function (push of ten
  registers, calls 0x081CEF2C, table loads — disassembled). Stock
  forwards all four arguments to it and returns its result; the port
  (and the C twin, whose body is literally `return r0;`) returns a0
  untouched. Reproduction: every input diverges.
- **F3 — 0x081d014c**: after storing byte 1 at 0x14209798, stock sets
  r0 = 0x060032DC + 0x38, r1 = 0x060032DC, r2 = 0x52 and tail-calls
  the log function 0x08267E20 at 0x081D015A (`b.w`). 0x08267E20 is a
  real function (calls 0x081E4F7A, conditionally tail-calls
  0x0826774C — disassembled). The port stores the byte and returns
  0x06003314 — the log function's first **argument**, presented as
  its return value (same shape as R3's F19). Reproduction: every
  input; stock's return is 0x08267E20's result and its side effects
  (a log record) occur; the port's do neither.
- **F4 — 0x081e4fa0**: on the nonzero-result path, stock pops,
  loads r0 = 0x0830E56A and tail-calls 0x0826774C at 0x081E4FB4
  (`b.w`), with r1 = 0, r2 = a2, r3 = 0x14206EA8 left in place.
  0x0826774C is a real log formatter (0x128-byte frame, calls
  0x08306C60 — disassembled). The port returns 0x0830E56A directly.
  Reproduction: any state where *(0x14206EA8) makes the send callee
  0x08309870 return nonzero. (Cross-reference F11: in the v6
  candidate the send callee itself is the broken veneer port, so
  this path's trigger rate in the candidate is also wrong.)
- **F5 — 0x0825d514**: stock stores 1 at 0x1423B384, sets
  r0 = 0x08339008, r1 = 0x060B906F, r2 = 0 and tail-calls the log
  thunk 0x08309260 at 0x0825D520 (`b.w`). The thunk is the standard
  veneer form (`push {r0}; ldr r0,[pc,#8]; mov ip,r0; pop {r0}; bx
  ip`) to RAM function 0x040039C5. The port stores the word and
  returns 0x08339008 — again the callee's first argument as its
  return value. Reproduction: every input.
- **F6 — 0x0825e02c**: after the (correctly modelled) bl
  ext_0825D514, stock restores its frame and tail-calls 0x0825DC38
  at 0x0825E04C (`b.w`). 0x0825DC38 is a real function (in this same
  population, reviewed clean as a record: it calls ext_08225ED0 and
  stores one of two FP patterns at 0x1423B388). The port returns
  ext_0825D514's result and never calls it. Reproduction: every
  input; stock additionally runs 0x0825DC38 with r0 =
  ext_0825D514's result.
- **F7 — 0x0828b0ec**: after the log call, stock re-reads the byte at
  a0+0x58: value 1–3 → pop, `b.w 0x08285ACC` at 0x0828B11E; value
  >3 → pop, `b.w 0x08285CD8` at 0x0828B114; both with r0 = a0. Both
  targets disassembled: real functions (0x08285ACC walks the channel
  at [a0+0x10] and calls 0x081FC7FC; 0x08285CD8 calls 0x08286F48 and
  writes a0+0x1A). The port returns a0 for every nonzero byte and
  calls neither. The C twin's own tail (`if (r3 == 0) goto …`
  onwards) folds the two branches into the same return. Reproduction:
  channel with byte[a0+0x58] = 2 (stock runs 0x08285ACC) or = 4
  (stock runs 0x08285CD8).
- **F8 — 0x0828be94**: nonzero-channel path: stock sets
  r0 = 8, r1 = a0, r2 = 0x0832DAFB, r3 = 0x144, pops and tail-calls
  0x0828298C at 0x0828BEBE. The target is a real function: it indexes
  a channel table by r0, decrements the refcount word at
  [entry+0x58], and walks r1's list (disassembled). The port returns
  8 without the call; the port's own header admits the omission
  ("The stock tail call to 0x0828298C is not modelled by the C
  source of record and is not ported"). Reproduction: any a0 != 0 —
  stock decrements the channel refcount; the port leaves it.
- **F9 — 0x0828d7dc**: same target, same shape: nonzero-node path
  sets r0 = 7, r1 = a0, r2 = 0x0832DDF0, r3 = 0x5F and tail-calls
  0x0828298C at 0x0828D7FA. The port returns 7 without the call (its
  header admits the same omission). Reproduction: any a0 != 0.
- **F10 — 0x0828f5a4**: after the four (correctly modelled) field
  stores, stock sets r1 = 1, r2 = 0 and tail-branches to 0x0828F420
  at 0x0828F5B6 (`b.w`), r0 = a0. The target is a real function
  (pushes registers, calls 0x0827A0C8, branches on r1 ∈ {7,9} —
  disassembled), and stock's return is its result. The port returns
  a0. Reproduction: every input.
- **F11 — 0x08309870**: the record is a RAM veneer, not a function
  body: `push {r0}; ldr r0,[pc,#8]; mov ip,r0; pop {r0}; bx ip`
  with literal 0x14201E25 — it transfers control, all four arguments
  unchanged, to the RAM-resident ccni_send at 0x14201E25 and returns
  whatever it returns. The port returns a0 and never transfers; the
  port header states the C model ("returning its first argument…
  the veneer's transfer target … has no effect the candidate
  observes"). Reproduction: every call. Blast radius beyond this
  record: this address is the send callee bound as ext_08309870 by
  other ports (e.g. 0x081e4fa0, F4), so in the v6 candidate every
  such call lands on the return-a0 port instead of the RAM
  function.

### The mis-tracked register leftover

- **F12 — 0x082de19c** (the NB-S3 optimisation keep): the second
  register-block fill loop leaves r1 = byte at 0xB0010190+3 (last
  fill load, 0x82DE1DC) and loads r2 = byte at 0xB0010190+4
  (0x82DE1E0); no instruction writes r1 between there and the
  `bl 0x08308BD0` at 0x82DE1FA, whose arguments are therefore
  (byte[obtained], byte[BLK2+3], byte[BLK2+4], byte[end+1]) — r3 is
  reloaded at 0x82DE1F2 with byte[end+1], which the port has right.
  The port calls ext_08308bd0(read_u8(obtained), byte[BLK2+4],
  byte[BLK2+4], byte[end+1]): argument 1 is the wrong byte. The IJ4
  C twin shares the defect (it names the BLK2+4 byte `b4` and passes
  `ext_08308bd0(byte(u), b4, b4, b1)`; the twin was removed at port
  landing, read from git history at IJ4 checkpoint dacd3f16e).
  Reproduction: flag byte at 0x04025B98+224 == 0 and BLK2 bytes
  +3 != +4 (e.g. +3 = 0xAA, +4 = 0xBB): stock passes arg1 = 0xAA,
  the port passes 0xBB. Whether the RAM-thunk callee consumes arg1
  cannot be read from the flash image; the call-boundary divergence
  is unconditional.

## Suspicions (not demonstrated; settling test named for each)

- **S1 — 0x082111b0, tail-call r2.** Stock sets r2 = 0 for the log
  call (bl 0x08309260) and tail-calls 0x08211158(1, a1, r2, a3)
  immediately after; r2 at the tail is whatever the log callee left
  in it (caller-saved, RAM-resident target). The port passes the
  original a2. Settling test: fn_diff on the NX v2 daemon with a
  0x08309260 model that clobbers r2 with a sentinel; compare r2 at
  0x08211158 entry, stock vs port.
- **S2 — 0x08288f1c, ext_083063e4 r2.** Same shape: r2 (the length
  halfword) is set before bl 0x081FC270 and read by no instruction
  before the bl 0x083063E4; stock's r2 there is the first callee's
  leftover, the port passes the pre-call length. Settling test as
  S1, with a clobbering 0x081FC270 model.
- **S3 — class V (R3's naming): dropped stack varargs.** Stock
  builds deliberate stack argument slots (values loaded only for
  the stores) that the ports' 4-argument ext declarations cannot
  express: 0x08239030 → ext_0830A160 slots (7, 0x14235D68);
  0x0825e02c → ext_08309920 slot (0x0825E019, a code pointer);
  0x0828b0ec → ext_081FC2E4 slot (byte at a0+0x58); 0x0828d724 →
  ext_081FC310 slots (0x2C, 0x94, 0xA0) and (a1, block);
  0x0828d8c8 → ext_081FC310 slot (a2); 0x0828e2e8 → ext_081FC2E4
  slot (byte at 0x14241901); 0x0828f2d0 → ext_081FC310 slot (byte
  at a0+137); 0x082fbd28 → ext_08235900 slots (reg_b&1, reg_b
  bit 1) and (stored^1, byte at a0+3), ext_08235958 slot (flag_b).
  The flash-resident callees 0x081FC2E4 / 0x081FC310 / 0x08235900 /
  0x08235958 are varargs forwarders of one family (disassembled:
  each loads the caller's arg5 slot and passes a pointer to the
  remaining slots through thunk 0x08309560 to a handler table in
  RAM at 0x040243C0), and 0x0830A160 / 0x08309920 are thunks to RAM
  functions — so whether any slot is consumed is decided by
  runtime-registered code the flash image cannot show, exactly as
  in R3's class V. Kept as suspicion, per R3's precedent. Settling
  test: fn_diff with the forwarder chain modelled end-to-end and a
  handler that records the forwarded slots.
- **S4 — leftover-register argument tracking (low).** Several ports
  pass a plausible pre-call value for a register that stock leaves
  as a previous callee's leftover: 0x0828bc80 (arg4 of ext_0828380C
  and ext_0828BC5C: stock r3 = post-log-call leftover; port passes
  block), 0x0828d724 (arg4 of ext_082665C0), 0x0828e4fc (arg4 of
  the second ext_08309DE0), 0x082adf1c (arg3 tracking into the
  second log call, the report call and the tail call), 0x08295d64
  (args of the lock-exit ext_082832EC after the fail log call;
  port passes zeros). In each case the named callees are
  conventional-arity functions whose extra register is not an
  argument, and stock's value is indeterminate; recorded so the
  pattern is on the record, not as a divergence claim. Settling
  test as S1, per callee.

## Coverage summary

- Population: 40 records (JV3 newly placed; all gcc13@-Os).
  Findings: 12 records (F1–F12, 12 findings). Suspicion-only: 12
  records. Clean: 16 records.
- Block accounting per record is in the CSV: ledger proof text
  gives full block coverage for all 40 (blocks N/N, comparable-case
  counts 28–143, 0 failures each); this review's own CFG counts
  differ from the ledger's by call-fallthrough splits (e.g.
  0x081cc2ac: ledger 14/14, this CFG 17) — the same accounting gap
  R2/R3 recorded. No artefact records per-block addresses, so
  uncovered_blocks states that honestly for every record rather
  than naming ranges.
- Extent caveats: 0x0828b2fc's census extent (5912 B) is a cluster
  span; only its 4 B entry was placed and reviewed (JV3
  audited_span 4). Six records were placed under JV3 TRUNCATE
  (0x081cc874, 0x081cc9d4, 0x081cf064, 0x0820f2dc, 0x08288f1c,
  0x0828d724) and four as short sections (0x081cc2ac, 0x081cc568,
  0x081cd3d0, 0x0828b0ec, 0x08309870 — 0x0828b2fc in both lists);
  the review covered the full stock record in every case, not just
  the placed span.
- RAM-copy: no record in this population has census/ledger evidence
  of RAM-copy execution; 0x08309870 is itself a veneer *to* RAM
  (F11). The population-wide harvest absence does not settle
  RAM-copy execution for any record, as in R3.

## Clean list (16)

0x081cb184 (strlen loop, exact), 0x081cc23c (literal-selected store,
literals verified 0x00010801 / 0x01000801), 0x081cc358 (20 zero
stores, offsets and order exact), 0x081cc494 (NVIC pending test,
literal 0xE000E100 verified), 0x081cc568 (bit-set dispatch, all five
arms and both rejects exact), 0x081cc874 (table walk; indirect
handler call args exact), 0x081cc9d4 (two-bit test, all three mask
regions exact), 0x081ccc48, 0x081cd3d0 (double-read RMW, exact),
0x081ce3d8 (log call args and all four MMIO or-stores exact),
0x081cee8c (pair-product loop, cursor arithmetic exact),
0x081cef2c (including the signed-negative early return skipping the
final store, as in stock), 0x0820f2dc (allocator + assert callee
args, five table literals verified from the bytes),
0x0825dc38 (FP pattern select, word-equivalent store),
0x0828b2fc (constant-loader tail target — the counter-calibration
case), 0x0828f16c.
