/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 94 seeded input cases (34 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0826ba76 — S705 CM4 image, flash 0x0826BA76, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0826ba76__0826ba76.c.
 *
 * Original disassembly:
 *   push {r0, r1, r4, lr}
 *   ldrb r3, [r1, #5]
 *   cbnz r3, .L826ba8c_0826ba76
 *   str r2, [sp]
 *   ldr r4, [r1, #8]
 *   ldrh r1, [r0, #4]
 *   mov r2, r3
 *   mov r0, r3
 *   blx r4
 *   .L826ba88_0826ba76:
 *   add sp, #8
 *   pop {r4, pc}
 *   .L826ba8c_0826ba76:
 *   mov r0, r3
 *   b .L826ba88_0826ba76
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0826ba76(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a1 + 5);

    if (r3 != 0)
        return r3;
    {
        uint32_t sp0 = a2;
        uint32_t r4 = *(uint32_t *)((uint8_t *)(uintptr_t)a1 + 8);
        uint32_t r1 = *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 4);

        return ((uint32_t (*)(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t))(uintptr_t)r4)(0, r1, 0, 0, sp0);
    }
}
