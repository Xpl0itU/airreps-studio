/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08235c08 — S705 CM4 image, flash 0x08235C08, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08235c08__08235c08.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r1, [pc, #0x10]
 *   ldr r0, [pc, #0x10]
 *   movs r2, #0
 *   bl ext_08302348
 *   pop.w {r3, lr}
 *   b.w ext_08226c38
 *   .word 0x0609915d  @ pool +0x14
 *   .word 0x08330d5c  @ pool +0x18
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08226c38(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08302348(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08235c08(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0x0609915d;
    uint32_t r0 = 0x08330d5c;
    uint32_t r2 = 0;
    r0 = ext_08302348(r0, r1, r2, a3);
    return ext_08226c38(r0, r1, r2, a3);
}
