/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0834e670 — S705 CM4 image, flash 0x0834E670, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0834e670__0834e670.c.
 *
 * Original disassembly:
 *   push {r3, r4, r5, lr}
 *   ldr r5, [pc, #0x18]
 *   mov r4, r0
 *   mov r2, r5
 *   mov r0, r1
 *   movs r1, #0
 *   bl ext_083567a4
 *   mov r1, r4
 *   mov r0, r5
 *   pop.w {r3, r4, r5, lr}
 *   b.w ext_08356a70
 *   .word 0x14244f38  @ pool +0x1c
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_083567a4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08356a70(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0834e670(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r5 = 0x14244f38;
    uint32_t r2 = r5;
    uint32_t r0 = a1;
    uint32_t r1 = 0;
    r0 = ext_083567a4(r0, r1, r2, a3);
    r1 = r4;
    r0 = r5;
    return ext_08356a70(r0, r1, r2, a3);
}
