/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0828513c — S705 CM4 image, flash 0x0828513C, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0828513c__0828513c.c.
 *
 * Original disassembly:
 *   ldrh r3, [r1, #2]
 *   cmp r3, #1
 *   itttt eq
 *   ldrbeq r3, [r1]
 *   strbeq r3, [r2]
 *   ldreq r3, [r1, #0x10]
 *   ldrbeq r3, [r3]
 *   itte eq
 *   strbeq r3, [r2, #4]
 *   moveq r0, #0
 *   ldrne r0, [pc, #0]
 *   bx lr
 *   .word 0x03fffff1  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0828513c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint16_t *)((uint8_t *)(uintptr_t)a1 + 2);
    if (r3 == 1) {
        r3 = *(uint8_t *)(uintptr_t)a1;
        *(uint8_t *)(uintptr_t)a2 = (uint8_t)r3;
        r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 0x10);
        r3 = *(uint32_t *)(uintptr_t)r3;
        *(uint32_t *)((uint8_t *)(uintptr_t)a2 + 4) = r3;
        return 0;
    }
    return 0x03fffff1U;
}
