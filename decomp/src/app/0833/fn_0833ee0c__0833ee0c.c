/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0833ee0c — S605 CM4 image, flash 0x0833EE0C, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0833ee0c__0833ee0c.c.
 *
 * Original disassembly:
 *   lsrs r3, r0, #5
 *   movs r2, #1
 *   and.w r0, r0, #0x1f
 *   lsl.w r0, r2, r0
 *   ldr r2, [pc, #8]
 *   adds r3, #6
 *   ldr r2, [r2]
 *   str.w r0, [r2, r3, lsl #2]
 *   bx lr
 *   .word 0x040243cc  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0833ee0c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0 >> 5;
    uint32_t r2 = 1;
    uint32_t r0 = a0 & 0x1fu;
    r0 = r2 << r0;
    r2 = 0x040243ccu;
    r3 = r3 + 6;
    r2 = *(uint32_t *)(uintptr_t)r2;
    *(uint32_t *)((uint8_t *)(uintptr_t)r2 + (r3 << 2)) = r0;
    return r0;
}
