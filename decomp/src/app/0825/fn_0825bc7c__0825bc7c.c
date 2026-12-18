/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_0825bc7c — S605 CM4 image, flash 0x0825BC7C, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_0825bc7c__0825bc7c.c.
 *
 * Original disassembly:
 *   movs r1, #2
 *   orr.w r1, r1, r0, lsl #8
 *   movs r0, #0x3b
 *   b.w ext_08242100
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08242100(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0825bc7c(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 2;
    r1 = r1 | (a0 << 8);
    return ext_08242100(0x3b, r1, a2, a3);
}
