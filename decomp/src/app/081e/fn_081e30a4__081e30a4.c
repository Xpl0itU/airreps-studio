/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081e30a4 — S705 CM4 image, flash 0x081E30A4, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081e30a4__081e30a4.c.
 *
 * Original disassembly:
 *   cbz r1, .L81e30ae_081e30a4
 *   ldr r3, [r0, #4]
 *   ldr r0, [r0, #0xc]
 *   .L81e30aa_081e30a4:
 *   subs r0, r3, r0
 *   bx lr
 *   .L81e30ae_081e30a4:
 *   ldr r3, [r0, #0x20]
 *   ldr r0, [r0, #0x28]
 *   b .L81e30aa_081e30a4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e30a4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;
    uint32_t r0;
    if (a1 == 0) {
        r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x20);
        r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0x28);
    } else {
        r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);
        r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xc);
    }
L81e30aa_081e30a4:
    return r3 - r0;
}
