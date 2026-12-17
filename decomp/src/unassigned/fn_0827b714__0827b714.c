/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0827b714 — S605 CM4 image, flash 0x0827B714, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0827b714__0827b714.c.
 *
 * Original disassembly:
 *   push {r4, r5}
 *   ldrh.w r4, [r0, #0x40]
 *   ands.w r3, r4, #4
 *   beq .L827b72c_0827b714
 *   bic.w r4, r4, #4
 *   strh.w r4, [r0, #0x40]
 *   pop {r4, r5}
 *   bx lr
 *   .L827b72c_0827b714:
 *   pop {r4, r5}
 *   b.w ext_0827b68c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827b68c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0827b714(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint16_t r4 = *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0x40);
    uint32_t r3 = r4 & 4u;
    if ((r3 == 0)) {
        return ext_0827b68c(a0, a1, a2, a3);
    }
    r4 = r4 & (uint16_t)~4u;
    *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 0x40) = r4;
    return a0;
}
