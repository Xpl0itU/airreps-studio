/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0828309c — S605 CM4 image, flash 0x0828309C, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0828309c__0828309c.c.
 *
 * Original disassembly:
 *   ldr r2, [pc, #8]
 *   movs r3, #0xbd
 *   movs r1, #0x28
 *   movs r0, #0
 *   b.w ext_082806bc
 *   .word 0x08328fed  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082806bc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0828309c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0x08328fed;
    uint32_t r3 = 0xbd;
    uint32_t r1 = 0x28;
    uint32_t r0 = 0;
    return ext_082806bc(r0, r1, r2, r3);
}
