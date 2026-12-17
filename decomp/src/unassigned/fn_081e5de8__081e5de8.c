/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081e5de8 — S605 CM4 image, flash 0x081E5DE8, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081e5de8__081e5de8.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r2, r1
 *   mov r1, r0
 *   ldr r0, [pc, #0x14]
 *   bl ext_081e4e38
 *   ldr r1, [pc, #0x10]
 *   pop.w {r3, lr}
 *   movs r2, #0x44
 *   add.w r0, r1, #0x35
 *   b.w ext_082661f8
 *   .word 0x0830a94b  @ pool +0x1c
 *   .word 0x0601b0ff  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e4e38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082661f8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e5de8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    r2 = r1;
    r1 = r0;
    r0 = 0x0830a94bu;
    r0 = ext_081e4e38(r0, r1, r2, r3);
    r1 = 0x0601b0ffu;
    r2 = 0x44u;
    r0 = r1 + 0x35u;
    return ext_082661f8(r0, r1, r2, r3);
}
