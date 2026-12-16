/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 127 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_08288992 — S705 CM4 image, flash 0x08288992, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_08288992__08288992.c.
 *
 * Original disassembly:
 *   ldrb r3, [r0, #0x1e]
 *   cmp r3, #2
 *   bls .L828899c_08288992
 *   b.w ext_08281f50
 *   .L828899c_08288992:
 *   b.w ext_08281d44
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08281d44(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08281f50(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08288992(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0x1e);
    if (r3 <= 2)
        return ext_08281d44(a0, a1, a2, a3);
    return ext_08281f50(a0, a1, a2, a3);
}
