/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081f8184 — S605 CM4 image, flash 0x081F8184, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081f8184__081f8184.c.
 *
 * Original disassembly:
 *   ldr r2, [pc, #0x10]
 *   ldrb r3, [r2]
 *   cbz r3, .L81f8194_081f8184
 *   ldrb r3, [r2, #1]
 *   subs r3, r3, r0
 *   rsbs r0, r3, #0
 *   adcs r0, r3
 *   bx lr
 *   .L81f8194_081f8184:
 *   mov r0, r3
 *   bx lr
 *   .word 0x14231658  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081f8184(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0x14231658;
    uint32_t r3 = *(uint8_t *)(uintptr_t)r2;
    if (r3 == 0) {
        return r3;
    }
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r2 + 1);
    r3 = r3 - a0;
    uint32_t carry = (0u >= r3) ? 1u : 0u;
    uint32_t r0 = 0u - r3;
    uint32_t sum = (uint32_t)((uint64_t)r0 + r3 + carry);
    r0 = sum;
    return r0;
}
