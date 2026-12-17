/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081e9374 — S605 CM4 image, flash 0x081E9374, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081e9374__081e9374.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r2, #0
 *   bl ext_081e63b0
 *   pop.w {r3, lr}
 *   b.w ext_081e6084
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e6084(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e63b0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081e9374(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2;
    uint32_t r3 = a3;
    r2 = 0;
    r0 = ext_081e63b0(r0, r1, r2, r3);
    r3 = a3;
    return ext_081e6084(r0, r1, r2, r3);
}
