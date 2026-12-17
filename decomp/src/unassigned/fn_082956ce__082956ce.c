/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082956ce — S605 CM4 image, flash 0x082956CE, 22 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082956ce__082956ce.c.
 *
 * Original disassembly:
 *   push {r4, lr}
 *   mov r4, r0
 *   bl ext_082e4bc0
 *   bl ext_081cb184
 *   strb r0, [r4]
 *   pop.w {r4, lr}
 *   b.w ext_082e4bc0
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb184(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_082e4bc0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082956ce(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;
    r0 = ext_082e4bc0(a0, a1, a2, a3);
    r0 = ext_081cb184(r0, a1, a2, a3);
    *(uint8_t *)((uint8_t *)(uintptr_t)a0 + 0) = (uint8_t)r0;
    return ext_082e4bc0(r0, a1, a2, a3);
}
