/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082d1714 — S605 CM4 image, flash 0x082D1714, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082d1714__082d1714.c.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   ldr r3, [r0, #4]
 *   mov r4, r0
 *   mov r5, r1
 *   cbnz r3, .L82d172a_082d1714
 *   ldr r1, [pc, #0x10]
 *   ldr r0, [pc, #0x10]
 *   movw.w r2, #0x3fa
 *   bl ext_082661ac
 *   .L82d172a_082d1714:
 *   ldr r3, [r4, #4]
 *   str r5, [r3, #0x14]
 *   pop {r3, r4, r5, pc}
 *   .word 0x0832c561  @ pool +0x1c
 *   .word 0x0832a699  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082661ac(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082d1714(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r5 = a1;
    uint32_t r3 = *(uint32_t *)((uint8_t *)(uintptr_t)a0 + 4);
    uint32_t r0 = a0;
    if (r3 == 0) {
        uint32_t r1 = (uint32_t)(uintptr_t)0x0832c561u;
        r0 = (uint32_t)(uintptr_t)0x0832a699u;
        uint32_t r2 = 0x3fa;
        r0 = ext_082661ac(r0, r1, r2, r3);
    }
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 4);
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x14) = r5;
    return r0;
}
