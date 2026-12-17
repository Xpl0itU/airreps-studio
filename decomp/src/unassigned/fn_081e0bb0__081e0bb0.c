/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081e0bb0 — S605 CM4 image, flash 0x081E0BB0, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081e0bb0__081e0bb0.c.
 *
 * Original disassembly:
 *   ldr r2, [pc, #0x1c]
 *   movs r3, #0
 *   .L81e0bb4_081e0bb0:
 *   cmp r3, #0x6c
 *   bne .L81e0bbc_081e0bb0
 *   movs r0, #0
 *   bx lr
 *   .L81e0bbc_081e0bb0:
 *   cmp r0, r3
 *   beq .L81e0bc6_081e0bb0
 *   ldr.w r1, [r2, r3, lsl #2]
 *   cbnz r1, .L81e0bca_081e0bb0
 *   .L81e0bc6_081e0bb0:
 *   adds r3, #1
 *   b .L81e0bb4_081e0bb0
 *   .L81e0bca_081e0bb0:
 *   movs r0, #1
 *   bx lr
 *   .word 0x1420a8b8  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e0bb0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0x1420a8b8;
    uint32_t r3 = 0;
    (void)a1;
    (void)a2;
    (void)a3;
L81e0bb4_081e0bb0:
    if (r3 == 0x6c) {
        return 0;
    }
L81e0bbc_081e0bb0:
    if (a0 != r3) {
        uint32_t r1 = *(uint32_t *)((uint8_t *)(uintptr_t)r2 + r3 * 4);
        if (r1 != 0) {
            goto L81e0bca_081e0bb0;
        }
    }
L81e0bc6_081e0bb0:
    r3 = r3 + 1;
    goto L81e0bb4_081e0bb0;
L81e0bca_081e0bb0:
    return 1;
}
