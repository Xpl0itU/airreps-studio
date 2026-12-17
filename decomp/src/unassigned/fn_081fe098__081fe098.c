/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081fe098 — S605 CM4 image, flash 0x081FE098, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081fe098__081fe098.c.
 *
 * Original disassembly:
 *   subs r0, #1
 *   ldr r3, [pc, #0x10]
 *   ldr r1, [pc, #0x10]
 *   ldrb.w r3, [r3, r0, lsl #3]
 *   ldr r0, [pc, #0x10]
 *   movs r2, #1
 *   b.w ext_08305298
 *   .word 0x14232120  @ pool +0x14
 *   .word 0x0605e23a  @ pool +0x18
 *   .word 0x08334b5c  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305298(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fe098(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0 - 1;
    uint32_t r3 = 0x14232120u;
    uint32_t r1 = 0x0605e23au;
    r3 = *(uint8_t *)((uint8_t *)(uintptr_t)r3 + (r0 << 3));
    r0 = 0x08334b5cu;
    uint32_t r2 = 1;
    return ext_08305298(r0, r1, r2, r3);
}
