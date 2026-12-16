/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0835c41c — S705 CM4 image, flash 0x0835C41C, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0835c41c__0835c41c.c.
 *
 * Original disassembly:
 *   cbnz r2, .L835c428_0835c41c
 *   cmp r1, #3
 *   itt eq
 *   ldreq r3, [pc, #8]
 *   streq.w r3, [r0, #0xb4]
 *   .L835c428_0835c41c:
 *   bx lr
 *   .word 0x04021ad1  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0835c41c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a2 == 0 && a1 == 3) {
        uint32_t r3 = 0x04021ad1;
        *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xb4) = r3;
    }
    return a0;
}
