/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08280c70 — S605 CM4 image, flash 0x08280C70, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08280c70__08280c70.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   orrs r3, r0
 *   ldr r0, [r1, #4]
 *   subs r3, r0, r3
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   bx lr
 *   .word 0xffeedd00  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08280c70(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0xffeedd00u | a0;
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 4);
    r3 = r0 - r3;
    r0 = 0u - r3;
    uint32_t c = (r3 == 0u) ? 1u : 0u;
    r0 = r0 + r3 + c;
    return r0;
}
