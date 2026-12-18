/*
 * Conversion proof (Task CV, 2026-12-14): C-semantic — semantic PASS (gcc13@-Os): 118 seeded input cases (10 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/ae2_probe.py + verify_band.py; record: decomp/cwork/results-residue-full.json, decomp/cwork/adjudication-residue.json.
 * word_copy_loop__083063fe — S865 CM4 image, flash 0x083063FE, 16 bytes.
 * Module: bt/lc [locality]. Names registry: names.json.
 * Candidate generated externally (Freebuff batch 1) from the original disassembly and proof-gated by Task CV; candidate source: decomp/cwork/residue/fn_083063fe__083063fe.c.
 *
 * Original disassembly:
 *   mov r3, r0
 *   .L8306400_083063fe:
 *   ldrb.w r2, [r1], #1
 *   strb.w r2, [r3], #1
 *   cmp r2, #0
 *   bne .L8306400_083063fe
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t word_copy_loop__083063fe(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a0;
    uint32_t r1 = a1;
    uint32_t r2;

L8306400_083063fe:
    r2 = *(uint8_t *)(uintptr_t)r1;
    r1 = r1 + 1;
    *(uint8_t *)(uintptr_t)r3 = (uint8_t)r2;
    r3 = r3 + 1;
    if (r2 != 0) {
        goto L8306400_083063fe;
    }
    return a0;
}
