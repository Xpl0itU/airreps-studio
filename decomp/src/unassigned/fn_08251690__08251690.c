/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08251690 — S605 CM4 image, flash 0x08251690, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08251690__08251690.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   bl ext_08222684
 *   cmp r0, #0x40
 *   bne .L82516aa_08251690
 *   pop.w {r4, lr}
 *   ldr r2, [pc, #0xc]
 *   movs r3, #8
 *   movs r1, #0x48
 *   movs r0, #1
 *   b.w ext_08253b7c
 *   .L82516aa_08251690:
 *   pop {r4, pc}
 *   .word 0x1423ab20  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08222684(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08253b7c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08251690(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0, r1, r2, r3;
    r0 = a0; r1 = a1; r2 = a2; r3 = a3;
    r0 = ext_08222684(r0, r1, r2, r3);
    if (r0 != 0x40) {
        return r0;
    }
    r2 = 0x1423ab20;
    r3 = 8;
    r1 = 0x48;
    r0 = 1;
    return ext_08253b7c(r0, r1, r2, r3);
}
