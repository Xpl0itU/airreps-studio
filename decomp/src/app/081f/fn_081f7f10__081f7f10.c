/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081f7f10 — S605 CM4 image, flash 0x081F7F10, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081f7f10__081f7f10.c.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   mov r5, r1
 *   mov r4, r0
 *   cbz r0, .L81f7f2c_081f7f10
 *   movs r2, #0x14
 *   movs r1, #0
 *   bl ext_08264998
 *   movs r3, #0x34
 *   strb r3, [r4]
 *   add.w r3, r4, #0x14
 *   str r5, [r4, #8]
 *   str r3, [r4, #0x10]
 *   .L81f7f2c_081f7f10:
 *   pop {r3, r4, r5, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08264998(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f7f10(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r5 = a1;
    uint32_t r4 = a0;
    if (r4 == 0) {
        return r4;
    }
    uint32_t r0 = ext_08264998(a0, 0, 0x14, a3);
    uint32_t r3 = 0x34;
    *(uint8_t *)(uintptr_t)r4 = (uint8_t)r3;
    r3 = r4 + 0x14;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 8) = r5;
    *(uint32_t *)((uint8_t *)(uintptr_t)r4 + 0x10) = r3;
    return r0;
}
