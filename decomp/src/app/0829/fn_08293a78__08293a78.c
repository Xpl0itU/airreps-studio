/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08293a78 — S705 CM4 image, flash 0x08293A78, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08293a78__08293a78.c.
 *
 * Original disassembly:
 *   mov r1, r0
 *   movs r2, #0x10
 *   ldr r0, [pc, #4]
 *   b.w ext_0827fa10
 *   .word 0x14241528  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0827fa10(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08293a78(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_0827fa10(0x14241528, a0, 0x10, a3);
}
