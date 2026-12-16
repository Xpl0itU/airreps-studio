/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0828d9c0 — S705 CM4 image, flash 0x0828D9C0, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0828d9c0__0828d9c0.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r0, [pc, #0x10]
 *   bl ext_08278b3c
 *   pop.w {r3, lr}
 *   ldr r0, [pc, #8]
 *   b.w ext_08278b3c
 *   .word 0x08325f14  @ pool +0x14
 *   .word 0x08325ef8  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08278b3c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0828d9c0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = 0x08325f14;
    (void)a0;
    r0 = ext_08278b3c(r0, a1, a2, a3);
    (void)r0;
    r0 = 0x08325ef8;
    return ext_08278b3c(r0, a1, a2, a3);
}
