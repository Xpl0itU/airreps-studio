/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_082732f8 — S605 CM4 image, flash 0x082732F8, 18 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_082732f8__082732f8.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   movs r2, #6
 *   adds r0, #0x23
 *   bl ext_08281be0
 *   clz.w r0, r0
 *   lsrs r0, r0, #5
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08281be0(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_082732f8(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r2 = 6;
    uint32_t r0 = a0 + 0x23;
    r0 = ext_08281be0(r0, a1, r2, a3);
    uint32_t n = 0;
    if (r0 == 0) {
        n = 32;
    } else {
        uint32_t bit = 0x80000000u;
        while ((r0 & bit) == 0) {
            n++;
            bit >>= 1;
        }
    }
    return n >> 5;
}
