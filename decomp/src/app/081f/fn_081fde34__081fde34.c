/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081fde34 — S705 CM4 image, flash 0x081FDE34, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081fde34__081fde34.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   ldr r1, [pc, #0x14]
 *   mov r4, r0
 *   movs r2, #0
 *   ldr r0, [pc, #0x10]
 *   bl ext_08302348
 *   mov r0, r4
 *   pop.w {r4, lr}
 *   b.w ext_081fdd00
 *   .word 0x0605df7f  @ pool +0x18
 *   .word 0x083309f8  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081fdd00(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fde34(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0, r1 = a1, r2 = a2, r3 = a3;
    uint32_t r4;
    r1 = 0x0605df7f;
    r4 = r0;
    r2 = 0;
    r0 = 0x083309f8;
    r0 = ext_08302348(r0, r1, r2, r3);
    r0 = r4;
    return ext_081fdd00(r0, r1, r2, r3);
}
