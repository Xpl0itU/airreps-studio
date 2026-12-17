/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081e121c — S605 CM4 image, flash 0x081E121C, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081e121c__081e121c.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x10]
 *   ldr r2, [pc, #0x14]
 *   orr.w r0, r0, #0x1000000
 *   str r0, [r3]
 *   ldr r0, [r2]
 *   movs r2, #0
 *   str r2, [r3]
 *   bx lr
 *   .word 0xa2110330  @ pool +0x14
 *   .word 0xa2110334  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e121c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0xa2110330;
    uint32_t r2 = 0xa2110334;
    uint32_t r0;
    (void)a1;
    (void)a2;
    (void)a3;
    r0 = a0 | 0x1000000;
    *(uint32_t *)(uintptr_t)r3 = r0;
    r0 = *(uint32_t *)(uintptr_t)r2;
    r2 = 0;
    *(uint32_t *)(uintptr_t)r3 = r2;
    return r0;
}
