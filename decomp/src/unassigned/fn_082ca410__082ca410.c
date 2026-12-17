/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082ca410 — S605 CM4 image, flash 0x082CA410, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082ca410__082ca410.c.
 *
 * Original disassembly:
 *   ldr r3, [pc, #0x1c]
 *   movs r2, #0
 *   .L82ca414_082ca410:
 *   cmp r2, #0x11
 *   bne .L82ca41c_082ca410
 *   movs r0, #0
 *   bx lr
 *   .L82ca41c_082ca410:
 *   ldrb.w r1, [r3, r2, lsl #3]
 *   cmp r1, r0
 *   bne .L82ca42a_082ca410
 *   add.w r0, r3, r2, lsl #3
 *   bx lr
 *   .L82ca42a_082ca410:
 *   adds r2, #1
 *   b .L82ca414_082ca410
 *   .word 0x0832c37c  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_082ca410(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1;
    uint32_t r2;
    uint32_t r3 = 0x0832c37cu;
    r2 = 0;
L82ca414_082ca410:
    if (r2 == 0x11)
        return 0;
    r1 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + (r2 << 3));
    if (r1 == r0) {
        return r3 + (r2 << 3);
    }
    r2 = r2 + 1;
    goto L82ca414_082ca410;
}
