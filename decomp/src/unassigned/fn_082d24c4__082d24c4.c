/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 127 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082d24c4 — S605 CM4 image, flash 0x082D24C4, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082d24c4__082d24c4.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_082d2434
 *   movs r2, #0xc
 *   movs r1, #0
 *   bl ext_08264998
 *   pop.w {r3, lr}
 *   b.w ext_082d21e8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08264998(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d21e8(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d2434(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082d24c4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_082d2434(a0, a1, a2, a3);
    uint32_t r2 = 0xc;
    uint32_t r1 = 0;
    r0 = ext_08264998(r0, r1, r2, a3);
    return ext_082d21e8(r0, r1, r2, a3);
}
