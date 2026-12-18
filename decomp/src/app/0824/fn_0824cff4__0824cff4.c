/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0824cff4 — S705 CM4 image, flash 0x0824CFF4, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0824cff4__0824cff4.c.
 *
 * Original disassembly:
 *   cmp r0, #0x13
 *   mov r3, r1
 *   beq .L824cffe_0824cff4
 *   cmp r0, #5
 *   bne .L824d008_0824cff4
 *   .L824cffe_0824cff4:
 *   ldr r1, [pc, #0xc]
 *   ldr r0, [pc, #0xc]
 *   movs r2, #1
 *   b.w ext_08302348
 *   .L824d008_0824cff4:
 *   bx lr
 *   .word 0x060ab11c  @ pool +0x18
 *   .word 0x08330db0  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0824cff4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = a1;
    if (a0 == 0x13 || a0 == 5) {
        return ext_08302348(0x08330db0, 0x060ab11c, 1, r3);
    }
    return a0;
}
