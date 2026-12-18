/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 127 seeded input cases (1 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 127 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082cf200 — S605 CM4 image, flash 0x082CF200, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082cf200__082cf200.c.
 *
 * Original disassembly:
 *   ldrh r3, [r2]
 *   add r3, r2
 *   strb.w r1, [r3, #-0x7]
 *   mov r1, r2
 *   b.w ext_08306038
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08306038(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082cf200(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r3 = *(uint16_t *)(uintptr_t)a2;
    r3 = r3 + a2;
    *(uint8_t *)((uint8_t *)(uintptr_t)r3 - 7) = (uint8_t)a1;
    a1 = a2;
    return ext_08306038(a0, a1, a2, a3);
}
