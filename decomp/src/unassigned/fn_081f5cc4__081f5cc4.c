/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081f5cc4 — S705 CM4 image, flash 0x081F5CC4, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081f5cc4__081f5cc4.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   mov r0, r1
 *   bl ext_081f7414
 *   cbz r4, .L81f5cd8_081f5cc4
 *   cbz r0, .L81f5cd6_081f5cc4
 *   ldrb r3, [r0, #1]
 *   adds r0, r4, r3
 *   .L81f5cd6_081f5cc4:
 *   pop {r4, pc}
 *   .L81f5cd8_081f5cc4:
 *   mov r0, r4
 *   b .L81f5cd6_081f5cc4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081f7414(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f5cc4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = ext_081f7414(a1, a1, a2, a3);
    if (r4 == 0) {
        return r4;
    }
    if (r0 == 0) {
        return r0;
    }
    r0 = r4 + *(uint8_t *)((uint8_t *)(uintptr_t)r0 + 1);
    return r0;
}
