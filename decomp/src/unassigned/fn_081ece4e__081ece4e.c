/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_081ece4e — S705 CM4 image, flash 0x081ECE4E, 12 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_081ece4e__081ece4e.c.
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

uint32_t fn_081ece4e(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    if (r0 != 0xff) {
        r0 = r0 & 0x7f;
    } else {
        r0 = 0xff;
    }
    return r0;
}
