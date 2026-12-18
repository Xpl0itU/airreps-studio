/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081f7668 — S705 CM4 image, flash 0x081F7668, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081f7668__081f7668.c.
 *
 * Original disassembly:
 *   ldr r2, [pc, #0x10]
 *   ldrb r3, [r2]
 *   cbz r3, .L81f7678_081f7668
 *   ldrb r3, [r2, #1]
 *   subs r3, r3, r0
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   bx lr
 *   .L81f7678_081f7668:
 *   mov r0, r3
 *   bx lr
 *   .word 0x142316d4  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081f7668(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0x142316d4;
    uint32_t r3 = *(uint8_t *)(uintptr_t)r2;
    if (r3 == 0) {
        return r3;
    }
    r3 = (uint32_t)*(uint8_t *)((uint8_t *)(uintptr_t)r2 + 1) - a0;
    uint32_t r0 = 0u - r3;
    uint32_t carry = (r3 == 0u) ? 1u : 0u;
    r0 = r0 + r3 + carry;
    return r0;
}
