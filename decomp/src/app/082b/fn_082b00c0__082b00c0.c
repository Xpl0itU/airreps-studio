/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082b00c0 — S705 CM4 image, flash 0x082B00C0, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082b00c0__082b00c0.c.
 *
 * Original disassembly:
 *   ldrh r3, [r1]
 *   add r1, r3
 *   movs r2, #5
 *   adds r1, #1
 *   adds r0, #0x56
 *   b.w ext_08301508
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08301508(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082b00c0(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint16_t *)(uintptr_t)a1;
    uint32_t r1 = a1 + r3;
    uint32_t r2 = 5;
    r1 = r1 + 1;
    uint32_t r0 = a0 + 0x56;
    return ext_08301508(r0, r1, r2, a3);
}
