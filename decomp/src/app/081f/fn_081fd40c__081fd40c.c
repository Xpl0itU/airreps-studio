/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081fd40c — S705 CM4 image, flash 0x081FD40C, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081fd40c__081fd40c.c.
 *
 * Original disassembly:
 *   push {r4}
 *   ldr r4, [pc, #0xc]
 *   ldr.w r0, [r4, r0, lsl #2]
 *   ldr.w r4, [sp], #4
 *   b.w ext_08301148
 *   .word 0x040243c0  @ pool +0x10
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301148(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081fd40c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = 0x040243c0u;
    uint32_t r0 = *(uint32_t *)((uint8_t *)(uintptr_t)r4 + (a0 << 2));
    return ext_08301148(r0, a1, a2, a3);
}
