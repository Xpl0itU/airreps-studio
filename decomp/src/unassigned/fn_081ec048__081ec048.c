/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081ec048 — S705 CM4 image, flash 0x081EC048, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081ec048__081ec048.c.
 *
 * Original disassembly:
 *   push {r0, r1, r2, lr}
 *   ldr r1, [pc, #0x18]
 *   add r2, sp, #4
 *   bl ext_081e2b8c
 *   cbnz r0, .L81ec05c_081ec048
 *   ldr r0, [sp, #4]
 *   .L81ec056_081ec048:
 *   add sp, #0xc
 *   ldr.w pc, [sp], #4
 *   .L81ec05c_081ec048:
 *   mov.w r0, #-1
 *   b .L81ec056_081ec048
 *   .word 0x083064ae  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e2b8c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ec048(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t sp4 = a1;
    uint32_t r0 = ext_081e2b8c(a0, 0x083064ae, (uint32_t)(uintptr_t)&sp4, a3);
    if (r0 != 0) {
        return 0xffffffffu;
    }
    return sp4;
}
