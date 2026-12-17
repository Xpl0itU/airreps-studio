/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08250a20 — S605 CM4 image, flash 0x08250A20, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08250a20__08250a20.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r2, [pc, #0x14]
 *   mov.w r1, #0x210
 *   movs r0, #0
 *   bl ext_081fdf40
 *   pop.w {r3, lr}
 *   ldr r0, [pc, #8]
 *   b.w ext_082209b4
 *   .word 0x08250415  @ pool +0x18
 *   .word 0x082503b1  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fdf40(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082209b4(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08250a20(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0, r1, r2, r3;
    r0 = a0; r1 = a1; r2 = a2; r3 = a3;
    r2 = 0x08250415;
    r1 = 0x210;
    r0 = 0;
    r0 = ext_081fdf40(r0, r1, r2, r3);
    r0 = 0x082503b1;
    return ext_082209b4(r0, r1, r2, r3);
}
