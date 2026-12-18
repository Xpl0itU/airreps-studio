/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082219f0 — S705 CM4 image, flash 0x082219F0, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082219f0__082219f0.c.
 *
 * Original disassembly:
 *   push {r0, r1, r2, lr}
 *   mov r1, r0
 *   str r0, [sp, #4]
 *   movs r0, #2
 *   bl ext_0821e618
 *   ldr r1, [sp, #4]
 *   ldr r0, [pc, #0xc]
 *   movs r2, #6
 *   add sp, #0xc
 *   ldr.w lr, [sp], #4
 *   b.w ext_08301508
 *   .word 0x14234bd8  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821e618(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08301508(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082219f0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a0;
    uint32_t sp1 = a0;
    (void)ext_0821e618(2, r1, a2, a3);
    r1 = sp1;
    return ext_08301508(0x14234bd8, r1, 6, a3);
}
