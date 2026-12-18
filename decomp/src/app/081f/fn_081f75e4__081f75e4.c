/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081f75e4 — S705 CM4 image, flash 0x081F75E4, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081f75e4__081f75e4.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x10]
 *   ldrb r0, [r4, #2]
 *   bl ext_081f4d10
 *   cbz r0, .L81f75f4_081f75e4
 *   ldrb r0, [r4, #2]
 *   .L81f75f2_081f75e4:
 *   pop {r4, pc}
 *   .L81f75f4_081f75e4:
 *   strb r0, [r4, #2]
 *   b .L81f75f2_081f75e4
 *   .word 0x142316d0  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f4d10(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f75e4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x142316d0;
    uint32_t r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 2);
    r0 = ext_081f4d10(r0, a1, a2, a3);
    if (r0 == 0) {
        *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 2) = (uint8_t)r0;
        return r0;
    }
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r4 + 2);
    return r0;
}
