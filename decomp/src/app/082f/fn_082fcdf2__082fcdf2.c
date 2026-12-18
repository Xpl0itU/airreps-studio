/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082fcdf2 — S605 CM4 image, flash 0x082FCDF2, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082fcdf2__082fcdf2.c.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   mov r4, r0
 *   mov r0, sp
 *   bl ext_082f6194
 *   ldr r3, [sp]
 *   str r3, [r4]
 *   ldr r3, [sp, #4]
 *   str r3, [r4, #4]
 *   movs r0, #0
 *   add sp, #8
 *   pop {r4, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082f6194(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082fcdf2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t stk[2];
    uint32_t r4;
    uint32_t r3;
    stk[0] = a0;
    stk[1] = a1;
    r4 = a0;
    (void)ext_082f6194((uint32_t)(uintptr_t)&stk[0], a1, a2, a3);
    r3 = stk[0];
    *(uint32_t *)(uintptr_t)r4 = r3;
    r3 = stk[1];
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 4) = r3;
    return 0;
}
