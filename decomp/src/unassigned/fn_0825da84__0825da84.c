/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0825da84 — S605 CM4 image, flash 0x0825DA84, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0825da84__0825da84.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #8]
 *   movs r2, #1
 *   strb.w r2, [r3, #0x22]
 *   b.w ext_0821a898
 *   .word 0x1423aebc  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821a898(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825da84(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2;
    uint32_t r3;

    r3 = 0x1423aebc;
    r2 = 1;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0x22) = (uint8_t)r2;
    return ext_0821a898(r0, r1, r2, r3);
}
