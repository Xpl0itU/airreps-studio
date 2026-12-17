/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 100 seeded input cases (28 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0826dbd6 — S605 CM4 image, flash 0x0826DBD6, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0826dbd6__0826dbd6.c.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   ldrb r3, [r1, #5]
 *   cbnz r3, .L826dbec_0826dbd6
 *   str r2, [sp]
 *   ldr r4, [r1, #8]
 *   ldrh r1, [r0, #4]
 *   mov r2, r3
 *   mov r0, r3
 *   blx r4
 *   .L826dbe8_0826dbd6:
 *   add sp, #8
 *   pop {r4, pc}
 *   .L826dbec_0826dbd6:
 *   mov r0, r3
 *   b .L826dbe8_0826dbd6
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0826dbd6(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    uint32_t r1;
    uint32_t r2;
    uint32_t r3;
    uint32_t r4;
    uint32_t sp0;

    (void)a3;
    sp0 = a0;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a1 + 5);
    if (r3 != 0) {
        goto L826dbec_0826dbd6;
    }
    sp0 = a2;
    r4 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 8);
    r1 = *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 4);
    r2 = r3;
    r0 = r3;
    r0 = ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r4)(r0, r1, r2, r3, sp0);
    goto L826dbe8_0826dbd6;
L826dbec_0826dbd6:
    r0 = r3;
L826dbe8_0826dbd6:
    return r0;
}
