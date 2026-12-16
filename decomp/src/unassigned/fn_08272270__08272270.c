/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08272270 — S705 CM4 image, flash 0x08272270, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08272270__08272270.c.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   movs r2, #0
 *   mov r4, r0
 *   mov r5, r1
 *   ldr r0, [pc, #0x10]
 *   ldr r1, [pc, #0x14]
 *   bl ext_081fc2c4
 *   mov r1, r5
 *   mov r0, r4
 *   pop.w {r3, r4, r5, lr}
 *   b.w ext_08272194
 *   .word 0x08307987  @ pool +0x1c
 *   .word 0x0604c2f1  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fc2c4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08272194(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08272270(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r5 = a1;
    (void)ext_081fc2c4(0x08307987u, 0x0604c2f1u, 0, a3);
    return ext_08272194(r4, r5, 0, a3);
}
