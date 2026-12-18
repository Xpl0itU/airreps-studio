/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082924a0 — S705 CM4 image, flash 0x082924A0, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082924a0__082924a0.c.
 *
 * Original disassembly:
 *   ldr r0, [pc, #8]
 *   movs r2, #0x40
 *   movs r1, #0
 *   b.w ext_0827fa84
 *   .word 0x14241470  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827fa84(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082924a0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x14241470;
    uint32_t r2 = 0x40;
    uint32_t r1 = 0;
    return ext_0827fa84(r0, r1, r2, a3);
}
