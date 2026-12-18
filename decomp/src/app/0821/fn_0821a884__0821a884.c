/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0821a884 — S605 CM4 image, flash 0x0821A884, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0821a884__0821a884.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0xc]
 *   ldrb r0, [r3, #0xa]
 *   ldrb r3, [r3, #0xb]
 *   cmp r3, r0
 *   beq .L821a892_0821a884
 *   b.w ext_0821a7ec
 *   .L821a892_0821a884:
 *   bx lr
 *   .word 0x14233484  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821a7ec(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0821a884(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x14233484u;
    uint32_t r0 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0xa);
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + 0xb);
    if (r3 == r0) {
        return r0;
    }
    return ext_0821a7ec(r0, a1, a2, r3);
}
