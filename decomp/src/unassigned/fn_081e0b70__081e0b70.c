/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081e0b70 — S705 CM4 image, flash 0x081E0B70, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081e0b70__081e0b70.c.
 *
 * Original disassembly:
 *   ldr r2, [pc, #0x1c]
 *   movs r3, #0
 *   .L81e0b74_081e0b70:
 *   cmp r3, #0x6c
 *   bne .L81e0b7c_081e0b70
 *   movs r0, #0
 *   bx lr
 *   .L81e0b7c_081e0b70:
 *   cmp r0, r3
 *   beq .L81e0b86_081e0b70
 *   ldr.w r1, [r2, r3, lsl #2]
 *   cbnz r1, .L81e0b8a_081e0b70
 *   .L81e0b86_081e0b70:
 *   adds r3, #1
 *   b .L81e0b74_081e0b70
 *   .L81e0b8a_081e0b70:
 *   movs r0, #1
 *   bx lr
 *   .word 0x1420adf4  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e0b70(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 0x1420adf4;
    uint32_t r3 = 0;
    uint32_t r1;
L81e0b74_081e0b70:
    if (r3 == 0x6c)
        return 0;
    goto L81e0b7c_081e0b70;
L81e0b7c_081e0b70:
    if (a0 == r3)
        goto L81e0b86_081e0b70;
    r1 = *(uint32_t *)(uintptr_t)(r2 + (r3 << 2));
    if (r1 != 0)
        goto L81e0b8a_081e0b70;
L81e0b86_081e0b70:
    r3 += 1;
    goto L81e0b74_081e0b70;
L81e0b8a_081e0b70:
    return 1;
}
