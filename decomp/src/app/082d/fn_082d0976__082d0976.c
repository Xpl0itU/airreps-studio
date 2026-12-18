/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 127 seeded input cases (1 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082d0976 — S605 CM4 image, flash 0x082D0976, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082d0976__082d0976.c.
 *
 * Original disassembly:
 *   ldrh r3, [r0]
 *   add r0, r3
 *   ldrb.w r3, [r0, #-0x8]
 *   cbnz r3, .L82d098a_082d0976
 *   ldrh r3, [r0]
 *   subs r3, r3, r1
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   bx lr
 *   .L82d098a_082d0976:
 *   movs r0, #0
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082d0976(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r3 = *(uint16_t *)(uintptr_t)r0;
    r0 = r0 + r3;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r0 - 8);
    if (r3 == 0) {
        r3 = *(uint16_t *)(uintptr_t)r0;
        r3 = r3 - r1;
        uint32_t neg = 0u - r3;
        uint32_t carry = (r3 == 0u) ? 1u : 0u;
        r0 = neg + r3 + carry;
        return r0;
    }
    r0 = 0;
    return r0;
}
