/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082063e8 — S705 CM4 image, flash 0x082063E8, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082063e8__082063e8.c.
 *
 * Original disassembly:
 *   cmp r2, #2
 *   bne .L82063f6_082063e8
 *   ldr r1, [pc, #8]
 *   ldr r0, [pc, #0xc]
 *   movs r2, #0
 *   b.w ext_08302348
 *   .L82063f6_082063e8:
 *   bx lr
 *   .word 0x06067651  @ pool +0x10
 *   .word 0x08330a84  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082063e8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    if (a2 != 2)
        return a0;
    return ext_08302348(0x08330a84, 0x06067651, 0, a3);
}
