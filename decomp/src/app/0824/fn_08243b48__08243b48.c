/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08243b48 — S605 CM4 image, flash 0x08243B48, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08243b48__08243b48.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   add.w r0, r3, r0, lsl #4
 *   strh r1, [r0, #4]
 *   bx lr
 *   .word 0x1423a84a  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_08243b48(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x1423a84a;
    uint32_t r0 = r3 + (a0 << 4);
    *(uint16_t *)(uintptr_t)(r0 + 4) = (uint16_t)a1;
    return r0;
}
