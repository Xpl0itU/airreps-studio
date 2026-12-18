/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082de0b4 — S605 CM4 image, flash 0x082DE0B4, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082de0b4__082de0b4.c.
 *
 * Original disassembly:
 *   ldr r1, [pc, #8]
 *   ldr r0, [pc, #0xc]
 *   movw.w r2, #0xff6
 *   b.w ext_082661ac
 *   .word 0x0832d32d  @ pool +0xc
 *   .word 0x0832a699  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082661ac(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082de0b4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0x0832d32du;
    uint32_t r0 = 0x0832a699u;
    uint32_t r2 = 0xff6u;
    return ext_082661ac(r0, r1, r2, a3);
}
