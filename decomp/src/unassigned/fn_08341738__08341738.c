/*
 * Conversion proof (Task EO, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S605 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s605-full.json, decomp/cwork/adjudication-s605.json.
 * fn_08341738 — S605 CM4 image, flash 0x08341738, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s605.json.
 * Candidate generated externally (Freebuff S605 batch) from the original disassembly and proof-gated by Task EO; candidate source: decomp/cwork/s605-batch/fn_08341738__08341738.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08341144
 *   clz.w r0, r0
 *   lsrs r0, r0, #5
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08341144(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_08341738(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t r0 = ext_08341144(a0, a1, a2, a3);
    uint32_t leading = 0;
    if (r0 == 0u) {
        leading = 32u;
    } else {
        uint32_t mask = 0x80000000u;
        while ((r0 & mask) == 0u) {
            leading++;
            mask >>= 1;
        }
    }
    r0 = leading >> 5;
    return r0;
}
