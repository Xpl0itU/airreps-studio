/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08295bd8 — S605 CM4 image, flash 0x08295BD8, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08295bd8__08295bd8.c.
 *
 * Original disassembly:
 *   mov r1, r0
 *   movs r2, #0x10
 *   ldr r0, [pc, #4]
 *   b.w ext_08281b70
 *   .word 0x14241508  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08281b70(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08295bd8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    return ext_08281b70(0x14241508, a0, 0x10, a3);
}
