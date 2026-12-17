/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08280df8 — S605 CM4 image, flash 0x08280DF8, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08280df8__08280df8.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   ldr r3, [r3]
 *   ldrb.w r0, [r3, #0x173]
 *   cbnz r0, .L8280e06_08280df8
 *   b.w ext_08280c84
 *   .L8280e06_08280df8:
 *   movs r0, #0
 *   bx lr
 *   .word 0x142411f8  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08280c84(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08280df8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x142411f8u;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3);
    uint32_t r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x173);
    if (r0 != 0) {
        goto L8280e06_08280df8;
    }
    return ext_08280c84(r0, a1, a2, r3);
L8280e06_08280df8:
    return 0;
}
