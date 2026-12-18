/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_0826560e — S705 CM4 image, flash 0x0826560E, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_0826560e__0826560e.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_081e5098
 *   pop.w {r3, lr}
 *   b.w ext_081e4f50
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081e4f50(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081e5098(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_0826560e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_081e5098(a0, a1, a2, a3);
    return ext_081e4f50(r0, a1, a2, a3);
}
