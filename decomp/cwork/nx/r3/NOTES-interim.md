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
