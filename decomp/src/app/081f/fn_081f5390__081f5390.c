/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081f5390 — S605 CM4 image, flash 0x081F5390, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081f5390__081f5390.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r2, #0
 *   ldr r1, [pc, #0x10]
 *   ldr r0, [pc, #0x14]
 *   bl ext_08305298
 *   ldr r3, [pc, #0x10]
 *   ldr r2, [r3]
 *   cbz r2, .L81f53a6_081f5390
 *   movs r2, #0
 *   str r2, [r3]
 *   .L81f53a6_081f5390:
 *   pop {r3, pc}
 *   .word 0x06025124  @ pool +0x18
 *   .word 0x08335320  @ pool +0x1c
 *   .word 0x142315c4  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f5390(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08305298(0x08335320, 0x06025124, 0, a3);
    uint32_t r3 = 0x142315c4;
    uint32_t r2 = *(uint32_t *)(uintptr_t)r3;
    if (r2 != 0) {
        r2 = 0;
        *(uint32_t *)(uintptr_t)r3 = r2;
    }
    return r0;
}
