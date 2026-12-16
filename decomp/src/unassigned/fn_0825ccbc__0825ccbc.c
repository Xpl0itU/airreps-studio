/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0825ccbc — S705 CM4 image, flash 0x0825CCBC, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0825ccbc__0825ccbc.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   ldr r3, [pc, #0x10]
 *   movs r2, #0
 *   strb r2, [r3]
 *   bl ext_0825cbd4
 *   pop.w {r3, lr}
 *   b.w ext_0825cc84
 *   .word 0x1423af12  @ pool +0x14
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_0825cbd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0825cc84(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825ccbc(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    *(uint8_t *)(uintptr_t)0x1423af12 = 0;
    uint32_t r0 = ext_0825cbd4(a0, a1, 0, 0x1423af12);
    return ext_0825cc84(r0, a1, 0, a3);
}
