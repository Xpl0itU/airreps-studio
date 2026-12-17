/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08360130 — S605 CM4 image, flash 0x08360130, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08360130__08360130.c.
 *
 * Original disassembly:
 *   cbnz r2, .L836013c_08360130
 *   cmp r1, #4
 *   itt eq
 *   ldreq r3, [pc, #8]
 *   streq.w r3, [r0, #0xb4]
 *   .L836013c_08360130:
 *   bx lr
 *   .word 0x04021b99  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08360130(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a2 == 0) {
        if (a1 == 4) {
            uint32_t r3 = 0x04021b99u;
            *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 0xb4) = r3;
        }
    }
    return a0;
}
