/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0829f85c — S705 CM4 image, flash 0x0829F85C, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0829f85c__0829f85c.c.
 *
 * Original disassembly:
 *   movs r3, #1
 *   adds r0, #3
 *   .L829f860_0829f85c:
 *   cmp r3, #0x29
 *   bne .L829f866_0829f85c
 *   bx lr
 *   .L829f866_0829f85c:
 *   ldrsb r2, [r1, r3]
 *   cmp r2, #0x7f
 *   it ne
 *   strbne r2, [r0, r3]
 *   adds r3, #1
 *   b .L829f860_0829f85c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0829f85c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 1;
    uint32_t r0 = a0 + 3;
    for (;;) {
        if (r3 == 0x29) {
            return r0;
        }
        int32_t r2 = *(int8_t *)((uint8_t *)(uintptr_t)a1 + r3);
        if (r2 != 0x7f) {
            *(uint8_t *)((uint8_t *)(uintptr_t)r0 + r3) = (uint8_t)r2;
        }
        r3 += 1;
    }
}
