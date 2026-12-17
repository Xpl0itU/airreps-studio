/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082b2220 — S605 CM4 image, flash 0x082B2220, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082b2220__082b2220.c.
 *
 * Original disassembly:
 *   ldrh r3, [r1]
 *   add r1, r3
 *   movs r2, #5
 *   adds r1, #1
 *   adds r0, #0x56
 *   b.w ext_08305718
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08305718(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082b2220(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint16_t *)(uintptr_t)a1;
    uint32_t r1 = a1 + r3;
    uint32_t r2 = 5;
    r1 += 1;
    uint32_t r0 = a0 + 0x56;
    return ext_08305718(r0, r1, r2, a3);
}
