/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08289f24 — S705 CM4 image, flash 0x08289F24, 24 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08289f24__08289f24.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_0827f548
 *   uxth r1, r4
 *   movs r0, #0x19
 *   bl ext_08277a74
 *   pop.w {r4, lr}
 *   b.w ext_0827f564
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08277a74(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827f548(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_0827f564(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08289f24(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    (void)ext_0827f548(a0, a1, a2, a3);
    uint32_t r1 = a0 & 0xffff;
    uint32_t r0 = ext_08277a74(0x19, r1, a2, a3);
    return ext_0827f564(r0, r1, a2, a3);
}
