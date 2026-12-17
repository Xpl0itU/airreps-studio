/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08231ff0 — S605 CM4 image, flash 0x08231FF0, 26 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08231ff0__08231ff0.c.
 *
 * Original disassembly:
 *   ldr r1, [pc, #0x18]
 *   push {r4, lr}
 *   mov r0, r1
 *   mov r4, r2
 *   bl ext_081cb184
 *   ldr r1, [pc, #0xc]
 *   mov r2, r0
 *   mov r0, r4
 *   pop.w {r4, lr}
 *   b.w ext_083025b6
 *   .word 0x083068e0  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_083025b6(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08231ff0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;
    r1 = 0x083068e0u;
    r0 = r1;
    uint32_t r4 = r2;
    r0 = ext_081cb184(r0, r1, r2, r3);
    r1 = 0x083068e0u;
    r2 = r0;
    r0 = r4;
    return ext_083025b6(r0, r1, r2, r3);
}
