/*
 * Conversion proof (Task DM, 2026-12-15): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note); directed re-run: 34 directed cases: registers + non-stack memory writes identical
 * Coverage: basic-block coverage 3/3 blocks (162 completed coverage runs, directed cases included).
 * Proof tools: decomp/cwork/tools/verify_dm_directed.py; record: decomp/cwork/adjudication-dm-directed.json.
 * app_fn_0828b2e4 — S865 CM4 image, flash 0x0828B2E4.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate source: decomp/cwork/residue2/fn_0828b2e4__0828b2e4.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldrb r2, [r3]
 *   cmp r2, r0
 *   beq .L828b2f2_0828b2e4
 *   strb r0, [r3]
 *   b.w ext_08284dc0
 *   .L828b2f2_0828b2e4:
 *   bx lr
 *   .word 0x142418f4  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08284dc0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t app_fn_0828b2e4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x142418f4u; /* ldr r3, [pc, #0xc] — literal pool value */
    uint32_t r2 = *(uint8_t *)(uintptr_t)r3;

    if (r2 == a0) {
        goto L828b2f2_0828b2e4;
    }
    *(uint8_t *)(uintptr_t)r3 = (uint8_t)a0;
    return ext_08284dc0(a0, a1, a2, a3);

L828b2f2_0828b2e4:
    return a0;
}
