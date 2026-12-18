/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081ec088 — S605 CM4 image, flash 0x081EC088, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081ec088__081ec088.c.
 *
 * Original disassembly:
 *   push {r0, r1, r2, lr}
 *   ldr r1, [pc, #0x18]
 *   add r2, sp, #4
 *   bl ext_081e2bcc
 *   cbnz r0, .L81ec09c_081ec088
 *   ldr r0, [sp, #4]
 *   .L81ec096_081ec088:
 *   add sp, #0xc
 *   ldr.w pc, [sp], #4
 *   .L81ec09c_081ec088:
 *   mov.w r0, #-1
 *   b .L81ec096_081ec088
 *   .word 0x0830a2aa  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e2bcc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081ec088(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t slot1 = a1;
    uint32_t r0;

    r0 = ext_081e2bcc(a0, 0x0830a2aau, (uint32_t)(uintptr_t)&slot1, a3);
    if (r0 != 0) {
        return 0xffffffffu;
    }
    return slot1;
}
