/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082e9a38 — S605 CM4 image, flash 0x082E9A38, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082e9a38__082e9a38.c.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   mov r5, r1
 *   ldrd.w r1, r2, [r0, #4]
 *   mov r4, r0
 *   ldr r3, [r0]
 *   subs r1, r1, r2
 *   subs r0, r5, r2
 *   add r1, r3
 *   add r0, r3
 *   bl ext_0830186c
 *   str r5, [r4, #4]
 *   pop {r3, r4, r5, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0830186c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082e9a38(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2;
    uint32_t r3;
    uint32_t r4;
    uint32_t r5;
    (void)a2;
    (void)a3;
    r5 = r1;
    r1 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 4);
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r0 + 8);
    r4 = r0;
    r3 = *(uint32_t *)(uintptr_t)r0;
    r1 = r1 - r2;
    r0 = r5 - r2;
    r1 = r1 + r3;
    r0 = r0 + r3;
    r0 = ext_0830186c(r0, r1, r2, r3);
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 4) = r5;
    return r0;
}
