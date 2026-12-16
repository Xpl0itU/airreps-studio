/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0833b1a4 — S705 CM4 image, flash 0x0833B1A4, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0833b1a4__0833b1a4.c.
 *
 * Original disassembly:
 *   lsrs r3, r0, #5
 *   movs r2, #1
 *   and.w r0, r0, #0x1f
 *   lsl.w r0, r2, r0
 *   ldr r2, [pc, #8]
 *   adds r3, #2
 *   ldr r2, [r2]
 *   str.w r0, [r2, r3, lsl #2]
 *   bx lr
 *   .word 0x040243cc  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0833b1a4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0 >> 5;
    uint32_t r2 = 1;
    uint32_t r0 = a0 & 0x1f;
    r0 = r2 << r0;
    r2 = 0x040243cc;
    r3 = r3 + 2;
    r2 = *(uint32_t *)(uintptr_t)r2;
    *(uint32_t *)((uint8_t *)(uintptr_t)r2 + (r3 << 2)) = r0;
    return r0;
}
