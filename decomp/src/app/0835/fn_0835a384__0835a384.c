/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0835a384 — S605 CM4 image, flash 0x0835A384, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0835a384__0835a384.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x14]
 *   .L835a386_0835a384:
 *   ldr.w r2, [r3, #0x10c]
 *   str r2, [r0]
 *   ldrh.w r1, [r3, #0x110]
 *   strh r1, [r0, #4]
 *   ldr.w r1, [r3, #0x10c]
 *   cmp r1, r2
 *   bne .L835a386_0835a384
 *   bx lr
 *   .word 0xb0010000  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_0835a384(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0xb0010000;
    uint32_t r2;
    uint32_t r1;
L835a386_0835a384:
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x10c);
    *(uint32_t *)(uintptr_t)a0 = r2;
    r1 = *(uint16_t *)((uint8_t *)(uintptr_t)r3 + 0x110);
    *(uint16_t *)((uint8_t *)(uintptr_t)a0 + 4) = (uint16_t)r1;
    r1 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x10c);
    if (r1 != r2) {
        goto L835a386_0835a384;
    }
    return a0;
}
