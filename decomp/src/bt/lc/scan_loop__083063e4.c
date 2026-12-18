/*
 * Conversion proof (Task CX, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue2-full.json, decomp/cwork/adjudication-residue2.json.
 * scan_loop__083063e4 — S865 CM4 image, flash 0x083063E4, 26 bytes.
 * Module: bt/lc [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 2) from the original disassembly and proof-gated by Task CX; candidate source: decomp/cwork/residue2/fn_083063e4__083063e4.c.
 *
 * Original disassembly:
 *   uxtb r1, r1
 *   .L83063e6_083063e4:
 *   mov r3, r0
 *   ldrb.w r2, [r0], #1
 *   cbz r2, .L83063f6_083063e4
 *   cmp r2, r1
 *   bne .L83063e6_083063e4
 *   .L83063f2_083063e4:
 *   mov r0, r3
 *   bx lr
 *   .L83063f6_083063e4:
 *   cmp r1, #0
 *   it ne
 *   movne r3, #0
 *   b .L83063f2_083063e4
 */
#include <stdint.h>
#include <stddef.h>

uint32_t scan_loop__083063e4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a1 & 0xffu; /* uxtb r1, r1 */
    uint32_t r0 = a0;
    uint32_t r2;
    uint32_t r3;

L83063e6_083063e4:
    r3 = r0;
    r2 = *(uint8_t *)(uintptr_t)r0; /* ldrb.w r2, [r0], #1 */
    r0 = r0 + 1;
    if (r2 == 0) {
        goto L83063f6_083063e4;
    }
    if (r2 != r1) {
        goto L83063e6_083063e4;
    }

L83063f2_083063e4:
    return r3;

L83063f6_083063e4:
    if (r1 != 0) {
        r3 = 0;
    }
    goto L83063f2_083063e4;
}
