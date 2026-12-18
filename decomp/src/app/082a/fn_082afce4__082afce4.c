/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082afce4 — S705 CM4 image, flash 0x082AFCE4, 8 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082afce4__082afce4.c.
 *
 * Original disassembly:
 *   movs r3, #0
 *   movw.w r1, #0xffff
 *   b ext_082afcdc
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082afcdc(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082afce4(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r1 = 0xffff;
    uint32_t r3 = 0;
    (void)a1;
    return ext_082afcdc(a0, r1, a2, r3);
}
