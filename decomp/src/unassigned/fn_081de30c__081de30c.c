/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081de30c — S605 CM4 image, flash 0x081DE30C, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081de30c__081de30c.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   bl ext_081de2d8
 *   pop.w {r4, lr}
 *   mov r3, r0
 *   ldr r1, [pc, #8]
 *   ldr r0, [pc, #0xc]
 *   movs r2, #1
 *   b.w ext_08304fa8
 *   .word 0x0601117d  @ pool +0x18
 *   .word 0x08335240  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081de2d8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08304fa8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081de30c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_081de2d8(a0, a1, a2, a3);
    uint32_t r3 = r0;
    uint32_t r1 = 0x0601117du;
    r0 = 0x08335240u;
    return ext_08304fa8(r0, r1, 1, r3);
}
