/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082224dc — S605 CM4 image, flash 0x082224DC, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082224dc__082224dc.c.
 *
 * Original disassembly:
 *   push {r0, r1, r2, lr}
 *   mov r1, r0
 *   str r0, [sp, #4]
 *   movs r0, #1
 *   bl ext_0821f138
 *   ldr r1, [sp, #4]
 *   ldr r0, [pc, #0xc]
 *   movs r2, #6
 *   add sp, #0xc
 *   ldr.w lr, [sp], #4
 *   b.w ext_08305718
 *   .word 0x14234b56  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0821f138(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08305718(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082224dc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    uint32_t slot = 0;
    r1 = r0;
    slot = r0;
    r0 = 1;
    r0 = ext_0821f138(r0, r1, r2, r3);
    r1 = slot;
    r0 = 0x14234b56u;
    r2 = 6;
    return ext_08305718(r0, r1, r2, r3);
}
