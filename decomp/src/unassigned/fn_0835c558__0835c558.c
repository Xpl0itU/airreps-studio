/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0835c558 — S705 CM4 image, flash 0x0835C558, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0835c558__0835c558.c.
 *
 * Original disassembly:
 *   cmp r2, #1
 *   bne .L835c566_0835c558
 *   cmp r1, #0xa
 *   itt eq
 *   ldreq r3, [pc, #4]
 *   streq.w r3, [r0, #0xb4]
 *   .L835c566_0835c558:
 *   bx lr
 *   .word 0x082e2235  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0835c558(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a2 == 1 && a1 == 0xa) {
        uint32_t r3 = 0x082e2235;
        *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xb4) = r3;
    }
    return a0;
}
