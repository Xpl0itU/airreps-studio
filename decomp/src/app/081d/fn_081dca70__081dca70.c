/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081dca70 — S605 CM4 image, flash 0x081DCA70, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081dca70__081dca70.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   ldr r2, [r3]
 *   ldr r3, [r2, #0x34]
 *   cbz r1, .L81dca7e_081dca70
 *   orrs r0, r3
 *   .L81dca7a_081dca70:
 *   str r0, [r2, #0x34]
 *   bx lr
 *   .L81dca7e_081dca70:
 *   bic.w r0, r3, r0
 *   b .L81dca7a_081dca70
 *   .word 0x14206d88  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081dca70(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14206d88U;
    uint32_t r2 = *(uint32_t *)(uintptr_t)r3;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x34);
    uint32_t r0 = a0;
    if (a1 == 0) {
        r0 = r3 & ~r0;
    } else {
        r0 |= r3;
    }
    *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x34) = r0;
    return r0;
}
