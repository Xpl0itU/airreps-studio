/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081de2cc — S705 CM4 image, flash 0x081DE2CC, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081de2cc__081de2cc.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   bl ext_081de298
 *   pop.w {r4, lr}
 *   mov r3, r0
 *   ldr r1, [pc, #8]
 *   ldr r0, [pc, #0xc]
 *   movs r2, #1
 *   b.w ext_08301a38
 *   .word 0x06011119  @ pool +0x18
 *   .word 0x083310c0  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081de298(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08301a38(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081de2cc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_081de298(a0, a1, a2, a3);
    uint32_t r3 = r0;
    uint32_t r1 = 0x06011119;
    r0 = 0x083310c0;
    uint32_t r2 = 1;
    return ext_08301a38(r0, r1, r2, r3);
}
