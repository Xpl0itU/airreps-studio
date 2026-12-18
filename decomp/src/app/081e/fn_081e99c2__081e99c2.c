/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081e99c2 — S605 CM4 image, flash 0x081E99C2, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081e99c2__081e99c2.c.
 *
 * Original disassembly:
 *   ldr r3, [r0, #8]
 *   movs r0, #0
 *   .L81e99c6_081e99c2:
 *   cbnz r3, .L81e99ca_081e99c2
 *   bx lr
 *   .L81e99ca_081e99c2:
 *   ldr r3, [r3, #8]
 *   adds r0, #1
 *   b .L81e99c6_081e99c2
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e99c2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3 = a3;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 8);
    r0 = 0;
L81e99c6_081e99c2:
    if (r3 != 0) {
        goto L81e99ca_081e99c2;
    }
    return r0;
L81e99ca_081e99c2:
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 8);
    r0 = r0 + 1;
    goto L81e99c6_081e99c2;
}
