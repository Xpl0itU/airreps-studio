/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081f8100 — S605 CM4 image, flash 0x081F8100, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081f8100__081f8100.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x10]
 *   ldrb r0, [r4, #2]
 *   bl ext_081f582c
 *   cbz r0, .L81f8110_081f8100
 *   ldrb r0, [r4, #2]
 *   .L81f810e_081f8100:
 *   pop {r4, pc}
 *   .L81f8110_081f8100:
 *   strb r0, [r4, #2]
 *   b .L81f810e_081f8100
 *   .word 0x14231654  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f582c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f8100(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x14231654;
    uint32_t r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 2);
    r0 = ext_081f582c(r0, a1, a2, a3);
    if (r0 == 0) {
        *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 2) = (uint8_t)r0;
        return r0;
    }
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 2);
    return r0;
}
