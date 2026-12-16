/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081e5da8 — S705 CM4 image, flash 0x081E5DA8, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081e5da8__081e5da8.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r2, r1
 *   mov r1, r0
 *   ldr r0, [pc, #0x14]
 *   bl ext_081e4df8
 *   ldr r1, [pc, #0x10]
 *   pop.w {r3, lr}
 *   movs r2, #0x44
 *   add.w r0, r1, #0x35
 *   b.w ext_08264098
 *   .word 0x08306b4f  @ pool +0x1c
 *   .word 0x0601b09b  @ pool +0x20
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e4df8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08264098(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e5da8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = a1;
    uint32_t r1 = a0;
    uint32_t r0 = 0x08306b4f;
    uint32_t r3 = a3;
    (void)ext_081e4df8(r0, r1, r2, r3);
    r1 = 0x0601b09b;
    r2 = 0x44;
    r0 = r1 + 0x35;
    return ext_08264098(r0, r1, r2, r3);
}
