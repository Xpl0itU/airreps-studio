/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081d364c — S605 CM4 image, flash 0x081D364C, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081d364c__081d364c.c.
 *
 * Original disassembly:
 *   ldr r1, [pc, #0xc]
 *   ldr r2, [pc, #0x10]
 *   muls r1, r0, r1
 *   ldr r0, [pc, #0x10]
 *   movs r3, #0
 *   ldr r0, [r0]
 *   b.w ext_081cd35c
 *   .word 0x0036ee80  @ pool +0x10
 *   .word 0x081d4165  @ pool +0x14
 *   .word 0x14209940  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cd35c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081d364c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0x0036ee80;
    uint32_t r2 = 0x081d4165;
    r1 = a0 * r1;
    uint32_t r0 = *(uint32_t *)(uintptr_t)0x14209940;
    return ext_081cd35c(r0, r1, r2, 0);
}
