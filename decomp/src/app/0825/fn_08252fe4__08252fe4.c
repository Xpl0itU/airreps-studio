/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08252fe4 — S705 CM4 image, flash 0x08252FE4, 20 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08252fe4__08252fe4.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   movs r1, #0
 *   mov r4, r0
 *   bl ext_08252cd4
 *   mov r0, r4
 *   pop.w {r4, lr}
 *   b.w ext_08301c48
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08252cd4(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08301c48(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08252fe4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r4 = a0;
    (void)ext_08252cd4(a0, 0, a2, a3);
    r4 = a0;
    return ext_08301c48(r4, 0, a2, a3);
}
