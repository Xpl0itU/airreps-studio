/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081f0148 — S705 CM4 image, flash 0x081F0148, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081f0148__081f0148.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r4, [pc, #0x18]
 *   ldr r3, [r4]
 *   cbz r3, .L81f0160_081f0148
 *   bl ext_081f0132
 *   cbnz r0, .L81f015a_081f0148
 *   ldr r3, [r4]
 *   strb r0, [r3, #3]
 *   .L81f015a_081f0148:
 *   ldr r3, [r4]
 *   ldrb r0, [r3, #3]
 *   .L81f015e_081f0148:
 *   pop {r4, pc}
 *   .L81f0160_081f0148:
 *   movs r0, #0xc
 *   b .L81f015e_081f0148
 *   .word 0x142311d8  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f0132(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f0148(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x142311d8;
    uint32_t r3 = *(uint32_t *)(uintptr_t)r4;
    if (r3 == 0) {
        return 0xc;
    }
    uint32_t r0 = ext_081f0132(a0, a1, a2, r3);
    if (r0 == 0) {
        r3 = *(uint32_t *)(uintptr_t)r4;
        *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 3) = (uint8_t)r0;
    }
    r3 = *(uint32_t *)(uintptr_t)r4;
    r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 3);
    return r0;
}
