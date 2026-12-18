/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08260f68 — S605 CM4 image, flash 0x08260F68, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08260f68__08260f68.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   ldrh r0, [r3]
 *   clz.w r0, r0
 *   lsrs r0, r0, #5
 *   bx lr
 *   .word 0x1423ffbe  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08260f68(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x1423ffbeu;
    uint32_t r0 = *(uint16_t *)(uintptr_t)r3;
    uint32_t n = 0;
    while (n < 32u && (r0 & 0x80000000u) == 0u) {
        r0 <<= 1;
        n++;
    }
    r0 = n >> 5;
    return r0;
}
