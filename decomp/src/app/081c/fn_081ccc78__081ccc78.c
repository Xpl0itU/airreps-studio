/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081ccc78 — S705 CM4 image, flash 0x081CCC78, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081ccc78__081ccc78.c.
 *
 * Original disassembly:
 *   cmp r0, #0x15
 *   bhi .L81ccc90_081ccc78
 *   ldr r3, [pc, #0x18]
 *   ldr.w r3, [r3, r0, lsl #2]
 *   movs r0, #0
 *   str r0, [r3, #8]
 *   ldr r2, [r3, #0x28]
 *   ldrb r1, [r3, #5]
 *   lsls r2, r1
 *   str r2, [r3, #0x50]
 *   bx lr
 *   .L81ccc90_081ccc78:
 *   mvn.w r0, #1
 *   bx lr
 *   .word 0x083044ec  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081ccc78(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)a1;
    (void)a2;
    (void)a3;
    if (a0 > 0x15u) {
        return 0xfffffffeu;
    }
    uint32_t r3 = 0x083044ecu;
    r3 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + (a0 << 2));
    uint32_t r0 = 0u;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 8) = r0;
    uint32_t r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x28);
    uint32_t r1 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 5);
    uint32_t sh = r1 & 0xffu;
    r2 = (sh >= 32u) ? 0u : (r2 << sh);
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x50) = r2;
    return r0;
}
