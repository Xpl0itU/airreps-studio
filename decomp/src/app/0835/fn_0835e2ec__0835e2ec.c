/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0835e2ec — S605 CM4 image, flash 0x0835E2EC, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0835e2ec__0835e2ec.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x1c]
 *   add.w r0, r1, r0, lsl #4
 *   ldrh.w r3, [r3, r0, lsl #1]
 *   lsls r2, r3, #0x14
 *   bmi .L835e306_0835e2ec
 *   tst.w r3, #0x400
 *   ite ne
 *   movne r0, #3
 *   moveq r0, #1
 *   bx lr
 *   .L835e306_0835e2ec:
 *   movs r0, #5
 *   bx lr
 *   .word 0x142089ec  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0835e2ec(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x142089ec;
    uint32_t r0 = a1 + (a0 << 4);
    r3 = *(uint16_t *)((uint8_t *)(uintptr_t)r3 + (r0 << 1));
    if ((r3 << 0x14) & 0x80000000u)
        return 5;
    return (r3 & 0x400) ? 3 : 1;
}
