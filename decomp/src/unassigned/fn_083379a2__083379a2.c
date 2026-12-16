/*
 * Conversion proof (Task EK, 2026-12-16): C-semantic — semantic PASS (gcc13@-Os): 128 seeded input cases (0 skipped): registers + non-stack memory writes identical (callee-stub model); stack bytes also identical
 * Proof tools: decomp/cwork/tools/probe_ek.py (ae2_probe ladder, S705 image) + verify_ek.py (verify_band); record: decomp/cwork/results-s705-full.json, decomp/cwork/adjudication-s705.json.
 * fn_083379a2 — S705 CM4 image, flash 0x083379A2, 14 bytes.
 * Module: unassigned [unassigned]. Names registry: census-s705.json.
 * Candidate generated externally (Freebuff S705 batch) from the original disassembly and proof-gated by Task EK; candidate source: decomp/cwork/s705-batch/fn_083379a2__083379a2.c.
 *
 * Original disassembly:
 *   push {r3, lr}
 *   bl ext_08337dc8
 *   clz.w r0, r0
 *   lsrs r0, r0, #5
 *   pop {r3, pc}
 */
#include <stdint.h>
#include <stddef.h>

uint32_t ext_08337dc8(uint32_t, uint32_t, uint32_t, uint32_t);

uint32_t fn_083379a2(uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3)
{
    uint32_t v = ext_08337dc8(a0, a1, a2, a3);
    uint32_t c = 0;
    for (uint32_t t = 0x80000000u; t != 0 && (v & t) == 0; t >>= 1) {
        c++;
    }
    return c >> 5;
}
