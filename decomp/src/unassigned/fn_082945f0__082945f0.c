/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082945f0 — S605 CM4 image, flash 0x082945F0, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082945f0__082945f0.c.
 *
 * Original disassembly:
 *   ldr r0, [pc, #8]
 *   movs r2, #0x40
 *   movs r1, #0
 *   b.w ext_08281be4
 *   .word 0x14241490  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08281be4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082945f0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x14241490u;
    uint32_t r1;
    uint32_t r2;
    r2 = 0x40;
    r1 = 0;
    return ext_08281be4(r0, r1, r2, a3);
}
