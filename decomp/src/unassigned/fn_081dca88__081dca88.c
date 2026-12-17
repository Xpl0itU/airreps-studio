/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081dca88 — S605 CM4 image, flash 0x081DCA88, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081dca88__081dca88.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   ldr r2, [r3]
 *   lsls r0, r0, #4
 *   ldr r3, [r2, #0x34]
 *   cbz r1, .L81dca98_081dca88
 *   orrs r3, r0
 *   .L81dca94_081dca88:
 *   str r3, [r2, #0x34]
 *   bx lr
 *   .L81dca98_081dca88:
 *   bic.w r3, r3, r0
 *   b .L81dca94_081dca88
 *   .word 0x14206d88  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081dca88(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14206d88U;
    uint32_t r2 = *(uint32_t *)(uintptr_t)r3;
    uint32_t r0 = a0 << 4;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x34);
    if (a1 == 0) {
        r3 &= ~r0;
    } else {
        r3 |= r0;
    }
    *(uint32_t *)((uint8_t *)(uintptr_t)r2 + 0x34) = r3;
    return r0;
}
