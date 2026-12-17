/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081ece8e — S605 CM4 image, flash 0x081ECE8E, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081ece8e__081ece8e.c.
 *
 * Original disassembly:
 *   cmp r0, #0xff
 *   ite ne
 *   andne.w r0, r0, #0x7f
 *   moveq r0, #0xff
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081ece8e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0;

    if (a0 != 0xff) {
        r0 = a0 & 0x7f;
    } else {
        r0 = 0xff;
    }
    return r0;
}
