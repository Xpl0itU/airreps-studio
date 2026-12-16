/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); frame-private stack bytes differed in 128 case(s) (not gated, see model note)
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_082ab810 — S705 CM4 image, flash 0x082AB810, 16 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_082ab810__082ab810.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_082cee40
 *   cbz r0, .L82ab81e_082ab810
 *   bl ext_08301ba8
 *   movs r0, #1
 *   .L82ab81e_082ab810:
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_082cee40(uint32_t, uint32_t, uint32_t, uint32_t);
uint32_t ext_08301ba8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082ab810(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_082cee40(a0, a1, a2, a3);
    if (r0 != 0) {
        (void)ext_08301ba8(r0, a1, a2, a3);
        r0 = 1;
    }
    return r0;
}
