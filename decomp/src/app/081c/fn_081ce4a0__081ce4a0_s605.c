/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081ce4a0 — S605 CM4 image, flash 0x081CE4A0, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081ce4a0__081ce4a0.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x18]
 *   ldr r1, [r3]
 *   cbz r1, .L81ce4b8_081ce4a0
 *   ldr r3, [pc, #0x18]
 *   ldr r2, [r3, #0x18]
 *   bfi.w r2, r1, #0x10, #9
 *   str r2, [r3, #0x18]
 *   ldr r2, [r3, #0x18]
 *   orr.w r2, r2, #1
 *   str r2, [r3, #0x18]
 *   .L81ce4b8_081ce4a0:
 *   bx lr
 *   .word 0x142092ec  @ pool +0x1c
 *   .word 0xa2060000  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081ce4a0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3;
    uint32_t r2;
    uint32_t r1 = *(uint32_t *)(uintptr_t)0x142092ecu;
    if (r1 == 0u) {
        goto L81ce4b8_081ce4a0;
    }
    r3 = 0xa2060000u;
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x18);
    r2 = (r2 & ~0x01ff0000u) | ((r1 & 0x1ffu) << 16);
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x18) = r2;
    r2 = *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x18);
    r2 = r2 | 1u;
    *(uint32_t *)((uint8_t *)(uintptr_t)r3 + 0x18) = r2;
L81ce4b8_081ce4a0:
    return a0;
}
