/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082048b8 — S605 CM4 image, flash 0x082048B8, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082048b8__082048b8.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08222530
 *   bl ext_081ffe50
 *   ubfx.w r0, r0, #3, #1
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081ffe50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08222530(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082048b8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r1 = a1;
    uint32_t r2 = a2;
    uint32_t r3 = a3;

    r0 = ext_08222530(r0, r1, r2, r3);
    r0 = ext_081ffe50(r0, r1, r2, r3);
    r0 = (r0 >> 3) & 1u;
    return r0;
}
