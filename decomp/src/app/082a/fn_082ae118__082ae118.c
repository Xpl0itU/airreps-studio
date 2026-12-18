/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082ae118 — S605 CM4 image, flash 0x082AE118, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082ae118__082ae118.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x18]
 *   ldrb.w r0, [r3, #0x270]
 *   ands.w r0, r0, #2
 *   beq .L82ae132_082ae118
 *   ldrb.w r3, [r3, #0x280]
 *   tst.w r3, #2
 *   ite eq
 *   moveq r0, #1
 *   movne r0, #0xff
 *   .L82ae132_082ae118:
 *   bx lr
 *   .word 0x14241f00  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082ae118(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14241f00u;
    uint32_t r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x270);
    r0 = r0 & 2;
    if (r0 == 0)
        goto L82ae132_082ae118;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x280);
    if ((r3 & 2) == 0)
        r0 = 1;
    else
        r0 = 0xff;
L82ae132_082ae118:
    return r0;
}
