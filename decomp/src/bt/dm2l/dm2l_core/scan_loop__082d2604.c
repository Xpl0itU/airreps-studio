/*
 * Conversion proof (Task DM, 2026-12-15): C-semantic — semantic PASS (gcc13@-Os): 127 seeded input cases (1 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical; directed re-run: 23 directed cases: registers + non-stack memory writes identical
 * Coverage: basic-block coverage 3/3 blocks (150 completed coverage runs, directed cases included).
 * Proof tools: decomp/cwork/tools/verify_dm_directed.py; record: decomp/cwork/adjudication-dm-directed.json.
 * scan_loop__082d2604 — S865 CM4 image, flash 0x082D2604.
 * Module: bt/dm2l/dm2l_core [locality]. Names registry: names.json.
 * Candidate source: decomp/cwork/residue2/fn_082d2604__082d2604.c.
 *
 * Original disassembly:
 *   ldrh r3, [r0]
 *   adds r2, r0, r3
 *   ldrb.w r2, [r2, #-0x8]
 *   cmp r2, #0xe
 *   bne .L82d261a_082d2604
 *   ldrb r3, [r0, r3]
 *   subs r3, r3, r1
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   bx lr
 *   .L82d261a_082d2604:
 *   movs r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t scan_loop__082d2604(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0);
    uint32_t r2 = a0 + r3;
    uint32_t r0;
    uint32_t c;

    r2 = *(uint8_t *)((uint8_t *)(uintptr_t)r2 - 8);
    if (r2 != 0xe) {
        goto L82d261a_082d2604;
    }
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + r3); /* ldrb r3, [r0, r3] */
    r3 = r3 - a1;
    r0 = 0 - r3;
    c = (r3 == 0) ? 1u : 0u; /* rsbs: carry set when there is no borrow */
    r0 = r0 + r3 + c;
    return r0;

L82d261a_082d2604:
    return 0;
}
