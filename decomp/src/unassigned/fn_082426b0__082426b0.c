/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082426b0 — S705 CM4 image, flash 0x082426B0, 28 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082426b0__082426b0.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_082421a0
 *   mov r0, r4
 *   bl ext_082421dc
 *   mov r0, r4
 *   movs r2, #0
 *   pop.w {r4, lr}
 *   movs r1, #4
 *   b.w ext_082425fc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082421a0(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082421dc(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082425fc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082426b0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    (void)ext_082421a0(a0, a1, a2, a3);
    (void)ext_082421dc(r4, a1, a2, a3);
    return ext_082425fc(r4, 4, 0, a3);
}
