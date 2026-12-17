/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0820ead4 — S605 CM4 image, flash 0x0820EAD4, 10 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0820ead4__0820ead4.c.
 *
 * Original disassembly:
 *   mov r1, r0
 *   movs r2, #4
 *   ldr r0, [pc, #4]
 *   b.w ext_0820efaa
 *   .word 0x14233010  @ pool +0xc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820efaa(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0820ead4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a0;
    uint32_t r2 = 4;
    uint32_t r0 = 0x14233010u;
    return ext_0820efaa(r0, r1, r2, a3);
}
