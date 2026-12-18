/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081cb500 — S605 CM4 image, flash 0x081CB500, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081cb500__081cb500.c.
 *
 * Original disassembly:
 *   ldrb r0, [r1, #1]
 *   ldrb r1, [r1]
 *   cbz r1, .L81cb50c_081cb500
 *   movs r1, #0
 *   b.w ext_081cb310
 *   .L81cb50c_081cb500:
 *   b.w ext_081cb3e8
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_081cb310(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_081cb3e8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_081cb500(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = *(uint8_t *)((uint8_t *)(uintptr_t)a1 + 1);
    uint32_t r1 = *(uint8_t *)((uint8_t *)(uintptr_t)a1);
    if (r1 == 0)
        return ext_081cb3e8(r0, r1, a2, a3);
    r1 = 0;
    return ext_081cb310(r0, r1, a2, a3);
}
