/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0824fc7c — S705 CM4 image, flash 0x0824FC7C, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0824fc7c__0824fc7c.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   ldrb r0, [r3, #4]
 *   cbz r0, .L824fc8a_0824fc7c
 *   ldr r3, [pc, #0x14]
 *   ldrb r0, [r3]
 *   eor.w r0, r0, #1
 *   .L824fc8a_0824fc7c:
 *   and.w r0, r0, #1
 *   b.w ext_0820e910
 *   .word 0x1423ab54  @ pool +0x18
 *   .word 0x1423ab5c  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0820e910(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0824fc7c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0x1423ab54;
    uint32_t r0 = *(uint8_t *)(uintptr_t)(r3 + 4);
    if (r0 != 0) {
        r3 = 0x1423ab5c;
        r0 = *(uint8_t *)(uintptr_t)r3;
        r0 ^= 1;
    }
    r0 &= 1;
    return ext_0820e910(r0, a1, a2, r3);
}
