/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082d013c — S705 CM4 image, flash 0x082D013C, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082d013c__082d013c.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   ldr r0, [r0]
 *   bl ext_082d00dc
 *   ldr r0, [r4]
 *   pop.w {r4, lr}
 *   b.w ext_082ccaa8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082ccaa8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d00dc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082d013c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    uint32_t r0 = *(uint32_t *)(uintptr_t)a0;
    r0 = ext_082d00dc(r0, a1, a2, a3);
    r0 = *(uint32_t *)(uintptr_t)r4;
    return ext_082ccaa8(r0, a1, a2, a3);
}
