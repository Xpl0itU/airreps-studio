/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * word_copy_loop_app_9 — S865 CM4 image, flash 0x0827946C, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: the candidate file for this address (cwork/residue2/).
 *
 * Original disassembly:
 *   push {r4, r5, lr}
 *   movs r3, #0
 *   .L8279470:
 *   cmp r3, #0x10
 *   bne .L8279476
 *   pop {r4, r5, pc}
 *   .L8279476:
 *   ldrb r4, [r0, r3]
 *   ldrb r5, [r1, r3]
 *   eors r4, r5
 *   strb r4, [r2, r3]
 *   adds r3, #1
 *   b .L8279470
 */
#include <stdint.h>
#include <stddef.h>

uint32_t word_copy_loop_app_9(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = 0;
    uint32_t r4;
    uint32_t r5;

L8279470:
    if (r3 != 0x10) {
        goto L8279476;
    }
    return a0;

L8279476:
    r4 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + r3);
    r5 = *(uint8_t *)((uint8_t *)(uintptr_t)a1 + r3);
    r4 = r4 ^ r5;
    *(uint8_t *)((uint8_t *)(uintptr_t)a2 + r3) = (uint8_t)r4;
    r3 = r3 + 1;
    goto L8279470;
}
