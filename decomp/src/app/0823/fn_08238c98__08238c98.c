/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08238c98 — S605 CM4 image, flash 0x08238C98, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08238c98__08238c98.c.
 *
 * Original disassembly:
 *   push {r0, r1, r2, lr}
 *   mov r1, r0
 *   str r0, [sp, #4]
 *   movs r0, #1
 *   bl ext_08238690
 *   bl ext_08238428
 *   ldr r1, [sp, #4]
 *   movs r0, #8
 *   add sp, #0xc
 *   ldr.w lr, [sp], #4
 *   b.w ext_082385f0
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08238428(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082385f0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08238690(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08238c98(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = a0;
    uint32_t sp4 = a0;
    uint32_t r0 = 1;
    r0 = ext_08238690(r0, r1, a2, a3);
    r0 = ext_08238428(r0, r1, a2, a3);
    r1 = sp4;
    r0 = 8;
    return ext_082385f0(r0, r1, a2, a3);
}
