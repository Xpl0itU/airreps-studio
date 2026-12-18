/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_081e9384 — S605 CM4 image, flash 0x081E9384, 30 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_081e9384__081e9384.c.
 *
 * Original disassembly:
 *   cmp r0, #3
 *   bls .L81e939a_081e9384
 *   subs r3, r0, #4
 *   cmp r3, #1
 *   bls .L81e939e_081e9384
 *   subs r0, #6
 *   cmp r0, #4
 *   ite hi
 *   movhi r0, #0
 *   movls r0, #2
 *   bx lr
 *   .L81e939a_081e9384:
 *   movs r0, #0
 *   bx lr
 *   .L81e939e_081e9384:
 *   movs r0, #1
 *   bx lr
 */
#include <stdint.h>
#include <stddef.h>

uint32_t fn_081e9384(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = a0;
    uint32_t r3;
    if (r0 <= 3) {
        goto L81e939a_081e9384;
    }
    r3 = r0 - 4;
    if (r3 <= 1) {
        goto L81e939e_081e9384;
    }
    r0 = r0 - 6;
    if (r0 > 4) {
        r0 = 0;
    } else {
        r0 = 2;
    }
    return r0;
L81e939a_081e9384:
    return 0;
L81e939e_081e9384:
    return 1;
}
