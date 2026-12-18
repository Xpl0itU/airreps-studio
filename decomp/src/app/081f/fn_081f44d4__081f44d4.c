/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081f44d4 — S605 CM4 image, flash 0x081F44D4, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081f44d4__081f44d4.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   mov r0, r2
 *   bl ext_082d3060
 *   bl ext_082d306c
 *   movs r0, #0
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082d3060(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082d306c(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081f44d4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_082d3060(a2, a1, a2, a3);
    r0 = ext_082d306c(r0, a1, a2, a3);
    return 0;
}
