# NX-R3 interim notes (records 101-150 of placed-addrs.txt)

## FINDING F1 — 0x082cab84 (append_two_trailer_bytes)
Stock tail-calls 0x082D11A0(buf, 1, e1, e2) after the 0x082CAB0C call:
disasm 0x082CABA2 mov r0,r4 / movs r1,#1 / pop {r4,lr} / b.w 0x82d11a0.
Ledger calls for the record = [0x082CAB0C, 0x082D11A0]. C twin
(cwork/lb/csrc/append_two_trailer_bytes__082cab84.c) and the Rust port both
omit the tail call and return buf directly. Callee 0x082D11A0 is a real
function (push {r4,r5,r6,lr}; branches on arg1, reads [buf], [buf+0x10]).
Gate blind spot: callee stubbed in fn_diff; stub return coincides.

## FINDING F2 — 0x082cacec (state_byte_transition), state-1 path
Stock stores r4 (=state=1) at [sp] before bl 0x082D31C8 (0x082CAD18 str r4,[sp]).
Callee 0x082D31C8 push.w is 32 bytes and it reads ldrb r1,[sp,#0x20] at
0x082D323E = caller's [sp] = 5th stack arg, and stores that byte at
[object+0x19] (0x082D3242 strb r1,[r4,#0x19]). Rust port declares
ext_082d31c8 with 4 args only; the 5th stack byte is uncontrolled port-frame
content, not 1. Other callees of this record (0x082D32DC, 0x08267DD4) read
no stack args (checked full census bodies for sp-based loads).

## SUSPICION S1 — 0x082d17e0 (claim_object_init_fields)
At bl 0x082D1710, stock's r2 is the leftover from the claim thunk
0x083095B0's target (r2 not set between claim return and this call; on the
flag path it is 0xCA from the log call setup). C/Rust pass c2 (a2, or 0xC5 on
the null path). Settle by: emulator run of stock with the real claim target,
read r2 at 0x082D1812. Its final call's strd r0,r4,[sp] stack stores are
dead: callee 0x081FD344 reads only its own pushed copies (full body checked).

## Systematic class: gen_band render dropped stock tail calls (b.w after epilogue)
Each confirmed by disasm + C twin + Rust source; port returns a value directly.
- F3 0x082d4914: tail 0x082D11A0(a1, 6, 0x17, inner_hw) omitted.
- F4 0x082d4994: tail 0x082D11A0(a1, 6, <r2 leftover>, inner_hw) omitted.
- F5 0x082d4b00: tail 0x082ABC2C(p, <r1 leftover>, hw, p+12) omitted (success path).
- F6 0x082d901c: tail via thunk 0x08309650 -> RAM 0x0401C401 omitted; stock returns
  the RAM fn's result, port returns ext_081fd344's result.
- F7 0x082deafc: tail via thunk 0x08309200 -> RAM 0x0401F3D9(a0, 0, ..) omitted.
- F8 0x082dec90: tail via thunk 0x08309200 -> RAM 0x0401F3D9(a0, 0, slot, half2) omitted.
- F9 0x082eb60e: >8 path: after bl 0x082EB4F2, stock masks a1 and tail-calls
  0x082EB59E(a0, a1 & ((1<<sh)-1), sh, ..); port returns the bl result.
- F10 0x082ec204: ALL paths tail-call 0x082EB51C(a0, r4out, r4out+r2out, 15);
  port returns a0 on every path.
- F11 0x082eb4f2: tail 0x082EB490(a0, a1, new_word28, a3) omitted (both paths).
- F12 0x08308ad0: grow path omits bl 0x08309DE0 -> thunk -> RAM 0x04000379
  (new+size, new, size) copy call. (Not a tail call; a mid-body call.)
- F13 0x0833b188: (a) incoming stack arg5 halfword not forwarded: callee
  0x0833A40C reads ldrh [sp,#0x28] (= caller [sp]) at 0x0833A414 and stores it
  to 0xA0070014; stock stores its own arg5 at [sp] (0x0833B1A4). (b) tail via
  thunk 0x0833FEF0 -> RAM 0x040006D1(v1, ..) omitted.
- F14 0x0833f324: two of three exits tail-call 0x0833BC24 (real fn, not in census);
  port returns directly. Args path-dependent (see dump).
- F15 0x0833fa28: (a) tail 0x0833BCE4 (BASEPRI lock + calls + possible PendSV)
  omitted on both exits. (b) FP arg: stock sets s0 = float at 0x14206DA0 cell
  before bl 0x0833F950; callee multiplies s0 (0x0833F992 vmul s0, s15, s0) and
  stores result; port never sets s0.
- F16 0x08357fac: sole exit tail-calls 0x08363D10(state, r5computed, ..) omitted.
- F17 0x0835be7c: tail via thunk 0x08366578 -> 0x082665C0(base+0x1AD, 0, 0x28, hw)
  omitted.
- F18 0x08361c0c: tail 0x0835EE90(a0, 7, [a0+0xC], blockptr) omitted.
- F19 0x08361df4: success tail 0x0835EE90(p, 7, len, ..) omitted; null path tail
  via thunk 0x08366848 -> logger 0x08267DD4(0x0832E881, 0x0833158E, 0x86B, ..)
  omitted (C/Rust return the logger's first arg 0x0832E881 as if it were the
  return value).
- F20 0x0836248c: tail 0x0835EE90(a0, 7, byte, endptr) omitted.
Resolved negative: 0x082d4e24's b.w 0x08309900 is a thunk to RAM 0x040052A5 —
CHECK PENDING: does the port call ext_08309900? (scanner said no BL flag
because target is reached by b.w; C twin returns codes directly -> likely
FINDING too, verify.) 0x083484c0 tail to thunk 0x08366848 IS modelled in C/Rust
as return ext_08366848(...) = equivalent.

## Late findings
- F21 0x082d4e24: in-range paths tail-call thunk 0x08309900 -> RAM 0x040052A5
  (code, code, ..); port returns the code directly. TBB table decoded by hand:
  C/Rust case mapping itself is CORRECT (d=3 enters mid-block at 0x082d4e32).
- F22 0x083652c8: entry guards INVERTED. Stock exits when mode bit5==0
  (lsls r3,#0x1a; bpl exit) and when bit7==0; port returns when the bits are
  SET (mode & 0x20 / & 0x80). C twin has the same inversion.
- F23 0x083652c8: ext_08364e74 arg3: stock r2 = x ([obj+0xB8], never
  subtracted); port passes x - y. C twin also passes x - y.
- F24 0x082f3108: the GAINS+0x50 (g20) pair is never written by C or Rust:
  stock writes [dest+0x10] and [dest+0x14] from (d1+d2+d3) x g20 on BOTH
  paths (SMLAW accumulate / SMULW plain). All other 10 writes verified equal.
- F25 0x08357fac: ext_0835e6c4 arg4: stock r3 = gate_byte << 31 = 0 on the
  only branch reaching the call (bit0 clear); port passes the raw gate byte
  (e.g. 2, 4, 0x80). C twin also passes the raw byte.
- F14 extended 0x0833f324: completing paths also do msr basepri, 0
  (0x0833F386) before the tail call; port never touches BASEPRI.
## Suspicion class V: dropped 0x81FD344 stack varargs
0x81FD344 forwards &caller-r3 + caller stack slots to a RAM-table-dispatched
handler (table at RAM 0x040243C0 via thunk chain 0x08309560 -> RAM). Records
whose stock builds deliberate stack varargs the port drops: 0x082d17e0 (2),
0x082d4914 (2), 0x082d4994 (2), 0x082d901c (2), 0x082dc4ec (5, call 2),
0x082dd6a0 (7/6/8/2 across 4 calls), 0x0835b94c (1, via thunk 0x08366168 =
0x81FD344). Observability depends on the RAM-registered handler; settle by
LZ-style differential run with the real handler active or a boot RAM dump.
## Other suspicions
- S1 0x082d17e0 r2 leftover at bl 0x082D1710 (see above).
- S2 0x0833f324: arg4 of bl 0x08340150 is 0x0833FD60's r3 leftover in stock;
  port passes ctx.
- S3 0x083439e0: stock zeroes the out-cell slot before bl 0x08342DD8; the
  port passes an uninitialised MaybeUninit cell. Matters only if the callee
  reads before writing.
## Verified clean (22): 0x082d4d18 0x082d5760 0x082d591c 0x082ddb98
0x082dde84 0x082ddf38 0x082ee9f8 0x08303694 0x0833d9ee 0x083445d8 0x0834460e
0x08346da8 0x083484c0 0x083555cc 0x0835e978 0x0835ead4 0x083635d8 0x08364062
0x083644d0 0x0836341c 0x08365c28 0x08365cf4
Near-misses checked and cleared: 0x082dc4ec call-2 r3 (byte [q+1], reloaded
at 0x082DC572); 0x0835b94c slot index (r2 is the loaded slot word, not a2);
ring-buffer negation idiom in 0x083445d8/0x0834460e (ANDs are non-flag-
setting encodings 0xF004/0xF003, S=0; flags come from rsbs, rsbpl never
executes; sane (x+1)&0x1F semantics confirmed from raw encodings).
