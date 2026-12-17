/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08277c8c — S605 CM4 image, flash 0x08277C8C, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08277c8c__08277c8c.c.
 *
 * Original disassembly:
 *   ldr r0, [r0]
 *   cbz r0, .L8277c9c_08277c8c
 *   ldr r3, [r0, #4]
 *   bic.w r3, r3, #0xff0000
 *   subs r3, r1, r3
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   .L8277c9c_08277c8c:
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08277c8c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint32_t *)((uintptr_t)a0);
    if (r0 != 0) {
        uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 4);
        r3 = r3 & ~0xff0000u;
        r3 = a1 - r3;
        uint32_t r0v = 0u - r3;
        uint32_t carry = (r3 == 0u) ? 1u : 0u;
        r0 = r0v + r3 + carry;
    }
    return r0;
}
