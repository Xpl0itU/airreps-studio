/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081ff69c — S605 CM4 image, flash 0x081FF69C, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081ff69c__081ff69c.c.
 *
 * Original disassembly:
 *   ldr r0, [pc, #0xc]
 *   movw.w r2, #0x80f
 *   add.w r1, r0, #0x5a
 *   adds r0, #0xad
 *   b.w ext_082661f8
 *   .word 0x0605f777  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082661f8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ff69c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x0605f777;
    uint32_t r2 = 0x80f;
    uint32_t r1 = r0 + 0x5a;
    r0 = r0 + 0xad;
    return ext_082661f8(r0, r1, r2, a3);
}
